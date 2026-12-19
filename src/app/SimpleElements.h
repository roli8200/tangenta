#pragma once

#include "Color.h"
#include "Style.h"
#include "TemplateSearch.h"

#include <QHash>
#include <QJsonObject>
#include <QList>
#include <QPainterPath>
#include <QRectF>
#include <QSizeF>
#include <QString>
#include <QStringList>

#include <memory>
#include <optional>

namespace vek {

class DrawObject;
class Editor;
class GroupObject;
class SuperClipObject;

// Inhalt des Registers «Elemente» der Perspektive «Einfach» (ROKA 15.12.2026): Formen, Linien und Pinselstriche, Grafiken
// (Datenpaket, SimpleGraphics.h), Symbole (Tabler Icons), Abzeichen und Sticker, Fotorahmen und Raster, Diagramme, Hintergründe und «Mehr». Ohne Oberfläche:
// Kennungen, Namen, Suchwörter und die Objekte selbst. Die Oberfläche steht in SimpleElementsRegister.h.
namespace simple {

// --- Farben -------------------------------------------------------------------------------------------------------
// Neue Elemente folgen dem Dokument: mit CI die erste bunte Hausfarbe (dazu die zweite als Zweitfarbe), sonst ein
// angenehmes Petrol mit Bernstein. Schrift der Sticker: im CI-Dokument die Grundschrift, sonst eine kräftige installierte.
struct ElementColors {
    Color primary;  // Hauptfarbe: Flächen, Linien, Sticker
    Color second;   // Zweitfarbe für Akzente (Sterne, Explosionen)
    Color text;     // Farbe neuer Texte (Symbole ohne CI)
    Color dark;     // dunkle Schrift auf hellen Flächen
    Color light;    // helle Schrift auf der Hauptfarbe (Weiss, wenn das CI es erlaubt)
    QString font;
    bool ci = false;
};
ElementColors elementColors(const Editor& editor);
Color defaultPrimary();

// --- Abschnitte und Einträge ----------------------------------------------------------------------------------------
enum class Section { Shapes, Lines, Strokes, Graphics, Icons, Stickers, Frames, Tables, Charts, Backgrounds, Mockups, More };
inline constexpr int SectionCount = 12;
QString sectionName(Section section);
// Kennung des Abschnitts für Objektnamen und Hilfe (shapes, lines, strokes, graphics, icons, stickers, frames, charts,
// backgrounds, more)
QString sectionKey(Section section);

// Ein Eintrag des Registers. id = Kennung wie in den Ziehdaten nach «shape:» (rect, perfect-12, line-dashed,
// brush-swoosh, gfx-fc-1F600, gfx-si-github, icon-o-phone, icon-f-heart, sticker-new, frame-heart, grid-4, chart-pie, bg-grad-3, bg-none, more-table …)
struct Element {
    QString id;
    Section section = Section::Shapes;
    QString group;    // Gruppe in «Alle anzeigen» (Kategorie)
    QString name;     // Name in der Sprache der Oberfläche
    QString keywords; // weitere Suchwörter (englisch, Synonyme, alle Sprachen der Stichwortdatei)
    QString english;  // englischer Name: zählt in der Suche wie der Name
    int icon = -1;    // Symbol: Index in icons::all()
    int graphic = -1; // Grafik: Index in graphics::all()
    bool filled = false;
};

// Alle Einträge: feste (Formen bis «Mehr»), die Symbole und die Hintergründe (Farben nach dem Dokument). Die
// Reihenfolge je Abschnitt ist die der Übersicht (die nützlichsten zuerst).
class Catalog {
public:
    Catalog();
    const QList<Element>& elements() const { return m_elements; }
    int indexOf(const QString& id) const { return m_index.value(id, -1); }
    const Element* find(const QString& id) const;
    QList<int> section(Section section) const;
    // Farben der Hintergründe nach dem Dokument (CI- und Dokumentfarben zuerst); true = die Liste hat sich geändert
    bool setBackgroundColors(const QList<Color>& colors);

