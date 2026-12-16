#include "StyleSheet.h"

#include "DrawObject.h"

#include <QJsonArray>

namespace vek {

namespace {

// Zeichenformat und Absatzformat als JSON über einen Hilfstext (gleiche Schlüssel wie im Dokument)
QJsonObject charsToJson(const CharFormat& f)
{
    TextObject t(TextObject::Kind::Artistic);
    t.setPlainText(QStringLiteral("x"), f);
    QJsonObject o;
    t.writeProperties(o);
    return o.value(QStringLiteral("paragraphs")).toArray().first().toObject().value(QStringLiteral("runs")).toArray().first().toObject();
}

CharFormat charsFromJson(const QJsonObject& run)
{
    QJsonObject o;
    QJsonObject para;
    QJsonObject r = run;
    r[QStringLiteral("text")] = QStringLiteral("x");
    para[QStringLiteral("runs")] = QJsonArray{r};
    o[QStringLiteral("paragraphs")] = QJsonArray{para};
    TextObject t;
    t.readProperties(o);
    return t.paragraphs().first().runs.first().format;
}

QJsonObject paragraphToJson(const TextParagraph& p)
{
    TextObject t(TextObject::Kind::Paragraph, QSizeF(10, 10));
    TextParagraph copy = p;
    copy.runs = {TextRun{QStringLiteral("x"), CharFormat()}};
    t.setParagraphs({copy});
    QJsonObject o;
    t.writeProperties(o);
    QJsonObject po = o.value(QStringLiteral("paragraphs")).toArray().first().toObject();
    po.remove(QStringLiteral("runs"));
    return po;
}

TextParagraph paragraphFromJson(const QJsonObject& json)
{
    QJsonObject po = json;
    po[QStringLiteral("runs")] = QJsonArray{QJsonObject{{QStringLiteral("text"), QStringLiteral("x")}}};
    QJsonObject o;
    o[QStringLiteral("kind")] = QStringLiteral("paragraph");
    o[QStringLiteral("width")] = 10;
    o[QStringLiteral("height")] = 10;
    o[QStringLiteral("paragraphs")] = QJsonArray{po};
    TextObject t;
    t.readProperties(o);
    TextParagraph p = t.paragraphs().first();
    p.runs.clear();
    return p;
}

template <typename T>
const T* findByName(const QList<T>& list, const QString& name)
{
    for (const T& s : list)
        if (s.name == name)
            return &s;
    return nullptr;
}

} // namespace

const ParagraphStyle* StyleSheet::paragraph(const QString& name) const { return name.isEmpty() ? nullptr : findByName(paragraphs, name); }
const CharacterStyle* StyleSheet::character(const QString& name) const { return name.isEmpty() ? nullptr : findByName(characters, name); }
const ObjectStyle* StyleSheet::object(const QString& name) const { return name.isEmpty() ? nullptr : findByName(objects, name); }
const ColorStyle* StyleSheet::color(const QString& name) const { return name.isEmpty() ? nullptr : findByName(colors, name); }

QJsonObject StyleSheet::toJson() const
{
    QJsonArray p, c, o, k;
    for (const ParagraphStyle& s : paragraphs)
    {
        QJsonObject po{{QStringLiteral("name"), s.name}, {QStringLiteral("chars"), charsToJson(s.chars)},
                       {QStringLiteral("paragraph"), paragraphToJson(s.paragraph)}};
        if (!s.next.isEmpty())
            po[QStringLiteral("next")] = s.next;
        p << po;
    }
    for (const CharacterStyle& s : characters)
        c << QJsonObject{{QStringLiteral("name"), s.name}, {QStringLiteral("chars"), charsToJson(s.chars)}};
    for (const ObjectStyle& s : objects)
        o << QJsonObject{{QStringLiteral("name"), s.name}, {QStringLiteral("style"), s.style.toJson()}};
    for (const ColorStyle& s : colors)
        k << QJsonObject{{QStringLiteral("name"), s.name}, {QStringLiteral("color"), s.color.toHex()}};
    QJsonObject out;
    if (!p.isEmpty())
        out[QStringLiteral("paragraph")] = p;
    if (!c.isEmpty())
        out[QStringLiteral("character")] = c;
    if (!o.isEmpty())
        out[QStringLiteral("object")] = o;
    if (!k.isEmpty())
        out[QStringLiteral("color")] = k;
    return out;
}

StyleSheet StyleSheet::fromJson(const QJsonObject& json)
{
    StyleSheet sheet;
    for (const QJsonValue& v : json.value(QStringLiteral("paragraph")).toArray()) {
        const QJsonObject o = v.toObject();
        sheet.paragraphs << ParagraphStyle{o.value(QStringLiteral("name")).toString(), charsFromJson(o.value(QStringLiteral("chars")).toObject()),
                                           paragraphFromJson(o.value(QStringLiteral("paragraph")).toObject()),
                                           o.value(QStringLiteral("next")).toString()};
    }
    for (const QJsonValue& v : json.value(QStringLiteral("character")).toArray()) {
        const QJsonObject o = v.toObject();
        sheet.characters << CharacterStyle{o.value(QStringLiteral("name")).toString(), charsFromJson(o.value(QStringLiteral("chars")).toObject())};
    }
    for (const QJsonValue& v : json.value(QStringLiteral("object")).toArray()) {
        const QJsonObject o = v.toObject();
        sheet.objects << ObjectStyle{o.value(QStringLiteral("name")).toString(), Style::fromJson(o.value(QStringLiteral("style")).toObject())};
    }
    for (const QJsonValue& v : json.value(QStringLiteral("color")).toArray()) {
        const QJsonObject o = v.toObject();
        sheet.colors << ColorStyle{o.value(QStringLiteral("name")).toString(),
                                   Color::fromHex(o.value(QStringLiteral("color")).toString()).value_or(Color(0, 0, 0))};
    }
    return sheet;
}

void StyleSheet::applyCharacter(CharFormat& f, const QString& styleName) const
{
    const QString name = styleName; // kann auf f.style zeigen
    if (const CharacterStyle* s = character(name)) {
        f = s->chars;
        f.style = name;
        resolveColor(f);
    }
}

bool StyleSheet::resolveColor(CharFormat& f) const
{
    const ColorStyle* c = color(f.colorStyle);
    if (!c || f.color == c->color)
        return false;
    f.color = c->color;
    return true;
}

bool StyleSheet::syncColors()
{
    bool changed = false;
    for (ParagraphStyle& p : paragraphs)
        changed = resolveColor(p.chars) || changed;
    for (CharacterStyle& c : characters)
        changed = resolveColor(c.chars) || changed;
    return changed;
}

void StyleSheet::renameColorReferences(const QString& from, const QString& to)
{
    auto fix = [&](CharFormat& f) {
        if (!from.isEmpty() && f.colorStyle == from)
            f.colorStyle = to;
    };
    for (ParagraphStyle& p : paragraphs)
        fix(p.chars);
    for (CharacterStyle& c : characters)
        fix(c.chars);
}

void StyleSheet::applyParagraph(TextParagraph& p, const QString& styleName) const
{
    const QString name = styleName; // kann auf p.style zeigen
    const ParagraphStyle* s = paragraph(name);
    if (!s)
        return;
    const TextParagraph& d = s->paragraph;
    p.align = d.align;
    p.tabs = d.tabs;
    p.bullet = d.bullet;
    p.numbered = d.numbered;
    p.dropCap = d.dropCap;
    p.lineSpacing = d.lineSpacing;
    p.spaceBefore = d.spaceBefore;
    p.keepFirst = d.keepFirst;
    p.keepLast = d.keepLast;
    p.rightTab = d.rightTab;
    p.gridAlign = d.gridAlign;
    p.tabLeader = d.tabLeader;
    p.spaceAfter = d.spaceAfter;
    p.indentLeft = d.indentLeft;
    p.indentRight = d.indentRight;
    p.indentFirst = d.indentFirst;
    p.style = name;
    for (TextRun& r : p.runs) {
        // Läufe mit eigenem Zeichenstil behalten ihn, die übrigen bekommen die Schrift des Absatzstils
        if (character(r.format.style)) {
            applyCharacter(r.format, r.format.style);
        } else {
            r.format = s->chars;
            r.format.style.clear();
            resolveColor(r.format);
        }
    }
}

bool StyleSheet::restyle(DrawObject& object) const
{
    QJsonObject before;
    object.writeProperties(before);
    if (const ObjectStyle* s = this->object(object.objectStyle())) {
        Style style = s->style;
        object.setStyle(style);
    }
    if (const ColorStyle* c = color(object.fillColorStyle())) {
        Style style = object.style();
        style.fill = Fill::solid(c->color);
        object.setStyle(style);
    }
    if (const ColorStyle* c = color(object.strokeColorStyle())) {
        Style style = object.style();
        style.stroke = c->color;
        object.setStyle(style);
    }
    if (auto* text = dynamic_cast<TextObject*>(&object)) {
        text->applyToParagraphs([this](TextParagraph& p) {
            if (paragraph(p.style)) {
                applyParagraph(p, p.style);
            } else {
                for (TextRun& r : p.runs) {
                    applyCharacter(r.format, r.format.style);
                    resolveColor(r.format); // Textfarbe mit Farbstil, auch ohne Absatz- oder Zeichenstil
                }
            }
        });
    }
    QJsonObject after;
    object.writeProperties(after);
    return before != after;
}

bool StyleSheet::renameReferences(DrawObject& object, const QString& kind, const QString& from, const QString& to)
{
    bool changed = false;
    if (kind == QLatin1String("object") && object.objectStyle() == from) {
        object.setObjectStyle(to);
        changed = true;
    }
    if (kind == QLatin1String("color")) {
        if (object.fillColorStyle() == from) {
            object.setFillColorStyle(to);
            changed = true;
        }
        if (object.strokeColorStyle() == from) {
            object.setStrokeColorStyle(to);
            changed = true;
        }
        // Textfarben mit diesem Farbstil
        if (auto* text = dynamic_cast<TextObject*>(&object)) {
            bool hit = false;
            for (const TextParagraph& p : text->paragraphs())
                for (const TextRun& r : p.runs)
                    hit = hit || r.format.colorStyle == from;
            if (hit) {
                text->applyToParagraphs([&](TextParagraph& p) {
                    for (TextRun& r : p.runs)
                        if (r.format.colorStyle == from)
                            r.format.colorStyle = to;
                });
                changed = true;
            }
        }
    }
    if (auto* text = dynamic_cast<TextObject*>(&object); text && (kind == QLatin1String("paragraph") || kind == QLatin1String("character"))) {
        bool hit = false;
        for (const TextParagraph& p : text->paragraphs()) {
            hit = hit || (kind == QLatin1String("paragraph") && p.style == from);
            for (const TextRun& r : p.runs)
                hit = hit || (kind == QLatin1String("character") && r.format.style == from);
        }
        if (hit) {
            text->applyToParagraphs([&](TextParagraph& p) {
                if (kind == QLatin1String("paragraph") && p.style == from)
                    p.style = to;
                for (TextRun& r : p.runs)
                    if (kind == QLatin1String("character") && r.format.style == from)
                        r.format.style = to;
            });
            changed = true;
        }
    }
    return changed;
}

} // namespace vek
