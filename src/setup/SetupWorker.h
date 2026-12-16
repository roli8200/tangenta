#pragma once

#include "SetupEngine.h"

#include <QList>
#include <QObject>
#include <QPair>
#include <QString>
#include <QVariant>

#include <atomic>
#include <functional>

namespace vek::setup {

// Der erhöhte Teil des Setups (läuft aus dem geschützten Ordner, den der Stub angelegt hat):
//   1. Windows Installer mit eigener Oberflächen-Rückmeldung (MsiSetExternalUIRecord): Fortschritt, aktuelle Datei,
//      Abbrechen = Zurückrollen
//   2. altes Burn-Setup (bis 0.94) aus «Apps» lösen, ohne die Modelle zu verlieren
//   3. KI-Modelle laden (online, SHA-256 geprüft) bzw. aus dem Paket ablegen (offline), abgewählte entfernen
//   4. Eintrag in «Apps» (Ändern, Deinstallieren → Setup im Zwischenspeicher %ProgramData%\TANGENTA-Setup)
class Worker : public QObject {
    Q_OBJECT
public:
    // payload: Ordner mit dem entpackten Paket; package: Paketdatei (für den Zwischenspeicher)
    Worker(const QString& payload, const QString& package, QObject* parent = nullptr);

    // Mit der Oberfläche über die Pipe; Rückgabe: Exitcode
    int runWithPipe(const QString& pipe);
    // Still (/quiet): Auftrag aus der Befehlszeile
    int runQuiet(const QStringList& args);

    // Ablauf selbst (auch für Tests mit eigenem Ziel): meldet über emitMessage
    Result perform(const Job& job);
    std::function<void(const QJsonObject&)> emitMessage;
    std::atomic<bool> cancelRequested{false};

    // Prüfsumme einer Datei (hex, klein)
    static QString sha256(const QString& path);
    // Pfad für den Zwischenspeicher und den Eintrag in «Apps»
    static QString cacheFolder();
    static QString logFolder();
    // Name des Hilfsprogramms im Zwischenspeicher («Ändern» in «Apps», auch ohne Setup-Kopie)
    static QString helperName() { return QStringLiteral("tangenta-setup-helper.exe"); }

    // Eintrag in «Apps» (HKLM\...\Uninstall\TANGENTA). Mit Setup-Kopie: Entfernen über die Kopie (eigene
    // Oberfläche); ohne: über Windows Installer (MsiExec /X), das braucht kein Setup. «Ändern» immer über das
    // Hilfsprogramm: es startet die Kopie oder fragt nach dem Setup derselben Version bzw. lädt es (SHA-256 geprüft).
    struct AppsInfo {
        QString version, manufacturer, folder, cache, productCode;
        bool keep = true;
        QString setupFile, setupSha256, setupUrl;
        qint64 setupBytes = 0;
        qint64 estimatedBytes = 0;
        QString date; // yyyyMMdd
    };
    static QList<QPair<QString, QVariant>> appsEntry(const AppsInfo& info);

private:
    void report(const QString& kind, const QString& detail, qint64 done = 0, qint64 total = 0);
    void reportProgress(double fraction);
    int runMsi(const Job& job, QString* error);
    void removeLegacyBundle(const Job& job);
    QStringList placeModels(const Job& job, double base, double span);
    // DirectML.dll von nuget.org neben onnxruntime.dll (ROKA 16.12.2026); false = nicht geladen (TANGENTA rechnet dann
    // mit WebGPU oder dem Prozessor und bietet das Laden später an)
    bool placeDirectMl(const Job& job);
    bool registerApps(const Job& job, QString* error);
    void unregisterApps();
    void log(const QString& line);

    QString m_payload;
    QString m_package;
    Manifest m_manifest;
    QString m_logFile;
    double m_lastProgress = -1;
    double m_msiSpan = 1.0;
    qint64 m_lastSent = 0;
};

} // namespace vek::setup
