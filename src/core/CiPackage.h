#pragma once

#include "Color.h"
#include "StyleSheet.h"

#include <QByteArray>
#include <QDateTime>
#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QMap>
#include <QString>

#include <optional>

namespace vek::ci {

// CI-Paket (.vci, ROKA 07.12.2026): das Erscheinungsbild eines Kunden, Projekts oder einer Publikation als eigene
// Datei. Gleicher ZIP-Container wie .vek:
//
//   mimetype         application/x-tangenta-ci, unkomprimiert, erster Eintrag
//   manifest.json    {"format": "tangenta-ci", "version": 1, "generator", "id", "name", "level", "ciVersion"}
//   ci.json          das Paket (Package::toJson)
//   images/<sha1>.*  Bilder der Logos und der Masterseite, unverändert
//   signature.json   {"algorithm": "Ed25519", "publicKey", "signature", "signer", "signed"} (nur signierte Pakete)
//
// Ebenen bilden eine Kaskade Kunde → Projekt → Publikation (CiCascade.h): jedes Paket verweist auf sein
// übergeordnetes, eine tiefere Ebene ergänzt Elemente oder übersteuert gleichnamige, ein gesperrtes Element kann
// darunter niemand übersteuern.

enum class Level { Customer = 0, Project = 1, Publication = 2 };
QString levelKey(Level level); // "customer", "project", "publication"
std::optional<Level> levelFromKey(const QString& key);
QString levelName(Level level); // «Kunde», «Projekt», «Publikation»

// Arten von CI-Elementen. Je Element: Name bzw. Rolle, Sperre und ein Wert je Art:
//  Color      {"color": "#rrggbb"}
//  Paragraph  Absatzstil wie in StyleSheet::toJson ohne Namen: {"chars", "paragraph", "next"}
//  Character  Zeichenstil: {"chars"}
//  Font       erlaubte Schriftfamilie: {"family"}
//  Logo       Vektorobjekte bzw. Bilder: {"objects": [Knoten als JSON], "size": [w, h]}
//  Variable   Textvariable: {"text"}
//  Page       Seitenformat, Satzspiegel, Raster: {"width", "height", "top", "bottom", "inner", "outer", "columns",
//             "gutter", "baseline", "baselineTop", "grid"} (mm; 0 = keine Angabe)
//  Master     Masterseite: {"layers": [{"name", "objects": [...]}]}
//  Template   Vorlage (Verweis): {"path" (relativ zum Paket oder absolut), "title"}
enum class Kind { Color, Paragraph, Character, Font, Logo, Variable, Page, Master, Template };
const QList<Kind>& allKinds();
QString kindKey(Kind kind);
std::optional<Kind> kindFromKey(const QString& key);
QString kindName(Kind kind);       // «Farbe», «Absatzstil» …
QString kindPluralName(Kind kind); // «Farben», «Absatzstile» …

struct Element {
    Kind kind = Kind::Color;
    QString name;
    bool locked = false;
    QJsonObject value;

    QJsonObject toJson() const;
    static std::optional<Element> fromJson(const QJsonObject& json);
    friend bool operator==(const Element&, const Element&) = default;

    // Werte je Art
    static Element makeColor(const QString& name, const Color& color, bool locked = false);
    static Element makeParagraph(const ParagraphStyle& style, bool locked = false);
    static Element makeCharacter(const CharacterStyle& style, bool locked = false);
    static Element makeFont(const QString& role, const QString& family, bool locked = false);
    static Element makeVariable(const QString& name, const QString& text, bool locked = false);
    std::optional<Color> color() const;
    ParagraphStyle paragraphStyle() const;
    CharacterStyle characterStyle() const;
    QString family() const;
    QString text() const;
    // Kurzbeschreibung für Listen («#c8102e», «Source Sans 3, 24 pt», «A4 hoch, Ränder 20/15 mm» …)
    QString summary() const;
};

// Seitenformat und Satzspiegel (Kind::Page)
struct PageSetup {
    double width = 210.0, height = 297.0;
    double top = 0, bottom = 0, inner = 0, outer = 0; // Ränder (mm), 0 = keine Hilfslinie
    int columns = 1;
    double gutter = 0;
    double baseline = 0, baselineTop = 0; // Grundlinienraster (mm), 0 = keines
    double grid = 0;                      // Dokumentraster (mm), 0 = unverändert
    QJsonObject toJson() const;
    static PageSetup fromJson(const QJsonObject& json);
    friend bool operator==(const PageSetup&, const PageSetup&) = default;
};

// Verweis auf das übergeordnete CI
struct ParentRef {
    QString id;   // Kennung (UUID)
    QString name; // Anzeigename beim Verknüpfen
    QString path; // relativ zur Paketdatei oder absolut; gesucht wird auch der Dateiname im globalen CI-Ordner
    bool isEmpty() const { return id.isEmpty() && path.isEmpty(); }
    friend bool operator==(const ParentRef&, const ParentRef&) = default;
};

struct Signature {
    QByteArray publicKey;
    QByteArray signature;
    QString signer;
    QDateTime signedAt;
    bool isEmpty() const { return signature.isEmpty(); }
};

enum class SignatureState { Unsigned, Valid, Tampered };

struct Package {
    QString id;
    QString name;
    Level level = Level::Customer;
    int version = 0; // steigt bei jedem Speichern
    QString description;
    ParentRef parent;
    bool foreignColors = true; // CI-fremde Farben erlaubt
    bool foreignFonts = true;  // CI-fremde Schriften erlaubt
    // Absatzstil für neuen Text in Dokumenten mit diesem CI (leer = von oben bzw. automatisch, Link::baseParagraphStyle)
    QString baseStyle;
    // Öffentliche Schlüssel (32 Bytes), denen dieses CI für die Pakete darunter vertraut (z.B. der Agentur)
    QList<QByteArray> trustedKeys;
    QList<Element> elements;

