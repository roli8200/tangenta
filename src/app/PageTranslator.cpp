#include "PageTranslator.h"

#include "Ai.h"
#include "ClaudeCode.h"
#include "Languages.h"
#include "Serialization.h"
#include "TableObject.h"
#include "TextObject.h"

#include <QCoreApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLocale>
#include <QRegularExpression>

#include <functional>

namespace vek {

namespace {

QString toWire(QString text)
{
    // Textvariablen als {VAR:Angabe} (die KI lässt geschweifte Felder stehen)
    for (const QString& spec : TextObject::variableSpecs(text))
        text.replace(TextObject::variableText(spec), QStringLiteral("{VAR:") + spec + QLatin1Char('}'));
    text.replace(QChar(TextObject::kPageNumberField), QStringLiteral("{PAGE}"));
    text.replace(QChar(TextObject::kPageCountField), QStringLiteral("{PAGES}"));
    return text;
}

QString fromWire(QString text)
{
    static const QRegularExpression var(QStringLiteral("\\{VAR:([^{}]*)\\}"));
    for (QRegularExpressionMatchIterator it = var.globalMatch(text); it.hasNext();) {
        const QRegularExpressionMatch m = it.next();
        text.replace(m.captured(0), TextObject::variableText(m.captured(1)));
    }
    text.replace(QStringLiteral("{PAGES}"), QString(QChar(TextObject::kPageCountField)));
    text.replace(QStringLiteral("{PAGE}"), QString(QChar(TextObject::kPageNumberField)));
    return text;
}

// Absatz als Text; mehrere Läufe mit eigenem Format als <1>…</1><2>…</2> (Nummer = Lauf, ab 1)
QString paragraphText(const TextParagraph& paragraph)
{
    QList<int> filled;
    for (int i = 0; i < paragraph.runs.size(); ++i)
        if (!paragraph.runs[i].text.isEmpty())
            filled << i;
    if (filled.size() <= 1)
        return filled.isEmpty() ? QString() : toWire(paragraph.runs[filled.first()].text);
    QString out;
    for (int i : std::as_const(filled))
        out += QStringLiteral("<%1>%2</%1>").arg(i + 1).arg(toWire(paragraph.runs[i].text));
    return out;
}

TextParagraph translatedParagraph(const TextParagraph& source, const QString& translation)
{
    TextParagraph out = source;
    out.runs.clear();
    static const QRegularExpression tag(QStringLiteral("<(\\d+)>(.*?)</\\1>"), QRegularExpression::DotMatchesEverythingOption);
    int dominant = 0;
    for (int i = 0; i < source.runs.size(); ++i)
        if (source.runs[i].text.size() > source.runs[dominant].text.size())
            dominant = i;
    int pos = 0;
    auto add = [&](const QString& text, int runIndex) {
        if (text.isEmpty())
            return;
        const CharFormat& format = source.runs.value(runIndex, source.runs.value(dominant)).format;
        if (!out.runs.isEmpty() && out.runs.last().format == format)
            out.runs.last().text += text;
        else
            out.runs.append(TextRun{text, format});
    };
    auto it = tag.globalMatch(translation);
    bool tagged = false;
    while (it.hasNext()) {
        const QRegularExpressionMatch m = it.next();
        tagged = true;
        // Text zwischen den Markierungen gehört zum vorherigen Lauf (oder zum ersten)
        const int before = out.runs.isEmpty() ? dominant : -1;
        const QString between = fromWire(translation.mid(pos, m.capturedStart() - pos));
        if (before >= 0)
            add(between, before);
        else if (!between.isEmpty())
            out.runs.last().text += between;
        add(fromWire(m.captured(2)), m.captured(1).toInt() - 1);
        pos = m.capturedEnd();
    }
    const QString rest = fromWire(translation.mid(pos));
    // Ohne Markierungen im Format des längsten Laufs; Text nach der letzten Markierung im Format, mit dem der Absatz
    // im Original endet (meist der Satzpunkt)
    int last = int(source.runs.size()) - 1;
    while (last > 0 && source.runs[last].text.isEmpty())
        --last;
    add(rest, tagged ? last : dominant);
    if (out.runs.isEmpty())
        out.runs.append(TextRun{QString(), source.runs.value(dominant).format});
    return out;
}

bool translatableCell(const QString& text)
{
    const QString t = text.trimmed();
    if (t.isEmpty() || t.startsWith(QLatin1Char('=')))
        return false;
    bool number = false;
    QLocale::c().toDouble(QString(t).remove(QLatin1Char('\'')).replace(QLatin1Char(','), QLatin1Char('.')), &number);
    return !number;
}

void walk(const Node& node, const std::function<void(const Node&)>& fn)
{
    fn(node);
    for (int i = 0; i < node.childCount(); ++i)
        walk(*node.child(i), fn);
}

QString englishName(const QString& code)
{
    const QLocale locale(QString(code).replace(QLatin1Char('-'), QLatin1Char('_')));
    QString name = QLocale::languageToString(locale.language());
    if (code.contains(QLatin1Char('-')))
        name += QStringLiteral(" (%1)").arg(QLocale::territoryToString(locale.territory()));
    return name;
}

} // namespace

QList<PageTranslator::Item> PageTranslator::collect(const Page& page, const QSet<NodeId>& only)
{
    QList<Item> items;
    walk(page, [&items, &only](const Node& n) {
        if (!only.isEmpty() && !only.contains(n.id()))
            return;
        if (const auto* t = node_cast<TextObject>(&n)) {
            // Folgerahmen einer Kette tragen keinen eigenen Text
            if (t->isFollower())
                return;
            const QList<TextParagraph>& paragraphs = t->paragraphs();
            for (int p = 0; p < paragraphs.size(); ++p)
                if (const QString text = paragraphText(paragraphs[p]); !text.trimmed().isEmpty())
                    items << Item{QStringLiteral("t%1:%2").arg(t->id()).arg(p), text};
        } else if (const auto* table = node_cast<TableObject>(&n)) {
            for (int r = 0; r < table->rows(); ++r)
                for (int c = 0; c < table->columns(); ++c)
                    if (const QString text = table->cell(r, c).text; translatableCell(text))
                        items << Item{QStringLiteral("c%1:%2:%3").arg(table->id()).arg(r).arg(c), text};
        }
    });
    return items;
}

QString PageTranslator::systemPrompt(const QString& fromCode, const QString& toCode)
{
    return QStringLiteral(
               "You are a professional translator for printed layouts (brochures, songbooks, posters). Translate every "
               "text from %1 to %2. Keep the meaning, tone and register; keep names, numbers and units. Texts may contain "
               "markup like <1>...</1><2>...</2> that marks formatted parts: keep each tag pair around the words that "
               "correspond to it in the translation. Keep every placeholder in curly braces unchanged, such as {PAGE}, "
               "{PAGES} or mail-merge fields like {Name}. Keep line "
               "breaks. Answer with nothing but one JSON object that maps every key to its translation.")
        .arg(englishName(fromCode), englishName(toCode));
}

QString PageTranslator::request(const QList<Item>& items)
{
    QJsonArray array;
    for (const Item& item : items)
        array.append(QJsonObject{{QStringLiteral("key"), item.key}, {QStringLiteral("text"), item.text}});
    return QStringLiteral("Translate these texts (in reading order). Reply as {\"key\": \"translation\", ...}:\n")
           + QString::fromUtf8(QJsonDocument(array).toJson(QJsonDocument::Indented));
}

Editor::PageTranslation PageTranslator::parse(const Page& source, const QString& reply, QString* error)
{
    Editor::PageTranslation result;
    // JSON aus der Antwort holen (auch mit Erklärung oder Codeblock drumherum)
    const qsizetype open = reply.indexOf(QLatin1Char('{'));
    const qsizetype close = reply.lastIndexOf(QLatin1Char('}'));
    QJsonParseError parseError;
    const QJsonObject map = open >= 0 && close > open
                                ? QJsonDocument::fromJson(reply.mid(open, close - open + 1).toUtf8(), &parseError).object()
                                : QJsonObject();
    if (map.isEmpty()) {
        if (error)
            *error = tr("Die Antwort der KI enthält keine Übersetzungen.");
        return result;
    }
    QHash<NodeId, const Node*> nodes;
    walk(source, [&nodes](const Node& n) { nodes.insert(n.id(), &n); });
    static const QRegularExpression textKey(QStringLiteral("^t(\\d+):(\\d+)$"));
    static const QRegularExpression cellKey(QStringLiteral("^c(\\d+):(\\d+):(\\d+)$"));
    for (auto it = map.begin(); it != map.end(); ++it) {
        const QString translation = it.value().toString();
        if (const QRegularExpressionMatch m = textKey.match(it.key()); m.hasMatch()) {
            const auto* t = node_cast<TextObject>(nodes.value(m.captured(1).toULongLong()));
            const int p = m.captured(2).toInt();
            if (!t || p >= t->paragraphs().size())
                continue;
            if (!result.texts.contains(t->id()))
                result.texts.insert(t->id(), t->paragraphs());
            QList<TextParagraph>& paragraphs = result.texts[t->id()];
            paragraphs[p] = translatedParagraph(t->paragraphs()[p], translation);
        } else if (const QRegularExpressionMatch c = cellKey.match(it.key()); c.hasMatch()) {
            const auto* table = node_cast<TableObject>(nodes.value(c.captured(1).toULongLong()));
            if (table)
                result.cells[table->id()].insert({c.captured(2).toInt(), c.captured(3).toInt()}, translation);
        }
    }
    if (result.texts.isEmpty() && result.cells.isEmpty() && error)
        *error = tr("Die Antwort der KI passt nicht zu den Texten der Seite.");
    return result;
}

PageTranslator::PageTranslator(QObject* parent) : QObject(parent)
{
}

PageTranslator::~PageTranslator()
{
    abort();
}

bool PageTranslator::busy() const
{
    return (m_provider && m_provider->busy()) || (m_claude && m_claude->busy());
}

void PageTranslator::abort()
{
    if (m_provider) {
        m_provider->abort();
        m_provider->deleteLater();
    }
    if (m_claude) {
        m_claude->abort();
        m_claude->deleteLater();
    }
}

void PageTranslator::translate(const Page& source, const QString& fromCode, const QString& toCode, const QSet<NodeId>& only)
{
    abort();
    std::unique_ptr<Node> copy = serial::fromJson(serial::toJson(source, serial::Ids::Keep), serial::Ids::Keep);
    m_snapshot.reset(dynamic_cast<Page*>(copy.release()));
    if (!m_snapshot) {
        emit failed(QCoreApplication::translate("vek::PageTranslator", "Die Seite lässt sich nicht lesen."));
        return;
    }
    const QList<Item> items = collect(*m_snapshot, only);
    if (items.isEmpty()) {
        // Nichts zu übersetzen: Seite gilt so als übersetzt
        emit finished({});
        return;
    }
    const QString system = systemPrompt(fromCode, toCode);
    const QString question = request(items);
    const ai::Account account = ai::currentAccount();
    if (account.kind == QLatin1String("claude_code")) {
        m_claude = new ClaudeCode(this);
        connect(m_claude, &ClaudeCode::finished, this, [this](const QString& answer, const QString&, int, int) { done(answer); });
        connect(m_claude, &ClaudeCode::failed, this, &PageTranslator::failed);
        ClaudeCode::Request options;
        options.system = system;
        options.model = account.model;
        options.keepSession = false;
        m_claude->ask(question, options);
        return;
    }
    m_provider = ai::Provider::create(account, this);
    if (!m_provider) {
        emit failed(QCoreApplication::translate("vek::PageTranslator", "Kein KI-Zugang eingerichtet. Unter Extras > Optionen > Global > KI einen Zugang anlegen."));
        return;
    }
    connect(m_provider, &ai::Provider::done, this, [this](const ai::Reply& reply) { done(reply.text); });
    connect(m_provider, &ai::Provider::failed, this, &PageTranslator::failed);
    ai::Message message;
    message.role = ai::Message::Role::User;
    message.text = question;
    m_provider->round(system, {message}, {});
}

void PageTranslator::done(const QString& answer)
{
    if (!m_snapshot)
        return;
    QString error;
    const Editor::PageTranslation result = parse(*m_snapshot, answer, &error);
    if (result.texts.isEmpty() && result.cells.isEmpty()) {
        emit failed(error);
        return;
    }
    emit finished(result);
}

} // namespace vek
