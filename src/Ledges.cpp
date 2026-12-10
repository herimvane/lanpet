#include "Ledges.h"

#include <QDebug>
#include <QGuiApplication>
#include <QHash>
#include <QPair>
#include <QPointF>
#include <QRect>
#include <QScreen>

#include <cmath>

namespace {

bool g_trace = false;
QHash<quint64, QString> g_traced; // window -> last line logged for it

struct Rect
{
    int l, t, r, b; // native (device) pixels; right and bottom exclusive
};

// The parts of [l, r) at height y that no window in `above` covers.
QVector<QPair<int, int>> visibleStretches(int l, int r, int y, const QVector<Rect> &above)
{
    QVector<QPair<int, int>> parts{qMakePair(l, r)};
    for (const Rect &o : above) {
        if (!(o.t <= y && o.b > y))
            continue;
        QVector<QPair<int, int>> next;
        for (const auto &p : qAsConst(parts)) {
            if (o.r <= p.first || o.l >= p.second) {
                next << p;
                continue;
            }
            if (o.l > p.first)
                next << qMakePair(p.first, o.l);
            if (o.r < p.second)
                next << qMakePair(o.r, p.second);
        }
        parts = next;
        if (parts.isEmpty())
            break;
    }
    return parts;
}

// Qt 5 keeps each screen's top-left corner in device pixels and scales from there.
QScreen *screenForNative(const QPoint &n)
{
    const QList<QScreen *> screens = QGuiApplication::screens();
    for (QScreen *s : screens) {
        const QRect g = s->geometry();
        if (QRect(g.topLeft(), g.size() * s->devicePixelRatio()).contains(n))
            return s;
    }
    return QGuiApplication::primaryScreen();
}

QPointF toLogical(QScreen *s, const QPoint &n)
{
    const QPoint origin = s->geometry().topLeft();
    return QPointF(origin) + QPointF(n - origin) / s->devicePixelRatio();
}

// A whole window in Qt's logical coordinates (for 截图: click a window to take all of it).
QRect logicalRect(const Rect &w)
{
    QScreen *s = screenForNative(QPoint(qMax(w.l, 0) + 20, w.t + 2));
    const QPointF a = toLogical(s, QPoint(w.l, w.t)), b = toLogical(s, QPoint(w.r, w.b));
    return QRect(QPoint(qRound(a.x()), qRound(a.y())), QPoint(qRound(b.x()) - 1, qRound(b.y()) - 1));
}

void addLedges(QVector<Ledge> &out, const Rect &w, quint64 id, const QString &title, const QString &program,
               const QVector<Rect> &above)
{
    if (w.r - w.l < 120 || w.b - w.t < 60)
        return; // too small to be worth standing on
    QScreen *s = screenForNative(QPoint(qMax(w.l, 0) + 20, w.t + 2));
    if (!s)
        return;
    const double windowLeft = toLogical(s, QPoint(w.l, w.t)).x();
    const double windowRight = toLogical(s, QPoint(w.r, w.t)).x();
    const QVector<QPair<int, int>> parts = visibleStretches(w.l, w.r, w.t, above);
    for (const auto &p : parts) {
        const QPointF a = toLogical(s, QPoint(p.first, w.t));
        const QPointF b = toLogical(s, QPoint(p.second, w.t));
        Ledge ledge;
        ledge.left = int(std::ceil(a.x()));
        ledge.right = int(std::floor(b.x()));
        ledge.y = qRound(a.y());
        ledge.windowLeft = qRound(windowLeft);
        ledge.windowRight = qRound(windowRight);
        ledge.window = id;
        ledge.program = program.toLower();
        ledge.title = title;
        if (ledge.right - ledge.left >= 40)
            out << ledge;
    }
}

} // namespace

// ---------------------------------------------------------------------------
#if defined(Q_OS_WIN)

#include <windows.h>
#include <dwmapi.h>

// (Vista and later; MinGW's headers hide it behind _WIN32_WINNT)
extern "C" __declspec(dllimport) BOOL WINAPI QueryFullProcessImageNameW(HANDLE, DWORD, LPWSTR, PDWORD);

