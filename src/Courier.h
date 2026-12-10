#pragma once

#include <QDateTime>
#include <QHash>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QPoint>
#include <QTimer>

class Discovery;
class PeerLink;
class QSettings;

// Instant messages that don't need the kitten to walk anywhere: a quick call ("dinner's
// ready!"), the clipboard (text, link or image) and reminders. They go straight over the
// encrypted PeerLink; the receiver shows a toast, and the kitten reacts if it's there.
class Courier : public QObject
{
    Q_OBJECT
public:
    Courier(PeerLink *link, Discovery *discovery, QSettings *settings, QObject *parent = nullptr);

    void setSelfName(const QString &name) { m_selfName = name; }
    void restore(); // load saved reminders and start checking them

    // senders
    void nudge(const QString &peerId, const QString &text);
    // "请人截图": ask that computer to take a screenshot for us. Nothing is taken there unless
    // its user agrees and picks what to show; then their pet brings it (see Snapshot).
    void askSnapshot(const QString &peerId, const QString &text);
    void sendClipboard(const QString &peerId, bool askFirst = true);
    void sendClip(const QString &peerId, const QJsonObject &clip); // {kind: text|link|image, ...}
    // empty peerId: myself; repeat: "" once, "daily", "weekdays" or "every:N" (minutes)
    void setReminder(const QString &peerId, const QString &text, const QDateTime &when,
                     const QString &repeat = QString());
    void openReminderDialog();
    void openReminderList(); // "我的提醒": see and delete them (repeating ones go on until deleted)
    int reminderCount() const { return m_reminders.size(); }

    // the own pet brings a due reminder (see bringReminder): it has come, the card goes next to it
    void petArrived(const QString &token, const QPoint &near);
    bool reminderWaiting(const QString &token) const; // not shown yet

    // receiver (types "nudge", "clip", "reminder", "snap-ask")
    QJsonObject handle(const QJsonObject &message, const QString &senderId);

    QList<QWidget *> previewToasts(); // sample toasts (not shown) for --render-ui

signals:
    void petReact(const QString &bubble); // the kitten hops and says this, if it is here
    void bringReminder(const QString &token, const QString &line); // a reminder is due: the pet should come
    void reminderClosed(const QString &token);                     // its card was closed: the pet may go
    void remindersChanged();
    void snapshotAsked(const QString &fromId, const QString &fromName, const QString &text); // they said yes: start 截图
    void notify(const QString &text);

private:
    struct Reminder
    {
        QString id, text, fromName; // fromName empty: set by this computer for itself
        QDateTime when;             // UTC, the next time
        QString repeat;             // "", "daily", "weekdays", "every:N"
    };
    void checkReminders();
    void fire(const Reminder &r);
    void addReminder(const Reminder &r);
    void saveReminders();
    void removeReminder(const QString &id);
    void showReminderCard(const Reminder &r, const QPoint &near, const QString &token = QString());
    QString peerName(const QString &id) const;

    void present(QWidget *toast, int autoCloseMs = 0);
    void showNudge(const QString &fromId, const QString &fromName, const QString &text);
    void showSnapAsk(const QString &fromId, const QString &fromName, const QString &text);
    void showClip(const QString &fromName, const QJsonObject &clip);

    PeerLink *m_link;
    Discovery *m_discovery;
    QSettings *m_settings;
    QString m_selfName;
    QList<Reminder> m_reminders;
    QHash<QString, Reminder> m_waiting; // due, the pet is on its way (token -> reminder)
    QTimer m_tick;
    QHash<QString, QList<qint64>> m_recentNudges; // per sender, for rate limiting
    QList<QWidget *> *m_collect = nullptr;         // preview mode: collect instead of showing
};
