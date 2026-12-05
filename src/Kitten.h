#pragma once

#include <QColor>
#include <QImage>
#include <QPointF>
#include <QString>

class QPainter;

// A code-drawn chibi kitten: big front-facing head, small round body, stubby legs, striped
// tail and a neckerchief. Sitting actions show the body from the front, moving actions from
// the side. Actions are functions of time that produce a pose; switching actions blends
// between poses so movement stays smooth.
enum class KittenAction {
    Walk, Stand, Sit, LookAround, Groom, Stretch, Yawn, Sleep,
    Knock, Wave, Jump, Fall, Land, Dangle,
    Happy, Curious, Surprised, Love,
    // second batch (sprite art; the code-drawn kitten reuses a similar pose)
    SitDown, StandUp, Petted, Peek, StickNote, Sad, Roll, Pounce,
    // third batch, optional: for playing with another pet (see Play)
    Nuzzle, PlayBow, Run, HighFive,
    // fourth batch, optional: watering flowers (the window garden, removed in 1.1; packs may still have it)
    Water,
    // fifth batch, optional: picking what grew, and sniffing the ground (also from the window garden)
    Harvest, Sniff,
};

enum class KittenMark { None, Zzz, Question, Exclaim, Heart, Sparkle };

struct KittenPose
{
    double front = 0;      // >= 0.5: front-facing sitting body, else side view
    double bodyAngle = 0;  // side view: degrees around the hip; negative = front up
    double bodyDrop = 0;   // px the body sinks (negative = rises)
    double squash = 0;     // > 0 squashed, < 0 stretched
    double legTuck = 0;    // 1 = legs folded under the body
    double hang = 0;       // 1 = legs dangle instead of reaching the ground
    double walk = 0;       // walk-cycle amplitude
    double frontReach = 0; // front paws pushed forward (stretch)
    double pawRaise = 0;   // near front paw lifted towards (pawX, pawY) from the shoulder
    double pawX = 0;
    double pawY = 0;
    double headX = 0;
    double headY = 0;
    double headTilt = 0;   // degrees
    double lookX = 0.3;    // -1..1, + = towards the facing direction
    double lookY = 0;
    double eyeOpen = 1;
    double happy = 0;      // >= 0.5: ^ ^ eyes
    double surprise = 0;   // >= 0.5: round O eyes and an "o" mouth
    double mouth = 0;      // 0 closed .. 1 wide open
    double tongue = 0;
    double ears = 0;       // degrees; negative = flattened
    double tailAngle = 60; // side view: degrees from pointing straight back; + = up
    double tailCurl = 30;  // extra degrees per tail segment
    double tailSwish = 8;  // swish amplitude, degrees
    KittenMark mark = KittenMark::None;
};

namespace Kitten {
KittenPose pose(KittenAction action, double t);
KittenPose blend(const KittenPose &from, const KittenPose &to, double k);
double duration(KittenAction action); // length of one-shot actions; 0 = loops forever

// Draws with the feet at (0,0), facing dir (+1 right / -1 left). `coat` is the patch and
// stripe colour (orange, grey, ...). `time` drives breathing, blinking and the tail;
// `walkPhase` drives the legs. Returns the top of the head (above the ears).
QPointF paint(QPainter &p, const KittenPose &pose, const QColor &coat, int dir, double time,
              double walkPhase, bool carryingNote);

QImage renderSheet(const QColor &coat); // every action on one image, for reviewing the art
} // namespace Kitten
