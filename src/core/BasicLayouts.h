#pragma once

#include <QList>
#include <QPolygonF>
#include <QRectF>
#include <QSizeF>
#include <QString>

namespace vek::basiclayout {

// Grundlayouts einer Seite (ROKA 15.12.2026, Register «Layouts» der Perspektive «Einfach»): Fotofelder, Texte und
// Farbflächen, festgelegt relativ zur Seite, damit sie auf Hoch-, Quer- und Quadratformat passen. Jedes Feld ist ein
// Rechteck in Anteilen des Satzspiegels; Kanten in bleed reichen stattdessen bis an den Rand des Anschnitts («randlos»).
// Innere Kanten (Anteil zwischen 0 und 1) rücken um den halben Abstand ein, so stehen benachbarte Felder genau einen
// Abstand auseinander; Kanten in tight stossen ohne Abstand an (Farbband an einem Foto).
// Ohne Oberfläche: Kennungen, Namen, Suchwörter und die Geometrie. Die Objekte baut SimpleLayouts.cpp.

enum class Group { Photos, PhotoText, Text, ColorBlock };
inline constexpr int GroupCount = 4;

enum class Kind {
    Photo,       // Fotorahmen (Rechteck)
    PhotoCircle, // runder Fotorahmen: Kreis im Quadrat mitten im Feld
    Polaroid,    // Polaroid (Karte mit Fotorahmen), gedreht um angle
    Block,       // Farbfläche
    Title,
    Subtitle,
    Body,    // Mengentext (columns Spalten)
    Quote,   // Zitat
    Caption, // Bildunterschrift, Quelle eines Zitats
    List,    // Aufzählung
    Agenda,  // Programm: Zeit, Tabulator, Programmpunkt
};

// Polaroid: Karte so hoch wie breit × PolaroidRatio (wie das Element «Polaroid» im Register «Elemente»)
inline constexpr double PolaroidRatio = 1.18;

struct Field {
    Kind kind = Kind::Photo;
    QRectF frac;            // Anteile des Satzspiegels (0 … 1)
    Qt::Edges bleed = {};   // Kanten bis an den Rand des Anschnitts
    Qt::Edges tight = {};   // innere Kanten ohne Abstand
    int align = 0;          // Text: 0 links, 1 Mitte, 2 rechts
    double inset = 0.0;     // Innenabstand in Abständen (Text auf einer Farbfläche)
    int columns = 1;        // Mengentext in Spalten
    int tone = 0;           // Fläche: 0 Hauptfarbe, 1 Zweitfarbe, 2 zart getönt; Text: 1 = hell (auf einer Farbfläche)
    double angle = 0.0;     // Polaroid: Drehung in Grad (positiv = gegen den Uhrzeigersinn)

    bool isPhoto() const { return kind == Kind::Photo || kind == Kind::PhotoCircle || kind == Kind::Polaroid; }
    bool isText() const { return kind != Kind::Block && !isPhoto(); }
};

struct Layout {
    QString id;
    Group group = Group::Photos;
    const char* name = nullptr;     // QT_TRANSLATE_NOOP("vek::SimpleSidebar", …)
    const char* keywords = nullptr; // englische Suchwörter
    QList<Field> fields;            // Zeichenreihenfolge (hinten zuerst)
};

// Alle Layouts in der Reihenfolge des Registers (je Gruppe die nützlichsten zuerst)
const QList<Layout>& all();
const Layout* find(const QString& id);
QList<const Layout*> inGroup(Group group);
// Name in der Sprache der Oberfläche
QString name(const Layout& layout);
QString groupName(Group group);
// Kennung der Gruppe für Objektnamen und Hilfe (photos, phototext, text, color)
QString groupKey(Group group);
int photoCount(const Layout& layout);
bool isBorderless(const Layout& layout); // ein Foto reicht bis in den Anschnitt

// Ein Feld auf der Seite
struct Placed {
    Field field;
    QRectF rect;       // Seitenkoordinaten (mm): Feld nach Rand, Anschnitt, Abstand und Innenabstand
    QPolygonF outline; // was das Objekt bedeckt (Kreis: sein Quadrat, Polaroid: die gedrehte Karte)
};

// Felder eines Layouts auf einer Seite der Grösse page: margins = Satzspiegel (Seitenkoordinaten), bleed = Anschnitt in mm,
// gap = Abstand zwischen den Feldern in mm
QList<Placed> place(const Layout& layout, const QSizeF& page, const QRectF& margins, double bleed, double gap);

} // namespace vek::basiclayout
