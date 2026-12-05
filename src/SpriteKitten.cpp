#include "SpriteKitten.h"

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QImage>
#include <QPainter>
#include <QRegularExpression>

#include <algorithm>
#include <cmath>

namespace {

const int kSource = 512; // every frame is normalised to this size; pet.json values are scaled to it

// Removes any leftover chroma-green: fully green pixels become transparent, green fringes
// on anti-aliased edges are neutralised.
void despill(QImage &img)
{
    for (int y = 0; y < img.height(); ++y) {
        QRgb *line = reinterpret_cast<QRgb *>(img.scanLine(y));
        for (int x = 0; x < img.width(); ++x) {
            const QRgb px = line[x];
            const int a = qAlpha(px);
            if (a == 0)
                continue;
            const int r = qRed(px), g = qGreen(px), b = qBlue(px);
            if (g > 150 && g > r + 60 && g > b + 60) {
                line[x] = qRgba(0, 0, 0, 0);
            } else if (g > std::max(r, b) + 20 && a < 255) {
                line[x] = qRgba(r, std::max(r, b), b, a);
            }
        }
    }
}

// High-quality downscale: halve repeatedly, then one final smooth step.
QImage downscale(QImage img, int target)
{
    while (img.width() >= target * 2)
        img = img.scaled(img.width() / 2, img.height() / 2, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    return img.scaled(target, target, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

int firstOpaqueRow(const QImage &frame, int none)
{
    for (int y = 0; y < frame.height(); ++y) {
        const QRgb *line = reinterpret_cast<const QRgb *>(frame.constScanLine(y));
        for (int x = 0; x < frame.width(); ++x)
            if (qAlpha(line[x]) > 128)
                return y;
    }
    return none;
}

// The front-most opaque point (a frame facing right) in the band of rows [from, to): the
// rightmost column, and the middle of the rows that reach it.
bool frontMost(const QImage &frame, int from, int to, QPointF *at)
{
    int best = -1, rowsFrom = 0, rowsTo = 0;
    for (int y = qMax(0, from); y < qMin(frame.height(), to); ++y) {
        const QRgb *line = reinterpret_cast<const QRgb *>(frame.constScanLine(y));
        for (int x = frame.width() - 1; x > best - 3 && x >= 0; --x) {
            if (qAlpha(line[x]) <= 128)
                continue;
            if (x > best + 2) { // clearly further forward: start again
                best = x;
                rowsFrom = rowsTo = y;
            } else {
                best = qMax(best, x);
                rowsTo = y;
            }
            break;
        }
    }
    if (best < 0)
        return false;
    *at = QPointF(best, (rowsFrom + rowsTo) / 2.0);
    return true;
}

// Which strip each contact point is measured on (with the stand-ins for older packs, as in
// paint()), and in which rows (fractions of the height from the top of the art down to the
// feet): the head is in the upper half, a raised paw in the upper body, the cheek of a pet
// sitting face-on below its ears.
// Face-on art is not mirrored and a head need not sit in the middle, so the cheek on the left
// of the picture ("cheekLeft") is measured on its own, on the mirrored frame: like every point
// it is then a distance in front of the centre.
struct AnchorRule { const char *point; QStringList strips; double from; double to; bool mirrored; };
const AnchorRule kAnchorRules[] = {
    {"nose", {"nuzzle", "peek", "walk"}, 0.0, 0.55, false},
    {"paw", {"high_five", "knock", "wave"}, 0.0, 0.7, false},
    {"cheek", {"idle_sit"}, 0.3, 0.5, false},
    {"cheekLeft", {"idle_sit"}, 0.3, 0.5, true},
};
// The frame to measure: nuzzle and walk-like strips the middle one, high_five its last (held)
// frame; knock (high_five's stand-in) the one with the paw furthest forward.
const QStringList kMeasured{"nuzzle", "peek", "walk", "high_five", "knock", "wave", "idle_sit"};

} // namespace

bool SpriteKitten::load(const QString &dir, int frameSize, qreal devicePixelRatio, const QStringList &only)
{
    m_strips.clear();
    m_fps.clear();
    m_fallbacks.clear();
    m_anchors.clear();
    m_anchorSource.clear();
    QHash<QString, QVector<QImage>> measure; // strip -> its frames at 512 px (see kMeasured)
    m_knockReach = -1;
    m_dir = dir;
    m_size = frameSize;
    m_scale = double(frameSize) / kSource;
    int pixels = qRound(frameSize * devicePixelRatio);
    m_pixel = false;
    m_grid = 64;

    // pet.json (optional): geometry in the art's own pixels, timing, stand-ins
    m_feet = 480;
    m_scruff = 75;
    m_halfWidth = 175;
    QFile manifest(QDir(dir).filePath(QStringLiteral("pet.json")));
    if (manifest.open(QIODevice::ReadOnly)) {
        const QJsonObject o = QJsonDocument::fromJson(manifest.readAll()).object();
        const QJsonObject frame = o.value("frame").toObject();
        const double size = frame.value("size").toDouble(kSource);
        const double k = size > 0 ? kSource / size : 1.0;
        m_feet = frame.value("feet").toDouble(480 / k) * k;
        m_scruff = frame.value("scruff").toDouble(75 / k) * k;
        m_halfWidth = frame.value("halfWidth").toDouble(175 / k) * k;
        m_pixel = o.value("pixelArt").toBool();
        m_grid = qBound(8, o.value("pixelGrid").toInt(64), kSource);
        const QJsonObject actions = o.value("actions").toObject();
        for (auto it = actions.begin(); it != actions.end(); ++it) {
            const double fps = it.value().toObject().value("fps").toDouble();
            if (fps > 0 && fps <= 60)
                m_fps.insert(it.key(), fps);
        }
        const QJsonObject anchors = o.value("anchors").toObject();
        for (auto it = anchors.begin(); it != anchors.end(); ++it) {
            const QJsonArray xy = it.value().toArray();
            if (xy.size() == 2 && xy.at(0).isDouble() && xy.at(1).isDouble()) {
                double x = xy.at(0).toDouble();
                if (it.key() == "cheekLeft") // written as seen in the picture; kept mirrored
                    x = size - x;
                m_anchors.insert(it.key(), QPointF(x, xy.at(1).toDouble()) * k);
                m_anchorSource.insert(it.key(), QStringLiteral("pet.json"));
            }
        }
        const QJsonObject fallbacks = o.value("fallbacks").toObject();
        for (auto it = fallbacks.begin(); it != fallbacks.end(); ++it) {
            QStringList alts;
            const QJsonArray list = it.value().toArray();
            for (const QJsonValue &v : list)
                alts << v.toString();
            m_fallbacks.insert(it.key(), alts);
        }
    }

    if (m_pixel) { // a whole number of screen pixels per art pixel: the nearest to the asked size
        const int perArtPixel = qMax(1, qRound(double(pixels) / m_grid));
        pixels = m_grid * perArtPixel;
        m_size = qRound(pixels / devicePixelRatio);
        m_scale = double(m_size) / kSource;
    }
    const Qt::TransformationMode mode = m_pixel ? Qt::FastTransformation : Qt::SmoothTransformation;

    const QRegularExpression framesInName(QStringLiteral("^(.+)_(\\d+)$"));
    const QStringList files = QDir(dir).entryList({"*.png"}, QDir::Files, QDir::Name);
    for (const QString &file : files) {
        QString name = QFileInfo(file).completeBaseName();
        if (name.startsWith("xiaoju_reference") || name.startsWith("reference") || name.startsWith("check")
            || name.startsWith("preview"))
            continue; // character sheets and check images, not actions
        const auto named = framesInName.match(name);
        if (!only.isEmpty() && !only.contains(named.hasMatch() ? named.captured(1) : name))
            continue;
        QImage strip(QDir(dir).filePath(file));
        if (strip.isNull() || strip.height() < 16)
            continue;
        strip = strip.convertToFormat(QImage::Format_ARGB32);

        int count = qMax(1, strip.width() / strip.height()); // square frames by default
        const auto m = framesInName.match(name);
        if (m.hasMatch() && m.captured(2).toInt() > 0) { // walk_6.png -> 6 frames
            name = m.captured(1);
            count = m.captured(2).toInt();
        }
        const int fw = strip.width() / count;
        despill(strip);

        Strip s;
        for (int i = 0; i < count; ++i) {
            QImage frame = strip.copy(i * fw, 0, fw, strip.height());
            if (frame.width() != kSource || frame.height() != kSource)
                frame = frame.scaled(kSource, kSource, Qt::IgnoreAspectRatio, mode);
            if (kMeasured.contains(name))
                measure[name] << frame;
            s.top << firstOpaqueRow(frame, int(m_feet));
            QImage small = m_pixel ? frame.scaled(pixels, pixels, Qt::IgnoreAspectRatio, Qt::FastTransformation)
                                   : downscale(frame, pixels);
            small.setDevicePixelRatio(devicePixelRatio);
            QImage flipped = small.mirrored(true, false);
            flipped.setDevicePixelRatio(devicePixelRatio);
            s.right << QPixmap::fromImage(small);
            s.left << QPixmap::fromImage(flipped);
        }
        m_strips.insert(name, s);
    }

    for (const AnchorRule &rule : kAnchorRules) {
        for (const QString &strip : rule.strips) {
            if (!measure.contains(strip))
                continue;
            const QVector<QImage> &frames = measure[strip];
            int first = frames.size() / 2, last = first;
            if (strip == "high_five" || strip == "wave")
                first = last = frames.size() - 1;
            else if (strip == "knock")
                first = 0, last = frames.size() - 1;
            QPointF best(-1, -1);
            for (int i = first; i <= last; ++i) {
                const QImage f = rule.mirrored ? frames[i].mirrored(true, false) : frames[i];
                const int top = firstOpaqueRow(f, int(m_feet));
                // knock: a paw at chest height, below the head (whose ears may reach further)
                const double from = strip == "knock" ? 0.3 : rule.from;
                QPointF at;
                if (frontMost(f, top + int((m_feet - top) * from), top + int((m_feet - top) * rule.to), &at)
                    && at.x() > best.x()) {
                    best = at;
                    if (strip == "knock")
                        m_knockReach = i;
                }
            }
            if (best.x() >= 0 && !m_anchors.contains(rule.point)) { // pet.json comes first
                m_anchors.insert(rule.point, best);
                m_anchorSource.insert(rule.point, QStringLiteral("measured"));
            }
            break;
        }
    }
    return only.isEmpty() ? isLoaded() : !m_strips.isEmpty();
}

const SpriteKitten::Strip *SpriteKitten::find(const QString &name) const
{
    auto it = m_strips.constFind(name);
    return it == m_strips.constEnd() ? nullptr : &it.value();
}

QImage SpriteKitten::renderSheet() const
{
    struct Item { KittenAction a; double t; double span; int dir; int carry; double vy; const char *label; };
    const Item items[] = {
        {KittenAction::Sit, 0.1, 0, 1, 0, 0, "idle_sit"},
        {KittenAction::Walk, 0.05, 0, 1, 0, 0, "walk ->"},
        {KittenAction::Walk, 0.25, 0, -1, 0, 0, "<- walk (mirrored)"},
        {KittenAction::Walk, 0.4, 0, 1, 1, 0, "walk_note"},
        {KittenAction::Sleep, 1.0, 0, 1, 0, 0, "sleep"},
        {KittenAction::LookAround, 1.2, 3.5, 1, 0, 0, "look_around"},
        {KittenAction::Groom, 0.3, 3, 1, 0, 0, "groom"},
        {KittenAction::Stretch, 1.2, 2.6, 1, 0, 0, "stretch"},
        {KittenAction::Yawn, 1.0, 2.2, 1, 0, 0, "yawn"},
        {KittenAction::Love, 1.2, 2.2, 1, 0, 0, "love"},
        {KittenAction::Happy, 0.3, 0, 1, 0, 0, "happy"},
        {KittenAction::Curious, 1.0, 0, 1, 0, 0, "curious"},
        {KittenAction::Surprised, 1.0, 0, 1, 0, 0, "surprised"},
        {KittenAction::Wave, 0.2, 0, 1, 0, 0, "wave"},
        {KittenAction::Knock, 0.2, 0, 1, 0, 0, "knock"},
        {KittenAction::Jump, 0, 0, 1, 0, -8, "jump (rising)"},
        {KittenAction::Fall, 0, 0, 1, 0, 4, "fall"},
        {KittenAction::Land, 0.05, 0.28, 1, 0, 0, "land"},
        {KittenAction::Dangle, 0.3, 0, 1, 0, 0, "dangle"},
        {KittenAction::Walk, 0.6, 0, 1, 2, 0, "walk_parcel"},
        {KittenAction::SitDown, 0.25, 0.45, 1, 0, 0, "sit_down (mid)"},
        {KittenAction::StandUp, 0.25, 0.45, -1, 0, 0, "stand_up <- (mid)"},
        {KittenAction::Petted, 0.7, 0, 1, 0, 0, "petted"},
        {KittenAction::Peek, 0.3, 0, 1, 0, 0, "peek"},
        {KittenAction::StickNote, 0.9, 1.4, 1, 0, 0, "stick_note"},
        {KittenAction::Sad, 1.0, 0, 1, 0, 0, "sad"},
        {KittenAction::Roll, 1.0, 2.4, 1, 0, 0, "roll"},
        {KittenAction::Pounce, 0.9, 1.3, 1, 0, 0, "pounce (air)"},
        {KittenAction::Nuzzle, 0.5, 2.4, 1, 0, 0, "nuzzle +nose"},
        {KittenAction::PlayBow, 0.3, 1.4, 1, 0, 0, "play_bow"},
        {KittenAction::Run, 0.1, 0, 1, 0, 0, "run"},
        {KittenAction::HighFive, 1.1, 1.2, 1, 0, 0, "high_five +paw"},
        {KittenAction::Water, 2.6, 3.0, 1, 0, 0, "water +spout"},
        {KittenAction::Harvest, 2.3, 2.4, 1, 0, 0, "harvest +hold"},
        {KittenAction::Sniff, 1.9, 2.0, 1, 0, 0, "sniff"},
    };
    const int count = int(sizeof(items) / sizeof(items[0]));
    const int cols = 5, cellW = m_size + 50, cellH = m_size + 60;
    const int rows = (count + cols - 1) / cols;
    QImage image(cols * cellW, rows * cellH, QImage::Format_ARGB32_Premultiplied);
    image.fill(QColor(70, 78, 92)); // dark, so leftover fringes would show
    QPainter p(&image);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform, !m_pixel);
    for (int i = 0; i < count; ++i) {
        const Item &it = items[i];
        const QPointF origin((i % cols) * cellW, (i / cols) * cellH);
        const QPointF feet = origin + QPointF(cellW / 2.0, cellH - 28);
        p.setPen(QColor(110, 120, 135));
        p.drawLine(QPointF(origin.x() + 8, feet.y()), QPointF(origin.x() + cellW - 8, feet.y())); // baseline
        p.save();
        p.translate(feet);
        const QPointF top = paint(p, it.a, it.t, it.span, it.dir, 0, it.carry, it.vy, 1.0);
        p.restore();
        p.setPen(QColor(255, 120, 120));
        p.drawLine(feet + top + QPointF(-10, 0), feet + top + QPointF(10, 0)); // head-top marker
        const char *point = it.a == KittenAction::Nuzzle ? "nose" : it.a == KittenAction::HighFive ? "paw"
                            : it.a == KittenAction::Sit ? "cheek" : it.a == KittenAction::Water && has("water") ? "spout"
                            : it.a == KittenAction::Harvest && has("harvest") ? "hold" : nullptr;
        if (point) { // the contact point: a green cross
            const QPointF c = feet + anchor(QString::fromLatin1(point));
            p.setPen(QPen(QColor(90, 240, 120), 2));
            p.drawLine(c + QPointF(-7, 0), c + QPointF(7, 0));
            p.drawLine(c + QPointF(0, -7), c + QPointF(0, 7));
            if (it.a == KittenAction::Sit) { // and the cheek on the left of the picture
                const QPointF l = anchor(QStringLiteral("cheekLeft"));
                const QPointF cl = feet + QPointF(-l.x(), l.y());
                p.drawLine(cl + QPointF(-7, 0), cl + QPointF(7, 0));
                p.drawLine(cl + QPointF(0, -7), cl + QPointF(0, 7));
            }
        }
        p.setPen(QColor(220, 225, 235));
        p.drawText(QRectF(origin.x(), origin.y() + cellH - 22, cellW, 18), Qt::AlignCenter, it.label);
    }
    return image;
}

QPixmap SpriteKitten::frame(const QString &name, int index) const
{
    const Strip *s = find(name);
    if (!s || s->right.isEmpty())
        return QPixmap();
    return s->right.value(qBound(0, index, s->right.size() - 1));
}

double SpriteKitten::halfWidth() const { return m_halfWidth * m_scale; }

QPointF SpriteKitten::anchor(const QString &point) const
{
    if (point == "cheekLeft" && !m_anchors.contains(point))
        return anchor(QStringLiteral("cheek"));
    QPointF a = m_anchors.value(point, QPointF(-1, -1));
    if (a.x() < 0) // nothing to go by: from the body's width and a chibi head
        a = point == "paw"     ? QPointF(256 + m_halfWidth * 0.8, m_feet * 0.45)
            : point == "cheek" ? QPointF(256 + m_halfWidth * 0.75, m_feet * 0.5)
                               : QPointF(256 + m_halfWidth * 0.9, m_feet * 0.55);
    return QPointF(a.x() - kSource / 2.0, a.y() - m_feet) * m_scale;
}

QString SpriteKitten::anchorSource(const QString &point) const
{
    return m_anchorSource.value(point, QStringLiteral("estimated"));
}
double SpriteKitten::scruffDrop() const { return (m_feet - m_scruff) * m_scale; }

QPointF SpriteKitten::paint(QPainter &p, KittenAction action, double t, double span, int dir, double time,
                            int carrying, double vy, double speed) const
{
    enum Mode { Loop, Spread, Hold, Fixed };
    QString name = "idle_sit";
    Mode mode = Loop;
    double fps = 3;
    bool mirror = false; // only side-view strips are mirrored
    int fixedFrame = 0;

    switch (action) {
    case KittenAction::Walk:
        name = carrying == 2 ? "walk_parcel" : carrying == 1 ? "walk_note" : "walk";
        fps = 11 * speed;
        mirror = true;
        break;
    case KittenAction::SitDown: name = "sit_down"; mode = Spread; mirror = true; break;
    case KittenAction::StandUp: name = "stand_up"; mode = Spread; mirror = true; break;
    case KittenAction::Petted: name = "petted"; fps = 5; break;
    case KittenAction::Peek: name = "peek"; fps = 4; mirror = true; break;
    case KittenAction::StickNote: name = "stick_note"; mode = Spread; mirror = true; break;
    case KittenAction::Sad: name = "sad"; mode = Hold; fps = 3; break;
    case KittenAction::Roll: name = "roll"; mode = Spread; mirror = true; break;
    case KittenAction::Pounce: name = "pounce"; mode = Spread; mirror = true; break;
    case KittenAction::Nuzzle: name = "nuzzle"; fps = 5; mirror = true; break;
    case KittenAction::PlayBow: name = "play_bow"; fps = 6; mirror = true; break;
    case KittenAction::Run: name = "run"; fps = 14 * speed; mirror = true; break;
    case KittenAction::HighFive: name = "high_five"; mode = Spread; mirror = true; break;
    case KittenAction::Water: name = "water"; mode = Spread; mirror = true; break; // tip the can, hold it
    case KittenAction::Harvest: name = "harvest"; mode = Spread; mirror = true; break; // reach, pick, hug it
    case KittenAction::Sniff: name = "sniff"; mode = Spread; mirror = true; break;     // sniff, look up: found!
    case KittenAction::Stand:
    case KittenAction::Sit:
        name = "idle_sit";
        fps = 2.5;
        break;
    case KittenAction::LookAround: name = "look_around"; mode = Spread; break;
    case KittenAction::Groom: name = "groom"; fps = 5; break;
    case KittenAction::Stretch: name = "stretch"; mode = Spread; mirror = true; break;
    case KittenAction::Yawn: name = "yawn"; mode = Spread; break;
    case KittenAction::Sleep: name = "sleep"; fps = 1.4; mirror = true; break;
    case KittenAction::Knock: name = "knock"; fps = 6; mirror = true; break;
    case KittenAction::Wave: name = "wave"; fps = 6; break;
    case KittenAction::Jump: name = "jump"; mode = Fixed; fixedFrame = vy < -5 ? 1 : 2; mirror = true; break;
    case KittenAction::Fall: name = "fall"; fps = 6; mirror = true; break;
    case KittenAction::Land: name = "land"; mode = Spread; mirror = true; break;
    case KittenAction::Dangle: name = "dangle"; fps = 4; break;
    case KittenAction::Happy: name = "happy"; fps = 7; break;
    case KittenAction::Curious: name = "curious"; mode = Hold; fps = 5; break;
    case KittenAction::Surprised: name = "surprised"; mode = Hold; fps = 9; break;
    case KittenAction::Love: name = "love"; mode = Spread; break;
    }

    // Art not generated yet: use the closest existing action (keeps the same timing mode).
    static const QHash<QString, QStringList> fallbacks{
        {"walk_parcel", {"walk_note", "walk"}}, {"walk_note", {"walk"}},
        {"sit_down", {"idle_sit"}},            {"stand_up", {"idle_sit"}},
        {"petted", {"love", "happy"}},         {"peek", {"knock", "walk"}},
        {"stick_note", {"wave", "happy"}},     {"sad", {"curious"}},
        {"roll", {"happy"}},                   {"pounce", {"jump"}},
        {"wave", {"happy"}},                   {"love", {"happy"}},
        {"surprised", {"happy"}},              {"dangle", {"fall"}},
        {"knock", {"wave", "happy"}},
        {"nuzzle", {"peek", "petted", "love"}},  {"play_bow", {"pounce", "happy"}},
        {"run", {"walk"}},                       {"high_five", {"knock", "wave", "happy"}},
        {"water", {"knock", "idle_sit"}},
        {"harvest", {"knock", "happy"}},         {"sniff", {"peek", "curious"}},
    };
    const bool moving = action == KittenAction::Walk || action == KittenAction::Run;
    if (m_fps.contains(name))
        fps = m_fps.value(name) * (moving ? speed : 1.0);
    const Strip *s = find(name);
    for (const QString &alt : m_fallbacks.value(name) + fallbacks.value(name)) {
        if (s)
            break;
        s = find(alt);
        if (s && name == "play_bow" && alt == "pounce") { // its first frame: crouched, rear up
            mode = Fixed;
            fixedFrame = 0;
        } else if (s && (name == "high_five" || name == "water" || name == "harvest") && alt == "knock"
                   && m_knockReach >= 0) { // paw forward
            mode = Fixed;
            fixedFrame = m_knockReach;
        } else if (s && name == "run" && alt == "walk") {
            fps = (m_fps.contains("walk") ? m_fps.value("walk") : 11) * speed;
        }
    }
    if (!s) { // missing art: fall back to sitting
        s = find("idle_sit");
        mode = Loop;
        fps = 2.5;
        mirror = false;
    }
    const int n = s->right.size();
    int frame = 0;
    switch (mode) {
    case Loop: frame = int(std::floor(t * fps)) % n; break;
    case Spread: frame = span > 0 ? int(t / span * n) : 0; break;
    case Hold: frame = int(t * fps); break;
    case Fixed: frame = fixedFrame; break;
    }
    frame = qBound(0, frame, n - 1);

    // soft shadow under grounded poses
    const bool grounded = action != KittenAction::Jump && action != KittenAction::Fall
                          && action != KittenAction::Dangle;
    if (grounded) {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(90, 60, 40, 34));
        p.drawEllipse(QPointF(0, 0), 120 * m_scale, 14 * m_scale);
    }

    const QPixmap &pm = (mirror && dir < 0) ? s->left[frame] : s->right[frame];
    const QPointF topLeft(-m_size / 2.0, -m_feet * m_scale);
    p.drawPixmap(topLeft, pm);
    Q_UNUSED(time);
    return QPointF(0, (s->top[frame] - m_feet) * m_scale);
}
