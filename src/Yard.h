#pragma once

#include "PetWidget.h"

#include <QHash>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QPointer>
#include <QSet>
#include <QTimer>

#include <functional>
#include <memory>

class Discovery;
class Play;
class PeerLink;
class PetSync;
class SpriteKitten;
struct PeerInfo;
struct PetPack;

// All the pets on this computer: its own pet, and pets visiting from other computers
// (at most kMaxGuests at a time). Every computer has a pet of its own; it goes visiting the
// computers this one trusts and comes home after a while.
//
// Messages (over the encrypted PeerLink, within the group):
//   offer    { ownerId, ownerName, purpose: visit | errand | home, pack, note, parcel, poll, ... }
//            a pet at the screen edge asks to come in. "home": its owner takes it back.
//   recall   from an owner: its pet visiting here walks home now
//   invite   "come and play": the own pet goes visiting the computer that asked
//   set-pack from an owner: its pet visiting here changes its looks
//   ping
//
// What the others learn from the beacon (Discovery::setPetState): is the own pet out, whose
// pets are visiting here, and does this computer take visitors now.
//
// Clones ("分身"): a computer that broadcasts or asks everyone sends a clone of its pet to
// each computer at once (see Broadcast, Polls). A clone walks in, delivers, and fades away;
// it is not a visitor (not listed, not limited by "谢绝来访"). One arriving clone is on screen
// at a time, the others wait their turn.
//
// One pet, one place: the owner watches the beacons. If the computer its pet visits goes
// offline, or no longer lists it, the pet comes home. A guest whose owner is offline, or
// whose owner has it at home again, vanishes here.
class Yard : public QObject
{
    Q_OBJECT
public:
    using FindPack = std::function<const PetPack *(const QString &id, const QString &hash)>;

    static const int kMaxGuests = 3;

    Yard(const PetConfig &ownConfig, PeerLink *link, Discovery *discovery, PetSync *sync, FindPack findPack,
         std::function<void()> rescanPacks, int petSize, qreal dpr, QObject *parent = nullptr);
    ~Yard() override;

    PetWidget &own() { return *m_own; }
    QList<PetWidget *> guests() const;

    bool handles(const QString &type) const;
    QJsonObject handle(const QJsonObject &message, const QString &senderId);

    // Run an errand with the own pet as soon as it is home and free (calls it home if it is
    // out visiting). `task` returns false if the pet could not take it after all.
    void whenFree(const std::function<bool()> &task);
    void recall();                       // own pet: come home now
    void invite(const QString &peerId);  // ask that computer's pet over
    bool takingVisitors() const { return !m_closed && m_guests.size() < kMaxGuests; }
    void setClosed(bool closed);         // "谢绝来访"
    bool closed() const { return m_closed; }
    QString awayAt() const { return m_awayAt; } // own pet visiting this computer (id), or empty

    void setWindowWalking(bool on);
    void setPollWaitSeconds(int seconds);
    void setComputerName(const QString &name);
    void ownPackChanged(const QString &id, const QString &hash, const QString &name); // tell the host if away
    bool pollAnswered(const QString &pollId, int choice);
    // A clone of another computer's pet brings a broadcast (bid) or a question (offer.poll).
    void cloneArrives(const QJsonObject &offer, const QString &ownerId, const QString &bid);
    void sendOffClones(int count);           // the own pet splits; the clones run off (looks only)
    bool askHere(const QJsonObject &poll);  // the own pet asks; false if it is not here or busy
    void playScene(const QString &scene);   // tests: the pets here play this scene (see Play)
    void react(const QString &bubble);
    void showStatus(const QString &text, int frames, double progress = -1);
    QString statusText() const; // for the tray: where the own pet is, who is visiting

signals:
    void changed(); // own pet out/home, guests came or left
    void notify(const QString &message);
    void noteDelivered(const QString &fromId, const QString &fromName, const QString &text, const QPoint &near);
    void photoDelivered(const QString &fromId, const QString &fromName, const QString &caption,
                        const QJsonObject &photo, const QPoint &near);
    void parcelDelivered(const QString &fromId, const QString &fromName, const QJsonObject &parcel);
    void pollAsk(const QJsonObject &poll, const QPoint &near);
    // a clone stuck a broadcast on the screen
    void broadcastShown(const QString &bid, const QString &fromId, const QString &fromName, const QString &text,
                        const QPoint &near);
    void filesDropped(const QStringList &paths, const QString &toPeerId);

private:
    PetWidget *guestOf(const QString &ownerId) const;
    PetWidget *addGuest(const QString &ownerId, const QString &ownerName, bool clone = false);
    void nextClone();
    void wire(PetWidget *pet);
    void publish();
    void watch();
    void onPeerLost(const PeerInfo &peer);
    void pumpTasks();
    const SpriteKitten *spritesFor(const QString &id, const QString &hash, const QString &ownerId);
    void fetchNext();

    PetConfig m_config;
    PeerLink *m_link;
    Discovery *m_discovery;
    PetSync *m_sync;
    FindPack m_findPack;
    std::function<void()> m_rescan;
    int m_petSize;
    int m_pollWait = 0; // 0: the default
    qreal m_dpr;
    std::unique_ptr<PetWidget> m_own;
    QList<QPointer<PetWidget>> m_guests;
    QList<QPointer<PetWidget>> m_clones; // arriving clones (on screen or waiting their turn)
    struct QueuedClone
    {
        QJsonObject offer;
        QString ownerId;
        QString bid;
    };
    QList<QueuedClone> m_cloneQueue;
    QHash<PetWidget *, QString> m_cloneBid;
    Play *m_play = nullptr; // the pets here playing together
    bool m_closed = false;
    bool m_ledges = false;

    // own pet away: where (as far as the beacons tell), and since when
    QString m_awayAt;
    qint64 m_awaySinceMs = 0;
    qint64 m_awaySeenMs = 0;
    QHash<QString, qint64> m_invited; // computers we asked over (they may come even if closed)

    QList<std::function<bool()>> m_tasks;
    qint64 m_tasksSinceMs = 0;
    QTimer m_taskTimer;
    QTimer m_watch;

    QHash<QString, std::shared_ptr<SpriteKitten>> m_sprites; // "id/hash" -> art for guests
    QList<QPair<QString, QString>> m_fetchQueue;             // (id/hash, owner id)
    QString m_fetching;
};
