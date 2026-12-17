// «Einfach» › Elemente › Abzeichen und Sticker (ROKA 15.12.2026): eigene Entwürfe aus TANGENTA-Objekten, je eine Gruppe
// aus Formen und bearbeitbarem Text. Alles in der Hauptfarbe (GroupObject::accent) mit hellen bzw. dunklen Akzenten, damit
// eine neue Füllfarbe den ganzen Sticker umfärbt. Seit ROKA 17.12.2026 als Daten (data/elements-stickers.rcc,
// ElementData.h); hier nur noch die Texte, die nach Schrift und Sprache gesetzt werden (Grössen in Einheiten, 100 = Breite).
#include "SimpleElements.h"

#include "ElementData.h"
#include "GroupObject.h"
#include "TextObject.h"

#include <QJsonArray>
#include <QJsonObject>

#include <algorithm>
#include <functional>

namespace vek::simple {

namespace {

namespace ed = elementdata;

// Text mittig um (cx, cy): Höhe der Schrift (Glyphen) height, höchstens maxWidth breit; rotate in Grad (Bildschirm)
class TextMaker {
public:
    TextMaker(double width, const ElementColors& colors)
        : u(width / 100.0)
        , c(colors)
    {
    }
    const double u;
    const ElementColors& c;
    static Style fill(const Color& color)
    {
        Style s;
        s.fill = Fill::solid(color);
        s.stroke.reset();
        return s;
    }

    std::unique_ptr<TextObject> makeText(const QString& s, double cx, double cy, double height, double maxWidth, const Color& color,
                                         double rotate, double tracking, bool bold) const
    {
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
        return t;
    }
};

const ed::Entry* sticker(const QString& id)
{
    return ed::entry(QStringLiteral("stickers"), id);
}

} // namespace

QStringList stickerIds()
{
    QStringList out;
    for (const ed::Entry& e : ed::entries(QStringLiteral("stickers")))
        out << e.id;
    return out;
}

QString stickerName(const QString& id)
{
    const ed::Entry* e = sticker(id);
    return e ? e->name : QString();
}

QString stickerKeywords(const QString& id)
{
    const ed::Entry* e = sticker(id);
    return e ? e->keywords : QString();
}

std::unique_ptr<GroupObject> makeSticker(const QString& id, double width, const ElementColors& colors)
{
    std::unique_ptr<DrawObject> o = ed::make(QStringLiteral("stickers"), id, width, colors);
    if (!dynamic_cast<GroupObject*>(o.get()))
        return {};
    return std::unique_ptr<GroupObject>(static_cast<GroupObject*>(o.release()));
}

QStringList stickerTexts(const QString& id)
{
    QStringList out;
    std::function<void(const QJsonObject&)> walk = [&](const QJsonObject& node) {
        const QJsonObject op = node.value(QLatin1String("$op")).toObject();
        if (op.value(QLatin1String("kind")).toString() == QLatin1String("text"))
            out << ed::text(op.value(QLatin1String("s")));
        for (const QJsonValue c : node.value(QLatin1String("children")).toArray())
            walk(c.toObject());
    };
    walk(ed::objectTemplate(QStringLiteral("stickers"), id));
    out.removeAll(QStringLiteral("!"));
    return out;
}

std::unique_ptr<DrawObject> stickerPart(const QJsonObject& op, double width, const ElementColors& colors)
{
    if (op.value(QLatin1String("kind")).toString() != QLatin1String("text"))
        return {};
    TextMaker b(width, colors);
    return b.makeText(op.value(QLatin1String("s")).toString(), op.value(QLatin1String("cx")).toDouble(), op.value(QLatin1String("cy")).toDouble(),
                      op.value(QLatin1String("h")).toDouble(), op.value(QLatin1String("mw")).toDouble(),
                      Color::fromHex(op.value(QLatin1String("color")).toString()).value_or(colors.light), op.value(QLatin1String("rotate")).toDouble(),
                      op.value(QLatin1String("tracking")).toDouble(), op.value(QLatin1String("bold")).toBool(true));
}

} // namespace vek::simple
