// Grundlayouts einer Seite (ROKA 15.12.2026): Katalog und Geometrie
#include "BasicLayouts.h"

#include <QCoreApplication>
#include <QTransform>

#include <algorithm>
#include <cmath>
#include <iterator>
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

// Text mit eigenem Mustertext (Titel, Untertitel, Zitat …)
Field said(Kind kind, double x, double y, double w, double h, const char* sample, int align = 0, bool light = false, double inset = 0.0)
{
    Field f = text(kind, x, y, w, h, align, light, inset);
    f.text = sample;
    return f;
}

// Kleiner Text in Zeilen (Kontakt, Datum, Fusszeile); strong = erste Zeile fett
Field info(double x, double y, double w, double h, const char* sample, const char* label, int align = 0, bool light = false, bool strong = false)
{
    Field f = said(Kind::Info, x, y, w, h, sample, align, light);
    f.label = label;
    f.strong = strong;
    return f;
}

// Dünne Linie oben im Feld (Farbe wie eine Fläche: 0 Haupt, 1 Zweit, 2 zart, 3 dunkel, 4 hell)
Field rule(double x, double y, double w, int tone = 0)
{
    Field f;
    f.kind = Kind::Rule;
    f.frac = QRectF(x, y, w, 0.01);
    f.tone = tone;
    return f;
}

// Adressfeld rechts für Fenstercouverts C5/C6 nach SN 010130 (ab 118 mm von links, ab 50 mm von oben); frac auf
// kleineren oder quer liegenden Seiten
Field address(double x, double y, double w, double h, double topMm = 50.0)
{
    Field f = text(Kind::Address, x, y, w, h);
    f.mm = QRectF(118.0, topMm, 80.0, 36.0);
    return f;
}

Field menu(double x, double y, double w, double h, const char* sample, bool light = false, const char* label = nullptr)
{
    Field f = said(Kind::Menu, x, y, w, h, sample, 0, light);
    f.label = label;
    return f;
}

Field qrBill()
{
    Field f;
    f.kind = Kind::QrBill;
    f.frac = QRectF(0, 1, 1, 0);
    return f;
}

