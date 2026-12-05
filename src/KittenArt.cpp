#include "KittenArt.h"
#include "Kitten.h"

#include <QPainter>
#include <QPainterPath>
#include <QtMath>

#include <cmath>

namespace {

// ---------------------------------------------------------------------------
// Style

const double kLine = 1.9; // ~20% thinner than the previous 2.4

struct Palette
{
    QColor cream, creamShade, orange, stripe, line, lineSoft, eye, nose, blush, earPink, scarf, scarfMark;
};

QColor mix(const QColor &a, const QColor &b, double k)
{
    return QColor::fromRgbF(a.redF() + (b.redF() - a.redF()) * k, a.greenF() + (b.greenF() - a.greenF()) * k,
                            a.blueF() + (b.blueF() - a.blueF()) * k);
}

Palette palette(const QColor &coat)
{
    Palette c;
    c.cream = QColor(255, 247, 236);
    c.creamShade = QColor(243, 230, 214);
    c.orange = mix(coat, QColor(255, 240, 222), 0.18);
    c.stripe = mix(coat, QColor(196, 104, 44), 0.35);
    c.line = QColor(96, 62, 46);
    c.lineSoft = QColor(96, 62, 46, 150);
    c.eye = QColor(46, 31, 24);
    c.nose = QColor(232, 140, 138);
    c.blush = QColor(246, 168, 148, 105); // low-saturation peach
    c.earPink = QColor(246, 182, 170);
    c.scarf = QColor(164, 90, 64);
    c.scarfMark = QColor(255, 243, 228);
    return c;
}

QPen line(const Palette &c, double w = kLine)
{
    return QPen(c.line, w, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
}

QPointF mirror(const QPointF &p) { return QPointF(-p.x(), p.y()); }

// Closed path from a right half outline: h[0] and the last point lie on the x = 0 axis,
// points in between come in (c1, c2, end) triplets. The left half is mirrored.
QPainterPath symmetric(const QVector<QPointF> &h)
{
    QPainterPath path(h[0]);
    for (int i = 1; i + 2 < h.size(); i += 3)
        path.cubicTo(h[i], h[i + 1], h[i + 2]);
    for (int i = h.size() - 3; i >= 1; i -= 3)
        path.cubicTo(mirror(h[i + 1]), mirror(h[i]), mirror(h[i - 1]));
    path.closeSubpath();
    return path;
}

QPainterPath mirrored(const QPainterPath &path)
{
    return QTransform::fromScale(-1, 1).map(path);
}

// A tube along `center` whose radius goes from r0 to r1, with rounded ends.
QPainterPath tapered(const QPainterPath &center, double r0, double r1, int steps = 28)
{
    QVector<QPointF> left, right;
    for (int i = 0; i <= steps; ++i) {
        const double t = double(i) / steps;
        const QPointF pt = center.pointAtPercent(t);
        const double a = qDegreesToRadians(center.angleAtPercent(t));
        const QPointF normal(std::sin(a), std::cos(a)); // perpendicular to (cos a, -sin a)
        const double r = r0 + (r1 - r0) * t;
        left << pt + normal * r;
        right << pt - normal * r;
    }
    QPainterPath tube(left.first());
    for (int i = 1; i < left.size(); ++i)
        tube.lineTo(left[i]);
    for (int i = right.size() - 1; i >= 0; --i)
        tube.lineTo(right[i]);
    tube.closeSubpath();
    QPainterPath caps;
    caps.addEllipse(center.pointAtPercent(0), r0, r0);
    caps.addEllipse(center.pointAtPercent(1), r1, r1);
    return tube.united(caps);
}

// A tail: orange tube, irregular darker bands, darker tip, one outline.
void drawTail(QPainter &p, const QPainterPath &center, double r0, double r1, const Palette &c)
{
    const QPainterPath shape = tapered(center, r0, r1);
    p.setPen(Qt::NoPen);
    p.setBrush(c.orange);
    p.drawPath(shape);
    p.save();
    p.setClipPath(shape);
    p.setPen(QPen(c.stripe, 3.0, Qt::SolidLine, Qt::RoundCap));
    const double bands[] = {0.42, 0.61, 0.78};
    const double widths[] = {2.6, 3.2, 2.8};
    for (int i = 0; i < 3; ++i) {
        const double t = bands[i];
        const QPointF pt = center.pointAtPercent(t);
        const double a = qDegreesToRadians(center.angleAtPercent(t) + 8 * (i - 1)); // not evenly spaced
        const QPointF n(std::sin(a), std::cos(a));
        p.setPen(QPen(c.stripe, widths[i], Qt::SolidLine, Qt::RoundCap));
        p.drawLine(pt + n * 8, pt - n * 8);
    }
    p.setPen(Qt::NoPen);
    p.setBrush(c.stripe);
    p.drawEllipse(center.pointAtPercent(1), r1 + 1.5, r1 + 1.5); // tip
    p.restore();
    p.setPen(line(c));
    p.setBrush(Qt::NoBrush);
    p.drawPath(shape);
}

// ---------------------------------------------------------------------------
// Head group. Drawn in absolute "front sit" coordinates; the caller's origin is the head
// centre (0, -62.5), so everything is shifted by +62.5 here.

struct Face
{
    double fx = 0;        // face turned towards +x (3/4 view)
    bool closed = false;  // sleeping eyes
    double earSpread = 0; // degrees each ear tilts outward
};

QPainterPath headShape()
{
    // upper-narrow, lower-wide, full cheeks with a small fluff tuft
    return symmetric({
        {0, -87},
        {10, -87.5}, {19, -84}, {24, -78},
        {28, -73}, {30.5, -65}, {32, -58},
        {33.5, -54}, {35.8, -51.5}, {34.2, -48.6},
        {35.2, -46}, {31, -41.5}, {24, -40},
        {17, -38.6}, {8, -38.2}, {0, -38.2},
    });
}

QPainterPath earShape(double spread)
{
    // short, soft, round-tipped
    QPainterPath ear(QPointF(10, -82));
    ear.cubicTo(QPointF(14.5, -88), QPointF(19.5, -94), QPointF(24.2, -96));
    ear.cubicTo(QPointF(28.6, -97.8), QPointF(31.4, -95.6), QPointF(31.2, -91.4));
    ear.cubicTo(QPointF(31, -85.5), QPointF(30.2, -79), QPointF(27.6, -72));
    ear.lineTo(QPointF(17, -76));
    ear.closeSubpath();
    QTransform t;
    t.translate(21, -77);
    t.rotate(spread);
    t.translate(-21, 77);
    return t.map(ear);
}

QPainterPath innerEarShape(double spread)
{
    QPainterPath in(QPointF(15.6, -81.2));
    in.cubicTo(QPointF(18.6, -85.8), QPointF(22, -89.8), QPointF(25.2, -91.4));
    in.cubicTo(QPointF(27.2, -92.3), QPointF(28.6, -91.2), QPointF(28.6, -88.6));
    in.cubicTo(QPointF(28.5, -84.6), QPointF(27.6, -80.8), QPointF(26.1, -77.4));
    in.cubicTo(QPointF(22.2, -78.4), QPointF(18.8, -79.6), QPointF(15.6, -81.2));
    in.closeSubpath();
    QTransform t;
    t.translate(21, -77);
    t.rotate(spread);
    t.translate(-21, 77);
    return t.map(in);
}

void drawHead(QPainter &p, const Palette &c, const Face &f)
{
    p.save();
    p.translate(0, 62.5);

    const QPainterPath head = headShape();
    const QPainterPath earR = earShape(f.earSpread);
    const QPainterPath earL = mirrored(earShape(f.earSpread));
    // Ears and head share one silhouette, so there is no seam line at the ear base.
    const QPainterPath silhouette = head.united(earR).united(earL);

    p.setPen(Qt::NoPen);
    p.setBrush(c.cream);
    p.drawPath(silhouette);

    p.save();
    p.setClipPath(silhouette);
    // orange ears (outside the head) and an irregular orange cap
    p.setBrush(c.orange);
    p.drawPath(earR.subtracted(head));
    p.drawPath(earL.subtracted(head));
    QPainterPath cap(QPointF(-25, -75));
    cap.cubicTo(QPointF(-19, -86), QPointF(18, -87), QPointF(25.5, -76));
    cap.cubicTo(QPointF(21, -73.2), QPointF(16, -71.6), QPointF(11, -73.6));
    cap.cubicTo(QPointF(7, -70.6), QPointF(2.5, -71.8), QPointF(-0.5, -74.2));
    cap.cubicTo(QPointF(-4, -71.2), QPointF(-9, -71.4), QPointF(-12, -73.8));
    cap.cubicTo(QPointF(-16.5, -72), QPointF(-21.5, -73), QPointF(-25, -75));
    cap.closeSubpath();
    p.drawPath(cap);
    // forehead stripes: three, of different lengths and angles
    p.setPen(QPen(c.stripe, 2.3, Qt::SolidLine, Qt::RoundCap));
    QPainterPath s1(QPointF(-6.8, -85));
    s1.quadTo(QPointF(-6.6, -81), QPointF(-5.2, -77.6));
    QPainterPath s2(QPointF(0.2, -87));
    s2.quadTo(QPointF(0.8, -82), QPointF(0.4, -78.2));
    QPainterPath s3(QPointF(7, -84.6));
    s3.quadTo(QPointF(6.6, -81.4), QPointF(5.6, -79));
    p.setBrush(Qt::NoBrush);
    p.drawPath(s1);
    p.drawPath(s2);
    p.drawPath(s3);
    // cheek stripes: two on the right, one on the left
    QPainterPath cr1(QPointF(32.5, -61));
    cr1.quadTo(QPointF(29.5, -60.2), QPointF(27, -60.6));
    QPainterPath cr2(QPointF(33.5, -56));
    cr2.quadTo(QPointF(31, -55), QPointF(28.6, -55.6));
    QPainterPath cl1(QPointF(-32.5, -60));
    cl1.quadTo(QPointF(-29.6, -59.2), QPointF(-27.2, -59.8));
    p.drawPath(cr1);
    p.drawPath(cr2);
    p.drawPath(cl1);
    p.restore();

    // inner ears
    p.setPen(Qt::NoPen);
    p.setBrush(c.earPink);
    p.drawPath(innerEarShape(f.earSpread));
    p.drawPath(mirrored(innerEarShape(f.earSpread)));

    p.setPen(line(c));
    p.setBrush(Qt::NoBrush);
    p.drawPath(silhouette);

    // ---- face ----
    const double fx = f.fx;
    p.setPen(Qt::NoPen);
    p.setBrush(c.blush);
    p.drawEllipse(QPointF(fx - 21.5, -47.6), 5.6, 3.1);
    p.drawEllipse(QPointF(fx + 21.5, -47.6), 5.6, 3.1);

    for (int s : {-1, 1}) {
        const QPointF e(fx + s * 12.6, -55.2);
        if (f.closed) {
            QPainterPath lid(e + QPointF(-5.4, -0.6));
            lid.quadTo(e + QPointF(0, 3.4), e + QPointF(5.4, -0.6));
            p.setPen(QPen(c.eye, 2.0, Qt::SolidLine, Qt::RoundCap));
            p.setBrush(Qt::NoBrush);
            p.drawPath(lid);
        } else {
            p.setPen(Qt::NoPen);
            p.setBrush(c.eye);
            p.drawEllipse(e, 6.3, 7.2);
            p.setBrush(Qt::white);
            p.drawEllipse(e + QPointF(1.9, -2.6), 2.4, 2.5);
            p.drawEllipse(e + QPointF(-2.1, 2.8), 1.05, 1.05);
        }
    }

    QPainterPath nose(QPointF(fx - 1.9, -49.7));
    nose.quadTo(QPointF(fx, -50.5), QPointF(fx + 1.9, -49.7));
    nose.quadTo(QPointF(fx + 0.7, -47.7), QPointF(fx, -47.5));
    nose.quadTo(QPointF(fx - 0.7, -47.7), QPointF(fx - 1.9, -49.7));
    p.setPen(Qt::NoPen);
    p.setBrush(c.nose);
    p.drawPath(nose);

    QPainterPath mouth(QPointF(fx - 3.2, -46.3));
    mouth.quadTo(QPointF(fx - 1.6, -44.7), QPointF(fx, -46.1));
    mouth.quadTo(QPointF(fx + 1.6, -44.7), QPointF(fx + 3.2, -46.3));
    mouth.moveTo(QPointF(fx, -47.5));
    mouth.lineTo(QPointF(fx, -46.1));
    p.setPen(line(c, 1.25));
    p.setBrush(Qt::NoBrush);
    p.drawPath(mouth);

    p.restore();
}

// Neckerchief in front-sit coordinates (drawn before the head, the chin covers its top).
void drawScarf(QPainter &p, const Palette &c, const QPointF &tipOffset = QPointF())
{
    QPainterPath s(QPointF(-16.5, -43));
    s.quadTo(QPointF(0, -39.5), QPointF(16.5, -43));
    s.cubicTo(QPointF(13, -37), QPointF(6, -31) + tipOffset, QPointF(1.6, -27.6) + tipOffset);
    s.quadTo(QPointF(0, -26.6) + tipOffset, QPointF(-1.6, -27.6) + tipOffset);
    s.cubicTo(QPointF(-6, -31) + tipOffset, QPointF(-13, -37), QPointF(-16.5, -43));
    s.closeSubpath();
    p.setPen(line(c));
    p.setBrush(c.scarf);
    p.drawPath(s);
    const QPointF pp = QPointF(0, -34) + tipOffset * 0.5;
    p.setPen(Qt::NoPen);
    p.setBrush(c.scarfMark);
    p.drawEllipse(pp + QPointF(0, 0.9), 2.4, 1.9);
    p.drawEllipse(pp + QPointF(-2.5, -1.8), 0.95, 1.05);
    p.drawEllipse(pp + QPointF(0, -2.7), 0.95, 1.05);
    p.drawEllipse(pp + QPointF(2.5, -1.8), 0.95, 1.05);
}

// A short front leg seen from the front: one soft outline down one side, round paw, up the
// other side. The top is left open so it melts into the chest.
void drawFrontLeg(QPainter &p, const Palette &c, double x, double topY)
{
    // chubby: slightly wider at the paw than at the top
    QPainterPath leg(QPointF(x - 5, topY));
    leg.cubicTo(QPointF(x - 5.6, topY + 5), QPointF(x - 6.6, -6), QPointF(x - 6.4, -3.2));
    leg.cubicTo(QPointF(x - 6.2, -0.1), QPointF(x - 3.2, 0.8), QPointF(x, 0.8));
    leg.cubicTo(QPointF(x + 3.2, 0.8), QPointF(x + 6.2, -0.1), QPointF(x + 6.4, -3.2));
    leg.cubicTo(QPointF(x + 6.6, -6), QPointF(x + 5.6, topY + 5), QPointF(x + 5, topY));
    QPainterPath fill = leg;
    fill.closeSubpath();
    p.setPen(Qt::NoPen);
    p.setBrush(c.cream);
    p.drawPath(fill);
    p.setPen(line(c));
    p.setBrush(Qt::NoBrush);
    p.drawPath(leg);
    p.setPen(QPen(c.lineSoft, 1.1, Qt::SolidLine, Qt::RoundCap)); // toes
    p.drawLine(QPointF(x - 2.1, 0.2), QPointF(x - 2, -2));
    p.drawLine(QPointF(x + 2.1, 0.2), QPointF(x + 2, -2));
}

// A short side-view leg ending in a round paw pointing forward (+x).
void drawSideLeg(QPainter &p, const Palette &c, double x, double topY, double footX, bool far)
{
    QPainterPath leg(QPointF(x - 4.6, topY));
    leg.cubicTo(QPointF(x - 4.9, topY + 6), QPointF(footX - 5.3, -6), QPointF(footX - 5, -2.8));
    leg.cubicTo(QPointF(footX - 4.8, -0.2), QPointF(footX - 1.5, 0.6), QPointF(footX + 1.5, 0.6));
    leg.cubicTo(QPointF(footX + 5, 0.6), QPointF(footX + 6.2, -1.4), QPointF(footX + 5.2, -3.6));
    leg.cubicTo(QPointF(footX + 4.4, -7), QPointF(x + 4.9, topY + 6), QPointF(x + 4.6, topY));
    QPainterPath fill = leg;
    fill.closeSubpath();
    p.setPen(Qt::NoPen);
    p.setBrush(far ? c.creamShade : c.cream);
    p.drawPath(fill);
    p.setPen(line(c));
    p.setBrush(Qt::NoBrush);
    p.drawPath(leg);
}

} // namespace

namespace KittenArt {

void frontSit(QPainter &p, const QColor &coat, double time)
{
    const Palette c = palette(coat);
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    const double breath = std::sin(time * 2.4) * 0.5;

    // shadow
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(90, 60, 40, 30));
    p.drawEllipse(QPointF(3, 0.6), 36, 3.6);

