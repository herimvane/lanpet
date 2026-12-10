#include "Yard.h"
#include "Play.h"
#include "Discovery.h"
#include "PeerLink.h"
#include "PetPacks.h"
#include "PetSync.h"
#include "SpriteKitten.h"

#include <QRandomGenerator>
#include <QDateTime>
#include <QDebug>

namespace {
qint64 now()
{
    return QDateTime::currentMSecsSinceEpoch();
}
const qint64 kLostAfterMs = 12000;   // own pet: no computer lists it this long -> it comes home
const qint64 kInviteValidMs = 180000;
const qint64 kTasksGiveUpMs = 180000;
} // namespace

Yard::Yard(const PetConfig &ownConfig, PeerLink *link, Discovery *discovery, PetSync *sync, FindPack findPack,
           std::function<void()> rescanPacks, int petSize, qreal dpr, QObject *parent)
    : QObject(parent)
    , m_config(ownConfig)
    , m_link(link)
    , m_discovery(discovery)
    , m_sync(sync)
    , m_findPack(std::move(findPack))
    , m_rescan(std::move(rescanPacks))
    , m_petSize(petSize)
    , m_dpr(dpr)
{
    PetConfig own = ownConfig;
    own.guest = false;
    own.ownerId = discovery->id();
    own.ownerName = ownConfig.name;
    m_config = own;
    m_own.reset(new PetWidget(own, link, discovery));
    wire(m_own.get());
    m_play = new Play([this] { return m_own.get(); }, [this] { return guests(); }, own.demo, this);

    connect(m_discovery, &Discovery::peerLost, this, &Yard::onPeerLost);
    connect(&m_watch, &QTimer::timeout, this, &Yard::watch);
    m_watch.start(1000);
    connect(&m_taskTimer, &QTimer::timeout, this, &Yard::pumpTasks);
    connect(m_sync, &PetSync::fetched, this, [this](const QString &id, const QString &hash, const QString &) {
        m_fetching.clear();
        m_rescan();
        m_sprites.remove(id + '/' + hash);
        for (PetWidget *g : guests())
            if (g->packId() == id && g->packHash() == hash) {
                g->setSprites(spritesFor(id, hash, QString()), false);
                qInfo().noquote() << "yard: a guest now wears" << id;
            }
        fetchNext();
    });
    connect(m_sync, &PetSync::failed, this, [this](const QString &id, const QString &, const QString &why) {
        qInfo().noquote() << "yard: could not fetch the looks of a guest:" << id << why;
        m_fetching.clear();
        fetchNext();
    });
    publish();
}

Yard::~Yard()
{
    for (PetWidget *g : guests())
        delete g;
    for (const QPointer<PetWidget> &c : qAsConst(m_clones))
        delete c.data();
}

QList<PetWidget *> Yard::guests() const
{
    QList<PetWidget *> list;
    for (const QPointer<PetWidget> &g : m_guests)
        if (g)
            list << g;
    return list;
}

PetWidget *Yard::guestOf(const QString &ownerId) const
{
    for (PetWidget *g : guests())
        if (g->ownerId() == ownerId)
            return g;
    return nullptr;
}

void Yard::wire(PetWidget *pet)
{
    connect(pet, &PetWidget::notify, this, &Yard::notify);
    if (pet->isClone())
        connect(pet, &PetWidget::noteDelivered, this,
                [this, pet](const QString &fromId, const QString &fromName, const QString &text, const QPoint &near) {
                    emit broadcastShown(m_cloneBid.value(pet), fromId, fromName, text, near);
                });
    else
        connect(pet, &PetWidget::noteDelivered, this, &Yard::noteDelivered);
    connect(pet, &PetWidget::photoDelivered, this, &Yard::photoDelivered);
    connect(pet, &PetWidget::parcelDelivered, this, &Yard::parcelDelivered);
    connect(pet, &PetWidget::pollAsk, this, &Yard::pollAsk);
    connect(pet, &PetWidget::filesDropped, this, &Yard::filesDropped);
    if (pet == m_own.get()) {
        connect(pet, &PetWidget::hasPetChanged, this, [this] {
            publish();
            emit changed();
            pumpTasks();
        });
        connect(pet, &PetWidget::noteRequested, this, [this](const QString &peerId, const QString &text) {
            whenFree([this, peerId, text] { return m_own->sendNote(peerId, text); });
        });
        return;
    }
    // a note written in a visitor's menu (to its owner): this computer's own pet carries it
    connect(pet, &PetWidget::noteRequested, this, [this](const QString &peerId, const QString &text) {
        whenFree([this, peerId, text] { return m_own->sendNote(peerId, text); });
    });
    connect(pet, &PetWidget::packArrived, this,
            [this, pet](const QString &id, const QString &hash, const QString &name, const QString &ownerId) {
                pet->setPack(id, hash, name);
                pet->setSprites(spritesFor(id, hash, ownerId), false);
            });
    if (!pet->isClone())
        connect(pet, &PetWidget::leaving, this, [this, pet] { m_play->guestLeaving(pet); });
    connect(pet, &PetWidget::gone, this, [this, pet] {
        if (pet->isClone()) {
            m_clones.removeAll(pet);
            m_cloneBid.remove(pet);
            pet->deleteLater();
            QTimer::singleShot(600, this, &Yard::nextClone); // a moment before the next one
            return;
        }
        m_guests.removeAll(pet);
        pet->deleteLater();
        publish();
        emit changed();
    });
}

