#pragma once

#include "Color.h"

#include <QList>
#include <QPixmap>
#include <QPointer>
#include <QString>
#include <QTimer>
#include <QWidget>

#include <array>
#include <optional>

class QGridLayout;
class QLabel;
class QPushButton;
class QToolButton;
class QVBoxLayout;

namespace vek {

class Document;
class Editor;
class SimpleSidebar;

// Stil des ganzen Dokuments in «Einfach» (ROKA 16.12.2026, Lücken zum Online-Gestaltungsprogramm, Teil B, Punkt 3):
// Farbrollen aus den Farben des Dokuments, eine Galerie von Farbpaletten und Schriftpaaren (ein Klick, ein Rückgängig-
// Schritt fürs ganze Dokument), «Farbe überall ändern» und «Farben aus Fotos». CI-Verweise (Farbstile) bleiben, wie sie
// sind; das CI bestimmt, ob fremde Farben und Schriften erlaubt sind. Oberfläche: StylesPane im Register «Marke» und
// SimpleColorPopup (Fotofarben, «Überall ändern»).
namespace simple::docstyle {

// --- Farbrollen -----------------------------------------------------------------------------------------------------
enum class Role { Main, Second, Accent, Background, Text };
inline constexpr int RoleCount = 5;
QString roleName(Role role);  // «Hauptfarbe» …
QString roleShort(Role role); // kurz unter dem Farbfeld: «Haupt», «Zweit» …

struct Roles {
    std::array<std::optional<Color>, RoleCount> colors{};
    std::optional<Color> at(Role role) const { return colors[std::size_t(role)]; }
    bool isEmpty() const;
};

// Eine Farbgruppe des Dokuments: fast gleiche Farben (Schattierungen) zusammengefasst, die schwerste Farbe vorne.
// Gewicht etwa die Fläche in mm² (Füllungen, Verläufe, Konturen, Text)
struct ColorGroup {
    Color color;
    double weight = 0;
    double textArea = 0;   // davon als Schriftfarbe
    double chars = 0;      // Zeichen in dieser Farbe
    double background = 0; // Fläche als Seitenhintergrund (Hintergrundfarbe der Seiten, Objekte auf «Hintergrund», ganzseitig)
    QList<Color> members;  // alle Farben der Gruppe (ohne Deckkraft)
    std::optional<Role> role;
};
struct Analysis {
    QList<ColorGroup> groups; // schwerste zuerst
    Roles roles;
    bool pageBackground = false; // Hintergrund = Hintergrundfarbe der Seiten (Dokument › Hintergrund)
};
// Farben des Dokuments (alle Seiten und die Masterseite; ohne Bilder, Mockups, ausgeblendete Objekte und leere
// Fotorahmen) und ihre Rollen: Hintergrund = meiste Fläche als Seitenhintergrund, Text = meiste Zeichen (überwiegend
// Schrift), Hauptfarbe = schwerste bunte Gruppe, Zweitfarbe = die nächste, Akzent = die kräftigste übrige
Analysis analyze(const Editor& editor);

// --- Paletten und Schriftpaare ----------------------------------------------------------------------------------------
struct Palette {
    QString id;
    QString name;
    std::array<Color, RoleCount> colors{}; // Haupt, Zweit, Akzent, Hintergrund, Text
};
// Eigene Paletten von TANGENTA (96, in den Brandings aufgegangen), Namen in der Sprache der Oberfläche
const QList<Palette>& palettes();
const Palette* findPalette(const QString& id);
// Palette aus den Hausfarben des CI (nur mit CI-Paket)
std::optional<Palette> ciPalette(const Editor& editor);
// Fotofarben: Hauptfarben der Bilder im Dokument (die der aktuellen Seite zuerst), ohne fast gleiche, höchstens max;
// imageKey: nur dieses Bild (Bildspeicher)
QList<Color> photoColors(const Editor& editor, int max = 8, const QString& imageKey = QString());
// Palette «Farben aus Fotos»: hellste = Hintergrund (aufgehellt), dunkelste = Text, kräftigste = Haupt- und Zweitfarbe
std::optional<Palette> photoPalette(const Editor& editor, const QString& imageKey = QString());

struct FontPair {
    QString id;
    QString name;
    QString heading; // Titel und Untertitel
    QString body;    // Fliesstext
    std::optional<bool> headingBold; // Titelschrift fett bzw. nicht fett (kräftige Plakatschriften); leer = wie bisher
};
// Schriftpaare aus den freigegebenen Schriften (packaging/fonts/fonts-approved.json), 51
const QList<FontPair>& fontPairs();
const FontPair* findFontPair(const QString& id);
// Schriften des CI als Paar (Titelstil und Grundstil), nur mit CI-Paket
std::optional<FontPair> ciFontPair(const Editor& editor);
// Installiert oder mitgeliefert (dann für TANGENTA geladen)
bool fontAvailable(const QString& family);
bool pairAvailable(const FontPair& pair);
// Ist das CI offen für fremde Farben bzw. Schriften (ohne CI: ja)?
bool foreignColorsAllowed(const Editor& editor);
bool foreignFontsAllowed(const Editor& editor);

// --- Brandings (ROKA 19.12.2026): Farbpalette und Schriftpaar zusammen, nach Kategorien geordnet -----------------------
// Rund 100 Brandings aus den Paletten und Schriftpaaren (resources/elements/palettes/index.json: brandings); ein Klick
// wendet beides an, ein Rückgängig-Schritt
struct Branding {
    QString id;
    QString name;
    QString category; // Id der Kategorie
    Palette palette;
    FontPair fonts;
    bool ci = false;         // Hausfarben und Schriften des CI (kein fremder Satz, immer erlaubt)
    bool hasPalette = true;  // das CI kann eines von beiden schuldig bleiben
    bool hasFonts = true;
};
struct BrandingCategory {
    QString id;
    QString name;
};
const QList<BrandingCategory>& brandingCategories();
const QList<Branding>& brandings();
const Branding* findBranding(const QString& id);
// Brandings einer Kategorie in der Reihenfolge der Daten
QList<const Branding*> brandingsIn(const QString& category);
// Hausfarben und Schriften des CI als Branding (nur mit CI-Paket)
std::optional<Branding> ciBranding(const Editor& editor);
// Sind die Schriften des Brandings auf diesem Computer da (installiert oder mitgeliefert)?
bool brandingAvailable(const Branding& branding);
// Titel- und Textschrift des Dokuments: Titel = grösste Schrift, Text = Schrift mit den meisten Zeichen; ohne Texte der
// gespeicherte Stil
std::optional<FontPair> documentFonts(const Editor& editor);

// --- Anwenden: je ein Rückgängig-Schritt, Rückgabe = Zahl der geänderten Objekte -------------------------------------
// Farben des Dokuments nach Rollen auf die Palette (Schattierungen folgen ihrer Rolle), dazu Stile, Dokumentpalette und
// Hintergrundfarbe der Seiten; gesperrte Objekte bleiben (ausser dem Seitenhintergrund), CI-Verweise ebenso. Die Palette
// wird als Stil des Dokuments gespeichert: neue Elemente, Layouts und Texte nehmen ihre Farben.
int applyPalette(Editor& editor, const Palette& palette);
// Nur eine Rolle (Farbfeld unter «Farbrollen»)
int applyRole(Editor& editor, Role role, const Color& color);
// Titel (grosse Schrift, Titelstile) in heading, übriger Text in body; Absatzstile ebenso
int applyFontPair(Editor& editor, const FontPair& pair);
// Palette und Schriftpaar des Brandings, ein Rückgängig-Schritt. Ein CI, das fremde Farben oder Schriften verbietet,
// bekommt nur den erlaubten Teil
int applyBranding(Editor& editor, const Branding& branding);
// Farbe überall ersetzen (gleicher Farbton, Deckkraft bleibt): Füllungen, Verläufe, Muster, Konturen, Text, Effekte, Stile
struct Usage {
    int objects = 0;  // Objekte mit dieser Farbe
    int ciLinked = 0; // davon mit der Hausfarbe des CI verknüpft (Farbstil)
};
Usage colorUsage(const Editor& editor, const Color& color);
int replaceColor(Editor& editor, const Color& from, const Color& to);
// Mit Rückfrage, wenn Objekte die Farbe als Hausfarbe des CI tragen (objectName simpleReplaceCiQuestion): diese behalten
// sie. false = abgebrochen oder nichts geändert; changed = Zahl der Objekte
bool replaceColorAsking(Editor& editor, const Color& from, const Color& to, QWidget* parent, int* changed = nullptr);

// --- Gespeicherter Stil (Optionen der Masterseite «simpleStyle») -------------------------------------------------------
struct Stored {
    std::optional<Palette> palette;
    std::optional<FontPair> fonts;
    QString brandingId;   // Branding, das den Stil gesetzt hat (leer = eigener Stil)
    QString brandingName;
    bool modified = false; // seither angepasst (Rolle oder Schrift geändert)
};
Stored stored(const Document& doc);

// Der aktuelle Stil, wie ihn die Karte «Aktueller Stil» zeigt: immer fünf Farben und zwei Schriften. Gespeichert, sonst
// aus dem Dokument abgeleitet (ältere Dokumente), sonst die Grundpalette bzw. das CI
struct CurrentStyle {
    Palette palette;
    FontPair fonts;
    QString brandingId;
    QString name;           // Name des Brandings, sonst «Eigener Stil»
    bool own = true;        // kein Branding
    bool modified = false;  // seit dem Branding angepasst
};
CurrentStyle currentStyle(const Editor& editor);

// Farbe c der Gruppe from auf to übertragen: Helligkeitsabstand und Buntheit relativ (eine helle Tönung von from wird
// eine helle Tönung von to), Deckkraft bleibt
Color mapTint(const Color& c, const Color& from, const Color& to);

// --- Oberfläche: Abschnitt «Stil des Dokuments» im Register «Marke» ----------------------------------------------------
// Farbrollen (Klick wählt die Farbe der Rolle, auch leere), Schriften des Dokuments (Titel, Text), «Farbe überall ändern …»,
// Brandings nach Kategorien (Übersicht je Kategorie eine Reihe mit «Alle anzeigen ›», Vorschau beim Darüberfahren), Farben
// aus Fotos. Baut sich nach Änderungen am Dokument neu auf (verborgen erst beim Zeigen)

// Beispielseite im Branding (Hochformat): Grund = Hintergrundfarbe, Kopf in der Hauptfarbe mit Titel und Untertitel in der
// Titelschrift, Fotofeld in der Zweitfarbe, Fliesstext in der Textschrift, Schaltfläche in der Akzentfarbe. detailed:
// Fliesstext als Schrift (grosse Vorschau), sonst als Zeilen (Kachel); available: false = ausgegraut
QPixmap brandingPage(const Branding& branding, const QSize& size, qreal dpr, bool detailed, bool available = true);

class BrandingPreview;

class StylesPane : public QWidget {
    Q_OBJECT
public:
    explicit StylesPane(SimpleSidebar& bar, QWidget* parent = nullptr);
    void rebuild();
    // Für Tests: die Farbfelder der Rollen (objectName simpleStyleRole-<n>), Brandings (simpleStyleBranding-<id>), das
    // Farbpalettenfeld der Fotos (simpleStylePalette-photos), die Schriftfelder Titel/Text (simpleStyleFont-heading|body)
    QList<QToolButton*> roleButtons() const { return m_roleButtons; }
    QToolButton* brandingButton(const QString& id) const;
    QToolButton* paletteButton(const QString& id) const;
    QToolButton* fontButton(bool heading) const;
    // Eine Kategorie ganz zeigen («Alle anzeigen ›»), leer = Übersicht
    void showCategory(const QString& category);
    QString category() const { return m_category; }
    // Vorschau beim Darüberfahren: Verzögerung in ms (Tests), das Fenster (nullptr, solange nicht gezeigt) und sein Branding
    void setPreviewDelay(int ms);
    QWidget* previewWindow() const;
    QString previewBranding() const;
    void hidePreview();

protected:
    void showEvent(QShowEvent* event) override;
    void hideEvent(QHideEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void refresh();
    void chooseRole(int role, QToolButton* anchor);
    void chooseFont(bool heading, QToolButton* anchor);
    void startReplace(QWidget* anchor);
    void replaceDocumentColor(const Color& from, QWidget* anchor);
    void report(const QString& text) const;
    void applyBrandingTile(const Branding& branding);
    void schedulePreview(QToolButton* tile);
    SimpleSidebar& m_bar;
    QVBoxLayout* m_box = nullptr;
    QList<QToolButton*> m_roleButtons;
    QByteArray m_key;
    bool m_dirty = false;
    QString m_category; // leer = Übersicht
    BrandingPreview* m_preview = nullptr;
    QTimer* m_previewTimer = nullptr;
    QPointer<QToolButton> m_previewTile;
};

} // namespace simple::docstyle
} // namespace vek
