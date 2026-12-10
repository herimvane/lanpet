#include "Ux.h"

#include "Emoji.h"

#include <QAbstractItemView>
#include <QApplication>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QFontDatabase>
#include <QGridLayout>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QIconEngine>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMenu>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QParallelAnimationGroup>
#include <QPlainTextEdit>
#include <QTextEdit>
#include <QPointer>
#include <QPropertyAnimation>
#include <QProxyStyle>
#include <QPushButton>
#include <QScreen>
#include <QSettings>
#include <QStyleFactory>
#include <QStyledItemDelegate>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidgetAction>

#include <cmath>

namespace {

// ---- theme state ------------------------------------------------------------
const int kShadow = 12;     // transparent margin around dialogs for their (light) shadow
const qreal kRadius = 10;   // dialogs and toasts
int g_darkOverride = -1;
bool g_systemDarkAtStart = false;
Ux::Tokens g_tokens;
QString g_sans = QStringLiteral("Geist");
QString g_mono = QStringLiteral("Geist Mono");

Ux::Tokens makeTokens(bool dark)
{
    Ux::Tokens t;
    t.dark = dark;
    if (!dark) {
        t.bg = QColor("#FFFFFF");
        t.field = QColor("#FFFFFF");
        t.text = QColor("#181818");
        t.text2 = QColor("#6A6A6A");
        t.text3 = QColor("#A3A3A3");
        t.line = QColor("#E6E6E6");
        t.lineStrong = QColor("#D4D4D4");
        t.hover = QColor("#F2F2F2");
        t.pressed = QColor("#E8E8E8");
        t.accent = QColor("#D4601C");
        t.accentHover = QColor("#C2561A");
        t.accentPressed = QColor("#AD4C16");
        t.onAccent = QColor("#FFFFFF");
        t.accentSoft = QColor("#FBE6D8");
        t.danger = QColor("#D33A2C");
        t.dangerHover = QColor("#BC3125");
        t.link = QColor("#1F6FD1");
    } else {
        t.bg = QColor("#232323");
        t.field = QColor("#1B1B1B");
        t.text = QColor("#EDEDED");
        t.text2 = QColor("#A1A1A1");
        t.text3 = QColor("#6E6E6E");
        t.line = QColor("#343434");
        t.lineStrong = QColor("#454545");
        t.hover = QColor("#2E2E2E");
        t.pressed = QColor("#383838");
        t.accent = QColor("#E0712E");
        t.accentHover = QColor("#E98143");
        t.accentPressed = QColor("#C9621F");
        t.onAccent = QColor("#FFFFFF");
        t.accentSoft = QColor("#4A2E1E");
        t.danger = QColor("#E5534B");
        t.dangerHover = QColor("#EF6A62");
        t.link = QColor("#6AA8F0");
    }
    return t;
}

bool systemDark()
{
#ifdef Q_OS_WIN
    const QSettings s(QStringLiteral("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize"),
                      QSettings::NativeFormat);
    return s.value(QStringLiteral("AppsUseLightTheme"), 1).toInt() == 0;
#else
    return g_systemDarkAtStart; // the platform theme's palette when lanpet started (DDE, GNOME, …)
#endif
}

bool wantDark()
{
    if (g_darkOverride >= 0)
        return g_darkOverride == 1;
    const QByteArray env = qgetenv("LANPET_THEME");
    if (env == "dark")
        return true;
    if (env == "light")
        return false;
    return systemDark();
}

QString css(const QColor &c)
{
    return c.name();
}

// Created on first use: a QPixmap must not exist before QApplication does.
QPixmap &mascotFrame()
{
    static QPixmap pm;
    return pm;
}

// Stylesheets can only use images from files: draw the combo box chevron into a temp file per theme.
QString arrowImagePath(const QColor &color)
{
    const QString path = QDir::temp().filePath(QStringLiteral("lanpet-chevron-%1.png").arg(color.name().mid(1)));
    if (!QFileInfo::exists(path)) {
        QPixmap pm(48, 48);
        pm.fill(Qt::transparent);
        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(color, 4.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawPolyline(QPolygonF() << QPointF(12, 18) << QPointF(24, 30) << QPointF(36, 18));
        p.end();
        pm.save(path);
    }
    return QDir::fromNativeSeparators(path);
}

// The tick inside a checked check box, drawn the same way.
QString checkImagePath(const QColor &color)
{
    const QString path = QDir::temp().filePath(QStringLiteral("lanpet-check-%1.png").arg(color.name().mid(1)));
    if (!QFileInfo::exists(path)) {
        QPixmap pm(48, 48);
        pm.fill(Qt::transparent);
        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(color, 5.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawPolyline(QPolygonF() << QPointF(12, 25) << QPointF(20, 33) << QPointF(36, 15));
        p.end();
        pm.save(path);
    }
    return QDir::fromNativeSeparators(path);
}

QString cardStyle()
{
    const Ux::Tokens &t = g_tokens;
    QString s = QStringLiteral(R"(
        QLabel { color: @text; background: transparent; font-size: 13px; }
        QLabel#title { font-size: 15px; font-weight: 600; }
        QLabel#subtitle { color: @text2; }
        QLabel#hint { color: @text2; font-size: 12px; }
        QLabel#counter { color: @text3; font-size: 11px; font-family: "@mono"; }
        QLabel#mono { color: @text2; font-size: 12px; font-family: "@mono"; }
        QLabel#warning { color: @danger; font-size: 12px; font-weight: 500; }
        QLabel#big { font-size: 15px; font-weight: 500; }
        QLabel#link { color: @link; }
        QLabel#code { font-family: "@mono"; font-size: 28px; font-weight: 600; }
        QLineEdit, QComboBox, QTimeEdit {
            background: @field; color: @text; border: 1px solid @lineStrong; border-radius: 6px;
            padding: 0 8px; min-height: 28px; font-size: 13px;
            selection-background-color: @accentSoft; selection-color: @text;
        }
        QPlainTextEdit, QTextEdit {
            background: @field; color: @text; border: 1px solid @lineStrong; border-radius: 6px;
            padding: 4px 4px; font-size: 13px;
            selection-background-color: @accentSoft; selection-color: @text;
        }
        QLineEdit:hover, QComboBox:hover, QTimeEdit:hover, QPlainTextEdit:hover, QTextEdit:hover { border-color: @text3; }
        QLineEdit:focus, QComboBox:focus, QTimeEdit:focus, QPlainTextEdit:focus, QTextEdit:focus { border-color: @accent; }
        QLineEdit:disabled, QComboBox:disabled, QTimeEdit:disabled { color: @text3; border-color: @line; }
        QComboBox { padding-right: 24px; }
        QComboBox::drop-down { subcontrol-origin: padding; subcontrol-position: center right; width: 24px; border: none; }
        QComboBox::down-arrow { image: url(@arrow); width: 12px; height: 12px; }
        QComboBox QAbstractItemView {
            background: @bg; color: @text; border: 1px solid @line; outline: none; padding: 4px;
            selection-background-color: @hover; selection-color: @text;
        }
        QRadioButton, QCheckBox { color: @text; spacing: 6px; font-size: 13px; background: transparent; }
        QCheckBox { spacing: 8px; min-height: 24px; }
        QCheckBox::indicator {
            width: 14px; height: 14px; border: 1px solid @lineStrong; border-radius: 4px; background: @field;
        }
        QCheckBox::indicator:hover { border-color: @text3; }
        QCheckBox::indicator:checked { background: @accent; border-color: @accent; image: url(@check); }
        QCheckBox::indicator:checked:hover { background: @accentHover; border-color: @accentHover; }
        QPushButton {
            min-height: 28px; max-height: 28px; padding: 0 12px; border-radius: 6px;
            font-size: 13px; font-weight: 500;
        }
        QPushButton[role="primary"] { background: @accent; color: @onAccent; border: 1px solid @accent; }
        QPushButton[role="primary"]:hover { background: @accentHover; border-color: @accentHover; }
        QPushButton[role="primary"]:pressed { background: @accentPressed; border-color: @accentPressed; }
        QPushButton[role="primary"]:focus { border-color: @accentPressed; }
        QPushButton[role="primary"]:disabled { background: @hover; color: @text3; border-color: @hover; }
        QPushButton[role="secondary"] { background: @bg; color: @text; border: 1px solid @lineStrong; }
        QPushButton[role="secondary"]:hover { background: @hover; }
        QPushButton[role="secondary"]:pressed { background: @pressed; }
        QPushButton[role="secondary"]:focus { border-color: @accent; }
        QPushButton[role="secondary"]:disabled { color: @text3; border-color: @line; }
        QPushButton[role="option"] {
            min-height: 34px; max-height: 34px; text-align: left; padding: 0 12px;
            background: @bg; color: @text; border: 1px solid @lineStrong; font-weight: 400;
        }
        QPushButton[role="option"]:hover { background: @hover; border-color: @accent; }
        QPushButton[role="option"]:pressed { background: @accentSoft; }
        QPushButton[role="option"]:focus { border-color: @accent; }
        QPushButton[role="chip"] {
            min-height: 24px; max-height: 24px; padding: 0 10px; border-radius: 12px; font-size: 12px;
            font-weight: 400; background: @bg; color: @text2; border: 1px solid @line;
        }
        QPushButton[role="chip"]:hover { background: @hover; color: @text; }
        QPushButton[role="danger"] { background: @danger; color: #FFFFFF; border: 1px solid @danger; }
        QPushButton[role="danger"]:hover { background: @dangerHover; border-color: @dangerHover; }
        QPushButton[role="danger"]:focus { border-color: @text; }
        QPushButton#close {
            min-height: 28px; max-height: 28px; min-width: 28px; max-width: 28px; padding: 0;
            border-radius: 6px; background: transparent; border: none;
        }
        QPushButton#close:hover { background: @hover; }
        QPushButton#close:pressed { background: @pressed; }
        QListWidget#choices { background: transparent; border: none; outline: none; }
        QScrollBar:vertical { background: transparent; width: 8px; margin: 2px 0; }
        QScrollBar::handle:vertical { background: @lineStrong; border-radius: 4px; min-height: 24px; }
        QScrollBar::handle:vertical:hover { background: @text3; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: transparent; }
    )");
    // longest names first, so "@text2" isn't eaten by "@text"
    const QList<QPair<QString, QString>> vars{
        {"@accentPressed", css(t.accentPressed)}, {"@accentHover", css(t.accentHover)},
        {"@accentSoft", css(t.accentSoft)},       {"@accent", css(t.accent)},
        {"@onAccent", css(t.onAccent)},           {"@lineStrong", css(t.lineStrong)},
        {"@line", css(t.line)},                   {"@dangerHover", css(t.dangerHover)},
        {"@danger", css(t.danger)},               {"@text2", css(t.text2)},
        {"@text3", css(t.text3)},                 {"@text", css(t.text)},
        {"@field", css(t.field)},                 {"@hover", css(t.hover)},
        {"@pressed", css(t.pressed)},             {"@link", css(t.link)},
        {"@bg", css(t.bg)},                       {"@mono", g_mono},
        {"@arrow", arrowImagePath(t.text2)},      {"@check", checkImagePath(t.onAccent)},
    };
    for (const auto &v : vars)
        s.replace(v.first, v.second);
    return s;
}

QString appStyle()
{
    const Ux::Tokens &t = g_tokens;
    return QStringLiteral(R"(
        QToolTip { background: %1; color: %2; border: 1px solid %3; border-radius: 4px; padding: 4px 6px; font-size: 12px; }
        QLabel#menuName { color: %2; font-size: 13px; font-weight: 600; background: transparent; }
        QLabel#menuStatus { color: %4; font-size: 12px; background: transparent; }
    )")
        .arg(css(t.bg), css(t.text), css(t.line), css(t.text2));
}

QPalette makePalette(const Ux::Tokens &t)
{
    QPalette p;
    p.setColor(QPalette::Window, t.bg);
    p.setColor(QPalette::WindowText, t.text);
    p.setColor(QPalette::Base, t.field);
    p.setColor(QPalette::AlternateBase, t.hover);
    p.setColor(QPalette::Text, t.text);
    p.setColor(QPalette::Button, t.bg);
    p.setColor(QPalette::ButtonText, t.text);
    p.setColor(QPalette::BrightText, t.onAccent);
    p.setColor(QPalette::Highlight, t.accent);
    p.setColor(QPalette::HighlightedText, t.onAccent);
    p.setColor(QPalette::ToolTipBase, t.bg);
    p.setColor(QPalette::ToolTipText, t.text);
    p.setColor(QPalette::Link, t.link);
    p.setColor(QPalette::Light, t.bg);
    p.setColor(QPalette::Midlight, t.line);
    p.setColor(QPalette::Mid, t.lineStrong);
    p.setColor(QPalette::Dark, t.lineStrong);
    p.setColor(QPalette::Shadow, t.dark ? QColor(0, 0, 0) : QColor(0, 0, 0, 60));
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
    p.setColor(QPalette::PlaceholderText, t.text3);
#endif
    for (auto role : {QPalette::WindowText, QPalette::Text, QPalette::ButtonText})
        p.setColor(QPalette::Disabled, role, t.text3);
    return p;
}

// Fusion with submenu timing from the design rules: open after 200 ms, keep a submenu open
// for 300 ms while the mouse travels towards it diagonally (Qt's "sloppy" safe triangle).
class LanpetStyle : public QProxyStyle
{
public:
    using QProxyStyle::QProxyStyle;
    int styleHint(StyleHint hint, const QStyleOption *option, const QWidget *widget,
                  QStyleHintReturn *ret) const override
    {
        switch (hint) {
        case SH_Menu_SubMenuPopupDelay: return 200;
        case SH_Menu_SloppySubMenus: return 1;
        case SH_Menu_SubMenuUniDirection: return 0;
        case SH_Menu_SubMenuUniDirectionFailCount: return 1;
        case SH_Menu_SubMenuSloppySelectOtherActions: return 1;
        case SH_Menu_SubMenuSloppyCloseTimeout: return 300;
        case SH_Menu_SubMenuResetWhenReenteringParent: return 0;
        case SH_Menu_SubMenuDontStartSloppyOnLeave: return 0;
        default: return QProxyStyle::styleHint(hint, option, widget, ret);
        }
    }
    int pixelMetric(PixelMetric metric, const QStyleOption *option, const QWidget *widget) const override
    {
        switch (metric) {
        case PM_SmallIconSize: return 16;
        case PM_MenuPanelWidth: return 1;
        case PM_MenuHMargin:
        case PM_MenuVMargin: return 3; // (+ the 1 px border: 4 px around the items)
        default: return QProxyStyle::pixelMetric(metric, option, widget);
        }
    }

    // Menus are drawn here, not by the style sheet (which has no QMenu rules on purpose): Qt 5.11
    // (UOS) and 5.15 lay out a style-sheet menu item's icon and text differently, and on 5.11 the
    // icon ended up on the text. Panel: background, 1 px border, 8 px corners (menus are
    // translucent, see styleMenu).
    void drawPrimitive(PrimitiveElement element, const QStyleOption *option, QPainter *p,
                       const QWidget *widget) const override
    {
        if (element == PE_PanelMenu) {
            const Ux::Tokens &t = g_tokens;
            p->save();
            p->setRenderHint(QPainter::Antialiasing);
            p->setPen(QPen(t.line, 1));
            p->setBrush(t.bg);
            p->drawRoundedRect(QRectF(option->rect).adjusted(0.5, 0.5, -0.5, -0.5), 8, 8);
            p->restore();
            return;
        }
        if (element == PE_FrameMenu)
            return; // drawn with the panel
        QProxyStyle::drawPrimitive(element, option, p, widget);
    }
    // Layout: 8 px, 16 px icon (or check mark), 8 px, text, 28 px (room for the submenu arrow).
    static const int kItemLeft = 8, kIcon = 16, kGap = 8, kItemRight = 28;

    QSize sizeFromContents(ContentsType type, const QStyleOption *option, const QSize &size,
                           const QWidget *widget) const override
    {
        if (type == CT_MenuItem)
            if (const auto *mi = qstyleoption_cast<const QStyleOptionMenuItem *>(option)) {
                if (mi->menuItemType == QStyleOptionMenuItem::Separator)
                    return QSize(size.width(), 9);
                const QFontMetrics fm(mi->font);
                const int tab = mi->text.indexOf(QLatin1Char('\t'));
                const QString label = tab < 0 ? mi->text : mi->text.left(tab);
                int w = kItemLeft + kIcon + kGap + fm.boundingRect(label).width() + kItemRight;
                if (tab >= 0)
                    w += 16 + fm.boundingRect(mi->text.mid(tab + 1)).width();
                return QSize(w, qMax(fm.height(), kIcon) + 12);
            }
        return QProxyStyle::sizeFromContents(type, option, size, widget);
    }

    void drawControl(ControlElement element, const QStyleOption *option, QPainter *p,
                     const QWidget *widget) const override
    {
        if (element == CE_MenuEmptyArea)
            return; // the panel shows through
        const auto *mi = element == CE_MenuItem ? qstyleoption_cast<const QStyleOptionMenuItem *>(option) : nullptr;
        if (!mi) {
            QProxyStyle::drawControl(element, option, p, widget);
            return;
        }
        const Ux::Tokens &t = g_tokens;
        const QRect r = mi->rect;
        p->save();
        p->setRenderHint(QPainter::Antialiasing);
        if (mi->menuItemType == QStyleOptionMenuItem::Separator) {
            p->fillRect(QRect(r.left() + 4, r.center().y(), r.width() - 8, 1), t.line);
            p->restore();
            return;
        }
        const bool enabled = mi->state & State_Enabled;
        const bool selected = enabled && (mi->state & State_Selected);
        if (selected) {
            p->setPen(Qt::NoPen);
            p->setBrush(t.hover);
            p->drawRoundedRect(QRectF(r), 4, 4);
        }
        const QRect iconRect(r.left() + kItemLeft, r.top() + (r.height() - kIcon) / 2, kIcon, kIcon);
        if (!mi->icon.isNull()) {
            const QIcon::Mode mode = !enabled ? QIcon::Disabled : selected ? QIcon::Active : QIcon::Normal;
            const QPixmap pm = mi->icon.pixmap(QSize(kIcon, kIcon), mode, mi->checked ? QIcon::On : QIcon::Off);
            p->drawPixmap(iconRect, pm);
        } else if (mi->checkType != QStyleOptionMenuItem::NotCheckable && mi->checked) {
            QPen pen(enabled ? t.text : t.text3, 1.6);
            pen.setCapStyle(Qt::RoundCap);
            pen.setJoinStyle(Qt::RoundJoin);
            p->setPen(pen);
            const QPointF o = iconRect.topLeft();
            p->drawPolyline(QPolygonF() << o + QPointF(3, 8.5) << o + QPointF(6.5, 12) << o + QPointF(13, 4.5));
        }
        const int tab = mi->text.indexOf(QLatin1Char('\t'));
        const QString label = tab < 0 ? mi->text : mi->text.left(tab);
        const int textLeft = iconRect.right() + 1 + kGap;
        const QRect textRect(textLeft, r.top(), r.right() - kItemRight - textLeft + 1, r.height());
        p->setFont(mi->font);
        p->setPen(enabled ? t.text : t.text3);
        p->drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter | Qt::TextSingleLine | Qt::TextHideMnemonic, label);
        if (tab >= 0) {
            p->setPen(t.text3);
            p->drawText(textRect, Qt::AlignRight | Qt::AlignVCenter | Qt::TextSingleLine, mi->text.mid(tab + 1));
        }
        if (mi->menuItemType == QStyleOptionMenuItem::SubMenu) {
            QPen pen(enabled ? t.text2 : t.text3, 1.5);
            pen.setCapStyle(Qt::RoundCap);
            pen.setJoinStyle(Qt::RoundJoin);
            p->setPen(pen);
            const QPointF c(r.right() - 13, r.center().y() + 0.5);
            p->drawPolyline(QPolygonF() << c + QPointF(-2, -4) << c + QPointF(2, 0) << c + QPointF(-2, 4));
        }
        p->restore();
    }
};

void refreshTheme()
{
    g_tokens = makeTokens(wantDark());
    qApp->setPalette(makePalette(g_tokens));
    qApp->setStyleSheet(appStyle());
    for (QWidget *w : QApplication::topLevelWidgets()) {
        if (auto *card = qobject_cast<Ux::CardDialog *>(w))
            card->restyle();
        else
            w->update();
    }
}

QPixmap renderIcon(Ux::Icon which, int size, qreal dpr)
{
    QPixmap pm(qRound(size * dpr), qRound(size * dpr));
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    // Drawn on an 18-unit grid; this pen is 1.5 px whatever the icon's pixel size (16 px icons).
    const qreal s = size / 18.0;
    p.scale(s, s);
    const qreal w = 1.5 * 18.0 / 16.0;
    const QColor ink = g_tokens.text2;
    p.setPen(QPen(ink, w, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);

    switch (which) {
    case Ux::Icon::Note:
        p.drawRoundedRect(QRectF(3.5, 2.5, 11, 13), 2, 2);
        p.drawLine(QPointF(6.5, 7), QPointF(11.5, 7));
        p.drawLine(QPointF(6.5, 10.5), QPointF(10, 10.5));
        break;
    case Ux::Icon::File: {
        QPainterPath d(QPointF(4, 2.5));
        d.lineTo(10.5, 2.5);
        d.lineTo(14, 6);
        d.lineTo(14, 15.5);
        d.lineTo(4, 15.5);
        d.closeSubpath();
        p.drawPath(d);
        p.drawPolyline(QPolygonF() << QPointF(10.5, 2.5) << QPointF(10.5, 6) << QPointF(14, 6));
        break;
    }
    case Ux::Icon::Summon: // paw, outlined
        p.drawEllipse(QPointF(9, 11.8), 3.4, 2.8);
        p.drawEllipse(QPointF(4.4, 8.0), 1.3, 1.6);
        p.drawEllipse(QPointF(7.3, 4.8), 1.3, 1.6);
        p.drawEllipse(QPointF(10.7, 4.8), 1.3, 1.6);
        p.drawEllipse(QPointF(13.6, 8.0), 1.3, 1.6);
        break;
    case Ux::Icon::Spawn: { // sparkle
        QPainterPath star(QPointF(9, 2.5));
        star.quadTo(QPointF(9.8, 8.2), QPointF(15.5, 9));
        star.quadTo(QPointF(9.8, 9.8), QPointF(9, 15.5));
        star.quadTo(QPointF(8.2, 9.8), QPointF(2.5, 9));
        star.quadTo(QPointF(8.2, 8.2), QPointF(9, 2.5));
        p.drawPath(star);
        break;
    }
    case Ux::Icon::Poll: // three bars on a base line
        p.drawLine(QPointF(5, 14.5), QPointF(5, 9.5));
        p.drawLine(QPointF(9, 14.5), QPointF(9, 4));
        p.drawLine(QPointF(13, 14.5), QPointF(13, 7.5));
        p.drawLine(QPointF(2.5, 15.5), QPointF(15.5, 15.5));
        break;
    case Ux::Icon::Layout:
        p.drawRoundedRect(QRectF(2, 5, 4, 8), 1, 1);
        p.drawRoundedRect(QRectF(7, 4, 4, 10), 1, 1);
        p.drawRoundedRect(QRectF(12, 5, 4, 8), 1, 1);
        break;
    case Ux::Icon::Rename:
        p.save();
        p.translate(9, 9);
        p.rotate(-45);
        p.drawRoundedRect(QRectF(-6, -2.1, 10, 4.2), 0.8, 0.8);
        p.drawPolyline(QPolygonF() << QPointF(4, -2.1) << QPointF(6.8, 0) << QPointF(4, 2.1));
        p.restore();
        p.drawLine(QPointF(10, 15.5), QPointF(15.5, 15.5));
        break;
    case Ux::Icon::Pair:
    case Ux::Icon::Unpair:
        p.save();
        p.translate(9, 9);
        p.rotate(-45);
        p.drawRoundedRect(QRectF(-7, -2.5, 7.2, 5), 2.5, 2.5);
        p.drawRoundedRect(QRectF(-0.2, -2.5, 7.2, 5), 2.5, 2.5);
        p.restore();
        if (which == Ux::Icon::Unpair) {
            p.setPen(QPen(g_tokens.danger, w, Qt::SolidLine, Qt::RoundCap));
            p.drawLine(QPointF(3, 3), QPointF(15, 15));
        }
        break;
    case Ux::Icon::Quit:
        p.drawArc(QRectF(3, 3.5, 12, 12), 120 * 16, 300 * 16);
        p.drawLine(QPointF(9, 2.2), QPointF(9, 8.5));
        break;
    case Ux::Icon::Folder: {
        QPainterPath f(QPointF(2.5, 4.5));
        f.lineTo(7, 4.5);
        f.lineTo(8.6, 6.3);
        f.lineTo(15.5, 6.3);
        f.lineTo(15.5, 14.5);
        f.lineTo(2.5, 14.5);
        f.closeSubpath();
        p.drawPath(f);
        break;
    }
    case Ux::Icon::Warning: {
        p.setPen(QPen(g_tokens.danger, w, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        QPainterPath t(QPointF(9, 2.5));
        t.lineTo(16, 15);
        t.lineTo(2, 15);
        t.closeSubpath();
        p.drawPath(t);
        p.drawLine(QPointF(9, 7), QPointF(9, 10.3));
        p.drawPoint(QPointF(9, 12.7));
        break;
    }
    case Ux::Icon::Bell: {
        QPainterPath b(QPointF(4, 12.5));
        b.lineTo(4, 8.5);
        b.cubicTo(QPointF(4, 4.8), QPointF(6.5, 3), QPointF(9, 3));
        b.cubicTo(QPointF(11.5, 3), QPointF(14, 4.8), QPointF(14, 8.5));
        b.lineTo(14, 12.5);
        b.lineTo(15.3, 13.8);
        b.lineTo(2.7, 13.8);
        b.closeSubpath();
        p.drawPath(b);
        p.drawArc(QRectF(7, 13.5, 4, 3), 180 * 16, 180 * 16);
        break;
    }
    case Ux::Icon::Broadcast: { // a megaphone: back, horn opening to the right, handle, one sound wave
        p.drawRoundedRect(QRectF(2.5, 6.8, 2.7, 4.4), 0.8, 0.8);
        QPainterPath horn(QPointF(5.2, 6.8));
        horn.lineTo(12.2, 3.5);
        horn.lineTo(12.2, 14.5);
        horn.lineTo(5.2, 11.2);
        horn.closeSubpath();
        p.drawPath(horn);
        p.drawLine(QPointF(6.6, 11.8), QPointF(7.6, 15));
        p.drawArc(QRectF(11.5, 6, 5, 6), -55 * 16, 110 * 16);
        break;
    }
    case Ux::Icon::Clip:
        p.drawRoundedRect(QRectF(3.5, 4, 11, 12), 1.8, 1.8);
        p.drawRoundedRect(QRectF(6.5, 2.5, 5, 3), 1, 1);
        p.drawLine(QPointF(6.5, 9), QPointF(11.5, 9));
        p.drawLine(QPointF(6.5, 12), QPointF(10, 12));
        break;
    case Ux::Icon::Camera: { // body with a bump on top, lens in the middle
        QPainterPath c(QPointF(2.5, 6.5));
        c.lineTo(5.8, 6.5);
        c.lineTo(7, 4.5);
        c.lineTo(11, 4.5);
        c.lineTo(12.2, 6.5);
        c.lineTo(15.5, 6.5);
        c.lineTo(15.5, 14.5);
        c.lineTo(2.5, 14.5);
        c.closeSubpath();
        p.drawPath(c);
        p.drawEllipse(QPointF(9, 10.4), 2.5, 2.5);
        break;
    }
    case Ux::Icon::Clock:
        p.drawEllipse(QPointF(9, 9), 6.5, 6.5);
        p.drawPolyline(QPolygonF() << QPointF(9, 5.5) << QPointF(9, 9) << QPointF(11.6, 10.6));
        break;
    case Ux::Icon::Swap: // two arrows, one each way
        p.drawLine(QPointF(3, 6.5), QPointF(14, 6.5));
        p.drawPolyline(QPolygonF() << QPointF(11, 3.5) << QPointF(14, 6.5) << QPointF(11, 9.5));
        p.drawLine(QPointF(15, 11.5), QPointF(4, 11.5));
        p.drawPolyline(QPolygonF() << QPointF(7, 8.5) << QPointF(4, 11.5) << QPointF(7, 14.5));
        break;
    case Ux::Icon::Close:
        p.drawLine(QPointF(5, 5), QPointF(13, 13));
        p.drawLine(QPointF(13, 5), QPointF(5, 13));
        break;
    }
    return pm;
}

QLabel *label(const QString &text, const char *objectName = nullptr)
{
    auto *l = new QLabel(text);
    if (objectName)
        l->setObjectName(objectName);
    l->setWordWrap(true);
    return l;
}

// Rows of the chooser: name on the left, detail (an address) in mono on the right.
class ChoiceDelegate : public QStyledItemDelegate
{
public:
    using QStyledItemDelegate::QStyledItemDelegate;
    QSize sizeHint(const QStyleOptionViewItem &, const QModelIndex &) const override { return QSize(200, 32); }
    void paint(QPainter *p, const QStyleOptionViewItem &option, const QModelIndex &index) const override
    {
        const Ux::Tokens &t = g_tokens;
        p->save();
        p->setRenderHint(QPainter::Antialiasing);
        const QRectF r = QRectF(option.rect).adjusted(0, 1, 0, -1);
        const bool hot = option.state & QStyle::State_MouseOver;
        const bool current = (option.state & QStyle::State_Selected) && (option.state & QStyle::State_HasFocus
                                                                       || option.widget && option.widget->hasFocus());
        if (hot || current) {
            p->setPen(Qt::NoPen);
            p->setBrush(current && !hot ? t.hover : t.hover);
            p->drawRoundedRect(r, 4, 4);
        }
        const QRectF inner = r.adjusted(8, 0, -8, 0);
        const QString detail = index.data(Qt::UserRole).toString();
        QFont mono(g_mono);
        mono.setPixelSize(12);
        const int detailW = detail.isEmpty() ? 0 : QFontMetrics(mono).horizontalAdvance(detail) + 12;
        QFont f = option.font;
        f.setPixelSize(13);
        f.setWeight(QFont::Medium);
        p->setFont(f);
        p->setPen(t.text);
        const QString name = QFontMetrics(f).elidedText(index.data().toString(), Qt::ElideRight,
                                                        int(inner.width()) - detailW);
        p->drawText(inner, Qt::AlignVCenter | Qt::AlignLeft, name);
        if (!detail.isEmpty()) {
            p->setFont(mono);
            p->setPen(t.text2);
            p->drawText(inner, Qt::AlignVCenter | Qt::AlignRight, detail);
        }
        p->restore();
    }
};

} // namespace

namespace Ux {

// ---------------------------------------------------------------------------
// Theme

const Tokens &tokens()
{
    return g_tokens;
}

void setDarkOverride(int dark)
{
    g_darkOverride = dark;
    refreshTheme();
}

QFont monoFont(int pixelSize, int weight)
{
    QFont f(g_mono);
    f.setPixelSize(pixelSize);
    f.setWeight(weight);
    return f;
}

void applyTheme()
{
    // The platform theme's palette, before Fusion replaces it: tells us if Linux desktops are dark.
    g_systemDarkAtStart = QGuiApplication::palette().color(QPalette::Window).lightness() < 128;

    QStringList cjk;
    const QStringList families = QFontDatabase().families();
    for (const char *name : {"Microsoft YaHei UI", "Microsoft YaHei", "PingFang SC", "Noto Sans CJK SC",
                             "Noto Sans SC", "Source Han Sans SC", "Source Han Sans CN", "HarmonyOS Sans SC",
                             "WenQuanYi Micro Hei", "WenQuanYi Zen Hei", "Droid Sans Fallback"}) {
        if (families.contains(QString::fromLatin1(name)))
            cjk << QString::fromLatin1(name);
    }
    QStringList loaded;
    for (const char *file : {"Geist-Regular", "Geist-Medium", "Geist-SemiBold", "GeistMono-Regular",
                             "GeistMono-Medium", "GeistMono-SemiBold"}) {
        const int id = QFontDatabase::addApplicationFont(QStringLiteral(":/fonts/%1.ttf").arg(QLatin1String(file)));
        if (id >= 0)
            loaded << QFontDatabase::applicationFontFamilies(id);
    }
    loaded.removeDuplicates();
    for (const QString &family : loaded)
        qInfo().noquote() << "font:" << family << QFontDatabase().styles(family).join(", ");
    if (!loaded.contains(g_sans)) // fonts missing from the build: system UI font, system mono font
        g_sans = cjk.value(0, qApp->font().family());
    if (!loaded.contains(g_mono))
        g_mono = QFontDatabase::systemFont(QFontDatabase::FixedFont).family();
    // Latin and digits from Geist, Chinese from the system's own CJK font.
    for (const QString &family : loaded)
        QFont::insertSubstitutions(family, cjk);

    QFont f(g_sans);
    f.setPixelSize(13);
    qApp->setFont(f);
    if (QStyle *fusion = QStyleFactory::create("Fusion")) // same look on Windows and UOS
        qApp->setStyle(new LanpetStyle(fusion));
    refreshTheme();

#ifdef Q_OS_WIN
    // Follow the system when the user switches between light and dark while lanpet runs.
    auto *watch = new QTimer(qApp); // owned by the app: gone before QApplication is
    QObject::connect(watch, &QTimer::timeout, [] {
        if (g_darkOverride < 0 && wantDark() != g_tokens.dark)
            refreshTheme();
    });
    watch->start(3000);
#endif
}

void setMascot(const QPixmap &frame)
{
    if (frame.isNull())
        return;
    // Crop to the opaque pixels so the kitten fills the avatar.
    QImage img = frame.toImage();
    img.setDevicePixelRatio(1); // work in real pixels (sprite frames are stored at the screen's DPR)
    QRect box;
    for (int y = 0; y < img.height(); ++y)
        for (int x = 0; x < img.width(); ++x)
            if (qAlpha(img.pixel(x, y)) > 40)
                box |= QRect(x, y, 1, 1);
    if (box.isEmpty())
        return;
    const int side = qMax(box.width(), box.height());
    QImage square(side, side, QImage::Format_ARGB32_Premultiplied);
    square.fill(Qt::transparent);
    QPainter p(&square);
    p.drawImage(QPoint((side - box.width()) / 2, side - box.height()), img.copy(box));
    p.end();
    mascotFrame() = QPixmap::fromImage(square);
}

QPixmap mascot(int size)
{
    const qreal dpr = qApp->devicePixelRatio();
    QPixmap pm(qRound(size * dpr), qRound(size * dpr));
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#FDEBD9"));
    p.drawEllipse(QRectF(0, 0, size, size));
    if (!mascotFrame().isNull()) {
        QPainterPath clip;
        clip.addEllipse(QRectF(0, 0, size, size));
        p.setClipPath(clip);
        const qreal inner = size * 0.86;
        p.drawPixmap(QRectF((size - inner) / 2, size - inner, inner, inner), mascotFrame(), QRectF(mascotFrame().rect()));
    } else {
        p.drawPixmap(QPointF(size * 0.2, size * 0.2), renderIcon(Icon::Summon, int(size * 0.6), dpr));
    }
    return pm;
}

namespace {
// Draws the line icon at exactly the requested pixel size, so it is sharp at any icon size
// and any display scaling (Qt asks for device pixels when AA_UseHighDpiPixmaps is on).
// Drawn on every request, so it picks up the current light/dark colours.
class VectorIconEngine : public QIconEngine
{
public:
    explicit VectorIconEngine(Icon which) : m_which(which) {}

    QPixmap pixmap(const QSize &size, QIcon::Mode mode, QIcon::State) override
    {
        const int side = qMax(1, qMin(size.width(), size.height()));
        QPixmap drawn = renderIcon(m_which, side, 1.0);
        if (mode != QIcon::Disabled)
            return drawn;
        QPixmap faded(drawn.size());
        faded.fill(Qt::transparent);
        QPainter p(&faded);
        p.setOpacity(0.4);
        p.drawPixmap(0, 0, drawn);
        return faded;
    }

    void paint(QPainter *painter, const QRect &rect, QIcon::Mode mode, QIcon::State state) override
    {
        const qreal dpr = painter->device() ? painter->device()->devicePixelRatioF() : 1.0;
        QPixmap pm = pixmap(rect.size() * dpr, mode, state);
        pm.setDevicePixelRatio(dpr);
        painter->drawPixmap(rect, pm);
    }

    QIconEngine *clone() const override { return new VectorIconEngine(m_which); }

private:
    Icon m_which;
};
} // namespace

QIcon icon(Icon which)
{
    return QIcon(new VectorIconEngine(which));
}

QString dialogStyleSheet()
{
    return cardStyle();
}

void styleMenu(QMenu *menu)
{
    menu->setWindowFlags(menu->windowFlags() | Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint);
    menu->setAttribute(Qt::WA_TranslucentBackground);
}

// ---------------------------------------------------------------------------
// CardDialog

CardDialog::CardDialog(const QString &title, const QString &subtitle, QWidget *parent)
    : QDialog(parent)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setWindowTitle(title);
    setStyleSheet(cardStyle());
    setMinimumWidth(360 + 2 * kShadow);

    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(kShadow + 16, kShadow + 10, kShadow + 10, kShadow + 16);
    outer->setSpacing(0);

    // title row: [status icon] title ............ [×]
    auto *top = new QHBoxLayout;
    top->setSpacing(8);
    m_leading = new QLabel;
    m_leading->setFixedSize(16, 16);
    m_leading->hide();
    top->addWidget(m_leading);
    auto *titleLabel = label(title, "title");
    titleLabel->setWordWrap(false); // one line; the dialog widens for a long title
    top->addWidget(titleLabel, 1);
    auto *close = new QPushButton;
    close->setObjectName("close");
    close->setIcon(icon(Icon::Close));
    close->setIconSize(QSize(16, 16));
    close->setCursor(Qt::PointingHandCursor);
    close->setFocusPolicy(Qt::NoFocus);
    close->setToolTip(QStringLiteral("关闭（Esc）"));
    connect(close, &QPushButton::clicked, this, &QDialog::reject);
    top->addWidget(close, 0, Qt::AlignTop);
    outer->addLayout(top);

    // everything below the title keeps the right margin of the text, not of the close button
    auto *content = new QVBoxLayout;
    content->setContentsMargins(0, 0, 6, 0);
    content->setSpacing(12);
    m_subtitle = label(subtitle, "subtitle");
    m_subtitle->setVisible(!subtitle.isEmpty());
    content->addWidget(m_subtitle);
    m_body = new QVBoxLayout;
    m_body->setSpacing(8);
    content->addLayout(m_body);
    m_buttons = new QHBoxLayout;
    m_buttons->setSpacing(8);
    m_buttons->addStretch();
    content->addSpacing(4);
    content->addLayout(m_buttons);
    outer->addSpacing(2);
    outer->addLayout(content);
}

QPushButton *CardDialog::addButton(const QString &text, Role role)
{
    auto *b = new QPushButton(text);
    b->setProperty("role", role == Role::Primary ? "primary" : role == Role::Danger ? "danger" : "secondary");
    b->setCursor(Qt::PointingHandCursor);
    if (role != Role::Secondary) {
        b->setDefault(true);
        b->setAutoDefault(true);
    } else {
        b->setAutoDefault(false);
    }
    m_buttons->addWidget(b);
    return b;
}

void CardDialog::setSubtitle(const QString &text)
{
    m_subtitle->setText(text);
    m_subtitle->setVisible(!text.isEmpty());
}

void CardDialog::setLeadingIcon(Icon which)
{
    m_leading->setPixmap(icon(which).pixmap(16, 16));
    m_leading->show();
}

void CardDialog::setFooter(QWidget *widget)
{
    m_buttons->insertWidget(0, widget);
}

void CardDialog::restyle()
{
    setStyleSheet(cardStyle());
    update();
}

void CardDialog::paintEvent(QPaintEvent *)
{
    const Tokens &t = g_tokens;
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF card = QRectF(rect()).adjusted(kShadow, kShadow, -kShadow, -kShadow);
    // light shadow (floating layer): a few soft rings, slightly lower than the card
    p.setPen(Qt::NoPen);
    for (int i = kShadow; i > 0; i -= 2) {
        const qreal k = 1.0 - qreal(i) / kShadow;
        p.setBrush(QColor(0, 0, 0, int((t.dark ? 40 : 16) * k * k)));
        p.drawRoundedRect(card.adjusted(-i, -i + 3, i, i + 3), kRadius + i, kRadius + i);
    }
    p.setBrush(t.bg);
    p.setPen(QPen(t.dark ? t.lineStrong : t.line, 1));
    p.drawRoundedRect(card.adjusted(0.5, 0.5, -0.5, -0.5), kRadius, kRadius);
}

// Only the title strip moves the window; the rest belongs to the controls.
void CardDialog::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && event->pos().y() < kShadow + 40) {
        m_dragging = true;
        m_dragOffset = event->globalPos() - frameGeometry().topLeft();
    }
    QDialog::mousePressEvent(event);
}

void CardDialog::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging && (event->buttons() & Qt::LeftButton))
        move(event->globalPos() - m_dragOffset);
    QDialog::mouseMoveEvent(event);
}

