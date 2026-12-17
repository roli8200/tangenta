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
// Kategorien nach Anlass (ROKA 17.12.2026, D:\layouts-und-raster.jpg): Flyer, Plakat, Einladung, Glückwunschkarte,
// Visitenkarte, Brief, Rechnung und Offerte, Menükarte, Social Media, Präsentation; «Nur Fotos» heisst jetzt
// «Fotocollage und Raster». Layouts nach Anlass tragen die Formate, für die sie gedacht sind (fits, format).

enum class Group { Photos, PhotoText, Text, ColorBlock, Flyer, Poster, Invitation, Greeting, BusinessCard, Letter, Invoice, Menu, Social, Presentation };
inline constexpr int GroupCount = 14;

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
    Info,    // kleiner Text in Zeilen (Kontakt, Datum, Fusszeile, Absender); strong = erste Zeile fett
    Address, // Empfängeradresse (Brief, Rechnung): im Fenster des Couverts, siehe Field::mm
    Subject, // Betreff, Rechnungsnummer (fett)
    Letter,  // Brieftext: Anrede, Mustertext, Grussformel und Unterschrift
    Table,   // Rechnungspositionen: Kopfzeile, Positionen, Betrag am rechten Rand
    Totals,  // Zwischensumme, MWST, Total (rechter Tabulator, letzte Zeile fett)
    Menu,    // Gerichte mit Preis am rechten Rand (Punkte dazwischen) und Beschreibung
    Rule,    // dünne Linie oben im Feld (Farbe nach tone wie eine Fläche)
    QrBill,  // Zahlteil der Schweizer QR-Rechnung (210 × 105 mm am unteren Seitenrand), nur wenn die Seite dafür reicht
};

// Formate, für die ein Layout gedacht ist (Ausrichtung der Seite)
enum Fit { FitPortrait = 1, FitLandscape = 2, FitSquare = 4, FitAny = 7 };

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
    // Fläche und Linie: 0 Hauptfarbe, 1 Zweitfarbe, 2 zart getönt, 3 dunkel, 4 hell; Text: 1 = hell (auf einer Farbfläche)
    int tone = 0;
    double angle = 0.0;     // Polaroid: Drehung in Grad (positiv = gegen den Uhrzeigersinn)
    const char* text = nullptr;  // eigener Mustertext (QT_TRANSLATE_NOOP("vek::SimpleSidebar", …), eine Zeile je Absatz), sonst der übliche
    const char* label = nullptr; // Objektname (QT_TRANSLATE_NOOP), sonst nach der Art
    bool strong = false;         // Info: erste Zeile fett
    // Feste Lage in mm auf einer Seite ab 200 × 270 mm hoch (Adressfeld des Fenstercouverts nach SN 010130), sonst frac;
    // rechts höchstens bis an den Satzspiegel
    QRectF mm;

    bool isPhoto() const { return kind == Kind::Photo || kind == Kind::PhotoCircle || kind == Kind::Polaroid; }
    bool isText() const { return kind != Kind::Block && kind != Kind::Rule && kind != Kind::QrBill && !isPhoto(); }
};

struct Layout {
    QString id;
    Group group = Group::Photos;
    const char* name = nullptr;     // QT_TRANSLATE_NOOP("vek::SimpleSidebar", …)
    const char* keywords = nullptr; // englische Suchwörter
    QList<Field> fields;            // Zeichenreihenfolge (hinten zuerst)
    int fits = FitAny;              // Fit-Bits: Formate, für die das Layout gedacht ist
    const char* format = nullptr;   // Hinweis im Tooltip (QT_TRANSLATE_NOOP), z.B. «Visitenkarte 85 × 55 mm»
    double textScale = 1.0;         // Grundschrift × (Präsentation, Plakat, Visitenkarte)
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
// Ausrichtung der Seite als Fit-Bit (Hoch, Quer, nahezu quadratisch) und ob das Layout dafür gedacht ist
int orientation(const QSizeF& page);
bool suits(const Layout& layout, const QSizeF& page);
// Formathinweis in der Sprache der Oberfläche (leer = passt überall)
QString formatHint(const Layout& layout);
// Hat die Seite Platz für den Zahlteil der QR-Rechnung (210 × 105 mm unten, darüber mindestens gut die halbe Seite)?
bool qrBillFits(const QSizeF& page);
inline constexpr double QrBillWidth = 210.0, QrBillHeight = 105.0;

// Ein Feld auf der Seite
struct Placed {
    Field field;
    QRectF rect;       // Seitenkoordinaten (mm): Feld nach Rand, Anschnitt, Abstand und Innenabstand
    QPolygonF outline; // was das Objekt bedeckt (Kreis: sein Quadrat, Polaroid: die gedrehte Karte)
};

// Felder eines Layouts auf einer Seite der Grösse page: margins = Satzspiegel (Seitenkoordinaten), bleed = Anschnitt in mm,
// gap = Abstand zwischen den Feldern in mm. Mit QR-Rechnung endet der Satzspiegel der übrigen Felder über dem Zahlteil;
// passt der Zahlteil nicht auf die Seite, fehlt er
QList<Placed> place(const Layout& layout, const QSizeF& page, const QRectF& margins, double bleed, double gap);

} // namespace vek::basiclayout
