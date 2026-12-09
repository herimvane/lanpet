#pragma once

#include <QList>
#include <QString>

class QLabel;
class QTextEdit;
class QWidget;

// Chat emoji: a message carries "[label]" (e.g. "[收到]"), which this version shows as the
// picture and older versions as the plain text. The set is in assets/emoji (emoji.json + PNGs),
// compiled in as :/emoji.
namespace Emoji {

struct Entry
{
    QString id;    // file name, e.g. "got-it"
    QString label; // what goes into the message, e.g. "收到"
};

const QList<Entry> &all();
QString path(const QString &id); // ":/emoji/got-it.png"

// The message as rich text: escaped, line breaks kept, known "[label]"s as pictures `px` high.
QString toHtml(const QString &text, int px);
// A word-wrapped label showing a message with its emoji.
QLabel *messageLabel(const QString &text, int px = 26);

// Writing: a rich text box whose emoji are pictures, read back as "[label]".
void prepare(QTextEdit *edit);           // plain-text pasting, sizes
QString text(const QTextEdit *edit);     // the message, emoji as "[label]"
void insert(QTextEdit *edit, const Entry &emoji);
QWidget *pickerButton(QTextEdit *edit);  // a small button that opens the emoji grid

} // namespace Emoji