void CardDialog::mouseReleaseEvent(QMouseEvent *event)
{
    m_dragging = false;
    QDialog::mouseReleaseEvent(event);
}

void CardDialog::fitHeight()
{
    // Wrapped text: adjustSize() sizes for the narrowest width, which leaves empty space
    // once the dialog is wider. Ask the layout for the height at the real width.
    if (layout() && layout()->hasHeightForWidth())
        resize(width(), qMax(minimumHeight(), layout()->totalHeightForWidth(width())));
}

void CardDialog::showEvent(QShowEvent *event)
{
    fitHeight();
    QDialog::showEvent(event);
    if (!parentWidget() && m_centered) {
        QScreen *screen = QGuiApplication::screenAt(QCursor::pos()); // where the user is looking
        const QRect area = (screen ? screen : QGuiApplication::primaryScreen())->availableGeometry();
        move(area.center().x() - width() / 2, area.center().y() - height() / 2 - area.height() / 10);
    }
}

// ---------------------------------------------------------------------------
// Helpers

namespace {
QLabel *counterLabel()
{
    auto *counter = new QLabel;
    counter->setObjectName("counter");
    return counter;
}
} // namespace

QString askText(const QString &title, const QString &subtitle, const QString &initial, int maxLength,
                const QString &okText, const QString &placeholder)
{
    CardDialog d(title, subtitle);
    auto *edit = new QLineEdit(initial);
    edit->setMaxLength(maxLength);
    edit->setPlaceholderText(placeholder);
    edit->selectAll();
    d.body()->addWidget(edit);
    auto *counter = counterLabel();
    d.setFooter(counter);
    QPushButton *cancel = d.addButton(QStringLiteral("取消"), CardDialog::Role::Secondary);
    QPushButton *ok = d.addButton(okText, CardDialog::Role::Primary);
    auto refresh = [edit, counter, ok, maxLength] {
        counter->setText(QStringLiteral("%1/%2").arg(edit->text().size()).arg(maxLength));
        ok->setEnabled(!edit->text().trimmed().isEmpty());
    };
    QObject::connect(edit, &QLineEdit::textChanged, &d, refresh);
    QObject::connect(cancel, &QPushButton::clicked, &d, &QDialog::reject);
    QObject::connect(ok, &QPushButton::clicked, &d, &QDialog::accept);
    refresh();
    edit->setFocus();
    return d.exec() == QDialog::Accepted ? edit->text().trimmed() : QString();
}

