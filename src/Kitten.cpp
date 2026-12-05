#include "Kitten.h"

#include <QPainter>
#include <QPainterPath>
#include <QtMath>

#include <algorithm>
#include <cmath>

namespace {

const double kLine = 2.4; // outline width

double lerp(double a, double b, double k) { return a + (b - a) * k; }
QPointF lerpP(const QPointF &a, const QPointF &b, double k) { return a + (b - a) * k; }
double ease(double x)
{
    x = qBound(0.0, x, 1.0);
    return x * x * (3 - 2 * x);
}
// 0 -> 1 -> 0 over [0, d]: rises for r seconds, holds, falls for r seconds.
double envelope(double t, double d, double r)
{
    if (t < r)
        return ease(t / r);
    if (t > d - r)
        return ease((d - t) / r);
    return 1;
}
QColor mix(const QColor &a, const QColor &b, double k)
{
    return QColor::fromRgbF(lerp(a.redF(), b.redF(), k), lerp(a.greenF(), b.greenF(), k),
                            lerp(a.blueF(), b.blueF(), k));
}
// Unit vector: 0 degrees points straight back (-x), +90 points up.
QPointF dirVec(double deg)
{
    const double r = qDegreesToRadians(deg);
    return QPointF(-std::cos(r), -std::sin(r));
}

struct Palette
{
    QColor base, baseShade, patch, stripe, outline, pink, blush, eye, mouth, scarf;
};

Palette palette(const QColor &coat)
{
    Palette c;
    c.base = QColor(255, 247, 234);
    c.baseShade = QColor(238, 224, 206);
    c.patch = mix(coat, c.base, 0.28);
    c.stripe = mix(coat, QColor(175, 92, 30), 0.22);
    c.outline = QColor(92, 58, 42);
    c.pink = QColor(247, 164, 152);
    c.blush = QColor(247, 138, 128, 115);
    c.eye = QColor(40, 27, 21);
    c.mouth = QColor(176, 66, 62);
    c.scarf = QColor(156, 82, 60);
    return c;
}

QPen outlinePen(const Palette &c, double width = kLine)
{
    return QPen(c.outline, width, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
}

QPainterPath segment(const QPointF &a, const QPointF &b)
{
    QPainterPath path(a);
    path.lineTo(b);
    return path;
}

// Thick rounded stroke with an outline, used for legs and the tail.
void limb(QPainter &p, const QPainterPath &path, double width, const Palette &c, const QColor &fill)
{
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(c.outline, width + 2 * kLine, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.drawPath(path);
    p.setPen(QPen(fill, width, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.drawPath(path);
}

void leg(QPainter &p, const QPointF &top, const QPointF &end, const Palette &c, bool far)
{
    limb(p, segment(top, end), 9.5, c, far ? c.baseShade : c.base);
    p.setPen(outlinePen(c, kLine * 0.85));
    p.setBrush(far ? c.baseShade : c.base);
    p.drawEllipse(end, 5.8, 4.3);
}

void tail(QPainter &p, const QPainterPath &path, const Palette &c)
{
    limb(p, path, 10, c, c.patch);
    QPen bands(c.stripe, 10, Qt::CustomDashLine, Qt::FlatCap);
    bands.setDashPattern(QVector<qreal>{0.42, 0.62});
    p.setPen(bands);
    p.drawPath(path);
    p.setPen(Qt::NoPen);
    p.setBrush(c.stripe);
    p.drawEllipse(path.pointAtPercent(1.0), 4.6, 4.6); // darker tip
}

void scarf(QPainter &p, const QPointF &neck, double width, const Palette &c)
{
    QPolygonF tri;
    tri << neck + QPointF(-width / 2, 0) << neck + QPointF(width / 2, 0) << neck + QPointF(0, width * 0.5);
    p.setPen(outlinePen(c));
    p.setBrush(c.scarf);
    p.drawPolygon(tri);
    const QPointF pp = neck + QPointF(0, width * 0.2);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(255, 244, 232));
    p.drawEllipse(pp + QPointF(0, 1.7), 2.7, 2.2);
    p.drawEllipse(pp + QPointF(-2.8, -1.5), 1.1, 1.25);
    p.drawEllipse(pp + QPointF(0, -2.4), 1.1, 1.25);
    p.drawEllipse(pp + QPointF(2.8, -1.5), 1.1, 1.25);
}

// Front-facing head centred on the origin. faceBase shifts the face towards the facing side.
void head(QPainter &p, const KittenPose &k, const Palette &c, double time, double faceBase, bool note)
{
    auto ear = [&](double side) {
        p.save();
        p.translate(side * 14, -13);
        p.rotate(side * (12 - k.ears));
        const QPointF apex(side * 2.5, -17);
        QPainterPath outer(QPointF(-10, 5));
        outer.lineTo(apex + QPointF(-2.8, 3.6));
        outer.quadTo(apex, apex + QPointF(2.8, 3.6));
        outer.lineTo(QPointF(10, 5));
        outer.closeSubpath();
        p.setPen(outlinePen(c));
        p.setBrush(c.patch);
        p.drawPath(outer);
        const QPointF ia = apex * 0.6;
        QPainterPath inner(QPointF(-5.5, 3.5));
        inner.lineTo(ia + QPointF(-1.6, 2.6));
        inner.quadTo(ia, ia + QPointF(1.6, 2.6));
        inner.lineTo(QPointF(5.5, 3.5));
        inner.closeSubpath();
        p.setPen(Qt::NoPen);
        p.setBrush(c.pink);
        p.drawPath(inner);
        p.restore();
    };
    ear(-1);
    ear(1);

    QPainterPath shape;
    shape.addEllipse(QPointF(0, 0), 26, 21.5);
    QPainterPath cheeks;
    cheeks.addEllipse(QPointF(-19.5, 6.5), 9, 7.5);
    cheeks.addEllipse(QPointF(19.5, 6.5), 9, 7.5);
    shape = shape.united(cheeks);
    p.setPen(Qt::NoPen);
    p.setBrush(c.base);
    p.drawPath(shape);

    p.save();
    p.setClipPath(shape);
    p.setBrush(c.patch);
    p.drawEllipse(QPointF(0, -19), 22, 10.5); // orange cap
    p.setPen(QPen(c.stripe, 2.6, Qt::SolidLine, Qt::RoundCap));
    for (double x : {-6.5, 0.0, 6.5})
        p.drawLine(QPointF(x, -22), QPointF(x * 0.85, -13.5));
    for (double s : {-1.0, 1.0}) { // cheek stripes
        p.drawLine(QPointF(s * 29, -1.5), QPointF(s * 22.5, -0.5));
        p.drawLine(QPointF(s * 29, 3.5), QPointF(s * 23, 4));
    }
    p.restore();
    p.setPen(outlinePen(c));
    p.setBrush(Qt::NoBrush);
    p.drawPath(shape);

    const double fx = faceBase + k.lookX * 2.2;
    const QPointF look(k.lookX * 1.2, k.lookY * 1.2);
    const bool blinking = std::fmod(time, 3.9) < 0.12;
    const double open = blinking ? 0 : k.eyeOpen;

    p.setPen(Qt::NoPen);
    p.setBrush(c.blush);
    p.drawEllipse(QPointF(fx - 18.5, 8), 5.3, 3.3);
    p.drawEllipse(QPointF(fx + 18.5, 8), 5.3, 3.3);

    for (int s : {-1, 1}) {
        const QPointF e(fx + s * 10.5, 1.5);
        if (k.happy >= 0.5 || (open < 0.2 && k.surprise < 0.5)) {
            QPainterPath lid;
            if (k.happy >= 0.5) { // ^
                lid.moveTo(e + QPointF(-5, 2));
                lid.quadTo(e + QPointF(0, -4.8), e + QPointF(5, 2));
            } else { // closed, content
                lid.moveTo(e + QPointF(-5, 0));
                lid.quadTo(e + QPointF(0, 3.6), e + QPointF(5, 0));
            }
            p.setPen(QPen(c.eye, 2.6, Qt::SolidLine, Qt::RoundCap));
            p.setBrush(Qt::NoBrush);
            p.drawPath(lid);
        } else if (k.surprise >= 0.5) {
            p.setPen(QPen(c.eye, 1.8));
            p.setBrush(Qt::white);
            p.drawEllipse(e, 6, 6.6);
            p.setPen(Qt::NoPen);
            p.setBrush(c.eye);
            p.drawEllipse(e + look * 0.6, 2.7, 3);
        } else {
            p.setPen(Qt::NoPen);
            p.setBrush(c.eye);
            p.drawEllipse(e + look, 5.6, 6.4 * open);
            p.setBrush(Qt::white);
            p.drawEllipse(e + look + QPointF(1.9, -2.5 * open), 2.3, 2.3 * std::max(open, 0.5));
            p.drawEllipse(e + look + QPointF(-1.9, 2.4 * open), 1.0, 1.0);
        }
    }

    p.setPen(Qt::NoPen);
    p.setBrush(c.pink.darker(108));
    p.drawEllipse(QPointF(fx, 5.6), 2.0, 1.45); // nose

    if (k.surprise >= 0.5) {
        p.setPen(outlinePen(c, 1.4));
        p.setBrush(c.mouth);
        p.drawEllipse(QPointF(fx, 10.5), 2.1, 2.5);
    } else if (k.mouth < 0.08) {
        QPainterPath w(QPointF(fx - 3.8, 7.6));
        w.quadTo(QPointF(fx - 1.9, 10.2), QPointF(fx, 7.9));
        w.quadTo(QPointF(fx + 1.9, 10.2), QPointF(fx + 3.8, 7.6));
        p.setPen(outlinePen(c, 1.5));
        p.setBrush(Qt::NoBrush);
        p.drawPath(w);
    } else {
        const double hw = 3 + k.mouth * 2.4;
        const double h = 3.2 + k.mouth * 7;
        const QRectF r(fx - hw, 7.3 - h, 2 * hw, 2 * h);
        p.setPen(outlinePen(c, 1.5));
        p.setBrush(c.mouth);
        p.drawChord(r, 180 * 16, 180 * 16); // lower half: an open smile
        p.save();
        QPainterPath clip;
        clip.moveTo(r.left(), r.center().y());
        clip.arcTo(r, 180, 180);
        clip.closeSubpath();
        p.setClipPath(clip);
        p.setPen(Qt::NoPen);
        p.setBrush(c.pink);
        p.drawEllipse(QPointF(fx, 7.3 + h * 0.95), hw * 0.7, h * 0.45);
        p.restore();
    }
    if (k.tongue > 0.1) {
        p.setPen(Qt::NoPen);
        p.setBrush(c.pink);
        p.drawEllipse(QPointF(fx + 0.8, 10.8), 2.2, 1.6 * k.tongue + 0.5);
    }

    if (note) { // held in the mouth
        p.save();
        p.translate(fx + 7, 12);
        p.rotate(12);
        p.setPen(QPen(QColor(140, 130, 120), 1));
        p.setBrush(QColor(255, 252, 232));
        p.drawRect(QRectF(-2, -4, 15, 11));
        p.drawLine(QPointF(1, -0.5), QPointF(10, -0.5));
        p.drawLine(QPointF(1, 2.5), QPointF(8, 2.5));
        p.restore();
    }
}

void drawMark(QPainter &p, KittenMark mark, const QPointF &headTop, int dir, double time, const Palette &c)
{
    const QPointF m = headTop + QPointF(dir * 25, 10);
    QFont f = p.font();
    f.setBold(true);
    switch (mark) {
    case KittenMark::None:
        break;
    case KittenMark::Zzz:
        for (int i = 0; i < 3; ++i) {
            const double ph = std::fmod(time * 0.5 + i / 3.0, 1.0);
            f.setPointSizeF(7 + ph * 6);
            p.setFont(f);
            QColor col = c.outline;
            col.setAlpha(int(230 * (1 - ph)));
            p.setPen(col);
            p.drawText(headTop + QPointF(dir * (14 + ph * 16), 24 - ph * 28), QStringLiteral("z"));
        }
        break;
    case KittenMark::Question:
    case KittenMark::Exclaim:
        f.setPointSizeF(15);
        p.setFont(f);
        p.setPen(mark == KittenMark::Question ? c.outline : QColor(232, 72, 58));
        p.drawText(m + QPointF(-4, -2 * std::abs(std::sin(time * 4))),
                   mark == KittenMark::Question ? QStringLiteral("?") : QStringLiteral("!"));
        break;
    case KittenMark::Heart: {
        const double s = 1 + 0.12 * std::sin(time * 6);
        p.save();
        p.translate(m + QPointF(0, -6 - 2 * std::abs(std::sin(time * 3))));
        p.scale(s, s);
        QPainterPath heart(QPointF(0, 4));
        heart.cubicTo(QPointF(-10, -3), QPointF(-5, -11), QPointF(0, -5));
        heart.cubicTo(QPointF(5, -11), QPointF(10, -3), QPointF(0, 4));
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(244, 136, 148));
        p.drawPath(heart);
        p.restore();
        break;
    }
    case KittenMark::Sparkle: {
        const double pulse = 0.75 + 0.25 * std::sin(time * 10);
        p.setPen(QPen(QColor(245, 190, 55), 2.6, Qt::SolidLine, Qt::RoundCap));
        const QPointF o = m + QPointF(-dir * 6, 6);
        for (double a : {-70.0, -35.0, 0.0}) {
            const double r = qDegreesToRadians(a);
            const QPointF d(dir * std::cos(r), std::sin(r));
            p.drawLine(o + d * 5, o + d * (5 + 7 * pulse));
        }
        break;
    }
    }
}

} // namespace

namespace Kitten {

double duration(KittenAction action)
{
    switch (action) {
    case KittenAction::Groom: return 3.0;
    case KittenAction::Stretch: return 2.6;
    case KittenAction::Yawn: return 2.2;
    case KittenAction::Wave: return 1.8;
    case KittenAction::Land: return 0.28;
    case KittenAction::Happy: return 1.6;
    case KittenAction::Curious: return 1.8;
    case KittenAction::Surprised: return 1.4;
    case KittenAction::Love: return 2.2;
    case KittenAction::SitDown: return 0.45;
    case KittenAction::StandUp: return 0.45;
    case KittenAction::Peek: return 0.9;
    case KittenAction::StickNote: return 1.4;
    case KittenAction::Sad: return 2.0;
    case KittenAction::Roll: return 2.4;
    case KittenAction::Pounce: return 1.3;
    case KittenAction::Nuzzle: return 2.4;
    case KittenAction::PlayBow: return 1.4;
    case KittenAction::HighFive: return 1.2;
    default: return 0;
    }
}

KittenPose pose(KittenAction action, double t)
{
    KittenPose k;
    auto front = [&k] {
        k.front = 1;
        k.lookX = 0;
        k.tailSwish = 7;
    };

    switch (action) {
    case KittenAction::Walk:
        k.walk = 1;
        k.tailAngle = 70;
        k.tailCurl = 26;
        k.tailSwish = 8;
        k.lookX = 0.5;
        break;
    case KittenAction::Stand:
        k.tailAngle = 72;
        k.tailCurl = 30;
        k.tailSwish = 12;
        break;
    case KittenAction::Sit:
        front();
        break;
    case KittenAction::LookAround: {
        front();
        const double s = std::sin(t * 1.4);
        k.lookX = s;
        k.headTilt = s * 9;
        k.ears = std::abs(s) * 5;
        break;
    }
    case KittenAction::Groom: {
        front();
        const double e = envelope(t, 3.0, 0.35);
        const double lick = std::sin(t * 9);
        k.pawRaise = e;
        k.pawX = -6;
        k.pawY = -24 + lick * 1.6 * e;
        k.headTilt = 10 * e;
        k.headY = 2 * e;
        k.eyeOpen = 1 - e;
        k.tongue = e * (0.5 + 0.5 * lick);
        break;
    }
    case KittenAction::Stretch: {
        const double e = envelope(t, 2.6, 0.6);
        k.bodyAngle = 13 * e;
        k.frontReach = 14 * e;
        k.headY = 7 * e;
        k.tailAngle = 72 + 16 * e;
        k.tailCurl = 30 - 26 * e;
        k.eyeOpen = 1 - 0.9 * e;
        k.mouth = 0.45 * e;
        k.ears = -12 * e;
        break;
    }
    case KittenAction::Yawn: {
        front();
        const double e = envelope(t, 2.2, 0.5);
        k.mouth = e;
        k.eyeOpen = 1 - e;
        k.headTilt = -9 * e;
        k.headY = -2 * e;
        k.ears = -12 * e;
        break;
    }
    case KittenAction::Sleep:
        k.legTuck = 1;
        k.bodyDrop = 8;
        k.squash = 0.08;
        k.headX = -4;
        k.headY = 14;
        k.headTilt = 6;
        k.eyeOpen = 0;
        k.lookX = 0;
        k.tailAngle = -12;
        k.tailCurl = -38;
        k.tailSwish = 2;
        k.ears = -4;
        k.mark = KittenMark::Zzz;
        break;
    case KittenAction::Knock:
        k.tailAngle = 76;
        k.tailCurl = 16;
        k.tailSwish = 14;
        k.pawRaise = 1;
        k.pawX = 12 + std::abs(std::sin(t * 7)) * 4;
        k.pawY = -9;
        k.lookX = 1;
        k.ears = 6;
        break;
    case KittenAction::Wave:
        front();
        k.pawRaise = envelope(t, 1.8, 0.25);
        k.pawX = 16 + std::sin(t * 12) * 3;
        k.pawY = -34;
        k.happy = 1;
        k.mouth = 0.4;
        break;
    case KittenAction::Jump:
        k.hang = 0.35;
        k.legTuck = 0.3;
        k.squash = -0.12;
        k.happy = 1;
        k.mouth = 0.45;
        k.tailAngle = 80;
        k.tailCurl = 20;
        break;
    case KittenAction::Fall:
        k.hang = 0.7;
        k.squash = -0.06;
        k.ears = -12;
        k.lookY = 1;
        k.mouth = 0.2;
        k.tailAngle = 85;
        k.tailCurl = 10;
        k.tailSwish = 18;
        break;
    case KittenAction::Land: {
        const double e = 1 - std::min(1.0, t / 0.28);
        k.squash = 0.3 * e;
        k.ears = -8 * e;
        k.tailAngle = 70;
        break;
    }
    case KittenAction::Dangle:
        k.hang = 1;
        k.bodyAngle = -60;
        k.bodyDrop = -4;
        k.headX = -6;
        k.headY = 6;
        k.lookY = 0.4;
        k.ears = -16;
        k.mouth = 0.15;
        k.tailAngle = -80;
        k.tailCurl = 6;
        k.tailSwish = 16;
        break;
    case KittenAction::Happy:
        front();
        k.bodyDrop = -std::abs(std::sin(t * 6)) * 4;
        k.happy = 1;
        k.mouth = 0.65;
        k.ears = 4;
        k.tailSwish = 16;
        k.mark = KittenMark::Sparkle;
        break;
    case KittenAction::Curious:
        front();
        k.headTilt = 14 * envelope(t, 1.8, 0.3);
        k.lookX = 0.5;
        k.lookY = -0.3;
        k.ears = 6;
        k.mark = KittenMark::Question;
        break;
    case KittenAction::Surprised:
        front();
        k.surprise = 1;
        k.bodyDrop = -3 * envelope(t, 1.4, 0.15);
        k.ears = 10;
        k.mark = KittenMark::Exclaim;
        break;
    case KittenAction::Love:
        front();
        k.happy = 1;
        k.mouth = 0.2;
        k.headTilt = -8;
        k.bodyDrop = 1;
        k.tailSwish = 14;
        k.mark = KittenMark::Heart;
        break;
    // second batch: the code-drawn kitten approximates them with existing poses
    case KittenAction::SitDown:
    case KittenAction::StandUp:
        return pose(KittenAction::Sit, t);
    case KittenAction::Petted:
        return pose(KittenAction::Love, t);
    case KittenAction::Peek:
        k = pose(KittenAction::Stand, t);
        k.lookX = 1;
        k.ears = 6;
        break;
    case KittenAction::StickNote:
        return pose(KittenAction::Wave, t);
    case KittenAction::Sad:
        front();
        k.ears = -16;
        k.eyeOpen = 0.6;
        k.lookY = 1;
        k.tailSwish = 2;
        break;
    case KittenAction::Roll:
        return pose(KittenAction::Happy, t);
    case KittenAction::Pounce:
        return pose(KittenAction::Jump, t);
    // third batch
    case KittenAction::Nuzzle:
        k = pose(KittenAction::Stand, t);
        k.headX = 4 + std::sin(t * 5) * 2;
        k.headTilt = std::sin(t * 5) * 6;
        k.happy = 1;
        k.lookX = 1;
        k.mark = KittenMark::Heart;
        break;
    case KittenAction::PlayBow:
        k = pose(KittenAction::Stand, t);
        k.bodyAngle = 14;
        k.frontReach = 1;
        k.tailAngle = 85;
        k.tailSwish = 16;
        k.happy = 1;
        k.mouth = 0.4;
        k.lookX = 1;
        break;
    case KittenAction::Run:
        k = pose(KittenAction::Walk, t);
        k.walk = 1.5;
        k.ears = -6;
        k.tailAngle = 40;
        break;
    case KittenAction::Water: // (the code-drawn kitten: knocking pose, the can is drawn by PetWidget)
        k = pose(KittenAction::Knock, 0.3);
        k.lookY = 0.6;
        break;
    case KittenAction::Harvest: // reaching up for it
        k = pose(KittenAction::Knock, 0.3);
        k.lookY = -0.6;
        break;
    case KittenAction::Sniff: // nose to the ground
        k = pose(KittenAction::Peek, t);
        k.lookY = 1;
        break;
    case KittenAction::HighFive:
        k = pose(KittenAction::Wave, t);
        k.pawX = 22;
        k.pawY = -40;
        k.lookX = 1;
        break;
    }
    return k;
}

KittenPose blend(const KittenPose &a, const KittenPose &b, double k)
{
    k = ease(k);
    KittenPose r;
#define LANPET_BLEND(f) r.f = lerp(a.f, b.f, k)
    LANPET_BLEND(front); LANPET_BLEND(bodyAngle); LANPET_BLEND(bodyDrop); LANPET_BLEND(squash);
    LANPET_BLEND(legTuck); LANPET_BLEND(hang); LANPET_BLEND(walk); LANPET_BLEND(frontReach);
    LANPET_BLEND(pawRaise); LANPET_BLEND(pawX); LANPET_BLEND(pawY); LANPET_BLEND(headX);
    LANPET_BLEND(headY); LANPET_BLEND(headTilt); LANPET_BLEND(lookX); LANPET_BLEND(lookY);
    LANPET_BLEND(eyeOpen); LANPET_BLEND(happy); LANPET_BLEND(surprise); LANPET_BLEND(mouth);
    LANPET_BLEND(tongue); LANPET_BLEND(ears); LANPET_BLEND(tailAngle); LANPET_BLEND(tailCurl);
    LANPET_BLEND(tailSwish);
#undef LANPET_BLEND
    r.mark = k < 0.5 ? a.mark : b.mark;
    return r;
}

QPointF paint(QPainter &p, const KittenPose &k, const QColor &coat, int dir, double time,
              double walkPhase, bool carryingNote)
{
    const Palette c = palette(coat);
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    p.scale(dir, 1); // everything below is drawn facing right

    const bool asleep = k.mark == KittenMark::Zzz;
    const double breath = std::sin(time * (asleep ? 1.6 : 2.4)) * (asleep ? 1.0 : 0.45);
    const double bob = k.walk * std::abs(std::sin(walkPhase)) * 1.8;

    if (k.hang < 0.5) { // shadow
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(60, 40, 30, 34));
        p.drawEllipse(QPointF(k.front >= 0.5 ? 2 : 0, 0.5), 32, 4);
    }

    QPointF hc; // head centre
    if (k.front >= 0.5) {
        // ---- sitting, seen from the front ----
        const double drop = k.bodyDrop + k.squash * 4;
        const double sw = k.tailSwish * std::sin(time * 2.6) * 0.3;
        const QPointF root(10, -7 + drop * 0.5);
        QPainterPath tp(root);
        tp.cubicTo(root + QPointF(17, 1), root + QPointF(25 + sw * 0.2, -13),
                   root + QPointF(20 + sw, -27));
        tail(p, tp, c);

        QPainterPath body;
        body.addEllipse(QPointF(0, -19 + drop), 21, 18 + breath * 0.4);
        QPainterPath haunches;
        haunches.addEllipse(QPointF(-14.5, -9.5 + drop * 0.5), 11.5, 9.5);
        haunches.addEllipse(QPointF(14.5, -9.5 + drop * 0.5), 11.5, 9.5);
        body = body.united(haunches);
        p.setPen(Qt::NoPen);
        p.setBrush(c.base);
        p.drawPath(body);
        p.save();
        p.setClipPath(body);
        p.setBrush(c.patch);
        p.drawEllipse(QPointF(-22, -16 + drop), 9, 9);
        p.drawEllipse(QPointF(22, -16 + drop), 9, 9);
        p.setPen(QPen(c.stripe, 2.4, Qt::SolidLine, Qt::RoundCap));
        for (double s : {-1.0, 1.0}) {
            p.drawLine(QPointF(s * 23, -20 + drop), QPointF(s * 17, -17 + drop));
            p.drawLine(QPointF(s * 23, -13 + drop), QPointF(s * 18, -11 + drop));
        }
        p.restore();
        p.setPen(outlinePen(c));
        p.setBrush(Qt::NoBrush);
        p.drawPath(body);

        // short, chubby front legs
        const QPointF shoulder(7, -22 + drop);
        leg(p, QPointF(-7, -12 + drop), QPointF(-7, -4), c, false);
        const QPointF rightRest(7, -4);
        const QPointF rightEnd = lerpP(rightRest, shoulder + QPointF(k.pawX, k.pawY), k.pawRaise);
        const bool pawUp = k.pawRaise > 0.3;
        if (!pawUp)
            leg(p, QPointF(7, -12 + drop), rightEnd, c, false);

        scarf(p, QPointF(0, -37 + drop), 30, c);
        hc = QPointF(k.headX, -56 + k.headY + drop);
        p.save();
        p.translate(hc);
        p.rotate(k.headTilt);
        head(p, k, c, time, 0, carryingNote);
        p.restore();
        if (pawUp)
            leg(p, shoulder, rightEnd, c, false);
    } else {
        // ---- side view (walking, standing, sleeping, ...) ----
        const QPointF hip(-22, -15 + k.bodyDrop - bob + k.squash * 5);
        QTransform T;
        T.translate(hip.x(), hip.y());
        T.rotate(k.bodyAngle);
        auto B = [&T](double x, double y) { return T.map(QPointF(x, y)); };
        const QPointF shoulder = B(36, 2);

        struct Leg { QPointF top; double phase; bool front; };
        const Leg backFar{B(6, 3), M_PI, false};
        const Leg frontFar{B(31, 4), 0, true};
        const Leg backNear{B(12, 4), 0, false};
        const Leg frontNear{B(37, 4), M_PI, true};
        auto legEnd = [&](const Leg &l, bool raisable) {
            const double swing = k.walk * std::sin(walkPhase + l.phase) * 6;
            const double lift = k.walk * std::max(0.0, std::cos(walkPhase + l.phase)) * 3.5;
            const QPointF ground(l.top.x() + swing + (l.front ? k.frontReach : 0), -lift);
            const QPointF dangling(l.top.x() + swing * 0.3 + (l.front ? 3 : -2), l.top.y() + 11);
            QPointF end = lerpP(ground, dangling, k.hang);
            end = lerpP(end, l.top + QPointF(l.front ? 3 : -3, 3), k.legTuck);
            if (raisable)
                end = lerpP(end, shoulder + QPointF(k.pawX, k.pawY), k.pawRaise);
            return end;
        };

        leg(p, backFar.top, legEnd(backFar, false), c, true);
        leg(p, frontFar.top, legEnd(frontFar, false), c, true);
        {
            const QPointF root = B(-6, -7);
            const double sw = k.tailSwish * std::sin(time * 2.6);
            const double a = k.tailAngle + sw;
            const QPointF p1 = root + dirVec(a) * 12;
            const QPointF p2 = p1 + dirVec(a + k.tailCurl + sw * 0.6) * 11;
            const QPointF p3 = p2 + dirVec(a + 2 * k.tailCurl + sw * 1.2) * 10;
            QPainterPath tp(root);
            tp.cubicTo(p1, p2, p3);
            tail(p, tp, c);
        }
        leg(p, backNear.top, legEnd(backNear, false), c, false);
        const bool pawUp = k.pawRaise > 0.3;
        if (!pawUp)
            leg(p, frontNear.top, legEnd(frontNear, true), c, false);

        {
            p.save();
            p.setTransform(T, true);
            QPainterPath body;
            body.addEllipse(QPointF(19, -6), 27 * (1 + k.squash * 0.35),
                            14.5 * (1 - k.squash * 0.3) + breath * 0.4);
            p.setPen(Qt::NoPen);
            p.setBrush(c.base);
            p.drawPath(body);
            p.setClipPath(body);
            p.setBrush(c.patch);
            p.drawEllipse(QPointF(13, -18), 26, 9.5); // orange back
            p.setPen(QPen(c.stripe, 2.6, Qt::SolidLine, Qt::RoundCap));
            for (double x : {2.0, 10.0, 18.0, 26.0})
                p.drawLine(QPointF(x, -21.5), QPointF(x - 2, -13));
            p.setClipping(false);
            p.setPen(outlinePen(c));
            p.setBrush(Qt::NoBrush);
            p.drawPath(body);
            p.restore();
        }

        hc = B(40, -8) + QPointF(6 + k.headX, -20 + k.headY - bob * 0.5);
        scarf(p, hc + QPointF(0, 15), 24, c);
        p.save();
        p.translate(hc);
        p.rotate(k.headTilt);
        head(p, k, c, time, 3.5, carryingNote);
        p.restore();
        if (pawUp)
            leg(p, frontNear.top, legEnd(frontNear, true), c, false);
    }

    p.restore(); // mirror

    const QPointF headTop(hc.x() * dir, hc.y() - 34);
    drawMark(p, k.mark, headTop, dir, time, c);
    return headTop;
}

QImage renderSheet(const QColor &coat)
{
    struct Item { KittenAction action; double t; double walkPhase; int dir; bool note; const char *label; };
    const Item items[] = {
        {KittenAction::Sit, 1.0, 0, 1, false, "sit"},
        {KittenAction::Happy, 0.3, 0, 1, false, "happy"},
        {KittenAction::Curious, 1.0, 0, 1, false, "curious"},
        {KittenAction::Surprised, 0.5, 0, 1, false, "surprised"},
        {KittenAction::Love, 1.0, 0, 1, false, "love"},
        {KittenAction::Sleep, 1.0, 0, 1, false, "sleep"},
        {KittenAction::Walk, 1.0, 0.0, 1, false, "walk 1"},
        {KittenAction::Walk, 1.0, M_PI / 2, 1, false, "walk 2"},
        {KittenAction::Walk, 1.0, M_PI, 1, false, "walk 3"},
        {KittenAction::Walk, 1.0, M_PI * 1.5, -1, true, "walk + note"},
        {KittenAction::Stand, 1.0, 0, 1, false, "stand"},
        {KittenAction::Knock, 0.2, 0, 1, false, "knock"},
        {KittenAction::LookAround, 1.1, 0, 1, false, "look around"},
        {KittenAction::Groom, 1.5, 0, 1, false, "groom"},
        {KittenAction::Yawn, 1.1, 0, 1, false, "yawn"},
        {KittenAction::Wave, 0.9, 0, 1, false, "wave"},
        {KittenAction::Stretch, 1.3, 0, 1, false, "stretch"},
        {KittenAction::Jump, 1.0, 0, 1, false, "jump"},
        {KittenAction::Fall, 1.0, 0, 1, false, "fall"},
        {KittenAction::Land, 0.05, 0, 1, false, "land"},
        {KittenAction::Dangle, 1.0, 0, 1, false, "dangle"},
    };
    const int count = int(sizeof(items) / sizeof(items[0]));
    const int cols = 6, cellW = 150, cellH = 160;
    const double scale = 2;
    const int rows = (count + cols - 1) / cols;

    QImage image(int(cols * cellW * scale), int(rows * cellH * scale), QImage::Format_ARGB32_Premultiplied);
    image.fill(QColor(252, 248, 242));
    QPainter p(&image);
    p.setRenderHint(QPainter::Antialiasing);
    p.scale(scale, scale);
    for (int i = 0; i < count; ++i) {
        const Item &it = items[i];
        const QPointF origin((i % cols) * cellW, (i / cols) * cellH);
        p.setPen(QColor(232, 222, 210));
        p.setBrush(Qt::NoBrush);
        p.drawRect(QRectF(origin, QSizeF(cellW, cellH)));
        p.save();
        p.translate(origin + QPointF(cellW / 2.0, cellH - 24));
        paint(p, pose(it.action, it.t), coat, it.dir, it.t + 0.5, it.walkPhase, it.note);
        p.restore();
        p.setPen(QColor(110, 90, 80));
        p.drawText(QRectF(origin.x(), origin.y() + cellH - 18, cellW, 16), Qt::AlignCenter, it.label);
    }
    return image;
}

} // namespace Kitten
