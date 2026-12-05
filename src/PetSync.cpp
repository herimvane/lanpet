#include "PetSync.h"
#include "Discovery.h"
#include "PeerLink.h"

#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QJsonArray>
#include <QRegularExpression>

#include <algorithm>

namespace {
const qint64 kChunk = 512 * 1024;
const qint64 kMaxFile = 20LL * 1024 * 1024;
const qint64 kMaxPack = 64LL * 1024 * 1024;
const int kMaxFiles = 80;
const int kTimeoutMs = 15000;
const int kKeepSynced = 6; // packs kept in .synced besides the one just fetched

bool safeId(const QString &id)
{
    static const QRegularExpression re(QStringLiteral("^[A-Za-z0-9_.-]{1,40}$"));
    return re.match(id).hasMatch() && !id.startsWith('.');
}

bool safeHash(const QString &hash)
{
    static const QRegularExpression re(QStringLiteral("^[0-9a-f]{64}$"));
    return re.match(hash).hasMatch();
}

QJsonObject refuse(const char *why)
{
    return {{"type", "reject"}, {"reason", why}};
}
} // namespace

PetSync::PetSync(PeerLink *link, Discovery *discovery, Lookup lookup, const QString &syncedRoot, QObject *parent)
    : QObject(parent)
    , m_link(link)
    , m_discovery(discovery)
    , m_lookup(std::move(lookup))
    , m_root(syncedRoot)
{
}

// ---------------------------------------------------------------------------
// Sender: only packs this computer can show, only their listed files.

QJsonObject PetSync::handle(const QJsonObject &message, const QString &senderId)
{
    Q_UNUSED(senderId) // PeerLink only lets the group in
    const QString type = message.value("type").toString();
    const QString id = message.value("id").toString();
    const QString hash = message.value("hash").toString();
    const PetPack *pack = safeId(id) && safeHash(hash) ? m_lookup(id, hash) : nullptr;
    if (!pack)
        return refuse("no such pet pack here");
    const QList<PackFile> list = PetPacks::files(pack->dir);
    if (PetPacks::fingerprint(list) != hash)
        return refuse("pack changed");

    if (type == "pack-info") {
        QJsonArray files;
        for (const PackFile &f : list)
            files.append(QJsonObject{{"name", f.name}, {"size", double(f.size)},
                                     {"sha256", QString::fromLatin1(f.sha256.toHex())}});
        return {{"type", "pack-info"}, {"id", id}, {"hash", hash}, {"name", pack->name}, {"files", files}};
    }
    if (type == "pack-chunk") {
        const QString name = message.value("file").toString();
        const qint64 offset = qint64(message.value("offset").toDouble(-1));
        const qint64 len = qMin<qint64>(qint64(message.value("len").toDouble(0)), kChunk);
        auto it = std::find_if(list.begin(), list.end(), [&name](const PackFile &f) { return f.name == name; });
        if (it == list.end() || offset < 0 || offset > it->size || len <= 0)
            return refuse("bad chunk request");
        QFile f(QDir(pack->dir).filePath(name));
        if (!f.open(QIODevice::ReadOnly) || !f.seek(offset))
            return refuse("cannot read");
        return {{"type", "pack-chunk"}, {"data", QString::fromLatin1(f.read(len).toBase64())}};
    }
    return refuse("unknown type");
}

// ---------------------------------------------------------------------------
// Receiver

bool PetSync::busyWith(const QString &id, const QString &hash) const
{
    return m_job && m_job->id == id && m_job->hash == hash;
}

void PetSync::fetch(const QString &id, const QString &hash, const QString &fromId)
{
    if (!safeId(id) || !safeHash(hash)) {
        emit failed(id, hash, QStringLiteral("bad pack id"));
        return;
    }
    if (busyWith(id, hash))
        return;
    PeerInfo peer;
    if (!m_discovery->find(fromId, &peer)) {
        emit failed(id, hash, QStringLiteral("the other computer is offline"));
        return;
    }
    if (m_job) { // a newer request wins
        const QString tmp = m_job->tmpDir;
        m_job.reset();
        QDir(tmp).removeRecursively();
    }
    m_job.reset(new Job);
    m_job->id = id;
    m_job->hash = hash;
    m_job->fromId = fromId;
    m_job->address = peer.hostPort();
    m_job->tmpDir = QDir(m_root).filePath(QStringLiteral(".part-%1-%2").arg(id, hash.left(16)));
    qInfo().noquote() << "petsync: fetching" << id << hash.left(12) << "from" << peer.name;
    requestInfo();
}