QString askLongText(const QString &title, const QString &subtitle, int maxLength, const QString &okText,
                    const QString &placeholder)
{
    CardDialog d(title, subtitle);
    auto *edit = new QTextEdit;
    Emoji::prepare(edit);
    edit->setPlaceholderText(placeholder);
    edit->setFixedHeight(96);
    d.body()->addWidget(edit);
    auto *counter = counterLabel();
    auto *footer = new QWidget;
    auto *footerRow = new QHBoxLayout(footer);
    footerRow->setContentsMargins(0, 0, 0, 0);
    footerRow->setSpacing(6);
    footerRow->addWidget(Emoji::pickerButton(edit));
    footerRow->addWidget(counter);
    d.setFooter(footer);
    QPushButton *cancel = d.addButton(QStringLiteral("取消"), CardDialog::Role::Secondary);
    QPushButton *ok = d.addButton(okText, CardDialog::Role::Primary);
    ok->setDefault(false); // Enter makes a new line here; Ctrl+Enter sends
    ok->setToolTip(QStringLiteral("Ctrl+Enter"));
    auto refresh = [edit, counter, ok, maxLength] {
        const QString t = Emoji::text(edit); // an emoji counts as its "[label]"
        counter->setText(QStringLiteral("%1/%2").arg(t.size()).arg(maxLength));
        ok->setEnabled(!t.isEmpty() && t.size() <= maxLength);
    };
    QObject::connect(edit, &QTextEdit::textChanged, &d, refresh);
    QObject::connect(cancel, &QPushButton::clicked, &d, &QDialog::reject);
    QObject::connect(ok, &QPushButton::clicked, &d, &QDialog::accept);
    // Ctrl+Enter sends from inside the text box
    struct CtrlEnter : QObject
    {
        QPushButton *ok;
        explicit CtrlEnter(QPushButton *b, QObject *parent) : QObject(parent), ok(b) {}
        bool eventFilter(QObject *, QEvent *e) override
        {
            if (e->type() == QEvent::KeyPress) {
                auto *k = static_cast<QKeyEvent *>(e);
                if ((k->key() == Qt::Key_Return || k->key() == Qt::Key_Enter) && (k->modifiers() & Qt::ControlModifier)) {
                    if (ok->isEnabled())
                        ok->click();
                    return true;
                }
            }
            return false;
        }
    };
    edit->installEventFilter(new CtrlEnter(ok, edit));
    refresh();
    edit->setFocus();
    return d.exec() == QDialog::Accepted ? Emoji::text(edit) : QString();
}

