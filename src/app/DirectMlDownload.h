#pragma once

#include <QByteArray>
#include <QString>
#include <QStringList>

#include <functional>

class QNetworkAccessManager;

namespace vek::directml {

// DirectML.dll für die KI auf der Grafikkarte (ROKA 16.12.2026): Microsoft-Lizenz, nicht quelloffen, darum nicht in den
// signierten Paketen. Setup, MSI (tangenta-msi.dll) und Programm laden sie bei Bedarf aus dem NuGet-Paket
// Microsoft.AI.DirectML auf nuget.org: per HTTP-Teilabruf nur den Eintrag der DLL (und der Lizenz), sonst das ganze
// Paket, und prüfen Grösse und SHA-256. Quelle und Prüfsummen: packaging/third-party-downloads.json →
// generated/directml-source.h (CMakeLists.txt).
struct Source {
    QString version;
    QString url;            // NuGet-Paket (.nupkg = ZIP)
    qint64 packageBytes = 0;
    QString entry;          // bin/x64-win/DirectML.dll
    QByteArray sha256;      // der DLL (hex, klein)
    qint64 bytes = 0;
    qint64 packed = 0;      // komprimiert im Paket (für die Anzeige «… MB laden»)
    QString licenseEntry;   // LICENSE.txt
    QByteArray licenseSha256;
    qint64 licenseBytes = 0;
    QString licenseFile;    // Name neben der DLL: DirectML-LICENSE.txt
};

// Die festen Angaben aus directml-source.h
Source source();
inline QString dllName() { return QStringLiteral("DirectML.dll"); }

// Liegt in folder eine DirectML.dll mit der richtigen Grösse und Prüfsumme?
bool present(const QString& folder, const Source& s = source());

// DirectML.dll und die Lizenz nach folder legen (erst geprüft, dann unter ihrem Namen). progress(erledigt, gesamt) in
// Bytes; cancelled() bricht ab; log bekommt Zeilen fürs Protokoll (Teilabruf oder ganzes Paket, Fehler). Synchron mit
// eigener Ereignisschleife: im Setup im erhöhten Teil, im Programm mit Fortschrittsfenster.
bool fetch(QNetworkAccessManager* net, const QString& folder, const Source& s,
           const std::function<void(qint64, qint64)>& progress, const std::function<bool()>& cancelled, QString* error,
           QStringList* log = nullptr);

} // namespace vek::directml
