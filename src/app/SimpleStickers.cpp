// «Einfach» › Elemente › Abzeichen und Sticker (ROKA 15.12.2026): eigene Entwürfe aus TANGENTA-Objekten, je eine Gruppe
// aus Formen und bearbeitbarem Text. Alles in der Hauptfarbe (GroupObject::accent) mit hellen bzw. dunklen Akzenten, damit
// eine neue Füllfarbe den ganzen Sticker umfärbt. Texte aus SimpleSidebar::tr(), Grössen in Einheiten (100 = Breite des Stickers).
#include "SimpleElements.h"

#include "CurveObject.h"
#include "EllipseObject.h"
#include "GroupObject.h"
#include "PerfectShape.h"
#include "PolygonObject.h"
#include "RectangleObject.h"
#include "SimpleSidebar.h"
#include "TextObject.h"

#include <QPainterPath>

#include <algorithm>
#include <cmath>
#include <functional>
#include <numbers>

namespace vek::simple {

namespace {

int perfectKind(const QString& name)
{
    for (int k = 0; k < perfect::count(); ++k)
        if (perfect::info(k).name == name)
            return k;
    return 0;
}

// Baukasten eines Stickers: Formen und Texte in Einheiten (0 … 100 in der Breite), Farben aus ElementColors
class Builder {
public:
    Builder(double width, const ElementColors& colors)
        : u(width / 100.0)
        , c(colors)
        , m_group(std::make_unique<GroupObject>())
    {
        m_group->setAccent(colors.primary);
    }

    const double u;
    const ElementColors& c;
    QStringList texts;

    static Style fill(const Color& color)
    {
        Style s;
        s.fill = Fill::solid(color);
        s.stroke.reset();
        return s;
    }
    Style line(const Color& color, double width, int dash = 0) const
    {
        Style s;
        s.fill = Fill::none();
        s.stroke = color;
        s.strokeWidth = width * u;
        s.dash = dash;
        s.cap = dash ? Style::Cap::Flat : Style::Cap::Round;
        s.join = Style::Join::Round;
        return s;
    }
    Style both(const Color& inside, const Color& border, double width) const
    {
        Style s = line(border, width);
        s.fill = Fill::solid(inside);
        return s;
    }

    void put(std::unique_ptr<DrawObject> o, const Style& style)
    {
        o->setStyle(style);
        attachDetachedChild(*m_group, std::move(o));
    }

    std::unique_ptr<DrawObject> ellipse(double cx, double cy, double rx, double ry) const
    {
        auto e = std::make_unique<EllipseObject>(QSizeF(2 * rx * u, 2 * ry * u));
        e->setTransform(QTransform::fromTranslate((cx - rx) * u, (cy - ry) * u));
        return e;
    }
    std::unique_ptr<DrawObject> circle(double cx, double cy, double r) const { return ellipse(cx, cy, r, r); }
    std::unique_ptr<DrawObject> rect(double x, double y, double w, double h, double radius = 0) const
    {
        auto r = std::make_unique<RectangleObject>(QSizeF(w * u, h * u));
        if (radius > 0) {
            r->setCornersLinked(true);
            for (RectangleObject::Corner k : {RectangleObject::TopLeft, RectangleObject::TopRight, RectangleObject::BottomRight, RectangleObject::BottomLeft})
                r->setCornerRadius(k, std::min(radius, std::min(w, h) / 2.0) * u);
        }
        r->setTransform(QTransform::fromTranslate(x * u, y * u));
        return r;
    }
    // Stern mit Mittelpunkt und Aussenradius; sharpness wie im Werkzeug (0 … 99)
    std::unique_ptr<DrawObject> star(double cx, double cy, double r, int points, int sharpness) const
    {
        auto s = std::make_unique<PolygonObject>(QSizeF(2 * r * u, 2 * r * u), PolygonObject::Kind::Star, points, sharpness);
        s->setTransform(QTransform::fromTranslate((cx - r) * u, (cy - r) * u));
        return s;
    }
    std::unique_ptr<DrawObject> polygon(double cx, double cy, double r, int corners) const
    {
        auto s = std::make_unique<PolygonObject>(QSizeF(2 * r * u, 2 * r * u), PolygonObject::Kind::Polygon, corners, 0);
        s->setTransform(QTransform::fromTranslate((cx - r) * u, (cy - r) * u));
        return s;
    }
    std::unique_ptr<DrawObject> path(const QPainterPath& units) const
    {
        return CurveObject::fromPath(QTransform::fromScale(u, u).map(units));
    }
    std::unique_ptr<DrawObject> poly(const QList<QPointF>& points) const
    {
        QPainterPath p;
        p.addPolygon(QPolygonF(points));
        p.closeSubpath();
        return path(p);
    }
    std::unique_ptr<DrawObject> perfectShape(const QString& name, double x, double y, double w, double h) const
    {
        auto o = std::make_unique<PerfectShapeObject>(perfectKind(name), QSizeF(w * u, h * u));
        o->setTransform(QTransform::fromTranslate(x * u, y * u));
        return o;
    }

