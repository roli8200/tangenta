// Grundlayouts einer Seite (ROKA 15.12.2026): Katalog (Daten) und Geometrie
#include "BasicLayouts.h"

#include "ResourcePacks.h"

#include <QCoreApplication>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTransform>

#include <algorithm>
#include <cmath>
#include <iterator>
#include <numbers>

namespace vek::basiclayout {

namespace {

// Katalog aus den Daten (ROKA 17.12.2026): data/elements-layouts.rcc, :/elements/layouts/index.json (tools/element-export).
// Texte bleiben deutsche Quelltexte (Kontext vek::SimpleSidebar) und brauchen dauerhaften Speicher für const char*
const char* keep(const QJsonValue& v)
{
    static QList<QByteArray> pool;
    if (!v.isString())
        return nullptr;
    pool << v.toString().toUtf8();
    return pool.last().constData();
}

QRectF rectOf(const QJsonValue& v)
{
    const QJsonArray a = v.toArray();
    return a.size() == 4 ? QRectF(a[0].toDouble(), a[1].toDouble(), a[2].toDouble(), a[3].toDouble()) : QRectF();
}

QList<Layout> build()
{
    QList<Layout> out;
    if (!resourcepacks::ensure(QStringLiteral("data/elements-layouts.rcc")))
        return out;
    QFile f(QStringLiteral(":/elements/layouts/index.json"));
    if (!f.open(QIODevice::ReadOnly))
        return out;
    for (const QJsonValue v : QJsonDocument::fromJson(f.readAll()).object().value(QLatin1String("layouts")).toArray()) {
        const QJsonObject o = v.toObject();
        Layout l;
        l.id = o.value(QLatin1String("id")).toString();
        l.group = Group(o.value(QLatin1String("group")).toInt());
        l.name = keep(o.value(QLatin1String("name")));
        l.keywords = keep(o.value(QLatin1String("keywords")));
        l.fits = o.value(QLatin1String("fits")).toInt(FitAny);
        l.format = keep(o.value(QLatin1String("format")));
        l.textScale = o.value(QLatin1String("textScale")).toDouble(1.0);
        for (const QJsonValue fv : o.value(QLatin1String("fields")).toArray()) {
            const QJsonObject j = fv.toObject();
            Field fd;
            fd.kind = Kind(j.value(QLatin1String("kind")).toInt());
            fd.frac = rectOf(j.value(QLatin1String("frac")));
            fd.bleed = Qt::Edges(j.value(QLatin1String("bleed")).toInt());
            fd.tight = Qt::Edges(j.value(QLatin1String("tight")).toInt());
            fd.align = j.value(QLatin1String("align")).toInt();
            fd.inset = j.value(QLatin1String("inset")).toDouble();
            fd.columns = j.value(QLatin1String("columns")).toInt(1);
            fd.tone = j.value(QLatin1String("tone")).toInt();
            fd.angle = j.value(QLatin1String("angle")).toDouble();
            fd.text = keep(j.value(QLatin1String("text")));
            fd.label = keep(j.value(QLatin1String("label")));
            fd.strong = j.value(QLatin1String("strong")).toBool();
            fd.mm = rectOf(j.value(QLatin1String("mm")));
            l.fields << fd;
        }
        out << l;
    }
    return out;
}

bool interior(double f)
{
    return f > 1e-6 && f < 1.0 - 1e-6;
}

} // namespace

const QList<Layout>& all()
{
    static const QList<Layout> layouts = build();
    return layouts;
}

const Layout* find(const QString& id)
{
    for (const Layout& l : all())
        if (l.id == id)
            return &l;
    return nullptr;
}

QList<const Layout*> inGroup(Group group)
{
    QList<const Layout*> out;
    for (const Layout& l : all())
        if (l.group == group)
            out << &l;
    return out;
}

QString name(const Layout& layout)
{
    return QCoreApplication::translate("vek::SimpleSidebar", layout.name);
}

QString groupName(Group group)
{
    switch (group) {
    case Group::Photos: return QCoreApplication::translate("vek::SimpleSidebar", "Fotocollage und Raster");
    case Group::PhotoText: return QCoreApplication::translate("vek::SimpleSidebar", "Foto und Text");
    case Group::Text: return QCoreApplication::translate("vek::SimpleSidebar", "Text");
    case Group::ColorBlock: return QCoreApplication::translate("vek::SimpleSidebar", "Mit Farbfläche");
    case Group::Flyer: return QCoreApplication::translate("vek::SimpleSidebar", "Flyer");
    case Group::Poster: return QCoreApplication::translate("vek::SimpleSidebar", "Plakat");
    case Group::Invitation: return QCoreApplication::translate("vek::SimpleSidebar", "Einladung");
    case Group::Greeting: return QCoreApplication::translate("vek::SimpleSidebar", "Glückwunschkarte");
    case Group::BusinessCard: return QCoreApplication::translate("vek::SimpleSidebar", "Visitenkarte");
    case Group::Letter: return QCoreApplication::translate("vek::SimpleSidebar", "Brief");
    case Group::Invoice: return QCoreApplication::translate("vek::SimpleSidebar", "Rechnung und Offerte");
    case Group::Menu: return QCoreApplication::translate("vek::SimpleSidebar", "Menükarte");
    case Group::Social: return QCoreApplication::translate("vek::SimpleSidebar", "Social Media");
    case Group::Presentation: return QCoreApplication::translate("vek::SimpleSidebar", "Präsentation");
    }
    return {};
}

QString groupKey(Group group)
{
    static const char* const keys[] = {"photos", "phototext", "text",   "color", "flyer",  "poster", "invitation",
                                       "greeting", "card",   "letter", "invoice", "menu", "social", "presentation"};
    static_assert(std::size(keys) == GroupCount);
    return QString::fromLatin1(keys[int(group)]);
}

int photoCount(const Layout& layout)
{
    return int(std::count_if(layout.fields.begin(), layout.fields.end(), [](const Field& f) { return f.isPhoto(); }));
}

bool isBorderless(const Layout& layout)
{
    return std::any_of(layout.fields.begin(), layout.fields.end(), [](const Field& f) { return f.isPhoto() && f.bleed != Qt::Edges(); });
}

int orientation(const QSizeF& page)
{
    const double ratio = page.height() / std::max(0.001, page.width());
    return ratio > 1.08 ? FitPortrait : ratio < 0.93 ? FitLandscape : FitSquare;
}

bool suits(const Layout& layout, const QSizeF& page)
{
    return (layout.fits & orientation(page)) != 0;
}

QString formatHint(const Layout& layout)
{
    return layout.format ? QCoreApplication::translate("vek::SimpleSidebar", layout.format) : QString();
}

bool qrBillFits(const QSizeF& page)
{
    return page.width() >= QrBillWidth - 0.01 && page.height() - QrBillHeight >= page.height() * 0.55;
}

QList<Placed> place(const Layout& layout, const QSizeF& page, const QRectF& satz, double bleed, double gap)
{
    QList<Placed> out;
    const double half = gap / 2.0;
    // QR-Rechnung: der Satzspiegel der übrigen Felder endet einen Abstand über dem Zahlteil
    const bool bill = std::any_of(layout.fields.begin(), layout.fields.end(), [](const Field& f) { return f.kind == Kind::QrBill; }) && qrBillFits(page);
    QRectF margins = satz;
    if (bill)
        margins.setBottom(std::min(margins.bottom(), page.height() - QrBillHeight - gap));
    // Feste Lage (Adressfeld des Fenstercouverts) nur auf einer Seite in Briefgrösse
    const bool letterPage = page.width() >= 200.0 && page.height() >= 270.0;
    for (const Field& f : layout.fields) {
        if (f.kind == Kind::QrBill) {
            if (!bill)
                continue; // Seite zu klein: ohne Zahlteil
            Placed p;
            p.field = f;
            p.rect = QRectF((page.width() - QrBillWidth) / 2.0, page.height() - QrBillHeight, QrBillWidth, QrBillHeight);
            p.outline = QPolygonF(p.rect);
            out << p;
            continue;
        }
        if (!f.mm.isEmpty() && letterPage) {
            Placed p;
            p.field = f;
            p.rect = f.mm;
            p.rect.setRight(std::min(p.rect.right(), margins.right()));
            p.rect.setBottom(std::min(p.rect.bottom(), margins.bottom()));
            p.outline = QPolygonF(p.rect);
            out << p;
            continue;
        }
        // Kanten: Satzspiegel bzw. Anschnitt. Innere Kanten so, dass n gleiche Anteile n gleich grosse Felder mit je einem
        // Abstand dazwischen ergeben (17.12.: Raster 3 × 3, 4 × 4): Anteil f einer Breite W liegt bei f · (W + Abstand),
        // eine rechte bzw. untere Kante einen Abstand davor; tight-Kanten in der Mitte dazwischen
        auto x = [&](double frac) { return margins.left() + frac * margins.width(); };
        auto y = [&](double frac) { return margins.top() + frac * margins.height(); };
        auto edge = [&](double frac, double origin, double size, bool lead, bool tight, double outer) {
            if (!interior(frac))
                return outer;
            const double at = origin + frac * (size + gap);
            return tight ? at - half : lead ? at : at - gap;
        };
        double left = f.bleed.testFlag(Qt::LeftEdge) ? -bleed
                                                     : edge(f.frac.left(), margins.left(), margins.width(), true, f.tight.testFlag(Qt::LeftEdge), x(f.frac.left()));
        double right = f.bleed.testFlag(Qt::RightEdge)
                           ? page.width() + bleed
                           : edge(f.frac.right(), margins.left(), margins.width(), false, f.tight.testFlag(Qt::RightEdge), x(f.frac.right()));
        double top = f.bleed.testFlag(Qt::TopEdge) ? -bleed
                                                   : edge(f.frac.top(), margins.top(), margins.height(), true, f.tight.testFlag(Qt::TopEdge), y(f.frac.top()));
        double bottom = f.bleed.testFlag(Qt::BottomEdge)
                            ? page.height() + bleed
                            : edge(f.frac.bottom(), margins.top(), margins.height(), false, f.tight.testFlag(Qt::BottomEdge), y(f.frac.bottom()));
        QRectF r(QPointF(left, top), QPointF(right, bottom));
        if (f.kind == Kind::Rule) {
            // Linie: genau an der Oberkante des Felds, dünn nach der Seitengrösse (A4 knapp 0,5 mm)
            const double thick = std::clamp(std::min(page.width(), page.height()) * 0.0022, 0.25, 2.5);
            r = QRectF(left, y(f.frac.top()), right - left, thick);
        }
        if (f.inset > 0) {
            const double in = std::min({f.inset * gap, r.width() / 4.0, r.height() / 4.0});
            r.adjust(in, in, -in, -in);
        }
        Placed p;
        p.field = f;
        if (f.kind == Kind::PhotoCircle) {
            const double side = std::min(r.width(), r.height());
            r = QRectF(r.center().x() - side / 2.0, r.center().y() - side / 2.0, side, side);
        } else if (f.kind == Kind::Polaroid) {
            // Grösste Karte (Breite × Höhe = 1 × PolaroidRatio), die gedreht ins Feld passt
            const double a = std::abs(f.angle) * std::numbers::pi / 180.0, c = std::cos(a), s = std::sin(a);
            const double w = std::min(r.width() / (c + PolaroidRatio * s), r.height() / (s + PolaroidRatio * c));
            const QPointF mid = r.center();
            r = QRectF(mid.x() - w / 2.0, mid.y() - w * PolaroidRatio / 2.0, w, w * PolaroidRatio);
        }
        p.rect = r;
        QPolygonF outline(r);
        if (f.kind == Kind::Polaroid && f.angle != 0.0) {
            // Gegen den Uhrzeigersinn auf der Seite (y nach unten): negativer Winkel für QTransform
            const QPointF c = r.center();
            outline = (QTransform::fromTranslate(-c.x(), -c.y()) * QTransform().rotate(-f.angle) * QTransform::fromTranslate(c.x(), c.y())).map(outline);
        }
        p.outline = outline;
        out << p;
    }
    return out;
}

} // namespace vek::basiclayout
