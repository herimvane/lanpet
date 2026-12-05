#include "Broadcast.h"
#include "Discovery.h"
#include "PeerLink.h"
#include "TestClock.h"

#include <QDateTime>
#include <QDebug>
#include <QJsonArray>
#include <QJsonDocument>
#include <QPointer>
#include <QSettings>
#include <QUuid>

namespace {
const qint64 kMinGapMs = 60 * 1000;          // one broadcast a minute
const qint64 kReceiverGapMs = 55 * 1000;     // receivers allow a little clock jitter
const qint64 kKeepMs = 7LL * 24 * 3600 * 1000;
const qint64 kRetryMs = 10 * 1000;
const int kMaxSent = 30;
const int kMaxInbox = 100;
const int kMaxText = 200;

qint64 nowMs() { return QDateTime::currentMSecsSinceEpoch() + TestClock::g_shiftSecs * 1000; }
} // namespace

Broadcast::Broadcast(PeerLink *link, Discovery *discovery, QSettings *settings, QObject *parent)
    : QObject(parent)
    , m_link(link)
    , m_discovery(discovery)
    , m_settings(settings)
{
    load();
    connect(&m_timer, &QTimer::timeout, this, &Broadcast::tick);
    connect(discovery, &Discovery::peerAppeared, this, [this] { QTimer::singleShot(1500, this, &Broadcast::tick); });
}

void Broadcast::start()
{
    m_timer.start(3000);
    if (m_quiet)
        return;
    for (Received &r : m_inbox) // arrived, but lanpet was closed before the clone came
        if (!r.shown) {
            r.shown = true;
            bring(r);
        }
    save();
}

int Broadcast::secondsUntilNext() const
{
    const qint64 left = m_lastSentMs + kMinGapMs - nowMs();
    return left > 0 ? int((left + 999) / 1000) : 0;
}

int Broadcast::unread() const
{
    int n = 0;
    for (const Received &r : m_inbox)
        n += !r.read;
    return n;
}

// ---------------------------------------------------------------------------
// Sending

QString Broadcast::send(const QString &text, const QList<QPair<QString, QString>> &to)
{
    const QString body = text.trimmed().left(kMaxText);
    if (body.isEmpty())
        return QStringLiteral("没写内容");
    if (to.isEmpty())
        return QStringLiteral("没选要发给谁");
    if (const int wait = secondsUntilNext())
        return QStringLiteral("1 分钟内只能群发一次，还要等 %1 秒").arg(wait);
    Sent s;
    s.bid = QUuid::createUuid().toString(QUuid::WithoutBraces);
    s.text = body;
    s.created = nowMs();
    for (const auto &p : to)
        if (p.first != m_selfId)
            s.to << Recipient{p.first, p.second, Waiting, 0}; // (0: retry as soon as it is online)
    m_sent.prepend(s);
    while (m_sent.size() > kMaxSent)
        m_sent.removeLast();
    m_lastSentMs = s.created;
    save();
    int online = 0;
    for (const Recipient &r : qAsConst(s.to))
        if (m_discovery->find(r.id, nullptr)) {
            ++online;
            deliver(s.bid, r.id);
        }
    qInfo().noquote() << "broadcast: sent to" << s.to.size() << "computers," << online << "online";
    emit sentClones(online);
    emit changed();
    return {};
}

void Broadcast::deliver(const QString &bid, const QString &peerId)
{
    const QString key = bid + '/' + peerId;
    PeerInfo peer;
    if (m_inFlight.contains(key) || !m_discovery->find(peerId, &peer))
        return;
    const Sent *s = nullptr;
    for (const Sent &x : qAsConst(m_sent))
        if (x.bid == bid)
            s = &x;
    if (!s)
        return;
    QJsonObject msg = m_petInfo ? m_petInfo() : QJsonObject();
    msg.insert("type", "bcast");
    msg.insert("bid", bid);
    msg.insert("text", s->text);
    msg.insert("fromName", m_selfName);
    msg.insert("created", double(s->created));
    m_inFlight.insert(key, nowMs());
    QPointer<Broadcast> self(this);
    const QString name = peer.name;
    m_link->request(peer.hostPort(), peerId, msg, 5000, [self, key, bid, peerId, name](bool ok, const QJsonObject &r) {
        if (!self)
            return;
        self->m_inFlight.remove(key);
        if (!ok)
            return; // tried again later
        for (Sent &x : self->m_sent) {
            if (x.bid != bid)
                continue;
            for (Recipient &to : x.to) {
                if (to.id != peerId)
                    continue;
                if (r.value("type").toString() == "ok") {
                    if (to.state < Delivered) {
                        to.state = Delivered;
                        to.at = nowMs();
                        qInfo().noquote() << "broadcast: delivered to" << name;
                    }
                } else if (r.value("reason").toString().contains(QStringLiteral("1 分钟"))) {
                    to.state = Refused; // it had one from us just before: final
                    to.at = nowMs();
                    qInfo().noquote() << "broadcast:" << name << "refused it:" << r.value("reason").toString();
                } else { // (e.g. it does not know yet that we are in its group): try again later
                    to.at = nowMs();
                    qInfo().noquote() << "broadcast:" << name << "not now:" << r.value("reason").toString();
                }
            }
        }
        self->save();
        emit self->changed();
    });
}

