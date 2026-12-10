#include "Markup.h"

#include "Ux.h"

#include <QFocusEvent>
#include <QFrame>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLineEdit>
#include <QPainter>
#include <QPainterPath>
#include <QToolButton>
#include <QtMath>

namespace {

const qreal kStroke = 3;    // screen pixels
const qreal kTextPx = 20;
const qreal kMosaicBlock = 10;

// The text tool's entry box: Enter or clicking elsewhere keeps the text, Esc drops it.
class TextEntry : public QLineEdit
{
public:
    std::function<void(const QString &text)> done; // empty text: dropped

    explicit TextEntry(QWidget *parent) : QLineEdit(parent) {}
    void finish(bool keep)
    {
        if (m_finished)
            return;
        m_finished = true;
        const QString text = keep ? this->text().trimmed() : QString();
        hide();
        deleteLater();
        if (done)
            done(text);
    }

protected:
    void keyPressEvent(QKeyEvent *event) override
    {
        // Handled here, not passed on: Enter would also copy the screenshot or press the
        // dialog's button, Esc would close 截图.
        if (event->key() == Qt::Key_Escape || event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
            event->accept();
            finish(event->key() != Qt::Key_Escape);
            return;
        }
        QLineEdit::keyPressEvent(event);
    }
    void focusOutEvent(QFocusEvent *event) override
    {
        QLineEdit::focusOutEvent(event);
        if (event->reason() != Qt::PopupFocusReason)
            finish(true);
    }

private:
    bool m_finished = false;
};

QIcon toolIcon(Markup::Tool tool, const QColor &ink)
{
    const qreal dpr = 2;
    QPixmap pm(QSize(18, 18) * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(ink, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    switch (tool) {
    case Markup::Tool::Box:
        p.drawRoundedRect(QRectF(3, 4.5, 12, 9), 1, 1);
        break;
    case Markup::Tool::Arrow: {
        p.drawLine(QPointF(4, 14), QPointF(13.5, 4.5));
        p.setBrush(ink);
        p.drawPolygon(QPolygonF() << QPointF(14.5, 3.5) << QPointF(8.5, 5.5) << QPointF(12.5, 9.5));
        break;
    }
    case Markup::Tool::Pen: {
        QPainterPath line(QPointF(3, 12));
        line.cubicTo(QPointF(5, 5), QPointF(8, 5), QPointF(9, 9));
        line.cubicTo(QPointF(10, 13), QPointF(13, 13), QPointF(15, 6));
        p.drawPath(line);
        break;
    }
    case Markup::Tool::Text:
        p.drawLine(QPointF(4, 4), QPointF(14, 4));
        p.drawLine(QPointF(9, 4), QPointF(9, 15));
        break;
    case Markup::Tool::Mosaic:
        p.setPen(Qt::NoPen);
        p.setBrush(ink);
        for (int y = 0; y < 3; ++y)
            for (int x = 0; x < 3; ++x)
                if ((x + y) % 2 == 0)
                    p.drawRect(QRectF(3 + x * 4, 3 + y * 4, 4, 4));
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(ink, 1));
        p.drawRect(QRectF(3, 3, 12, 12));
        break;
    case Markup::Tool::None: // 撤销: a hooked arrow back
        p.drawArc(QRectF(4.5, 5, 10, 9), 90 * 16, -200 * 16);
        p.setBrush(ink);
        p.setPen(Qt::NoPen);
        p.drawPolygon(QPolygonF() << QPointF(9.5, 2) << QPointF(9.5, 8) << QPointF(5.5, 5));
        break;
    }
    return QIcon(pm);
}

QIcon swatchIcon(const QColor &color)
{
    const qreal dpr = 2;
    QPixmap pm(QSize(18, 18) * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(color.darker(130), 1));
    p.setBrush(color);
    p.drawEllipse(QPointF(9, 9), 6, 6);
    return QIcon(pm);
}

} // namespace

Markup::Markup()
    : m_color(colors().first())
{
}

// An open text entry outlives this (it is the host's child): it must not call back.
Markup::~Markup()
{
    if (m_entry) {
        auto *entry = static_cast<TextEntry *>(m_entry.data());
        entry->done = nullptr;
        entry->finish(false);
    }
}

QList<QColor> Markup::colors()
{
    return {QColor("#E5484D"), QColor("#F5B800"), QColor("#2F6FEB")};
}

void Markup::setTool(Tool tool)
{
    finishText();
    m_tool = tool;
    const Tool order[] = {Tool::Box, Tool::Arrow, Tool::Pen, Tool::Text, Tool::Mosaic};
    for (int i = 0; i < m_toolButtons.size(); ++i)
        if (m_toolButtons[i])
            m_toolButtons[i]->setChecked(order[i] == tool);
}

void Markup::setColor(const QColor &color)
{
    m_color = color;
    const QList<QColor> all = colors();
    for (int i = 0; i < m_colorButtons.size(); ++i)
        if (m_colorButtons[i])
            m_colorButtons[i]->setChecked(all.value(i) == color);
}

void Markup::clear()
{
    if (m_entry)
        static_cast<TextEntry *>(m_entry.data())->finish(false);
    m_marks.clear();
    m_drawing = false;
    changed();
}

void Markup::undo()
{
    if (m_marks.isEmpty())
        return;
    m_marks.removeLast();
    changed();
}

void Markup::press(const QPointF &at)
{
    if (m_tool == Tool::None || m_tool == Tool::Text)
        return;
    m_current = Mark();
    m_current.kind = m_tool;
    m_current.color = m_color;
    m_current.unit = m_unit;
    m_current.points = {at, at};
    m_drawing = true;
}

void Markup::move(const QPointF &to)
{
    if (!m_drawing)
        return;
    if (m_current.kind == Tool::Pen) {
        const QPointF last = m_current.points.last();
        if (qAbs(to.x() - last.x()) + qAbs(to.y() - last.y()) >= m_current.unit)
            m_current.points << to;
    } else {
        m_current.points[1] = to;
    }
}

void Markup::release(const QPointF &at)
{
    if (!m_drawing)
        return;
    move(at);
    m_drawing = false;
    const qreal u = m_current.unit;
    const QRectF r = QRectF(m_current.points.first(), m_current.points.value(1)).normalized();
    bool keep = true;
    switch (m_current.kind) {
    case Tool::Box:
    case Tool::Mosaic:
        keep = r.width() >= 4 * u && r.height() >= 4 * u;
        break;
    case Tool::Arrow:
        keep = QLineF(m_current.points[0], m_current.points[1]).length() >= 8 * u;
        break;
    case Tool::Pen:
        keep = m_current.points.size() > 2;
        break;
    default:
        keep = false;
    }
    if (keep)
        m_marks << m_current;
    changed();
}

void Markup::add(const Mark &mark)
{
    m_marks << mark;
    changed();
}

void Markup::addText(const QPointF &at, const QString &text)
{
    if (text.trimmed().isEmpty())
        return;
    Mark mark;
    mark.kind = Tool::Text;
    mark.color = m_color;
    mark.unit = m_unit;
    mark.points = {at};
    mark.text = text.trimmed();
    add(mark);
}

void Markup::paintMark(QPainter &p, const Mark &mark, const QImage &base)
{
    const qreal u = mark.unit;
    const QPen pen(mark.color, kStroke * u, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    switch (mark.kind) {
    case Tool::Box:
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);
        p.drawRect(QRectF(mark.points[0], mark.points[1]).normalized());
        break;
    case Tool::Arrow: {
        const QPointF a = mark.points[0], b = mark.points[1];
        const QLineF line(a, b);
        if (line.length() < 1)
            break;
        const QPointF dir = (b - a) / line.length();
        const QPointF normal(-dir.y(), dir.x());
        const qreal head = qMin(18 * u, line.length() * 0.6);
        p.setPen(pen);
        p.drawLine(a, b - dir * head * 0.7);
        p.setPen(Qt::NoPen);
        p.setBrush(mark.color);
        p.drawPolygon(QPolygonF() << b << b - dir * head + normal * head * 0.5 << b - dir * head - normal * head * 0.5);
        break;
    }
    case Tool::Pen: {
        QPainterPath path(mark.points.first());
        for (int i = 1; i < mark.points.size(); ++i)
            path.lineTo(mark.points[i]);
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);
        p.drawPath(path);
        break;
    }
    case Tool::Text: {
        QFont f = p.font();
        f.setPixelSize(qMax(8, qRound(kTextPx * u)));
        f.setBold(true);
        const QFontMetricsF fm(f);
        QPainterPath path;
        const QStringList lines = mark.text.split('\n');
        for (int i = 0; i < lines.size(); ++i)
            path.addText(mark.points[0] + QPointF(0, fm.ascent() + i * fm.lineSpacing()), f, lines[i]);
        p.setPen(QPen(QColor(255, 255, 255, 230), 4 * u, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin)); // halo
        p.setBrush(Qt::NoBrush);
        p.drawPath(path);
        p.setPen(Qt::NoPen);
        p.setBrush(mark.color);
        p.drawPath(path);
        break;
    }
    case Tool::Mosaic: {
        const QRect r = QRectF(mark.points[0], mark.points[1]).normalized().toAlignedRect() & base.rect();
        if (r.isEmpty())
            break;
        const int block = qMax(4, qRound(kMosaicBlock * u));
        const QImage part = base.copy(r);
        const QImage small = part.scaled(qMax(1, r.width() / block), qMax(1, r.height() / block), Qt::IgnoreAspectRatio,
                                         Qt::SmoothTransformation);
        p.drawImage(r.topLeft(), small.scaled(r.size(), Qt::IgnoreAspectRatio, Qt::FastTransformation));
        break;
    }
    case Tool::None:
        break;
    }
}

