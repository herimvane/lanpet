#pragma once

#include <QByteArray>
#include <QList>
#include <QObject>
#include <QString>

class QSettings;

// This computer's long-term key pairs (X25519 for encryption, Ed25519 for signing group records,
// both from one stored secret), and the computers it talks to. Since 0.11 that list is not
// stored here: it is whoever the group says (members, applicants), set by Group.
// A message is only accepted when it was encrypted with a key on this list.
class Trust : public QObject
{
    Q_OBJECT
public:
    struct Entry
    {
        QString id;
        QString name;
        QByteArray publicKey;
    };

    explicit Trust(QSettings *settings, QObject *parent = nullptr);

    const QByteArray &publicKey() const { return m_public; }
    const QByteArray &secretKey() const { return m_secret; }
    const QByteArray &signPublic() const { return m_signPublic; }
    const QByteArray &signSecret() const { return m_signSecret; }
    // true when the stored key could not be decrypted and a new one was made (re-pair needed)
    bool identityReset() const { return m_identityReset; }
    QString keyStorage() const { return m_storage; } // "DPAPI", "owner-only file", "plain"

    bool isTrustedId(const QString &id) const;
    QString idForKey(const QByteArray &publicKey) const; // empty when not trusted
    QByteArray keyForId(const QString &id) const;        // empty when not trusted
    QList<Entry> entries() const { return m_entries; }

    void setEntries(const QList<Entry> &entries); // the computers to talk to now

signals:
    void changed();

private:
    void loadIdentity();

    QSettings *m_settings;
    QByteArray m_secret;
    QByteArray m_public;
    QByteArray m_signSecret;
    QByteArray m_signPublic;
    QString m_storage;
    bool m_identityReset = false;
    QList<Entry> m_entries;
};
