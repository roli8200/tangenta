#pragma once

#include <QByteArray>
#include <QString>

namespace vek::ed25519 {

// Ed25519-Signaturen (RFC 8032) über TweetNaCl (third_party/tweetnacl, gemeinfrei). Für die Signatur der CI-Pakete
// (ROKA 07.12.2026): Intake signiert, TANGENTA prüft. Schlüssel und Signaturen als Rohbytes.
inline constexpr int PublicKeySize = 32;
inline constexpr int SecretKeySize = 64; // Startwert (32) + öffentlicher Schlüssel (32), wie bei NaCl
inline constexpr int SeedSize = 32;
inline constexpr int SignatureSize = 64;

struct KeyPair {
    QByteArray publicKey;
    QByteArray secretKey;
    bool isValid() const { return publicKey.size() == PublicKeySize && secretKey.size() == SecretKeySize; }
};

// Neues Schlüsselpaar aus dem Zufall des Systems
KeyPair generate();
// Schlüsselpaar aus einem festen Startwert (32 Bytes; Tests, Wiederherstellen)
KeyPair fromSeed(const QByteArray& seed);
// Signatur (64 Bytes) über message; leer bei ungültigem Schlüssel
QByteArray sign(const QByteArray& message, const QByteArray& secretKey);
bool verify(const QByteArray& message, const QByteArray& signature, const QByteArray& publicKey);
// Kurzer Fingerabdruck eines öffentlichen Schlüssels zum Vergleichen von Auge: «A1B2 C3D4 E5F6 0718»
// (die ersten 8 Bytes von SHA-256)
QString fingerprint(const QByteArray& publicKey);

} // namespace vek::ed25519
