// «Einfach» › Elemente › Diagramme: Galerie der Diagrammvorlagen (ROKA 15.12.2026). Die Vorlagen bauen auf dem
// Diagrammobjekt auf (ChartObject); Beispieldaten und Namen aus SimpleSidebar::tr(), damit Etappe C2 sie übersetzt.
#include "SimpleChartGallery.h"

#include "ChartDialog.h"
#include "ChartObject.h"
#include "Editor.h"
#include "SimpleSidebar.h"

#include <QLineF>
#include <QPainter>

#include <algorithm>
#include <cmath>

namespace vek::simple::charts {

namespace {

using chart::Kind;

chart::Series series(const QString& name, std::initializer_list<double> values)
{
    return chart::Series{name, QList<double>(values)};
}

QStringList quarters()
{
    return {SimpleSidebar::tr("Q1"), SimpleSidebar::tr("Q2"), SimpleSidebar::tr("Q3"), SimpleSidebar::tr("Q4")};
}

QStringList months()
{
    return {SimpleSidebar::tr("Jan"), SimpleSidebar::tr("Feb"), SimpleSidebar::tr("Mär"),
            SimpleSidebar::tr("Apr"), SimpleSidebar::tr("Mai"), SimpleSidebar::tr("Jun")};
}

QStringList places()
{
    return {SimpleSidebar::tr("Zürich"), SimpleSidebar::tr("Bern"), SimpleSidebar::tr("Basel"), SimpleSidebar::tr("Luzern"),
            SimpleSidebar::tr("St. Gallen")};
}

} // namespace

const QList<Info>& all()
{
    static const QList<Info> list = [] {
        const QString bars = SimpleSidebar::tr("Säulen und Balken"), lines = SimpleSidebar::tr("Linien"),
                      round = SimpleSidebar::tr("Kreis und Ring"), areas = SimpleSidebar::tr("Flächen"),
                      progress = SimpleSidebar::tr("Fortschritt");
        const QString chartWords = QStringLiteral(" chart graph diagram diagramm grafik statistik");
        QList<Info> out{
            {QStringLiteral("chart-column"), bars, SimpleSidebar::tr("Säulen", "Diagramm"), QStringLiteral("column chart"), QStringLiteral("saeulendiagramm vertical bar")},
            {QStringLiteral("chart-bar"), bars, SimpleSidebar::tr("Balken", "Diagramm"), QStringLiteral("bar chart"), QStringLiteral("balkendiagramm horizontal")},
            {QStringLiteral("chart-column-grouped"), bars, SimpleSidebar::tr("Säulen gruppiert"), QStringLiteral("clustered column chart"), QStringLiteral("gruppiert grouped vergleich")},
            {QStringLiteral("chart-bar-grouped"), bars, SimpleSidebar::tr("Balken gruppiert"), QStringLiteral("clustered bar chart"), QStringLiteral("gruppiert grouped horizontal")},
            {QStringLiteral("chart-column-stacked"), bars, SimpleSidebar::tr("Säulen gestapelt"), QStringLiteral("stacked column chart"), QStringLiteral("gestapelt stacked")},
            {QStringLiteral("chart-bar-stacked"), bars, SimpleSidebar::tr("Balken gestapelt"), QStringLiteral("stacked bar chart"), QStringLiteral("gestapelt stacked horizontal")},
            {QStringLiteral("chart-column-percent"), bars, SimpleSidebar::tr("Säulen 100 %"), QStringLiteral("100 percent stacked column chart"), QStringLiteral("prozent anteile percent share")},
            {QStringLiteral("chart-bar-percent"), bars, SimpleSidebar::tr("Balken 100 %"), QStringLiteral("100 percent stacked bar chart"), QStringLiteral("prozent anteile umfrage survey percent")},
            {QStringLiteral("chart-line"), lines, SimpleSidebar::tr("Linie", "Diagramm"), QStringLiteral("line chart"), QStringLiteral("liniendiagramm verlauf trend kurve")},
            {QStringLiteral("chart-line-points"), lines, SimpleSidebar::tr("Linie mit Punkten"), QStringLiteral("line chart with markers"), QStringLiteral("punkte markers dots")},
            {QStringLiteral("chart-line-multi"), lines, SimpleSidebar::tr("Mehrere Linien"), QStringLiteral("multiple lines chart"), QStringLiteral("vergleich mehrere reihen series")},
            {QStringLiteral("chart-line-smooth"), lines, SimpleSidebar::tr("Geglättete Linien"), QStringLiteral("smooth line chart"), QStringLiteral("geglaettet weich kurve curved")},
            {QStringLiteral("chart-pie"), round, SimpleSidebar::tr("Kreis", "Diagramm"), QStringLiteral("pie chart"), QStringLiteral("kreisdiagramm torte tortendiagramm anteile")},
            {QStringLiteral("chart-donut"), round, SimpleSidebar::tr("Ring", "Diagramm"), QStringLiteral("donut chart"), QStringLiteral("ringdiagramm doughnut anteile")},
            {QStringLiteral("chart-halfdonut"), round, SimpleSidebar::tr("Halbring"), QStringLiteral("half donut chart"), QStringLiteral("halbkreis abstimmung semicircle vote")},
            {QStringLiteral("chart-halfpie"), round, SimpleSidebar::tr("Halbkreis"), QStringLiteral("half pie chart"), QStringLiteral("halbkreis semicircle anteile")},
            {QStringLiteral("chart-area"), areas, SimpleSidebar::tr("Fläche", "Diagramm"), QStringLiteral("area chart"), QStringLiteral("flaechendiagramm verlauf")},
            {QStringLiteral("chart-area-stacked"), areas, SimpleSidebar::tr("Flächen gestapelt"), QStringLiteral("stacked area chart"), QStringLiteral("gestapelt stacked")},
            {QStringLiteral("chart-area-smooth"), areas, SimpleSidebar::tr("Fläche geglättet"), QStringLiteral("smooth area chart"), QStringLiteral("geglaettet weich curved")},
            {QStringLiteral("chart-progress"), progress, SimpleSidebar::tr("Fortschritt", "Diagramm"), QStringLiteral("progress ring"), QStringLiteral("fortschrittsring ziel prozent kpi")},
            {QStringLiteral("chart-progress-bar"), progress, SimpleSidebar::tr("Fortschrittsbalken"), QStringLiteral("progress bar"), QStringLiteral("balken ziel prozent kpi spenden")},
            {QStringLiteral("chart-progress-gauge"), progress, SimpleSidebar::tr("Tacho"), QStringLiteral("gauge speedometer"), QStringLiteral("halbring messgeraet zufriedenheit kpi")},
        };
        for (Info& i : out) {
            const QString base = i.id.section(QLatin1Char('-'), 0, 1);
            i.kind = i.id == QLatin1String("chart-halfdonut") ? Kind::Donut
                     : i.id == QLatin1String("chart-halfpie") ? Kind::Pie
                                                              : chart::kindFromId(base.mid(6));
            i.keywords += chartWords;
        }
        return out;
    }();
    return list;
}

const Info* find(const QString& id)
{
    for (const Info& i : all())
        if (i.id == id)
            return &i;
    return nullptr;
}

QStringList ids()
{
    QStringList out;
    for (const Info& i : all())
        out << i.id;
    return out;
}

QString actionName(const QString& id)
{
    const Info* i = find(id);
    return i ? chartui::kindActionName(i->kind) : QString();
}

QString dataActionName()
{
    return QStringLiteral("insertChart");
}

void apply(const QString& id, ChartObject& c)
{
    const Info* info = find(id);
    if (!info)
        return;
    const QPointF center = c.transform().map(QRectF(QPointF(0, 0), c.size()).center());
    chart::Data d;
    const QString variant = id.section(QLatin1Char('-'), 2);
    switch (info->kind) {
    case Kind::Column:
    case Kind::Bar: {
        const bool column = info->kind == Kind::Column;
        if (variant.isEmpty()) {
            if (column) {
                d.categories = quarters();
                d.series << series(SimpleSidebar::tr("Umsatz"), {12, 16, 14, 19});
            } else {
                d.categories = places();
                d.series << series(SimpleSidebar::tr("Kunden"), {48, 36, 29, 22, 17});
                c.setTitle(SimpleSidebar::tr("Kunden nach Ort"));
            }
        } else if (variant == QLatin1String("grouped")) {
            d.categories = column ? quarters() : QStringList{SimpleSidebar::tr("Produkt A"), SimpleSidebar::tr("Produkt B"), SimpleSidebar::tr("Produkt C")};
            if (column)
                d.series << series(SimpleSidebar::tr("2024"), {10, 13, 12, 16}) << series(SimpleSidebar::tr("2025"), {12, 16, 14, 19})
                         << series(SimpleSidebar::tr("2026"), {14, 19, 18, 24});
            else
                d.series << series(SimpleSidebar::tr("2025"), {32, 24, 15}) << series(SimpleSidebar::tr("2026"), {38, 27, 21});
            if (!column)
                c.setTitle(SimpleSidebar::tr("Verkauf nach Produkt"));
        } else if (variant == QLatin1String("stacked") || variant == QLatin1String("percent")) {
            if (column) {
                d.categories = quarters();
                d.series << series(SimpleSidebar::tr("Online"), {6, 8, 9, 11}) << series(SimpleSidebar::tr("Laden"), {5, 6, 5, 7})
                         << series(SimpleSidebar::tr("Telefon"), {2, 3, 3, 4});
            } else if (variant == QLatin1String("stacked")) {
                d.categories = places().mid(0, 4);
                d.series << series(SimpleSidebar::tr("Online"), {28, 21, 17, 12}) << series(SimpleSidebar::tr("Laden"), {20, 15, 12, 10});
                c.setTitle(SimpleSidebar::tr("Kunden nach Ort"));
            } else {
                d.categories = {SimpleSidebar::tr("Frage 1"), SimpleSidebar::tr("Frage 2"), SimpleSidebar::tr("Frage 3")};
                d.series << series(SimpleSidebar::tr("Ja"), {62, 45, 30}) << series(SimpleSidebar::tr("Eher ja"), {23, 30, 28})
                         << series(SimpleSidebar::tr("Nein"), {15, 25, 42});
                c.setTitle(SimpleSidebar::tr("Umfrage"));
            }
            c.setStacked(true);
            c.setPercent(variant == QLatin1String("percent"));
            if (column && variant == QLatin1String("percent"))
                c.setTitle(SimpleSidebar::tr("Anteile nach Kanal"));
        }
        break;
    }
    case Kind::Line:
    case Kind::Area: {
        d.categories = months();
        const chart::Series visits = series(SimpleSidebar::tr("Besucher"), {8, 11, 10, 14, 13, 17});
        if (variant.isEmpty() || variant == QLatin1String("points")) {
            d.series << visits;
            c.setMarkers(variant == QLatin1String("points"));
        } else if (variant == QLatin1String("multi") || variant == QLatin1String("stacked")) {
            d.series << series(SimpleSidebar::tr("Web"), {8, 11, 10, 14, 13, 17}) << series(SimpleSidebar::tr("App"), {4, 6, 8, 9, 12, 15})
                     << series(SimpleSidebar::tr("Laden"), {6, 5, 7, 6, 8, 7});
            c.setMarkers(false);
            c.setStacked(variant == QLatin1String("stacked"));
        } else if (variant == QLatin1String("smooth")) {
            d.series << series(SimpleSidebar::tr("2025"), {8, 11, 10, 14, 13, 17}) << series(SimpleSidebar::tr("2026"), {10, 13, 15, 16, 19, 23});
            c.setSmooth(true);
            c.setMarkers(info->kind == Kind::Line);
        }
        break;
    }
    case Kind::Pie:
    case Kind::Donut:
        if (variant == QLatin1String("halfdonut") || id == QLatin1String("chart-halfdonut")) {
            d.categories = {SimpleSidebar::tr("Ja"), SimpleSidebar::tr("Nein"), SimpleSidebar::tr("Leer")};
            d.series << series(SimpleSidebar::tr("Stimmen"), {58, 34, 8});
            c.setTitle(SimpleSidebar::tr("Abstimmung"));
        } else {
            d = chart::sampleData(info->kind);
        }
        break;
    case Kind::Progress:
        d = chart::sampleData(Kind::Progress);
        break;
    }
    // Kreis und Ring mit eigener Kennung (chart-halfdonut, chart-halfpie): Art und Halbkreis
    if (id == QLatin1String("chart-halfdonut") || id == QLatin1String("chart-halfpie")) {
        c.setSweep(180.0);
        c.setStartAngle(270.0);
        c.setValueLabels(true);
        c.setLegend(ChartObject::Legend::Bottom);
    }
    if (info->kind == Kind::Progress) {
        const double side = std::max(c.size().width(), c.size().height());
        if (variant == QLatin1String("bar")) {
            c.setProgressStyle(ChartObject::ProgressStyle::Bar);
            d.categories = QStringList{SimpleSidebar::tr("Spendenziel")};
            d.series = {series(SimpleSidebar::tr("Fortschritt"), {64})};
            c.setSize(QSizeF(side * 1.7, side * 0.42));
            c.setFontSize(ChartObject::fontSizeFor(side * 1.7));
        } else if (variant == QLatin1String("gauge")) {
            c.setSweep(180.0);
            c.setStartAngle(270.0);
            d.categories = QStringList{SimpleSidebar::tr("Zufriedenheit")};
            d.series = {series(SimpleSidebar::tr("Fortschritt"), {68})};
            c.setSize(QSizeF(side * 1.3, side * 0.9));
        }
    }
    if (!d.series.isEmpty())
        c.setData(d);
    // Mitte bleibt, wo der Befehl das Diagramm hingesetzt hat
    const QPointF now = c.transform().map(QRectF(QPointF(0, 0), c.size()).center());
    if (QLineF(now, center).length() > 1e-6)
        c.applyTransform(QTransform::fromTranslate(center.x() - now.x(), center.y() - now.y()));
}

QImage thumbnail(const QString& id, const Editor& editor, const QSize& px)
{
    QImage img(px, QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::transparent);
    const Info* info = find(id);
    if (!info || px.isEmpty())
        return img;
    // Das echte Diagramm der Vorlage, ohne Schrift: Titel, Legende und Werte aus, Beschriftung winzig (braucht kaum Platz)
    std::unique_ptr<ChartObject> c = chartui::newChart(editor, info->kind);
    apply(id, *c);
    c->setTitle(QString());
    c->setLegend(ChartObject::Legend::None);
    c->setValueLabels(false);
    c->setGrid(false);
    QImage done = img;
    if (info->kind == Kind::Progress && c->progressStyle() == ChartObject::ProgressStyle::Bar) {
        // Fortschrittsbalken: Spur und Füllung als dicker Balken (gerechnet wäre er im Bildchen nur ein Strich)
        QPainter p(&done);
        p.setRenderHint(QPainter::Antialiasing);
        const double h = px.height() * 0.2, w = px.width() * 0.84;
        const QRectF track((px.width() - w) / 2.0, (px.height() - h) / 2.0, w, h);
        const Color color = c->color(0);
        p.setPen(Qt::NoPen);
        p.setBrush(chart::mix(color, Color(255, 255, 255), 0.82).toQColor());
        p.drawRoundedRect(track, h / 2, h / 2);
        p.setBrush(color.toQColor());
        p.drawRoundedRect(QRectF(track.left(), track.top(), w * 0.64, h), h / 2, h / 2);
        return done;
    }
    const ChartObject::Drawing& d = c->drawing();
    QRectF bounds;
    for (const ChartObject::Shape& s : d.shapes) {
        const double grow = s.stroke ? s.width / 2.0 : 0.0;
        bounds = bounds.united(s.path.boundingRect().adjusted(-grow, -grow, grow, grow));
    }
    if (bounds.isEmpty())
        return img;
    const double pad = 0.08;
    const double scale = std::min(px.width() * (1 - 2 * pad) / bounds.width(), px.height() * (1 - 2 * pad) / bounds.height());
    const QPointF offset((px.width() - bounds.width() * scale) / 2.0, (px.height() - bounds.height() * scale) / 2.0);
    const QTransform map = QTransform::fromTranslate(-bounds.left(), -bounds.top()) * QTransform::fromScale(scale, scale)
                           * QTransform::fromTranslate(offset.x(), offset.y());
    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing);
    for (const ChartObject::Shape& s : d.shapes) {
        const QPainterPath path = map.map(s.path);
        if (s.fill)
            p.fillPath(path, s.fill->toQColor());
        if (s.stroke && s.width > 0.0) {
            // Linien im Bildchen kräftig genug (mindestens gut ein Bildpunkt)
            const double w = std::max(s.width * scale, info->kind == Kind::Line || info->kind == Kind::Area ? 1.8 : 1.0);
            p.strokePath(path, QPen(s.stroke->toQColor(), w, Qt::SolidLine, s.round ? Qt::RoundCap : Qt::FlatCap, s.round ? Qt::RoundJoin : Qt::MiterJoin));
        }
    }
    p.end();
    return img;
}

} // namespace vek::simple::charts
