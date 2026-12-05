#pragma once

#include "Kitten.h"

#include <QHash>
#include <QPixmap>
#include <QString>
#include <QStringList>
#include <QVector>

class QPainter;

// Plays the pet from a pet pack (see PetPacks.h): one PNG strip per action, frames laid out
// left to right, each frame square, feet on a common baseline. Side-view strips face right
// and are mirrored for walking left. pet.json in the folder may set the frame size, the
// baseline, per-action frame rates and which action stands in for a missing one.
class SpriteKitten
{
public:
    // frameSize: displayed size of one frame in logical pixels. `only`: load just these
    // actions (previews); empty loads everything.
    bool load(const QString &dir, int frameSize, qreal devicePixelRatio, const QStringList &only = QStringList());
    bool isLoaded() const { return m_strips.contains("idle_sit"); }
    bool has(const QString &name) const { return m_strips.contains(name); }
    QString directory() const { return m_dir; }
    QStringList loadedNames() const { return m_strips.keys(); }

    // Draws with the feet at the painter origin. `t` is the time spent in this action,
    // `span` its expected length (for actions spread over their duration), `speed` the
    // walking speed factor, `carrying` 0 nothing / 1 a note / 2 a parcel of files.
    // Returns the top of the drawn frame's artwork.
    QPointF paint(QPainter &p, KittenAction action, double t, double span, int dir, double time,
                  int carrying, double vy, double speed) const;

    QImage renderSheet() const; // every action through paint(), for checking alignment
    QPixmap frame(const QString &name, int index) const; // e.g. for the dialog avatar

    double halfWidth() const;   // half the character's width, for edge checks
    // Pixel art (pet.json "pixelArt": true): scaled by whole multiples of its grid
    // ("pixelGrid", default 64 art pixels across a frame) with nearest-neighbour sampling, so
    // every art pixel stays a sharp square. The shown size snaps to the nearest multiple.
    bool pixelArt() const { return m_pixel; }
    int displaySize() const { return m_size; }
    double scruffDrop() const;  // distance from the scruff down to the feet, for dragging

    // Contact points for playing with another pet, so two pets of any size touch where they
    // should: "nose" (the tip of the nose in the nuzzle pose), "paw" (the raised paw in the
    // high_five pose) and "cheek" (the side of the face, sitting face-on: where it is nuzzled). Displayed pixels from the feet, facing right (y up is
    // negative). From pet.json "anchors" (in the art's pixels) or, failing that, measured
    // from the art: the front-most point of the head / of the upper body.
    QPointF anchor(const QString &point) const;
    QString anchorSource(const QString &point) const; // "pet.json", "measured" or "estimated"
    bool hasAnchor(const QString &point) const { return m_anchors.contains(point); }

private:
    struct Strip
    {
        QVector<QPixmap> right; // as drawn
        QVector<QPixmap> left;  // mirrored
        QVector<int> top;       // first opaque row per frame, in source pixels
    };
    const Strip *find(const QString &name) const;

    QHash<QString, Strip> m_strips;
    QHash<QString, double> m_fps;              // pet.json overrides
    QHash<QString, QStringList> m_fallbacks;   // pet.json additions
    QHash<QString, QPointF> m_anchors;         // in 512-pixel frame units, frame top-left origin
    QHash<QString, QString> m_anchorSource;
    int m_knockReach = -1; // knock frame with the paw furthest forward (high_five stand-in)
    double m_feet = 480;     // baseline, in 512-pixel frame units
    double m_scruff = 75;    // where it is held when dragged
    double m_halfWidth = 175;
    QString m_dir;
    int m_size = 150;
    bool m_pixel = false;
    int m_grid = 64;
    double m_scale = 150.0 / 512.0;
};
