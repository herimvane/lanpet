#include "Discovery.h"

#include "TestClock.h"

#include <QDateTime>
#include <QDebug>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkDatagram>
#include <QNetworkInterface>
#include <QNetworkProxy>

#include <algorithm>

namespace {
const quint16 kDiscoveryPort = 28455;
const int kBeaconMs = 2000;
const int kExpireMs = 7000;
const qint64 kSkewLogSecs = 240; // (PeerLink adjusts to the other clock: this is only logged)

QString utcText(int offsetSecs)
{
    const int m = qAbs(offsetSecs) / 60;
    QString s = QStringLiteral("UTC%1%2").arg(offsetSecs < 0 ? '-' : '+').arg(m / 60);
    if (m % 60)
        s += QStringLiteral(":%1").arg(m % 60, 2, 10, QLatin1Char('0'));
    return s;
}

QString spanText(qint64 secs)
{
    secs = qAbs(secs);
    const qint64 minutes = (secs + 30) / 60; // round first, so 28799 s is "8 小时"
    if (minutes >= 60) {
        const qint64 h = minutes / 60, m = minutes % 60;
        return m ? QStringLiteral("%1 小时 %2 分钟").arg(h).arg(m) : QStringLiteral("%1 小时").arg(h);
    }
    return QStringLiteral("%1 分钟").arg((secs + 30) / 60);
}

QHostAddress group() { return QHostAddress(QStringLiteral("239.255.45.45")); }
} // namespace

Discovery::Discovery(const QString &id, const QString &name, quint16 tcpPort, QObject *parent)
    : QObject(parent)
    , m_id(id)
    , m_name(name)
    , m_tcpPort(tcpPort)
    , m_listenPort(kDiscoveryPort)
    , m_beaconPorts{kDiscoveryPort}
{
    connect(&m_socket, &QUdpSocket::readyRead, this, &Discovery::readPending);
    connect(&m_timer, &QTimer::timeout, this, [this] {
        sendBeacon();
        expire();
    });
}

void Discovery::setTestPorts(quint16 listenPort, const QList<quint16> &beaconPorts)
{
    m_listenPort = listenPort;
    m_beaconPorts = beaconPorts;
    m_beaconLoopback = true; // same-machine tests: also reach instances behind a mirrored VM
}

bool Discovery::start()
{
    m_socket.setProxy(QNetworkProxy::NoProxy);
    bool ok = m_socket.bind(QHostAddress::AnyIPv4, m_listenPort,
                            QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint);
    if (ok) {
        if (!m_socket.joinMulticastGroup(group()))
            qWarning().noquote() << "multicast unavailable, using broadcast only";
        m_socket.setSocketOption(QAbstractSocket::MulticastTtlOption, 1);
        m_socket.setSocketOption(QAbstractSocket::MulticastLoopbackOption, 1);
    } else {
        // Keep announcing ourselves so others can still find us; we just won't hear them.
        qWarning().noquote() << "discovery: cannot listen on UDP" << m_listenPort << ":" << m_socket.errorString()
                             << "- still sending beacons";
    }
    m_timer.start(kBeaconMs);
    sendBeacon();
    return ok;
}

void Discovery::setName(const QString &name)
{
    if (m_name == name)
        return;
    m_name = name;
    if (m_timer.isActive())
        sendBeacon();
}

void Discovery::setPetState(bool petAway, const QStringList &guests, bool open)
{
    if (m_petAway == petAway && m_guests == guests && m_open == open)
        return;
    m_petAway = petAway;
    m_guests = guests;
    m_open = open;
    if (m_timer.isActive())
        sendBeacon(); // let others update their menus right away
}

void Discovery::setGroupState(const QString &id, const QString &name, int size, const QString &digest)
{
    if (m_groupId == id && m_groupName == name && m_groupSize == size && m_groupDigest == digest)
        return;
    m_groupId = id;
    m_groupName = name;
    m_groupSize = size;
    m_groupDigest = digest;
    if (m_timer.isActive())
        sendBeacon();
}

bool Discovery::findAny(const QString &id, PeerInfo *out) const
{
    const auto it = m_peers.constFind(id);
    if (it == m_peers.constEnd())
        return false;
    if (out) {
        *out = *it;
        out->paired = isPaired(id);
    }
    return true;
}

QList<PeerInfo> Discovery::peers(bool includeUnpaired) const
{
    QList<PeerInfo> list;
    for (PeerInfo peer : m_peers) {
        peer.paired = isPaired(peer.id);
        if (peer.paired || includeUnpaired)
            list << peer;
    }
    std::sort(list.begin(), list.end(),
              [](const PeerInfo &a, const PeerInfo &b) { return a.name < b.name; });
    return list;
}

bool Discovery::find(const QString &id, PeerInfo *out) const
{
    const auto it = m_peers.constFind(id);
    if (it == m_peers.constEnd() || !isPaired(id))
        return false;
    if (out) {
        *out = *it;
        out->paired = true;
    }
    return true;
}

void Discovery::sayGoodbye()
{
    if (!m_timer.isActive())
        return;
    m_timer.stop();
    sendBeacon(true);
    m_socket.flush();
}

