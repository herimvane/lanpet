#include "FileTransfer.h"
#include "Discovery.h"
#include "PeerLink.h"

#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QJsonArray>
#include "Ux.h"
#include <QStandardPaths>
#include <QStorageInfo>
#include <QTimer>
#include <QUuid>

namespace {
const qint64 kChunk = 1024 * 1024;   // raw bytes per request
const int kChunkTimeoutMs = 15000;
const int kMaxRetries = 6;
const int kParallel = 4;             // chunk requests in flight at once
const qint64 kOutgoingLifetime = 2 * 3600; // seconds a sent parcel stays downloadable
const int kMaxFiles = 100;

QJsonObject refuse(const char *reason) { return {{"type", "reject"}, {"reason", reason}}; }

// Strips any directory part and characters Windows/Linux file names cannot have.
QString safeName(const QString &raw)
{
    QString name = QFileInfo(raw).fileName();
    static const QString bad = QStringLiteral("<>:\"/\\|?*");
    for (QChar &ch : name)
        if (bad.contains(ch) || ch.unicode() < 32)
            ch = QLatin1Char('_');
    name = name.trimmed();
    if (name.isEmpty() || name == "." || name == "..")
        name = QStringLiteral("file");
    return name;
}

QString uniquePath(const QString &dir, const QString &name)
{
    QString path = QDir(dir).filePath(name);
    const QFileInfo fi(name);
    const QString base = fi.completeBaseName();
    const QString suffix = fi.suffix().isEmpty() ? QString() : "." + fi.suffix();
    for (int i = 1; QFileInfo::exists(path); ++i)
        path = QDir(dir).filePath(QStringLiteral("%1 (%2)%3").arg(base).arg(i).arg(suffix));
    return path;
}
} // namespace

FileTransfer::FileTransfer(PeerLink *link, Discovery *discovery, QObject *parent)
    : QObject(parent)
    , m_link(link)
    , m_discovery(discovery)
{
    m_downloadDir = QDir(QStandardPaths::writableLocation(QStandardPaths::DownloadLocation)).filePath("lanpet");
}

QString FileTransfer::humanSize(qint64 bytes)
{
    if (bytes < 1024)
        return QStringLiteral("%1 B").arg(bytes);
    if (bytes < 1024 * 1024)
        return QStringLiteral("%1 KB").arg(bytes / 1024.0, 0, 'f', 1);
    if (bytes < 1024LL * 1024 * 1024)
        return QStringLiteral("%1 MB").arg(bytes / 1048576.0, 0, 'f', 1);
    return QStringLiteral("%1 GB").arg(bytes / 1073741824.0, 0, 'f', 2);
}

// ---------------------------------------------------------------------------
// Sender

QJsonObject FileTransfer::prepare(const QStringList &paths, const QString &recipientId, QString *error)
{
    expireOutgoing();
    Outgoing out;
    out.recipient = recipientId;
    out.created = QDateTime::currentSecsSinceEpoch();
    QJsonArray files;
    qint64 total = 0;
    for (const QString &path : paths) {
        const QFileInfo fi(path);
        if (fi.isDir()) {
            *error = QStringLiteral("暂不支持发送文件夹：%1").arg(fi.fileName());
            return {};
        }
        if (!fi.isFile() || !fi.isReadable()) {
            *error = QStringLiteral("读不到文件：%1").arg(fi.fileName());
            return {};
        }
        out.files << FileEntry{safeName(fi.fileName()), fi.size(), fi.absoluteFilePath()};
        files.append(QJsonObject{{"name", out.files.last().name}, {"size", double(fi.size())}});
        total += fi.size();
    }
    if (out.files.isEmpty() || out.files.size() > kMaxFiles) {
        *error = QStringLiteral("一次最多发送 %1 个文件").arg(kMaxFiles);
        return {};
    }
    const QString id = QUuid::createUuid().toString().mid(1, 36); // strip braces (works before Qt 5.11)
    m_out.insert(id, out);
    qInfo().noquote() << "files: prepared" << out.files.size() << "file(s)," << humanSize(total) << "transfer" << id.left(8);
    return {{"transfer", id}, {"files", files}, {"total", double(total)}};
}

void FileTransfer::expireOutgoing()
{
    const qint64 now = QDateTime::currentSecsSinceEpoch();
    for (auto it = m_out.begin(); it != m_out.end();) {
        if (now - it->created > kOutgoingLifetime)
            it = m_out.erase(it);
        else
            ++it;
    }
}

