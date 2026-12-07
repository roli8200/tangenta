#include "TableOfContents.h"

#include <QJsonArray>
#include <QObject>

namespace vek::toc {

QJsonObject Settings::toJson() const
{
    QJsonObject o;
    o[QStringLiteral("type")] = generatorType();
    QJsonArray list;
    for (const Level& l : levels)
        list << QJsonObject{{QStringLiteral("style"), l.style}, {QStringLiteral("level"), l.level}};
    o[QStringLiteral("levels")] = list;
    o[QStringLiteral("title")] = title;
    o[QStringLiteral("leader")] = leader;
    o[QStringLiteral("pageNumbers")] = pageNumbers;
    return o;
}

Settings Settings::fromJson(const QJsonObject& json)
{
    Settings s;
    for (const QJsonValue& v : json.value(QStringLiteral("levels")).toArray()) {
        const QJsonObject o = v.toObject();
        s.levels << Level{o.value(QStringLiteral("style")).toString(), std::clamp(o.value(QStringLiteral("level")).toInt(1), 1, 4)};
    }
    s.title = json.value(QStringLiteral("title")).toString();
    s.leader = json.value(QStringLiteral("leader")).toString(QStringLiteral("."));
    s.pageNumbers = json.value(QStringLiteral("pageNumbers")).toBool(true);
    return s;
}

int Settings::levelOf(const QString& style) const
{
    for (const Level& l : levels)
        if (l.style == style && !style.isEmpty())
            return l.level;
    return 0;
}

QList<Document::PlacedParagraph> entries(const Document& doc, const Settings& settings, NodeId exclude)
{
    QList<Document::PlacedParagraph> out;
    for (const Document::PlacedParagraph& p : doc.placedParagraphs())
        if (p.object != exclude && !p.text.isEmpty() && settings.levelOf(p.style) > 0)
            out << p;
    return out;
}

QList<TextParagraph> build(const QList<Document::PlacedParagraph>& list, const QList<QString>& anchors, const Settings& settings,
                           const CharFormat& base)
{
    QList<TextParagraph> out;
    if (!settings.title.isEmpty()) {
        TextParagraph t;
        CharFormat f = base;
        f.sizePt = base.sizePt * 1.5;
        f.bold = true;
        t.runs << TextRun{settings.title, f};
        t.spaceAfter = base.sizePt * 0.8;
        out << t;
    }
    for (int i = 0; i < list.size(); ++i) {
        const Document::PlacedParagraph& e = list[i];
        const int level = std::max(1, settings.levelOf(e.style));
        TextParagraph p;
        CharFormat f = base;
        f.bold = level == 1;
        p.indentLeft = (level - 1) * 6.0;
        p.spaceBefore = level == 1 && i > 0 ? base.sizePt * 0.5 : 0.0;
        p.keepFirst = p.keepLast = 1;
        QString text = e.text;
        const QString anchor = anchors.value(i);
        if (settings.pageNumbers && !anchor.isEmpty()) {
            text += QLatin1Char('\t') + TextObject::variableText(QStringLiteral("ref:") + anchor + QStringLiteral(":page"));
            p.rightTab = true;
            p.tabLeader = settings.leader;
        }
        p.runs << TextRun{text, f};
        out << p;
    }
    if (out.isEmpty()) {
        TextParagraph p;
        p.runs << TextRun{QObject::tr("(Keine Absätze mit den gewählten Absatzstilen)"), base};
        out << p;
    }
    return out;
}

} // namespace vek::toc
