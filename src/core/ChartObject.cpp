#include "ChartObject.h"

#include "Chart3D.h"
#include "TextObject.h"

#include <QFontMetricsF>
#include <QGlyphRun>
#include <QJsonArray>
#include <QJsonObject>
#include <QMap>
#include <QObject>
#include <QPainter>
#include <QPainterPathStroker>
#include <QRawFont>
#include <QTextLayout>

#include <algorithm>
#include <cmath>
#include <functional>
#include <tuple>

namespace vek {

const QString ChartObject::EditAction = QStringLiteral("chartEdit");

namespace {

using chart::Kind;
using Drawing = ChartObject::Drawing;
using Shape = ChartObject::Shape;

constexpr double kPt = 25.4 / 72.0; // mm je Punkt
constexpr double kUnits = TextObject::kUnitsPerMm;
constexpr int kFormatVersion = 1;

const QString kKind = QStringLiteral("chartKind");
const QString kStacked = QStringLiteral("chartStacked");
const QString kSmooth = QStringLiteral("chartSmooth");
const QString kMarkers = QStringLiteral("chartMarkers");
const QString kLegend = QStringLiteral("chartLegend");
const QString kLabels = QStringLiteral("chartLabels");
const QString kGrid = QStringLiteral("chartGrid");
const QString kHole = QStringLiteral("chartHole");
const QString kStart = QStringLiteral("chartStart");
const QString kProgressStyle = QStringLiteral("chartProgressStyle");
const QString kFontSize = QStringLiteral("chartFontSize");
const QString kPercent = QStringLiteral("chartPercent");
const QString kHalf = QStringLiteral("chartHalf");
const QString k3D = QStringLiteral("chart3d");
const QString kDepth = QStringLiteral("chartDepth");
const QString kTilt = QStringLiteral("chartTilt");
const QString kShape = QStringLiteral("chartShape");
const QString kExplode = QStringLiteral("chartExplode");
const QString kExplodeSlice = QStringLiteral("chartExplodeSlice");

const char* const kLegendNames[] = {"none", "top", "right", "bottom"};
const char* const kShapeNames[] = {"box", "cylinder", "cone", "pyramid"};

double radians(double degrees)
{
    return degrees * M_PI / 180.0;
}

// Punkt auf dem Kreis: Winkel im Uhrzeigersinn ab 12 Uhr (y nach unten)
QPointF polar(const QPointF& c, double r, double degrees)
{
    const double a = radians(degrees);
    return {c.x() + r * std::sin(a), c.y() - r * std::cos(a)};
}

// Qt-Winkel (Grad gegen den Uhrzeigersinn ab 3 Uhr) zu «im Uhrzeigersinn ab 12 Uhr»
double qtAngle(double clockwiseFromTop)
{
    return 90.0 - clockwiseFromTop;
}

// Rechteck mit gerundeten Ecken nur am Datenende (Säule oben bzw. unten, Balken rechts bzw. links)
enum class End { Top, Bottom, Left, Right };
QPainterPath roundedEnd(const QRectF& rIn, double radius, End end)
{
    const QRectF r = rIn.normalized();
    QPainterPath p;
    const double rr = std::clamp(radius, 0.0, std::min(r.width(), r.height()) / 2.0);
    if (rr < 1e-3) {
        p.addRect(r);
        return p;
    }
    const double d = 2.0 * rr;
    switch (end) {
    case End::Top:
        p.moveTo(r.left(), r.bottom());
        p.lineTo(r.left(), r.top() + rr);
        p.arcTo(QRectF(r.left(), r.top(), d, d), 180.0, -90.0);
        p.lineTo(r.right() - rr, r.top());
        p.arcTo(QRectF(r.right() - d, r.top(), d, d), 90.0, -90.0);
        p.lineTo(r.right(), r.bottom());
        break;
    case End::Bottom:
        p.moveTo(r.left(), r.top());
        p.lineTo(r.right(), r.top());
        p.lineTo(r.right(), r.bottom() - rr);
        p.arcTo(QRectF(r.right() - d, r.bottom() - d, d, d), 0.0, -90.0);
        p.lineTo(r.left() + rr, r.bottom());
        p.arcTo(QRectF(r.left(), r.bottom() - d, d, d), 270.0, -90.0);
        break;
    case End::Right:
        p.moveTo(r.left(), r.top());
        p.lineTo(r.right() - rr, r.top());
        p.arcTo(QRectF(r.right() - d, r.top(), d, d), 90.0, -90.0);
        p.lineTo(r.right(), r.bottom() - rr);
        p.arcTo(QRectF(r.right() - d, r.bottom() - d, d, d), 0.0, -90.0);
        p.lineTo(r.left(), r.bottom());
        break;
    case End::Left:
        p.moveTo(r.right(), r.top());
        p.lineTo(r.right(), r.bottom());
        p.lineTo(r.left() + rr, r.bottom());
        p.arcTo(QRectF(r.left(), r.bottom() - d, d, d), 270.0, -90.0);
        p.lineTo(r.left(), r.top() + rr);
        p.arcTo(QRectF(r.left(), r.top(), d, d), 180.0, -90.0);
        break;
    }
    p.closeSubpath();
    return p;
}

// --- Schrift -----------------------------------------------------------------------------------------------------------

struct Font {
    QString family;
    double pt = 9.0;
    bool bold = false;
};

QFont qtFont(const Font& f)
{
    QFont font(f.family);
    font.setPixelSize(std::max(1, int(std::lround(f.pt * kPt * kUnits))));
    font.setBold(f.bold);
    font.setHintingPreference(QFont::PreferNoHinting);
    font.setKerning(true);
    return font;
}

// Masse einer Schrift in mm
struct Metrics {
    QFontMetricsF fm;
    explicit Metrics(const Font& f) : fm(qtFont(f)) {}
    double width(const QString& s) const { return fm.horizontalAdvance(s) / kUnits; }
    double ascent() const { return fm.ascent() / kUnits; }
    double descent() const { return fm.descent() / kUnits; }
    double height() const { return (fm.ascent() + fm.descent()) / kUnits; }
    double capHeight() const { return fm.capHeight() / kUnits; }
    QString elide(const QString& s, double width) const { return fm.elidedText(s, Qt::ElideRight, std::max(0.0, width) * kUnits); }
};

// Zeichnung samt Beschriftung aufbauen
class Builder {
public:
    explicit Builder(Drawing& d) : m_d(d) {}

