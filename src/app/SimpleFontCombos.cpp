// «Einfach» › Text › Schriftkombinationen (ROKA 16.12.2026, Teil B, Punkt 4): eigene Textgestaltungen aus TANGENTA-
// Objekten, je eine Gruppe aus bearbeitbaren Texten und wenigen Formen. Masse in Einheiten (100 = Breite der Gestaltung),
// Höhe einer Textzeile = Höhe der Glyphen. Texte aus SimpleSidebar::tr(), Schriften aus fonts-approved.json.
#include "SimpleFontCombos.h"

#include "Canvas.h"
#include "CiDialogs.h"
#include "Editor.h"
#include "GroupObject.h"
#include "RectangleObject.h"
#include "Serialization.h"
#include "SimpleGraphics.h"
#include "SimpleSidebar.h"
#include "SimpleStyles.h"
#include "SimpleUsage.h"
#include "TextObject.h"
#include "Theme.h"

#include <QApplication>
#include <QToolButton>
#include <QJsonArray>
#include <QLabel>
#include <QPainter>
#include <QShowEvent>
#include <QSignalBlocker>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <functional>

namespace vek::simple::combos {

namespace {

// Schriftarten der Entwürfe; jede mit einer Vorzugsliste aus fonts-approved.json
enum class Face { Condensed, Heavy, SerifDisplay, Serif, Sans, Script, Brush, Hand, Slab, Round, Elegant, Mono };

const QStringList& preferences(Face face)
{
    static const QHash<int, QStringList> lists{
        {int(Face::Condensed), {QStringLiteral("Bebas Neue"), QStringLiteral("Oswald"), QStringLiteral("Anton"), QStringLiteral("League Gothic"),
                                QStringLiteral("Fjalla One"), QStringLiteral("Barlow Condensed")}},
        {int(Face::Heavy), {QStringLiteral("Archivo Black"), QStringLiteral("Anton"), QStringLiteral("Montserrat"), QStringLiteral("Rubik"),
                            QStringLiteral("Poppins")}},
        {int(Face::SerifDisplay), {QStringLiteral("Playfair Display"), QStringLiteral("DM Serif Display"), QStringLiteral("Abril Fatface"),
                                   QStringLiteral("Libre Baskerville"), QStringLiteral("Noto Serif"), QStringLiteral("Liberation Serif")}},
        {int(Face::Serif), {QStringLiteral("Lora"), QStringLiteral("Merriweather"), QStringLiteral("Source Serif 4"), QStringLiteral("PT Serif"),
                            QStringLiteral("Noto Serif"), QStringLiteral("Caladea"), QStringLiteral("Liberation Serif")}},
        {int(Face::Sans), {QStringLiteral("Montserrat"), QStringLiteral("Inter"), QStringLiteral("Poppins"), QStringLiteral("Raleway"),
                           QStringLiteral("Lato"), QStringLiteral("Open Sans"), QStringLiteral("Roboto"), QStringLiteral("Noto Sans"),
                           QStringLiteral("Carlito"), QStringLiteral("Liberation Sans"), QStringLiteral("DejaVu Sans")}},
        {int(Face::Script), {QStringLiteral("Great Vibes"), QStringLiteral("Parisienne"), QStringLiteral("Allura"), QStringLiteral("Dancing Script"),
                             QStringLiteral("Alex Brush")}},
        {int(Face::Brush), {QStringLiteral("Pacifico"), QStringLiteral("Kaushan Script"), QStringLiteral("Yellowtail"), QStringLiteral("Dancing Script"),
                            QStringLiteral("Caveat")}},
        {int(Face::Hand), {QStringLiteral("Caveat"), QStringLiteral("Permanent Marker"), QStringLiteral("Kalam"), QStringLiteral("Patrick Hand")}},
        {int(Face::Slab), {QStringLiteral("Alfa Slab One"), QStringLiteral("Zilla Slab"), QStringLiteral("Arvo"), QStringLiteral("Bitter"),
                           QStringLiteral("Rokkitt")}},
        {int(Face::Round), {QStringLiteral("Fredoka"), QStringLiteral("Lilita One"), QStringLiteral("Nunito"), QStringLiteral("Quicksand"),
                            QStringLiteral("Comfortaa"), QStringLiteral("Rubik")}},
        {int(Face::Elegant), {QStringLiteral("Cinzel"), QStringLiteral("Cormorant Garamond"), QStringLiteral("Playfair Display"), QStringLiteral("Noto Serif")}},
        {int(Face::Mono), {QStringLiteral("Space Mono"), QStringLiteral("JetBrains Mono"), QStringLiteral("IBM Plex Mono"), QStringLiteral("Courier Prime"),
                           QStringLiteral("Cascadia Code"), QStringLiteral("Liberation Mono")}},
    };
    static const QStringList none;
    const auto it = lists.constFind(int(face));
    return it == lists.constEnd() ? none : *it;
}

// Titelschriften (mit «Schriften des Dokuments» die Titelschrift); übrige = Textschrift
bool headingFace(Face face)
{
    return face != Face::Sans && face != Face::Serif && face != Face::Mono;
}

// Erste vorhandene Schrift der Liste (merkt sich das Ergebnis); keine: Schreibschriften kursiv in einer Antiqua, die
// übrigen in der kräftigen Schrift der Elemente
struct Resolved {
    QString family;
    bool italicFallback = false;
};
Resolved resolve(Face face)
{
    static QHash<int, Resolved> cache;
    if (const auto it = cache.constFind(int(face)); it != cache.constEnd())
        return *it;
    Resolved r;
    for (const QString& f : preferences(face))
        if (docstyle::fontAvailable(f)) {
            r.family = f;
            break;
        }
    if (r.family.isEmpty()) {
        if (face == Face::Script || face == Face::Brush || face == Face::Hand) {
            r = resolve(Face::SerifDisplay);
            r.italicFallback = true;
        } else if (face == Face::Serif || face == Face::SerifDisplay || face == Face::Elegant) {
            r.family = QStringLiteral("Serif");
            for (const QString& f : preferences(Face::Serif))
                if (docstyle::fontAvailable(f)) {
                    r.family = f;
                    break;
                }
        } else {
            r.family = displayFontFamily();
        }
    }
    cache.insert(int(face), r);
    return r;
}

struct TextOptions {
    bool bold = false;
    bool italic = false;
    double tracking = 0;    // 1/1000 Geviert
    double rotate = 0;      // Grad (Bildschirm)
    TextParagraph::Align align = TextParagraph::Align::Center;
    double lineSpacing = 92;
    bool hollow = false;    // nur Umriss in der Farbe
    double hollowWidth = 0.9; // Einheiten
    bool strike = false;
};

class Builder {
public:
    Builder(double width, const ElementColors& colors, const std::optional<Fonts>& fonts)
        : u(width / 100.0)
        , c(colors)
        , m_fonts(fonts)
        , m_group(std::make_unique<GroupObject>())
    {
        // Schrift: im CI-Dokument dunkle Schrift des CI, sonst die Textfarbe des Dokuments (dunkle Palette: hell)
        ink = colors.ci ? colors.dark : colors.text;
        muted = mixColor(ink, lightnessOf(ink) > 0.5 ? Color(0, 0, 0) : Color(255, 255, 255), 0.35);
    }

