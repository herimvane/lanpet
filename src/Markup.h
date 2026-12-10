#pragma once

#include <QColor>
#include <QImage>
#include <QList>
#include <QPointF>
#include <QPointer>
#include <QString>
#include <QVector>

#include <functional>

class QPainter;
class QToolButton;
class QWidget;

// Marks on a screenshot: boxes, arrows, free lines, text and mosaic. Used on the frozen
// screen while 截图 is up and in "在图上回复" on a received photo.
//
// Every coordinate is in the image's own pixels. `unit` is how many image pixels one screen
// pixel is where the image is being marked, so lines look the same width while drawing
// whatever the image's scale.
class Markup
{
public:
    enum class Tool { None, Box, Arrow, Pen, Text, Mosaic };
    struct Mark
    {
        Tool kind = Tool::None;
        QColor color;
        QVector<QPointF> points; // box, arrow, mosaic: two corners / ends; pen: the whole line; text: where
        QString text;
        qreal unit = 1;
    };

    Markup();
    ~Markup();
    static QList<QColor> colors(); // red (the default), yellow, blue

    void setUnit(qreal unit) { m_unit = unit; }
    Tool tool() const { return m_tool; }
    void setTool(Tool tool);
    QColor color() const { return m_color; }
    void setColor(const QColor &color);

    bool isEmpty() const { return m_marks.isEmpty(); }
    int count() const { return m_marks.size(); }
    void clear();
    void undo();

    // Drawing with the current tool (not Text: see editText).
    bool drawing() const { return m_drawing; }
    void press(const QPointF &at);
    void move(const QPointF &to);
    void release(const QPointF &at);
    void add(const Mark &mark); // tests and previews
    void addText(const QPointF &at, const QString &text);

    // `p` maps image pixels to wherever it paints; `base` is the picture under the marks
    // (mosaic is made from it).
    void paint(QPainter &p, const QImage &base) const;
    QImage render(const QImage &base) const;

    // Tool and colour buttons with 撤销, for a toolbar. `changed` runs after anything changes.
    QWidget *toolRow(const std::function<void()> &changed);
    // The text tool: an entry box in `host` at `widgetPos`; Enter (or clicking elsewhere)
    // makes it a mark at `imagePos`, Esc drops it.
    void editText(QWidget *host, const QPoint &widgetPos, const QPointF &imagePos, qreal widgetPerImage);
    void finishText(); // commit an open text entry, if any

private:
    void changed();
    static void paintMark(QPainter &p, const Mark &mark, const QImage &base);

    QList<Mark> m_marks;
    Mark m_current;
    bool m_drawing = false;
    Tool m_tool = Tool::None;
    QColor m_color;
    qreal m_unit = 1;
    std::function<void()> m_changed;
    QList<QPointer<QToolButton>> m_toolButtons, m_colorButtons;
    QPointer<QToolButton> m_undoButton;
    QPointer<QWidget> m_entry;
};
