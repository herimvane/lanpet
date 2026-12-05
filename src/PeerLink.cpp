#include "PeerLink.h"
#include "Crypto.h"
#include "Trust.h"

#include "TestClock.h"

#include <QPointer>
#include <QDateTime>
#include <QDebug>
#include <QJsonDocument>
#include <QNetworkProxy>
#include <QTcpSocket>
#include <QTimer>

#include <memory>

namespace {
const qint64 kMaxLine = 8 * 1024 * 1024; // file chunks (1 MB) and clipboard images (3 MB), base64 twice
const qint64 kClockSkew = 300;   // seconds a request's timestamp may be off
const qint64 kReplayWindow = 600; // seconds an ephemeral key is remembered

QByteArray encode(const QJsonObject &object)
{
    return QJsonDocument(object).toJson(QJsonDocument::Compact) + '\n';
}

QJsonObject reject(const QString &reason)
{
    return QJsonObject{{"type", "reject"}, {"reason", reason}};
}

QByteArray sessionKey(const QByteArray &es, const QByteArray &ss, const QByteArray &ephemeral,
                      const QByteArray &client, const QByteArray &server)
{
    QByteArray material = QByteArrayLiteral("lanpet-v1") + es + ss + ephemeral + client + server;
    const QByteArray key = Crypto::hash(material, 32);
    Crypto::wipe(material);
    return key;
}

const QByteArray kRequestAd = QByteArrayLiteral("lanpet-request");
const QByteArray kResponseAd = QByteArrayLiteral("lanpet-response");
} // namespace

PeerLink::PeerLink(Trust *trust, QObject *parent)
    : QObject(parent)
    , m_trust(trust)
{
    connect(&m_server, &QTcpServer::newConnection, this, &PeerLink::onNewConnection);
}

bool PeerLink::listen(quint16 port)
{
    m_server.setProxy(QNetworkProxy::NoProxy);
    return m_server.listen(QHostAddress::Any, port);
}

// ---------------------------------------------------------------------------
// Server side

void PeerLink::onNewConnection()
{
    while (QTcpSocket *socket = m_server.nextPendingConnection()) {
        connect(socket, &QTcpSocket::disconnected, socket, &QObject::deleteLater);
        connect(socket, &QTcpSocket::readyRead, socket, [this, socket] {
            if (!socket->canReadLine()) {
                if (socket->bytesAvailable() > kMaxLine)
                    socket->abort();
                return;
            }
            const QJsonObject response = handleLine(socket->readLine(kMaxLine), socket->peerAddress());
            socket->write(encode(response));
            socket->disconnectFromHost();
        });
    }
}

QJsonObject PeerLink::handleLine(const QByteArray &line, const QHostAddress &from)
{
    const QJsonDocument doc = QJsonDocument::fromJson(line);
    if (!doc.isObject())
        return reject("bad request");
    const QJsonObject o = doc.object();
    if (o.contains("box"))
        return handleSecure(o);

    const QString type = o.value("type").toString();
    if (type == "hello")
        return {{"type", "hello"}, {"pk", QString::fromLatin1(m_trust->publicKey().toBase64())}};
    if (type.startsWith("pair-") && m_plainHandler)
        return m_plainHandler(o, from);
    return reject("encryption required");
}

