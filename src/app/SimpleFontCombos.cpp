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
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QScrollBar>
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
    bool uniform = false;   // Höhe = Höhe von «Hg» in dieser Schrift (Zeilen einer Tabelle gleich gross, auf einer Grundlinie)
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
        onInk = lightnessOf(ink) > 0.5 ? Color(0x22, 0x22, 0x22) : Color(255, 255, 255);
    }

    const double u;
    const ElementColors& c;
    Color ink;
    Color muted;
    Color onInk; // Schrift auf einer Fläche in der Schriftfarbe
    QStringList texts;

    static Color clear() { return Color(0, 0, 0, 0); }
    // Die Farbe aus options, die sich von bg am deutlichsten abhebt (Kontrast nach WCAG)
    static Color best(const Color& bg, const QList<Color>& options)
    {
        auto lum = [](const Color& c) {
            auto ch = [](int v) {
                const double x = v / 255.0;
                return x <= 0.03928 ? x / 12.92 : std::pow((x + 0.055) / 1.055, 2.4);
            };
            return 0.2126 * ch(c.r) + 0.7152 * ch(c.g) + 0.0722 * ch(c.b);
        };
        const double lb = lum(bg);
        Color out = options.value(0);
        double bestRatio = -1;
        for (const Color& c : options) {
            const double lc = lum(c);
            const double ratio = (std::max(lb, lc) + 0.05) / (std::min(lb, lc) + 0.05);
            if (ratio > bestRatio) {
                bestRatio = ratio;
                out = c;
            }
        }
        return out;
    }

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

    // Text um (x, cy): x = Mitte (zentriert), linker bzw. rechter Rand; Glyphenhöhe height, höchstens maxWidth breit.
    // Ergebnis: belegtes Rechteck in Einheiten
    QRectF text(const QString& s, Face face, double x, double cy, double height, double maxWidth, const Color& color, const TextOptions& o = {})
    {
        texts << s;
        QRectF box;
        attachDetachedChild(*m_group, build(s, face, x, cy, height, maxWidth, color, o, &box));
        return box;
    }
    // Rechteck, das text() belegen würde (ohne etwas anzulegen)
    QRectF measure(const QString& s, Face face, double x, double cy, double height, double maxWidth, const TextOptions& o = {})
    {
        QRectF box;
        build(s, face, x, cy, height, maxWidth, Color(0, 0, 0), o, &box);
        return box;
    }
    // Fläche um ein Rechteck (Einheiten) mit Rand padX/padY; radius < 0 = halbe Höhe (Pille)
    void pill(const QRectF& around, double padX, double padY, const Color& color, double radius = -1)
    {
        const QRectF r = around.adjusted(-padX, -padY, padX, padY);
        rect(r.x(), r.y(), r.width(), r.height(), color, radius < 0 ? r.height() / 2 : radius);
    }

private:
    std::unique_ptr<TextObject> build(const QString& s, Face face, double x, double cy, double height, double maxWidth, const Color& color,
                                      const TextOptions& o, QRectF* box)
    {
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
        // Gleichmässig: Bezug ist «Hg» in derselben Schrift (gleiche Grundlinie wie der Text)
        QRectF ref;
        if (o.uniform) {
            TextObject probe(TextObject::Kind::Artistic);
            probe.setPlainText(QStringLiteral("Hg"), f);
            ref = probe.path().boundingRect();
        }
        if (ink.width() > 0 && ink.height() > 0) {
            const double h = o.uniform && ref.height() > 0 ? ref.height() : ink.height();
            const double factor = std::min(height * u / h, maxWidth * u / ink.width());
            t->applyToAll([factor](CharFormat& cf) { cf.sizePt *= factor; });
            ink = t->path().boundingRect();
            if (ink.isEmpty())
                ink = t->boundingRect();
            ref = QRectF(ref.topLeft() * factor, ref.size() * factor);
        }
        if (o.hollow) {
            Style h = t->style();
            h.strokeWidth = o.hollowWidth * u;
            t->setStyle(h);
        }
        const double ax = o.align == TextParagraph::Align::Left ? ink.left() : o.align == TextParagraph::Align::Right ? ink.right() : ink.center().x();
        const double ay = o.uniform && !ref.isEmpty() ? ref.center().y() : ink.center().y();
        const QPointF target(x * u, cy * u);
        QTransform m = QTransform::fromTranslate(target.x() - ax, target.y() - ay);
        if (o.rotate != 0)
            m = m * QTransform::fromTranslate(-target.x(), -target.y()) * QTransform().rotate(o.rotate) * QTransform::fromTranslate(target.x(), target.y());
        t->applyTransform(m);
        if (box) {
            const QRectF placed = t->path().boundingRect();
            *box = QRectF(placed.topLeft() / u, placed.size() / u);
        }
        return t;
    }

public:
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

TextOptions right(TextOptions o = {})
{
    o.align = Align::Right;
    return o;
}

