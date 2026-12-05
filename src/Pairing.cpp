#include "Pairing.h"
#include "Crypto.h"
#include "Discovery.h"
#include "PeerLink.h"
#include "Trust.h"
#include "Ux.h"

#include <QDateTime>
#include <QDebug>
#include <QTimer>

namespace {
const int kTimeoutMs = 5000;
const qint64 kSessionSeconds = 120;
// Incoming requests: anyone on the LAN can send one, and each one that gets as far as the
// code pops up a dialog. Keep that from becoming a nuisance.
const int kPerSenderPerMinute = 3;   // pair-start requests from one address
const int kAllPerMinute = 8;         // from everyone together
const int kMaxSessions = 8;          // half-finished handshakes kept at once
const qint64 kCooldownMs = 60 * 1000; // after the user declined (or closed) a request

QString b64(const QByteArray &b) { return QString::fromLatin1(b.toBase64()); }
QByteArray unb64(const QJsonValue &v) { return QByteArray::fromBase64(v.toString().toLatin1()); }
QJsonObject refuse(const QString &reason) { return {{"type", "reject"}, {"reason", reason}}; }
} // namespace

Pairing::Pairing(Trust *trust, PeerLink *link, Discovery *discovery, const QString &selfId,
                 const QString &selfName, QObject *parent)
    : QObject(parent)
    , m_trust(trust)
    , m_link(link)
    , m_discovery(discovery)
    , m_selfId(selfId)
    , m_selfName(selfName)
{
}

void Pairing::dropExpired()
{
    const qint64 now = QDateTime::currentSecsSinceEpoch();
    for (auto it = m_sessions.begin(); it != m_sessions.end();) {
        if (now - it->started > kSessionSeconds) {
            if (it->dialog)
                it->dialog->close();
            it = m_sessions.erase(it);
        } else {
            ++it;
        }
    }
}

QByteArray Pairing::transcript(const Session &s) const
{
    const QByteArray mine = m_trust->publicKey() + m_trust->signPublic();
    const QByteArray theirs = s.peerKey + s.peerSignKey;
    const QByteArray &applicantKeys = s.applicant ? mine : theirs;
    const QByteArray &memberKeys = s.applicant ? theirs : mine;
    const QByteArray &applicantNonce = s.applicant ? s.myNonce : s.peerNonce;
    const QByteArray &memberNonce = s.applicant ? s.peerNonce : s.myNonce;
    return QByteArrayLiteral("lanpet-sas2") + applicantKeys + memberKeys + applicantNonce + memberNonce;
}

QByteArray Pairing::mac(const Session &s, const char *what) const
{
    QByteArray shared = Crypto::sharedSecret(m_trust->secretKey(), s.peerKey);
    const QByteArray m = Crypto::hash(QByteArrayLiteral("lanpet-join-mac") + shared + QByteArray(what) + transcript(s));
    Crypto::wipe(shared);
    return m;
}

// ---------------------------------------------------------------------------
// Applicant

