#pragma once

#include <QColor>
#include <QObject>
#include <QPalette>
#include <QString>

#include <functional>

class QWidget;

namespace vek {

// Farbschema der Oberfläche (Optionen > Arbeitsbereich > Allgemein > Farbschema: Wie System, Hell, Dunkel).
//
// Hell ist das bisherige Aussehen, unverändert: Systemstil unter TangentaStyle, Palette des Systems. Dunkel legt
// TangentaStyle über Fusion (folgt der Palette vollständig, auf jedem System gleich) und setzt eine eigene dunkle
// Palette, auch für Menüs und Kurzinfos. Seite und Dokumentinhalt behalten in beiden Schemen ihre echten Farben;
// dunkel wird nur die Oberfläche samt der Ablage um die Seite. Der Wechsel gilt sofort.
//
// Eigene Farben der Oberfläche (Stylesheets, paintEvent) kommen aus den Tokens unten: hell genau die bisherigen
// Werte, dunkel ein Gegenstück mit genug Kontrast (Text mindestens 4.5:1). Wer Farben zwischenspeichert oder ein
// Stylesheet setzt, meldet sich mit bind() an und wird nach jedem Wechsel neu aufgerufen.
namespace theme {

enum class Scheme { System = 0, Light = 1, Dark = 2 };

// Schlüssel der Einstellung (Index wie in der Auswahl: 0 Wie System, 1 Hell, 2 Dunkel)
inline constexpr char SettingKey[] = "ws/general/colorScheme";

// Gespeicherte Wahl
Scheme setting();
// Gilt gerade das dunkle Schema?
bool isDark();
// Ist das System auf dunkel gestellt (für «Wie System»)?
bool systemPrefersDark();
// Schema sofort anwenden: Palette, Grundstil, Menü- und Kurzinfo-Palette, Titelleisten; danach changed()
void apply(Scheme scheme);
// Die gespeicherte Wahl anwenden (Start, OK im Optionsdialog); ändert nichts, wenn das Schema schon gilt
void applySetting();

// Dunkle Palette (alle Rollen, alle Gruppen gesetzt)
QPalette darkPalette();

// Meldet jeden Wechsel des Schemas
class Notifier : public QObject {
    Q_OBJECT
signals:
    void changed(bool dark);
};
Notifier* notifier();

// refresh sofort und nach jedem Wechsel des Schemas aufrufen, solange context lebt
void bind(QObject* context, std::function<void()> refresh);

// Farben der Oberfläche. Hell: die bisherigen Werte (in Klammern).
enum class Ui {
    Bar,                // Leisten (#f2f3f5)
    BarBorder,          // Linie unter Leisten (#d5d8dc)
    BarSeparator,       // Trennstriche in Leisten (#cdd1d6)
    BarText,            // Beschriftungen in Leisten (#3a3d42)
    Hover,              // Knopf unter der Maus (#e4ecf6)
    HoverBorder,        // (#b8cbe2)
    Checked,            // gedrückter/eingeschalteter Knopf (#d3e0f0)
    CheckedBorder,      // (#91afd6)
    Field,              // Eingabefelder in Leisten (#ffffff)
    FieldBorder,        // (#b3b9c1)
    Accent,             // Markierung in Leistenfeldern, Fokusrahmen (#3d7bd6)
    DisabledText,       // ausgegraute Schrift in Leisten und Menüs (#9aa0a8)
    DropBorder,         // Trennlinie vor Pfeilen in Feldern (#dde0e4)
    SpinButton,         // Pfeilknöpfe der Zahlenfelder (#f7f8f9)
    SnapBorder,         // Rahmen des Knopfs «Ausrichten an» (#c3c8ce)
    Menu,               // Menühintergrund (#ffffff)
    MenuBorder,         // (#a9b0b9)
    MenuText,           // (#1d1d1d)
    MenuSelected,       // markierte Menüzeile (#dfeaf7)
    MenuSelectedBorder, // (#a9c3e3)
    MenuSeparator,      // (#e1e4e8)
    Panel,              // Fläche der Startseite und Sprachleiste (#f4f5f7)
    PanelHover,         // Zeile unter der Maus (#e6eef9)
    PanelPressed,       // (#d6e3f5)
    Text,               // kräftige Schrift auf diesen Flächen (#1d1f23)
    MutedText,          // Nebentext (#6b7079)
    FaintText,          // ausgegraut (#a5aab2)
    Blue,               // Markenblau, Links, Fortschritt (#2f6fcf)
    DarkBlue,           // Fortschrittstext (#1d3f73)
    Heading,            // blaue Seitentitel im Optionsdialog (#1f4e9a)
    Note,               // Hinweistexte in Dialogen (#444444)
    Hint,               // schwache Hinweise (#555555)
    Success,            // «✔ …» (#1e7b34)
    Error,              // «✘ …», Fehler (#b3261e)
    Warning,            // Warnhinweise (#a05a00)
    Glyph,              // kleine Zeichen (Ausklapp-Dreieck, Pfeilspitzen) (#1d1d1d)
    Desk,               // Ablage um die Seite auf der Zeichenfläche (#ffffff)
    PageBorder,         // Seitenrand (#9a9a9a)
    PageShadow,         // Schatten der Seite (#c8c8c8)
    Count
};
QColor color(Ui role);
// Farbe als #rrggbb für Stylesheets
QString hex(Ui role);

// Für Einzelfälle: hell die angegebene Farbe, im dunklen Schema die zweite
QColor pick(const QColor& light, const QColor& dark);
// Helle Oberflächenfarbe fürs dunkle Schema umgerechnet: Helligkeit gespiegelt, Farbton bleibt (im hellen Schema
// unverändert). Für Schrift, Linien und Flächen ohne eigenes Token.
QColor adapt(const QColor& light);

// Stylesheet mit Platzhaltern in die Werte des aktuellen Schemas übersetzen: @bar, @menuText … (Namen wie Ui mit
// kleinem Anfangsbuchstaben), @{#hell|#dunkel} für Einzelfälle und @arrowDown/@arrowUp (Pfeilbilder zum Schema)
QString css(const QString& sheet);
// Farbe eines Hinweistexts (statt «color: palette(mid)», das in beiden Schemen zu wenig Kontrast hatte)
QString hintStyle();

// Kontrast nach WCAG 2.x (1 … 21)
double contrast(const QColor& a, const QColor& b);

} // namespace theme

} // namespace vek
