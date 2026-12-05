#include "Play.h"
#include "PetWidget.h"

#include <QDateTime>
#include <QDebug>
#include <QRandomGenerator>

#include <algorithm>
#include <cmath>

namespace {
qint64 now() { return QDateTime::currentMSecsSinceEpoch(); }
double rnd() { return QRandomGenerator::global()->generateDouble(); }
} // namespace

Play::Play(std::function<PetWidget *()> own, std::function<QList<PetWidget *>()> guests, bool demo,
           QObject *parent)
    : QObject(parent)
    , m_own(std::move(own))
    , m_guests(std::move(guests))
    , m_demo(demo)
{
    connect(&m_lookTimer, &QTimer::timeout, this, &Play::look);
    m_lookTimer.start(1000);
    connect(&m_stepTimer, &QTimer::timeout, this, &Play::advance);
}

QString Play::pairKey(PetWidget *a, PetWidget *b) const
{
    QStringList ids{a->ownerId(), b->ownerId()};
    ids.sort();
    return ids.join('|');
}

// ---------------------------------------------------------------------------
// When to play

void Play::guestArrived(PetWidget *guest)
{
    m_toGreet << qMakePair(QPointer<PetWidget>(guest), now());
}

void Play::guestLeaving(PetWidget *guest)
{
    PetWidget *own = m_own();
    if (!m_scene.isEmpty() || !own || !own->canPlay() || !guest)
        return;
    const QPointer<PetWidget> g(guest);
    const int toward = guest->position().x() >= own->position().x() ? 1 : -1;
    begin(QStringLiteral("farewell"), {own}, {
        {[own, g, toward] {
             own->playFace(toward);
             own->playDo(KittenAction::Wave, 2.4);
             own->playSay(QStringLiteral("下次再来玩～"), 140);
             if (g)
                 g->playSay(QStringLiteral("拜拜～"), 120);
         },
         nullptr, 2400},
    });
}

void Play::cloneArrived(PetWidget *clone)
{
    PetWidget *own = m_own();
    if (!m_scene.isEmpty() || !own || !own->canPlay() || !clone)
        return;
    const int toward = clone->position().x() >= own->position().x() ? 1 : -1;
    begin(QStringLiteral("clone"), {own}, {
        {[own, toward] {
             own->playFace(toward);
             own->playDo(KittenAction::Wave, 1.8);
             own->playSay(QStringLiteral("辛苦啦～"), 110);
         },
         nullptr, 1800},
    });
}

void Play::force(const QString &scene)
{
    m_forced << scene;
}

void Play::look()
{
    if (!m_scene.isEmpty())
        return;
    PetWidget *own = m_own();
    const qint64 t = now();

    // a guest that just came in: say hello (if the own pet is home and free)
    for (int i = m_toGreet.size() - 1; i >= 0; --i) {
        PetWidget *g = m_toGreet[i].first;
        const qint64 age = t - m_toGreet[i].second;
        if (!g || age > 25000) {
            m_toGreet.removeAt(i);
            continue;
        }
        if (age > 800 && own && own->canPlay() && g->canPlay()) {
            m_toGreet.removeAt(i);
            startScene(QStringLiteral("greet"), own, g);
            return;
        }
    }

    // the pets free to play now
    QList<PetWidget *> free;
    if (own && own->canPlay())
        free << own;
    for (PetWidget *g : m_guests())
        if (g && g->canPlay())
            free << g;
    if (free.size() < 2)
        return;
    std::shuffle(free.begin(), free.end(), *QRandomGenerator::global());
    PetWidget *a = free.at(0), *b = free.at(1);

    if (!m_forced.isEmpty()) { // tests
        const QString scene = m_forced.takeFirst();
        startScene(scene, a, b);
        return;
    }

    // now and then, not the same two too often
    const qint64 gap = m_demo ? 6000 : 45000, pairGap = m_demo ? 12000 : 150000;
    if (t - m_lastSceneMs < gap || t - m_pairLast.value(pairKey(a, b)) < pairGap)
        return;
    if (rnd() > (m_demo ? 0.35 : 0.04))
        return;
    const double r = rnd();
    startScene(r < 0.2    ? QStringLiteral("sniff")
               : r < 0.45 ? QStringLiteral("chase")
               : r < 0.6  ? QStringLiteral("nap")
               : r < 0.8  ? QStringLiteral("nuzzle")
                          : QStringLiteral("highfive"),
               a, b);
}

