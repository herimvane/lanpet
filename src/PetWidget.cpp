#include "PetWidget.h"
#include "Discovery.h"
#include "PeerLink.h"
#include "Snapshot.h"
#include "SpriteKitten.h"
#include "Ux.h"

#include <QAction>
#include <QApplication>
#include <QBitmap>
#include <QContextMenuEvent>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QJsonArray>
#include <QMimeData>
#include <QUrl>
#include <QCursor>
#include <QDateTime>
#include <QDebug>
#include <QFileDialog>
#include <QMenu>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPointer>
#include <QRandomGenerator>
#include <QScreen>

#include <cmath>

#if defined(Q_OS_LINUX)
#include <QtPlatformHeaders/QXcbWindowFunctions>
#endif

namespace {
const int kW = 260;          // window size; the pet stands at the bottom centre
const int kH = 270;          // room above the head for jumps, marks and the speech bubble
const int kFootY = kH - 6;   // y of the pet's feet inside the window
const int kHandoffTimeoutMs = 3000;

double rnd() { return QRandomGenerator::global()->generateDouble(); }
} // namespace

PetWidget::PetWidget(const PetConfig &config, PeerLink *link, Discovery *discovery, QWidget *parent)
    : QWidget(parent, Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool
                          | Qt::NoDropShadowWindowHint)
    , m_cfg(config)
    , m_link(link)
    , m_discovery(discovery)
    , m_petName(QStringLiteral("团子"))
    , m_petColor(config.color)
{
    // On Windows a translucent top-level is a layered window: fully transparent pixels
    // let clicks through to whatever is underneath. Other platforms use updateInputMask().
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_ShowWithoutActivating);
    setFixedSize(kW, kH);
#if defined(Q_OS_LINUX)
    // X11: a Qt::Tool window is a "utility" window, and "显示桌面" (show desktop) hides those
    // with all the others. Docks (panels, the taskbar) stay, and stay above normal windows: the
    // pet is one. Set before the window is first shown.
    if (QGuiApplication::platformName() == QLatin1String("xcb")) {
        winId();
        QXcbWindowFunctions::setWmWindowType(windowHandle(), QXcbWindowFunctions::Dock);
    }
#endif
    if (m_cfg.sprites)
        m_half = m_cfg.sprites->halfWidth();

    if (!m_cfg.guest) { // the app's menu lives with the own pet; guests show it too
        m_menu = new QMenu(this);
        Ux::styleMenu(m_menu);
        m_noteAction = m_menu->addAction(Ux::icon(Ux::Icon::Note), QStringLiteral("送纸条…"));
        connect(m_noteAction, &QAction::triggered, this, [this] { promptNote(); });
        m_menu->addSeparator();
        QAction *quit = m_menu->addAction(Ux::icon(Ux::Icon::Quit), QStringLiteral("退出"));
        connect(quit, &QAction::triggered, this, &PetWidget::requestQuit);
    }
    // (incoming offers are routed here by Yard, which owns all the pets on this computer)
    setAcceptDrops(true);   // drop files on the pet to send them
    setMouseTracking(true); // hover reactions and petting

    m_timer.setTimerType(Qt::PreciseTimer);
    connect(&m_timer, &QTimer::timeout, this, &PetWidget::tick);
    m_timer.start(16);

    setState(State::Away);
}


bool PetWidget::hasPet() const
{
    // During Exit the other computer already has the pet; we only play the walk-out.
    return m_state != State::Away && m_state != State::Exit;
}

// ---------------------------------------------------------------------------
// Behaviour

void PetWidget::tick()
{
    if (m_state == State::Away)
        return;
    ++m_frame;
    ++m_stateFrames;
    if (m_bubbleFrames > 0 && --m_bubbleFrames == 0)
        m_bubble.clear();

    const QRect d = desktop();
    const double leftEdge = d.left();
    const double rightEdge = d.right() + 1;
    auto edgeFor = [&](int dir) { return dir > 0 ? rightEdge : leftEdge; };
    const double speed = walkSpeed();

    // A guest whose visit is over walks home (not while someone is petting it or answering).
    if (m_cfg.guest && m_leaveAtMs > 0 && QDateTime::currentMSecsSinceEpoch() >= m_leaveAtMs && !m_pollWaiting
        && m_goalId.isEmpty() && !m_pressed && !m_playing && (m_state == State::Walk || (m_state == State::Idle && !m_hoverHold))) {
        m_leaveAtMs = 0;
        if (m_cfg.clone)
            poof();
        else
            goHome();
    }

    // Window tops: look often while standing on one (to ride along or fall off), seldom otherwise.
    if (m_ledgesOn && (m_state == State::Walk || m_state == State::Idle || m_state == State::Fall
                       || m_state == State::Land)) {
        if (m_onWindow)
            rideWindow();
        if (++m_ledgeTicks >= (m_onWindow ? 6 : 30)) {
            m_ledgeTicks = 0;
            refreshLedges();
            if (m_onWindow)
                checkFooting();
        }
    }

    switch (m_state) {
    case State::Walk: {
        if (m_playing) {
            if (!m_playMoving) {
                startIdle(KittenAction::Sit, 600);
                break;
            }
            const double step = speed * m_playSpeed;
            const double dx = m_playTargetX - m_pos.x();
            m_dir = dx >= 0 ? 1 : -1;
            if (std::abs(dx) <= step) {
                m_pos.setX(m_playTargetX);
                m_playMoving = false;
                startIdle(KittenAction::Sit, 600);
            } else {
                m_pos.rx() += m_dir * step;
            }
            m_pos.setY(groundAt(m_pos.x()));
            break;
        }
        if (m_onWindow) {
            walkOnLedge();
            break;
        }
        m_pos.rx() += m_dir * speed;
        m_pos.setY(groundAt(m_pos.x()));
        const double limit = edgeFor(m_dir) - m_dir * m_half;
        if ((m_pos.x() - limit) * m_dir >= 0) {
            m_pos.setX(limit);
            onReachEdge();
        } else if (!m_cfg.demo && m_goalId.isEmpty() && !m_runningOff && rnd() < 0.004) {
            startIdle(pickActivity());
        } else if (m_ledgesOn && !m_cfg.demo && m_goalId.isEmpty() && !m_runningOff && rnd() < 0.003) {
            tryLeapUp();
        }
        break;
    }
    case State::Idle:
        if (m_stateFrames >= m_idleFrames) {
            if (m_activity == KittenAction::SitDown) { // now seated: do what it sat down for
                startIdle(m_afterSitDown, m_afterSitDownSeconds);
                break;
            }
            if (m_activity == KittenAction::StandUp) {
                setState(State::Walk);
                break;
            }
            if (m_playing) {
                startIdle(KittenAction::Sit, 600);
                break;
            }
            if (m_activity == KittenAction::StickNote) {
                startIdle(KittenAction::Wave);
                break;
            }
            if (m_activity == KittenAction::Sleep) {
                startIdle(KittenAction::Stretch); // wake up properly
                break;
            }
            if (m_hovering) { // still being looked at / petted: keep sitting with the user
                startIdle(KittenAction::Sit, 600);
                m_hoverHold = true;
                break;
            }
            if (m_activity == KittenAction::Wave && !m_bubble.isEmpty()) {
                startIdle(KittenAction::Sit, 5); // stay while the note is read
                break;
            }
            if (m_goalId.isEmpty() && rnd() < 0.5)
                m_dir = -m_dir;
            resumeWalking();
        }
        break;
    case State::Knock: {
        // Lean out until half the body is past the edge, then wait for the answer.
        const double target = edgeFor(m_dir);
        if ((target - m_pos.x()) * m_dir > 0)
            m_pos.rx() += m_dir * speed * 0.5;
        break;
    }
    case State::Exit:
        m_pos.rx() += m_dir * speed;
        if ((m_pos.x() - (edgeFor(m_dir) + m_dir * m_half * 2)) * m_dir >= 0) {
            qInfo().noquote() << (m_cfg.guest ? "guest has left this screen:" : "pet has left this screen") << m_cfg.ownerName;
            setState(State::Away);
            return;
        }
        break;
    case State::Enter: {
        if (m_peekFrames > 0) { // head poking in from the edge first
            --m_peekFrames;
            break;
        }
        m_pos.rx() += m_dir * speed;
        const double inside = edgeFor(-m_dir) + m_dir * m_half * 2;
        if ((m_pos.x() - inside) * m_dir >= 0) {
            if (!m_cfg.guest && !m_goalId.isEmpty()) { // an errand of its own: carry it out, don't hand it over
                setState(State::Walk);
                break;
            }
            const bool hadNote = !m_note.isEmpty();
            const bool hadParcel = !m_parcel.isEmpty();
            if (!m_poll.isEmpty()) { // a clone with a question: ask it here
                const QJsonObject poll = m_poll;
                setState(State::Walk);
                askPoll(poll);
                break;
            }
            deliverNote();
            if (hadParcel) {
                const int n = m_parcel.value("files").toArray().size();
                say(QStringLiteral("%1 托我送来 %2 个文件！").arg(m_parcelFromName).arg(n), 200);
                emit parcelDelivered(m_parcelFrom, m_parcelFromName, m_parcel);
                m_parcel = QJsonObject();
            }
            if (m_cfg.guest)
                scheduleLeave(hadNote || hadParcel);
            if (hadNote && hasArt("stick_note"))
                startIdle(KittenAction::StickNote); // then waves
            else if (hadNote || hadParcel)
                startIdle(KittenAction::Wave);
            else
                setState(State::Walk);
        }
        break;
    }
    case State::Fall: {
        const double prevY = m_pos.y();
        m_vy += 0.9;
        m_pos += QPointF(m_vx, m_vy);
        if (!m_leaping)
            m_vx *= 0.97;
        m_pos.setX(qBound(leftEdge + m_half, m_pos.x(), rightEdge - m_half));
        if (m_vy > 0 && landOnLedge(prevY)) {
            m_vx = m_vy = 0;
            m_leaping = false;
            setState(State::Land);
            break;
        }
        const int ground = floorAt(m_pos.x());
        if (m_pos.y() >= ground) {
            m_pos.setY(ground);
            m_vx = m_vy = 0;
            m_leaping = false;
            m_skipWindow = 0;
            setState(State::Land);
        }
        break;
    }
    case State::Land:
        if (m_stateFrames * 0.016 >= Kitten::duration(KittenAction::Land)) {
            if (m_tumble) { // fell off a window: dust itself off
                m_tumble = false;
                m_clickHop = false;
                say(QStringLiteral("拍拍灰～"), 80);
                startIdle(KittenAction::Groom, 2.2);
            } else if (m_clickHop) {
                m_clickHop = false;
                startIdle(KittenAction::Happy);
            } else {
                setState(State::Walk);
            }
        }
        break;
    case State::Drag:
    case State::Away:
        break;
    }

    if (!m_reminderToken.isEmpty() && !m_reminderShown && m_playing && playArrived())
        arriveWithReminder();

    animate();
    syncWindow();
    if (m_frame % 3 == 0)
        updateInputMask();
    update();
}