    // tail curls up behind the right haunch
    QPainterPath tc(QPointF(18, -6));
    tc.cubicTo(QPointF(36, -4), QPointF(43, -22), QPointF(35, -36));
    drawTail(p, tc, 5.2, 4.0, c);

    // body: soft pear with full haunches, one outline
    const QPainterPath body = symmetric({
        {0, -44},
        {8, -44.5}, {15, -42}, {19, -37},
        {24, -30}, {26, -22 - breath}, {26.5, -16},
        {30.5, -13}, {32.2, -6}, {30, -2},
        {28, 0.6}, {20, 0.8}, {12, 0.6},
        {6, 0.5}, {3, 0.5}, {0, 0.5},
    });
    p.setPen(Qt::NoPen);
    p.setBrush(c.cream);
    p.drawPath(body);
    p.save();
    p.setClipPath(body);
    p.setBrush(c.orange);
    QPainterPath patchR(QPointF(22, -31));
    patchR.cubicTo(QPointF(29, -29), QPointF(33, -18), QPointF(32.5, -8));
    patchR.cubicTo(QPointF(29, -11), QPointF(25.5, -15), QPointF(23.5, -20));
    patchR.cubicTo(QPointF(22, -24), QPointF(21.4, -28), QPointF(22, -31));
    p.drawPath(patchR);
    QPainterPath patchL(QPointF(-16, -41));
    patchL.cubicTo(QPointF(-23, -37), QPointF(-26.5, -28), QPointF(-26.5, -21));
    patchL.cubicTo(QPointF(-23, -24), QPointF(-19.5, -28.5), QPointF(-15.5, -31));
    patchL.cubicTo(QPointF(-13.5, -34), QPointF(-13.6, -38), QPointF(-16, -41));
    p.drawPath(patchL);
    p.setPen(QPen(c.stripe, 2.2, Qt::SolidLine, Qt::RoundCap));
    p.setBrush(Qt::NoBrush);
    QPainterPath st1(QPointF(30.5, -23));
    st1.quadTo(QPointF(27.5, -22.5), QPointF(25.2, -20.4));
    QPainterPath st2(QPointF(32, -15.5));
    st2.quadTo(QPointF(29.4, -14.6), QPointF(27.4, -12.4));
    QPainterPath st3(QPointF(-25.5, -31));
    st3.quadTo(QPointF(-22.6, -30.2), QPointF(-20.4, -28));
    p.drawPath(st1);
    p.drawPath(st2);
    p.drawPath(st3);
    p.restore();
    p.setPen(line(c));
    p.setBrush(Qt::NoBrush);
    p.drawPath(body);