    // Suche wie bei den Vorlagen (TemplateSearch: ä/ae, Akzente, alle Wörter, beste zuerst). Treffer je Abschnitt in der
    // Reihenfolge der Abschnitte mit dem besten Treffer zuerst; within: nur dieser Abschnitt
    struct Group {
        Section section;
        QList<int> items; // beste zuerst
        int best = 0;
    };
    QList<Group> search(const QString& query, std::optional<Section> within = std::nullopt) const;
    // Punkte eines Eintrags für die Suchwörter (0 = passt nicht)
    int score(int item, const QStringList& words) const;

private:
    void rebuildIndex();
    void ensureFields() const;
    QList<Element> m_elements;
    QHash<QString, int> m_index;
    mutable QList<templates::SearchFields> m_fields;
    QList<Color> m_backgroundColors;
};

// --- Objekte --------------------------------------------------------------------------------------------------------
// Neues Element in der Grösse zur aktuellen Seite (Formen etwa ein Drittel der Seitenbreite) und in den Farben des
// Dokuments; nullptr = unbekannt oder kein Objekt (Diagramme, «Mehr», bg-none). Raster (grid-*) liegen schon an ihrem
// Platz im Satzspiegel, Hintergründe (bg-*) decken die Seite samt Anschnitt.
std::unique_ptr<DrawObject> makeElement(const QString& id, const Editor& editor);
// Wie makeElement, aber mit vorgegebener Breite und Farben (Vorschaubilder)
std::unique_ptr<DrawObject> makeElement(const QString& id, const Editor& editor, double width, const ElementColors& colors);
QString elementName(const QString& id);
// Die Formen und Rahmen von Etappe B1 (Kennungen bleiben gültig: Buchstaben R/C/L, Ziehdaten, Tests)
QStringList elementIds();
QStringList frameIds();

// Abzeichen und Sticker: Kennungen und das Objekt (Gruppe aus Formen und bearbeitbarem Text, Hauptfarbe = primary,
// GroupObject::accent). width = Breite in mm
QStringList stickerIds();
QString stickerName(const QString& id);
QString stickerKeywords(const QString& id);
std::unique_ptr<GroupObject> makeSticker(const QString& id, double width, const ElementColors& colors);
// Texte der Sticker (für Tests: alle aus tr())
QStringList stickerTexts(const QString& id);
// Baustein der Daten (ElementData.h): Text eines Stickers nach Schrift und Sprache
std::unique_ptr<DrawObject> stickerPart(const QJsonObject& op, double width, const ElementColors& colors);

// Leerer Fotorahmen (SuperClip mit der Form shape als Rahmen, grau wie alle Fotorahmen); ein abgelegtes Foto füllt ihn
std::unique_ptr<SuperClipObject> makePhotoFrame(std::unique_ptr<DrawObject> shape, const QString& name = QString());
// Schrift für Titel ohne CI (eine kräftige installierte: Montserrat, Poppins … sonst die erste vorhandene)
QString displayFontFamily();
// Farbe zwischen a und b (t = 0 … 1)
Color mixColor(const Color& a, const Color& b, double t);

// Striche und Akzente (SimpleStrokes.cpp): handgezeichnete Unterstreichungen, Pinselstriche, Trenn- und Zierlinien, Pfeile,
// Markierungen, Klammern; Kennungen stroke-<Art>-<Nummer>. Ein gefülltes Kurvenobjekt in einer Farbe (Hauptfarbe, Leucht-
// marker in der Zweitfarbe), width = Breite der Formen (je Art angepasst)
QStringList strokeIds();
QString strokeName(const QString& id);
QString strokeGroup(const QString& id);
QStringList strokeGroups();
// Die linienartigen Striche (Unterstreichungen, Swooshes, Trennlinien) für Elemente › Linien › «Handgezeichnete Linien»;
// dort mit der Kennung hand-<Strich-Kennung> (Verweis auf den Strich, keine Kopie)
QStringList lineStrokeIds();
QString strokeKeywords(const QString& id);
QString strokeEnglish(const QString& id); // englischer Name (Suche)
std::unique_ptr<DrawObject> makeStroke(const QString& id, double width, const ElementColors& colors);

// Raster und Collagen: Felder (Seitenkoordinaten) in area mit Abstand gap; leer = unbekannt
QStringList gridIds();
QList<QRectF> gridCells(const QString& id, const QRectF& area, double gap);
// Satzspiegel der aktuellen Seite: Ränder aus den Hilfslinien der Voreinstellung (CI), sonst ein Rand nach der
// Seitengrösse
QRectF marginArea(const Editor& editor);
double gridGap(const QRectF& area);

// Hintergründe: Fläche über die Seite samt Anschnitt (mindestens 3 mm), Füllung zur Kennung
QRectF backgroundArea(const Editor& editor);
std::optional<Fill> backgroundFill(const QString& id, const ElementColors& colors);
// Verlauf eines Hintergrunds von from nach to: von oben (0), diagonal (1), von links (2), kreisförmig (3); dazu die Art eines
// vorhandenen Verlaufs (-1 = keine der vier, z. B. selbst gezogen). Kontextleiste «Hintergrund» (ROKA 19.12.2026)
Fill backgroundGradient(const Color& from, const Color& to, int kind);
int backgroundGradientKind(const Fill& fill);
// Die Farbverläufe von Elemente › Hintergründe in der Reihenfolge der Daten (samt den zwei aus den Dokumentfarben): Kennung
// und Name; die Füllung liefert backgroundFill. Farbwahl der Kontextleiste (SimpleColorPopup::setGradients)
QList<std::pair<QString, QString>> backgroundGradients();
int backgroundGradientCount();
int backgroundPatternCount();

// Diagramme: QAction im Hauptfenster (objectName) zur Kennung chart-* (Galerie: SimpleChartGallery.h)
QString chartAction(const QString& id);
QStringList chartIds();
// Tabellen nach Zweck: Kennungen table-* (SimpleTables.h)
QStringList tableIds();

// --- Symbole (Tabler Icons, MIT) ------------------------------------------------------------------------------------
namespace icons {

struct Icon {
    QString name;     // englische Kennung von Tabler («map-pin»)
    QString category; // englisch («Map»)
    QString tags;     // englische Stichwörter, mit Komma
    QString stroke;   // Pfade (24er-Raster) mit Kontur, «|» getrennt
    QString fill;     // gefüllte Pfade der Umriss-Fassung
    QString filled;   // gefüllte Fassung (leer = keine)
};
// Bibliothek (einmal aus :/elements/tabler-icons.tsv gelesen)
const QList<Icon>& all();
int indexOf(const QString& name);
QString version();
// Name in der Sprache der Oberfläche (Stichwortdatei), sonst der englische Name mit Leerzeichen
QString displayName(int index);
// Suchwörter: Name, Stichwörter von Tabler und die der Stichwortdatei in allen Sprachen
QString keywords(int index);
QString categoryName(const QString& category);
// Kategorie in allen Sprachen der Stichwortdatei (Suche)
QString categoryKeywords(const QString& category);
// Rang in der Übersicht: Symbole der Stichwortdatei zuerst (in ihrer Reihenfolge), dann alphabetisch
int rank(int index);
// Pfade im 24er-Raster
QPainterPath strokePath(int index, bool filled);
QPainterPath fillPath(int index, bool filled);
// Als Kurven: Kontur mit runden Enden, die mit dem Objekt skaliert (Linien bleiben im Verhältnis); size = Kantenlänge in mm
std::unique_ptr<DrawObject> make(int index, bool filled, double size, const Color& color);

} // namespace icons

} // namespace simple
} // namespace vek