void PetWidget::animate()
{
    const double dt = 0.016;
    m_time += dt;
    KittenAction action = KittenAction::Stand;
    switch (m_state) {
    case State::Walk:
    case State::Exit:
        action = KittenAction::Walk;
        break;
    case State::Enter:
        action = m_peekFrames > 0 ? KittenAction::Peek : KittenAction::Walk;
        break;
    case State::Idle:
        action = m_activity;
        break;
    case State::Knock:
        action = KittenAction::Knock;
        break;
    case State::Drag:
        action = KittenAction::Dangle;
        break;
    case State::Fall:
        action = m_vy < 0 ? KittenAction::Jump : KittenAction::Fall;
        break;
    case State::Land:
        action = KittenAction::Land;
        break;
    case State::Away:
        return;
    }
    if (action != m_action) {
        if (m_cfg.traceActions) {
            static const char *const names[] = {
                "Walk", "Stand", "Sit", "LookAround", "Groom", "Stretch", "Yawn", "Sleep", "Knock", "Wave",
                "Jump", "Fall", "Land", "Dangle", "Happy", "Curious", "Surprised", "Love",
                "SitDown", "StandUp", "Petted", "Peek", "StickNote", "Sad", "Roll", "Pounce",
                "Nuzzle", "PlayBow", "Run", "HighFive", "Water", "Harvest", "Sniff"};
            qInfo().noquote() << "action:" << names[int(action)]
                              << (action == KittenAction::Walk && carrying() ? (carrying() == 2 ? "(parcel)" : "(note)") : "");
        }
        m_fromPose = m_pose;
        m_blend = 0;
        m_action = action;
        m_actionT = 0;
    } else {
        m_actionT += dt;
    }
    m_blend = std::min(1.0, m_blend + dt / 0.18);
    const KittenPose target = Kitten::pose(action, m_actionT);
    m_pose = m_blend < 1 ? Kitten::blend(m_fromPose, target, m_blend) : target;
    if (action == KittenAction::Walk)
        m_walkPhase += (m_cfg.demo ? 3.2 : 1.4) * 0.13;
}

void PetWidget::setSprites(const SpriteKitten *sprites, bool announce)
{
    m_cfg.sprites = sprites;
    if (m_cfg.sprites)
        m_half = m_cfg.sprites->halfWidth();
    syncWindow();
    updateInputMask();
    update();
    if (announce && hasPet())
        react(QStringLiteral("换好啦～"));
}

void PetWidget::react(const QString &bubble)
{
    if (!hasPet())
        return;
    say(bubble, 200);
    if (m_state == State::Walk || m_state == State::Idle || m_state == State::Land)
        startIdle(KittenAction::Happy);
}

bool PetWidget::hasArt(const char *name) const
{
    return m_cfg.sprites && m_cfg.sprites->has(QString::fromLatin1(name));
}

bool PetWidget::isFrontSit(KittenAction a)
{
    switch (a) {
    case KittenAction::Sit: case KittenAction::LookAround: case KittenAction::Groom: case KittenAction::Yawn:
    case KittenAction::Love: case KittenAction::Wave: case KittenAction::Curious: case KittenAction::Surprised:
    case KittenAction::Happy: case KittenAction::Petted: case KittenAction::Sad:
        return true;
    default:
        return false;
    }
}

void PetWidget::resumeWalking()
{
    if (m_state == State::Idle && isFrontSit(m_activity) && hasArt("stand_up")) {
        m_activity = KittenAction::StandUp; // get up first, then walk (see tick)
        m_idleFrames = int(Kitten::duration(KittenAction::StandUp) / 0.016);
        setState(State::Idle);
        return;
    }
    setState(State::Walk);
}

void PetWidget::startIdle(KittenAction activity, double seconds)
{
    // Going from walking (or a side-view pose) to a sitting pose: sit down first.
    const bool seated = m_state == State::Idle && (isFrontSit(m_activity) || m_activity == KittenAction::SitDown);
    if (isFrontSit(activity) && !seated && hasArt("sit_down") && m_state != State::Fall && m_state != State::Drag) {
        m_afterSitDown = activity;
        m_afterSitDownSeconds = seconds;
        activity = KittenAction::SitDown;
        seconds = 0;
    }
    m_activity = activity;
    double d = seconds > 0 ? seconds : Kitten::duration(activity);
    if (d <= 0) {
        switch (activity) {
        case KittenAction::Sleep: d = 12 + rnd() * 18; break;
        case KittenAction::LookAround: d = 3.5; break;
        default: d = 3 + rnd() * 3; break;
        }
    }
    m_idleFrames = int(d / 0.016);
    setState(State::Idle);
}

KittenAction PetWidget::pickActivity() const
{
    const double r = rnd() * 10;
    if (r < 2.5) return KittenAction::Sit;
    if (r < 4.3) return KittenAction::LookAround;
    if (r < 6.0) return KittenAction::Groom;
    if (r < 7.0) return KittenAction::Stretch;
    if (r < 7.9) return KittenAction::Yawn;
    if (r < 8.8) return KittenAction::Love;
    if (r < 9.4 && hasArt("roll")) return KittenAction::Roll;
    if (r < 9.4 && hasArt("pounce")) return KittenAction::Pounce;
    if (r < 9.7 && hasArt("pounce")) return KittenAction::Pounce;
    return KittenAction::Sleep;
}

void PetWidget::setState(State state)
{
    if (m_playing && state != State::Walk && state != State::Idle)
        stopPlaying(); // picked up, clicked (a hop), off to another screen...
    const bool had = hasPet();
    const State before = m_state;
    m_state = state;
    if (state != State::Walk && state != State::Idle && state != State::Land)
        m_onWindow = 0; // in the air, carried, or crossing: no longer on a window
    if (state != State::Idle)
        m_hoverHold = false;
    m_stateFrames = 0;
    if (state == State::Away) {
        hide();
        clearErrand();
        m_visiting = false;
        m_bubble.clear();
    }
    if (!had && hasPet())
        m_petSinceMs = QDateTime::currentMSecsSinceEpoch();
    if (had != hasPet())
        emit hasPetChanged(hasPet());
    if (m_cfg.guest && state == State::Away && before != State::Away)
        QTimer::singleShot(0, this, &PetWidget::gone); // Yard deletes it
}

QString PetWidget::peerName(const QString &id) const
{
    PeerInfo peer;
    if (m_discovery->find(id, &peer))
        return peer.name;
    return id.left(6);
}

void PetWidget::onReachEdge()
{
    if (m_runningOff) { // a clone setting off: out of sight, gone
        setState(State::Exit);
        return;
    }
    if (!m_goalId.isEmpty()) {
        PeerInfo peer;
        if (!m_discovery->find(m_goalId, &peer)) {
            if (m_cfg.guest && m_goalId == m_cfg.ownerId) {
                vanish(QStringLiteral("owner offline"));
                return;
            }
            say(QStringLiteral("%1 不在线了，没去成…").arg(peerName(m_goalId)), 150);
            clearErrand();
            m_visiting = false;
            m_dir = -m_dir;
            if (m_cfg.guest)
                goHome();
            return;
        }
        startKnock(peer.hostPort(), peer.id, m_dir);
        return;
    }
    // Guests don't wander on to other computers, and nobody leaves while a question is asked.
    if (m_cfg.guest || m_pollWaiting) {
        m_dir = -m_dir;
        return;
    }
    if (m_cfg.demo || rnd() < 0.35) {
        const QString target = pickVisit();
        if (!target.isEmpty()) {
            m_visiting = true;
            m_goalId = target;
            PeerInfo peer;
            m_discovery->find(target, &peer);
            startKnock(peer.hostPort(), peer.id, m_dir);
            return;
        }
    }
    m_dir = -m_dir;
}

QString PetWidget::pickVisit()
{
    // Online trusted computers that take visitors now, avoiding the last ones it visited.
    QStringList fresh, all;
    const QList<PeerInfo> peers = m_discovery->peers();
    for (const PeerInfo &peer : peers) {
        if (!peer.open || peer.guests.contains(m_discovery->id()))
            continue;
        all << peer.id;
        if (!m_recentVisits.contains(peer.id))
            fresh << peer.id;
    }
    const QStringList &from = fresh.isEmpty() ? all : fresh;
    if (from.isEmpty())
        return {};
    return from.at(QRandomGenerator::global()->bounded(from.size()));
}