    // one soft thigh line per side, no full outlines
    p.setPen(QPen(c.lineSoft, 1.4, Qt::SolidLine, Qt::RoundCap));
    // haunch: a rounded arc over the folded hind leg rather than a straight line
    QPainterPath thighR(QPointF(15, -20.5));
    thighR.cubicTo(QPointF(20.5, -20.5), QPointF(25, -15), QPointF(25.2, -5.5));
    p.drawPath(thighR);
    p.drawPath(mirrored(thighR));

    // hind paws peeking out at the sides
    for (double s : {-1.0, 1.0}) {
        p.setPen(line(c));
        p.setBrush(c.cream);
        p.drawEllipse(QPointF(s * 24, -1.8), 6, 3.3);
    }

    drawFrontLeg(p, c, -8, -12);
    drawFrontLeg(p, c, 8, -12);
    drawScarf(p, c);

    p.translate(0, -62.5);
    drawHead(p, c, Face{});
    p.restore();
}

void sideStand(QPainter &p, const QColor &coat, double time)
{
    const Palette c = palette(coat);
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    const double breath = std::sin(time * 2.4) * 0.5;

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(90, 60, 40, 30));
    p.drawEllipse(QPointF(2, 0.6), 38, 3.6);

    // far legs (shaded), tail, near legs, body on top of the leg roots
    drawSideLeg(p, c, -15, -16, -14, true);
    drawSideLeg(p, c, 13, -16, 14, true);

