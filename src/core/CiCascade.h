#pragma once

#include "CiPackage.h"
#include "Node.h"

#include <functional>

namespace vek {
class Document;
class DrawObject;
}

namespace vek::ci {

// Kaskade (ROKA 07.12.2026): Kunde → Projekt → Publikation. Die Ebenen werden von oben nach unten zusammengeführt:
// eine tiefere Ebene ergänzt Elemente oder übersteuert gleichnamige (gleiche Art und gleicher Name); ein oben
// gesperrtes Element bleibt, wie es ist, die Übersteuerung wird als Konflikt gemeldet. Fremde Farben bzw. Schriften
// sind verboten, sobald eine Ebene sie verbietet.

struct Origin {
    QString id;
    QString name;
    Level level = Level::Customer;
    friend bool operator==(const Origin&, const Origin&) = default;
};

struct ResolvedElement {
    Element element;
    Origin origin;            // CI, aus dem der gültige Wert stammt
    QList<Origin> overridden; // höhere Ebenen, deren gleichnamiges Element übersteuert wurde
    // «Kunde Muster AG, gesperrt», «Projekt Herbst (übersteuert Kunde)»
    QString originText() const;
    QJsonObject toJson() const;
    static std::optional<ResolvedElement> fromJson(const QJsonObject& json);
    friend bool operator==(const ResolvedElement&, const ResolvedElement&) = default;
};

// Von einer Sperre verhinderte Übersteuerung
struct Conflict {
    Kind kind = Kind::Color;
    QString name;
    Origin lockedAt;
    Origin refused;
};

struct ChainEntry {
    QString id;
    QString name;
    Level level = Level::Customer;
    int version = 0;
    QString hash; // SHA-256 (hex) der Paketdatei
    friend bool operator==(const ChainEntry&, const ChainEntry&) = default;
};

struct Resolved {
    QList<Package> chain; // oben (Kunde) zuerst, zuletzt das gewählte Paket
    QList<Trust> trust;   // je Paket der Kette (bei resolveFile)
    QList<ResolvedElement> elements;
    QList<Conflict> conflicts;
    bool foreignColors = true;
    bool foreignFonts = true;
    QString baseStyle; // Grundstil für neuen Text: der der tiefsten Ebene, die einen angibt
    QString error; // Kette unvollständig: fehlender Elter, Zyklus, abgelehntes Paket
    bool ok() const { return error.isEmpty(); }
    const ResolvedElement* find(Kind kind, const QString& name) const;
    QList<ChainEntry> chainEntries() const;
};

// Zusammenführen einer geladenen Kette (oben zuerst). Danach tragen Stile und Logos, die auf eine CI-Farbe verweisen
// (Farbstil), deren gültigen Wert: ändert sich die Farbe in irgendeiner Ebene, folgen Titelstil und Wortmarke.
Resolved merge(const QList<Package>& chainTopFirst);
// Farbverweise in den Elementen (Absatz- und Zeichenstile, Logos, Masterseite) auf die Farben der Liste bringen
void resolveColorReferences(QList<ResolvedElement>& elements);
// Werte in Verweise verwandeln (Übernehmen aus einem Dokument, Logo aus der Auswahl): Füllungen, Konturen und
// Textfarben, die genau einer der Farben entsprechen, verweisen danach auf diese (Name). true = etwas verknüpft
bool linkColors(QJsonArray& objects, const QList<std::pair<QString, Color>>& colors);
bool linkColor(CharFormat& format, const QList<std::pair<QString, Color>>& colors);

// Eltern laden: child ist das Paket, dessen Elter gesucht wird. Liefert nullopt mit error, wenn es fehlt.
using Loader = std::function<std::optional<Package>(const ParentRef& parent, const Package& child, QString* error)>;
// Kette ab leaf nach oben laden und zusammenführen. Zyklen und fehlende Eltern landen in Resolved::error (die
// Elemente bis dahin bleiben zusammengeführt).
Resolved resolve(const Package& leaf, const Loader& loader);

// Elter aus Dateien: Pfad relativ zur Datei des Kindes, absolut, dann Dateiname und Kennung im globalen CI-Ordner
std::optional<Package> findParent(const ParentRef& parent, const QString& childFile, const QStringList& globalFolders,
                                  QString* error = nullptr);
// Paket aus einer Datei laden, Kette auflösen und jede Ebene von oben nach unten der Vertrauensregel unterwerfen
// (Schlüssel der angenommenen Ebenen gelten für die darunter). Ein abgelehntes Paket macht das Ergebnis ungültig.
Resolved resolveFile(const QString& path, const QStringList& globalFolders, const TrustPolicy& policy);
Resolved resolvePackage(const Package& leaf, const QStringList& globalFolders, const TrustPolicy& policy);
// Alle CI-Pakete in einem Ordner (rekursiv eine Ebene), für die Auswahl beim Verknüpfen
QStringList packagesIn(const QString& folder);

// Übersicht der Änderungen zwischen zwei Ständen («CI aktualisiert – übernehmen?»)
struct Change {
    enum class Type { Added, Changed, Removed };
    Type type = Type::Added;
    Kind kind = Kind::Color;
    QString name;
    QString before, after; // Kurzbeschreibungen
    QString text() const;  // «Neu: Farbe Hausblau (#1f5fae)»
};
QList<Change> diff(const QList<ResolvedElement>& before, const QList<ResolvedElement>& after);

// Welche Ebenen der Kette haben sich geändert? before.id leer = neu in der Kette, after.id leer = entfallen
struct ChainChange {
    ChainEntry before;
    ChainEntry after;
    // «Rösterei Talwind (Kunde), Version 1 → 2»
    QString text() const;
};
QList<ChainChange> chainChanges(const QList<ChainEntry>& before, const QList<ChainEntry>& after);

// Verweis eines Dokuments auf sein CI (Optionen der Masterseite, Schlüssel «ci»). Hält den zusammengeführten Stand
// beim Verknüpfen bzw. letzten Übernehmen: das Dokument bleibt ohne Paket benutzbar, Sperren und Prüfung gelten
// weiter, und beim Öffnen zeigt der Vergleich mit dem neuen Stand, was sich geändert hat.
inline constexpr char DocumentKey[] = "ci";
struct Link {
    QString id;      // Kennung des verknüpften Pakets (meist Projekt oder Publikation)
    QString name;
    Level level = Level::Customer;
    int version = 0;
    QString path;    // relativ zum Dokument oder absolut
    QString hash;    // SHA-256 (hex) der Paketdatei beim Übernehmen
    QList<ChainEntry> chain;
    bool foreignColors = true;
    bool foreignFonts = true;
    QString baseStyle;
    QList<ResolvedElement> elements;