bool PetWidget::visit(const QString &peerId)
{
    if (!canCarry() || !m_discovery->find(peerId, nullptr))
        return false;
    if (!m_goalId.isEmpty()) { // already on an errand: fine if it goes there anyway, else not now
        if (m_goalId != peerId)
            return false;
        m_visiting = true;
        return true;
    }
    clearErrand();
    m_visiting = true;
    setErrand(peerId);
    say(QStringLiteral("去 %1 家玩一会儿～").arg(peerName(peerId)), 120);
    qInfo().noquote() << "going to visit" << peerName(peerId);
    return true;
}

void PetWidget::scheduleLeave(bool errand)
{
    // An errand: stay a little while the note or files are taken in; a visit: a while longer.
    double seconds = errand ? 12 + rnd() * 8 : 60 + rnd() * 120;
    if (m_cfg.clone)
        seconds = 5 + rnd() * 2; // a clone only delivers
    if (m_cfg.demo)
        seconds = errand ? 4 + rnd() * 2 : 6 + rnd() * 4;
    if (!errand && !m_cfg.clone && m_cfg.visitSeconds > 0)
        seconds = m_cfg.visitSeconds;
    m_leaveAtMs = QDateTime::currentMSecsSinceEpoch() + qint64(seconds * 1000);
}

void PetWidget::goHome()
{
    if (!m_cfg.guest || m_state == State::Away || m_state == State::Exit)
        return;
    m_poll = QJsonObject();
    m_pollWaiting = false;
    m_goingHome = true;
    m_leaveAtMs = 0;
    say(QStringLiteral("我回家啦，下次再来玩～"), 110);
    qInfo().noquote() << "guest going home:" << m_cfg.ownerName;
    QTimer::singleShot(0, this, &PetWidget::leaving);
    clearErrand();
    setErrand(m_cfg.ownerId);
}

void PetWidget::vanish(const QString &why)
{
    if (!m_cfg.guest || m_state == State::Away)
        return;
    qInfo().noquote() << "guest vanished:" << m_cfg.ownerName << "(" << why << ")";
    m_poll = QJsonObject();
    m_pollWaiting = false;
    setState(State::Away);
}

bool PetWidget::isAway() const
{
    return !m_cfg.guest && (m_state == State::Away || m_state == State::Exit);
}

QString PetWidget::petLabel() const
{
    const QString name = m_packName.isEmpty() ? m_petName : m_packName;
    if (m_cfg.clone)
        return QStringLiteral("%1家的%2（分身）").arg(m_cfg.ownerName, name);
    return m_cfg.guest ? QStringLiteral("%1家的%2").arg(m_cfg.ownerName, name) : name;
}

void PetWidget::comeHome(const QString &line)
{
    if (m_cfg.guest || m_state != State::Away)
        return;
    m_poll = QJsonObject();
    m_pollWaiting = false;
    spawnHere();
    if (!line.isEmpty())
        say(line, 220);
    qInfo().noquote() << "pet came home by itself:" << line;
}

void PetWidget::setErrand(const QString &peerId)
{
    if (m_playing)
        stopPlaying(); // an errand comes first
    m_goalId = peerId;
    if (!m_onWindow && (m_state == State::Walk || m_state == State::Idle)) { // head for the nearer edge
        const QRect d = desktop();
        m_dir = m_pos.x() - d.left() < d.right() + 1 - m_pos.x() ? -1 : 1;
    }
    if (m_state == State::Idle && m_activity != KittenAction::StandUp)
        resumeWalking();
}

double PetWidget::walkSpeed() const
{
    if (m_cfg.demo || m_runningOff)
        return 3.2;
    return m_goalId.isEmpty() ? 1.4 : 2.2; // hurries a little when it has somewhere to be
}

void PetWidget::clearErrand()
{
    m_goalId.clear();
    m_note.clear();
    m_noteFrom.clear();
    m_noteFromId.clear();
    m_photo = QJsonObject();
    m_parcel = QJsonObject();
    m_parcelFrom.clear();
    m_parcelFromName.clear();
}

void PetWidget::requestQuit()
{
    // Own pet: it simply stays home (it is this computer's). Pets visiting here vanish, and
    // their owners bring them home when they see this computer gone.
    qApp->quit();
}

void PetWidget::startKnock(const QString &address, const QString &peerId, int dir)
{
    m_dir = dir;
    setState(State::Knock);
    const QString purpose = m_cfg.guest && m_goalId == m_cfg.ownerId ? "home"
                            : carrying() ? "errand"
                                                                 : "visit";
    QJsonObject offer{
        {"type", "offer"},
        {"from", m_cfg.name},
        {"fromId", m_discovery->id()},
        {"ownerId", m_cfg.ownerId},
        {"ownerName", m_cfg.ownerName},
        {"purpose", purpose},
        {"enterFrom", QString(dir > 0 ? "left" : "right")},
        {"petName", m_petName},
        {"petColor", m_petColor.name()},
        {"note", m_note},
        {"noteFrom", m_noteFrom},
        {"parcel", m_parcel},
        {"parcelFromName", m_parcelFromName},
        {"pack", QJsonObject{{"id", m_packId}, {"hash", m_packHash}, {"name", m_packName}}},
    };
    if (!m_photo.isEmpty())
        offer.insert("photo", m_photo);
    qInfo().noquote() << "knocking on" << address << (dir > 0 ? "(right edge)" : "(left edge)") << purpose
                      << (m_note.isEmpty() ? "" : "carrying a note") << (m_parcel.isEmpty() ? "" : "carrying files");

    QPointer<PetWidget> self(this);
    m_link->request(address, peerId, offer, kHandoffTimeoutMs, [self, dir, peerId](bool ok, const QJsonObject &resp) {
        // Dragging is disabled while knocking, so the state can only still be Knock.
        if (!self || self->m_state != State::Knock)
            return;
        const bool accepted = ok && resp.value("type").toString() == "accept";
        if (accepted) {
            qInfo().noquote() << "handoff accepted by" << resp.value("from").toString();
            if (self->m_visiting) {
                self->m_recentVisits.removeAll(peerId);
                self->m_recentVisits.prepend(peerId);
                while (self->m_recentVisits.size() > 2)
                    self->m_recentVisits.removeLast();
            }
            self->setState(State::Exit);
            return;
        }
        qInfo().noquote() << "handoff failed:" << (ok ? resp.value("reason").toString() : QStringLiteral("no answer"));
        if (self->m_cfg.guest && self->m_goingHome) { // its owner didn't take it back: it is home already
            self->vanish(QStringLiteral("owner did not take it back"));
            return;
        }
        if (self->m_visiting) { // not now: maybe later
            self->m_visiting = false;
            self->m_goalId.clear();
            self->m_dir = -dir;
            self->say(QStringLiteral("那边现在不方便，下次再去～"), 120);
            self->startIdle(KittenAction::Curious);
            return;
        }
        if (!self->m_goalId.isEmpty()) {
            self->say(QStringLiteral("%1 那边没开门，没送成…").arg(self->peerName(self->m_goalId)), 150);
            self->clearErrand();
            if (self->m_cfg.guest)
                QTimer::singleShot(1500, self.data(), &PetWidget::goHome);
        } else {
            self->say(QStringLiteral("敲门没人应…"), 150);
        }
        self->m_dir = -dir;
        // nobody home: a bit sad; someone else's kitten is there: puzzled "?"
        self->startIdle(!ok && self->hasArt("sad") ? KittenAction::Sad : KittenAction::Curious);
    });
}

QJsonObject PetWidget::acceptOffer(const QJsonObject &message, const QString &senderId)
{
    const QString from = message.value("from").toString();
    {
        if (m_state != State::Away) {
            qInfo().noquote() << "refused pet from" << from << "(it is here already)";
            return {{"type", "reject"}, {"from", m_cfg.name}, {"reason", "already here"}};
        }
        const bool fromLeft = message.value("enterFrom").toString() != "right";
        if (m_cfg.guest) { // the own pet keeps its own looks; a guest shows its owner's
            const QColor color(message.value("petColor").toString());
            m_petColor = color.isValid() ? color : m_cfg.color;
            m_petName = message.value("petName").toString(m_petName);
            m_cfg.ownerName = message.value("ownerName").toString(m_cfg.ownerName);
        }
        m_goingHome = false;
        m_leaveAtMs = 0;
        clearErrand();
        m_note = message.value("note").toString();
        m_noteFrom = message.value("noteFrom").toString();
        m_noteFromId = m_note.isEmpty() ? QString() : senderId; // notes come straight from their writer
        m_photo = m_note.isEmpty() ? QJsonObject() : message.value("photo").toObject();
        if (!m_photo.isEmpty() && Snapshot::decode(m_photo).isNull()) {
            qInfo().noquote() << "dropped a malformed photo from" << from;
            m_photo = QJsonObject(); // the note's own text says a photo was meant to come along
        }
        m_parcel = message.value("parcel").toObject();
        if (!m_parcel.isEmpty()) {
            m_parcelFrom = senderId; // the files are pulled from whoever handed over the pet
            m_parcelFromName = message.value("parcelFromName").toString(from);
        }
        m_poll = message.value("poll").toObject();
        const int nOptions = m_poll.value("options").toArray().size();
        if (!m_poll.isEmpty() && (m_poll.value("id").toString().isEmpty() || nOptions < 2 || nOptions > 4))
            m_poll = QJsonObject(); // malformed: ignore it
        m_pollWaiting = false;
        ++m_pollGen;
        m_bubble.clear();

        const QRect d = desktop();
        m_dir = fromLeft ? 1 : -1;
        const double edge = fromLeft ? d.left() : d.right() + 1;
        // With the peek art, it first pokes its head in from just past the edge.
        m_peekFrames = hasArt("peek") ? int(Kitten::duration(KittenAction::Peek) / 0.016) : 0;
        m_pos = QPointF(edge - m_dir * m_half * (m_peekFrames > 0 ? 0.9 : 2.0), d.bottom() + 1);
        m_pos.setY(groundAt(m_pos.x()));
        setState(State::Enter);
        syncWindow();
        show();
        raise();
        qInfo().noquote() << (m_cfg.guest ? "guest arrived:" : "pet came home from") << (m_cfg.guest ? m_cfg.ownerName : from)
                          << "| pet arrived from" << from << (fromLeft ? "(left edge)" : "(right edge)")
                          << (m_note.isEmpty() ? "" : "with a note") << (m_parcel.isEmpty() ? "" : "with files");
        if (m_cfg.guest) {
            const QJsonObject pack = message.value("pack").toObject();
            const QString packId = pack.value("id").toString(), packHash = pack.value("hash").toString();
            if (!packId.isEmpty() && (packId != m_packId || packHash != m_packHash)) {
                const QString packName = pack.value("name").toString(packId);
                const QString ownerId = m_cfg.ownerId;
                QTimer::singleShot(0, this, [this, packId, packHash, packName, ownerId] {
                    emit packArrived(packId, packHash, packName, ownerId); // the owner has the pack
                });
            }
            if (m_note.isEmpty() && m_parcel.isEmpty() && m_poll.isEmpty())
                scheduleLeave(false);
        }
        return {{"type", "accept"}, {"from", m_cfg.name}};
    }
}