// ---------------------------------------------------------------------------
// Receiving

void Broadcast::bring(const Received &r)
{
    QJsonObject offer =
        QJsonDocument::fromJson(m_settings->value(QStringLiteral("bcast/looks/%1").arg(r.fromId)).toString().toUtf8()).object();
    offer.insert("from", r.fromName);
    offer.insert("ownerId", r.fromId);
    offer.insert("ownerName", r.fromName);
    offer.insert("purpose", "errand");
    offer.insert("note", r.text);
    offer.insert("noteFrom", r.fromName);
    emit cloneArrives(offer, r.fromId, r.bid);
}

QJsonObject Broadcast::handle(const QJsonObject &message, const QString &senderId)
{
    const QString type = message.value("type").toString();
    const QString bid = message.value("bid").toString();
    if (bid.isEmpty())
        return {{"type", "reject"}, {"reason", "bad request"}};

    if (type == "bcast-read") {
        for (Sent &s : m_sent)
            if (s.bid == bid)
                for (Recipient &r : s.to)
                    if (r.id == senderId && r.state != Read) {
                        r.state = Read;
                        r.at = nowMs();
                        qInfo().noquote() << "broadcast:" << r.name << "read it";
                        save();
                        emit changed();
                    }
        return {{"type", "ok"}};
    }

    // bcast
    if (m_isMember ? !m_isMember(senderId) : !m_discovery->find(senderId, nullptr))
        return {{"type", "reject"}, {"reason", QStringLiteral("不在同一个小组")}};
    for (const Received &r : qAsConst(m_inbox))
        if (r.bid == bid)
            return {{"type", "ok"}}; // a resend: we have it
    const qint64 created = qint64(message.value("created").toDouble());
    for (const Received &r : qAsConst(m_inbox))
        if (r.fromId == senderId && qAbs(r.created - created) < kReceiverGapMs) {
            qInfo().noquote() << "broadcast: refused one from" << message.value("fromName").toString() << "(too soon)";
            return {{"type", "reject"}, {"reason", QStringLiteral("1 分钟内只能群发一次")}};
        }
    Received r;
    r.bid = bid;
    r.fromId = senderId;
    r.fromName = message.value("fromName").toString().left(40);
    r.text = message.value("text").toString().left(kMaxText);
    r.created = created;
    r.shown = !m_quiet;
    if (r.text.trimmed().isEmpty())
        return {{"type", "reject"}, {"reason", "empty"}};
    // the sender's pet looks, for its clone (also when it comes later, after "免打扰")
    const QJsonObject looks{{"petName", message.value("petName")},
                            {"petColor", message.value("petColor")},
                            {"pack", message.value("pack")}};
    m_settings->setValue(QStringLiteral("bcast/looks/%1").arg(senderId),
                         QString::fromUtf8(QJsonDocument(looks).toJson(QJsonDocument::Compact)));
    m_inbox.prepend(r);
    while (m_inbox.size() > kMaxInbox)
        m_inbox.removeLast();
    save();
    qInfo().noquote() << "broadcast: got one from" << r.fromName << (m_quiet ? "(kept quietly: 免打扰)" : "");
    if (!m_quiet)
        QTimer::singleShot(0, this, [this, r] { bring(r); });
    QTimer::singleShot(0, this, &Broadcast::changed);
    return {{"type", "ok"}};
}

void Broadcast::markRead(const QString &bid)
{
    for (Received &r : m_inbox)
        if (r.bid == bid && !r.read) {
            r.read = true;
            r.shown = true;
            qInfo().noquote() << "broadcast: read the one from" << r.fromName;
            save();
            emit changed();
            sendRead(bid);
        }
}

