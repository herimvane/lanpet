#include "Group.h"
#include "Crypto.h"
#include "Discovery.h"
#include "PeerLink.h"
#include "TestClock.h"
#include "Trust.h"

#include <QDateTime>
#include <QDebug>
#include <QJsonArray>
#include <QJsonDocument>
#include <QPointer>
#include <QSettings>
#include <QUuid>

#include <algorithm>

namespace {
const qint64 kJoinTtlMs = 24LL * 3600 * 1000;
const qint64 kKickTtlMs = 72LL * 3600 * 1000;
const qint64 kRejoinCooldownMs = 24LL * 3600 * 1000;
const qint64 kPendingMs = 3 * 60 * 1000;          // waiting for our application to arrive
const qint64 kFarewellMs = 7LL * 24 * 3600 * 1000; // telling offline members we left
const qint64 kSyncEveryMs = 5000;                  // per peer, when the digests differ
const qint64 kTellRemovedEveryMs = 30000;
const int kMaxRecords = 5000;
const int kTimeoutMs = 5000;

qint64 nowMs() { return QDateTime::currentMSecsSinceEpoch() + TestClock::g_shiftSecs * 1000; }
QString b64(const QByteArray &b) { return QString::fromLatin1(b.toBase64()); }
QByteArray unb64(const QJsonValue &v) { return QByteArray::fromBase64(v.toString().toLatin1()); }
QString newId() { return QUuid::createUuid().toString(QUuid::WithoutBraces); }

QJsonObject memberJson(const Group::Member &m)
{
    return {{"id", m.id}, {"name", m.name}, {"pk", b64(m.key)}, {"spk", b64(m.signKey)}};
}

Group::Member memberFrom(const QJsonObject &o)
{
    return {o.value("id").toString(), o.value("name").toString(), unb64(o.value("pk")), unb64(o.value("spk"))};
}

qint64 ttl(const QString &kind) { return kind == "join" ? kJoinTtlMs : kKickTtlMs; }
} // namespace

Group::Group(Trust *trust, PeerLink *link, Discovery *discovery, QSettings *settings, const QString &selfId,
             QObject *parent)
    : QObject(parent)
    , m_trust(trust)
    , m_link(link)
    , m_discovery(discovery)
    , m_settings(settings)
    , m_selfId(selfId)
{
    load();
    apply();
    connect(&m_syncTimer, &QTimer::timeout, this, &Group::syncTick);
    m_syncTimer.start(2000);
}

// ---------------------------------------------------------------------------
// Records

bool Group::parseRecord(const QJsonObject &w, Record *out)
{
    const QByteArray body = w.value("b").toString().toUtf8();
    const QByteArray sig = unb64(w.value("s"));
    if (body.isEmpty() || body.size() > 4096 || sig.size() != 64)
        return false;
    const QJsonDocument doc = QJsonDocument::fromJson(body);
    if (!doc.isObject())
        return false;
    out->body = body;
    out->sig = sig;
    out->b = doc.object();
    out->id = QString::fromLatin1(Crypto::hash(body, 16).toHex());
    out->at = qint64(out->b.value("at").toDouble());
    return true;
}

QJsonObject Group::wire(const Record &r)
{
    return {{"b", QString::fromUtf8(r.body)}, {"s", b64(r.sig)}};
}

bool Group::verifyRecord(const Record &r, const QByteArray &signKey) const
{
    if (m_verified.value(r.id) == signKey)
        return true;
    if (!Crypto::verify(signKey, r.body, r.sig))
        return false;
    m_verified.insert(r.id, signKey);
    return true;
}

qint64 Group::nextAt() const
{
    // after everything this computer has seen, so replay keeps cause before effect
    qint64 at = nowMs();
    for (const Record &r : m_records)
        at = qMax(at, r.at + 1);
    return at;
}