TextOptions uniform(TextOptions o = {})
{
    o.uniform = true;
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
        // --- Weitere Gestaltungen (ROKA 17.12.2026): Titel, Zitate, Angebote, Sale, Anlässe, Einladungen, Infos, Speisekarten, Etiketten
        {"combo-title-bar", [] { return SimpleSidebar::tr("Titel mit Balken"); },
         [](B& b) {
             b.rect(0, 0, 2.4, 36, b.c.primary);
             b.text(SimpleSidebar::tr("NEUE SAISON"), F::Condensed, 7, 10, 14, 92, b.ink, left(spaced(40)));
             b.text(SimpleSidebar::tr("Ideen, die bleiben"), F::Serif, 7, 25, 6, 90, b.muted, left(italicText()));
             b.text(SimpleSidebar::tr("FRÜHLING 2027"), F::Sans, 7, 33, 3.2, 60, b.c.primary, left(spaced(300, true)));
         }},
        {"combo-title-tag", [] { return SimpleSidebar::tr("Titel mit Etikett"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Jahresbericht"), F::SerifDisplay, 50, 11, 15, 94, b.ink);
             const QString tag = SimpleSidebar::tr("AUSGABE 2027");
             b.pill(b.measure(tag, F::Sans, 50, 29, 3.2, 60, spaced(250, true)), 4.5, 2.6, b.c.primary);
             b.text(tag, F::Sans, 50, 29, 3.2, 60, b.c.light, spaced(250, true));
         }},
        {"combo-title-essential", [] { return SimpleSidebar::tr("Das Wesentliche"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("DAS"), F::Sans, 50, 3, 3.6, 30, b.c.primary, spaced(600, true));
             b.text(SimpleSidebar::tr("Wesentliche"), F::SerifDisplay, 50, 16, 13, 94, b.ink, italicText());
             b.text(SimpleSidebar::tr("IN DREI MINUTEN ERKLÄRT"), F::Sans, 50, 29, 3.4, 80, b.muted, spaced(350, true));
         }},
        {"combo-title-highlight", [] { return SimpleSidebar::tr("Titel mit Leuchtmarker"); },
         [](B& b) {
             const QString title = SimpleSidebar::tr("Einfach erklärt");
             const QRectF r = b.measure(title, F::SerifDisplay, 50, 13, 12, 88);
             b.rect(r.left() - 2.5, r.top() + r.height() * 0.5, r.width() + 5, r.height() * 0.58, mixColor(b.c.second, Color(255, 255, 255), 0.3), 1);
             b.text(title, F::SerifDisplay, 50, 13, 12, 88, b.ink);
             b.text(SimpleSidebar::tr("SCHRITT FÜR SCHRITT"), F::Sans, 50, 29, 3.6, 70, b.c.primary, spaced(350, true));
         }},
        {"combo-title-left", [] { return SimpleSidebar::tr("Titel linksbündig"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Ideen"), F::SerifDisplay, 0, 8, 13, 90, b.ink, left());
             b.text(SimpleSidebar::tr("für morgen"), F::SerifDisplay, 0, 23, 13, 90, b.c.primary, left(italicText()));
             b.rect(0, 33, 16, 1, b.c.primary);
             b.text(SimpleSidebar::tr("Forum 2027 · Halle 3"), F::Sans, 0, 38, 3.6, 80, b.muted, left());
         }},
        {"combo-title-mono", [] { return SimpleSidebar::tr("Technik-Titel"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("> neu im Programm_"), F::Mono, 4, 5, 4.2, 80, b.c.primary, left());
             b.text(SimpleSidebar::tr("Digital denken"), F::Sans, 4, 17, 11, 92, b.ink, left(spaced(-10, true)));
             b.text(SimpleSidebar::tr("WORKSHOP FÜR DEN EINSTIEG"), F::Mono, 4, 29, 3.4, 86, b.muted, left(spaced(100)));
         }},
        {"combo-quote-marks", [] { return SimpleSidebar::tr("Zitat mit grossem Zeichen"); },
         [](B& b) {
             b.text(QStringLiteral("“"), F::SerifDisplay, 2, 7, 12, 16, b.c.primary, left());
             b.text(SimpleSidebar::tr("Gute Gestaltung\nfällt nicht auf –\nsie wirkt."), F::SerifDisplay, 20, 21, 24, 80, b.ink, left());
             b.rect(20, 37, 10, 0.7, b.c.primary);
             b.text(SimpleSidebar::tr("MARA KELLER, ATELIER NORD"), F::Sans, 20, 41, 2.8, 76, b.muted, left(spaced(300, true)));
         }},
        {"combo-quote-script", [] { return SimpleSidebar::tr("Spruch in Schreibschrift"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("MACH HEUTE"), F::Sans, 50, 3, 3.8, 60, b.ink, spaced(450, true));
             b.text(SimpleSidebar::tr("etwas Schönes"), F::Script, 50, 16, 14, 96, b.c.primary);
             b.text(SimpleSidebar::tr("FÜR DICH SELBST"), F::Sans, 50, 30, 3.8, 60, b.ink, spaced(450, true));
         }},
        {"combo-quote-frame", [] { return SimpleSidebar::tr("Zitat im Rahmen"); },
         [](B& b) {
             b.rect(3, 0, 94, 40, B::clear(), 1.5, b.c.primary, 0.5);
             b.text(SimpleSidebar::tr("Kleine Schritte\nführen weit."), F::Serif, 50, 16, 17, 80, b.ink, italicText());
             b.text(SimpleSidebar::tr("– Notiz am Kühlschrank"), F::Hand, 50, 32, 4.6, 60, b.c.primary);
         }},
        {"combo-note-important", [] { return SimpleSidebar::tr("Wichtiger Hinweis"); },
         [](B& b) {
             b.rect(0, 0, 100, 9, b.c.primary, 1.5);
             b.text(SimpleSidebar::tr("WICHTIG"), F::Sans, 50, 4.5, 3.6, 60, b.c.light, spaced(500, true));
             b.text(SimpleSidebar::tr("Bitte hier nicht parkieren."), F::Sans, 50, 18.5, 6, 92, b.ink, spaced(0, true));
             b.text(SimpleSidebar::tr("Danke für Ihr Verständnis"), F::Serif, 50, 28.5, 4.4, 80, b.muted, italicText());
         }},
        {"combo-note-ps", [] { return SimpleSidebar::tr("Notiz von Hand"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("P.S."), F::Brush, 3, 7, 8, 30, b.c.primary, left(tilted(-6)));
             b.text(SimpleSidebar::tr("Vergiss nicht,\ndich zu freuen!"), F::Hand, 54, 22, 17, 88, b.ink);
         }},
        {"combo-fact", [] { return SimpleSidebar::tr("Fakt in Zahlen"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("9 von 10"), F::Heavy, 50, 9, 14, 90, b.c.primary);
             b.text(SimpleSidebar::tr("Gästen kommen wieder"), F::SerifDisplay, 50, 24, 7, 90, b.ink, italicText());
             b.text(SimpleSidebar::tr("UMFRAGE 2026"), F::Sans, 50, 34, 3, 40, b.muted, spaced(400, true));
         }},
        {"combo-price-tag", [] { return SimpleSidebar::tr("Preisschild"); },
         [](B& b) {
             b.rect(22, 0, 56, 40, b.c.primary, 5);
             b.rect(25, 3, 50, 34, B::clear(), 3, b.c.light, 0.35);
             b.text(SimpleSidebar::tr("AKTION"), F::Sans, 50, 9, 3.4, 36, b.c.light, spaced(500, true));
             b.text(SimpleSidebar::tr("19.90"), F::Heavy, 50, 20.5, 11, 44, b.c.light);
             b.text(SimpleSidebar::tr("CHF PRO STÜCK"), F::Sans, 50, 31, 2.8, 40, b.c.light, spaced(250, true));
         }},
        {"combo-price-circle", [] { return SimpleSidebar::tr("Preis im Kreis"); },
         [](B& b) {
             b.rect(29, 0, 42, 42, b.c.primary, 21);
             b.text(SimpleSidebar::tr("nur"), F::Brush, 50, 10, 6, 20, b.c.light);
             b.text(SimpleSidebar::tr("9.–"), F::Heavy, 50, 21, 12, 30, b.c.light);
             TextOptions s = spaced(150, true);
             s.strike = true;
             b.text(SimpleSidebar::tr("STATT 14.–"), F::Sans, 50, 31.5, 2.6, 24, b.c.light, s);
         }},
        {"combo-two-for-one", [] { return SimpleSidebar::tr("2 für 1"); },
         [](B& b) {
             b.text(QStringLiteral("2"), F::Heavy, 24, 14, 24, 30, b.c.primary);
             b.text(SimpleSidebar::tr("für"), F::Script, 50, 15, 9, 24, b.ink);
             b.text(QStringLiteral("1"), F::Heavy, 76, 14, 24, 30, b.c.primary);
             b.text(SimpleSidebar::tr("AUF ALLE GETRÄNKE · 17–19 UHR"), F::Sans, 50, 33, 3.4, 92, b.ink, spaced(200, true));
         }},
        {"combo-collection", [] { return SimpleSidebar::tr("Neue Kollektion"); },
         [](B& b) {
             const QRectF r = b.text(SimpleSidebar::tr("NEU"), F::Sans, 50, 4, 3.6, 20, b.c.primary, spaced(600, true));
             b.rect(12, 3.75, std::max(4.0, r.left() - 16), 0.5, b.c.primary);
             b.rect(r.right() + 4, 3.75, std::max(4.0, 88 - r.right() - 4), 0.5, b.c.primary);
             b.text(SimpleSidebar::tr("Kollektion"), F::SerifDisplay, 50, 17, 13, 92, b.ink, italicText());
             b.text(SimpleSidebar::tr("Herbst / Winter 2027"), F::Sans, 50, 30, 4, 70, b.muted, spaced(150));
         }},
        {"combo-free-delivery", [] { return SimpleSidebar::tr("Gratis-Lieferung"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("GRATIS"), F::Heavy, 50, 9, 16, 92, b.ink, spaced(20));
             b.rect(6, 21, 88, 9, b.c.primary, 1);
             b.text(SimpleSidebar::tr("LIEFERUNG AB CHF 50.–"), F::Sans, 50, 25.5, 4, 80, b.c.light, spaced(250, true));
         }},
        {"combo-bundle", [] { return SimpleSidebar::tr("Paketpreis"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Alles drin"), F::Brush, 50, 9, 13, 80, b.c.primary, tilted(-4));
             b.text(SimpleSidebar::tr("3 Gänge · 1 Glas Wein"), F::Sans, 50, 24, 5, 90, b.ink);
             b.text(SimpleSidebar::tr("CHF 59.–"), F::Heavy, 50, 35, 8, 50, b.ink);
         }},
        {"combo-pick", [] { return SimpleSidebar::tr("Tipp der Woche"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("TIPP"), F::Heavy, 2, 11, 18, 52, b.c.primary, left(spaced(20)));
             b.text(SimpleSidebar::tr("der Woche"), F::Script, 98, 22, 10, 56, b.ink, right());
             b.text(SimpleSidebar::tr("Unsere Empfehlung für Sie"), F::Sans, 2, 33, 3.6, 80, b.muted, left());
         }},
        {"combo-sale-percent", [] { return SimpleSidebar::tr("Prozent gross"); },
         [](B& b) {
             b.text(QStringLiteral("50"), F::Heavy, 36, 16, 28, 62, b.c.primary);
             b.text(QStringLiteral("%"), F::Heavy, 82, 8, 12, 22, b.c.primary);
             b.text(SimpleSidebar::tr("RABATT"), F::Sans, 82, 21, 3.6, 30, b.ink, spaced(250, true));
             b.text(SimpleSidebar::tr("auf die ganze Kollektion"), F::Serif, 50, 37, 4.4, 90, b.muted, italicText());
         }},
        {"combo-sale-button", [] { return SimpleSidebar::tr("Sale-Button"); },
         [](B& b) {
             b.rect(26, 0, 48, 48, b.c.primary, 24);
             b.rect(28.5, 2.5, 43, 43, B::clear(), 21.5, b.c.light, 0.4);
             b.text(SimpleSidebar::tr("SALE"), F::Heavy, 50, 21, 11, 34, b.c.light, spaced(40));
             b.text(SimpleSidebar::tr("bis −40 %"), F::Sans, 50, 32, 4.4, 30, b.c.light, spaced(0, true));
         }},
        {"combo-sale-ribbon", [] { return SimpleSidebar::tr("Sale-Band"); },
         [](B& b) {
             b.rect(0, 4, 100, 16, b.c.primary);
             b.text(SimpleSidebar::tr("SOMMER-SALE"), F::Condensed, 50, 12, 10, 90, b.c.light, spaced(150));
             b.text(SimpleSidebar::tr("nur solange Vorrat"), F::Hand, 50, 28, 5.5, 60, b.ink);
         }},
        {"combo-black-week", [] { return SimpleSidebar::tr("Black Week"); },
         [](B& b) {
             b.rect(0, 0, 100, 40, b.ink, 2);
             b.text(SimpleSidebar::tr("BLACK"), F::Condensed, 50, 11, 12, 80, b.onInk, spaced(350));
             b.text(SimpleSidebar::tr("WEEK"), F::Condensed, 50, 24.5, 12, 80, B::best(b.ink, {b.c.primary, b.c.second}), spaced(350));
             b.text(SimpleSidebar::tr("−20 % AUF ALLES"), F::Sans, 50, 34.5, 3, 60, b.onInk, spaced(300, true));
         }},
        {"combo-clearance", [] { return SimpleSidebar::tr("Ausverkauf"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Alles muss"), F::Script, 50, 8, 11, 80, b.c.primary);
             b.text(SimpleSidebar::tr("RAUS!"), F::Heavy, 50, 23, 16, 80, b.ink, spaced(30));
             b.text(SimpleSidebar::tr("TOTALAUSVERKAUF BIS 31. MÄRZ"), F::Sans, 50, 37, 3.2, 84, b.muted, spaced(250, true));
         }},
        {"combo-discount-tag", [] { return SimpleSidebar::tr("Rabatt-Etikett"); },
         [](B& b) {
             b.rect(0, 0, 54, 24, b.c.primary, 3);
             b.text(SimpleSidebar::tr("−25 %"), F::Heavy, 27, 12, 11, 46, b.c.light);
             b.text(SimpleSidebar::tr("auf Ihren\nnächsten Einkauf"), F::Sans, 59, 12, 11, 41, b.ink, left());
         }},
        {"combo-weekend", [] { return SimpleSidebar::tr("Wochenend-Rabatt"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("NUR AM"), F::Sans, 50, 3, 3.6, 40, b.ink, spaced(450, true));
             b.text(SimpleSidebar::tr("Wochenende"), F::Brush, 50, 15, 12, 92, b.c.primary, tilted(-3));
             const QString pct = SimpleSidebar::tr("−15 %");
             b.pill(b.measure(pct, F::Sans, 50, 31, 5, 40, spaced(0, true)), 5, 2.6, b.ink);
             b.text(pct, F::Sans, 50, 31, 5, 40, b.onInk, spaced(0, true));
         }},
        {"combo-halftime", [] { return SimpleSidebar::tr("Halbzeit-Sale"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("HALBZEIT"), F::Sans, 50, 3, 3.8, 60, b.c.primary, spaced(500, true));
             b.text(SimpleSidebar::tr("SALE"), F::Heavy, 51.6, 18.6, 18, 80, b.c.second, spaced(40));
             b.text(SimpleSidebar::tr("SALE"), F::Heavy, 50, 17, 18, 80, b.ink, spaced(40));
             b.text(SimpleSidebar::tr("bis zu 50 % auf Ausgewähltes"), F::Serif, 50, 33.5, 4.4, 84, b.muted, italicText());
         }},
        {"combo-festival", [] { return SimpleSidebar::tr("Festival"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("OPEN AIR"), F::Sans, 50, 3, 3.8, 50, b.c.primary, spaced(600, true));
             b.text(SimpleSidebar::tr("FESTIVAL"), F::Condensed, 50, 16, 17, 96, b.ink, spaced(40));
             b.rect(0, 28, 100, 0.6, b.c.primary);
             b.text(SimpleSidebar::tr("12.–14. AUGUST · SEEWIESE"), F::Sans, 50, 33, 3.4, 92, b.ink, spaced(250, true));
         }},
        {"combo-pool-party", [] { return SimpleSidebar::tr("Poolparty"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Pool"), F::Round, 50, 10, 15, 70, b.c.primary);
             b.text(SimpleSidebar::tr("PARTY"), F::Round, 50, 26, 12, 80, b.ink, spaced(150));
             b.text(SimpleSidebar::tr("Sa, 5. Juli ab 13 Uhr · Freibad"), F::Sans, 50, 38, 3.6, 90, b.muted);
         }},
        {"combo-game-night", [] { return SimpleSidebar::tr("Spieleabend"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("LEVEL UP"), F::Mono, 50, 3, 3.6, 50, b.c.primary, spaced(300, true));
             b.text(SimpleSidebar::tr("Spieleabend"), F::Round, 50, 15, 12, 94, b.ink);
             b.text(SimpleSidebar::tr("jeden Freitag · 19 Uhr"), F::Hand, 50, 28, 5.5, 70, b.c.primary);
         }},
        {"combo-market", [] { return SimpleSidebar::tr("Wochenmarkt"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Wochen"), F::SerifDisplay, 50, 6, 10, 70, b.ink, italicText());
             b.text(SimpleSidebar::tr("MARKT"), F::Slab, 50, 21, 15, 84, b.c.primary, spaced(80));
             b.text(SimpleSidebar::tr("SAMSTAGS 8–12 UHR · DORFPLATZ"), F::Sans, 50, 34, 3.2, 92, b.ink, spaced(250, true));
         }},
        {"combo-invited", [] { return SimpleSidebar::tr("Du bist eingeladen"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Du bist"), F::Script, 50, 7, 10, 60, b.c.primary);
             b.text(SimpleSidebar::tr("eingeladen!"), F::Script, 50, 21, 14, 94, b.c.primary);
             b.text(SimpleSidebar::tr("ZU UNSEREM SOMMERFEST"), F::Sans, 50, 34, 3.6, 76, b.ink, spaced(350, true));
         }},
        {"combo-save-date-frame", [] { return SimpleSidebar::tr("Save the Date mit Rahmen"); },
         [](B& b) {
             b.rect(12, 0, 76, 44, B::clear(), 0, b.ink, 0.45);
             b.text(SimpleSidebar::tr("SAVE THE DATE"), F::Sans, 50, 7, 3.4, 60, b.ink, spaced(500, true));
             b.text(QStringLiteral("18"), F::SerifDisplay, 50, 20, 15, 30, b.c.primary);
             b.text(SimpleSidebar::tr("SEPTEMBER 2027"), F::Elegant, 50, 33, 3.6, 60, b.ink, spaced(300));
             b.rect(42, 38, 16, 0.4, b.c.primary);
         }},
        {"combo-save-date-numbers", [] { return SimpleSidebar::tr("Save the Date mit Datum"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("SAVE THE DATE"), F::Elegant, 50, 3, 4.4, 80, b.ink, spaced(400));
             b.text(SimpleSidebar::tr("09.10.27"), F::Condensed, 50, 18, 16, 92, b.c.primary, spaced(60));
             b.text(SimpleSidebar::tr("Einladung folgt"), F::Hand, 50, 33, 5.5, 50, b.ink);
         }},
        {"combo-dinner", [] { return SimpleSidebar::tr("Einladung zum Essen"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("HERZLICHE EINLADUNG"), F::Sans, 50, 3, 3.4, 70, b.muted, spaced(350, true));
             b.text(SimpleSidebar::tr("zum Abendessen"), F::SerifDisplay, 50, 15, 12, 94, b.ink, italicText());
             b.rect(42, 25, 16, 0.6, b.c.primary);
             b.text(SimpleSidebar::tr("Freitag, 20. März · 19.30 Uhr"), F::Serif, 50, 31, 4.2, 80, b.ink);
         }},
        {"combo-birthday", [] { return SimpleSidebar::tr("Runder Geburtstag"); },
         [](B& b) {
             b.text(QStringLiteral("30"), F::SerifDisplay, 50, 11, 22, 60, b.c.primary);
             b.text(SimpleSidebar::tr("Lea feiert"), F::Script, 50, 29, 9, 80, b.ink);
             b.text(SimpleSidebar::tr("SAMSTAG, 4. MAI · 18 UHR"), F::Sans, 50, 39, 3.4, 80, b.ink, spaced(250, true));
         }},
        {"combo-baby", [] { return SimpleSidebar::tr("Babyparty"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Hallo"), F::Script, 50, 8, 11, 60, b.c.primary);
             b.text(SimpleSidebar::tr("kleiner Stern"), F::SerifDisplay, 50, 21, 8, 90, b.ink);
             b.text(SimpleSidebar::tr("BABYPARTY · 12. JUNI"), F::Sans, 50, 31, 3.4, 70, b.muted, spaced(350, true));
         }},
        {"combo-hours-table", [] { return SimpleSidebar::tr("Öffnungszeiten-Tabelle"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Öffnungszeiten"), F::SerifDisplay, 0, 6, 9, 90, b.ink, left());
             b.rect(0, 13, 100, 0.5, b.c.primary);
             const QStringList days{SimpleSidebar::tr("Montag – Freitag"), SimpleSidebar::tr("Samstag"), SimpleSidebar::tr("Sonntag")};
             const QStringList times{SimpleSidebar::tr("8.00 – 18.30"), SimpleSidebar::tr("8.00 – 16.00"), SimpleSidebar::tr("geschlossen")};
             for (int i = 0; i < 3; ++i) {
                 b.text(days[i], F::Sans, 0, 19 + 7 * i, 3.8, 55, b.ink, left(uniform()));
                 b.text(times[i], F::Sans, 100, 19 + 7 * i, 3.8, 40, i == 2 ? b.muted : b.ink, right(uniform(i == 2 ? italicText() : spaced(0, true))));
             }
         }},
        {"combo-vacation", [] { return SimpleSidebar::tr("Betriebsferien"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Wir machen"), F::Hand, 50, 5, 6, 60, b.ink);
             b.text(SimpleSidebar::tr("Ferien"), F::Brush, 50, 18, 15, 80, b.c.primary);
             b.text(SimpleSidebar::tr("VOM 20. JULI BIS 9. AUGUST"), F::Sans, 50, 32, 3.4, 84, b.ink, spaced(250, true));
         }},
        {"combo-open", [] { return SimpleSidebar::tr("Geöffnet"); },
         [](B& b) {
             const QString open = SimpleSidebar::tr("GEÖFFNET");
             b.pill(b.measure(open, F::Sans, 50, 7, 5, 60, spaced(400, true)), 7, 4, b.c.primary);
             b.text(open, F::Sans, 50, 7, 5, 60, b.c.light, spaced(400, true));
             b.text(SimpleSidebar::tr("Kommen Sie herein!"), F::Script, 50, 24, 10, 90, b.ink);
         }},
        {"combo-wifi", [] { return SimpleSidebar::tr("WLAN"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Gratis-WLAN"), F::Sans, 50, 5, 7, 80, b.ink, spaced(0, true));
             b.rect(30, 12.5, 40, 0.5, b.c.primary);
             b.text(SimpleSidebar::tr("Netzwerk: Gäste"), F::Mono, 50, 19, 4, 80, b.ink, uniform());
             b.text(SimpleSidebar::tr("Passwort: sonnenschein"), F::Mono, 50, 26, 4, 84, b.c.primary, uniform());
         }},
        {"combo-hiring", [] { return SimpleSidebar::tr("Wir stellen ein"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Wir stellen ein!"), F::SerifDisplay, 50, 10, 12, 94, b.c.primary);
             b.text(SimpleSidebar::tr("Verstärkung für unser Küchenteam"), F::Sans, 50, 23, 4.4, 90, b.ink);
             b.text(SimpleSidebar::tr("jobs@beispiel.ch"), F::Mono, 50, 31, 3.6, 70, b.muted);
         }},
        {"combo-reservation", [] { return SimpleSidebar::tr("Reservation"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Bitte reservieren"), F::Script, 50, 9, 12, 92, b.c.primary);
             b.text(SimpleSidebar::tr("044 123 45 67"), F::Condensed, 50, 24, 10, 80, b.ink, spaced(60));
             b.text(SimpleSidebar::tr("ODER ONLINE: BEISPIEL.CH"), F::Sans, 50, 34, 3.2, 70, b.muted, spaced(250, true));
         }},
        {"combo-address", [] { return SimpleSidebar::tr("Adresse"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("So finden Sie uns"), F::Serif, 50, 5, 5, 80, b.c.primary, italicText());
             b.text(SimpleSidebar::tr("Seestrasse 12"), F::Sans, 50, 15, 6, 80, b.ink, uniform(spaced(0, true)));
             b.text(SimpleSidebar::tr("1234 Musterhausen"), F::Sans, 50, 23, 6, 80, b.ink, uniform());
             b.text(SimpleSidebar::tr("2 Minuten ab Bahnhof"), F::Hand, 50, 32, 5, 60, b.muted);
         }},
        {"combo-coffee", [] { return SimpleSidebar::tr("Kaffeekarte"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("NEU"), F::Sans, 50, 3, 3.2, 30, b.c.primary, spaced(600, true));
             b.text(SimpleSidebar::tr("KAFFEE"), F::Elegant, 50, 14, 12, 94, b.ink, spaced(250));
             b.text(SimpleSidebar::tr("& KUCHEN"), F::Elegant, 50, 26, 4.6, 50, b.c.primary, spaced(500));
         }},
        {"combo-dishes", [] { return SimpleSidebar::tr("Gerichte mit Preis"); },
         [](B& b) {
             const QStringList dishes{SimpleSidebar::tr("Risotto mit Steinpilzen"), SimpleSidebar::tr("Apfelkuchen")};
             const QStringList notes{SimpleSidebar::tr("Parmesan, Thymian, Zitrone"), SimpleSidebar::tr("mit Vanilleglace")};
             const QStringList prices{SimpleSidebar::tr("24.–"), SimpleSidebar::tr("9.50")};
             for (int i = 0; i < 2; ++i) {
                 const double y = i * 18.0;
                 b.text(dishes[i], F::Serif, 0, y + 4, 5, 72, b.ink, left(uniform(italicText())));
                 b.text(prices[i], F::Sans, 100, y + 4, 5, 22, b.c.primary, right(uniform(spaced(0, true))));
                 b.text(notes[i], F::Sans, 0, y + 10.5, 3.4, 72, b.muted, left(uniform()));
             }
             b.rect(0, 15.5, 100, 0.3, b.muted);
         }},
        {"combo-lunch", [] { return SimpleSidebar::tr("Mittagsmenü"); },
         [](B& b) {
             b.rect(0, 0, 100, 11, b.c.primary, 1.5);
             b.text(SimpleSidebar::tr("MITTAGSMENÜ"), F::Sans, 50, 5.5, 4.2, 80, b.c.light, spaced(450, true));
             b.text(SimpleSidebar::tr("Suppe · Hauptgang · Dessert"), F::Serif, 50, 19, 5, 90, b.ink, italicText());
             b.text(SimpleSidebar::tr("CHF 24.50"), F::Heavy, 50, 30, 7, 50, b.ink);
         }},
        {"combo-brunch", [] { return SimpleSidebar::tr("Brunch"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Sonntags-"), F::Hand, 50, 5, 6, 60, b.c.primary);
             b.text(SimpleSidebar::tr("BRUNCH"), F::Slab, 50, 18, 14, 90, b.ink, spaced(60));
             b.text(SimpleSidebar::tr("10–14 Uhr · à discrétion"), F::Serif, 50, 31, 4.2, 80, b.muted, italicText());
         }},
        {"combo-happy-hour", [] { return SimpleSidebar::tr("Happy Hour"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Happy"), F::Script, 50, 8, 11, 60, b.c.primary);
             b.text(SimpleSidebar::tr("HOUR"), F::Condensed, 50, 23, 14, 60, b.ink, spaced(300));
             b.text(SimpleSidebar::tr("17–19 Uhr · alle Cocktails 10.–"), F::Sans, 50, 35, 3.6, 92, b.ink);
         }},
        {"combo-daily-special", [] { return SimpleSidebar::tr("Tagesempfehlung"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Heute"), F::Brush, 50, 7, 10, 50, b.c.primary, tilted(-5));
             b.text(SimpleSidebar::tr("frisch gekocht"), F::Hand, 50, 19, 7, 90, b.ink);
             b.rect(28, 25.5, 44, 0.6, b.c.primary);
             b.text(SimpleSidebar::tr("Kürbissuppe mit Kernöl"), F::Hand, 50, 31.5, 5, 90, b.ink);
         }},
        {"combo-pizza", [] { return SimpleSidebar::tr("Pizza"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("PIZZA"), F::Heavy, 50, 10, 16, 80, b.c.primary, spaced(60));
             b.text(SimpleSidebar::tr("aus dem Holzofen"), F::Script, 50, 24, 9, 80, b.ink);
             b.text(SimpleSidebar::tr("AB CHF 16.–"), F::Sans, 50, 35, 3.6, 40, b.ink, spaced(300, true));
         }},
        {"combo-dessert", [] { return SimpleSidebar::tr("Dessertkarte"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Süsses"), F::Script, 50, 10, 15, 70, b.c.primary);
             b.text(SimpleSidebar::tr("ZUM SCHLUSS"), F::Elegant, 50, 25, 4.4, 60, b.ink, spaced(400));
             b.rect(44, 30.5, 12, 0.5, b.c.primary);
         }},
        {"combo-homemade", [] { return SimpleSidebar::tr("Hausgemacht"); },
         [](B& b) {
             b.rect(8, 0, 84, 34, B::clear(), 17, b.c.primary, 0.6);
             b.text(SimpleSidebar::tr("HAUSGEMACHT"), F::Sans, 50, 8, 3.6, 56, b.c.primary, spaced(400, true));
             b.text(SimpleSidebar::tr("Erdbeer-Konfitüre"), F::Script, 50, 18.5, 9, 66, b.ink);
             b.text(SimpleSidebar::tr("Juni 2027"), F::Serif, 50, 27, 3.2, 40, b.muted, italicText());
         }},
        {"combo-jar", [] { return SimpleSidebar::tr("Glasetikett"); },
         [](B& b) {
             b.rect(18, 0, 64, 40, b.c.primary, 20);
             b.text(SimpleSidebar::tr("Apfel"), F::Script, 50, 15, 11, 44, b.c.light);
             b.text(SimpleSidebar::tr("& ZIMT"), F::Sans, 50, 26, 3.4, 30, b.c.light, spaced(400, true));
             b.text(QStringLiteral("2027"), F::Sans, 50, 32, 2.6, 20, b.c.light, spaced(200));
         }},
        {"combo-natural", [] { return SimpleSidebar::tr("Natürlich-Siegel"); },
         [](B& b) {
             b.rect(30, 0, 40, 40, B::clear(), 20, b.c.primary, 0.8);
             b.rect(32.5, 2.5, 35, 35, B::clear(), 17.5, b.c.primary, 0.3);
             b.text(SimpleSidebar::tr("100 %"), F::Heavy, 50, 15, 7, 26, b.c.primary);
             b.text(SimpleSidebar::tr("NATÜRLICH"), F::Sans, 50, 23.5, 2.8, 26, b.ink, spaced(250, true));
             b.text(SimpleSidebar::tr("aus der Region"), F::Hand, 50, 29.5, 3.6, 26, b.muted);
         }},
        {"combo-handmade", [] { return SimpleSidebar::tr("Handgemacht"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("Mit Liebe"), F::Script, 50, 7, 10, 70, b.c.primary);
             b.text(SimpleSidebar::tr("HANDGEMACHT"), F::Condensed, 50, 20, 9, 84, b.ink, spaced(200));
             b.rect(26, 27.5, 48, 0.5, b.c.primary);
             b.text(SimpleSidebar::tr("Atelier Lindenhof"), F::Serif, 50, 32.5, 3.6, 60, b.muted, italicText());
         }},
        {"combo-new-label", [] { return SimpleSidebar::tr("Neu-Etikett"); },
         [](B& b) {
             b.rect(0, 0, 38, 15, b.c.primary, 3);
             b.text(SimpleSidebar::tr("NEU"), F::Heavy, 19, 7.5, 7, 30, b.c.light, spaced(150));
             b.text(SimpleSidebar::tr("jetzt\nprobieren!"), F::Hand, 43, 7.5, 13, 55, b.ink, left());
         }},
        {"combo-manufactory", [] { return SimpleSidebar::tr("Manufaktur-Etikett"); },
         [](B& b) {
             b.rect(10, 0, 80, 38, B::clear(), 2, b.ink, 0.5);
             b.rect(12.5, 2.5, 75, 33, B::clear(), 1, b.ink, 0.25);
             b.text(SimpleSidebar::tr("SEIT 1987"), F::Sans, 50, 9, 2.8, 40, b.ink, spaced(400, true));
             b.text(SimpleSidebar::tr("Rösterei"), F::Slab, 50, 19, 9, 62, b.c.primary);
             b.text(SimpleSidebar::tr("MANUFAKTUR"), F::Elegant, 50, 28.5, 3.2, 50, b.ink, spaced(350));
         }},
        {"combo-limited", [] { return SimpleSidebar::tr("Limitiert"); },
         [](B& b) {
             b.text(SimpleSidebar::tr("LIMITIERT"), F::Sans, 50, 3, 3.6, 50, b.c.primary, spaced(500, true));
             b.text(SimpleSidebar::tr("Edition"), F::Script, 50, 16, 13, 80, b.ink);
             b.text(SimpleSidebar::tr("Nr. 0427 / 500"), F::Mono, 50, 30, 3.8, 50, b.muted);
         }},
        {"combo-gift-tag", [] { return SimpleSidebar::tr("Geschenkanhänger"); },
         [](B& b) {
             b.rect(24, 0, 52, 44, b.c.primary, 5);
             b.rect(47, 4, 6, 6, b.c.light, 3);
             b.text(SimpleSidebar::tr("Für dich"), F::Script, 50, 22, 10, 44, b.c.light);
             b.text(SimpleSidebar::tr("VON HERZEN"), F::Sans, 50, 34, 2.8, 36, b.c.light, spaced(350, true));
         }},
        {"combo-vegan", [] { return SimpleSidebar::tr("Vegan"); },
         [](B& b) {
             b.rect(30, 0, 40, 40, b.c.primary, 20);
             b.text(SimpleSidebar::tr("VEGAN"), F::Sans, 50, 16, 5, 30, b.c.light, spaced(300, true));
             b.text(SimpleSidebar::tr("100 % pflanzlich"), F::Serif, 50, 24.5, 3.2, 30, b.c.light, italicText());
         }},
        {"combo-fragile", [] { return SimpleSidebar::tr("Zerbrechlich"); },
         [](B& b) {
             b.rect(0, 0, 100, 30, B::clear(), 2, b.c.primary, 0.8);
             b.text(SimpleSidebar::tr("VORSICHT"), F::Heavy, 50, 9, 8, 70, b.c.primary, spaced(200));
             b.text(SimpleSidebar::tr("zerbrechlich – bitte sorgfältig tragen"), F::Sans, 50, 21, 4, 90, b.ink);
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


// Rubriken der Übersicht (ROKA 17.12.2026): je Rubrik die Kombinationen in der Reihenfolge der Kacheln
struct Category {
    const char* key;
    QStringList ids;
};
const QList<Category>& categoryList()
{
    static const QList<Category> list = [] {
        auto l = [](std::initializer_list<const char*> names) {
            QStringList out;
            for (const char* n : names)
                out << QStringLiteral("combo-") + QString::fromLatin1(n);
            return out;
        };
        return QList<Category>{
            {"titles", l({"headline", "title-bar", "title-tag", "title-essential", "title-highlight", "title-left", "title-mono", "chapter", "number", "extra", "team", "big-small", "question"})},
            {"sale", l({"sale-stack", "discount", "sale-percent", "sale-button", "sale-ribbon", "black-week", "clearance", "discount-tag", "weekend", "halftime", "last-chance"})},
            {"offers", l({"price", "price-tag", "price-circle", "two-for-one", "new", "collection", "free-delivery", "bundle", "pick", "weekly-offer", "voucher"})},
            {"events", l({"summer-fest", "festival", "opening", "concert", "workshop", "flea", "market", "anniversary", "summer-cinema", "pool-party", "game-night", "run", "kids", "reading", "club-evening"})},
            {"invitations", l({"invitation", "invited", "save-date", "save-date-frame", "save-date-numbers", "date", "dinner", "birthday", "wedding", "baby"})},
            {"quotes", l({"quote", "quote-marks", "quote-script", "quote-frame", "motto", "did-you-know", "tip", "fact", "note-important", "note-ps"})},
            {"menus", l({"menu", "coffee", "dishes", "lunch", "brunch", "happy-hour", "daily-special", "pizza", "dessert"})},
            {"info", l({"hours", "hours-table", "open", "vacation", "contact", "address", "reservation", "wifi", "hiring"})},
            {"labels", l({"homemade", "jar", "natural", "handmade", "new-label", "manufactory", "limited", "gift-tag", "vegan", "fragile"})},
            {"greetings", l({"welcome", "thanks", "christmas", "new-year"})},
        };
    }();
    return list;
}

} // namespace

QStringList categories()
{
    QStringList out;
    for (const Category& c : categoryList())
        out << QString::fromLatin1(c.key);
    return out;
}

QString categoryName(const QString& key)
{
    if (key == QLatin1String("titles"))
        return SimpleSidebar::tr("Titel und Unterzeilen");
    if (key == QLatin1String("sale"))
        return SimpleSidebar::tr("Sale und Rabatte");
    if (key == QLatin1String("offers"))
        return SimpleSidebar::tr("Preise und Angebote");
    if (key == QLatin1String("events"))
        return SimpleSidebar::tr("Anlässe und Events");
    if (key == QLatin1String("invitations"))
        return SimpleSidebar::tr("Einladungen und Save the Date");
    if (key == QLatin1String("quotes"))
        return SimpleSidebar::tr("Zitate und Hinweise");
    if (key == QLatin1String("menus"))
        return SimpleSidebar::tr("Speisekarten");
    if (key == QLatin1String("info"))
        return SimpleSidebar::tr("Öffnungszeiten und Infos");
    if (key == QLatin1String("labels"))
        return SimpleSidebar::tr("Etiketten");
    if (key == QLatin1String("greetings"))
        return SimpleSidebar::tr("Grüsse und Feiertage");
    return {};
}

QStringList inCategory(const QString& key)
{
    for (const Category& c : categoryList())
        if (key == QLatin1String(c.key))
            return c.ids;
    return {};
}

QString categoryOf(const QString& id)
{
    for (const Category& c : categoryList())
        if (c.ids.contains(id))
            return QString::fromLatin1(c.key);
    return {};
}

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
    auto itemsOf = [this](const QStringList& ids) {
        QList<int> items;
        for (const QString& id : ids)
            if (const int i = m_ids.indexOf(id); i >= 0)
                items << i;
        return items;
    };
    auto newTiles = [this](QWidget* parent) {
        auto* view = new TileView(*this, 2, false, parent);
        view->setAspect(0.62);
        connect(view, &TileView::elementActivated, this, [this](const QString& id) { insert(id); });
        m_views << view;
        return view;
    };
    // Übersicht: je Rubrik Überschrift, «Alle anzeigen ›» und vier Kacheln (ROKA 17.12.2026)
    m_overview = new QWidget(this);
    m_overview->setObjectName(QStringLiteral("simpleCombosOverview"));
    auto* overview = new QVBoxLayout(m_overview);
    overview->setContentsMargins(0, 0, 0, 0);
    overview->setSpacing(4);
    for (const QString& key : categories()) {
        const QList<int> items = itemsOf(inCategory(key));
        auto* head = new QHBoxLayout;
        head->setContentsMargins(0, overview->count() == 0 ? 0 : 6, 0, 0);
        QLabel* label = new QLabel(categoryName(key), m_overview);
        QFont lf = label->font();
        lf.setBold(true);
        label->setFont(lf);
        label->setObjectName(QStringLiteral("simpleComboCategory-") + key);
        head->addWidget(label, 1);
        auto* all = new QToolButton(m_overview);
        all->setObjectName(QStringLiteral("simpleComboShowAll"));
        all->setProperty("category", key);
        all->setText(SimpleSidebar::tr("Alle anzeigen ›"));
        all->setToolTip(SimpleSidebar::tr("Alle %1 Kombinationen «%2» zeigen").arg(items.size()).arg(categoryName(key)));
        all->setCursor(Qt::PointingHandCursor);
        all->setAutoRaise(true);
        connect(all, &QToolButton::clicked, this, [this, key] { openCategory(key); });
        head->addWidget(all, 0, Qt::AlignBottom);
        overview->addLayout(head);
        TileView* view = newTiles(m_overview);
        view->setObjectName(QStringLiteral("simpleCombosOverview-") + key);
        view->setItems(items.mid(0, 4));
        overview->addWidget(view);
        m_overviewTiles.insert(key, view);
    }
    box->addWidget(m_overview);
    // «Alle anzeigen»: eine Rubrik ganz
    m_groupPage = new QWidget(this);
    m_groupPage->setObjectName(QStringLiteral("simpleCombosGroup"));
    auto* group = new QVBoxLayout(m_groupPage);
    group->setContentsMargins(0, 0, 0, 0);
    group->setSpacing(4);
    auto* head = new QHBoxLayout;
    auto* back = new QToolButton(m_groupPage);
    back->setObjectName(QStringLiteral("simpleCombosBack"));
    back->setText(SimpleSidebar::tr("‹ Alle Kombinationen"));
    back->setToolTip(SimpleSidebar::tr("Zurück zur Übersicht der Schriftkombinationen"));
    back->setCursor(Qt::PointingHandCursor);
    back->setAutoRaise(true);
    connect(back, &QToolButton::clicked, this, [this] { showOverview(); });
    head->addWidget(back);
    head->addStretch(1);
    m_groupTitle = new QLabel(m_groupPage);
    QFont tf = m_groupTitle->font();
    tf.setBold(true);
    m_groupTitle->setFont(tf);
    head->addWidget(m_groupTitle);
    group->addLayout(head);
    m_tiles = newTiles(m_groupPage);
    m_tiles->setObjectName(QStringLiteral("simpleCombosAll"));
    group->addWidget(m_tiles);
    m_groupPage->hide();
    box->addWidget(m_groupPage);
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
        refreshViews();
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
        // «Alle anzeigen ›» und «‹ Alle Kombinationen» wie in den Registern «Elemente» und «Layouts»
        setStyleSheet(theme::css(QStringLiteral("QToolButton#simpleComboShowAll { border: none; background: transparent; color: @accent;"
                                                " padding: 2px 2px; font-size: 11px; }"
                                                "QToolButton#simpleComboShowAll:hover { text-decoration: underline; }"
                                                "QToolButton#simpleCombosBack { border: none; background: transparent; color: @accent;"
                                                " padding: 3px 2px; font-weight: bold; }")));
        m_cache.clear();
        refreshViews();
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
    refreshViews();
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
    refreshViews();
    QApplication::processEvents();
    while (!m_queue.isEmpty()) {
        const Request r = m_queue.takeFirst();
        const QString key = cacheKey(r.item, r.size, r.dpr);
        if (!m_cache.contains(key))
            m_cache.insert(key, render(r.item, r.size, r.dpr));
    }
    refreshViews();
}

void CombosPane::refreshViews()
{
    for (TileView* v : std::as_const(m_views))
        if (v->isVisibleTo(this))
            v->refresh();
}

TileView* CombosPane::overviewTiles(const QString& category) const
{
    return m_overviewTiles.value(category);
}

void CombosPane::openCategory(const QString& key)
{
    QList<int> items;
    for (const QString& id : inCategory(key))
        if (const int i = m_ids.indexOf(id); i >= 0)
            items << i;
    if (items.isEmpty())
        return;
    m_category = key;
    m_groupTitle->setText(categoryName(key));
    m_tiles->setItems(items);
    m_overview->hide();
    m_groupPage->show();
    m_tiles->refresh();
    scrollToTop();
}

void CombosPane::showOverview()
{
    m_category.clear();
    m_groupPage->hide();
    m_overview->show();
    refreshViews();
    scrollToTop();
}

void CombosPane::scrollToTop()
{
    // Das Register rollt als Ganzes: den Anfang des Abschnitts zeigen
    for (QWidget* w = parentWidget(); w; w = w->parentWidget())
        if (auto* area = qobject_cast<QScrollArea*>(w)) {
            if (area->widget() && area->widget()->isAncestorOf(this))
                area->verticalScrollBar()->setValue(std::max(0, mapTo(area->widget(), QPoint(0, 0)).y() - 30));
            break;
        }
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
