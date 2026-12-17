#include "SimpleLibrary.h"

#include "DrawObject.h"
#include "ElementData.h"

#include <QCoreApplication>
#include <QHash>
#include <QJsonArray>

// «Einfach» › Elemente, Formen, Linien, Fotorahmen und Raster (ROKA 17.12.2026): Einträge und Vorlagen aus den Daten
// data/elements-shapes.rcc, -lines.rcc, -frames.rcc (ElementData.h); hier nur noch die Raster-Beschreibung als Verhalten.
namespace vek::simple::library {

namespace {

namespace ed = elementdata;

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

QList<Item> itemsOf(const QString& key, bool grids)
{
    QList<Item> out;
    // ohne Verweise (handgezeichnete Linien = Striche); Einträge, die das Programm baut (Etappe B1), ohne Namen wie bisher
    for (const ed::Entry& e : ed::entries(key))
        if (e.id.startsWith(QLatin1String("grid-")) == grids && !e.extra.contains(QLatin1String("ref"))) {
            const bool code = e.extra.value(QLatin1String("code")).toBool();
            out << Item{e.id, e.group, code ? QString() : e.name, e.english, code ? QString() : e.keywords};
        }
    return out;
}

// Einträge je Abschnitt, neu bei anderer Sprache der Oberfläche
const QList<Item>& cached(const QString& key, bool grids)
{
    static QHash<QString, QList<Item>> cache;
    static QString language;
    static int generation = -1;
    const QString now = QCoreApplication::translate("vek::SimpleSidebar", "Einfache Formen");
    if (language != now) {
        ed::reset();
        language = now;
    }
    if (generation != ed::generation()) {
        cache.clear();
        generation = ed::generation();
    }
    const QString k = key + (grids ? QStringLiteral("/grids") : QString());
    auto it = cache.find(k);
    if (it == cache.end())
        it = cache.insert(k, itemsOf(key, grids));
    return *it;
}

} // namespace

const QList<Item>& shapes()
{
    return cached(QStringLiteral("shapes"), false);
}

QStringList shapeGroups()
{
    QStringList out;
    for (const Item& i : shapes())
        if (!out.contains(i.group))
            out << i.group;
    return out;
}

const QList<Item>& lines()
{
    return cached(QStringLiteral("lines"), false);
}

const QList<Item>& frames()
{
    return cached(QStringLiteral("frames"), false);
}

const QList<Item>& grids()
{
    return cached(QStringLiteral("frames"), true);
}

const Item* find(const QString& id)
{
    for (const QList<Item>* list : {&shapes(), &lines(), &frames(), &grids()})
        for (const Item& i : *list)
            if (i.id == id)
                return &i;
    return nullptr;
}

QStringList overviewIds(Section section)
{
    const QString key = section == Section::Shapes ? QStringLiteral("shapes") : section == Section::Lines ? QStringLiteral("lines")
                        : section == Section::Frames                          ? QStringLiteral("frames")
                                                                              : QString();
    if (key.isEmpty())
        return {};
    QStringList out;
    for (const QJsonValue v : ed::readJson(key, QStringLiteral("index.json")).value(QLatin1String("overview")).toArray())
        out << v.toString();
    return out;
}

std::unique_ptr<DrawObject> makeShape(const QString& id, double width, const ElementColors& colors)
{
    return ed::make(QStringLiteral("shapes"), id, width, colors);
}

std::unique_ptr<DrawObject> makeLine(const QString& id, double width, const ElementColors& colors)
{
    return ed::make(QStringLiteral("lines"), id, width, colors);
}

std::unique_ptr<DrawObject> makeFrame(const QString& id, double width, const ElementColors& colors)
{
    return ed::make(QStringLiteral("frames"), id, width, colors);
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
    const ed::Entry* e = ed::entry(QStringLiteral("frames"), id);
    if (!e || !e->extra.contains(QLatin1String("grid")))
        return {};
    return layoutCells(e->extra.value(QLatin1String("grid")).toString(), area, gap);
}

} // namespace vek::simple::library

// --- Striche und Akzente (data/elements-strokes.rcc) ------------------------------------------------------------------

namespace vek::simple {

namespace {
const elementdata::Entry* stroke(const QString& id)
{
    return elementdata::entry(QStringLiteral("strokes"), id);
}
} // namespace

QStringList strokeIds()
{
    QStringList out;
    for (const elementdata::Entry& e : elementdata::entries(QStringLiteral("strokes")))
        if (e.id.startsWith(QLatin1String("stroke-")))
            out << e.id;
    return out;
}

QString strokeName(const QString& id)
{
    const elementdata::Entry* e = stroke(id);
    return e ? e->name : QString();
}

QString strokeGroup(const QString& id)
{
    const elementdata::Entry* e = stroke(id);
    return e ? e->group : QString();
}

QStringList strokeGroups()
{
    // feste Reihenfolge (Unterstreichungen, Swooshes, Trennlinien, Pfeile, Markierungen, Klammern)
    QStringList out;
    for (const QJsonValue g : elementdata::readJson(QStringLiteral("strokes"), QStringLiteral("index.json")).value(QLatin1String("groups")).toArray())
        out << elementdata::text(g);
    return out;
}

QStringList lineStrokeIds()
{
    QStringList out;
    for (const elementdata::Entry& e : elementdata::entries(QStringLiteral("lines")))
        if (e.extra.contains(QLatin1String("ref")))
            out << e.extra.value(QLatin1String("ref")).toString();
    return out;
}

QString strokeKeywords(const QString& id)
{
    const elementdata::Entry* e = stroke(id);
    return e ? e->keywords : QString();
}

QString strokeEnglish(const QString& id)
{
    const elementdata::Entry* e = stroke(id);
    return e ? e->english : QString();
}

std::unique_ptr<DrawObject> makeStroke(const QString& id, double width, const ElementColors& colors)
{
    return elementdata::make(QStringLiteral("strokes"), id, width, colors);
}

} // namespace vek::simple
