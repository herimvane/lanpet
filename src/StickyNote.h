#pragma once

#include <QDateTime>
#include <QHash>
#include <QObject>
#include <QPoint>
#include <QWidget>

class QLabel;
class QSettings;

// A note the kitten "sticks" on the screen: a small paper card that stays until the user
// closes it. It can be dragged around and has a Reply button.
class StickyNote : public QWidget
{
    Q_OBJECT
public:
    StickyNote(const QString &fromName, const QString &text, const QDateTime &time, bool canReply,
               QWidget *parent = nullptr);

    void popIn();     // fade in and settle
    void tearOff();   // fade out, then emit closed()

signals:
    void closed();
    void replyClicked();
    void moved(const QPoint &topLeft);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    QPoint m_dragOffset;
    bool m_dragging = false;
    qreal m_tapeAngle;
};

// Keeps every note on screen, saves them so they survive a restart, and places new ones
// near the kitten without covering each other.
class NoteBoard : public QObject
{
    Q_OBJECT
public:
    explicit NoteBoard(QSettings *settings, QObject *parent = nullptr);

    void restore();
    // `key`: a broadcast's id; closing that note counts as "read" (keyClosed)
    void add(const QString &fromId, const QString &fromName, const QString &text, const QPoint &near,
             const QString &key = QString());
    int count() const { return m_notes.size(); }

signals:
    void replyRequested(const QString &peerId, const QString &peerName);
    void keyClosed(const QString &key);

private:
    struct Note
    {
        QString id, fromId, fromName, text, key;
        QDateTime time;
        QPoint pos;
    };
    void show(const Note &note, bool animate);
    void save();

    QSettings *m_settings;
    QList<Note> m_notes;
    QHash<QString, StickyNote *> m_windows;
};
