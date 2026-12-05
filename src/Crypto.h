#pragma once

#include <QByteArray>
#include <QString>

// Thin Qt wrappers over Monocypher (X25519, XChaCha20-Poly1305, BLAKE2b).
namespace Crypto {

QByteArray random(int size); // from the OS CSPRNG

QByteArray publicKey(const QByteArray &secret32);                                // X25519
QByteArray sharedSecret(const QByteArray &secret32, const QByteArray &public32); // X25519
QByteArray hash(const QByteArray &data, int size = 32);                         // BLAKE2b

// Authenticated encryption with a random 24-byte nonce. Output: nonce | mac | ciphertext.
QByteArray seal(const QByteArray &key32, const QByteArray &plain, const QByteArray &ad);
bool open(const QByteArray &key32, const QByteArray &sealed, const QByteArray &ad, QByteArray *plain);

// Ed25519 signatures. The 64-byte secret comes from a 32-byte seed.
void signKeyPair(const QByteArray &seed32, QByteArray *secret64, QByteArray *public32);
QByteArray sign(const QByteArray &secret64, const QByteArray &message);                  // 64 bytes
bool verify(const QByteArray &public32, const QByteArray &message, const QByteArray &sig64);

void wipe(QByteArray &secret);

QString sasCode(const QByteArray &transcript); // six digits, "123 456"

} // namespace Crypto
