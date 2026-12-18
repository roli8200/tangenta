#pragma once

#include <QList>
#include <QString>
#include <QStringList>

namespace vek::setup {

// Inhalt des Setup-Pakets (ui/setup-manifest.json, erzeugt von tools/package-windows.ps1): Version, Grösse des
// Programms, KI-Modelle (aus src/core/Matting.cpp), Schriftfamilien (Gruppen wie BundledFontIndex), Vorlagen nach
// Sprache und Kategorie, Bilder der Bilderschau.

struct ModelInfo {
    QString id;      // Funktion in Matting.cpp (lineArtModel, defaultModel, …)
    QString file;    // Dateiname in <Zielordner>\models
    QString name;
    QString url;     // leer: kommt mit dem Programm (AdaIN)
    QString sha256;
    QString license;
    QString group;   // Drawing, Matting, Style, Upscale, … (Schalter Install<Gruppe>Models)
    qint64 bytes = 0;
    bool always = false; // immer installiert (im MSI)
};

struct FontInfo {
    QString name;
    QString category; // san, ser, dis, hand, tech, dek, hist
    QString license;
    QString preview;  // Teilschrift mit den Zeichen des Namens (ui/…), leer = keine
    QString previewFamily; // Familienname der Teilschrift nach dem Laden (setzt das Setup)
    qint64 bytes = 0;
    int faces = 0;
    QStringList files; // Dateinamen der Schnitte (Auswahl des alten Setups aus Software\TANGENTA\InstalledFonts)
};

struct TemplateInfo {
    QString lang;     // de, en, fr, it
    QString category; // Schlüssel (englischer Ordnername, z.B. Business-Cards)
    QString folder;   // Ordnername in dieser Sprache
    int count = 0;
    qint64 bytes = 0;
};

// Sprachpaket des Programms (lang/<code>.rcc), im Setup wählbar (ROKA 18.12.2026). Deutsch (Quellsprache, Rückfall der
// Hilfe) ist immer dabei und steht nicht in der Liste.
struct UiLanguageInfo {
    QString code; // en, fr, it, es, pt, zh
    qint64 bytes = 0;
};

struct Slide {
    QString image;   // relativ zum ui-Ordner
    QString caption; // Schlüssel des Bildtexts (SetupTexts)
    QString lang;    // leer = alle Sprachen, sonst nur diese
};

struct Manifest {
    QString product = QStringLiteral("TANGENTA");
    QString version;
    QString upgradeCode;
    QString productCode; // des MSI im Paket: gleiche Version mit anderem Code = neu gebaut → Aktualisieren
    QString variant; // online (Modelle werden geladen) oder offline (Modelle im Paket)
    QString msi;     // Name des MSI im Paket
    QString manufacturer;
    QString setupFile; // Name des Setups dieser Fassung im Release (TANGENTA-0.95-x64-setup[-offline].exe)
    QString setupUrl;  // Herkunft zum Laden, wenn «Ändern» ohne Kopie das Setup braucht
    qint64 programBytes = 0;
    int build = 0;   // Baunummer (4. Feld der Dateiversion), 0 = unbekannt
    bool directMlEmbedded = false; // offline: DirectML.dll und Lizenz im Paket (directml/…, ROKA 18.12.2026)
    QList<ModelInfo> models;
    QList<FontInfo> fonts;
    QList<TemplateInfo> templates;
    QList<UiLanguageInfo> uiLanguages;
    QList<Slide> slides;
    QString folder; // Ordner, aus dem das Manifest gelesen wurde (ui)

    bool offline() const { return variant == QLatin1String("offline"); }
    // Name und Herkunft des Setups; fehlen sie im Manifest: Release auf GitHub
    QString setupFileName() const;
    QString setupDownloadUrl() const;
    QStringList templateLanguages() const;  // in Paketreihenfolge
    QStringList templateCategories() const; // Schlüssel, sortiert
    QStringList uiLanguageCodes() const;    // wählbare Sprachen des Programms in Paketreihenfolge (ohne de)
    QStringList modelGroups() const;
    const ModelInfo* model(const QString& file) const;
    const FontInfo* font(const QString& name) const;

    static Manifest load(const QString& path, QString* error = nullptr);
    static Manifest fromJson(const QByteArray& json, QString* error = nullptr);
};

} // namespace vek::setup