void Pairing::startWith(const PeerInfo &peer)
{
    dropExpired();
    Session s;
    s.peerId = peer.id;
    s.peerName = peer.name;
    s.myNonce = Crypto::random(32);
    s.applicant = true;
    s.address = peer.hostPort();
    s.started = QDateTime::currentSecsSinceEpoch();
    m_sessions.insert(peer.id, s);
    QTimer::singleShot(int(kSessionSeconds + 5) * 1000, this, &Pairing::dropExpired);

    const QString address = peer.hostPort();
    const QString peerId = peer.id;
    const QJsonObject start{
        {"type", "pair-start"},
        {"from", m_selfName},
        {"fromId", m_selfId},
        {"pk", b64(m_trust->publicKey())},
        {"spk", b64(m_trust->signPublic())},
        {"commit", b64(Crypto::hash(s.myNonce))},
    };
    qInfo().noquote() << "pairing: asking" << peer.name;
    m_link->requestPlain(address, start, kTimeoutMs, [this, address, peerId](bool ok, const QJsonObject &r) {
        auto it = m_sessions.find(peerId);
        if (it == m_sessions.end())
            return;
        const QByteArray key = unb64(r.value("pk"));
        const QByteArray signKey = unb64(r.value("spk"));
        const QByteArray nonce = unb64(r.value("nonce"));
        if (!ok || r.value("type").toString() != "pair-ok" || key.size() != 32 || signKey.size() != 32
            || nonce.size() != 32) {
            emit notify(QStringLiteral("申请失败：%1").arg(ok ? r.value("reason").toString() : QStringLiteral("对方没有应答")));
            m_sessions.erase(it);
            return;
        }
        it->peerKey = key;
        it->peerSignKey = signKey;
        it->peerNonce = nonce;
        it->groupName = r.value("group").toString();
        const QJsonObject reveal{{"type", "pair-reveal"}, {"fromId", m_selfId}, {"nonce", b64(it->myNonce)}};
        m_link->requestPlain(address, reveal, kTimeoutMs, [this, peerId](bool ok2, const QJsonObject &r2) {
            if (!m_sessions.contains(peerId))
                return;
            if (!ok2 || r2.value("type").toString() != "pair-shown") {
                emit notify(QStringLiteral("申请失败：%1").arg(ok2 ? r2.value("reason").toString() : QStringLiteral("对方没有应答")));
                m_sessions.remove(peerId);
                return;
            }
            showCode(peerId);
        });
    });
}

// ---------------------------------------------------------------------------
// Member

QJsonObject Pairing::handle(const QJsonObject &message, const QHostAddress &from)
{
    dropExpired();
    const QString type = message.value("type").toString();
    const QString peerId = message.value("fromId").toString();
    if (peerId.isEmpty() || peerId == m_selfId)
        return refuse(QStringLiteral("bad request"));

    if (type == "pair-start") {
        const QByteArray key = unb64(message.value("pk"));
        const QByteArray signKey = unb64(message.value("spk"));
        const QByteArray commit = unb64(message.value("commit"));
        if (key.size() != 32 || signKey.size() != 32 || commit.size() != 32)
            return refuse(QStringLiteral("对方的 lanpet 版本不同，请两边都升级到最新版"));
        const QString why = throttle(peerId, from);
        if (!why.isEmpty()) {
            qInfo().noquote() << "pairing: ignored a request from" << from.toString() << "(" + why + ")";
            return refuse(why);
        }
        if (m_sponsorCheck) {
            const QString no = m_sponsorCheck(peerId);
            if (!no.isEmpty()) {
                qInfo().noquote() << "pairing: refused a request from" << message.value("from").toString() << ":" << no;
                return refuse(no);
            }
        }
        for (const Session &s : qAsConst(m_sessions)) // one at a time
            if (s.peerId != peerId && s.dialog)
                return refuse(QStringLiteral("对方正在处理另一个申请，请稍后再试"));
        Session s;
        s.peerId = peerId;
        s.peerName = message.value("from").toString(peerId.left(6));
        s.peerKey = key;
        s.peerSignKey = signKey;
        s.commit = commit;
        s.myNonce = Crypto::random(32);
        s.groupName = m_groupName ? m_groupName() : QString();
        s.started = QDateTime::currentSecsSinceEpoch();
        m_sessions.insert(peerId, s);
        m_sessionFrom.insert(peerId, from.toString());
        QTimer::singleShot(int(kSessionSeconds + 5) * 1000, this, &Pairing::dropExpired);
        qInfo().noquote() << "pairing: request from" << s.peerName << "at" << from.toString();
        return {{"type", "pair-ok"},
                {"pk", b64(m_trust->publicKey())},
                {"spk", b64(m_trust->signPublic())},
                {"nonce", b64(s.myNonce)},
                {"group", s.groupName}};
    }

    auto it = m_sessions.find(peerId);
    if (type == "pair-reveal") {
        if (it == m_sessions.end() || it->applicant)
            return refuse(QStringLiteral("no request in progress"));
        const QByteArray nonce = unb64(message.value("nonce"));
        if (nonce.size() != 32 || Crypto::hash(nonce) != it->commit) {
            qWarning().noquote() << "pairing: commitment mismatch from" << it->peerName;
            m_sessions.erase(it);
            return refuse(QStringLiteral("commitment mismatch"));
        }
        it->peerNonce = nonce;
        QTimer::singleShot(0, this, [this, peerId] { showCode(peerId); }); // don't block the reply
        return {{"type", "pair-shown"}};
    }

    if (type == "pair-confirm") { // the applicant says the codes match
        if (it == m_sessions.end() || it->applicant || it->peerNonce.isEmpty())
            return refuse(QStringLiteral("no request in progress"));
        if (unb64(message.value("mac")) != mac(*it, "confirm"))
            return refuse(QStringLiteral("bad confirmation"));
        it->peerConfirmed = true;
        qInfo().noquote() << "pairing:" << it->peerName << "confirmed the code";
        if (it->meConfirmed) {
            QTimer::singleShot(0, this, [this, peerId] { finish(peerId); });
            return {{"type", "pair-done"}};
        }
        return {{"type", "pair-wait"}};
    }

    if (type == "pair-cancel") { // the other side says the codes don't match
        if (it == m_sessions.end() || it->peerNonce.isEmpty())
            return refuse(QStringLiteral("no request in progress"));
        if (unb64(message.value("mac")) != mac(*it, "cancel"))
            return refuse(QStringLiteral("bad cancellation"));
        const QString name = it->peerName;
        QPointer<QDialog> dialog = it->dialog;
        m_sessions.erase(it);
        if (dialog)
            dialog->close(); // (its finished handler finds no session any more)
        qInfo().noquote() << "pairing:" << name << "said the codes do not match";
        emit cancelled(peerId);
        emit notify(QStringLiteral("「%1」那边没有确认，申请已取消。").arg(name));
        return {{"type", "ok"}};
    }

    return refuse(QStringLiteral("unknown type"));
}