Group::State Group::replay(const QHash<QString, Record> &records, const QString &gid) const
{
    State s;
    if (gid.isEmpty())
        return s;
    QList<const Record *> list;
    for (const Record &r : records)
        if (r.b.value("gid").toString() == gid)
            list << &r;
    std::sort(list.begin(), list.end(), [](const Record *a, const Record *b) {
        return a->at != b->at ? a->at < b->at : a->id < b->id;
    });
    QStringList ids;
    for (const Record *r : qAsConst(list))
        ids << r->id;
    ids.sort();
    s.digest = ids.isEmpty() ? QString() : QString::fromLatin1(Crypto::hash(ids.join(',').toLatin1(), 8).toHex());

    auto expire = [&s](qint64 at) {
        for (Proposal &p : s.proposals)
            if (p.status == Status::Open && p.created + ttl(p.kind) <= at)
                p.status = Status::Expired;
    };

    for (const Record *r : qAsConst(list)) {
        const qint64 at = r->at;
        expire(at);
        const QString type = r->b.value("t").toString();
        const QString by = r->b.value("by").toString();
        if (type == "found") {
            if (s.founded)
                continue;
            const Member m = memberFrom(r->b.value("m").toObject());
            if (m.id != by || m.key.size() != 32 || m.signKey.size() != 32 || !verifyRecord(*r, m.signKey))
                continue;
            s.founded = true;
            s.name = r->b.value("name").toString().left(20);
            s.members.insert(m.id, m);
            s.keys.insert(m.id, m.key);
            continue;
        }
        if (!s.founded)
            continue;
        const auto author = s.members.constFind(by);
        if (author == s.members.constEnd() || !verifyRecord(*r, author->signKey))
            continue; // only members write, and only their own records

        if (type == "propose") {
            const QString kind = r->b.value("kind").toString();
            Member subject = memberFrom(r->b.value("subject").toObject());
            if (subject.id.isEmpty())
                continue;
            bool duplicate = false;
            for (const Proposal &p : qAsConst(s.proposals))
                duplicate = duplicate || (p.status == Status::Open && p.subject.id == subject.id);
            if (duplicate)
                continue;
            if (kind == "join") {
                if (subject.key.size() != 32 || subject.signKey.size() != 32 || s.members.contains(subject.id))
                    continue;
                if (s.removedAt.contains(subject.id) && at < s.removedAt.value(subject.id) + kRejoinCooldownMs)
                    continue;
                s.keys.insert(subject.id, subject.key);
            } else if (kind == "kick") {
                if (!s.members.contains(subject.id) || subject.id == by)
                    continue;
                subject = s.members.value(subject.id);
            } else {
                continue;
            }
            Proposal p;
            p.pid = r->id;
            p.kind = kind;
            p.subject = subject;
            p.proposer = by;
            p.created = at;
            p.votes.insert(by, true); // proposing is voting yes
            s.proposals.insert(p.pid, p);
        } else if (type == "vote") {
            auto p = s.proposals.find(r->b.value("pid").toString());
            if (p == s.proposals.end() || p->status != Status::Open || p->votes.contains(by)
                || (p->kind == "kick" && p->subject.id == by))
                continue;
            p->votes.insert(by, r->b.value("yes").toBool());
        } else if (type == "leave") {
            s.members.remove(by);
        } else if (type == "rename") {
            const QString name = r->b.value("name").toString().trimmed().left(20);
            if (!name.isEmpty())
                s.name = name;
        } else if (type == "list") {
            const QString lid = r->b.value("lid").toString();
            if (lid.isEmpty())
                continue;
            if (r->b.value("del").toBool()) {
                s.lists.remove(lid);
            } else {
                List l;
                l.lid = lid;
                l.name = r->b.value("name").toString().left(20);
                for (const QJsonValue &v : r->b.value("ids").toArray())
                    l.ids << v.toString();
                s.lists.insert(lid, l);
            }
        }
        evaluate(s, at);
    }
    expire(nowMs());
    evaluate(s, nowMs());
    return s;
}

void Group::evaluate(State &s, qint64 at) const
{
    for (bool again = true; again;) {
        again = false;
        QList<Proposal *> open;
        for (Proposal &p : s.proposals)
            if (p.status == Status::Open)
                open << &p;
        std::sort(open.begin(), open.end(), [](const Proposal *a, const Proposal *b) {
            return a->created != b->created ? a->created < b->created : a->pid < b->pid;
        });
        for (Proposal *p : qAsConst(open)) {
            const bool isMember = s.members.contains(p->subject.id);
            if ((p->kind == "join") == isMember) { // joined or gone some other way
                p->status = Status::Moot;
                continue;
            }
            p->voters = 0;
            p->yes = p->no = 0;
            for (auto m = s.members.constBegin(); m != s.members.constEnd(); ++m) {
                if (p->kind == "kick" && m.key() == p->subject.id)
                    continue;
                ++p->voters;
                if (p->votes.contains(m.key()))
                    ++(p->votes.value(m.key()) ? p->yes : p->no);
            }
            p->needed = p->voters / 2 + 1;
            if (p->voters == 0) {
                p->status = Status::Moot;
            } else if (p->yes * 2 > p->voters) {
                p->status = Status::Passed;
                if (p->kind == "join") {
                    s.members.insert(p->subject.id, p->subject);
                } else {
                    s.members.remove(p->subject.id);
                    s.removedAt.insert(p->subject.id, at);
                }
                again = true; // the number of voters changed for the rest
                break;
            } else if (p->no * 2 >= p->voters) {
                p->status = Status::Failed;
            }
        }
    }
}