namespace {
// The program's file name without ".exe" ("notepad"); its window class if the process cannot be
// asked (a program running as administrator).
QString programOf(DWORD pid, const QString &klass)
{
    static QHash<DWORD, QString> cache;
    auto it = cache.constFind(pid);
    if (it != cache.constEnd())
        return it.value();
    QString name;
    if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        wchar_t path[MAX_PATH];
        DWORD n = MAX_PATH;
        if (QueryFullProcessImageNameW(p, 0, path, &n)) {
            name = QString::fromWCharArray(path, int(n)).section(QLatin1Char('\\'), -1);
            if (name.endsWith(QLatin1String(".exe"), Qt::CaseInsensitive))
                name.chop(4);
        }
        CloseHandle(p);
    }
    if (name.isEmpty())
        name = klass;
    if (cache.size() > 500)
        cache.clear();
    cache.insert(pid, name);
    return name;
}
} // namespace

bool Ledges::compositing()
{
    return true; // (Windows: layered windows always blend)
}

bool Ledges::supported()
{
    return true;
}

static QVector<Ledge> scanWindows(QVector<QRect> *rects)
{
    QVector<Ledge> out;
    QVector<Rect> above; // every visible window in front of the current one
    const DWORD self = GetCurrentProcessId();
    wchar_t buf[256];
    // Z order, front-most first.
    for (HWND h = GetTopWindow(nullptr); h; h = GetWindow(h, GW_HWNDNEXT)) {
        if (!IsWindowVisible(h) || IsIconic(h))
            continue;
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        if (pid == self)
            continue; // the pet, its notes and dialogs
        int cloaked = 0; // on another virtual desktop, or a suspended store app
        if (SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof cloaked)) && cloaked)
            continue;
        const LONG ex = GetWindowLongW(h, GWL_EXSTYLE);
        if (ex & WS_EX_TRANSPARENT)
            continue; // click-through overlays draw nothing solid
        if (ex & WS_EX_LAYERED) {
            BYTE alpha = 255;
            DWORD flags = 0;
            if (GetLayeredWindowAttributes(h, nullptr, &alpha, &flags) && (flags & LWA_ALPHA) && alpha == 0)
                continue; // fully transparent
        }
        RECT r; // without the invisible resize borders
        if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof r)) && !GetWindowRect(h, &r))
            continue;
        if (r.right <= r.left || r.bottom <= r.top)
            continue;
        GetClassNameW(h, buf, 256);
        const QString klass = QString::fromWCharArray(buf);
        if (klass == QLatin1String("Progman") || klass == QLatin1String("WorkerW"))
            continue; // the desktop itself
        const Rect w{int(r.left), int(r.top), int(r.right), int(r.bottom)};
        const bool shell = klass.startsWith(QLatin1String("Shell_")); // taskbars
        // a real window has a title bar, a sizing border or a window menu (frameless Chromium and
        // Electron windows keep them too); a bare box without any is a floating widget or a
        // notification frame, often drawn fully transparent (Aliyun Drive's corner box): not a ledge
        const LONG style = GetWindowLongW(h, GWL_STYLE);
        const bool framed = (style & (WS_CAPTION | WS_THICKFRAME | WS_SYSMENU)) != 0;
        const bool appWindow = !shell && framed && !(ex & WS_EX_TOOLWINDOW) && !(ex & WS_EX_NOACTIVATE)
                               && (GetWindow(h, GW_OWNER) == nullptr || (ex & WS_EX_APPWINDOW))
                               && GetWindowTextLengthW(h) > 0 && !IsZoomed(h);
        if (appWindow) {
            const int n = GetWindowTextW(h, buf, 256);
            const QString title = QString::fromWCharArray(buf, qMax(n, 0));
            addLedges(out, w, quint64(quintptr(h)), title, programOf(pid, klass), above);
        }
        if (rects && w.r - w.l >= 40 && w.b - w.t >= 24)
            *rects << logicalRect(w);
        above << w;
    }
    return out;
}

QVector<Ledge> Ledges::scan()
{
    return scanWindows(nullptr);
}

QVector<QRect> Ledges::windows()
{
    QVector<QRect> rects;
    scanWindows(&rects);
    return rects;
}