PetWidget *Yard::addGuest(const QString &ownerId, const QString &ownerName, bool clone)
{
    PetConfig c = m_config;
    c.guest = true;
    c.clone = clone;
    c.ownerId = ownerId;
    c.ownerName = ownerName.isEmpty() ? ownerId.left(6) : ownerName;
    c.sprites = spritesFor(PetPacks::defaultId(), QString(), QString()); // until its own looks are known
    auto *g = new PetWidget(c, m_link, m_discovery);
    if (m_pollWait > 0)
        g->setPollWaitSeconds(m_pollWait);
    g->setMenu(m_own->menu());
    g->setWindowWalking(m_ledges);
    wire(g);
    if (clone)
        m_clones << g;
    else
        m_guests << g;
    return g;
}

void Yard::cloneArrives(const QJsonObject &offer, const QString &ownerId, const QString &bid)
{
    m_cloneQueue << QueuedClone{offer, ownerId, bid};
    nextClone();
}

void Yard::nextClone()
{
    m_clones.removeAll(nullptr);
    if (!m_clones.isEmpty() || m_cloneQueue.isEmpty())
        return; // one at a time: the others queue up
    const QueuedClone next = m_cloneQueue.takeFirst();
    QJsonObject offer = next.offer;
    offer.insert("enterFrom", QRandomGenerator::global()->bounded(2) ? "left" : "right");
    PetWidget *c = addGuest(next.ownerId, offer.value("ownerName").toString(), true);
    m_cloneBid.insert(c, next.bid);
    const QJsonObject reply = c->acceptOffer(offer, next.ownerId);
    if (reply.value("type").toString() != "accept") {
        m_clones.removeAll(c);
        m_cloneBid.remove(c);
        c->deleteLater();
        QTimer::singleShot(0, this, &Yard::nextClone);
        return;
    }
    m_play->cloneArrived(c);
    qInfo().noquote() << "yard: a clone of" << offer.value("ownerName").toString() << "came in"
                      << (next.bid.isEmpty() ? "with a question" : "with a broadcast") << "|" << m_cloneQueue.size()
                      << "waiting";
}

void Yard::sendOffClones(int count)
{
    if (!m_own->hasPet() || count <= 0)
        return;
    m_own->react(QStringLiteral("分身术～"));
    const QPointF from = m_own->position();
    for (int i = 0; i < qMin(count, 3); ++i) {
        PetConfig c = m_config;
        c.guest = true;
        c.clone = true;
        c.ownerId = m_discovery->id();
        c.ownerName = m_config.name;
        auto *g = new PetWidget(c, m_link, m_discovery);
        g->setPack(m_own->packId(), m_own->packHash(), QString());
        connect(g, &PetWidget::gone, g, &QObject::deleteLater);
        const int dir = i % 2 ? -1 : 1;
        QTimer::singleShot(150 * i, g, [g, from, dir, i] { g->runOff(from + QPointF(dir * 12 * (i + 1), 0), dir); });
    }
    qInfo().noquote() << "yard: sent off" << qMin(count, 3) << "clone(s)";
}

void Yard::playScene(const QString &scene)
{
    m_play->force(scene);
}