    const double u;
    const ElementColors& c;
    Color ink;
    Color muted;
    QStringList texts;

    static double lightnessOf(const Color& col) { return col.toQColor().lightnessF(); }

    static Style fill(const Color& color)
    {
        Style s;
        s.fill = Fill::solid(color);
        s.stroke.reset();
        return s;
    }

    void rect(double x, double y, double w, double h, const Color& color, double radius = 0, std::optional<Color> border = std::nullopt,
              double borderWidth = 0)
    {
        auto r = std::make_unique<RectangleObject>(QSizeF(w * u, h * u));
        if (radius > 0) {
            r->setCornersLinked(true);
            for (RectangleObject::Corner k : {RectangleObject::TopLeft, RectangleObject::TopRight, RectangleObject::BottomRight, RectangleObject::BottomLeft})
                r->setCornerRadius(k, std::min(radius, std::min(w, h) / 2.0) * u);
        }
        r->setTransform(QTransform::fromTranslate(x * u, y * u));
        Style s = fill(color);
        if (border) {
            if (color.a == 0)
                s.fill = Fill::none();
            s.stroke = *border;
            s.strokeWidth = borderWidth * u;
        }
        r->setStyle(s);
        attachDetachedChild(*m_group, std::move(r));
    }

    // Text um (x, cy): x = Mitte (zentriert), linker bzw. rechter Rand; Glyphenhöhe height, höchstens maxWidth breit
    void text(const QString& s, Face face, double x, double cy, double height, double maxWidth, const Color& color, const TextOptions& o = {})
    {
        texts << s;
        const Resolved r = resolve(face);
        QString family = r.family;
        bool italic = o.italic || r.italicFallback;
        if (m_fonts) {
            family = headingFace(face) ? m_fonts->heading : m_fonts->body;
            italic = o.italic;
        }
        // Kräftige Titel: fett, ausser die Schrift ist schon schwer (sonst würde sie künstlich fetter)
        static const QStringList heavy{QStringLiteral("Archivo Black"), QStringLiteral("Anton"), QStringLiteral("Bebas Neue"), QStringLiteral("Alfa Slab One"),
                                       QStringLiteral("Abril Fatface"), QStringLiteral("Lilita One"), QStringLiteral("Luckiest Guy"),
                                       QStringLiteral("League Gothic"), QStringLiteral("Fjalla One"), QStringLiteral("Titan One")};
        const bool bold = o.bold || (face == Face::Heavy && !heavy.contains(family));
        auto t = std::make_unique<TextObject>(TextObject::Kind::Artistic);
        CharFormat f(family, 20.0, bold, italic);
        f.tracking = o.tracking;
        f.strikeout = o.strike;
        if (!o.hollow)
            f.color = color;
        t->setPlainText(s, f);
        t->applyToParagraphs([&o](TextParagraph& p) {
            p.align = o.align;
            p.lineSpacing = o.lineSpacing;
        });
        Style st = fill(color);
        if (o.hollow) {
            st.fill = Fill::none();
            st.stroke = color;
            st.join = Style::Join::Round;
        }
        t->setStyle(st);
        t->setName(QString(s).replace(QLatin1Char('\n'), QLatin1Char(' ')));
        t->setSampleText(t->plainText()); // Mustertext, bis er geändert wird (Vor dem Druck prüfen)
        QRectF ink = t->path().boundingRect();
        if (ink.isEmpty())
            ink = t->boundingRect();
        if (ink.width() > 0 && ink.height() > 0) {
            const double factor = std::min(height * u / ink.height(), maxWidth * u / ink.width());
            t->applyToAll([factor](CharFormat& cf) { cf.sizePt *= factor; });
            ink = t->path().boundingRect();
            if (ink.isEmpty())
                ink = t->boundingRect();
        }
        if (o.hollow) {
            Style h = t->style();
            h.strokeWidth = o.hollowWidth * u;
            t->setStyle(h);
        }
        const double ax = o.align == TextParagraph::Align::Left ? ink.left() : o.align == TextParagraph::Align::Right ? ink.right() : ink.center().x();
        const QPointF target(x * u, cy * u);
        QTransform m = QTransform::fromTranslate(target.x() - ax, target.y() - ink.center().y());
        if (o.rotate != 0)
            m = m * QTransform::fromTranslate(-target.x(), -target.y()) * QTransform().rotate(o.rotate) * QTransform::fromTranslate(target.x(), target.y());
        t->applyTransform(m);
        attachDetachedChild(*m_group, std::move(t));
    }

