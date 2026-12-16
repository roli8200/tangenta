// «Einfach» › Elemente, Runde 3 (ROKA 15.12.2026): Fotorahmen und Raster in der Menge eines Gestaltungsprogramms.
// Jeder Rahmen ist ein leerer SuperClip (Etappe B1: ein Foto darauf ziehen füllt ihn), bei Geräten, Papier, Retro und
// Farbklecksen in einer Gruppe mit dem gezeichneten Rand. Alles ist eigens berechnet: Geräte (Handy, Tablet, Laptop,
// Bildschirm, Uhr), Papier mit gerissenen Kanten und Klebeband, Ornamente, Buchstaben und Ziffern aus einer eigenen
// fetten geometrischen Schrift (Mittellinien, kräftig nachgezogen; unabhängig von den installierten Schriften).
// Raster entstehen aus einer kurzen Beschreibung (SimpleLibrary.h, layoutCells).
#include "SimpleLibrary.h"

#include "CurveObject.h"
#include "EllipseObject.h"
#include "GroupObject.h"
#include "PathOps.h"
#include "RectangleObject.h"
#include "SimpleGeometry.h"
#include "SimpleSidebar.h"
#include "SuperClipObject.h"

#include <QHash>
#include <QPainterPathStroker>

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>

namespace vek::simple::library {

namespace {

using namespace geo;
using FrameMaker = std::function<std::unique_ptr<DrawObject>(double, const ElementColors&)>;

Color mixColor(const Color& a, const Color& b, double t)
{
    auto m = [t](int x, int y) { return std::uint8_t(std::clamp(int(std::lround(x + (y - x) * t)), 0, 255)); };
    return Color(m(a.r, b.r), m(a.g, b.g), m(a.b, b.b));
}

const Color kDevice(0x1d, 0x20, 0x26);  // Gehäuse
const Color kSilver(0xc8, 0xcd, 0xd5);  // Fuss, Unterteil
const Color kSilverDark(0x9b, 0xa2, 0xad);
const Color kPaper(0xff, 0xff, 0xff);
const Color kPaperLine(0xd3, 0xd8, 0xdf);

Style solid(const Color& c)
{
    Style s;
    s.fill = Fill::solid(c);
    s.stroke.reset();
    return s;
}

Style paperStyle()
{
    Style s;
    s.fill = Fill::solid(kPaper);
    s.stroke = kPaperLine;
    s.strokeWidth = 0.2;
    return s;
}

// Fertiges Teil mit Stil und Name
std::unique_ptr<DrawObject> part(std::unique_ptr<DrawObject> o, const Style& style, const QString& name)
{
    if (!o)
        return {};
    o->setStyle(style);
    o->setName(name);
    return o;
}

std::unique_ptr<DrawObject> pathPart(const QPainterPath& p, const Style& style, const QString& name, bool smooth = false)
{
    std::unique_ptr<CurveObject> c;
    if (smooth) {
        const QRectF b = p.boundingRect();
        const double size = std::max(b.width(), b.height());
        QList<SubPath> parts;
        parts = fitSmooth(withoutCrumbs(p, size * size * 2e-5), size * 0.0012);
        if (!parts.isEmpty())
            c = std::make_unique<CurveObject>(parts);
    }
    if (!c)
        c = CurveObject::fromPath(p);
    return part(std::move(c), style, name);
}

std::unique_ptr<RectangleObject> box(double x, double y, double w, double h, double r = 0)
{
    auto rect = std::make_unique<RectangleObject>(QSizeF(w, h));
    rect->setCornersLinked(true);
    for (RectangleObject::Corner c : {RectangleObject::TopLeft, RectangleObject::TopRight, RectangleObject::BottomRight, RectangleObject::BottomLeft})
        rect->setCornerRadius(c, r);
    rect->setTransform(QTransform::fromTranslate(x, y));
    return rect;
}

std::unique_ptr<EllipseObject> oval(double x, double y, double w, double h)
{
    auto e = std::make_unique<EllipseObject>(QSizeF(w, h));
    e->setTransform(QTransform::fromTranslate(x, y));
    return e;
}

// Leerer SuperClip mit der Form shape als Rahmen (wie Etappe B1)
std::unique_ptr<SuperClipObject> photo(std::unique_ptr<DrawObject> shape, const QString& name = QString())
{
    shape->setStyle(solid(Color(0xdc, 0xe0, 0xe6)));
    shape->setName(SimpleSidebar::tr("Rahmen"));
    auto clip = std::make_unique<SuperClipObject>();
    clip->setName(name.isEmpty() ? SimpleSidebar::tr("Fotorahmen") : name);
    attachDetachedChild(*clip, std::move(shape));
    return clip;
}

std::unique_ptr<SuperClipObject> photoPath(const QPainterPath& p, const QString& name = QString(), bool smooth = false)
{
    return photo(pathPart(p, Style(), QString(), smooth), name);
}

class Builder {
public:
    explicit Builder(const QString& name) : m_group(std::make_unique<GroupObject>()) { m_group->setName(name); }
    Builder& add(std::unique_ptr<DrawObject> o)
    {
        if (o)
            attachDetachedChild(*m_group, std::move(o));
        return *this;
    }
    Builder& accent(const Color& c)
    {
        m_group->setAccent(c);
        return *this;
    }
    std::unique_ptr<DrawObject> done() { return std::move(m_group); }

private:
    std::unique_ptr<GroupObject> m_group;
};

QPainterPath scaledTo(const QPainterPath& p, double k, double dx = 0, double dy = 0)
{
    QTransform t;
    t.translate(dx, dy);
    t.scale(k, k);
    return t.map(p);
}

// --- Schrift: Buchstaben und Ziffern -----------------------------------------------------------------------------------

constexpr double kCap = 10.0;  // Versalhöhe
constexpr double kStem = 2.25; // Strichstärke
constexpr double kH = kStem / 2;

class GlyphPen {
public:
    QList<QPainterPath> parts;
    void stroke(const QPainterPath& p, Qt::PenCapStyle cap)
    {
        QPainterPathStroker s;
        s.setWidth(kStem);
        s.setCapStyle(cap);
        s.setJoinStyle(Qt::MiterJoin);
        s.setMiterLimit(6.0);
        parts << s.createStroke(p);
    }
    void line(double x1, double y1, double x2, double y2, Qt::PenCapStyle cap = Qt::SquareCap)
    {
        QPainterPath p;
        p.moveTo(x1, y1);
        p.lineTo(x2, y2);
        stroke(p, cap);
    }
    void poly(const QList<QPointF>& pts, Qt::PenCapStyle cap = Qt::FlatCap)
    {
        QPainterPath p;
        p.moveTo(pts.first());
        for (int i = 1; i < pts.size(); ++i)
            p.lineTo(pts[i]);
        stroke(p, cap);
    }
    // Bogen: Winkel wie in der Mathematik (0° rechts, gegen den Uhrzeigersinn), von a0 nach a1
    static QList<QPointF> arc(double cx, double cy, double rx, double ry, double a0, double a1)
    {
        QList<QPointF> pts;
        const int n = std::max(8, int(std::abs(a1 - a0) / 4));
        for (int i = 0; i <= n; ++i) {
            const double a = rad(a0 + (a1 - a0) * i / n);
            pts << QPointF(cx + rx * std::cos(a), cy - ry * std::sin(a));
        }
        return pts;
    }
    void ring(double cx, double cy, double rx, double ry)
    {
        QPainterPath p;
        p.addEllipse(QPointF(cx, cy), rx, ry);
        stroke(p, Qt::FlatCap);
    }
};

// Umriss eines Zeichens in Versalhöhe 10; width = Breite des Zeichens
QPainterPath glyph10(QChar c, double& width)
{
    GlyphPen g;
    const double h = kH, H = kCap;
    using P = QList<QPointF>;
    auto arc = GlyphPen::arc;
    switch (c.toUpper().unicode()) {
    case 'A': {
        width = 9.2;
        g.line(0.95, 10.7, 4.6, -0.5, Qt::FlatCap);
        g.line(8.25, 10.7, 4.6, -0.5, Qt::FlatCap);
        g.line(2.4, 7.0, 6.8, 7.0, Qt::FlatCap);
        break;
    }
    case 'B': {
        width = 7.8;
        g.line(h, h, h, H - h);
        g.poly(P{{h, h}, {4.2, h}} + arc(4.2, (h + 4.8) / 2, (4.8 - h) / 2, (4.8 - h) / 2, 90, -90) + P{{h, 4.8}}, Qt::SquareCap);
        g.poly(P{{h, 4.8}, {4.4, 4.8}} + arc(4.4, (4.8 + H - h) / 2, (H - h - 4.8) / 2, (H - h - 4.8) / 2, 90, -90) + P{{h, H - h}}, Qt::SquareCap);
        break;
    }
    case 'C':
        width = 8.3;
        g.poly(arc(4.55, 5, 4.55 - h, 5 - h, 48, 312));
        break;
    case 'D':
        width = 8.4;
        g.line(h, h, h, H - h);
        g.poly(P{{h, h}, {3.7, h}} + arc(3.7, 5, 8.4 - h - 3.7, 5 - h, 90, -90) + P{{h, H - h}}, Qt::SquareCap);
        break;
    case 'E':
        width = 6.8;
        g.line(h, h, h, H - h);
        g.line(h, h, 6.8 - h, h);
        g.line(h, 5, 6.0 - h, 5);
        g.line(h, H - h, 6.8 - h, H - h);
        break;
    case 'F':
        width = 6.6;
        g.line(h, h, h, H - h);
        g.line(h, h, 6.6 - h, h);
        g.line(h, 5.2, 5.8 - h, 5.2);
        break;
    case 'G':
        width = 8.9;
        g.poly(arc(4.65, 5, 4.65 - h, 5 - h, 46, 360) + P{{4.9, 5.0}}, Qt::FlatCap);
        break;
    case 'H':
        width = 8.4;
        g.line(h, h, h, H - h);
        g.line(8.4 - h, h, 8.4 - h, H - h);
        g.line(h, 5, 8.4 - h, 5);
        break;
    case 'I':
        width = kStem;
        g.line(h, h, h, H - h);
        break;
    case 'J':
        width = 6.6;
        g.poly(P{{6.6 - h, -0.5}, {6.6 - h, 6.3}} + arc(3.3, 6.3, 3.3 - h, H - h - 6.3, 0, -155));
        break;
    case 'K':
        width = 8.2;
        g.line(h, h, h, H - h);
        g.line(1.2, 7.5, 8.6, -0.7, Qt::FlatCap);
        g.line(3.3, 4.9, 8.7, 10.8, Qt::FlatCap);
        break;
    case 'L':
        width = 6.3;
        g.line(h, h, h, H - h);
        g.line(h, H - h, 6.3 - h, H - h);
        break;
    case 'M':
        width = 10.8;
        g.line(h, -0.7, h, 10.7, Qt::FlatCap);
        g.line(10.8 - h, -0.7, 10.8 - h, 10.7, Qt::FlatCap);
        g.poly(P{{h + 0.2, -0.6}, {5.4, 6.9}, {10.6 - h, -0.6}});
        break;
    case 'N':
        width = 8.6;
        g.poly(P{{h, 10.7}, {h, -0.5}, {8.6 - h, 10.5}, {8.6 - h, -0.7}});
        break;
    case 'O':
        width = 9.8;
        g.ring(4.9, 5, 4.9 - h, 5 - h);
        break;
    case 'P':
        width = 7.6;
        g.line(h, h, h, H - h);
        g.poly(P{{h, h}, {4.1, h}} + arc(4.1, h + 2.3, 2.25, 2.3, 90, -90) + P{{h, h + 4.6}}, Qt::SquareCap);
        break;
    case 'Q':
        width = 9.8;
        g.ring(4.9, 5, 4.9 - h, 5 - h);
        g.line(5.0, 5.8, 10.2, 11.0, Qt::FlatCap);
        break;
    case 'R':
        width = 8.0;
        g.line(h, h, h, H - h);
        g.poly(P{{h, h}, {4.1, h}} + arc(4.1, h + 2.3, 2.25, 2.3, 90, -90) + P{{h, h + 4.6}}, Qt::SquareCap);
        g.line(3.6, h + 4.6, 8.1, 10.8, Qt::FlatCap);
        break;
    case 'S':
        width = 7.4;
        {
            const double ry = (H - 2 * h) / 4;
            g.poly(arc(3.7, h + ry, 3.7 - h, ry, 28, 270) + arc(3.7, H - h - ry, 3.7 - h, ry, 90, -152));
        }
        break;
    case 'T':
        width = 8.0;
        g.line(h, h, 8.0 - h, h);
        g.line(4.0, h, 4.0, H - h);
        break;
    case 'U':
        width = 8.4;
        g.poly(P{{h, -0.5}, {h, 5.7}} + arc(4.2, 5.7, 4.2 - h, H - h - 5.7, 180, 360) + P{{8.4 - h, -0.5}});
        break;
    case 'V':
        width = 9.0;
        g.poly(P{{0.85, -0.7}, {4.5, 9.0}, {8.15, -0.7}});
        break;
    case 'W':
        width = 13.0;
        g.poly(P{{0.75, -0.7}, {3.55, 9.1}, {6.5, 0.9}, {9.45, 9.1}, {12.25, -0.7}});
        break;
    case 'X':
        width = 8.8;
        g.line(0.8, -0.7, 8.0, 10.7, Qt::FlatCap);
        g.line(8.0, -0.7, 0.8, 10.7, Qt::FlatCap);
        break;
    case 'Y':
        width = 9.0;
        g.poly(P{{0.8, -0.7}, {4.5, 5.5}, {8.2, -0.7}});
        g.line(4.5, 5.0, 4.5, 10.7, Qt::FlatCap);
        break;
    case 'Z':
        width = 7.6;
        g.line(h, h, 7.6 - h, h);
        g.line(h, H - h, 7.6 - h, H - h);
        g.line(6.55, 1.0, 1.05, 9.0, Qt::FlatCap);
        break;
    case '0':
        width = 7.8;
        g.ring(3.9, 5, 3.9 - h, 5 - h);
        break;
    case '1':
        width = 5.4;
        g.line(3.9, -0.5, 3.9, 10.7, Qt::FlatCap);
        g.line(3.9, 1.3, 0.8, 3.4, Qt::FlatCap);
        break;
    case '2':
        width = 7.4;
        g.poly(arc(3.7, h + 2.15, 3.7 - h, 2.15, 162, -38) + P{{h + 0.25, H - h}});
        g.line(h, H - h, 7.4 - h, H - h);
        break;
    case '3':
        width = 7.2;
        {
            const double m = 4.75;
            g.poly(arc(3.5, (h + m) / 2, 3.5 - h - 0.15, (m - h) / 2, 152, -90) + P{{2.1, m}});
            g.poly(P{{2.1, m}, {3.5, m}} + arc(3.5, (m + H - h) / 2, 3.7 - h, (H - h - m) / 2, 90, -155));
        }
        break;
    case '4':
        width = 8.0;
        g.line(5.6, -0.5, 5.6, 10.7, Qt::FlatCap);
        g.poly(P{{5.6, -0.4}, {0.55, 7.2}, {8.0 - h, 7.2}}, Qt::SquareCap);
        break;
    case '5':
        width = 7.4;
        {
            const double cx = 3.75, ry = 2.2, cy = H - h - ry, rx = cx - h;
            const QPointF start(cx + rx * std::cos(rad(150)), cy - ry * std::sin(rad(150)));
            g.line(start.x() + 0.1, h, 7.4 - h, h);
            g.line(start.x() + 0.1, h, start.x(), start.y(), Qt::RoundCap);
            g.poly(arc(cx, cy, rx, ry, 150, -152));
        }
        break;
    case '6':
        width = 7.6;
        g.ring(3.8, 6.55, 3.8 - h, H - h - 6.55);
        g.poly(arc(3.8, 6.55, 3.8 - h, 6.55 - h, 180, 62));
        break;
    case '7':
        width = 7.4;
        g.line(h, h, 7.4 - h, h);
        g.line(6.3, 1.0, 2.5, 10.8, Qt::FlatCap);
        break;
    case '8':
        width = 7.6;
        g.ring(3.8, h + 1.7, 2.1, 1.7);
        g.ring(3.8, 6.75, 3.8 - h, H - h - 6.75);
        break;
    case '9': {
        double w6 = 0;
        const QPainterPath six = glyph10(QLatin1Char('6'), w6);
        width = w6;
        QTransform t;
        t.translate(w6, kCap);
        t.rotate(180);
        return t.map(six);
    }
    default: return {};
    }
    const QPainterPath u = unite(g.parts);
    QPainterPath clip;
    clip.addRect(QRectF(0, 0, width, kCap));
    return withoutCrumbs(pathops::intersected(u, clip), 0.02);
}

// --- Gerissene Kanten -------------------------------------------------------------------------------------------------

// Rechteck mit gerissenen Kanten (Reihenfolge oben, rechts, unten, links), Zacken bis amp tief nach innen
QPainterPath torn(const QRectF& r, quint32 seed, std::array<bool, 4> edges, double amp)
{
    Rng rng(seed);
    QPolygonF p;
    const QPointF corners[] = {r.topLeft(), r.topRight(), r.bottomRight(), r.bottomLeft()};
    const QPointF inward[] = {{0, 1}, {-1, 0}, {0, -1}, {1, 0}};
    for (int e = 0; e < 4; ++e) {
        const QPointF a = corners[e], b = corners[(e + 1) % 4];
        p << a;
        if (!edges[e])
            continue;
        const double len = vlen(b - a);
        const int n = std::max(6, int(len / (amp * 0.9)));
        for (int i = 1; i < n; ++i) {
            const double t = (i + rng.range(-0.3, 0.3)) / n;
            const double depth = amp * (0.15 + 0.85 * rng.next()) * (i % 2 ? 1.0 : 0.35);
            p << a + (b - a) * t + inward[e] * depth;
        }
    }
    return poly(p);
}

// Rechteck mit Halbkreisen entlang der Kanten: nach aussen (Büttenrand) oder nach innen (Zähnung der Briefmarke);
// nx, ny Halbkreise je waagrechte bzw. senkrechte Kante, radius ihr Halbmesser
QPainterPath edgePath(const QRectF& r, int nx, int ny, double radius, bool inward)
{
    QPainterPath p;
    p.moveTo(r.topLeft());
    const double sx = r.width() / nx, sy = r.height() / ny, sweep = inward ? 180.0 : -180.0;
    auto bump = [&](const QPointF& c, double start) { p.arcTo(QRectF(c.x() - radius, c.y() - radius, 2 * radius, 2 * radius), start, sweep); };
    for (int i = 0; i < nx; ++i)
        bump(QPointF(r.left() + sx * (i + 0.5), r.top()), 180);
    p.lineTo(r.topRight());
    for (int i = 0; i < ny; ++i)
        bump(QPointF(r.right(), r.top() + sy * (i + 0.5)), 90);
    p.lineTo(r.bottomRight());
    for (int i = 0; i < nx; ++i)
        bump(QPointF(r.right() - sx * (i + 0.5), r.bottom()), 0);
    p.lineTo(r.bottomLeft());
    for (int i = 0; i < ny; ++i)
        bump(QPointF(r.left(), r.bottom() - sy * (i + 0.5)), 270);
    p.closeSubpath();
    return p;
}

// --- Rahmen -----------------------------------------------------------------------------------------------------------

struct FrameDef {
    Item item;
    FrameMaker make; // leer: Rahmen von Etappe B1
};

struct FrameLibrary {
    QList<FrameDef> defs;
    QHash<QString, int> index;
    QList<Item> items;
    void add(const QString& id, const QString& group, const QString& name, const char* english, const char* keywords, FrameMaker make)
    {
        if (index.contains(id))
            return;
        index.insert(id, int(defs.size()));
        defs.append(FrameDef{Item{id, group, name, QString::fromLatin1(english), QString::fromLatin1(keywords)}, std::move(make)});
    }
    void old(const char* id, const QString& group)
    {
        index.insert(QString::fromLatin1(id), int(defs.size()));
        defs.append(FrameDef{Item{QString::fromLatin1(id), group, {}, {}, {}}, {}});
    }
};

// Rahmen in einer Form der Formenbibliothek
FrameMaker fromShape(const QString& shapeId)
{
    return [shapeId](double w, const ElementColors& colors) -> std::unique_ptr<DrawObject> {
        std::unique_ptr<DrawObject> shape = makeShape(shapeId, w, colors);
        if (!shape)
            return {};
        return photo(std::move(shape));
    };
}

void addSimpleFrames(FrameLibrary& lib)
{
    const QString g = SimpleSidebar::tr("Einfache Formen");
    for (const char* id : {"frame-circle", "frame-square", "frame-rounded", "frame-oval", "frame-arch", "frame-hexagon", "frame-star", "frame-heart",
                           "frame-ring", "frame-blob"})
        lib.old(id, g);
    const char* kw = "photo frame picture";
    struct S {
        const char* id;
        const char* shape;
        QString name;
        const char* english;
    };
    const S list[] = {
        {"frame-triangle", "shape-poly-round-3", SimpleSidebar::tr("Fotorahmen Dreieck"), "triangle"},
        {"frame-diamond", "shape-poly-round-4", SimpleSidebar::tr("Fotorahmen Raute"), "diamond"},
        {"frame-pentagon", "shape-poly-round-5", SimpleSidebar::tr("Fotorahmen Fünfeck"), "pentagon"},
        {"frame-octagon", "shape-poly-8", SimpleSidebar::tr("Fotorahmen Achteck"), "octagon"},
        {"frame-pill", "shape-pill", SimpleSidebar::tr("Fotorahmen Kapsel"), "pill capsule"},
        {"frame-semicircle", "shape-semicircle", SimpleSidebar::tr("Fotorahmen Halbkreis"), "semicircle"},
        {"frame-quarter", "shape-quarter", SimpleSidebar::tr("Fotorahmen Viertelkreis"), "quarter circle"},
        {"frame-drop", "shape-drop", SimpleSidebar::tr("Fotorahmen Tropfen"), "drop"},
        {"frame-cloud", "shape-cloud-1", SimpleSidebar::tr("Fotorahmen Wolke"), "cloud"},
        {"frame-bubble", "shape-bubble-round", SimpleSidebar::tr("Fotorahmen Sprechblase"), "speech bubble"},
        {"frame-burst", "shape-burst-1", SimpleSidebar::tr("Fotorahmen Explosion"), "burst"},
        {"frame-seal", "shape-seal-16", SimpleSidebar::tr("Fotorahmen Siegel"), "seal badge"},
        {"frame-sparkle", "shape-sparkle", SimpleSidebar::tr("Fotorahmen Funkeln"), "sparkle"},
        {"frame-arrow", "shape-arrow-pentagon", SimpleSidebar::tr("Fotorahmen Pfeil"), "arrow"},
        {"frame-shield", "shape-shield", SimpleSidebar::tr("Fotorahmen Wappen"), "shield"},
        {"frame-ticket", "shape-ticket", SimpleSidebar::tr("Fotorahmen Ticket"), "ticket"},
        {"frame-chamfer", "shape-chamfer", SimpleSidebar::tr("Fotorahmen mit Fasen"), "chamfered"},
        {"frame-plus", "shape-plus-round", SimpleSidebar::tr("Fotorahmen Plus"), "plus cross"},
        {"frame-leaf", "shape-leaf", SimpleSidebar::tr("Fotorahmen Blatt"), "leaf"},
    };
    for (const S& s : list)
        lib.add(QString::fromLatin1(s.id), g, s.name, s.english, kw, fromShape(QString::fromLatin1(s.shape)));
}

// Weisser Rand um ein Foto (Abzug)
std::unique_ptr<DrawObject> printed(double x, double y, double w, double h, double border, const QString& name)
{
    return Builder(name)
        .add(part(box(x, y, w, h), paperStyle(), SimpleSidebar::tr("Papier")))
        .add(photo(box(x + border, y + border, w - 2 * border, h - 2 * border)))
        .done();
}

void addFilmFrames(FrameLibrary& lib)
{
    const QString g = SimpleSidebar::tr("Film und Foto");
    lib.old("frame-polaroid", g);
    lib.old("frame-polaroid-tilt", g);
    lib.old("frame-film", g);
    const char* kw = "photo frame picture film camera";
    auto filmBand = [](Builder& b, double w, double h, bool vertical, int frames) {
        const Style dark = solid(Color(0x1f, 0x23, 0x2b));
        const Style hole = solid(Color(255, 255, 255));
        b.add(part(box(0, 0, w, h), dark, SimpleSidebar::tr("Filmstreifen")));
        const double len = vertical ? h : w, side = vertical ? w : h;
        const double margin = side * 0.2, holeSize = side * 0.085;
        const int holes = std::max(4, int(len / (holeSize * 2.4)));
        for (int row = 0; row < 2; ++row)
            for (int i = 0; i < holes; ++i) {
                const double along = (len / holes) * (i + 0.5) - holeSize * 0.65;
                const double across = row == 0 ? (margin - holeSize) / 2.0 : side - (margin + holeSize) / 2.0;
                b.add(part(vertical ? box(across, along, holeSize, holeSize * 1.3, holeSize * 0.25) : box(along, across, holeSize * 1.3, holeSize, holeSize * 0.25),
                           hole, SimpleSidebar::tr("Loch")));
            }
        const double gap = len * 0.025, fl = (len - (frames + 1) * gap) / frames;
        for (int i = 0; i < frames; ++i) {
            auto f = vertical ? box(margin, gap + i * (fl + gap), side - 2 * margin, fl) : box(gap + i * (fl + gap), margin, fl, side - 2 * margin);
            b.add(photo(std::move(f), SimpleSidebar::tr("Foto %1").arg(i + 1)));
        }
    };
    lib.add(QStringLiteral("frame-film-vertical"), g, SimpleSidebar::tr("Filmstreifen hoch"), "vertical film strip", kw,
            [filmBand](double w, const ElementColors&) {
                Builder b(SimpleSidebar::tr("Filmstreifen hoch"));
                filmBand(b, w * 0.42, w, true, 3);
                return b.done();
            });
    lib.add(QStringLiteral("frame-film-single"), g, SimpleSidebar::tr("Negativ"), "film negative frame", kw, [filmBand](double w, const ElementColors&) {
        Builder b(SimpleSidebar::tr("Negativ"));
        filmBand(b, w, w * 0.62, false, 1);
        return b.done();
    });
    lib.add(QStringLiteral("frame-slide"), g, SimpleSidebar::tr("Dia"), "slide mount", "35mm diapositive", [](double w, const ElementColors&) {
        return Builder(SimpleSidebar::tr("Dia"))
            .add(part(box(0, 0, w, w, w * 0.06), solid(Color(0xf1, 0xf2, 0xf4)), SimpleSidebar::tr("Rahmen")))
            .add(part(box(w * 0.03, w * 0.03, w * 0.94, w * 0.94, w * 0.045), solid(Color(0xe3, 0xe6, 0xea)), SimpleSidebar::tr("Rahmen")))
            .add(photo(box(w * 0.16, w * 0.24, w * 0.68, w * 0.52, w * 0.035)))
            .done();
    });
    lib.add(QStringLiteral("frame-photobooth"), g, SimpleSidebar::tr("Fotostreifen"), "photo booth strip", kw, [](double w, const ElementColors&) {
        Builder b(SimpleSidebar::tr("Fotostreifen"));
        const double sw = w * 0.36, m = sw * 0.08, ph = (w - 5 * m) / 4;
        b.add(part(box(0, 0, sw, w), paperStyle(), SimpleSidebar::tr("Papier")));
        for (int i = 0; i < 4; ++i)
            b.add(photo(box(m, m + i * (ph + m), sw - 2 * m, ph), SimpleSidebar::tr("Foto %1").arg(i + 1)));
        return b.done();
    });
    lib.add(QStringLiteral("frame-photo-border"), g, SimpleSidebar::tr("Abzug mit weissem Rand"), "photo print white border", kw,
            [](double w, const ElementColors&) { return printed(0, 0, w, w * 0.76, w * 0.045, SimpleSidebar::tr("Abzug mit weissem Rand")); });
    lib.add(QStringLiteral("frame-photo-corners"), g, SimpleSidebar::tr("Foto mit Fotoecken"), "photo corners album", kw,
            [](double w, const ElementColors& c) {
                const double h = w * 0.76, k = w * 0.12;
                Builder b(SimpleSidebar::tr("Foto mit Fotoecken"));
                b.add(photo(box(0, 0, w, h)));
                const Style corner = solid(mixColor(c.dark, Color(0, 0, 0), 0.2));
                b.add(pathPart(poly({{0, 0}, {k, 0}, {0, k}}), corner, SimpleSidebar::tr("Fotoecke")));
                b.add(pathPart(poly({{w, 0}, {w, k}, {w - k, 0}}), corner, SimpleSidebar::tr("Fotoecke")));
                b.add(pathPart(poly({{w, h}, {w - k, h}, {w, h - k}}), corner, SimpleSidebar::tr("Fotoecke")));
                b.add(pathPart(poly({{0, h}, {0, h - k}, {k, h}}), corner, SimpleSidebar::tr("Fotoecke")));
                return b.done();
            });
    lib.add(QStringLiteral("frame-stamp"), g, SimpleSidebar::tr("Briefmarke"), "postage stamp", "perforated mail", [](double w, const ElementColors&) {
        const double h = w * 1.18;
        const int nx = 11, ny = int(std::round(nx * h / w));
        const QPainterPath paper = edgePath(QRectF(0, 0, w, h), nx, ny, w / nx * 0.3, true);
        return Builder(SimpleSidebar::tr("Briefmarke"))
            .add(pathPart(paper, paperStyle(), SimpleSidebar::tr("Papier")))
            .add(photo(box(w * 0.1, w * 0.1, w * 0.8, h - w * 0.2)))
            .done();
    });
    lib.add(QStringLiteral("frame-polaroid-wide"), g, SimpleSidebar::tr("Sofortbild quer"), "instant photo wide landscape", kw,
            [](double w, const ElementColors&) {
                const double h = w * 0.8;
                return Builder(SimpleSidebar::tr("Sofortbild quer"))
                    .add(part(box(0, 0, w, h), paperStyle(), SimpleSidebar::tr("Papier")))
                    .add(photo(box(w * 0.05, w * 0.05, w * 0.9, h - w * 0.2)))
                    .done();
            });
    lib.add(QStringLiteral("frame-polaroid-stack"), g, SimpleSidebar::tr("Sofortbilder gestapelt"), "stacked instant photos", kw,
            [](double w, const ElementColors&) {
                const double pw = w * 0.78, ph = pw * 1.18;
                auto card = [&](double angle, double dx, double dy, bool withPhoto) {
                    Builder b(SimpleSidebar::tr("Sofortbild"));
                    b.add(part(box(0, 0, pw, ph), paperStyle(), SimpleSidebar::tr("Papier")));
                    if (withPhoto)
                        b.add(photo(box(pw * 0.07, pw * 0.07, pw * 0.86, pw * 0.86)));
                    else
                        b.add(part(box(pw * 0.07, pw * 0.07, pw * 0.86, pw * 0.86), solid(Color(0xc9, 0xcf, 0xd8)), SimpleSidebar::tr("Bild")));
                    std::unique_ptr<DrawObject> o = b.done();
                    const QPointF c(pw / 2, ph / 2);
                    o->applyTransform(QTransform::fromTranslate(-c.x(), -c.y()) * QTransform().rotate(angle) * QTransform::fromTranslate(c.x() + dx, c.y() + dy));
                    return o;
                };
                return Builder(SimpleSidebar::tr("Sofortbilder gestapelt"))
                    .add(card(9, w * 0.16, w * 0.02, false))
                    .add(card(-5, w * 0.02, w * 0.06, true))
                    .done();
            });
}

void addDeviceFrames(FrameLibrary& lib)
{
    const QString g = SimpleSidebar::tr("Geräte");
    const char* kw = "device mockup screen photo frame";
    // Handy: Gehäuse, Bildschirm als Rahmen, Kamerainsel und Tasten
    auto phone = [](double w, bool landscape, bool classic) {
        const double bw = w * 0.49, bh = w, r = bw * 0.16, bezel = bw * (classic ? 0.05 : 0.04);
        Builder b(classic ? SimpleSidebar::tr("Handy mit Taste") : SimpleSidebar::tr("Handy"));
        b.add(part(box(-bw * 0.012, bh * 0.2, bw * 0.02, bh * 0.07, bw * 0.01), solid(kDevice), SimpleSidebar::tr("Taste")));
        b.add(part(box(bw * 0.992, bh * 0.24, bw * 0.02, bh * 0.1, bw * 0.01), solid(kDevice), SimpleSidebar::tr("Taste")));
        b.add(part(box(0, 0, bw, bh, r), solid(kDevice), SimpleSidebar::tr("Gehäuse")));
        if (classic) {
            const double top = bh * 0.11, bottom = bh * 0.11;
            b.add(photo(box(bezel, top, bw - 2 * bezel, bh - top - bottom, bw * 0.015), SimpleSidebar::tr("Bildschirm")));
            b.add(part(box(bw * 0.38, bh * 0.05, bw * 0.24, bh * 0.012, bh * 0.006), solid(Color(0x3a, 0x3f, 0x48)), SimpleSidebar::tr("Lautsprecher")));
            const double d = bh * 0.06;
            b.add(part(oval(bw / 2 - d / 2, bh - bottom / 2 - d / 2, d, d), solid(Color(0x3a, 0x3f, 0x48)), SimpleSidebar::tr("Taste")));
        } else {
            b.add(photo(box(bezel, bezel, bw - 2 * bezel, bh - 2 * bezel, r - bezel), SimpleSidebar::tr("Bildschirm")));
            b.add(part(box(bw * 0.36, bezel + bh * 0.016, bw * 0.28, bh * 0.034, bh * 0.017), solid(kDevice), SimpleSidebar::tr("Kamera")));
        }
        std::unique_ptr<DrawObject> o = b.done();
        if (landscape)
            o->applyTransform(QTransform().rotate(-90) * QTransform::fromTranslate(0, bw));
        return o;
    };
    lib.add(QStringLiteral("frame-device-phone"), g, SimpleSidebar::tr("Handy"), "phone smartphone mobile", kw,
            [phone](double w, const ElementColors&) { return phone(w, false, false); });
    lib.add(QStringLiteral("frame-device-phone-landscape"), g, SimpleSidebar::tr("Handy quer"), "phone landscape", kw,
            [phone](double w, const ElementColors&) { return phone(w, true, false); });
    lib.add(QStringLiteral("frame-device-phone-classic"), g, SimpleSidebar::tr("Handy mit Taste"), "phone home button", kw,
            [phone](double w, const ElementColors&) { return phone(w, false, true); });
    auto tablet = [](double w, bool landscape) {
        const double bw = w * 0.76, bh = w, r = bw * 0.06, bezel = bw * 0.045;
        Builder b(SimpleSidebar::tr("Tablet"));
        b.add(part(box(0, 0, bw, bh, r), solid(kDevice), SimpleSidebar::tr("Gehäuse")));
        b.add(photo(box(bezel, bezel, bw - 2 * bezel, bh - 2 * bezel, r * 0.35), SimpleSidebar::tr("Bildschirm")));
        const double d = bezel * 0.36;
        b.add(part(oval(bw / 2 - d / 2, bezel / 2 - d / 2, d, d), solid(Color(0x3a, 0x3f, 0x48)), SimpleSidebar::tr("Kamera")));
        std::unique_ptr<DrawObject> o = b.done();
        if (landscape)
            o->applyTransform(QTransform().rotate(-90) * QTransform::fromTranslate(0, bw));
        return o;
    };
    lib.add(QStringLiteral("frame-device-tablet"), g, SimpleSidebar::tr("Tablet"), "tablet ipad", kw, [tablet](double w, const ElementColors&) { return tablet(w, false); });
    lib.add(QStringLiteral("frame-device-tablet-landscape"), g, SimpleSidebar::tr("Tablet quer"), "tablet landscape", kw,
            [tablet](double w, const ElementColors&) { return tablet(w, true); });
    lib.add(QStringLiteral("frame-device-laptop"), g, SimpleSidebar::tr("Laptop"), "laptop notebook computer", kw, [](double w, const ElementColors&) {
        const double lw = w * 0.82, lh = lw * 0.64, x = (w - lw) / 2, bezel = lw * 0.03;
        Builder b(SimpleSidebar::tr("Laptop"));
        b.add(part(box(x, 0, lw, lh, lw * 0.03), solid(kDevice), SimpleSidebar::tr("Deckel")));
        b.add(photo(box(x + bezel, bezel, lw - 2 * bezel, lh - 2.4 * bezel, lw * 0.006), SimpleSidebar::tr("Bildschirm")));
        QPainterPath base;
        base.moveTo(0, lh);
        base.lineTo(w, lh);
        base.lineTo(w, lh + w * 0.022);
        base.cubicTo(w, lh + w * 0.04, w * 0.97, lh + w * 0.045, w * 0.93, lh + w * 0.045);
        base.lineTo(w * 0.07, lh + w * 0.045);
        base.cubicTo(w * 0.03, lh + w * 0.045, 0, lh + w * 0.04, 0, lh + w * 0.022);
        base.closeSubpath();
        b.add(pathPart(base, solid(kSilver), SimpleSidebar::tr("Unterteil")));
        b.add(part(box(w * 0.42, lh, w * 0.16, w * 0.012, w * 0.006), solid(kSilverDark), SimpleSidebar::tr("Griffmulde")));
        return b.done();
    });
    lib.add(QStringLiteral("frame-device-monitor"), g, SimpleSidebar::tr("Bildschirm"), "monitor display desktop", kw, [](double w, const ElementColors&) {
        const double sh = w * 0.6, bezel = w * 0.018;
        Builder b(SimpleSidebar::tr("Bildschirm"));
        b.add(part(box(w * 0.45, sh - w * 0.01, w * 0.1, w * 0.16), solid(kSilverDark), SimpleSidebar::tr("Fuss")));
        b.add(part(box(w * 0.3, sh + w * 0.14, w * 0.4, w * 0.03, w * 0.012), solid(kSilver), SimpleSidebar::tr("Fuss")));
        b.add(part(box(0, 0, w, sh, w * 0.014), solid(kDevice), SimpleSidebar::tr("Gehäuse")));
        b.add(photo(box(bezel, bezel, w - 2 * bezel, sh - 2 * bezel), SimpleSidebar::tr("Bildschirm")));
        return b.done();
    });
    lib.add(QStringLiteral("frame-device-allinone"), g, SimpleSidebar::tr("Bildschirm mit Kinn"), "all in one computer imac", kw, [](double w, const ElementColors&) {
        const double bh = w * 0.68, chin = w * 0.09, bezel = w * 0.02;
        Builder b(SimpleSidebar::tr("Bildschirm mit Kinn"));
        QPainterPath stand = poly({{w * 0.4, bh - 1}, {w * 0.6, bh - 1}, {w * 0.64, bh + w * 0.13}, {w * 0.36, bh + w * 0.13}});
        b.add(pathPart(stand, solid(kSilverDark), SimpleSidebar::tr("Fuss")));
        b.add(part(box(0, 0, w, bh, w * 0.02), solid(kSilver), SimpleSidebar::tr("Gehäuse")));
        b.add(part(box(bezel * 0.5, bezel * 0.5, w - bezel, bh - chin - bezel * 0.5, w * 0.014), solid(kDevice), SimpleSidebar::tr("Rand")));
        b.add(photo(box(bezel, bezel, w - 2 * bezel, bh - chin - bezel), SimpleSidebar::tr("Bildschirm")));
        return b.done();
    });
    auto watch = [](double w, bool round) {
        const double bw = w * 0.52, bh = round ? bw : w * 0.6, x = (w - bw) / 2, y = (w - bh) / 2;
        const Color strapColor(0x3a, 0x3f, 0x48);
        Builder b(round ? SimpleSidebar::tr("Uhr rund") : SimpleSidebar::tr("Uhr"));
        b.add(part(box(x + bw * 0.16, 0, bw * 0.68, y + bh * 0.3, bw * 0.12), solid(strapColor), SimpleSidebar::tr("Armband")));
        b.add(part(box(x + bw * 0.16, y + bh * 0.7, bw * 0.68, w - y - bh * 0.7, bw * 0.12), solid(strapColor), SimpleSidebar::tr("Armband")));
        b.add(part(box(x + bw * 0.97, y + bh * 0.32, bw * 0.08, bh * 0.16, bw * 0.03), solid(kDevice), SimpleSidebar::tr("Krone")));
        if (round) {
            b.add(part(oval(x, y, bw, bh), solid(kDevice), SimpleSidebar::tr("Gehäuse")));
            b.add(photo(oval(x + bw * 0.07, y + bh * 0.07, bw * 0.86, bh * 0.86), SimpleSidebar::tr("Zifferblatt")));
        } else {
            b.add(part(box(x, y, bw, bh, bw * 0.24), solid(kDevice), SimpleSidebar::tr("Gehäuse")));
            b.add(photo(box(x + bw * 0.07, y + bw * 0.07, bw * 0.86, bh - bw * 0.14, bw * 0.17), SimpleSidebar::tr("Bildschirm")));
        }
        return b.done();
    };
    lib.add(QStringLiteral("frame-device-watch"), g, SimpleSidebar::tr("Uhr"), "smartwatch watch", kw, [watch](double w, const ElementColors&) { return watch(w, false); });
    lib.add(QStringLiteral("frame-device-watch-round"), g, SimpleSidebar::tr("Uhr rund"), "round watch", kw, [watch](double w, const ElementColors&) { return watch(w, true); });
    lib.add(QStringLiteral("frame-device-browser"), g, SimpleSidebar::tr("Browserfenster"), "browser window website", "web page internet", [](double w, const ElementColors&) {
        const double h = w * 0.7, bar = w * 0.075;
        Builder b(SimpleSidebar::tr("Browserfenster"));
        Style frame = solid(Color(0xe9, 0xec, 0xf0));
        frame.stroke = Color(0xc9, 0xce, 0xd6);
        frame.strokeWidth = 0.2;
        b.add(part(box(0, 0, w, h, w * 0.02), frame, SimpleSidebar::tr("Fenster")));
        const double d = bar * 0.32;
        const Color dots[] = {Color(0xff, 0x5f, 0x57), Color(0xfe, 0xbc, 0x2e), Color(0x28, 0xc8, 0x40)};
        for (int i = 0; i < 3; ++i)
            b.add(part(oval(bar * 0.45 + i * d * 1.6, bar / 2 - d / 2, d, d), solid(dots[i]), SimpleSidebar::tr("Knopf")));
        b.add(part(box(w * 0.22, bar * 0.22, w * 0.56, bar * 0.56, bar * 0.28), solid(Color(255, 255, 255)), SimpleSidebar::tr("Adresszeile")));
        b.add(photo(box(w * 0.008, bar, w * 0.984, h - bar - w * 0.008, w * 0.006), SimpleSidebar::tr("Seite")));
        return b.done();
    });
    lib.add(QStringLiteral("frame-device-tv"), g, SimpleSidebar::tr("Fernseher"), "tv television", kw, [](double w, const ElementColors&) {
        const double h = w * 0.58, bezel = w * 0.012;
        Builder b(SimpleSidebar::tr("Fernseher"));
        b.add(pathPart(poly({{w * 0.18, h - 1}, {w * 0.2, h - 1}, {w * 0.16, h + w * 0.05}, {w * 0.13, h + w * 0.05}}), solid(kSilverDark), SimpleSidebar::tr("Fuss")));
        b.add(pathPart(poly({{w * 0.8, h - 1}, {w * 0.82, h - 1}, {w * 0.87, h + w * 0.05}, {w * 0.84, h + w * 0.05}}), solid(kSilverDark), SimpleSidebar::tr("Fuss")));
        b.add(part(box(0, 0, w, h, w * 0.006), solid(kDevice), SimpleSidebar::tr("Gehäuse")));
        b.add(photo(box(bezel, bezel, w - 2 * bezel, h - 2 * bezel), SimpleSidebar::tr("Bildschirm")));
        return b.done();
    });
}

void addPaperFrames(FrameLibrary& lib)
{
    const QString g = SimpleSidebar::tr("Papier");
    const char* kw = "paper photo frame";
    const Color tape(0xec, 0xe0, 0xbb, 210);
    lib.add(QStringLiteral("frame-paper-torn"), g, SimpleSidebar::tr("Papier gerissen"), "torn paper", kw, [](double w, const ElementColors&) {
        const double h = w * 0.8;
        return Builder(SimpleSidebar::tr("Papier gerissen"))
            .add(pathPart(torn(QRectF(0, 0, w, h), 3, {true, true, true, true}, w * 0.025), paperStyle(), SimpleSidebar::tr("Papier")))
            .add(photoPath(torn(QRectF(w * 0.07, w * 0.08, w * 0.86, h - w * 0.16), 8, {true, false, true, false}, w * 0.018)))
            .done();
    });
    lib.add(QStringLiteral("frame-paper-torn-edges"), g, SimpleSidebar::tr("Foto mit gerissenen Kanten"), "torn edges photo", kw,
            [](double w, const ElementColors&) { return photoPath(torn(QRectF(0, 0, w, w * 0.72), 12, {true, false, true, false}, w * 0.022)); });
    lib.add(QStringLiteral("frame-paper-strip"), g, SimpleSidebar::tr("Papierstreifen"), "torn paper strip", kw,
            [](double w, const ElementColors&) { return photoPath(torn(QRectF(0, 0, w, w * 0.34), 21, {true, true, true, true}, w * 0.016)); });
    lib.add(QStringLiteral("frame-paper-taped"), g, SimpleSidebar::tr("Foto mit Klebeband"), "taped photo", "tape scrapbook", [tape](double w, const ElementColors&) {
        const double h = w * 0.8;
        Builder b(SimpleSidebar::tr("Foto mit Klebeband"));
        b.add(printed(0, w * 0.05, w, h, w * 0.04, SimpleSidebar::tr("Abzug")));
        const QPainterPath strip = rect(-w * 0.12, -w * 0.035, w * 0.24, w * 0.07);
        b.add(pathPart(rotated(strip, -38, QPointF(0, 0)).translated(w * 0.06, w * 0.07), solid(tape), SimpleSidebar::tr("Klebeband")));
        b.add(pathPart(rotated(strip, 38, QPointF(0, 0)).translated(w * 0.94, w * 0.07), solid(tape), SimpleSidebar::tr("Klebeband")));
        return b.done();
    });
    lib.add(QStringLiteral("frame-paper-tape-top"), g, SimpleSidebar::tr("Foto mit Klebestreifen oben"), "taped photo top", "tape scrapbook", [tape](double w, const ElementColors&) {
        const double h = w * 0.86;
        Builder b(SimpleSidebar::tr("Foto mit Klebestreifen oben"));
        b.add(printed(0, w * 0.04, w, h, w * 0.04, SimpleSidebar::tr("Abzug")));
        b.add(pathPart(rotated(rect(w * 0.36, 0, w * 0.28, w * 0.08), -4, QPointF(w * 0.5, w * 0.04)), solid(tape), SimpleSidebar::tr("Klebeband")));
        return b.done();
    });
    lib.add(QStringLiteral("frame-paper-curl"), g, SimpleSidebar::tr("Foto mit gewellter Ecke"), "curled corner photo", kw, [](double w, const ElementColors&) {
        const double h = w * 0.78, c = w * 0.2;
        QPainterPath shape;
        shape.moveTo(0, 0);
        shape.lineTo(w, 0);
        shape.lineTo(w, h - c);
        shape.quadTo(w - c * 0.45, h - c * 0.45, w - c, h);
        shape.lineTo(0, h);
        shape.closeSubpath();
        QPainterPath curl;
        curl.moveTo(w, h - c);
        curl.quadTo(w - c * 0.45, h - c * 0.45, w - c, h);
        curl.quadTo(w - c * 0.62, h - c * 0.86, w, h - c);
        curl.closeSubpath();
        Style curlStyle = solid(Color(0xf3, 0xf4, 0xf6));
        curlStyle.stroke = kPaperLine;
        curlStyle.strokeWidth = 0.2;
        return Builder(SimpleSidebar::tr("Foto mit gewellter Ecke"))
            .add(photoPath(shape))
            .add(pathPart(curl, curlStyle, SimpleSidebar::tr("Ecke")))
            .done();
    });
    lib.add(QStringLiteral("frame-paper-dogear"), g, SimpleSidebar::tr("Foto mit Eselsohr"), "folded corner dog ear", kw, [](double w, const ElementColors&) {
        const double h = w * 0.78, c = w * 0.16;
        Style fold = solid(Color(0xf3, 0xf4, 0xf6));
        fold.stroke = kPaperLine;
        fold.strokeWidth = 0.2;
        return Builder(SimpleSidebar::tr("Foto mit Eselsohr"))
            .add(photoPath(poly({{0, 0}, {w - c, 0}, {w, c}, {w, h}, {0, h}})))
            .add(pathPart(poly({{w - c, 0}, {w - c, c}, {w, c}}), fold, SimpleSidebar::tr("Ecke")))
            .done();
    });
    lib.add(QStringLiteral("frame-paper-note"), g, SimpleSidebar::tr("Notizzettel mit Nadel"), "note paper pin", "pinboard memo", [](double w, const ElementColors& colors) {
        const double s = w * 0.92;
        Builder b(SimpleSidebar::tr("Notizzettel mit Nadel"));
        b.add(part(box(0, w * 0.06, s, s), solid(Color(0xfd, 0xf1, 0xa6)), SimpleSidebar::tr("Zettel")));
        b.add(photo(box(s * 0.08, w * 0.06 + s * 0.12, s * 0.84, s * 0.8)));
        const double d = w * 0.07;
        b.add(part(oval(s / 2 - d / 2, w * 0.06 + s * 0.03, d, d), solid(colors.second), SimpleSidebar::tr("Nadel")));
        std::unique_ptr<DrawObject> o = b.done();
        const QPointF c(s / 2, w * 0.06 + s / 2);
        o->applyTransform(QTransform::fromTranslate(-c.x(), -c.y()) * QTransform().rotate(-3) * QTransform::fromTranslate(c.x(), c.y()));
        return o;
    });
    lib.add(QStringLiteral("frame-paper-stack"), g, SimpleSidebar::tr("Papierstapel"), "stacked paper sheets", kw, [](double w, const ElementColors&) {
        const double pw = w * 0.84, ph = pw * 0.8;
        auto sheet = [&](double angle) {
            std::unique_ptr<DrawObject> s = part(box(w * 0.08, w * 0.12, pw, ph), paperStyle(), SimpleSidebar::tr("Papier"));
            const QPointF c(w * 0.08 + pw / 2, w * 0.12 + ph / 2);
            s->applyTransform(QTransform::fromTranslate(-c.x(), -c.y()) * QTransform().rotate(angle) * QTransform::fromTranslate(c.x(), c.y()));
            return s;
        };
        return Builder(SimpleSidebar::tr("Papierstapel"))
            .add(sheet(-7))
            .add(sheet(4))
            .add(printed(w * 0.08, w * 0.12, pw, ph, w * 0.035, SimpleSidebar::tr("Abzug")))
            .done();
    });
    lib.add(QStringLiteral("frame-paper-deckle"), g, SimpleSidebar::tr("Foto mit Büttenrand"), "deckle edge photo", "vintage scalloped print", [](double w, const ElementColors&) {
        const double h = w * 0.8, r = w * 0.016;
        const int nx = int(std::round((w - 2 * r) / (2 * r))), ny = int(std::round((h - 2 * r) / (2 * r)));
        const QPainterPath edge = edgePath(QRectF(r, r, w - 2 * r, h - 2 * r), nx, ny, r, false);
        return Builder(SimpleSidebar::tr("Foto mit Büttenrand"))
            .add(pathPart(edge, paperStyle(), SimpleSidebar::tr("Papier")))
            .add(photo(box(w * 0.06, w * 0.06, w * 0.88, h - w * 0.12)))
            .done();
    });
}

void addFlowerFrames(FrameLibrary& lib)
{
    const QString g = SimpleSidebar::tr("Blumen");
    const char* kw = "flower photo frame";
    struct S {
        const char* id;
        const char* shape;
        QString name;
        const char* english;
    };
    const S list[] = {
        {"frame-flower-5", "shape-flower-5", SimpleSidebar::tr("Fotorahmen Blume mit 5 Blättern"), "flower five petals"},
        {"frame-flower-6", "shape-flower-6", SimpleSidebar::tr("Fotorahmen Blume mit 6 Blättern"), "flower six petals"},
        {"frame-flower-8", "shape-flower-8", SimpleSidebar::tr("Fotorahmen Blume mit 8 Blättern"), "flower eight petals"},
        {"frame-blossom", "shape-blossom", SimpleSidebar::tr("Fotorahmen Blüte"), "blossom"},
        {"frame-scallop", "shape-seal-12", SimpleSidebar::tr("Fotorahmen Bogenkreis"), "scalloped circle"},
        {"frame-clover", "shape-clover", SimpleSidebar::tr("Fotorahmen Kleeblatt"), "clover"},
        {"frame-quatrefoil", "shape-quatrefoil", SimpleSidebar::tr("Fotorahmen Vierpass"), "quatrefoil"},
        {"frame-blossom-star", "shape-blossom-star", SimpleSidebar::tr("Fotorahmen Blütenstern"), "blossom star"},
    };
    for (const S& s : list)
        lib.add(QString::fromLatin1(s.id), g, s.name, s.english, kw, fromShape(QString::fromLatin1(s.shape)));
}

void addSplashFrames(FrameLibrary& lib)
{
    const QString g = SimpleSidebar::tr("Farbkleckse");
    struct Splash {
        quint32 photoSeed, splashSeed;
        double dx, dy, scale;
        int color; // 0 Hauptfarbe, 1 Zweitfarbe, 2 hell
        bool dot;
    };
    const Splash splashes[] = {{21, 5, 0.08, 0.06, 1.12, 0, true},   {38, 9, -0.07, 0.05, 1.1, 1, false}, {55, 13, 0.06, -0.06, 1.15, 2, true},
                               {72, 17, -0.05, -0.07, 1.1, 0, false}, {89, 23, 0.1, 0.0, 1.08, 1, true},   {106, 29, 0.0, 0.09, 1.14, 2, false},
                               {123, 31, -0.08, 0.08, 1.12, 0, false}, {140, 37, 0.07, 0.07, 1.06, 1, true}};
    int i = 0;
    for (const Splash& s : splashes) {
        ++i;
        lib.add(QStringLiteral("frame-splash-%1").arg(i), g, SimpleSidebar::tr("Farbklecks %1").arg(i), "colour splash blob", "paint organic photo frame",
                [s](double w, const ElementColors& c) {
                    const Color color = s.color == 0 ? c.primary : s.color == 1 ? c.second : mixColor(c.primary, Color(255, 255, 255), 0.6);
                    const double k = w / 100.0;
                    QPainterPath splash = scaledTo(scaled(blobPath(s.splashSeed, 0.2), s.scale, s.scale), k, s.dx * w, s.dy * w);
                    QPainterPath frame = scaledTo(blobPath(s.photoSeed, 0.13), k);
                    Builder b(SimpleSidebar::tr("Farbklecks"));
                    b.accent(color);
                    b.add(pathPart(splash, solid(color), SimpleSidebar::tr("Klecks"), true));
                    if (s.dot)
                        b.add(pathPart(scaledTo(circle(QPointF(86, 14), 7), k, s.dx * w * 0.4, 0), solid(color), SimpleSidebar::tr("Punkt"), true));
                    b.add(photoPath(frame, QString(), true));
                    return b.done();
                });
    }
}

void addRetroFrames(FrameLibrary& lib)
{
    const QString g = SimpleSidebar::tr("Retro");
    const char* kw = "retro vintage ornament photo frame";
    lib.add(QStringLiteral("frame-retro-oval"), g, SimpleSidebar::tr("Ovaler Zierrahmen"), "ornate oval frame", kw, [](double w, const ElementColors& c) {
        const double k = w / 100.0;
        Builder b(SimpleSidebar::tr("Ovaler Zierrahmen"));
        b.accent(c.primary);
        b.add(pathPart(scaledTo(minus(ellipse(kC, 40, 50), ellipse(kC, 35, 45)), k), solid(c.primary), SimpleSidebar::tr("Rand"), true));
        QPainterPath beads;
        for (int i = 0; i < 36; ++i)
            beads.addPath(circle(at(kC, 44, 54.5, i * 10.0), 1.7));
        b.add(pathPart(scaledTo(beads, k), solid(c.primary), SimpleSidebar::tr("Perlen")));
        b.add(photo(oval(15 * k, 5 * k, 70 * k, 90 * k)));
        return b.done();
    });
    lib.add(QStringLiteral("frame-retro-scallop"), g, SimpleSidebar::tr("Zierrahmen mit Bögen"), "scalloped frame", kw, [](double w, const ElementColors& c) {
        const double h = w * 0.8;
        auto outer = std::make_unique<RectangleObject>(QSizeF(w, h));
        outer->setCornerType(RectangleObject::CornerType::Scallop);
        outer->setCornersLinked(true);
        for (RectangleObject::Corner corner : {RectangleObject::TopLeft, RectangleObject::TopRight, RectangleObject::BottomRight, RectangleObject::BottomLeft})
            outer->setCornerRadius(corner, w * 0.1);
        auto inner = std::make_unique<RectangleObject>(QSizeF(w * 0.86, h - w * 0.14));
        inner->setCornerType(RectangleObject::CornerType::Scallop);
        inner->setCornersLinked(true);
        for (RectangleObject::Corner corner : {RectangleObject::TopLeft, RectangleObject::TopRight, RectangleObject::BottomRight, RectangleObject::BottomLeft})
            inner->setCornerRadius(corner, w * 0.07);
        inner->setTransform(QTransform::fromTranslate(w * 0.07, w * 0.07));
        return Builder(SimpleSidebar::tr("Zierrahmen mit Bögen")).accent(c.primary).add(part(std::move(outer), solid(c.primary), SimpleSidebar::tr("Rand"))).add(photo(std::move(inner))).done();
    });
    lib.add(QStringLiteral("frame-retro-deco"), g, SimpleSidebar::tr("Art-déco-Rahmen"), "art deco frame", kw, [](double w, const ElementColors& c) {
        const double h = w * 0.8, k = w / 100.0;
        auto stepped = [](double x, double y, double ww, double hh, double s) {
            return QPolygonF(QList<QPointF>{{x + 2 * s, y}, {x + ww - 2 * s, y}, {x + ww - 2 * s, y + s}, {x + ww - s, y + s}, {x + ww - s, y + 2 * s},
                                            {x + ww, y + 2 * s}, {x + ww, y + hh - 2 * s}, {x + ww - s, y + hh - 2 * s}, {x + ww - s, y + hh - s},
                                            {x + ww - 2 * s, y + hh - s}, {x + ww - 2 * s, y + hh}, {x + 2 * s, y + hh}, {x + 2 * s, y + hh - s},
                                            {x + s, y + hh - s}, {x + s, y + hh - 2 * s}, {x, y + hh - 2 * s}, {x, y + 2 * s}, {x + s, y + 2 * s},
                                            {x + s, y + s}, {x + 2 * s, y + s}});
        };
        const double H = h / k;
        QPainterPath lines = band(poly(stepped(0, 0, 100, H, 5)), 1.6);
        lines.addPath(band(poly(stepped(4, 4, 92, H - 8, 4)), 0.8));
        Builder b(SimpleSidebar::tr("Art-déco-Rahmen"));
        b.accent(c.primary);
        b.add(pathPart(scaledTo(lines, k), solid(c.primary), SimpleSidebar::tr("Linien")));
        b.add(photo(box(w * 0.1, w * 0.1, w * 0.8, h - w * 0.2)));
        return b.done();
    });
    lib.add(QStringLiteral("frame-retro-double"), g, SimpleSidebar::tr("Doppelrahmen mit Ecken"), "double line frame corners", kw, [](double w, const ElementColors& c) {
        const double h = w * 0.8, k = w / 100.0, H = h / k;
        QPainterPath lines = minus(rect(0, 0, 100, H), rect(1.5, 1.5, 97, H - 3));
        lines.addPath(minus(rect(4, 4, 92, H - 8), rect(4.8, 4.8, 90.4, H - 9.6)));
        for (const QPointF& p : {QPointF(0, 0), QPointF(94, 0), QPointF(94, H - 6), QPointF(0, H - 6)})
            lines = unite({lines, rect(p.x(), p.y(), 6, 6)});
        Builder b(SimpleSidebar::tr("Doppelrahmen mit Ecken"));
        b.accent(c.primary);
        b.add(pathPart(scaledTo(lines, k), solid(c.primary), SimpleSidebar::tr("Linien")));
        b.add(photo(box(w * 0.09, w * 0.09, w * 0.82, h - w * 0.18)));
        return b.done();
    });
    lib.add(QStringLiteral("frame-retro-cartouche"), g, SimpleSidebar::tr("Kartusche"), "cartouche frame", kw, [](double w, const ElementColors& c) {
        const double h = w * 0.8, k = w / 100.0, H = h / k;
        auto cart = [](double x, double y, double ww, double hh, double r) {
            QPainterPath p;
            p.moveTo(x + r, y);
            p.lineTo(x + ww - r, y);
            p.arcTo(QRectF(x + ww - r, y - r, 2 * r, 2 * r), 180, 90);
            p.lineTo(x + ww, y + hh - r);
            p.arcTo(QRectF(x + ww - r, y + hh - r, 2 * r, 2 * r), 90, 90);
            p.lineTo(x + r, y + hh);
            p.arcTo(QRectF(x - r, y + hh - r, 2 * r, 2 * r), 0, 90);
            p.lineTo(x, y + r);
            p.arcTo(QRectF(x - r, y - r, 2 * r, 2 * r), 270, 90);
            p.closeSubpath();
            return p;
        };
        Builder b(SimpleSidebar::tr("Kartusche"));
        b.accent(c.primary);
        b.add(pathPart(scaledTo(band(cart(0, 0, 100, H, 12), 2.2), k), solid(c.primary), SimpleSidebar::tr("Rand"), true));
        b.add(photoPath(scaledTo(cart(5, 5, 90, H - 10, 10), k)));
        return b.done();
    });
    lib.add(QStringLiteral("frame-retro-arch"), g, SimpleSidebar::tr("Fensterbogen"), "arch window frame", kw, [](double w, const ElementColors& c) {
        const double k = w / 100.0;
        auto arch = [](double x, double y, double ww, double hh) {
            QPainterPath p;
            p.moveTo(x, y + hh);
            p.lineTo(x, y + ww / 2);
            p.arcTo(QRectF(x, y, ww, ww), 180, -180);
            p.lineTo(x + ww, y + hh);
            p.closeSubpath();
            return p;
        };
        Builder b(SimpleSidebar::tr("Fensterbogen"));
        b.accent(c.primary);
        b.add(pathPart(scaledTo(unite({band(arch(0, 6, 76, 124), 3), poly({{32, 0}, {44, 0}, {42, 12}, {34, 12}})}), k), solid(c.primary), SimpleSidebar::tr("Rand"), true));
        b.add(photoPath(scaledTo(arch(6, 12, 64, 112), k)));
        return b.done();
    });
    lib.add(QStringLiteral("frame-retro-dots"), g, SimpleSidebar::tr("Kreis mit Punktekranz"), "circle dotted ring frame", kw, [](double w, const ElementColors& c) {
        const double k = w / 100.0;
        QPainterPath dots;
        for (int i = 0; i < 30; ++i)
            dots.addPath(circle(at(kC, 46, i * 12.0), 2.6));
        return Builder(SimpleSidebar::tr("Kreis mit Punktekranz"))
            .accent(c.primary)
            .add(pathPart(scaledTo(dots, k), solid(c.primary), SimpleSidebar::tr("Punkte")))
            .add(photo(oval(10 * k, 10 * k, 80 * k, 80 * k)))
            .done();
    });
    lib.add(QStringLiteral("frame-retro-label"), g, SimpleSidebar::tr("Vintage-Etikett"), "vintage label frame", kw, [](double w, const ElementColors& c) {
        const double h = w * 0.7, k = w / 100.0, H = h / k;
        auto oct = [](double x, double y, double ww, double hh, double s) {
            return poly({{x + s, y}, {x + ww - s, y}, {x + ww, y + s}, {x + ww, y + hh - s}, {x + ww - s, y + hh}, {x + s, y + hh}, {x, y + hh - s}, {x, y + s}});
        };
        QPainterPath lines = band(oct(0, 0, 100, H, 12), 2.4);
        lines.addPath(band(oct(4.5, 4.5, 91, H - 9, 10), 0.9));
        return Builder(SimpleSidebar::tr("Vintage-Etikett"))
            .accent(c.primary)
            .add(pathPart(scaledTo(lines, k), solid(c.primary), SimpleSidebar::tr("Linien")))
            .add(photoPath(scaledTo(oct(8, 8, 84, H - 16, 8), k)))
            .done();
    });
    lib.add(QStringLiteral("frame-retro-sun"), g, SimpleSidebar::tr("Kreis mit Strahlen"), "sunburst circle frame", kw, [](double w, const ElementColors& c) {
        const double k = w / 100.0;
        return Builder(SimpleSidebar::tr("Kreis mit Strahlen"))
            .accent(c.primary)
            .add(pathPart(scaledTo(poly(starPoly(32, 50, 40)), k), solid(c.primary), SimpleSidebar::tr("Strahlen")))
            .add(photo(oval(12 * k, 12 * k, 76 * k, 76 * k)))
            .done();
    });
    lib.add(QStringLiteral("frame-retro-wave"), g, SimpleSidebar::tr("Kreis mit Wellenrand"), "wavy circle frame", kw, [](double w, const ElementColors& c) {
        const double k = w / 100.0;
        return Builder(SimpleSidebar::tr("Kreis mit Wellenrand"))
            .accent(c.primary)
            .add(pathPart(scaledTo(polar([](double deg) { return 46 + 4 * std::cos(rad(deg) * 18); }), k), solid(c.primary), SimpleSidebar::tr("Rand"), true))
            .add(photo(oval(12 * k, 12 * k, 76 * k, 76 * k)))
            .done();
    });
}

void addGlyphFrames(FrameLibrary& lib)
{
    const QString letters = SimpleSidebar::tr("Buchstaben");
    const QString digits = SimpleSidebar::tr("Zahlen");
    for (char ch = 'A'; ch <= 'Z'; ++ch) {
        const QChar c = QLatin1Char(ch);
        lib.add(QStringLiteral("frame-letter-%1").arg(c), letters, SimpleSidebar::tr("Buchstabe %1").arg(c), "letter", "alphabet initial monogram photo frame",
                [c](double w, const ElementColors&) -> std::unique_ptr<DrawObject> {
                    const QPainterPath p = glyphOutline(c, w);
                    if (p.isEmpty())
                        return {};
                    return photoPath(p, SimpleSidebar::tr("Buchstabe %1").arg(c), true);
                });
    }
    for (char ch = '0'; ch <= '9'; ++ch) {
        const QChar c = QLatin1Char(ch);
        lib.add(QStringLiteral("frame-digit-%1").arg(c), digits, SimpleSidebar::tr("Ziffer %1").arg(c), "number digit", "numeral birthday anniversary photo frame",
                [c](double w, const ElementColors&) -> std::unique_ptr<DrawObject> {
                    const QPainterPath p = glyphOutline(c, w);
                    if (p.isEmpty())
                        return {};
                    return photoPath(p, SimpleSidebar::tr("Ziffer %1").arg(c), true);
                });
    }
}

const FrameLibrary& frameLibrary()
{
    static const FrameLibrary lib = [] {
        FrameLibrary l;
        addSimpleFrames(l);
        addFilmFrames(l);
        addDeviceFrames(l);
        addPaperFrames(l);
        addFlowerFrames(l);
        addSplashFrames(l);
        addRetroFrames(l);
        addGlyphFrames(l);
        for (const FrameDef& d : std::as_const(l.defs))
            l.items << d.item;
        return l;
    }();
    return lib;
}

// --- Raster -----------------------------------------------------------------------------------------------------------

struct GridDef {
    const char* id;
    const char* description;
};

// Erzeugt mit scratchpad/elemente-formen/grids.py: alle Teilungen aus Zeilen und Spalten (gleichmässig, gewichtet,
// gross mit kleinen Feldern, Mosaike, Windräder), doppelte und die von Etappe B1 entfernt, je Feldzahl ausgewählt
const GridDef kGrids[] = {
#include "SimpleGrids.inc"
};

// Raster von Etappe B1 mit ihrer Beschreibung (für die Gruppen nach Feldzahl)
const GridDef kOldGrids[] = {{"grid-2h", "h(x x)"},       {"grid-2v", "v(x x)"},       {"grid-3c", "h(x x x)"},       {"grid-3r", "v(x x x)"},
                             {"grid-3l", "h(x v(x x))"}, {"grid-3t", "v(x h(x x))"}, {"grid-4", "g2x2"},            {"grid-4l", "h(x v(x x x))"},
                             {"grid-4t", "v(x h(x x x))"}, {"grid-6", "g2x3"},         {"grid-6w", "g3x2"}};

struct LayoutNode {
    bool leaf = true;
    bool horizontal = true;
    double weight = 1.0;
    QList<LayoutNode> children;
};

bool parseNode(const QString& s, int& i, LayoutNode& out)
{
    while (i < s.size() && s[i] == QLatin1Char(' '))
        ++i;
    int start = i;
    while (i < s.size() && (s[i].isDigit() || s[i] == QLatin1Char('.')))
        ++i;
    out.weight = i > start ? s.mid(start, i - start).toDouble() : 1.0;
    if (out.weight <= 0)
        out.weight = 1.0;
    if (i >= s.size())
        return false;
    if (s[i] == QLatin1Char('x')) {
        out.leaf = true;
        ++i;
        return true;
    }
    if (s[i] != QLatin1Char('h') && s[i] != QLatin1Char('v'))
        return false;
    out.leaf = false;
    out.horizontal = s[i] == QLatin1Char('h');
    ++i;
    if (i >= s.size() || s[i] != QLatin1Char('('))
        return false;
    ++i;
    while (i < s.size() && s[i] != QLatin1Char(')')) {
        if (s[i] == QLatin1Char(' ')) {
            ++i;
            continue;
        }
        LayoutNode child;
        if (!parseNode(s, i, child))
            return false;
        out.children << child;
    }
    if (i >= s.size())
        return false;
    ++i;
    return !out.children.isEmpty();
}

void layoutNode(const LayoutNode& n, const QRectF& r, double gap, QList<QRectF>& out)
{
    if (n.leaf) {
        out << r;
        return;
    }
    double total = 0;
    for (const LayoutNode& c : n.children)
        total += c.weight;
    const double avail = (n.horizontal ? r.width() : r.height()) - gap * (n.children.size() - 1);
    double pos = n.horizontal ? r.left() : r.top();
    for (const LayoutNode& c : n.children) {
        const double len = avail * c.weight / total;
        layoutNode(c, n.horizontal ? QRectF(pos, r.top(), len, r.height()) : QRectF(r.left(), pos, r.width(), len), gap, out);
        pos += len + gap;
    }
}

const QHash<QString, QString>& gridDescriptions()
{
    static const QHash<QString, QString> map = [] {
        QHash<QString, QString> m;
        for (const GridDef& g : kGrids)
            m.insert(QString::fromLatin1(g.id), QString::fromLatin1(g.description));
        return m;
    }();
    return map;
}

int cellCount(const QString& description)
{
    return int(layoutCells(description, QRectF(0, 0, 100, 100), 0).size());
}

QString gridGroup(int cells)
{
    if (cells <= 3)
        return SimpleSidebar::tr("Raster: 2 und 3 Felder");
    if (cells <= 6)
        return SimpleSidebar::tr("Raster: %1 Felder").arg(cells);
    if (cells <= 8)
        return SimpleSidebar::tr("Raster: 7 und 8 Felder");
    return SimpleSidebar::tr("Raster: 9 und mehr Felder");
}

} // namespace

// --- Öffentlich ---------------------------------------------------------------------------------------------------------

QPainterPath glyphOutline(QChar c, double height)
{
    double width = 0;
    const QPainterPath p = glyph10(c, width);
    if (p.isEmpty())
        return {};
    return scaledTo(p, height / kCap);
}

const QList<Item>& frames()
{
    return frameLibrary().items;
}

std::unique_ptr<DrawObject> makeFrame(const QString& id, double width, const ElementColors& colors)
{
    const FrameLibrary& lib = frameLibrary();
    const auto it = lib.index.constFind(id);
    if (it == lib.index.constEnd() || !lib.defs[*it].make)
        return {};
    std::unique_ptr<DrawObject> o = lib.defs[*it].make(width, colors);
    if (o && node_cast<SuperClipObject>(o.get()) && o->name() == SimpleSidebar::tr("Fotorahmen"))
        o->setName(lib.defs[*it].item.name);
    return o;
}

QList<QRectF> layoutCells(const QString& description, const QRectF& area, double gap)
{
    QList<QRectF> out;
    const QString d = description.trimmed();
    if (d.startsWith(QLatin1Char('g'))) {
        const QStringList parts = d.mid(1).split(QLatin1Char('x'));
        const int cols = parts.value(0).toInt(), rows = parts.value(1).toInt();
        if (cols < 1 || rows < 1)
            return {};
        const double cw = (area.width() - (cols - 1) * gap) / cols, ch = (area.height() - (rows - 1) * gap) / rows;
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                out << QRectF(area.left() + c * (cw + gap), area.top() + r * (ch + gap), cw, ch);
        return out;
    }
    if (d.startsWith(QLatin1Char('c'))) {
        const int colon = int(d.indexOf(QLatin1Char(':')));
        const QStringList head = d.mid(1, colon - 1).split(QLatin1Char('r'));
        const int cols = head.value(0).toInt(), rows = head.value(1).toInt();
        if (colon < 0 || cols < 1 || rows < 1)
            return {};
        const double cw = (area.width() - (cols - 1) * gap) / cols, ch = (area.height() - (rows - 1) * gap) / rows;
        for (const QString& cell : d.mid(colon + 1).split(QLatin1Char(';'), Qt::SkipEmptyParts)) {
            const QStringList v = cell.split(QLatin1Char(','));
            if (v.size() != 4)
                return {};
            const int x = v[0].toInt(), y = v[1].toInt(), w = v[2].toInt(), h = v[3].toInt();
            out << QRectF(area.left() + x * (cw + gap), area.top() + y * (ch + gap), w * cw + (w - 1) * gap, h * ch + (h - 1) * gap);
        }
        return out;
    }
    LayoutNode root;
    int i = 0;
    if (!parseNode(d, i, root))
        return {};
    layoutNode(root, area, gap, out);
    return out;
}

QList<QRectF> gridCells(const QString& id, const QRectF& area, double gap)
{
    const auto it = gridDescriptions().constFind(id);
    if (it == gridDescriptions().constEnd())
        return {};
    return layoutCells(*it, area, gap);
}

const QList<Item>& grids()
{
    static const QList<Item> list = [] {
        // Nach Feldzahl in Gruppen; die von Etappe B1 zuerst in ihrer Gruppe
        QList<std::pair<int, Item>> all;
        for (const GridDef& g : kOldGrids)
            all.append({cellCount(QString::fromLatin1(g.description)), Item{QString::fromLatin1(g.id), {}, {}, {}, {}}});
        QHash<int, int> variant;
        for (const GridDef& g : kGrids) {
            const int n = cellCount(QString::fromLatin1(g.description));
            const int v = ++variant[n];
            all.append({n, Item{QString::fromLatin1(g.id), {}, SimpleSidebar::tr("Raster: %1 Felder, Variante %2").arg(n).arg(v), QStringLiteral("grid collage %1 photos").arg(n),
                                QStringLiteral("layout raster collage %1").arg(n)}});
        }
        std::stable_sort(all.begin(), all.end(), [](const auto& a, const auto& b) { return gridGroup(a.first) != gridGroup(b.first) && a.first < b.first; });
        QList<Item> out;
        for (auto& [n, item] : all) {
            item.group = gridGroup(n);
            out << item;
        }
        return out;
    }();
    return list;
}

} // namespace vek::simple::library