bool Yard::askHere(const QJsonObject &poll)
{
    if (!m_own->hasPet() || !m_own->canCarry())
        return false;
    m_own->askPoll(poll);
    return true;
}

bool Yard::handles(const QString &type) const
{
    return type == "offer" || type == "recall" || type == "invite" || type == "set-pack" || type == "ping";
}

QJsonObject Yard::handle(const QJsonObject &message, const QString &senderId)
{
    const QString type = message.value("type").toString();
    const QString myName = m_config.name;
    auto reject = [&myName](const QString &reason) {
        return QJsonObject{{"type", "reject"}, {"from", myName}, {"reason", reason}};
    };

    if (type == "ping")
        return {{"type", "pong"}, {"from", myName}, {"petAway", m_own->isAway()}};

    if (type == "offer") {
        // Pets may come from a computer other than their owner's (a question asked round).
        const QString ownerId = message.value("ownerId").toString(senderId);
        const QString purpose = message.value("purpose").toString("visit");
        if (ownerId == m_discovery->id()) // the own pet coming home
            return m_own->acceptOffer(message, senderId);
        if (guestOf(ownerId))
            return reject(QStringLiteral("already here"));
        const bool invited = m_invited.contains(ownerId) && now() - m_invited.value(ownerId) < kInviteValidMs;
        if (purpose == "visit" && !takingVisitors() && !(invited && m_guests.size() < kMaxGuests)) {
            qInfo().noquote() << "yard: turned a visitor away:" << message.value("ownerName").toString()
                              << (m_closed ? "(谢绝来访)" : "(full)");
            return reject(m_closed ? QStringLiteral("not taking visitors") : QStringLiteral("full"));
        }
        if (m_guests.size() >= 2 * kMaxGuests)
            return reject(QStringLiteral("full"));
        PetWidget *g = addGuest(ownerId, message.value("ownerName").toString());
        const QJsonObject reply = g->acceptOffer(message, senderId);
        if (reply.value("type").toString() != "accept") {
            m_guests.removeAll(g);
            g->deleteLater();
            return reply;
        }
        m_invited.remove(ownerId);
        m_play->guestArrived(g);
        publish();
        emit changed();
        return reply;
    }

    if (type == "recall") { // only the owner itself can call its pet back
        PetWidget *g = guestOf(senderId);
        if (!g)
            return reject(QStringLiteral("not here"));
        g->goHome();
        return {{"type", "ok"}, {"from", myName}};
    }

    if (type == "invite") {
        if (m_own->isAway())
            return reject(QStringLiteral("我的宠物正在别人家做客"));
        if (!m_own->canCarry())
            return reject(QStringLiteral("我的宠物正忙着"));
        if (!m_own->visit(senderId))
            return reject(QStringLiteral("我的宠物正忙着"));
        return {{"type", "ok"}, {"from", myName}};
    }

    if (type == "set-pack") { // the owner chose other looks while its pet is here
        PetWidget *g = guestOf(senderId);
        if (!g)
            return reject(QStringLiteral("not here"));
        const QString id = message.value("id").toString(), hash = message.value("hash").toString();
        g->setPack(id, hash, message.value("name").toString(id));
        g->setSprites(spritesFor(id, hash, senderId), true);
        return {{"type", "ok"}, {"from", myName}};
    }

    return reject(QStringLiteral("unknown type"));
}

void Yard::publish()
{
    QStringList ids;
    for (PetWidget *g : guests())
        ids << g->ownerId();
    m_discovery->setPetState(m_own->isAway(), ids, takingVisitors());
}

void Yard::watch()
{
    const qint64 t = now();
    // Own pet out visiting: which computer has it now (it may have moved on, asking a question)?
    if (m_own->isAway()) {
        if (m_awaySinceMs == 0)
            m_awaySinceMs = t;
        const QList<PeerInfo> peers = m_discovery->peers();
        for (const PeerInfo &peer : peers)
            if (peer.guests.contains(m_discovery->id())) {
                if (m_awayAt != peer.id)
                    emit changed();
                m_awayAt = peer.id;
                m_awaySeenMs = t;
            }
        if (t - qMax(m_awaySinceMs, m_awaySeenMs) > kLostAfterMs) {
            qInfo().noquote() << "yard: no computer has the pet any more, it comes home";
            m_own->comeHome(QStringLiteral("我回来啦～"));
        }
    } else if (m_awaySinceMs) {
        m_awaySinceMs = m_awaySeenMs = 0;
        m_awayAt.clear();
        emit changed();
    }
    // Guests whose owner went away, or has the pet at home again (it came back by itself).
    for (PetWidget *g : guests()) {
        if (!g->hasPet())
            continue;
        const qint64 age = t - g->arrivedMs();
        PeerInfo owner;
        if (!m_discovery->find(g->ownerId(), &owner)) {
            if (age > 4000)
                g->vanish(QStringLiteral("owner offline"));
        } else if (!owner.petAway && age > 10000) {
            g->vanish(QStringLiteral("owner has it at home"));
        }
    }
    if (!m_tasks.isEmpty())
        pumpTasks();
}