// ---------------------------------------------------------------------------
// The scenes

Play::Step Play::meet(PetWidget *a, PetWidget *b, double gap, double speed)
{
    // walk towards each other and stop side by side, `gap` apart
    return {[a, b, gap, speed] {
                const double xa = a->position().x(), xb = b->position().x();
                const double mid = (xa + xb) / 2;
                const double half = (a->bodyHalfWidth() + b->bodyHalfWidth() + gap) / 2;
                const bool aLeft = xa <= xb;
                a->playWalkTo(mid + (aLeft ? -half : half), speed);
                b->playWalkTo(mid + (aLeft ? half : -half), speed);
            },
            [a, b] { return a->playArrived() && b->playArrived(); }, 12000};
}

Play::Step Play::meetAt(PetWidget *a, PetWidget *b, const QString &pa, const QString &pb, double press, double speed)
{
    // side by side and facing each other, with the two contact points (nose, paw, cheek) together
    return {[a, b, pa, pb, press, speed] {
                const double xa = a->position().x(), xb = b->position().x();
                const double mid = (xa + xb) / 2;
                const double apart = qMax(12.0, a->contactPoint(pa).x() + b->contactPoint(pb).x() - press);
                const bool aLeft = xa <= xb;
                a->playWalkTo(mid + (aLeft ? -apart : apart) / 2, speed);
                b->playWalkTo(mid + (aLeft ? apart : -apart) / 2, speed);
            },
            [a, b] { return a->playArrived() && b->playArrived(); }, 12000};
}

Play::Step Play::faceEachOther(PetWidget *a, PetWidget *b, const QString &pa, const QString &pb)
{
    return {[a, b, pa, pb] {
                const bool aLeft = a->position().x() <= b->position().x();
                a->playFace(aLeft ? 1 : -1);
                b->playFace(aLeft ? -1 : 1);
                // how far apart the contact points ended up (tests: about 0 is touching,
                // negative is pressing into the other)
                const double ta = a->position().x() + a->facing() * a->contactPoint(pa).x();
                const double tb = b->position().x() + b->facing() * b->contactPoint(pb).x();
                qInfo().noquote() << QStringLiteral("play: touch %1-%2 gap %3 px").arg(pa, pb).arg(qRound((tb - ta) * a->facing()));
            },
            nullptr, 150};
}

namespace {
// where a's contact point meets b's: from a's feet, facing b (what playEffectAt takes)
QPointF between(PetWidget *a, PetWidget *b, const QString &pa, const QString &pb)
{
    const QPointF ca = a->contactPoint(pa), cb = b->contactPoint(pb);
    const double apart = std::abs(b->position().x() - a->position().x());
    return QPointF(apart / 2, (ca.y() + cb.y()) / 2 + (b->position().y() - a->position().y()) / 2);
}
} // namespace