bool PetWidget::canCarry() const
{
    // Not while it is still walking in (coming home, say): whatever it picked up then would be
    // taken for what it brought, and handed over here instead of carried out.
    return !m_cfg.guest && hasPet() && m_state != State::Knock && m_state != State::Exit
           && m_state != State::Enter && m_poll.isEmpty() && !(m_visiting && !m_goalId.isEmpty());
}

bool PetWidget::carryParcel(const QJsonObject &parcel, const QString &peerId)
{
    if (!canCarry() || parcel.isEmpty() || !m_discovery->find(peerId, nullptr))
        return false;
    clearErrand();
    m_parcel = parcel;
    m_parcelFrom = m_discovery->id();
    m_parcelFromName = m_cfg.name;
    setErrand(peerId);
    const int n = parcel.value("files").toArray().size();
    say(QStringLiteral("交给我！这就把 %1 个文件送给 %2～").arg(n).arg(peerName(peerId)), 140);
    qInfo().noquote() << "carrying" << n << "file(s) to" << peerName(peerId);
    return true;
}

// ---------------------------------------------------------------------------
// "问大家" (the JSON format is described in Polls.h)

void PetWidget::askPoll(const QJsonObject &poll)
{
    const int nOptions = poll.value("options").toArray().size();
    if (poll.value("id").toString().isEmpty() || nOptions < 2 || nOptions > 4)
        return;
    m_poll = poll;
    m_pollWaiting = true;
    const int gen = ++m_pollGen;
    const QString id = poll.value("id").toString();
    const bool mine = poll.value("fromId").toString() == m_discovery->id();
    say(mine ? QStringLiteral("你也选一个吧～分身们去问别人啦")
             : QStringLiteral("「%1」想问大家：%2").arg(poll.value("fromName").toString(), poll.value("question").toString()),
        300);
    if (m_state == State::Walk || m_state == State::Idle || m_state == State::Land)
        startIdle(KittenAction::Wave);
    qInfo().noquote() << "poll: asking here";
    emit pollAsk(m_poll, m_headTopGlobal - QPoint(0, 40));
    QTimer::singleShot(m_pollWait * 1000, this, [this, gen, id] {
        if (!m_pollWaiting || gen != m_pollGen || m_poll.value("id").toString() != id)
            return;
        m_pollWaiting = false;
        m_poll = QJsonObject();
        say(QStringLiteral("想好了再选也行，会送到的～"), 180);
        qInfo().noquote() << "poll: no answer here in time";
        if (m_cfg.clone)
            QTimer::singleShot(2500, this, &PetWidget::poof);
    });
}

bool PetWidget::pollAnswered(const QString &pollId, int choice)
{
    if (m_poll.isEmpty() || !m_pollWaiting || m_poll.value("id").toString() != pollId)
        return false;
    m_pollWaiting = false;
    ++m_pollGen;
    const QJsonArray options = m_poll.value("options").toArray();
    m_poll = QJsonObject();
    say(choice >= 0 ? QStringLiteral("记下了：%1").arg(options.at(choice).toString()) : QStringLiteral("好，这次不算你～"), 110);
    if (m_state == State::Walk || m_state == State::Idle || m_state == State::Land)
        startIdle(KittenAction::Happy);
    qInfo().noquote() << "poll: answered here:" << choice;
    if (m_cfg.clone)
        QTimer::singleShot(1800, this, &PetWidget::poof);
    return true;
}

bool PetWidget::canPlay() const
{
    if (!hasPet() || m_playing || m_pressed || m_hovering || m_hoverHold || m_onWindow || m_cfg.clone || m_runningOff
        || m_poofing || m_goingHome || !m_goalId.isEmpty() || !m_note.isEmpty() || !m_parcel.isEmpty()
        || !m_poll.isEmpty() || m_pollWaiting)
        return false;
    if (m_cfg.guest && m_leaveAtMs > 0 && QDateTime::currentMSecsSinceEpoch() >= m_leaveAtMs)
        return false; // about to go home
    if (m_state == State::Walk)
        return true;
    return m_state == State::Idle && m_activity != KittenAction::Sleep && m_activity != KittenAction::StickNote
           && !(m_activity == KittenAction::Wave && !m_bubble.isEmpty());
}

void PetWidget::playBegin()
{
    m_playing = true;
    m_playMoving = false;
    m_playSpeed = 1;
    if (m_state == State::Walk)
        startIdle(KittenAction::Sit, 600);
}

void PetWidget::playEnd(int dir)
{
    if (!m_playing || !m_reminderToken.isEmpty()) // (a reminder took it out of a game: not the game's now)
        return;
    m_playing = false;
    m_playMoving = false;
    m_dir = dir < 0 ? -1 : 1;
    if (m_state == State::Idle)
        resumeWalking();
}

void PetWidget::stopPlaying()
{
    m_playing = false;
    m_playMoving = false;
    QTimer::singleShot(0, this, &PetWidget::playAborted);
    if (!m_reminderToken.isEmpty() && !m_reminderShown) { // picked up on the way: the card shows anyway
        m_reminderShown = true;
        emit reminderArrived(m_reminderToken, QPoint());
    }
}

bool PetWidget::bringReminder(const QString &token, const QString &line)
{
    if (m_cfg.guest || !hasPet() || m_pressed || m_runningOff || !m_goalId.isEmpty() || !m_note.isEmpty()
        || !m_parcel.isEmpty() || !m_poll.isEmpty() || m_pollWaiting || !m_reminderToken.isEmpty()
        || (m_state != State::Walk && m_state != State::Idle))
        return false;
    if (m_playing)
        stopPlaying(); // a game can wait
    m_reminderToken = token;
    m_reminderLine = line;
    m_reminderShown = false;
    qInfo().noquote() << "reminder: the pet comes over";
    if (m_onWindow) { // on a window top: it says it from there
        arriveWithReminder();
        return true;
    }
    playBegin();
    const QPoint cursor = QCursor::pos();
    const int side = cursor.x() >= m_pos.x() ? -1 : 1; // stop beside the cursor, on the side it comes from
    playWalkTo(cursor.x() + side * (m_half + 60), 1.8);
    return true;
}

void PetWidget::arriveWithReminder()
{
    m_reminderShown = true;
    m_dir = QCursor::pos().x() >= m_pos.x() ? 1 : -1;
    m_playMoving = false;
    startIdle(KittenAction::Wave, 2.4);
    say(m_reminderLine, 600);
    qInfo().noquote() << "reminder: the pet is here";
    emit reminderArrived(m_reminderToken, m_headTopGlobal - QPoint(0, 24));
    const QString token = m_reminderToken;
    QTimer::singleShot(90000, this, [this, token] { reminderDone(token); }); // the card stays; the pet goes
}

void PetWidget::reminderDone(const QString &token)
{
    if (token.isEmpty() || token != m_reminderToken)
        return;
    m_reminderToken.clear();
    m_reminderLine.clear();
    if (m_bubbleFrames > 0)
        m_bubbleFrames = qMin(m_bubbleFrames, 40);
    if (m_playing) {
        m_playing = false;
        m_playMoving = false;
        if (m_state == State::Idle)
            resumeWalking();
    }
}

void PetWidget::playWalkTo(double x, double speedFactor)
{
    if (!m_playing)
        return;
    const QRect d = desktop();
    m_playTargetX = qBound(d.left() + m_half, x, d.right() + 1 - m_half);
    m_playSpeed = speedFactor;
    m_playMoving = true;
    if (m_state == State::Idle)
        resumeWalking(); // (stands up first if sitting)
}

bool PetWidget::playArrived() const
{
    return m_playing && !m_playMoving && m_state == State::Idle;
}

void PetWidget::playDo(KittenAction action, double seconds)
{
    if (!m_playing)
        return;
    m_playMoving = false;
    startIdle(action, seconds);
}

void PetWidget::playEffect(Effect effect, double seconds)
{
    m_effect = effect;
    m_effectAtPoint = false;
    m_effectStartMs = QDateTime::currentMSecsSinceEpoch();
    m_effectUntilMs = m_effectStartMs + qint64(seconds * 1000);
}

void PetWidget::playEffectAt(Effect effect, double seconds, const QPointF &fromFeet)
{
    playEffect(effect, seconds);
    m_effectAtPoint = true;
    m_effectAt = fromFeet;
}

