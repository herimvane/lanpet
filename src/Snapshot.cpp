#include "Snapshot.h"

#include "Ledges.h"
#include "Markup.h"
#include "Ux.h"

#include <QApplication>
#include <QBuffer>
#include <QClipboard>
#include <QCursor>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFrame>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QPainter>
#include <QPainterPath>
#include <QPointer>
#include <QPushButton>
#include <QScreen>
#include <QStandardPaths>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWindow>
#include <QtMath>

namespace Snapshot {
namespace {

const int kMinSide = 5; // smaller drags are clicks: no selection

class Overlay;

struct Session
{
    QList<QPointer<Overlay>> overlays;
    Options options;
    QVector<QRect> windows; // other programs' windows when it started, front-most first
    SendFn send;
};

// "带上小橘": the pet's face and name in a pill at the bottom right of `area` (image pixels;
// `u` image pixels per screen pixel). Left off pictures too small for it.
void paintBadge(QPainter &p, const QSizeF &area, qreal u, const QString &name)
{
    QFont f;
    f.setPixelSize(qMax(6, qRound(13 * u)));
    f.setBold(true);
    const QFontMetricsF fm(f);
    const qreal h = 34 * u, pad = 5 * u, face = 26 * u;
    const qreal w = pad + face + 6 * u + fm.horizontalAdvance(name) + 12 * u;
    if (area.width() < w + 40 * u || area.height() < h + 40 * u)
        return;
    const QRectF pill(area.width() - w - 10 * u, area.height() - h - 10 * u, w, h);
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.setPen(QPen(QColor(0, 0, 0, 30), u));
    p.setBrush(QColor(255, 255, 255, 230));
    p.drawRoundedRect(pill, h / 2, h / 2);
    const QRectF faceRect(pill.left() + pad, pill.center().y() - face / 2, face, face);
    const QPixmap avatar = Ux::mascot(qMax(8, qCeil(face)));
    p.drawPixmap(faceRect, avatar, QRectF(avatar.rect()));
    p.setFont(f);
    p.setPen(QColor("#4A3427"));
    p.drawText(QRectF(faceRect.right() + 6 * u, pill.top(), pill.right() - faceRect.right(), h),
               Qt::AlignVCenter | Qt::AlignLeft, name);
    p.restore();
}
Session *g_session = nullptr;

void finish(); // closes every overlay and ends the session

// One screen, frozen: what was on it when 截图 started, dimmed except for the selection.
class Overlay : public QWidget
{
public:
    Overlay(QScreen *screen, const QPixmap &shot)
        : QWidget(nullptr, Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool)
        , m_screen(screen)
        , m_shot(shot)
    {
        setWindowTitle(QStringLiteral("lanpet 截图"));
        setCursor(Qt::CrossCursor);
        setMouseTracking(true);
        setFocusPolicy(Qt::StrongFocus);
        setGeometry(screen->geometry());
        winId();
        if (windowHandle())
            windowHandle()->setScreen(screen);
    }

    QScreen *shotScreen() const { return m_screen; }

    void previewSelect(const QRect &sel, const QList<Markup::Mark> &marks) // --render-ui
    {
        m_sel = sel;
        for (const Markup::Mark &m : marks)
            m_markup.add(m);
        m_markup.setTool(Markup::Tool::Box);
        selectionMade();
    }

    void clearSelection()
    {
        m_sel = QRect();
        m_hover = QRect();
        m_crop = QImage();
        m_markup.clear();
        if (m_bar)
            m_bar->hide();
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.drawPixmap(rect(), m_shot);
        const Ux::Tokens &t = Ux::tokens();

        QPainterPath dim;
        dim.setFillRule(Qt::OddEvenFill);
        dim.addRect(rect());
        const bool hovering = !m_sel.isValid() && !m_dragging && m_hover.isValid();
        if (m_sel.isValid())
            dim.addRect(m_sel);
        else if (hovering)
            dim.addRect(m_hover);
        p.fillPath(dim, QColor(0, 0, 0, 110));

        if (!m_sel.isValid()) {
            if (hovering) { // click to take this window (or the whole screen)
                p.setPen(QPen(t.accent, 2, Qt::DashLine));
                p.setBrush(Qt::NoBrush);
                p.drawRect(QRectF(m_hover).adjusted(1, 1, -1, -1));
            }
            if (!m_dragging)
                drawHint(p);
            return;
        }
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(t.accent, 2));
        p.setBrush(Qt::NoBrush);
        p.drawRect(QRectF(m_sel).adjusted(1, 1, -1, -1));

