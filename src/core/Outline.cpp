#include "Outline.h"
#include <vector>
#include <QPolygonF>
#include <QLineF>

#include <QCoreApplication>
#include <QPainterPathStroker>
#include <QTransform>

#include <algorithm>
#include <cmath>
#include <numbers>

namespace vek::outline {

namespace {

struct Arrow {
    const char* name;
    double retract; // so weit wird die Linie unter die Spitze zurückgenommen (Einheiten)
};

const Arrow kArrows[] = {
    {QT_TRANSLATE_NOOP("outline", "Keine"), 0.0},
    {QT_TRANSLATE_NOOP("outline", "Pfeil offen"), 0.6},
    {QT_TRANSLATE_NOOP("outline", "Dreieck"), 4.5},
    {QT_TRANSLATE_NOOP("outline", "Schlankes Dreieck"), 6.5},
    {QT_TRANSLATE_NOOP("outline", "Widerhaken"), 3.5},
    {QT_TRANSLATE_NOOP("outline", "Kreis"), 2.0},
    {QT_TRANSLATE_NOOP("outline", "Ring"), 4.0},
    {QT_TRANSLATE_NOOP("outline", "Quadrat"), 2.0},
    {QT_TRANSLATE_NOOP("outline", "Raute"), 2.5},
    {QT_TRANSLATE_NOOP("outline", "Querstrich"), 0.0},
    {QT_TRANSLATE_NOOP("outline", "Doppelpfeil"), 7.5},
    {QT_TRANSLATE_NOOP("outline", "Halbpfeil"), 0.5},
    {QT_TRANSLATE_NOOP("outline", "Punkt"), 0.0},
    // Offene Formen (ROKA 15.12.2026): die Linie endet an ihrer Rückseite, innen bleibt frei
    {QT_TRANSLATE_NOOP("outline", "Dreieck offen"), 5.0},
    {QT_TRANSLATE_NOOP("outline", "Quadrat offen"), 4.0},
    {QT_TRANSLATE_NOOP("outline", "Raute offen"), 5.0},
};

double length(const QPointF& v)
{
    return std::hypot(v.x(), v.y());
}

QPainterPath polygon(std::initializer_list<QPointF> points)
{
    QPainterPath p;
    p.addPolygon(QPolygonF(points));
    p.closeSubpath();
    return p;
}

} // namespace

int dashCount()
{
    return 9;
}

QList<double> dashPattern(int index)
{
    switch (index) {
    case 1: return {4, 2};
    case 2: return {1, 2};
    case 3: return {8, 3};
    case 4: return {6, 2, 1, 2};
    case 5: return {6, 2, 1, 2, 1, 2};
    case 6: return {2, 2};
    case 7: return {12, 4};
    case 8: return {1, 4};
    default: return {};
    }
}

int arrowCount()
{
    return int(std::size(kArrows));
}

QString arrowName(int index)
{
    return QCoreApplication::translate("outline", kArrows[std::clamp(index, 0, arrowCount() - 1)].name);
}

QPainterPath arrowShape(int index)
{
    switch (index) {
    case 1: {
        QPainterPath v;
        v.moveTo(-4, -2.2);
        v.lineTo(0, 0);
        v.lineTo(-4, 2.2);
        QPainterPathStroker stroker;
        stroker.setWidth(1.0);
        stroker.setJoinStyle(Qt::MiterJoin);
        stroker.setCapStyle(Qt::FlatCap);
        return stroker.createStroke(v).simplified();
    }
    case 2: return polygon({{0, 0}, {-5, -2.5}, {-5, 2.5}});
    case 3: return polygon({{0, 0}, {-7, -1.8}, {-7, 1.8}});
    case 4: return polygon({{0, 0}, {-5.5, -2.8}, {-4, 0}, {-5.5, 2.8}});
    case 5: {
        QPainterPath p;
        p.addEllipse(QPointF(-2, 0), 2, 2);
        return p;
    }
    case 6: {
        QPainterPath p;
        p.addEllipse(QPointF(-2, 0), 2, 2);
        p.addEllipse(QPointF(-2, 0), 1.2, 1.2);
        return p;
    }
    case 7: {
        QPainterPath p;
        p.addRect(QRectF(-4, -2, 4, 4));
        return p;
    }
    case 8: return polygon({{0, 0}, {-2.5, -2.5}, {-5, 0}, {-2.5, 2.5}});
    case 9: {
        QPainterPath p;
        p.addRect(QRectF(-0.6, -3, 1.2, 6));
        return p;
    }
    case 10: {
        QPainterPath p = polygon({{0, 0}, {-4, -2.2}, {-4, 2.2}});
        p.addPath(polygon({{-4.5, 0}, {-8.5, -2.2}, {-8.5, 2.2}}));
        return p;
    }
    case 11: return polygon({{0, 0}, {-5, -2.8}, {-5, 0.5}, {0, 0.5}});
    case 12: {
        QPainterPath p;
        p.addEllipse(QPointF(0, 0), 1.3, 1.3);
        return p;
    }
    // Offen: innere Form als Loch (gerade-ungerade), Rand 0.8 Einheiten wie beim Ring
    case 13: {
        QPainterPath p = polygon({{0, 0}, {-5, -2.5}, {-5, 2.5}});
        p.addPath(polygon({{-1.79, 0}, {-4.2, -1.2}, {-4.2, 1.2}}));
        return p;
    }
    case 14: {
        QPainterPath p;
        p.addRect(QRectF(-4, -2, 4, 4));
        p.addRect(QRectF(-3.2, -1.2, 2.4, 2.4));
        return p;
    }
    case 15: {
        QPainterPath p = polygon({{0, 0}, {-2.5, -2.5}, {-5, 0}, {-2.5, 2.5}});
        p.addPath(polygon({{-1.13, 0}, {-2.5, -1.37}, {-3.87, 0}, {-2.5, 1.37}}));
        return p;
    }
    default: return {};
    }
}

double profileAt(const QList<QPointF>& profile, double t)
{
    if (profile.isEmpty())
        return 1.0;
    if (t <= profile.first().x())
        return profile.first().y();
    if (t >= profile.last().x())
        return profile.last().y();
    for (int i = 1; i < profile.size(); ++i) {
        const QPointF a = profile[i - 1], b = profile[i];
        if (t <= b.x()) {
            const double span = b.x() - a.x();
            const double u = span > 1e-9 ? (t - a.x()) / span : 1.0;
            const double smooth = u * u * (3.0 - 2.0 * u); // weich ohne Knick an den Punkten
            return a.y() + (b.y() - a.y()) * smooth;
        }
    }
    return profile.last().y();
}

QPainterPath variableStroke(const QPainterPath& line, const QList<QPointF>& profileIn, double width, bool roundCaps)
{
    QList<QPointF> profile = profileIn;
    std::sort(profile.begin(), profile.end(), [](const QPointF& a, const QPointF& b) { return a.x() < b.x(); });
    QPainterPath out;
    out.setFillRule(Qt::WindingFill);
    const double step = std::max(0.25, width / 6.0);
    for (const QPolygonF& raw : line.toSubpathPolygons()) {
        // Gleichmässig fein unterteilen
        QPolygonF poly;
        for (int i = 0; i < raw.size(); ++i) {
            if (i == 0) {
                poly << raw[0];
                continue;
            }
            const QLineF seg(raw[i - 1], raw[i]);
            const int n = std::max(1, int(std::ceil(seg.length() / step)));
            for (int k = 1; k <= n; ++k)
                poly << seg.pointAt(double(k) / n);
        }
        if (poly.size() < 2)
            continue;
        const bool closed = poly.size() > 2 && QLineF(poly.first(), poly.last()).length() < 1e-6;
        std::vector<double> len{0.0};
        for (int i = 1; i < poly.size(); ++i)
            len.push_back(len.back() + QLineF(poly[i - 1], poly[i]).length());
        const double total = len.back();
        if (total <= 1e-9)
            continue;
        QPolygonF left, right;
        const int n = poly.size();
        for (int i = 0; i < n; ++i) {
            // Richtung aus den Nachbarn (bei geschlossenen über den Anfang hinweg)
            QPointF prev = i > 0 ? poly[i - 1] : (closed ? poly[n - 2] : poly[i]);
            QPointF next = i < n - 1 ? poly[i + 1] : (closed ? poly[1] : poly[i]);
            QPointF d = next - prev;
            const double l = std::hypot(d.x(), d.y());
            if (l < 1e-12)
                d = QPointF(1, 0);
            else
                d /= l;
            const QPointF normal(-d.y(), d.x());
            const double half = width * profileAt(profile, len[std::size_t(i)] / total) / 2.0;
            left << poly[i] + normal * half;
            right << poly[i] - normal * half;
        }
        if (closed) {
            // Zwei Ringe mit entgegengesetztem Umlauf: dazwischen die Kontur
            out.addPolygon(left);
            out.closeSubpath();
            QPolygonF inner(right.rbegin(), right.rend());
            out.addPolygon(inner);
            out.closeSubpath();
            continue;
        }
        QPolygonF band = left;
        for (int i = right.size() - 1; i >= 0; --i)
            band << right[i];
        band << band.first();
        out.addPolygon(band);
        out.closeSubpath();
        if (roundCaps) {
            const double r0 = width * profileAt(profile, 0.0) / 2.0, r1 = width * profileAt(profile, 1.0) / 2.0;
            if (r0 > 0)
                out.addEllipse(poly.first(), r0, r0);
            if (r1 > 0)
                out.addEllipse(poly.last(), r1, r1);
        }
    }
    return out;
}

int widthPresetCount()
{
    return 7;
}

QString widthPresetName(int index)
{
    switch (index) {
    case 0: return QCoreApplication::translate("vek::outline", "Gleichmässig");
    case 1: return QCoreApplication::translate("vek::outline", "Spitz an beiden Enden");
    case 2: return QCoreApplication::translate("vek::outline", "Spitz am Ende");
    case 3: return QCoreApplication::translate("vek::outline", "Spitz am Anfang");
    case 4: return QCoreApplication::translate("vek::outline", "Bauchig");
    case 5: return QCoreApplication::translate("vek::outline", "Eingeschnürt");
    case 6: return QCoreApplication::translate("vek::outline", "Pinselstrich");
    }
    return {};
}

QList<QPointF> widthPreset(int index)
{
    switch (index) {
    case 1: return {QPointF(0, 0), QPointF(0.5, 1.5), QPointF(1, 0)};
    case 2: return {QPointF(0, 1), QPointF(1, 0)};
    case 3: return {QPointF(0, 0), QPointF(1, 1)};
    case 4: return {QPointF(0, 0.4), QPointF(0.5, 2.0), QPointF(1, 0.4)};
    case 5: return {QPointF(0, 1.4), QPointF(0.5, 0.3), QPointF(1, 1.4)};
    case 6: return {QPointF(0, 0.1), QPointF(0.15, 1.6), QPointF(0.6, 1.0), QPointF(1, 0.05)};
    }
    return {};
}

int widthPresetIndex(const QList<QPointF>& profile)
{
    for (int i = 0; i < widthPresetCount(); ++i)
        if (widthPreset(i) == profile)
            return i;
    return -1;
}

double arrowUnit(const Style& style)
{
    return std::max(style.strokeWidth, 0.25);
}

Stroke withArrows(const QPainterPath& path, const Style& style)
{
    Stroke result{path, {}};
    if (style.startArrow <= 0 && style.endArrow <= 0)
        return result;
    const double unit = arrowUnit(style);
    QPainterPath& line = result.line;

    // Teilpfade als Bereiche [first, last] der Pfadelemente
    QList<std::pair<int, int>> ranges;
    for (int i = 0; i < line.elementCount(); ++i) {
        if (line.elementAt(i).type == QPainterPath::MoveToElement)
            ranges.append({i, i});
        else if (!ranges.isEmpty())
            ranges.last().second = i;
    }

    auto at = [&line](int i) { return QPointF(line.elementAt(i).x, line.elementAt(i).y); };
    auto place = [&](int index, const QPointF& tip, const QPointF& direction) {
        QTransform t;
        t.translate(tip.x(), tip.y());
        t.rotateRadians(std::atan2(direction.y(), direction.x()));
        t.scale(unit, unit);
        result.heads.addPath(t.map(arrowShape(index)));
    };
    // Ende el (mit Nachbar neighbor) unter die Spitze zurücknehmen; ein Kontrollpunkt einer
    // Kurve am selben Ende wandert mit
    auto retract = [&](int el, int control, const QPointF& direction, double amount, double available) {
        const QPointF shift = -direction * std::min(amount, available * 0.9);
        line.setElementPositionAt(el, at(el).x() + shift.x(), at(el).y() + shift.y());
        if (control >= 0)
            line.setElementPositionAt(control, at(control).x() + shift.x(), at(control).y() + shift.y());
    };

    // Unbekannte Spitzen (Datei einer neueren Fassung) wie keine
    const bool endKnown = style.endArrow > 0 && style.endArrow < arrowCount();
    const bool startKnown = style.startArrow > 0 && style.startArrow < arrowCount();
    for (const auto& [first, last] : ranges) {
        if (last <= first || length(at(first) - at(last)) < 1e-9)
            continue; // einzelner Punkt oder geschlossen
        if (endKnown) {
            int prev = last - 1;
            while (prev > first && length(at(last) - at(prev)) < 1e-9)
                --prev;
            const QPointF tip = at(last);
            const QPointF dir = (tip - at(prev)) / std::max(length(tip - at(prev)), 1e-12);
            place(style.endArrow, tip, dir);
            const bool curve = line.elementAt(last).type == QPainterPath::CurveToDataElement;
            retract(last, curve ? last - 1 : -1, dir, kArrows[style.endArrow].retract * unit,
                    length(tip - at(prev)));
        }
        if (startKnown) {
            int next = first + 1;
            while (next < last && length(at(next) - at(first)) < 1e-9)
                ++next;
            const QPointF tip = at(first);
            const QPointF dir = (tip - at(next)) / std::max(length(tip - at(next)), 1e-12);
            place(style.startArrow, tip, dir);
            const bool curve = line.elementAt(first + 1).type == QPainterPath::CurveToElement;
            retract(first, curve ? first + 1 : -1, dir, kArrows[style.startArrow].retract * unit,
                    length(tip - at(next)));
        }
    }
    return result;
}

} // namespace vek::outline