QString Group::author(const QJsonObject &body) const
{
    return body.value("by").toString();
}

Group::Record Group::addOwn(QJsonObject body)
{
    if (m_gid.isEmpty())
        return {};
    body.insert("gid", m_gid);
    body.insert("by", m_selfId);
    body.insert("at", double(nextAt()));
    body.insert("n", b64(Crypto::random(6))); // distinct even when the content repeats
    Record r;
    r.body = QJsonDocument(body).toJson(QJsonDocument::Compact);
    r.sig = Crypto::sign(m_trust->signSecret(), r.body);
    r.b = body;
    r.id = QString::fromLatin1(Crypto::hash(r.body, 16).toHex());
    r.at = qint64(body.value("at").toDouble());
    m_records.insert(r.id, r);

    // Tell everyone concerned: members before and after, and applicants. (Worked out before
    // apply(), which forgets the group when this record takes this computer out of it.)
    const State after = replay(m_records, m_gid);
    QHash<QString, QByteArray> targets;
    for (const State *s : {static_cast<const State *>(&m_state), &after}) {
        for (auto it = s->members.constBegin(); it != s->members.constEnd(); ++it)
            targets.insert(it.key(), it->key);
        for (const Proposal &p : s->proposals)
            if (p.kind == "join" && p.status == Status::Open)
                targets.insert(p.subject.id, p.subject.key);
    }
    targets.remove(m_selfId);
    for (auto it = targets.constBegin(); it != targets.constEnd(); ++it)
        pushWithKey(it.key(), it.value(), {r});
    apply();
    return r;
}

void Group::pushTo(const QString &peerId, const QList<Record> &records)
{
    pushWithKey(peerId, keyOf(peerId), records);
}

void Group::pushWithKey(const QString &peerId, const QByteArray &key, const QList<Record> &records)
{
    PeerInfo peer;
    if (records.isEmpty() || key.size() != 32 || !m_discovery->findAny(peerId, &peer))
        return;
    QJsonArray list;
    for (const Record &r : records)
        list << wire(r);
    const QString gid = records.first().b.value("gid").toString();
    m_link->requestWithKey(peer.hostPort(), key, {{"type", "group-push"}, {"gid", gid}, {"records", list}}, kTimeoutMs,
                           [](bool, const QJsonObject &) {});
}

QByteArray Group::keyOf(const QString &id) const
{
    if (m_state.keys.contains(id))
        return m_state.keys.value(id);
    if (id == m_pending.sponsorId)
        return m_pending.key;
    return {};
}

// ---------------------------------------------------------------------------
// State

void Group::apply()
{
    const State before = m_state;
    m_state = replay(m_records, m_gid);
    announce(before);

    const bool member = isMemberHere();
    if (!m_gid.isEmpty() && !member && !applying() && m_pending.sponsorId.isEmpty()) {
        clearGroup(); // removed, application over, or nothing usable
        return;
    }
    updateTrust();
    save();
    m_discovery->setGroupState(member ? m_gid : QString(), member ? m_state.name : QString(),
                               member ? m_state.members.size() : 0, member ? m_state.digest : QString());
    emit changed();
}

