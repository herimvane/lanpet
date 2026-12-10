#pragma once

#include <QRect>
#include <QString>
#include <QVector>

// The top edges of other programs' windows, as places the pet can stand on.
//
// Each Ledge is a visible stretch of one window's top edge: the parts covered by windows
// in front of it are cut out. Coordinates are Qt's global (logical) screen coordinates.
// Windows of this program, minimised / cloaked / hidden windows, tool windows, desktops,
// docks and taskbars are left out. Supported on Windows and on X11 with an EWMH window
// manager (libX11 is loaded at run time); elsewhere scan() returns nothing.
struct Ledge
{
    int left = 0, right = 0; // visible stretch, [left, right)
    int y = 0;               // top edge of the window
    int windowLeft = 0;      // whole window's left edge (to follow it when it moves)
    int windowRight = 0;     // and its right edge
    quint64 window = 0;      // native window handle
    QString program;         // which program it belongs to ("notepad", "deepin-terminal"), lower case
    QString title;           // for tests (--test-ledge-drop); never logged
};

namespace Ledges {
bool supported();
// A compositing manager blends translucent windows (X11: UOS "特效模式"; Windows: always). Without
// one (UOS "普通模式") partly transparent pixels cannot be blended, only cut away.
bool compositing();
QVector<Ledge> scan(); // front-most window first
// Every visible window of other programs, whole (logical), front-most first: for 截图.
QVector<QRect> windows();
// Just where one window's top-left corner is now (logical; the same edge scan() reports), cheap
// enough to call every frame to ride along while it is dragged or resized; `right`: its right edge
// too. False if it is gone or minimised.
bool windowTop(quint64 window, int *left, int *top, int *right = nullptr);
// Diagnosis (--trace-ledges): log each window's raw geometry when it changes (X11: program
// class, client rectangle, frame and shadow extents, scale, resulting top edge). No titles.
void setTrace(bool on);
}