    std::unique_ptr<GroupObject> finish(const QString& name)
    {
        m_group->setName(name);
        return std::move(m_group);
    }

private:
    std::optional<Fonts> m_fonts;
    std::unique_ptr<GroupObject> m_group;
};

using Align = TextParagraph::Align;

TextOptions spaced(double tracking, bool bold = false)
{
    TextOptions o;
    o.tracking = tracking;
    o.bold = bold;
    return o;
}

TextOptions left(TextOptions o = {})
{
    o.align = Align::Left;
    return o;
}

TextOptions tilted(double degrees, TextOptions o = {})
{
    o.rotate = degrees;
    return o;
}

TextOptions italicText(TextOptions o = {})
{
    o.italic = true;
    return o;
}

struct Spec {
    const char* id;
    std::function<QString()> name;
    std::function<void(Builder&)> build;
};

const QList<Spec>& specs()
{
    using B = Builder;
    using F = Face;
    static const QList<Spec> list{
        {"combo-headline", [] { return SimpleSidebar::tr("Schlagzeile mit Unterzeile"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("GROSSE NEUIGKEITEN"), F::Condensed, 50, 12, 16, 96, b.ink, spaced(20));
             b.rect(38, 24, 24, 1.2, b.c.primary);
             b.text(SimpleSidebar::tr("Alles Wichtige auf einen Blick"), F::Sans, 50, 31, 4.6, 90, b.c.primary);
         }},
        {"combo-sale-stack", [] { return SimpleSidebar::tr("Sale dreifach"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("SALE"), F::Heavy, 50, 10, 18, 90, b.c.primary, spaced(30));
             TextOptions h = spaced(30);
             h.hollow = true;
             b.text(SimpleSidebar::tr("SALE"), F::Heavy, 50, 32, 18, 90, b.c.primary, h);
             b.text(SimpleSidebar::tr("SALE"), F::Heavy, 50, 54, 18, 90, mixColor(b.c.primary, Color(255, 255, 255), 0.5), h);
         }},
        {"combo-summer-fest", [] { return SimpleSidebar::tr("Sommerfest"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Sommer"), F::Brush, 50, 13, 17, 80, b.c.primary, tilted(-5));
             b.text(SimpleSidebar::tr("FEST"), F::Heavy, 50, 35, 20, 70, b.ink, spaced(80));
             b.text(SimpleSidebar::tr("Samstag, 12. Juli · ab 14 Uhr"), F::Sans, 50, 51, 4.6, 80, b.ink);
         }},
        {"combo-quote", [] { return SimpleSidebar::tr("Zitat"); },
         [](B& b) {
             b.text(QStringLiteral("“"), F::SerifDisplay, 50, 8, 12, 20, b.c.primary);
             b.text(SimpleSidebar::tr("Gemeinsam geplant\nist doppelt gefeiert."), F::Serif, 50, 27, 15, 90, b.ink, italicText());
             b.text(SimpleSidebar::tr("– Aus dem Vereinsleben"), F::Sans, 50, 43, 3.6, 70, b.muted, spaced(40));
         }},
        {"combo-price", [] { return SimpleSidebar::tr("Preis"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("nur"), F::Brush, 18, 9, 8, 30, b.c.primary, tilted(-10));
             b.text(SimpleSidebar::tr("CHF 49.–"), F::Heavy, 50, 23, 16, 88, b.ink);
             TextOptions s;
             s.strike = true;
             b.text(SimpleSidebar::tr("statt CHF 69.–"), F::Sans, 50, 38, 4.6, 60, b.muted, s);
         }},
        {"combo-discount", [] { return SimpleSidebar::tr("Rabatt"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("−30 %"), F::Condensed, 50, 16, 28, 96, b.c.primary);
             b.text(SimpleSidebar::tr("AUF ALLES"), F::Sans, 50, 38, 5, 80, b.ink, spaced(350, true));
         }},
        {"combo-opening", [] { return SimpleSidebar::tr("Eröffnung"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("GROSSE"), F::Sans, 50, 4, 4.2, 60, b.c.primary, spaced(450, true));
             b.text(SimpleSidebar::tr("Eröffnung"), F::SerifDisplay, 50, 18, 14, 94, b.ink);
             b.rect(30, 29, 40, 0.7, b.c.primary);
             b.text(SimpleSidebar::tr("Freitag, 3. April · 17 Uhr"), F::Sans, 50, 35, 4, 80, b.ink);
         }},
        {"combo-invitation", [] { return SimpleSidebar::tr("Einladung"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Einladung"), F::Script, 50, 13, 18, 90, b.c.primary);
             b.text(SimpleSidebar::tr("ZUM GEBURTSTAG"), F::Elegant, 50, 31, 4.6, 80, b.ink, spaced(260));
         }},
        {"combo-save-date", [] { return SimpleSidebar::tr("Save the Date"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Save the Date"), F::Script, 50, 11, 14, 88, b.c.primary);
             b.text(SimpleSidebar::tr("14 · 06 · 2027"), F::Condensed, 50, 29, 12, 86, b.ink, spaced(60));
         }},
        {"combo-welcome", [] { return SimpleSidebar::tr("Willkommen"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("HERZLICH"), F::Sans, 50, 4, 4, 60, b.ink, spaced(500, true));
             b.text(SimpleSidebar::tr("Willkommen"), F::Script, 50, 19, 16, 96, b.c.primary);
         }},
        {"combo-concert", [] { return SimpleSidebar::tr("Konzert"); },
         [](B& b) {
             b.rect(38, 0, 24, 9, b.c.primary, 2);
             b.text(SimpleSidebar::tr("LIVE"), F::Sans, 50, 4.5, 4.2, 18, b.c.light, spaced(250, true));
             b.text(SimpleSidebar::tr("KONZERT"), F::Condensed, 50, 22, 18, 94, b.ink, spaced(40));
             b.text(SimpleSidebar::tr("im Stadtpark · Eintritt frei"), F::Sans, 50, 38, 4.2, 80, b.c.primary);
         }},
        {"combo-new", [] { return SimpleSidebar::tr("Neu eingetroffen"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("NEU"), F::Heavy, 50, 12, 22, 80, b.c.primary, spaced(40));
             b.text(SimpleSidebar::tr("eingetroffen"), F::Brush, 56, 30, 10, 70, b.ink, tilted(-4));
         }},
        {"combo-thanks", [] { return SimpleSidebar::tr("Danke"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Danke!"), F::Brush, 50, 13, 20, 80, b.c.primary);
             b.text(SimpleSidebar::tr("für Ihre Unterstützung"), F::Serif, 50, 32, 5, 80, b.ink, italicText());
         }},
        {"combo-workshop", [] { return SimpleSidebar::tr("Workshop"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("WORKSHOP"), F::Sans, 50, 4, 4, 60, b.c.primary, spaced(450, true));
             b.text(SimpleSidebar::tr("Kreativ mit Farbe"), F::SerifDisplay, 50, 17, 11, 94, b.ink);
             b.text(SimpleSidebar::tr("Anmeldung bis 30. Mai"), F::Sans, 50, 30, 4.3, 70, b.muted);
         }},
        {"combo-hours", [] { return SimpleSidebar::tr("Öffnungszeiten"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Öffnungszeiten"), F::SerifDisplay, 50, 6, 8, 80, b.ink);
             b.rect(40, 14, 20, 0.7, b.c.primary);
             TextOptions o;
             o.lineSpacing = 120;
             b.text(SimpleSidebar::tr("Mo – Fr  8 – 18 Uhr\nSa  9 – 16 Uhr"), F::Sans, 50, 25, 10, 70, b.ink, o);
         }},
        {"combo-flea", [] { return SimpleSidebar::tr("Flohmarkt"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("FLOH"), F::Condensed, 50, 11, 20, 90, b.c.primary, spaced(60));
             b.text(SimpleSidebar::tr("MARKT"), F::Condensed, 50, 34, 20, 90, b.ink, spaced(60));
             b.text(SimpleSidebar::tr("Sonntag ab 9 Uhr"), F::Hand, 50, 52, 6, 70, b.c.primary);
         }},
        {"combo-christmas", [] { return SimpleSidebar::tr("Frohe Weihnachten"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Frohe"), F::Script, 50, 10, 14, 70, b.c.primary);
             b.text(SimpleSidebar::tr("WEIHNACHTEN"), F::Elegant, 50, 26, 7.5, 94, b.ink, spaced(120));
         }},
        {"combo-new-year", [] { return SimpleSidebar::tr("Gutes neues Jahr"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Gutes neues Jahr"), F::Script, 50, 8, 10, 86, b.ink);
             b.text(QStringLiteral("2027"), F::Condensed, 50, 29, 26, 80, b.c.primary, spaced(40));
         }},
        {"combo-weekly-offer", [] { return SimpleSidebar::tr("Angebot der Woche"); },
         [](B& b) {
             b.rect(14, 0, 72, 8, b.c.primary, 4);
             b.text(SimpleSidebar::tr("ANGEBOT DER WOCHE"), F::Sans, 50, 4, 3.4, 64, b.c.light, spaced(180, true));
             b.text(SimpleSidebar::tr("Frische Erdbeeren"), F::SerifDisplay, 50, 17, 9, 94, b.ink);
             b.text(SimpleSidebar::tr("CHF 4.90"), F::Heavy, 50, 30, 9, 60, b.c.primary);
         }},
        {"combo-chapter", [] { return SimpleSidebar::tr("Kapitel"); },
         [](B& b) {
             b.text(QStringLiteral("01"), F::Condensed, 0, 13, 26, 30, b.c.primary, left());
             b.rect(28, 1, 0.8, 24, b.c.primary);
             b.text(SimpleSidebar::tr("Einleitung"), F::SerifDisplay, 33, 9, 9, 66, b.ink, left());
             b.text(SimpleSidebar::tr("Worum es in diesem Teil geht"), F::Sans, 33, 20, 4.2, 66, b.muted, left());
         }},
        {"combo-number", [] { return SimpleSidebar::tr("Zahl mit Erklärung"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("250+"), F::Heavy, 50, 12, 22, 80, b.c.primary);
             b.text(SimpleSidebar::tr("zufriedene Kundschaft"), F::Sans, 50, 31, 4.6, 80, b.ink, spaced(40));
         }},
        {"combo-anniversary", [] { return SimpleSidebar::tr("Jubiläum"); },
         [](B& b) {
             b.text(QStringLiteral("25"), F::Condensed, 50, 15, 28, 60, b.c.primary);
             b.text(SimpleSidebar::tr("JAHRE"), F::Sans, 50, 35, 4.6, 60, b.ink, spaced(550, true));
             b.text(SimpleSidebar::tr("Musikverein"), F::Script, 50, 46, 8, 70, b.c.primary);
         }},
        {"combo-summer-cinema", [] { return SimpleSidebar::tr("Sommernachtskino"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("SOMMER"), F::Condensed, 50, 7, 12, 90, b.ink, spaced(40));
             b.text(SimpleSidebar::tr("NACHTS"), F::Condensed, 50, 22, 12, 90, b.c.primary, spaced(40));
             b.text(SimpleSidebar::tr("KINO"), F::Condensed, 50, 37, 12, 90, b.c.second, spaced(40));
         }},
        {"combo-did-you-know", [] { return SimpleSidebar::tr("Wussten Sie?"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Wussten Sie?"), F::Brush, 50, 8, 11, 80, b.c.primary);
             TextOptions o;
             o.lineSpacing = 115;
             b.text(SimpleSidebar::tr("Hier steht eine kurze,\nspannende Tatsache."), F::Sans, 50, 25, 9.5, 86, b.ink, o);
         }},
        {"combo-tip", [] { return SimpleSidebar::tr("Tipp"); },
         [](B& b) {
             b.rect(0, 1, 22, 10, b.c.primary, 5);
             b.text(SimpleSidebar::tr("TIPP"), F::Sans, 11, 6, 4.2, 16, b.c.light, spaced(150, true));
             TextOptions o = left();
             o.lineSpacing = 110;
             b.text(SimpleSidebar::tr("Ein kurzer Hinweis für alle,\ndie mehr wissen möchten"), F::Sans, 27, 6, 8.4, 73, b.ink, o);
         }},
        {"combo-menu", [] { return SimpleSidebar::tr("Tagesmenü"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Tagesmenü"), F::Script, 50, 9, 13, 80, b.c.primary);
             b.text(SimpleSidebar::tr("Kürbissuppe · Risotto · Tiramisu"), F::Serif, 50, 24, 4.4, 92, b.ink);
         }},
        {"combo-contact", [] { return SimpleSidebar::tr("Kontakt"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Kontakt"), F::SerifDisplay, 0, 6, 8, 60, b.ink, left());
             b.rect(0, 13, 12, 0.8, b.c.primary);
             TextOptions o = left();
             o.lineSpacing = 120;
             b.text(SimpleSidebar::tr("info@beispiel.ch\n+41 71 000 00 00"), F::Sans, 0, 22, 9, 70, b.ink, o);
         }},
        {"combo-run", [] { return SimpleSidebar::tr("Stadtlauf"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("LAUF"), F::Heavy, 50, 11, 20, 80, b.c.primary, italicText(spaced(20)));
             b.rect(20, 25, 60, 0.8, b.ink);
             b.text(SimpleSidebar::tr("Stadtlauf · 10 km · 7. Juni"), F::Sans, 50, 31, 4, 80, b.ink, spaced(50, true));
         }},
        {"combo-kids", [] { return SimpleSidebar::tr("Kindernachmittag"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Kinder"), F::Round, 50, 11, 18, 80, b.c.primary);
             b.text(SimpleSidebar::tr("nachmittag"), F::Brush, 58, 27, 10, 70, b.c.second, tilted(-4));
         }},
        {"combo-reading", [] { return SimpleSidebar::tr("Lesung"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("LESUNG"), F::Elegant, 50, 4, 5, 60, b.ink, spaced(400));
             b.text(SimpleSidebar::tr("Ein Abend mit Geschichten"), F::SerifDisplay, 50, 16, 8, 94, b.c.primary, italicText());
             b.text(SimpleSidebar::tr("mit anschliessendem Apéro"), F::Sans, 50, 27, 4.3, 70, b.muted);
         }},
        {"combo-extra", [] { return SimpleSidebar::tr("Extrablatt"); },
         [](B& b) {
             b.rect(0, 0, 100, 0.9, b.ink);
             b.rect(0, 1.9, 100, 0.35, b.ink);
             b.text(SimpleSidebar::tr("Extrablatt"), F::SerifDisplay, 50, 13, 13, 90, b.ink);
             b.rect(0, 23.6, 100, 0.35, b.ink);
             b.rect(0, 24.8, 100, 0.9, b.ink);
             b.text(SimpleSidebar::tr("Ausgabe Nr. 12 · gratis"), F::Serif, 50, 31, 4.6, 70, b.ink, italicText());
         }},
        {"combo-voucher", [] { return SimpleSidebar::tr("Gutschein"); },
         [](B& b) {
             b.rect(0, 0, 100, 44, Color(0, 0, 0, 0), 4, b.c.primary, 0.7);
             b.text(SimpleSidebar::tr("GUTSCHEIN"), F::Sans, 50, 8, 4, 60, b.ink, spaced(450, true));
             b.text(SimpleSidebar::tr("10 %"), F::Condensed, 50, 21, 15, 60, b.c.primary);
             b.text(SimpleSidebar::tr("Code: HERBST10"), F::Mono, 50, 36, 3.8, 60, b.ink);
         }},
        {"combo-date", [] { return SimpleSidebar::tr("Datum"); },
         [](B& b) {
             b.rect(30, 0, 40, 38, Color(255, 255, 255), 3, b.c.primary, 0.8);
             b.rect(30, 0, 40, 10, b.c.primary, 3);
             b.rect(30, 6, 40, 4, b.c.primary);
             b.text(SimpleSidebar::tr("JULI"), F::Sans, 50, 5, 3.8, 30, b.c.light, spaced(250, true));
             b.text(QStringLiteral("12"), F::Condensed, 50, 24, 15, 30, b.ink);
         }},
        {"combo-motto", [] { return SimpleSidebar::tr("Motto"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Gemeinsam"), F::Script, 50, 9, 12, 80, b.c.primary);
             b.text(SimpleSidebar::tr("STARK"), F::Heavy, 50, 27, 18, 84, b.ink, spaced(60));
         }},
        {"combo-wedding", [] { return SimpleSidebar::tr("Hochzeit"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Anna & Luca"), F::Script, 50, 11, 14, 90, b.c.primary);
             b.text(SimpleSidebar::tr("HEIRATEN"), F::Elegant, 50, 27, 4.6, 60, b.ink, spaced(450));
             b.text(SimpleSidebar::tr("21. August 2027 · im Rosengarten"), F::Serif, 50, 35, 3.6, 80, b.muted, italicText());
         }},
        {"combo-last-chance", [] { return SimpleSidebar::tr("Letzte Chance"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("LETZTE"), F::Sans, 50, 4, 4.4, 60, b.ink, spaced(450, true));
             // Versetzt: Fläche in der Zweitfarbe, darüber die hohlen Buchstaben
             b.text(SimpleSidebar::tr("CHANCE"), F::Heavy, 51.5, 20.5, 15, 90, b.c.second, spaced(30));
             TextOptions h = spaced(30);
             h.hollow = true;
             h.hollowWidth = 0.7;
             b.text(SimpleSidebar::tr("CHANCE"), F::Heavy, 50, 19, 15, 90, b.c.primary, h);
             b.text(SimpleSidebar::tr("nur noch bis Samstag"), F::Hand, 50, 35, 5.5, 70, b.ink);
         }},
        {"combo-team", [] { return SimpleSidebar::tr("Unser Team"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Unser"), F::Script, 50, 8, 11, 60, b.c.primary);
             b.text(SimpleSidebar::tr("TEAM"), F::Condensed, 50, 25, 17, 80, b.ink, spaced(120));
         }},
        {"combo-club-evening", [] { return SimpleSidebar::tr("Vereinsabend"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Herbst"), F::SerifDisplay, 50, 9, 12, 70, b.c.primary, italicText());
             b.text(SimpleSidebar::tr("VEREINSABEND"), F::Sans, 50, 23, 5.4, 90, b.ink, spaced(260, true));
             b.rect(12, 32.6, 26, 0.5, b.c.primary);
             b.rect(62, 32.6, 26, 0.5, b.c.primary);
             b.text(QStringLiteral("2027"), F::Sans, 50, 33, 3.4, 20, b.c.primary, spaced(200, true));
         }},
        {"combo-big-small", [] { return SimpleSidebar::tr("Gross und klein"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Frisch"), F::Slab, 50, 11, 18, 90, b.c.primary);
             b.text(SimpleSidebar::tr("VOM HOF"), F::Sans, 50, 29, 5, 70, b.ink, spaced(400, true));
         }},
        {"combo-question", [] { return SimpleSidebar::tr("Frage"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Lust auf"), F::Hand, 50, 7, 8, 60, b.ink);
             b.text(SimpleSidebar::tr("MEHR?"), F::Condensed, 50, 24, 20, 80, b.c.primary, spaced(40));
         }},
    };
    return list;
}

const Spec* spec(const QString& id)
{
    for (const Spec& s : specs())
        if (id == QLatin1String(s.id))
            return &s;
    return nullptr;
}

} // namespace

std::optional<Fonts> documentFonts(const Editor& editor)
{
    if (const std::optional<docstyle::FontPair> ci = docstyle::ciFontPair(editor))
        return Fonts{ci->heading, ci->body};
    if (const docstyle::Stored stored = docstyle::stored(editor.document()); stored.fonts)
        return Fonts{stored.fonts->heading, stored.fonts->body};
    return std::nullopt;
}

QStringList ids()
{
    QStringList out;
    for (const Spec& s : specs())
        out << QString::fromLatin1(s.id);
    return out;
}

QString name(const QString& id)
{
    const Spec* s = spec(id);
    return s ? s->name() : QString();
}

std::unique_ptr<GroupObject> make(const QString& id, double width, const ElementColors& colors, const std::optional<Fonts>& fonts)
{
    const Spec* s = spec(id);
    if (!s)
        return {};
    Builder b(width, colors, fonts);
    s->build(b);
    return b.finish(s->name());
}

QStringList texts(const QString& id)
{
    const Spec* s = spec(id);
    if (!s)
        return {};
    ElementColors colors;
    colors.font = displayFontFamily();
    Builder b(60.0, colors, std::nullopt);
    s->build(b);
    return b.texts;
}

QStringList wantedFamilies()
{
    QStringList out;
    for (int f = 0; f <= int(Face::Mono); ++f)
        for (const QString& family : preferences(Face(f)))
            if (!out.contains(family))
                out << family;
    return out;
}

// --- Abschnitt im Register «Text» -------------------------------------------------------------------------------------

CombosPane::CombosPane(SimpleSidebar& bar, QWidget* parent)
    : QWidget(parent)
    , m_bar(bar)
    , m_ids(ids())
{
    setObjectName(QStringLiteral("simpleCombos"));
    auto* box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    box->setSpacing(6);
    // Schalter als Chip wie die Kategorien im Register «Vorlagen» (im dunklen Schema gut sichtbar)
    m_documentFonts = new QToolButton(this);
    m_documentFonts->setObjectName(QStringLiteral("simpleComboDocumentFonts"));
    m_documentFonts->setProperty("chip", true);
    m_documentFonts->setCheckable(true);
    m_documentFonts->setCursor(Qt::PointingHandCursor);
    m_documentFonts->hide();
    connect(m_documentFonts, &QToolButton::toggled, this, [this] { updateContext(); });
    box->addWidget(m_documentFonts, 0, Qt::AlignLeft);
    m_tiles = new TileView(*this, 2, false, this);
    m_tiles->setAspect(0.62);
    QList<int> items;
    for (int i = 0; i < m_ids.size(); ++i)
        items << i;
    m_tiles->setItems(items);
    connect(m_tiles, &TileView::elementActivated, this, [this](const QString& id) { insert(id); });
    box->addWidget(m_tiles);
    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    m_timer->setInterval(0);
    connect(m_timer, &QTimer::timeout, this, [this] {
        // Einige Vorschaubilder je Durchgang, damit das Register beim ersten Öffnen nicht hängt
        for (int n = 0; n < 4 && !m_queue.isEmpty(); ++n) {
            const Request r = m_queue.takeFirst();
            const QString key = cacheKey(r.item, r.size, r.dpr);
            if (!m_cache.contains(key))
                m_cache.insert(key, render(r.item, r.size, r.dpr));
        }
        m_tiles->refresh();
        if (!m_queue.isEmpty())
            m_timer->start();
    });
    // Farben und Schriften des Dokuments: Vorschaubilder neu (nur sichtbar)
    connect(&m_bar.editor(), &Editor::documentChanged, this, [this] {
        if (isVisible())
            updateContext();
    });
    connect(&m_bar.editor(), &Editor::documentReplaced, this, [this] { updateContext(); });
    theme::bind(this, [this] {
        m_cache.clear();
        m_tiles->refresh();
    });
    updateContext();
}

void CombosPane::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    updateContext();
}

std::optional<Fonts> CombosPane::fontsInUse() const
{
    if (m_documentFonts->isHidden() || !m_documentFonts->isChecked())
        return std::nullopt;
    return documentFonts(m_bar.editor());
}

void CombosPane::updateContext()
{
    const Editor& ed = m_bar.editor();
    const std::optional<Fonts> fonts = documentFonts(ed);
    const bool ci = ed.hasCi();
    // Schalter: im CI-Dokument «In den Schriften des CI» (an; erzwungen, wenn das CI keine fremden Schriften erlaubt),
    // mit Schriftpaar «In den Schriften des Dokuments»
    {
        const QSignalBlocker block(m_documentFonts);
        m_documentFonts->setVisible(fonts.has_value());
        if (fonts) {
            const QString text = ci ? SimpleSidebar::tr("In den Schriften des CI") : SimpleSidebar::tr("In den Schriften des Dokuments");
            if (m_documentFonts->text() != text) {
                m_documentFonts->setText(text);
                m_documentFonts->setChecked(ci); // Vorgabe beim Wechsel der Art
            }
            const bool forced = !docstyle::foreignFontsAllowed(ed);
            if (forced)
                m_documentFonts->setChecked(true);
            m_documentFonts->setEnabled(!forced);
            m_documentFonts->setToolTip(SimpleSidebar::tr("Titel in %1, Text in %2").arg(fonts->heading, fonts->body));
        }
    }
    const ElementColors c = elementColors(ed);
    const std::optional<Fonts> used = fontsInUse();
    const QString context = c.primary.toHex() + c.second.toHex() + c.text.toHex() + c.dark.toHex() + c.light.toHex()
                            + (used ? used->heading + QLatin1Char('|') + used->body : QString());
    if (context == m_context)
        return;
    m_context = context;
    m_cache.clear();
    m_queue.clear();
    m_tiles->refresh();
}

QString CombosPane::cacheKey(int item, const QSize& size, qreal dpr) const
{
    return QStringLiteral("%1|%2x%3@%4").arg(item).arg(size.width()).arg(size.height()).arg(dpr);
}

QPixmap CombosPane::render(int item, const QSize& size, qreal dpr) const
{
    const ElementColors colors = elementColors(m_bar.editor());
    std::unique_ptr<GroupObject> group = make(m_ids.value(item), 100.0, colors, fontsInUse());
    const QSize px(std::max(1, int(std::lround(size.width() * dpr))), std::max(1, int(std::lround(size.height() * dpr))));
    QPixmap pm(px);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    // Papier: weiss; ist die Schrift des Dokuments hell (dunkle Palette), dessen Hintergrund
    Color paper(255, 255, 255);
    const Color ink = colors.ci ? colors.dark : colors.text;
    if (ink.toQColor().lightnessF() > 0.6) {
        const docstyle::Stored stored = docstyle::stored(m_bar.editor().document());
        paper = stored.palette ? stored.palette->colors[std::size_t(docstyle::Role::Background)] : Color(0x2b, 0x2f, 0x36);
    }
    const QRectF r(0, 0, size.width(), size.height());
    p.setPen(Qt::NoPen);
    p.setBrush(paper.toQColor());
    p.drawRoundedRect(r, 5, 5);
    if (group) {
        const QImage img = ciui::renderObjects(QJsonArray{serial::toJson(*group, serial::Ids::Drop)}, int(std::max(px.width(), px.height())));
        if (!img.isNull()) {
            const QSizeF fit = QSizeF(img.size()).scaled(r.size() * 0.84, Qt::KeepAspectRatio);
            p.drawImage(QRectF(r.center().x() - fit.width() / 2, r.center().y() - fit.height() / 2, fit.width(), fit.height()), img);
        }
    }
    return pm;
}

QString CombosPane::tileId(int item) const
{
    return m_ids.value(item);
}

QString CombosPane::tileName(int item) const
{
    return name(m_ids.value(item));
}

QString CombosPane::tileToolTip(int item) const
{
    return SimpleSidebar::tr("%1 – klicken fügt ein, Doppelklick auf einen Text ändert ihn").arg(tileName(item));
}

QPixmap CombosPane::tileThumbnail(int item, const QSize& size, qreal dpr)
{
    const QString key = cacheKey(item, size, dpr);
    if (const auto it = m_cache.constFind(key); it != m_cache.constEnd())
        return *it;
    // Ziehbild und kleine Grössen gleich, sonst nach und nach
    if (size.width() <= 48) {
        const QPixmap pm = render(item, size, dpr);
        m_cache.insert(key, pm);
        return pm;
    }
    if (std::none_of(m_queue.cbegin(), m_queue.cend(), [&](const Request& r) { return r.item == item && r.size == size && r.dpr == dpr; }))
        m_queue.append({item, size, dpr});
    m_timer->start();
    return {};
}

QString CombosPane::tileDragData(int item) const
{
    return QStringLiteral("text:") + m_ids.value(item);
}

void CombosPane::flushThumbnails()
{
    m_tiles->refresh();
    QApplication::processEvents();
    while (!m_queue.isEmpty()) {
        const Request r = m_queue.takeFirst();
        const QString key = cacheKey(r.item, r.size, r.dpr);
        if (!m_cache.contains(key))
            m_cache.insert(key, render(r.item, r.size, r.dpr));
    }
    m_tiles->refresh();
}

NodeId CombosPane::insert(const QString& id, std::optional<QPointF> at)
{
    Editor& ed = m_bar.editor();
    // Etwa drei Fünftel der Seitenbreite
    const double width = std::clamp(ed.currentPage().size().width() * 0.6, 30.0, 400.0);
    std::unique_ptr<GroupObject> group = make(id, width, elementColors(ed), fontsInUse());
    if (!group)
        return InvalidNodeId;
    if (m_bar.canvas().toolId() != ToolId::Pick)
        m_bar.canvas().setTool(ToolId::Pick);
    return ed.insertCentered(std::move(group), at, SimpleSidebar::tr("%1 einfügen").arg(name(id)));
}

} // namespace vek::simple::combos
