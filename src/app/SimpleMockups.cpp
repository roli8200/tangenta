// Mockups (ROKA 15.12.2026): Katalog mit Namen, Vorschaubilder, Einfügen, Foto wechseln, In Bild umwandeln und der
// Dialog «Mockup einfügen» für «Fortgeschritten». Die Fotos stammen aus der Bibliothek mockups.tgm (MockupLibrary.h),
// das Zeichnen übernimmt die Zeichenfläche (CanvasMockup.cpp).
#include "SimpleMockups.h"

#include "Canvas.h"
#include "Document.h"
#include "Editor.h"
#include "ImageObject.h"
#include "ImagePool.h"
#include "MockupLibrary.h"
#include "MockupObject.h"
#include "Page.h"
#include "SimpleSidebar.h"
#include "TemplateSearch.h"
#include "Theme.h"

#include <QBuffer>
#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QHBoxLayout>
#include <QHash>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPainter>
#include <QPainterPath>
#include <QPointer>
#include <QPushButton>
#include <QStyle>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <functional>

namespace vek::simple::mockups {

namespace {

struct Named {
    const char* id;
    const char* name;
    const char* english;
    const char* keywords;
};

// Namen (übersetzbar) und Suchwörter der Fotos; die Reihenfolge je Abschnitt ist die der Kacheln
const Named kNames[] = {
    // Print
    {"print-flyer-hands", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Flyer in zwei Händen"), "Flyer held in hands", "flyer handzettel hände halten a5 leaflet hands"},
    {"print-flyer-wall", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Flyer vor heller Wand"), "Flyer in front of a light wall", "flyer handzettel hände halten wand a5 leaflet hands wall"},
    {"print-card-fingers", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Visitenkarte zwischen den Fingern"), "Business card between fingers", "visitenkarte karte hand business card"},
    {"print-flyer-desk-top", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Flyer auf dem Schreibtisch"), "Flyer on a desk", "flyer handzettel schreibtisch kaffee brille desk"},
    {"print-a4-marble", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "A4-Blatt auf Marmor"), "A4 sheet on marble", "brief blatt papier a4 marmor tisch letter sheet paper"},
    {"print-flyer-stack", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Flyer-Stapel"), "Stack of flyers", "flyer stapel handzettel stack leaflets"},
    {"print-flyer-street", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Flyer in der Altstadt"), "Flyer in the street", "flyer hand strasse stadt street outdoor"},
    {"print-postcard-cafe", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Postkarte im Café"), "Postcard in a café", "postkarte karte cafe hand postcard"},
    {"print-postcard-linen", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Postkarte auf Leinen"), "Postcard on linen", "postkarte leinen blumen postcard flat lay"},
    {"print-cards-slate", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Visitenkarten vorne und hinten"), "Business cards front and back", "visitenkarten vorderseite rückseite schiefer business cards"},
    {"print-cards-stack", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Visitenkarten-Stapel"), "Stack of business cards", "visitenkarten stapel notizbuch füller business cards stack"},
    {"print-card-portrait", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Visitenkarte hochkant"), "Portrait business card", "visitenkarte hoch hand business card vertical"},
    {"print-greeting-card", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Grusskarte auf dem Tisch"), "Greeting card on a table", "grusskarte klappkarte karte kerze geschenk greeting card"},
    {"print-invitation", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Einladung mit Umschlag"), "Invitation with envelope", "einladung karte umschlag hochzeit invitation envelope wedding"},
    {"print-book-table", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Buch auf dem Tisch"), "Book on a table", "buch umschlag cover titel book hardcover"},
    {"print-book-standing", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Buch im Regal"), "Book on a shelf", "buch regal umschlag cover book shelf"},
    {"print-magazine-hands", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Magazin in Händen"), "Magazine held in hands", "magazin zeitschrift titelseite cover magazine"},
    {"print-brochure", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Broschüre auf dem Schreibtisch"), "Brochure on a desk", "broschüre prospekt faltblatt brochure leaflet"},
    {"print-notebook", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Notizbuch"), "Notebook", "notizbuch heft einband notebook cover"},
    {"print-menu", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Speisekarte im Restaurant"), "Menu card in a restaurant", "speisekarte menü restaurant menu card"},
    {"print-letterhead", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Briefpapier und Umschlag"), "Letterhead and envelope", "briefpapier briefbogen umschlag kuvert letterhead envelope"},
    {"print-calendar", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Wandkalender"), "Wall calendar", "kalender wand calendar"},
    {"print-flyer-corkboard", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Flyer an der Pinnwand"), "Flyer on a cork board", "flyer pinnwand kork reissnägel cork board pins"},
    {"print-sticker-laptop", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Runder Aufkleber auf dem Laptop"), "Round sticker on a laptop", "aufkleber sticker rund laptop"},
    {"print-sticker-peel", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Aufkleber mit gelöster Ecke"), "Peeling square sticker", "aufkleber sticker quadratisch ecke"},
    {"print-ticket", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Eintrittskarte"), "Event ticket", "ticket eintrittskarte konzert billett"},
    {"print-photo-print", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Sofortbild"), "Instant photo print", "sofortbild foto polaroid photo print"},
    // Geräte
    {"dev-laptop-desk", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Laptop im Homeoffice"), "Laptop in a home office", "laptop notebook computer bildschirm screen"},
    {"dev-laptop-cafe", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Laptop im Café"), "Laptop in a café", "laptop notebook computer bildschirm cafe"},
    {"dev-laptop-front", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Laptop von vorne"), "Laptop front view", "laptop notebook computer bildschirm front"},
    {"dev-phone-street", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Smartphone in der Stadt"), "Smartphone in the city", "smartphone handy telefon phone mobile app"},
    {"dev-phone-sofa", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Smartphone auf dem Sofa"), "Smartphone on the sofa", "smartphone handy telefon phone mobile app"},
    {"dev-phone-desk", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Smartphone auf dem Schreibtisch"), "Smartphone on a desk", "smartphone handy telefon phone mobile app"},
    {"dev-phone-thumb", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Smartphone mit Daumen"), "Smartphone with thumb", "smartphone handy telefon phone mobile app daumen"},
    {"dev-phone-landscape", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Smartphone quer"), "Smartphone in landscape", "smartphone handy quer video phone landscape"},
    {"dev-tablet-hands", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Tablet in Händen"), "Tablet held in hands", "tablet bildschirm hände tablet screen"},
    {"dev-tablet-desk", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Tablet auf dem Schreibtisch"), "Tablet on a desk", "tablet bildschirm schreibtisch tablet screen"},
    {"dev-tablet-kitchen", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Tablet in der Küche"), "Tablet in the kitchen", "tablet küche rezept tablet kitchen recipe"},
    {"dev-monitor-desk", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Monitor am Arbeitsplatz"), "Monitor on a desk", "monitor bildschirm computer desktop website"},
    {"dev-monitor-front", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Monitor von vorne"), "Monitor front view", "monitor bildschirm computer desktop website"},
    {"dev-tv-living", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Fernseher im Wohnzimmer"), "TV in a living room", "fernseher tv bildschirm wohnzimmer television"},
    {"dev-watch", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Smartwatch"), "Smartwatch", "uhr armbanduhr smartwatch watch"},
    {"dev-phones-two", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zwei Smartphones"), "Two smartphones", "smartphone handy zwei app phones"},
    {"dev-laptop-phone", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Laptop und Smartphone"), "Laptop and smartphone", "laptop smartphone website responsive"},
    // Kleidung und Taschen
    {"wear-tshirt-flat", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "T-Shirt weiss, flach gelegt"), "White T-shirt flat lay", "t-shirt shirt leibchen kleidung tshirt"},
    {"wear-tshirt-hanger", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "T-Shirt am Bügel"), "T-shirt on a hanger", "t-shirt shirt bügel kleidung tshirt hanger"},
    {"wear-tshirt-black", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "T-Shirt schwarz"), "Black T-shirt", "t-shirt shirt schwarz kleidung tshirt black"},
    {"wear-hoodie", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kapuzenpullover"), "Hoodie", "hoodie pullover kapuzenpulli kleidung sweater"},
    {"wear-tshirt-person", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "T-Shirt getragen"), "T-shirt worn", "t-shirt shirt getragen kleidung tshirt worn"},
    {"wear-tote-hook", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Stofftasche am Haken"), "Tote bag on a hook", "tasche stofftasche tragetasche jutebeutel tote bag"},
    {"wear-tote-shoulder", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Stofftasche über der Schulter"), "Tote bag on the shoulder", "tasche stofftasche tragetasche jutebeutel tote bag"},
    {"wear-tote-flat", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Stofftasche flach gelegt"), "Tote bag flat lay", "tasche stofftasche tragetasche jutebeutel tote bag"},
    {"wear-paper-bag", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Papiertragetasche"), "Paper shopping bag", "papiertasche einkaufstasche tüte shopping bag paper"},
    {"wear-paper-bag-hand", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Einkaufstasche in der Hand"), "Shopping bag in hand", "einkaufstasche papiertasche tüte shopping bag"},
    {"wear-apron", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Schürze"), "Apron", "schürze küche apron kitchen"},
    {"wear-sweatshirt-flat", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Sweatshirt flach gelegt"), "Sweatshirt flat lay", "sweatshirt pullover kleidung sweater"},
    // Verpackung
    {"pack-mug", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Tasse auf dem Tisch"), "Mug on a table", "tasse becher kaffeetasse mug cup"},
    {"pack-mug-hands", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Tasse in Händen"), "Mug held in hands", "tasse becher kaffeetasse hände mug cup"},
    {"pack-jar", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Honigglas"), "Honey jar", "glas honig etikett jar label"},
    {"pack-wine", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Weinflasche"), "Wine bottle", "flasche wein etikett bottle label wine"},
    {"pack-cosmetic", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kosmetikflasche"), "Cosmetic bottle", "kosmetik pumpflasche seife etikett cosmetic bottle"},
    {"pack-can", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Getränkedose"), "Beverage can", "dose getränk büchse can drink"},
    {"pack-coffee-pouch", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kaffeebeutel"), "Coffee pouch", "kaffee beutel verpackung coffee pouch bag"},
    {"pack-shipping-box", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Versandkarton"), "Shipping box", "karton schachtel paket versand box shipping"},
    {"pack-product-box", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Produktschachtel"), "Product box", "schachtel verpackung karton produkt box packaging"},
    {"pack-pizza-box", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Pizzaschachtel"), "Pizza box", "pizza schachtel karton box"},
    {"pack-candle", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kerzenglas"), "Candle jar", "kerze glas etikett candle jar"},
    {"pack-gift-box", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Geschenkschachtel"), "Gift box", "geschenk schachtel band gift box"},
    {"pack-jar-lid", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Etikett auf dem Deckel"), "Label on a jar lid", "deckel etikett rund aufkleber glas lid label"},
    {"pack-coffee-cup", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kaffeebecher zum Mitnehmen"), "Takeaway coffee cup", "kaffeebecher pappbecher to go becher coffee cup"},
    {"pack-tube", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kosmetiktube"), "Cosmetic tube", "tube creme kosmetik cosmetic tube"},
    // Wand und Rahmen
    {"wall-poster-frame", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Plakat im Rahmen"), "Framed poster", "plakat poster rahmen bild wand framed"},
    {"wall-poster-taped", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Plakat mit Klebeband"), "Taped poster", "plakat poster beton klebeband taped"},
    {"wall-poster-street", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Plakat an der Backsteinmauer"), "Poster on a brick wall", "plakat poster mauer backstein strasse brick wall"},
    {"wall-frame-sofa", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Bild über dem Sofa"), "Framed print above a sofa", "bild rahmen wohnzimmer sofa frame print"},
    {"wall-frame-desk", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Bilderrahmen auf dem Schreibtisch"), "Picture frame on a desk", "bilderrahmen rahmen foto schreibtisch picture frame"},
    {"wall-frame-leaning", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Angelehnter Rahmen"), "Leaning frame", "rahmen bild boden angelehnt frame leaning"},
    {"wall-canvas", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Leinwand"), "Canvas print", "leinwand keilrahmen bild canvas"},
    {"wall-gallery-three", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Drei Rahmen"), "Gallery of three frames", "drei rahmen bilder galerie gallery frames"},
    {"wall-billboard", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Plakatwand"), "Billboard", "plakatwand werbung aussen billboard advertising"},
    {"wall-bus-shelter", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Leuchtplakat an der Haltestelle"), "Bus shelter poster", "haltestelle werbung leuchtkasten plakat bus shelter"},
    {"wall-shop-window", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Plakat im Schaufenster"), "Poster in a shop window", "schaufenster laden geschäft plakat shop window"},
    {"wall-rollup", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Roll-up-Banner"), "Roll-up banner", "rollup roll-up banner messe display"},
    {"wall-aboard", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kundenstopper"), "Sidewalk sign", "kundenstopper aufsteller strassenschild a-frame sign"},
    {"wall-door-sign", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Türschild"), "Door sign", "schild türschild firmenschild acryl sign"},
    {"wall-frame-square", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Quadratischer Rahmen"), "Square frame", "rahmen quadratisch bild square frame"},
    {"wall-poster-hanger", QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Plakat mit Holzleisten"), "Poster with wooden hanger", "plakat poster holzleiste aufhänger hanger"},
};

const Named* named(const QString& libraryId)
{
    for (const Named& n : kNames)
        if (libraryId == QLatin1String(n.id))
            return &n;
    return nullptr;
}

QString sectionKeywords(const QString& section)
{
    if (section == QLatin1String("print"))
        return QStringLiteral("print druck papier paper");
    if (section == QLatin1String("devices"))
        return QStringLiteral("geräte gerät bildschirm devices device screen");
    if (section == QLatin1String("apparel"))
        return QStringLiteral("kleidung textil taschen apparel clothing bags");
    if (section == QLatin1String("packaging"))
        return QStringLiteral("verpackung produkt packaging product");
    if (section == QLatin1String("wall"))
        return QStringLiteral("wand rahmen plakat wall frame poster");
    return {};
}

QString libraryId(const QString& id)
{
    return id.startsWith(prefix()) ? id.mid(prefix().size()) : id;
}

// Ids in der Reihenfolge des Dokuments (unten zuerst)
QList<NodeId> inDocumentOrder(const Document& doc, const QList<NodeId>& ids)
{
    QHash<NodeId, int> order;
    int counter = 0;
    std::function<void(const Node&)> walk = [&](const Node& n) {
        order.insert(n.id(), counter++);
        for (int i = 0; i < n.childCount(); ++i)
            walk(*n.child(i));
    };
    walk(doc.root());
    QList<NodeId> out = ids;
    std::stable_sort(out.begin(), out.end(), [&](NodeId a, NodeId b) { return order.value(a, 1 << 30) < order.value(b, 1 << 30); });
    return out;
}

// Seiten je Fläche: ab page der Reihe nach, solange es Seiten gibt, sonst page
QList<NodeId> pagesFor(const Document& doc, int page, int surfaces)
{
    QList<NodeId> pages;
    const int count = doc.originalPageCount();
    page = std::clamp(page, 0, std::max(0, count - 1));
    for (int i = 0; i < surfaces; ++i)
        pages << doc.originalPage(page + i < count ? page + i : page).id();
    return pages;
}

QPointF localCenter(const MockupObject& m)
{
    return m.transform().map(QRectF(QPointF(0, 0), m.size()).center());
}

} // namespace

QString prefix()
{
    return QStringLiteral("mockup-");
}

QList<Info> catalog()
{
    QList<Info> out;
    const QList<mockup::Entry>& entries = mockup::entries();
    for (const QString& section : mockup::sections()) {
        // zuerst in der Reihenfolge der Namensliste, dann die übrigen
        QStringList ids;
        for (const Named& n : kNames)
            if (const mockup::Entry* e = mockup::find(QString::fromLatin1(n.id)); e && e->section == section)
                ids << e->id;
        for (const mockup::Entry& e : entries)
            if (e.section == section && !ids.contains(e.id))
                ids << e.id;
        for (const QString& lib : std::as_const(ids)) {
            Info info;
            info.id = prefix() + lib;
            info.section = section;
            if (const Named* n = named(lib)) {
                info.name = SimpleSidebar::tr(n->name);
                info.english = QString::fromUtf8(n->english);
                info.keywords = QString::fromUtf8(n->keywords);
            } else {
                info.name = lib;
                info.english = lib;
            }
            info.keywords += QLatin1Char(' ') + sectionKeywords(section) + QStringLiteral(" mockup mock-up attrappe vorschau präsentation");
            out << info;
        }
    }
    return out;
}

QString sectionName(const QString& section)
{
    if (section == QLatin1String("print"))
        return SimpleSidebar::tr("Print");
    if (section == QLatin1String("devices"))
        return SimpleSidebar::tr("Geräte");
    if (section == QLatin1String("apparel"))
        return SimpleSidebar::tr("Kleidung und Taschen");
    if (section == QLatin1String("packaging"))
        return SimpleSidebar::tr("Verpackung");
    if (section == QLatin1String("wall"))
        return SimpleSidebar::tr("Wand und Rahmen");
    return section;
}

QString name(const QString& id)
{
    const QString lib = libraryId(id);
    if (const Named* n = named(lib))
        return SimpleSidebar::tr(n->name);
    return lib;
}

// --- Bilder ---------------------------------------------------------------------------------------------------------

QImage sampleDesign(const QSize& px, int variant)
{
    QImage img(px, QImage::Format_ARGB32_Premultiplied);
    struct Palette {
        QColor paper, sun, far, near, band, title, line;
    };
    static const Palette palettes[] = {
        {QColor(0xF3, 0xEB, 0xDD), QColor(0xF2, 0xA5, 0x41), QColor(0x5F, 0xA3, 0x9B), QColor(0x2F, 0x6F, 0x73), QColor(0x1E, 0x3D, 0x45),
         QColor(0xF3, 0xEB, 0xDD), QColor(0x8F, 0xC9, 0xC0)},
        {QColor(0xF6, 0xE3, 0xDC), QColor(0xE4, 0x57, 0x2E), QColor(0x81, 0xB2, 0x9A), QColor(0x3D, 0x40, 0x5B), QColor(0x3D, 0x40, 0x5B),
         QColor(0xF6, 0xE3, 0xDC), QColor(0xF2, 0xCC, 0x8F)},
        {QColor(0xE8, 0xEE, 0xF4), QColor(0xFF, 0xC8, 0x57), QColor(0x7A, 0x9C, 0xC6), QColor(0x2E, 0x4A, 0x7D), QColor(0x22, 0x2E, 0x50),
         QColor(0xE8, 0xEE, 0xF4), QColor(0xFF, 0xC8, 0x57)},
    };
    const Palette& c = palettes[std::abs(variant) % 3];
    img.fill(c.paper);
    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing);
    const double w = px.width(), h = px.height(), m = std::min(w, h);
    p.setPen(Qt::NoPen);
    p.setBrush(c.sun);
    p.drawEllipse(QPointF(w * 0.68, h * 0.3), m * 0.17, m * 0.17);
    QPainterPath far;
    far.moveTo(0, h * 0.6);
    far.cubicTo(w * 0.25, h * 0.42, w * 0.45, h * 0.5, w * 0.62, h * 0.56);
    far.cubicTo(w * 0.8, h * 0.62, w * 0.9, h * 0.48, w, h * 0.5);
    far.lineTo(w, h * 0.78);
    far.lineTo(0, h * 0.78);
    far.closeSubpath();
    p.setBrush(c.far);
    p.drawPath(far);
    QPainterPath near;
    near.moveTo(0, h * 0.7);
    near.cubicTo(w * 0.3, h * 0.6, w * 0.55, h * 0.74, w, h * 0.64);
    near.lineTo(w, h * 0.79);
    near.lineTo(0, h * 0.79);
    near.closeSubpath();
    p.setBrush(c.near);
    p.drawPath(near);
    p.setBrush(c.band);
    p.drawRect(QRectF(0, h * 0.78, w, h * 0.22 + 1));
    const double bar = std::max(2.0, h * 0.045);
    p.setBrush(c.title);
    p.drawRoundedRect(QRectF(w * 0.08, h * 0.835, w * 0.56, bar), bar / 2, bar / 2);
    p.setBrush(c.line);
    p.drawRoundedRect(QRectF(w * 0.08, h * 0.835 + bar * 1.6, w * 0.38, bar * 0.55), bar * 0.27, bar * 0.27);
    p.drawRoundedRect(QRectF(w * 0.08, h * 0.835 + bar * 2.5, w * 0.27, bar * 0.55), bar * 0.27, bar * 0.27);
    return img;
}

QImage thumbnail(const QString& id, const QSize& px)
{
    const QString lib = libraryId(id);
    const mockup::Entry* e = mockup::find(lib);
    if (!e || px.isEmpty())
        return {};
    const int maxSide = std::clamp(int(std::max(px.width(), px.height()) * 2.4), 256, 1536);
    const QImage photo = mockup::photo(lib, maxSide);
    if (photo.isNull())
        return {};
    const QImage maskImage = mockup::mask(lib, maxSide);
    const double s = double(photo.width()) / e->size.width();
    QList<QImage> designs;
    QRectF area;
    for (int i = 0; i < e->surfaces.size(); ++i) {
        designs << sampleDesign(mockup::designSize(e->surfaces[i], s, 700), i);
        QPolygonF q;
        for (const QPointF& pt : e->surfaces[i].quad)
            q << pt * s;
        area = area.isNull() ? q.boundingRect() : area.united(q.boundingRect());
    }
    const QImage composite = mockup::compose(photo, maskImage, e->surfaces, designs, s);
    // Ausschnitt im Seitenverhältnis der Kachel um die Flächen; kleine Flächen etwas näher heran
    const double aspect = double(px.width()) / px.height();
    const QSizeF full = composite.size();
    QSizeF crop = full.width() / full.height() > aspect ? QSizeF(full.height() * aspect, full.height()) : QSizeF(full.width(), full.width() / aspect);
    const QSizeF needed(area.width() * 1.9, area.height() * 1.9);
    const double zoom = std::clamp(std::max(needed.width() / crop.width(), needed.height() / crop.height()), 0.78, 1.0);
    crop *= zoom;
    QPointF c = area.center();
    c.setX(std::clamp(c.x(), crop.width() / 2, full.width() - crop.width() / 2));
    c.setY(std::clamp(c.y(), crop.height() / 2, full.height() - crop.height() / 2));
    const QRect r = QRectF(c.x() - crop.width() / 2, c.y() - crop.height() / 2, crop.width(), crop.height()).toAlignedRect().intersected(composite.rect());
    return composite.copy(r).scaled(px, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

// --- Objekte --------------------------------------------------------------------------------------------------------

std::unique_ptr<MockupObject> make(const QString& id, double width)
{
    const QString lib = libraryId(id);
    const mockup::Entry* e = mockup::find(lib);
    if (!e)
        return nullptr;
    const QByteArray photo = mockup::photoData(lib), mask = mockup::maskData(lib);
    const QString photoKey = imagepool::add(photo, false);
    const QString maskKey = imagepool::add(mask, false);
    if (photoKey.isEmpty() || maskKey.isEmpty())
        return nullptr;
    auto o = std::make_unique<MockupObject>();
    o->setLibraryId(lib);
    o->setImages(photoKey, maskKey);
    o->setPixelSize(e->size);
    o->setSurfaces(e->surfaces);
    o->setSize(QSizeF(width, width * e->size.height() / std::max(1, e->size.width())));
    o->setName(SimpleSidebar::tr("Mockup: %1").arg(name(id)));
    return o;
}

Source defaultSource(const Editor& editor)
{
    Source src;
    src.page = editor.currentPageIndex();
    QList<NodeId> objects;
    for (const DrawObject* o : editor.selectedObjects())
        if (!node_cast<MockupObject>(o))
            objects << o->id();
    if (!objects.isEmpty()) {
        src.objects = inDocumentOrder(editor.document(), objects);
        return src;
    }
    // Auf einer Mockup-Seite: dieselbe Quelle wie das Mockup dort
    const Page& page = editor.currentPage();
    std::function<const MockupObject*(const Node&)> first = [&](const Node& n) -> const MockupObject* {
        if (const auto* m = node_cast<MockupObject>(&n))
            return m;
        for (int i = 0; i < n.childCount(); ++i)
            if (const MockupObject* m = first(*n.child(i)))
                return m;
        return nullptr;
    };
    if (const MockupObject* m = first(page)) {
        if (m->showsObjects()) {
            src.objects = m->objects();
        } else if (const int index = editor.document().pageIndex(m->page(0)); index >= 0) {
            src.page = index;
        }
    }
    return src;
}

NodeId insert(Editor& editor, const QString& id, const Source& source, bool newPage, std::optional<QPointF> at, QString* message)
{
    const QString lib = libraryId(id);
    const mockup::Entry* e = mockup::find(lib);
    if (!e) {
        if (message)
            *message = SimpleSidebar::tr("Die Mockup-Fotos fehlen (Datei mockups.tgm). Installieren Sie TANGENTA neu, um sie zu erhalten.");
        return InvalidNodeId;
    }
    Document& doc = editor.document();
    const QString label = SimpleSidebar::tr("Mockup einfügen");
    const QSizeF current = editor.currentPage().size();
    const double photoAspect = double(e->size.width()) / std::max(1, e->size.height());
    std::unique_ptr<MockupObject> object;
    auto prepare = [&](double width) {
        object = make(id, width);
        if (!object)
            return false;
        if (!source.objects.isEmpty())
            object->setObjects(source.objects);
        else
            object->setPages(pagesFor(doc, source.page, int(e->surfaces.size())));
        return true;
    };
    NodeId placed = InvalidNodeId;
    if (newPage && !at) {
        // Neue Seite nach der aktuellen in der Grösse des Fotos (lange Seite wie A4 quer, mindestens die der Seite)
        const std::size_t mark = doc.undoMark();
        const int index = editor.currentPageIndex() + 1;
        const double longSide = std::max({297.0, current.width(), current.height()});
        const QSizeF size = photoAspect >= 1.0 ? QSizeF(longSide, longSide / photoAspect) : QSizeF(longSide * photoAspect, longSide);
        if (!prepare(size.width()))
            return InvalidNodeId;
        editor.insertPage(index);
        const bool allPages = editor.pageSizeForAllPages();
        editor.setPageSizeForAllPages(false);
        editor.resizePage(index, QRectF(QPointF(0, 0), size));
        editor.setPageSizeForAllPages(allPages);
        editor.renamePage(index, SimpleSidebar::tr("Mockup"));
        // Sperrt ein CI das Seitenformat, passt das Foto in die Seite
        const QSizeF actual = editor.currentPage().size();
        const double fit = std::min(actual.width() / size.width(), actual.height() / size.height());
        if (fit < 0.999)
            object->setSize(object->size() * fit);
        placed = editor.insertCentered(std::move(object), QRectF(QPointF(0, 0), actual).center(), label);
        doc.mergeUndo(mark, label);
        if (message)
            *message = source.objects.isEmpty()
                           ? SimpleSidebar::tr("Mockup auf einer neuen Seite: es zeigt Seite %1 und ändert sich mit ihr.").arg(source.page + 1)
                           : SimpleSidebar::tr("Mockup auf einer neuen Seite: es zeigt die gewählten Objekte und ändert sich mit ihnen.");
    } else {
        const double width = std::min(current.width() * 0.8, current.height() * 0.8 * photoAspect);
        if (!prepare(width))
            return InvalidNodeId;
        placed = editor.insertCentered(std::move(object), at, label);
        if (message)
            *message = SimpleSidebar::tr("Mockup eingefügt; es ändert sich mit dem Design.");
    }
    return placed;
}

NodeId insertFromRegister(Editor& editor, const QString& id, std::optional<QPointF> at, QString* message)
{
    // Gewähltes Mockup: nur das Foto wechseln
    const QList<const DrawObject*> selection = editor.selectedObjects();
    if (!at && selection.size() == 1)
        if (const auto* m = node_cast<MockupObject>(selection.first())) {
            const NodeId target = m->id();
            if (replacePhoto(editor, target, id)) {
                if (message)
                    *message = SimpleSidebar::tr("Foto des Mockups gewechselt.");
                return target;
            }
        }
    return insert(editor, id, defaultSource(editor), true, at, message);
}

// Liegt das Mockup allein auf seiner Seite (eingefügt auf eine neue Seite «Mockup»)? Index der Seite, sonst -1
static int ownPageIndex(const Document& doc, NodeId target)
{
    const Page* page = doc.pageOf(target);
    if (!page || page->master())
        return -1;
    int objects = 0;
    for (int l = 0; l < page->childCount(); ++l)
        if (const auto* layer = node_cast<Layer>(page->child(l)))
            objects += layer->childCount();
    return objects == 1 ? doc.pageIndex(page->id()) : -1;
}

// Foto wechseln (ROKA 24.12.2026: hoch statt quer liess einen weissen Rand): das neue Foto passt in die Fläche des alten;
// auf seiner eigenen Seite bekommt die Seite die Proportionen des neuen Fotos (gleich lange Seite). Ein Rückgängig-Schritt
bool replacePhoto(Editor& editor, NodeId target, const QString& id)
{
    const auto* old = editor.document().findAs<MockupObject>(target);
    const QString lib = libraryId(id);
    const mockup::Entry* entry = mockup::find(lib);
    if (!old || !entry || editor.isLocked(target))
        return false;
    Document& doc = editor.document();
    const QString label = SimpleSidebar::tr("Foto des Mockups wechseln");
    const std::size_t mark = doc.undoMark();
    const double aspect = double(entry->size.width()) / std::max(1, entry->size.height());
    QPointF center = localCenter(*old);
    QSizeF box = old->size();
    if (const int index = ownPageIndex(doc, target); index >= 0 && std::abs(old->size().width() / old->size().height() - aspect) > 0.01) {
        const QSizeF page = doc.page(index).size();
        const double longSide = std::max(page.width(), page.height());
        const QSizeF size = aspect >= 1.0 ? QSizeF(longSide, longSide / aspect) : QSizeF(longSide * aspect, longSide);
        const bool allPages = editor.pageSizeForAllPages();
        editor.setPageSizeForAllPages(false);
        editor.resizePage(index, QRectF(QPointF(0, 0), size));
        editor.setPageSizeForAllPages(allPages);
        box = doc.page(index).size(); // ein CI kann das Format sperren
        center = QRectF(QPointF(0, 0), box).center();
    }
    old = doc.findAs<MockupObject>(target);
    std::unique_ptr<MockupObject> fresh = old ? make(id, std::min(box.width(), box.height() * aspect)) : nullptr;
    if (!fresh)
        return false;
    // Quelle bleibt; weitere Flächen zeigen die folgenden Seiten
    QList<NodeId> pages = old->pages();
    const int first = pages.isEmpty() ? 0 : std::max(0, doc.pageIndex(pages.first()));
    const QList<NodeId> more = pagesFor(doc, first, int(fresh->surfaces().size()));
    while (pages.size() < fresh->surfaces().size())
        pages << more.value(pages.size());
    pages = pages.mid(0, fresh->surfaces().size());
    editor.modifyObject(target, [&](DrawObject& d) {
        auto& m = static_cast<MockupObject&>(d);
        m.setLibraryId(fresh->libraryId());
        m.setImages(fresh->photoKey(), fresh->maskKey());
        m.setPixelSize(fresh->pixelSize());
        m.setSurfaces(fresh->surfaces());
        m.setSize(fresh->size());
        m.setName(fresh->name());
        if (!m.showsObjects())
            m.setPages(pages);
        const QPointF moved = center - localCenter(m);
        m.applyTransform(QTransform::fromTranslate(moved.x(), moved.y()));
    }, label);
    doc.mergeUndo(mark, label);
    return true;
}

NodeId freeze(Editor& editor, const Canvas& canvas, NodeId target)
{
    const auto* m = editor.document().findAs<MockupObject>(target);
    if (!m || editor.isLocked(target))
        return InvalidNodeId;
    const QImage pixels = canvas.mockupImage(*m, 1.0);
    if (pixels.isNull())
        return InvalidNodeId;
    QByteArray jpeg;
    {
        QBuffer buffer(&jpeg);
        buffer.open(QIODevice::WriteOnly);
        pixels.convertToFormat(QImage::Format_RGB32).save(&buffer, "JPG", 92);
    }
    const QString key = imagepool::add(jpeg);
    if (key.isEmpty())
        return InvalidNodeId;
    auto image = std::make_unique<ImageObject>(key, m->size());
    image->setTransform(m->transform());
    image->copyEffects(*m);
    image->setName(m->name());
    std::unique_ptr<DrawObject> made = std::move(image);
    editor.replaceObjects({target}, [&made](const DrawObject&) -> Editor::Replacement {
        std::vector<std::unique_ptr<DrawObject>> out;
        if (made)
            out.push_back(std::move(made));
        return out;
    }, SimpleSidebar::tr("In Bild umwandeln"));
    return editor.selection().value(0, InvalidNodeId);
}

void setSourcePage(Editor& editor, NodeId target, int surface, int page)
{
    const auto* m = editor.document().findAs<MockupObject>(target);
    const Document& doc = editor.document();
    if (!m || page < 0 || page >= doc.originalPageCount())
        return;
    const NodeId pageId = doc.originalPage(page).id();
    QList<NodeId> pages = m->pages();
    while (pages.size() < m->surfaces().size())
        pages << pageId;
    if (surface < 0) {
        pages = pagesFor(doc, page, int(m->surfaces().size()));
    } else if (surface < pages.size()) {
        pages[surface] = pageId;
    }
    editor.modifyObject(target, [&](DrawObject& d) {
        auto& mm = static_cast<MockupObject&>(d);
        mm.setObjects({});
        mm.setPages(pages);
    }, SimpleSidebar::tr("Mockup zeigt Seite"));
}

// --- Dialog «Mockup einfügen» ---------------------------------------------------------------------------------------

namespace {

class MockupDialog : public QDialog {
public:
    MockupDialog(QWidget* parent, Editor& editor, NodeId replace) : QDialog(parent), m_editor(editor), m_replace(replace)
    {
        setObjectName(QStringLiteral("mockupDialog"));
        setWindowTitle(replace ? SimpleSidebar::tr("Foto des Mockups wechseln") : SimpleSidebar::tr("Mockup einfügen"));
        auto* box = new QVBoxLayout(this);
        auto* top = new QHBoxLayout;
        m_section = new QComboBox(this);
        m_section->setObjectName(QStringLiteral("mockupDialogSection"));
        m_section->addItem(SimpleSidebar::tr("Alle Mockups"), QString());
        m_catalog = catalog();
        for (const QString& s : mockup::sections())
            if (std::any_of(m_catalog.cbegin(), m_catalog.cend(), [&s](const Info& i) { return i.section == s; }))
                m_section->addItem(sectionName(s), s); // nur Gruppen mit Fotos
        top->addWidget(m_section);
        m_search = new QLineEdit(this);
        m_search->setObjectName(QStringLiteral("mockupDialogSearch"));
        m_search->setPlaceholderText(SimpleSidebar::tr("Mockups suchen"));
        m_search->setClearButtonEnabled(true);
        top->addWidget(m_search, 1);
        box->addLayout(top);
        m_list = new QListWidget(this);
        m_list->setObjectName(QStringLiteral("mockupDialogList"));
        m_list->setViewMode(QListView::IconMode);
        m_list->setResizeMode(QListView::Adjust);
        m_list->setMovement(QListView::Static);
        m_list->setUniformItemSizes(true);
        m_list->setIconSize(kIcon);
        m_list->setGridSize(kIcon + QSize(16, 40));
        m_list->setWordWrap(true);
        m_list->setSpacing(4);
        // vier Spalten und gut zwei Zeilen; die Rollleiste hat Platz
        const QSize cell = m_list->gridSize() + QSize(2 * m_list->spacing(), 2 * m_list->spacing());
        m_list->setMinimumSize(cell.width() * 4 + m_list->style()->pixelMetric(QStyle::PM_ScrollBarExtent) + 12, cell.height() * 2 + 90);
        box->addWidget(m_list, 1);
        m_missing = new QLabel(SimpleSidebar::tr("Die Mockup-Fotos fehlen (Datei mockups.tgm). Installieren Sie TANGENTA neu, um sie zu erhalten."), this);
        m_missing->setObjectName(QStringLiteral("mockupDialogMissing"));
        m_missing->setWordWrap(true);
        box->addWidget(m_missing);
        if (!replace) {
            auto* form = new QHBoxLayout;
            form->addWidget(new QLabel(SimpleSidebar::tr("Das Mockup zeigt:"), this));
            m_source = new QComboBox(this);
            m_source->setObjectName(QStringLiteral("mockupDialogSource"));
            const Source def = defaultSource(editor);
            const Document& doc = editor.document();
            if (!def.objects.isEmpty())
                m_source->addItem(SimpleSidebar::tr("Die gewählten Objekte (%n)", nullptr, int(def.objects.size())), -1);
            for (int i = 0; i < doc.originalPageCount(); ++i) {
                const QString pageName = doc.originalPage(i).name();
                m_source->addItem(pageName.isEmpty() ? SimpleSidebar::tr("Seite %1").arg(i + 1)
                                                     : SimpleSidebar::tr("Seite %1: %2").arg(i + 1).arg(pageName), i);
            }
            m_source->setCurrentIndex(def.objects.isEmpty() ? m_source->findData(def.page) : 0);
            m_objects = def.objects;
            form->addWidget(m_source, 1);
            box->addLayout(form);
            m_newPage = new QCheckBox(SimpleSidebar::tr("Auf eine neue Seite nach der aktuellen (in der Grösse des Fotos)"), this);
            m_newPage->setObjectName(QStringLiteral("mockupDialogNewPage"));
            m_newPage->setChecked(true);
            box->addWidget(m_newPage);
        }
        auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
        m_ok = buttons->button(QDialogButtonBox::Ok);
        m_ok->setText(replace ? SimpleSidebar::tr("Wechseln") : SimpleSidebar::tr("Einfügen"));
        connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
        box->addWidget(buttons);
        connect(m_section, &QComboBox::currentIndexChanged, this, [this] { fill(); });
        connect(m_search, &QLineEdit::textChanged, this, [this] { fill(); });
        connect(m_list, &QListWidget::itemDoubleClicked, this, [this] { accept(); });
        connect(m_list, &QListWidget::currentItemChanged, this, [this] { m_ok->setEnabled(m_list->currentItem()); });
        m_timer = new QTimer(this);
        m_timer->setInterval(0);
        connect(m_timer, &QTimer::timeout, this, [this] { renderSome(); });
        fill();
    }

    QString chosen() const { return m_list->currentItem() ? m_list->currentItem()->data(Qt::UserRole).toString() : QString(); }

    NodeId apply()
    {
        const QString id = chosen();
        if (id.isEmpty())
            return InvalidNodeId;
        if (m_replace)
            return replacePhoto(m_editor, m_replace, id) ? m_replace : InvalidNodeId;
        Source src;
        const int data = m_source->currentData().toInt();
        if (data < 0)
            src.objects = m_objects;
        else
            src.page = data;
        return insert(m_editor, id, src, m_newPage->isChecked(), std::nullopt);
    }

    // Alle Vorschaubilder sofort (Tests)
    void flush()
    {
        while (renderSome()) {
        }
    }

private:
    static constexpr QSize kIcon{176, 128};

    void fill()
    {
        m_list->clear();
        const QString section = m_section->currentData().toString();
        const QStringList words = templates::searchWords(m_search->text());
        for (const Info& info : std::as_const(m_catalog)) {
            if (!section.isEmpty() && info.section != section)
                continue;
            if (!words.isEmpty()) {
                const QString hay = templates::foldForSearch(info.name + QLatin1Char(' ') + info.english + QLatin1Char(' ') + info.keywords);
                bool all = true;
                for (const QString& w : words)
                    all = all && hay.contains(w);
                if (!all)
                    continue;
            }
            auto* item = new QListWidgetItem(info.name, m_list);
            item->setData(Qt::UserRole, info.id);
            item->setToolTip(info.name);
            item->setSizeHint(m_list->gridSize());
        }
        m_missing->setVisible(m_catalog.isEmpty());
        if (m_list->count() > 0)
            m_list->setCurrentRow(0);
        m_ok->setEnabled(m_list->currentItem());
        m_next = 0;
        m_timer->start();
    }

    bool renderSome()
    {
        if (m_next >= m_list->count()) {
            m_timer->stop();
            return false;
        }
        QListWidgetItem* item = m_list->item(m_next++);
        const qreal dpr = devicePixelRatioF();
        QImage img = thumbnail(item->data(Qt::UserRole).toString(), kIcon * dpr);
        img.setDevicePixelRatio(dpr);
        // gewählt: dasselbe Foto (nicht blau eingefärbt), die Auswahl zeigt der Hintergrund des Namens
        const QPixmap pm = QPixmap::fromImage(img);
        QIcon icon;
        icon.addPixmap(pm, QIcon::Normal);
        icon.addPixmap(pm, QIcon::Selected);
        item->setIcon(icon);
        return true;
    }

    Editor& m_editor;
    NodeId m_replace;
    QComboBox* m_section = nullptr;
    QLineEdit* m_search = nullptr;
    QListWidget* m_list = nullptr;
    QLabel* m_missing = nullptr;
    QComboBox* m_source = nullptr;
    QCheckBox* m_newPage = nullptr;
    QPushButton* m_ok = nullptr;
    QTimer* m_timer = nullptr;
    QList<Info> m_catalog;
    QList<NodeId> m_objects;
    int m_next = 0;
};

} // namespace

void showDialog(QWidget* parent, Editor& editor, NodeId replace)
{
    MockupDialog dialog(parent, editor, replace);
    if (dialog.exec() == QDialog::Accepted)
        dialog.apply();
}

QDialog* createDialog(QWidget* parent, Editor& editor, NodeId replace)
{
    return new MockupDialog(parent, editor, replace);
}

NodeId applyDialog(QDialog* dialog, bool flushThumbnails)
{
    auto* d = dynamic_cast<MockupDialog*>(dialog);
    if (!d)
        return InvalidNodeId;
    if (flushThumbnails)
        d->flush();
    return d->apply();
}

} // namespace vek::simple::mockups