bool Play::startScene(const QString &scene, PetWidget *a, PetWidget *b)
{
    if (!a || !b || a == b)
        return false;
    QList<Step> steps;
    if (scene == "greet") { // a: the host, b: the guest
        steps << meet(a, b, 14, 1.3)
              << Step{[a, b] {
                          a->playDo(KittenAction::Wave, 2.6);
                          a->playSay(QStringLiteral("欢迎来玩～"), 150);
                          a->playEffect(PetWidget::Effect::Hearts, 2.4);
                          b->playDo(KittenAction::Happy, 2.6);
                          b->playSay(QStringLiteral("你好呀！"), 150);
                          b->playEffect(PetWidget::Effect::Hearts, 2.4);
                      },
                      nullptr, 2700};
    } else if (scene == "sniff") {
        steps << meet(a, b, 2, 1.0)
              << Step{[a, b] {
                          a->playDo(KittenAction::Curious, 1.6);
                          a->playEffect(PetWidget::Effect::Question, 1.5);
                          b->playDo(KittenAction::Surprised, 1.2);
                      },
                      nullptr, 1600}
              << Step{[a, b] {
                          b->playDo(KittenAction::Happy, 1.8);
                          b->playEffect(PetWidget::Effect::Sparkles, 1.6);
                          a->playDo(KittenAction::Love, 1.8);
                          a->playSay(QStringLiteral("闻闻～是朋友！"), 110);
                      },
                      nullptr, 1900};
    } else if (scene == "chase") { // a chases b
        const int away = b->position().x() >= a->position().x() ? 1 : -1;
        steps << meet(a, b, 40, 1.0)
              << Step{[a, b, away] { // "come and play!"
                          a->playFace(away);
                          b->playFace(-away);
                          a->playDo(KittenAction::PlayBow, 1.4);
                          a->playSay(QStringLiteral("来玩呀！"), 90);
                      },
                      nullptr, 1400}
              << Step{[a, b, away] {
                          a->playDo(KittenAction::Pounce, 1.0);
                          b->playDo(KittenAction::Surprised, 0.9);
                          b->playSay(QStringLiteral("哇！"), 60);
                      },
                      nullptr, 1000}
              << Step{[a, b, away] {
                          const double run = 220 + rnd() * 120;
                          const double tb = b->position().x() + away * run;
                          b->playWalkTo(tb, 2.4);
                          a->playWalkTo(tb - away * (a->bodyHalfWidth() + b->bodyHalfWidth() + 6), 2.0);
                      },
                      [a, b] { return a->playArrived() && b->playArrived(); }, 8000}
              << Step{[a, b] {
                          a->playDo(KittenAction::Happy, 1.8);
                          a->playSay(QStringLiteral("抓到啦～"), 110);
                          a->playEffect(PetWidget::Effect::Sparkles, 1.6);
                          b->playDo(KittenAction::Happy, 1.8);
                          b->playSay(QStringLiteral("哈哈哈"), 110);
                      },
                      nullptr, 1900};
    } else if (scene == "nap") {
        const double napSeconds = m_demo ? 5 : 18 + rnd() * 14;
        steps << meet(a, b, 0, 0.9)
              << Step{[a] { a->playSay(QStringLiteral("有点困了…"), 90); }, nullptr, 900}
              << Step{[a, b, napSeconds] {
                          a->playDo(KittenAction::Sleep, napSeconds);
                          b->playDo(KittenAction::Sleep, napSeconds);
                      },
                      nullptr, int(napSeconds * 1000)}
              << Step{[a, b] {
                          a->playDo(KittenAction::Stretch, 1.6);
                          b->playDo(KittenAction::Yawn, 1.6);
                      },
                      nullptr, 1700};
    } else if (scene == "nuzzle") {
        // a rubs its face against b's cheek (pressing in a little); b sits face-on and enjoys it.
        // Face-on art is not mirrored: coming from the left, a meets the cheek on b's left.
        const QString nose = QStringLiteral("nose");
        const QString cheek = a->position().x() <= b->position().x() ? QStringLiteral("cheekLeft") : QStringLiteral("cheek");
        steps << meetAt(a, b, nose, cheek, 6, 1.0) << faceEachOther(a, b, nose, cheek)
              << Step{[a, b, nose, cheek] {
                          a->raise(); // its face over the other's cheek
                          a->playDo(KittenAction::Nuzzle, 2.6);
                          a->playSay(QStringLiteral("蹭蹭～"), 120);
                          b->playDo(KittenAction::Petted, 2.6);
                          b->playEffectAt(PetWidget::Effect::Hearts, 2.4, between(b, a, cheek, nose));
                      },
                      nullptr, 2700}
              << Step{[a, b] {
                          a->playDo(KittenAction::Happy, 1.4);
                          b->playDo(KittenAction::Happy, 1.4);
                          b->playSay(QStringLiteral("好舒服～"), 90);
                      },
                      nullptr, 1500};
    } else if (scene == "highfive") {
        const QString paw = QStringLiteral("paw");
        steps << meetAt(a, b, paw, paw, 3, 1.1) << faceEachOther(a, b, paw, paw)
              << Step{[a] { a->playSay(QStringLiteral("击个掌！"), 80); }, nullptr, 700}
              << Step{[a, b] {
                          a->playDo(KittenAction::HighFive, 1.6);
                          b->playDo(KittenAction::HighFive, 1.6);
                      },
                      nullptr, 1050}
              << Step{[a, b] { // the paws meet
                          a->playEffectAt(PetWidget::Effect::Clap, 1.4, between(a, b, QStringLiteral("paw"), QStringLiteral("paw")));
                          b->playSay(QStringLiteral("耶！"), 80);
                      },
                      nullptr, 650}
              << Step{[a, b] {
                          a->playDo(KittenAction::Happy, 1.5);
                          b->playDo(KittenAction::Happy, 1.5);
                      },
                      nullptr, 1600};
    } else {
        qInfo().noquote() << "play: unknown scene" << scene;
        return false;
    }
    m_pairLast.insert(pairKey(a, b), now());
    begin(scene, {a, b}, steps);
    return true;
}