bool Ledges::windowTop(quint64 window, int *left, int *top, int *right)
{
    const HWND h = HWND(quintptr(window));
    if (!IsWindow(h) || !IsWindowVisible(h) || IsIconic(h))
        return false;
    RECT r;
    if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof r)) && !GetWindowRect(h, &r))
        return false;
    QScreen *s = screenForNative(QPoint(qMax(int(r.left), 0) + 20, int(r.top) + 2));
    if (!s)
        return false;
    const QPointF p = toLogical(s, QPoint(int(r.left), int(r.top)));
    *left = qRound(p.x());
    *top = qRound(p.y());
    if (right)
        *right = qRound(toLogical(s, QPoint(int(r.right), int(r.top))).x());
    return true;
}

// ---------------------------------------------------------------------------
#elif defined(Q_OS_UNIX) && !defined(Q_OS_MACOS)

#include <QLibrary>
#include <unistd.h>

namespace {

// Just enough of Xlib, loaded at run time so building needs no X11 headers.
typedef struct _XDisplay Display;
typedef unsigned long XWin;
typedef unsigned long XAtom;
typedef int (*XErrorHandlerFn)(Display *, void *);

enum Atom {
    ClientListStacking, ClientList, CurrentDesktop, WmPid, WmDesktop, WmState, StateHidden,
    StateFullscreen, StateMaxVert, WmWindowType, TypeNormal, TypeDialog, TypeDesktop,
    FrameExtents, GtkFrameExtents, WmName, Utf8String, WmClass, AtomCount
};
const char *const kAtomNames[AtomCount] = {
    "_NET_CLIENT_LIST_STACKING", "_NET_CLIENT_LIST", "_NET_CURRENT_DESKTOP", "_NET_WM_PID",
    "_NET_WM_DESKTOP", "_NET_WM_STATE", "_NET_WM_STATE_HIDDEN", "_NET_WM_STATE_FULLSCREEN",
    "_NET_WM_STATE_MAXIMIZED_VERT", "_NET_WM_WINDOW_TYPE", "_NET_WM_WINDOW_TYPE_NORMAL",
    "_NET_WM_WINDOW_TYPE_DIALOG", "_NET_WM_WINDOW_TYPE_DESKTOP", "_NET_FRAME_EXTENTS",
    "_GTK_FRAME_EXTENTS", "_NET_WM_NAME", "UTF8_STRING", "WM_CLASS"};

struct Xlib
{
    bool ok = false;
    Display *dpy = nullptr;
    XWin root = 0;
    XAtom atoms[AtomCount] = {};