int choose(const QString &title, const QString &subtitle, const QList<Choice> &choices)
{
    CardDialog d(title, subtitle);
    auto *list = new QListWidget;
    list->setObjectName("choices");
    list->setItemDelegate(new ChoiceDelegate(list));
    list->setMouseTracking(true);
    list->viewport()->setAttribute(Qt::WA_Hover);
    list->setCursor(Qt::PointingHandCursor);
    list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    list->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    list->setFrameShape(QFrame::NoFrame);
    for (const Choice &c : choices) {
        auto *item = new QListWidgetItem(c.title);
        item->setData(Qt::UserRole, c.detail);
        item->setToolTip(c.detail.isEmpty() ? c.title : c.title + QStringLiteral("  ") + c.detail);
        list->addItem(item);
    }
    list->setFixedHeight(qMin(choices.size(), 8) * 32 + 2);
    list->setCurrentRow(0);
    d.body()->addWidget(list);
    QObject::connect(list, &QListWidget::itemClicked, &d, [&d, list](QListWidgetItem *item) { d.done(1000 + list->row(item)); });
    QObject::connect(list, &QListWidget::itemActivated, &d, [&d, list](QListWidgetItem *item) { d.done(1000 + list->row(item)); });
    QPushButton *cancel = d.addButton(QStringLiteral("取消"), CardDialog::Role::Secondary);
    QObject::connect(cancel, &QPushButton::clicked, &d, &QDialog::reject);
    list->setFocus();
    const int r = d.exec();
    return r >= 1000 ? r - 1000 : -1;
}