    QPainterPath tc(QPointF(-26, -25));
    tc.cubicTo(QPointF(-40, -27), QPointF(-44, -45), QPointF(-35.5, -55));
    drawTail(p, tc, 5.0, 4.0, c);

    drawSideLeg(p, c, -21, -16, -21, false);
    drawSideLeg(p, c, 7, -16, 7.5, false);

    QPainterPath body(QPointF(10, -45));
    body.cubicTo(QPointF(0, -46.5 - breath), QPointF(-14, -44.5 - breath), QPointF(-22, -38.5));
    body.cubicTo(QPointF(-29.5, -33), QPointF(-31.5, -22), QPointF(-28.5, -15));
    body.cubicTo(QPointF(-26, -10), QPointF(-20, -8.6), QPointF(-13, -9.2));
    body.cubicTo(QPointF(-3, -9.8), QPointF(8, -9.8), QPointF(15, -11.8));
    body.cubicTo(QPointF(21, -14), QPointF(23, -24), QPointF(21, -34));
    body.cubicTo(QPointF(19.5, -40), QPointF(15, -44), QPointF(10, -45));
    body.closeSubpath();
    p.setPen(Qt::NoPen);
    p.setBrush(c.cream);
    p.drawPath(body);
    p.save();
    p.setClipPath(body);
    p.setBrush(c.orange);
    QPainterPath saddle(QPointF(9, -48));
    saddle.cubicTo(QPointF(-4, -48), QPointF(-21, -46), QPointF(-28.5, -35));
    saddle.cubicTo(QPointF(-31.5, -27), QPointF(-30.5, -20), QPointF(-27.5, -17));
    saddle.cubicTo(QPointF(-24, -22), QPointF(-21, -26.5), QPointF(-15, -28.5));
    saddle.cubicTo(QPointF(-9, -30.5), QPointF(-5, -31.2), QPointF(0.5, -33.4));
    saddle.cubicTo(QPointF(5, -35.2), QPointF(9, -37), QPointF(11, -41));
    saddle.closeSubpath();
    p.drawPath(saddle);
    p.setPen(QPen(c.stripe, 2.3, Qt::SolidLine, Qt::RoundCap));
    p.setBrush(Qt::NoBrush);
    QPainterPath b1(QPointF(-19, -44));
    b1.quadTo(QPointF(-20.5, -38), QPointF(-19, -32));
    QPainterPath b2(QPointF(-9, -46));
    b2.quadTo(QPointF(-10.2, -40.5), QPointF(-8.6, -35.4));
    QPainterPath b3(QPointF(1, -46));
    b3.quadTo(QPointF(0.4, -42), QPointF(1.4, -38.4));
    p.drawPath(b1);
    p.drawPath(b2);
    p.drawPath(b3);
    p.restore();
    p.setPen(line(c));
    p.setBrush(Qt::NoBrush);
    p.drawPath(body);