        if (!m_crop.isNull() && (!m_markup.isEmpty() || m_markup.drawing() || badgeOn())) {
            p.save();
            p.setClipRect(m_sel);
            p.translate(m_sel.topLeft());
            p.scale(1 / scale(), 1 / scale());
            m_markup.paint(p, m_crop);
            if (badgeOn())
                paintBadge(p, m_crop.size(), scale(), g_session->options.petName);
            p.restore();
        }

        // the size in real pixels, just above the selection (inside it at the top of the screen)
        const QSize px = deviceRect().size();
        const QString size = QStringLiteral("%1 × %2").arg(px.width()).arg(px.height());
        p.setFont(Ux::monoFont(12));
        const QFontMetrics fm(p.font());
        QRect tag(0, 0, fm.horizontalAdvance(size) + 14, fm.height() + 6);
        tag.moveTopLeft(m_sel.topLeft() - QPoint(0, tag.height() + 6));
        if (tag.top() < 4)
            tag.moveTopLeft(m_sel.topLeft() + QPoint(6, 6));
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0, 0, 0, 170));
        p.drawRoundedRect(tag, 4, 4);
        p.setPen(Qt::white);
        p.drawText(tag, Qt::AlignCenter, size);
    }

    void mousePressEvent(QMouseEvent *event) override
    {
        if (event->button() == Qt::RightButton) { // a step back: the selection, then 截图 itself
            if (m_sel.isValid())
                clearSelection();
            else
                finish();
            return;
        }
        if (event->button() != Qt::LeftButton)
            return;
        if (m_sel.isValid() && m_markup.tool() != Markup::Tool::None) { // marking, inside the selection only
            if (!m_sel.contains(event->pos()))
                return;
            if (m_markup.tool() == Markup::Tool::Text)
                m_markup.editText(this, event->pos(), toImage(event->pos()), 1 / scale());
            else
                m_markup.press(toImage(event->pos()));
            update();
            return;
        }
        if (m_sel.isValid() && !m_markup.isEmpty())
            return; // a new selection would lose the marks: right-click clears it first
        // A new selection starts only once the mouse moves: a click (or the double click that
        // copies) leaves the current one alone.
        m_anchor = event->pos();
        m_pressed = true;
        activateWindow();
        setFocus();
    }

    void mouseMoveEvent(QMouseEvent *event) override
    {
        if (!m_pressed && !m_sel.isValid()) {
            updateHover(event->pos());
            return;
        }
        if (m_markup.drawing()) {
            m_markup.move(toImage(event->pos()));
            update();
            return;
        }
        if (m_pressed && !m_dragging && (event->pos() - m_anchor).manhattanLength() >= 3) {
            clearOthers();
            clearSelection();
            m_dragging = true;
        }
        if (!m_dragging)
            return;
        m_sel = QRect(m_anchor, event->pos()).normalized() & rect();
        update();
    }

    void mouseReleaseEvent(QMouseEvent *event) override
    {
        if (event->button() != Qt::LeftButton)
            return;
        if (m_markup.drawing()) {
            m_markup.release(toImage(event->pos()));
            update();
            return;
        }
        const bool wasPressed = m_pressed;
        m_pressed = false;
        if (!m_dragging) {
            if (wasPressed && !m_sel.isValid()) { // a click: the window under it, or the whole screen
                updateHover(event->pos());
                if (m_hover.isValid()) {
                    clearOthers();
                    m_sel = m_hover;
                    selectionMade();
                }
            }
            return;
        }
        m_dragging = false;
        if (m_sel.width() < kMinSide || m_sel.height() < kMinSide) {
            clearSelection();
            return;
        }
        selectionMade();
    }

    void mouseDoubleClickEvent(QMouseEvent *event) override
    {
        if (event->button() == Qt::LeftButton && m_sel.contains(event->pos()) && m_markup.tool() == Markup::Tool::None)
            copy();
    }

    void keyPressEvent(QKeyEvent *event) override
    {
        if (event->key() == Qt::Key_Escape) {
            finish();
        } else if (event->matches(QKeySequence::Undo)) {
            m_markup.undo();
        } else if (m_sel.isValid() && (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter
                                       || event->matches(QKeySequence::Copy))) {
            copy();
        } else if (m_sel.isValid() && event->matches(QKeySequence::Save)) {
            save();
        } else {
            QWidget::keyPressEvent(event);
        }
    }

