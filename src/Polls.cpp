#include "Polls.h"
#include "Discovery.h"
#include "PeerLink.h"
#include "Ux.h"

#include <QCheckBox>
#include <QDebug>
#include <QGridLayout>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPushButton>
#include <QScreen>
#include <QTimer>
#include <QUuid>
#include <QVBoxLayout>

namespace {

// A thin bar: how many chose this answer, relative to the most chosen one.
class VoteBar : public QWidget
{
public:
    VoteBar(double fraction, bool lead) : m_fraction(fraction), m_lead(lead)
    {
        setMinimumWidth(80);
        setFixedHeight(14);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        const Ux::Tokens &t = Ux::tokens();
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(Qt::NoPen);
        const QRectF track(0, height() / 2.0 - 3, width(), 6);
        p.setBrush(t.line);
        p.drawRoundedRect(track, 3, 3);
        if (m_fraction > 0) {
            p.setBrush(m_lead ? t.accent : t.text3);
            p.drawRoundedRect(QRectF(track.left(), track.top(), qMax(6.0, track.width() * m_fraction), 6), 3, 3);
        }
    }

private:
    double m_fraction;
    bool m_lead;
};

struct Template
{
    const char *chip;
    const char *question;
    QStringList options;
};

QList<Template> templates()
{
    return {
        {"午饭吃什么", "今天中午吃什么？",
         {QStringLiteral("米饭"), QStringLiteral("面条"), QStringLiteral("麻辣烫"), QStringLiteral("随便")}},
        {"几点出发", "几点出发？", {QStringLiteral("11:30"), QStringLiteral("11:45"), QStringLiteral("12:00")}},
        {"下午茶", "下午茶喝什么？", {QStringLiteral("奶茶"), QStringLiteral("咖啡"), QStringLiteral("不喝了")}},
    };
}

} // namespace

Polls::Polls(PeerLink *link, Discovery *discovery, QObject *parent)
    : QObject(parent)
    , m_link(link)
    , m_discovery(discovery)
{
}

QString Polls::describe(const QJsonObject &poll, int choice)
{
    const QJsonArray options = poll.value("options").toArray();
    if (choice >= 0 && choice < options.size())
        return options.at(choice).toString();
    return choice == -1 ? QStringLiteral("不参与") : QStringLiteral("没回答");
}

void Polls::present(QWidget *w, bool toast)
{
    if (m_collect) {
        m_collect->append(w);
        return;
    }
    auto *card = static_cast<Ux::CardDialog *>(w);
    if (toast) {
        Ux::showToast(card);
        return;
    }
    card->show();
    card->raise();
}

// ---------------------------------------------------------------------------
// Asking

QJsonObject Polls::make(const QString &question, const QStringList &options, const QStringList &peerIds)
{
    QJsonArray ask{m_selfId};
    QJsonObject names{{m_selfId, m_selfName}};
    for (const QString &id : peerIds) {
        PeerInfo peer;
        if (id == m_selfId || !m_discovery->find(id, &peer))
            continue;
        ask.append(id);
        names.insert(id, peer.name);
    }
    const QString id = QUuid::createUuid().toString().mid(1, 8);
    m_mine.insert(id);
    return {{"id", id},
            {"question", question.left(60)},
            {"options", QJsonArray::fromStringList(options.mid(0, 4))},
            {"fromId", m_selfId},
            {"fromName", m_selfName},
            {"ask", ask},
            {"names", names}};
}