bool confirm(const QString &title, const QString &text, const QString &okText, bool danger)
{
    CardDialog d(title, text);
    QPushButton *cancel = d.addButton(QStringLiteral("取消"), CardDialog::Role::Secondary);
    QPushButton *ok = d.addButton(okText, danger ? CardDialog::Role::Danger : CardDialog::Role::Primary);
    QObject::connect(cancel, &QPushButton::clicked, &d, &QDialog::reject);
    QObject::connect(ok, &QPushButton::clicked, &d, &QDialog::accept);
    if (danger) { // irreversible: Enter must not confirm by accident
        ok->setDefault(false);
        ok->setAutoDefault(false);
        cancel->setFocus();
    }
    return d.exec() == QDialog::Accepted;
}

void message(const QString &title, const QString &text, bool error)
{
    CardDialog d(title, text);
    if (error)
        d.setLeadingIcon(Icon::Warning);
    QPushButton *ok = d.addButton(QStringLiteral("知道了"), CardDialog::Role::Primary);
    QObject::connect(ok, &QPushButton::clicked, &d, &QDialog::accept);
    d.exec();
}

CardDialog *pairingDialog(const QString &title, const QString &subtitle, const QString &code)
{
    auto *d = new CardDialog(title, subtitle);
    QString plain = QString(code).remove(' ');
    if (plain.size() == 6)
        plain.insert(3, ' ');
    auto *digits = new QLabel(plain);
    digits->setObjectName("code");
    QFont f = monoFont(28, QFont::DemiBold);
    f.setLetterSpacing(QFont::AbsoluteSpacing, 6);
    digits->setFont(f);
    digits->setAlignment(Qt::AlignCenter);
    digits->setTextInteractionFlags(Qt::TextSelectableByMouse);
    digits->setMinimumHeight(52);
    d->body()->addWidget(digits);
    QPushButton *no = d->addButton(QStringLiteral("不一致"), CardDialog::Role::Secondary);
    QPushButton *yes = d->addButton(QStringLiteral("一致"), CardDialog::Role::Primary);
    QObject::connect(no, &QPushButton::clicked, d, &QDialog::reject);
    QObject::connect(yes, &QPushButton::clicked, d, &QDialog::accept);
    d->setAttribute(Qt::WA_DeleteOnClose);
    return d;
}

