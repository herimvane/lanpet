#include "Emoji.h"

#include "Ux.h"

#include <QFile>
#include <QFrame>
#include <QGridLayout>
#include <QGuiApplication>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QRegularExpression>
#include <QScreen>
#include <QTextBlock>
#include <QTextDocument>
#include <QTextEdit>
#include <QTextFragment>
#include <QTextImageFormat>
#include <QToolButton>

namespace Emoji {

namespace {

const int kEditPx = 22;  // emoji size while writing
const int kGridPx = 30;  // in the picker
const int kColumns = 8;

const QHash<QString, QString> &byLabel()
{
    static const QHash<QString, QString> map = [] {
        QHash<QString, QString> m;
        for (const Entry &e : all())
            m.insert(e.label, e.id);
        return m;
    }();
    return map;
}

QString idOfImage(const QString &name)
{
    // ":/emoji/got-it.png" -> "got-it"
    if (!name.startsWith(QStringLiteral(":/emoji/")) || !name.endsWith(QStringLiteral(".png")))
        return {};
    return name.mid(8, name.size() - 12);
}

} // namespace

const QList<Entry> &all()
{
    static const QList<Entry> list = [] {
        QList<Entry> l;
        QFile f(QStringLiteral(":/emoji/emoji.json"));
        if (!f.open(QIODevice::ReadOnly))
            return l;
        const QJsonArray items = QJsonDocument::fromJson(f.readAll()).object().value("emoji").toArray();
        for (const QJsonValue &v : items) {
            const QJsonObject o = v.toObject();
            const Entry e{o.value("id").toString(), o.value("label").toString()};
            if (!e.id.isEmpty() && !e.label.isEmpty() && QFile::exists(path(e.id)))
                l << e;
        }
        return l;
    }();
    return list;
}

QString path(const QString &id) { return QStringLiteral(":/emoji/%1.png").arg(id); }

QString toHtml(const QString &text, int px)
{
    static const QRegularExpression token(QStringLiteral("\\[([^\\[\\]\\n]{1,8})\\]"));
    QString html;
    int at = 0;
    auto plain = [&html](const QString &s) { html += s.toHtmlEscaped().replace('\n', QStringLiteral("<br>")); };
    for (auto it = token.globalMatch(text); it.hasNext();) {
        const QRegularExpressionMatch m = it.next();
        const QString id = byLabel().value(m.captured(1));
        if (id.isEmpty())
            continue; // not an emoji: stays text
        plain(text.mid(at, m.capturedStart() - at));
        html += QStringLiteral("<img src=\"%1\" width=\"%2\" height=\"%2\" style=\"vertical-align: middle\">")
                    .arg(path(id))
                    .arg(px);
        at = m.capturedEnd();
    }
    plain(text.mid(at));
    return html;
}

QLabel *messageLabel(const QString &text, int px)
{
    auto *label = new QLabel;
    label->setTextFormat(Qt::RichText); // never guessed from the text: a message is not markup
    label->setText(toHtml(text, px));
    label->setWordWrap(true);
    label->setTextInteractionFlags(Qt::TextSelectableByMouse);
    return label;
}

void prepare(QTextEdit *edit)
{
    edit->setAcceptRichText(false); // pasted text arrives plain; emoji come from the picker
    edit->setTabChangesFocus(true);
}

QString text(const QTextEdit *edit)
{
    QString out;
    const QTextDocument *doc = edit->document();
    for (QTextBlock block = doc->begin(); block.isValid(); block = block.next()) {
        if (block != doc->begin())
            out += '\n';
        for (auto it = block.begin(); !it.atEnd(); ++it) {
            const QTextFragment f = it.fragment();
            if (!f.isValid())
                continue;
            const QTextCharFormat format = f.charFormat();
            if (format.isImageFormat()) {
                const QString id = idOfImage(format.toImageFormat().name());
                for (const Entry &e : all())
                    if (e.id == id)
                        out += QStringLiteral("[%1]").arg(e.label).repeated(f.length());
                continue;
            }
            out += f.text();
        }
    }
    return out.trimmed();
}

void insert(QTextEdit *edit, const Entry &emoji)
{
    QTextImageFormat image;
    image.setName(path(emoji.id));
    image.setWidth(kEditPx);
    image.setHeight(kEditPx);
    image.setVerticalAlignment(QTextCharFormat::AlignMiddle);
    image.setToolTip(emoji.label);
    QTextCursor cursor = edit->textCursor();
    cursor.insertImage(image);
    edit->setTextCursor(cursor);
    edit->setFocus();
}

QWidget *pickerButton(QTextEdit *edit)
{
    auto *button = new QToolButton;
    button->setIcon(QIcon(path(QStringLiteral("laugh"))));
    button->setIconSize(QSize(20, 20));
    button->setAutoRaise(true);
    button->setCursor(Qt::PointingHandCursor);
    button->setFocusPolicy(Qt::NoFocus);
    button->setToolTip(QStringLiteral("表情"));
    if (all().isEmpty())
        button->hide();
    QObject::connect(button, &QToolButton::clicked, button, [button, edit] {
        const Ux::Tokens &t = Ux::tokens();
        auto *popup = new QFrame(button, Qt::Popup);
        popup->setAttribute(Qt::WA_DeleteOnClose);
        popup->setObjectName("emojiPicker");
        popup->setStyleSheet(QStringLiteral("QFrame#emojiPicker { background: %1; border: 1px solid %2; border-radius: 8px; }"
                                            "QToolButton { border: none; border-radius: 6px; padding: 3px; background: transparent; }"
                                            "QToolButton:hover { background: %3; }")
                                 .arg(t.bg.name(), t.line.name(), t.hover.name()));
        auto *grid = new QGridLayout(popup);
        grid->setContentsMargins(8, 8, 8, 8);
        grid->setSpacing(2);
        const QList<Entry> &list = all();
        for (int i = 0; i < list.size(); ++i) {
            const Entry e = list.at(i);
            auto *b = new QToolButton;
            b->setIcon(QIcon(path(e.id)));
            b->setIconSize(QSize(kGridPx, kGridPx));
            b->setToolTip(e.label);
            b->setCursor(Qt::PointingHandCursor);
            b->setFocusPolicy(Qt::NoFocus);
            QObject::connect(b, &QToolButton::clicked, popup, [popup, edit, e] {
                insert(edit, e);
                popup->close();
            });
            grid->addWidget(b, i / kColumns, i % kColumns);
        }
        popup->adjustSize();
        // below the button, or above it near the bottom of the screen
        QPoint at = button->mapToGlobal(QPoint(0, button->height() + 4));
        QScreen *where = QGuiApplication::screenAt(button->mapToGlobal(button->rect().center())); // Qt 5.10+
        const QRect screen = (where ? where : QGuiApplication::primaryScreen())->availableGeometry();
        if (at.y() + popup->height() > screen.bottom())
            at.setY(button->mapToGlobal(QPoint(0, 0)).y() - popup->height() - 4);
        at.setX(qBound(screen.left(), at.x(), screen.right() - popup->width()));
        popup->move(at);
        popup->show();
    });
    return button;
}

} // namespace Emoji