    p.setPen(QPen(c.lineSoft, 1.4, Qt::SolidLine, Qt::RoundCap)); // haunch
    QPainterPath thigh(QPointF(-25.5, -27));
    thigh.cubicTo(QPointF(-20.5, -23), QPointF(-18.6, -16), QPointF(-19.4, -10.5));
    p.drawPath(thigh);

    // neckerchief tied right under the chin, tip hanging forward
    p.save();
    p.translate(21, -2.5);
    p.rotate(-6);
    drawScarf(p, c, QPointF(1.5, 0));
    p.restore();

    p.translate(22, -64.5);
    drawHead(p, c, Face{4.5, false, 0});
    p.restore();
}

void sleep(QPainter &p, const QColor &coat, double time)
{
    const Palette c = palette(coat);
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    const double breath = std::sin(time * 1.6) * 1.0;

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(90, 60, 40, 30));
    p.drawEllipse(QPointF(0, 0.6), 38, 3.6);

    // curled loaf; the belly rises with each breath
    QPainterPath body(QPointF(-28, -3));
    body.cubicTo(QPointF(-32.5, -12), QPointF(-26.5, -26 - breath), QPointF(-12, -29 - breath));
    body.cubicTo(QPointF(0, -31 - breath), QPointF(14, -28 - breath), QPointF(21, -20));
    body.cubicTo(QPointF(26, -14), QPointF(26, -5), QPointF(21, -1.5));
    body.cubicTo(QPointF(8, 0.6), QPointF(-14, 0.6), QPointF(-28, -3));
    body.closeSubpath();
    p.setPen(Qt::NoPen);
    p.setBrush(c.cream);
    p.drawPath(body);
    p.save();
    p.setClipPath(body);
    p.setBrush(c.orange);
    QPainterPath saddle(QPointF(-30, -13));
    saddle.cubicTo(QPointF(-28, -26), QPointF(-14, -32), QPointF(0, -32));
    saddle.cubicTo(QPointF(8, -32), QPointF(13, -29.5), QPointF(15.5, -26.5));
    saddle.cubicTo(QPointF(8, -24.5), QPointF(3, -21.5), QPointF(-3.5, -21));
    saddle.cubicTo(QPointF(-12, -20), QPointF(-21, -16.5), QPointF(-30, -13));
    saddle.closeSubpath();
    p.drawPath(saddle);
    p.setPen(QPen(c.stripe, 2.3, Qt::SolidLine, Qt::RoundCap));
    p.setBrush(Qt::NoBrush);
    QPainterPath b1(QPointF(-19, -27.5));
    b1.quadTo(QPointF(-19.5, -23), QPointF(-17.6, -18.6));
    QPainterPath b2(QPointF(-8, -30.5));
    b2.quadTo(QPointF(-8.8, -26), QPointF(-7.2, -21.6));
    QPainterPath b3(QPointF(3, -30.5));
    b3.quadTo(QPointF(2.4, -27), QPointF(3.6, -23.6));
    p.drawPath(b1);
    p.drawPath(b2);
    p.drawPath(b3);
    p.restore();
    p.setPen(line(c));
    p.setBrush(Qt::NoBrush);
    p.drawPath(body);
    p.setPen(QPen(c.lineSoft, 1.4, Qt::SolidLine, Qt::RoundCap)); // tucked hind leg
    QPainterPath thigh(QPointF(-19, -19));
    thigh.cubicTo(QPointF(-12.5, -16.5), QPointF(-10, -9.5), QPointF(-12.5, -3.5));
    p.drawPath(thigh);

    // tail wraps around the front of the body
    QPainterPath tc(QPointF(-27, -8));
    tc.cubicTo(QPointF(-38, 1.5), QPointF(-8, 4.5), QPointF(13, 0.2));
    drawTail(p, tc, 4.8, 3.8, c);

    // front paws tucked under the chin
    p.setPen(line(c));
    p.setBrush(c.cream);
    p.drawEllipse(QPointF(25.5, -2.6), 6.4, 3.4);

    // head resting low, tilted, ears relaxed; scarf peeks out under the chin
    // (head group: scaled a little and laid low on the paws so the body stays visible)
    p.translate(21, -16);
    p.rotate(10);
    p.scale(0.88, 0.88);
    p.save();
    p.translate(0, 62.5);
    drawScarf(p, c);
    p.restore();
    drawHead(p, c, Face{2, true, 9});

    p.restore();

    // zZ
    QFont f = p.font();
    f.setBold(true);
    for (int i = 0; i < 2; ++i) {
        f.setPointSizeF(7 + i * 3);
        p.setFont(f);
        p.setPen(QColor(96, 62, 46, 200 - i * 40));
        p.drawText(QPointF(34 + i * 7, -54 - i * 9), QStringLiteral("z"));
    }
}