    // Nur im Speicher, beim Laden gesetzt
    QString file;
    QByteArray fileHash; // SHA-256 der Datei
    Signature signature;
    SignatureState signatureState = SignatureState::Unsigned;

    // Neues Paket mit frischer Kennung
    static Package create(const QString& name, Level level);

    const Element* find(Kind kind, const QString& name) const;
    Element* find(Kind kind, const QString& name);
    // Element ersetzen (gleiche Art und gleicher Name) oder anhängen
    void put(const Element& element);
    bool remove(Kind kind, const QString& name);
    QList<Element> elementsOf(Kind kind) const;

    // Inhalt ohne Signatur und ohne die Felder «nur im Speicher»
    QJsonObject toJson() const;
    static Package fromJson(const QJsonObject& json);
};

inline constexpr char MimeType[] = "application/x-tangenta-ci";
inline constexpr char FileSuffix[] = "vci";
inline constexpr char KeySuffix[] = "vcikey";
inline constexpr int FormatVersion = 1;

// Speichern: version + 1. Mit secretKey (64 Bytes) wird signiert; signer ist der Name in der Signatur.
QByteArray saveToBytes(Package& package, const QByteArray& secretKey = {}, const QString& signer = {}, QString* error = nullptr);
bool save(Package& package, const QString& path, const QByteArray& secretKey = {}, const QString& signer = {},
          QString* error = nullptr);
// Laden prüft die Signatur (signatureState); ob das Paket angenommen wird, entscheidet die Vertrauensregel
std::optional<Package> loadFromBytes(const QByteArray& data, QString* error = nullptr);
std::optional<Package> load(const QString& path, QString* error = nullptr);
// manifest.json ohne das ganze Paket (Liste im globalen CI-Ordner)
QJsonObject manifest(const QString& path);

// Kanonischer Inhalt, über den signiert wird: Kopfzeile «TANGENTA-CI 1», dann je Eintrag des Containers ausser
// mimetype und signature.json, nach Namen sortiert, «<Name> <SHA-256 hex>». Damit sind ci.json, Manifest und alle
// Bilder bytegenau abgedeckt; ein verändertes oder dazugelegtes Bild bricht die Signatur ebenso wie ein Farbwert.
QByteArray canonicalContent(const QMap<QString, QByteArray>& entries);

// Schlüsseldatei (.vcikey, nur Intake): {"format": "tangenta-ci-key", "publicKey", "secretKey", "signer"}
struct KeyFile {
    QByteArray publicKey;
    QByteArray secretKey;
    QString signer;
};
bool saveKeyFile(const KeyFile& key, const QString& path, QString* error = nullptr);
std::optional<KeyFile> loadKeyFile(const QString& path, QString* error = nullptr);
// Öffentlicher Schlüssel als Text (Base64) und zurück; Listen getrennt durch Komma, Strichpunkt oder Leerraum
QString keyToText(const QByteArray& publicKey);
QList<QByteArray> keysFromText(const QString& text);

// Vertrauen (ROKA 07.12.): signiert und verändert → immer abgelehnt; RequireSignedCi → unsigniert oder mit
// unbekanntem Schlüssel abgelehnt; sonst unsigniert erlaubt
enum class Trust { Unsigned, Trusted, UnknownKey, Tampered };
struct TrustPolicy {
    QList<QByteArray> trustedKeys; // global (HKLM/ini/plist TrustedCiKeys)
    bool requireSigned = false;    // RequireSignedCi=1
};
Trust trustOf(const Package& package, const QList<QByteArray>& trustedKeys);
// inherited: Schlüssel, denen die übergeordneten (angenommenen) Pakete vertrauen
bool accept(const Package& package, const TrustPolicy& policy, const QList<QByteArray>& inherited, Trust* trust = nullptr,
            QString* reason = nullptr);
QString trustText(Trust trust);

} // namespace vek::ci
