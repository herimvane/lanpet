#pragma once

#include <QElapsedTimer>
#include <QHash>
#include <QList>
#include <QObject>
#include <QPointer>
#include <QTimer>

#include <functional>

class PetWidget;

// The pets on this screen playing together: this computer's own pet and the ones visiting.
// All of them live in this program, so a scene is directed here and needs no messages.
//
// A scene is a few steps; each step starts something (walk to a spot, an action, a line, an
// effect) and is over when its pets are done or its time is up. Each pet only plays its own
// single-pet actions; the director places them, turns them and times them, so any two pets
// can play together, whatever their looks.
//
//   greet     a guest has just come in: the two meet, wave and are happy (hearts)
//   farewell  a guest sets off home: the own pet waves after it
//   clone     a clone comes in: the own pet waves at it (the clone is busy)
//   sniff     two meet, one is curious, the other surprised, then happy
//   chase     one pounces, the other runs off, the first runs after it
//   nap       two lie down next to each other for a while
//   nuzzle    one rubs its face against the other's cheek; the other sits and enjoys it
//   highfive  two meet paw to paw and high-five (a clap where the paws meet)
//
// Where two pets touch comes from each pack's contact points (SpriteKitten::anchor), so a
// big pet and a small one still touch where they should. Optional actions (nuzzle, play_bow, run,
// high_five) stand in with similar ones in packs that do not have them.
//
// One scene at a time; the same two pets not again for a while. The user and errands come
// first: picking a pet up, clicking it, or sending it off ends the scene at once.
class Play : public QObject
{
    Q_OBJECT
public:
    Play(std::function<PetWidget *()> own, std::function<QList<PetWidget *>()> guests, bool demo,
         QObject *parent = nullptr);

    void guestArrived(PetWidget *guest);
    void guestLeaving(PetWidget *guest);
    void cloneArrived(PetWidget *clone);
    void force(const QString &scene); // tests: start this scene as soon as two pets are free

private:
    struct Step
    {
        std::function<void()> start;
        std::function<bool()> done; // null: just wait for the time
        int ms;                      // time limit (or the time to wait)
    };

    void look();    // every second: a pet to greet, or a chance for a game
    void advance(); // every 100 ms while a scene runs
    void begin(const QString &scene, const QList<PetWidget *> &cast, const QList<Step> &steps);
    void finish();
    void abort(const QString &why);
    bool startScene(const QString &scene, PetWidget *a, PetWidget *b);
    Step meet(PetWidget *a, PetWidget *b, double gap, double speed);
    // a's contact point `pa` against b's `pb` (pressing in by `press` pixels)
    Step meetAt(PetWidget *a, PetWidget *b, const QString &pa, const QString &pb, double press, double speed);
    Step faceEachOther(PetWidget *a, PetWidget *b, const QString &pa, const QString &pb);
    QString pairKey(PetWidget *a, PetWidget *b) const;

    std::function<PetWidget *()> m_own;
    std::function<QList<PetWidget *>()> m_guests;
    bool m_demo;
    QTimer m_lookTimer;
    QTimer m_stepTimer;

    QString m_scene; // running now (empty: none)
    QList<QPointer<PetWidget>> m_cast;
    QList<Step> m_steps;
    int m_step = -1;
    QElapsedTimer m_stepClock;

    QList<QPair<QPointer<PetWidget>, qint64>> m_toGreet; // guests that came in, and when
    QHash<QString, qint64> m_pairLast;                   // pair -> last scene (ms)
    qint64 m_lastSceneMs = 0;
    QStringList m_forced;
};
