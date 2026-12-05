#include "Trust.h"
#include "Crypto.h"

#include <QDebug>
#include <QFile>
#include <QSettings>

#ifdef Q_OS_WIN
#include <windows.h>
#include <wincrypt.h>
#endif

namespace {

#ifdef Q_OS_WIN
// DPAPI: encrypted with a key Windows derives from this user's logon credentials. Only this
// Windows account on this machine can decrypt it; a copied settings file is useless elsewhere.
const char kEntropy[] = "lanpet identity v1";

QByteArray protect(const QByteArray &plain)
{
    DATA_BLOB in{DWORD(plain.size()), reinterpret_cast<BYTE *>(const_cast<char *>(plain.constData()))};
    DATA_BLOB entropy{DWORD(sizeof(kEntropy) - 1), reinterpret_cast<BYTE *>(const_cast<char *>(kEntropy))};
    DATA_BLOB out{0, nullptr};
    if (!CryptProtectData(&in, L"lanpet identity", &entropy, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out))
        return QByteArray();
    const QByteArray blob(reinterpret_cast<const char *>(out.pbData), int(out.cbData));
    LocalFree(out.pbData);
    return blob;
}

QByteArray unprotect(const QByteArray &blob)
{
    DATA_BLOB in{DWORD(blob.size()), reinterpret_cast<BYTE *>(const_cast<char *>(blob.constData()))};
    DATA_BLOB entropy{DWORD(sizeof(kEntropy) - 1), reinterpret_cast<BYTE *>(const_cast<char *>(kEntropy))};
    DATA_BLOB out{0, nullptr};
    if (!CryptUnprotectData(&in, nullptr, &entropy, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out))
        return QByteArray();
    const QByteArray plain(reinterpret_cast<const char *>(out.pbData), int(out.cbData));
    SecureZeroMemory(out.pbData, out.cbData);
    LocalFree(out.pbData);
    return plain;
}
#endif

} // namespace

Trust::Trust(QSettings *settings, QObject *parent)
    : QObject(parent)
    , m_settings(settings)
{
    loadIdentity();
    m_public = Crypto::publicKey(m_secret);
    Crypto::signKeyPair(Crypto::hash(QByteArrayLiteral("lanpet-sign-v1") + m_secret), &m_signSecret, &m_signPublic);
    // Before 0.11 computers were paired two by two; now trust comes from the group.
    if (settings->contains("paired/size")) {
        settings->remove("paired");
        qInfo().noquote() << "trust: dropped the old pairings (0.11 uses groups)";
    }
}

void Trust::loadIdentity()
{
    QSettings *settings = m_settings;
    const QByteArray plain = QByteArray::fromBase64(settings->value("identity/secret").toByteArray());
#ifdef Q_OS_WIN
    const QByteArray blob = QByteArray::fromBase64(settings->value("identity/secretDpapi").toByteArray());
    if (!blob.isEmpty()) {
        m_secret = unprotect(blob);
        if (m_secret.size() != 32) {
            // Windows can no longer open it (account reset, profile copied to another PC).
            // Keep the blob for diagnosis and start over with a new identity.
            qWarning().noquote() << "identity: cannot decrypt the protected key; making a new one";
            settings->setValue("identity/secretDpapiUnreadable", blob.toBase64());
            m_secret.clear();
            m_identityReset = true;
        }
    }
#endif
    if (m_secret.size() != 32 && plain.size() == 32)
        m_secret = plain; // older versions stored it in the clear: migrate below
    if (m_secret.size() != 32)
        m_secret = Crypto::random(32);

#ifdef Q_OS_WIN
    const QByteArray sealed = protect(m_secret);
    if (!sealed.isEmpty() && unprotect(sealed) == m_secret) {
        settings->setValue("identity/secretDpapi", sealed.toBase64());
        settings->remove("identity/secret");
        m_storage = QStringLiteral("DPAPI");
    } else { // should not happen; never lose the key over it
        qWarning().noquote() << "identity: DPAPI unavailable, keeping the key in the settings file";
        settings->setValue("identity/secret", m_secret.toBase64());
        m_storage = QStringLiteral("plain");
    }
#else
    settings->setValue("identity/secret", m_secret.toBase64());
    m_storage = QStringLiteral("owner-only file");
#endif
    settings->sync();
#ifndef Q_OS_WIN
    // The settings file holds the private key: readable by this user only.
    QFile::setPermissions(settings->fileName(), QFileDevice::ReadOwner | QFileDevice::WriteOwner);
#endif
}

bool Trust::isTrustedId(const QString &id) const
{
    return !keyForId(id).isEmpty();
}

QString Trust::idForKey(const QByteArray &publicKey) const
{
    for (const Entry &e : m_entries)
        if (e.publicKey == publicKey)
            return e.id;
    return {};
}

QByteArray Trust::keyForId(const QString &id) const
{
    for (const Entry &e : m_entries)
        if (e.id == id)
            return e.publicKey;
    return {};
}

void Trust::setEntries(const QList<Entry> &entries)
{
    bool same = entries.size() == m_entries.size();
    for (int i = 0; same && i < entries.size(); ++i)
        same = entries[i].id == m_entries[i].id && entries[i].publicKey == m_entries[i].publicKey
               && entries[i].name == m_entries[i].name;
    if (same)
        return;
    m_entries = entries;
    emit changed();
}