void Group::announce(const State &before)
{
    const QString group = m_state.name.isEmpty() ? before.name : m_state.name;
    const bool memberNow = isMemberHere();
    for (const Proposal &p : qAsConst(m_state.proposals)) {
        const auto prev = before.proposals.constFind(p.pid);
        const bool known = prev != before.proposals.constEnd();
        const QString who = p.subject.id == m_selfId ? QString() : memberName(p.subject.id);
        if (p.status == Status::Open) {
            const bool mayVote = memberNow && !(p.kind == "kick" && p.subject.id == m_selfId)
                                 && !p.votes.contains(m_selfId);
            if (mayVote && !m_announced.contains(p.pid)) {
                m_announced.insert(p.pid);
                qInfo().noquote() << "group: vote needed on" << p.kind << p.subject.name;
                if (m_autoVote >= 0) {
                    const QString pid = p.pid;
                    const bool yes = m_autoVote == 1;
                    QTimer::singleShot(500, this, [this, pid, yes] { vote(pid, yes); });
                } else {
                    emit voteNeeded(p);
                }
            }
            continue;
        }
        // decided now: it was open before, or it is new and passed at once (a group of one);
        // not at start-up, when everything is "new"
        if (known ? prev->status != Status::Open : !before.founded)
            continue;
        const bool passed = p.status == Status::Passed;
        if (p.kind == "join") {
            if (p.subject.id == m_selfId) {
                qInfo().noquote() << "group:" << (passed ? "I joined" : "my application failed:") << group;
                emit notify(passed ? QStringLiteral("你已加入小组「%1」！").arg(group)
                                   : QStringLiteral("加入小组「%1」的申请没有通过。").arg(group));
            } else if (passed) {
                qInfo().noquote() << "group:" << p.subject.name << "joined";
                emit notify(QStringLiteral("「%1」加入了小组").arg(who));
            } else if (p.status != Status::Moot) {
                qInfo().noquote() << "group: the application of" << p.subject.name << "did not pass";
                emit notify(QStringLiteral("「%1」的加入申请没有通过").arg(who));
            }
        } else if (p.subject.id == m_selfId) {
            if (passed) {
                qInfo().noquote() << "group: I was removed from" << group;
                emit notify(QStringLiteral("你被移出了小组「%1」，24 小时内不能再申请加入。").arg(group));
            }
        } else if (passed) {
            qInfo().noquote() << "group:" << p.subject.name << "was removed";
            emit notify(QStringLiteral("「%1」被移出了小组").arg(who));
        } else if (p.status != Status::Moot && p.proposer == m_selfId) {
            qInfo().noquote() << "group: removing" << p.subject.name << "did not pass";
            emit notify(QStringLiteral("移出「%1」的提议没有通过").arg(who));
        }
    }
    // members who left on their own
    for (auto it = before.members.constBegin(); it != before.members.constEnd(); ++it) {
        if (it.key() == m_selfId || m_state.members.contains(it.key()) || m_state.removedAt.contains(it.key()))
            continue;
        qInfo().noquote() << "group:" << it->name << "left";
        emit notify(QStringLiteral("「%1」退出了小组").arg(memberName(it.key())));
    }
}

void Group::updateTrust()
{
    QList<Trust::Entry> entries;
    QSet<QString> seen;
    auto add = [&](const Member &m) {
        if (m.id != m_selfId && !seen.contains(m.id) && m.key.size() == 32) {
            seen << m.id;
            entries << Trust::Entry{m.id, m.name, m.key};
        }
    };
    if (isMemberHere() || applying()) {
        for (const Member &m : qAsConst(m_state.members))
            add(m);
        if (isMemberHere())
            for (const Proposal &p : qAsConst(m_state.proposals))
                if (p.kind == "join" && p.status == Status::Open)
                    add(p.subject);
    }
    if (!m_pending.sponsorId.isEmpty())
        add({m_pending.sponsorId, m_pending.sponsorName, m_pending.key, m_pending.signKey});
    m_trust->setEntries(entries);
}

void Group::clearGroup()
{
    m_gid.clear();
    m_records.clear();
    m_state = State();
    m_announced.clear();
    save();
    updateTrust();
    m_discovery->setGroupState(QString(), QString(), 0, QString());
    emit changed();
}

void Group::save()
{
    QJsonArray list;
    for (const Record &r : qAsConst(m_records))
        list << wire(r);
    m_settings->setValue("group/id", m_gid);
    m_settings->setValue("group/records", QString::fromUtf8(QJsonDocument(list).toJson(QJsonDocument::Compact)));
    if (m_farewell.gid.isEmpty()) {
        m_settings->remove("group/farewell");
    } else {
        QJsonObject keys;
        for (auto it = m_farewell.keys.constBegin(); it != m_farewell.keys.constEnd(); ++it)
            keys.insert(it.key(), b64(it.value()));
        QJsonArray told;
        for (const QString &id : qAsConst(m_farewell.told))
            told << id;
        const QJsonObject f{{"gid", m_farewell.gid}, {"leave", wire(m_farewell.leave)}, {"keys", keys},
                            {"told", told}, {"until", double(m_farewell.until)}};
        m_settings->setValue("group/farewell", QString::fromUtf8(QJsonDocument(f).toJson(QJsonDocument::Compact)));
    }
    m_settings->sync();
}