    // Text mittig um (cx, cy): Höhe der Schrift (Glyphen) height, höchstens maxWidth breit; rotate in Grad (Bildschirm)
    void text(const QString& s, double cx, double cy, double height, double maxWidth, const Color& color, double rotate = 0,
              double tracking = 0, bool bold = true)
    {
        texts << s;
        auto t = std::make_unique<TextObject>(TextObject::Kind::Artistic);
        CharFormat f(c.font, 20.0, bold);
        f.tracking = tracking;
        t->setPlainText(s, f);
        t->applyToParagraphs([](TextParagraph& p) {
            p.align = TextParagraph::Align::Center;
            p.lineSpacing = 92.0;
        });
        t->setStyle(fill(color));
        t->setName(QString(s).replace(QLatin1Char('\n'), QLatin1Char(' ')));
        QRectF ink = t->path().boundingRect();
        if (ink.width() <= 0 || ink.height() <= 0)
            ink = t->boundingRect();
        if (ink.width() > 0 && ink.height() > 0) {
            const double factor = std::min(height * u / ink.height(), maxWidth * u / ink.width());
            t->applyToAll([factor](CharFormat& cf) { cf.sizePt *= factor; });
            ink = t->path().boundingRect();
            if (ink.isEmpty())
                ink = t->boundingRect();
        }
        const QPointF target(cx * u, cy * u);
        QTransform m = QTransform::fromTranslate(target.x() - ink.center().x(), target.y() - ink.center().y());
        if (rotate != 0)
            m = m * QTransform::fromTranslate(-target.x(), -target.y()) * QTransform().rotate(rotate) * QTransform::fromTranslate(target.x(), target.y());
        t->applyTransform(m);
        attachDetachedChild(*m_group, std::move(t));
    }