QJsonObject FileTransfer::handle(const QJsonObject &message, const QString &senderId)
{
    const QString type = message.value("type").toString();
    const QString id = message.value("transfer").toString();
    auto it = m_out.find(id);
    if (it == m_out.end())
        return refuse("unknown transfer");
    if (it->recipient != senderId) { // the parcel was addressed to someone else
        qWarning().noquote() << "files: refused a chunk request from a computer the files were not sent to";
        return refuse("not the recipient");
    }

    if (type == "file-chunk") {
        const int index = message.value("file").toInt(-1);
        const qint64 offset = qint64(message.value("offset").toDouble(-1));
        const qint64 length = qMin(qint64(message.value("length").toDouble()), kChunk);
        if (index < 0 || index >= it->files.size() || offset < 0 || length <= 0)
            return refuse("bad request");
        const FileEntry &f = it->files[index];
        QFile file(f.path);
        if (!file.open(QIODevice::ReadOnly) || file.size() != f.size)
            return refuse("file changed or missing");
        if (!file.seek(offset))
            return refuse("bad offset");
        const QByteArray data = file.read(length);
        return {{"type", "file-data"}, {"offset", double(offset)}, {"data", QString::fromLatin1(data.toBase64())}};
    }
    if (type == "file-done" || type == "file-decline") {
        const bool done = type == "file-done";
        PeerInfo peer;
        const QString who = m_discovery->find(senderId, &peer) ? peer.name : QStringLiteral("对方");
        emit notify(done ? QStringLiteral("%1 已收下文件").arg(who) : QStringLiteral("%1 没有接收文件").arg(who));
        qInfo().noquote() << "files: transfer" << id.left(8) << (done ? "completed" : "declined");
        m_out.erase(it);
        return {{"type", "ok"}};
    }
    return refuse("unknown type");
}

// ---------------------------------------------------------------------------
// Receiver

void FileTransfer::parcelArrived(const QString &fromId, const QString &fromName, const QJsonObject &parcel)
{
    auto in = std::make_shared<Incoming>();
    in->id = parcel.value("transfer").toString();
    in->fromId = fromId;
    in->fromName = fromName;
    const QJsonArray files = parcel.value("files").toArray();
    for (const QJsonValue &v : files) {
        const QJsonObject o = v.toObject();
        const qint64 size = qint64(o.value("size").toDouble(-1));
        if (size < 0)
            return;
        in->files << FileEntry{safeName(o.value("name").toString()), size, QString()};
        in->total += size;
    }
    if (in->id.isEmpty() || in->files.isEmpty() || in->files.size() > kMaxFiles)
        return;

    if (m_in) {
        emit notify(QStringLiteral("%1 送来的文件没收：上一批文件还在接收中").arg(fromName));
        decline(fromId, in->id);
        return;
    }

    QDir().mkpath(m_downloadDir);
    const qint64 free = QStorageInfo(m_downloadDir).bytesAvailable();
    const bool fits = free < 0 || free > in->total + 64 * 1024 * 1024;
    qInfo().noquote() << "files: parcel from" << fromName << "-" << in->files.size() << "file(s)," << humanSize(in->total);

    if (m_autoAccept) {
        if (fits)
            accept(in);
        else
            decline(fromId, in->id);
        return;
    }

    QList<Ux::OfferedFile> offered;
    for (const FileEntry &f : in->files)
        offered << Ux::OfferedFile{f.name, f.size};
    Ux::CardDialog *box = Ux::fileOfferDialog(fromName, offered, in->total, m_downloadDir, fits);
    connect(box, &QDialog::finished, this, [this, in](int result) {
        if (result == QDialog::Accepted && !m_in)
            accept(in);
        else
            decline(in->fromId, in->id);
    });
    box->open();
    box->raise();
    box->activateWindow();
}

void FileTransfer::decline(const QString &fromId, const QString &transferId)
{
    PeerInfo peer;
    if (!m_discovery->find(fromId, &peer))
        return;
    m_link->request(peer.hostPort(), fromId, {{"type", "file-decline"}, {"transfer", transferId}}, 5000,
                    [](bool, const QJsonObject &) {});
}

void FileTransfer::accept(std::shared_ptr<Incoming> in)
{
    m_in = in;
    m_in->elapsed.start();
    m_in->sinceStatus.start();
    QDir().mkpath(m_downloadDir);
    qInfo().noquote() << "files: receiving" << humanSize(in->total) << "from" << in->fromName;
    emit status(QStringLiteral("开始接收 %1 …").arg(humanSize(in->total)), 0.0);
    pullNext();
}

QString FileTransfer::partPath(const Incoming &in) const
{
    return QDir(m_downloadDir).filePath(QStringLiteral(".%1.%2.%3.part").arg(in.files[in.index].name, in.id.left(8)).arg(in.index));
}