    Display *(*OpenDisplay)(const char *) = nullptr;
    XWin (*DefaultRootWindow)(Display *) = nullptr;
    XAtom (*InternAtom)(Display *, const char *, int) = nullptr;
    int (*GetWindowProperty)(Display *, XWin, XAtom, long, long, int, XAtom, XAtom *, int *,
                             unsigned long *, unsigned long *, unsigned char **) = nullptr;
    int (*Free)(void *) = nullptr;
    XWin (*GetSelectionOwner)(Display *, XAtom) = nullptr; // (optional: the compositor check)
    int (*DefaultScreen)(Display *) = nullptr;
    int (*TranslateCoordinates)(Display *, XWin, XWin, int, int, int *, int *, XWin *) = nullptr;
    int (*GetGeometry)(Display *, XWin, XWin *, int *, int *, unsigned *, unsigned *, unsigned *,
                       unsigned *) = nullptr;
    XErrorHandlerFn (*SetErrorHandler)(XErrorHandlerFn) = nullptr;
    int (*Sync)(Display *, int) = nullptr;
};

int ignoreXErrors(Display *, void *)
{
    return 0; // a window closed while we were looking at it: just skip it
}

Xlib &xlib()
{
    static Xlib x;
    static bool tried = false;
    if (tried)
        return x;
    tried = true;
    if (QGuiApplication::platformName() != QLatin1String("xcb"))
        return x; // Wayland etc.: no way to see other windows
    static QLibrary lib(QStringLiteral("X11"), 6);
    if (!lib.load())
        return x;
    auto get = [](const char *name) { return lib.resolve(name); };
    x.OpenDisplay = reinterpret_cast<decltype(x.OpenDisplay)>(get("XOpenDisplay"));
    x.DefaultRootWindow = reinterpret_cast<decltype(x.DefaultRootWindow)>(get("XDefaultRootWindow"));
    x.InternAtom = reinterpret_cast<decltype(x.InternAtom)>(get("XInternAtom"));
    x.GetWindowProperty = reinterpret_cast<decltype(x.GetWindowProperty)>(get("XGetWindowProperty"));
    x.Free = reinterpret_cast<decltype(x.Free)>(get("XFree"));
    x.GetSelectionOwner = reinterpret_cast<decltype(x.GetSelectionOwner)>(get("XGetSelectionOwner"));
    x.DefaultScreen = reinterpret_cast<decltype(x.DefaultScreen)>(get("XDefaultScreen"));
    x.TranslateCoordinates = reinterpret_cast<decltype(x.TranslateCoordinates)>(get("XTranslateCoordinates"));
    x.GetGeometry = reinterpret_cast<decltype(x.GetGeometry)>(get("XGetGeometry"));
    x.SetErrorHandler = reinterpret_cast<decltype(x.SetErrorHandler)>(get("XSetErrorHandler"));
    x.Sync = reinterpret_cast<decltype(x.Sync)>(get("XSync"));
    if (!x.OpenDisplay || !x.DefaultRootWindow || !x.InternAtom || !x.GetWindowProperty || !x.Free
        || !x.TranslateCoordinates || !x.GetGeometry || !x.SetErrorHandler || !x.Sync)
        return x;
    x.dpy = x.OpenDisplay(nullptr);
    if (!x.dpy)
        return x;
    x.root = x.DefaultRootWindow(x.dpy);
    for (int i = 0; i < AtomCount; ++i)
        x.atoms[i] = x.InternAtom(x.dpy, kAtomNames[i], 0);
    x.ok = true;
    return x;
}

// A format-32 property (Xlib hands these back as longs).
QVector<unsigned long> prop32(Xlib &x, XWin w, Atom atom)
{
    QVector<unsigned long> v;
    XAtom type = 0;
    int format = 0;
    unsigned long n = 0, after = 0;
    unsigned char *data = nullptr;
    if (x.GetWindowProperty(x.dpy, w, x.atoms[atom], 0, 4096, 0, 0 /*AnyPropertyType*/, &type, &format,
                            &n, &after, &data) == 0 && data) {
        if (format == 32) {
            const unsigned long *p = reinterpret_cast<const unsigned long *>(data);
            v.reserve(int(n));
            for (unsigned long i = 0; i < n; ++i)
                v << p[i];
        }
        x.Free(data);
    }
    return v;
}

QString windowName(Xlib &x, XWin w)
{
    XAtom type = 0;
    int format = 0;
    unsigned long n = 0, after = 0;
    unsigned char *data = nullptr;
    QString name;
    if (x.GetWindowProperty(x.dpy, w, x.atoms[WmName], 0, 256, 0, x.atoms[Utf8String], &type, &format,
                            &n, &after, &data) == 0 && data) {
        if (format == 8)
            name = QString::fromUtf8(reinterpret_cast<const char *>(data), int(n));
        x.Free(data);
    }
    return name;
}

// The program's class (WM_CLASS, second string), e.g. "deepin-terminal": tells the trace which
// toolkit drew the window, without logging what is in it.
QString windowClass(Xlib &x, XWin w)
{
    XAtom type = 0;
    int format = 0;
    unsigned long n = 0, after = 0;
    unsigned char *data = nullptr;
    QString cls;
    if (x.GetWindowProperty(x.dpy, w, x.atoms[WmClass], 0, 256, 0, 0, &type, &format, &n, &after, &data) == 0
        && data) {
        if (format == 8) {
            const QList<QByteArray> parts = QByteArray(reinterpret_cast<const char *>(data), int(n)).split('\0');
            cls = QString::fromLocal8Bit(parts.value(1, parts.value(0)));
        }
        x.Free(data);
    }
    return cls.isEmpty() ? QStringLiteral("?") : cls;
}

QString extentsText(const QVector<unsigned long> &e)
{
    return e.size() == 4 ? QStringLiteral("%1,%2,%3,%4").arg(e[0]).arg(e[1]).arg(e[2]).arg(e[3]) : QStringLiteral("-");
}

} // namespace