void PetSync::requestInfo()
{
    const QString id = m_job->id, hash = m_job->hash;
    m_link->request(m_job->address, m_job->fromId, {{"type", "pack-info"}, {"id", id}, {"hash", hash}}, kTimeoutMs,
                    [this, id, hash](bool ok, const QJsonObject &r) {
        if (!busyWith(id, hash))
            return;
        if (!ok || r.value("type").toString() != "pack-info") {
            fail(ok ? r.value("reason").toString() : QStringLiteral("no answer"));
            return;
        }
        QList<PackFile> files;
        qint64 total = 0;
        QStringList names;
        const QJsonArray list = r.value("files").toArray();
        for (const QJsonValue &v : list) {
            const QJsonObject o = v.toObject();
            PackFile f{o.value("name").toString(), qint64(o.value("size").toDouble(-1)),
                       QByteArray::fromHex(o.value("sha256").toString().toLatin1())};
            if (!PetPacks::isPackFileName(f.name) || names.contains(f.name) || f.size < 0 || f.size > kMaxFile
                || f.sha256.size() != 32) {
                fail(QStringLiteral("bad file list"));
                return;
            }
            names << f.name;
            total += f.size;
            files << f;
        }
        std::sort(files.begin(), files.end(), [](const PackFile &a, const PackFile &b) { return a.name < b.name; });
        if (files.isEmpty() || files.size() > kMaxFiles || total > kMaxPack) {
            fail(QStringLiteral("pack too large"));
            return;
        }
        if (PetPacks::fingerprint(files) != hash) {
            fail(QStringLiteral("file list does not match the fingerprint"));
            return;
        }
        QDir(m_job->tmpDir).removeRecursively();
        if (!QDir().mkpath(m_job->tmpDir)) {
            fail(QStringLiteral("cannot create %1").arg(m_job->tmpDir));
            return;
        }
        m_job->files = files;
        qInfo().noquote() << "petsync:" << files.size() << "files," << total / 1024 << "KB";
        pullNext();
    });
}

void PetSync::pullNext()
{
    Job &job = *m_job;
    if (job.index >= job.files.size()) {
        finish();
        return;
    }
    const PackFile &file = job.files[job.index];
    if (!job.out) {
        job.out.reset(new QFile(QDir(job.tmpDir).filePath(file.name)));
        job.sha.reset(new QCryptographicHash(QCryptographicHash::Sha256));
        job.offset = 0;
        if (!job.out->open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            fail(QStringLiteral("cannot write %1").arg(file.name));
            return;
        }
    }
    if (job.offset >= file.size) { // whole file: check it
        job.out->close();
        if (job.sha->result() != file.sha256) {
            fail(QStringLiteral("%1 is damaged").arg(file.name));
            return;
        }
        job.out.reset();
        job.sha.reset();
        ++job.index;
        pullNext();
        return;
    }
    const QString id = job.id, hash = job.hash;
    const qint64 len = qMin(kChunk, file.size - job.offset);
    const QJsonObject req{{"type", "pack-chunk"}, {"id", id}, {"hash", hash}, {"file", file.name},
                          {"offset", double(job.offset)}, {"len", double(len)}};
    m_link->request(job.address, job.fromId, req, kTimeoutMs, [this, id, hash, len](bool ok, const QJsonObject &r) {
        if (!busyWith(id, hash))
            return;
        Job &j = *m_job;
        const QByteArray data = QByteArray::fromBase64(r.value("data").toString().toLatin1());
        if (!ok || r.value("type").toString() != "pack-chunk" || data.size() != len) {
            if (++j.retries > 4) {
                fail(ok ? r.value("reason").toString(QStringLiteral("bad chunk")) : QStringLiteral("no answer"));
                return;
            }
            pullNext(); // same chunk again
            return;
        }
        j.retries = 0;
        if (j.out->write(data) != data.size()) {
            fail(QStringLiteral("disk full?"));
            return;
        }
        j.sha->addData(data);
        j.offset += data.size();
        pullNext();
    });
}

void PetSync::finish()
{
    const QString id = m_job->id, hash = m_job->hash, tmp = m_job->tmpDir;
    const QString dir = QDir(m_root).filePath(QStringLiteral("%1-%2").arg(id, hash.left(16)));
    m_job.reset();
    QDir(dir).removeRecursively();
    if (!QDir().rename(tmp, dir)) {
        QDir(tmp).removeRecursively();
        emit failed(id, hash, QStringLiteral("cannot move the pack into place"));
        return;
    }
    // what arrived must be what was promised, read back from disk
    if (PetPacks::fingerprint(PetPacks::files(dir)) != hash) {
        QDir(dir).removeRecursively();
        emit failed(id, hash, QStringLiteral("pack changed on disk"));
        return;
    }
    qInfo().noquote() << "petsync: got" << id << hash.left(12) << "->" << QDir::toNativeSeparators(dir);
    prune(dir);
    emit fetched(id, hash, dir);
}

void PetSync::fail(const QString &why)
{
    const QString id = m_job->id, hash = m_job->hash, tmp = m_job->tmpDir;
    m_job.reset();
    QDir(tmp).removeRecursively();
    qWarning().noquote() << "petsync: could not fetch" << id << ":" << why;
    emit failed(id, hash, why);
}

// Keep the .synced folder small: the newest few packs.
void PetSync::prune(const QString &keep)
{
    QFileInfoList dirs = QDir(m_root).entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot | QDir::Hidden, QDir::Time);
    int kept = 0;
    static const QRegularExpression packDir(QStringLiteral("^[A-Za-z0-9_.-]{1,40}-[0-9a-f]{16}$"));
    for (const QFileInfo &d : dirs) {
        if (!packDir.match(d.fileName()).hasMatch() || QDir(d.absoluteFilePath()) == QDir(keep))
            continue;
        if (++kept > kKeepSynced) {
            qInfo().noquote() << "petsync: removing old" << d.fileName();
            QDir(d.absoluteFilePath()).removeRecursively();
        }
    }
}
