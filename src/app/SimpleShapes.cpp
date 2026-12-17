// «Einfach» › Elemente, Runde 3 (ROKA 15.12.2026): Formenbibliothek und Linien. Alle Formen sind eigene, berechnete
// Entwürfe in den Gruppen des Vorbilds (Einfache Formen, Polygone, Sterne und Siegel, Pfeile, Flussdiagramm,
// Sprechblasen, Wolken, Herzen, Banner und Bänder, Tropfen, Zahnräder, Sternkreuze, Blumen, Abstrakte Formen, Kreuze,
// Rahmenformen). Wo es ein TANGENTA-Objekt gibt (Rechteck mit Ecken, Ellipse, Polygon, Stern, perfekte Form mit Griff),
// entsteht dieses, sonst eine Kurve. Gebaut wird in einem Feld von etwa 100 Einheiten; Vereinigungen und abgetastete
// Umrisse werden danach als glatte Kurven angepasst (pathops::fitRegion).
#include "SimpleLibrary.h"

#include "CurveObject.h"
#include "EllipseObject.h"
#include "PathOps.h"
#include "PerfectShape.h"
#include "PolygonObject.h"
#include "RectangleObject.h"
#include "SimpleGeometry.h"
#include "SimpleSidebar.h"

#include <QHash>
#include <QPainterPathStroker>
#include <QPolygonF>
#include <QTransform>

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <numbers>
#include <optional>