QString Pairing::throttle(const QString &peerId, const QHostAddress &from)
{
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    const QString addr = from.toString();
    for (auto it = m_cooldownUntil.begin(); it != m_cooldownUntil.end();) {
        if (it.value() <= now)
            it = m_cooldownUntil.erase(it);
        else
            ++it;
    }
    if (m_cooldownUntil.contains(QStringLiteral("ip:") + addr) || m_cooldownUntil.contains(QStringLiteral("id:") + peerId))
        return QStringLiteral("刚被对方拒绝，请一分钟后再试");

    auto prune = [now](QList<qint64> &times) {
        while (!times.isEmpty() && now - times.first() > 60 * 1000)
            times.removeFirst();
    };
    prune(m_recentAll);
    for (auto it = m_recent.begin(); it != m_recent.end();) {
        prune(it.value());
        if (it.value().isEmpty())
            it = m_recent.erase(it);
        else
            ++it;
    }
    if (m_recent.value(addr).size() >= kPerSenderPerMinute || m_recentAll.size() >= kAllPerMinute)
        return QStringLiteral("请求太频繁，请一分钟后再试");
    if (m_sessions.size() >= kMaxSessions)
        return QStringLiteral("对方正忙，请稍后再试");
    m_recent[addr] << now;
    m_recentAll << now;
    return QString();
}

// ---------------------------------------------------------------------------
// Both sides: compare the code