CardDialog *voteCard(const QString &title, const QString &subtitle)
{
    CardDialog *t = toast(title, subtitle);
    QPushButton *later = t->addButton(QStringLiteral("稍后"), CardDialog::Role::Secondary);
    QPushButton *no = t->addButton(QStringLiteral("不同意"), CardDialog::Role::Secondary);
    QPushButton *yes = t->addButton(QStringLiteral("同意"), CardDialog::Role::Primary);
    later->setObjectName("later");
    no->setObjectName("no");
    yes->setObjectName("yes");
    QObject::connect(later, &QPushButton::clicked, t, &QDialog::close);
    return t;
}

QString sizeText(qint64 bytes)
{
    if (bytes < 1024)
        return QStringLiteral("%1 B").arg(bytes);
    if (bytes < 1024 * 1024)
        return QStringLiteral("%1 KB").arg(bytes / 1024.0, 0, 'f', 1);
    if (bytes < 1024LL * 1024 * 1024)
        return QStringLiteral("%1 MB").arg(bytes / 1048576.0, 0, 'f', 1);
    return QStringLiteral("%1 GB").arg(bytes / 1073741824.0, 0, 'f', 2);
}

CardDialog *fileOfferDialog(const QString &from, const QList<OfferedFile> &files, qint64 total,
                            const QString &folder, bool fits)
{
    auto *d = new CardDialog(
        files.size() == 1 ? QStringLiteral("「%1」送来 1 个文件").arg(from)
                          : QStringLiteral("「%1」送来 %2 个文件").arg(from).arg(files.size()),
        QStringLiteral("共 %1").arg(sizeText(total)));

    auto *grid = new QGridLayout;
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setHorizontalSpacing(8);
    grid->setVerticalSpacing(0);
    const int shown = qMin(files.size(), 6);
    for (int i = 0; i < shown; ++i) {
        auto *fileIcon = new QLabel;
        fileIcon->setPixmap(icon(Icon::File).pixmap(16, 16));
        fileIcon->setFixedSize(16, 28);
        grid->addWidget(fileIcon, i, 0);
        auto *name = new QLabel;
        name->setText(name->fontMetrics().elidedText(files[i].name, Qt::ElideMiddle, 250));
        name->setToolTip(files[i].name);
        name->setMinimumHeight(28);
        grid->addWidget(name, i, 1);
        auto *size = new QLabel(sizeText(files[i].size));
        size->setObjectName("mono");
        size->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        grid->addWidget(size, i, 2);
    }
    grid->setColumnStretch(1, 1);
    if (files.size() > shown) {
        auto *more = label(QStringLiteral("还有 %1 个文件").arg(files.size() - shown), "hint");
        grid->addWidget(more, shown, 1, 1, 2);
    }
    d->body()->addLayout(grid);

    auto *where = new QHBoxLayout;
    where->setSpacing(8);
    auto *folderIcon = new QLabel;
    folderIcon->setPixmap(icon(Icon::Folder).pixmap(16, 16));
    folderIcon->setFixedSize(16, 16);
    where->addWidget(folderIcon);
    auto *path = new QLabel;
    path->setObjectName("hint");
    path->setText(path->fontMetrics().elidedText(QStringLiteral("保存到 %1").arg(QDir::toNativeSeparators(folder)),
                                                 Qt::ElideMiddle, 320));
    path->setToolTip(QDir::toNativeSeparators(folder));
    where->addWidget(path, 1);
    d->body()->addSpacing(4);
    d->body()->addLayout(where);
    if (!fits)
        d->body()->addWidget(label(QStringLiteral("磁盘空间不够，收不下这些文件。"), "warning"));

    QPushButton *no = d->addButton(QStringLiteral("拒绝"), CardDialog::Role::Secondary);
    QPushButton *yes = d->addButton(QStringLiteral("接收"), CardDialog::Role::Primary);
    yes->setEnabled(fits);
    QObject::connect(no, &QPushButton::clicked, d, &QDialog::reject);
    QObject::connect(yes, &QPushButton::clicked, d, &QDialog::accept);
    d->setAttribute(Qt::WA_DeleteOnClose);
    return d;
}