void Polls::start(const QJsonObject &poll)
{
    const QString id = poll.value("id").toString();
    Active a;
    a.poll = poll;
    const QJsonObject names = poll.value("names").toObject();
    const QJsonObject info = m_petInfo ? m_petInfo() : QJsonObject();
    int clones = 0;
    for (const QJsonValue &v : poll.value("ask").toArray()) {
        const QString peerId = v.toString();
        a.votes.insert(peerId, -3);
        if (peerId == m_selfId)
            continue;
        PeerInfo peer;
        if (!m_discovery->find(peerId, &peer)) {
            a.votes.insert(peerId, -2); // gone offline meanwhile
            continue;
        }
        ++clones;
        QJsonObject msg = info;
        msg.insert("type", "poll-ask");
        msg.insert("poll", poll);
        const QString name = names.value(peerId).toString();
        m_link->request(peer.hostPort(), peerId, msg, 5000, [this, id, peerId, name](bool ok, const QJsonObject &r) {
            if (ok && r.value("type").toString() == "ok") {
                qInfo().noquote() << "poll: a clone went to" << name;
                return;
            }
            qInfo().noquote() << "poll: could not ask" << name;
            applyVote(id, peerId, name, -2);
        });
    }
    m_active.insert(id, a);
    m_mine.insert(id);
    qInfo().noquote() << "poll: asking" << clones << "computers by clone";
    emit sentClones(clones);
    emit askHere(poll);
    // clones walk in (maybe after others in the queue) and wait m_waitSeconds; then the results
    QTimer::singleShot((m_waitSeconds + 25) * 1000, this, [this, id] { finish(id); });
}

QJsonObject Polls::compose()
{
    const QList<PeerInfo> peers = m_discovery->peers();
    if (peers.isEmpty()) {
        Ux::message(QStringLiteral("组里没有在线的电脑"), QStringLiteral("先加入一个小组，并确认组里别的电脑开着 lanpet。"));
        return {};
    }
    QList<QPair<QString, QString>> list;
    for (const PeerInfo &peer : peers)
        list << qMakePair(peer.id, peer.name);
    Ux::CardDialog *d = buildCompose(list);
    d->findChild<QLineEdit *>("question")->setFocus();
    const bool ok = d->exec() == QDialog::Accepted;
    QStringList ids, options;
    for (QCheckBox *b : d->findChildren<QCheckBox *>())
        if (b->isChecked())
            ids << b->property("peerId").toString();
    for (int i = 0; i < 4; ++i) {
        const QString text = d->findChild<QLineEdit *>(QStringLiteral("option%1").arg(i))->text().trimmed();
        if (!text.isEmpty())
            options << text;
    }
    const QString question = d->findChild<QLineEdit *>("question")->text().trimmed();
    delete d;
    if (!ok)
        return {};
    const QJsonObject poll = make(question, options, ids);
    qInfo().noquote() << "poll: started" << poll.value("id").toString() << "asking"
                      << poll.value("route").toArray().size() << "computers";
    return poll;
}

