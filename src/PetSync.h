#pragma once

#include "PetPacks.h"

#include <QCryptographicHash>
#include <QFile>
#include <QJsonObject>
#include <QObject>

#include <functional>
#include <memory>

class Discovery;
class PeerLink;

// Keeps the pet looking the same on every computer: when the pet arrives wearing a pack this
// computer doesn't have (or has in another version), the pack is pulled from the computer the
// pet came from, over the encrypted PeerLink, and kept in pets/.synced/.
//
//   pack-info  { id, hash }                   -> { files: [{ name, size, sha256 }] }
//   pack-chunk { id, hash, file, offset, len } -> { data }   (base64, at most 512 KB)
//
// The receiver checks every name, size and SHA-256, and that the list adds up to the
// fingerprint it asked for, before the pack is used.
class PetSync : public QObject
{
    Q_OBJECT
public:
    using Lookup = std::function<const PetPack *(const QString &id, const QString &hash)>;

    PetSync(PeerLink *link, Discovery *discovery, Lookup lookup, const QString &syncedRoot, QObject *parent = nullptr);

    QJsonObject handle(const QJsonObject &message, const QString &senderId); // sender side
    void fetch(const QString &id, const QString &hash, const QString &fromId); // receiver side
    bool busyWith(const QString &id, const QString &hash) const;

signals:
    void fetched(const QString &id, const QString &hash, const QString &dir);
    void failed(const QString &id, const QString &hash, const QString &why);

private:
    struct Job
    {
        QString id, hash, fromId, address, tmpDir;
        QList<PackFile> files;
        int index = 0;
        qint64 offset = 0;
        int retries = 0;
        std::unique_ptr<QFile> out;
        std::unique_ptr<QCryptographicHash> sha;
    };
    void requestInfo();
    void pullNext();
    void finish();
    void fail(const QString &why);
    void prune(const QString &keep);

    PeerLink *m_link;
    Discovery *m_discovery;
    Lookup m_lookup;
    QString m_root;
    std::unique_ptr<Job> m_job;
};