QPointF PetWidget::contactPoint(const QString &point) const
{
    if (m_cfg.sprites)
        return m_cfg.sprites->anchor(point);
    // the code-drawn kitten: nose at the front of the head, the raised paw a little higher
    if (point.startsWith(QLatin1String("cheek")))
        return QPointF(m_half * 0.7, -m_half * 1.2);
    return point == QLatin1String("paw") ? QPointF(m_half * 0.85, -m_half * 1.5)
                                         : QPointF(m_half * 0.95, -m_half * 1.1);
}

void PetWidget::poof()
{
    if (!m_cfg.clone || m_poofing || m_state == State::Away)
        return;
    m_poofing = true;
    qInfo().noquote() << "clone done:" << m_cfg.ownerName;
    // fade out where it stands
    const int steps = 10;
    for (int i = 1; i <= steps; ++i)
        QTimer::singleShot(i * 35, this, [this, i, steps] {
            setWindowOpacity(1.0 - double(i) / steps);
            if (i == steps) {
                setState(State::Away);
                setWindowOpacity(1.0);
            }
        });
}

void PetWidget::runOff(const QPointF &from, int dir)
{
    if (!m_cfg.clone)
        return;
    m_runningOff = true;
    m_pos = from;
    m_dir = dir;
    setState(State::Walk);
    syncWindow();
    show();
    raise();
}

void PetWidget::dragEnterEvent(QDragEnterEvent *event)
{
    if (!canCarry() || !event->mimeData()->hasUrls())
        return;
    for (const QUrl &url : event->mimeData()->urls())
        if (!url.isLocalFile())
            return;
    say(QStringLiteral("放下来，我帮你送过去！"), 90);
    event->acceptProposedAction();
}

void PetWidget::dropEvent(QDropEvent *event)
{
    QStringList paths;
    for (const QUrl &url : event->mimeData()->urls())
        if (url.isLocalFile())
            paths << url.toLocalFile();
    if (paths.isEmpty())
        return;
    event->acceptProposedAction();
    // Let the drag finish before main asks where the files should go.
    // a visitor takes the files home to its owner; the own pet asks where they should go
    const QString to = m_cfg.guest ? m_cfg.ownerId : QString();
    QTimer::singleShot(0, this, [this, paths, to] { emit filesDropped(paths, to); });
}

void PetWidget::deliverNote()
{
    if (m_note.isEmpty())
        return;
    const bool photo = !m_photo.isEmpty();
    say(photo ? QStringLiteral("%1 托我给你贴了一张截图～").arg(m_noteFrom)
              : QStringLiteral("%1 托我给你贴了一张便签～").arg(m_noteFrom),
        160);
    if (photo)
        qInfo().noquote() << "photo delivered from" << m_noteFrom << ":" << m_photo.value("w").toInt() << "x"
                          << m_photo.value("h").toInt() << m_photo.value("caption").toString();
    else
        qInfo().noquote() << "note delivered from" << m_noteFrom << ":" << m_note;
    const QString fromId = m_noteFromId, from = m_noteFrom, text = m_note;
    const QJsonObject picture = m_photo;
    QPointer<PetWidget> self(this);
    auto stick = [self, fromId, from, text, picture] {
        if (!self)
            return;
        const QPoint near = self->m_headTopGlobal - QPoint(0, 70);
        if (picture.isEmpty())
            emit self->noteDelivered(fromId, from, text, near);
        else
            emit self->photoDelivered(fromId, from, picture.value("caption").toString(), picture, near);
    };
    // Let the real note appear when the kitten presses it up (frames 3-4 of stick_note).
    if (hasArt("stick_note"))
        QTimer::singleShot(850, this, stick);
    else
        stick();
    m_note.clear();
    m_noteFrom.clear();
    m_noteFromId.clear();
    m_photo = QJsonObject();
}

void PetWidget::spawnHere()
{
    if (m_cfg.guest || m_state != State::Away)
        return;
    m_petColor = m_cfg.color;
    const QRect avail = QGuiApplication::primaryScreen()->availableGeometry();
    m_pos = QPointF(avail.center().x(), avail.bottom() - 220);
    m_dir = rnd() < 0.5 ? -1 : 1;
    m_vx = m_vy = 0;
    setState(State::Fall); // drop in from above
    syncWindow();
    show();
    qInfo().noquote() << "pet spawned here";
}

bool PetWidget::sendNote(QString peerId, const QString &text)
{
    const QString note = text.trimmed();
    if (note.isEmpty() || !canCarry())
        return false;
    if (peerId.isEmpty()) { // any online computer (tests)
        const QList<PeerInfo> peers = m_discovery->peers();
        if (!peers.isEmpty())
            peerId = peers.first().id;
    }
    if (peerId.isEmpty() || !m_discovery->find(peerId, nullptr)) {
        say(QStringLiteral("附近没有别的电脑，纸条送不出去…"), 150);
        return false;
    }
    clearErrand();
    m_note = note;
    m_noteFrom = m_cfg.name;
    setErrand(peerId);
    say(QStringLiteral("收到！这就送去给 %1～").arg(peerName(peerId)), 120);
    qInfo().noquote() << "carrying a note to" << peerName(peerId) << ":" << note;
    return true;
}

bool PetWidget::sendPhoto(QString peerId, const QJsonObject &photo, const QString &caption)
{
    if (photo.isEmpty() || !canCarry())
        return false;
    if (peerId.isEmpty()) { // any online computer (tests)
        const QList<PeerInfo> peers = m_discovery->peers();
        if (!peers.isEmpty())
            peerId = peers.first().id;
    }
    if (peerId.isEmpty() || !m_discovery->find(peerId, nullptr)) {
        say(QStringLiteral("附近没有别的电脑，截图送不出去…"), 150);
        return false;
    }
    clearErrand();
    m_note = Snapshot::legacyText(caption); // what older versions show
    m_noteFrom = m_cfg.name;
    m_photo = photo;
    m_photo.insert("caption", caption);
    setErrand(peerId);
    say(QStringLiteral("收到！截图这就送去给 %1～").arg(peerName(peerId)), 120);
    qInfo().noquote() << "carrying a photo to" << peerName(peerId) << ":" << photo.value("w").toInt() << "x"
                      << photo.value("h").toInt() << caption;
    return true;
}

void PetWidget::promptNote(const QString &toPeerId)
{
    const QList<PeerInfo> peers = m_discovery->peers();
    if (peers.isEmpty()) {
        Ux::message(QStringLiteral("组里没有在线的电脑"), QStringLiteral("先加入一个小组，并确认组里别的电脑开着 lanpet。"));
        return;
    }
    QString peerId = toPeerId.isEmpty() ? peers.first().id : toPeerId;
    if (toPeerId.isEmpty() && peers.size() > 1) {
        QList<Ux::Choice> choices;
        for (const PeerInfo &peer : peers)
            choices << Ux::Choice{peer.name, peer.address.toString()};
        const int i = Ux::choose(QStringLiteral("纸条送给谁？"), QString(), choices);
        if (i < 0)
            return;
        peerId = peers.at(i).id;
    }
    const QString text = Ux::askLongText(QStringLiteral("给「%1」送纸条").arg(peerName(peerId)),
                                         QString(), 200,
                                         QStringLiteral("交给%1").arg(petName()), QStringLiteral("想说点什么？"));
    if (!text.isEmpty())
        emit noteRequested(peerId, text); // Yard: calls the pet home first if it is out visiting
}

void PetWidget::say(const QString &text, int frames)
{
    m_bubble = text;
    m_bubbleFrames = frames;
    m_bubbleProgress = -1;
    update();
}

// ---------------------------------------------------------------------------
// Mouse

void PetWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
        return;
    if (!m_bubble.isEmpty() && m_bubbleRect.contains(event->pos())) {
        m_bubble.clear();
        m_bubbleFrames = 0;
        update();
        return;
    }
    // While a handoff is in flight the pet must stay put, or it could end up on both sides.
    if (m_state == State::Knock || m_state == State::Exit || m_state == State::Enter
        || m_state == State::Away)
        return;
    m_pressed = true;
    m_dragged = false;
    m_pressPos = m_lastCursor = QCursor::pos();
    m_grabOffset = m_pos - QPointF(m_pressPos);
}

void PetWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (!m_pressed) {
        hoverMove(event->pos().x());
        return;
    }
    const QPoint cursor = QCursor::pos();
    if (!m_dragged) {
        if ((cursor - m_pressPos).manhattanLength() < 5)
            return;
        m_dragged = true;
        setState(State::Drag);
        setCursor(Qt::ClosedHandCursor);
        // hold it by the scruff
        m_grabOffset = m_cfg.sprites ? QPointF(0, m_cfg.sprites->scruffDrop()) : QPointF(m_dir * 12, 62);
    }
    m_vx = qBound(-25.0, double(cursor.x() - m_lastCursor.x()), 25.0);
    m_lastCursor = cursor;
    m_pos = QPointF(cursor) + m_grabOffset;
    syncWindow();
    update();
}

void PetWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (!m_pressed || event->button() != Qt::LeftButton)
        return;
    m_pressed = false;
    if (m_hovering)
        setCursor(Qt::OpenHandCursor);
    else
        unsetCursor();
    if (m_dragged) {
        m_vy = 0;
        m_clickHop = false;
    } else if (m_state == State::Idle && m_activity == KittenAction::Sleep) { // woken up
        say(QStringLiteral("嗯？！谁吵我睡觉…"), 110);
        startIdle(KittenAction::Surprised);
        return;
    } else { // a click: happy hop and say hello
        m_vx = 0;
        m_vy = -9;
        m_clickHop = true;
        say(m_cfg.guest ? QStringLiteral("嘿～我是%1，来 %2 这里做客").arg(petLabel(), m_cfg.name)
                        : QStringLiteral("嘿～我是%1家的%2").arg(m_cfg.name, petLabel()),
            110);
    }
    setState(State::Fall);
}