public:
    // The window under `pos` (front-most), cut to this screen; the whole screen over the desktop.
    void updateHover(const QPoint &pos)
    {
        QRect hover = rect();
        if (g_session) {
            const QPoint global = geometry().topLeft() + pos;
            for (const QRect &w : qAsConst(g_session->windows))
                if (w.contains(global)) {
                    hover = w.translated(-geometry().topLeft()) & rect();
                    break;
                }
        }
        if (hover.width() < kMinSide || hover.height() < kMinSide)
            hover = rect();
        if (hover != m_hover) {
            m_hover = hover;
            update();
            if (g_session) // the highlight follows the mouse from screen to screen
                for (const QPointer<Overlay> &o : qAsConst(g_session->overlays))
                    if (o && o != this && o->m_hover.isValid() && !o->m_sel.isValid()) {
                        o->m_hover = QRect();
                        o->update();
                    }
        }
    }

private:
    bool badgeOn() const { return g_session && g_session->options.badge; }

    void clearOthers()
    {
        if (g_session)
            for (const QPointer<Overlay> &o : qAsConst(g_session->overlays))
                if (o && o != this)
                    o->clearSelection();
    }

    void selectionMade()
    {
        m_hover = QRect();
        m_crop = m_shot.copy(deviceRect()).toImage().convertToFormat(QImage::Format_RGB32);
        m_crop.setDevicePixelRatio(1);
        m_markup.setUnit(scale());
        showToolbar();
    }

    void drawHint(QPainter &p)
    {
        if (QGuiApplication::screenAt(QCursor::pos()) != m_screen)
            return;
        QString text = QStringLiteral("拖动鼠标框选，或单击选中一个窗口（桌面上单击是整个屏幕）\n右键或 Esc 取消");
        if (g_session && !g_session->options.ask.isEmpty())
            text = g_session->options.ask + "\n" + text;
        QFont f = font();
        f.setPixelSize(15);
        p.setFont(f);
        const QFontMetrics fm(f);
        QRect box = fm.boundingRect(QRect(0, 0, 900, 300), Qt::AlignCenter, text).adjusted(-22, -14, 22, 14);
        box.moveCenter(QPoint(rect().center().x(), 30 + box.height() / 2)); // at the top: windows show underneath
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0, 0, 0, 160));
        p.drawRoundedRect(box, 10, 10);
        p.setPen(Qt::white);
        p.drawText(box, Qt::AlignCenter, text);
    }

    // The selection in the grabbed pixmap's own pixels.
    QRect deviceRect() const
    {
        const qreal sx = m_shot.width() / qreal(qMax(1, width()));
        const qreal sy = m_shot.height() / qreal(qMax(1, height()));
        const QRectF r(m_sel.x() * sx, m_sel.y() * sy, m_sel.width() * sx, m_sel.height() * sy);
        return r.toAlignedRect() & QRect(QPoint(), m_shot.size());
    }

    // Image pixels per screen pixel, and a point of this screen in the selection's image.
    qreal scale() const { return m_shot.width() / qreal(qMax(1, width())); }
    QPointF toImage(const QPoint &pos) const
    {
        const QPointF p = QPointF(pos - m_sel.topLeft()) * scale();
        return QPointF(qBound(0.0, p.x(), qreal(m_crop.width())), qBound(0.0, p.y(), qreal(m_crop.height())));
    }

    QImage selectedImage()
    {
        m_markup.finishText(); // an open text box counts
        QImage image = m_markup.render(m_crop);
        if (badgeOn()) {
            QPainter p(&image);
            paintBadge(p, image.size(), scale(), g_session->options.petName);
        }
        return image;
    }

    void showToolbar()
    {
        if (!m_bar)
            buildToolbar();
        m_bar->adjustSize();
        const int margin = 8;
        QPoint at(m_sel.right() + 1 - m_bar->width(), m_sel.bottom() + 1 + margin);
        if (at.y() + m_bar->height() > height() - margin)
            at.setY(m_sel.top() - m_bar->height() - margin); // above it
        if (at.y() < margin)
            at.setY(m_sel.bottom() - m_bar->height() - margin); // inside, at its bottom
        at.setX(qBound(margin, at.x(), width() - m_bar->width() - margin));
        at.setY(qBound(margin, at.y(), height() - m_bar->height() - margin));
        m_bar->move(at);
        m_bar->show();
        m_bar->raise();
        update();
    }

    void buildToolbar()
    {
        const Ux::Tokens &t = Ux::tokens();
        m_bar = new QFrame(this);
        m_bar->setObjectName("snapBar");
        m_bar->setCursor(Qt::ArrowCursor);
        m_bar->setStyleSheet(Ux::dialogStyleSheet()
                             + QStringLiteral("QFrame#snapBar { background: %1; border: 1px solid %2; border-radius: 10px; }")
                                   .arg(t.bg.name(), t.line.name()));
        auto *rows = new QVBoxLayout(m_bar);
        rows->setContentsMargins(10, 8, 10, 8);
        rows->setSpacing(6);
        rows->addWidget(m_markup.toolRow([this] { update(); }));
        auto *row = new QHBoxLayout;
        row->setSpacing(6);
        rows->addLayout(row);

        auto button = [row](const QString &text, const char *role) {
            auto *b = new QPushButton(text); // the role before it gets a parent: the style sheet reads it once
            b->setProperty("role", role);
            b->setCursor(Qt::PointingHandCursor);
            row->addWidget(b);
            return b;
        };

        const QList<Peer> peers = g_session ? g_session->options.peers : QList<Peer>();
        if (g_session && !g_session->options.petName.isEmpty()) {
            auto *badge = new QToolButton(m_bar);
            badge->setObjectName("badge");
            badge->setCheckable(true);
            badge->setChecked(badgeOn());
            badge->setIcon(QIcon(Ux::mascot(18)));
            badge->setIconSize(QSize(18, 18));
            badge->setText(QStringLiteral("带上%1").arg(g_session->options.petName));
            badge->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
            badge->setCursor(Qt::PointingHandCursor);
            badge->setFocusPolicy(Qt::NoFocus);
            badge->setToolTip(QStringLiteral("在截图右下角印上%1，当作签名").arg(g_session->options.petName));
            const Ux::Tokens &tk = Ux::tokens();
            badge->setStyleSheet(QStringLiteral("QToolButton#badge { border: 1px solid %1; border-radius: 6px; padding: 3px 8px;"
                                                " background: transparent; color: %2; }"
                                                "QToolButton#badge:hover { background: %3; }"
                                                "QToolButton#badge:checked { background: %4; border-color: %5; }")
                                     .arg(tk.lineStrong.name(), tk.text.name(), tk.hover.name(), tk.accentSoft.name(),
                                          tk.accent.name()));
            connect(badge, &QToolButton::toggled, this, [this](bool on) {
                if (!g_session)
                    return;
                g_session->options.badge = on;
                if (g_session->options.badgeChanged)
                    g_session->options.badgeChanged(on);
                update();
            });
            row->addWidget(badge);
        }
        m_caption = new QLineEdit(m_bar);
        m_caption->setPlaceholderText(QStringLiteral("附一句话（可不填）"));
        m_caption->setMaxLength(200);
        m_caption->setFixedWidth(220);
        m_caption->setEnabled(!peers.isEmpty());
        row->addWidget(m_caption);

        QPushButton *send = nullptr;
        if (peers.size() == 1) {
            send = button(QStringLiteral("发给 %1").arg(peers.first().name), "primary");
            const QString id = peers.first().id;
            connect(send, &QPushButton::clicked, this, [this, id] { sendTo(id); });
        } else {
            send = button(QStringLiteral("发给…"), "primary");
            if (peers.isEmpty()) {
                send->setEnabled(false);
                send->setToolTip(QStringLiteral("组里没有在线的电脑"));
            } else {
                auto *menu = new QMenu(send);
                Ux::styleMenu(menu);
                for (const Peer &peer : peers) {
                    const QString id = peer.id;
                    connect(menu->addAction(peer.name), &QAction::triggered, this, [this, id] { sendTo(id); });
                }
                send->setMenu(menu);
            }
        }
        if (g_session && !g_session->options.petName.isEmpty())
            send->setToolTip(QStringLiteral("让%1把截图送过去，贴在对方屏幕上").arg(g_session->options.petName));
        connect(m_caption, &QLineEdit::returnPressed, send, [send] {
            if (!send->isEnabled())
                return;
            if (send->menu())
                send->showMenu();
            else
                send->click();
        });

        connect(button(QStringLiteral("复制"), "secondary"), &QPushButton::clicked, this, [this] { copy(); });
        connect(button(QStringLiteral("保存…"), "secondary"), &QPushButton::clicked, this, [this] { save(); });
        connect(button(QStringLiteral("取消"), "secondary"), &QPushButton::clicked, this, [] { finish(); });
    }

    // Each of these ends 截图 first; what follows runs once the covers are gone.
    void copy()
    {
        const QImage image = selectedImage();
        finish();
        QTimer::singleShot(0, qApp, [image] {
            QGuiApplication::clipboard()->setImage(image);
            Ux::showToast(Ux::toast(QStringLiteral("截图已复制")), 1800);
        });
    }

    void save()
    {
        const QImage image = selectedImage();
        finish();
        QTimer::singleShot(0, qApp, [image] {
            const QString path = QFileDialog::getSaveFileName(nullptr, QStringLiteral("保存截图"), suggestedPath(),
                                                              QStringLiteral("PNG 图片 (*.png);;JPEG 图片 (*.jpg)"));
            if (path.isEmpty())
                return;
            if (!image.save(path))
                Ux::message(QStringLiteral("没能保存截图"), QDir::toNativeSeparators(path), true);
        });
    }

    void sendTo(const QString &peerId)
    {
        const QImage image = selectedImage();
        const QString caption = m_caption ? m_caption->text().trimmed() : QString();
        const SendFn send = g_session ? g_session->send : SendFn();
        finish();
        if (send)
            QTimer::singleShot(0, qApp, [send, image, peerId, caption] { send(image, peerId, caption); });
    }

    QScreen *m_screen;
    QPixmap m_shot;
    QRect m_sel;
    QRect m_hover; // no selection yet: what a click would take
    QImage m_crop; // the selection, unmarked, in real pixels
    Markup m_markup;
    QPoint m_anchor;
    bool m_pressed = false;  // left button down, not dragged far enough yet
    bool m_dragging = false; // making a new selection
    QFrame *m_bar = nullptr;
    QLineEdit *m_caption = nullptr;
};

