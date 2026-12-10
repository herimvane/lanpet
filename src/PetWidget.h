#pragma once

#include "Kitten.h"
#include "Ledges.h"

#include <QColor>
#include <QJsonObject>
#include <QPair>
#include <QPointF>
#include <QRect>
#include <QTimer>
#include <QWidget>

#include <functional>

class Discovery;
struct PeerInfo;
class PeerLink;
class SpriteKitten;
class QAction;
class QMenu;

struct PetConfig
{
    QString name;      // this computer's name, shown on the pet's tag
    QColor color;      // colour of a pet spawned on this computer
    bool demo = false; // fast walking, visits at every screen edge (tests)
    const SpriteKitten *sprites = nullptr; // image art; null = code-drawn kitten
    bool traceActions = false;             // log every action change (tests)
    double visitSeconds = 0;               // tests: how long guests stay here (0: as usual)
    // whose pet this is: this computer's own pet, or a guest visiting from another one
    bool guest = false;
    QString ownerId;   // the computer the pet belongs to (this one for the own pet)
    QString ownerName;
    // a clone ("分身"): delivers one thing (a broadcast, a question) and is gone, no walking home
    bool clone = false;
};

// A transparent, always-on-top window that carries one pet around the desktop.
// Every computer has a pet of its own; it goes visiting the computers this one trusts
// (and runs errands: notes, files, questions), then comes home. Pets visiting from other
// computers are guests here (see Yard, which owns all the pets on this computer).
// To move to another computer the pet walks to a screen edge and "knocks"; if that
// computer takes it, it walks out here and in there, otherwise it turns back.
class PetWidget : public QWidget
{
    Q_OBJECT
public:
    PetWidget(const PetConfig &config, PeerLink *link, Discovery *discovery, QWidget *parent = nullptr);

    QMenu *menu() const { return m_menu; }
    void setMenu(QMenu *menu) { m_menu = menu; } // guests show the app's menu
    bool hasPet() const;  // the pet is on this screen
    bool isGuest() const { return m_cfg.guest; }
    bool isClone() const { return m_cfg.clone; }
    QString ownerId() const { return m_cfg.ownerId; }
    QString ownerName() const { return m_cfg.ownerName; }
    QString petLabel() const;           // "豆包", or "小李家的豆包" for a guest
    bool isAway() const;                // own pet: visiting another computer
    qint64 arrivedMs() const { return m_petSinceMs; }
    QPointF position() const { return m_pos; } // feet, screen coordinates

    void spawnHere();
    void comeHome(const QString &line); // own pet away: it shows up at home again
    bool visit(const QString &peerId);  // own pet: go and visit that computer (false: busy)
    void goHome();                      // guest: walk back to its own computer now
    void vanish(const QString &why);    // guest: gone without walking out (owner offline...)
    QJsonObject acceptOffer(const QJsonObject &message, const QString &senderId);
    bool sendNote(QString peerId, const QString &text); // empty peerId: any computer in the group
    // A screenshot as a note (see Snapshot): `photo` from Snapshot::encode. Older versions get
    // only the note's text, which says a photo came along.
    bool sendPhoto(QString peerId, const QJsonObject &photo, const QString &caption);
    bool carryParcel(const QJsonObject &parcel, const QString &peerId); // files, see FileTransfer
    bool canCarry() const;
    // "问大家" (see Polls): show the question card here and wait a while for the answer.
    // Clones bring the question to the other computers; the asking computer's own pet asks too.
    void askPoll(const QJsonObject &poll);
    bool pollAnswered(const QString &pollId, int choice); // false: the pet is no longer waiting here
    void poof();               // clone: done, fades away where it stands