// Keeps up to kParallel chunk requests in flight; each chunk is written at its own offset.
void FileTransfer::pullNext()
{
    if (!m_in)
        return;
    const std::shared_ptr<Incoming> keep = m_in; // failIncoming() may reset m_in below
    Incoming &in = *keep;

    if (in.index >= in.files.size()) { // all done
        const double secs = qMax(0.001, in.elapsed.elapsed() / 1000.0);
        qInfo().noquote() << "files: received" << humanSize(in.total) << "in" << QString::number(secs, 'f', 1) << "s ("
                          << humanSize(qint64(in.total / secs)) + "/s)";
        PeerInfo peer;
        if (m_discovery->find(in.fromId, &peer))
            m_link->request(peer.hostPort(), in.fromId, {{"type", "file-done"}, {"transfer", in.id}}, 5000,
                            [](bool, const QJsonObject &) {});
        const QString text = in.files.size() == 1
                                 ? QStringLiteral("收到了 %1！").arg(QFileInfo(in.files[0].path).fileName())
                                 : QStringLiteral("收到了 %1 个文件！").arg(in.files.size());
        m_in.reset();
        emit received(text, m_downloadDir);
        return;
    }

    FileEntry &f = in.files[in.index];
    if (!in.part) {
        in.part.reset(new QFile(partPath(in)));
        if (!in.part->open(QIODevice::WriteOnly | QIODevice::Truncate) || !in.part->resize(f.size)) {
            failIncoming(QStringLiteral("无法写入 %1").arg(QDir::toNativeSeparators(m_downloadDir)));
            return;
        }
        in.nextOffset = 0;
        in.written = 0;
    }
    if (in.written >= f.size && in.inflight == 0) { // this file is complete
        in.part->close();
        f.path = uniquePath(m_downloadDir, f.name);
        if (!QFile::rename(in.part->fileName(), f.path)) {
            failIncoming(QStringLiteral("无法保存 %1").arg(f.name));
            return;
        }
        in.part.reset();
        ++in.index;
        QTimer::singleShot(0, this, &FileTransfer::pullNext);
        return;
    }
    while (m_in == keep && in.inflight < kParallel && in.nextOffset < f.size) {
        const qint64 offset = in.nextOffset;
        in.nextOffset += qMin(kChunk, f.size - offset);
        requestChunk(offset);
    }
}

void FileTransfer::requestChunk(qint64 offset)
{
    Incoming &in = *m_in;
    const FileEntry &f = in.files[in.index];
    PeerInfo peer;
    if (!m_discovery->find(in.fromId, &peer)) {
        failIncoming(QStringLiteral("%1 已经离线").arg(in.fromName));
        return;
    }
    const qint64 length = qMin(kChunk, f.size - offset);
    const QJsonObject request{
        {"type", "file-chunk"}, {"transfer", in.id}, {"file", in.index},
        {"offset", double(offset)}, {"length", double(length)},
    };
    ++in.inflight;
    std::weak_ptr<Incoming> weak = m_in;
    m_link->request(peer.hostPort(), in.fromId, request, kChunkTimeoutMs, [this, weak, offset, length](bool ok, const QJsonObject &r) {
        auto cur = weak.lock();
        if (!cur || cur != m_in)
            return;
        --cur->inflight;
        const QByteArray data = QByteArray::fromBase64(r.value("data").toString().toLatin1());
        if (ok && r.value("type").toString() == "file-data" && qint64(r.value("offset").toDouble()) == offset
            && data.size() == length && cur->part && cur->part->seek(offset) && cur->part->write(data) == length) {
            cur->written += length;
            cur->done += length;
            cur->retries = 0;
            if (cur->sinceStatus.elapsed() > 250) {
                cur->sinceStatus.restart();
                const int pct = cur->total > 0 ? int(cur->done * 100 / cur->total) : 100;
                emit status(QStringLiteral("接收中 %1%\n%2 / %3").arg(pct).arg(humanSize(cur->done), humanSize(cur->total)),
                            double(cur->done) / qMax<qint64>(1, cur->total));
            }
            pullNext();
            return;
        }
        if (ok && r.value("type").toString() == "reject") {
            failIncoming(QStringLiteral("对方拒绝：%1").arg(r.value("reason").toString()));
            return;
        }
        if (++cur->retries > kMaxRetries) {
            failIncoming(QStringLiteral("网络中断"));
            return;
        }
        qWarning().noquote() << "files: chunk at" << offset << "failed, retry" << cur->retries;
        ++cur->inflight; // reserve the slot while waiting, so the file is not finalised early
        QTimer::singleShot(1000 * cur->retries, this, [this, weak, offset] {
            auto again = weak.lock();
            if (!again || again != m_in)
                return;
            --again->inflight;
            requestChunk(offset);
        });
    });
}

void FileTransfer::failIncoming(const QString &why)
{
    if (!m_in)
        return;
    qWarning().noquote() << "files: receiving failed:" << why;
    if (m_in->part)
        m_in->part->remove(); // don't leave half-received files behind
    const QString from = m_in->fromName;
    m_in.reset();
    emit status(QStringLiteral("文件没收完：%1").arg(why), -1);
    emit notify(QStringLiteral("从 %1 接收文件失败：%2").arg(from, why));
}
