#pragma once

#include "Color.h"

#include <QByteArray>
#include <QList>
#include <QString>
#include <QStringList>

#include <functional>
#include <memory>
#include <optional>

class QToolButton;
class QWidget;

namespace vek {

class DrawObject;
class Editor;

// «Einfach» › Elemente › Grafiken (ROKA 15.12.2026): mehrfarbige Grafiken aus drei freien Sammlungen in einem Datenpaket
// neben dem Programm (graphics/graphics.pack, tools/graphics-pack.py): Microsoft Fluent Emoji (MIT, «Plastisch» und
// «Flach»), OpenMoji (CC BY-SA 4.0, «Gezeichnet») und Simple Icons (CC0, Logos in der Markenfarbe). Das Paket wird erst
// gelesen, wenn das Register es braucht; fehlt es, bleibt der Abschnitt leer mit einem Hinweis.
namespace simple::graphics {

enum class Collection { FluentColor, FluentFlat, OpenMoji, SimpleIcons };
inline constexpr int CollectionCount = 4;

struct Graphic {
    Collection collection = Collection::FluentColor;
    QString key;      // Codepunkte in Hex («1F600», «1F44D-1F3FB») bzw. Slug der Marke («github»)
    QString name;     // englischer Name der Sammlung (CLDR bzw. Markenname)
    QString tags;     // englische Stichwörter, mit Komma
    QString group;    // Unicode-Gruppe («smileys-emotion», «extras-openmoji») bzw. «brand»
    QString subgroup; // Unicode-Untergruppe («face-smiling»)
    int order = 0;    // Rang (Unicode-Reihenfolge)
    std::optional<Color> brand; // Markenfarbe (Simple Icons)
    QString license;  // eigene Lizenz einer Marke (leer = die der Sammlung)
    int block = -1;
    quint32 offset = 0;
    quint32 length = 0;
};

struct Source {
    QString key; // fc, ff, om, si
    QString name;
    QString version;
    QString license;
    QString url;
};

// --- Paket ----------------------------------------------------------------------------------------------------------
// Gefundenes Paket: TANGENTA_GRAPHICS_PACK (Datei), neben dem Programm (graphics/), share/tangenta/graphics (Linux),
// Resources/graphics (macOS), zuletzt der Quellbaum (Entwicklung). Leer = keines
QString packPath();
bool available();
// Neu suchen und lesen (Tests: anderer Pfad über TANGENTA_GRAPHICS_PACK)
void reload();
const QList<Graphic>& all();
const QList<Source>& sources();
// Die SVG-Datei unverändert aus dem Paket; leer bei Fehler
QByteArray svg(int index);

QString collectionKey(Collection c); // fc ff om si
QString collectionName(Collection c); // Plastisch, Flach, Gezeichnet, Logos (Oberfläche)
// Kennung im Register: gfx-<Sammlung>-<Schlüssel>
QString elementId(int index);
int indexOfId(const QString& id);

// --- Namen und Suche ------------------------------------------------------------------------------------------------
// Name in der Sprache der Oberfläche (deutsche Stichwortdatei), sonst der englische
QString displayName(int index);
QString englishName(int index);
// Stichwörter: englische der Sammlung, deutsche der Stichwortdatei, Sammlung und Stil
QString keywords(int index);
// Kategorie: Themen, Untergruppe deutsch und englisch (Suchfeld «Abschnitt»)
QString categoryWords(int index);
// Rang bei gleich guten Treffern: die Grafiken der Stichwortdatei zuerst (in ihrer Reihenfolge, die wichtigsten oben:
// «Herz» zeigt zuerst das rote Herz), dann Unicode
int rank(int index);

// --- Themen -----------------------------------------------------------------------------------------------------------
struct Set {
    QString id;
    QString name;    // Oberfläche
    QString english; // Suchwörter
    QList<int> items;    // Reihenfolge der Seite: Plastisch, Gezeichnet, Flach bzw. Logos (Social Media zuerst)
    QList<int> showcase; // die ersten Kacheln (gemischt)
    bool logos = false;
};
// Themen in der Reihenfolge der Seite «Grafiken»; nur solche mit Grafiken
const QList<Set>& sets();
const Set* findSet(const QString& id);
// Erste Kacheln im Abschnitt «Grafiken» der Übersicht
QList<int> overview();
// Name des ersten Themas, zu dem die Grafik gehört
QString primarySet(int index);

// --- Objekte ----------------------------------------------------------------------------------------------------------
// Grafik als Vektorobjekte (SVG-Import) mit ihren Farben, so breit wie width mm (Logos: Markenfarbe, sehr helle Marken
// dunkel). Gruppe mit dem Namen der Grafik bzw. eine Kurve (Logos); nullptr, wenn das Paket fehlt
std::unique_ptr<DrawObject> make(int index, double width);

// --- Farben ändern (Kontextleiste) ------------------------------------------------------------------------------------
// Hauptfarben einer Grafik (Gruppe): ähnliche Farben (Flächen, Konturen, Verlaufsstufen) zusammengefasst, die grössten
// Flächen zuerst; höchstens max
QList<Color> mainColors(const DrawObject& object, int max = 8);
// Alle Farben, die zur Hauptfarbe from gehören, nach to verschieben (Helligkeitsstufen und Verläufe bleiben erhalten);
// false = nichts geändert
bool recolor(DrawObject& object, const Color& from, const Color& to, int max = 8);
// Farben in CIE Lab (D65), dieselbe Rechnung wie beim Zusammenfassen oben; auch für die Stile des Dokuments
// (SimpleStyles.h): L 0 … 100, a und b etwa −128 … 127. labDistance zählt die Helligkeit halb wie das Zusammenfassen
struct LabColor {
    double L = 0, a = 0, b = 0;
};
LabColor labOf(const Color& c);
Color colorOfLab(const LabColor& lab, std::uint8_t alpha = 255);
double labDistance(const Color& a, const Color& b);
// Gilt für die Auswahl: genau eine Gruppe ohne Hauptfarbe (keine Sticker) mit mindestens zwei Hauptfarben
bool colorsApplicable(const Editor& editor);
// Knopf «Farben ändern» der Kontextleiste: zeigt die Hauptfarben, Klick öffnet sie zum Ersetzen (ein Rückgängig-Schritt
// je Farbe); changed nach jeder Änderung
QToolButton* colorsButton(Editor& editor, QWidget* parent, std::function<void()> changed);
void refreshColorsButton(QToolButton* button, const Editor& editor);

} // namespace simple::graphics
} // namespace vek