void Group::load()
{
    m_gid = m_settings->value("group/id").toString();
    const QJsonArray list = QJsonDocument::fromJson(m_settings->value("group/records").toString().toUtf8()).array();
    for (const QJsonValue &v : list) {
        Record r;
        if (parseRecord(v.toObject(), &r))
            m_records.insert(r.id, r);
    }
    const QJsonObject f = QJsonDocument::fromJson(m_settings->value("group/farewell").toString().toUtf8()).object();
    if (!f.isEmpty() && parseRecord(f.value("leave").toObject(), &m_farewell.leave)) {
        m_farewell.gid = f.value("gid").toString();
        m_farewell.until = qint64(f.value("until").toDouble());
        const QJsonObject keys = f.value("keys").toObject();
        for (auto it = keys.constBegin(); it != keys.constEnd(); ++it)
            m_farewell.keys.insert(it.key(), unb64(it.value()));
        for (const QJsonValue &v : f.value("told").toArray())
            m_farewell.told << v.toString();
    }
}

// ---------------------------------------------------------------------------
// Reading the state

bool Group::applying() const
{
    if (isMemberHere())
        return false;
    for (const Proposal &p : m_state.proposals)
        if (p.kind == "join" && p.subject.id == m_selfId && p.status == Status::Open)
            return true;
    return false;
}

Group::Proposal Group::myApplication() const
{
    for (const Proposal &p : m_state.proposals)
        if (p.kind == "join" && p.subject.id == m_selfId && p.status == Status::Open)
            return p;
    return {};
}

bool Group::isMember(const QString &id) const
{
    return id != m_selfId && isMemberHere() && m_state.members.contains(id);
}

QString Group::memberName(const QString &id) const
{
    if (id == m_selfId)
        return m_selfName;
    PeerInfo peer;
    if (m_discovery->findAny(id, &peer) && !peer.name.isEmpty())
        return peer.name;
    if (m_state.members.contains(id))
        return m_state.members.value(id).name;
    for (const Proposal &p : m_state.proposals)
        if (p.subject.id == id)
            return p.subject.name;
    return id.left(6);
}

QList<Group::Member> Group::members() const
{
    QList<Member> list;
    for (Member m : m_state.members) {
        m.name = memberName(m.id);
        list << m;
    }
    std::sort(list.begin(), list.end(), [](const Member &a, const Member &b) { return a.name < b.name; });
    return list;
}

QList<Group::Proposal> Group::openProposals() const
{
    QList<Proposal> list;
    for (Proposal p : m_state.proposals) {
        if (p.status != Status::Open)
            continue;
        p.subject.name = memberName(p.subject.id);
        list << p;
    }
    std::sort(list.begin(), list.end(), [](const Proposal &a, const Proposal &b) { return a.created < b.created; });
    return list;
}

QList<Group::Proposal> Group::waitingForMyVote() const
{
    QList<Proposal> list;
    if (!isMemberHere())
        return list;
    for (const Proposal &p : openProposals())
        if (!p.votes.contains(m_selfId) && !(p.kind == "kick" && p.subject.id == m_selfId))
            list << p;
    return list;
}

QList<Group::List> Group::lists() const
{
    QList<List> out;
    for (List l : m_state.lists) {
        QStringList ids;
        for (const QString &id : qAsConst(l.ids))
            if (isMember(id))
                ids << id;
        l.ids = ids;
        out << l;
    }
    std::sort(out.begin(), out.end(), [](const List &a, const List &b) { return a.name < b.name; });
    return out;
}

QString Group::statusText() const
{
    if (isMemberHere())
        return QStringLiteral("小组「%1」· %2 人").arg(m_state.name).arg(m_state.members.size());
    if (applying()) {
        const Proposal p = myApplication();
        return QStringLiteral("申请加入「%1」中（%2/%3 票）").arg(m_state.name).arg(p.yes).arg(p.needed);
    }
    if (!m_pending.sponsorId.isEmpty())
        return QStringLiteral("等「%1」提交申请…").arg(m_pending.sponsorName);
    return QStringLiteral("还没有加入小组");
}