void Yard::onPeerLost(const PeerInfo &peer)
{
    if (m_own->isAway() && peer.id == m_awayAt) {
        qInfo().noquote() << "yard: the pet was visiting" << peer.name << "which went away: it comes home";
        m_own->comeHome(QStringLiteral("「%1」那边断线了，我跑回来啦").arg(peer.name));
        emit notify(QStringLiteral("「%1」断线了，你的宠物回家了。").arg(peer.name));
    }
    if (PetWidget *g = guestOf(peer.id))
        g->vanish(QStringLiteral("owner offline"));
}

// ---------------------------------------------------------------------------
// Errands with the own pet

void Yard::whenFree(const std::function<bool()> &task)
{
    if (m_tasks.isEmpty())
        m_tasksSinceMs = now();
    m_tasks << task;
    if (m_own->isAway())
        recall();
    pumpTasks();
    if (!m_tasks.isEmpty() && !m_taskTimer.isActive())
        m_taskTimer.start(500);
}

void Yard::pumpTasks()
{
    while (!m_tasks.isEmpty() && m_own->canCarry()) {
        const std::function<bool()> task = m_tasks.takeFirst();
        task();
        m_tasksSinceMs = now();
    }
    if (m_tasks.isEmpty()) {
        m_taskTimer.stop();
        return;
    }
    if (now() - m_tasksSinceMs > kTasksGiveUpMs) {
        m_tasks.clear();
        m_taskTimer.stop();
        emit notify(QStringLiteral("宠物一直没空，刚才的事没办成，请再试一次。"));
    }
}

void Yard::recall()
{
    if (!m_own->isAway())
        return;
    PeerInfo host;
    if (m_awayAt.isEmpty() || !m_discovery->find(m_awayAt, &host)) {
        m_own->comeHome(QStringLiteral("我回来啦～"));
        return;
    }
    const QString name = host.name;
    QPointer<Yard> self(this);
    m_link->request(host.hostPort(), host.id, QJsonObject{{"type", "recall"}, {"from", m_config.name}}, 5000,
                    [self, name](bool ok, const QJsonObject &r) {
                        if (!self)
                            return;
                        if (ok && r.value("type").toString() == "ok") {
                            qInfo().noquote() << "yard: called the pet home from" << name;
                            return;
                        }
                        self->m_own->comeHome(QStringLiteral("我回来啦～")); // that computer doesn't have it
                    });
}

void Yard::invite(const QString &peerId)
{
    PeerInfo peer;
    if (!m_discovery->find(peerId, &peer))
        return;
    m_invited.insert(peerId, now());
    const QString name = peer.name;
    QPointer<Yard> self(this);
    m_link->request(peer.hostPort(), peer.id, QJsonObject{{"type", "invite"}, {"from", m_config.name}}, 5000,
                    [self, name](bool ok, const QJsonObject &r) {
                        if (!self)
                            return;
                        if (ok && r.value("type").toString() == "ok")
                            emit self->notify(QStringLiteral("%1 的宠物这就过来～").arg(name));
                        else {
                            const QString why = ok ? r.value("reason").toString() : QStringLiteral("没有应答");
                            qInfo().noquote() << "yard: invite refused by" << name << ":" << why;
                            emit self->notify(QStringLiteral("%1 的宠物来不了：%2").arg(name, why));
                        }
                    });
    qInfo().noquote() << "yard: invited the pet of" << name;
}

void Yard::setClosed(bool closed)
{
    m_closed = closed;
    publish();
    emit changed();
}

// ---------------------------------------------------------------------------