    bool isEmpty() const { return id.isEmpty(); }
    // Absatzstil für neuen Text: der angegebene, sonst «Grundtext», «Standard», «Fliesstext», «Text» oder der erste
    QString baseParagraphStyle() const;
    // Farbe für neuen Text und Linien: die des Grundstils, sonst die dunkelste CI-Farbe; leer = keine CI-Farben
    std::optional<Color> textColor() const;
    std::optional<Color> darkestColor() const;
    QJsonObject toJson() const;
    static Link fromJson(const QJsonObject& json);
    const ResolvedElement* find(Kind kind, const QString& name) const;
    // Gesperrt? Liefert den Namen des sperrenden CI (für «gesperrt durch CI <Name>»)
    bool isLocked(Kind kind, const QString& name, QString* lockedBy = nullptr) const;
    QList<Color> colors() const;
    QList<std::pair<QString, Color>> namedColors() const;
    // Erlaubte Schriften: Schrift-Elemente und die Schriften der Stile
    QStringList fonts() const;
    bool allowsColor(const Color& color) const; // Vergleich ohne Deckkraft
    bool allowsFont(const QString& family) const;
    // Seitenformat, das ein Dokument bekommt: das der tiefsten Ebene (bei gleicher Ebene das erste)
    const ResolvedElement* pageSetup() const;
    // Neuerer Stand als dieser Verweis? (Version oder Inhalt einer Ebene der Kette)
    bool differsFrom(const Resolved& resolved) const;
};
Link makeLink(const Resolved& resolved, const QString& path);
Link linkOf(const Document& doc);

// CI-Prüfung: Farben und Schriften im Dokument, die das CI verbietet
struct Violation {
    enum class What { Fill, Stroke, TextColor, Font };
    What what = What::Fill;
    NodeId object = InvalidNodeId;
    int page = -1; // 0-basiert, -1 = Masterseite
    QString value; // Farbe (#rrggbb) bzw. Schrift
    QString objectName;
    QString text() const; // «Füllfarbe #00ff00 gehört nicht zum CI»
};
QList<Violation> check(const Document& doc, const Link& link);
// Sichtbar? Füllung: nicht «keine»; bei Text nur, wenn ein nicht leerer Lauf keine eigene Farbe hat. Kontur: vorhanden
// und breiter als 0. Unsichtbare Werte (z. B. die Füllung eines Texts mit eigenen Zeichenfarben) meldet die Prüfung nicht.
bool fillVisible(const DrawObject& object);
bool strokeVisible(const DrawObject& object);

} // namespace vek::ci
