#pragma once

#include <QDateTime>

// The clock lanpet puts into beacons and encrypted requests. Tests (--test-clock) can shift it
// and fake the time zone, to see what happens between two computers whose clocks disagree.
namespace TestClock {
inline qint64 g_shiftSecs = 0;
inline bool g_fakeZone = false;
inline int g_zoneSecs = 0;

inline qint64 nowSecs() { return QDateTime::currentSecsSinceEpoch() + g_shiftSecs; }
inline int utcOffsetSecs() { return g_fakeZone ? g_zoneSecs : QDateTime::currentDateTime().offsetFromUtc(); }
} // namespace TestClock