// "在图上回复": the picture, fitted to `shown`, to draw on.
class Canvas : public QWidget
{
public:
    Canvas(const QImage &image, const QSize &shown)
        : m_image(image.convertToFormat(QImage::Format_RGB32))
    {
        setFixedSize(shown);
        setCursor(Qt::CrossCursor);
        const qreal dpr = qApp->devicePixelRatio();
        m_view = QPixmap::fromImage(m_image.scaled(shown * dpr, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
        m_view.setDevicePixelRatio(dpr);
        m_markup.setUnit(scale());
        m_markup.setTool(Markup::Tool::Box); // ready to circle something
    }

    Markup &markup() { return m_markup; }
    QImage result()
    {
        m_markup.finishText();
        return m_markup.render(m_image);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.drawPixmap(0, 0, m_view);
        p.scale(1 / scale(), 1 / scale());
        m_markup.paint(p, m_image);
    }
    void mousePressEvent(QMouseEvent *event) override
    {
        if (event->button() != Qt::LeftButton)
            return;
        if (m_markup.tool() == Markup::Tool::Text)
            m_markup.editText(this, event->pos(), toImage(event->pos()), 1 / scale());
        else
            m_markup.press(toImage(event->pos()));
        update();
    }
    void mouseMoveEvent(QMouseEvent *event) override
    {
        if (!m_markup.drawing())
            return;
        m_markup.move(toImage(event->pos()));
        update();
    }
    void mouseReleaseEvent(QMouseEvent *event) override
    {
        if (event->button() != Qt::LeftButton || !m_markup.drawing())
            return;
        m_markup.release(toImage(event->pos()));
        update();
    }

private:
    qreal scale() const { return m_image.width() / qreal(qMax(1, width())); }
    QPointF toImage(const QPoint &pos) const
    {
        const QPointF p = QPointF(pos) * scale();
        return QPointF(qBound(0.0, p.x(), qreal(m_image.width())), qBound(0.0, p.y(), qreal(m_image.height())));
    }

    QImage m_image;
    QPixmap m_view;
    Markup m_markup;
};

void finish()
{
    Session *s = g_session;
    if (!s)
        return;
    g_session = nullptr;
    for (const QPointer<Overlay> &o : qAsConst(s->overlays))
        if (o) {
            o->hide();
            o->deleteLater();
        }
    delete s;
}

// Some desktops (Wayland sessions) hand programs a black picture instead of the screen.
bool looksBlank(const QPixmap &shot)
{
    const QImage image = shot.toImage().scaled(32, 18);
    for (int y = 0; y < image.height(); ++y)
        for (int x = 0; x < image.width(); ++x)
            if (image.pixel(x, y) & 0x00FFFFFF)
                return false;
    return true;
}

QByteArray encoded(const QImage &image, const char *format, int quality)
{
    QByteArray bytes;
    QBuffer buffer(&bytes);
    buffer.open(QIODevice::WriteOnly);
    image.save(&buffer, format, quality);
    return bytes;
}

} // namespace

void start(const Options &options, const SendFn &send)
{
    if (g_session) { // already on screen
        for (const QPointer<Overlay> &o : qAsConst(g_session->overlays))
            if (o && o->shotScreen() == QGuiApplication::screenAt(QCursor::pos()))
                o->activateWindow();
        return;
    }
    // Grab everything first, before any cover is up.
    QList<QPair<QScreen *, QPixmap>> shots;
    bool blank = true;
    for (QScreen *screen : QGuiApplication::screens()) {
        const QPixmap shot = screen->grabWindow(0);
        if (shot.isNull())
            continue;
        blank = blank && looksBlank(shot);
        shots << qMakePair(screen, shot);
    }
    if (shots.isEmpty() || blank) {
        qInfo().noquote() << "snapshot: could not grab the screen on" << QGuiApplication::platformName();
        Ux::message(QStringLiteral("截不到屏幕"),
                    QStringLiteral("这台电脑的桌面不允许程序截屏（比如 Wayland 会话）。可以换成 X11 会话再试。"), true);
        return;
    }

    auto *s = new Session;
    s->options = options;
    s->windows = Ledges::windows();
    s->send = send;
    g_session = s;
    QScreen *here = QGuiApplication::screenAt(QCursor::pos());
    Overlay *focus = nullptr;
    for (const auto &shot : qAsConst(shots)) {
        auto *o = new Overlay(shot.first, shot.second);
        s->overlays << o;
        if (!focus || shot.first == here)
            focus = o;
    }
    for (const QPointer<Overlay> &o : qAsConst(s->overlays)) {
#if defined(Q_OS_WIN)
        o->show();
#else
        o->showFullScreen(); // above panels and docks
#endif
    }
    focus->raise();
    focus->activateWindow();
    focus->setFocus();
    focus->updateHover(focus->mapFromGlobal(QCursor::pos()));
    qInfo().noquote() << "snapshot: covering" << shots.size() << "screen(s)," << s->windows.size() << "window(s)"
                      << (options.ask.isEmpty() ? "" : "(asked)");
}

bool active()
{
    return g_session != nullptr;
}

QJsonObject encode(const QImage &source, QString *error)
{
    QImage image = source;
    QString format = QStringLiteral("png");
    QByteArray bytes = encoded(image, "PNG", -1); // screens are mostly flat colour and text: PNG stays sharp
    if (bytes.size() > kMaxBytes) {
        format = QStringLiteral("jpg");
        bytes = encoded(image, "JPG", 88);
        while (bytes.size() > kMaxBytes && qMax(image.width(), image.height()) > 640) {
            image = image.scaled(image.size() * 0.8, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            bytes = encoded(image, "JPG", 85);
        }
    }
    if (bytes.isEmpty() || bytes.size() > kMaxBytes) {
        if (error)
            *error = bytes.isEmpty() ? QStringLiteral("截图没能编码成图片") : QStringLiteral("截图太大，送不了");
        return QJsonObject();
    }
    return {{"format", format},
            {"data", QString::fromLatin1(bytes.toBase64())},
            {"w", image.width()},
            {"h", image.height()}};
}

QImage decode(const QJsonObject &photo, QByteArray *bytesOut)
{
    const QString format = photo.value("format").toString();
    const QString data = photo.value("data").toString();
    if ((format != "png" && format != "jpg") || data.isEmpty() || data.size() > kMaxBytes * 4 / 3 + 16)
        return QImage();
    const QByteArray bytes = QByteArray::fromBase64(data.toLatin1());
    QImage image;
    if (!image.loadFromData(bytes, format == "png" ? "PNG" : "JPG"))
        return QImage();
    if (bytesOut)
        *bytesOut = bytes;
    return image;
}

QString legacyText(const QString &caption)
{
    const QString line = QStringLiteral("（附了一张截图，升级 lanpet 后才能看到）");
    return caption.isEmpty() ? line : caption + "\n" + line;
}

QString suggestedPath(const QString &suffix)
{
    QString dir = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation);
    if (dir.isEmpty())
        dir = QDir::homePath();
    return dir + QStringLiteral("/截图 ") + QDateTime::currentDateTime().toString("yyyy-MM-dd HHmmss") + "." + suffix;
}

Ux::CardDialog *replyDialog(const QImage &image, const QString &toName, const QString &petName, const ReplyFn &send)
{
    auto *dialog = new Ux::CardDialog(QStringLiteral("在图上回复「%1」").arg(toName),
                                      QStringLiteral("圈出来、写几个字，再让%1带回去").arg(petName));
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    QScreen *screen = QGuiApplication::screenAt(QCursor::pos());
    const QRect area = (screen ? screen : QGuiApplication::primaryScreen())->availableGeometry();
    const qreal dpr = screen ? screen->devicePixelRatio() : qApp->devicePixelRatio();
    QSizeF shown = QSizeF(image.size()) / dpr; // real size if it fits
    shown.scale(shown.boundedTo(QSizeF(area.width() * 0.75, area.height() * 0.75 - 200)), Qt::KeepAspectRatio);
    shown = shown.expandedTo(QSizeF(1, 1));
    auto *canvas = new Canvas(image, shown.toSize());

    dialog->body()->addWidget(canvas->markup().toolRow([canvas] { canvas->update(); }));
    dialog->body()->addSpacing(6);
    dialog->body()->addWidget(canvas, 0, Qt::AlignHCenter);
    dialog->body()->addSpacing(10);
    auto *caption = new QLineEdit;
    caption->setPlaceholderText(QStringLiteral("附一句话（可不填）"));
    caption->setMaxLength(200);
    dialog->body()->addWidget(caption);

    QPushButton *cancel = dialog->addButton(QStringLiteral("取消"), Ux::CardDialog::Role::Secondary);
    QPushButton *ok = dialog->addButton(QStringLiteral("交给%1送回去").arg(petName), Ux::CardDialog::Role::Primary);
    QObject::connect(cancel, &QPushButton::clicked, dialog, &QDialog::close);
    QObject::connect(ok, &QPushButton::clicked, dialog, [dialog, canvas, caption, send] {
        const QImage marked = canvas->result();
        const QString text = caption->text().trimmed();
        dialog->close();
        QTimer::singleShot(0, qApp, [send, marked, text] { send(marked, text); });
    });
    caption->setFocus();
    return dialog;
}

void replyOn(const QString &path, const QString &toName, const QString &petName, const ReplyFn &send)
{
    const QImage image(path);
    if (image.isNull()) {
        Ux::message(QStringLiteral("这张截图找不到了"), QDir::toNativeSeparators(path), true);
        return;
    }
    replyDialog(image, toName, petName, send)->show();
}

QImage previewCover(const QImage &screen, const QRect &selection, const QList<Markup::Mark> &marks,
                    const QList<Peer> &peers)
{
    if (g_session)
        return QImage();
    Session session;
    session.options.peers = peers;
    session.options.petName = QStringLiteral("小橘");
    session.options.badge = true;
    g_session = &session;
    QImage out;
    {
        Overlay cover(QGuiApplication::primaryScreen(), QPixmap::fromImage(screen));
        cover.setAttribute(Qt::WA_DontShowOnScreen);
        cover.setFixedSize(screen.size());
        cover.show();
        cover.previewSelect(selection, marks);
        out = cover.grab().toImage();
    }
    g_session = nullptr;
    return out;
}

void view(const QString &path, const QString &title)
{
    QImage image(path);
    if (image.isNull()) {
        Ux::message(QStringLiteral("这张截图找不到了"), QDir::toNativeSeparators(path), true);
        return;
    }
    auto *dialog = new Ux::CardDialog(title, QStringLiteral("%1 × %2").arg(image.width()).arg(image.height()));
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    QScreen *screen = QGuiApplication::screenAt(QCursor::pos());
    const QRect area = (screen ? screen : QGuiApplication::primaryScreen())->availableGeometry();
    const qreal dpr = screen ? screen->devicePixelRatio() : qApp->devicePixelRatio();
    // real size if it fits (one image pixel per screen pixel), else as big as 80% of the screen
    QSizeF shown = QSizeF(image.size()) / dpr;
    shown.scale(shown.boundedTo(QSizeF(area.width() * 0.8, area.height() * 0.8 - 120)), Qt::KeepAspectRatio);
    QPixmap pm = QPixmap::fromImage(image.scaled((shown * dpr).toSize(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    pm.setDevicePixelRatio(dpr);
    auto *picture = new QLabel;
    picture->setPixmap(pm);
    picture->setAlignment(Qt::AlignCenter);
    dialog->body()->addWidget(picture);

    QPushButton *saveAs = dialog->addButton(QStringLiteral("另存为…"), Ux::CardDialog::Role::Secondary);
    QPushButton *copy = dialog->addButton(QStringLiteral("复制"), Ux::CardDialog::Role::Secondary);
    QPushButton *close = dialog->addButton(QStringLiteral("关闭"), Ux::CardDialog::Role::Primary);
    QObject::connect(close, &QPushButton::clicked, dialog, &QDialog::close);
    QObject::connect(copy, &QPushButton::clicked, dialog, [copy, image] {
        QGuiApplication::clipboard()->setImage(image);
        copy->setText(QStringLiteral("已复制"));
    });
    const QString suffix = QFileInfo(path).suffix().isEmpty() ? QStringLiteral("png") : QFileInfo(path).suffix();
    QObject::connect(saveAs, &QPushButton::clicked, dialog, [dialog, path, suffix] {
        const QString to = QFileDialog::getSaveFileName(dialog, QStringLiteral("保存截图"), suggestedPath(suffix));
        if (to.isEmpty())
            return;
        QFile::remove(to); // the dialog already asked about replacing it
        if (!QFile::copy(path, to))
            Ux::message(QStringLiteral("没能保存截图"), QDir::toNativeSeparators(to), true);
    });
    dialog->show();
}

} // namespace Snapshot
