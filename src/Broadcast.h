#pragma once

#include <QHash>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QPair>
#include <QStringList>
#include <QTimer>

#include <functional>

class Discovery;
class PeerLink;
class QSettings;

// "群发": one message to many computers in the group. The pet splits into clones; a clone walks
// into each computer's screen and sticks the message up as a note (see Yard::cloneArrives).
//
//   bcast      { bid, text, fromName, created, petName, petColor, pack }  sender -> each computer
//              answered "ok" = delivered. The same bid twice is fine (it is a resend).
//   bcast-read { bid }   the note was closed there: read. Sent again later if the sender is offline.
//
// The sender keeps every broadcast of the last 7 days with each recipient's state (waiting,
// delivered, read). Computers that are offline get it when they come online again, and read
// receipts wait for the sender the same way. Limits: one broadcast a minute from a computer
// (the receivers refuse a second one sooner, too). With "免打扰" on, broadcasts that arrive are
// kept quietly; their clones come in when it is turned off.
class Broadcast : public QObject
{
    Q_OBJECT
public:
    enum State { Waiting = 0, Delivered = 1, Read = 2, Refused = -1 };
    struct Recipient
    {
        QString id;
        QString name;
        int state = Waiting;
        qint64 at = 0; // ms of the last change
    };
    struct Sent
    {
        QString bid;
        QString text;
        qint64 created = 0;
        QList<Recipient> to;
    };
    struct Received
    {
        QString bid;
        QString fromId;
        QString fromName;
        QString text;
        qint64 created = 0;
        bool shown = false;    // a clone brought it (or it is being brought)
        bool read = false;
        bool readSent = false; // the sender knows
    };

    Broadcast(PeerLink *link, Discovery *discovery, QSettings *settings, QObject *parent = nullptr);

    void setSelf(const QString &id, const QString &name)
    {
        m_selfId = id;
        m_selfName = name;
    }
    void setPetInfo(std::function<QJsonObject()> info) { m_petInfo = std::move(info); }
    // in our group (from the group's records: online or not, beacon seen or not)
    void setMemberCheck(std::function<bool(const QString &)> check) { m_isMember = std::move(check); }
    void start(); // after wiring: bring what arrived but was not shown yet

    int secondsUntilNext() const; // 0: may broadcast now
    QString send(const QString &text, const QList<QPair<QString, QString>> &to); // (id, name); empty: sent
    QList<Sent> sent() const { return m_sent; }
    QList<Received> inbox() const { return m_inbox; }
    int unread() const;
    void markRead(const QString &bid);
    void setQuiet(bool on);
    bool quiet() const { return m_quiet; }

    bool handles(const QString &type) const { return type == "bcast" || type == "bcast-read"; }
    QJsonObject handle(const QJsonObject &message, const QString &senderId);

signals:
    void sentClones(int count);
    void cloneArrives(const QJsonObject &offer, const QString &ownerId, const QString &bid);
    void changed();
    void notify(const QString &text);

private:
    void deliver(const QString &bid, const QString &peerId);
    void sendRead(const QString &bid);
    void bring(const Received &r); // a clone brings it
    void tick();
    void save();
    void load();

    PeerLink *m_link;
    Discovery *m_discovery;
    QSettings *m_settings;
    QString m_selfId;
    QString m_selfName;
    std::function<QJsonObject()> m_petInfo;
    std::function<bool(const QString &)> m_isMember;
    QList<Sent> m_sent;         // newest first
    QList<Received> m_inbox;    // newest first
    qint64 m_lastSentMs = 0;
    bool m_quiet = false;
    QHash<QString, qint64> m_inFlight; // "bid/peer" or "read/bid" -> ms started
    QTimer m_timer;
};