    // Playing with the other pets on this screen (see Play, which directs a scene step by step).
    enum class Effect { None, Hearts, Sparkles, Question, Clap };
    bool canPlay() const;                  // free: on the floor, no errand, nobody holding or petting it
    bool playing() const { return m_playing; }
    void playBegin();                      // stop wandering: the director moves it now
    void playEnd(int dir);                 // back to its own life, walking off that way
    void playWalkTo(double x, double speedFactor = 1.0); // walk (faster than 1: run) to x, then sit
    bool playArrived() const;              // reached the spot of the last playWalkTo
    void playFace(int dir) { m_dir = dir < 0 ? -1 : 1; }
    void playDo(KittenAction action, double seconds); // an action on the spot for a while
    void playSay(const QString &text, int frames) { say(text, frames); }
    void playEffect(Effect effect, double seconds);  // drawn above the head
    // drawn at a point, in pixels from the feet (e.g. where two noses or paws meet)
    void playEffectAt(Effect effect, double seconds, const QPointF &fromFeet);
    // "nose" / "paw": where it touches another pet, from the feet, facing right (see SpriteKitten::anchor)
    QPointF contactPoint(const QString &point) const;
    int facing() const { return m_dir; }
    double bodyHalfWidth() const { return m_half; }
    QString label() const { return petLabel(); }
    // the pet's own name (小橘, 绒栗...), for wording like "交给绒栗"; "宠物" if it has none
    QString petName() const
    {
        const QString n = m_packName.isEmpty() ? m_petName : m_packName;
        return n.isEmpty() ? QStringLiteral("宠物") : n;
    }
    void runOff(const QPointF &from, int dir); // clone setting off from the own pet (looks only)
    void setPollWaitSeconds(int seconds) { m_pollWait = qMax(3, seconds); }
    void requestQuit();
    // progress 0..1 draws a progress bar in the bubble; -1 for none
    void showStatus(const QString &text, int frames, double progress = -1)
    {
        if (!hasPet())
            return;
        say(text, frames);
        m_bubbleProgress = progress;
    }
    void setComputerName(const QString &name) // the computer this window is on
    {
        m_cfg.name = name;
        if (!m_cfg.guest)
            m_cfg.ownerName = name;
        update();
    }
    // The pet pack changed (the object behind the pointer was reloaded, or a new one is given).
    void setSprites(const SpriteKitten *sprites, bool announce);
    // Which pet pack the pet is wearing; travels with it to the next computer.
    void setPack(const QString &id, const QString &hash, const QString &name)
    {
        m_packId = id;
        m_packHash = hash;
        m_packName = name;
    }
    QString packId() const { return m_packId; }
    QString packHash() const { return m_packHash; }