void Pairing::showCode(const QString &peerId)
{
    auto it = m_sessions.find(peerId);
    if (it == m_sessions.end())
        return;
    const QString sas = Crypto::sasCode(transcript(*it));
    qInfo().noquote() << "pairing: code for" << it->peerName << "is" << sas;
    if (m_autoConfirm) {
        decided(peerId, true);
        return;
    }

    QString title, subtitle;
    if (it->applicant) {
        title = it->groupName.isEmpty() ? QStringLiteral("和「%1」组成小组").arg(it->peerName)
                                        : QStringLiteral("申请加入小组「%1」").arg(it->groupName);
        subtitle = QStringLiteral("和「%1」核对：两边数字相同，才说明连接的确实是那台电脑。之后由小组成员投票。").arg(it->peerName);
    } else {
        title = it->groupName.isEmpty() ? QStringLiteral("「%1」想和你组成小组").arg(it->peerName)
                                        : QStringLiteral("「%1」申请加入小组「%2」").arg(it->peerName, it->groupName);
        subtitle = QStringLiteral("两边数字相同，才说明连接的确实是那台电脑。点“一致”就算你赞成一票，再由其他成员投票。");
    }
    Ux::CardDialog *box = Ux::pairingDialog(title, subtitle, sas);
    connect(box, &QDialog::finished, this, [this, peerId](int result) {
        if (m_sessions.contains(peerId) && !m_sessions.value(peerId).meConfirmed)
            decided(peerId, result == QDialog::Accepted);
    });
    it->dialog = box;
    box->open();
    box->raise();
    box->activateWindow();
}

void Pairing::decided(const QString &peerId, bool yes)
{
    auto it = m_sessions.find(peerId);
    if (it == m_sessions.end())
        return;
    QString address = it->address;
    if (address.isEmpty()) { // member side: where the applicant listens
        const QList<PeerInfo> all = m_discovery->peers(true);
        for (const PeerInfo &p : all)
            if (p.id == peerId)
                address = p.hostPort();
    }

    if (!yes) {
        const Session s = *it;
        m_sessions.erase(it);
        if (!address.isEmpty())
            m_link->requestPlain(address, {{"type", "pair-cancel"}, {"fromId", m_selfId}, {"mac", b64(mac(s, "cancel"))}},
                                 kTimeoutMs, [](bool, const QJsonObject &) {});
        if (!s.applicant) { // declined: the same computer may not ask again for a minute
            const qint64 until = QDateTime::currentMSecsSinceEpoch() + kCooldownMs;
            m_cooldownUntil.insert(QStringLiteral("id:") + peerId, until);
            const QString addr = m_sessionFrom.value(peerId);
            if (!addr.isEmpty())
                m_cooldownUntil.insert(QStringLiteral("ip:") + addr, until);
        }
        emit notify(QStringLiteral("已取消"));
        return;
    }

    it->meConfirmed = true;
    if (!it->applicant) {
        if (it->peerConfirmed)
            finish(peerId);
        else
            qInfo().noquote() << "pairing: waiting for" << it->peerName << "to confirm";
        return;
    }
    const QJsonObject confirm{{"type", "pair-confirm"}, {"fromId", m_selfId}, {"mac", b64(mac(*it, "confirm"))}};
    m_link->requestPlain(address, confirm, kTimeoutMs, [this, peerId](bool ok, const QJsonObject &r) {
        auto s = m_sessions.find(peerId);
        if (s == m_sessions.end())
            return;
        const QString type = r.value("type").toString();
        if (!ok || (type != "pair-done" && type != "pair-wait")) {
            emit notify(QStringLiteral("申请失败：%1").arg(ok ? r.value("reason").toString() : QStringLiteral("对方没有应答")));
            m_sessions.erase(s);
            return;
        }
        qInfo().noquote() << "pairing: confirmed with" << s->peerName << (type == "pair-done" ? "(both sides)" : "(waiting for it)");
        emit verified(peerId, s->peerName, s->peerKey, s->peerSignKey, true);
        if (type == "pair-done")
            m_sessions.erase(s); // (otherwise kept a while: a pair-cancel may still come)
    });
}

void Pairing::finish(const QString &peerId)
{
    auto it = m_sessions.find(peerId);
    if (it == m_sessions.end())
        return;
    const Session s = *it;
    m_sessions.erase(it);
    qInfo().noquote() << "pairing: verified" << s.peerName;
    emit verified(peerId, s.peerName, s.peerKey, s.peerSignKey, false);
}
