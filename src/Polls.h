#pragma once

#include <functional>
#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QObject>
#include <QPair>
#include <QPoint>
#include <QPointer>
#include <QSet>
#include <QStringList>

class Discovery;
class PeerLink;
namespace Ux { class CardDialog; }

// "问大家": a question with 2-4 answers, asked of several computers at once.
//
// The computer that asks sends a clone of its pet to each of them ("poll-ask" with the poll and
// the pet's looks); its own pet asks here. The poll is JSON:
//   id, question, options[], fromId, fromName,
//   ask[]    - the computers asked (this one first),
//   names{}  - id -> computer name,
//   votes[]  - (in results) {id, name, choice}: >= 0 an option, -1 passed, -2 no answer.
// Each clone waits a while for an answer and fades away; the question card stays open, and
// every answer goes straight to the computer that asked ("poll-vote"). That computer shows
// the results once everyone answered or the time is up; later answers update them.
class Polls : public QObject
{
    Q_OBJECT
public:
    Polls(PeerLink *link, Discovery *discovery, QObject *parent = nullptr);

    using SavedLists = QList<QPair<QString, QStringList>>; // (list name, member ids)
    void setSavedLists(std::function<SavedLists()> lists) { m_lists = std::move(lists); } // "常用名单"
    void setSelf(const QString &id, const QString &name)
    {
        m_selfId = id;
        m_selfName = name;
    }

    // the own pet's looks, for the clones: {petName, petColor, pack{id, hash, name}}
    void setPetInfo(std::function<QJsonObject()> info) { m_petInfo = std::move(info); }
    void setWaitSeconds(int seconds) { m_waitSeconds = qMax(3, seconds); } // how long clones wait

    QJsonObject compose(); // the "问大家" dialog; empty if cancelled
    QJsonObject make(const QString &question, const QStringList &options, const QStringList &peerIds);
    void start(const QJsonObject &poll); // send the clones; results come back here

    void ask(const QJsonObject &poll, const QPoint &near); // question card next to the pet
    void vote(const QJsonObject &poll, int choice);         // this computer's answer, to whoever asked

    bool handles(const QString &type) const { return type == "poll-vote" || type == "poll-ask"; }
    QJsonObject handle(const QJsonObject &message, const QString &senderId);

    void setAutoAnswer(int choice, int delayMs); // tests: answer every question card
    QList<QWidget *> previewDialogs();           // samples for --render-ui (not shown)

    static QString describe(const QJsonObject &poll, int choice); // option text, "不参与", "没回答"

signals:
    void answered(const QJsonObject &poll, int choice);
    void notify(const QString &text);
    void askHere(const QJsonObject &poll);                          // the own pet should ask here
    void sentClones(int count);                                     // the own pet split up
    void cloneArrives(const QJsonObject &offer, const QString &ownerId); // a clone asks here

private:
    Ux::CardDialog *buildCompose(const QList<QPair<QString, QString>> &peers); // (id, name)
    std::function<SavedLists()> m_lists;
    Ux::CardDialog *buildAsk(const QJsonObject &poll);
    Ux::CardDialog *buildResults(const QJsonObject &poll, const QString &note);
    void present(QWidget *w, bool toast);
    void applyVote(const QString &pollId, const QString &voterId, const QString &name, int choice);
    void finish(const QString &pollId);
    void showResults(const QJsonObject &poll);
    struct Active
    {
        QJsonObject poll;
        QHash<QString, int> votes; // id -> choice; -3 still waiting
    };
    QHash<QString, Active> m_active; // asked here, results not shown yet
    std::function<QJsonObject()> m_petInfo;
    int m_waitSeconds = 45;

    PeerLink *m_link;
    Discovery *m_discovery;
    QString m_selfId, m_selfName;
    QSet<QString> m_mine;                    // polls started here (late votes are accepted for these)
    QHash<QString, QJsonObject> m_finished;  // results already shown, by poll id
    QHash<QString, QPointer<Ux::CardDialog>> m_resultCards;
    int m_autoAnswer = -3; // -3: off
    int m_autoDelayMs = 1000;
    QList<QWidget *> *m_collect = nullptr;
};
