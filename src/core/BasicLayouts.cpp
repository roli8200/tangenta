// Grundlayouts einer Seite (ROKA 15.12.2026): Katalog und Geometrie
#include "BasicLayouts.h"

#include <QCoreApplication>
#include <QTransform>

#include <algorithm>
#include <cmath>
#include <numbers>

namespace vek::basiclayout {

namespace {

constexpr Qt::Edges L = Qt::LeftEdge;
constexpr Qt::Edges T = Qt::TopEdge;
constexpr Qt::Edges R = Qt::RightEdge;
constexpr Qt::Edges B = Qt::BottomEdge;
constexpr Qt::Edges All = Qt::LeftEdge | Qt::TopEdge | Qt::RightEdge | Qt::BottomEdge;
constexpr double Third = 1.0 / 3.0;

Field photo(double x, double y, double w, double h, Qt::Edges bleed = {}, Qt::Edges tight = {})
{
    Field f;
    f.kind = Kind::Photo;
    f.frac = QRectF(x, y, w, h);
    f.bleed = bleed;
    f.tight = tight;
    return f;
}

Field circle(double x, double y, double w, double h)
{
    Field f = photo(x, y, w, h);
    f.kind = Kind::PhotoCircle;
    return f;
}

Field polaroid(double x, double y, double w, double h, double angle)
{
    Field f = photo(x, y, w, h);
    f.kind = Kind::Polaroid;
    f.angle = angle;
    return f;
}

Field block(double x, double y, double w, double h, Qt::Edges bleed, int tone = 0, Qt::Edges tight = {})
{
    Field f;
    f.kind = Kind::Block;
    f.frac = QRectF(x, y, w, h);
    f.bleed = bleed;
    f.tight = tight;
    f.tone = tone;
    return f;
}

// Text: align 0 links, 1 Mitte; light = hell auf einer Farbfläche; inset in Abständen
Field text(Kind kind, double x, double y, double w, double h, int align = 0, bool light = false, double inset = 0.0, int columns = 1)
{
    Field f;
    f.kind = kind;
    f.frac = QRectF(x, y, w, h);
    f.align = align;
    f.tone = light ? 1 : 0;
    f.inset = inset;
    f.columns = columns;
    return f;
}

QList<Layout> build()
{
    QList<Layout> out;
    auto add = [&out](const char* id, Group group, const char* name, const char* keywords, QList<Field> fields) {
        Layout l;
        l.id = QString::fromLatin1(id);
        l.group = group;
        l.name = name;
        l.keywords = keywords;
        l.fields = std::move(fields);
        out << l;
    };

    // --- Nur Fotos -----------------------------------------------------------------------------------------------------
    const Group P = Group::Photos;
    add("photos-3l", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gross links, zwei rechts"), "three photos one big left two right collage",
        {photo(0, 0, 0.5, 1), photo(0.5, 0, 0.5, 0.5), photo(0.5, 0.5, 0.5, 0.5)});
    add("photos-2h", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zwei nebeneinander"), "two photos side by side collage",
        {photo(0, 0, 0.5, 1), photo(0.5, 0, 0.5, 1)});
    add("photos-4", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Vier im Raster"), "four photos grid square collage",
        {photo(0, 0, 0.5, 0.5), photo(0.5, 0, 0.5, 0.5), photo(0, 0.5, 0.5, 0.5), photo(0.5, 0.5, 0.5, 0.5)});
    add("photos-1", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Ein Foto"), "one single photo picture", {photo(0, 0, 1, 1)});
    add("photos-1-full", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Ein Foto randlos"), "one photo full page borderless bleed",
        {photo(0, 0, 1, 1, All)});
    add("photos-2v", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zwei übereinander"), "two photos stacked collage",
        {photo(0, 0, 1, 0.5), photo(0, 0.5, 1, 0.5)});
    add("photos-2-full", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zwei randlos"), "two photos borderless bleed full page",
        {photo(0, 0, 1, 0.5, L | T | R), photo(0, 0.5, 1, 0.5, L | R | B)});
    add("photos-3l-full", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gross links, zwei rechts, randlos"),
        "three photos big left borderless bleed collage",
        {photo(0, 0, 0.5, 1, L | T | B), photo(0.5, 0, 0.5, 0.5, T | R), photo(0.5, 0.5, 0.5, 0.5, R | B)});
    add("photos-3t", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gross oben, zwei unten"), "three photos big top two below collage",
        {photo(0, 0, 1, 0.6), photo(0, 0.6, 0.5, 0.4), photo(0.5, 0.6, 0.5, 0.4)});
    add("photos-3c", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Drei Spalten"), "three photos columns collage",
        {photo(0, 0, Third, 1), photo(Third, 0, Third, 1), photo(2 * Third, 0, Third, 1)});
    add("photos-4l", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gross links, drei rechts"), "four photos big left three right collage",
        {photo(0, 0, 0.62, 1), photo(0.62, 0, 0.38, Third), photo(0.62, Third, 0.38, Third), photo(0.62, 2 * Third, 0.38, Third)});
    add("photos-4-full", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Vier randlos"), "four photos grid borderless bleed collage",
        {photo(0, 0, 0.5, 0.5, L | T), photo(0.5, 0, 0.5, 0.5, T | R), photo(0, 0.5, 0.5, 0.5, L | B), photo(0.5, 0.5, 0.5, 0.5, R | B)});
    add("photos-5", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fünf Fotos"), "five photos collage",
        {photo(0, 0, 0.5, 0.5), photo(0.5, 0, 0.5, 0.5), photo(0, 0.5, Third, 0.5), photo(Third, 0.5, Third, 0.5),
         photo(2 * Third, 0.5, Third, 0.5)});
    add("photos-6", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Sechs Fotos"), "six photos grid collage",
        {photo(0, 0, 0.5, Third), photo(0.5, 0, 0.5, Third), photo(0, Third, 0.5, Third), photo(0.5, Third, 0.5, Third),
         photo(0, 2 * Third, 0.5, Third), photo(0.5, 2 * Third, 0.5, Third)});
    add("photos-polaroids", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Drei Polaroids"), "three polaroid instant photos scattered holiday",
        {polaroid(0.0, 0.0, 0.62, 0.5, 5), polaroid(0.38, 0.25, 0.62, 0.5, -6), polaroid(0.02, 0.5, 0.62, 0.5, -2)});

    // --- Foto und Text ----------------------------------------------------------------------------------------------------
    const Group PT = Group::PhotoText;
    add("pt-top", PT, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Foto oben, Text unten"), "photo top text below title",
        {photo(0, 0, 1, 0.6), text(Kind::Title, 0, 0.63, 1, 0.11), text(Kind::Body, 0, 0.75, 1, 0.25)});
    add("pt-left", PT, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Foto links, Text rechts"), "photo left half text right",
        {photo(0, 0, 0.5, 1), text(Kind::Title, 0.55, 0.22, 0.45, 0.14), text(Kind::Subtitle, 0.55, 0.36, 0.45, 0.07),
         text(Kind::Body, 0.55, 0.45, 0.45, 0.4)});
    add("pt-cover", PT, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Ganzseitiges Foto mit Titelfeld"), "full page photo cover title box borderless",
        {photo(0, 0, 1, 1, All), block(0, 0.66, 0.74, 0.3, {}), text(Kind::Title, 0, 0.66, 0.74, 0.19, 0, true, 1.0),
         text(Kind::Subtitle, 0, 0.84, 0.74, 0.12, 0, true, 1.0)});
    add("pt-top-full", PT, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Foto randlos oben, Text unten"), "photo top borderless bleed text below",
        {photo(0, 0, 1, 0.58, L | T | R), text(Kind::Title, 0, 0.63, 1, 0.11), text(Kind::Body, 0, 0.75, 1, 0.25)});
    add("pt-left-full", PT, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Foto randlos links, Text rechts"), "photo left borderless bleed text right",
        {photo(0, 0, 0.5, 1, L | T | B), text(Kind::Title, 0.55, 0.22, 0.45, 0.14), text(Kind::Subtitle, 0.55, 0.36, 0.45, 0.07),
         text(Kind::Body, 0.55, 0.45, 0.45, 0.4)});
    add("pt-caption", PT, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Foto mit Bildunterschrift"), "photo caption strip label",
        {photo(0, 0, 1, 0.85, {}, B), block(0, 0.85, 1, 0.15, {}, 2, T), text(Kind::Caption, 0, 0.85, 1, 0.15, 0, false, 0.9)});
    add("pt-two-title", PT, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zwei Fotos und Titel"), "two photos title heading",
        {text(Kind::Title, 0, 0, 1, 0.12, 1), text(Kind::Subtitle, 0, 0.12, 1, 0.06, 1), photo(0, 0.22, 0.5, 0.78), photo(0.5, 0.22, 0.5, 0.78)});
    add("pt-title-photo", PT, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Titel, Foto und Text"), "title photo text article",
        {text(Kind::Title, 0, 0, 1, 0.11), photo(0, 0.15, 1, 0.55), text(Kind::Body, 0, 0.74, 1, 0.26)});
    add("pt-three", PT, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Drei Fotos mit Text"), "three photos columns text teaser",
        {text(Kind::Title, 0, 0, 1, 0.1), photo(0, 0.14, Third, 0.36), photo(Third, 0.14, Third, 0.36), photo(2 * Third, 0.14, Third, 0.36),
         text(Kind::Subtitle, 0, 0.53, Third, 0.06), text(Kind::Subtitle, Third, 0.53, Third, 0.06),
         text(Kind::Subtitle, 2 * Third, 0.53, Third, 0.06), text(Kind::Body, 0, 0.6, Third, 0.4),
         text(Kind::Body, Third, 0.6, Third, 0.4), text(Kind::Body, 2 * Third, 0.6, Third, 0.4)});
    add("pt-circle", PT, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Rundes Foto mit Text"), "round circle photo portrait text centered",
        {circle(0.2, 0, 0.6, 0.5), text(Kind::Title, 0, 0.55, 1, 0.11, 1), text(Kind::Subtitle, 0, 0.66, 1, 0.06, 1),
         text(Kind::Body, 0.1, 0.75, 0.8, 0.25, 1)});
    add("pt-magazine", PT, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Magazinseite"), "magazine article photo title two columns",
        {photo(0, 0, 1, 0.48, L | T | R), text(Kind::Title, 0, 0.53, 1, 0.1), text(Kind::Subtitle, 0, 0.63, 1, 0.06),
         text(Kind::Body, 0, 0.71, 1, 0.29, 0, false, 0.0, 2)});

    // --- Text ----------------------------------------------------------------------------------------------------------
    const Group X = Group::Text;
    add("text-title", X, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Titel und Untertitel"), "title subtitle heading centered cover",
        {text(Kind::Title, 0, 0.36, 1, 0.16, 1), text(Kind::Subtitle, 0, 0.53, 1, 0.08, 1)});
    add("text-title-body", X, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Titel und Text"), "title subtitle text paragraph",
        {text(Kind::Title, 0, 0, 1, 0.12), text(Kind::Subtitle, 0, 0.12, 1, 0.07), text(Kind::Body, 0, 0.22, 1, 0.78)});
    add("text-2col", X, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Titel und zwei Spalten"), "title two columns text",
        {text(Kind::Title, 0, 0, 1, 0.12), text(Kind::Body, 0, 0.16, 1, 0.84, 0, false, 0.0, 2)});
    add("text-3col", X, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Titel und drei Spalten"), "title three columns text",
        {text(Kind::Title, 0, 0, 1, 0.12), text(Kind::Body, 0, 0.16, 1, 0.84, 0, false, 0.0, 3)});
    add("text-quote", X, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zitat"), "quote quotation citation",
        {text(Kind::Quote, 0.06, 0.3, 0.88, 0.3, 1), text(Kind::Caption, 0.06, 0.62, 0.88, 0.06, 1)});
    add("text-list", X, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Liste"), "list bullets points title",
        {text(Kind::Title, 0, 0, 1, 0.12), text(Kind::List, 0, 0.16, 1, 0.84)});
    add("text-agenda", X, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Programm"), "agenda programme schedule times event",
        {text(Kind::Title, 0, 0, 1, 0.12), text(Kind::Subtitle, 0, 0.12, 1, 0.06), text(Kind::Agenda, 0, 0.22, 1, 0.78)});

    // --- Mit Farbfläche -------------------------------------------------------------------------------------------------
    const Group C = Group::ColorBlock;
    add("color-top", C, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Farbband oben"), "colour band top title photo text",
        {block(0, 0, 1, 0.3, L | T | R), text(Kind::Title, 0, 0.06, 1, 0.14, 0, true), text(Kind::Subtitle, 0, 0.2, 1, 0.07, 0, true),
         photo(0, 0.35, 1, 0.42), text(Kind::Body, 0, 0.8, 1, 0.2)});
    add("color-bottom", C, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Foto und Farbband unten"), "photo colour band bottom title",
        {photo(0, 0, 1, 0.66, L | T | R, B), block(0, 0.66, 1, 0.34, L | R | B, 0, T), text(Kind::Title, 0, 0.71, 1, 0.12, 0, true),
         text(Kind::Body, 0, 0.84, 1, 0.16, 0, true)});
    add("color-split", C, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Halb Foto, halb Farbe"), "half photo half colour split title",
        {photo(0, 0, 0.5, 1, L | T | B, R), block(0.5, 0, 0.5, 1, T | R | B, 0, L), text(Kind::Title, 0.5, 0.3, 0.5, 0.15, 0, true, 1.0),
         text(Kind::Body, 0.5, 0.46, 0.5, 0.3, 0, true, 1.0)});
    add("color-left", C, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Farbfläche links"), "colour block left photo right sidebar",
        {block(0, 0, 0.42, 1, L | T | B, 0, R), photo(0.42, 0, 0.58, 1, T | R | B, L), text(Kind::Title, 0, 0.12, 0.42, 0.16, 0, true, 0.6),
         text(Kind::Body, 0, 0.3, 0.42, 0.45, 0, true, 0.6)});
    add("color-card", C, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Einladungskarte"), "invitation card round photo pale background",
        {block(0, 0, 1, 1, All, 2), circle(0.25, 0.06, 0.5, 0.4), text(Kind::Title, 0, 0.5, 1, 0.12, 1), text(Kind::Subtitle, 0, 0.62, 1, 0.06, 1),
         text(Kind::Body, 0.12, 0.71, 0.76, 0.23, 1)});
    add("color-frame", C, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Foto auf Farbfläche"), "photo on colour background title",
        {block(0, 0, 1, 1, All), photo(0.06, 0.06, 0.88, 0.6), text(Kind::Title, 0, 0.72, 1, 0.12, 1, true),
         text(Kind::Subtitle, 0, 0.84, 1, 0.07, 1, true)});
    add("color-quote", C, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zitat zwischen Fotos"), "quote colour band between two photos",
        {photo(0, 0, 1, 0.3, L | T | R, B), block(0, 0.3, 1, 0.4, L | R, 0, T | B), text(Kind::Quote, 0.06, 0.35, 0.88, 0.22, 1, true),
         text(Kind::Caption, 0.06, 0.58, 0.88, 0.07, 1, true), photo(0, 0.7, 1, 0.3, L | R | B, T)});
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
    case Group::Photos: return QCoreApplication::translate("vek::SimpleSidebar", "Nur Fotos");
    case Group::PhotoText: return QCoreApplication::translate("vek::SimpleSidebar", "Foto und Text");
    case Group::Text: return QCoreApplication::translate("vek::SimpleSidebar", "Text");
    case Group::ColorBlock: return QCoreApplication::translate("vek::SimpleSidebar", "Mit Farbfläche");
    }
    return {};
}

QString groupKey(Group group)
{
    static const char* const keys[] = {"photos", "phototext", "text", "color"};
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

QList<Placed> place(const Layout& layout, const QSizeF& page, const QRectF& margins, double bleed, double gap)
{
    QList<Placed> out;
    const double half = gap / 2.0;
    for (const Field& f : layout.fields) {
        // Kanten: Satzspiegel bzw. Anschnitt; innere Kanten um den halben Abstand eingerückt
        auto x = [&](double frac) { return margins.left() + frac * margins.width(); };
        auto y = [&](double frac) { return margins.top() + frac * margins.height(); };
        double left = f.bleed.testFlag(Qt::LeftEdge) ? -bleed : x(f.frac.left());
        double right = f.bleed.testFlag(Qt::RightEdge) ? page.width() + bleed : x(f.frac.right());
        double top = f.bleed.testFlag(Qt::TopEdge) ? -bleed : y(f.frac.top());
        double bottom = f.bleed.testFlag(Qt::BottomEdge) ? page.height() + bleed : y(f.frac.bottom());
        if (!f.bleed.testFlag(Qt::LeftEdge) && !f.tight.testFlag(Qt::LeftEdge) && interior(f.frac.left()))
            left += half;
        if (!f.bleed.testFlag(Qt::RightEdge) && !f.tight.testFlag(Qt::RightEdge) && interior(f.frac.right()))
            right -= half;
        if (!f.bleed.testFlag(Qt::TopEdge) && !f.tight.testFlag(Qt::TopEdge) && interior(f.frac.top()))
            top += half;
        if (!f.bleed.testFlag(Qt::BottomEdge) && !f.tight.testFlag(Qt::BottomEdge) && interior(f.frac.bottom()))
            bottom -= half;
        QRectF r(QPointF(left, top), QPointF(right, bottom));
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
