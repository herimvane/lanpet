#pragma once

#include <QElapsedTimer>
#include <QFile>
#include <QHash>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QString>

#include <memory>

class Discovery;
class PeerLink;

// Files carried by the pet. The pet only carries a "parcel" (transfer id, names and sizes);
// once it arrives and the receiver accepts, the receiver pulls the data from the sender in
// encrypted chunks over PeerLink. Only the intended recipient may pull. Partial files are
// kept as .part and resumed if the same transfer is retried.
class FileTransfer : public QObject
{
    Q_OBJECT
public:
    FileTransfer(PeerLink *link, Discovery *discovery, QObject *parent = nullptr);

    void setDownloadDir(const QString &dir) { m_downloadDir = dir; }
    QString downloadDir() const { return m_downloadDir; }
    void setAutoAccept(bool on) { m_autoAccept = on; } // tests only

    // Sender: registers the files for `recipientId`; returns the parcel to hand to the pet,
    // or an empty object (with `error` set) when the files cannot be sent.
    QJsonObject prepare(const QStringList &paths, const QString &recipientId, QString *error);
    // Sender: chunk requests and the receiver's final answer.
    QJsonObject handle(const QJsonObject &message, const QString &senderId);

    // Receiver: the pet arrived with a parcel from `fromId`.
    void parcelArrived(const QString &fromId, const QString &fromName, const QJsonObject &parcel);

    static QString humanSize(qint64 bytes);

signals:
    void status(const QString &text, double progress); // for the pet's bubble; progress 0..1, or -1
    void received(const QString &text, const QString &folder);  // all files saved
    void notify(const QString &text);                           // tray messages

private:
    struct FileEntry
    {
        QString name;
        qint64 size = 0;
        QString path; // sender: source path; receiver: final saved path
    };
    struct Outgoing
    {
        QString recipient;
        QList<FileEntry> files;
        qint64 created = 0;
    };
    struct Incoming
    {
        QString id, fromId, fromName;
        QList<FileEntry> files;
        int index = 0;          // file being received
        qint64 nextOffset = 0;  // next chunk to request in that file
        qint64 written = 0;     // bytes of that file written so far
        int inflight = 0;       // chunk requests on the wire
        qint64 total = 0;
        qint64 done = 0;
        int retries = 0;
        std::unique_ptr<QFile> part;
        QElapsedTimer sinceStatus;
        QElapsedTimer elapsed;
    };

    void accept(std::shared_ptr<Incoming> in);
    void decline(const QString &fromId, const QString &transferId);
    void pullNext();
    void requestChunk(qint64 offset);
    void failIncoming(const QString &why);
    QString partPath(const Incoming &in) const;
    void expireOutgoing();

    PeerLink *m_link;
    Discovery *m_discovery;
    QString m_downloadDir;
    bool m_autoAccept = false;
    QHash<QString, Outgoing> m_out;
    std::shared_ptr<Incoming> m_in;
};