QImage renderPreview(const QColor &coat)
{
    const int colW = 300, bigH = 290, smallH = 170, headerH = 34;
    const int width = colW * 3, height = headerH + bigH * 2 + smallH;
    QImage image(width, height, QImage::Format_ARGB32_Premultiplied);
    image.fill(QColor(253, 249, 243));
    QPainter p(&image);
    p.setRenderHint(QPainter::Antialiasing);

    QFont f = p.font();
    f.setPointSizeF(11);
    f.setBold(true);
    p.setFont(f);
    const char *titles[] = {"正面坐姿", "侧面站姿", "睡姿"};
    for (int i = 0; i < 3; ++i) {
        p.setPen(QColor(96, 62, 46));
        p.drawText(QRectF(i * colW, 6, colW, headerH - 8), Qt::AlignCenter, QString::fromUtf8(titles[i]));
    }

    auto rowLabel = [&](int y, const QString &text) {
        QFont lf = p.font();
        lf.setPointSizeF(9);
        lf.setBold(false);
        p.setFont(lf);
        p.setPen(QColor(150, 120, 100));
        p.drawText(QPointF(10, y + 18), text);
        p.setPen(QColor(236, 226, 214));
        p.drawLine(QPointF(0, y), QPointF(width, y));
    };

    // row 1: current version
    const int y1 = headerH;
    rowLabel(y1, QStringLiteral("现在"));
    const KittenAction oldActions[] = {KittenAction::Sit, KittenAction::Stand, KittenAction::Sleep};
    for (int i = 0; i < 3; ++i) {
        p.save();
        p.translate(i * colW + colW / 2.0, y1 + bigH - 30);
        p.scale(2.2, 2.2);
        Kitten::paint(p, Kitten::pose(oldActions[i], 1.0), coat, 1, 1.5, 0, false);
        p.restore();
    }

    // row 2: new version, same scale
    const int y2 = y1 + bigH;
    rowLabel(y2, QStringLiteral("新版"));
    for (int i = 0; i < 3; ++i) {
        p.save();
        p.translate(i * colW + colW / 2.0, y2 + bigH - 30);
        p.scale(2.2, 2.2);
        if (i == 0)
            frontSit(p, coat, 1.5);
        else if (i == 1)
            sideStand(p, coat, 1.5);
        else
            sleep(p, coat, 1.5);
        p.restore();
    }

    // row 3: new version at real display sizes (128 px and 64 px tall)
    const int y3 = y2 + bigH;
    rowLabel(y3, QStringLiteral("新版 128px / 64px"));
    for (int i = 0; i < 3; ++i) {
        for (int k = 0; k < 2; ++k) {
            const double s = (k == 0 ? 128.0 : 64.0) / 104.0;
            p.save();
            p.translate(i * colW + (k == 0 ? 110 : 225), y3 + smallH - 18);
            p.scale(s, s);
            if (i == 0)
                frontSit(p, coat, 1.5);
            else if (i == 1)
                sideStand(p, coat, 1.5);
            else
                sleep(p, coat, 1.5);
            p.restore();
        }
    }
    return image;
}

} // namespace KittenArt
