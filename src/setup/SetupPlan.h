#pragma once

#include "SetupManifest.h"

#include <QList>
#include <QMap>
#include <QPair>
#include <QSet>
#include <QString>
#include <QStringList>

namespace vek::setup {

enum class Action { Install, Upgrade, Modify, Repair, Uninstall };

// Was auf dem Rechner schon installiert ist (SetupSystem::detect liest es aus Windows Installer und der Registry)
struct InstalledState {
    bool installed = false;      // ein TANGENTA-MSI mit unserem UpgradeCode
    QString version;
    QString productCode;
    QString folder;              // HKLM\Software\TANGENTA InstallFolder
    QString fonts;               // FontSelection (FONTS der letzten Installation), leer = unbekannt
    QString templateLangs;       // TemplateLanguages
    QString templateCats;        // TemplateCategories
    QStringList models;          // Modelldateien in <Zielordner>\models
    bool desktopShortcut = false;
    bool associate = true;
    int updateCheck = -1;        // UpdateCheck (Wahl der letzten Installation): 1, 0, -1 = noch nie gefragt
    bool gpu = false;            // Grafikkarte da (DXGI, ohne Software-Grafik): DirectML lohnt sich
    QString legacyBundleKey;     // altes Burn-Setup (bis 0.94) in «Apps», Registry-Schlüssel
    QString legacyQuietUninstall;
    bool sameVersion = false;
    bool newerInstalled = false;
    bool setupKept = true;       // Setup-Kopie im Zwischenspeicher (KeepSetup im «Apps»-Eintrag; fehlt er: ja)
};

// Auswahl im Setup und was daraus folgt: MSI-Eigenschaften, FONTS-Angabe, Platzbedarf. Ohne Oberfläche, damit die
// stille Installation (Befehlszeile) und die Tests dasselbe rechnen wie die Seiten.
class SetupPlan {
public:
    explicit SetupPlan(Manifest manifest = {});

    const Manifest& manifest() const { return m_manifest; }
    const InstalledState& installed() const { return m_installed; }
    // Stand des Rechners übernehmen: Aktion (Neu, Aktualisieren, Ändern) und Vorauswahl aus der letzten Installation
    void setInstalled(const InstalledState& state);
    // Vorgaben mit Oberfläche (nach setInstalled, vor der Befehlszeile): Desktop-Verknüpfung beim Neuinstallieren
    // vorgewählt (ROKA 15.12.2026); beim Aktualisieren und Ändern bleibt die bisherige Wahl. Still gilt weiter
    // DesktopShortcut=0 wie dokumentiert.
    void applyInteractiveDefaults();
    // Sprache der Windows-Oberfläche (de, en, …): Vorlagen der typischen Installation
    void setUiLanguage(const QString& language);
    QString uiLanguage() const { return m_uiLanguage; }

    Action action = Action::Install;
    bool typical = true;
    QString folder;
    bool desktopShortcut = false;
    bool associate = true;
    // Automatisch nach neuen Versionen suchen (ROKA 16.12.2026): Wahl auf der Seite Zielordner und Optionen, ans MSI als
    // UPDATECHECK=1|0; das Programm fragt dann nicht mehr. Vorgabe ja, beim Aktualisieren die bisherige Wahl.
    bool updateCheck = true;
    // DirectML.dll für die KI auf der Grafikkarte von nuget.org laden (ROKA 16.12.2026, nicht im Paket): Vorgabe ja, wenn
    // eine Grafikkarte da ist und das Setup online ist. Das Setup lädt selbst (Fortschritt, Protokoll) und gibt dem MSI
    // DIRECTML=0; still DIRECTML=0|1. Liegt sie schon da, lädt das Setup nichts (SetupWorker prüft nach dem MSI: eine
    // ältere Fassung mit eingebauter DLL entfernt sie beim Aktualisieren). Gehört zur typischen Auswahl.
    bool directMl = false;
    bool directMlAvailable() const; // Grafikkarte da und nicht offline
    QSet<QString> models;        // gewählte Modelldateien (ohne die immer installierten)
    QSet<QString> fonts;         // gewählte Familien
    QSet<QString> templateLangs; // de, en, fr, it
    QSet<QString> templateCats;  // Kategorie-Schlüssel
    QMap<QString, QString> extraProperties; // weitere PROPERTY=Wert von der Befehlszeile, unverändert ans MSI
    // Setup-Dateien für spätere Änderungen behalten (ROKA 15.12.2026, Vorgabe ja; still KEEPSETUP=0). Ohne Kopie fragt
    // «Ändern» in «Apps» nach dem Setup derselben Version oder lädt es (SETUPURL) und prüft den SHA-256.
    bool keepSetup = true;
    qint64 setupBytes = 0;       // Grösse der Kopie (Paketdatei), für die Anzeige und den Platzbedarf
    QString setupUrl;            // SETUPURL=…: Herkunft des Setups für «Ändern» ohne Kopie; leer = Release auf GitHub

    // Typische Installation: alle Modelle, alle Schriften, Vorlagen in der Sprache von Windows (sonst en, dann de)
    void applyTypical();
    // «Zurücksetzen»: neu wie typisch, beim Ändern wie installiert
    void reset();
    void selectFonts(const QStringList& names, bool on);
    void selectAllFonts(bool on);
    void selectRecommendedFonts();
    void selectAllModels(bool on);

    QStringList fontFamilies() const; // alle Familien des Pakets
    QString fontsSpec() const;        // FONTS=… (All, None, Gruppen + Familien)
    QString templateLangSpec() const; // TEMPLATELANG=… (All, None, de,fr)
    QString templateCatSpec() const;  // TEMPLATECATS=… (All, None, Kategorien)
    QStringList selectedModelFiles() const;  // zu ladende bzw. abzulegende Modelle
    QStringList removedModelFiles() const;   // beim Ändern abgewählt

    qint64 programBytes() const;
    qint64 fontBytes() const;
    qint64 templateBytes() const;
    qint64 templateBytes(const QString& lang, const QString& category) const;
    qint64 modelBytes() const;
    qint64 totalBytes() const;
    qint64 downloadBytes() const; // online: zu ladende Modelle
    qint64 setupCopyBytes() const; // neu abzulegende Setup-Kopie (0, wenn keine oder schon vorhanden)
    // Platzbedarf je Laufwerk: Programm und Modelle im Zielordner, Schriften und Vorlagen auf dem Systemlaufwerk
    QList<QPair<QString, qint64>> needs(const QString& systemRoot = QStringLiteral("C:/")) const;

    // Eigenschaften fürs MSI (Reihenfolge fest) und die Befehlszeile für MsiInstallProduct
    QList<QPair<QString, QString>> msiProperties() const;
    QString msiCommandLine() const;
    static QString quoteProperty(const QString& value);

    // Stille Installation: Schalter und PROPERTY=Wert (wie beim alten Setup.exe und beim MSI). false bei Fehlern.
    bool applyCommandLine(const QStringList& args, QStringList* errors = nullptr);
    // Typische Vorlagensprache: erste passende aus uiLanguages, sonst en, sonst de, sonst die erste vorhandene
    static QString typicalTemplateLanguage(const QStringList& uiLanguages, const QStringList& available);
    static QString defaultFolder();

private:
    QList<QPair<QString, QString>> familyList() const; // Name, Kategorie
    Manifest m_manifest;
    InstalledState m_installed;
    QString m_uiLanguage = QStringLiteral("en");
};

} // namespace vek::setup