void Discovery::sendBeacon(bool goodbye)
{
    QJsonObject beacon{
        {"app", "lanpet"}, {"v", 2}, {"id", m_id}, {"name", m_name},
        {"port", int(m_tcpPort)},
        {"petAway", m_petAway}, {"guests", QJsonArray::fromStringList(m_guests)}, {"open", m_open},
        {"t", double(TestClock::nowSecs())}, {"tz", TestClock::utcOffsetSecs()},
        {"gid", m_groupId}, {"gname", m_groupName}, {"gsize", m_groupSize}, {"gd", m_groupDigest},
    };
    if (goodbye)
        beacon.insert("bye", true);
    const QByteArray data = QJsonDocument(beacon).toJson(QJsonDocument::Compact);

    for (quint16 port : qAsConst(m_beaconPorts)) {
        m_socket.writeDatagram(data, group(), port);
        if (m_beaconLoopback)
            m_socket.writeDatagram(data, QHostAddress::LocalHost, port);
    }
    const auto interfaces = QNetworkInterface::allInterfaces();
    for (const QNetworkInterface &iface : interfaces) {
        const auto flags = iface.flags();
        if (!(flags & QNetworkInterface::IsUp) || !(flags & QNetworkInterface::IsRunning)
            || !(flags & QNetworkInterface::CanBroadcast) || (flags & QNetworkInterface::IsLoopBack))
            continue;
        const auto entries = iface.addressEntries();
        for (const QNetworkAddressEntry &entry : entries) {
            if (entry.ip().protocol() == QAbstractSocket::IPv4Protocol && !entry.broadcast().isNull())
                for (quint16 port : qAsConst(m_beaconPorts))
                    m_socket.writeDatagram(data, entry.broadcast(), port);
        }
    }
}

void Discovery::readPending()
{
    while (m_socket.hasPendingDatagrams()) {
        const QNetworkDatagram datagram = m_socket.receiveDatagram(4096);
        const QJsonObject o = QJsonDocument::fromJson(datagram.data()).object();
        if (o.value("app").toString() != "lanpet" || o.value("v").toInt() < 2)
            continue; // (before 0.11 there was one pet for all: the two cannot work together)
        const QString id = o.value("id").toString();
        if (id.isEmpty() || id == m_id)
            continue;
        if (o.value("bye").toBool()) {
            const auto gone = m_peers.find(id);
            if (gone != m_peers.end()) {
                qInfo().noquote() << gone->name << "went offline";
                const PeerInfo last = *gone;
                m_peers.erase(gone);
                emit peerLost(last);
                emit peersChanged();
            }
            continue;
        }

        PeerInfo peer;
        peer.id = id;
        peer.name = o.value("name").toString(id.left(6));
        peer.address = datagram.senderAddress();
        bool isV4 = false;
        const quint32 v4 = peer.address.toIPv4Address(&isV4);
        if (isV4)
            peer.address = QHostAddress(v4); // strip ::ffff: mapping
        peer.port = quint16(o.value("port").toInt());
        peer.petAway = o.value("petAway").toBool();
        for (const QJsonValue &g : o.value("guests").toArray())
            peer.guests << g.toString();
        peer.open = o.value("open").toBool();
        peer.groupId = o.value("gid").toString();
        peer.groupName = o.value("gname").toString();
        peer.groupSize = o.value("gsize").toInt();
        peer.groupDigest = o.value("gd").toString();
        peer.lastSeen = QDateTime::currentMSecsSinceEpoch();
        if (o.contains("t")) {
            peer.hasClock = true;
            peer.clockAhead = qint64(o.value("t").toDouble()) - TestClock::nowSecs();
            peer.utcOffset = o.value("tz").toInt();
        }
        if (peer.hasClock && qAbs(peer.clockAhead) > kSkewLogSecs) {
            if (!m_skewWarned.contains(id)) { // (once per computer: diagnosis only)
                m_skewWarned.insert(id);
                qInfo().noquote() << "clock of" << peer.name << "is about" << spanText(peer.clockAhead)
                                  << (peer.clockAhead > 0 ? "ahead of ours" : "behind ours") << "| its time zone"
                                  << utcText(peer.utcOffset) << "ours" << utcText(TestClock::utcOffsetSecs())
                                  << "| messages to it carry its time";
            }
        } else if (peer.hasClock && qAbs(peer.clockAhead) < kSkewLogSecs / 2) {
            m_skewWarned.remove(id);
        }

        auto it = m_peers.find(id);
        if (it == m_peers.end()) {
            m_peers.insert(id, peer);
            // (if this first address is a TUN one, the next beacon via the LAN replaces it)
            qInfo().noquote() << "discovered" << peer.name << "at" << peer.hostPort();
            emit peerAppeared(peer);
            emit peersChanged();
        } else {
            // The same beacon can arrive via several interfaces. Proxy/VPN TUN adapters
            // (Clash/Mihomo use 198.18.0.0/15) are not a usable LAN path: keep the real one.
            const auto tun = QHostAddress::parseSubnet(QStringLiteral("198.18.0.0/15"));
            if (peer.address.isInSubnet(tun) && !it->address.isInSubnet(tun))
                peer.address = it->address;
            // Same-machine tests behind a mirrored VM: only the loopback path really works.
            if (m_beaconLoopback && it->address.isLoopback() && !peer.address.isLoopback())
                peer.address = it->address;
            const bool changed = it->name != peer.name || it->port != peer.port || it->petAway != peer.petAway
                                 || it->guests != peer.guests || it->open != peer.open
                                 || it->groupId != peer.groupId || it->groupName != peer.groupName
                                 || it->groupSize != peer.groupSize || it->groupDigest != peer.groupDigest;
            *it = peer;
            if (changed)
                emit peersChanged();
        }
    }
}

void Discovery::expire()
{
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    QList<PeerInfo> lost;
    for (auto it = m_peers.begin(); it != m_peers.end();) {
        if (now - it->lastSeen > kExpireMs) {
            qInfo().noquote() << "lost" << it->name;
            lost << *it;
            it = m_peers.erase(it);
        } else {
            ++it;
        }
    }
    for (const PeerInfo &peer : qAsConst(lost))
        emit peerLost(peer);
    if (!lost.isEmpty())
        emit peersChanged();
}