void Broadcast::sendRead(const QString &bid)
{
    const QString key = QStringLiteral("read/") + bid;
    QString fromId;
    for (const Received &r : qAsConst(m_inbox))
        if (r.bid == bid && r.read && !r.readSent)
            fromId = r.fromId;
    PeerInfo peer;
    if (fromId.isEmpty() || m_inFlight.contains(key) || !m_discovery->find(fromId, &peer))
        return;
    m_inFlight.insert(key, nowMs());
    QPointer<Broadcast> self(this);
    m_link->request(peer.hostPort(), fromId, {{"type", "bcast-read"}, {"bid", bid}}, 5000,
                    [self, key, bid](bool ok, const QJsonObject &r) {
                        if (!self)
                            return;
                        self->m_inFlight.remove(key);
                        if (!ok || r.value("type").toString() != "ok")
                            return;
                        for (Received &x : self->m_inbox)
                            if (x.bid == bid)
                                x.readSent = true;
                        self->save();
                    });
}

void Broadcast::setQuiet(bool on)
{
    if (m_quiet == on)
        return;
    m_quiet = on;
    m_settings->setValue("bcast/quiet", on);
    qInfo().noquote() << "broadcast: 免打扰" << (on ? "on" : "off");
    if (!on) {
        int held = 0;
        for (Received &r : m_inbox)
            if (!r.shown) {
                r.shown = true;
                ++held;
                bring(r);
            }
        if (held)
            qInfo().noquote() << "broadcast: bringing" << held << "held while 免打扰";
        save();
    }
    emit changed();
}

// ---------------------------------------------------------------------------

void Broadcast::tick()
{
    const qint64 now = nowMs();
    for (auto it = m_inFlight.begin(); it != m_inFlight.end();) { // a request that never came back
        if (now - it.value() > 30000)
            it = m_inFlight.erase(it);
        else
            ++it;
    }
    for (const Sent &s : qAsConst(m_sent)) {
        if (now - s.created > kKeepMs)
            continue;
        for (const Recipient &r : s.to)
            if (r.state == Waiting && now - r.at > kRetryMs && m_discovery->find(r.id, nullptr)) {
                qInfo().noquote() << "broadcast: resending to" << r.name;
                deliver(s.bid, r.id);
            }
    }
    for (const Received &r : qAsConst(m_inbox))
        if (r.read && !r.readSent)
            sendRead(r.bid);
}

void Broadcast::save()
{
    QJsonArray sent;
    for (const Sent &s : qAsConst(m_sent)) {
        QJsonArray to;
        for (const Recipient &r : s.to)
            to << QJsonObject{{"id", r.id}, {"name", r.name}, {"state", r.state}, {"at", double(r.at)}};
        sent << QJsonObject{{"bid", s.bid}, {"text", s.text}, {"created", double(s.created)}, {"to", to}};
    }
    QJsonArray inbox;
    for (const Received &r : qAsConst(m_inbox))
        inbox << QJsonObject{{"bid", r.bid},           {"fromId", r.fromId}, {"fromName", r.fromName},
                             {"text", r.text},         {"created", double(r.created)},
                             {"shown", r.shown},       {"read", r.read}, {"readSent", r.readSent}};
    m_settings->setValue("bcast/sent", QString::fromUtf8(QJsonDocument(sent).toJson(QJsonDocument::Compact)));
    m_settings->setValue("bcast/inbox", QString::fromUtf8(QJsonDocument(inbox).toJson(QJsonDocument::Compact)));
    m_settings->setValue("bcast/last", double(m_lastSentMs));
}

void Broadcast::load()
{
    m_quiet = m_settings->value("bcast/quiet", false).toBool();
    m_lastSentMs = qint64(m_settings->value("bcast/last", 0.0).toDouble());
    const qint64 now = nowMs();
    for (const QJsonValue &v : QJsonDocument::fromJson(m_settings->value("bcast/sent").toString().toUtf8()).array()) {
        const QJsonObject o = v.toObject();
        Sent s;
        s.bid = o.value("bid").toString();
        s.text = o.value("text").toString();
        s.created = qint64(o.value("created").toDouble());
        for (const QJsonValue &t : o.value("to").toArray()) {
            const QJsonObject r = t.toObject();
            s.to << Recipient{r.value("id").toString(), r.value("name").toString(), r.value("state").toInt(),
                              qint64(r.value("at").toDouble())};
        }
        if (!s.bid.isEmpty() && now - s.created < kKeepMs)
            m_sent << s;
    }
    for (const QJsonValue &v : QJsonDocument::fromJson(m_settings->value("bcast/inbox").toString().toUtf8()).array()) {
        const QJsonObject o = v.toObject();
        Received r;
        r.bid = o.value("bid").toString();
        r.fromId = o.value("fromId").toString();
        r.fromName = o.value("fromName").toString();
        r.text = o.value("text").toString();
        r.created = qint64(o.value("created").toDouble());
        r.shown = o.value("shown").toBool();
        r.read = o.value("read").toBool();
        r.readSent = o.value("readSent").toBool();
        if (!r.bid.isEmpty())
            m_inbox << r;
    }
}
