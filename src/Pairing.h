#pragma once

#include <QByteArray>
#include <QHash>
#include <QHostAddress>
#include <QJsonObject>
#include <QObject>
#include <QPointer>

#include <functional>

class Discovery;
class PeerLink;
class QDialog;
class Trust;
struct PeerInfo;

// The check before a computer asks to join a group: the applicant and one member compare a
// six-digit code, which proves each has the other's real keys.
//
// Commit-then-reveal, so a man in the middle cannot steer both sides to the same code:
//   A -> M  pair-start  { A's keys, commit = BLAKE2b(nA) }      (A applies, M is a member)
//   M -> A  pair-ok     { M's keys, nM, group name }
//   A -> M  pair-reveal { nA }            (M checks it against the commitment)
// Both show code = BLAKE2b("lanpet-sas2" | A's keys | M's keys | nA | nM) as six digits.
// Then each user says whether the codes match. The applicant tells the member with
// pair-confirm (or pair-cancel); the member tells the applicant with pair-cancel if it says no.
// These carry a MAC from the two computers' shared X25519 secret, so nobody else can send them.
// Once both said yes, both sides emit verified(): the member proposes the applicant to the
// group, the applicant waits for the vote.
class Pairing : public QObject
{
    Q_OBJECT
public:
    Pairing(Trust *trust, PeerLink *link, Discovery *discovery, const QString &selfId, const QString &selfName,
            QObject *parent = nullptr);

    void startWith(const PeerInfo &peer); // apply to join the group `peer` is in
    QJsonObject handle(const QJsonObject &message, const QHostAddress &from); // plain pair-* messages

    void setAutoConfirm(bool on) { m_autoConfirm = on; } // tests only
    void setSelfName(const QString &name) { m_selfName = name; }
    // Member side: may this computer apply here? Returns why not (empty: yes).
    void setSponsorCheck(std::function<QString(const QString &peerId)> check) { m_sponsorCheck = std::move(check); }
    // Member side: the name of the group it would join (shown to the applicant).
    void setGroupName(std::function<QString()> name) { m_groupName = std::move(name); }

signals:
    // Both users confirmed. `applicant`: this computer is the one asking to join.
    void verified(const QString &peerId, const QString &peerName, const QByteArray &peerKey,
                  const QByteArray &peerSignKey, bool applicant);
    void cancelled(const QString &peerId); // the other side said the codes don't match
    void notify(const QString &message);

private:
    struct Session
    {
        QString peerId;
        QString peerName;
        QString groupName;
        QByteArray peerKey;
        QByteArray peerSignKey;
        QByteArray myNonce;
        QByteArray peerNonce;
        QByteArray commit; // member side: the applicant's commitment
        QString address;   // where to reach the other side
        bool applicant = false;
        bool meConfirmed = false;
        bool peerConfirmed = false;
        qint64 started = 0;
        QPointer<QDialog> dialog;
    };

    void showCode(const QString &peerId);
    void decided(const QString &peerId, bool yes);
    void finish(const QString &peerId);
    QByteArray transcript(const Session &s) const;
    QByteArray mac(const Session &s, const char *what) const;
    QString throttle(const QString &peerId, const QHostAddress &from); // non-empty: why refused
    void dropExpired();

    Trust *m_trust;
    PeerLink *m_link;
    Discovery *m_discovery;
    QString m_selfId;
    QString m_selfName;
    QHash<QString, Session> m_sessions;
    bool m_autoConfirm = false;
    std::function<QString(const QString &)> m_sponsorCheck;
    std::function<QString()> m_groupName;
    // rate limiting of incoming requests (anyone on the LAN can send them)
    QHash<QString, QList<qint64>> m_recent;  // sender address -> recent request times (ms)
    QList<qint64> m_recentAll;
    QHash<QString, qint64> m_cooldownUntil;  // sender address or claimed id -> ms
    QHash<QString, QString> m_sessionFrom;   // peer id -> sender address of its pair-start
};