void Markup::paint(QPainter &p, const QImage &base) const
{
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    // Mosaic first: it hides what is under it, never the marks on top.
    for (const Mark &m : m_marks)
        if (m.kind == Tool::Mosaic)
            paintMark(p, m, base);
    if (m_drawing && m_current.kind == Tool::Mosaic)
        paintMark(p, m_current, base);
    for (const Mark &m : m_marks)
        if (m.kind != Tool::Mosaic)
            paintMark(p, m, base);
    if (m_drawing && m_current.kind != Tool::Mosaic)
        paintMark(p, m_current, base);
    p.restore();
}

QImage Markup::render(const QImage &base) const
{
    QImage out = base.convertToFormat(QImage::Format_RGB32);
    if (m_marks.isEmpty())
        return out;
    QPainter p(&out);
    paint(p, base);
    p.end();
    return out;
}

void Markup::changed()
{
    if (m_undoButton)
        m_undoButton->setEnabled(!m_marks.isEmpty());
    if (m_changed)
        m_changed();
}

QWidget *Markup::toolRow(const std::function<void()> &changed)
{
    m_changed = changed;
    const Ux::Tokens &t = Ux::tokens();
    auto *row = new QWidget;
    row->setObjectName("markupRow");
    row->setStyleSheet(QStringLiteral("QToolButton { border: none; border-radius: 6px; padding: 4px; background: transparent; }"
                                      "QToolButton:hover { background: %1; }"
                                      "QToolButton:checked { background: %2; }"
                                      "QToolButton:disabled { background: transparent; }")
                           .arg(t.hover.name(), t.accentSoft.name()));
    auto *layout = new QHBoxLayout(row);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(2);

    auto makeButton = [row, layout](const QIcon &icon, const QString &tip, bool checkable) {
        auto *b = new QToolButton(row);
        b->setIcon(icon);
        b->setIconSize(QSize(18, 18));
        b->setToolTip(tip);
        b->setCheckable(checkable);
        b->setCursor(Qt::PointingHandCursor);
        b->setFocusPolicy(Qt::NoFocus);
        layout->addWidget(b);
        return b;
    };

    m_toolButtons.clear();
    const QList<QPair<Tool, QString>> tools = {{Tool::Box, QStringLiteral("方框")},
                                               {Tool::Arrow, QStringLiteral("箭头")},
                                               {Tool::Pen, QStringLiteral("画笔")},
                                               {Tool::Text, QStringLiteral("文字")},
                                               {Tool::Mosaic, QStringLiteral("马赛克（遮住密码、聊天记录）")}};
    for (const auto &tool : tools) {
        QToolButton *b = makeButton(toolIcon(tool.first, t.text), tool.second, true);
        b->setChecked(m_tool == tool.first);
        const Tool which = tool.first;
        QObject::connect(b, &QToolButton::clicked, row, [this, which](bool on) { setTool(on ? which : Tool::None); });
        m_toolButtons << b;
    }

    auto *line = new QFrame(row);
    line->setFrameShape(QFrame::VLine);
    line->setStyleSheet(QStringLiteral("color: %1;").arg(t.line.name()));
    line->setFixedHeight(18);
    layout->addSpacing(4);
    layout->addWidget(line);
    layout->addSpacing(4);

    m_colorButtons.clear();
    const QStringList names = {QStringLiteral("红色"), QStringLiteral("黄色"), QStringLiteral("蓝色")};
    const QList<QColor> all = colors();
    for (int i = 0; i < all.size(); ++i) {
        QToolButton *b = makeButton(swatchIcon(all[i]), names.value(i), true);
        b->setChecked(all[i] == m_color);
        const QColor c = all[i];
        QObject::connect(b, &QToolButton::clicked, row, [this, c] { setColor(c); });
        m_colorButtons << b;
    }

    layout->addSpacing(4);
    m_undoButton = makeButton(toolIcon(Tool::None, t.text), QStringLiteral("撤销（Ctrl+Z）"), false);
    m_undoButton->setEnabled(!m_marks.isEmpty());
    QObject::connect(m_undoButton.data(), &QToolButton::clicked, row, [this] { undo(); });
    layout->addStretch();
    return row;
}

