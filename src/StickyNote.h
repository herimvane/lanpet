#pragma once

#include <QDateTime>
#include <QHash>
#include <QJsonObject>
#include <QObject>
#include <QPoint>
#include <QWidget>

class QLabel;
class QSettings;

// A note the kitten "sticks" on the screen: a small paper card that stays until the user
// closes it. It can be dragged around and has a Reply button. A screenshot note ("照片纸条")
// shows the picture above its text; a click opens it full size.
class StickyNote : public QWidget
{
    Q_OBJECT
public:
    StickyNote(const QString &fromName, const QString &text, const QDateTime &time, bool canReply,
               const QString &photoPath = QString(), QWidget *parent = nullptr);

    void popIn();     // fade in and settle
    void tearOff();   // fade out, then emit closed()

signals:
    void closed();
    void replyClicked();
    void photoReplyClicked(); // "在图上回复" (screenshot notes)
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
    // A screenshot (as on the wire, see Snapshot); the picture is kept in a folder next to the
    // settings until its note is torn off. False if it is not a picture after all.
    bool addPhoto(const QString &fromId, const QString &fromName, const QString &caption, const QJsonObject &photo,
                  const QPoint &near);
    int count() const { return m_notes.size(); }

signals:
    void replyRequested(const QString &peerId, const QString &peerName);
    void photoReplyRequested(const QString &peerId, const QString &peerName, const QString &photoPath);
    void keyClosed(const QString &key);

private:
    struct Note
    {
        QString id, fromId, fromName, text, key;
        QString photo; // file of a screenshot note
        QDateTime time;
        QPoint pos;
    };
    void place(Note &note, const QPoint &near); // stick it on and show it
    void show(const Note &note, bool animate);
    QString photoDir() const;
    void dropUnusedPhotos();
    void save();

    QSettings *m_settings;
    QList<Note> m_notes;
    QHash<QString, StickyNote *> m_windows;
};
