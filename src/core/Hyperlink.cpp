#include "Hyperlink.h"

#include "Document.h"
#include "DrawObject.h"
#include "GroupObject.h"
#include "ImageObject.h"
#include "Page.h"
#include "TextFlow.h"
#include "TextObject.h"

#include <QObject>
#include <QRegularExpression>
#include <QTextBlock>
#include <QTextDocument>
#include <QUrl>

#include <functional>

namespace vek {

namespace hyperlink {

namespace {

const QRegularExpression& schemeRe()
{
    static const QRegularExpression re(QStringLiteral("^([A-Za-z][A-Za-z0-9+.-]*):"));
    return re;
}

const QRegularExpression& mailRe()
{
    // bewusst einfach: etwas@etwas.tld, ohne Leerzeichen
    static const QRegularExpression re(QStringLiteral("^[^\\s@<>()\\[\\]\"]+@[^\\s@<>()\\[\\]\"]+\\.[A-Za-z]{2,}$"));
    return re;
}

bool validWeb(const QString& url)
{
    const QUrl u(url, QUrl::StrictMode);
    if (!u.isValid() || (u.scheme() != QLatin1String("http") && u.scheme() != QLatin1String("https")))
        return false;
    const QString host = u.host();
    return host.contains(QLatin1Char('.')) || host == QLatin1String("localhost");
}

// Telefonnummer: Ziffern, Leerzeichen und + - / ( ) . ; mindestens drei Ziffern
QString phoneDigits(const QString& text)
{
    QString out;
    int digits = 0;
    for (int i = 0; i < text.size(); ++i) {
        const QChar c = text.at(i);
        if (c.isDigit()) {
            out += c;
            ++digits;
        } else if (c == QLatin1Char('+') && out.isEmpty()) {
            out += c;
        } else if (!(c.isSpace() || c == QLatin1Char('-') || c == QLatin1Char('/') || c == QLatin1Char('(') || c == QLatin1Char(')')
                     || c == QLatin1Char('.'))) {
            return {};
        }
    }
    return digits >= 3 ? out : QString();
}

QString web(QString text)
{
    if (!text.startsWith(QLatin1String("http://"), Qt::CaseInsensitive) && !text.startsWith(QLatin1String("https://"), Qt::CaseInsensitive))
        text.prepend(QStringLiteral("https://"));
    return validWeb(text) ? QUrl(text, QUrl::StrictMode).toString(QUrl::FullyEncoded) : QString();
}

QString mail(QString text)
{
    if (text.startsWith(QLatin1String("mailto:"), Qt::CaseInsensitive))
        text = text.mid(7);
    const QString address = text.section(QLatin1Char('?'), 0, 0);
    return mailRe().match(address).hasMatch() ? QStringLiteral("mailto:") + text : QString();
}

QString phone(QString text)
{
    if (text.startsWith(QLatin1String("tel:"), Qt::CaseInsensitive))
        text = text.mid(4);
    const QString digits = phoneDigits(text);
    return digits.isEmpty() ? QString() : QStringLiteral("tel:") + digits;
}

QString page(QString text)
{
    static const QRegularExpression re(QStringLiteral("^(?:#?(?:seite|page)-?)?\\s*(\\d+)$"), QRegularExpression::CaseInsensitiveOption);
    const QRegularExpressionMatch m = re.match(text);
    if (!m.hasMatch())
        return {};
    const int n = m.captured(1).toInt();
    return n >= 1 ? pageUrl(n - 1) : QString();
}

} // namespace

Kind kind(const QString& url)
{
    if (url.startsWith(QLatin1String("#seite-")))
        return pageIndex(url) ? Kind::Page : Kind::Invalid;
    if (url.startsWith(QLatin1String("mailto:"), Qt::CaseInsensitive))
        return Kind::Mail;
    if (url.startsWith(QLatin1String("tel:"), Qt::CaseInsensitive))
        return Kind::Phone;
    if (url.startsWith(QLatin1String("http://"), Qt::CaseInsensitive) || url.startsWith(QLatin1String("https://"), Qt::CaseInsensitive))
        return Kind::Web;
    return Kind::Invalid;
}

QString normalized(const QString& input, Kind as)
{
    const QString text = input.trimmed();
    if (text.isEmpty())
        return {};
    switch (as) {
    case Kind::Web: return web(text);
    case Kind::Mail: return mail(text);
    case Kind::Phone: return phone(text);
    case Kind::Page: return page(text);
    case Kind::Invalid: break;
    }
    // Selbst erkennen
    if (text.startsWith(QLatin1Char('#')))
        return page(text);
    if (const QRegularExpressionMatch m = schemeRe().match(text); m.hasMatch()) {
        const QString scheme = m.captured(1).toLower();
        if (scheme == QLatin1String("http") || scheme == QLatin1String("https"))
            return web(text);
        if (scheme == QLatin1String("mailto"))
            return mail(text);
        if (scheme == QLatin1String("tel"))
            return phone(text);
        // «www.x.ch:8080» hat auch einen Doppelpunkt; andere Schemata nie
        if (!text.contains(QLatin1Char('.')) || text.indexOf(QLatin1Char('.')) > text.indexOf(QLatin1Char(':')))
            return {};
    }
    if (mailRe().match(text).hasMatch())
        return mail(text);
    if (const QString digits = phoneDigits(text); !digits.isEmpty() && !text.contains(QLatin1Char('.')))
        return QStringLiteral("tel:") + digits;
    if (!text.contains(QLatin1Char(' ')) && text.contains(QLatin1Char('.')))
        return web(text);
    return {};
}

bool isValid(const QString& url)
{
    return !url.isEmpty() && normalized(url) == url;
}

QString displayText(const QString& url)
{
    switch (kind(url)) {
    case Kind::Mail: return QUrl::fromPercentEncoding(url.mid(7).section(QLatin1Char('?'), 0, 0).toUtf8());
    case Kind::Phone: return url.mid(4);
    case Kind::Page: return QObject::tr("Seite %1").arg(*pageIndex(url) + 1);
    case Kind::Web: return QUrl(url).toDisplayString();
    case Kind::Invalid: break;
    }
    return url;
}

std::optional<int> pageIndex(const QString& url)
{
    if (!url.startsWith(QLatin1String("#seite-")))
        return std::nullopt;
    bool ok = false;
    const int n = url.mid(7).toInt(&ok);
    if (!ok || n < 1)
        return std::nullopt;
    return n - 1;
}

QString pageUrl(int index)
{
    return QStringLiteral("#seite-%1").arg(index + 1);
}

std::optional<Found> trailingAddress(const QString& textBefore)
{
    int end = int(textBefore.size());
    int start = end;
    while (start > 0 && !textBefore.at(start - 1).isSpace())
        --start;
    // Satzzeichen und Klammern am Ende gehören nicht zur Adresse
    static const QString trailing = QStringLiteral(".,;:!?)]}»«\"'›‹”“’");
    while (end > start && trailing.contains(textBefore.at(end - 1)))
        --end;
    // öffnende Klammern und Anführungszeichen davor auch nicht
    static const QString leading = QStringLiteral("([{«»\"'‹›„“‘");
    while (start < end && leading.contains(textBefore.at(start)))
        ++start;
    if (end - start < 5)
        return std::nullopt;
    const QString word = textBefore.mid(start, end - start);
    QString url;
    if (word.startsWith(QLatin1String("http://"), Qt::CaseInsensitive) || word.startsWith(QLatin1String("https://"), Qt::CaseInsensitive)
        || word.startsWith(QLatin1String("www."), Qt::CaseInsensitive))
        url = web(word);
    else if (word.contains(QLatin1Char('@')))
        url = mail(word);
    if (url.isEmpty())
        return std::nullopt;
    return Found{start, end - start, url};
}

QPolygonF objectQuad(const DrawObject& o)
{
    if (const auto* text = node_cast<TextObject>(&o); text && text->exportableAsText())
        return o.transform().map(QPolygonF(text->frameRect()));
    const bool composite = node_cast<GroupObject>(&o) != nullptr || o.childCount() > 0;
    const QTransform& t = o.transform();
    if (!composite && !o.hasEnvelope() && !o.hasPathEffects() && !node_cast<TextObject>(&o) && !t.isIdentity()) {
        const QRectF local = o.localPath().boundingRect();
        if (!local.isEmpty())
            return t.map(QPolygonF(local));
    }
    return QPolygonF(o.boundingRect());
}

namespace {

// Sichtbare Objekte einer Seite wie in der PDF-Ausgabe: Masterseite und Seite, sichtbare druckbare Ebenen, ohne
// ausgeblendete; visit bekommt jedes Objekt, danach seinen Inhalt
void walkPage(const Document& doc, int index, const QList<NodeId>& only, const std::function<void(const DrawObject&)>& visit)
{
    if (index < 0 || index >= doc.pageCount())
        return;
    std::function<void(const Node&)> inner = [&](const Node& n) {
        for (int i = 0; i < n.childCount(); ++i)
            if (const auto* d = node_cast<DrawObject>(n.child(i)); d && !d->hidden()) {
                visit(*d);
                inner(*d);
            }
    };
    for (const Page* p : {&doc.masterPage(), &doc.page(index)})
        for (int l = 0; l < p->childCount(); ++l) {
            const auto* layer = node_cast<Layer>(p->child(l));
            if (!layer || !layer->visible() || !layer->printable())
                continue;
            for (int i = 0; i < layer->childCount(); ++i) {
                const auto* d = node_cast<DrawObject>(layer->child(i));
                if (!d || d->hidden() || (!only.isEmpty() && !only.contains(d->id())))
                    continue;
                visit(*d);
                inner(*d);
            }
        }
}

} // namespace

QList<Area> linkAreas(const Document& doc, int page, const QList<NodeId>& only)
{
    QList<Area> out;
    if (page < 0 || page >= doc.pageCount())
        return out;
    const TextObject::FieldScope fields(page + 1, doc.pageCount());
    walkPage(doc, page, only, [&](const DrawObject& o) {
        if (!o.hyperlink().isEmpty())
            out << Area{o.id(), o.hyperlink(), o.altText(), objectQuad(o)};
        const auto* text = node_cast<TextObject>(&o);
        if (!text)
            return;
        // Verkettet: der Text steht im ersten Rahmen, die Stellen dieses Rahmens kommen von dort
        const TextObject* head = text;
        int frame = 0;
        if (const QList<NodeId> chain = text->chain(); !chain.isEmpty()) {
            head = doc.findAs<TextObject>(chain.first());
            frame = int(chain.indexOf(text->id()));
            if (!head || frame < 0)
                return;
        }
        if (!head->hasTextLinks())
            return;
        if (!text->exportableAsText()) {
            // Text an Pfad oder mit Hülle: je Adresse das Rechteck um den ganzen Text
            QStringList urls;
            for (const TextParagraph& p : head->paragraphs())
                for (const TextRun& r : p.runs)
                    if (!r.format.hyperlink.isEmpty() && !urls.contains(r.format.hyperlink))
                        urls << r.format.hyperlink;
            for (const QString& url : std::as_const(urls))
                out << Area{o.id(), url, o.altText(), QPolygonF(o.boundingRect())};
            return;
        }
        for (const TextObject::LinkSpan& span : head->linkSpans())
            if (span.frame == frame)
                out << Area{o.id(), span.url, QString(), text->transform().map(QPolygonF(span.rect))};
    });
    return out;
}

QList<Area> altTextAreas(const Document& doc, int page, const QList<NodeId>& only)
{
    QList<Area> out;
    walkPage(doc, page, only, [&](const DrawObject& o) {
        if (!o.altText().trimmed().isEmpty())
            out << Area{o.id(), o.hyperlink(), o.altText().trimmed(), objectQuad(o)};
    });
    return out;
}

QList<NodeId> imagesWithoutAltText(const Document& doc, int page)
{
    QList<NodeId> out;
    walkPage(doc, page, {}, [&](const DrawObject& o) {
        if (!node_cast<ImageObject>(&o) || !o.altText().trimmed().isEmpty())
            return;
        // Beschreibung an der Gruppe oder am Bildrahmen gilt für das Bild darin
        for (const Node* n = o.parent(); n; n = n->parent())
            if (const auto* d = node_cast<DrawObject>(n); d && !d->altText().trimmed().isEmpty())
                return;
        out << o.id();
    });
    return out;
}

} // namespace hyperlink

// --- Verlinkte Textstellen (TextObject) -----------------------------------------------------------------------

bool TextObject::hasTextLinks() const
{
    for (const TextParagraph& p : m_paragraphs)
        for (const TextRun& r : p.runs)
            if (!r.format.hyperlink.isEmpty())
                return true;
    return false;
}

QList<TextObject::LinkSpan> TextObject::linkSpans() const
{
    QList<LinkSpan> out;
    if (!hasTextLinks() || !exportableAsText() || isFollower())
        return out;
    // Gleicher Satz wie beim Zeichnen (mit Trennstellen), die Stellen über die Anker des QTextDocument
    const std::unique_ptr<QTextDocument> doc = toDocument(true);
    QList<QSizeF> frames;
    if (m_kind == Kind::Paragraph)
        frames << m_frame << m_followerSizes;
    const TextFlow flow(*doc, frames, m_kind == Kind::Paragraph, flowGrids(), flowOptions());
    struct Range {
        QString url;
        int from, to;
    };
    QList<Range> ranges;
    for (QTextBlock block = doc->begin(); block.isValid(); block = block.next())
        for (auto it = block.begin(); !it.atEnd(); ++it) {
            const QTextFragment fr = it.fragment();
            if (!fr.isValid() || !fr.charFormat().isAnchor() || fr.charFormat().anchorHref().isEmpty())
                continue;
            const QString url = fr.charFormat().anchorHref();
            const int from = fr.position(), to = fr.position() + fr.length();
            if (!ranges.isEmpty() && ranges.last().url == url && ranges.last().to == from)
                ranges.last().to = to; // Stücke mit anderem Format, gleicher Link
            else
                ranges << Range{url, from, to};
        }
    for (int f = 0; f < flow.frameCount(); ++f)
        for (const Range& r : std::as_const(ranges))
            for (const QPolygonF& poly : flow.selection(f, r.from, r.to).toSubpathPolygons()) {
                const QRectF rect = poly.boundingRect();
                if (rect.width() > 0.01 && rect.height() > 0.01)
                    out << LinkSpan{r.url, f, rect};
            }
    return out;
}

} // namespace vek