// ---------------------------------------------------------------------------
// Doing things

bool Group::create(const QString &name)
{
    if (isMemberHere() || applying())
        return false;
    m_gid = newId();
    m_records.clear();
    const Member self{m_selfId, m_selfName, m_trust->publicKey(), m_trust->signPublic()};
    addOwn({{"t", "found"}, {"name", name.trimmed().left(20)}, {"m", memberJson(self)}});
    qInfo().noquote() << "group: created" << m_state.name;
    return true;
}

void Group::rename(const QString &name)
{
    if (isMemberHere() && !name.trimmed().isEmpty())
        addOwn({{"t", "rename"}, {"name", name.trimmed().left(20)}});
}

void Group::leave()
{
    if (!isMemberHere())
        return;
    const QString name = m_state.name;
    const State before = m_state;
    const QString gid = m_gid;
    const Record leaveRecord = addOwn({{"t", "leave"}}); // pushed to the members online now; forgets the group
    m_farewell = Farewell();
    m_farewell.gid = gid;
    m_farewell.leave = leaveRecord;
    m_farewell.keys = before.keys;
    m_farewell.until = nowMs() + kFarewellMs;
    for (auto it = before.members.constBegin(); it != before.members.constEnd(); ++it)
        if (m_discovery->findAny(it.key(), nullptr))
            m_farewell.told << it.key(); // just got it
    qInfo().noquote() << "group: left" << name;
    clearGroup(); // (apply() did this already when the leave took effect; saves the farewell too)
    emit notify(QStringLiteral("已退出小组「%1」").arg(name));
}

QString Group::proposeKick(const QString &memberId)
{
    if (!isMember(memberId))
        return QStringLiteral("它不在小组里");
    for (const Proposal &p : m_state.proposals)
        if (p.status == Status::Open && p.subject.id == memberId)
            return QStringLiteral("已经有一个关于它的提议在投票中");
    addOwn({{"t", "propose"}, {"kind", "kick"}, {"subject", memberJson(m_state.members.value(memberId))}});
    qInfo().noquote() << "group: proposed to remove" << memberName(memberId);
    return {};
}

void Group::vote(const QString &pid, bool yes)
{
    const auto p = m_state.proposals.constFind(pid);
    if (!isMemberHere() || p == m_state.proposals.constEnd() || p->status != Status::Open || p->votes.contains(m_selfId))
        return;
    qInfo().noquote() << "group: voted" << (yes ? "yes" : "no") << "on" << p->kind << p->subject.name;
    addOwn({{"t", "vote"}, {"pid", pid}, {"yes", yes}});
}

void Group::saveList(const QString &lid, const QString &name, const QStringList &ids)
{
    if (!isMemberHere() || name.trimmed().isEmpty())
        return;
    addOwn({{"t", "list"}, {"lid", lid.isEmpty() ? newId() : lid}, {"name", name.trimmed().left(20)},
            {"ids", QJsonArray::fromStringList(ids)}});
}

void Group::deleteList(const QString &lid)
{
    if (isMemberHere() && m_state.lists.contains(lid))
        addOwn({{"t", "list"}, {"lid", lid}, {"del", true}});
}

// ---------------------------------------------------------------------------
// Joining

QString Group::sponsorCheck(const QString &applicantId) const
{
    if (applying() || !m_pending.sponsorId.isEmpty())
        return QStringLiteral("对方自己也还在等加入小组的投票");
    if (!isMemberHere())
        return {}; // the two of them will form a new group
    if (m_state.members.contains(applicantId))
        return QStringLiteral("已经在这个小组里了");
    for (const Proposal &p : m_state.proposals)
        if (p.status == Status::Open && p.subject.id == applicantId)
            return QStringLiteral("已经在申请中，等小组成员投票");
    if (m_state.removedAt.contains(applicantId)) {
        const qint64 left = m_state.removedAt.value(applicantId) + kRejoinCooldownMs - nowMs();
        if (left > 0)
            return QStringLiteral("被移出小组不到 24 小时，%1 小时后才能再申请").arg((left + 3599999) / 3600000);
    }
    return {};
}

