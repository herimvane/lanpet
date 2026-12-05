#pragma once

#include <QByteArray>
#include <QHash>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QSet>
#include <QStringList>
#include <QTimer>

class Discovery;
class PeerLink;
class QSettings;
class Trust;
struct PeerInfo;

// The group this computer is in (at most one). There is no administrator: everything that
// happens to the group is a signed record, and every computer works out the same state by
// replaying the records in time order with the same rules.
//
//   found   the first member creates the group (its name, its own keys)
//   propose a member proposes to let a computer in ("join": it checked the six-digit code
//           with it first) or to remove a member ("kick"); the proposer counts as a yes
//   vote    yes or no on an open proposal; each member votes once
//   leave   a member leaves (no vote needed)
//   rename  the group's name
//   list    a saved list of members ("常用名单"), or its deletion
//
// Joining passes when more than half of all members said yes; removing passes when more than
// half of the other members said yes (the one being removed doesn't vote). A proposal fails
// as soon as that can no longer happen. Join proposals expire after 24 hours, removals after
// 3 days. A removed computer may not apply again for 24 hours.
//
// Records are signed with the author's Ed25519 key, so nobody can vote for someone else.
// Members keep each other's record sets in step: the beacon carries a digest of the set, and
// when two members' digests differ they swap the records the other lacks (group-sync /
// group-push). Sets only grow, so merging is just taking the union.
class Group : public QObject
{
    Q_OBJECT
public:
    struct Member
    {
        QString id;
        QString name;
        QByteArray key;     // X25519
        QByteArray signKey; // Ed25519
    };
    enum class Status { Open, Passed, Failed, Expired, Moot };
    struct Proposal
    {
        QString pid;
        QString kind; // "join" or "kick"
        Member subject;
        QString proposer;
        qint64 created = 0; // ms
        QHash<QString, bool> votes;
        Status status = Status::Open;
        int voters = 0;      // who may vote now
        int yes = 0, no = 0; // among them
        int needed = 0;      // yes votes needed to pass
    };
    struct List
    {
        QString lid;
        QString name;
        QStringList ids;
    };

    Group(Trust *trust, PeerLink *link, Discovery *discovery, QSettings *settings, const QString &selfId,
          QObject *parent = nullptr);

    bool isMemberHere() const { return m_state.members.contains(m_selfId); } // this computer is in a group
    bool applying() const;                // waiting for the vote on its own application
    QString groupId() const { return m_gid; }
    QString groupName() const { return m_state.name; }
    QList<Member> members() const;        // sorted by name, this computer included
    bool isMember(const QString &id) const; // another computer in this computer's group
    QString memberName(const QString &id) const;
    QList<Proposal> openProposals() const;
    QList<Proposal> waitingForMyVote() const;
    Proposal myApplication() const;       // (pid empty when there is none)
    QList<List> lists() const;
    QString statusText() const;           // one line for menus and the tooltip

    bool create(const QString &name);
    void rename(const QString &name);
    void leave();
    QString proposeKick(const QString &memberId); // empty: proposed; else why not
    void vote(const QString &pid, bool yes);
    void saveList(const QString &lid, const QString &name, const QStringList &ids); // lid empty: new
    void deleteList(const QString &lid);
    void setSelfName(const QString &name) { m_selfName = name; }
    void setAutoVote(int vote) { m_autoVote = vote; } // tests: 1 yes, 0 no, -1 ask

    // Joining (see Pairing)
    QString sponsorCheck(const QString &applicantId) const; // empty: may apply here
    void verified(const QString &peerId, const QString &peerName, const QByteArray &key,
                  const QByteArray &signKey, bool applicant);
    void cancelled(const QString &peerId);

    bool handles(const QString &type) const { return type == "group-sync" || type == "group-push"; }
    QJsonObject handle(const QJsonObject &message, const QString &senderId);

signals:
    void changed();
    void notify(const QString &text);
    void voteNeeded(const Group::Proposal &proposal);

private:
    struct Record
    {
        QString id;
        QByteArray body; // compact JSON, exactly as signed
        QByteArray sig;
        QJsonObject b;
        qint64 at = 0;
    };
    struct State
    {
        bool founded = false;
        QString name;
        QHash<QString, Member> members;
        QHash<QString, Proposal> proposals;
        QHash<QString, qint64> removedAt; // kicked members -> when (ms)
        QHash<QString, QByteArray> keys;  // every computer the records mention -> X25519 key
        QHash<QString, List> lists;
        QString digest;
    };

    State replay(const QHash<QString, Record> &records, const QString &gid) const;
    void evaluate(State &s, qint64 at) const;
    bool verifyRecord(const Record &r, const QByteArray &signKey) const;
    static bool parseRecord(const QJsonObject &wire, Record *out);
    static QJsonObject wire(const Record &r);

    QString author(const QJsonObject &body) const;
    Record addOwn(QJsonObject body); // sign, store, push to the others, replay
    void adopt(const QHash<QString, Record> &records, const QString &gid); // after a merge
    void apply();                   // replay m_records, compare with before, notify, save
    void announce(const State &before);
    void updateTrust();
    void save();
    void load();
    void clearGroup();
    void pushTo(const QString &peerId, const QList<Record> &records);
    void pushWithKey(const QString &peerId, const QByteArray &key, const QList<Record> &records);
    void syncTick();
    void syncWith(const PeerInfo &peer);
    QByteArray keyOf(const QString &id) const;
    qint64 nextAt() const;

    Trust *m_trust;
    PeerLink *m_link;
    Discovery *m_discovery;
    QSettings *m_settings;
    QString m_selfId;
    QString m_selfName;
    QString m_gid;
    QHash<QString, Record> m_records;
    State m_state;
    int m_autoVote = -1;
    QSet<QString> m_announced; // proposals the user was asked about this session
    mutable QHash<QString, QByteArray> m_verified; // record id -> sign key it verified with

    // waiting for the member who checked the code with us to send our application
    struct Pending
    {
        QString sponsorId;
        QString sponsorName;
        QByteArray key;
        QByteArray signKey;
        qint64 until = 0;
    } m_pending;

    // after leaving: tell members that were offline (7 days)
    struct Farewell
    {
        QString gid;
        Record leave;
        QHash<QString, QByteArray> keys;
        QSet<QString> told;
        qint64 until = 0;
    } m_farewell;

    QTimer m_syncTimer;
    QHash<QString, qint64> m_lastSync; // peer id -> ms
    QSet<QString> m_syncing;
};