bool Ledges::compositing()
{
    Xlib &x = xlib();
    if (!x.ok || !x.GetSelectionOwner || !x.DefaultScreen)
        return false;
    // a compositing manager owns the _NET_WM_CM_S<screen> selection (UOS: "特效模式")
    const QByteArray name = "_NET_WM_CM_S" + QByteArray::number(x.DefaultScreen(x.dpy));
    return x.GetSelectionOwner(x.dpy, x.InternAtom(x.dpy, name.constData(), 0)) != 0;
}

bool Ledges::supported()
{
    Xlib &x = xlib();
    if (!x.ok)
        return false;
    XErrorHandlerFn old = x.SetErrorHandler(ignoreXErrors);
    const bool wm = !prop32(x, x.root, ClientListStacking).isEmpty() || !prop32(x, x.root, ClientList).isEmpty();
    x.Sync(x.dpy, 0);
    x.SetErrorHandler(old);
    return wm;
}

static QVector<Ledge> scanWindows(QVector<QRect> *rects)
{
    QVector<Ledge> out;
    Xlib &x = xlib();
    if (!x.ok)
        return out;
    XErrorHandlerFn old = x.SetErrorHandler(ignoreXErrors);
    QVector<unsigned long> list = prop32(x, x.root, ClientListStacking); // bottom to top
    if (list.isEmpty())
        list = prop32(x, x.root, ClientList);
    const QVector<unsigned long> current = prop32(x, x.root, CurrentDesktop);
    const unsigned long self = (unsigned long)getpid();
    QVector<Rect> above;
    for (int i = list.size() - 1; i >= 0; --i) {
        const XWin w = list.at(i);
        const QVector<unsigned long> pid = prop32(x, w, WmPid);
        if (!pid.isEmpty() && pid.first() == self)
            continue;
        const QVector<unsigned long> desk = prop32(x, w, WmDesktop);
        if (!desk.isEmpty() && !current.isEmpty() && desk.first() != current.first() && desk.first() != 0xFFFFFFFFul)
            continue; // on another workspace
        const QVector<unsigned long> state = prop32(x, w, WmState);
        if (state.contains(x.atoms[StateHidden]))
            continue; // minimised
        const bool big = state.contains(x.atoms[StateFullscreen]) || state.contains(x.atoms[StateMaxVert]);
        const QVector<unsigned long> types = prop32(x, w, WmWindowType);
        const unsigned long type = types.isEmpty() ? x.atoms[TypeNormal] : types.first();
        if (type == x.atoms[TypeDesktop])
            continue;
        const bool appWindow = (type == x.atoms[TypeNormal] || type == x.atoms[TypeDialog]) && !big;

        XWin rootReturn = 0, child = 0;
        int gx = 0, gy = 0, rx = 0, ry = 0;
        unsigned gw = 0, gh = 0, border = 0, depth = 0;
        if (!x.GetGeometry(x.dpy, w, &rootReturn, &gx, &gy, &gw, &gh, &border, &depth)
            || !x.TranslateCoordinates(x.dpy, w, x.root, 0, 0, &rx, &ry, &child))
            continue;
        Rect rect{rx, ry, rx + int(gw), ry + int(gh)};
        const QVector<unsigned long> frame = prop32(x, w, FrameExtents); // title bar drawn by the WM
        if (frame.size() == 4) {
            rect.l -= int(frame[0]);
            rect.r += int(frame[1]);
            rect.t -= int(frame[2]);
            rect.b += int(frame[3]);
        }
        const QVector<unsigned long> shadow = prop32(x, w, GtkFrameExtents); // client-side shadow
        if (shadow.size() == 4) {
            rect.l += int(shadow[0]);
            rect.r -= int(shadow[1]);
            rect.t += int(shadow[2]);
            rect.b -= int(shadow[3]);
        }
        if (rect.r <= rect.l || rect.b <= rect.t)
            continue;
        if (g_trace && appWindow) {
            QScreen *s = screenForNative(QPoint(qMax(rect.l, 0) + 20, rect.t + 2));
            const QString line =
                QStringLiteral("ledges: window %1 class %2 | client %3,%4 %5x%6 border %7 | frame(l,r,t,b) %8 | "
                               "gtk(l,r,t,b) %9 | dpr %10 | top edge %11 (logical)")
                    .arg(QString::number(quint64(w), 16), windowClass(x, w))
                    .arg(rx).arg(ry).arg(gw).arg(gh).arg(border)
                    .arg(extentsText(frame), extentsText(shadow))
                    .arg(s ? s->devicePixelRatio() : 1.0)
                    .arg(s ? toLogical(s, QPoint(rect.l, rect.t)).y() : double(rect.t));
            if (g_traced.value(quint64(w)) != line) {
                g_traced.insert(quint64(w), line);
                qInfo().noquote() << line;
            }
        }
        if (appWindow)
            addLedges(out, rect, quint64(w), windowName(x, w), windowClass(x, w), above);
        if (rects && rect.r - rect.l >= 40 && rect.b - rect.t >= 24)
            *rects << logicalRect(rect);
        above << rect;
    }
    x.Sync(x.dpy, 0);
    x.SetErrorHandler(old);
    return out;
}