    void fill(const QPainterPath& path, const Color& c)
    {
        Shape s;
        s.path = path;
        s.fill = c;
        m_d.shapes << s;
    }
    void stroke(const QPainterPath& path, const Color& c, double width, bool round = true)
    {
        Shape s;
        s.path = path;
        s.stroke = c;
        s.width = width;
        s.round = round;
        m_d.shapes << s;
    }
    // Text mit Bezugspunkt at; align: Qt::AlignLeft/HCenter/Right und AlignTop/VCenter (Mitte der Grossbuchstaben)/
    // AlignBaseline/AlignBottom. Liefert das Rechteck der Zeile.
    QRectF text(const QString& content, const Font& f, const QPointF& at, Qt::Alignment align, const Color& color)
    {
        if (content.isEmpty())
            return {};
        QTextLayout layout(content, qtFont(f));
        QTextOption option;
        option.setWrapMode(QTextOption::NoWrap);
        layout.setTextOption(option);
        layout.beginLayout();
        QTextLine line = layout.createLine();
        if (!line.isValid()) {
            layout.endLayout();
            return {};
        }
        line.setLineWidth(1.0e6);
        line.setPosition(QPointF(0.0, 0.0));
        layout.endLayout();
        const double width = line.naturalTextWidth() / kUnits;
        const double ascent = line.ascent() / kUnits, descent = line.descent() / kUnits;
        double x = at.x();
        if (align & Qt::AlignHCenter)
            x -= width / 2.0;
        else if (align & Qt::AlignRight)
            x -= width;
        double baseline = at.y() + ascent; // oben
        if (align & Qt::AlignVCenter)
            baseline = at.y() + QFontMetricsF(qtFont(f)).capHeight() / kUnits / 2.0;
        else if (align & Qt::AlignBaseline)
            baseline = at.y();
        else if (align & Qt::AlignBottom)
            baseline = at.y() - descent;
        const QPointF shift(x * kUnits, baseline * kUnits - line.ascent());
        TextPiece piece;
        piece.color = color;
        QPainterPath units;
        units.setFillRule(Qt::WindingFill);
        for (QGlyphRun run : line.glyphRuns()) {
            QList<QPointF> positions = run.positions();
            for (QPointF& p : positions)
                p += shift;
            run.setPositions(positions);
            const QRawFont raw = run.rawFont();
            const QList<quint32> glyphs = run.glyphIndexes();
            for (int i = 0; i < glyphs.size() && i < positions.size(); ++i)
                units.addPath(raw.pathForGlyph(glyphs[i]).translated(positions[i]));
            piece.runs << run;
        }
        piece.path = QTransform::fromScale(1.0 / kUnits, 1.0 / kUnits).map(units);
        piece.path.setFillRule(Qt::WindingFill);
        m_d.texts << piece;
        m_d.labels << ChartObject::Label{content, QPointF(x, baseline - ascent), f.pt, f.bold, color};
        return QRectF(x, baseline - ascent, width, ascent + descent);
    }

private:
    Drawing& m_d;
};

// Weiss oder fast Schwarz auf einer Füllung
Color inkOn(const Color& fill)
{
    return chart::luminance(fill) > 0.36 ? Color(0x1a, 0x1a, 0x1a) : Color(255, 255, 255);
}

// Kreis- bzw. Ringstück von a0 über sweep Grad mit Lücke gap (mm) zu den Nachbarn; inner = 0: Kreisstück
QPainterPath slicePath(const QPointF& c, double outer, double inner, double a0, double sweep, double gap)
{
    QPainterPath p;
    if (sweep >= 359.999) {
        p.addEllipse(c, outer, outer);
        if (inner > 0.0)
            p.addEllipse(c, inner, inner);
        p.setFillRule(Qt::OddEvenFill);
        return p;
    }
    const double h = gap / 2.0;
    double dOuter = outer > h ? std::asin(h / outer) * 180.0 / M_PI : 0.0;
    if (sweep - 2.0 * dOuter < 0.3)
        dOuter = 0.0; // zu schmal für eine Lücke
    const QRectF outerRect(c.x() - outer, c.y() - outer, 2 * outer, 2 * outer);
    if (inner <= 0.0) {
        const double half = radians(std::min(sweep, 359.0) / 2.0);
        const double apex = dOuter > 0.0 && std::sin(half) > 1e-6 ? std::min(h / std::sin(half), outer * 0.5) : 0.0;
        p.moveTo(polar(c, apex, a0 + sweep / 2.0));
        p.lineTo(polar(c, outer, a0 + dOuter));
        p.arcTo(outerRect, qtAngle(a0 + dOuter), -(sweep - 2 * dOuter));
        p.closeSubpath();
        return p;
    }
    double dInner = inner > h ? std::asin(h / inner) * 180.0 / M_PI : 0.0;
    if (dOuter == 0.0 || sweep - 2.0 * dInner < 0.3)
        dInner = dOuter == 0.0 ? 0.0 : std::min(dInner, sweep / 2.0 - 0.15);
    const QRectF innerRect(c.x() - inner, c.y() - inner, 2 * inner, 2 * inner);
    p.moveTo(polar(c, outer, a0 + dOuter));
    p.arcTo(outerRect, qtAngle(a0 + dOuter), -(sweep - 2 * dOuter));
    p.lineTo(polar(c, inner, a0 + sweep - dInner));
    p.arcTo(innerRect, qtAngle(a0 + sweep - dInner), sweep - 2 * dInner);
    p.closeSubpath();
    return p;
}

// Kanten eines Stücks wie bei slicePath: Winkel am Aussen- und am Innenrand, beim Kreisstück die innere Ecke
struct SliceEdges {
    double outer0, outer1;
    double inner0, inner1;
    QPointF apex;
};
SliceEdges sliceEdges(const QPointF& c, double outer, double inner, double a0, double sweep, double gap)
{
    SliceEdges e{a0, a0 + sweep, a0, a0 + sweep, c};
    if (sweep >= 359.999)
        return e;
    const double h = gap / 2.0;
    double dOuter = outer > h ? std::asin(h / outer) * 180.0 / M_PI : 0.0;
    if (sweep - 2.0 * dOuter < 0.3)
        dOuter = 0.0;
    e.outer0 = a0 + dOuter;
    e.outer1 = a0 + sweep - dOuter;
    if (inner <= 0.0) {
        const double half = radians(std::min(sweep, 359.0) / 2.0);
        const double apex = dOuter > 0.0 && std::sin(half) > 1e-6 ? std::min(h / std::sin(half), outer * 0.5) : 0.0;
        e.apex = polar(c, apex, a0 + sweep / 2.0);
        return e;
    }
    double dInner = inner > h ? std::asin(h / inner) * 180.0 / M_PI : 0.0;
    if (dOuter == 0.0 || sweep - 2.0 * dInner < 0.3)
        dInner = dOuter == 0.0 ? 0.0 : std::min(dInner, sweep / 2.0 - 0.15);
    e.inner0 = a0 + dInner;
    e.inner1 = a0 + sweep - dInner;
    return e;
}

// Teile von [a, b] (Grad), die in [lo, hi] + k · 360 liegen
QList<std::pair<double, double>> clipAngles(double a, double b, double lo, double hi)
{
    QList<std::pair<double, double>> out;
    for (int k = -2; k <= 3; ++k) {
        const double s = std::max(a, lo + 360.0 * k), e = std::min(b, hi + 360.0 * k);
        if (e - s > 1e-6)
            out << std::pair{s, e};
    }
    return out;
}

// --- Aufbau ----------------------------------------------------------------------------------------------------------

struct Context {
    const ChartObject& o;
    Builder& b;
    Drawing& d;
    QLocale locale;
    Font base, small, bold;
    double fmm = 3.0;       // Schriftgrösse in mm
    double gap = 2.0;       // Abstand zwischen Teilen
    Color surface;          // Untergrund (Hintergrund oder Papier)
    Color text, secondary, gridColor, axisColor;
    QString unit{};    // Einheit der Werte (100 %: «%»)
    int decimals = -1; // Nachkommastellen der Werte
};

QString valueText(const Context& x, double v)
{
    return chart::formatNumber(v, x.locale, x.decimals, x.unit);
}

// Legende (Reihen bzw. Kategorien); liefert den Platz, der übrig bleibt
QRectF layoutLegend(Context& x, QRectF area)
{
    const ChartObject& o = x.o;
    const Kind kind = o.kind();
    if (o.legend() == ChartObject::Legend::None || kind == Kind::Progress)
        return area;
    QStringList names;
    if (kind == Kind::Pie || kind == Kind::Donut)
        names = o.data().categories;
    else
        for (const chart::Series& s : o.data().series)
            names << s.name;
    // Eine einzige Reihe braucht keine Legende: der Titel sagt, was zu sehen ist
    if (names.isEmpty() || (chart::isCartesian(kind) && names.size() < 2))
        return area;
    const Metrics m(x.base);
    const double sw = x.fmm * 0.78;                 // Farbfeld
    const double keyW = kind == Kind::Line ? sw * 1.9 : sw;
    const double textGap = sw * 0.55;
    const double itemGap = x.fmm * 1.4;
    const double rowH = m.height();
    const double rowGap = x.fmm * 0.35;
    auto key = [&](int i, const QRectF& r) {
        const Color c = o.color(i);
        if (kind == Kind::Line) {
            QPainterPath line;
            line.moveTo(r.left(), r.center().y());
            line.lineTo(r.right(), r.center().y());
            x.b.stroke(line, c, std::min(o.lineWidth(), sw * 0.45));
            if (o.markers()) {
                QPainterPath dot;
                dot.addEllipse(r.center(), sw * 0.32, sw * 0.32);
                x.b.fill(dot, c);
            }
        } else {
            QPainterPath sq;
            sq.addRoundedRect(QRectF(r.left(), r.center().y() - sw / 2.0, sw, sw), sw * 0.22, sw * 0.22);
            x.b.fill(sq, c);
        }
    };
    if (o.legend() == ChartObject::Legend::Right) {
        const double maxText = std::max(x.fmm * 3.0, area.width() * 0.34 - keyW - textGap);
        double width = 0.0;
        QStringList shown;
        for (const QString& n : std::as_const(names)) {
            shown << m.elide(n, maxText);
            width = std::max(width, keyW + textGap + m.width(shown.last()));
        }
        const double height = names.size() * rowH + (names.size() - 1) * rowGap;
        const double left = area.right() - width;
        double y = area.center().y() - height / 2.0;
        for (int i = 0; i < shown.size(); ++i) {
            const QRectF row(left, y, width, rowH);
            key(i, QRectF(left, y, keyW, rowH));
            x.b.text(shown[i], x.base, QPointF(left + keyW + textGap, row.center().y()), Qt::AlignLeft | Qt::AlignVCenter, x.text);
            y += rowH + rowGap;
        }
        area.setRight(left - x.gap * 2.0);
        return area;
    }
    // Oben bzw. unten: Zeilen von links, umbrechen, wenn die Breite nicht reicht
    QList<QList<int>> rows{{}};
    QList<double> widths;
    double rowWidth = 0.0;
    for (int i = 0; i < names.size(); ++i) {
        const QString n = m.elide(names[i], area.width() - keyW - textGap);
        const double w = keyW + textGap + m.width(n);
        widths << w;
        if (!rows.last().isEmpty() && rowWidth + itemGap + w > area.width()) {
            rows << QList<int>{};
            rowWidth = 0.0;
        }
        rowWidth += (rows.last().isEmpty() ? 0.0 : itemGap) + w;
        rows.last() << i;
    }
    const double height = rows.size() * rowH + (rows.size() - 1) * rowGap;
    const bool top = o.legend() == ChartObject::Legend::Top;
    double y = top ? area.top() : area.bottom() - height;
    for (const QList<int>& row : std::as_const(rows)) {
        double left = area.left();
        for (int i : row) {
            key(i, QRectF(left, y, keyW, rowH));
            const QString n = m.elide(names[i], area.width() - keyW - textGap);
            x.b.text(n, x.base, QPointF(left + keyW + textGap, y + rowH / 2.0), Qt::AlignLeft | Qt::AlignVCenter, x.text);
            left += widths[i] + itemGap;
        }
        y += rowH + rowGap;
    }
    if (top)
        area.setTop(area.top() + height + x.gap * 1.3);
    else
        area.setBottom(area.bottom() - height - x.gap * 1.3);
    return area;
}

// Achsenbeschriftung der Werte
QStringList tickTexts(const Context& x, const chart::Ticks& t)
{
    const bool compact = std::max(std::abs(t.min), std::abs(t.max)) >= 10000.0;
    QStringList out;
    for (double v : t.values)
        out << (compact ? chart::formatCompact(v, x.locale, x.unit) : chart::formatNumber(v, x.locale, t.decimals, x.unit));
    return out;
}

// --- 3D: Säulen, Balken, Linien, Flächen (ROKA 19.12.2026) ------------------------------------------------------------

// Kasten hinter den Säulen und Bändern: Tiefe und die Abbildung der Vorderseite
struct Box3D {
    chart::d3::Oblique view;
    double total = 0.0; // ganze Tiefe des Kastens (mm, vor der Verkürzung)
    double z0 = 0.0;    // Körper vorne
    double z1 = 0.0;    // Körper hinten
    double slot = 0.0;  // Bänder: Tiefe je Reihe
    bool horizontal = false, stacked = false, percent = false;
    std::function<double(int)> center; // Mitte der Kategorie auf der Vorderseite
    std::function<double(double)> pos; // Wert → Lage auf der Werteachse
};

using Ranges = QList<QList<std::pair<double, double>>>;

// Säulen und Balken als Körper; gemalt von links nach rechts (Balken: von unten nach oben), im Stapel von innen nach aussen
void layoutBodies3D(Context& x, const chart::Data& data, const Ranges& ranges, const Box3D& box, double barW, double groupW, double surfaceGap,
                    double band)
{
    namespace d3 = chart::d3;
    const ChartObject& o = x.o;
    const bool horizontal = box.horizontal, stacked = box.stacked;
    const int ns = data.seriesCount();
    const d3::Body shape = d3::Body(int(o.bodyShape()));
    const bool pointed = shape == d3::Body::Cone || shape == d3::Body::Pyramid;
    const QList<double> totalsUp = chart::stackTotals(data, true), totalsDown = chart::stackTotals(data, false);
    // Kegel und Pyramide gestapelt: einer je Kategorie mit der Spitze bei der Summe, die Teile sind Stümpfe davon
    auto taper = [&](int c, double v, double p) {
        if (!pointed)
            return 1.0;
        const double base = box.pos(0.0), apex = box.pos(v >= 0.0 ? totalsUp[c] : totalsDown[c]);
        return std::abs(apex - base) < 1e-9 ? 0.0 : std::clamp((apex - p) / (apex - base), 0.0, 1.0);
    };
    struct Item {
        double primary, secondary;
        int s, c;
        d3::BodySpec spec;
    };
    QList<Item> items;
    for (int s = 0; s < ns; ++s)
        for (int c = 0; c < data.categoryCount(); ++c) {
            const double v = data.value(s, c);
            if (chart::isEmpty(v))
                continue;
            double from = 0.0, to = v;
            if (stacked)
                std::tie(from, to) = ranges[s][c];
            if (from == to)
                continue;
            const double lead = box.center(c) - groupW / 2.0 + (stacked ? 0.0 : s * (barW + surfaceGap));
            double a = box.pos(from), e = box.pos(to);
            if (stacked) {
                bool outermost = true;
                for (int t = s + 1; t < ns && outermost; ++t) {
                    const double w = data.value(t, c);
                    outermost = chart::isEmpty(w) || w == 0.0 || (w > 0.0) != (v > 0.0);
                }
                const double dir = e > a ? 1.0 : -1.0;
                if (std::abs(from) > 1e-12)
                    a += dir * surfaceGap / 2.0;
                if (!outermost)
                    e -= dir * surfaceGap / 2.0;
                if ((e - a) * dir <= 0.0)
                    continue;
            }
            d3::BodySpec spec;
            spec.horizontal = horizontal;
            spec.from = a;
            spec.to = e;
            spec.across = lead + barW / 2.0;
            spec.halfWidth = barW / 2.0;
            spec.z0 = box.z0;
            spec.z1 = box.z1;
            spec.scaleFrom = stacked ? taper(c, v, a) : 1.0;
            spec.scaleTo = stacked ? taper(c, v, e) : (pointed ? 0.0 : 1.0);
            // Weiter rechts bzw. weiter oben liegt näher beim Betrachter: später malen
            const double mid = (a + e) / 2.0;
            items << Item{horizontal ? -spec.across : lead, horizontal ? mid : -mid, s, c, spec};
        }
    std::stable_sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.primary != b.primary ? a.primary < b.primary : a.secondary < b.secondary;
    });
    QList<QMap<int, QPainterPath>> outlines(ns);
    for (const Item& it : std::as_const(items)) {
        QPainterPath outline;
        for (const d3::Face& f : d3::body(shape, it.spec, o.color(it.s), box.view, &outline))
            x.b.fill(f.path, f.color);
        outlines[it.s].insert(it.c, outline);
    }
    for (int s = 0; s < ns; ++s)
        for (const QPainterPath& p : std::as_const(outlines[s]))
            x.d.marks[s] << p;
    if (!o.valueLabels())
        return;
    // Werte flach: über bzw. neben dem Ende des Körpers, gestapelt auf der Vorderseite der Teile
    const Metrics ms(x.small);
    const double pad = x.gap * 0.35, zMid = (box.z0 + box.z1) / 2.0;
    auto at3 = [&](double along, double across, double z) {
        return box.view.map(horizontal ? d3::Vec3{along, across, z} : d3::Vec3{across, along, z});
    };
    auto endLabel = [&](const QString& label, const Font& f, double end, double across, bool positive) {
        const QPointF p = at3(end, across, positive ? box.z1 : box.z0), m = at3(end, across, zMid);
        if (horizontal)
            x.b.text(label, f, QPointF(positive ? p.x() + pad : p.x() - pad, m.y()), (positive ? Qt::AlignLeft : Qt::AlignRight) | Qt::AlignVCenter, x.text);
        else
            x.b.text(label, f, QPointF(m.x(), positive ? p.y() - pad : p.y() + pad), Qt::AlignHCenter | (positive ? Qt::AlignBottom : Qt::AlignTop), x.text);
    };
    for (int c = 0; c < data.categoryCount(); ++c) {
        for (int s = 0; s < ns; ++s) {
            const double v = data.value(s, c);
            if (chart::isEmpty(v))
                continue;
            const QString label = valueText(x, v);
            const double w = ms.width(label);
            if (stacked) {
                const auto [from, to] = ranges[s][c];
                const double length = std::abs(box.pos(to) - box.pos(from));
                const double mid = (box.pos(from) + box.pos(to)) / 2.0;
                const double scale = taper(c, v, mid);
                const double across = barW * scale;
                const bool fits = horizontal ? (w + x.fmm * 0.6 < length && ms.height() * 1.05 < across)
                                             : (w + x.fmm * 0.4 < across && ms.height() * 1.15 < length);
                if (!fits)
                    continue;
                const double z = zMid - (box.z1 - box.z0) / 2.0 * scale; // Vorderseite
                x.b.text(label, x.small, at3(mid, box.center(c), z), Qt::AlignHCenter | Qt::AlignVCenter, inkOn(o.color(s)));
                continue;
            }
            const double lead = box.center(c) - groupW / 2.0 + s * (barW + surfaceGap) + barW / 2.0;
            if (!horizontal && ns > 1 && w > barW + surfaceGap + band * 0.26 / ns)
                continue;
            endLabel(label, x.small, box.pos(v), lead, v >= 0);
        }
        if (stacked && ns > 1 && !box.percent) {
            Font f = x.small;
            f.bold = true;
            for (const bool up : {true, false}) {
                const double total = up ? totalsUp[c] : totalsDown[c];
                if (total != 0.0)
                    endLabel(valueText(x, total), f, box.pos(total), box.center(c), up);
            }
        }
    }
}