void Group::verified(const QString &peerId, const QString &peerName, const QByteArray &key,
                     const QByteArray &signKey, bool applicant)
{
    if (applicant) {
        m_pending.sponsorId = peerId;
        m_pending.sponsorName = peerName;
        m_pending.key = key;
        m_pending.signKey = signKey;
        m_pending.until = nowMs() + kPendingMs;
        qInfo().noquote() << "group: applied through" << peerName;
        updateTrust();
        emit notify(QStringLiteral("已和「%1」核对好，等小组成员投票…").arg(peerName));
        emit changed();
        return;
    }
    if (!isMemberHere())
        create(QStringLiteral("%1的小组").arg(m_selfName));
    const QString no = sponsorCheck(peerId);
    if (!no.isEmpty()) {
        emit notify(QStringLiteral("没能提交「%1」的申请：%2").arg(peerName, no));
        return;
    }
    const Member subject{peerId, peerName, key, signKey};
    addOwn({{"t", "propose"}, {"kind", "join"}, {"subject", memberJson(subject)}});
    qInfo().noquote() << "group: proposed to let in" << peerName;
    // the applicant needs everything (it pulls too; this is the fast way)
    const QString gid = m_gid;
    for (int delay : {300, 1500, 4000})
        QTimer::singleShot(delay, this, [this, peerId, gid] {
            if (m_gid == gid)
                pushTo(peerId, m_records.values());
        });
}

void Group::cancelled(const QString &peerId)
{
    if (m_pending.sponsorId == peerId) {
        m_pending = Pending();
        updateTrust();
        emit changed();
    }
}

// ---------------------------------------------------------------------------
// Keeping in step

QJsonObject Group::handle(const QJsonObject &message, const QString &senderId)
{
    const QString type = message.value("type").toString();
    const QString gid = message.value("gid").toString();

    if (type == "group-sync") {
        if (gid.isEmpty() || gid != m_gid)
            return {{"type", "reject"}, {"reason", "not in this group"}};
        QSet<QString> have;
        for (const QJsonValue &v : message.value("have").toArray())
            have << v.toString();
        QJsonArray records, want;
        for (const Record &r : qAsConst(m_records))
            if (!have.contains(r.id))
                records << wire(r);
        for (const QString &id : qAsConst(have))
            if (!m_records.contains(id))
                want << id;
        return {{"type", "group-sync"}, {"gid", m_gid}, {"records", records}, {"want", want}};
    }

    if (type == "group-push") {
        QHash<QString, Record> incoming;
        for (const QJsonValue &v : message.value("records").toArray()) {
            Record r;
            if (parseRecord(v.toObject(), &r) && r.b.value("gid").toString() == gid)
                incoming.insert(r.id, r);
        }
        adopt(incoming, gid);
        Q_UNUSED(senderId)
        return {{"type", "ok"}};
    }
    return {{"type", "reject"}, {"reason", "unknown type"}};
}

void Group::adopt(const QHash<QString, Record> &incoming, const QString &gid)
{
    if (incoming.isEmpty() || gid.isEmpty())
        return;
    if (gid == m_gid) {
        int added = 0;
        for (const Record &r : incoming)
            if (!m_records.contains(r.id) && m_records.size() < kMaxRecords) {
                m_records.insert(r.id, r);
                ++added;
            }
        if (added) {
            qInfo().noquote() << "group: got" << added << "records";
            apply();
        }
        return;
    }
    // Not our group: only our own application, from the member we checked the code with.
    if (m_pending.sponsorId.isEmpty() || isMemberHere() || applying())
        return;
    const State s = replay(incoming, gid);
    bool mine = false;
    for (const Proposal &p : s.proposals)
        mine = mine || (p.kind == "join" && p.subject.id == m_selfId && p.proposer == m_pending.sponsorId);
    if (!mine)
        return;
    qInfo().noquote() << "group: got my application from" << m_pending.sponsorName;
    m_gid = gid;
    m_records = incoming;
    m_pending = Pending();
    m_announced.clear();
    m_state = State();
    // so the outcome of our application (if already decided) is announced, and nothing else
    for (Proposal p : s.proposals) {
        if (p.kind == "join" && p.subject.id == m_selfId)
            p.status = Status::Open;
        m_state.proposals.insert(p.pid, p);
    }
    apply();
}

