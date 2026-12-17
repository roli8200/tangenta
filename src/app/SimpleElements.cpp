// Register «Elemente» der Perspektive «Einfach» (ROKA 15.12.2026): Einträge, Suche und die Objekte selbst
#include "SimpleElements.h"

#include "CiCascade.h"
#include "CurveObject.h"
#include "Editor.h"
#include "EllipseObject.h"
#include "GroupObject.h"
#include "MediaLibrary.h"
#include "Options.h"
#include "PathOps.h"
#include "Patterns.h"
#include "PerfectShape.h"
#include "PolygonObject.h"
#include "RectangleObject.h"
#include "RectangleTool.h"
#include "SimpleDownload.h"
#include "SimpleGraphics.h"
#include "SimpleLibrary.h"
#include "SimpleMockups.h"
#include "SimpleSidebar.h"
#include "SimpleStyles.h"
#include "SuperClipObject.h"
#include "SimpleChartGallery.h"
#include "SimpleTables.h"
#include "TableObject.h"
#include "TextObject.h"

#include <QCoreApplication>
#include <QFontDatabase>
#include <QPainterPath>

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

namespace vek::simple {

namespace {

QString trs(const char* text, const char* comment = nullptr)
{
    return QCoreApplication::translate("vek::SimpleSidebar", text, comment);
}

// Farbe zwischen a und b (t = 0 … 1)
Color mix(const Color& a, const Color& b, double t)
{
    auto m = [t](int x, int y) { return std::uint8_t(std::clamp(int(std::lround(x + (y - x) * t)), 0, 255)); };
    return Color(m(a.r, b.r), m(a.g, b.g), m(a.b, b.b));
}

double saturation(const Color& c)
{
    return c.toQColor().hsvSaturationF();
}

double lightness(const Color& c)
{
    return c.toQColor().lightnessF();
}

// Bunte Farbe (nicht fast weiss, schwarz oder grau)
bool chromatic(const Color& c)
{
    return saturation(c) >= 0.22 && lightness(c) > 0.12 && lightness(c) < 0.92;
}

QString displayFont()
{
    static const QString family = [] {
        const QStringList wanted{QStringLiteral("Montserrat"), QStringLiteral("Poppins"),       QStringLiteral("Nunito Sans"),
                                 QStringLiteral("Nunito"),     QStringLiteral("Raleway"),       QStringLiteral("Open Sans"),
                                 QStringLiteral("Roboto"),     QStringLiteral("Lato"),          QStringLiteral("Source Sans 3"),
                                 QStringLiteral("Noto Sans"),  QStringLiteral("DejaVu Sans"),   QStringLiteral("Liberation Sans"),
                                 QStringLiteral("Segoe UI")};
        for (const QString& f : wanted)
            if (QFontDatabase::hasFamily(f))
                return f;
        const QStringList all = QFontDatabase::families();
        return all.isEmpty() ? QStringLiteral("Sans Serif") : all.first();
    }();
    return family;
}

int perfectKind(const QString& name)
{
    for (int k = 0; k < perfect::count(); ++k)
        if (perfect::info(k).name == name)
            return k;
    return 0;
}

// Englische Suchwörter der perfekten Formen (Reihenfolge wie in PerfectShape.cpp)
QString perfectKeywords(int kind)
{
    static const char* const words[] = {
        "parallelogram", "trapezoid trapezium", "triangle", "right triangle", "diamond rhombus", "hexagon", "octagon stop",
        "cross plus", "ring donut", "cylinder", "cube box 3d", "heart love", "lightning bolt flash", "frame border",
        "arrow right", "arrow left", "arrow up", "arrow down", "double arrow left right", "double arrow up down",
        "four way arrow move", "process box flowchart", "alternate process flowchart", "decision diamond flowchart",
        "data parallelogram flowchart", "predefined process flowchart", "document flowchart", "terminator start end flowchart",
        "preparation hexagon flowchart", "manual input flowchart", "connector circle flowchart", "database cylinder flowchart",
        "off page connector flowchart", "ribbon banner", "wave banner flag", "star five", "star eight", "explosion burst bang",
        "seal badge", "rectangular callout speech bubble", "rounded callout speech bubble", "oval callout speech bubble",
        "thought bubble cloud"};
    return perfect::count() == int(std::size(words)) && kind >= 0 && kind < int(std::size(words)) ? QString::fromLatin1(words[kind]) : QString();
}

struct Named {
    const char* id;
    const char* name;
    const char* keywords;
    const char* comment = nullptr; // Unterscheidung für die Übersetzung (Diagramm «Kreis» ist nicht die Form «Kreis»)
};

// Feste Einträge mit Namen (Kontext vek::SimpleSidebar wie in Etappe B1)
const QList<Named>& namedElements()
{
    static const QList<Named> list{
        // Formen (B1)
        {"rect", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Rechteck"), "rectangle square box"},
        {"roundrect", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Abgerundetes Rechteck"), "rounded rectangle"},
        {"circle", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kreis"), "circle ellipse oval round"},
        {"triangle", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Dreieck"), "triangle"},
        {"star", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Stern"), "star"},
        {"heart", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Herz"), "heart love"},
        {"arrow", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Pfeil"), "arrow right"},
        {"line", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Linie"), "line straight"},
        {"callout", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Sprechblase"), "speech bubble callout"},
        {"polygon", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Vieleck"), "polygon pentagon"},
        {"spiral", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Spirale"), "spiral swirl"},
        // Linien
        {"line-dashed", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gestrichelte Linie"), "dashed line"},
        {"line-dotted", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gepunktete Linie"), "dotted line dots"},
        {"line-arrow", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Linie mit Pfeil"), "arrow line"},
        {"line-arrows", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Linie mit zwei Pfeilen"), "double arrow line both ends"},
        {"line-curve", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Geschwungene Linie"), "curved line curve wave"},
        {"brush-stroke", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Pinselstrich"), "pinselstrich pinsel brush stroke paint hand drawn"},
        {"brush-underline", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Unterstreichung"), "unterstreichen unterstreichung underline brush hand drawn"},
        {"brush-swoosh", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Schwung"), "schwung swoosh swash brush curve"},
        {"brush-circle", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Eingekreist"), "eingekreist kringel kreis markierung circle scribble hand drawn ring"},
        {"brush-marker", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Textmarker"), "textmarker leuchtmarker markierung highlighter marker highlight"},
        {"brush-wave", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Pinselwelle"), "welle pinselwelle wave brush squiggle"},
        // Fotorahmen (B1 und neu)
        {"frame-circle", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fotorahmen Kreis"), "photo frame circle round picture"},
        {"frame-arch", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fotorahmen Bogen"), "photo frame arch picture"},
        {"frame-rounded", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fotorahmen abgerundet"), "photo frame rounded picture"},
        {"frame-polaroid", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Polaroid"), "polaroid instant photo frame picture"},
        {"frame-heart", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fotorahmen Herz"), "photo frame heart love picture"},
        {"frame-star", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fotorahmen Stern"), "photo frame star picture"},
        {"frame-hexagon", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fotorahmen Sechseck"), "photo frame hexagon picture"},
        {"frame-oval", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fotorahmen Oval"), "photo frame oval ellipse picture"},
        {"frame-blob", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fotorahmen Klecks"), "photo frame blob organic shape picture"},
        {"frame-square", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fotorahmen Quadrat"), "photo frame square rounded picture"},
        {"frame-ring", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fotorahmen Kreis mit Rand"), "photo frame circle border ring picture"},
        {"frame-film", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Filmstreifen"), "film strip photo frame movie picture"},
        {"frame-polaroid-tilt", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Polaroid schräg"), "polaroid tilted photo frame picture"},
        // Raster und Collagen
        {"grid-2h", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Raster: 2 nebeneinander"), "grid collage two side by side photos"},
        {"grid-2v", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Raster: 2 übereinander"), "grid collage two stacked photos"},
        {"grid-3c", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Raster: 3 Spalten"), "grid collage three columns photos"},
        {"grid-3r", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Raster: 3 Zeilen"), "grid collage three rows photos"},
        {"grid-3l", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Raster: 1 gross, 2 rechts"), "grid collage three big left photos"},
        {"grid-3t", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Raster: 1 gross, 2 unten"), "grid collage three big top photos"},
        {"grid-4", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Raster: 2 × 2"), "grid collage four photos"},
        {"grid-4l", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Raster: 1 gross, 3 rechts"), "grid collage four big left photos"},
        {"grid-4t", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Raster: 1 gross, 3 unten"), "grid collage four big top photos"},
        {"grid-6", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Raster: 2 × 3"), "grid collage six photos"},
        {"grid-6w", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Raster: 3 × 2"), "grid collage six wide photos"},
        // Diagramme
        {"chart-column", "Säulen", "column chart bar graph diagram", "Diagramm"},
        {"chart-bar", "Balken", "bar chart horizontal graph diagram", "Diagramm"},
        {"chart-line", "Linie", "line chart graph diagram trend", "Diagramm"},
        {"chart-area", "Fläche", "area chart graph diagram", "Diagramm"},
        {"chart-pie", "Kreis", "pie chart graph diagram", "Diagramm"},
        {"chart-donut", "Ring", "donut doughnut ring chart diagram", "Diagramm"},
        {"chart-progress", "Fortschritt", "progress bar percent chart diagram", "Diagramm"},
        // Mehr
        {"table", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Tabelle"), "table grid cells"},
        {"more-qr", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "QR-Code"), "qr code"},
        {"more-qrbill", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "QR-Rechnung"), "qr bill swiss invoice payment slip"},
        {"more-barcode", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Strichcode"), "barcode ean"},
        {"bg-none", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Hintergrund entfernen"), "remove background none clear"},
    };
    return list;
}

// Namen der Diagramme für die Übersetzung, mit Unterscheidung (Diagramm «Kreis» ist nicht die Form «Kreis»)
[[maybe_unused]] const struct {
    const char* source;
    const char* comment;
} kChartNames[] = {
    QT_TRANSLATE_NOOP3("vek::SimpleSidebar", "Säulen", "Diagramm"),
    QT_TRANSLATE_NOOP3("vek::SimpleSidebar", "Balken", "Diagramm"),
    QT_TRANSLATE_NOOP3("vek::SimpleSidebar", "Linie", "Diagramm"),
    QT_TRANSLATE_NOOP3("vek::SimpleSidebar", "Fläche", "Diagramm"),
    QT_TRANSLATE_NOOP3("vek::SimpleSidebar", "Kreis", "Diagramm"),
    QT_TRANSLATE_NOOP3("vek::SimpleSidebar", "Ring", "Diagramm"),
    QT_TRANSLATE_NOOP3("vek::SimpleSidebar", "Fortschritt", "Diagramm"),
};

const Named* named(const QString& id)
{
    static const QHash<QString, const Named*> index = [] {
        QHash<QString, const Named*> out;
        for (const Named& n : namedElements())
            out.insert(QString::fromLatin1(n.id), &n);
        return out;
    }();
    return index.value(id, nullptr);
}

// --- Hintergründe ------------------------------------------------------------------------------------------------------

struct GradientSpec {
    const char* name;
    quint32 from;
    quint32 to;
    int kind; // 0 senkrecht, 1 schräg, 2 waagrecht, 3 radial
};

const QList<GradientSpec>& gradients()
{
    // Zwei weitere folgen dem Dokument (Hauptfarbe hell → Hauptfarbe, Hauptfarbe → Zweitfarbe)
    static const QList<GradientSpec> list{
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Sand"), 0xfdfcfb, 0xe2d1c3, 0},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Himmel"), 0xc2e9fb, 0xa1c4fd, 0},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Pastell"), 0xfbc2eb, 0xa6c1ee, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Pfirsich"), 0xffecd2, 0xfcb69f, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Minze"), 0x84fab0, 0x8fd3f4, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Sonne"), 0xf6d365, 0xfda085, 0},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Violett"), 0x667eea, 0x764ba2, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Nacht"), 0x203a43, 0x0f2027, 0},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Frühling"), 0xd4fc79, 0x96e6a1, 2},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Sommer"), 0xfa709a, 0xfee140, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Tiefsee"), 0x30cfd0, 0x330867, 0},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Lavendel"), 0xe0c3fc, 0x8ec5fc, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Lichtkreis"), 0xffffff, 0xd7e1ec, 3},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Lichtkreis Blau"), 0xfff1eb, 0xace0f9, 3},
        // Dreimal so viele (ROKA 17.12.2026)
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Morgenrot"), 0xffd6c0, 0xf79d84, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Abendrot"), 0xf9b16e, 0xd9455f, 0},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Polarlicht"), 0x43c6ac, 0x191654, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Gletschersee"), 0xe0f7fa, 0x7fc8d6, 0},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Aprikose"), 0xfff1e0, 0xffc49b, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Flieder"), 0xf3e7ff, 0xc7a8e8, 0},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Salbei"), 0xeef3ea, 0xb5c9a8, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Ozean"), 0x4facfe, 0x0b3d91, 0},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Glut"), 0xff9a44, 0xfc6076, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Zitrone"), 0xfffbd5, 0xf9e27d, 0},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Beere"), 0xc1447d, 0x5f2c82, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Tannenwald"), 0x5a8f5c, 0x1f3d2b, 0},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Stahl"), 0xdfe4ea, 0x8e9eab, 2},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Champagner"), 0xfdf6e9, 0xe8d3a9, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Koralle"), 0xffc3a0, 0xff7a7a, 2},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Lagune"), 0xa8edea, 0x3fb8af, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Dämmerung"), 0x7f7fd5, 0x2c2c54, 0},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Rosé"), 0xfde2e4, 0xf4acb7, 0},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Herbstlaub"), 0xf4c06b, 0xb5562b, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Eisberg"), 0xffffff, 0xbfd7ea, 2},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Mokka"), 0xd7b899, 0x6f4e37, 0},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Smaragd"), 0x7ee8c5, 0x0f7a5a, 1},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Graphit"), 0x4b5563, 0x111827, 0},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Verlauf Pistazie"), 0xf1f8e4, 0xc5e1a5, 2},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Lichtkreis Gold"), 0xfff8e1, 0xf2c56b, 3},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Lichtkreis Rosa"), 0xfff5f7, 0xf6b6c8, 3},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Lichtkreis Mint"), 0xf4fffb, 0x9fe3cc, 3},
        {QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Lichtkreis Nacht"), 0x3a4a6b, 0x0d1424, 3},
    };
    return list;
}

constexpr int kDocumentGradients = 2;

// Zweifarbige Muster (Patterns.h) für Hintergründe, mit Kachelgrösse in mm
// Ohne Farbwelt (way) in den Farben des Dokuments, sonst fest in zwei abgestimmten Tönen
struct PatternSpec {
    int index;
    double tile;
    const char* way = nullptr; // Name der Farbwelt (tr)
    quint32 fg = 0;
    quint32 bg = 0;
};
const QList<PatternSpec>& patternSpecs()
{
    // Farbwelten (ROKA 17.12.2026: dreimal so viele Muster), je zwei Muster
    struct Way {
        const char* name;
        quint32 fg, bg;
    };
    static const Way sand{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Sand"), 0xe3d5bf, 0xf8f3ea};
    static const Way sage{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Salbei"), 0xc3d3bd, 0xf1f5ee};
    static const Way sky{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Himmel"), 0xbcd8f0, 0xf0f7fd};
    static const Way rose{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Rosé"), 0xf3c4cc, 0xfdf1f3};
    static const Way lemon{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zitrone"), 0xf3e08a, 0xfffbe6};
    static const Way lilac{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Flieder"), 0xd4c5ec, 0xf6f2fc};
    static const Way night{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Nacht"), 0x2e3a55, 0x1b2335};
    static const Way ink{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Tinte"), 0x35547d, 0x1f3a5f};
    static const Way clay{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Terrakotta"), 0xe8a383, 0xfbeee6};
    static const Way mint{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Mint"), 0xa9e2cf, 0xeefaf5};
    static const Way graphite{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Graphit"), 0x3c4350, 0x272c35};
    static const Way chalk{QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kreide"), 0xe4e4e4, 0xffffff};
    auto w = [](int index, double tile, const Way& way) { return PatternSpec{index, tile, way.name, way.fg, way.bg}; };
    static const QList<PatternSpec> list{{7, 8.0},  {8, 10.0}, {1, 10.0}, {3, 8.0},  {0, 16.0}, {5, 8.0},
                                         {10, 10.0}, {11, 8.0}, {12, 10.0}, {13, 8.0}, {15, 10.0}, {9, 12.0},
                                         w(2, 10.0, sand),     w(7, 8.0, sand),       w(4, 8.0, sage),      w(13, 10.0, sage),
                                         w(14, 10.0, sky),     w(10, 12.0, sky),      w(6, 8.0, rose),      w(15, 10.0, rose),
                                         w(1, 8.0, lemon),     w(8, 12.0, lemon),     w(12, 10.0, lilac),   w(11, 8.0, lilac),
                                         w(5, 8.0, night),     w(7, 6.0, night),      w(9, 14.0, ink),      w(3, 6.0, ink),
                                         w(0, 12.0, clay),     w(12, 12.0, clay),     w(10, 10.0, mint),    w(14, 12.0, mint),
                                         w(13, 8.0, graphite), w(15, 12.0, graphite), w(5, 10.0, chalk),    w(6, 6.0, chalk)};
    return list;
}

Color rgb(quint32 v)
{
    return Color(std::uint8_t(v >> 16), std::uint8_t(v >> 8), std::uint8_t(v));
}

// --- Formen ---------------------------------------------------------------------------------------------------------------

constexpr std::array<RectangleObject::Corner, 4> kCorners{RectangleObject::TopLeft, RectangleObject::TopRight,
                                                          RectangleObject::BottomRight, RectangleObject::BottomLeft};

std::unique_ptr<RectangleObject> roundRect(const QSizeF& size, double radius)
{
    auto r = std::make_unique<RectangleObject>(size);
    r->setCornersLinked(true);
    for (RectangleObject::Corner c : kCorners)
        r->setCornerRadius(c, radius);
    return r;
}

// Grundform eines Elements in der Breite w (ohne Stil)
std::unique_ptr<DrawObject> shapeOf(const QString& id, double w, const Editor& editor)
{
    if (id == QLatin1String("rect"))
        return std::make_unique<RectangleObject>(QSizeF(w, w * 0.62));
    if (id == QLatin1String("roundrect"))
        return roundRect(QSizeF(w, w * 0.62), w * 0.1);
    if (id == QLatin1String("circle"))
        return std::make_unique<EllipseObject>(QSizeF(w, w));
    // Polygone liegen mit ihren Ecken auf der Ellipse im Rahmen: Rahmen so, dass die Form selbst w breit ist
    if (id == QLatin1String("triangle")) // gleichseitig
        return std::make_unique<PolygonObject>(QSizeF(w * 2.0 / std::sqrt(3.0), w * 2.0 / std::sqrt(3.0)), PolygonObject::Kind::Polygon, 3, 0);
    if (id == QLatin1String("star"))
        return std::make_unique<PolygonObject>(QSizeF(w / std::cos(std::numbers::pi / 10), w / std::cos(std::numbers::pi / 10)),
                                               PolygonObject::Kind::Star, editor.shapeDefaults().starPoints, editor.shapeDefaults().starSharpness);
    if (id == QLatin1String("polygon"))
        return std::make_unique<PolygonObject>(QSizeF(w, w), PolygonObject::Kind::Polygon, std::max(3, editor.shapeDefaults().polygonPoints), 0);
    if (id == QLatin1String("heart"))
        return std::make_unique<PerfectShapeObject>(perfectKind(QObject::tr("Herz")), QSizeF(w, w * 0.9));
    if (id == QLatin1String("arrow"))
        return std::make_unique<PerfectShapeObject>(perfectKind(QObject::tr("Pfeil nach rechts")), QSizeF(w, w * 0.5));
    if (id == QLatin1String("callout"))
        return std::make_unique<PerfectShapeObject>(perfectKind(QObject::tr("Ovale Legende")), QSizeF(w, w * 0.6));
    if (id.startsWith(QLatin1String("perfect-"))) {
        const int kind = id.mid(8).toInt();
        if (kind < 0 || kind >= perfect::count())
            return {};
        // Seitenverhältnis nach Art: Pfeile und Banner breit, Flussdiagramm wie eine Karte, sonst quadratisch
        double h = w;
        switch (perfect::info(kind).category) {
        case perfect::Category::Arrow: h = kind == perfectKind(QObject::tr("Pfeil nach oben")) || kind == perfectKind(QObject::tr("Pfeil nach unten"))
                                               || kind == perfectKind(QObject::tr("Doppelpfeil senkrecht")) ? w * 1.6
                                           : kind == perfectKind(QObject::tr("Vierfachpfeil")) ? w : w * 0.5;
            break;
        case perfect::Category::Flowchart: h = w * 0.62; break;
        case perfect::Category::Banner: h = perfect::info(kind).name.contains(QObject::tr("Band"), Qt::CaseInsensitive) ? w * 0.4 : w; break;
        case perfect::Category::Callout: h = w * 0.62; break;
        default: break;
        }
        if (perfect::info(kind).name == QObject::tr("Parallelogramm") || perfect::info(kind).name == QObject::tr("Trapez")
            || perfect::info(kind).name == QObject::tr("Zylinder"))
            h = w * 0.62;
        return std::make_unique<PerfectShapeObject>(kind, QSizeF(w, h));
    }
    return {};
}

double lineWidth(double w)
{
    return std::clamp(w * 0.012, 0.35, 4.0);
}

// Linie aus einem Pfad (lokale Koordinaten)
std::unique_ptr<CurveObject> curveOf(const QPainterPath& path)
{
    return CurveObject::fromPath(path);
}

std::unique_ptr<DrawObject> lineOf(const QString& id, double w, const ElementColors& colors)
{
    Style st;
    st.fill = Fill::none();
    st.stroke = colors.primary;
    st.strokeWidth = lineWidth(w);
    st.cap = Style::Cap::Round;
    st.join = Style::Join::Round;
    QPainterPath path;
    path.moveTo(0, 0);
    path.lineTo(w, 0);
    if (id == QLatin1String("line")) {
        // wie Etappe B1
    } else if (id == QLatin1String("line-dashed")) {
        st.dash = 1;
        st.cap = Style::Cap::Flat;
    } else if (id == QLatin1String("line-dotted")) {
        st.dash = 8;
    } else if (id == QLatin1String("line-arrow")) {
        st.endArrow = 2;
    } else if (id == QLatin1String("line-arrows")) {
        st.startArrow = 2;
        st.endArrow = 2;
    } else if (id == QLatin1String("line-curve")) {
        path = QPainterPath();
        path.moveTo(0, w * 0.18);
        path.cubicTo(w * 0.3, -w * 0.18, w * 0.7, w * 0.36, w, 0);
    } else {
        return {};
    }
    auto curve = curveOf(path);
    curve->setStyle(st);
    return curve;
}

// Pinselstriche: Kurven mit künstlerischem Strich (MediaLibrary: Voreinstellungen der Breite), Fläche in der Farbe
std::unique_ptr<DrawObject> brushOf(const QString& id, double w, const ElementColors& colors)
{
    QPainterPath path;
    ArtisticMedia media;
    media.kind = ArtisticMedia::Kind::Preset;
    Color color = colors.primary;
    if (id == QLatin1String("brush-stroke")) {
        media.preset = 6; // Pinselstrich
        media.width = w * 0.065;
        path.moveTo(0, w * 0.02);
        path.cubicTo(w * 0.35, -w * 0.02, w * 0.65, w * 0.03, w, 0);
    } else if (id == QLatin1String("brush-underline")) {
        media.preset = 2; // zum Ende spitz
        media.width = w * 0.045;
        path.moveTo(0, w * 0.05);
        path.cubicTo(w * 0.3, w * 0.01, w * 0.7, w * 0.0, w, -w * 0.04);
    } else if (id == QLatin1String("brush-swoosh")) {
        media.preset = 0; // beidseitig spitz
        media.width = w * 0.06;
        path.moveTo(0, w * 0.12);
        path.cubicTo(w * 0.25, w * 0.34, w * 0.7, w * 0.22, w, -w * 0.12);
    } else if (id == QLatin1String("brush-circle")) {
        media.preset = 0;
        media.width = w * 0.032;
        // Von Hand eingekreist: etwas mehr als eine Umdrehung, leicht schief
        const double rx = w / 2.0, ry = w * 0.3;
        const QPointF c(w / 2.0, ry);
        const int steps = 64;
        for (int i = 0; i <= steps; ++i) {
            const double t = -0.15 + 1.22 * i / steps;
            const double a = 2 * std::numbers::pi * t;
            const double grow = 1.0 + 0.06 * t;
            const QPointF p = c + QPointF(rx * grow * std::cos(a), ry * grow * std::sin(a) + w * 0.02 * t);
            if (i == 0)
                path.moveTo(p);
            else
                path.lineTo(p);
        }
        auto curve = std::make_unique<CurveObject>(QList<SubPath>{pathops::fitPolyline([&path] {
                                                       QList<QPointF> pts;
                                                       for (int i = 0; i < path.elementCount(); ++i)
                                                           pts << QPointF(path.elementAt(i));
                                                       return pts;
                                                   }(),
                                                                                         false, w * 0.002)});
        curve->setMedia(media);
        Style st;
        st.fill = Fill::solid(color);
        st.stroke.reset();
        curve->setStyle(st);
        return curve;
    } else if (id == QLatin1String("brush-marker")) {
        media.preset = 1; // gleichmässig, runde Enden
        media.width = w * 0.11;
        color = mix(colors.second, Color(255, 255, 255), 0.25);
        path.moveTo(0, w * 0.01);
        path.cubicTo(w * 0.4, -w * 0.006, w * 0.6, w * 0.008, w, -w * 0.004);
    } else if (id == QLatin1String("brush-wave")) {
        media.preset = 7; // Taille
        media.width = w * 0.04;
        path.moveTo(0, 0);
        for (int i = 0; i < 3; ++i) {
            const double x = w * i / 3.0, s = w / 3.0;
            path.cubicTo(x + s * 0.25, -w * 0.07, x + s * 0.5 - s * 0.1, -w * 0.07, x + s * 0.5, 0);
            path.cubicTo(x + s * 0.6, w * 0.07, x + s * 0.75, w * 0.07, x + s, 0);
        }
    } else {
        return {};
    }
    auto curve = curveOf(path);
    curve->setMedia(media);
    Style st;
    st.fill = Fill::solid(color);
    st.stroke.reset();
    curve->setStyle(st);
    return curve;
}

// --- Fotorahmen ----------------------------------------------------------------------------------------------------------

Style frameStyle()
{
    Style s;
    s.fill = Fill::solid(Color(0xdc, 0xe0, 0xe6));
    s.stroke.reset();
    return s;
}

// Leerer SuperClip mit der Form shape als Rahmen
std::unique_ptr<SuperClipObject> photoFrame(std::unique_ptr<DrawObject> shape, const QString& name = QString())
{
    shape->setStyle(frameStyle());
    shape->setName(SimpleSidebar::tr("Rahmen"));
    auto clip = std::make_unique<SuperClipObject>();
    clip->setName(name.isEmpty() ? SimpleSidebar::tr("Fotorahmen") : name);
    attachDetachedChild(*clip, std::move(shape));
    return clip;
}

// Weiche, organische Fläche durch Punkte (Catmull-Rom als Bézier)
QPainterPath blobPath(const QList<QPointF>& pts)
{
    QPainterPath path;
    const int n = int(pts.size());
    path.moveTo(pts[0]);
    for (int i = 0; i < n; ++i) {
        const QPointF p0 = pts[(i - 1 + n) % n], p1 = pts[i], p2 = pts[(i + 1) % n], p3 = pts[(i + 2) % n];
        path.cubicTo(p1 + (p2 - p0) / 6.0, p2 - (p3 - p1) / 6.0, p2);
    }
    path.closeSubpath();
    return path;
}

std::unique_ptr<GroupObject> polaroid(double w)
{
    auto r = std::make_unique<RectangleObject>(QSizeF(w * 0.86, w * 0.86));
    r->setTransform(QTransform::fromTranslate(w * 0.07, w * 0.07));
    std::unique_ptr<SuperClipObject> clip = photoFrame(std::move(r));
    auto card = std::make_unique<RectangleObject>(QSizeF(w, w * 1.18));
    Style cardStyle;
    cardStyle.fill = Fill::solid(Color(255, 255, 255));
    cardStyle.stroke = Color(0xc6, 0xcb, 0xd2);
    cardStyle.strokeWidth = 0.2;
    card->setStyle(cardStyle);
    card->setName(SimpleSidebar::tr("Polaroid"));
    auto group = std::make_unique<GroupObject>();
    group->setName(SimpleSidebar::tr("Polaroid"));
    attachDetachedChild(*group, std::move(card));
    attachDetachedChild(*group, std::move(clip));
    return group;
}

std::unique_ptr<DrawObject> frameOf(const QString& id, double w, const ElementColors& colors)
{
    if (id == QLatin1String("frame-circle"))
        return photoFrame(std::make_unique<EllipseObject>(QSizeF(w, w)));
    if (id == QLatin1String("frame-arch")) {
        // Bogen: unten gerade, oben ein Halbkreis
        const double h = w * 1.3, r = w / 2.0;
        QPainterPath arch;
        arch.moveTo(0, h);
        arch.lineTo(0, r);
        arch.arcTo(QRectF(0, 0, w, w), 180, -180);
        arch.lineTo(w, h);
        arch.closeSubpath();
        return photoFrame(CurveObject::fromPath(arch));
    }
    if (id == QLatin1String("frame-rounded"))
        return photoFrame(roundRect(QSizeF(w, w * 0.75), w * 0.08));
    if (id == QLatin1String("frame-square"))
        return photoFrame(roundRect(QSizeF(w, w), w * 0.12));
    if (id == QLatin1String("frame-polaroid"))
        return polaroid(w);
    if (id == QLatin1String("frame-polaroid-tilt")) {
        std::unique_ptr<GroupObject> g = polaroid(w);
        const QPointF c = g->boundingRect().center();
        g->applyTransform(QTransform::fromTranslate(-c.x(), -c.y()) * QTransform().rotate(-7) * QTransform::fromTranslate(c.x(), c.y()));
        g->setName(SimpleSidebar::tr("Polaroid schräg"));
        return g;
    }
    if (id == QLatin1String("frame-heart"))
        return photoFrame(std::make_unique<PerfectShapeObject>(perfectKind(QObject::tr("Herz")), QSizeF(w, w * 0.9)));
    if (id == QLatin1String("frame-star"))
        return photoFrame(std::make_unique<PolygonObject>(QSizeF(w / std::cos(std::numbers::pi / 10), w / std::cos(std::numbers::pi / 10)),
                                                          PolygonObject::Kind::Star, 5, 40));
    if (id == QLatin1String("frame-hexagon"))
        return photoFrame(std::make_unique<PolygonObject>(QSizeF(w, w), PolygonObject::Kind::Polygon, 6, 0));
    if (id == QLatin1String("frame-oval"))
        return photoFrame(std::make_unique<EllipseObject>(QSizeF(w * 0.78, w)));
    if (id == QLatin1String("frame-blob")) {
        const QList<QPointF> pts{QPointF(0.50, 0.02), QPointF(0.86, 0.12), QPointF(0.98, 0.48), QPointF(0.84, 0.86),
                                 QPointF(0.46, 0.98), QPointF(0.12, 0.84), QPointF(0.02, 0.46), QPointF(0.16, 0.14)};
        QList<QPointF> scaled;
        for (const QPointF& p : pts)
            scaled << QPointF(p.x() * w, p.y() * w * 0.92);
        return photoFrame(CurveObject::fromPath(blobPath(scaled)));
    }
    if (id == QLatin1String("frame-ring")) {
        // Kreis mit Rand: Ring in der Hauptfarbe um den runden Rahmen
        const double border = w * 0.045;
        auto ring = std::make_unique<EllipseObject>(QSizeF(w, w));
        Style rs;
        rs.fill = Fill::none();
        rs.stroke = colors.primary;
        rs.strokeWidth = border;
        ring->setStyle(rs);
        ring->setName(SimpleSidebar::tr("Rand"));
        auto inner = std::make_unique<EllipseObject>(QSizeF(w - 3 * border, w - 3 * border));
        inner->setTransform(QTransform::fromTranslate(1.5 * border, 1.5 * border));
        auto group = std::make_unique<GroupObject>();
        group->setName(SimpleSidebar::tr("Fotorahmen Kreis mit Rand"));
        attachDetachedChild(*group, photoFrame(std::move(inner)));
        attachDetachedChild(*group, std::move(ring));
        return group;
    }
    if (id == QLatin1String("frame-film")) {
        // Filmstreifen: dunkles Band mit Lochung und drei Fotorahmen
        const double h = w * 0.42, hole = h * 0.09, margin = h * 0.2;
        auto band = std::make_unique<RectangleObject>(QSizeF(w, h));
        Style bs;
        bs.fill = Fill::solid(Color(0x1f, 0x23, 0x2b));
        bs.stroke.reset();
        band->setStyle(bs);
        band->setName(SimpleSidebar::tr("Filmstreifen"));
        auto group = std::make_unique<GroupObject>();
        group->setName(SimpleSidebar::tr("Filmstreifen"));
        attachDetachedChild(*group, std::move(band));
        Style hs;
        hs.fill = Fill::solid(Color(255, 255, 255));
        hs.stroke.reset();
        const int holes = 12;
        for (int row = 0; row < 2; ++row)
            for (int i = 0; i < holes; ++i) {
                auto r = roundRect(QSizeF(hole * 1.3, hole), hole * 0.25);
                const double x = (w / holes) * (i + 0.5) - hole * 0.65;
                const double y = row == 0 ? (margin - hole) / 2.0 : h - (margin + hole) / 2.0;
                r->setTransform(QTransform::fromTranslate(x, y));
                r->setStyle(hs);
                attachDetachedChild(*group, std::move(r));
            }
        const double gap = w * 0.025, fw = (w - 4 * gap) / 3.0;
        for (int i = 0; i < 3; ++i) {
            auto f = std::make_unique<RectangleObject>(QSizeF(fw, h - 2 * margin));
            f->setTransform(QTransform::fromTranslate(gap + i * (fw + gap), margin));
            attachDetachedChild(*group, photoFrame(std::move(f), SimpleSidebar::tr("Foto %1").arg(i + 1)));
        }
        return group;
    }
    return {};
}

// --- Raster ----------------------------------------------------------------------------------------------------------------

struct Cell {
    int col, row, colSpan, rowSpan;
};
struct GridSpec {
    const char* id;
    int cols, rows;
    QList<Cell> cells;
};
const QList<GridSpec>& gridSpecs()
{
    static const QList<GridSpec> list{
        {"grid-2h", 2, 1, {{0, 0, 1, 1}, {1, 0, 1, 1}}},
        {"grid-2v", 1, 2, {{0, 0, 1, 1}, {0, 1, 1, 1}}},
        {"grid-3c", 3, 1, {{0, 0, 1, 1}, {1, 0, 1, 1}, {2, 0, 1, 1}}},
        {"grid-3r", 1, 3, {{0, 0, 1, 1}, {0, 1, 1, 1}, {0, 2, 1, 1}}},
        {"grid-3l", 2, 2, {{0, 0, 1, 2}, {1, 0, 1, 1}, {1, 1, 1, 1}}},
        {"grid-3t", 2, 2, {{0, 0, 2, 1}, {0, 1, 1, 1}, {1, 1, 1, 1}}},
        {"grid-4", 2, 2, {{0, 0, 1, 1}, {1, 0, 1, 1}, {0, 1, 1, 1}, {1, 1, 1, 1}}},
        {"grid-4l", 2, 3, {{0, 0, 1, 3}, {1, 0, 1, 1}, {1, 1, 1, 1}, {1, 2, 1, 1}}},
        {"grid-4t", 3, 2, {{0, 0, 3, 1}, {0, 1, 1, 1}, {1, 1, 1, 1}, {2, 1, 1, 1}}},
        {"grid-6", 2, 3, {{0, 0, 1, 1}, {1, 0, 1, 1}, {0, 1, 1, 1}, {1, 1, 1, 1}, {0, 2, 1, 1}, {1, 2, 1, 1}}},
        {"grid-6w", 3, 2, {{0, 0, 1, 1}, {1, 0, 1, 1}, {2, 0, 1, 1}, {0, 1, 1, 1}, {1, 1, 1, 1}, {2, 1, 1, 1}}},
    };
    return list;
}

std::unique_ptr<DrawObject> gridOf(const QString& id, const Editor& editor)
{
    const QRectF area = marginArea(editor);
    const QList<QRectF> cells = gridCells(id, area, gridGap(area));
    if (cells.isEmpty())
        return {};
    auto group = std::make_unique<GroupObject>();
    group->setName(SimpleSidebar::tr("Raster mit %n Fotos", nullptr, int(cells.size())));
    int n = 0;
    for (const QRectF& r : cells) {
        auto shape = std::make_unique<RectangleObject>(r.size());
        shape->setTransform(QTransform::fromTranslate(r.left(), r.top()));
        attachDetachedChild(*group, photoFrame(std::move(shape), SimpleSidebar::tr("Foto %1").arg(++n)));
    }
    return group;
}

} // namespace

// --- Farben ---------------------------------------------------------------------------------------------------------------

std::unique_ptr<SuperClipObject> makePhotoFrame(std::unique_ptr<DrawObject> shape, const QString& name)
{
    return photoFrame(std::move(shape), name);
}

QString displayFontFamily()
{
    return displayFont();
}

Color mixColor(const Color& a, const Color& b, double t)
{
    return mix(a, b, t);
}

Color defaultPrimary()
{
    return Color(0x13, 0x8d, 0x90); // Petrol
}

ElementColors elementColors(const Editor& editor)
{
    ElementColors c;
    c.primary = defaultPrimary();
    c.second = Color(0xf6, 0xb9, 0x3b); // Bernstein
    c.dark = Color(0x1f, 0x29, 0x37);
    c.light = Color(255, 255, 255);
    c.text = editor.newTextStyle().fill.representativeColor().value_or(Color(0, 0, 0));
    c.font = displayFont();
    const ci::Link link = editor.ciLink();
    if (link.isEmpty()) {
        // Stil des Dokuments (Register «Marke» › Farbpalette, Schriftpaar; SimpleStyles.h): neue Elemente in seinen Farben
        const docstyle::Stored style = docstyle::stored(editor.document());
        if (style.palette) {
            using docstyle::Role;
            const auto role = [&style](Role r) { return style.palette->colors[std::size_t(r)]; };
            c.primary = role(Role::Main);
            c.second = role(Role::Second);
            c.text = role(Role::Text);
            if (lightness(role(Role::Text)) < 0.45)
                c.dark = role(Role::Text);
            if (lightness(role(Role::Background)) > 0.85)
                c.light = role(Role::Background);
        }
        if (style.fonts && docstyle::fontAvailable(style.fonts->heading))
            c.font = style.fonts->heading;
        return c;
    }
    c.ci = true;
    QList<Color> colorful;
    for (const Color& col : link.colors())
        if (chromatic(col) && !colorful.contains(col))
            colorful << col;
    if (!colorful.isEmpty())
        c.primary = colorful.first();
    if (colorful.size() > 1)
        c.second = colorful.at(1);
    else if (!link.foreignColors)
        c.second = c.primary;
    if (const std::optional<Color> d = link.textColor())
        c.dark = *d;
    else if (const std::optional<Color> d = link.darkestColor())
        c.dark = *d;
    c.text = c.primary;
    if (!link.allowsColor(Color(255, 255, 255))) {
        // Hellste CI-Farbe statt Weiss
        Color lightest = c.light;
        double best = -1;
        for (const Color& col : link.colors())
            if (lightness(col) > best) {
                best = lightness(col);
                lightest = col;
            }
        c.light = lightest;
    }
    const QString family = editor.textDefaults(TextObject::Kind::Artistic).family;
    if (!family.isEmpty() && link.allowsFont(family))
        c.font = family;
    else if (const QStringList fonts = link.fonts(); !fonts.isEmpty())
        c.font = fonts.first();
    return c;
}

// --- Abschnitte -----------------------------------------------------------------------------------------------------------

QString sectionName(Section section)
{
    switch (section) {
    case Section::Shapes: return SimpleSidebar::tr("Formen");
    case Section::Lines: return SimpleSidebar::tr("Linien");
    case Section::Strokes: return SimpleSidebar::tr("Striche und Akzente");
    case Section::Graphics: return SimpleSidebar::tr("Grafiken");
    case Section::Icons: return SimpleSidebar::tr("Symbole");
    case Section::Stickers: return SimpleSidebar::tr("Abzeichen und Sticker");
    case Section::Frames: return SimpleSidebar::tr("Rahmen und Raster");
    case Section::Tables: return SimpleSidebar::tr("Tabellen");
    case Section::Charts: return SimpleSidebar::tr("Diagramme");
    case Section::Backgrounds: return SimpleSidebar::tr("Hintergründe");
    case Section::Mockups: return SimpleSidebar::tr("Mockups");
    case Section::More: return SimpleSidebar::tr("Mehr");
    }
    return {};
}

QString sectionKey(Section section)
{
    static const char* const keys[] = {"shapes", "lines", "strokes", "graphics", "icons", "stickers", "frames", "tables", "charts",
                                       "backgrounds", "mockups", "more"};
    return QString::fromLatin1(keys[int(section)]);
}

// --- Katalog --------------------------------------------------------------------------------------------------------------

Catalog::Catalog()
{
    auto add = [this](const QString& id, Section section, const QString& group, const QString& name, const QString& keywords) {
        Element e;
        e.id = id;
        e.section = section;
        e.group = group;
        e.name = name;
        e.keywords = keywords;
        m_elements << e;
    };
    auto addNamed = [&](const char* id, Section section, const QString& group) {
        const Named* n = named(QString::fromLatin1(id));
        add(QString::fromLatin1(id), section, group, trs(n->name, n->comment), QString::fromLatin1(n->keywords));
    };
    // Formen, Linien, Rahmen und Raster (Runde 3): Bibliothek in Gruppen; die Einträge von Etappe B1 sind eingereiht
    // und behalten ihre Namen und Suchwörter
    auto addLibrary = [&](Section section, const QList<library::Item>& items) {
        for (const library::Item& it : items) {
            if (!it.name.isEmpty()) {
                add(it.id, section, it.group, it.name, it.keywords);
                m_elements.last().english = it.english;
            } else if (const Named* n = named(it.id)) {
                add(it.id, section, it.group, trs(n->name, n->comment), QString::fromLatin1(n->keywords));
                m_elements.last().english = it.english;
            } else if (it.id.startsWith(QLatin1String("perfect-"))) {
                const int k = it.id.mid(8).toInt();
                if (k >= 0 && k < perfect::count())
                    add(it.id, section, it.group, perfect::info(k).name, perfectKeywords(k));
            }
        }
    };
    addLibrary(Section::Shapes, library::shapes());
    addLibrary(Section::Lines, library::lines());
    // Handgezeichnete Linien (ROKA 17.12.2026): die linienartigen Striche auch unter «Linien», als Verweis hand-stroke-…
    {
        const QString group = SimpleSidebar::tr("Handgezeichnete Linien");
        for (const QString& id : lineStrokeIds()) {
            add(QStringLiteral("hand-") + id, Section::Lines, group, strokeName(id), strokeKeywords(id) + QStringLiteral(" linie line handgezeichnet"));
            m_elements.last().english = strokeEnglish(id);
        }
    }
    // Striche und Akzente (von Hand): die Übersicht zeigt eine Auswahl, «Alle anzeigen» die Gruppen
    {
        const QStringList all = strokeIds();
        const QStringList first{QStringLiteral("stroke-u-brush-1"), QStringLiteral("stroke-u-scribble-1"), QStringLiteral("stroke-sw-arc-1"),
                                QStringLiteral("stroke-a-curved-1"), QStringLiteral("stroke-m-scribble-1"), QStringLiteral("stroke-m-sparkle-3")};
        QStringList ordered;
        for (const QString& id : first)
            if (all.contains(id))
                ordered << id;
        // Gruppen in fester Reihenfolge; die Pinselstriche von früher (künstlerische Medien) bei den Swooshes
        const QStringList groups = strokeGroups();
        for (const QString& g : groups) {
            for (const QString& id : all)
                if (strokeGroup(id) == g && !ordered.contains(id))
                    ordered << id;
            if (g == groups.value(1))
                for (const char* id : {"brush-stroke", "brush-underline", "brush-swoosh", "brush-circle", "brush-marker", "brush-wave"})
                    ordered << QString::fromLatin1(id);
        }
        for (const QString& id : std::as_const(ordered)) {
            if (id.startsWith(QLatin1String("brush-"))) {
                const Named* n = named(id);
                add(id, Section::Strokes, groups.value(1), trs(n->name), QString::fromLatin1(n->keywords));
            } else {
                add(id, Section::Strokes, strokeGroup(id), strokeName(id), strokeKeywords(id));
                m_elements.last().english = strokeEnglish(id);
            }
        }
    }
    // Grafiken aus dem Datenpaket (SimpleGraphics.cpp); fehlt das Paket, keine. Bei gleich guten Treffern zuerst plastisch,
    // dann die Logos (vor den gezeichneten Marken von OpenMoji), gezeichnet, flach
    {
        const QList<graphics::Graphic>& all = graphics::all();
        m_elements.reserve(m_elements.size() + all.size());
        for (const graphics::Collection c : {graphics::Collection::FluentColor, graphics::Collection::SimpleIcons, graphics::Collection::OpenMoji,
                                             graphics::Collection::FluentFlat}) {
            QList<int> order;
            for (int i = 0; i < all.size(); ++i)
                if (all[i].collection == c)
                    order << i;
            // die wichtigsten zuerst (Stichwortdatei), Logos alphabetisch wie im Paket
            if (c != graphics::Collection::SimpleIcons)
                std::stable_sort(order.begin(), order.end(), [](int a, int b) { return graphics::rank(a) < graphics::rank(b); });
            for (int i : std::as_const(order)) {
                Element e;
                e.id = graphics::elementId(i);
                e.section = Section::Graphics;
                e.group = graphics::primarySet(i);
                e.name = graphics::displayName(i);
                e.graphic = i;
                m_elements << e;
            }
        }
    }
    // Symbole: die der Stichwortdatei zuerst, je Umriss und gefüllt
    {
        const QList<icons::Icon>& all = icons::all();
        QList<int> order(all.size());
        for (int i = 0; i < all.size(); ++i)
            order[i] = i;
        std::stable_sort(order.begin(), order.end(), [](int a, int b) { return icons::rank(a) < icons::rank(b); });
        for (int i : std::as_const(order)) {
            const icons::Icon& ic = all[i];
            for (const bool filled : {false, true}) {
                if (filled ? ic.filled.isEmpty() : (ic.stroke.isEmpty() && ic.fill.isEmpty()))
                    continue;
                Element e;
                e.id = QStringLiteral("icon-%1-%2").arg(filled ? QLatin1Char('f') : QLatin1Char('o')).arg(ic.name);
                e.section = Section::Icons;
                e.group = icons::categoryName(ic.category);
                e.name = icons::displayName(i);
                e.icon = i;
                e.filled = filled;
                m_elements << e;
            }
        }
    }
    // Abzeichen und Sticker
    for (const QString& id : stickerIds())
        add(id, Section::Stickers, QString(), stickerName(id), stickerKeywords(id));
    // Rahmen und Raster (Runde 3: Fotorahmen in Gruppen, dann die Raster nach Feldzahl)
    addLibrary(Section::Frames, library::frames());
    addLibrary(Section::Frames, library::grids());
    // Tabellen nach Zweck und die Galerie der Diagramme (SimpleTables.cpp, SimpleChartGallery.cpp)
    for (const tables::Info& t : tables::all()) {
        add(t.id, Section::Tables, t.group, t.name, t.keywords);
        m_elements.last().english = t.english;
    }
    for (const charts::Info& c : charts::all()) {
        add(c.id, Section::Charts, c.group, c.name, c.keywords);
        m_elements.last().english = c.english;
    }
    // Hintergründe: Farben (nach dem Dokument, setBackgroundColors), Verläufe, Muster; «Hintergrund entfernen» zuerst
    addNamed("bg-none", Section::Backgrounds, QString());
    const QString gradientGroup = SimpleSidebar::tr("Farbverläufe");
    add(QStringLiteral("bg-grad-doc0"), Section::Backgrounds, gradientGroup, SimpleSidebar::tr("Verlauf in der Hauptfarbe"),
        QStringLiteral("gradient document main colour"));
    add(QStringLiteral("bg-grad-doc1"), Section::Backgrounds, gradientGroup, SimpleSidebar::tr("Verlauf Haupt- und Zweitfarbe"),
        QStringLiteral("gradient document colours"));
    for (int i = 0; i < gradients().size(); ++i)
        add(QStringLiteral("bg-grad-%1").arg(i), Section::Backgrounds, gradientGroup, trs(gradients()[i].name),
            gradients()[i].kind == 3 ? QStringLiteral("radial gradient glow") : QStringLiteral("gradient"));
    const QString patternGroup = SimpleSidebar::tr("Muster");
    for (int i = 0; i < patternSpecs().size(); ++i)
        add(QStringLiteral("bg-pattern-%1").arg(i), Section::Backgrounds, patternGroup,
            patternSpecs()[i].way ? SimpleSidebar::tr("%1 %2").arg(patterns::twoColorName(patternSpecs()[i].index), trs(patternSpecs()[i].way))
                                  : patterns::twoColorName(patternSpecs()[i].index),
            QStringLiteral("pattern texture"));
    // Mockups (SimpleMockups.cpp): nur, wenn die Fotos da sind
    for (const mockups::Info& m : mockups::catalog()) {
        add(m.id, Section::Mockups, mockups::sectionName(m.section), m.name, m.keywords);
        m_elements.last().english = m.english;
    }
    // Mehr
    for (const char* id : {"table", "more-qr", "more-qrbill", "more-barcode"})
        addNamed(id, Section::More, QString());
    rebuildIndex();
    setBackgroundColors({});
}

void Catalog::rebuildIndex()
{
    m_index.clear();
    for (int i = 0; i < m_elements.size(); ++i)
        m_index.insert(m_elements[i].id, i);
    m_fields.clear();
}

const Element* Catalog::find(const QString& id) const
{
    const int i = indexOf(id);
    return i >= 0 ? &m_elements[i] : nullptr;
}

QList<int> Catalog::section(Section section) const
{
    QList<int> out;
    for (int i = 0; i < m_elements.size(); ++i)
        if (m_elements[i].section == section)
            out << i;
    return out;
}

bool Catalog::setBackgroundColors(const QList<Color>& documentColors)
{
    // Dokument- bzw. CI-Farben zuerst, dann angenehme Grundfarben (helle, mittlere, dunkle); höchstens 48
    static const QList<quint32> defaults{0xffffff, 0xf4f1ea, 0xfdf0e6, 0xe8f1fb, 0xe6f4ef, 0xfde8ec, 0xf1ecfa, 0xfff6d6,
                                         0x1f2937, 0x13474f, 0x7a2e3b, 0xd9b48f,
                                         0xf7f7f5, 0xeef2f5, 0xfaf3e3, 0xe9f5e1, 0xe0f4f7, 0xfbe4d8, 0xf6e1f0, 0xece6dc,
                                         0xf2c6a0, 0xa9c8b5, 0x9cc3e0, 0xe8b4bc, 0xc8b6e2, 0xf4d06f, 0x8fb8b2, 0xd98c6c,
                                         0x0f172a, 0x2d3a2e, 0x3b2f4a, 0x5a3e2b, 0x0b3c5d, 0x4a1c2b, 0x264653, 0x343a40};
    constexpr int kMaxColors = 48;
    QList<Color> colors;
    for (const Color& c : documentColors) {
        const Color opaque(c.r, c.g, c.b);
        if (!colors.contains(opaque))
            colors << opaque;
    }
    for (quint32 v : defaults)
        if (colors.size() < kMaxColors && !colors.contains(rgb(v)))
            colors << rgb(v);
    while (colors.size() > kMaxColors)
        colors.removeLast();
    if (colors == m_backgroundColors && !m_elements.isEmpty() && indexOf(QStringLiteral("bg-solid-") + colors.value(0).toHex().mid(1)) >= 0)
        return false;
    m_backgroundColors = colors;
    m_elements.erase(std::remove_if(m_elements.begin(), m_elements.end(), [](const Element& e) { return e.id.startsWith(QLatin1String("bg-solid-")); }),
                     m_elements.end());
    // nach «Hintergrund entfernen»
    int at = 0;
    for (int i = 0; i < m_elements.size(); ++i)
        if (m_elements[i].id == QLatin1String("bg-none"))
            at = i + 1;
    const QString group = SimpleSidebar::tr("Farben");
    QList<Element> solids;
    for (const Color& c : std::as_const(colors)) {
        Element e;
        e.id = QStringLiteral("bg-solid-") + c.toHex().mid(1).left(6);
        e.section = Section::Backgrounds;
        e.group = group;
        e.name = SimpleSidebar::tr("Farbe %1").arg(c.toHex().left(7).toUpper());
        e.keywords = QStringLiteral("colour color plain solid");
        solids << e;
    }
    for (int i = 0; i < solids.size(); ++i)
        m_elements.insert(at + i, solids[i]);
    rebuildIndex();
    return true;
}

void Catalog::ensureFields() const
{
    if (m_fields.size() == m_elements.size())
        return;
    m_fields.clear();
    m_fields.reserve(m_elements.size());
    QHash<QString, QString> categories; // vereinheitlichte Kategorie der Symbole, einmal je Kategorie
    QHash<QString, QString> sections;
    for (const Element& e : m_elements) {
        if (e.icon >= 0) {
            // Titel: Name in der Sprache der Oberfläche und der englische Name von Tabler
            const icons::Icon& ic = icons::all()[e.icon];
            QString title = e.name;
            const QString english = QString(ic.name).replace(QLatin1Char('-'), QLatin1Char(' '));
            if (title.compare(english, Qt::CaseInsensitive) != 0)
                title += QLatin1Char(' ') + english;
            auto it = categories.find(ic.category);
            if (it == categories.end())
                it = categories.insert(ic.category, templates::foldForSearch(sectionName(e.section) + QLatin1Char(' ') + icons::categoryKeywords(ic.category)));
            m_fields << templates::SearchFields{templates::foldForSearch(title), *it,
                                                templates::foldForSearch(icons::keywords(e.icon) + (e.filled ? QStringLiteral(" filled gefullt") : QStringLiteral(" outline")))};
            continue;
        }
        if (e.graphic >= 0) {
            // Grafiken: Name in der Sprache der Oberfläche und englisch, Themen und Kategorie, Stichwörter beider Sprachen
            QString title = e.name;
            if (const QString english = graphics::englishName(e.graphic); title.compare(english, Qt::CaseInsensitive) != 0)
                title += QLatin1Char(' ') + english;
            m_fields << templates::SearchFields{templates::foldForSearch(title),
                                                templates::foldForSearch(sectionName(e.section) + QLatin1Char(' ') + graphics::categoryWords(e.graphic)),
                                                templates::foldForSearch(graphics::keywords(e.graphic))};
            continue;
        }
        const QString key = e.group + QLatin1Char('|') + sectionName(e.section);
        auto it = sections.find(key);
        if (it == sections.end())
            it = sections.insert(key, templates::foldForSearch(e.group + QLatin1Char(' ') + sectionName(e.section)));
        m_fields << templates::SearchFields{templates::foldForSearch(e.english.isEmpty() ? e.name : e.name + QLatin1Char(' ') + e.english), *it,
                                            templates::foldForSearch(e.keywords)};
    }
}

int Catalog::score(int item, const QStringList& words) const
{
    ensureFields();
    if (item < 0 || item >= m_fields.size())
        return 0;
    return templates::matchScore(words, m_fields[item]);
}

QList<Catalog::Group> Catalog::search(const QString& query, std::optional<Section> within) const
{
    const QStringList words = templates::searchWords(query);
    QList<Group> groups;
    if (words.isEmpty())
        return groups;
    ensureFields();
    QList<QList<std::pair<int, int>>> hits(SectionCount);
    for (int i = 0; i < m_elements.size(); ++i) {
        const Element& e = m_elements[i];
        if (within && e.section != *within)
            continue;
        if (!within && e.id.startsWith(QLatin1String("hand-stroke-")))
            continue; // die handgezeichneten Linien stehen in der Suche über alles schon bei den Strichen
        if (e.section == Section::Backgrounds && e.id.startsWith(QLatin1String("bg-solid-")))
            continue; // Farben finden sich über die Übersicht, nicht über Namen wie «#F4F1EA»
        if (int s = templates::matchScore(words, m_fields[i]); s > 0) {
            // Genau der gesuchte Name (ein Wort des Titels) vor längeren Namen, die nur damit beginnen
            const QStringList titleWords = m_fields[i].title.split(QLatin1Char(' '), Qt::SkipEmptyParts);
            for (const QString& w : words)
                if (titleWords.contains(w))
                    s += 8;
            if (e.filled)
                s = std::max(1, s - 1); // bei Gleichstand der Umriss zuerst
            hits[int(e.section)].append({s, i});
        }
    }
    for (int s = 0; s < SectionCount; ++s) {
        QList<std::pair<int, int>>& list = hits[s];
        if (list.isEmpty())
            continue;
        std::stable_sort(list.begin(), list.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        Group g;
        g.section = Section(s);
        g.best = list.first().first;
        for (const auto& [score, item] : std::as_const(list))
            g.items << item;
        groups << g;
    }
    // Abschnitte mit dem besten Treffer zuerst (bei Gleichstand die Reihenfolge des Registers)
    std::stable_sort(groups.begin(), groups.end(), [](const Group& a, const Group& b) { return a.best > b.best; });
    return groups;
}

// --- Objekte ----------------------------------------------------------------------------------------------------------------

QStringList elementIds()
{
    return {QStringLiteral("rect"),  QStringLiteral("roundrect"), QStringLiteral("circle"), QStringLiteral("triangle"), QStringLiteral("star"),
            QStringLiteral("heart"), QStringLiteral("arrow"),     QStringLiteral("line"),   QStringLiteral("callout")};
}

QStringList frameIds()
{
    return {QStringLiteral("frame-circle"), QStringLiteral("frame-arch"), QStringLiteral("frame-rounded"), QStringLiteral("frame-polaroid")};
}

QString elementName(const QString& id)
{
    if (const Named* n = named(id))
        return trs(n->name, n->comment);
    if (id.startsWith(QLatin1String("perfect-"))) {
        const int kind = id.mid(8).toInt();
        return kind >= 0 && kind < perfect::count() ? perfect::info(kind).name : id;
    }
    if (const library::Item* item = library::find(id); item && !item->name.isEmpty())
        return item->name;
    if (id.startsWith(QLatin1String("sticker-")))
        return stickerName(id);
    if (id.startsWith(QLatin1String("stroke-")))
        return strokeName(id);
    if (id.startsWith(QLatin1String("hand-stroke-")))
        return strokeName(id.mid(5));
    if (id.startsWith(QLatin1String("gfx-"))) {
        const int i = graphics::indexOfId(id);
        return i >= 0 ? graphics::displayName(i) : id;
    }
    if (id.startsWith(mockups::prefix()))
        return mockups::name(id);
    if (id.startsWith(QLatin1String("icon-"))) {
        const int i = icons::indexOf(id.mid(7));
        return i >= 0 ? icons::displayName(i) : id;
    }
    if (id.startsWith(QLatin1String("bg-")))
        return SimpleSidebar::tr("Hintergrund");
    if (const tables::Info* t = tables::find(id))
        return t->name;
    if (const charts::Info* c = charts::find(id))
        return c->name;
    return id;
}

QStringList gridIds()
{
    QStringList out;
    for (const GridSpec& g : gridSpecs())
        out << QString::fromLatin1(g.id);
    for (const library::Item& g : library::grids())
        if (!out.contains(g.id))
            out << g.id;
    return out;
}

QList<QRectF> gridCells(const QString& id, const QRectF& area, double gap)
{
    for (const GridSpec& g : gridSpecs()) {
        if (id != QLatin1String(g.id))
            continue;
        const double cw = (area.width() - (g.cols - 1) * gap) / g.cols;
        const double ch = (area.height() - (g.rows - 1) * gap) / g.rows;
        QList<QRectF> out;
        for (const Cell& c : g.cells)
            out << QRectF(area.left() + c.col * (cw + gap), area.top() + c.row * (ch + gap), c.colSpan * cw + (c.colSpan - 1) * gap,
                          c.rowSpan * ch + (c.rowSpan - 1) * gap);
        return out;
    }
    return library::gridCells(id, area, gap);
}

QRectF marginArea(const Editor& editor)
{
    const QSizeF size = editor.currentPage().size();
    // Satzspiegel aus den Hilfslinien der Voreinstellung (Masterseite), wie CiEditor
    double left = 0, right = 0, top = 0, bottom = 0;
    for (const Guide& g : editor.document().masterPage().guides()) {
        if (!g.preset)
            continue;
        if (g.isVertical()) {
            const double x = g.anchor.x();
            if (x > 0 && x < size.width() / 2 && (left == 0 || x < left))
                left = x;
            if (x > size.width() / 2 && x < size.width() && (right == 0 || size.width() - x < right))
                right = size.width() - x;
        } else if (g.isHorizontal()) {
            const double y = g.anchor.y();
            if (y > 0 && y < size.height() / 2 && (top == 0 || y < top))
                top = y;
            if (y > size.height() / 2 && y < size.height() && (bottom == 0 || size.height() - y < bottom))
                bottom = size.height() - y;
        }
    }
    const double fallback = std::clamp(std::min(size.width(), size.height()) * 0.06, 3.0, 20.0);
    auto pick = [fallback](double v) { return v > 0 ? v : fallback; };
    QRectF area(pick(left), pick(top), size.width() - pick(left) - pick(right), size.height() - pick(top) - pick(bottom));
    if (area.width() < size.width() * 0.3 || area.height() < size.height() * 0.3)
        area = QRectF(fallback, fallback, size.width() - 2 * fallback, size.height() - 2 * fallback);
    return area;
}

double gridGap(const QRectF& area)
{
    return std::clamp(std::min(area.width(), area.height()) * 0.02, 1.5, 6.0);
}

QRectF backgroundArea(const Editor& editor)
{
    const double bleed = std::max(download::printBleed(), Options::instance().number(QStringLiteral("doc/page/bleed")));
    const QSizeF size = editor.currentPage().size();
    return QRectF(-bleed, -bleed, size.width() + 2 * bleed, size.height() + 2 * bleed);
}

int backgroundGradientCount()
{
    return int(gradients().size()) + kDocumentGradients;
}

int backgroundPatternCount()
{
    return int(patternSpecs().size());
}

std::optional<Fill> backgroundFill(const QString& id, const ElementColors& colors)
{
    if (id.startsWith(QLatin1String("bg-solid-"))) {
        if (const std::optional<Color> c = Color::fromHex(QLatin1Char('#') + id.mid(9)))
            return Fill::solid(*c);
        return std::nullopt;
    }
    auto linear = [](const Color& a, const Color& b, int kind) {
        Fill f = Fill::gradient(kind == 3 ? Fill::Type::Radial : Fill::Type::Linear, a, b);
        switch (kind) {
        case 0: f.start = QPointF(0.5, 0.0); f.end = QPointF(0.5, 1.0); break;
        case 1: f.start = QPointF(0.0, 0.0); f.end = QPointF(1.0, 1.0); break;
        case 2: f.start = QPointF(0.0, 0.5); f.end = QPointF(1.0, 0.5); break;
        default: f.start = QPointF(0.5, 0.45); f.end = QPointF(1.25, 0.45); break; // radial: bis in die Ecken
        }
        return f;
    };
    if (id == QLatin1String("bg-grad-doc0"))
        return linear(mix(colors.primary, Color(255, 255, 255), 0.55), colors.primary, 3);
    if (id == QLatin1String("bg-grad-doc1"))
        return linear(colors.primary, colors.second, 1);
    if (id.startsWith(QLatin1String("bg-grad-"))) {
        const int i = id.mid(8).toInt();
        if (i < 0 || i >= gradients().size())
            return std::nullopt;
        const GradientSpec& g = gradients()[i];
        return linear(rgb(g.from), rgb(g.to), g.kind);
    }
    if (id.startsWith(QLatin1String("bg-pattern-"))) {
        const int i = id.mid(11).toInt();
        if (i < 0 || i >= patternSpecs().size())
            return std::nullopt;
        PatternFill p;
        p.kind = PatternFill::Kind::TwoColor;
        p.index = patternSpecs()[i].index;
        // Zart: Hauptfarbe aufgehellt auf fast weissem Grund (Text darauf bleibt lesbar); Farbwelten fest
        const PatternSpec& spec = patternSpecs()[i];
        p.fg = spec.way ? rgb(spec.fg) : mix(colors.primary, Color(255, 255, 255), i % 3 == 2 ? 0.55 : 0.72);
        p.bg = spec.way ? rgb(spec.bg) : mix(colors.primary, Color(255, 255, 255), 0.95);
        p.tile = patternSpecs()[i].tile;
        return Fill::patternFill(p);
    }
    return std::nullopt;
}

QStringList chartIds()
{
    return charts::ids();
}

QString chartAction(const QString& id)
{
    // Jede Vorlage fügt über den Befehl ihrer Art ein (Säulen gruppiert: insertChartColumn …)
    return charts::actionName(id);
}

QStringList tableIds()
{
    return tables::ids();
}

std::unique_ptr<DrawObject> makeElement(const QString& id, const Editor& editor)
{
    const QSizeF page = editor.currentPage().size();
    return makeElement(id, editor, std::max(8.0, page.width() / 3.0), elementColors(editor));
}

std::unique_ptr<DrawObject> makeElement(const QString& id, const Editor& editor, double w, const ElementColors& colors)
{
    if (id.startsWith(QLatin1String("frame-"))) {
        if (std::unique_ptr<DrawObject> frame = library::makeFrame(id, w, colors))
            return frame;
        return frameOf(id, w, colors);
    }
    if (id.startsWith(QLatin1String("shape-")))
        return library::makeShape(id, w, colors);
    if (id.startsWith(QLatin1String("grid-")))
        return gridOf(id, editor);
    if (id == QLatin1String("table") || id == QLatin1String("more-table"))
        return std::make_unique<TableObject>(QSizeF(w * 1.2, w * 0.6), 3, 3); // 3 × 3 in der Mitte, Breite wie die Formen
    if (id.startsWith(QLatin1String("table-")))
        return tables::make(id, editor, w, colors);
    if (id.startsWith(QLatin1String("sticker-")))
        return makeSticker(id, w, colors);
    if (id.startsWith(QLatin1String("stroke-")))
        return makeStroke(id, w, colors);
    if (id.startsWith(QLatin1String("hand-stroke-")))
        return makeStroke(id.mid(5), w, colors);
    if (id.startsWith(QLatin1String("gfx-"))) {
        // Grafik mit ihren eigenen Farben; Logos etwas kleiner (wie die Symbole)
        const int i = graphics::indexOfId(id);
        if (i < 0)
            return {};
        return graphics::make(i, w * (graphics::all()[i].collection == graphics::Collection::SimpleIcons ? 0.6 : 0.75));
    }
    if (id.startsWith(QLatin1String("icon-")) && id.size() > 7) {
        const int i = icons::indexOf(id.mid(7));
        if (i < 0)
            return {};
        return icons::make(i, id.at(5) == QLatin1Char('f'), w * 0.6, colors.ci ? colors.primary : colors.text);
    }
    if (id.startsWith(QLatin1String("bg-"))) {
        const std::optional<Fill> fill = backgroundFill(id, colors);
        if (!fill)
            return {};
        const QRectF area = backgroundArea(editor);
        auto r = std::make_unique<RectangleObject>(area.size());
        r->setTransform(QTransform::fromTranslate(area.left(), area.top()));
        Style s;
        s.fill = *fill;
        s.stroke.reset();
        r->setStyle(s);
        r->setName(elementName(id) == SimpleSidebar::tr("Hintergrund") ? SimpleSidebar::tr("Hintergrund") : elementName(id));
        return r;
    }
    if (id.startsWith(QLatin1String("line"))) {
        if (std::unique_ptr<DrawObject> line = library::makeLine(id, w, colors))
            return line;
        return lineOf(id, w, colors);
    }
    if (id.startsWith(QLatin1String("brush-")))
        return brushOf(id, w, colors);
    if (id == QLatin1String("spiral")) {
        Options& o = Options::instance();
        std::unique_ptr<DrawObject> spiral = RectangleTool::makeSpiral(QRectF(0, 0, w, w), std::max(2, o.integer(QStringLiteral("ws/tools/spiral/revolutions"))),
                                                                      o.flag(QStringLiteral("ws/tools/spiral/logarithmic")),
                                                                      o.integer(QStringLiteral("ws/tools/spiral/expansion")));
        if (!spiral)
            return {};
        Style st;
        st.fill = Fill::none();
        st.stroke = colors.primary;
        st.strokeWidth = lineWidth(w);
        st.cap = Style::Cap::Round;
        spiral->setStyle(st);
        spiral->setName(elementName(id));
        return spiral;
    }
    std::unique_ptr<DrawObject> o = shapeOf(id, w, editor);
    if (!o)
        return {};
    Style style;
    style.fill = Fill::solid(colors.primary);
    style.stroke.reset();
    o->setStyle(style);
    if (id != QLatin1String("rect") && id != QLatin1String("circle"))
        o->setName(elementName(id));
    return o;
}

} // namespace vek::simple