    void testForceSleep() { startIdle(KittenAction::Sleep, 30); } // tests only
    void react(const QString &bubble); // something arrived: hop and say it, if the kitten is here
    int affection() const { return m_affection; }
    // Stand and walk on the top edges of other programs' windows (see Ledges).
    void setWindowWalking(bool on);
    bool windowWalking() const { return m_ledgesOn; }
    void testDropOnWindow(const QString &title); // tests: drop the pet onto that window

signals:
    void hasPetChanged(bool hasPet);
    void notify(const QString &message);
    // dropped on the pet (or picked in a guest's menu); toPeerId: for that computer ("" = ask)
    void filesDropped(const QStringList &paths, const QString &toPeerId);
    void parcelDelivered(const QString &fromId, const QString &fromName, const QJsonObject &parcel);
    // A note arrived; `near` is just above the kitten's head, in screen coordinates.
    void noteDelivered(const QString &fromId, const QString &fromName, const QString &text, const QPoint &near);
    // The same for a screenshot: `photo` as on the wire (format, data, w, h), `caption` may be empty.
    void photoDelivered(const QString &fromId, const QString &fromName, const QString &caption,
                        const QJsonObject &photo, const QPoint &near);
    // The pet came in wearing this pack (from a computer that has it).
    void packArrived(const QString &id, const QString &hash, const QString &name, const QString &fromId);
    void pollAsk(const QJsonObject &poll, const QPoint &near); // show the question card here
    void gone(); // a guest left this computer (walked home or vanished)
    void leaving(); // a guest sets off home (its host may see it off)
    void playAborted(); // taken out of a scene: picked up, clicked, sent on an errand
    void reminderArrived(const QString &token, const QPoint &near); // near: null when it could not come
    void noteRequested(const QString &peerId, const QString &text); // written in the menu

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void changeEvent(QEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    void enterEvent(QEnterEvent *event) override;
#else
    void enterEvent(QEvent *event) override;
#endif
    void leaveEvent(QEvent *event) override;

private:
    enum class State { Away, Walk, Idle, Knock, Exit, Enter, Drag, Fall, Land };

    void tick();
    void animate();
    bool canReactToHover() const;
    void hoverStart();
    void hoverMove(int x);
    void hoverEnd();
    void purr();
    void startIdle(KittenAction activity, double seconds = 0);
    KittenAction pickActivity() const;
    void setState(State state);
    void onReachEdge();
    void startKnock(const QString &address, const QString &peerId, int dir);
    QString pickVisit();           // a computer that takes visitors now, or empty
    void scheduleLeave(bool errand); // guest: when to walk home again
    void setErrand(const QString &peerId);
    double walkSpeed() const;
    void clearErrand();
    void deliverNote();
    void promptNote(const QString &toPeerId = QString()); // "": ask which computer
    void showGuestMenu(const QPoint &at); // a visitor's own menu: about it and its owner
    void arriveWithReminder();
    QString m_reminderToken, m_reminderLine; // bringing a reminder (see bringReminder)
    bool m_reminderShown = false;
public:
    // A reminder is due: come over to the user (beside the cursor), wave and say `line`, then
    // emit reminderArrived (its card goes next to the pet). false: not now (busy, away).
    bool bringReminder(const QString &token, const QString &line);
    void reminderDone(const QString &token); // its card was closed: back to its own life

    quint64 standingOn() const { return m_onWindow; } // window top it stands on (0: the floor)
    void sendHome();        // a visitor: go home as soon as it is free ("送它回家")
    void noteToOwner(const QString &text) { emit noteRequested(m_cfg.ownerId, text); } // tests
private:
    QString peerName(const QString &id) const;
    // 0 nothing, 1 a note or a question card, 2 a parcel of files (picks the walking sprite)
    int carrying() const
    {
        return !m_parcel.isEmpty() ? 2 : (!m_note.isEmpty() || !m_poll.isEmpty()) ? 1 : 0;
    }
    bool hasArt(const char *name) const;            // is this sprite strip available?
    static bool isFrontSit(KittenAction action);    // drawn sitting, facing the viewer
    void resumeWalking();                           // stand up first if sitting

    void say(const QString &text, int frames); // frames < 0: stays until clicked
    void paintScene(QPainter &p);
    void syncWindow();
    void updateInputMask();
    bool m_compositing = false;        // (X11) a compositor blends the window's soft edges
    qint64 m_compositingCheckedMs = 0;
    QRect desktop() const;
    int groundAt(double x) const;
    int floorAt(double x) const; // bottom of the work area under x
    // window tops
    void refreshLedges();
    void checkFooting();                  // the window under the pet moved, closed or got covered
    void fallOffWindow(const QString &line);
    bool landOnLedge(double prevY);       // while falling: crossed a window top?
    bool tryLeapUp();                     // from the floor onto a window top
    void walkOnLedge();                   // Walk state while standing on a window

    bool m_ledgesOn = false;
    QVector<Ledge> m_ledges;
    quint64 m_onWindow = 0;     // window whose top the pet stands on; 0 = the floor
    Ledge m_ledge;              // that stretch, as last seen
    quint64 m_skipWindow = 0;   // just hopped off this one: don't land on it again at once
    bool m_leaping = false;     // aimed jump onto a window: keep the horizontal speed
    bool m_tumble = false;      // fell off a window: dust itself off after landing
    bool m_ledgeStay = false;   // tests (--test-ledge-drop): never hop down by itself
    int m_ledgeTicks = 0;

    PetConfig m_cfg;
    PeerLink *m_link;
    Discovery *m_discovery;
    QTimer m_timer;
    QMenu *m_menu = nullptr;
    void rideWindow();                    // every frame on a window: move along when it is dragged
    void shiftWithWindow(int dx, int dy); // the window under the pet moved by this much
    int m_shiftY = 0; // drawn this much higher in the window (held near the top of the screen)
    QAction *m_noteAction = nullptr;

    State m_state = State::Away;
    int m_stateFrames = 0;
    int m_idleFrames = 0;
    qint64 m_frame = 0;
    qint64 m_petSinceMs = 0; // when the pet arrived here
    bool m_visiting = false;  // own pet: the knock in progress is a visit
    bool m_goingHome = false; // guest: on its way back to its owner
    qint64 m_leaveAtMs = 0;   // guest: walks home from then on (0: not decided yet)
    QStringList m_recentVisits;

    double m_half = 46; // half the pet's width, for edge checks
    QPointF m_pos; // pet's feet, in global screen coordinates
    int m_dir = 1; // +1 facing right, -1 facing left
    double m_vx = 0;
    double m_vy = 0;

    // animation
    KittenAction m_activity = KittenAction::Sit; // what Idle is doing
    KittenAction m_afterSitDown = KittenAction::Sit; // queued behind a SitDown transition
    double m_afterSitDownSeconds = 0;
    int m_peekFrames = 0; // entering another screen: peek in before walking
    KittenAction m_action = KittenAction::Stand; // what is being drawn
    KittenPose m_pose;
    KittenPose m_fromPose;
    double m_actionT = 0;
    double m_blend = 1;
    double m_time = 0;
    double m_walkPhase = 0;

    QString m_petName;
    QString m_packId, m_packHash, m_packName;
    QColor m_petColor;
    QString m_note;
    QString m_noteFrom;
    QString m_noteFromId;  // computer that wrote the note (for replies)
    QJsonObject m_photo;   // a screenshot going with the note (see Snapshot), with its caption
    QPoint m_headTopGlobal; // where the head was last drawn, for sticking notes above it
    QJsonObject m_parcel;  // files being carried (transfer id, names, sizes)
    QString m_parcelFrom;  // id of the computer the files come from
    QString m_parcelFromName;
    bool m_runningOff = false; // clone leaving the sender's screen
    bool m_playing = false;     // in a scene with another pet (see Play)
    double m_playTargetX = 0;
    bool m_playMoving = false;  // walking to m_playTargetX
    double m_playSpeed = 1;
    Effect m_effect = Effect::None;
    qint64 m_effectUntilMs = 0;
    qint64 m_effectStartMs = 0;
    bool m_effectAtPoint = false;
    QPointF m_effectAt;         // from the feet, when m_effectAtPoint
    void stopPlaying();         // interrupted: leave the scene (emits playAborted)
    bool m_poofing = false;
    QJsonObject m_poll;        // question asked here (see Polls)
    bool m_pollWaiting = false; // the question card is up here; waiting for an answer
    int m_pollGen = 0;
    int m_pollWait = 45;        // seconds to wait at each computer
    QString m_goalId;   // errand target (peer id), empty when wandering

    QString m_bubble;
    int m_bubbleFrames = 0;
    double m_bubbleProgress = -1;
    QRect m_bubbleRect;

    bool m_clickHop = false; // the current jump came from a click: celebrate on landing

    // hovering and petting
    bool m_hovering = false;
    bool m_hoverHold = false; // the current Idle was started because the mouse is over the pet
    bool m_shushed = false;   // already said "shh" to this hover while sleeping
    int m_hoverGen = 0;
    int m_lastHoverX = 0;
    QPoint m_lastLookAt{-100000, -100000}; // cursor position it last stopped to look at
    int m_strokeDir = 0;
    int m_strokeTravel = 0;
    int m_strokes = 0;
    qint64 m_lastStrokeMs = 0;
    int m_affection = 0;
    bool m_pressed = false;
    bool m_dragged = false;
    QPoint m_pressPos;
    QPoint m_lastCursor;
    QPointF m_grabOffset;
};