void Group::syncTick()
{
    const qint64 now = nowMs();
    if (!m_pending.sponsorId.isEmpty() && now > m_pending.until) {
        emit notify(QStringLiteral("「%1」那边没有提交申请，申请已取消。").arg(m_pending.sponsorName));
        m_pending = Pending();
        updateTrust();
        emit changed();
    }
    if (!m_farewell.gid.isEmpty() && now > m_farewell.until) {
        m_farewell = Farewell();
        save();
    }

    const QList<PeerInfo> peers = m_discovery->peers(true);
    for (const PeerInfo &peer : peers) {
        const qint64 last = m_lastSync.value(peer.id);
        // Waiting for our application: fetch it from the member we checked the code with.
        if (peer.id == m_pending.sponsorId && !peer.groupId.isEmpty() && now - last > 2000
            && !m_syncing.contains(peer.id)) {
            m_lastSync.insert(peer.id, now);
            m_syncing << peer.id;
            QPointer<Group> self(this);
            const QString gid = peer.groupId, id = peer.id;
            m_link->requestWithKey(peer.hostPort(), m_pending.key,
                                   {{"type", "group-sync"}, {"gid", gid}, {"have", QJsonArray()}}, kTimeoutMs,
                                   [self, gid, id](bool ok, const QJsonObject &r) {
                                       if (!self)
                                           return;
                                       self->m_syncing.remove(id);
                                       if (!ok || r.value("type").toString() != "group-sync")
                                           return;
                                       QHash<QString, Record> incoming;
                                       for (const QJsonValue &v : r.value("records").toArray()) {
                                           Record rec;
                                           if (parseRecord(v.toObject(), &rec) && rec.b.value("gid").toString() == gid)
                                               incoming.insert(rec.id, rec);
                                       }
                                       self->adopt(incoming, gid);
                                   });
            continue;
        }
        // Someone who left while this member was offline.
        if (!m_farewell.gid.isEmpty() && peer.groupId == m_farewell.gid && !m_farewell.told.contains(peer.id)
            && now - last > kTellRemovedEveryMs && m_farewell.keys.contains(peer.id)) {
            m_lastSync.insert(peer.id, now);
            QPointer<Group> self(this);
            const QString id = peer.id;
            m_link->requestWithKey(peer.hostPort(), m_farewell.keys.value(peer.id),
                                   {{"type", "group-push"}, {"gid", m_farewell.gid},
                                    {"records", QJsonArray{wire(m_farewell.leave)}}},
                                   kTimeoutMs, [self, id](bool ok, const QJsonObject &r) {
                                       if (self && ok && r.value("type").toString() == "ok") {
                                           self->m_farewell.told << id;
                                           self->save();
                                       }
                                   });
            continue;
        }
        if (m_gid.isEmpty() || peer.groupId != m_gid || peer.groupDigest == m_state.digest)
            continue;
        if (m_state.members.contains(peer.id)) {
            if ((isMemberHere() || applying()) && now - last > kSyncEveryMs)
                syncWith(peer);
        } else if (isMemberHere() && m_state.removedAt.contains(peer.id) && now - last > kTellRemovedEveryMs) {
            // removed while it was offline: show it the records that removed it
            m_lastSync.insert(peer.id, now);
            pushTo(peer.id, m_records.values());
        }
    }
}

void Group::syncWith(const PeerInfo &peer)
{
    if (m_syncing.contains(peer.id))
        return;
    m_lastSync.insert(peer.id, nowMs());
    m_syncing << peer.id;
    QJsonArray have;
    for (const Record &r : qAsConst(m_records))
        have << r.id;
    QPointer<Group> self(this);
    const QString gid = m_gid, id = peer.id, address = peer.hostPort();
    m_link->request(address, id, {{"type", "group-sync"}, {"gid", gid}, {"have", have}}, kTimeoutMs,
                    [self, gid, id, address](bool ok, const QJsonObject &r) {
                        if (!self)
                            return;
                        self->m_syncing.remove(id);
                        if (!ok || r.value("type").toString() != "group-sync" || self->m_gid != gid)
                            return;
                        // what it wants from us
                        QList<Record> wanted;
                        for (const QJsonValue &v : r.value("want").toArray())
                            if (self->m_records.contains(v.toString()))
                                wanted << self->m_records.value(v.toString());
                        if (!wanted.isEmpty())
                            self->pushTo(id, wanted);
                        // what we lacked
                        QHash<QString, Record> incoming;
                        for (const QJsonValue &v : r.value("records").toArray()) {
                            Record rec;
                            if (parseRecord(v.toObject(), &rec) && rec.b.value("gid").toString() == gid)
                                incoming.insert(rec.id, rec);
                        }
                        self->adopt(incoming, gid);
                        Q_UNUSED(address)
                    });
}
