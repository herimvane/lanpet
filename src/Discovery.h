#pragma once

#include <QHash>
#include <QHostAddress>
#include <QSet>
#include <QObject>
#include <QStringList>
#include <QTimer>
#include <QUdpSocket>

#include <functional>

struct PeerInfo
{
    QString id;   // stable per installation (stored in the settings file)
    QString name;
    QHostAddress address;
    quint16 port = 0; // TCP port of its PeerLink
    // its pets (protocol v2: every computer has a pet of its own)
    bool petAway = false;   // its own pet is visiting another computer
    QStringList guests;     // ids of the computers whose pets are visiting it
    bool open = false;      // it takes visitors now (not "谢绝来访", not full)
    // its group (empty when it is in none): id, name, number of members, digest of its records
    QString groupId;
    QString groupName;
    int groupSize = 0;
    QString groupDigest;
    bool paired = false; // filled in by peers(): it is in our group
    // its clock (from 0.11): seconds its clock is ahead of ours, and its UTC offset
    bool hasClock = false;
    qint64 clockAhead = 0;
    int utcOffset = 0;
    qint64 lastSeen = 0;

    QString hostPort() const { return QStringLiteral("%1:%2").arg(address.toString()).arg(port); }
};

// Finds other lanpet instances on the LAN. Every instance sends a small JSON beacon every
// 2 s to a multicast group and to each interface's broadcast address; peers that go quiet
// for 7 s are dropped. Several instances on one machine can share the UDP port.
class Discovery : public QObject
{
    Q_OBJECT
public:
    Discovery(const QString &id, const QString &name, quint16 tcpPort, QObject *parent = nullptr);

    bool start(); // false if the UDP port could not be bound (beacons are still sent)
    // Tests on one machine: listen on `listenPort`, send beacons to all of `beaconPorts`.
    void setTestPorts(quint16 listenPort, const QList<quint16> &beaconPorts);
    // what this computer tells the others about its pets (sent at once when it changes)
    void setPetState(bool petAway, const QStringList &guests, bool open);
    void setName(const QString &name); // announced right away
    void setGroupState(const QString &id, const QString &name, int size, const QString &digest);
    void sayGoodbye(); // on exit: peers drop us at once instead of after the timeout

    const QString &id() const { return m_id; }
    // Online peers sorted by name; by default only the ones in our group.
    QList<PeerInfo> peers(bool includeUnpaired = false) const;
    bool find(const QString &id, PeerInfo *out) const; // online and in our group
    bool findAny(const QString &id, PeerInfo *out) const; // online, in a group or not
    void setPairedCheck(std::function<bool(const QString &id)> check) { m_isPaired = std::move(check); }
    bool isPaired(const QString &id) const { return m_isPaired && m_isPaired(id); }
    bool isOnline(const QString &id) const { return m_peers.contains(id); }

signals:
    void peersChanged();
    void peerAppeared(const PeerInfo &peer);
    // A peer said goodbye or went quiet; `peer` is its last known state.
    void peerLost(const PeerInfo &peer);

private:
    void sendBeacon(bool goodbye = false);
    void readPending();
    void expire();

    QString m_id;
    QString m_name;
    quint16 m_tcpPort;
    quint16 m_listenPort;
    QList<quint16> m_beaconPorts;
    bool m_beaconLoopback = false;
    bool m_petAway = false;
    QStringList m_guests;
    bool m_open = true;
    QString m_groupId;
    QString m_groupName;
    int m_groupSize = 0;
    QString m_groupDigest;
    QUdpSocket m_socket;
    QTimer m_timer;
    QHash<QString, PeerInfo> m_peers;
    QSet<QString> m_skewWarned;
    std::function<bool(const QString &)> m_isPaired;
};
