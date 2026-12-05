#pragma once

#include <QHash>
#include <QHostAddress>
#include <QJsonObject>
#include <QObject>
#include <QTcpServer>

#include <functional>

class Trust;

// Request/response messaging between lanpet instances: one JSON line each way per TCP
// connection.
//
// Normal messages are encrypted and authenticated. The client makes a fresh ephemeral
// X25519 key for every request; the session key is
//   BLAKE2b("lanpet-v1" | X25519(e, S_server) | X25519(S_client, S_server) | e_pub | S_client | S_server)
// so only the trusted server can read the request and only a trusted client can have made
// it. Requests carry a timestamp and each ephemeral key is accepted once (no replays).
//
// Only "hello" (which returns the public key) and the pairing messages travel in the clear.
class PeerLink : public QObject
{
    Q_OBJECT
public:
    // Encrypted requests from trusted computers (see Trust); senderId is taken from the key.
    using Handler = std::function<QJsonObject(const QJsonObject &request, const QString &senderId)>;
    // Plain pairing messages.
    using PlainHandler = std::function<QJsonObject(const QJsonObject &request, const QHostAddress &from)>;
    using Reply = std::function<void(bool ok, const QJsonObject &response)>;

    explicit PeerLink(Trust *trust, QObject *parent = nullptr);

    bool listen(quint16 port);
    QString errorString() const { return m_server.errorString(); }

    void setHandler(Handler handler) { m_handler = std::move(handler); }
    void setPlainHandler(PlainHandler handler) { m_plainHandler = std::move(handler); }

    // Encrypted request to a trusted computer. With an empty peerId (an address typed on the
    // command line) the key is fetched with "hello" and must belong to a trusted computer.
    // `reply` is called exactly once; ok = false on network failure, timeout or bad crypto.
    void request(const QString &hostPort, const QString &peerId, const QJsonObject &message, int timeoutMs,
                 Reply reply);
    // Unencrypted request, for pairing only.
    // Encrypted to this key even if it is not (or no longer) on the trusted list (telling a removed
    // member it was removed). Its reply is still authenticated by the key.
    void requestWithKey(const QString &hostPort, const QByteArray &key, const QJsonObject &message, int timeoutMs, Reply reply)
    {
        sendSecure(hostPort, key, message, timeoutMs, std::move(reply));
    }
    void requestPlain(const QString &hostPort, const QJsonObject &message, int timeoutMs, Reply reply);

private:
    void onNewConnection();
    QJsonObject handleLine(const QByteArray &line, const QHostAddress &from);
    QJsonObject handleSecure(const QJsonObject &envelope);
    void sendSecure(const QString &hostPort, const QByteArray &serverKey, const QJsonObject &message, int timeoutMs,
                    Reply reply, bool retried = false);
    void exchange(const QString &hostPort, const QJsonObject &message, int timeoutMs, Reply reply);

    Trust *m_trust;
    QTcpServer m_server;
    Handler m_handler;
    PlainHandler m_plainHandler;
    QHash<QByteArray, qint64> m_seenEphemeral; // replay protection
    // How far each computer's clock (by its key) is ahead of ours, learnt when it refused a request
    // as "clock skew": requests to it carry its time, so the clocks need not agree.
    QHash<QByteArray, qint64> m_clockOffset;
};
