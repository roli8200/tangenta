#include "Ed25519.h"

#include <QCryptographicHash>
#include <QMutex>
#include <QMutexLocker>
#include <QRandomGenerator>
#include <QStringList>

#include <cstring>

extern "C" {
#include "tweetnacl.h"
}

namespace {
// TweetNaCl holt den geheimen Startwert in crypto_sign_keypair über randombytes(). Für fromSeed() liefert diese
// Funktion den vorgegebenen Wert statt Zufall; die Sperre schützt den Umweg vor gleichzeitigen Aufrufen.
QMutex g_seedLock;
const unsigned char* g_seed = nullptr;
} // namespace

extern "C" void randombytes(unsigned char* out, unsigned long long n)
{
    if (g_seed) {
        std::memcpy(out, g_seed, size_t(n));
        return;
    }
    QRandomGenerator* rng = QRandomGenerator::system();
    for (unsigned long long i = 0; i < n; ++i)
        out[i] = static_cast<unsigned char>(rng->generate() & 0xff);
}

namespace vek::ed25519 {

namespace {
KeyPair keypair(const unsigned char* seed)
{
    QMutexLocker lock(&g_seedLock);
    g_seed = seed;
    KeyPair k;
    k.publicKey.resize(PublicKeySize);
    k.secretKey.resize(SecretKeySize);
    crypto_sign_keypair(reinterpret_cast<unsigned char*>(k.publicKey.data()), reinterpret_cast<unsigned char*>(k.secretKey.data()));
    g_seed = nullptr;
    return k;
}
} // namespace

KeyPair generate()
{
    return keypair(nullptr);
}

KeyPair fromSeed(const QByteArray& seed)
{
    if (seed.size() != SeedSize)
        return {};
    return keypair(reinterpret_cast<const unsigned char*>(seed.constData()));
}

QByteArray sign(const QByteArray& message, const QByteArray& secretKey)
{
    if (secretKey.size() != SecretKeySize)
        return {};
    QByteArray signedMessage(message.size() + SignatureSize, Qt::Uninitialized);
    unsigned long long length = 0;
    crypto_sign(reinterpret_cast<unsigned char*>(signedMessage.data()), &length, reinterpret_cast<const unsigned char*>(message.constData()),
                static_cast<unsigned long long>(message.size()), reinterpret_cast<const unsigned char*>(secretKey.constData()));
    return signedMessage.left(SignatureSize);
}

bool verify(const QByteArray& message, const QByteArray& signature, const QByteArray& publicKey)
{
    if (signature.size() != SignatureSize || publicKey.size() != PublicKeySize)
        return false;
    // crypto_sign_open erwartet Signatur und Nachricht hintereinander
    const QByteArray signedMessage = signature + message;
    QByteArray out(signedMessage.size(), Qt::Uninitialized);
    unsigned long long length = 0;
    return crypto_sign_open(reinterpret_cast<unsigned char*>(out.data()), &length, reinterpret_cast<const unsigned char*>(signedMessage.constData()),
                            static_cast<unsigned long long>(signedMessage.size()), reinterpret_cast<const unsigned char*>(publicKey.constData()))
           == 0;
}

QString fingerprint(const QByteArray& publicKey)
{
    if (publicKey.isEmpty())
        return {};
    const QString hex = QString::fromLatin1(QCryptographicHash::hash(publicKey, QCryptographicHash::Sha256).left(8).toHex()).toUpper();
    QStringList groups;
    for (int i = 0; i < hex.size(); i += 4)
        groups << hex.mid(i, 4);
    return groups.join(QLatin1Char(' '));
}

} // namespace vek::ed25519
