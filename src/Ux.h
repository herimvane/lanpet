#pragma once

#include <QColor>
#include <QDialog>
#include <QFont>
#include <QIcon>
#include <QList>
#include <QPixmap>
#include <QString>

#include <functional>

class QHBoxLayout;
class QLabel;
class QMenu;
class QPushButton;
class QVBoxLayout;

// lanpet's dialogs, toasts and menus: a quiet, neutral desktop look (Geist + system CJK font,
// grey scale with one orange accent, light and dark following the system). The kitten itself,
// its speech bubbles and the sticky notes keep their own playful style and don't use this.
namespace Ux {

// Semantic colours of the current theme.
struct Tokens
{
    bool dark = false;
    QColor bg;          // dialogs, toasts, menus
    QColor field;       // inputs
    QColor text;        // primary text
    QColor text2;       // secondary text
    QColor text3;       // placeholders, counters, disabled
    QColor line;        // hairlines, panel borders
    QColor lineStrong;  // input and secondary button borders
    QColor hover;       // row / button hover
    QColor pressed;
    QColor accent;      // the one accent: primary button, selection, focus
    QColor accentHover;
    QColor accentPressed;
    QColor onAccent;    // text on the accent
    QColor accentSoft;  // selected rows, text selection
    QColor danger;
    QColor dangerHover;
    QColor link;
};

void applyTheme();          // fonts, palette, app-wide stylesheet; follows the system's light/dark
const Tokens &tokens();
void setDarkOverride(int dark); // -1 follow the system, 0 light, 1 dark (previews, tests)
QFont monoFont(int pixelSize, int weight = QFont::Normal); // Geist Mono: digits line up

void setMascot(const QPixmap &frame);   // a sprite frame; cropped to the kitten
QPixmap mascot(int size);               // round kitten avatar (only the kitten's own places use it)

enum class Icon { Note, File, Summon, Spawn, Layout, Rename, Pair, Unpair, Quit, Folder, Warning, Bell, Clip, Clock, Close, Swap, Poll, Broadcast, Camera };
QIcon icon(Icon which);
QString dialogStyleSheet(); // what the dialogs use (buttons by role, inputs): for panels outside them
void styleMenu(QMenu *menu);            // rounded corners (the stylesheet draws the rest)

// A frameless dialog: title (+ one optional line of secondary text), a body, and a row of
// buttons at the bottom right. Enter presses the primary button, Esc closes.
class CardDialog : public QDialog
{
    Q_OBJECT
public:
    enum class Role { Primary, Secondary, Danger };

    explicit CardDialog(const QString &title, const QString &subtitle = QString(), QWidget *parent = nullptr);

    QVBoxLayout *body() const { return m_body; }
    QPushButton *addButton(const QString &text, Role role); // add secondary first, primary last
    void setSubtitle(const QString &text);
    void setLeadingIcon(Icon which);     // small status icon before the title (errors)
    void setFooter(QWidget *widget);     // left end of the button row (counters, hints)
    void setCentered(bool centered) { m_centered = centered; } // false for toasts
    void restyle();                      // after a light/dark switch
    void fitHeight();                    // height for the current width (wrapped text)

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void showEvent(QShowEvent *event) override;

private:
    QVBoxLayout *m_body = nullptr;
    QHBoxLayout *m_buttons = nullptr;
    QLabel *m_subtitle = nullptr;
    QLabel *m_leading = nullptr;
    QPoint m_dragOffset;
    bool m_dragging = false;
    bool m_centered = true;
};

// Toasts: dialogs that slide in at the bottom-right corner, stack, and don't take focus.
CardDialog *toast(const QString &title, const QString &subtitle = QString());
void showToast(CardDialog *toast, int autoCloseMs = 0);
// A one-line toast with an "撤销" button; `undo` runs if it is clicked within `ms`.
void showUndoToast(const QString &text, const std::function<void()> &undo, int ms = 6000);

struct Choice
{
    QString title;
    QString detail;
};

// Modal helpers. Empty string / -1 means cancelled.
QString askText(const QString &title, const QString &subtitle, const QString &initial, int maxLength,
                const QString &okText, const QString &placeholder = QString());
QString askLongText(const QString &title, const QString &subtitle, int maxLength, const QString &okText,
                    const QString &placeholder = QString());
int choose(const QString &title, const QString &subtitle, const QList<Choice> &choices);
bool confirm(const QString &title, const QString &text, const QString &okText, bool danger = false);
void message(const QString &title, const QString &text, bool error = false);

// Non-modal: the caller connects QDialog::finished; Accepted means "yes".
CardDialog *pairingDialog(const QString &title, const QString &subtitle, const QString &code);
// A group vote (toast): buttons named "later", "no", "yes".
CardDialog *voteCard(const QString &title, const QString &subtitle);
struct OfferedFile
{
    QString name;
    qint64 size = 0;
};
CardDialog *fileOfferDialog(const QString &from, const QList<OfferedFile> &files, qint64 total,
                            const QString &folder, bool fits);

QString sizeText(qint64 bytes);
QImage renderGallery(); // every dialog and the menu, light and dark, for reviewing the design

} // namespace Ux