void Yard::setWindowWalking(bool on)
{
    m_ledges = on;
    m_own->setWindowWalking(on);
    for (PetWidget *g : guests())
        g->setWindowWalking(on);
}

void Yard::setComputerName(const QString &name)
{
    m_config.name = name;
    m_config.ownerName = name;
    m_own->setComputerName(name);
    for (PetWidget *g : guests())
        g->setComputerName(name);
}

void Yard::ownPackChanged(const QString &id, const QString &hash, const QString &name)
{
    PeerInfo host;
    if (!m_own->isAway() || m_awayAt.isEmpty() || !m_discovery->find(m_awayAt, &host))
        return;
    m_link->request(host.hostPort(), host.id,
                    QJsonObject{{"type", "set-pack"}, {"id", id}, {"hash", hash}, {"name", name}}, 8000,
                    [](bool, const QJsonObject &) {});
}

bool Yard::pollAnswered(const QString &pollId, int choice)
{
    if (m_own->pollAnswered(pollId, choice))
        return true;
    for (PetWidget *g : guests())
        if (g->pollAnswered(pollId, choice))
            return true;
    for (const QPointer<PetWidget> &c : qAsConst(m_clones))
        if (c && c->pollAnswered(pollId, choice))
            return true;
    return false;
}

void Yard::react(const QString &bubble)
{
    if (m_own->hasPet())
        m_own->react(bubble);
}

void Yard::showStatus(const QString &text, int frames, double progress)
{
    if (m_own->hasPet()) {
        m_own->showStatus(text, frames, progress);
        return;
    }
    const QList<PetWidget *> list = guests();
    if (!list.isEmpty())
        list.first()->showStatus(text, frames, progress);
}

QString Yard::statusText() const
{
    QString own = QStringLiteral("在家");
    if (m_own->isAway()) {
        PeerInfo host;
        own = !m_awayAt.isEmpty() && m_discovery->find(m_awayAt, &host) ? QStringLiteral("在 %1 那里做客").arg(host.name)
                                                                          : QStringLiteral("出门了");
    }
    QStringList visitors;
    for (PetWidget *g : guests())
        visitors << g->petLabel();
    QString text = QStringLiteral("宠物：%1").arg(own);
    if (!visitors.isEmpty())
        text += QStringLiteral("\n来做客的：%1").arg(visitors.join(QStringLiteral("、")));
    if (m_closed)
        text += QStringLiteral("\n谢绝来访中");
    return text;
}

// ---------------------------------------------------------------------------
// Looks of the guests

const SpriteKitten *Yard::spritesFor(const QString &id, const QString &hash, const QString &ownerId)
{
    const QString key = id + '/' + hash;
    if (m_sprites.contains(key))
        return m_sprites.value(key).get();
    const PetPack *p = m_findPack(id, hash);
    if (!p) {
        m_rescan();
        p = m_findPack(id, hash);
    }
    if (p && p->usable()) {
        auto art = std::make_shared<SpriteKitten>();
        if (art->load(p->dir, m_petSize, m_dpr)) {
            m_sprites.insert(key, art);
            return art.get();
        }
    }
    if (!ownerId.isEmpty() && !hash.isEmpty()) { // not here: its owner has it; meanwhile the default looks
        bool queued = m_fetching == key;
        for (const auto &q : qAsConst(m_fetchQueue))
            queued = queued || q.first == key;
        if (!queued) {
            m_fetchQueue << qMakePair(key, ownerId);
            fetchNext();
        }
    }
    if (id == PetPacks::defaultId() && hash.isEmpty())
        return nullptr; // no packs at all: the code-drawn kitten
    return spritesFor(PetPacks::defaultId(), QString(), QString());
}

void Yard::fetchNext()
{
    if (!m_fetching.isEmpty() || m_fetchQueue.isEmpty())
        return;
    const QPair<QString, QString> next = m_fetchQueue.takeFirst();
    m_fetching = next.first;
    const int slash = next.first.indexOf('/');
    qInfo().noquote() << "yard: fetching the looks of a guest:" << next.first.left(slash);
    m_sync->fetch(next.first.left(slash), next.first.mid(slash + 1), next.second);
}

void Yard::setPollWaitSeconds(int seconds)
{
    m_pollWait = seconds;
    m_own->setPollWaitSeconds(seconds);
    for (PetWidget *g : guests())
        g->setPollWaitSeconds(seconds);
}