namespace vek::simple::library {



namespace {

using namespace geo;
using Maker = std::function<std::unique_ptr<DrawObject>(double)>;

// In ein Quadrat der Seitenlänge size einpassen (grössere Seite = size), oben links bei 0
QPainterPath fitted(const QPainterPath& p, double size)
{
    const QRectF b = p.boundingRect();
    if (b.width() <= 0 && b.height() <= 0)
        return p;
    const double s = size / std::max(b.width(), b.height());
    QTransform t;
    t.scale(s, s);
    t.translate(-b.left(), -b.top());
    return t.map(p);
}

// Kurvenobjekt in der Grösse w; smooth: Vielecke (Vereinigungen, abgetastete Umrisse) als glatte Kurven anpassen
std::unique_ptr<DrawObject> curve(const QPainterPath& raw, double w, bool smooth)
{
    const QPainterPath p = fitted(raw, w);
    if (smooth) {
        QList<SubPath> parts;
        parts = fitSmooth(withoutCrumbs(p, w * w * 2e-5), w * 0.0012);
        if (!parts.isEmpty())
            return std::make_unique<CurveObject>(parts);
    }
    return CurveObject::fromPath(p);
}

Maker exact(std::function<QPainterPath()> path)
{
    return [path = std::move(path)](double w) { return curve(path(), w, false); };
}

Maker smooth(std::function<QPainterPath()> path)
{
    return [path = std::move(path)](double w) { return curve(path(), w, true); };
}

std::unique_ptr<RectangleObject> roundRect(const QSizeF& size, double radius)
{
    auto r = std::make_unique<RectangleObject>(size);
    r->setCornersLinked(true);
    for (RectangleObject::Corner c : {RectangleObject::TopLeft, RectangleObject::TopRight, RectangleObject::BottomRight, RectangleObject::BottomLeft})
        r->setCornerRadius(c, radius);
    return r;
}

// Rechteck mit eigenen Radien je Ecke (oben links, oben rechts, unten rechts, unten links)
std::unique_ptr<RectangleObject> cornerRect(const QSizeF& size, std::array<double, 4> radii, RectangleObject::CornerType type)
{
    auto r = std::make_unique<RectangleObject>(size);
    r->setCornersLinked(false);
    r->setCornerType(type);
    const RectangleObject::Corner corners[] = {RectangleObject::TopLeft, RectangleObject::TopRight, RectangleObject::BottomRight,
                                              RectangleObject::BottomLeft};
    for (int i = 0; i < 4; ++i)
        r->setCornerRadius(corners[i], radii[i]);
    return r;
}

int perfectKind(const QString& name)
{
    for (int k = 0; k < perfect::count(); ++k)
        if (perfect::info(k).name == name)
            return k;
    return -1;
}

QString perfectId(const char* name)
{
    const int k = perfectKind(QObject::tr(name));
    return k >= 0 ? QStringLiteral("perfect-%1").arg(k) : QString();
}

std::unique_ptr<DrawObject> perfectShape(const char* name, const QSizeF& size, std::optional<QPointF> glyph = std::nullopt)
{
    const int k = perfectKind(QObject::tr(name));
    if (k < 0)
        return {};
    auto o = std::make_unique<PerfectShapeObject>(k, size);
    if (glyph)
        o->setGlyph(*glyph);
    return o;
}

std::unique_ptr<DrawObject> polygonShape(double w, int points)
{
    return std::make_unique<PolygonObject>(QSizeF(w, w), PolygonObject::Kind::Polygon, points, 0);
}

std::unique_ptr<DrawObject> starShape(double w, int points, int sharpness)
{
    return std::make_unique<PolygonObject>(QSizeF(w, w), PolygonObject::Kind::Star, points, sharpness);
}

std::unique_ptr<DrawObject> pieShape(const QSizeF& size, double start, double end)
{
    auto e = std::make_unique<EllipseObject>(size);
    e->setKind(EllipseObject::Kind::Pie);
    e->setAngles(start, end);
    return e;
}

// --- Bausteine der Gruppen ------------------------------------------------------------------------------------------

QPainterPath heartParam(double sx, double sy, double bottom = 1.0)
{
    return param([=](double t) {
        const double a = 2 * kPi * t;
        const double x = 16 * std::pow(std::sin(a), 3);
        double y = -(13 * std::cos(a) - 5 * std::cos(2 * a) - 2 * std::cos(3 * a) - std::cos(4 * a));
        if (y > 0)
            y *= bottom;
        return QPointF(50 + x * 3 * sx, 50 + y * 3 * sy);
    });
}

// Herz aus zwei Kreisen und den Tangenten an die Spitze
QPainterPath heartCircles(double r, double spread, double tipY)
{
    const QPointF c1(50 - spread, 40), c2(50 + spread, 40), tip(50, tipY);
    const QPointF t1 = tangentPoint(tip, c1, r, 1), t2 = tangentPoint(tip, c2, r, -1);
    return unite({circle(c1, r), circle(c2, r), poly({t1, c1, QPointF(50, 40), c2, t2, tip})});
}

QPainterPath dropParam(double m, double sx)
{
    return param([=](double t) {
        const double a = 2 * kPi * t;
        return QPointF(50 + 40 * sx * std::sin(a) * std::pow(std::abs(std::sin(a / 2)), m), 50 - 50 * std::cos(a));
    });
}

QPainterPath gearPath(int teeth, double ro, double ri, double tipShare, double hole, bool soft)
{
    QPainterPath outer;
    if (soft) {
        outer = polar([=](double deg) {
            const double phase = std::fmod(deg * teeth / 360.0 + 0.25, 1.0);
            const double bump = std::pow(std::max(0.0, std::cos(2 * kPi * (phase - 0.25))), 0.8);
            return ri + (ro - ri) * bump;
        });
    } else {
        QPolygonF p;
        const double step = 360.0 / teeth;
        for (int i = 0; i < teeth; ++i) {
            const double a = i * step;
            const double tipHalf = step * tipShare / 2.0, baseHalf = step * (tipShare + 0.18) / 2.0;
            p << at(kC, ri, a - baseHalf) << at(kC, ro, a - tipHalf) << at(kC, ro, a + tipHalf) << at(kC, ri, a + baseHalf);
            for (int k = 1; k < 4; ++k)
                p << at(kC, ri, a + baseHalf + (step - 2 * baseHalf) * k / 4.0);
        }
        outer = rounded(p, 0.12);
    }
    if (hole > 0)
        outer.addPath(circle(kC, hole));
    return outer;
}

QPainterPath asteriskPath(int arms, double length, double thick, int tip /*0 rund, 1 gerade, 2 spitz*/)
{
    QList<QPainterPath> parts;
    for (int i = 0; i < arms; ++i) {
        QPainterPath arm;
        if (tip == 2) {
            arm = poly({QPointF(50, 50 - length), QPointF(50 + thick / 2, 50 - length * 0.45), QPointF(50, 50 + thick * 0.2),
                        QPointF(50 - thick / 2, 50 - length * 0.45)});
        } else if (tip == 1) {
            arm = rect(50 - thick / 2, 50 - length, thick, length);
        } else {
            arm = rrect(50 - thick / 2, 50 - length, thick, length + thick / 2, thick / 2);
        }
        parts << rotated(arm, 360.0 * i / arms);
    }
    parts << circle(kC, thick * 0.62);
    return unite(parts);
}

QPainterPath flowerPath(int petals, double dist, double petalR, double core, double hole)
{
    QList<QPainterPath> parts;
    for (int i = 0; i < petals; ++i)
        parts << circle(at(kC, dist, 360.0 * i / petals), petalR);
    parts << circle(kC, core);
    QPainterPath f = unite(parts);
    if (hole > 0)
        f = minus(f, circle(kC, hole));
    return f;
}

QPainterPath daisyPath(int petals, double length, double width, double core)
{
    QList<QPainterPath> parts;
    for (int i = 0; i < petals; ++i)
        parts << rotated(ellipse(QPointF(50, 50 - length / 2), width / 2, length / 2), 360.0 * i / petals);
    parts << circle(kC, core);
    return unite(parts);
}

// Wolke aus Kreisen (x, y, r), unten gerade abgeschnitten (bottom <= 0: rundum Kreise)
QPainterPath cloudPath(QList<std::array<double, 3>> puffs, double bottom)
{
    QList<QPainterPath> parts;
    for (const auto& p : puffs)
        parts << circle(QPointF(p[0], p[1]), p[2]);
    if (bottom <= 0)
        return unite(parts);
    std::sort(puffs.begin(), puffs.end(), [](const auto& a, const auto& b) { return a[0] < b[0]; });
    // Füllung zwischen den Mittelpunkten, oben bei der tiefsten Mitte: ihre Ecken liegen in den äusseren Kreisen
    double top = 0;
    for (const auto& p : puffs)
        top = std::max(top, p[1]);
    parts << rect(puffs.first()[0], top, puffs.last()[0] - puffs.first()[0], bottom - top + 5);
    // Täler zwischen den Kreisen über der Füllung bleiben sonst als kleine Löcher offen
    return pathops::withoutHoles(meet(unite(parts), rect(-50, -50, 200, bottom + 50)));
}

// --- Bibliothek -------------------------------------------------------------------------------------------------------

struct Def {
    Item item;
    Maker make; // leer: Eintrag von Etappe B1 (baut SimpleElements.cpp)
};

struct Library {
    QList<Def> defs;
    QHash<QString, int> index;
    QList<Item> items;
    void add(const QString& id, const QString& group, const QString& name, const char* english, const char* keywords, Maker make)
    {
        if (id.isEmpty() || index.contains(id))
            return;
        index.insert(id, int(defs.size()));
        defs.append(Def{Item{id, group, name, QString::fromLatin1(english), QString::fromLatin1(keywords)}, std::move(make)});
    }
    // Eintrag von Etappe B1: Name und Suchwörter kommen aus SimpleElements.cpp, english zählt in der Suche wie der Name
    void old(const QString& id, const QString& group, const char* english = "")
    {
        if (id.isEmpty() || index.contains(id))
            return;
        index.insert(id, int(defs.size()));
        defs.append(Def{Item{id, group, {}, QString::fromLatin1(english), {}}, {}});
    }
    void finish()
    {
        for (const Def& d : std::as_const(defs))
            items << d.item;
    }
};

enum G { Basic, Polygons, Stars, Arrows, Flow, Callouts, Clouds, Hearts, Banners, Drops, Gears, Asterisks, Flowers, Abstract, Crosses, Outlines, GroupCount };

QString shapeGroup(int g)
{
    switch (g) {
    case Basic: return SimpleSidebar::tr("Einfache Formen");
    case Polygons: return SimpleSidebar::tr("Polygone");
    case Stars: return SimpleSidebar::tr("Sterne und Siegel");
    case Arrows: return SimpleSidebar::tr("Pfeile");
    case Flow: return SimpleSidebar::tr("Flussdiagramm");
    case Callouts: return SimpleSidebar::tr("Sprechblasen");
    case Clouds: return SimpleSidebar::tr("Wolken");
    case Hearts: return SimpleSidebar::tr("Herzen");
    case Banners: return SimpleSidebar::tr("Banner und Bänder");
    case Drops: return SimpleSidebar::tr("Tropfen", "Gruppe von Formen");
    case Gears: return SimpleSidebar::tr("Zahnräder");
    case Asterisks: return SimpleSidebar::tr("Sternkreuze");
    case Flowers: return SimpleSidebar::tr("Blumen und organische Formen");
    case Abstract: return SimpleSidebar::tr("Abstrakte Formen");
    case Crosses: return SimpleSidebar::tr("Kreuze und Plus");
    case Outlines: return SimpleSidebar::tr("Rahmenformen");
    default: return {};
    }
}

void addBasic(Library& lib)
{
    const QString g = shapeGroup(Basic);
    lib.old(QStringLiteral("rect"), g, "rectangle");
    lib.old(QStringLiteral("roundrect"), g, "rounded rectangle");
    lib.old(QStringLiteral("circle"), g, "circle");
    lib.old(QStringLiteral("triangle"), g, "triangle");
    lib.add(QStringLiteral("shape-square"), g, SimpleSidebar::tr("Quadrat"), "square", "box",
            [](double w) { return std::make_unique<RectangleObject>(QSizeF(w, w)); });
    lib.add(QStringLiteral("shape-square-round"), g, SimpleSidebar::tr("Abgerundetes Quadrat"), "rounded square", "app icon",
            [](double w) { return roundRect(QSizeF(w, w), w * 0.16); });
    lib.add(QStringLiteral("shape-pill"), g, SimpleSidebar::tr("Kapsel"), "pill capsule", "button stadium rounded",
            [](double w) { return roundRect(QSizeF(w, w * 0.46), w * 0.23); });
    lib.add(QStringLiteral("shape-ellipse"), g, SimpleSidebar::tr("Ellipse"), "ellipse", "oval",
            [](double w) { return std::make_unique<EllipseObject>(QSizeF(w, w * 0.62)); });
    lib.add(QStringLiteral("shape-triangle-down"), g, SimpleSidebar::tr("Dreieck nach unten"), "triangle down", "inverted",
            exact([] { return poly({{0, 0}, {100, 0}, {50, 86.6}}); }));
    lib.add(QStringLiteral("shape-triangle-right"), g, SimpleSidebar::tr("Dreieck nach rechts"), "triangle right", "play",
            exact([] { return poly({{0, 0}, {86.6, 50}, {0, 100}}); }));
    for (const char* name : {"Rechtwinkliges Dreieck", "Raute", "Parallelogramm", "Trapez"})
        lib.old(perfectId(name), g);
    lib.add(QStringLiteral("shape-trapezoid-down"), g, SimpleSidebar::tr("Trapez umgekehrt"), "inverted trapezoid", "",
            exact([] { return poly({{0, 0}, {100, 0}, {78, 60}, {22, 60}}); }));
    lib.add(QStringLiteral("shape-semicircle"), g, SimpleSidebar::tr("Halbkreis"), "semicircle half circle", "dome",
            [](double w) { return pieShape(QSizeF(w, w), 0, 180); });
    lib.add(QStringLiteral("shape-quarter"), g, SimpleSidebar::tr("Viertelkreis"), "quarter circle", "",
            [](double w) { return pieShape(QSizeF(w * 2, w * 2), 90, 180); });
    lib.add(QStringLiteral("shape-pie"), g, SimpleSidebar::tr("Kreis mit Ausschnitt"), "pie", "pacman wedge",
            [](double w) { return pieShape(QSizeF(w, w), 45, 315); });
    lib.add(QStringLiteral("shape-arch"), g, SimpleSidebar::tr("Bogen"), "arch", "door window", exact([] {
                QPainterPath p;
                p.moveTo(0, 130);
                p.lineTo(0, 50);
                p.arcTo(QRectF(0, 0, 100, 100), 180, -180);
                p.lineTo(100, 130);
                p.closeSubpath();
                return p;
            }));
    lib.add(QStringLiteral("shape-tab"), g, SimpleSidebar::tr("Reiter"), "tab", "rounded top",
            [](double w) { return cornerRect(QSizeF(w, w * 0.7), {w * 0.22, w * 0.22, 0, 0}, RectangleObject::CornerType::Round); });
    lib.add(QStringLiteral("shape-leaf-rect"), g, SimpleSidebar::tr("Blattecken"), "leaf corners", "rounded opposite",
            [](double w) { return cornerRect(QSizeF(w, w), {w * 0.5, 0, w * 0.5, 0}, RectangleObject::CornerType::Round); });
    lib.add(QStringLiteral("shape-chamfer"), g, SimpleSidebar::tr("Rechteck mit Fasen"), "chamfered rectangle", "bevel cut corners",
            [](double w) { return cornerRect(QSizeF(w, w * 0.62), {w * 0.12, w * 0.12, w * 0.12, w * 0.12}, RectangleObject::CornerType::Chamfer); });
    lib.add(QStringLiteral("shape-ticket"), g, SimpleSidebar::tr("Ticket"), "ticket", "coupon voucher",
            [](double w) { return cornerRect(QSizeF(w, w * 0.5), {w * 0.08, w * 0.08, w * 0.08, w * 0.08}, RectangleObject::CornerType::Scallop); });
    lib.add(QStringLiteral("shape-cut-corner"), g, SimpleSidebar::tr("Rechteck mit schräger Ecke"), "snipped corner rectangle", "",
            [](double w) { return cornerRect(QSizeF(w, w * 0.7), {0, w * 0.22, 0, 0}, RectangleObject::CornerType::Chamfer); });
    lib.add(QStringLiteral("shape-crescent"), g, SimpleSidebar::tr("Mondsichel"), "crescent moon", "night",
            smooth([] { return minus(circle(kC, 50), circle(QPointF(70, 38), 42)); }));
    lib.add(QStringLiteral("shape-lens"), g, SimpleSidebar::tr("Linse"), "lens vesica", "eye",
            smooth([] { return rotated(meet(circle(QPointF(25, 50), 50), circle(QPointF(75, 50), 50)), 90); }));
    for (const char* name : {"Zylinder", "Würfel", "Blitz"})
        lib.old(perfectId(name), g);
    lib.add(QStringLiteral("shape-bar"), g, SimpleSidebar::tr("Streifen", "Form"), "stripe bar", "band line block",
            [](double w) { return std::make_unique<RectangleObject>(QSizeF(w, w * 0.18)); });
    lib.add(QStringLiteral("shape-rect-tall"), g, SimpleSidebar::tr("Rechteck hoch"), "portrait rectangle", "tall",
            [](double w) { return std::make_unique<RectangleObject>(QSizeF(w * 0.62, w)); });
}

void addPolygons(Library& lib)
{
    const QString g = shapeGroup(Polygons);
    struct P {
        int n;
        QString name;
        const char* english;
    };
    const QList<P> list{
        {3, SimpleSidebar::tr("Dreieck"), "triangle"},     {4, SimpleSidebar::tr("Raute"), "diamond"},
        {5, SimpleSidebar::tr("Fünfeck"), "pentagon"},     {6, SimpleSidebar::tr("Sechseck"), "hexagon"},
        {7, SimpleSidebar::tr("Siebeneck"), "heptagon"},   {8, SimpleSidebar::tr("Achteck"), "octagon"},
        {9, SimpleSidebar::tr("Neuneck"), "nonagon"},      {10, SimpleSidebar::tr("Zehneck"), "decagon"},
        {11, SimpleSidebar::tr("Elfeck"), "hendecagon"},   {12, SimpleSidebar::tr("Zwölfeck"), "dodecagon"},
    };
    lib.old(QStringLiteral("polygon"), g, "polygon");
    for (const P& p : list) {
        if (p.n < 6)
            continue; // Drei- und Viereck bei den einfachen Formen, das Fünfeck ist das «Vieleck» von Etappe B1
        if (p.n == 6)
            lib.old(perfectId("Sechseck"), g);
        if (p.n == 8)
            lib.old(perfectId("Achteck"), g);
        const QString name = p.n == 6 ? SimpleSidebar::tr("Sechseck hochkant") : p.n == 8 ? SimpleSidebar::tr("Achteck auf der Spitze") : p.name;
        const int n = p.n;
        lib.add(QStringLiteral("shape-poly-%1").arg(n), g, name, p.english, "polygon regular", [n](double w) { return polygonShape(w, n); });
    }
    for (const P& p : list) {
        const int n = p.n;
        lib.add(QStringLiteral("shape-poly-round-%1").arg(n), g, SimpleSidebar::tr("%1 abgerundet").arg(p.name),
                n == 3 ? "rounded triangle" : n == 4 ? "rounded diamond" : "rounded polygon", p.english, exact([n] {
                    return rounded(regular(n, 50, n == 4 ? 0.0 : (n % 2 == 0 ? 180.0 / n : 0.0)), n <= 4 ? 0.2 : 0.3);
                }));
    }
}

void addStars(Library& lib)
{
    const QString g = shapeGroup(Stars);
    lib.old(QStringLiteral("star"), g, "star");
    struct S {
        const char* id;
        int points;
        int sharpness;
        int variant; // 0 normal, 1 breit, 2 schlank
    };
    const S stars[] = {{"shape-star-4", 4, 62, 0},  {"shape-star-5-fat", 5, 32, 1}, {"shape-star-6", 6, 45, 0},
                       {"shape-star-6-slim", 6, 66, 2}, {"shape-star-7", 7, 45, 0},  {"shape-star-8", 8, 42, 0},
                       {"shape-star-8-slim", 8, 70, 2}, {"shape-star-10", 10, 36, 0}, {"shape-star-12", 12, 30, 0},
                       {"shape-star-16", 16, 22, 0}, {"shape-star-20", 20, 18, 0}, {"shape-star-24", 24, 14, 0}};
    for (const S& s : stars) {
        const QString base = SimpleSidebar::tr("Stern mit %1 Zacken").arg(s.points);
        const QString name = s.variant == 1 ? SimpleSidebar::tr("%1, breit").arg(base) : s.variant == 2 ? SimpleSidebar::tr("%1, schlank").arg(base) : base;
        const int points = s.points, sharp = s.sharpness;
        lib.add(QString::fromLatin1(s.id), g, name, "star", "points", [points, sharp](double w) { return starShape(w, points, sharp); });
    }
    for (const char* name : {"Stern (5 Zacken)", "Stern (8 Zacken)", "Explosion", "Siegel"})
        lib.old(perfectId(name), g);
    auto sparkle = [](double pull) {
        return [pull] {
            QPainterPath p;
            const QPointF tips[] = {{50, 0}, {100, 50}, {50, 100}, {0, 50}};
            p.moveTo(tips[0]);
            for (int i = 0; i < 4; ++i) {
                const QPointF a = tips[i], b = tips[(i + 1) % 4];
                p.cubicTo(a + (kC - a) * pull, b + (kC - b) * pull, b);
            }
            p.closeSubpath();
            return p;
        };
    };
    lib.add(QStringLiteral("shape-sparkle"), g, SimpleSidebar::tr("Funkeln"), "sparkle twinkle", "glitter shine star magic", exact(sparkle(0.55)));
    lib.add(QStringLiteral("shape-sparkle-slim"), g, SimpleSidebar::tr("Funkeln schlank"), "sparkle slim", "glitter shine star", exact(sparkle(0.75)));
    for (int n : {5, 6, 8}) {
        lib.add(QStringLiteral("shape-star-round-%1").arg(n), g, SimpleSidebar::tr("Stern mit %1 Zacken, abgerundet").arg(n), "rounded star", "soft",
                exact([n] { return rounded(starPoly(n, 50, n == 5 ? 24 : 28), 0.24); }));
    }
    struct B {
        const char* id;
        QString name;
        int points;
        quint32 seed;
        double jitter;
    };
    const B bursts[] = {{"shape-burst-1", SimpleSidebar::tr("Explosion gezackt"), 12, 3, 0.1},
                        {"shape-burst-2", SimpleSidebar::tr("Explosion unregelmässig"), 16, 7, 0.16},
                        {"shape-burst-3", SimpleSidebar::tr("Knall"), 10, 11, 0.22}};
    for (const B& b : bursts) {
        const int points = b.points;
        const quint32 seed = b.seed;
        const double jitter = b.jitter;
        lib.add(QString::fromLatin1(b.id), g, b.name, "burst explosion bang", "boom comic sale", exact([points, seed, jitter] {
                    Rng rng(seed);
                    QPolygonF p;
                    for (int i = 0; i < 2 * points; ++i) {
                        const double deg = 180.0 * (i + rng.range(-0.18, 0.18)) / points;
                        const double r = i % 2 ? 50 * rng.range(0.52, 0.52 + jitter) : 50 * rng.range(1.0 - jitter, 1.0);
                        p << at(kC, r, deg);
                    }
                    return poly(p);
                }));
    }
    lib.add(QStringLiteral("shape-sunburst-24"), g, SimpleSidebar::tr("Strahlenkranz"), "sunburst", "starburst badge price",
            exact([] { return poly(starPoly(24, 50, 41)); }));
    lib.add(QStringLiteral("shape-sunburst-36"), g, SimpleSidebar::tr("Preisstern"), "price burst", "starburst badge sale",
            exact([] { return poly(starPoly(36, 50, 44)); }));
    for (int n : {12, 16, 20, 24}) {
        lib.add(QStringLiteral("shape-seal-%1").arg(n), g, SimpleSidebar::tr("Siegel mit %1 Bögen").arg(n), "seal scalloped", "badge stamp rosette",
                smooth([n] { return polar([n](double deg) { return 50 - 5 * (1 - std::sqrt(std::abs(std::sin(rad(deg) * n / 2.0)))); }); }));
    }
    for (int n : {12, 20}) {
        lib.add(QStringLiteral("shape-seal-wave-%1").arg(n), g, SimpleSidebar::tr("Wellensiegel mit %1 Wellen").arg(n), "wavy seal", "badge",
                smooth([n] { return polar([n](double deg) { return 46 + 4 * std::cos(rad(deg) * n); }); }));
    }
    auto rosette = [](bool notch) {
        return [notch] {
            const QPointF c(50, 38);
            QPainterPath seal = polar([](double deg) { return 36 - 5 * (1 - std::sqrt(std::abs(std::sin(rad(deg) * 9.0)))); }, 720, c);
            QPainterPath left = notch ? poly({{30, 52}, {46, 60}, {38, 100}, {29, 90}, {20, 96}}) : poly({{30, 52}, {46, 60}, {36, 100}, {20, 94}});
            QPainterPath right = mirrored(left);
            right = moved(right, 100 - right.boundingRect().right() - left.boundingRect().left(), 0);
            return unite({seal, left, right});
        };
    };
    lib.add(QStringLiteral("shape-rosette"), g, SimpleSidebar::tr("Rosette"), "rosette award", "badge ribbon prize medal", smooth(rosette(false)));
    lib.add(QStringLiteral("shape-rosette-2"), g, SimpleSidebar::tr("Rosette mit Band"), "rosette ribbon", "award badge prize medal winner",
            smooth(rosette(true)));
}

void addArrows(Library& lib)
{
    const QString g = shapeGroup(Arrows);
    lib.old(QStringLiteral("arrow"), g, "arrow");
    for (const char* name : {"Pfeil nach links", "Pfeil nach oben", "Pfeil nach unten", "Doppelpfeil waagrecht", "Doppelpfeil senkrecht", "Vierfachpfeil"})
        lib.old(perfectId(name), g);
    lib.add(QStringLiteral("shape-arrow-slim"), g, SimpleSidebar::tr("Pfeil schmal"), "slim arrow", "right thin",
            exact([] { return poly({{0, 44}, {72, 44}, {72, 30}, {100, 50}, {72, 70}, {72, 56}, {0, 56}}); }));
    lib.add(QStringLiteral("shape-arrow-wide"), g, SimpleSidebar::tr("Pfeil breit"), "wide arrow", "right fat",
            exact([] { return poly({{0, 25}, {52, 25}, {52, 0}, {100, 50}, {52, 100}, {52, 75}, {0, 75}}); }));
    lib.add(QStringLiteral("shape-arrow-notched"), g, SimpleSidebar::tr("Pfeil mit Kerbe"), "notched arrow", "swallow tail right",
            exact([] { return poly({{0, 25}, {60, 25}, {60, 5}, {100, 50}, {60, 95}, {60, 75}, {0, 75}, {16, 50}}); }));
    lib.add(QStringLiteral("shape-arrow-pentagon"), g, SimpleSidebar::tr("Wegweiser"), "pentagon arrow", "signpost home plate tag step",
            exact([] { return poly({{0, 0}, {76, 0}, {100, 25}, {76, 50}, {0, 50}}); }));
    lib.add(QStringLiteral("shape-arrow-pentagon-left"), g, SimpleSidebar::tr("Wegweiser links"), "pentagon arrow left", "signpost",
            exact([] { return poly({{24, 0}, {100, 0}, {100, 50}, {24, 50}, {0, 25}}); }));
    const QPainterPath chevron = poly({{0, 0}, {52, 0}, {100, 45}, {52, 90}, {0, 90}, {46, 45}});
    struct C {
        const char* id;
        QString name;
        double angle;
    };
    const C chevrons[] = {{"shape-chevron-right", SimpleSidebar::tr("Winkel nach rechts"), 0},
                          {"shape-chevron-left", SimpleSidebar::tr("Winkel nach links"), 180},
                          {"shape-chevron-up", SimpleSidebar::tr("Winkel nach oben"), -90},
                          {"shape-chevron-down", SimpleSidebar::tr("Winkel nach unten"), 90}};
    for (const C& c : chevrons) {
        const double angle = c.angle;
        lib.add(QString::fromLatin1(c.id), g, c.name, "chevron", "arrow step", exact([chevron, angle] { return rotated(chevron, angle, QPointF(50, 45)); }));
    }
    lib.add(QStringLiteral("shape-chevron-double"), g, SimpleSidebar::tr("Doppelwinkel"), "double chevron", "fast forward arrows",
            exact([chevron] {
                QPainterPath p = scaled(chevron, 0.8, 1.0, QPointF(0, 0));
                p.addPath(moved(p, 56, 0));
                return p;
            }));
    lib.add(QStringLiteral("shape-arrow-rounded"), g, SimpleSidebar::tr("Pfeil abgerundet"), "rounded arrow", "soft right",
            exact([] { return rounded(QPolygonF(QList<QPointF>{{0, 28}, {55, 28}, {55, 4}, {100, 50}, {55, 96}, {55, 72}, {0, 72}}), 0.16); }));
    lib.add(QStringLiteral("shape-arrow-curved-up"), g, SimpleSidebar::tr("Bogenpfeil nach oben"), "curved arrow up", "bend turn", smooth([] {
                QPainterPath s;
                s.moveTo(0, 95);
                s.cubicTo(10, 40, 45, 20, 100, 22);
                return arrowAlong(s, 18, 30, 50);
            }));
    lib.add(QStringLiteral("shape-arrow-curved-down"), g, SimpleSidebar::tr("Bogenpfeil nach unten"), "curved arrow down", "bend turn", smooth([] {
                QPainterPath s;
                s.moveTo(0, 25);
                s.cubicTo(30, 0, 80, 10, 96, 90);
                return arrowAlong(s, 18, 30, 50);
            }));
    lib.add(QStringLiteral("shape-arrow-uturn"), g, SimpleSidebar::tr("Wendepfeil"), "u-turn arrow", "return back undo", smooth([] {
                QPainterPath s;
                s.moveTo(20, 100);
                s.lineTo(20, 45);
                s.arcTo(QRectF(20, 10, 56, 56), 180, -180);
                s.lineTo(76, 75);
                return arrowAlong(s, 18, 26, 46);
            }));
    lib.add(QStringLiteral("shape-arrow-circular"), g, SimpleSidebar::tr("Kreispfeil"), "circular arrow", "refresh reload repeat cycle", smooth([] {
                QPainterPath s;
                s.arcMoveTo(QRectF(10, 10, 80, 80), 120);
                s.arcTo(QRectF(10, 10, 80, 80), 120, 280);
                return arrowAlong(s, 15, 22, 40);
            }));
    lib.add(QStringLiteral("shape-arrow-cycle"), g, SimpleSidebar::tr("Kreislauf"), "cycle arrows", "recycle sync loop", smooth([] {
                QPainterPath a;
                a.arcMoveTo(QRectF(10, 10, 80, 80), 200);
                a.arcTo(QRectF(10, 10, 80, 80), 200, 140);
                QPainterPath b;
                b.arcMoveTo(QRectF(10, 10, 80, 80), 20);
                b.arcTo(QRectF(10, 10, 80, 80), 20, 140);
                return unite({arrowAlong(a, 13, 20, 34), arrowAlong(b, 13, 20, 34)});
            }));
    lib.add(QStringLiteral("shape-arrow-corner"), g, SimpleSidebar::tr("Winkelpfeil"), "corner arrow", "bent turn right", smooth([] {
                QPainterPath s;
                s.moveTo(14, 100);
                s.lineTo(14, 30);
                s.lineTo(100, 30);
                return arrowAlong(s, 20, 30, 56);
            }));
    lib.add(QStringLiteral("shape-arrow-diagonal"), g, SimpleSidebar::tr("Pfeil schräg"), "diagonal arrow", "up right growth", exact([] {
                return rotated(poly({{0, 40}, {62, 40}, {62, 20}, {100, 50}, {62, 80}, {62, 60}, {0, 60}}), -45);
            }));
    lib.add(QStringLiteral("shape-arrow-zigzag"), g, SimpleSidebar::tr("Zickzackpfeil"), "zigzag arrow", "growth trend", smooth([] {
                QPainterPath s;
                s.moveTo(0, 90);
                s.lineTo(30, 55);
                s.lineTo(50, 72);
                s.lineTo(100, 15);
                return arrowAlong(s, 12, 24, 36);
            }));
    lib.add(QStringLiteral("shape-arrow-double-slim"), g, SimpleSidebar::tr("Doppelpfeil schmal"), "slim double arrow", "left right both",
            exact([] { return poly({{0, 50}, {24, 28}, {24, 44}, {76, 44}, {76, 28}, {100, 50}, {76, 72}, {76, 56}, {24, 56}, {24, 72}}); }));
    lib.add(QStringLiteral("shape-arrow-split"), g, SimpleSidebar::tr("Pfeil geteilt"), "split arrow", "fork branch", smooth([] {
                QPainterPath a, b;
                a.moveTo(0, 50);
                a.lineTo(40, 50);
                a.cubicTo(60, 50, 64, 18, 100, 16);
                b.moveTo(0, 50);
                b.lineTo(40, 50);
                b.cubicTo(60, 50, 64, 82, 100, 84);
                return unite({arrowAlong(a, 12, 20, 32), arrowAlong(b, 12, 20, 32)});
            }));
}

void addFlow(Library& lib)
{
    const QString g = shapeGroup(Flow);
    for (int k : perfect::kinds(perfect::Category::Flowchart))
        lib.old(QStringLiteral("perfect-%1").arg(k), g);
    const char* kw = "flowchart diagram process";
    lib.add(QStringLiteral("shape-flow-card"), g, SimpleSidebar::tr("Karte"), "card punch card", kw,
            exact([] { return poly({{16, 0}, {100, 0}, {100, 62}, {0, 62}, {0, 16}}); }));
    lib.add(QStringLiteral("shape-flow-tape"), g, SimpleSidebar::tr("Lochstreifen"), "punched tape", kw, smooth([] { return sineBand(7, 48, 1, 8); }));
    lib.add(QStringLiteral("shape-flow-delay"), g, SimpleSidebar::tr("Verzögerung"), "delay", kw,
            [](double w) { return cornerRect(QSizeF(w, w * 0.62), {0, w * 0.31, w * 0.31, 0}, RectangleObject::CornerType::Round); });
    lib.add(QStringLiteral("shape-flow-display"), g, SimpleSidebar::tr("Anzeige"), "display", kw, exact([] {
                QPainterPath p;
                p.moveTo(0, 31);
                p.lineTo(18, 0);
                p.lineTo(80, 0);
                p.arcTo(QRectF(60, 0, 40, 62), 90, -180);
                p.lineTo(18, 62);
                p.closeSubpath();
                return p;
            }));
    lib.add(QStringLiteral("shape-flow-manual"), g, SimpleSidebar::tr("Manuelle Verarbeitung"), "manual operation", kw,
            exact([] { return poly({{0, 0}, {100, 0}, {80, 62}, {20, 62}}); }));
    lib.add(QStringLiteral("shape-flow-stored"), g, SimpleSidebar::tr("Gespeicherte Daten"), "stored data", kw, exact([] {
                QPainterPath p;
                p.moveTo(16, 0);
                p.lineTo(100, 0);
                p.quadTo(76, 31, 100, 62);
                p.lineTo(16, 62);
                p.quadTo(-8, 31, 16, 0);
                p.closeSubpath();
                return p;
            }));
    lib.add(QStringLiteral("shape-flow-merge"), g, SimpleSidebar::tr("Zusammenführung"), "merge", kw, exact([] { return poly({{0, 0}, {100, 0}, {50, 80}}); }));
    lib.add(QStringLiteral("shape-flow-documents"), g, SimpleSidebar::tr("Mehrere Dokumente"), "multiple documents", kw, smooth([] {
                auto doc = [](double x, double y) {
                    QPainterPath p;
                    p.moveTo(x, y);
                    p.lineTo(x + 80, y);
                    p.lineTo(x + 80, y + 44);
                    p.cubicTo(x + 60, y + 34, x + 30, y + 60, x, y + 48);
                    p.closeSubpath();
                    return p;
                };
                // Vorne ganz, dahinter nur die Ränder, die hervorschauen (mit Spalt)
                auto grown = [](const QPainterPath& p) { return unite({p, stroked(p, 5.0, Qt::FlatCap, Qt::MiterJoin)}); };
                const QPainterPath front = doc(0, 18), middle = doc(10, 9), back = doc(20, 0);
                QPainterPath p = front;
                p.addPath(minus(middle, grown(front)));
                p.addPath(minus(back, grown(unite({front, middle}))));
                return p;
            }));
    lib.add(QStringLiteral("shape-flow-loop"), g, SimpleSidebar::tr("Schleifenbegrenzung"), "loop limit", kw,
            [](double w) { return cornerRect(QSizeF(w, w * 0.62), {w * 0.14, w * 0.14, 0, 0}, RectangleObject::CornerType::Chamfer); });
    lib.add(QStringLiteral("shape-flow-direct"), g, SimpleSidebar::tr("Direktzugriffsspeicher"), "direct access storage drum", kw, exact([] {
                QPainterPath p;
                p.moveTo(14, 0);
                p.lineTo(86, 0);
                p.arcTo(QRectF(72, 0, 28, 62), 90, -180);
                p.lineTo(14, 62);
                p.arcTo(QRectF(0, 0, 28, 62), 270, -180);
                p.closeSubpath();
                return p;
            }));
    lib.add(QStringLiteral("shape-flow-sum"), g, SimpleSidebar::tr("Summierstelle"), "summing junction", kw, smooth([] {
                return minus(circle(kC, 50), unite({rotated(rect(46.5, 0, 7, 100), 45), rotated(rect(46.5, 0, 7, 100), -45)}));
            }));
    lib.add(QStringLiteral("shape-flow-or"), g, SimpleSidebar::tr("Oder"), "or junction", kw,
            smooth([] { return minus(circle(kC, 50), unite({rect(46.5, 0, 7, 100), rect(0, 46.5, 100, 7)})); }));
    lib.add(QStringLiteral("shape-flow-sort"), g, SimpleSidebar::tr("Sortieren"), "sort", kw,
            exact([] { return minus(poly({{50, 0}, {100, 50}, {50, 100}, {0, 50}}), rect(0, 47, 100, 6)); }));
    lib.add(QStringLiteral("shape-flow-collate"), g, SimpleSidebar::tr("Sammeln"), "collate", kw,
            exact([] { return unite({poly({{0, 0}, {80, 0}, {40, 50}}), poly({{40, 50}, {80, 100}, {0, 100}})}); }));
    lib.add(QStringLiteral("shape-flow-internal"), g, SimpleSidebar::tr("Interner Speicher"), "internal storage", kw,
            exact([] { return minus(rect(0, 0, 100, 62), unite({rect(14, 0, 4, 62), rect(0, 14, 100, 4)})); }));
}

void addCallouts(Library& lib)
{
    const QString g = shapeGroup(Callouts);
    lib.old(perfectId("Rechteckige Legende"), g);
    lib.old(perfectId("Abgerundete Legende"), g);
    lib.old(QStringLiteral("callout"), g, "speech bubble");
    lib.old(perfectId("Gedankenblase"), g);
    const char* kw = "speech bubble callout talk chat comment";
    struct V {
        const char* id;
        const char* kind;
        QString name;
        QPointF glyph;
    };
    const V variants[] = {
        {"shape-callout-rect-right", "Rechteckige Legende", SimpleSidebar::tr("Sprechblase eckig, Spitze rechts"), {0.8, 1.4}},
        {"shape-callout-round-right", "Abgerundete Legende", SimpleSidebar::tr("Sprechblase abgerundet, Spitze rechts"), {0.8, 1.4}},
        {"shape-callout-oval-right", "Ovale Legende", SimpleSidebar::tr("Sprechblase oval, Spitze rechts"), {0.85, 1.35}},
        {"shape-callout-round-left", "Abgerundete Legende", SimpleSidebar::tr("Sprechblase abgerundet, Spitze links"), {-0.3, 0.75}},
        {"shape-callout-round-top", "Abgerundete Legende", SimpleSidebar::tr("Sprechblase abgerundet, Spitze oben"), {0.3, -0.45}},
    };
    for (const V& v : variants) {
        const char* kind = v.kind;
        const QPointF glyph = v.glyph;
        lib.add(QString::fromLatin1(v.id), g, v.name, "speech bubble", kw, [kind, glyph](double w) { return perfectShape(kind, QSizeF(w, w * 0.62), glyph); });
    }
    lib.add(QStringLiteral("shape-bubble-round"), g, SimpleSidebar::tr("Sprechblase rund"), "round speech bubble", kw,
            smooth([] { return unite({circle(QPointF(52, 42), 42), poly({{24, 64}, {10, 96}, {46, 80}})}); }));
    lib.add(QStringLiteral("shape-bubble-chat-left"), g, SimpleSidebar::tr("Chatblase links"), "chat bubble left", kw, smooth([] {
                QPainterPath tail;
                tail.moveTo(14, 36);
                tail.lineTo(14, 56);
                tail.quadTo(10, 64, 0, 68);
                tail.quadTo(18, 68, 28, 58);
                tail.closeSubpath();
                return unite({rrect(10, 0, 90, 62, 16), tail});
            }));
    lib.add(QStringLiteral("shape-bubble-chat-right"), g, SimpleSidebar::tr("Chatblase rechts"), "chat bubble right", kw, smooth([] {
                QPainterPath tail;
                tail.moveTo(14, 36);
                tail.lineTo(14, 56);
                tail.quadTo(10, 64, 0, 68);
                tail.quadTo(18, 68, 28, 58);
                tail.closeSubpath();
                return mirrored(unite({rrect(10, 0, 90, 62, 16), tail}));
            }));
    lib.add(QStringLiteral("shape-bubble-shout"), g, SimpleSidebar::tr("Ausruf"), "shout bubble", "exclamation burst yell comic", exact([] {
                Rng rng(5);
                QPolygonF p;
                const int n = 22;
                for (int i = 0; i < n; ++i) {
                    const double deg = 360.0 * i / n;
                    double r = i % 2 ? 36 : 48 + rng.range(-3, 3);
                    if (i == 13)
                        r = 70; // Spitze nach unten links
                    p << at(QPointF(50, 46), r * 1.12, r * 0.86, deg);
                }
                return poly(p);
            }));
    lib.add(QStringLiteral("shape-bubble-double"), g, SimpleSidebar::tr("Zwei Sprechblasen"), "two speech bubbles", "conversation dialogue", smooth([] {
                const QPainterPath a = unite({rrect(0, 0, 60, 38, 12), poly({{12, 34}, {8, 50}, {26, 36}})});
                const QPainterPath b = unite({rrect(40, 46, 60, 38, 12), poly({{88, 80}, {92, 96}, {74, 82}})});
                QPainterPath p = a;
                p.addPath(b);
                return p;
            }));
    lib.add(QStringLiteral("shape-bubble-square"), g, SimpleSidebar::tr("Sprechblase eckig, Spitze mittig"), "speech bubble center tail", kw,
            exact([] { return unite({rect(0, 0, 100, 60), poly({{40, 59}, {50, 80}, {60, 59}})}); }));
    lib.add(QStringLiteral("shape-bubble-oval-wide"), g, SimpleSidebar::tr("Sprechblase flach"), "flat speech bubble", kw,
            smooth([] { return unite({ellipse(QPointF(50, 23), 50, 23), poly({{30, 40}, {22, 60}, {44, 44}})}); }));
}

void addClouds(Library& lib)
{
    const QString g = shapeGroup(Clouds);
    using Puffs = QList<std::array<double, 3>>;
    struct Cl {
        Puffs puffs;
        double bottom;
    };
    const QList<Cl> clouds{
        {{{24, 54, 16}, {46, 40, 22}, {70, 46, 18}, {84, 56, 12}}, 66},
        {{{20, 56, 12}, {36, 46, 15}, {56, 38, 19}, {76, 48, 15}, {88, 58, 10}}, 64},
        {{{28, 50, 20}, {62, 44, 26}}, 68},
        {{{18, 58, 10}, {32, 50, 13}, {48, 42, 16}, {66, 44, 15}, {82, 54, 11}}, 62},
        {{{30, 46, 22}, {64, 52, 18}}, 66},
        {{{24, 56, 14}, {50, 40, 24}, {76, 56, 14}}, 68},
        {{{22, 60, 9}, {36, 52, 12}, {52, 46, 14}, {68, 50, 12}, {80, 58, 8}}, 64},
        {{{30, 50, 20}, {50, 30, 22}, {72, 46, 22}, {50, 58, 20}}, 0},
    };
    int i = 0;
    for (const Cl& c : clouds) {
        ++i;
        lib.add(QStringLiteral("shape-cloud-%1").arg(i), g, SimpleSidebar::tr("Wolke %1").arg(i), "cloud", "weather sky",
                smooth([c] { return cloudPath(c.puffs, c.bottom); }));
    }
    lib.add(QStringLiteral("shape-cloud-round"), g, SimpleSidebar::tr("Wolke rund"), "round cloud puffy", "weather thought", smooth([] {
                QList<QPainterPath> parts{ellipse(kC, 38, 26)};
                for (int k = 0; k < 9; ++k)
                    parts << circle(at(kC, 38, 26, 360.0 * k / 9 + 10), k % 2 ? 14 : 17);
                return unite(parts);
            }));
    lib.add(QStringLiteral("shape-cloud-rain"), g, SimpleSidebar::tr("Regenwolke"), "rain cloud", "weather drops", smooth([] {
                QPainterPath c = cloudPath({{24, 46, 14}, {48, 34, 22}, {74, 44, 15}}, 58);
                for (int k = 0; k < 3; ++k)
                    c.addPath(rotated(rrect(28 + k * 20, 68, 6, 18, 3), 15, QPointF(31 + k * 20, 77)));
                return c;
            }));
}

void addHearts(Library& lib)
{
    const QString g = shapeGroup(Hearts);
    const char* kw = "heart love valentine";
    lib.old(QStringLiteral("heart"), g, "heart");
    lib.add(QStringLiteral("shape-heart-classic"), g, SimpleSidebar::tr("Herz klassisch"), "classic heart", kw, smooth([] { return heartParam(1.0, 1.0); }));
    lib.add(QStringLiteral("shape-heart-wide"), g, SimpleSidebar::tr("Herz breit"), "wide heart", kw, smooth([] { return heartParam(1.3, 0.9); }));
    lib.add(QStringLiteral("shape-heart-slim"), g, SimpleSidebar::tr("Herz schmal"), "slim heart", kw, smooth([] { return heartParam(0.8, 1.05); }));
    lib.add(QStringLiteral("shape-heart-round"), g, SimpleSidebar::tr("Herz rund"), "round heart", kw, smooth([] { return heartCircles(24, 22, 96); }));
    lib.add(QStringLiteral("shape-heart-pointed"), g, SimpleSidebar::tr("Herz spitz"), "pointed heart", kw, smooth([] { return heartParam(0.95, 1.0, 1.35); }));
    lib.add(QStringLiteral("shape-heart-tilted"), g, SimpleSidebar::tr("Herz schräg"), "tilted heart", kw, smooth([] { return rotated(heartParam(1.0, 1.0), -16); }));
    lib.add(QStringLiteral("shape-heart-double"), g, SimpleSidebar::tr("Zwei Herzen"), "two hearts", kw, smooth([] {
                return unite({moved(scaled(heartParam(1, 1), 0.7, 0.7), -12, -6), moved(scaled(rotated(heartParam(1, 1), 14), 0.55, 0.55), 26, 16)});
            }));
    lib.add(QStringLiteral("shape-heart-broken"), g, SimpleSidebar::tr("Gebrochenes Herz"), "broken heart", "heartbreak sad", smooth([] {
                const QPainterPath h = heartParam(1.0, 1.0);
                QPolygonF crack{{50, 0}, {50, 22}, {42, 36}, {56, 50}, {44, 64}, {50, 100}};
                QPolygonF left = crack;
                left << QPointF(-10, 100) << QPointF(-10, 0);
                QPolygonF right = crack;
                right << QPointF(110, 100) << QPointF(110, 0);
                QPainterPath p = moved(rotated(meet(h, poly(left)), -6, QPointF(50, 90)), -3, 0);
                p.addPath(moved(rotated(meet(h, poly(right)), 6, QPointF(50, 90)), 3, 0));
                return p;
            }));
    lib.add(QStringLiteral("shape-heart-cutout"), g, SimpleSidebar::tr("Herz mit Herz"), "heart with heart cutout", kw,
            smooth([] { return minus(heartParam(1, 1), moved(scaled(heartParam(1, 1), 0.42, 0.42), 0, -4)); }));
    lib.add(QStringLiteral("shape-heart-swirl"), g, SimpleSidebar::tr("Herz geschwungen"), "swirly heart", kw, smooth([] {
                return QTransform(1, 0, 0.18, 1, -9, 0).map(heartParam(0.95, 1.0, 1.1));
            }));
    lib.add(QStringLiteral("shape-heart-pixel"), g, SimpleSidebar::tr("Pixelherz"), "pixel heart", "8-bit game retro", exact([] {
                static const char* rows[] = {".XX.XX.", "XXXXXXX", "XXXXXXX", ".XXXXX.", "..XXX..", "...X..."};
                QList<QPainterPath> parts;
                for (int y = 0; y < 6; ++y)
                    for (int x = 0; x < 7; ++x)
                        if (rows[y][x] == 'X')
                            parts << rect(x * 10, y * 10, 10.02, 10.02);
                return unite(parts);
            }));
    lib.add(QStringLiteral("shape-heart-three"), g, SimpleSidebar::tr("Drei Herzen"), "three hearts", kw, smooth([] {
                QPainterPath p = moved(scaled(heartParam(1, 1), 0.36, 0.36), -26, 10);
                p.addPath(moved(scaled(heartParam(1, 1), 0.46, 0.46), 0, -14));
                p.addPath(moved(scaled(heartParam(1, 1), 0.36, 0.36), 26, 10));
                return p;
            }));
}

void addBanners(Library& lib)
{
    const QString g = shapeGroup(Banners);
    lib.old(perfectId("Band"), g);
    lib.old(perfectId("Wellenband"), g);
    const char* kw = "banner ribbon label";
    lib.add(QStringLiteral("shape-ribbon-folded"), g, SimpleSidebar::tr("Band mit Falten"), "folded ribbon banner", kw, exact([] {
                // Mittelstück vorne, die Enden dahinter mit Kerbe; ein schmaler Spalt zeigt die Falte
                const QPainterPath front = rect(16, 0, 68, 28);
                const QPainterPath gap = rect(14.5, -2, 71, 31.5);
                QPainterPath p = front;
                p.addPath(minus(poly({{0, 9}, {24, 9}, {24, 37}, {0, 37}, {8, 23}}), gap));
                p.addPath(minus(poly({{100, 9}, {76, 9}, {76, 37}, {100, 37}, {92, 23}}), gap));
                return p;
            }));
    lib.add(QStringLiteral("shape-banner-notched"), g, SimpleSidebar::tr("Spruchband"), "notched banner", kw,
            exact([] { return poly({{0, 0}, {100, 0}, {92, 15}, {100, 30}, {0, 30}, {8, 15}}); }));
    lib.add(QStringLiteral("shape-banner-curved"), g, SimpleSidebar::tr("Bogenband"), "curved banner arc ribbon", kw, smooth([] {
                QPolygonF p;
                const int n = 60;
                for (int i = 0; i <= n; ++i) {
                    const double t = double(i) / n, x = 100 * t;
                    p << QPointF(x, 14 - 14 * std::sin(kPi * t));
                }
                for (int i = n; i >= 0; --i) {
                    const double t = double(i) / n, x = 100 * t;
                    p << QPointF(x, 40 - 14 * std::sin(kPi * t));
                }
                return poly(p);
            }));
    lib.add(QStringLiteral("shape-pennant"), g, SimpleSidebar::tr("Wimpel"), "pennant", "flag triangle bunting",
            exact([] { return poly({{0, 0}, {100, 24}, {0, 48}}); }));
    lib.add(QStringLiteral("shape-flag-notched"), g, SimpleSidebar::tr("Fahne mit Schwalbenschwanz"), "swallowtail flag", "pennant",
            exact([] { return poly({{0, 0}, {100, 0}, {78, 26}, {100, 52}, {0, 52}}); }));
    lib.add(QStringLiteral("shape-bookmark"), g, SimpleSidebar::tr("Lesezeichen"), "bookmark", "tag save",
            exact([] { return poly({{0, 0}, {56, 0}, {56, 100}, {28, 76}, {0, 100}}); }));
    lib.add(QStringLiteral("shape-bookmark-round"), g, SimpleSidebar::tr("Lesezeichen rund"), "rounded bookmark", "tag",
            smooth([] { return unite({rrect(0, 0, 56, 40, 12), poly({{0, 20}, {56, 20}, {56, 100}, {28, 78}, {0, 100}})}); }));
    lib.add(QStringLiteral("shape-shield"), g, SimpleSidebar::tr("Wappen"), "shield", "crest badge coat of arms security", exact([] {
                QPainterPath p;
                p.moveTo(0, 0);
                p.lineTo(84, 0);
                p.lineTo(84, 46);
                p.cubicTo(84, 78, 60, 92, 42, 100);
                p.cubicTo(24, 92, 0, 78, 0, 46);
                p.closeSubpath();
                return p;
            }));
    lib.add(QStringLiteral("shape-shield-2"), g, SimpleSidebar::tr("Wappen geschwungen"), "curved shield", "crest badge", exact([] {
                QPainterPath p;
                p.moveTo(0, 8);
                p.quadTo(21, 14, 42, 0);
                p.quadTo(63, 14, 84, 8);
                p.lineTo(84, 50);
                p.cubicTo(84, 80, 58, 92, 42, 100);
                p.cubicTo(26, 92, 0, 80, 0, 50);
                p.closeSubpath();
                return p;
            }));
    lib.add(QStringLiteral("shape-tag"), g, SimpleSidebar::tr("Anhänger"), "tag", "price label sale hang", exact([] {
                QPainterPath p = poly({{24, 0}, {100, 0}, {100, 52}, {24, 52}, {0, 26}});
                p.addPath(circle(QPointF(22, 26), 6));
                return p;
            }));
    lib.add(QStringLiteral("shape-label"), g, SimpleSidebar::tr("Etikett"), "label", "vintage sticker",
            [](double w) { return cornerRect(QSizeF(w, w * 0.56), {w * 0.1, w * 0.1, w * 0.1, w * 0.1}, RectangleObject::CornerType::Scallop); });
    lib.add(QStringLiteral("shape-flag-wave"), g, SimpleSidebar::tr("Fahne"), "flag waving", "pole", smooth([] {
                QPainterPath p = rect(0, 0, 6, 100);
                QPolygonF f;
                for (int i = 0; i <= 40; ++i) {
                    const double t = i / 40.0;
                    f << QPointF(8 + 92 * t, 6 + 6 * std::sin(2 * kPi * t));
                }
                for (int i = 40; i >= 0; --i) {
                    const double t = i / 40.0;
                    f << QPointF(8 + 92 * t, 52 + 6 * std::sin(2 * kPi * t));
                }
                p.addPath(poly(f));
                return p;
            }));
    lib.add(QStringLiteral("shape-sign"), g, SimpleSidebar::tr("Hinweisschild"), "sign post", "direction arrow way",
            exact([] { return unite({poly({{0, 0}, {80, 0}, {100, 18}, {80, 36}, {0, 36}}), rect(18, 34, 8, 66)}); }));
    lib.add(QStringLiteral("shape-corner-ribbon"), g, SimpleSidebar::tr("Eckband"), "corner ribbon", "sash new",
            exact([] { return poly({{36, 0}, {64, 0}, {100, 36}, {100, 64}}); }));
    lib.add(QStringLiteral("shape-badge-ribbon"), g, SimpleSidebar::tr("Plakette mit Band"), "badge with ribbon", "award medal prize", smooth([] {
                return unite({circle(QPointF(50, 36), 34), poly({{30, 56}, {44, 66}, {34, 100}, {26, 90}, {16, 96}}),
                              poly({{70, 56}, {56, 66}, {66, 100}, {74, 90}, {84, 96}})});
            }));
}

void addDrops(Library& lib)
{
    const QString g = shapeGroup(Drops);
    const char* kw = "drop teardrop water";
    lib.add(QStringLiteral("shape-drop"), g, SimpleSidebar::tr("Tropfen"), "drop", kw, smooth([] { return dropParam(1.0, 1.0); }));
    lib.add(QStringLiteral("shape-drop-round"), g, SimpleSidebar::tr("Tropfen rund"), "round drop", kw, smooth([] { return dropParam(0.7, 1.1); }));
    lib.add(QStringLiteral("shape-drop-slim"), g, SimpleSidebar::tr("Tropfen schlank"), "slim drop", kw, smooth([] { return dropParam(1.8, 0.95); }));
    lib.add(QStringLiteral("shape-drop-tilted"), g, SimpleSidebar::tr("Tropfen schräg"), "tilted drop", kw, smooth([] { return rotated(dropParam(1.0, 1.0), 35); }));
    lib.add(QStringLiteral("shape-drop-down"), g, SimpleSidebar::tr("Tropfen umgekehrt"), "upside down drop", kw, smooth([] { return rotated(dropParam(1.0, 1.0), 180); }));
    lib.add(QStringLiteral("shape-leaf"), g, SimpleSidebar::tr("Blatt"), "leaf", "nature plant eco",
            smooth([] { return rotated(meet(circle(QPointF(20, 50), 50), circle(QPointF(80, 50), 50)), 45); }));
    lib.add(QStringLiteral("shape-pin"), g, SimpleSidebar::tr("Ortsmarke"), "map pin location marker", "place address gps", smooth([] {
                QPainterPath p = rotated(dropParam(1.3, 1.0), 180);
                p.addPath(circle(QPointF(50, 30), 13));
                return p;
            }));
    lib.add(QStringLiteral("shape-drop-two"), g, SimpleSidebar::tr("Zwei Tropfen"), "two drops", kw, smooth([] {
                QPainterPath p = scaled(dropParam(1.0, 1.0), 0.6, 0.6, QPointF(0, 0));
                p.addPath(moved(scaled(dropParam(1.0, 1.0), 0.42, 0.42, QPointF(0, 0)), 52, 40));
                return p;
            }));
}

void addGears(Library& lib)
{
    const QString g = shapeGroup(Gears);
    const char* kw = "gear cog settings wheel";
    for (int n : {6, 8, 10, 12, 16, 20}) {
        const double ri = n <= 8 ? 36 : n <= 12 ? 40 : 43;
        lib.add(QStringLiteral("shape-gear-%1").arg(n), g, SimpleSidebar::tr("Zahnrad mit %1 Zähnen").arg(n), "gear", kw,
                exact([n, ri] { return gearPath(n, 50, ri, 0.42, n <= 8 ? 16 : 20, false); }));
    }
    for (int n : {8, 12}) {
        lib.add(QStringLiteral("shape-gear-solid-%1").arg(n), g, SimpleSidebar::tr("Zahnrad ohne Loch, %1 Zähne").arg(n), "solid gear", kw,
                exact([n] { return gearPath(n, 50, n == 8 ? 37 : 40, 0.42, 0, false); }));
    }
    for (int n : {8, 12}) {
        lib.add(QStringLiteral("shape-gear-soft-%1").arg(n), g, SimpleSidebar::tr("Zahnrad weich, %1 Zähne").arg(n), "soft gear", kw,
                smooth([n] { return gearPath(n, 50, 40, 0.5, n == 8 ? 14 : 18, true); }));
    }
    for (int spokes : {4, 6}) {
        lib.add(QStringLiteral("shape-gear-spokes-%1").arg(spokes), g, SimpleSidebar::tr("Zahnrad mit %1 Speichen").arg(spokes), "gear spokes", kw,
                smooth([spokes] {
                    QPainterPath gear = gearPath(spokes == 4 ? 12 : 16, 50, 42, 0.42, 0, false);
                    QList<QPainterPath> windows;
                    const double step = 360.0 / spokes;
                    for (int i = 0; i < spokes; ++i) {
                        QPolygonF w;
                        const double a0 = i * step + 9, a1 = (i + 1) * step - 9;
                        for (int k = 0; k <= 16; ++k)
                            w << at(kC, 32, a0 + (a1 - a0) * k / 16.0);
                        for (int k = 16; k >= 0; --k)
                            w << at(kC, 15, a0 + 4 + (a1 - a0 - 8) * k / 16.0);
                        windows << rounded(w, 0.08);
                    }
                    return minus(gear, unite(windows));
                }));
    }
}

void addAsterisks(Library& lib)
{
    const QString g = shapeGroup(Asterisks);
    const char* kw = "asterisk star cross spokes";
    for (int n : {3, 4, 5, 6, 8, 10, 12})
        lib.add(QStringLiteral("shape-asterisk-%1").arg(n), g, SimpleSidebar::tr("Sternkreuz mit %1 Armen").arg(n), "asterisk", kw,
                smooth([n] { return asteriskPath(n, 50, n <= 6 ? 22 : n <= 8 ? 17 : 12, 0); }));
    for (int n : {6, 8, 12})
        lib.add(QStringLiteral("shape-asterisk-thin-%1").arg(n), g, SimpleSidebar::tr("Sternkreuz fein, %1 Arme").arg(n), "thin asterisk", kw,
                smooth([n] { return asteriskPath(n, 50, 8, 0); }));
    for (int n : {6, 8})
        lib.add(QStringLiteral("shape-asterisk-square-%1").arg(n), g, SimpleSidebar::tr("Sternkreuz eckig, %1 Arme").arg(n), "square asterisk", kw,
                exact([n] { return asteriskPath(n, 50, n == 6 ? 20 : 16, 1); }));
    for (int n : {4, 8})
        lib.add(QStringLiteral("shape-asterisk-pointed-%1").arg(n), g, SimpleSidebar::tr("Sternkreuz spitz, %1 Arme").arg(n), "pointed asterisk", kw,
                exact([n] { return asteriskPath(n, 50, n == 4 ? 26 : 18, 2); }));
}

void addFlowers(Library& lib)
{
    const QString g = shapeGroup(Flowers);
    const char* kw = "flower blossom organic nature";
    for (int n : {4, 5, 6, 8, 10, 12}) {
        const double petal = n == 4 ? 24 : n == 5 ? 22 : n == 6 ? 20 : n == 8 ? 16 : n == 10 ? 13.5 : 11.5;
        lib.add(QStringLiteral("shape-flower-%1").arg(n), g, SimpleSidebar::tr("Blume mit %1 Blättern").arg(n), "flower", kw,
                smooth([n, petal] { return flowerPath(n, 50 - petal, petal, 50 - petal, 0); }));
    }
    for (int n : {5, 8}) {
        const double petal = n == 5 ? 22 : 16;
        lib.add(QStringLiteral("shape-flower-ring-%1").arg(n), g, SimpleSidebar::tr("Blume mit Loch, %1 Blätter").arg(n), "flower ring", kw,
                smooth([n, petal] { return flowerPath(n, 50 - petal, petal, 50 - petal, 13); }));
    }
    for (int n : {12, 16})
        lib.add(QStringLiteral("shape-daisy-%1").arg(n), g, SimpleSidebar::tr("Margerite mit %1 Blättern").arg(n), "daisy", kw,
                smooth([n] { return daisyPath(n, 50, n == 12 ? 15 : 11, 12); }));
    lib.add(QStringLiteral("shape-clover"), g, SimpleSidebar::tr("Kleeblatt"), "four leaf clover", "luck shamrock", smooth([] {
                QList<QPainterPath> parts;
                for (int i = 0; i < 4; ++i)
                    parts << rotated(moved(scaled(heartParam(1, 1), 0.48, 0.48, QPointF(50, 100)), 0, -50), 45 + 90 * i, kC);
                return unite(parts);
            }));
    lib.add(QStringLiteral("shape-quatrefoil"), g, SimpleSidebar::tr("Vierpass"), "quatrefoil", "gothic ornament",
            smooth([] { return unite({circle({50, 26}, 24), circle({74, 50}, 24), circle({50, 74}, 24), circle({26, 50}, 24), rect(30, 30, 40, 40)}); }));
    lib.add(QStringLiteral("shape-leaf-stem"), g, SimpleSidebar::tr("Blatt mit Stiel"), "leaf with stem", "plant nature eco", smooth([] {
                const QPainterPath leaf = meet(circle(QPointF(18, 50), 46), circle(QPointF(74, 50), 46));
                return rotated(unite({leaf, rrect(44, 84, 4, 16, 2)}), 30);
            }));
    lib.add(QStringLiteral("shape-leaves"), g, SimpleSidebar::tr("Zweig"), "twig branch leaves", "plant nature", smooth([] {
                QList<QPainterPath> parts{rrect(48, 6, 4, 94, 2)};
                // Blatt als Linse mit der unteren Spitze am Stiel, dann zur Seite gedreht
                const QPainterPath lens = meet(circle(QPointF(-10, 0), 16), circle(QPointF(10, 0), 16));
                auto leafAt = [&lens](double y, double angle) { return rotated(moved(lens, 50, y - 12.5), angle, QPointF(50, y)); };
                parts << leafAt(12, 0);
                for (int i = 0; i < 3; ++i) {
                    parts << leafAt(36 + i * 22, -48);
                    parts << leafAt(30 + i * 22, 48);
                }
                return unite(parts);
            }));
    lib.add(QStringLiteral("shape-sun"), g, SimpleSidebar::tr("Sonne"), "sun", "summer rays weather", smooth([] {
                QList<QPainterPath> parts{circle(kC, 27)};
                for (int i = 0; i < 12; ++i)
                    parts << poly({at(kC, 34, i * 30 - 7), at(kC, 50, i * 30), at(kC, 34, i * 30 + 7)});
                return unite(parts);
            }));
    lib.add(QStringLiteral("shape-blossom"), g, SimpleSidebar::tr("Blüte"), "blossom", kw,
            smooth([] { return polar([](double deg) { return 50 * (0.42 + 0.58 * std::pow(std::abs(std::cos(rad(deg) * 2.5)), 0.6)); }); }));
    lib.add(QStringLiteral("shape-blossom-star"), g, SimpleSidebar::tr("Blütenstern"), "blossom star", kw,
            exact([] { return rounded(starPoly(6, 50, 24), 0.42); }));
}

void addAbstract(Library& lib)
{
    const QString g = shapeGroup(Abstract);
    const char* kw = "abstract organic modern";
    lib.old(QStringLiteral("spiral"), g, "spiral");
    for (int i = 1; i <= 6; ++i) {
        const quint32 seed = quint32(i * 17 + 3);
        const double wobble = 0.12 + 0.03 * (i % 3);
        lib.add(QStringLiteral("shape-blob-%1").arg(i), g, SimpleSidebar::tr("Klecks %1").arg(i), "blob", kw,
                smooth([seed, wobble] { return blobPath(seed, wobble); }));
    }
    lib.add(QStringLiteral("shape-halves"), g, SimpleSidebar::tr("Zwei Halbkreise"), "two semicircles halves", kw, exact([] {
                QPainterPath p;
                p.moveTo(0, 46);
                p.arcTo(QRectF(0, 0, 100, 92), 180, -180);
                p.closeSubpath();
                p.moveTo(0, 54);
                p.arcTo(QRectF(0, 8, 100, 92), 180, 180);
                p.closeSubpath();
                return p;
            }));
    lib.add(QStringLiteral("shape-halves-offset"), g, SimpleSidebar::tr("Halbkreise versetzt"), "offset semicircles", kw, exact([] {
                QPainterPath p;
                p.moveTo(46, 0);
                p.arcTo(QRectF(0, 0, 92, 92), 90, 180);
                p.closeSubpath();
                p.moveTo(54, 8);
                p.arcTo(QRectF(8, 8, 92, 92), 90, -180);
                p.closeSubpath();
                return p;
            }));
    lib.add(QStringLiteral("shape-quarters"), g, SimpleSidebar::tr("Viertelkreise"), "quarter circles pinwheel", kw, exact([] {
                QPainterPath p;
                const double s = 48, gap = 4;
                const QPointF centers[] = {{s, s}, {s + gap, s}, {s + gap, s + gap}, {s, s + gap}};
                const double starts[] = {90, 0, 270, 180};
                for (int i = 0; i < 4; ++i) {
                    const QPointF c = centers[i];
                    const QRectF r(c.x() - s, c.y() - s, 2 * s, 2 * s);
                    p.moveTo(c);
                    p.arcTo(r, starts[i], 90);
                    p.closeSubpath();
                }
                return p;
            }));
    lib.add(QStringLiteral("shape-wave"), g, SimpleSidebar::tr("Welle"), "wave", "water flow", smooth([] { return sineBand(10, 22, 1.5, 12); }));
    lib.add(QStringLiteral("shape-waves-three"), g, SimpleSidebar::tr("Drei Wellen"), "three waves", "water", smooth([] {
                QPainterPath p = sineBand(6, 9, 2, 6);
                p.addPath(sineBand(6, 9, 2, 26));
                p.addPath(sineBand(6, 9, 2, 46));
                return p;
            }));
    lib.add(QStringLiteral("shape-rainbow"), g, SimpleSidebar::tr("Regenbogen"), "rainbow arcs", "rings half", exact([] {
                QPainterPath p;
                for (int i = 0; i < 3; ++i) {
                    const double ro = 50 - i * 14, ri = ro - 10;
                    QPainterPath arc;
                    arc.moveTo(50 - ro, 50);
                    arc.arcTo(QRectF(50 - ro, 50 - ro, 2 * ro, 2 * ro), 180, -180);
                    arc.lineTo(50 + ri, 50);
                    arc.arcTo(QRectF(50 - ri, 50 - ri, 2 * ri, 2 * ri), 0, 180);
                    arc.closeSubpath();
                    p.addPath(arc);
                }
                return p;
            }));
    lib.add(QStringLiteral("shape-pill-diagonal"), g, SimpleSidebar::tr("Kapsel schräg"), "diagonal pill", kw,
            smooth([] { return rotated(rrect(10, 35, 80, 30, 15), -45); }));
    lib.add(QStringLiteral("shape-drop-circle"), g, SimpleSidebar::tr("Tropfen und Kreis"), "drop and circle", kw, smooth([] {
                QPainterPath p = scaled(rotated(dropParam(1, 1), 135), 0.62, 0.62, QPointF(0, 0));
                p.addPath(circle(QPointF(76, 76), 20));
                return p;
            }));
    lib.add(QStringLiteral("shape-square-circle"), g, SimpleSidebar::tr("Quadrat und Kreis"), "square and circle", kw,
            smooth([] { return unite({rect(0, 30, 62, 62), circle(QPointF(66, 34), 34)}); }));
    lib.add(QStringLiteral("shape-stairs"), g, SimpleSidebar::tr("Treppe"), "stairs steps", "growth",
            exact([] { return poly({{0, 100}, {0, 75}, {25, 75}, {25, 50}, {50, 50}, {50, 25}, {75, 25}, {75, 0}, {100, 0}, {100, 100}}); }));
    lib.add(QStringLiteral("shape-s-curve"), g, SimpleSidebar::tr("S-Form"), "s curve", kw, smooth([] {
                QPainterPath s;
                s.moveTo(80, 12);
                s.cubicTo(40, -6, 4, 22, 30, 44);
                s.cubicTo(52, 62, 86, 66, 62, 90);
                s.cubicTo(50, 102, 24, 98, 16, 90);
                return stroked(s, 18, Qt::RoundCap);
            }));
    lib.add(QStringLiteral("shape-fan"), g, SimpleSidebar::tr("Fächer"), "fan quarter rings", kw, exact([] {
                QPainterPath p;
                for (int i = 0; i < 3; ++i) {
                    const double ro = 100 - i * 33, ri = ro - 26;
                    QPainterPath arc;
                    arc.moveTo(0, 100 - ro);
                    arc.arcTo(QRectF(-ro, 100 - ro, 2 * ro, 2 * ro), 90, -90);
                    if (ri > 0) {
                        arc.lineTo(ri, 100);
                        arc.arcTo(QRectF(-ri, 100 - ri, 2 * ri, 2 * ri), 0, 90);
                    } else {
                        arc.lineTo(0, 100);
                    }
                    arc.closeSubpath();
                    p.addPath(arc);
                }
                return p;
            }));
    lib.add(QStringLiteral("shape-zigzag"), g, SimpleSidebar::tr("Zickzackband"), "zigzag band", kw, exact([] {
                QPainterPath s;
                s.moveTo(4, 30);
                for (int i = 1; i <= 6; ++i)
                    s.lineTo(4 + i * 15.3, i % 2 ? 6 : 30);
                return stroked(s, 9, Qt::FlatCap, Qt::MiterJoin);
            }));
    lib.add(QStringLiteral("shape-circles-three"), g, SimpleSidebar::tr("Drei Kreise"), "three circles", kw,
            smooth([] { return unite({circle(QPointF(32, 32), 30), circle(QPointF(68, 32), 30), circle(QPointF(50, 64), 30)}); }));
    lib.add(QStringLiteral("shape-dots"), g, SimpleSidebar::tr("Punkteraster"), "dot grid pattern", "dots", exact([] {
                QPainterPath p;
                for (int y = 0; y < 4; ++y)
                    for (int x = 0; x < 4; ++x)
                        p.addPath(circle(QPointF(10 + x * 26.6, 10 + y * 26.6), 9));
                return p;
            }));
}

void addCrosses(Library& lib)
{
    const QString g = shapeGroup(Crosses);
    const char* kw = "cross plus add";
    lib.old(perfectId("Kreuz"), g);
    auto plus = [](double t) {
        const double a = 50 - t / 2, b = 50 + t / 2;
        return QPolygonF(QList<QPointF>{{a, 0}, {b, 0}, {b, a}, {100, a}, {100, b}, {b, b}, {b, 100}, {a, 100}, {a, b}, {0, b}, {0, a}, {a, a}});
    };
    lib.add(QStringLiteral("shape-plus"), g, SimpleSidebar::tr("Plus"), "plus", kw, exact([plus] { return poly(plus(34)); }));
    lib.add(QStringLiteral("shape-plus-thin"), g, SimpleSidebar::tr("Plus schmal"), "thin plus", kw, exact([plus] { return poly(plus(16)); }));
    lib.add(QStringLiteral("shape-plus-round"), g, SimpleSidebar::tr("Plus abgerundet"), "rounded plus", kw, exact([plus] { return rounded(plus(34), 0.3); }));
    lib.add(QStringLiteral("shape-x"), g, SimpleSidebar::tr("Kreuz schräg"), "x cross", "multiply close delete",
            exact([plus] { return rotated(poly(plus(26)), 45); }));
    lib.add(QStringLiteral("shape-x-round"), g, SimpleSidebar::tr("Kreuz schräg, abgerundet"), "rounded x", "multiply close",
            exact([plus] { return rotated(rounded(plus(26), 0.3), 45); }));
    lib.add(QStringLiteral("shape-swiss-cross"), g, SimpleSidebar::tr("Schweizerkreuz"), "swiss cross", "switzerland flag", exact([] {
                // Fläche 32 × 32, Kreuz 20 breit, Arme 6 breit (Bundesvorgabe)
                QPainterPath p = rect(0, 0, 32, 32);
                p.addPath(poly({{13, 6}, {19, 6}, {19, 13}, {26, 13}, {26, 19}, {19, 19}, {19, 26}, {13, 26}, {13, 19}, {6, 19}, {6, 13}, {13, 13}}));
                return p;
            }));
    lib.add(QStringLiteral("shape-cross-pattee"), g, SimpleSidebar::tr("Tatzenkreuz"), "cross pattee", "maltese iron", exact([] {
                QPolygonF p;
                for (int i = 0; i < 4; ++i) {
                    const double a = 90.0 * i;
                    p << at(kC, 12, a - 45) << at(kC, 52, a - 20) << at(kC, 44, a) << at(kC, 52, a + 20);
                }
                return poly(p);
            }));
    lib.add(QStringLiteral("shape-cross-latin"), g, SimpleSidebar::tr("Lateinisches Kreuz"), "latin cross", "church christian",
            exact([] { return unite({rect(38, 0, 24, 100), rect(10, 22, 80, 22)}); }));
    lib.add(QStringLiteral("shape-plus-outline"), g, SimpleSidebar::tr("Plus als Umriss"), "plus outline", kw,
            smooth([plus] { return band(poly(plus(40)), 9); }));
}

void addOutlines(Library& lib)
{
    const QString g = shapeGroup(Outlines);
    const char* kw = "outline frame border hollow";
    lib.old(perfectId("Rahmen"), g);
    lib.old(perfectId("Ring"), g);
    constexpr double t = 8;
    lib.add(QStringLiteral("shape-outline-square"), g, SimpleSidebar::tr("Quadrat als Umriss"), "square outline", kw,
            exact([] { return minus(rect(0, 0, 100, 100), rect(t, t, 100 - 2 * t, 100 - 2 * t)); }));
    lib.add(QStringLiteral("shape-outline-rounded"), g, SimpleSidebar::tr("Abgerundetes Quadrat als Umriss"), "rounded square outline", kw,
            smooth([] { return minus(rrect(0, 0, 100, 100, 18), rrect(t, t, 100 - 2 * t, 100 - 2 * t, 18 - t)); }));
    lib.add(QStringLiteral("shape-outline-circle"), g, SimpleSidebar::tr("Kreis als Umriss"), "circle outline ring", kw,
            smooth([] { return minus(circle(kC, 50), circle(kC, 45)); }));
    lib.add(QStringLiteral("shape-outline-triangle"), g, SimpleSidebar::tr("Dreieck als Umriss"), "triangle outline", kw,
            smooth([] { return band(poly(regular(3, 50, 0, QPointF(50, 58))), t); }));
    lib.add(QStringLiteral("shape-outline-hexagon"), g, SimpleSidebar::tr("Sechseck als Umriss"), "hexagon outline", kw,
            smooth([] { return band(poly(regular(6, 50, 30)), t); }));
    lib.add(QStringLiteral("shape-outline-star"), g, SimpleSidebar::tr("Stern als Umriss"), "star outline", kw,
            smooth([] { return band(poly(starPoly(5, 50, 22)), 6); }));
    lib.add(QStringLiteral("shape-outline-heart"), g, SimpleSidebar::tr("Herz als Umriss"), "heart outline", kw, smooth([] {
                // Innen ein kleineres Herz (ein Band entlang des Umrisses liefe in der Kerbe oben spitz nach innen)
                return minus(heartParam(1, 1), scaled(heartParam(1, 1), 0.83, 0.84, QPointF(50, 57)));
            }));
    lib.add(QStringLiteral("shape-outline-double"), g, SimpleSidebar::tr("Doppelrahmen"), "double frame", kw, exact([] {
                QPainterPath p = minus(rect(0, 0, 100, 100), rect(6, 6, 88, 88));
                p.addPath(minus(rect(12, 12, 76, 76), rect(15, 15, 70, 70)));
                return p;
            }));
    lib.add(QStringLiteral("shape-outline-corners"), g, SimpleSidebar::tr("Eckenrahmen"), "corner frame", "corners viewfinder", exact([] {
                QPainterPath corner = poly({{0, 0}, {30, 0}, {30, t}, {t, t}, {t, 30}, {0, 30}});
                QPainterPath p = corner;
                p.addPath(rotated(corner, 90));
                p.addPath(rotated(corner, 180));
                p.addPath(rotated(corner, 270));
                return p;
            }));
    lib.add(QStringLiteral("shape-outline-brackets"), g, SimpleSidebar::tr("Eckige Klammern"), "square brackets", "frame",
            exact([] {
                QPainterPath b = poly({{0, 0}, {24, 0}, {24, t}, {t, t}, {t, 100 - t}, {24, 100 - t}, {24, 100}, {0, 100}});
                QPainterPath p = b;
                p.addPath(moved(mirrored(b), 76, 0));
                return p;
            }));
    lib.add(QStringLiteral("shape-outline-diamond"), g, SimpleSidebar::tr("Raute als Umriss"), "diamond outline", kw,
            smooth([] { return band(poly(regular(4, 50)), t); }));
    lib.add(QStringLiteral("shape-outline-oval"), g, SimpleSidebar::tr("Oval als Umriss"), "oval outline", kw,
            smooth([] { return minus(ellipse(kC, 38, 50), ellipse(kC, 32, 44)); }));
    lib.add(QStringLiteral("shape-outline-arch"), g, SimpleSidebar::tr("Bogen als Umriss"), "arch outline", "door window", smooth([] {
                QPainterPath a;
                a.moveTo(0, 130);
                a.lineTo(0, 50);
                a.arcTo(QRectF(0, 0, 100, 100), 180, -180);
                a.lineTo(100, 130);
                a.closeSubpath();
                return band(a, t);
            }));
}

const Library& shapeLibrary()
{
    static const Library lib = [] {
        Library l;
        addBasic(l);
        addPolygons(l);
        addStars(l);
        addArrows(l);
        addFlow(l);
        addCallouts(l);
        addClouds(l);
        addHearts(l);
        addBanners(l);
        addDrops(l);
        addGears(l);
        addAsterisks(l);
        addFlowers(l);
        addAbstract(l);
        addCrosses(l);
        addOutlines(l);
        l.finish();
        return l;
    }();
    return lib;
}

// --- Linien -------------------------------------------------------------------------------------------------------------

enum class LinePath { Straight, Double, Curve, Arc, Elbow, Step, Wave, Zigzag, Loop };

struct LineSpec {
    QString id;
    int dash = 0;
    int start = 0;
    int end = 0;
    LinePath path = LinePath::Straight;
    double weight = 1.0;
    bool round = true; // runde Enden (Punkte); gerade bei Strichen
};

struct LineLibrary {
    QList<Item> items;
    QHash<QString, LineSpec> specs;
};

const LineLibrary& lineLibrary()
{
    static const LineLibrary lib = [] {
        LineLibrary l;
        const QString styles = SimpleSidebar::tr("Linien");
        const QString arrows = SimpleSidebar::tr("Linien mit Pfeil");
        const QString ends = SimpleSidebar::tr("Linienenden");
        const QString shaped = SimpleSidebar::tr("Geschwungen und gewinkelt");
        auto old = [&](const char* id, const QString& group) { l.items << Item{QString::fromLatin1(id), group, {}, {}, {}}; };
        auto add = [&](const LineSpec& s, const QString& group, const QString& name, const char* english, const char* keywords) {
            l.items << Item{s.id, group, name, QString::fromLatin1(english), QString::fromLatin1(keywords)};
            l.specs.insert(s.id, s);
        };
        auto spec = [](const char* id, int dash, int start, int end, LinePath path = LinePath::Straight, double weight = 1.0, bool round = true) {
            LineSpec s;
            s.id = QString::fromLatin1(id);
            s.dash = dash;
            s.start = start;
            s.end = end;
            s.path = path;
            s.weight = weight;
            s.round = round;
            return s;
        };
        // Stricharten
        old("line", styles);
        old("line-dashed", styles);
        old("line-dotted", styles);
        add(spec("line-dash-short", 6, 0, 0, LinePath::Straight, 1.0, false), styles, SimpleSidebar::tr("Kurz gestrichelt"), "short dashes", "dashed line");
        add(spec("line-dash-long", 7, 0, 0, LinePath::Straight, 1.0, false), styles, SimpleSidebar::tr("Lang gestrichelt"), "long dashes", "dashed line");
        add(spec("line-dashdot", 4, 0, 0, LinePath::Straight, 1.0, false), styles, SimpleSidebar::tr("Strichpunkt"), "dash dot", "line");
        add(spec("line-dashdotdot", 5, 0, 0, LinePath::Straight, 1.0, false), styles, SimpleSidebar::tr("Strich-Punkt-Punkt"), "dash dot dot", "line");
        add(spec("line-dots-fine", 2, 0, 0), styles, SimpleSidebar::tr("Fein gepunktet"), "fine dots", "dotted line");
        add(spec("line-thick", 0, 0, 0, LinePath::Straight, 3.0), styles, SimpleSidebar::tr("Dicke Linie"), "thick line", "bold heavy");
        add(spec("line-thin", 0, 0, 0, LinePath::Straight, 0.4), styles, SimpleSidebar::tr("Haarlinie"), "hairline thin line", "fine");
        add(spec("line-double", 0, 0, 0, LinePath::Double), styles, SimpleSidebar::tr("Doppellinie"), "double line", "parallel");
        add(spec("line-double-dashed", 1, 0, 0, LinePath::Double, 1.0, false), styles, SimpleSidebar::tr("Doppellinie gestrichelt"), "dashed double line", "parallel");
        // Pfeile
        old("line-arrow", arrows);
        old("line-arrows", arrows);
        add(spec("line-arrow-open", 0, 0, 1), arrows, SimpleSidebar::tr("Linie mit offenem Pfeil"), "open arrow line", "arrow");
        add(spec("line-arrows-open", 0, 1, 1), arrows, SimpleSidebar::tr("Linie mit zwei offenen Pfeilen"), "double open arrow line", "both ends");
        add(spec("line-arrow-slim", 0, 0, 3), arrows, SimpleSidebar::tr("Linie mit schlanker Spitze"), "slim arrow line", "arrow");
        add(spec("line-arrow-barb", 0, 0, 4), arrows, SimpleSidebar::tr("Linie mit Widerhaken"), "barbed arrow line", "arrow");
        add(spec("line-arrow-double-head", 0, 0, 10), arrows, SimpleSidebar::tr("Linie mit Doppelspitze"), "double head arrow line", "fast forward");
        add(spec("line-arrow-half", 0, 0, 11), arrows, SimpleSidebar::tr("Linie mit halber Spitze"), "half arrow line", "harpoon");
        add(spec("line-arrow-open-triangle", 0, 0, 13), arrows, SimpleSidebar::tr("Linie mit offenem Dreieck"), "open triangle arrow line", "uml");
        add(spec("line-arrow-dashed", 1, 0, 2, LinePath::Straight, 1.0, false), arrows, SimpleSidebar::tr("Gestrichelter Pfeil"), "dashed arrow", "line");
        add(spec("line-arrow-dotted", 8, 0, 1), arrows, SimpleSidebar::tr("Gepunkteter Pfeil"), "dotted arrow", "line");
        add(spec("line-arrow-thick", 0, 0, 2, LinePath::Straight, 2.5), arrows, SimpleSidebar::tr("Dicker Pfeil"), "thick arrow", "bold line");
        // Linienenden
        add(spec("line-dots", 0, 5, 5), ends, SimpleSidebar::tr("Linie mit Punkten"), "line with dots", "circle ends");
        add(spec("line-rings", 0, 6, 6), ends, SimpleSidebar::tr("Linie mit Ringen"), "line with rings", "open circle ends");
        add(spec("line-squares", 0, 7, 7), ends, SimpleSidebar::tr("Linie mit Quadraten"), "line with squares", "square ends");
        add(spec("line-squares-open", 0, 14, 14), ends, SimpleSidebar::tr("Linie mit offenen Quadraten"), "line with open squares", "square ends");
        add(spec("line-diamonds", 0, 8, 8), ends, SimpleSidebar::tr("Linie mit Rauten"), "line with diamonds", "diamond ends");
        add(spec("line-diamonds-open", 0, 15, 15), ends, SimpleSidebar::tr("Linie mit offenen Rauten"), "line with open diamonds", "diamond ends");
        add(spec("line-bars", 0, 9, 9), ends, SimpleSidebar::tr("Masslinie"), "dimension line", "bar ends measure");
        add(spec("line-small-dots", 0, 12, 12), ends, SimpleSidebar::tr("Linie mit kleinen Punkten"), "line with small dots", "dot ends");
        add(spec("line-dot-arrow", 0, 5, 2), ends, SimpleSidebar::tr("Punkt und Pfeil"), "dot to arrow", "pointer");
        add(spec("line-ring-arrow", 0, 6, 1), ends, SimpleSidebar::tr("Ring und Pfeil"), "ring to arrow", "pointer");
        add(spec("line-square-arrow", 0, 7, 2), ends, SimpleSidebar::tr("Quadrat und Pfeil"), "square to arrow", "pointer");
        add(spec("line-bar-arrow", 0, 9, 2), ends, SimpleSidebar::tr("Strich und Pfeil"), "bar to arrow", "range");
        // Geschwungen und gewinkelt
        old("line-curve", shaped);
        add(spec("line-curve-arrow", 0, 0, 2, LinePath::Curve), shaped, SimpleSidebar::tr("Geschwungener Pfeil"), "curved arrow", "swoosh line");
        add(spec("line-arc", 0, 0, 0, LinePath::Arc), shaped, SimpleSidebar::tr("Bogenlinie"), "arc line", "curve");
        add(spec("line-arc-arrow", 0, 0, 1, LinePath::Arc), shaped, SimpleSidebar::tr("Bogenpfeil"), "arc arrow", "curved");
        add(spec("line-arc-arrows", 0, 2, 2, LinePath::Arc), shaped, SimpleSidebar::tr("Bogen mit zwei Pfeilen"), "arc double arrow", "curved");
        add(spec("line-elbow", 0, 0, 2, LinePath::Elbow), shaped, SimpleSidebar::tr("Winkelpfeil"), "elbow connector arrow", "corner angle");
        add(spec("line-step", 0, 0, 2, LinePath::Step), shaped, SimpleSidebar::tr("Stufenpfeil"), "step connector arrow", "elbow");
        add(spec("line-wave", 0, 0, 0, LinePath::Wave), shaped, SimpleSidebar::tr("Wellenlinie"), "wavy line", "wave squiggle");
        add(spec("line-zigzag", 0, 0, 0, LinePath::Zigzag), shaped, SimpleSidebar::tr("Zickzacklinie"), "zigzag line", "jagged");
        add(spec("line-loop-arrow", 0, 0, 2, LinePath::Loop), shaped, SimpleSidebar::tr("Schleifenpfeil"), "loop arrow", "curl");
        return l;
    }();
    return lib;
}

QPainterPath linePath(LinePath kind, double w, double lineWidth)
{
    QPainterPath p;
    switch (kind) {
    case LinePath::Straight:
        p.moveTo(0, 0);
        p.lineTo(w, 0);
        break;
    case LinePath::Double: {
        const double off = std::max(lineWidth * 2.2, w * 0.035);
        p.moveTo(0, -off);
        p.lineTo(w, -off);
        p.moveTo(0, off);
        p.lineTo(w, off);
        break;
    }
    case LinePath::Curve:
        p.moveTo(0, w * 0.18);
        p.cubicTo(w * 0.3, -w * 0.18, w * 0.7, w * 0.36, w, 0);
        break;
    case LinePath::Arc:
        p.moveTo(0, w * 0.32);
        p.cubicTo(w * 0.18, -w * 0.06, w * 0.82, -w * 0.06, w, w * 0.32);
        break;
    case LinePath::Elbow:
        p.moveTo(0, 0);
        p.lineTo(0, w * 0.4);
        p.lineTo(w, w * 0.4);
        break;
    case LinePath::Step:
        p.moveTo(0, 0);
        p.lineTo(w * 0.5, 0);
        p.lineTo(w * 0.5, w * 0.35);
        p.lineTo(w, w * 0.35);
        break;
    case LinePath::Wave: {
        p.moveTo(0, 0);
        const int waves = 4;
        const double s = w / waves, a = w * 0.05;
        for (int i = 0; i < waves; ++i) {
            const double x = i * s;
            p.cubicTo(x + s * 0.18, -a, x + s * 0.32, -a, x + s * 0.5, 0);
            p.cubicTo(x + s * 0.68, a, x + s * 0.82, a, x + s, 0);
        }
        break;
    }
    case LinePath::Zigzag: {
        p.moveTo(0, 0);
        const int teeth = 10;
        for (int i = 1; i <= teeth; ++i)
            p.lineTo(w * i / teeth, i % 2 ? -w * 0.04 : 0.0);
        break;
    }
    case LinePath::Loop:
        p.moveTo(0, w * 0.2);
        p.cubicTo(w * 0.3, w * 0.2, w * 0.55, w * 0.18, w * 0.55, w * 0.02);
        p.cubicTo(w * 0.55, -w * 0.12, w * 0.38, -w * 0.12, w * 0.38, w * 0.02);
        p.cubicTo(w * 0.38, w * 0.2, w * 0.7, w * 0.22, w, w * 0.1);
        break;
    }
    return p;
}

} // namespace

// --- Öffentlich ---------------------------------------------------------------------------------------------------------

const QList<Item>& shapes()
{
    return shapeLibrary().items;
}

QStringList shapeGroups()
{
    QStringList out;
    for (int g = 0; g < GroupCount; ++g)
        out << shapeGroup(g);
    return out;
}

const QList<Item>& lines()
{
    return lineLibrary().items;
}

std::unique_ptr<DrawObject> makeShape(const QString& id, double width, const ElementColors& colors)
{
    const Library& lib = shapeLibrary();
    const auto it = lib.index.constFind(id);
    if (it == lib.index.constEnd() || !lib.defs[*it].make)
        return {};
    std::unique_ptr<DrawObject> o = lib.defs[*it].make(width);
    if (!o)
        return {};
    Style style;
    style.fill = Fill::solid(colors.primary);
    style.stroke.reset();
    o->setStyle(style);
    o->setName(lib.defs[*it].item.name);
    return o;
}

QPainterPath shapeOutline(const QString& id, double size)
{
    const Library& lib = shapeLibrary();
    const auto it = lib.index.constFind(id);
    if (it == lib.index.constEnd() || !lib.defs[*it].make)
        return {};
    const std::unique_ptr<DrawObject> o = lib.defs[*it].make(size);
    return o ? fitted(o->path(), size) : QPainterPath();
}

std::unique_ptr<DrawObject> makeLine(const QString& id, double w, const ElementColors& colors)
{
    const LineLibrary& lib = lineLibrary();
    const auto it = lib.specs.constFind(id);
    if (it == lib.specs.constEnd())
        return {};
    const LineSpec& s = *it;
    Style st;
    st.fill = Fill::none();
    st.stroke = colors.primary;
    st.strokeWidth = std::clamp(w * 0.012, 0.35, 4.0) * s.weight;
    st.cap = s.round ? Style::Cap::Round : Style::Cap::Flat;
    st.join = Style::Join::Round;
    st.dash = s.dash;
    st.startArrow = s.start;
    st.endArrow = s.end;
    auto curveObject = CurveObject::fromPath(linePath(s.path, w, st.strokeWidth));
    if (!curveObject)
        return {};
    if (s.path == LinePath::Zigzag)
        st.join = Style::Join::Miter;
    curveObject->setStyle(st);
    for (const Item& item : lib.items)
        if (item.id == id)
            curveObject->setName(item.name);
    return curveObject;
}

const Item* find(const QString& id)
{
    const Library& shapesLib = shapeLibrary();
    if (const auto it = shapesLib.index.constFind(id); it != shapesLib.index.constEnd())
        return &shapesLib.items[*it];
    for (const QList<Item>* list : {&lines(), &frames(), &grids()})
        for (const Item& item : *list)
            if (item.id == id)
                return &item;
    return nullptr;
}

QStringList overviewIds(Section section)
{
    switch (section) {
    case Section::Shapes:
        return {QStringLiteral("rect"), QStringLiteral("roundrect"), QStringLiteral("circle"), QStringLiteral("triangle"),
                QStringLiteral("star"), QStringLiteral("heart"),     QStringLiteral("arrow"),  QStringLiteral("callout")};
    case Section::Lines:
        // zweite Reihe: handgezeichnete Linien (Verweise auf die Striche, ROKA 17.12.2026)
        return {QStringLiteral("line"),
                QStringLiteral("line-arrow"),
                QStringLiteral("line-dashed"),
                QStringLiteral("line-dots"),
                QStringLiteral("hand-stroke-u-brush-1"),
                QStringLiteral("hand-stroke-sw-arc-2"),
                QStringLiteral("hand-stroke-u-coil-1"),
                QStringLiteral("hand-stroke-d-curl-1")};
    case Section::Frames:
        return {QStringLiteral("frame-circle"), QStringLiteral("frame-device-phone"), QStringLiteral("frame-polaroid-tilt"),
                QStringLiteral("grid-2h"),      QStringLiteral("grid-3l"),            QStringLiteral("grid-4")};
    default: return {};
    }
}

} // namespace vek::simple::library