QVector<Ledge> Ledges::scan()
{
    return scanWindows(nullptr);
}

QVector<QRect> Ledges::windows()
{
    QVector<QRect> rects;
    scanWindows(&rects);
    return rects;
}

bool Ledges::windowTop(quint64 window, int *left, int *top, int *right)
{
    Xlib &x = xlib();
    if (!x.ok)
        return false;
    const XWin w = XWin(window);
    XErrorHandlerFn old = x.SetErrorHandler(ignoreXErrors);
    bool ok = false;
    XWin rootReturn = 0, child = 0;
    int gx = 0, gy = 0, rx = 0, ry = 0;
    unsigned gw = 0, gh = 0, border = 0, depth = 0;
    if (!prop32(x, w, WmState).contains(x.atoms[StateHidden])
        && x.GetGeometry(x.dpy, w, &rootReturn, &gx, &gy, &gw, &gh, &border, &depth)
        && x.TranslateCoordinates(x.dpy, w, x.root, 0, 0, &rx, &ry, &child)) {
        int l = rx, t = ry, r = rx + int(gw); // the same edges as scan(): plus the WM's frame, minus a client-side shadow
        const QVector<unsigned long> frame = prop32(x, w, FrameExtents);
        if (frame.size() == 4) {
            l -= int(frame[0]);
            r += int(frame[1]);
            t -= int(frame[2]);
        }
        const QVector<unsigned long> shadow = prop32(x, w, GtkFrameExtents);
        if (shadow.size() == 4) {
            l += int(shadow[0]);
            r -= int(shadow[1]);
            t += int(shadow[2]);
        }
        if (QScreen *s = screenForNative(QPoint(qMax(l, 0) + 20, t + 2))) {
            const QPointF p = toLogical(s, QPoint(l, t));
            *left = qRound(p.x());
            *top = qRound(p.y());
            if (right)
                *right = qRound(toLogical(s, QPoint(r, t)).x());
            ok = true;
        }
    }
    x.Sync(x.dpy, 0);
    x.SetErrorHandler(old);
    return ok;
}

// ---------------------------------------------------------------------------
#else

bool Ledges::compositing()
{
    return false;
}

bool Ledges::supported()
{
    return false;
}

QVector<Ledge> Ledges::scan()
{
    return {};
}

QVector<QRect> Ledges::windows()
{
    return {};
}

bool Ledges::windowTop(quint64, int *, int *, int *)
{
    return false;
}

#endif

void Ledges::setTrace(bool on)
{
    g_trace = on;
    if (!on)
        return;
    for (QScreen *s : QGuiApplication::screens())
        qInfo().noquote() << "ledges: screen" << s->name() << "geometry" << s->geometry() << "available"
                          << s->availableGeometry() << "dpr" << s->devicePixelRatio() << "| platform"
                          << QGuiApplication::platformName();
}