Ux::CardDialog *Polls::buildCompose(const QList<QPair<QString, QString>> &peers)
{
    QString pet = m_petInfo ? m_petInfo().value("petName").toString() : QString();
    if (pet.isEmpty())
        pet = QStringLiteral("宠物");
    auto *dialog = new Ux::CardDialog(QStringLiteral("问大家"), QStringLiteral("%1的分身同时去问每台电脑，结果汇总回来").arg(pet));
    Ux::CardDialog &d = *dialog;

    auto *chips = new QHBoxLayout;
    chips->setSpacing(6);
    d.body()->addLayout(chips);
    auto *question = new QLineEdit;
    question->setObjectName("question");
    question->setMaxLength(60);
    question->setPlaceholderText(QStringLiteral("想问什么？比如：今天中午吃什么"));
    d.body()->addWidget(question);
    auto *grid = new QGridLayout;
    grid->setHorizontalSpacing(8);
    grid->setVerticalSpacing(8);
    QList<QLineEdit *> options;
    for (int i = 0; i < 4; ++i) {
        auto *e = new QLineEdit;
        e->setMaxLength(20);
        e->setPlaceholderText(i < 2 ? QStringLiteral("选项 %1").arg(i + 1) : QStringLiteral("选项 %1（可不填）").arg(i + 1));
        e->setObjectName(QStringLiteral("option%1").arg(i));
        grid->addWidget(e, i / 2, i % 2);
        options << e;
    }
    d.body()->addLayout(grid);
    for (const Template &t : templates()) {
        auto *chip = new QPushButton(QString::fromUtf8(t.chip));
        chip->setProperty("role", "chip");
        chip->setFocusPolicy(Qt::NoFocus);
        chips->addWidget(chip);
        const QString q = QString::fromUtf8(t.question);
        const QStringList opts = t.options;
        connect(chip, &QPushButton::clicked, &d, [question, options, q, opts] {
            question->setText(q);
            for (int i = 0; i < options.size(); ++i)
                options[i]->setText(opts.value(i));
        });
    }
    chips->addStretch();

    auto *who = new QLabel(QStringLiteral("问谁"));
    who->setObjectName("hint");
    d.body()->addWidget(who);
    QList<QCheckBox *> boxes;
    const int listRowAt = d.body()->count();
    for (const auto &peer : peers) { // (id, name)
        auto *box = new QCheckBox(peer.second);
        box->setChecked(true);
        box->setProperty("peerId", peer.first);
        d.body()->addWidget(box);
        boxes << box;
    }
    const SavedLists saved = m_lists ? m_lists() : SavedLists();
    if (!saved.isEmpty()) { // one click selects just the computers on a saved list ("常用名单")
        auto *row = new QHBoxLayout;
        row->setSpacing(6);
        auto *all = new QPushButton(QStringLiteral("全部"));
        all->setProperty("role", "chip");
        all->setFocusPolicy(Qt::NoFocus);
        row->addWidget(all);
        connect(all, &QPushButton::clicked, &d, [boxes] {
            for (QCheckBox *b : boxes)
                b->setChecked(true);
        });
        for (const auto &list : saved) {
            auto *chip = new QPushButton(list.first);
            chip->setProperty("role", "chip");
            chip->setFocusPolicy(Qt::NoFocus);
            row->addWidget(chip);
            const QStringList ids = list.second;
            connect(chip, &QPushButton::clicked, &d, [boxes, ids] {
                for (QCheckBox *b : boxes)
                    b->setChecked(ids.contains(b->property("peerId").toString()));
            });
        }
        row->addStretch();
        d.body()->insertLayout(listRowAt, row);
    }
    auto *hint = new QLabel(QStringLiteral("分身在每台电脑等一会儿，没来得及选的，之后选了也会送到。"));
    hint->setObjectName("hint");
    hint->setWordWrap(true);
    d.body()->addWidget(hint);

    QPushButton *cancel = d.addButton(QStringLiteral("取消"), Ux::CardDialog::Role::Secondary);
    QPushButton *ok = d.addButton(QStringLiteral("交给%1").arg(pet), Ux::CardDialog::Role::Primary);
    auto filled = [options] {
        QStringList out;
        for (QLineEdit *e : options)
            if (!e->text().trimmed().isEmpty())
                out << e->text().trimmed();
        return out;
    };
    auto validate = [=] {
        bool anyone = false;
        for (QCheckBox *b : boxes)
            anyone = anyone || b->isChecked();
        ok->setEnabled(!question->text().trimmed().isEmpty() && filled().size() >= 2 && anyone);
    };
    connect(question, &QLineEdit::textChanged, &d, validate);
    for (QLineEdit *e : options)
        connect(e, &QLineEdit::textChanged, &d, validate);
    for (QCheckBox *b : boxes)
        connect(b, &QCheckBox::toggled, &d, validate);
    validate();
    connect(cancel, &QPushButton::clicked, &d, &QDialog::reject);
    connect(ok, &QPushButton::clicked, &d, &QDialog::accept);
    return dialog;
}

Ux::CardDialog *Polls::buildAsk(const QJsonObject &poll)
{
    Ux::CardDialog *d = Ux::toast(QStringLiteral("「%1」问大家").arg(poll.value("fromName").toString()));
    auto *q = new QLabel(poll.value("question").toString());
    q->setObjectName("big");
    q->setWordWrap(true);
    d->body()->addWidget(q);
    const QJsonArray options = poll.value("options").toArray();
    for (int i = 0; i < options.size(); ++i) {
        auto *b = new QPushButton(QStringLiteral("%1   %2").arg(i + 1).arg(options.at(i).toString()));
        b->setProperty("role", "option");
        d->body()->addWidget(b);
        connect(b, &QPushButton::clicked, d, [this, d, poll, i] {
            emit answered(poll, i);
            d->close();
        });
    }
    auto *hint = new QLabel(QStringLiteral("分身等你一会儿；它走了以后再选，也会送到。"));
    hint->setObjectName("hint");
    hint->setWordWrap(true);
    d->body()->addWidget(hint);
    QPushButton *pass = d->addButton(QStringLiteral("不参与"), Ux::CardDialog::Role::Secondary);
    connect(pass, &QPushButton::clicked, d, [this, d, poll] {
        emit answered(poll, -1);
        d->close();
    });
    return d;
}