void PetWidget::contextMenuEvent(QContextMenuEvent *event)
{
    if (m_cfg.guest)
        showGuestMenu(event->globalPos());
    else if (m_menu)
        m_menu->popup(event->globalPos());
}

void PetWidget::sendHome()
{
    if (!m_cfg.guest || m_cfg.clone)
        return;
    say(QStringLiteral("好，那我先回去啦～"), 110);
    m_hoverHold = false;
    m_leaveAtMs = QDateTime::currentMSecsSinceEpoch(); // goes as soon as it is free
    qInfo().noquote() << "guest sent home:" << m_cfg.ownerName;
}

// A visitor's menu is about the visitor: write to its owner, send files home with it, see it
// off. (The app's own menu, which acts for this computer's own pet, is one level down.)
void PetWidget::showGuestMenu(const QPoint &at)
{
    auto *menu = new QMenu(this);
    Ux::styleMenu(menu);
    menu->setAttribute(Qt::WA_DeleteOnClose);
    const QString owner = m_cfg.ownerName;
    QAction *title = menu->addAction(m_cfg.clone ? QStringLiteral("%1（来送东西）").arg(petLabel())
                                                 : QStringLiteral("%1（来做客）").arg(petLabel()));
    title->setEnabled(false);
    const bool ownerHere = m_discovery->find(m_cfg.ownerId, nullptr);
    QAction *note = menu->addAction(Ux::icon(Ux::Icon::Note), QStringLiteral("给「%1」送纸条…").arg(owner));
    note->setEnabled(ownerHere);
    connect(note, &QAction::triggered, this, [this] { promptNote(m_cfg.ownerId); });
    QAction *files = menu->addAction(Ux::icon(Ux::Icon::File), QStringLiteral("给「%1」发送文件…").arg(owner));
    files->setEnabled(ownerHere);
    connect(files, &QAction::triggered, this, [this] {
        const QStringList paths = QFileDialog::getOpenFileNames(
            nullptr, QStringLiteral("选择要发给「%1」的文件").arg(m_cfg.ownerName));
        if (!paths.isEmpty())
            emit filesDropped(paths, m_cfg.ownerId);
    });
    if (!m_cfg.clone) {
        QAction *home = menu->addAction(Ux::icon(Ux::Icon::Summon), QStringLiteral("送它回家"));
        connect(home, &QAction::triggered, this, &PetWidget::sendHome);
    }
    if (m_menu) {
        menu->addSeparator();
        QAction *mine = menu->addMenu(m_menu);
        mine->setText(QStringLiteral("本机菜单"));
        mine->setIcon(QIcon());
    }
    menu->popup(at);
}

// ---------------------------------------------------------------------------
// Hover: stop and look at the user, enjoy being petted, don't wake up

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
void PetWidget::enterEvent(QEnterEvent *)
#else
void PetWidget::enterEvent(QEvent *)
#endif
{
    hoverStart();
}

void PetWidget::leaveEvent(QEvent *)
{
    hoverEnd();
}

bool PetWidget::canReactToHover() const
{
    // Not while it is in the air, being dragged or crossing to another computer, nor on an
    // errand (on its way to visit, home, or with a note or files): it keeps going.
    return !m_pressed && !m_runningOff && !m_playing && !m_goingHome && m_goalId.isEmpty() && m_note.isEmpty()
           && m_parcel.isEmpty()
           && (m_state == State::Walk || m_state == State::Idle || m_state == State::Land);
}

void PetWidget::hoverStart()
{
    m_hovering = true;
    m_strokes = 0;
    m_strokeDir = 0;
    m_strokeTravel = 0;
    m_lastHoverX = mapFromGlobal(QCursor::pos()).x();
    setCursor(Qt::OpenHandCursor); // "you can pick me up"

    if (m_state == State::Idle && m_activity == KittenAction::Sleep) {
        if (!m_shushed) {
            m_shushed = true;
            say(QStringLiteral("嘘……"), 70);
            qInfo().noquote() << "hover: shh, sleeping";
        }
        return;
    }
    if (!canReactToHover() || (m_state == State::Idle && m_hoverHold))
        return;
    // A cursor resting on the edge of its outline would stop it again and again (sitting changes
    // the outline): only stop for a cursor that has moved since it last looked.
    const QPoint cursor = QCursor::pos();
    if ((cursor - m_lastLookAt).manhattanLength() < 6)
        return;
    m_lastLookAt = cursor;
    m_dir = cursor.x() >= m_pos.x() ? 1 : -1; // turn towards the mouse
    startIdle(KittenAction::Sit, 600);
    m_hoverHold = true;
    qInfo().noquote() << "hover: stopped to look";
}

void PetWidget::hoverEnd()
{
    m_hovering = false;
    m_shushed = false;
    if (!m_pressed)
        unsetCursor();
    const int gen = ++m_hoverGen;
    // Give it a moment before wandering off again.
    QTimer::singleShot(1000, this, [this, gen] {
        if (m_hovering || gen != m_hoverGen || !m_hoverHold || m_state != State::Idle)
            return;
        m_hoverHold = false;
        resumeWalking();
        qInfo().noquote() << "hover: mouse left, walking on";
    });
}

void PetWidget::hoverMove(int x)
{
    if (!m_hovering)
        hoverStart();
    const int dx = x - m_lastHoverX;
    m_lastHoverX = x;
    if (dx == 0 || !canReactToHover() || (m_state == State::Idle && m_activity == KittenAction::Sleep))
        return;
    // A stroke is a sweep of at least 12 px in one direction; three quick strokes = petting.
    const int dir = dx > 0 ? 1 : -1;
    if (dir == m_strokeDir) {
        m_strokeTravel += qAbs(dx);
        return;
    }
    if (m_strokeDir != 0 && m_strokeTravel >= 12) {
        const qint64 now = QDateTime::currentMSecsSinceEpoch();
        if (now - m_lastStrokeMs > 1500)
            m_strokes = 0;
        m_lastStrokeMs = now;
        if (++m_strokes >= 3) {
            m_strokes = 0;
            purr();
        }
    }
    m_strokeDir = dir;
    m_strokeTravel = qAbs(dx);
}

void PetWidget::purr()
{
    ++m_affection;
    static const char *const lines[] = {"嘿嘿～", "好舒服～", "再摸摸嘛～", "最喜欢你了～"};
    const int pick = m_affection % 5 == 0 ? 3 : QRandomGenerator::global()->bounded(3);
    say(QString::fromUtf8(lines[pick]), 120);
    const KittenAction enjoy = hasArt("petted") ? KittenAction::Petted : KittenAction::Love;
    if (!(m_state == State::Idle && m_activity == enjoy))
        startIdle(enjoy, enjoy == KittenAction::Petted ? 2.6 : 0);
    m_hoverHold = true;
    qInfo().noquote() << "hover: petted, purring (affection" << m_affection << ")";
}

// ---------------------------------------------------------------------------
// Geometry & drawing

QRect PetWidget::desktop() const
{
    return QGuiApplication::primaryScreen()->availableVirtualGeometry();
}

int PetWidget::groundAt(double x) const
{
    return m_onWindow ? m_ledge.y : floorAt(x);
}

// ---------------------------------------------------------------------------
// Window tops

void PetWidget::setWindowWalking(bool on)
{
    m_ledgesOn = on && Ledges::supported();
    qInfo().noquote() << "window walking:" << (m_ledgesOn ? "on" : on ? "not supported here" : "off");
    if (m_ledgesOn) {
        refreshLedges();
        return;
    }
    m_ledges.clear();
    if (m_onWindow && (m_state == State::Walk || m_state == State::Idle || m_state == State::Land))
        fallOffWindow(QString());
}

void PetWidget::refreshLedges()
{
    m_ledges.clear();
    const QVector<Ledge> all = Ledges::scan();
    for (Ledge l : all) {
        QScreen *s = QGuiApplication::screenAt(QPoint((l.left + l.right) / 2, l.y + 2));
        if (!s)
            continue;
        const QRect a = s->availableGeometry();
        // Room for the pet above it, and high enough above the floor to be worth climbing.
        if (l.y < a.top() + 150 || l.y > a.bottom() - 60)
            continue;
        l.left = qMax(l.left, a.left());
        l.right = qMin(l.right, a.right() + 1);
        if (l.right - l.left < m_half * 1.6 + 10)
            continue;
        m_ledges << l;
    }
}

void PetWidget::checkFooting()
{
    // Follow the window if it moved a little; fall if it jumped, closed, was minimised or
    // another window now covers the spot.
    for (const Ledge &l : qAsConst(m_ledges)) {
        if (l.window != m_onWindow)
            continue;
        const int dx = l.windowLeft - m_ledge.windowLeft;
        const int dy = l.y - m_ledge.y;
        const double x = m_pos.x() + dx;
        if (x < l.left - m_half * 0.3 || x > l.right + m_half * 0.3)
            continue; // another visible stretch of the same window
        if (qAbs(dx) > 30 || qAbs(dy) > 30) {
            m_ledge = l;
            static const char *const lines[] = {"别晃别晃——！", "哇啊——！", "地震啦！"};
            fallOffWindow(QString::fromUtf8(lines[QRandomGenerator::global()->bounded(3)]));
            return;
        }
        if ((dx || dy) && m_cfg.traceActions)
            qInfo().noquote() << "ledge: riding along" << dx << dy;
        shiftWithWindow(dx, dy);
        m_ledge = l;
        m_pos.setX(qBound(l.left + m_half * 0.3, m_pos.x(), l.right - m_half * 0.3));
        return;
    }
    static const char *const lines[] = {"哎呀，台子没了！", "咦？脚下空了！", "哇——！"};
    fallOffWindow(QString::fromUtf8(lines[QRandomGenerator::global()->bounded(3)]));
}