// Linien und Flächen als Bänder mit Tiefe: jede Reihe in ihrer Reihe hintereinander (die grösste hinten, damit sie die
// kleineren nicht verdeckt), gestapelte Flächen alle in einem Band; Linien als schmales Band mit kleiner Dicke
void layoutRibbons3D(Context& x, const chart::Data& data, const Ranges& ranges, const Box3D& box)
{
    namespace d3 = chart::d3;
    const ChartObject& o = x.o;
    const bool area = o.kind() == Kind::Area;
    const bool stacked = box.stacked && area;
    const int ns = data.seriesCount(), nc = data.categoryCount();
    auto point = [&](int c, double v) { return QPointF(box.center(c), box.pos(v)); };
    auto curve = [&](const QList<QPointF>& pts) {
        if (o.smooth())
            return chart::smoothPath(pts);
        QPainterPath p;
        if (!pts.isEmpty())
            p.moveTo(pts.first());
        for (qsizetype i = 1; i < pts.size(); ++i)
            p.lineTo(pts[i]);
        return p;
    };
    auto segments = [&](int s) {
        QList<QList<QPointF>> out{{}};
        for (int c = 0; c < nc; ++c) {
            const double v = data.value(s, c);
            if (chart::isEmpty(v)) {
                if (!out.last().isEmpty())
                    out << QList<QPointF>{};
                continue;
            }
            out.last() << point(c, v);
        }
        if (out.last().isEmpty())
            out.removeLast();
        return out;
    };
    QList<int> slotOf(ns, 0);
    if (!stacked) {
        QList<std::pair<double, int>> order;
        for (int s = 0; s < ns; ++s) {
            double sum = 0.0;
            for (int c = 0; c < nc; ++c)
                if (const double v = data.value(s, c); !chart::isEmpty(v))
                    sum += std::abs(v);
            order << std::pair{sum, s};
        }
        std::stable_sort(order.begin(), order.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        for (int k = 0; k < order.size(); ++k)
            slotOf[order[k].second] = ns - 1 - k;
    }
    const double zero = box.pos(0.0);
    const double thick = std::max(o.lineWidth() * 2.2, x.fmm * 0.3); // Dicke der Linie
    struct Piece {
        int s;
        QPolygonF polygon;
    };
    QList<Piece> pieces;
    for (int s = 0; s < ns; ++s) {
        if (stacked) {
            QList<QPointF> upper, lower;
            for (int c = 0; c < nc; ++c) {
                upper << QPointF(box.center(c), box.pos(ranges[s][c].second));
                lower << QPointF(box.center(c), box.pos(ranges[s][c].first));
            }
            if (upper.isEmpty())
                continue;
            QPainterPath band = curve(upper);
            band.lineTo(lower.last());
            band.connectPath(curve(lower).toReversed());
            band.closeSubpath();
            pieces << Piece{s, d3::flatten(band)};
            continue;
        }
        for (const QList<QPointF>& seg : segments(s)) {
            if (area) {
                QPainterPath shape = curve(seg);
                shape.lineTo(seg.last().x(), zero);
                shape.lineTo(seg.first().x(), zero);
                shape.closeSubpath();
                pieces << Piece{s, d3::flatten(shape)};
                continue;
            }
            QPolygonF band;
            if (seg.size() == 1) {
                // einzelner Wert: ein kleiner Würfel
                band << seg.first() + QPointF(-thick, -thick) << seg.first() + QPointF(thick, -thick) << seg.first() + QPointF(thick, thick)
                     << seg.first() + QPointF(-thick, thick);
            } else {
                const QPolygonF line = d3::flatten(curve(seg));
                for (const QPointF& p : line)
                    band << p - QPointF(0.0, thick / 2.0);
                for (qsizetype i = line.size() - 1; i >= 0; --i)
                    band << line[i] + QPointF(0.0, thick / 2.0);
            }
            pieces << Piece{s, band};
        }
    }
    // Hintere Reihen zuerst; gestapelt von unten nach oben
    std::stable_sort(pieces.begin(), pieces.end(), [&](const Piece& a, const Piece& b) { return slotOf[a.s] > slotOf[b.s]; });
    auto zRange = [&](int s) {
        const double z = slotOf[s] * box.slot;
        return std::pair{z + box.slot * 0.14, z + box.slot * 0.86};
    };
    for (const Piece& piece : std::as_const(pieces)) {
        const auto [z0, z1] = zRange(piece.s);
        QPainterPath outline;
        for (const d3::Face& f : d3::prism(piece.polygon, z0, z1, o.color(piece.s), box.view, &outline))
            x.b.fill(f.path, f.color);
        x.d.marks[piece.s] << outline;
    }
    if (!o.valueLabels())
        return;
    const Metrics ms(x.small);
    for (int s = 0; s < ns; ++s)
        for (int c = 0; c < nc; ++c) {
            const double v = data.value(s, c);
            if (chart::isEmpty(v))
                continue;
            const double shown = stacked ? ranges[s][c].second : v;
            const double top = box.pos(shown) - (area ? 0.0 : thick / 2.0);
            const QPointF p = box.view.map(d3::Vec3{box.center(c), top, zRange(s).first});
            x.b.text(valueText(x, v), x.small, QPointF(p.x(), p.y() - x.gap * 0.4), Qt::AlignHCenter | Qt::AlignBottom, x.text);
        }
}

// Säulen, Linie, Fläche (Werte senkrecht) und Balken (Werte waagrecht)
void layoutCartesian(Context& x, QRectF area)
{
    const ChartObject& o = x.o;
    const Kind kind = o.kind();
    const bool horizontal = kind == Kind::Bar;
    const bool stacked = o.stacked() && chart::canStack(kind);
    // 100 %: Anteile statt Werte, Achse und Beschriftung in Prozent
    const bool percent = stacked && o.percent();
    const chart::Data percentCopy = percent ? chart::percentData(o.data()) : chart::Data();
    const chart::Data& data = percent ? percentCopy : o.data();
    if (percent) {
        x.unit = QStringLiteral("%");
        x.decimals = o.decimals() >= 0 ? o.decimals() : 0;
    }
    const int n = std::max(1, data.categoryCount());
    const int ns = data.seriesCount();
    const Metrics m(x.base), ms(x.small);
    const auto [lo, hi] = chart::valueRange(data, stacked);
    const auto ranges = chart::stackRanges(data);
    x.d.marks = QList<QList<QPainterPath>>(ns);
    const bool threeD = o.drawsThreeD();
    // Kegel und Pyramiden in 3D etwas breiter: oben sind sie schmal
    const bool pointed = threeD && (o.bodyShape() == ChartObject::BodyShape::Cone || o.bodyShape() == ChartObject::BodyShape::Pyramid);
    // Säulen und Balken: Breite je Kategorie (band), einzeln bzw. gruppiert
    struct Bars {
        double barW, groupW, surfaceGap;
    };
    auto barsFor = [&](double band) {
        const double surfaceGap = std::clamp(band * 0.025, 0.2, 0.6);
        const double maxBar = x.fmm * (stacked ? 4.2 : 3.2);
        double barW, groupW;
        if (stacked || ns <= 1) {
            barW = pointed ? std::min(band * 0.72, maxBar * 1.4) : std::min(band * 0.56, maxBar);
            groupW = barW;
        } else {
            const double g = band * (horizontal ? 0.68 : 0.74);
            barW = std::min((g - surfaceGap * (ns - 1)) / ns, maxBar);
            groupW = barW * ns + surfaceGap * (ns - 1);
        }
        barW = std::max(barW, 0.05);
        return Bars{barW, groupW, surfaceGap};
    };

    // 3D (ROKA 19.12.2026): die Zeichenfläche wird zur Vorderseite eines Kastens mit Boden, linker Wand und Rückwand; die
    // Tiefe geht nach rechts oben. Säulen und Balken stehen als Körper in der Mitte der Tiefe, Linien und Flächen liegen als
    // Bänder hintereinander (gestapelt: alle in einem Band).
    const chart::d3::Oblique view = chart::d3::Oblique::fromTilt(o.tilt());
    const double depthFactor = o.depth() / 50.0;
    auto depthFor = [&](const QSizeF& front) {
        const double band = std::max(1e-6, (horizontal ? front.height() : front.width()) / n);
        Box3D d;
        if (kind == Kind::Column || kind == Kind::Bar) {
            const double body = barsFor(band).barW * depthFactor; // 50 %: so tief wie breit
            d.total = body * 1.5;
            d.z0 = body * 0.25;
            d.z1 = d.z0 + body;
        } else {
            d.slot = band * 0.5 * depthFactor;
            d.total = d.slot * (stacked ? 1 : std::max(1, ns));
        }
        return d;
    };
    // Vorderseite zu einer Zeichenfläche: Platz für die Tiefe rechts und oben (höchstens 40 %)
    auto frontOf = [&](const QRectF& p) {
        QRectF f = p;
        for (int i = 0; i < 5; ++i) {
            const QPointF off = view.offset(depthFor(f.size()).total);
            const double ox = std::min(off.x(), p.width() * 0.4), oy = std::min(-off.y(), p.height() * 0.4);
            f = QRectF(p.left(), p.top() + oy, p.width() - ox, p.height() - oy);
        }
        return f;
    };

    // Kategorien: längste Beschriftung
    double catW = 0.0;
    for (const QString& c : data.categories)
        catW = std::max(catW, m.width(c));

    QRectF plot = area;
    chart::Ticks ticks;
    QStringList tickLabels;
    double valueLabelW = 0.0;
    if (o.valueLabels()) {
        const QList<double> up = chart::stackTotals(data, true), down = chart::stackTotals(data, false);
        for (int s = 0; s < ns; ++s)
            for (int c = 0; c < data.categoryCount(); ++c)
                if (const double v = data.value(s, c); !chart::isEmpty(v))
                    valueLabelW = std::max(valueLabelW, ms.width(valueText(x, stacked ? (v >= 0 ? up[c] : down[c]) : v)));
    }
    if (!horizontal) {
        const double labelRow = m.height();
        plot.setBottom(area.bottom() - labelRow - x.gap * 0.5);
        plot.setTop(area.top() + m.capHeight() / 2.0 + (o.valueLabels() ? ms.height() * 1.1 : 0.0));
        double valueHeight = plot.height();
        for (int pass = 0; pass < (threeD ? 2 : 1); ++pass) {
            const int target = std::clamp(int(valueHeight / (x.fmm * 2.6)), 2, 8);
            ticks = chart::niceTicks(lo, hi, target, true);
            tickLabels = tickTexts(x, ticks);
            double tickW = 0.0;
            for (const QString& t : std::as_const(tickLabels))
                tickW = std::max(tickW, m.width(t));
            plot.setLeft(area.left() + tickW + x.gap * 0.8);
            plot.setRight(area.right());
            if (threeD)
                valueHeight = frontOf(plot).height(); // die Werteachse steht an der Vorderseite
        }
    } else {
        const double catLabelW = std::min(catW, area.width() * 0.32);
        plot.setLeft(area.left() + catLabelW + x.gap * 0.8);
        plot.setBottom(area.bottom() - m.height() - x.gap * 0.5);
        plot.setTop(area.top());
        // Teilstriche so, dass ihre Beschriftungen nebeneinander Platz haben
        int target = std::clamp(int((area.width() * 0.7) / (x.fmm * 5.0)), 2, 8);
        for (int attempt = 0; attempt < 4; ++attempt) {
            ticks = chart::niceTicks(lo, hi, target, true);
            tickLabels = tickTexts(x, ticks);
            double tickW = 0.0;
            for (const QString& t : std::as_const(tickLabels))
                tickW = std::max(tickW, m.width(t));
            const double right = area.right() - std::max(m.width(tickLabels.last()) / 2.0, o.valueLabels() ? valueLabelW + x.gap * 0.5 : 0.0);
            plot.setRight(right);
            const double spacing = (threeD ? frontOf(plot).width() : plot.width()) / std::max<qsizetype>(1, ticks.values.size() - 1);
            if (spacing >= tickW + x.fmm * 1.2 || target <= 2)
                break;
            target = std::max(2, target - 2);
        }
    }
    if (plot.width() <= 1.0 || plot.height() <= 1.0)
        return;
    x.d.plot = plot;
    // 3D: ab hier ist plot die Vorderseite des Kastens
    Box3D depth;
    if (threeD) {
        plot = frontOf(x.d.plot);
        depth = depthFor(plot.size());
        const QPointF off = view.offset(depth.total);
        const double fit = std::min({1.0, (x.d.plot.width() - plot.width()) / std::max(1e-9, off.x()),
                                     (x.d.plot.height() - plot.height()) / std::max(1e-9, -off.y())});
        depth.total *= fit;
        depth.z0 *= fit;
        depth.z1 *= fit;
        depth.slot *= fit;
    }
    const double span = std::max(1e-12, ticks.max - ticks.min);
    // Wert → Lage auf der Werteachse
    auto pos = [&](double v) {
        const double t = (v - ticks.min) / span;
        return horizontal ? plot.left() + t * plot.width() : plot.bottom() - t * plot.height();
    };
    const double zero = pos(std::clamp(0.0, ticks.min, ticks.max));

    // Gitter und Beschriftung der Werte
    const double hair = std::max(0.12, x.fmm * 0.05);
    if (threeD) {
        // Linke Wand, Rückwand und Boden; Gitter auf den Wänden entlang der Werteachse, die Null kräftiger
        const QPointF back = view.offset(depth.total);
        auto quad = [](const QPointF& a, const QPointF& b, const QPointF& c, const QPointF& d) {
            QPainterPath q;
            q.moveTo(a);
            q.lineTo(b);
            q.lineTo(c);
            q.lineTo(d);
            q.closeSubpath();
            return q;
        };
        const Color wall = chart::mix(x.text, x.surface, 0.955), ground = chart::mix(x.text, x.surface, 0.9);
        x.b.fill(quad(plot.topLeft(), plot.topLeft() + back, plot.bottomLeft() + back, plot.bottomLeft()), wall);
        x.b.fill(quad(plot.topLeft() + back, plot.topRight() + back, plot.bottomRight() + back, plot.bottomLeft() + back), wall);
        x.b.fill(quad(plot.bottomLeft(), plot.bottomRight(), plot.bottomRight() + back, plot.bottomLeft() + back), ground);
        for (const double v : std::as_const(ticks.values)) {
            const bool zero = std::abs(v) < 1e-12;
            if (std::abs(v - ticks.min) < 1e-12 || (!o.grid() && !zero))
                continue; // am Boden bzw. an der linken Wand
            const double p = pos(v);
            QPainterPath g;
            if (horizontal) {
                g.moveTo(p, plot.bottom());
                g.lineTo(QPointF(p, plot.bottom()) + back);
                g.lineTo(QPointF(p, plot.top()) + back);
            } else {
                g.moveTo(plot.left(), p);
                g.lineTo(QPointF(plot.left(), p) + back);
                g.lineTo(QPointF(plot.right(), p) + back);
            }
            x.b.stroke(g, zero ? x.axisColor : x.gridColor, zero ? hair * 1.6 : hair, false);
        }
    }
    for (int i = 0; i < ticks.values.size(); ++i) {
        const double p = pos(ticks.values[i]);
        if (o.grid() && std::abs(ticks.values[i]) > 1e-12 && !threeD) {
            QPainterPath g;
            g.moveTo(horizontal ? QPointF(p, plot.top()) : QPointF(plot.left(), p));
            g.lineTo(horizontal ? QPointF(p, plot.bottom()) : QPointF(plot.right(), p));
            x.b.stroke(g, x.gridColor, hair, false);
        }
        if (horizontal) {
            const double w = m.width(tickLabels[i]);
            const double cx = std::clamp(p, area.left() + w / 2.0, area.right() - w / 2.0);
            x.b.text(tickLabels[i], x.base, QPointF(cx, plot.bottom() + x.gap * 0.5), Qt::AlignHCenter | Qt::AlignTop, x.secondary);
        } else
            x.b.text(tickLabels[i], x.base, QPointF(plot.left() - x.gap * 0.8, p), Qt::AlignRight | Qt::AlignVCenter, x.secondary);
    }

    // Kategorien
    const double band = (horizontal ? plot.height() : plot.width()) / n;
    auto center = [&](int c) { return horizontal ? plot.top() + band * (c + 0.5) : plot.left() + band * (c + 0.5); };
    if (!horizontal) {
        // Zu enge Beschriftungen: nur jede k-te zeigen
        const int k = std::max(1, int(std::ceil((catW + x.fmm * 0.8) / std::max(1e-6, band))));
        const double room = std::max(x.fmm * 2.0, std::min(band * k - x.fmm * 0.6, area.width()));
        double usedRight = -1.0e9;
        for (int c = 0; c < data.categoryCount(); c += k) {
            const QString label = m.elide(data.categories[c], room);
            const double w = m.width(label);
            // Innerhalb des Rahmens; was dann die vorige Beschriftung berühren würde, entfällt
            const double cx = std::clamp(center(c), area.left() + w / 2.0, area.right() - w / 2.0);
            if (cx - w / 2.0 < usedRight + x.fmm * 0.5)
                continue;
            x.b.text(label, x.base, QPointF(cx, plot.bottom() + x.gap * 0.5), Qt::AlignHCenter | Qt::AlignTop, x.secondary);
            usedRight = cx + w / 2.0;
        }
    } else {
        const int k = std::max(1, int(std::ceil(m.height() * 1.05 / std::max(1e-6, band))));
        const double h = m.height();
        double usedBottom = -1.0e9;
        for (int c = 0; c < data.categoryCount(); c += k) {
            const double cy = std::clamp(center(c), area.top() + h / 2.0, area.bottom() - h / 2.0);
            if (cy - h / 2.0 < usedBottom)
                continue;
            x.b.text(m.elide(data.categories[c], plot.left() - area.left() - x.gap * 0.8), x.base, QPointF(plot.left() - x.gap * 0.8, cy),
                     Qt::AlignRight | Qt::AlignVCenter, x.secondary);
            usedBottom = cy + h / 2.0;
        }
    }

    // Grundlinie bei 0 (nach dem Zeichnen der Marken, darum hier nur vormerken)
    QPainterPath baseline;
    baseline.moveTo(horizontal ? QPointF(zero, plot.top()) : QPointF(plot.left(), zero));
    baseline.lineTo(horizontal ? QPointF(zero, plot.bottom()) : QPointF(plot.right(), zero));

    if (kind == Kind::Column || kind == Kind::Bar) {
        const auto [barW, groupW, surfaceGap] = barsFor(band);
        if (threeD) {
            depth.view = view;
            depth.horizontal = horizontal;
            depth.stacked = stacked;
            depth.percent = percent;
            depth.center = center;
            depth.pos = pos;
            layoutBodies3D(x, data, ranges, depth, barW, groupW, surfaceGap, band);
            return;
        }
        const End posEnd = horizontal ? End::Right : End::Top, negEnd = horizontal ? End::Left : End::Bottom;
        const QList<double> totalsUp = chart::stackTotals(data, true), totalsDown = chart::stackTotals(data, false);
        for (int s = 0; s < ns; ++s) {
            const Color color = o.color(s);
            for (int c = 0; c < data.categoryCount(); ++c) {
                const double v = data.value(s, c);
                if (chart::isEmpty(v))
                    continue;
                double from = 0.0, to = v;
                if (stacked)
                    std::tie(from, to) = ranges[s][c];
                if (from == to)
                    continue;
                const double lead = center(c) - groupW / 2.0 + (stacked ? 0.0 : s * (barW + surfaceGap));
                double a = pos(from), e = pos(to);
                // Gestapelt: Lücke zum Nachbarteil (nicht an der Grundlinie)
                bool outermost = true;
                if (stacked) {
                    for (int t = s + 1; t < ns && outermost; ++t) {
                        const double w = data.value(t, c);
                        outermost = chart::isEmpty(w) || w == 0.0 || (w > 0.0) != (v > 0.0);
                    }
                    const double dir = e > a ? 1.0 : -1.0;
                    if (std::abs(from) > 1e-12)
                        a += dir * surfaceGap / 2.0;
                    if (!outermost)
                        e -= dir * surfaceGap / 2.0;
                    if ((e - a) * dir <= 0.0)
                        continue;
                }
                const QRectF r = horizontal ? QRectF(QPointF(a, lead), QPointF(e, lead + barW)) : QRectF(QPointF(lead, e), QPointF(lead + barW, a));
                const QPainterPath bar = outermost ? roundedEnd(r, o.cornerRadius(), v >= 0 ? posEnd : negEnd) : [&r] {
                    QPainterPath p;
                    p.addRect(r.normalized());
                    return p;
                }();
                x.b.fill(bar, color);
                x.d.marks[s] << bar;
            }
        }
        x.b.stroke(baseline, x.axisColor, hair * 1.6, false);
        // Werte: am Ende der Säule (gestapelt: in den Teilen, sofern Platz, und die Summe am Ende)
        if (o.valueLabels()) {
            const double pad = x.gap * 0.35;
            for (int c = 0; c < data.categoryCount(); ++c) {
                for (int s = 0; s < ns; ++s) {
                    const double v = data.value(s, c);
                    if (chart::isEmpty(v))
                        continue;
                    const QString label = valueText(x, v);
                    const double w = ms.width(label);
                    if (stacked) {
                        const auto [from, to] = ranges[s][c];
                        const double length = std::abs(pos(to) - pos(from));
                        const double across = barW;
                        const bool fits = horizontal ? (w + x.fmm * 0.6 < length && ms.height() * 1.05 < across)
                                                     : (w + x.fmm * 0.4 < across && ms.height() * 1.15 < length);
                        if (!fits)
                            continue;
                        const double mid = (pos(from) + pos(to)) / 2.0;
                        const QPointF at = horizontal ? QPointF(mid, center(c)) : QPointF(center(c), mid);
                        x.b.text(label, x.small, at, Qt::AlignHCenter | Qt::AlignVCenter, inkOn(o.color(s)));
                        continue;
                    }
                    const double lead = center(c) - groupW / 2.0 + s * (barW + surfaceGap) + barW / 2.0;
                    if (!horizontal && ns > 1 && w > barW + surfaceGap + band * 0.26 / ns)
                        continue; // passt nicht über die Säule
                    const double end = pos(v);
                    if (horizontal)
                        x.b.text(label, x.small, QPointF(v >= 0 ? end + pad : end - pad, lead),
                                 (v >= 0 ? Qt::AlignLeft : Qt::AlignRight) | Qt::AlignVCenter, x.text);
                    else
                        x.b.text(label, x.small, QPointF(lead, v >= 0 ? end - pad : end + pad),
                                 Qt::AlignHCenter | (v >= 0 ? Qt::AlignBottom : Qt::AlignTop), x.text);
                }
                if (stacked && ns > 1 && !percent) {
                    for (const bool up : {true, false}) {
                        const double total = up ? totalsUp[c] : totalsDown[c];
                        if (total == 0.0)
                            continue;
                        const double end = pos(total);
                        const QString label = valueText(x, total);
                        Font f = x.small;
                        f.bold = true;
                        if (horizontal)
                            x.b.text(label, f, QPointF(up ? end + pad : end - pad, center(c)), (up ? Qt::AlignLeft : Qt::AlignRight) | Qt::AlignVCenter, x.text);
                        else
                            x.b.text(label, f, QPointF(center(c), up ? end - pad : end + pad), Qt::AlignHCenter | (up ? Qt::AlignBottom : Qt::AlignTop), x.text);
                    }
                }
            }
        }
        return;
    }

    // Linie und Fläche: Punkte in der Mitte jeder Kategorie
    auto point = [&](int c, double v) { return QPointF(center(c), pos(v)); };
    if (threeD) {
        depth.view = view;
        depth.stacked = stacked;
        depth.percent = percent;
        depth.center = center;
        depth.pos = pos;
        layoutRibbons3D(x, data, ranges, depth);
        return;
    }
    auto curve = [&](const QList<QPointF>& pts) {
        if (o.smooth())
            return chart::smoothPath(pts);
        QPainterPath p;
        if (!pts.isEmpty())
            p.moveTo(pts.first());
        for (qsizetype i = 1; i < pts.size(); ++i)
            p.lineTo(pts[i]);
        return p;
    };
    // Zusammenhängende Stücke einer Reihe (leere Zellen unterbrechen die Linie)
    auto segments = [&](int s) {
        QList<QList<QPointF>> out{{}};
        for (int c = 0; c < data.categoryCount(); ++c) {
            const double v = data.value(s, c);
            if (chart::isEmpty(v)) {
                if (!out.last().isEmpty())
                    out << QList<QPointF>{};
                continue;
            }
            out.last() << point(c, v);
        }
        if (out.last().isEmpty())
            out.removeLast();
        return out;
    };
    QList<QPainterPath> lines(ns);
    if (kind == Kind::Area) {
        if (stacked) {
            for (int s = 0; s < ns; ++s) {
                QList<QPointF> upper, lower;
                for (int c = 0; c < data.categoryCount(); ++c) {
                    upper << QPointF(center(c), pos(ranges[s][c].second));
                    lower << QPointF(center(c), pos(ranges[s][c].first));
                }
                const QPainterPath top = curve(upper);
                QPainterPath bottom = curve(lower).toReversed();
                QPainterPath band = top;
                band.lineTo(lower.last());
                band.connectPath(bottom);
                band.closeSubpath();
                x.b.fill(band, chart::mix(o.color(s), x.surface, 0.3));
                x.d.marks[s] << band;
                lines[s] = top;
            }
        } else {
            // Grössere Flächen zuerst, damit kleinere davor liegen
            QList<std::pair<double, int>> order;
            for (int s = 0; s < ns; ++s) {
                double sum = 0.0;
                for (int c = 0; c < data.categoryCount(); ++c)
                    if (const double v = data.value(s, c); !chart::isEmpty(v))
                        sum += std::abs(v);
                order << std::pair{sum, s};
            }
            std::stable_sort(order.begin(), order.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
            for (const auto& [sum, s] : std::as_const(order)) {
                for (const QList<QPointF>& seg : segments(s)) {
                    const QPainterPath top = curve(seg);
                    QPainterPath area = top;
                    area.lineTo(seg.last().x(), zero);
                    area.lineTo(seg.first().x(), zero);
                    area.closeSubpath();
                    x.b.fill(area, chart::mix(o.color(s), x.surface, 0.8));
                    x.d.marks[s] << area;
                    lines[s].addPath(top);
                }
            }
        }
    } else {
        for (int s = 0; s < ns; ++s)
            for (const QList<QPointF>& seg : segments(s)) {
                if (seg.size() == 1) {
                    QPainterPath dot; // einzelner Punkt: als Marke
                    dot.moveTo(seg.first());
                    lines[s].addPath(dot);
                    continue;
                }
                lines[s].addPath(curve(seg));
            }
    }
    x.b.stroke(baseline, x.axisColor, hair * 1.6, false);
    for (int s = 0; s < ns; ++s)
        if (!lines[s].isEmpty())
            x.b.stroke(lines[s], o.color(s), o.lineWidth());
    // Punkte mit einem Ring in der Farbe des Untergrunds
    const double r = std::max(o.lineWidth() * 1.5, x.fmm * 0.26);
    const bool dots = kind == Kind::Line && o.markers();
    for (int s = 0; s < ns; ++s)
        for (int c = 0; c < data.categoryCount(); ++c) {
            const double v = data.value(s, c);
            if (chart::isEmpty(v))
                continue;
            const double shown = kind == Kind::Area && stacked ? ranges[s][c].second : v;
            const QPointF p = point(c, shown);
            const bool lonely = (c == 0 || chart::isEmpty(data.value(s, c - 1))) && (c + 1 >= data.categoryCount() || chart::isEmpty(data.value(s, c + 1)));
            if (dots || lonely) {
                QPainterPath ring, dot;
                ring.addEllipse(p, r + o.lineWidth() * 0.6, r + o.lineWidth() * 0.6);
                dot.addEllipse(p, r, r);
                x.b.fill(ring, x.surface);
                x.b.fill(dot, o.color(s));
            }
            QPainterPath mark;
            mark.addEllipse(p, r, r);
            if (kind == Kind::Line)
                x.d.marks[s] << mark;
            if (o.valueLabels()) {
                // Liegt eine andere Reihe knapp darüber, kommt die Zahl unter den Punkt (sonst überdeckt sie deren Linie)
                bool below = false;
                for (int t = 0; t < ns && !below; ++t) {
                    if (t == s)
                        continue;
                    const double w = data.value(t, c);
                    if (chart::isEmpty(w))
                        continue;
                    const double other = pos(kind == Kind::Area && stacked ? ranges[t][c].second : w);
                    below = other < p.y() - 1e-6 && p.y() - other < ms.height() * 1.9;
                }
                const double offset = (dots ? r : o.lineWidth()) + x.gap * 0.4;
                x.b.text(valueText(x, v), x.small, QPointF(p.x(), below ? p.y() + offset : p.y() - offset),
                         Qt::AlignHCenter | (below ? Qt::AlignTop : Qt::AlignBottom), x.text);
            }
        }
}

// Herausgezogene Stücke: Versatz des Stücks i in Einheiten des Radius (Kreisebene, y nach unten), sonst (0, 0)
QPointF pulledOut(const ChartObject& o, const QList<std::pair<double, double>>& angles, int i)
{
    const double e = o.explode() / 100.0;
    if (e <= 0.0 || (o.explodeSlice() >= 0 && o.explodeSlice() != i) || angles.value(i).second <= 0.0)
        return {};
    return polar(QPointF(), e, angles[i].first + angles[i].second / 2.0);
}

// Kreis und Ring in 3D (ROKA 19.12.2026): geneigte Ellipse mit Seitenwand. Gemalt werden zuerst die hinteren Innenwände
// des Rings, dann die Schnittflächen der Stücke von hinten nach vorne, die vorderen Aussenwände und zuletzt die Deckflächen
// (sie liegen alle in derselben Ebene und verdecken alles, was darunter liegt).
void layoutPie3D(Context& x, QRectF area)
{
    namespace d3 = chart::d3;
    const ChartObject& o = x.o;
    const chart::Data& data = o.data();
    if (data.series.isEmpty())
        return;
    const bool donut = o.kind() == Kind::Donut;
    const double holeRatio = donut ? std::clamp(o.holeSize(), 0.0, 95.0) / 100.0 : 0.0;
    const double tilt = radians(o.tilt());
    const double sq = std::sin(tilt);                                 // Ellipse: Höhe zu Breite
    const double thick = 0.25 * o.depth() / 50.0 * std::cos(tilt); // Dicke am Bildschirm in Radien
    const QList<double> values = data.series.first().values;
    const QList<std::pair<double, double>> angles = chart::pieAngles(values, o.startAngle(), o.sweep());
    const QList<double> shares = chart::pieShares(values);
    // So gross, wie Deckfläche und Boden samt herausgezogener Stücke in die Fläche passen
    QRectF unit;
    for (int i = 0; i < angles.size(); ++i) {
        if (angles[i].second <= 0.0)
            continue;
        const QRectF r = chart::arcBounds(angles[i].first, angles[i].second, holeRatio).translated(pulledOut(o, angles, i));
        const QRectF top(r.left(), r.top() * sq, r.width(), r.height() * sq);
        unit |= top | top.translated(0.0, thick);
    }
    if (!unit.isValid())
        return;
    const double outer = std::min(area.width() / std::max(1e-6, unit.width()), area.height() / std::max(1e-6, unit.height()));
    if (outer <= 0.5)
        return;
    const QPointF c = area.center() - QPointF(unit.center().x() * outer, unit.center().y() * outer);
    const double inner = outer * holeRatio;
    const double drop = thick * outer; // Dicke am Bildschirm (mm)
    x.d.plot = QRectF(c + unit.topLeft() * outer, unit.size() * outer);
    // Kreisebene → Bildschirm: um die Mitte senkrecht gestaucht; Boden darunter
    const QTransform tilted = QTransform::fromTranslate(-c.x(), -c.y()) * QTransform::fromScale(1.0, sq) * QTransform::fromTranslate(c.x(), c.y());
    const QTransform lowered = tilted * QTransform::fromTranslate(0.0, drop);
    int nonZero = 0;
    for (const auto& [a, sw] : angles)
        nonZero += sw > 0.0 ? 1 : 0;
    const double gap = nonZero > 1 ? std::clamp(outer * 0.025, 0.25, 1.2) : 0.0;
    // Normale einer senkrechten Wand, die in der Kreisebene in Richtung dir (y nach unten = zum Betrachter) zeigt
    auto wallNormal = [](const QPointF& dir) { return d3::Vec3{dir.x(), 0.0, -dir.y()}; };
    const d3::Vec3 up{0.0, -1.0, 0.0};
    constexpr double wallDark = 0.06;
    // Wand auf dem Kreis um m mit Radius r von Winkel a nach b (Grad ab 12 Uhr), in Streifen schattiert; inside: Innenwand
    auto wall = [&](const QPointF& m, double r, double a, double b, const Color& color, bool inside, QPainterPath& outline) {
        auto arcPath = [&](double from, double to) {
            const QTransform circle(r, 0, 0, r, m.x(), m.y());
            QPainterPath p;
            d3::arcTo(p, circle * tilted, radians(from - 90.0), radians(to - 90.0));
            d3::arcTo(p, circle * lowered, radians(to - 90.0), radians(from - 90.0));
            p.closeSubpath();
            return p;
        };
        auto normal = [&](double deg) {
            const QPointF dir(std::sin(radians(deg)), -std::cos(radians(deg)));
            return wallNormal(inside ? -dir : dir);
        };
        const QPainterPath whole = arcPath(a, b);
        x.b.fill(whole, d3::shade(color, normal((a + b) / 2.0), up, wallDark));
        outline.addPath(whole);
        const int strips = std::max(1, int(std::ceil((b - a) / 10.0)));
        if (strips > 1)
            for (int k = 0; k < strips; ++k) {
                const double s0 = a + (b - a) * k / strips, s1 = a + (b - a) * (k + 1) / strips;
                x.b.fill(arcPath(s0, s1), d3::shade(color, normal((s0 + s1) / 2.0), up, wallDark));
            }
    };
    struct Slice {
        int index = 0;
        QPointF center; // Mitte (Kreisebene, samt Versatz)
        SliceEdges edges;
        double a0 = 0.0, sweep = 0.0;
        QPainterPath outline;
    };
    QList<Slice> slices;
    for (int i = 0; i < angles.size(); ++i) {
        const auto [a0, sweep] = angles[i];
        if (sweep <= 0.0)
            continue;
        Slice sl;
        sl.index = i;
        sl.center = c + pulledOut(o, angles, i) * outer;
        sl.edges = sliceEdges(sl.center, outer, inner, a0, sweep, gap);
        sl.a0 = a0;
        sl.sweep = sweep;
        sl.outline.setFillRule(Qt::WindingFill);
        slices << sl;
    }
    // 1. Innenwand des Rings: hinten sichtbar (von 9 über 12 bis 3 Uhr)
    if (inner > 0.0)
        for (Slice& sl : slices)
            for (const auto& [a, b] : clipAngles(sl.edges.inner0, sl.edges.inner1, 270.0, 450.0))
                wall(sl.center, inner, a, b, o.color(sl.index), true, sl.outline);
    // 2. Schnittflächen (nur bei Lücken, herausgezogenen Stücken oder Teilkreisen zu sehen), von hinten nach vorne
    struct Cut {
        QPainterPath path;
        Color color;
        double key;
        int slice;
    };
    QList<Cut> cuts;
    for (int k = 0; k < slices.size(); ++k) {
        const Slice& sl = slices[k];
        if (sl.sweep >= 359.999)
            continue;
        const QPointF mid = polar(sl.center, (outer + inner) / 2.0, sl.a0 + sl.sweep / 2.0);
        for (const bool start : {true, false}) {
            const QPointF pOut = polar(sl.center, outer, start ? sl.edges.outer0 : sl.edges.outer1);
            const QPointF pIn = inner > 0.0 ? polar(sl.center, inner, start ? sl.edges.inner0 : sl.edges.inner1) : sl.edges.apex;
            const QPointF e = pOut - pIn;
            QPointF n(e.y(), -e.x());
            if (QPointF::dotProduct(n, mid - pIn) > 0.0)
                n = -n;
            const double len = std::hypot(n.x(), n.y());
            if (len < 1e-9 || n.y() <= 0.0)
                continue; // zeigt nach hinten
            n /= len;
            QPainterPath face;
            face.moveTo(tilted.map(pIn));
            face.lineTo(tilted.map(pOut));
            face.lineTo(lowered.map(pOut));
            face.lineTo(lowered.map(pIn));
            face.closeSubpath();
            cuts << Cut{face, d3::shade(o.color(sl.index), wallNormal(n), up, wallDark), (pIn.y() + pOut.y()) / 2.0, k};
        }
    }
    std::stable_sort(cuts.begin(), cuts.end(), [](const Cut& a, const Cut& b) { return a.key < b.key; });
    for (const Cut& cut : std::as_const(cuts)) {
        x.b.fill(cut.path, cut.color);
        slices[cut.slice].outline.addPath(cut.path);
    }
    // 3. Aussenwand: vorne sichtbar (von 3 über 6 bis 9 Uhr)
    for (Slice& sl : slices)
        for (const auto& [a, b] : clipAngles(sl.edges.outer0, sl.edges.outer1, 90.0, 270.0))
            wall(sl.center, outer, a, b, o.color(sl.index), false, sl.outline);
    // 4. Deckflächen in der Farbe des Stücks
    x.d.marks = QList<QList<QPainterPath>>(values.size());
    for (Slice& sl : slices) {
        const QPainterPath top = tilted.map(slicePath(sl.center, outer, inner, sl.a0, sl.sweep, gap));
        x.b.fill(top, o.color(sl.index));
        sl.outline.addPath(top);
        x.d.marks[sl.index] << sl.outline;
    }
    if (!o.valueLabels())
        return;
    const Metrics ms(x.small);
    const bool percent = o.unit().isEmpty() || o.unit().trimmed() == QLatin1String("%");
    for (const Slice& sl : std::as_const(slices)) {
        const int i = sl.index;
        const double v = values[i];
        const QString label = percent ? chart::formatNumber(shares[i], x.locale, o.decimals() >= 0 ? o.decimals() : (shares[i] < 1.0 ? 1 : 0),
                                                            QStringLiteral("%"))
                                      : valueText(x, v);
        const double radius = donut ? (outer + inner) / 2.0 : outer * 0.62;
        const double w = ms.width(label), h = ms.height() / sq; // Höhe in der Kreisebene
        const double chord = sl.sweep >= 180.0 ? 2.0 * radius : 2.0 * radius * std::sin(radians(sl.sweep / 2.0));
        const bool fits = chord > std::hypot(w, h) * 1.05 && (!donut || outer - inner > h * 1.15) && (sl.sweep < 359.0 || w < outer);
        if (!fits)
            continue;
        if (o.sweep() < 359.999 && !donut && sl.sweep >= 359.0 * o.sweep() / 360.0)
            continue;
        const QPointF at = sl.sweep >= 359.999 && !donut ? sl.center : polar(sl.center, radius, sl.a0 + sl.sweep / 2.0);
        x.b.text(label, x.small, tilted.map(at), Qt::AlignHCenter | Qt::AlignVCenter, inkOn(o.color(i)));
    }
}

void layoutPie(Context& x, QRectF area)
{
    const ChartObject& o = x.o;
    const chart::Data& data = o.data();
    if (o.drawsThreeD()) {
        layoutPie3D(x, area);
        return;
    }
    const bool donut = o.kind() == Kind::Donut;
    const double holeRatio = donut ? std::clamp(o.holeSize(), 0.0, 95.0) / 100.0 : 0.0;
    const QList<double> values = data.series.isEmpty() ? QList<double>() : data.series.first().values;
    const QList<std::pair<double, double>> angles = chart::pieAngles(values, o.startAngle(), o.sweep());
    // Teilkreis (Halbring): so gross, wie der Bogen in die Fläche passt; herausgezogene Stücke brauchen mehr Platz
    QRectF unit = chart::arcBounds(o.startAngle(), o.sweep(), holeRatio);
    if (o.explode() > 0.0) {
        QRectF pulled;
        for (int i = 0; i < angles.size(); ++i)
            if (angles[i].second > 0.0)
                pulled |= chart::arcBounds(angles[i].first, angles[i].second, holeRatio).translated(pulledOut(o, angles, i));
        if (pulled.isValid())
            unit = pulled;
    }
    const double outer = std::min(area.width() / std::max(1e-6, unit.width()), area.height() / std::max(1e-6, unit.height()));
    if (outer <= 0.5 || data.series.isEmpty())
        return;
    const QPointF c = area.center() - unit.center() * outer;
    const double inner = outer * holeRatio;
    x.d.plot = QRectF(c + unit.topLeft() * outer, unit.size() * outer);
    const QList<double> shares = chart::pieShares(values);
    int nonZero = 0;
    for (const auto& [a, sw] : angles)
        nonZero += sw > 0.0 ? 1 : 0;
    const double gap = nonZero > 1 ? std::clamp(outer * 0.025, 0.25, 1.2) : 0.0;
    x.d.marks = QList<QList<QPainterPath>>(values.size());
    for (int i = 0; i < angles.size(); ++i) {
        const auto [a0, sweep] = angles[i];
        if (sweep <= 0.0)
            continue;
        const QPainterPath slice = slicePath(c + pulledOut(o, angles, i) * outer, outer, inner, a0, sweep, gap);
        x.b.fill(slice, o.color(i));
        x.d.marks[i] << slice;
    }
    if (!o.valueLabels())
        return;
    const Metrics ms(x.small);
    const bool percent = o.unit().isEmpty() || o.unit().trimmed() == QLatin1String("%");
    for (int i = 0; i < angles.size(); ++i) {
        const auto [a0, sweep] = angles[i];
        if (sweep <= 0.0)
            continue;
        const double v = values[i];
        const QString label = percent ? chart::formatNumber(shares[i], x.locale, o.decimals() >= 0 ? o.decimals() : (shares[i] < 1.0 ? 1 : 0),
                                                            QStringLiteral("%"))
                                      : valueText(x, v);
        const double radius = donut ? (outer + inner) / 2.0 : outer * 0.64;
        const double w = ms.width(label), h = ms.height();
        // Passt die Beschriftung ins Stück? Sehne auf diesem Radius und (Ring) die Breite des Rings
        const double chord = sweep >= 180.0 ? 2.0 * radius : 2.0 * radius * std::sin(radians(sweep / 2.0));
        const bool fits = chord > std::hypot(w, h) * 1.05 && (!donut || outer - inner > h * 1.25) && (sweep < 359.0 || w < outer);
        if (!fits)
            continue;
        const QPointF pc = c + pulledOut(o, angles, i) * outer;
        const QPointF at = sweep >= 359.999 && !donut ? pc : polar(pc, radius, a0 + sweep / 2.0);
        if (o.sweep() < 359.999 && !donut && sweep >= 359.0 * o.sweep() / 360.0)
            continue; // ein einziges Stück im Halbkreis: die Zahl stünde auf dem Mittelpunkt
        x.b.text(label, x.small, at, Qt::AlignHCenter | Qt::AlignVCenter, inkOn(o.color(i)));
    }
}

void layoutProgress(Context& x, QRectF area)
{
    const ChartObject& o = x.o;
    const chart::Data& data = o.data();
    double v = data.value(0, 0);
    if (chart::isEmpty(v))
        v = 0.0;
    const double maximum = o.maximum() > 0.0 ? o.maximum() : 100.0;
    const double fraction = std::clamp(v / maximum, 0.0, 1.0);
    const bool percent = o.unit().isEmpty() || o.unit().trimmed() == QLatin1String("%");
    const QString number = percent ? chart::formatNumber(v / maximum * 100.0, x.locale, o.decimals() >= 0 ? o.decimals() : 0, QStringLiteral("%"))
                                   : valueText(x, v);
    const QString caption = data.categories.value(0);
    const Color color = o.color(0);
    const Color track = chart::mix(color, x.surface, 0.84);
    x.d.marks = QList<QList<QPainterPath>>(1);
    if (o.progressStyle() == ChartObject::ProgressStyle::Ring && o.sweep() < 359.999) {
        // Teilring (Tacho): Spur und Bogen mit runden Enden, die grosse Zahl über der Mitte, die Bezeichnung darunter
        const double ratio = std::clamp(o.holeSize(), 30.0, 95.0) / 100.0;
        const double half = (1.0 - ratio) / 2.0; // halbe Ringbreite (Einheitskreis): runde Enden ragen so weit vor
        QRectF unit = chart::arcBounds(o.startAngle(), o.sweep(), ratio);
        for (const double a : {o.startAngle(), o.startAngle() + o.sweep()}) {
            const QPointF end = polar(QPointF(0, 0), (1.0 + ratio) / 2.0, a);
            unit = unit.united(QRectF(end - QPointF(half, half), QSizeF(2 * half, 2 * half)));
        }
        const Metrics m(x.base);
        const double captionRoom = caption.isEmpty() ? 0.0 : m.height() * 1.4;
        QRectF room = area.adjusted(0, 0, 0, -captionRoom);
        const double outer = std::min(room.width() / std::max(1e-6, unit.width()), room.height() / std::max(1e-6, unit.height()));
        if (outer <= 0.5)
            return;
        const QPointF c = room.center() - unit.center() * outer;
        const double inner = outer * ratio;
        const double thick = outer - inner;
        const double mid = (outer + inner) / 2.0;
        x.d.plot = QRectF(c + unit.topLeft() * outer, unit.size() * outer);
        auto arc = [&](double sweep) {
            QPainterPath line;
            line.moveTo(polar(c, mid, o.startAngle()));
            line.arcTo(QRectF(c.x() - mid, c.y() - mid, 2 * mid, 2 * mid), qtAngle(o.startAngle()), -sweep);
            QPainterPathStroker stroker;
            stroker.setWidth(thick);
            stroker.setCapStyle(Qt::RoundCap);
            stroker.setJoinStyle(Qt::RoundJoin);
            QPainterPath filled = stroker.createStroke(line);
            filled.setFillRule(Qt::WindingFill);
            return filled;
        };
        x.b.fill(arc(o.sweep()), track);
        if (fraction > 0.0) {
            const QPainterPath done = arc(std::max(0.5, o.sweep() * fraction));
            x.b.fill(done, color);
            x.d.marks[0] << done;
        }
        Font big{x.base.family, std::clamp(inner * 0.4 / kPt, 6.0, 400.0), true};
        Metrics mb(big);
        const double roomW = inner * 1.3;
        if (mb.width(number) > roomW) {
            big.pt *= roomW / mb.width(number);
            mb = Metrics(big);
        }
        // Zahl auf der Höhe der Mitte (bei einem Halbring liegt darunter nichts mehr), Bezeichnung darunter
        const double baseline = std::min(c.y(), x.d.plot.bottom() - thick * 0.1);
        x.b.text(number, big, QPointF(c.x(), baseline), Qt::AlignHCenter | Qt::AlignBaseline, x.text);
        if (!caption.isEmpty())
            x.b.text(m.elide(caption, std::max(inner * 2.0, area.width() * 0.8)), x.base, QPointF(c.x(), std::max(baseline, x.d.plot.bottom()) + m.height() * 0.35),
                     Qt::AlignHCenter | Qt::AlignTop, x.secondary);
        return;
    }
    if (o.progressStyle() == ChartObject::ProgressStyle::Ring) {
        const double outer = std::min(area.width(), area.height()) / 2.0;
        if (outer <= 0.5)
            return;
        const QPointF c = area.center();
        const double inner = outer * std::clamp(o.holeSize(), 30.0, 95.0) / 100.0;
        const double thick = outer - inner;
        x.d.plot = QRectF(c.x() - outer, c.y() - outer, 2 * outer, 2 * outer);
        QPainterPath ring;
        ring.addEllipse(c, outer, outer);
        ring.addEllipse(c, inner, inner);
        ring.setFillRule(Qt::OddEvenFill);
        x.b.fill(ring, track);
        if (fraction >= 0.9999) {
            x.b.fill(ring, color);
            x.d.marks[0] << ring;
        } else if (fraction > 0.0) {
            // Bogen mit runden Enden: Mittellinie des Rings, als Fläche gestrichen
            const double mid = (outer + inner) / 2.0;
            QPainterPath arc;
            arc.moveTo(polar(c, mid, o.startAngle()));
            arc.arcTo(QRectF(c.x() - mid, c.y() - mid, 2 * mid, 2 * mid), qtAngle(o.startAngle()), -360.0 * fraction);
            QPainterPathStroker stroker;
            stroker.setWidth(thick);
            stroker.setCapStyle(Qt::RoundCap);
            stroker.setJoinStyle(Qt::RoundJoin);
            QPainterPath filled = stroker.createStroke(arc);
            filled.setFillRule(Qt::WindingFill);
            x.b.fill(filled, color);
            x.d.marks[0] << filled;
        }
        // Grosse Zahl in der Mitte, darunter die Bezeichnung
        Font big{x.base.family, std::clamp(inner * 0.52 / kPt, 6.0, 400.0), true};
        Metrics mb(big);
        const double room = inner * 1.4;
        if (mb.width(number) > room) {
            big.pt *= room / mb.width(number);
            mb = Metrics(big);
        }
        Font cap{x.base.family, std::clamp(big.pt * 0.34, 5.0, x.base.pt * 1.4), false};
        const Metrics mc(cap);
        const bool withCaption = !caption.isEmpty() && inner > mb.capHeight() * 1.2;
        const double block = mb.capHeight() + (withCaption ? mb.capHeight() * 0.35 + mc.capHeight() : 0.0);
        const double top = c.y() - block / 2.0;
        x.b.text(number, big, QPointF(c.x(), top + mb.capHeight()), Qt::AlignHCenter | Qt::AlignBaseline, x.text);
        if (withCaption)
            x.b.text(mc.elide(caption, inner * 1.5), cap, QPointF(c.x(), top + block), Qt::AlignHCenter | Qt::AlignBaseline, x.secondary);
        return;
    }
    // Balken: Bezeichnung links, Zahl rechts darüber, darunter die Spur
    Font big{x.base.family, std::clamp(std::min(area.height() * 0.32, area.width() * 0.14) / kPt, 6.0, 200.0), true};
    const Metrics mb(big), m(x.base);
    const double barH = std::clamp(area.height() * 0.22, x.fmm * 0.8, x.fmm * 3.0);
    const double block = mb.capHeight() + x.gap * 1.6 + barH;
    const double top = area.center().y() - block / 2.0;
    const QRectF bar(area.left(), top + mb.capHeight() + x.gap * 1.6, area.width(), barH);
    x.d.plot = bar;
    const QRectF numberBox = x.b.text(number, big, QPointF(bar.right(), top + mb.capHeight()), Qt::AlignRight | Qt::AlignBaseline, x.text);
    if (!caption.isEmpty())
        x.b.text(m.elide(caption, area.width() - numberBox.width() - x.gap), x.base, QPointF(bar.left(), top + mb.capHeight()),
                 Qt::AlignLeft | Qt::AlignBaseline, x.secondary);
    QPainterPath trackPath;
    trackPath.addRoundedRect(bar, barH / 2.0, barH / 2.0);
    x.b.fill(trackPath, track);
    if (fraction > 0.0) {
        QRectF done = bar;
        done.setWidth(std::max(barH, bar.width() * fraction));
        QPainterPath fill;
        fill.addRoundedRect(done, barH / 2.0, barH / 2.0);
        x.b.fill(fill, color);
        x.d.marks[0] << fill;
    }
}

std::shared_ptr<const Drawing> layout(const ChartObject& o)
{
    auto d = std::make_shared<Drawing>();
    Builder b(*d);
    const QRectF frame(QPointF(0, 0), o.size());
    QString family = o.fontFamily();
    if (family.isEmpty())
        family = CharFormat().family;
    Context x{o, b, *d, o.numberLocale(), {}, {}, {}};
    x.unit = o.unit();
    x.decimals = o.decimals();
    x.base = Font{family, o.fontSize(), false};
    x.small = Font{family, o.fontSize() * 0.92, false};
    x.bold = Font{family, o.fontSize() * 1.45, true};
    x.fmm = o.fontSize() * kPt;
    x.gap = x.fmm * 0.75;
    x.surface = o.background().value_or(Color(255, 255, 255));
    x.text = o.textColor();
    x.secondary = chart::mix(x.text, x.surface, 0.3);
    x.gridColor = chart::mix(x.text, x.surface, 0.87);
    x.axisColor = chart::mix(x.text, x.surface, 0.55);

    QRectF area = frame;
    if (o.background()) {
        QPainterPath bg;
        const double r = std::min({x.fmm * 0.6, frame.width() / 2.0, frame.height() / 2.0});
        bg.addRoundedRect(frame, r, r);
        b.fill(bg, *o.background());
        area = frame.adjusted(x.fmm, x.fmm, -x.fmm, -x.fmm);
    }
    if (!o.title().isEmpty()) {
        const Metrics mt(x.bold);
        const QRectF t = b.text(mt.elide(o.title(), area.width()), x.bold, area.topLeft(), Qt::AlignLeft | Qt::AlignTop, x.text);
        area.setTop(t.bottom() + x.gap * 1.2);
    }
    area = layoutLegend(x, area);
    if (area.width() > 1.0 && area.height() > 1.0) {
        if (chart::isCartesian(o.kind()))
            layoutCartesian(x, area);
        else if (o.kind() == Kind::Progress)
            layoutProgress(x, area);
        else
            layoutPie(x, area);
    }
    // Umriss von allem: Flächen, Linien als Fläche, Schrift
    QPainterPath all;
    all.setFillRule(Qt::WindingFill);
    for (const Shape& s : std::as_const(d->shapes)) {
        if (s.fill)
            all.addPath(s.path);
        if (s.stroke && s.width > 0.0) {
            QPainterPathStroker stroker;
            stroker.setWidth(s.width);
            stroker.setCapStyle(s.round ? Qt::RoundCap : Qt::FlatCap);
            stroker.setJoinStyle(s.round ? Qt::RoundJoin : Qt::MiterJoin);
            all.addPath(stroker.createStroke(s.path));
        }
    }
    for (const TextPiece& t : std::as_const(d->texts))
        all.addPath(t.path);
    d->all = all;
    return d;
}

} // namespace

// --- Zeichnen ----------------------------------------------------------------------------------------------------------

void chart::paint(QPainter& p, const ChartObject& o, const QTransform& toDevice, bool glyphs)
{
    const ChartObject::Drawing& d = o.drawing();
    const double scale = std::sqrt(std::abs(toDevice.determinant()));
    p.save();
    p.setBrush(Qt::NoBrush);
    for (const Shape& s : d.shapes) {
        const QPainterPath path = toDevice.map(s.path);
        if (s.fill)
            p.fillPath(path, s.fill->toQColor());
        if (s.stroke && s.width > 0.0) {
            QPen pen(s.stroke->toQColor(), s.width * scale, Qt::SolidLine, s.round ? Qt::RoundCap : Qt::FlatCap,
                     s.round ? Qt::RoundJoin : Qt::MiterJoin);
            p.strokePath(path, pen);
        }
    }
    for (const TextPiece& piece : d.texts) {
        const QColor color = piece.color ? piece.color->toQColor() : QColor(Qt::black);
        if (glyphs && !piece.runs.isEmpty()) {
            p.save();
            p.setWorldTransform(QTransform::fromScale(1.0 / kUnits, 1.0 / kUnits) * toDevice * p.worldTransform());
            p.setPen(color);
            for (const QGlyphRun& run : piece.runs)
                p.drawGlyphRun(QPointF(0, 0), run);
            p.restore();
        } else {
            p.fillPath(toDevice.map(piece.path), color);
        }
    }
    p.restore();
}

// --- Objekt ------------------------------------------------------------------------------------------------------------

ChartObject::ChartObject()
{
    Style s;
    s.fill = Fill::none();
    s.stroke.reset();
    setStyle(s);
    m_data = chart::sampleData(m_kind);
    m_colors = chart::defaultColors();
}

double ChartObject::fontSizeFor(double widthMm)
{
    return std::clamp(std::round(widthMm * 0.07 * 2.0) / 2.0, 6.0, 72.0);
}

void ChartObject::setSize(const QSizeF& size)
{
    const QSizeF s(std::max(1.0, size.width()), std::max(1.0, size.height()));
    if (s != m_size) {
        m_size = s;
        invalidate();
    }
}

void ChartObject::setKind(chart::Kind kind)
{
    m_kind = kind;
    invalidate();
}

void ChartObject::setData(const chart::Data& data)
{
    m_data = data;
    m_data.normalize();
    invalidate();
}

#define VEK_CHART_SETTER(Name, member, type)                                                                                  \
    void ChartObject::Name(type value)                                                                                       \
    {                                                                                                                        \
        member = value;                                                                                                      \
        invalidate();                                                                                                        \
    }
VEK_CHART_SETTER(setTitle, m_title, const QString&)
VEK_CHART_SETTER(setLegend, m_legend, Legend)
VEK_CHART_SETTER(setStacked, m_stacked, bool)
VEK_CHART_SETTER(setPercent, m_percent, bool)
VEK_CHART_SETTER(setValueLabels, m_valueLabels, bool)
VEK_CHART_SETTER(setGrid, m_grid, bool)
VEK_CHART_SETTER(setSmooth, m_smooth, bool)
VEK_CHART_SETTER(setMarkers, m_markers, bool)
VEK_CHART_SETTER(setUnit, m_unit, const QString&)
VEK_CHART_SETTER(setProgressStyle, m_progressStyle, ProgressStyle)
VEK_CHART_SETTER(setTextColor, m_textColor, const Color&)
VEK_CHART_SETTER(setBackground, m_background, const std::optional<Color>&)
VEK_CHART_SETTER(setFontFamily, m_font, const QString&)
VEK_CHART_SETTER(setThreeD, m_threeD, bool)
VEK_CHART_SETTER(setBodyShape, m_bodyShape, BodyShape)
#undef VEK_CHART_SETTER

void ChartObject::setDepth(double percent)
{
    m_depth = std::clamp(percent, 5.0, 100.0);
    invalidate();
}

void ChartObject::setTilt(double degrees)
{
    m_tilt = std::clamp(degrees, 10.0, 80.0);
    invalidate();
}

void ChartObject::setExplode(double percent)
{
    m_explode = std::clamp(percent, 0.0, 40.0);
    invalidate();
}

void ChartObject::setExplodeSlice(int index)
{
    m_explodeSlice = std::max(-1, index);
    invalidate();
}

void ChartObject::setDecimals(int decimals)
{
    m_decimals = std::clamp(decimals, -1, 6);
    invalidate();
}

void ChartObject::setCornerRadius(double mm)
{
    m_cornerRadius = std::clamp(mm, 0.0, 100.0);
    invalidate();
}

void ChartObject::setLineWidth(double mm)
{
    m_lineWidth = std::clamp(mm, 0.05, 20.0);
    invalidate();
}

void ChartObject::setStartAngle(double degrees)
{
    m_startAngle = std::fmod(std::fmod(degrees, 360.0) + 360.0, 360.0);
    invalidate();
}

void ChartObject::setSweep(double degrees)
{
    m_sweep = std::clamp(degrees, 90.0, 360.0);
    invalidate();
}

void ChartObject::setHoleSize(double percent)
{
    m_holeSize = std::clamp(percent, 0.0, 95.0);
    invalidate();
}

void ChartObject::setMaximum(double maximum)
{
    m_maximum = maximum > 0.0 ? maximum : 100.0;
    invalidate();
}

void ChartObject::setFontSize(double pt)
{
    m_fontSize = std::clamp(pt, 2.0, 400.0);
    invalidate();
}

void ChartObject::setNumberLocaleName(const QString& name)
{
    m_locale = name;
    invalidate();
}

QLocale ChartObject::numberLocale() const
{
    return QLocale(m_locale.isEmpty() ? QStringLiteral("de") : m_locale);
}

void ChartObject::setColors(const QList<Color>& colors)
{
    m_colors = colors;
    invalidate();
}

Color ChartObject::color(int index) const
{
    const QList<Color>& list = m_colors.isEmpty() ? chart::defaultColors() : m_colors;
    return list[std::size_t(std::max(0, index)) % std::size_t(list.size())];
}

void ChartObject::setColor(int index, const Color& c)
{
    if (index < 0)
        return;
    if (m_colors.isEmpty())
        m_colors = chart::defaultColors();
    // Die Liste bis zu diesem Platz mit ihren eigenen Farben verlängern, damit die anderen Reihen bleiben, wie sie sind
    const qsizetype base = m_colors.size();
    while (m_colors.size() <= index)
        m_colors << m_colors[m_colors.size() % base];
    m_colors[index] = c;
    m_colorScheme.clear();
    invalidate();
}

int ChartObject::colorSlots() const
{
    switch (m_kind) {
    case Kind::Pie:
    case Kind::Donut: return std::max(1, m_data.categoryCount());
    case Kind::Progress: return 1;
    default: return std::max(1, m_data.seriesCount());
    }
}

QString ChartObject::colorSlotName(int index) const
{
    if (m_kind == Kind::Pie || m_kind == Kind::Donut)
        return m_data.categories.value(index);
    if (m_kind == Kind::Progress)
        return m_data.categories.value(0);
    return index < m_data.seriesCount() ? m_data.series[index].name : QString();
}

void ChartObject::copyChartFrom(const ChartObject& o)
{
    m_kind = o.m_kind;
    m_data = o.m_data;
    m_title = o.m_title;
    m_legend = o.m_legend;
    m_stacked = o.m_stacked;
    m_percent = o.m_percent;
    m_sweep = o.m_sweep;
    m_valueLabels = o.m_valueLabels;
    m_grid = o.m_grid;
    m_smooth = o.m_smooth;
    m_markers = o.m_markers;
    m_unit = o.m_unit;
    m_decimals = o.m_decimals;
    m_cornerRadius = o.m_cornerRadius;
    m_lineWidth = o.m_lineWidth;
    m_startAngle = o.m_startAngle;
    m_holeSize = o.m_holeSize;
    m_maximum = o.m_maximum;
    m_progressStyle = o.m_progressStyle;
    m_threeD = o.m_threeD;
    m_depth = o.m_depth;
    m_tilt = o.m_tilt;
    m_bodyShape = o.m_bodyShape;
    m_explode = o.m_explode;
    m_explodeSlice = o.m_explodeSlice;
    m_colors = o.m_colors;
    m_colorScheme = o.m_colorScheme;
    m_textColor = o.m_textColor;
    m_background = o.m_background;
    m_font = o.m_font;
    m_fontSize = o.m_fontSize;
    m_locale = o.m_locale;
    invalidate();
}

const ChartObject::Drawing& ChartObject::drawing() const
{
    if (!m_cache)
        m_cache = layout(*this);
    return *m_cache;
}

// --- Geometrie ---------------------------------------------------------------------------------------------------------

QPainterPath ChartObject::localPath() const
{
    return drawing().all;
}

QPainterPath ChartObject::snapPath() const
{
    QPainterPath p;
    p.addRect(QRectF(QPointF(0, 0), m_size));
    return transform().map(p);
}

QRectF ChartObject::boundingRect() const
{
    return transform().mapRect(QRectF(QPointF(0, 0), m_size));
}

bool ChartObject::hitTest(const QPointF& point, double tolerance, bool /*treatAsFilled*/) const
{
    // Ganze Fläche trifft, auch zwischen den Säulen
    QPainterPath area;
    area.addRect(QRectF(QPointF(0, 0), m_size));
    return transform().map(area).intersects(QRectF(point - QPointF(tolerance, tolerance), QSizeF(2 * tolerance, 2 * tolerance)));
}

void ChartObject::applyTransform(const QTransform& m)
{
    DrawObject::applyTransform(m);
    const QSizeF before = m_size;
    absorbScale(m_size);
    if (m_size != before)
        invalidate();
}

// --- Eigenschaftsleiste ------------------------------------------------------------------------------------------------

QList<PropertyDescriptor> ChartObject::propertyDescriptors() const
{
    using K = PropertyDescriptor::Kind;
    QList<PropertyDescriptor> list;
    PropertyDescriptor edit;
    edit.id = EditAction;
    edit.label = QObject::tr("Diagrammdaten bearbeiten …");
    edit.icon = QStringLiteral("chart-data");
    edit.kind = K::Action;
    edit.separatorBefore = true;
    list << edit;

    PropertyDescriptor kind;
    kind.id = kKind;
    kind.label = QObject::tr("Diagrammart");
    kind.kind = K::List;
    for (int i = 0; i < chart::kKindCount; ++i)
        kind.choiceLabels << chart::kindLabel(chart::Kind(i));
    list << kind;

    if (chart::canStack(m_kind)) {
        PropertyDescriptor stacked;
        stacked.id = kStacked;
        stacked.label = QObject::tr("Gestapelt");
        stacked.icon = QStringLiteral("chart-stacked");
        stacked.kind = K::Toggle;
        list << stacked;
        if (m_stacked) {
            PropertyDescriptor percent;
            percent.id = kPercent;
            percent.label = QObject::tr("100 % (Anteile)");
            percent.icon = QStringLiteral("chart-stacked");
            percent.kind = K::Toggle;
            list << percent;
        }
    }
    if (m_kind == Kind::Line || m_kind == Kind::Area) {
        PropertyDescriptor smooth;
        smooth.id = kSmooth;
        smooth.label = QObject::tr("Geglättet");
        smooth.icon = QStringLiteral("chart-smooth");
        smooth.kind = K::Toggle;
        list << smooth;
    }
    if (m_kind == Kind::Line) {
        PropertyDescriptor markers;
        markers.id = kMarkers;
        markers.label = QObject::tr("Punkte zeigen");
        markers.icon = QStringLiteral("chart-markers");
        markers.kind = K::Toggle;
        list << markers;
    }
    if (m_kind != Kind::Progress) {
        PropertyDescriptor legend;
        legend.id = kLegend;
        legend.label = QObject::tr("Legende");
        legend.kind = K::List;
        legend.choiceLabels = {QObject::tr("Keine Legende"), QObject::tr("Legende oben"), QObject::tr("Legende rechts"), QObject::tr("Legende unten")};
        legend.separatorBefore = true;
        list << legend;

        PropertyDescriptor labels;
        labels.id = kLabels;
        labels.label = QObject::tr("Werte anzeigen");
        labels.icon = QStringLiteral("chart-labels");
        labels.kind = K::Toggle;
        list << labels;
    }
    if (chart::isCartesian(m_kind)) {
        PropertyDescriptor grid;
        grid.id = kGrid;
        grid.label = QObject::tr("Gitternetzlinien");
        grid.icon = QStringLiteral("chart-grid");
        grid.kind = K::Toggle;
        list << grid;
    }
    if (m_kind == Kind::Pie || m_kind == Kind::Donut) {
        PropertyDescriptor start;
        start.id = kStart;
        start.label = QObject::tr("Startwinkel");
        start.icon = QStringLiteral("angle-start");
        start.kind = K::Angle;
        start.minimum = 0.0;
        start.maximum = 360.0;
        list << start;
    }
    if (m_kind == Kind::Pie || m_kind == Kind::Donut || (m_kind == Kind::Progress && m_progressStyle == ProgressStyle::Ring)) {
        PropertyDescriptor half;
        half.id = kHalf;
        half.label = m_kind == Kind::Progress ? QObject::tr("Halbkreis (Tacho)") : QObject::tr("Halbkreis");
        half.icon = QStringLiteral("chart-donut");
        half.kind = K::Toggle;
        list << half;
    }
    if (m_kind == Kind::Progress) {
        PropertyDescriptor style;
        style.id = kProgressStyle;
        style.label = QObject::tr("Darstellung");
        style.kind = K::List;
        style.choiceLabels = {QObject::tr("Ring"), QObject::tr("Balken")};
        list << style;
    }
    if (m_kind == Kind::Donut || (m_kind == Kind::Progress && m_progressStyle == ProgressStyle::Ring)) {
        PropertyDescriptor hole;
        hole.id = kHole;
        hole.label = QObject::tr("Lochgrösse in Prozent");
        hole.icon = QStringLiteral("chart-donut");
        hole.kind = K::Number;
        hole.minimum = m_kind == Kind::Progress ? 30.0 : 0.0;
        hole.maximum = 95.0;
        list << hole;
    }
    // 3D (alles ausser Fortschritt): Schalter, dann Körperform, Tiefe und Neigung
    if (m_kind != Kind::Progress) {
        PropertyDescriptor d3;
        d3.id = k3D;
        d3.label = QObject::tr("3D");
        d3.icon = QStringLiteral("chart-3d");
        d3.kind = K::Toggle;
        d3.separatorBefore = true;
        list << d3;
        if (m_threeD) {
            if (m_kind == Kind::Column || m_kind == Kind::Bar) {
                PropertyDescriptor shape;
                shape.id = kShape;
                shape.label = QObject::tr("Körperform");
                shape.kind = K::List;
                shape.choiceLabels = {QObject::tr("Quader"), QObject::tr("Zylinder"), QObject::tr("Kegel"), QObject::tr("Pyramide")};
                list << shape;
            }
            PropertyDescriptor depth;
            depth.id = kDepth;
            depth.label = QObject::tr("Tiefe in Prozent");
            depth.icon = QStringLiteral("extrude-depth");
            depth.kind = K::Number;
            depth.minimum = 5.0;
            depth.maximum = 100.0;
            list << depth;
            PropertyDescriptor tilt;
            tilt.id = kTilt;
            tilt.label = QObject::tr("Neigung");
            tilt.icon = QStringLiteral("fx-3d-rotate");
            tilt.kind = K::Angle;
            tilt.minimum = 10.0;
            tilt.maximum = 80.0;
            list << tilt;
        }
    }
    // Kreis und Ring: Stücke herausziehen (alle oder eines)
    if (m_kind == Kind::Pie || m_kind == Kind::Donut) {
        PropertyDescriptor explode;
        explode.id = kExplode;
        explode.label = QObject::tr("Stücke herausziehen in Prozent");
        explode.icon = QStringLiteral("chart-pie");
        explode.kind = K::Number;
        explode.minimum = 0.0;
        explode.maximum = 40.0;
        explode.separatorBefore = !m_threeD;
        list << explode;
        if (m_explode > 0.0) {
            PropertyDescriptor which;
            which.id = kExplodeSlice;
            which.label = QObject::tr("Herausgezogen");
            which.kind = K::List;
            which.choiceLabels << QObject::tr("Alle Stücke");
            for (const QString& c : m_data.categories)
                which.choiceLabels << (c.isEmpty() ? QObject::tr("Stück %1").arg(which.choiceLabels.size()) : c);
            list << which;
        }
    }
    PropertyDescriptor font;
    font.id = kFontSize;
    font.label = QObject::tr("Schriftgrösse in Punkt");
    font.icon = QStringLiteral("font");
    font.kind = K::Number;
    font.minimum = 2.0;
    font.maximum = 400.0;
    font.decimals = 1;
    font.separatorBefore = true;
    list << font;
    return list;
}

QVariant ChartObject::propertyValue(const QString& id) const
{
    if (id == kKind)
        return int(m_kind);
    if (id == kStacked)
        return m_stacked;
    if (id == kPercent)
        return m_percent;
    if (id == kHalf)
        return m_sweep < 359.999;
    if (id == kSmooth)
        return m_smooth;
    if (id == kMarkers)
        return m_markers;
    if (id == kLegend)
        return int(m_legend);
    if (id == kLabels)
        return m_valueLabels;
    if (id == kGrid)
        return m_grid;
    if (id == kStart)
        return m_startAngle;
    if (id == kHole)
        return m_holeSize;
    if (id == kProgressStyle)
        return m_progressStyle == ProgressStyle::Bar ? 1 : 0;
    if (id == kFontSize)
        return m_fontSize;
    if (id == k3D)
        return m_threeD;
    if (id == kDepth)
        return m_depth;
    if (id == kTilt)
        return m_tilt;
    if (id == kShape)
        return int(m_bodyShape);
    if (id == kExplode)
        return m_explode;
    if (id == kExplodeSlice)
        return m_explodeSlice + 1;
    return {};
}

bool ChartObject::setPropertyValue(const QString& id, const QVariant& value)
{
    if (id == kKind) {
        const chart::Kind before = m_kind;
        setKind(chart::Kind(std::clamp(value.toInt(), 0, chart::kKindCount - 1)));
        // Kreis und Ring zeigen die Anteile, Fortschritt die grosse Zahl: Werte dort gleich anzeigen
        if (before != m_kind && (m_kind == Kind::Pie || m_kind == Kind::Donut) && chart::isCartesian(before))
            m_valueLabels = true;
        if (before != m_kind && m_kind == Kind::Progress && m_holeSize < 70.0)
            m_holeSize = 80.0;
        if (before == Kind::Progress && m_kind == Kind::Donut && m_holeSize > 70.0)
            m_holeSize = 58.0;
        return true;
    }
    if (id == kStacked)
        setStacked(value.toBool());
    else if (id == kPercent)
        setPercent(value.toBool());
    else if (id == kHalf) {
        // Halbkreis von 9 bis 3 Uhr über 12 Uhr; zurück zum ganzen Kreis ab 12 Uhr
        const bool on = value.toBool();
        if (on == (m_sweep < 359.999))
            return true;
        setSweep(on ? 180.0 : 360.0);
        setStartAngle(on ? 270.0 : 0.0);
    } else if (id == kSmooth)
        setSmooth(value.toBool());
    else if (id == kMarkers)
        setMarkers(value.toBool());
    else if (id == kLegend)
        setLegend(Legend(std::clamp(value.toInt(), 0, 3)));
    else if (id == kLabels)
        setValueLabels(value.toBool());
    else if (id == kGrid)
        setGrid(value.toBool());
    else if (id == kStart)
        setStartAngle(value.toDouble());
    else if (id == kHole)
        setHoleSize(value.toDouble());
    else if (id == kProgressStyle)
        setProgressStyle(value.toInt() == 1 ? ProgressStyle::Bar : ProgressStyle::Ring);
    else if (id == kFontSize)
        setFontSize(value.toDouble());
    else if (id == k3D)
        setThreeD(value.toBool());
    else if (id == kDepth)
        setDepth(value.toDouble());
    else if (id == kTilt)
        setTilt(value.toDouble());
    else if (id == kShape)
        setBodyShape(BodyShape(std::clamp(value.toInt(), 0, 3)));
    else if (id == kExplode)
        setExplode(value.toDouble());
    else if (id == kExplodeSlice)
        setExplodeSlice(value.toInt() - 1);
    else
        return false;
    return true;
}

// --- Speichern ---------------------------------------------------------------------------------------------------------

void ChartObject::writeProperties(QJsonObject& out) const
{
    DrawObject::writeProperties(out);
    out[QStringLiteral("chartFormat")] = kFormatVersion;
    out[QStringLiteral("width")] = m_size.width();
    out[QStringLiteral("height")] = m_size.height();
    out[QStringLiteral("chartKind")] = chart::kindId(m_kind);
    QJsonArray categories;
    for (const QString& c : m_data.categories)
        categories.append(c);
    out[QStringLiteral("categories")] = categories;
    QJsonArray series;
    for (const chart::Series& s : m_data.series) {
        QJsonArray values;
        for (double v : s.values)
            values.append(chart::isEmpty(v) ? QJsonValue(QJsonValue::Null) : QJsonValue(v));
        series.append(QJsonObject{{QStringLiteral("name"), s.name}, {QStringLiteral("values"), values}});
    }
    out[QStringLiteral("series")] = series;
    if (!m_title.isEmpty())
        out[QStringLiteral("title")] = m_title;
    out[QStringLiteral("legend")] = QLatin1String(kLegendNames[int(m_legend)]);
    out[QStringLiteral("stacked")] = m_stacked;
    if (m_percent)
        out[QStringLiteral("percent")] = true; // 100 % gestapelt (ab 0.96)
    if (m_sweep < 359.999)
        out[QStringLiteral("sweep")] = m_sweep; // Teilkreis (ab 0.96)
    out[QStringLiteral("valueLabels")] = m_valueLabels;
    out[QStringLiteral("grid")] = m_grid;
    out[QStringLiteral("smooth")] = m_smooth;
    out[QStringLiteral("markers")] = m_markers;
    if (!m_unit.isEmpty())
        out[QStringLiteral("unit")] = m_unit;
    out[QStringLiteral("decimals")] = m_decimals;
    out[QStringLiteral("cornerRadius")] = m_cornerRadius;
    out[QStringLiteral("lineWidth")] = m_lineWidth;
    out[QStringLiteral("startAngle")] = m_startAngle;
    out[QStringLiteral("holeSize")] = m_holeSize;
    out[QStringLiteral("maximum")] = m_maximum;
    out[QStringLiteral("progressStyle")] = m_progressStyle == ProgressStyle::Bar ? QStringLiteral("bar") : QStringLiteral("ring");
    // 3D und herausgezogene Stücke (ab 0.96): nur, was von der Vorgabe abweicht
    if (m_threeD)
        out[QStringLiteral("threeD")] = true;
    if (m_depth != 50.0)
        out[QStringLiteral("depth")] = m_depth;
    if (m_tilt != 30.0)
        out[QStringLiteral("tilt")] = m_tilt;
    if (m_bodyShape != BodyShape::Box)
        out[QStringLiteral("bodyShape")] = QLatin1String(kShapeNames[int(m_bodyShape)]);
    if (m_explode > 0.0)
        out[QStringLiteral("explode")] = m_explode;
    if (m_explodeSlice >= 0)
        out[QStringLiteral("explodeSlice")] = m_explodeSlice;
    QJsonArray colors;
    for (const Color& c : m_colors)
        colors.append(c.toHex());
    out[QStringLiteral("colors")] = colors;
    out[QStringLiteral("colorScheme")] = m_colorScheme;
    out[QStringLiteral("textColor")] = m_textColor.toHex();
    if (m_background)
        out[QStringLiteral("background")] = m_background->toHex();
    out[QStringLiteral("font")] = m_font;
    out[QStringLiteral("fontSize")] = m_fontSize;
    out[QStringLiteral("locale")] = m_locale;
}

void ChartObject::readProperties(const QJsonObject& in)
{
    DrawObject::readProperties(in);
    m_size = QSizeF(std::max(1.0, in.value(QStringLiteral("width")).toDouble(120.0)), std::max(1.0, in.value(QStringLiteral("height")).toDouble(80.0)));
    m_kind = chart::kindFromId(in.value(QStringLiteral("chartKind")).toString());
    chart::Data data;
    for (const QJsonValue& c : in.value(QStringLiteral("categories")).toArray())
        data.categories << c.toString();
    for (const QJsonValue& s : in.value(QStringLiteral("series")).toArray()) {
        const QJsonObject so = s.toObject();
        chart::Series series;
        series.name = so.value(QStringLiteral("name")).toString();
        for (const QJsonValue& v : so.value(QStringLiteral("values")).toArray())
            series.values << (v.isDouble() ? v.toDouble() : chart::empty());
        data.series << series;
    }
    data.normalize();
    m_data = data;
    m_title = in.value(QStringLiteral("title")).toString();
    const QString legend = in.value(QStringLiteral("legend")).toString(QStringLiteral("top"));
    m_legend = Legend::Top;
    for (int i = 0; i < 4; ++i)
        if (legend == QLatin1String(kLegendNames[i]))
            m_legend = Legend(i);
    m_stacked = in.value(QStringLiteral("stacked")).toBool(false);
    m_percent = in.value(QStringLiteral("percent")).toBool(false);
    m_sweep = std::clamp(in.value(QStringLiteral("sweep")).toDouble(360.0), 90.0, 360.0);
    m_valueLabels = in.value(QStringLiteral("valueLabels")).toBool(false);
    m_grid = in.value(QStringLiteral("grid")).toBool(true);
    m_smooth = in.value(QStringLiteral("smooth")).toBool(false);
    m_markers = in.value(QStringLiteral("markers")).toBool(true);
    m_unit = in.value(QStringLiteral("unit")).toString();
    m_decimals = std::clamp(in.value(QStringLiteral("decimals")).toInt(-1), -1, 6);
    m_cornerRadius = std::clamp(in.value(QStringLiteral("cornerRadius")).toDouble(0.8), 0.0, 100.0);
    m_lineWidth = std::clamp(in.value(QStringLiteral("lineWidth")).toDouble(0.6), 0.05, 20.0);
    m_startAngle = in.value(QStringLiteral("startAngle")).toDouble(0.0);
    m_holeSize = std::clamp(in.value(QStringLiteral("holeSize")).toDouble(58.0), 0.0, 95.0);
    m_maximum = in.value(QStringLiteral("maximum")).toDouble(100.0);
    if (!(m_maximum > 0.0))
        m_maximum = 100.0;
    m_progressStyle = in.value(QStringLiteral("progressStyle")).toString() == QLatin1String("bar") ? ProgressStyle::Bar : ProgressStyle::Ring;
    // Ältere Dateien ohne diese Schlüssel: flach, nichts herausgezogen
    m_threeD = in.value(QStringLiteral("threeD")).toBool(false);
    m_depth = std::clamp(in.value(QStringLiteral("depth")).toDouble(50.0), 5.0, 100.0);
    m_tilt = std::clamp(in.value(QStringLiteral("tilt")).toDouble(30.0), 10.0, 80.0);
    m_bodyShape = BodyShape::Box;
    const QString shape = in.value(QStringLiteral("bodyShape")).toString();
    for (int i = 0; i < 4; ++i)
        if (shape == QLatin1String(kShapeNames[i]))
            m_bodyShape = BodyShape(i);
    m_explode = std::clamp(in.value(QStringLiteral("explode")).toDouble(0.0), 0.0, 40.0);
    m_explodeSlice = std::max(-1, in.value(QStringLiteral("explodeSlice")).toInt(-1));
    m_colors.clear();
    for (const QJsonValue& c : in.value(QStringLiteral("colors")).toArray())
        if (const std::optional<Color> color = Color::fromHex(c.toString()))
            m_colors << *color;
    if (m_colors.isEmpty())
        m_colors = chart::defaultColors();
    m_colorScheme = in.value(QStringLiteral("colorScheme")).toString();
    m_textColor = Color::fromHex(in.value(QStringLiteral("textColor")).toString()).value_or(Color(0x26, 0x26, 0x26));
    m_background.reset();
    if (in.contains(QStringLiteral("background")))
        m_background = Color::fromHex(in.value(QStringLiteral("background")).toString());
    m_font = in.value(QStringLiteral("font")).toString();
    m_fontSize = std::clamp(in.value(QStringLiteral("fontSize")).toDouble(9.0), 2.0, 400.0);
    m_locale = in.value(QStringLiteral("locale")).toString(QStringLiteral("de"));
    invalidate();
}

} // namespace vek