void Polls::ask(const QJsonObject &poll, const QPoint &near)
{
    Ux::CardDialog *d = buildAsk(poll);
    d->adjustSize();
    d->fitHeight();
    QScreen *screen = QGuiApplication::screenAt(near);
    const QRect area = (screen ? screen : QGuiApplication::primaryScreen())->availableGeometry();
    QPoint at(near.x() - d->width() / 2, near.y() - d->height());
    at.setX(qBound(area.left(), at.x(), area.right() - d->width()));
    at.setY(qBound(area.top(), at.y(), area.bottom() - d->height()));
    d->move(at);
    present(d, false);
    qInfo().noquote() << "poll: question card shown";
    if (m_autoAnswer != -3 && !m_collect) { // tests
        const int choice = m_autoAnswer;
        QPointer<Ux::CardDialog> guard(d);
        QTimer::singleShot(m_autoDelayMs, this, [this, guard, poll, choice] {
            if (!guard)
                return;
            emit answered(poll, choice);
            guard->close();
        });
    }
}

void Polls::setAutoAnswer(int choice, int delayMs)
{
    m_autoAnswer = choice;
    m_autoDelayMs = delayMs;
}

// ---------------------------------------------------------------------------
// Results

Ux::CardDialog *Polls::buildResults(const QJsonObject &poll, const QString &note)
{
    Ux::CardDialog *t = Ux::toast(QStringLiteral("大家的回答"), poll.value("question").toString());
    if (!note.isEmpty()) {
        auto *n = new QLabel(note);
        n->setObjectName("hint");
        n->setWordWrap(true);
        t->body()->addWidget(n);
    }
    const QJsonArray options = poll.value("options").toArray();
    const QJsonArray votes = poll.value("votes").toArray();
    QVector<QStringList> who(options.size());
    QStringList passed, silent;
    for (const QJsonValue &v : votes) {
        const QJsonObject o = v.toObject();
        const int c = o.value("choice").toInt(-2);
        const QString name = o.value("name").toString();
        if (c >= 0 && c < options.size())
            who[c] << name;
        else if (c == -1)
            passed << name;
        else
            silent << name;
    }
    int most = 0;
    for (const QStringList &names : qAsConst(who))
        most = qMax(most, names.size());

    auto *grid = new QGridLayout;
    grid->setHorizontalSpacing(10);
    grid->setVerticalSpacing(2);
    grid->setColumnStretch(1, 1);
    int row = 0;
    for (int i = 0; i < options.size(); ++i) {
        const int n = who[i].size();
        const bool lead = n > 0 && n == most;
        auto *label = new QLabel(options.at(i).toString());
        if (lead)
            label->setStyleSheet("font-weight: 600;");
        grid->addWidget(label, row, 0);
        grid->addWidget(new VoteBar(most > 0 ? double(n) / most : 0, lead), row, 1);
        auto *count = new QLabel(QString::number(n));
        count->setObjectName("mono");
        count->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        grid->addWidget(count, row, 2);
        ++row;
        if (n > 0) {
            auto *names = new QLabel(who[i].join(QStringLiteral("、")));
            names->setObjectName("hint");
            names->setWordWrap(true);
            grid->addWidget(names, row, 1, 1, 2);
            ++row;
        }
        grid->setRowMinimumHeight(row, 6);
        ++row;
    }
    t->body()->addLayout(grid);
    QStringList extra;
    if (!silent.isEmpty())
        extra << QStringLiteral("没回答：%1").arg(silent.join(QStringLiteral("、")));
    if (!passed.isEmpty())
        extra << QStringLiteral("不参与：%1").arg(passed.join(QStringLiteral("、")));
    if (!extra.isEmpty()) {
        auto *e = new QLabel(extra.join('\n'));
        e->setObjectName("hint");
        e->setWordWrap(true);
        t->body()->addWidget(e);
    }
    QPushButton *ok = t->addButton(QStringLiteral("好的"), Ux::CardDialog::Role::Primary);
    connect(ok, &QPushButton::clicked, t, &QDialog::close);
    return t;
}