void Markup::editText(QWidget *host, const QPoint &widgetPos, const QPointF &imagePos, qreal widgetPerImage)
{
    finishText();
    auto *entry = new TextEntry(host);
    m_entry = entry;
    QFont f = entry->font();
    f.setPixelSize(qMax(8, qRound(kTextPx * m_unit * widgetPerImage)));
    f.setBold(true);
    entry->setFont(f);
    entry->setFrame(false);
    entry->setMaxLength(60);
    entry->setTextMargins(0, 0, 0, 0);
    entry->setPlaceholderText(QStringLiteral("输入文字，回车完成"));
    entry->setStyleSheet(QStringLiteral("QLineEdit { background: rgba(255, 255, 255, 150); border: 1px dashed %1; color: %1;"
                                        " padding: 0; border-radius: 2px; }")
                             .arg(m_color.name()));
    const QFontMetrics fm(f);
    auto fit = [entry, fm] {
        const QString shown = entry->text().isEmpty() ? entry->placeholderText() : entry->text();
        entry->resize(fm.horizontalAdvance(shown) + fm.height(), fm.height() + 6);
    };
    fit();
    QObject::connect(entry, &QLineEdit::textChanged, entry, fit);
    entry->move(widgetPos - QPoint(2, 3));
    entry->show();
    entry->setFocus();

    const QColor color = m_color;
    const qreal unit = m_unit;
    entry->done = [this, imagePos, color, unit](const QString &text) {
        if (text.isEmpty())
            return;
        Mark mark;
        mark.kind = Tool::Text;
        mark.color = color;
        mark.unit = unit;
        mark.points = {imagePos};
        mark.text = text;
        add(mark);
    };
}

void Markup::finishText()
{
    if (m_entry)
        static_cast<TextEntry *>(m_entry.data())->finish(true);
}