QJsonObject PeerLink::handleSecure(const QJsonObject &envelope)
{
    const QByteArray client = QByteArray::fromBase64(envelope.value("from").toString().toLatin1());
    const QByteArray ephemeral = QByteArray::fromBase64(envelope.value("e").toString().toLatin1());
    const QByteArray box = QByteArray::fromBase64(envelope.value("box").toString().toLatin1());
    if (client.size() != 32 || ephemeral.size() != 32)
        return reject("bad request");

    const QString senderId = m_trust->idForKey(client);
    if (senderId.isEmpty())
        return reject(QStringLiteral("不在同一个小组"));

    QByteArray es = Crypto::sharedSecret(m_trust->secretKey(), ephemeral);
    QByteArray ss = Crypto::sharedSecret(m_trust->secretKey(), client);
    QByteArray key = sessionKey(es, ss, ephemeral, client, m_trust->publicKey());
    Crypto::wipe(es);
    Crypto::wipe(ss);

    QByteArray plain;
    if (!Crypto::open(key, box, kRequestAd, &plain)) {
        Crypto::wipe(key);
        return reject("bad message");
    }
    const QJsonObject request = QJsonDocument::fromJson(plain).object();

    const qint64 now = TestClock::nowSecs();
    for (auto it = m_seenEphemeral.begin(); it != m_seenEphemeral.end();) {
        if (now - it.value() > kReplayWindow)
            it = m_seenEphemeral.erase(it);
        else
            ++it;
    }
    const qint64 ts = qint64(request.value("ts").toDouble());
    if (qAbs(now - ts) > kClockSkew) {
        Crypto::wipe(key);
        qWarning().noquote() << "rejected a request with a bad timestamp (clocks out of sync?)";
        QJsonObject r = reject("clock skew");
        r.insert("peerTime", double(now)); // lets the sender say how far apart the clocks are
        return r;
    }
    if (m_seenEphemeral.contains(ephemeral)) {
        Crypto::wipe(key);
        qWarning().noquote() << "rejected a replayed request";
        return reject("replayed");
    }
    m_seenEphemeral.insert(ephemeral, now);

    QJsonObject response = m_handler ? m_handler(request, senderId) : reject("no handler");
    const QByteArray sealed = Crypto::seal(key, QJsonDocument(response).toJson(QJsonDocument::Compact), kResponseAd);
    Crypto::wipe(key);
    return {{"box", QString::fromLatin1(sealed.toBase64())}};
}

// ---------------------------------------------------------------------------
// Client side

void PeerLink::request(const QString &hostPort, const QString &peerId, const QJsonObject &message, int timeoutMs,
                       Reply reply)
{
    if (!peerId.isEmpty()) {
        const QByteArray key = m_trust->keyForId(peerId);
        if (key.isEmpty()) {
            reply(true, reject(QStringLiteral("不在同一个小组")));
            return;
        }
        sendSecure(hostPort, key, message, timeoutMs, reply);
        return;
    }
    // No id known (an address typed in): learn its key, but only talk to it if it is trusted.
    exchange(hostPort, {{"type", "hello"}}, timeoutMs, [this, hostPort, message, timeoutMs, reply](bool ok, const QJsonObject &r) {
        const QByteArray key = QByteArray::fromBase64(r.value("pk").toString().toLatin1());
        if (!ok || key.size() != 32) {
            reply(false, {});
            return;
        }
        if (m_trust->idForKey(key).isEmpty()) {
            qWarning().noquote() << hostPort << "is not in the group";
            reply(true, reject(QStringLiteral("不在同一个小组")));
            return;
        }
        sendSecure(hostPort, key, message, timeoutMs, reply);
    });
}

void PeerLink::requestPlain(const QString &hostPort, const QJsonObject &message, int timeoutMs, Reply reply)
{
    exchange(hostPort, message, timeoutMs, std::move(reply));
}