void PetWidget::rideWindow()
{
    int left = 0, top = 0;
    if (!Ledges::windowTop(m_onWindow, &left, &top))
        return; // gone or minimised: the next full look lets the pet fall
    const int dx = left - m_ledge.windowLeft, dy = top - m_ledge.y;
    if ((!dx && !dy) || qAbs(dx) > 30 || qAbs(dy) > 30)
        return; // still, or yanked: checkFooting() makes it fall
    if (m_cfg.traceActions)
        qInfo().noquote() << "ledge: riding along" << dx << dy;
    shiftWithWindow(dx, dy);
    m_ledge.windowLeft += dx;
    m_ledge.windowRight += dx;
    m_ledge.left += dx;
    m_ledge.right += dx;
    m_ledge.y += dy;
}

void PetWidget::shiftWithWindow(int dx, int dy)
{
    m_pos += QPointF(dx, dy);
}

void PetWidget::fallOffWindow(const QString &line)
{
    qInfo().noquote() << "ledge: fell off a window";
    m_skipWindow = m_onWindow;
    m_onWindow = 0;
    m_vx = m_vy = 0;
    m_leaping = false;
    m_clickHop = false;
    m_tumble = true;
    if (!line.isEmpty())
        say(line, 90);
    setState(State::Fall);
}

bool PetWidget::landOnLedge(double prevY)
{
    if (!m_ledgesOn)
        return false;
    const double y = m_pos.y();
    const Ledge *hit = nullptr;
    for (const Ledge &l : qAsConst(m_ledges)) {
        const int top = l.y;
        if (l.window == m_skipWindow || prevY > top || y < top)
            continue;
        if (m_pos.x() < l.left + m_half * 0.3 || m_pos.x() > l.right - m_half * 0.3)
            continue;
        if (!hit || l.y < hit->y)
            hit = &l;
    }
    if (!hit)
        return false;
    m_pos.setY(hit->y);
    m_onWindow = hit->window;
    m_ledge = *hit;
    m_skipWindow = 0;
    qInfo().noquote() << "ledge: landed on a window top at y" << hit->y;
    return true;
}

bool PetWidget::tryLeapUp()
{
    const double floorY = m_pos.y();
    QScreen *here = QGuiApplication::screenAt(QPoint(int(m_pos.x()), int(floorY) - 20));
    QVector<int> options;
    for (int i = 0; i < m_ledges.size(); ++i) {
        const Ledge &l = m_ledges.at(i);
        const double h = floorY - l.y;
        const double lo = l.left + m_half, hi = l.right - m_half;
        if (h < 60 || h > 900 || hi <= lo)
            continue;
        if (hi < m_pos.x() - 350 || lo > m_pos.x() + 350)
            continue; // too far to the side
        if (QGuiApplication::screenAt(QPoint(int((lo + hi) / 2), l.y + 2)) != here)
            continue;
        options << i;
    }
    if (options.isEmpty())
        return false;
    const Ledge &l = m_ledges.at(options.at(QRandomGenerator::global()->bounded(options.size())));
    const double lo = l.left + m_half, hi = l.right - m_half;
    const double tx = qBound(lo, m_pos.x() + m_dir * (40 + rnd() * 160), hi);
    // Rise to `over` px above the window top, then drop onto it at tx.
    const double g = 0.9, over = 50, h = floorY - l.y;
    m_vy = -std::sqrt(2 * g * (h + over));
    const double frames = -m_vy / g + std::sqrt(2 * over / g);
    m_vx = (tx - m_pos.x()) / frames;
    if (qAbs(m_vx) > 0.3)
        m_dir = m_vx > 0 ? 1 : -1;
    m_leaping = true;
    m_skipWindow = 0;
    m_tumble = false;
    m_clickHop = false;
    setState(State::Fall);
    if (rnd() < 0.35)
        say(QStringLiteral("上去看看～"), 70);
    qInfo().noquote() << "ledge: leaping up" << int(h) << "px";
    return true;
}

void PetWidget::walkOnLedge()
{
    m_pos.rx() += m_dir * (m_cfg.demo ? 3.2 : 1.4);
    m_pos.setY(m_ledge.y);
    const double end = m_dir > 0 ? m_ledge.right : m_ledge.left;
    if ((m_pos.x() + m_dir * m_half * 0.35 - end) * m_dir < 0) {
        if (!m_cfg.demo && m_goalId.isEmpty() && rnd() < 0.004)
            startIdle(pickActivity());
        return;
    }
    // At the end of the window: on an errand always get down, otherwise sometimes turn back.
    if (m_goalId.isEmpty() && (m_ledgeStay || rnd() < 0.55)) {
        m_dir = -m_dir;
        if (rnd() < 0.3)
            startIdle(KittenAction::LookAround);
        return;
    }
    qInfo().noquote() << "ledge: hopped down";
    m_skipWindow = m_onWindow;
    m_vx = m_dir * 2.6;
    m_vy = -5;
    m_tumble = false;
    m_clickHop = false;
    setState(State::Fall);
}

void PetWidget::testDropOnWindow(const QString &title)
{
    if (!hasPet())
        return;
    const QVector<Ledge> all = Ledges::scan();
    refreshLedges();
    for (const Ledge &l : qAsConst(m_ledges)) {
        if (!l.title.contains(title))
            continue;
        // just above it: a short drop, so the tops of other windows above it are not in the way
        m_pos = QPointF((l.left + l.right) / 2.0, l.y - 20);
        m_vx = m_vy = 0;
        m_tumble = m_clickHop = m_leaping = false;
        m_skipWindow = 0;
        m_ledgeStay = true; // tests: stay up there (turn back at the ends) so the window can move it
        setState(State::Fall);
        syncWindow();
        qInfo().noquote() << "ledge test: dropping onto the test window at y" << l.y;
        return;
    }
    qInfo().noquote() << "ledge test: window not found among" << all.size() << "window tops";
}

int PetWidget::floorAt(double x) const
{
    const QRect d = desktop();
    const QPoint probe(qBound(d.left(), int(x), d.right()), int(m_pos.y()) - 20);
    QScreen *screen = QGuiApplication::screenAt(probe);
    if (!screen)
        screen = QGuiApplication::primaryScreen();
    return screen->availableGeometry().bottom() + 1;
}

void PetWidget::syncWindow()
{
    const int wx = qRound(m_pos.x() - kW / 2.0), wy = qRound(m_pos.y() - kFootY);
    // Window managers (X11: UOS, Kylin) keep a window from going above the top of the screen,
    // so a pet held up there would stop short of the cursor. Near the top the window stays at
    // the edge instead, and the pet is drawn higher inside it, in the room kept above its head.
    QScreen *screen = QGuiApplication::screenAt(QPoint(qRound(m_pos.x()), qRound(m_pos.y()) - 60));
    if (!screen)
        screen = QGuiApplication::primaryScreen();
    const int shift = qBound(0, screen->geometry().top() - wy, kFootY - 40);
    if (shift != m_shiftY) {
        m_shiftY = shift;
        update();
        updateInputMask();
    }
    move(wx, wy + shift);
}

void PetWidget::updateInputMask()
{
#ifndef Q_OS_WIN
    // X11: the window is shaped to what is drawn, so clicks beside the pet go through.
    // - With a compositor (UOS "特效模式") the soft edges blend like on Windows: the shape keeps
    //   every pixel that shows at all, grown by a few pixels (the shape follows the drawing only
    //   every third frame, and must not cut a walking frame).
    // - Without one (UOS "普通模式") partly transparent pixels cannot be blended: cut them at half
    //   alpha, cleanly (the default dithered mask leaves a ragged, speckled edge).
    const qint64 nowMs = QDateTime::currentMSecsSinceEpoch();
    if (nowMs - m_compositingCheckedMs > 3000) { // (the user can switch modes any time)
        m_compositingCheckedMs = nowMs;
        m_compositing = Ledges::compositing();
    }
    QImage image(size(), QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    QPainter p(&image);
    paintScene(p);
    p.end();
    if (!m_compositing) {
        setMask(QBitmap::fromImage(image.createAlphaMask(Qt::ThresholdAlphaDither)));
        return;
    }
    for (int y = 0; y < image.height(); ++y) { // anything visible counts (from 3% alpha: some packs
        QRgb *line = reinterpret_cast<QRgb *>(image.scanLine(y)); // carry an invisible 1-2 alpha
        for (int x = 0; x < image.width(); ++x)                   // box from background removal)
            line[x] = qAlpha(line[x]) >= 8 ? 0xff000000 : 0;
    }
    const QRegion drawn(QBitmap::fromImage(image.createAlphaMask(Qt::ThresholdAlphaDither)));
    const int grow = 4;
    QRegion shape = drawn;
    for (const QPoint &d : {QPoint(grow, 0), QPoint(-grow, 0), QPoint(0, grow), QPoint(0, -grow)})
        shape += drawn.translated(d);
    setMask(shape);
#endif
}

void PetWidget::changeEvent(QEvent *event)
{
    QWidget::changeEvent(event);
    // Some desktops show the desktop by minimising every window, the pet's too: it comes back.
    if (event->type() == QEvent::WindowStateChange && (windowState() & Qt::WindowMinimized) && hasPet()) {
        qInfo().noquote() << "pet window was minimised (show desktop?): showing it again";
        QTimer::singleShot(300, this, [this] {
            if (!hasPet())
                return;
            setWindowState(windowState() & ~Qt::WindowMinimized);
            show();
            raise();
        });
    }
}

void PetWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setCompositionMode(QPainter::CompositionMode_Source);
    p.fillRect(rect(), Qt::transparent);
    p.setCompositionMode(QPainter::CompositionMode_SourceOver);
    paintScene(p);
}