void Polls::finish(const QString &pollId)
{
    if (!m_active.contains(pollId))
        return;
    const Active a = m_active.take(pollId);
    QJsonObject poll = a.poll;
    const QJsonObject names = poll.value("names").toObject();
    QJsonArray votes;
    int answered = 0;
    for (const QJsonValue &v : poll.value("ask").toArray()) {
        const QString id = v.toString();
        const int choice = a.votes.value(id, -2);
        votes.append(QJsonObject{{"id", id}, {"name", names.value(id).toString()}, {"choice", choice < -2 ? -2 : choice}});
        answered += choice >= 0;
    }
    poll.insert("votes", votes);
    qInfo().noquote() << "poll: finished," << answered << "answers";
    showResults(poll);
}

void Polls::showResults(const QJsonObject &poll)
{
    const QString id = poll.value("id").toString();
    m_finished.insert(id, poll);
    int answered = 0;
    const QJsonArray votes = poll.value("votes").toArray();
    for (const QJsonValue &v : votes)
        answered += v.toObject().value("choice").toInt(-2) >= 0;
    qInfo().noquote() << "poll: results shown," << answered << "of" << votes.size() << "answered";
    Ux::CardDialog *card = buildResults(poll, QString());
    m_resultCards.insert(id, card);
    present(card, true);
}

void Polls::applyVote(const QString &pollId, const QString &voterId, const QString &name, int choice)
{
    auto active = m_active.find(pollId);
    if (active != m_active.end()) { // still collecting
        if (!active->votes.contains(voterId))
            return;
        if (choice >= -1 || active->votes.value(voterId) == -3)
            active->votes.insert(voterId, choice);
        qInfo().noquote() << "poll: vote from" << name << ":" << choice;
        bool waiting = false;
        for (int c : qAsConst(active->votes))
            waiting = waiting || c == -3;
        if (!waiting)
            finish(pollId);
        return;
    }
    if (!m_finished.contains(pollId) || choice < -1)
        return;
    qInfo().noquote() << "poll: late vote from" << name << ":" << choice;
    QJsonObject poll = m_finished.value(pollId);
    QJsonArray votes = poll.value("votes").toArray();
    for (int i = 0; i < votes.size(); ++i)
        if (votes.at(i).toObject().value("id").toString() == voterId)
            votes.removeAt(i--);
    votes.append(QJsonObject{{"id", voterId}, {"name", name}, {"choice", choice}});
    poll.insert("votes", votes);
    m_finished.insert(pollId, poll);
    if (QPointer<Ux::CardDialog> old = m_resultCards.value(pollId))
        old->close();
    Ux::CardDialog *card = buildResults(poll, QStringLiteral("「%1」后来选了：%2").arg(name, describe(poll, choice)));
    m_resultCards.insert(pollId, card);
    present(card, true);
}

void Polls::vote(const QJsonObject &poll, int choice)
{
    const QString id = poll.value("id").toString();
    const QString fromId = poll.value("fromId").toString();
    if (fromId == m_selfId) {
        applyVote(id, m_selfId, m_selfName, choice);
        return;
    }
    PeerInfo peer;
    if (!m_discovery->find(fromId, &peer)) {
        emit notify(QStringLiteral("「%1」现在不在线，你的选择没送到。").arg(poll.value("fromName").toString()));
        return;
    }
    const QJsonObject msg{{"type", "poll-vote"}, {"id", id}, {"choice", choice}, {"name", m_selfName}};
    const QString name = peer.name;
    m_link->request(peer.hostPort(), fromId, msg, 5000, [this, name](bool ok, const QJsonObject &r) {
        if (!ok || r.value("type").toString() != "ok")
            emit notify(QStringLiteral("没能告诉「%1」（%2）").arg(name, ok ? r.value("reason").toString() : QStringLiteral("没有应答")));
    });
    qInfo().noquote() << "poll: sent a vote to" << name;
}