    std::unique_ptr<GroupObject> finish(const QString& name, double rotate = 0)
    {
        if (rotate != 0) {
            const QPointF center = m_group->boundingRect().center();
            m_group->applyTransform(QTransform::fromTranslate(-center.x(), -center.y()) * QTransform().rotate(rotate)
                                    * QTransform::fromTranslate(center.x(), center.y()));
        }
        m_group->setName(name);
        return std::move(m_group);
    }

private:
    std::unique_ptr<GroupObject> m_group;
};

struct StickerSpec {
    const char* id;
    std::function<QString()> name;
    const char* keywords;
    std::function<std::unique_ptr<GroupObject>(Builder&)> build;
};

// Wellenrand eines Siegels: Stern mit vielen, flachen Zacken
void seal(Builder& b, double r, int points, int sharpness)
{
    b.put(b.star(50, r, r, points, sharpness), Builder::fill(b.c.primary));
}

const QList<StickerSpec>& specs()
{
    using B = Builder;
    static const QList<StickerSpec> list{
        {"sticker-new", [] { return SimpleSidebar::tr("Siegel «Neu»"); }, "new seal badge round",
         [](B& b) {
             seal(b, 50, 28, 8);
             b.put(b.circle(50, 50, 39), b.line(b.c.light, 1.4, 6));
             b.text(SimpleSidebar::tr("NEU"), 50, 50, 22, 62, b.c.light, 0, 40);
             return b.finish(SimpleSidebar::tr("Siegel «Neu»"));
         }},
        {"sticker-sale", [] { return SimpleSidebar::tr("Explosion «Sale»"); }, "sale starburst burst",
         [](B& b) {
             b.put(b.star(50, 50, 50, 18, 22), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("SALE"), 50, 50, 21, 60, b.c.light, -10, 20);
             return b.finish(SimpleSidebar::tr("Explosion «Sale»"));
         }},
        {"sticker-percent", [] { return SimpleSidebar::tr("Rabatt −20 %"); }, "discount percent sale minus 20",
         [](B& b) {
             b.put(b.circle(50, 50, 50), Builder::fill(b.c.primary));
             b.put(b.circle(50, 50, 44), b.line(b.c.light, 1.0));
             b.text(SimpleSidebar::tr("−20 %"), 50, 45, 24, 74, b.c.light);
             b.text(SimpleSidebar::tr("RABATT"), 50, 68, 7, 40, b.c.light, 0, 120);
             return b.finish(SimpleSidebar::tr("Rabatt −20 %"));
         }},
        {"sticker-action", [] { return SimpleSidebar::tr("Explosion «Aktion»"); }, "promotion special offer action burst",
         [](B& b) {
             b.put(b.star(50, 50, 50, 12, 24), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("AKTION"), 50, 50, 13, 58, b.c.light, -8, 20);
             return b.finish(SimpleSidebar::tr("Explosion «Aktion»"));
         }},
        {"sticker-free", [] { return SimpleSidebar::tr("Etikett «Gratis»"); }, "free label pill",
         [](B& b) {
             b.put(b.rect(0, 0, 100, 36, 18), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("GRATIS"), 50, 18, 14, 74, b.c.light, 0, 80);
             return b.finish(SimpleSidebar::tr("Etikett «Gratis»"));
         }},
        {"sticker-bestseller", [] { return SimpleSidebar::tr("Band «Bestseller»"); }, "bestseller ribbon banner",
         [](B& b) {
             // Bandenden hinter dem Band, Falz dunkel
             b.put(b.poly({{0, 12}, {16, 12}, {16, 40}, {0, 40}, {7, 26}}), Builder::fill(b.c.primary));
             b.put(b.poly({{100, 12}, {84, 12}, {84, 40}, {100, 40}, {93, 26}}), Builder::fill(b.c.primary));
             b.put(b.poly({{10, 34}, {16, 34}, {16, 40}}), Builder::fill(b.c.dark));
             b.put(b.poly({{90, 34}, {84, 34}, {84, 40}}), Builder::fill(b.c.dark));
             b.put(b.rect(10, 2, 80, 32), Builder::fill(b.c.primary));
             b.put(b.rect(13, 5, 74, 26), b.line(b.c.light, 0.6, 6));
             b.text(SimpleSidebar::tr("BESTSELLER"), 50, 18, 9.5, 66, b.c.light, 0, 50);
             return b.finish(SimpleSidebar::tr("Band «Bestseller»"));
         }},
        {"sticker-tip", [] { return SimpleSidebar::tr("Hinweis «Tipp»"); }, "tip hint idea note",
         [](B& b) {
             b.put(b.rect(0, 0, 100, 38, 10), Builder::fill(b.c.primary));
             b.put(b.circle(21, 19, 13), Builder::fill(b.c.light));
             b.text(QStringLiteral("!"), 21, 19, 15, 10, b.c.primary);
             b.text(SimpleSidebar::tr("TIPP"), 62, 19, 14, 50, b.c.light, 0, 80);
             return b.finish(SimpleSidebar::tr("Hinweis «Tipp»"));
         }},
        {"sticker-limited", [] { return SimpleSidebar::tr("Stempel «Limitiert»"); }, "limited stamp edition",
         [](B& b) {
             b.put(b.rect(1.5, 1.5, 97, 35, 5), b.line(b.c.primary, 3.0));
             b.put(b.rect(6, 6, 88, 26, 3), b.line(b.c.primary, 0.9));
             b.text(SimpleSidebar::tr("LIMITIERT"), 50, 19, 11.5, 76, b.c.primary, 0, 60);
             return b.finish(SimpleSidebar::tr("Stempel «Limitiert»"), -8);
         }},
        {"sticker-thanks", [] { return SimpleSidebar::tr("Herz «Danke»"); }, "thanks thank you heart love",
         [](B& b) {
             b.put(b.perfectShape(QObject::tr("Herz"), 0, 0, 100, 90), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("Danke"), 50, 38, 17, 64, b.c.light);
             return b.finish(SimpleSidebar::tr("Herz «Danke»"));
         }},
        {"sticker-opening", [] { return SimpleSidebar::tr("Band «Eröffnung»"); }, "opening grand opening banner ribbon",
         [](B& b) {
             b.put(b.poly({{0, 0}, {100, 0}, {91, 16}, {100, 32}, {0, 32}, {9, 16}}), Builder::fill(b.c.primary));
             b.put(b.poly({{12, 5}, {88, 5}, {88, 27}, {12, 27}}), b.line(b.c.light, 0.6));
             b.text(SimpleSidebar::tr("ERÖFFNUNG"), 50, 16, 10, 66, b.c.light, 0, 80);
             return b.finish(SimpleSidebar::tr("Band «Eröffnung»"));
         }},
        {"sticker-price", [] { return SimpleSidebar::tr("Preisschild"); }, "price tag label cost",
         [](B& b) {
             QPainterPath tag;
             tag.moveTo(24, 0);
             tag.lineTo(94, 0);
             tag.quadTo(100, 0, 100, 6);
             tag.lineTo(100, 42);
             tag.quadTo(100, 48, 94, 48);
             tag.lineTo(24, 48);
             tag.lineTo(0, 24);
             tag.closeSubpath();
             b.put(b.path(tag), Builder::fill(b.c.primary));
             b.put(b.circle(15, 24, 4.5), Builder::fill(b.c.light));
             b.text(SimpleSidebar::tr("9.90"), 61, 24, 20, 62, b.c.light);
             return b.finish(SimpleSidebar::tr("Preisschild"));
         }},
        {"sticker-top", [] { return SimpleSidebar::tr("Siegel «Top»"); }, "top best quality star",
         [](B& b) {
             b.put(b.circle(50, 50, 50), Builder::fill(b.c.primary));
             b.put(b.star(50, 27, 10, 5, 53), Builder::fill(b.c.light));
             b.text(SimpleSidebar::tr("TOP"), 50, 58, 22, 62, b.c.light, 0, 60);
             return b.finish(SimpleSidebar::tr("Siegel «Top»"));
         }},
        {"sticker-corner-sale", [] { return SimpleSidebar::tr("Eckband «Sale»"); }, "corner banner sale ribbon",
         [](B& b) {
             b.put(b.poly({{28, 0}, {60, 0}, {100, 40}, {100, 72}}), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("SALE"), 72, 28, 9, 30, b.c.light, 45, 60);
             return b.finish(SimpleSidebar::tr("Eckband «Sale»"));
         }},
        {"sticker-corner-new", [] { return SimpleSidebar::tr("Ecke «Neu»"); }, "corner new triangle",
         [](B& b) {
             b.put(b.poly({{0, 0}, {100, 0}, {0, 100}}), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("NEU"), 27, 27, 13, 46, b.c.light, -45, 60);
             return b.finish(SimpleSidebar::tr("Ecke «Neu»"));
         }},
        {"sticker-hello", [] { return SimpleSidebar::tr("Sprechblase «Hallo!»"); }, "speech bubble hello hi",
         [](B& b) {
             b.put(b.perfectShape(QObject::tr("Abgerundete Legende"), 0, 0, 100, 56), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("Hallo!"), 50, 28, 17, 76, b.c.light);
             return b.finish(SimpleSidebar::tr("Sprechblase «Hallo!»"));
         }},
        {"sticker-thought", [] { return SimpleSidebar::tr("Gedankenblase"); }, "thought bubble think cloud",
         [](B& b) {
             b.put(b.perfectShape(QObject::tr("Gedankenblase"), 0, 0, 100, 60), b.both(b.c.light, b.c.primary, 1.8));
             b.text(SimpleSidebar::tr("Hmm …"), 50, 30, 13, 60, b.c.primary);
             return b.finish(SimpleSidebar::tr("Gedankenblase"));
         }},
        {"sticker-wow", [] { return SimpleSidebar::tr("Explosion «Wow!»"); }, "wow bang burst comic",
         [](B& b) {
             b.put(b.perfectShape(QObject::tr("Explosion"), 0, 0, 100, 84), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("WOW!"), 50, 43, 18, 52, b.c.light, -8);
             return b.finish(SimpleSidebar::tr("Explosion «Wow!»"));
         }},
        {"sticker-question", [] { return SimpleSidebar::tr("Sprechblase «Fragen?»"); }, "speech bubble question ask",
         [](B& b) {
             b.put(b.perfectShape(QObject::tr("Rechteckige Legende"), 0, 0, 100, 52), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("Fragen?"), 50, 26, 15, 76, b.c.light);
             return b.finish(SimpleSidebar::tr("Sprechblase «Fragen?»"));
         }},
        {"sticker-welcome", [] { return SimpleSidebar::tr("Wellenband «Willkommen»"); }, "welcome wave banner",
         [](B& b) {
             b.put(b.perfectShape(QObject::tr("Wellenband"), 0, 0, 100, 36), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("Willkommen"), 50, 18, 14, 78, b.c.light);
             return b.finish(SimpleSidebar::tr("Wellenband «Willkommen»"));
         }},
        {"sticker-birthday", [] { return SimpleSidebar::tr("Siegel «Alles Gute!»"); }, "birthday congratulations happy",
         [](B& b) {
             b.put(b.circle(50, 50, 50), Builder::fill(b.c.primary));
             b.put(b.circle(50, 50, 43), b.line(b.c.light, 1.0, 6));
             b.put(b.star(31, 24, 5, 5, 53), Builder::fill(b.c.light));
             b.put(b.star(50, 19, 6.5, 5, 53), Builder::fill(b.c.light));
             b.put(b.star(69, 24, 5, 5, 53), Builder::fill(b.c.light));
             b.text(SimpleSidebar::tr("Alles\nGute!"), 50, 56, 30, 70, b.c.light);
             return b.finish(SimpleSidebar::tr("Siegel «Alles Gute!»"));
         }},
        {"sticker-congrats", [] { return SimpleSidebar::tr("Etikett «Herzlichen Glückwunsch»"); }, "congratulations congrats",
         [](B& b) {
             b.put(b.rect(0, 0, 100, 44, 22), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("Herzlichen\nGlückwunsch"), 50, 22, 24, 74, b.c.light);
             return b.finish(SimpleSidebar::tr("Etikett «Herzlichen Glückwunsch»"));
         }},
        {"sticker-today", [] { return SimpleSidebar::tr("Schild «Nur heute»"); }, "today only offer",
         [](B& b) {
             b.put(b.rect(0, 0, 100, 32, 3), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("NUR HEUTE"), 50, 16, 11, 82, b.c.light, 0, 60);
             return b.finish(SimpleSidebar::tr("Schild «Nur heute»"), -6);
         }},
        {"sticker-last-chance", [] { return SimpleSidebar::tr("Rahmen «Letzte Chance»"); }, "last chance hurry",
         [](B& b) {
             b.put(b.rect(1, 1, 98, 32, 16), b.both(b.c.light, b.c.primary, 2.2));
             b.text(SimpleSidebar::tr("LETZTE CHANCE"), 50, 17, 9, 80, b.c.primary, 0, 50);
             return b.finish(SimpleSidebar::tr("Rahmen «Letzte Chance»"));
         }},
        {"sticker-quality", [] { return SimpleSidebar::tr("Siegel «Qualität»"); }, "quality seal premium award",
         [](B& b) {
             seal(b, 50, 36, 6);
             b.put(b.circle(50, 50, 40), b.line(b.c.light, 1.4));
             b.put(b.circle(50, 50, 36.5), b.line(b.c.light, 0.6));
             for (int i = -1; i <= 1; ++i)
                 b.put(b.star(50 + i * 11, 33, 4.5, 5, 53), Builder::fill(b.c.light));
             b.text(SimpleSidebar::tr("QUALITÄT"), 50, 54, 9.5, 60, b.c.light, 0, 60);
             b.put(b.rect(30, 63.5, 40, 1.2), Builder::fill(b.c.light));
             return b.finish(SimpleSidebar::tr("Siegel «Qualität»"));
         }},
        {"sticker-bio", [] { return SimpleSidebar::tr("Siegel «Bio»"); }, "organic bio eco leaf",
         [](B& b) {
             b.put(b.circle(50, 50, 50), Builder::fill(b.c.primary));
             QPainterPath leaf;
             leaf.moveTo(50, 40);
             leaf.cubicTo(36, 33, 38, 18, 52, 12);
             leaf.cubicTo(64, 22, 62, 34, 50, 40);
             leaf.closeSubpath();
             b.put(b.path(leaf), Builder::fill(b.c.light));
             b.text(SimpleSidebar::tr("BIO"), 50, 62, 19, 56, b.c.light, 0, 60);
             return b.finish(SimpleSidebar::tr("Siegel «Bio»"));
         }},
        {"sticker-vegan", [] { return SimpleSidebar::tr("Siegel «Vegan»"); }, "vegan plant based leaf",
         [](B& b) {
             b.put(b.circle(50, 50, 48), b.both(b.c.light, b.c.primary, 4.0));
             QPainterPath leaf;
             leaf.moveTo(50, 33);
             leaf.cubicTo(40, 28, 41, 17, 51, 13);
             leaf.cubicTo(60, 20, 59, 29, 50, 33);
             leaf.closeSubpath();
             b.put(b.path(leaf), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("VEGAN"), 50, 56, 13, 62, b.c.primary, 0, 60);
             return b.finish(SimpleSidebar::tr("Siegel «Vegan»"));
         }},
        {"sticker-handmade", [] { return SimpleSidebar::tr("Stempel «Handgemacht»"); }, "handmade stamp crafted",
         [](B& b) {
             b.put(b.circle(50, 50, 48), b.line(b.c.primary, 2.2));
             b.put(b.circle(50, 50, 42), b.line(b.c.primary, 0.8, 6));
             b.text(SimpleSidebar::tr("HANDGEMACHT"), 50, 47, 7.5, 70, b.c.primary, 0, 40);
             b.put(b.perfectShape(QObject::tr("Herz"), 44, 58, 12, 10.8), Builder::fill(b.c.primary));
             return b.finish(SimpleSidebar::tr("Stempel «Handgemacht»"), -6);
         }},
        {"sticker-half", [] { return SimpleSidebar::tr("Explosion −50 %"); }, "discount half price sale minus 50",
         [](B& b) {
             b.put(b.star(50, 50, 50, 20, 20), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("−50 %"), 50, 50, 20, 62, b.c.light, -8);
             return b.finish(SimpleSidebar::tr("Explosion −50 %"));
         }},
        {"sticker-novelty", [] { return SimpleSidebar::tr("Etikett «Neuheit»"); }, "novelty new arrival outline",
         [](B& b) {
             b.put(b.rect(1.5, 1.5, 97, 31, 15.5), b.line(b.c.primary, 2.6));
             b.text(SimpleSidebar::tr("NEUHEIT"), 50, 17, 11, 70, b.c.primary, 0, 80);
             return b.finish(SimpleSidebar::tr("Etikett «Neuheit»"));
         }},
        {"sticker-soldout", [] { return SimpleSidebar::tr("Stempel «Ausverkauft»"); }, "sold out stamp",
         [](B& b) {
             b.put(b.rect(0, 0, 100, 30, 3), Builder::fill(b.c.primary));
             b.put(b.rect(3, 3, 94, 24, 2), b.line(b.c.light, 0.8));
             b.text(SimpleSidebar::tr("AUSVERKAUFT"), 50, 15, 9, 82, b.c.light, 0, 50);
             return b.finish(SimpleSidebar::tr("Stempel «Ausverkauft»"), -12);
         }},
        {"sticker-shipping", [] { return SimpleSidebar::tr("Pfeil «Gratis Versand»"); }, "free shipping delivery arrow",
         [](B& b) {
             b.put(b.poly({{0, 0}, {82, 0}, {100, 17}, {82, 34}, {0, 34}}), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("GRATIS VERSAND"), 44, 17, 8.5, 74, b.c.light, 0, 40);
             return b.finish(SimpleSidebar::tr("Pfeil «Gratis Versand»"));
         }},
        {"sticker-info", [] { return SimpleSidebar::tr("Kreis «Info»"); }, "info information i",
         [](B& b) {
             b.put(b.circle(50, 50, 50), Builder::fill(b.c.primary));
             b.put(b.circle(50, 26, 7.5), Builder::fill(b.c.light));
             b.put(b.rect(43.5, 40, 13, 38, 6.5), Builder::fill(b.c.light));
             b.text(SimpleSidebar::tr("Info"), 50, 89, 7, 30, b.c.light);
             return b.finish(SimpleSidebar::tr("Kreis «Info»"));
         }},
        {"sticker-attention", [] { return SimpleSidebar::tr("Warnung «Achtung»"); }, "attention warning caution triangle",
         [](B& b) {
             QPainterPath tri;
             tri.moveTo(50, 4);
             tri.lineTo(96, 80);
             tri.lineTo(4, 80);
             tri.closeSubpath();
             b.put(b.path(tri), b.both(b.c.primary, b.c.primary, 6));
             b.put(b.rect(46, 28, 8, 30, 4), Builder::fill(b.c.light));
             b.put(b.circle(50, 68, 4.5), Builder::fill(b.c.light));
             b.text(SimpleSidebar::tr("ACHTUNG"), 50, 94, 9, 70, b.c.primary, 0, 60);
             return b.finish(SimpleSidebar::tr("Warnung «Achtung»"));
         }},
        {"sticker-coupon", [] { return SimpleSidebar::tr("Gutschein"); }, "coupon voucher ticket",
         [](B& b) {
             QPainterPath ticket;
             ticket.addRoundedRect(QRectF(0, 0, 100, 44), 4, 4);
             QPainterPath notches;
             notches.addEllipse(QPointF(0, 22), 6, 6);
             notches.addEllipse(QPointF(100, 22), 6, 6);
             b.put(b.path(ticket.subtracted(notches)), Builder::fill(b.c.primary));
             QPainterPath dash;
             dash.moveTo(28, 6);
             dash.lineTo(28, 38);
             b.put(b.path(dash), b.line(b.c.light, 0.8, 6));
             b.put(b.star(16, 22, 6, 5, 53), Builder::fill(b.c.light));
             b.text(SimpleSidebar::tr("GUTSCHEIN"), 62, 22, 9.5, 50, b.c.light, 0, 60);
             return b.finish(SimpleSidebar::tr("Gutschein"));
         }},
        {"sticker-reserved", [] { return SimpleSidebar::tr("Schild «Reserviert»"); }, "reserved table sign",
         [](B& b) {
             b.put(b.rect(1, 1, 98, 30, 6), b.both(b.c.light, b.c.primary, 2.0));
             b.text(SimpleSidebar::tr("RESERVIERT"), 50, 16, 9.5, 78, b.c.primary, 0, 60);
             return b.finish(SimpleSidebar::tr("Schild «Reserviert»"));
         }},
        {"sticker-like", [] { return SimpleSidebar::tr("Sprechblase «Gefällt mir»"); }, "like love heart social",
         [](B& b) {
             b.put(b.perfectShape(QObject::tr("Abgerundete Legende"), 0, 0, 100, 44), Builder::fill(b.c.primary));
             b.put(b.perfectShape(QObject::tr("Herz"), 9, 14, 17, 15.3), Builder::fill(b.c.light));
             b.text(SimpleSidebar::tr("Gefällt mir"), 60, 22, 11, 60, b.c.light);
             return b.finish(SimpleSidebar::tr("Sprechblase «Gefällt mir»"));
         }},
        {"sticker-follow", [] { return SimpleSidebar::tr("Etikett «Folgen Sie uns»"); }, "follow us social media",
         [](B& b) {
             b.put(b.rect(0, 0, 100, 30, 15), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("Folgen Sie uns"), 50, 15, 10, 80, b.c.light);
             return b.finish(SimpleSidebar::tr("Etikett «Folgen Sie uns»"));
         }},
        {"sticker-save-date", [] { return SimpleSidebar::tr("Siegel «Save the Date»"); }, "save the date wedding invitation",
         [](B& b) {
             b.put(b.circle(50, 50, 49), b.both(b.c.light, b.c.primary, 2.0));
             b.put(b.circle(50, 50, 44), b.line(b.c.primary, 0.7));
             b.text(SimpleSidebar::tr("Save\nthe Date"), 50, 50, 30, 66, b.c.primary);
             return b.finish(SimpleSidebar::tr("Siegel «Save the Date»"));
         }},
        {"sticker-party", [] { return SimpleSidebar::tr("Explosion «Party!»"); }, "party celebration fun burst",
         [](B& b) {
             b.put(b.star(50, 50, 50, 14, 30), Builder::fill(b.c.primary));
             b.text(SimpleSidebar::tr("PARTY!"), 50, 50, 14, 58, b.c.light, 8, 20);
             return b.finish(SimpleSidebar::tr("Explosion «Party!»"));
         }},
        {"sticker-christmas", [] { return SimpleSidebar::tr("Siegel «Frohe Weihnachten»"); }, "merry christmas xmas",
         [](B& b) {
             b.put(b.circle(50, 50, 50), Builder::fill(b.c.primary));
             b.put(b.circle(50, 50, 44), b.line(b.c.light, 0.8, 6));
             b.put(b.star(50, 25, 9, 6, 70), Builder::fill(b.c.light));
             b.text(SimpleSidebar::tr("Frohe\nWeihnachten"), 50, 59, 22, 70, b.c.light);
             return b.finish(SimpleSidebar::tr("Siegel «Frohe Weihnachten»"));
         }},
        {"sticker-summer", [] { return SimpleSidebar::tr("Sonne «Sommer»"); }, "summer sun holiday",
         [](B& b) {
             b.put(b.star(50, 50, 50, 16, 40), Builder::fill(b.c.primary));
             b.put(b.circle(50, 50, 31), Builder::fill(b.c.light));
             b.text(SimpleSidebar::tr("SOMMER"), 50, 50, 9, 46, b.c.primary, 0, 40);
             return b.finish(SimpleSidebar::tr("Sonne «Sommer»"));
         }},
    };
    return list;
}

const StickerSpec* spec(const QString& id)
{
    for (const StickerSpec& s : specs())
        if (id == QLatin1String(s.id))
            return &s;
    return nullptr;
}

} // namespace

QStringList stickerIds()
{
    QStringList out;
    for (const StickerSpec& s : specs())
        out << QString::fromLatin1(s.id);
    return out;
}

QString stickerName(const QString& id)
{
    const StickerSpec* s = spec(id);
    return s ? s->name() : QString();
}

QString stickerKeywords(const QString& id)
{
    const StickerSpec* s = spec(id);
    return s ? QString::fromLatin1(s->keywords) + QStringLiteral(" sticker badge") : QString();
}

std::unique_ptr<GroupObject> makeSticker(const QString& id, double width, const ElementColors& colors)
{
    const StickerSpec* s = spec(id);
    if (!s)
        return {};
    Builder b(width, colors);
    return s->build(b);
}

QStringList stickerTexts(const QString& id)
{
    const StickerSpec* s = spec(id);
    if (!s)
        return {};
    ElementColors colors;
    colors.font = QStringLiteral("Sans Serif");
    Builder b(60.0, colors);
    s->build(b);
    QStringList out = b.texts;
    out.removeAll(QStringLiteral("!"));
    return out;
}

} // namespace vek::simple