// ---------------------------------------------------------------------------
// Toasts

namespace {
QList<QPointer<CardDialog>> &openToasts()
{
    static QList<QPointer<CardDialog>> list;
    return list;
}

// Newest toast at the bottom-right; older ones stacked above it, 8 px apart.
void restackToasts(bool animate)
{
    const QRect area = QGuiApplication::primaryScreen()->availableGeometry();
    auto &list = openToasts();
    list.removeAll(QPointer<CardDialog>());
    int bottom = area.bottom() - 12 + kShadow; // visible card ends 12 px above the taskbar
    for (int i = list.size() - 1; i >= 0; --i) {
        CardDialog *t = list[i];
        const QPoint target(area.right() - 12 + kShadow - t->width(), bottom - t->height());
        bottom -= t->height() - 2 * kShadow + 8;
        if (animate && t->isVisible()) {
            auto *move = new QPropertyAnimation(t, "pos", t);
            move->setDuration(150);
            move->setEndValue(target);
            move->setEasingCurve(QEasingCurve::OutCubic);
            move->start(QAbstractAnimation::DeleteWhenStopped);
        } else {
            t->move(target);
        }
    }
}
} // namespace

CardDialog *toast(const QString &title, const QString &subtitle)
{
    auto *t = new CardDialog(title, subtitle);
    t->setWindowFlags(Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    t->setAttribute(Qt::WA_ShowWithoutActivating); // don't steal the keyboard from what the user is doing
    t->setAttribute(Qt::WA_DeleteOnClose);
    t->setCentered(false);
    t->setMinimumWidth(320 + 2 * kShadow);
    t->setMaximumWidth(380 + 2 * kShadow);
    return t;
}

void showToast(CardDialog *t, int autoCloseMs)
{
    t->adjustSize();
    t->fitHeight();
    openToasts().append(t);
    QObject::connect(t, &QObject::destroyed, [] { restackToasts(true); });
    restackToasts(false);
    const QPoint target = t->pos();
    t->move(target + QPoint(24, 0));
    t->setWindowOpacity(0);
    t->show();
    auto *group = new QParallelAnimationGroup(t);
    auto *fade = new QPropertyAnimation(t, "windowOpacity");
    fade->setDuration(150);
    fade->setEndValue(1.0);
    auto *slide = new QPropertyAnimation(t, "pos");
    slide->setDuration(180);
    slide->setEndValue(target);
    slide->setEasingCurve(QEasingCurve::OutCubic);
    group->addAnimation(fade);
    group->addAnimation(slide);
    group->start(QAbstractAnimation::DeleteWhenStopped);
    if (autoCloseMs > 0) {
        QPointer<CardDialog> guard(t);
        QTimer::singleShot(autoCloseMs, [guard] {
            if (guard && !guard->underMouse())
                guard->close();
        });
    }
}

void showUndoToast(const QString &text, const std::function<void()> &undo, int ms)
{
    CardDialog *t = toast(text);
    t->setMinimumWidth(280 + 2 * kShadow);
    QPushButton *b = t->addButton(QStringLiteral("撤销"), CardDialog::Role::Secondary);
    QObject::connect(b, &QPushButton::clicked, t, [t, undo] {
        undo();
        t->close();
    });
    showToast(t, ms);
}

// ---------------------------------------------------------------------------
// Review gallery

namespace {
QList<QPixmap> galleryShots()
{
    auto grabDialog = [](QWidget *w) {
        w->setAttribute(Qt::WA_DontShowOnScreen);
        w->show();
        w->adjustSize();
        if (auto *card = qobject_cast<CardDialog *>(w))
            card->fitHeight();
        const QPixmap pm = w->grab();
        w->hide();
        return pm;
    };

    QList<QPixmap> shots;
    {
        CardDialog d(QStringLiteral("给这台电脑起个名字"), QStringLiteral("显示在宠物头顶，也是别的电脑看到的名字。"));
        auto *edit = new QLineEdit(QStringLiteral("客厅电脑"));
        d.body()->addWidget(edit);
        auto *counter = counterLabel();
        counter->setText(QStringLiteral("4/24"));
        d.setFooter(counter);
        d.addButton(QStringLiteral("取消"), CardDialog::Role::Secondary);
        d.addButton(QStringLiteral("保存"), CardDialog::Role::Primary);
        shots << grabDialog(&d);
    }
    {
        CardDialog d(QStringLiteral("把文件发给谁？"));
        auto *list = new QListWidget;
        list->setObjectName("choices");
        list->setItemDelegate(new ChoiceDelegate(list));
        for (const auto &c : QList<Choice>{{QStringLiteral("书房电脑"), "192.168.5.24"},
                                           {QStringLiteral("UOS 笔记本"), "192.168.5.31"},
                                           {QStringLiteral("前台"), "192.168.5.107"}}) {
            auto *item = new QListWidgetItem(c.title);
            item->setData(Qt::UserRole, c.detail);
            list->addItem(item);
        }
        list->setFixedHeight(3 * 32 + 2);
        list->setFrameShape(QFrame::NoFrame);
        list->setCurrentRow(0);
        list->setFocus();
        d.body()->addWidget(list);
        d.addButton(QStringLiteral("取消"), CardDialog::Role::Secondary);
        shots << grabDialog(&d);
    }
    {
        CardDialog *d = pairingDialog(QStringLiteral("「书房电脑」申请加入小组「办公室」"),
                                      QStringLiteral("两边显示的数字相同，才说明连接的确实是那台电脑。之后由小组成员投票。"),
                                      QStringLiteral("891 127"));
        shots << grabDialog(d);
        delete d;
    }
    {
        CardDialog *d = fileOfferDialog(QStringLiteral("书房电脑"),
                                        {{QStringLiteral("2026 年度总结.pptx"), 12 * 1048576},
                                         {QStringLiteral("猫咪照片.jpg"), 2400000},
                                         {QStringLiteral("项目资料.zip"), 48 * 1048576}},
                                        62 * 1048576 + 2400000, QStringLiteral("C:/Users/me/Downloads/lanpet"), true);
        shots << grabDialog(d);
        delete d;
    }
    {
        CardDialog d(QStringLiteral("给「书房电脑」送纸条"));
        auto *edit = new QTextEdit;
        Emoji::prepare(edit);
        edit->setPlainText(QStringLiteral("晚上一起吃饭？七点楼下见～"));
        edit->moveCursor(QTextCursor::End);
        for (const Emoji::Entry &e : Emoji::all())
            if (e.id == QLatin1String("meal-time"))
                Emoji::insert(edit, e);
        edit->setFixedHeight(96);
        d.body()->addWidget(edit);
        auto *counter = counterLabel();
        counter->setText(QStringLiteral("%1/200").arg(Emoji::text(edit).size()));
        auto *footer = new QWidget;
        auto *footerRow = new QHBoxLayout(footer);
        footerRow->setContentsMargins(0, 0, 0, 0);
        footerRow->setSpacing(6);
        footerRow->addWidget(Emoji::pickerButton(edit));
        footerRow->addWidget(counter);
        d.setFooter(footer);
        d.addButton(QStringLiteral("取消"), CardDialog::Role::Secondary);
        d.addButton(QStringLiteral("交给小橘"), CardDialog::Role::Primary);
        shots << grabDialog(&d);
    }
    {
        CardDialog d(QStringLiteral("退出小组「设计部」？"),
                     QStringLiteral("退出后宠物不再去组里的电脑，也不再收它们的消息和文件；以后要重新申请加入。"));
        d.addButton(QStringLiteral("取消"), CardDialog::Role::Secondary);
        d.addButton(QStringLiteral("退出小组"), CardDialog::Role::Danger);
        shots << grabDialog(&d);
    }
    {
        CardDialog d(QStringLiteral("lanpet 启动失败"),
                     QStringLiteral("端口 28454 被别的程序占用了，可能已经开着一个 lanpet。"));
        d.setLeadingIcon(Icon::Warning);
        d.addButton(QStringLiteral("知道了"), CardDialog::Role::Primary);
        shots << grabDialog(&d);
    }
    {
        QMenu menu;
        styleMenu(&menu);
        auto *header = new QWidgetAction(&menu);
        auto *hw = new QWidget;
        auto *hl = new QVBoxLayout(hw);
        hl->setContentsMargins(8, 6, 8, 6);
        hl->setSpacing(0);
        auto *n = new QLabel(QStringLiteral("客厅电脑"));
        n->setObjectName("menuName");
        auto *st = new QLabel(QStringLiteral("宠物：在家 · 小组「设计部」· 3 人"));
        st->setObjectName("menuStatus");
        hl->addWidget(n);
        hl->addWidget(st);
        header->setDefaultWidget(hw);
        menu.addAction(header);
        menu.addSeparator();
        menu.addAction(icon(Icon::Note), QStringLiteral("送纸条…"));
        menu.addAction(icon(Icon::File), QStringLiteral("发送文件…"));
        auto *nudge = menu.addMenu(icon(Icon::Bell), QStringLiteral("叫一下"));
        nudge->addAction(QStringLiteral("吃饭啦"));
        menu.addAction(icon(Icon::Clip), QStringLiteral("发送剪贴板…"));
        auto *bcast = menu.addMenu(icon(Icon::Broadcast), QStringLiteral("群发"));
        bcast->addAction(QStringLiteral("写群发…"));
        menu.addAction(icon(Icon::Poll), QStringLiteral("问大家…"));
        menu.addAction(icon(Icon::Clock), QStringLiteral("提醒…"));
        menu.addSeparator();
        menu.addAction(icon(Icon::Summon), QStringLiteral("叫我的宠物回家"))->setEnabled(false);
        auto *invite = menu.addMenu(icon(Icon::Spawn), QStringLiteral("邀请宠物来玩"));
        invite->addAction(QStringLiteral("书房电脑"));
        QAction *closed = menu.addAction(QStringLiteral("谢绝来访"));
        closed->setCheckable(true);
        menu.addSeparator();
        menu.addAction(icon(Icon::Swap), QStringLiteral("换个宠物…"));
        menu.addAction(icon(Icon::Rename), QStringLiteral("修改电脑名称…"));
        QAction *autostart = menu.addAction(QStringLiteral("开机时启动"));
        autostart->setCheckable(true);
        autostart->setChecked(true);
        QAction *ledges = menu.addAction(QStringLiteral("在窗口上走"));
        ledges->setCheckable(true);
        ledges->setChecked(true);
        auto *group = menu.addMenu(icon(Icon::Pair), QStringLiteral("小组「设计部」"));
        group->addAction(QStringLiteral("常用名单…"));
        menu.addSeparator();
        menu.addAction(icon(Icon::Quit), QStringLiteral("退出"));
        shots << grabDialog(&menu);
    }
    return shots;
}
} // namespace

QImage renderGallery()
{
    // light on the left, dark on the right, same order
    const int before = g_darkOverride;
    setDarkOverride(0);
    const QList<QPixmap> light = galleryShots();
    setDarkOverride(1);
    const QList<QPixmap> dark = galleryShots();
    setDarkOverride(before);

    const qreal dpr = qApp->devicePixelRatio();
    int colWidth = 0, height = 8;
    for (const QPixmap &s : light + dark)
        colWidth = qMax(colWidth, int(s.width() / s.devicePixelRatio()));
    for (int i = 0; i < light.size(); ++i)
        height += int(qMax(light[i].height() / light[i].devicePixelRatio(), dark[i].height() / dark[i].devicePixelRatio()));
    QImage image(QSize(2 * colWidth + 24, height + 8) * dpr, QImage::Format_ARGB32_Premultiplied);
    image.setDevicePixelRatio(dpr);
    QPainter p(&image);
    p.fillRect(QRectF(0, 0, colWidth + 12, height + 8), QColor("#D8D8D8"));
    p.fillRect(QRectF(colWidth + 12, 0, colWidth + 12, height + 8), QColor("#101010"));
    int y = 8;
    for (int i = 0; i < light.size(); ++i) {
        p.drawPixmap(QPoint(4, y), light[i]);
        p.drawPixmap(QPoint(colWidth + 20, y), dark[i]);
        y += int(qMax(light[i].height() / light[i].devicePixelRatio(), dark[i].height() / dark[i].devicePixelRatio()));
    }
    p.end();
    return image;
}

} // namespace Ux