// Raster aus cols × rows Fotos, randlos: die äusseren Kanten im Anschnitt
QList<Field> grid(int cols, int rows, bool full = false)
{
    QList<Field> out;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c) {
            Qt::Edges bleed;
            if (full) {
                if (c == 0)
                    bleed |= Qt::LeftEdge;
                if (c == cols - 1)
                    bleed |= Qt::RightEdge;
                if (r == 0)
                    bleed |= Qt::TopEdge;
                if (r == rows - 1)
                    bleed |= Qt::BottomEdge;
            }
            out << photo(double(c) / cols, double(r) / rows, 1.0 / cols, 1.0 / rows, bleed);
        }
    return out;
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
    // Layout für einen Anlass: gedacht für diese Formate, Grundschrift × scale
    auto occasion = [&out, &add](const char* id, Group group, const char* name, const char* keywords, QList<Field> fields, int fits,
                                 const char* format, double scale = 1.0) {
        add(id, group, name, keywords, std::move(fields));
        out.last().fits = fits;
        out.last().format = format;
        out.last().textScale = scale;
    };

    // --- Fotocollage und Raster (früher «Nur Fotos») -----------------------------------------------------------------------------------------------------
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
    // Raster und Collagen (ROKA 17.12.2026)
    add("photos-3r", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gross rechts, zwei links"), "three photos one big right two left collage",
        {photo(0, 0, 0.5, 0.5), photo(0, 0.5, 0.5, 0.5), photo(0.5, 0, 0.5, 1)});
    add("photos-strip", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gross oben, Streifen unten"), "five photos big top strip film row collage",
        {photo(0, 0, 1, 0.7), photo(0, 0.7, 0.25, 0.3), photo(0.25, 0.7, 0.25, 0.3), photo(0.5, 0.7, 0.25, 0.3), photo(0.75, 0.7, 0.25, 0.3)});
    add("photos-frame6", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gross mit kleinen ringsum"), "six photos big corner small around mosaic collage",
        {photo(0, 0, 2 * Third, 2 * Third), photo(2 * Third, 0, Third, Third), photo(2 * Third, Third, Third, Third), photo(0, 2 * Third, Third, Third),
         photo(Third, 2 * Third, Third, Third), photo(2 * Third, 2 * Third, Third, Third)});
    add("photos-mosaic", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Mosaik"), "seven photos mosaic mixed sizes collage",
        {photo(0, 0, 0.6, 0.45), photo(0.6, 0, 0.4, 0.25), photo(0.6, 0.25, 0.4, 0.2), photo(0, 0.45, 0.35, 0.3), photo(0.35, 0.45, 0.65, 0.3),
         photo(0, 0.75, 0.5, 0.25), photo(0.5, 0.75, 0.5, 0.25)});
    add("photos-6c", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Sechs in drei Spalten"), "six photos grid three columns two rows collage",
        grid(3, 2));
    add("photos-8", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Acht im Raster"), "eight photos grid collage", grid(2, 4));
    add("photos-9", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Neun im Raster"), "nine photos grid three by three collage", grid(3, 3));
    add("photos-9-full", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Neun randlos"), "nine photos grid borderless bleed collage", grid(3, 3, true));
    add("photos-12", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zwölf im Raster"), "twelve photos small grid contact sheet collage", grid(3, 4));
    add("photos-16", P, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Sechzehn im Raster"), "sixteen photos small grid contact sheet collage", grid(4, 4));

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

    // --- Nach Anlass (ROKA 17.12.2026) --------------------------------------------------------------------------------
    // Wiederkehrende Mustertexte
    const char* const sender = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Firmenname\nStrasse und Nr.\nPLZ Ort");
    const char* const contact = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Telefon 000 000 00 00\nname@beispiel.ch\nwww.beispiel.ch");
    const char* const cardContact = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "+41 00 000 00 00\nname@beispiel.ch\nwww.beispiel.ch");
    const char* const bank = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Bank: Name der Bank · IBAN CH00 0000 0000 0000 0000 0 · MWST-Nr. CHE-000.000.000");
    const char* const dateLine = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Ort, Datum");
    const char* const person = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Vorname Name");
    const char* const role = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Funktion");
    const char* const lSender = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Absender");
    const char* const lContact = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kontakt");
    const char* const lDate = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Datum");
    const char* const lFooter = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fusszeile");
    const char* const lWhen = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Datum und Ort");
    const char* const lReply = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Antwort");
    const char* const lGreeting = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gruss");
    const char* const lNote = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Hinweis");
    const char* const prices = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Alle Preise in CHF inkl. MWST");
    constexpr int Portrait = FitPortrait, Landscape = FitLandscape, Square = FitSquare;

    // Flyer: hoch, A5 oder A4
    const Group F = Group::Flyer;
    const char* const flyerFormat = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Flyer A5 oder A4 hoch");
    occasion("flyer-hero", F, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Foto oben, Angebot unten"), "flyer photo top offer list contact",
             {photo(0, 0, 1, 0.5, L | T | R), said(Kind::Title, 0, 0.54, 1, 0.1, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Ihr Angebot")),
              said(Kind::Subtitle, 0, 0.64, 1, 0.05, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kurz und klar: was, wann und für wen")),
              text(Kind::List, 0, 0.72, 0.58, 0.2), info(0.62, 0.72, 0.38, 0.2, sender, lContact, 0, false, true), rule(0, 0.94, 1, 2),
              info(0, 0.955, 1, 0.045, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "www.beispiel.ch · Telefon 000 000 00 00"), lFooter, 1)},
             Portrait, flyerFormat);
    occasion("flyer-band", F, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Farbband mit Titel"), "flyer colour band title opening event photo",
             {block(0, 0, 1, 0.34, L | T | R), said(Kind::Subtitle, 0, 0.05, 1, 0.06, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Neu in der Stadt"), 0, true),
              said(Kind::Title, 0, 0.12, 1, 0.16, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Grosse Eröffnung"), 0, true), photo(0, 0.38, 1, 0.34),
              text(Kind::Body, 0, 0.76, 0.6, 0.24),
              info(0.64, 0.76, 0.36, 0.24, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Samstag, 12. Juni\n10 bis 17 Uhr\nStrasse und Nr.\nPLZ Ort"), lWhen, 0, false, true)},
             Portrait, flyerFormat);
    occasion("flyer-cover", F, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Foto ganzseitig mit Textkasten"), "flyer full page photo box concert event borderless",
             {photo(0, 0, 1, 1, All), block(0, 0.58, 0.8, 0.36, {}),
              said(Kind::Title, 0, 0.58, 0.8, 0.15, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Sommerkonzert"), 0, true, 1.0),
              said(Kind::Subtitle, 0, 0.72, 0.8, 0.08, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Freitag, 2. Juli · 19.30 Uhr"), 0, true, 1.0),
              info(0, 0.8, 0.8, 0.14, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Eintritt frei\nStadtpark, PLZ Ort"), lWhen, 0, true)},
             Portrait, flyerFormat);
    out.last().fields.last().inset = 1.0;
    occasion("flyer-offer", F, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Angebot mit rundem Foto"), "flyer offer sale round circle photo list price box",
             {said(Kind::Title, 0, 0, 1, 0.12, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Herbstaktion")),
              said(Kind::Subtitle, 0, 0.12, 1, 0.05, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Nur bis Ende Monat")), text(Kind::List, 0, 0.24, 0.44, 0.32),
              circle(0.46, 0.2, 0.54, 0.4), block(0, 0.63, 1, 0.2, {}, 2), text(Kind::Body, 0, 0.63, 1, 0.2, 0, false, 1.0), rule(0, 0.88, 1),
              info(0, 0.9, 1, 0.1, sender, lContact, 1, false, true)},
             Portrait, flyerFormat);
    occasion("flyer-grid", F, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Vier Fotos und Text"), "flyer four photos grid text two columns",
             {photo(0, 0, 0.5, 0.25), photo(0.5, 0, 0.5, 0.25), photo(0, 0.25, 0.5, 0.25), photo(0.5, 0.25, 0.5, 0.25),
              said(Kind::Title, 0, 0.54, 1, 0.1, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Unsere Arbeit")), text(Kind::Body, 0, 0.66, 1, 0.24, 0, false, 0.0, 2),
              rule(0, 0.92, 1, 2), info(0, 0.935, 1, 0.065, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Firmenname · Strasse und Nr. · PLZ Ort · www.beispiel.ch"), lContact, 1)},
             Portrait, flyerFormat);
    occasion("flyer-type", F, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Grosser Titel, Foto unten"), "flyer big title workshop course photo bottom borderless",
             {said(Kind::Subtitle, 0, 0, 1, 0.05, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kurs")),
              said(Kind::Title, 0, 0.06, 1, 0.18, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gestalten lernen")), text(Kind::Body, 0, 0.28, 0.62, 0.22),
              info(0.66, 0.28, 0.34, 0.22, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Jeden Dienstag\n18 bis 20 Uhr\nStrasse und Nr.\nPLZ Ort"), lWhen, 0, false, true),
              photo(0, 0.54, 1, 0.46, L | R | B)},
             Portrait, flyerFormat);

    // Plakat: hoch, A3 bis A1; grössere Schrift
    const Group PO = Group::Poster;
    const char* const posterFormat = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Plakat A3, A2 oder A1 hoch");
    occasion("poster-photo", PO, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Grosses Foto, Titel unten"), "poster big photo title event borderless",
             {photo(0, 0, 1, 0.68, L | T | R), said(Kind::Title, 0, 0.72, 1, 0.13, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Stadtfest")),
              said(Kind::Subtitle, 0, 0.85, 1, 0.05, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "12. bis 14. Juni · Altstadt")), rule(0, 0.92, 1),
              info(0, 0.94, 1, 0.06, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Eintritt frei · www.beispiel.ch"), lNote)},
             Portrait, posterFormat, 1.3);
    occasion("poster-type", PO, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Schriftplakat auf Farbe"), "poster typography lecture colour background title only",
             {block(0, 0, 1, 1, All), said(Kind::Subtitle, 0, 0.06, 1, 0.05, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Vortrag"), 0, true),
              said(Kind::Title, 0, 0.12, 1, 0.32, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Die Zukunft der Stadt"), 0, true), rule(0, 0.5, 0.3, 4),
              info(0, 0.53, 1, 0.15, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Donnerstag, 18. März, 19 Uhr\nAula, Strasse und Nr., PLZ Ort"), lWhen, 0, true, true),
              info(0, 0.9, 1, 0.1, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Eintritt frei · Anmeldung unter www.beispiel.ch"), lNote, 0, true)},
             Portrait, posterFormat, 1.3);
    occasion("poster-frame", PO, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Foto auf zartem Grund"), "poster exhibition photo pale background centered",
             {block(0, 0, 1, 1, All, 2), photo(0, 0, 1, 0.62), said(Kind::Title, 0, 0.66, 1, 0.13, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Ausstellung"), 1),
              said(Kind::Subtitle, 0, 0.79, 1, 0.05, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "1. bis 30. April"), 1),
              info(0, 0.88, 1, 0.12, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Galerie am Markt\nDienstag bis Sonntag, 10 bis 18 Uhr"), lWhen, 1, false, true)},
             Portrait, posterFormat, 1.3);
    occasion("poster-split", PO, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Farbe oben, Foto unten"), "poster colour top photo bottom cinema borderless",
             {block(0, 0, 1, 0.45, L | T | R, 0, B), said(Kind::Title, 0, 0.1, 1, 0.2, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kino im Park"), 0, true),
              said(Kind::Subtitle, 0, 0.3, 1, 0.07, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Jeden Freitag im August"), 0, true),
              photo(0, 0.45, 1, 0.55, L | R | B, T)},
             Portrait, posterFormat, 1.3);

    // Einladung: Karte A6, A5 oder quadratisch
    const Group I = Group::Invitation;
    const char* const cardFormat = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Karte A6, A5 oder quadratisch");
    const char* const when = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Samstag, 12. Juni\nab 18 Uhr\nStrasse und Nr., PLZ Ort");
    const char* const reply = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Um Antwort wird gebeten bis 1. Juni");
    occasion("inv-classic", I, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Klassisch zentriert"), "invitation classic centered party celebration",
             {said(Kind::Subtitle, 0, 0.1, 1, 0.06, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Einladung"), 1),
              said(Kind::Title, 0, 0.18, 1, 0.16, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Sommerfest"), 1), rule(0.4, 0.38, 0.2),
              info(0, 0.43, 1, 0.16, when, lWhen, 1, false, true), text(Kind::Body, 0.1, 0.62, 0.8, 0.2, 1), info(0, 0.88, 1, 0.08, reply, lReply, 1)},
             Portrait | Square, cardFormat);
    occasion("inv-photo", I, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Foto und Einladung"), "invitation photo top anniversary borderless",
             {photo(0, 0, 1, 0.48, L | T | R), said(Kind::Subtitle, 0, 0.52, 1, 0.05, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Wir laden Sie ein"), 1),
              said(Kind::Title, 0, 0.58, 1, 0.12, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Jubiläum"), 1), info(0, 0.72, 1, 0.15, when, lWhen, 1, false, true),
              rule(0.4, 0.89, 0.2), info(0, 0.91, 1, 0.09, reply, lReply, 1)},
             Portrait | Square, cardFormat);
    occasion("inv-dark", I, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Festlich dunkel"), "invitation festive dark gala evening elegant",
             {block(0, 0, 1, 1, All, 3), rule(0.35, 0.1, 0.3, 1), said(Kind::Subtitle, 0, 0.14, 1, 0.06, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Einladung zum"), 1, true),
              said(Kind::Title, 0, 0.22, 1, 0.16, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Galaabend"), 1, true), rule(0.35, 0.42, 0.3, 1),
              info(0, 0.48, 1, 0.18, when, lWhen, 1, true, true),
              info(0, 0.86, 1, 0.1, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Abendgarderobe · Antwort bis 1. Juni"), lReply, 1, true)},
             Portrait | Square, cardFormat);
    occasion("inv-program", I, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Einladung mit Programm"), "invitation programme agenda open day photo",
             {said(Kind::Subtitle, 0, 0, 1, 0.05, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Einladung")),
              said(Kind::Title, 0, 0.06, 1, 0.12, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Tag der offenen Tür")),
              info(0, 0.2, 1, 0.08, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Samstag, 5. September\nStrasse und Nr., PLZ Ort"), lWhen, 0, false, true), rule(0, 0.3, 1),
              text(Kind::Agenda, 0, 0.33, 1, 0.43), photo(0, 0.78, 1, 0.22, L | R | B)},
             Portrait, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "A5 oder A4 hoch"));
    occasion("inv-split", I, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Foto links, Einladung rechts"), "invitation photo left text right birthday landscape borderless",
             {photo(0, 0, 0.5, 1, L | T | B), said(Kind::Subtitle, 0.55, 0.16, 0.45, 0.07, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Einladung")),
              said(Kind::Title, 0.55, 0.24, 0.45, 0.16, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Geburtstagsfest")),
              info(0.55, 0.46, 0.45, 0.24, when, lWhen, 0, false, true), info(0.55, 0.84, 0.45, 0.12, reply, lReply)},
             Landscape | Square, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Karte A6 oder A5 quer"));

    // Glückwunschkarte
    const Group G = Group::Greeting;
    occasion("greet-photo", G, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Foto und Glückwunsch"), "greeting card birthday congratulations photo borderless",
             {photo(0, 0, 1, 0.64, L | T | R), said(Kind::Title, 0, 0.69, 1, 0.12, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Herzlichen Glückwunsch"), 1),
              said(Kind::Subtitle, 0, 0.82, 1, 0.06, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "zum Geburtstag"), 1),
              info(0, 0.91, 1, 0.07, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Alles Liebe, Vorname"), lGreeting, 1)},
             Portrait | Square, cardFormat);
    occasion("greet-round", G, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Rundes Foto auf zartem Grund"), "greeting card round circle photo pale background best wishes",
             {block(0, 0, 1, 1, All, 2), circle(0.22, 0.06, 0.56, 0.44), said(Kind::Title, 0, 0.56, 1, 0.12, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Alles Gute!"), 1),
              said(Kind::Subtitle, 0, 0.69, 1, 0.06, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Von Herzen zu deinem Tag"), 1), rule(0.42, 0.8, 0.16),
              info(0, 0.84, 1, 0.08, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Vorname"), lGreeting, 1)},
             Portrait | Square, cardFormat);
    occasion("greet-type", G, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Schrift zwischen zwei Linien"), "greeting card thank you typography lines text only",
             {rule(0.3, 0.28, 0.4, 1), said(Kind::Title, 0, 0.32, 1, 0.18, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Danke"), 1),
              said(Kind::Subtitle, 0, 0.51, 1, 0.07, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "für alles"), 1), rule(0.3, 0.62, 0.4, 1),
              info(0.1, 0.7, 0.8, 0.14, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Ein paar persönliche Worte\nund ein herzlicher Gruss"), lGreeting, 1)},
             Portrait | Square, cardFormat);
    occasion("greet-polaroids", G, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zwei Polaroids mit Gruss"), "greeting card christmas season polaroid photos",
             {block(0, 0, 1, 1, All, 2), polaroid(0.0, 0.02, 0.58, 0.54, 6), polaroid(0.42, 0.06, 0.58, 0.54, -5),
              said(Kind::Title, 0, 0.66, 1, 0.12, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Frohe Festtage"), 1),
              said(Kind::Subtitle, 0, 0.79, 1, 0.06, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "und ein gutes neues Jahr"), 1)},
             Portrait | Square, cardFormat);

    // Visitenkarte: 85 × 55 mm (quer), eine hoch
    const Group V = Group::BusinessCard;
    const char* const cardWide = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Visitenkarte 85 × 55 mm");
    const char* const company = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Firmenname");
    occasion("bc-classic", V, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Visitenkarte klassisch"), "business card classic name contact",
             {said(Kind::Title, 0, 0, 1, 0.2, person), said(Kind::Subtitle, 0, 0.2, 1, 0.12, role), rule(0, 0.42, 0.2),
              info(0, 0.5, 0.55, 0.5, cardContact, lContact), info(0.55, 0.5, 0.45, 0.5, sender, lSender, 2, false, true)},
             Landscape, cardWide, 1.3);
    occasion("bc-band", V, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Farbband links"), "business card colour band left company",
             {block(0, 0, 0.36, 1, L | T | B, 0, R), said(Kind::Title, 0, 0.4, 0.36, 0.18, company, 1, true, 0.5),
              said(Kind::Title, 0.42, 0.04, 0.58, 0.2, person), said(Kind::Subtitle, 0.42, 0.24, 0.58, 0.12, role), info(0.42, 0.5, 0.58, 0.5, cardContact, lContact)},
             Landscape, cardWide, 1.3);
    occasion("bc-photo", V, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Visitenkarte mit Foto"), "business card photo right portrait borderless",
             {said(Kind::Title, 0, 0.04, 0.6, 0.2, person), said(Kind::Subtitle, 0, 0.24, 0.6, 0.12, role), info(0, 0.5, 0.6, 0.5, cardContact, lContact),
              photo(0.64, 0, 0.36, 1, T | R | B)},
             Landscape, cardWide, 1.3);
    occasion("bc-color", V, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Farbig zentriert"), "business card colour centered",
             {block(0, 0, 1, 1, All), said(Kind::Title, 0, 0.16, 1, 0.22, person, 1, true), said(Kind::Subtitle, 0, 0.38, 1, 0.12, role, 1, true),
              rule(0.42, 0.56, 0.16, 4), info(0, 0.64, 1, 0.36, cardContact, lContact, 1, true)},
             Landscape, cardWide, 1.3);
    occasion("bc-portrait", V, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Hochformat mit rundem Foto"), "business card portrait upright round circle photo",
             {circle(0.2, 0, 0.6, 0.36), said(Kind::Title, 0, 0.42, 1, 0.1, person, 1), said(Kind::Subtitle, 0, 0.52, 1, 0.07, role, 1), rule(0.4, 0.63, 0.2),
              info(0, 0.68, 1, 0.32, cardContact, lContact, 1)},
             Portrait, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Visitenkarte 55 × 85 mm hoch"), 1.3);

    // Brief: A4 hoch, Adresse rechts im Fenster (SN 010130)
    const Group BR = Group::Letter;
    const char* const letterFormat = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "A4 hoch, Fenstercouvert C5/C6 rechts");
    occasion("letter-classic", BR, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Geschäftsbrief"), "letter business window envelope address right swiss",
             {info(0, 0, 0.5, 0.09, sender, lSender, 0, false, true), info(0.5, 0, 0.5, 0.09, contact, lContact, 2), rule(0, 0.1, 1), address(0.56, 0.14, 0.44, 0.13),
              info(0.56, 0.3, 0.44, 0.03, dateLine, lDate), text(Kind::Subject, 0, 0.36, 1, 0.035), text(Kind::Letter, 0, 0.41, 1, 0.5), rule(0, 0.94, 1, 2),
              info(0, 0.95, 1, 0.05, bank, lFooter, 1)},
             Portrait, letterFormat);
    occasion("letter-band", BR, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Briefpapier mit Farbband"), "letter letterhead colour band window envelope address right",
             {block(0, 0, 1, 0.075, L | T | R), said(Kind::Title, 0, 0, 0.5, 0.055, company, 0, true),
              info(0.5, 0, 0.5, 0.055, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Strasse und Nr. · PLZ Ort\nname@beispiel.ch · www.beispiel.ch"), lContact, 2, true),
              address(0.56, 0.14, 0.44, 0.13), info(0.56, 0.3, 0.44, 0.03, dateLine, lDate), text(Kind::Subject, 0, 0.36, 1, 0.035),
              text(Kind::Letter, 0, 0.41, 1, 0.52), info(0, 0.95, 1, 0.05, bank, lFooter, 1)},
             Portrait, letterFormat);
    occasion("letter-centered", BR, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Brief mit Kopf in der Mitte"), "letter centered letterhead contact person window envelope",
             {said(Kind::Title, 0, 0, 1, 0.05, company, 1), info(0, 0.055, 1, 0.03, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Strasse und Nr. · PLZ Ort · www.beispiel.ch"), lSender, 1),
              info(0, 0.14, 0.42, 0.13, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Ihr Kontakt\nVorname Name\nTelefon 000 000 00 00\nname@beispiel.ch"), lContact, 0, false, true),
              address(0.56, 0.14, 0.44, 0.13), info(0.56, 0.3, 0.44, 0.03, dateLine, lDate), text(Kind::Subject, 0, 0.36, 1, 0.035),
              text(Kind::Letter, 0, 0.41, 1, 0.55)},
             Portrait, letterFormat);

    // Rechnung und Offerte: wie der Brief, mit Positionen, Total und auf Wunsch dem Zahlteil der QR-Rechnung
    const Group R2 = Group::Invoice;
    occasion("invoice-qr", R2, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Rechnung mit QR-Rechnung"), "invoice bill qr payment slip swiss window envelope",
             {info(0, 0, 0.5, 0.14, sender, lSender, 0, false, true), info(0.5, 0, 0.5, 0.14, contact, lContact, 2), address(0.56, 0.2, 0.44, 0.19, 48.0),
              said(Kind::Subject, 0, 0.43, 0.56, 0.05, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Rechnung Nr. 0001")), info(0.56, 0.43, 0.44, 0.05, dateLine, lDate),
              rule(0, 0.5, 1), text(Kind::Table, 0, 0.51, 1, 0.29), rule(0, 0.81, 1),
              info(0, 0.82, 0.42, 0.14, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zahlbar innert 30 Tagen\nmit dem Zahlteil unten"), lNote),
              text(Kind::Totals, 0.45, 0.82, 0.55, 0.14), qrBill()},
             Portrait, letterFormat);
    occasion("invoice", R2, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Rechnung"), "invoice bill window envelope address right",
             {info(0, 0, 0.5, 0.09, sender, lSender, 0, false, true), info(0.5, 0, 0.5, 0.09, contact, lContact, 2), rule(0, 0.1, 1), address(0.56, 0.14, 0.44, 0.13),
              said(Kind::Subject, 0, 0.31, 0.56, 0.035, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Rechnung Nr. 0001")), info(0.56, 0.31, 0.44, 0.035, dateLine, lDate),
              info(0, 0.36, 1, 0.04, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kundennummer 0000 · Leistungszeitraum Januar"), lNote), rule(0, 0.42, 1),
              text(Kind::Table, 0, 0.43, 1, 0.3), rule(0, 0.74, 1),
              info(0, 0.75, 0.42, 0.1, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zahlbar innert 30 Tagen.\nBesten Dank für Ihren Auftrag."), lNote),
              text(Kind::Totals, 0.45, 0.75, 0.55, 0.1), rule(0, 0.94, 1, 2), info(0, 0.95, 1, 0.05, bank, lFooter, 1)},
             Portrait, letterFormat);
    occasion("offer", R2, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Offerte"), "offer quotation quote estimate window envelope",
             {info(0, 0, 0.5, 0.09, sender, lSender, 0, false, true), info(0.5, 0, 0.5, 0.09, contact, lContact, 2), rule(0, 0.1, 1), address(0.56, 0.14, 0.44, 0.13),
              said(Kind::Subject, 0, 0.31, 0.56, 0.035, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Offerte Nr. 0001")), info(0.56, 0.31, 0.44, 0.035, dateLine, lDate),
              info(0, 0.36, 1, 0.06, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Sehr geehrte Damen und Herren\nGerne unterbreiten wir Ihnen folgendes Angebot:"),
                   QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Einleitung")),
              rule(0, 0.43, 1), text(Kind::Table, 0, 0.44, 1, 0.28), rule(0, 0.73, 1),
              info(0, 0.74, 0.42, 0.1, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gültig bis 31. März\nLieferfrist nach Absprache"), lNote),
              text(Kind::Totals, 0.45, 0.74, 0.55, 0.1),
              info(0, 0.86, 0.5, 0.07, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Freundliche Grüsse\nVorname Name"), lGreeting), rule(0, 0.94, 1, 2),
              info(0, 0.95, 1, 0.05, bank, lFooter, 1)},
             Portrait, letterFormat);

    // Menükarte: hoch, A4, A5 oder DL
    const Group M = Group::Menu;
    const char* const menuFormat = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Menükarte A4, A5 oder DL hoch");
    const char* const lDrinks = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Getränke");
    const char* const starters = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Blattsalat\t12.50\tmit gerösteten Kernen und Hausdressing\nKürbissuppe\t11.00\tmit Ingwer und Kokosmilch");
    const char* const mains = QT_TRANSLATE_NOOP("vek::SimpleSidebar",
                                                "Gemüserisotto\t26.00\tmit Bergkäse und Kräutern\nZanderfilet\t34.00\tauf Linsen mit Zitronenbutter\n"
                                                "Rindsgeschnetzeltes\t38.00\tmit Rösti und Marktgemüse");
    const char* const desserts = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Schokoladenmousse\t12.00\tmit Beeren\nSorbet\t9.50\tzwei Kugeln nach Saison");
    occasion("menu-classic", M, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Speisekarte klassisch"), "menu card restaurant food dishes prices",
             {said(Kind::Subtitle, 0, 0, 1, 0.04, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Restaurant"), 1),
              said(Kind::Title, 0, 0.045, 1, 0.09, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Speisekarte"), 1), rule(0.4, 0.15, 0.2),
              said(Kind::Subtitle, 0, 0.18, 1, 0.04, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Vorspeisen")), menu(0, 0.225, 1, 0.16, starters),
              said(Kind::Subtitle, 0, 0.41, 1, 0.04, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Hauptgänge")), menu(0, 0.455, 1, 0.24, mains),
              said(Kind::Subtitle, 0, 0.72, 1, 0.04, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Desserts")), menu(0, 0.765, 1, 0.16, desserts),
              info(0, 0.95, 1, 0.05, prices, lNote, 1)},
             Portrait, menuFormat);
    occasion("menu-photo", M, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Tagesmenü mit Foto"), "menu lunch daily photo top dishes prices borderless",
             {photo(0, 0, 1, 0.3, L | T | R), said(Kind::Title, 0, 0.34, 1, 0.08, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Mittagsmenü"), 1),
              said(Kind::Subtitle, 0, 0.42, 1, 0.04, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Montag bis Freitag, 11.30 bis 14 Uhr"), 1), rule(0.4, 0.48, 0.2),
              menu(0, 0.51, 1, 0.4, mains), info(0, 0.94, 1, 0.06, prices, lNote, 1)},
             Portrait, menuFormat);
    occasion("menu-dark", M, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Abendkarte dunkel"), "menu evening dark elegant dishes prices",
             {block(0, 0, 1, 1, All, 3), said(Kind::Title, 0, 0.03, 1, 0.09, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Abendkarte"), 1, true), rule(0.4, 0.14, 0.2, 1),
              said(Kind::Subtitle, 0, 0.17, 1, 0.04, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Vorspeisen"), 0, true), menu(0, 0.215, 1, 0.18, starters, true),
              said(Kind::Subtitle, 0, 0.42, 1, 0.04, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Hauptgänge"), 0, true), menu(0, 0.465, 1, 0.26, mains, true),
              said(Kind::Subtitle, 0, 0.75, 1, 0.04, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Desserts"), 0, true), menu(0, 0.795, 1, 0.18, desserts, true)},
             Portrait, menuFormat);
    occasion("menu-drinks", M, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Getränkekarte zweispaltig"), "drinks menu beverages two columns prices",
             {said(Kind::Title, 0, 0, 1, 0.08, lDrinks, 1), rule(0.4, 0.1, 0.2),
              said(Kind::Subtitle, 0, 0.13, 0.5, 0.04, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Ohne Alkohol")),
              menu(0, 0.18, 0.5, 0.34, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Mineralwasser 5 dl\t5.50\nApfelschorle 3 dl\t4.80\nHausgemachter Eistee\t5.00\nOrangensaft\t5.20"), false, lDrinks),
              said(Kind::Subtitle, 0.5, 0.13, 0.5, 0.04, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kaffee und Tee")),
              menu(0.5, 0.18, 0.5, 0.34, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Espresso\t4.20\nCappuccino\t5.20\nTee nach Wahl\t4.50\nHeisse Schokolade\t5.50"), false, lDrinks),
              said(Kind::Subtitle, 0, 0.55, 0.5, 0.04, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Wein")),
              menu(0, 0.6, 0.5, 0.33, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Weisswein 1 dl\t7.00\nRotwein 1 dl\t7.50\nRosé 1 dl\t7.00"), false, lDrinks),
              said(Kind::Subtitle, 0.5, 0.55, 0.5, 0.04, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Bier")),
              menu(0.5, 0.6, 0.5, 0.33, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Lager 3 dl\t5.00\nWeizen 5 dl\t7.50\nAlkoholfrei 3 dl\t5.00"), false, lDrinks),
              info(0, 0.95, 1, 0.05, prices, lNote, 1)},
             Portrait, menuFormat);

    // Social Media: Beitrag quadratisch, Story hoch; grössere Schrift
    const Group S = Group::Social;
    const char* const postFormat = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Beitrag 1:1, z.B. 1080 × 1080 px");
    occasion("social-quote", S, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zitat auf Farbe"), "social media post quote colour square",
             {block(0, 0, 1, 1, All), text(Kind::Quote, 0.06, 0.2, 0.88, 0.42, 1, true), text(Kind::Caption, 0.06, 0.66, 0.88, 0.08, 1, true)},
             Square, postFormat, 1.4);
    occasion("social-photo", S, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Foto mit Titelband"), "social media post photo title band borderless square",
             {photo(0, 0, 1, 0.72, L | T | R, B), block(0, 0.72, 1, 0.28, L | R | B, 0, T),
              said(Kind::Title, 0, 0.76, 1, 0.13, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Neu im Sortiment"), 0, true),
              info(0, 0.9, 1, 0.1, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Mehr unter www.beispiel.ch"), lNote, 0, true)},
             Square, postFormat, 1.4);
    occasion("social-announce", S, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Ankündigung"), "social media post announcement save the date market square",
             {block(0, 0, 1, 1, All, 2), said(Kind::Subtitle, 0, 0.12, 1, 0.08, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Jetzt vormerken"), 1),
              said(Kind::Title, 0, 0.24, 1, 0.24, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Herbstmarkt"), 1), rule(0.42, 0.54, 0.16),
              info(0, 0.6, 1, 0.16, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Samstag, 9. Oktober\nAltstadt, PLZ Ort"), lWhen, 1, false, true),
              info(0, 0.88, 1, 0.08, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "@konto"), lNote, 1)},
             Square, postFormat, 1.4);
    occasion("social-collage", S, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Drei Fotos und Titel"), "social media post three photos collage title square",
             {photo(0, 0, 0.62, 0.72), photo(0.62, 0, 0.38, 0.36), photo(0.62, 0.36, 0.38, 0.36),
              said(Kind::Title, 0, 0.76, 1, 0.13, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Unser Wochenende")),
              info(0, 0.9, 1, 0.1, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "#stichwort · @konto"), lNote)},
             Square, postFormat, 1.4);
    occasion("social-story", S, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Story mit Foto"), "social media story vertical photo colour band borderless",
             {photo(0, 0, 1, 0.62, L | T | R, B), block(0, 0.62, 1, 0.38, L | R | B, 0, T),
              said(Kind::Subtitle, 0, 0.67, 1, 0.05, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Heute neu"), 0, true),
              said(Kind::Title, 0, 0.73, 1, 0.12, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Frisch aus der Backstube"), 0, true),
              info(0, 0.88, 1, 0.07, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Mehr im Profil"), lNote, 0, true)},
             Portrait, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Story 9:16, z.B. 1080 × 1920 px"), 1.4);

    // Präsentation: Folie quer (16:9 oder 4:3), grosse Schrift
    const Group PR = Group::Presentation;
    const char* const slideFormat = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Folie 16:9 oder 4:3");
    const char* const speaker = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Vorname Name · Datum");
    const char* const lSpeaker = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Referent");
    const char* const slideTitle = QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Folientitel");
    occasion("pres-title", PR, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Titelfolie"), "presentation slide title cover",
             {said(Kind::Title, 0, 0.3, 0.8, 0.22, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Titel der Präsentation")),
              said(Kind::Subtitle, 0, 0.54, 0.8, 0.09, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Untertitel oder Thema")), rule(0, 0.7, 0.15),
              info(0, 0.74, 0.6, 0.1, speaker, lSpeaker), block(0.86, 0, 0.14, 1, T | R | B)},
             Landscape, slideFormat, 1.6);
    occasion("pres-title-photo", PR, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Titelfolie mit Foto"), "presentation slide title cover photo right borderless",
             {said(Kind::Title, 0, 0.28, 0.46, 0.22, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Titel der Präsentation")),
              said(Kind::Subtitle, 0, 0.52, 0.46, 0.09, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Untertitel oder Thema")), info(0, 0.86, 0.46, 0.1, speaker, lSpeaker),
              photo(0.5, 0, 0.5, 1, T | R | B)},
             Landscape, slideFormat, 1.6);
    occasion("pres-bullets", PR, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Titel, Liste und Foto"), "presentation slide title bullet list photo",
             {said(Kind::Title, 0, 0, 1, 0.14, slideTitle), text(Kind::List, 0, 0.2, 0.52, 0.8), photo(0.56, 0.2, 0.44, 0.8)}, Landscape, slideFormat, 1.6);
    occasion("pres-two", PR, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zwei Spalten"), "presentation slide two columns comparison text",
             {said(Kind::Title, 0, 0, 1, 0.14, slideTitle), said(Kind::Subtitle, 0, 0.2, 0.5, 0.08, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Ausgangslage")),
              text(Kind::Body, 0, 0.3, 0.5, 0.7), said(Kind::Subtitle, 0.5, 0.2, 0.5, 0.08, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Lösung")),
              text(Kind::Body, 0.5, 0.3, 0.5, 0.7)},
             Landscape, slideFormat, 1.6);
    occasion("pres-section", PR, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kapitelfolie"), "presentation slide section chapter divider colour",
             {block(0, 0, 1, 1, All), said(Kind::Subtitle, 0, 0.3, 1, 0.1, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kapitel 1"), 0, true),
              said(Kind::Title, 0, 0.42, 1, 0.2, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kapiteltitel"), 0, true), rule(0, 0.7, 0.15, 4)},
             Landscape, slideFormat, 1.6);
    occasion("pres-closing", PR, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Schlussfolie"), "presentation slide closing thank you questions contact",
             {said(Kind::Title, 0, 0.26, 1, 0.2, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Vielen Dank"), 1),
              said(Kind::Subtitle, 0, 0.48, 1, 0.09, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fragen und Diskussion"), 1), rule(0.45, 0.63, 0.1),
              info(0, 0.68, 1, 0.16, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Vorname Name\nname@beispiel.ch"), lContact, 1)},
             Landscape, slideFormat, 1.6);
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