// ---------------------------------------------------------------------------
// Running a scene

void Play::begin(const QString &scene, const QList<PetWidget *> &cast, const QList<Step> &steps)
{
    m_scene = scene;
    m_cast.clear();
    QStringList names;
    for (PetWidget *p : cast) {
        p->playBegin();
        m_cast << p;
        names << p->label();
        // (disconnected again in finish() / abort())
        connect(p, &PetWidget::playAborted, this, [this] { abort(QStringLiteral("a pet was taken away")); });
    }
    m_steps = steps;
    m_step = -1;
    m_lastSceneMs = now();
    qInfo().noquote() << "play:" << scene << names.join(QStringLiteral(" & "));
    m_stepTimer.start(100);
    advance();
}

void Play::advance()
{
    if (m_scene.isEmpty())
        return;
    for (const QPointer<PetWidget> &p : qAsConst(m_cast))
        if (!p || !p->playing()) {
            abort(QStringLiteral("a pet left the scene"));
            return;
        }
    if (m_step >= 0) {
        const Step &s = m_steps.at(m_step);
        const bool timeUp = m_stepClock.elapsed() >= s.ms;
        if (!timeUp && !(s.done && s.done()))
            return;
    }
    if (++m_step >= m_steps.size()) {
        finish();
        return;
    }
    m_stepClock.restart();
    m_steps.at(m_step).start();
}

void Play::finish()
{
    qInfo().noquote() << "play: done" << m_scene;
    // off in different directions
    QList<PetWidget *> cast;
    for (const QPointer<PetWidget> &p : qAsConst(m_cast))
        if (p)
            cast << p;
    std::sort(cast.begin(), cast.end(), [](PetWidget *x, PetWidget *y) { return x->position().x() < y->position().x(); });
    for (int i = 0; i < cast.size(); ++i) {
        disconnect(cast[i], &PetWidget::playAborted, this, nullptr);
        cast[i]->playEnd(cast.size() > 1 ? (i == 0 ? -1 : 1) : (rnd() < 0.5 ? -1 : 1));
    }
    m_scene.clear();
    m_cast.clear();
    m_steps.clear();
    m_stepTimer.stop();
    m_lastSceneMs = now();
}

void Play::abort(const QString &why)
{
    if (m_scene.isEmpty())
        return;
    qInfo().noquote() << "play: interrupted" << m_scene << "(" + why + ")";
    for (const QPointer<PetWidget> &p : qAsConst(m_cast))
        if (p) {
            disconnect(p, &PetWidget::playAborted, this, nullptr);
            p->playEnd(rnd() < 0.5 ? -1 : 1);
        }
    m_scene.clear();
    m_cast.clear();
    m_steps.clear();
    m_stepTimer.stop();
    m_lastSceneMs = now();
}
