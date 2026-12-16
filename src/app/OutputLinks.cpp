// Links und Alternativtext in der Ausgabe (ROKA 15.12.2026): anklickbare Flächen im PDF (Annotation /Link bzw. pdfmark
// der Ghostscript-Stufe), <a>, <title> und aria-label in SVG und HTML
#include "Output.h"

#include "Document.h"
#include "Hyperlink.h"

#include <QRegularExpression>

#include <algorithm>
#include <cmath>

namespace vek::output {

namespace {

QString num(double v)
{
    return QString::number(v, 'f', 3);
}

QString xmlEscaped(const QString& text)
{
    QString out = text.toHtmlEscaped();
    out.replace(QLatin1Char('\n'), QLatin1Char(' '));
    return out;
}

QString svgPoints(const QPolygonF& quad, const QPointF& origin, double pxPerMm)
{
    QStringList points;
    for (int i = 0; i < std::min<qsizetype>(4, quad.size()); ++i) {
        const QPointF p = (quad[i] - origin) * pxPerMm;
        points << QStringLiteral("%1,%2").arg(QString::number(p.x(), 'f', 2), QString::number(p.y(), 'f', 2));
    }
    return points.join(QLatin1Char(' '));
}

} // namespace

QList<PdfLink> pdfLinks(const Document& doc, int page, const QList<NodeId>& only, const QPointF& offset, const QRectF& clip,
                        const std::function<std::optional<int>(int)>& targetPage)
{
    QList<PdfLink> out;
    for (const hyperlink::Area& a : hyperlink::linkAreas(doc, page, only)) {
        PdfLink link;
        if (const std::optional<int> target = hyperlink::pageIndex(a.url)) {
            link.page = targetPage ? targetPage(*target) : std::nullopt;
            if (!link.page)
                continue; // Zielseite nicht im PDF
        } else if (hyperlink::kind(a.url) == hyperlink::Kind::Invalid) {
            continue; // nie andere Schemata
        } else {
            link.url = a.url;
        }
        link.quad = a.quad.translated(offset);
        if (link.quad.size() > 4)
            link.quad.resize(4);
        if (!clip.isEmpty() && !clip.intersects(link.quad.boundingRect()))
            continue;
        link.contents = a.alt.isEmpty() ? hyperlink::displayText(a.url) : a.alt;
        out << link;
    }
    return out;
}

QString pdfUriString(const QString& url)
{
    // PDF verlangt für /URI 7-Bit-ASCII: alles andere als %XX (UTF-8), Klammern und Backslash maskiert
    QString out = QStringLiteral("(");
    for (const char c : url.toUtf8()) {
        const auto b = quint8(c);
        if (b <= 0x20 || b >= 0x7f)
            out += QStringLiteral("%%1").arg(int(b), 2, 16, QLatin1Char('0')).toUpper();
        else if (c == '(' || c == ')' || c == '\\')
            out += QStringLiteral("\\") + QLatin1Char(c);
        else
            out += QLatin1Char(c);
    }
    return out + QLatin1Char(')');
}

QString pdfTextString(const QString& text)
{
    QString hex = QStringLiteral("<FEFF");
    for (QChar c : text)
        hex += QStringLiteral("%1").arg(int(c.unicode()), 4, 16, QLatin1Char('0')).toUpper();
    return hex + QLatin1Char('>');
}

QString pdfLinkGeometry(const PdfLink& link, const std::function<QPointF(const QPointF&)>& toPdf, const QRectF& clip)
{
    if (link.quad.size() < 4)
        return {};
    QRectF mm = link.quad.boundingRect();
    if (!clip.isEmpty())
        mm = mm.intersected(clip);
    if (mm.width() <= 0.01 || mm.height() <= 0.01)
        return {};
    // /Rect: achsparallel, beschnitten; /QuadPoints: die genaue (schräge) Fläche, gegen den Uhrzeigersinn
    const QPointF a = toPdf(mm.topLeft()), b = toPdf(mm.bottomRight());
    QList<QPointF> q;
    for (int i = 3; i >= 0; --i) // unten links, unten rechts, oben rechts, oben links des Objekts
        q << toPdf(link.quad[i]);
    double area = 0;
    for (int i = 0; i < 4; ++i)
        area += q[i].x() * q[(i + 1) % 4].y() - q[(i + 1) % 4].x() * q[i].y();
    if (area < 0) // gespiegelt: Reihenfolge umdrehen
        std::reverse(q.begin(), q.end());
    QStringList quad;
    for (const QPointF& p : std::as_const(q))
        quad << num(p.x()) << num(p.y());
    QString out = QStringLiteral("/Rect [%1 %2 %3 %4] /QuadPoints [%5] /Border [0 0 0] /F 4")
                      .arg(num(std::min(a.x(), b.x())), num(std::min(a.y(), b.y())), num(std::max(a.x(), b.x())), num(std::max(a.y(), b.y())),
                           quad.join(QLatin1Char(' ')));
    if (!link.contents.isEmpty())
        out += QStringLiteral(" /Contents ") + pdfTextString(link.contents);
    return out;
}

QByteArray addSvgLinks(const QByteArray& svg, const Document& doc, int page, const QList<NodeId>& only, const QPointF& origin, double pxPerMm)
{
    const QList<hyperlink::Area> alts = hyperlink::altTextAreas(doc, page, only);
    const QList<hyperlink::Area> links = hyperlink::linkAreas(doc, page, only);
    if (alts.isEmpty() && links.isEmpty())
        return svg;
    QString text = QString::fromUtf8(svg);
    const qsizetype end = text.lastIndexOf(QLatin1String("</svg>"));
    if (end < 0)
        return svg;
    const bool xlink = text.left(2000).contains(QLatin1String("xmlns:xlink"));
    QString overlay = QStringLiteral("<g id=\"tangenta-links\">\n");
    // Alternativtexte (Bilder, Grafiken): unsichtbare Fläche mit Rolle «img», Beschreibung als aria-label und <title>
    for (const hyperlink::Area& a : alts) {
        if (!a.url.isEmpty())
            continue; // steht beim Link
        overlay += QStringLiteral("<g role=\"img\" aria-label=\"%1\"><title>%1</title><polygon points=\"%2\" fill=\"#000\" fill-opacity=\"0\" stroke=\"none\"/></g>\n")
                       .arg(xmlEscaped(a.alt), svgPoints(a.quad, origin, pxPerMm));
    }
    // Links obenauf, damit sie anklickbar sind
    for (const hyperlink::Area& a : links) {
        const hyperlink::Kind kind = hyperlink::kind(a.url);
        if (kind == hyperlink::Kind::Invalid)
            continue;
        const QString href = xmlEscaped(a.url);
        const QString label = xmlEscaped(a.alt.isEmpty() ? hyperlink::displayText(a.url) : a.alt);
        const QString target = kind == hyperlink::Kind::Web ? QStringLiteral(" target=\"_blank\"") : QString();
        overlay += QStringLiteral("<a href=\"%1\"%2%3 aria-label=\"%4\"><title>%4</title><polygon points=\"%5\" fill=\"#000\" fill-opacity=\"0\" stroke=\"none\"/></a>\n")
                       .arg(href, xlink ? QStringLiteral(" xlink:href=\"%1\"").arg(href) : QString(), target, label,
                            svgPoints(a.quad, origin, pxPerMm));
    }
    overlay += QStringLiteral("</g>\n");
    text.insert(end, overlay);
    return text.toUtf8();
}

} // namespace vek::output