void PeerLink::sendSecure(const QString &hostPort, const QByteArray &serverKey, const QJsonObject &message,
                          int timeoutMs, Reply reply, bool retried)
{
    QByteArray eSecret = Crypto::random(32);
    const QByteArray ePublic = Crypto::publicKey(eSecret);
    QByteArray es = Crypto::sharedSecret(eSecret, serverKey);
    QByteArray ss = Crypto::sharedSecret(m_trust->secretKey(), serverKey);
    QByteArray key = sessionKey(es, ss, ePublic, m_trust->publicKey(), serverKey);
    Crypto::wipe(eSecret);
    Crypto::wipe(es);
    Crypto::wipe(ss);

    QJsonObject inner = message;
    // The receiver checks the time against its own clock (replays are refused): use its time.
    inner.insert("ts", double(TestClock::nowSecs() + m_clockOffset.value(serverKey)));
    const QByteArray sealed = Crypto::seal(key, QJsonDocument(inner).toJson(QJsonDocument::Compact), kRequestAd);
    const QJsonObject envelope{
        {"v", 1},
        {"from", QString::fromLatin1(m_trust->publicKey().toBase64())},
        {"e", QString::fromLatin1(ePublic.toBase64())},
        {"box", QString::fromLatin1(sealed.toBase64())},
    };
    QPointer<PeerLink> self(this);
    exchange(hostPort, envelope, timeoutMs, [self, key, reply, hostPort, serverKey, message, timeoutMs,
                                             retried](bool ok, const QJsonObject &r) mutable {
        if (!ok) {
            reply(false, {});
        } else if (r.contains("box")) {
            QByteArray plain;
            const QByteArray box = QByteArray::fromBase64(r.value("box").toString().toLatin1());
            if (Crypto::open(key, box, kResponseAd, &plain))
                reply(true, QJsonDocument::fromJson(plain).object());
            else
                reply(false, {}); // forged or corrupted reply
        } else if (r.value("reason").toString() == "clock skew" && r.contains("peerTime") && !retried && self) {
            // Its clock differs from ours: remember by how much and send it again with its time.
            // (peerTime is not authenticated: a wrong one only makes the next request fail, and
            // the refusal of that one tells the right time again.)
            const qint64 ahead = qint64(r.value("peerTime").toDouble()) - TestClock::nowSecs();
            self->m_clockOffset.insert(serverKey, ahead);
            qInfo().noquote() << "peerlink: the clock of" << hostPort << "is" << ahead << "s ahead of ours: adjusted";
            Crypto::wipe(key);
            self->sendSecure(hostPort, serverKey, message, timeoutMs, reply, true);
            return;
        } else if (r.value("reason").toString() == "clock skew") {
            // (should not happen any more: the retry above failed too) say it in words
            QJsonObject friendly = r;
            QString text = QStringLiteral("两台电脑的时间对不上");
            if (r.contains("peerTime")) {
                const qint64 ahead = qint64(r.value("peerTime").toDouble()) - TestClock::nowSecs();
                const qint64 m = (qAbs(ahead) + 30) / 60;
                text += QStringLiteral("，对方比本机%1了 %2")
                            .arg(ahead > 0 ? QStringLiteral("快") : QStringLiteral("慢"),
                                 m >= 60 ? QStringLiteral("%1 小时左右").arg((m + 30) / 60) : QStringLiteral("%1 分钟").arg(m));
                qWarning().noquote() << "refused for clock skew: the other clock is" << ahead << "s ahead";
            }
            text += QStringLiteral("。请检查两台电脑的时区是否一致，并打开自动同步时间");
            friendly.insert("reason", text);
            reply(true, friendly);
        } else {
            reply(true, r); // plain refusal, e.g. not in the group
        }
        Crypto::wipe(key);
    });
}

void PeerLink::exchange(const QString &hostPort, const QJsonObject &message, int timeoutMs, Reply reply)
{
    const int colon = hostPort.lastIndexOf(':');
    const QString host = hostPort.left(colon);
    const quint16 port = hostPort.mid(colon + 1).toUShort();

    auto *socket = new QTcpSocket(this);
    // LAN traffic must never go through a system proxy (Clash/Mihomo etc. set one).
    socket->setProxy(QNetworkProxy::NoProxy);
    auto *timer = new QTimer(socket);
    timer->setSingleShot(true);

    auto done = std::make_shared<bool>(false);
    auto finish = [socket, reply, done](bool ok, const QJsonObject &response) {
        if (*done)
            return;
        *done = true;
        reply(ok, response);
        socket->abort();
        socket->deleteLater();
    };
    auto tryRead = [socket, finish] {
        if (!socket->canReadLine())
            return false;
        const QJsonDocument doc = QJsonDocument::fromJson(socket->readLine(kMaxLine));
        finish(doc.isObject(), doc.object());
        return true;
    };

    connect(timer, &QTimer::timeout, socket, [finish, hostPort] {
        qWarning().noquote() << "request to" << hostPort << "timed out";
        finish(false, {});
    });
    const QByteArray line = encode(message);
    connect(socket, &QTcpSocket::connected, socket, [socket, line] { socket->write(line); });
    connect(socket, &QTcpSocket::readyRead, socket, [tryRead] { tryRead(); });
#if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
    connect(socket, &QAbstractSocket::errorOccurred, socket,
#else
    connect(socket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::error), socket,
#endif
            [socket, hostPort, tryRead, finish](QAbstractSocket::SocketError) {
                // The peer closes right after replying, so drain any reply before failing.
                if (tryRead())
                    return;
                qWarning().noquote() << "request to" << hostPort << "failed:" << socket->errorString();
                finish(false, {});
            });

    socket->connectToHost(host, port);
    timer->start(timeoutMs);
}