void PetWidget::paintScene(QPainter &p)
{
    m_bubbleRect = QRect();
    if (m_state == State::Away)
        return;
    p.setRenderHint(QPainter::Antialiasing);

    const QPointF foot(kW / 2.0, kFootY - m_shiftY); // (higher near the top of the screen: syncWindow)
    p.save();
    p.translate(foot);
    QPointF c; // top of the head
    if (m_cfg.sprites) {
        const double span = m_state == State::Idle ? m_idleFrames * 0.016 : Kitten::duration(m_action);
        const double speed = walkSpeed() * (m_playing && m_playMoving ? m_playSpeed : 1.0) / 1.4;
        // running in a game (chase): the run strip, if the pack has one (else a faster walk)
        const bool running = m_action == KittenAction::Walk && m_playing && m_playMoving && m_playSpeed >= 1.8
                             && !carrying();
        c = foot + m_cfg.sprites->paint(p, running ? KittenAction::Run : m_action, m_actionT, span, m_dir, m_time,
                                        carrying(), m_vy, speed);
    } else {
        c = foot + Kitten::paint(p, m_pose, m_petColor, m_dir, m_time, m_walkPhase, carrying());
    }
    p.restore();

    // the sprite art has its own ?, !, hearts and sparkles, but no "z" for sleeping
    if (m_cfg.sprites && m_action == KittenAction::Sleep) {
        QFont f = font();
        f.setBold(true);
        for (int i = 0; i < 3; ++i) {
            const double ph = std::fmod(m_time * 0.5 + i / 3.0, 1.0);
            f.setPointSizeF(7 + ph * 6);
            p.setFont(f);
            p.setPen(QColor(110, 70, 50, int(230 * (1 - ph))));
            p.drawText(c + QPointF(m_dir * (24 + ph * 16), 18 - ph * 28), QStringLiteral("z"));
        }
    }

    // scene effects above the head or at a contact point (see playEffect, playEffectAt)
    const qint64 nowMs = QDateTime::currentMSecsSinceEpoch();
    if (m_effect != Effect::None && nowMs < m_effectUntilMs) {
        p.save();
        p.setRenderHint(QPainter::Antialiasing);
        const QPointF base = m_effectAtPoint ? foot + QPointF(m_effectAt.x() * m_dir, m_effectAt.y()) : c;
        if (m_effect == Effect::Clap) { // a quick burst where the paws meet, then sparkles
            const double ph = qBound(0.0, (nowMs - m_effectStartMs) / 500.0, 1.0);
            p.setPen(QPen(QColor(246, 190, 60, int(255 * (1 - ph))), 2.4, Qt::SolidLine, Qt::RoundCap));
            for (int r = 0; r < 8; ++r) {
                const double a = r * 3.14159 / 4 + 0.2;
                const QPointF d(std::cos(a), std::sin(a));
                p.drawLine(base + d * (5 + ph * 12), base + d * (10 + ph * 20));
            }
        }
        for (int i = 0; i < 3; ++i) {
            const double ph = std::fmod(m_time * 0.7 + i / 3.0, 1.0); // 0 -> 1 while rising
            const QPointF at = base + QPointF((i - 1) * 16 + std::sin((ph + i) * 6.28) * 3, -6 - ph * 34);
            const int alpha = int(235 * (1 - ph));
            if (m_effect == Effect::Hearts) {
                const double k = 0.6 + ph * 0.4;
                QPainterPath heart(at + QPointF(0, 4 * k));
                heart.cubicTo(at + QPointF(-10 * k, -3 * k), at + QPointF(-5 * k, -11 * k), at + QPointF(0, -5 * k));
                heart.cubicTo(at + QPointF(5 * k, -11 * k), at + QPointF(10 * k, -3 * k), at + QPointF(0, 4 * k));
                p.setPen(Qt::NoPen);
                p.setBrush(QColor(236, 96, 110, alpha));
                p.drawPath(heart);
            } else if (m_effect == Effect::Sparkles || (m_effect == Effect::Clap && nowMs - m_effectStartMs > 350)) {
                const double r = 4 + 3 * std::sin(ph * 3.14);
                QPainterPath star;
                star.moveTo(at + QPointF(0, -r));
                star.quadTo(at, at + QPointF(r, 0));
                star.quadTo(at, at + QPointF(0, r));
                star.quadTo(at, at + QPointF(-r, 0));
                star.quadTo(at, at + QPointF(0, -r));
                p.setPen(Qt::NoPen);
                p.setBrush(QColor(246, 190, 60, alpha));
                p.drawPath(star);
            } else if (m_effect == Effect::Question && i == 1) {
                QFont f = font();
                f.setBold(true);
                f.setPointSizeF(13);
                p.setFont(f);
                p.setPen(QColor(110, 70, 50, 230));
                p.drawText(QRectF(c.x() - 10, c.y() - 34 + std::sin(m_time * 4) * 2, 20, 22), Qt::AlignCenter,
                           QStringLiteral("?"));
            }
        }
        p.restore();
    } else if (m_effect != Effect::None) {
        m_effect = Effect::None;
    }

    // knocking sound by the raised paw
    if (m_state == State::Knock && (m_stateFrames / 14) % 2) {
        QFont f = font();
        f.setPointSizeF(9);
        f.setBold(true);
        p.setFont(f);
        p.setPen(QColor(90, 90, 90));
        p.drawText(QRectF(foot.x() + m_dir * (m_half + 16) - 25, foot.y() - 50, 50, 18), Qt::AlignCenter,
                   QStringLiteral("咚"));
    }

    m_headTopGlobal = mapToGlobal(c.toPoint());

    // name tag: whose pet it is
    QFont tagFont = font();
    tagFont.setPointSizeF(8);
    p.setFont(tagFont);
    const QString tag = m_cfg.guest ? petLabel() : QStringLiteral("@") + m_cfg.name;
    const QFontMetricsF tfm(tagFont);
    QRectF tagRect(0, 0, tfm.boundingRect(tag).width() + 12, tfm.height() + 2);
    tagRect.moveCenter(QPointF(c.x(), c.y() - 4));
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(74, 52, 39, 210)); // warm dark brown, like the dialogs' text
    p.drawRoundedRect(tagRect, tagRect.height() / 2, tagRect.height() / 2);
    p.setPen(QColor(255, 244, 230));
    p.drawText(tagRect, Qt::AlignCenter, tag);

    // speech bubble: cream card with a soft shadow; tail and body are one shape
    if (!m_bubble.isEmpty()) {
        QFont bf = font();
        bf.setPointSizeF(9.5);
        QFont hf = bf;
        hf.setPointSizeF(8);
        const QFontMetricsF bfm(bf), hfm(hf);
        const QString hint = QStringLiteral("点一下关闭");
        const bool sticky = m_bubbleFrames < 0;
        const bool bar = m_bubbleProgress >= 0;
        const QRectF textRect = bfm.boundingRect(QRectF(0, 0, 200, 1000), Qt::TextWordWrap, m_bubble);
        qreal w = textRect.width();
        if (sticky)
            w = qMax(w, hfm.boundingRect(hint).width());
        if (bar)
            w = qMax(w, qreal(150));
        const qreal h = textRect.height() + (bar ? 12 : 0) + (sticky ? hfm.height() + 4 : 0);
        QRectF br(0, 0, w + 24, h + 18);
        br.moveCenter(QPointF(c.x(), 0));
        br.moveBottom(tagRect.top() - 11);
        if (br.top() < 4)
            br.moveTop(4);
        if (br.left() < 4)
            br.moveLeft(4);
        if (br.right() > kW - 4)
            br.moveRight(kW - 4);

        QPainterPath shape;
        shape.addRoundedRect(br, 12, 12);
        QPainterPath tail(QPointF(c.x() - 7, br.bottom() - 1));
        tail.lineTo(c.x() + 1, br.bottom() + 9);
        tail.lineTo(c.x() + 7, br.bottom() - 1);
        tail.closeSubpath();
        shape = shape.united(tail);

        p.setPen(Qt::NoPen);
        p.setBrush(QColor(90, 60, 40, 18));
        p.drawPath(shape.translated(0, 4));
        p.setBrush(QColor(90, 60, 40, 28));
        p.drawPath(shape.translated(0, 2));
        p.setBrush(QColor(255, 251, 245));
        p.setPen(QPen(QColor(234, 219, 201), 1));
        p.drawPath(shape);

        const QRectF inner = br.adjusted(12, 9, -12, -9);
        p.setFont(bf);
        p.setPen(QColor(74, 52, 39));
        p.drawText(QRectF(inner.left(), inner.top(), inner.width(), textRect.height()), Qt::TextWordWrap, m_bubble);
        qreal y = inner.top() + textRect.height();
        if (bar) {
            const QRectF track(inner.left(), y + 5, inner.width(), 6);
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(243, 228, 212));
            p.drawRoundedRect(track, 3, 3);
            QRectF fill = track;
            fill.setWidth(qMax(track.height(), track.width() * qBound(0.0, m_bubbleProgress, 1.0)));
            p.setBrush(QColor(240, 138, 60));
            p.drawRoundedRect(fill, 3, 3);
            y += 12;
        }
        if (sticky) {
            p.setFont(hf);
            p.setPen(QColor(183, 161, 144));
            p.drawText(QRectF(inner.left(), y + 4, inner.width(), hfm.height()), Qt::AlignLeft, hint);
        }
        m_bubbleRect = br.toAlignedRect();
    }
}
