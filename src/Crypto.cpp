#include "Crypto.h"

#include "monocypher.h"

#include <QRandomGenerator>
#include <QVector>

#include <algorithm>
#include <cstring>

namespace {
const uint8_t *u8(const QByteArray &b) { return reinterpret_cast<const uint8_t *>(b.constData()); }
uint8_t *u8(QByteArray &b) { return reinterpret_cast<uint8_t *>(b.data()); }
} // namespace

namespace Crypto {

QByteArray random(int size)
{
    // QRandomGenerator::system() reads the operating system's cryptographic RNG.
    QVector<quint32> words((size + 3) / 4);
    QRandomGenerator::system()->fillRange(words.data(), words.size());
    QByteArray out(reinterpret_cast<const char *>(words.constData()), size);
    std::fill(words.begin(), words.end(), 0u);
    return out;
}

QByteArray publicKey(const QByteArray &secret)
{
    QByteArray pub(32, '\0');
    if (secret.size() == 32)
        crypto_x25519_public_key(u8(pub), u8(secret));
    return pub;
}

QByteArray sharedSecret(const QByteArray &secret, const QByteArray &pub)
{
    QByteArray shared(32, '\0');
    if (secret.size() == 32 && pub.size() == 32)
        crypto_x25519(u8(shared), u8(secret), u8(pub));
    return shared;
}

QByteArray hash(const QByteArray &data, int size)
{
    QByteArray out(size, '\0');
    crypto_blake2b(u8(out), size_t(size), u8(data), size_t(data.size()));
    return out;
}

QByteArray seal(const QByteArray &key, const QByteArray &plain, const QByteArray &ad)
{
    if (key.size() != 32)
        return {};
    QByteArray out(24 + 16 + plain.size(), '\0');
    const QByteArray nonce = random(24);
    memcpy(out.data(), nonce.constData(), 24);
    crypto_aead_lock(u8(out) + 40, u8(out) + 24, u8(key), u8(nonce), u8(ad), size_t(ad.size()), u8(plain),
                     size_t(plain.size()));
    return out;
}

bool open(const QByteArray &key, const QByteArray &sealed, const QByteArray &ad, QByteArray *plain)
{
    if (key.size() != 32 || sealed.size() < 40)
        return false;
    QByteArray out(sealed.size() - 40, '\0');
    const int rc = crypto_aead_unlock(u8(out), u8(sealed) + 24, u8(key), u8(sealed), u8(ad), size_t(ad.size()),
                                      u8(sealed) + 40, size_t(out.size()));
    if (rc != 0)
        return false;
    *plain = out;
    return true;
}

void signKeyPair(const QByteArray &seed, QByteArray *secret, QByteArray *pub)
{
    QByteArray s(64, '\0'), p(32, '\0');
    if (seed.size() == 32) {
        QByteArray copy = seed; // (Monocypher wipes the seed it is given)
        copy.detach();
        crypto_eddsa_key_pair(u8(s), u8(p), u8(copy));
    }
    *secret = s;
    *pub = p;
}

QByteArray sign(const QByteArray &secret, const QByteArray &message)
{
    QByteArray sig(64, '\0');
    if (secret.size() == 64)
        crypto_eddsa_sign(u8(sig), u8(secret), u8(message), size_t(message.size()));
    return sig;
}

bool verify(const QByteArray &pub, const QByteArray &message, const QByteArray &sig)
{
    return pub.size() == 32 && sig.size() == 64
           && crypto_eddsa_check(u8(sig), u8(pub), u8(message), size_t(message.size())) == 0;
}

void wipe(QByteArray &secret)
{
    if (!secret.isEmpty())
        crypto_wipe(secret.data(), size_t(secret.size()));
    secret.clear();
}

QString sasCode(const QByteArray &transcript)
{
    const QByteArray h = hash(transcript, 8);
    quint64 v = 0;
    for (int i = 0; i < 8; ++i)
        v = (v << 8) | quint8(h[i]);
    const QString digits = QStringLiteral("%1").arg(v % 1000000, 6, 10, QLatin1Char('0'));
    return digits.left(3) + QLatin1Char(' ') + digits.mid(3);
}

} // namespace Crypto