QJsonObject Polls::handle(const QJsonObject &message, const QString &senderId)
{
    const QString type = message.value("type").toString();
    if (type == "poll-ask") { // a clone of the asking computer's pet brings the question
        const QJsonObject poll = message.value("poll").toObject();
        const int n = poll.value("options").toArray().size();
        if (poll.value("id").toString().isEmpty() || n < 2 || n > 4 || poll.value("fromId").toString() != senderId)
            return {{"type", "reject"}, {"reason", "bad question"}};
        QJsonObject offer{
            {"from", poll.value("fromName").toString()},
            {"ownerId", senderId},
            {"ownerName", poll.value("fromName").toString()},
            {"purpose", "errand"},
            {"petName", message.value("petName").toString()},
            {"petColor", message.value("petColor").toString()},
            {"pack", message.value("pack").toObject()},
            {"poll", poll},
        };
        QTimer::singleShot(0, this, [this, offer, senderId] { emit cloneArrives(offer, senderId); });
        return {{"type", "ok"}};
    }
    if (type != "poll-vote")
        return {{"type", "error"}, {"reason", "unknown type"}};
    const QString id = message.value("id").toString();
    if (!m_mine.contains(id))
        return {{"type", "reject"}, {"reason", QStringLiteral("这个问题已经过期了")}};
    PeerInfo peer;
    const QString name = m_discovery->find(senderId, &peer) ? peer.name : message.value("name").toString().left(40);
    const int choice = qBound(-1, message.value("choice").toInt(-1), 3);
    QTimer::singleShot(0, this, [this, id, senderId, name, choice] { applyVote(id, senderId, name, choice); });
    return {{"type", "ok"}};
}

// ---------------------------------------------------------------------------

QList<QWidget *> Polls::previewDialogs()
{
    QList<QWidget *> out;
    m_collect = &out;
    QJsonObject poll{{"id", "preview"},
                     {"question", QStringLiteral("今天中午吃什么？")},
                     {"options", QJsonArray{QStringLiteral("米饭"), QStringLiteral("面条"), QStringLiteral("麻辣烫"), QStringLiteral("随便")}},
                     {"fromName", QStringLiteral("书房电脑")}};
    Ux::CardDialog *compose = buildCompose({qMakePair(QStringLiteral("a"), QStringLiteral("书房电脑")),
                                            qMakePair(QStringLiteral("b"), QStringLiteral("UOS 笔记本")),
                                            qMakePair(QStringLiteral("c"), QStringLiteral("前台"))});
    compose->findChild<QLineEdit *>("question")->setText(QStringLiteral("今天中午吃什么？"));
    const QStringList sample{QStringLiteral("米饭"), QStringLiteral("面条"), QStringLiteral("麻辣烫")};
    for (int i = 0; i < sample.size(); ++i)
        compose->findChild<QLineEdit *>(QStringLiteral("option%1").arg(i))->setText(sample.at(i));
    out << compose;
    out << buildAsk(poll);
    poll.insert("votes", QJsonArray{
        QJsonObject{{"name", QStringLiteral("书房电脑")}, {"choice", 2}},
        QJsonObject{{"name", QStringLiteral("客厅电脑")}, {"choice", 0}},
        QJsonObject{{"name", QStringLiteral("UOS 笔记本")}, {"choice", 2}},
        QJsonObject{{"name", QStringLiteral("前台")}, {"choice", 1}},
        QJsonObject{{"name", QStringLiteral("打印机旁")}, {"choice", -2}},
    });
    out << buildResults(poll, QString());
    m_collect = nullptr;
    return out;
}
