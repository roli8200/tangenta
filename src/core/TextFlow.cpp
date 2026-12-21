#include "TextFlow.h"

#include "TextObject.h"

#include <QFontMetricsF>
#include <QGlyphRun>
#include <QRawFont>
#include <QTextBlock>
#include <QTextDocument>
#include <QTextLayout>

#include <algorithm>
#include <climits>
#include <cmath>

namespace {

// Text eines Absatzes für die Satzberechnung. Das schmale geschützte Leerzeichen (U+202F, französische Typografie vor
// ; ! ? und in «») fehlt in den meisten Schriften; Qt nimmt dann eine Ersatzschrift, die Zeile wird höher oder es
// erscheint ein Ersatzkästchen (Übersetzung der Vorlagen 08.12.). Dann gilt ein gewöhnliches geschütztes Leerzeichen,
// ohne dieses ein Leerzeichen. Gleiche Länge, Positionen bleiben; das Dokument behält das Zeichen.
QString layoutText(const QTextBlock& block)
{
    QString text = block.text();
    if (!text.contains(QChar(0x202F)))
        return text;
    const QList<QTextLayout::FormatRange> formats = block.textFormats();
    for (qsizetype i = 0; i < text.size(); ++i) {
        if (text.at(i).unicode() != 0x202F)
            continue;
        QFont font = block.charFormat().font();
        for (const QTextLayout::FormatRange& r : formats)
            if (i >= r.start && i < r.start + r.length)
                font = r.format.font();
        const QRawFont raw = QRawFont::fromFont(font);
        if (!raw.isValid() || raw.supportsCharacter(QChar(0x202F)))
            continue;
        text[i] = raw.supportsCharacter(QChar(0x00A0)) ? QChar(0x00A0) : QChar(QLatin1Char(' '));
    }
    return text;
}

} // namespace

namespace vek {

namespace {

constexpr double kUnbounded = 1e7; // Layout-Einheiten, passt noch in QFixed
constexpr double kFitTolerance = 0.5;

int frameOrder(int frame)
{
    return frame < 0 ? INT_MAX : frame;
}

} // namespace

std::optional<std::pair<double, double>> TextFlow::freeSpan(const Region& r, double top, double bottom, double minimum) const
{
    const QPainterPath& obstacles = std::size_t(r.frame) < m_obstacles.size() ? m_obstacles[std::size_t(r.frame)] : QPainterPath();
    if (obstacles.isEmpty())
        return std::pair{r.x, r.width};
    // Besetzte Strecken: Teile der Hindernisse in diesem Streifen
    QPainterPath band;
    band.addRect(QRectF(r.x, top, r.width, std::max(1.0, bottom - top)));
    const QPainterPath hit = obstacles.intersected(band);
    std::vector<std::pair<double, double>> used;
    for (const QPolygonF& poly : hit.toSubpathPolygons()) {
        const QRectF b = poly.boundingRect();
        if (b.width() > 0.0)
            used.emplace_back(b.left(), b.right());
    }
    std::sort(used.begin(), used.end());
    double x = r.x;
    for (const auto& [a, b] : used) {
        if (a - x >= minimum)
            return std::pair{x, a - x};
        x = std::max(x, b);
    }
    if (r.x + r.width - x >= minimum)
        return std::pair{x, r.x + r.width - x};
    return std::nullopt;
}

TextFlow::TextFlow(const QTextDocument& doc, const QList<QSizeF>& frames, bool wrap, const QList<QList<double>>& grids,
                   const QList<FrameOptions>& options)
{
    const double u = TextObject::kUnitsPerMm;
    if (wrap) {
        for (const QSizeF& f : frames)
            m_frameSizes.emplace_back(std::max(1.0, f.width() * u), f.height() * u);
        // Spalten: jeder Rahmen wird in gleich breite Bereiche geteilt
        for (int i = 0; i < int(m_frameSizes.size()); ++i) {
            const FrameOptions o = options.value(i);
            const int n = std::clamp(o.columns, 1, 20);
            const double gutter = n > 1 ? std::max(0.0, o.gutter * u) : 0.0;
            const QSizeF& s = m_frameSizes[std::size_t(i)];
            const double w = std::max(1.0, (s.width() - gutter * (n - 1)) / n);
            for (int c = 0; c < n; ++c)
                m_regions.push_back(Region{i, c * (w + gutter), w, s.height()});
            m_obstacles.push_back(QTransform::fromScale(u, u).map(o.obstacles));
        }
        for (int i = 0; i < frames.size(); ++i) {
            std::vector<double> lines;
            for (const double y : grids.value(i))
                lines.push_back(y * u);
            std::sort(lines.begin(), lines.end());
            m_grids.push_back(std::move(lines));
        }
    }
    if (m_frameSizes.empty())
        m_frameSizes.emplace_back(kUnbounded, kUnbounded);
    if (m_regions.empty())
        m_regions.push_back(Region{0, 0.0, m_frameSizes.front().width(), m_frameSizes.front().height()});
    m_endPosition = std::max(0, doc.characterCount() - 1);

    // Ohne Umbruch zweimal: erst die breiteste Zeile messen, dann darin ausrichten
    auto run = [&](double artisticWidth) {
        m_layouts.clear();
        m_extras.clear();
        m_blockStart.clear();
        m_firstLine.clear();
        m_lines.clear();
        m_overflow = false;
        m_width = 0.0;
        int region = 0;
        double y = 0.0;
        int blockIndex = 0;
        int number = 0; // Nummerierung: laufende Nummer der aufeinander folgenden nummerierten Absätze
        for (QTextBlock block = doc.begin(); block.isValid(); block = block.next(), ++blockIndex) {
            const QTextBlockFormat bf = block.blockFormat();
            QTextOption option(bf.alignment());
            option.setWrapMode(wrap ? QTextOption::WrapAtWordBoundaryOrAnywhere : QTextOption::NoWrap);
            option.setTextDirection(Qt::LeftToRight);
            option.setTabStopDistance(TextObject::kDefaultTabMm * u);
            {
                QList<QTextOption::Tab> tabs = bf.tabPositions();
                // Rechter Tabulator: rechtsbündig an den Rand des Bereichs, in dem der Absatz beginnt
                if (bf.boolProperty(TextObject::kRightTabProperty)) {
                    const double width = wrap ? m_regions[std::size_t(std::min(region, int(m_regions.size()) - 1))].width
                                              : std::max(artisticWidth, 1.0);
                    // 0,3 mm Luft: Qt misst den rechtsbündigen Teil bei variablen Schriften (Source Sans 3) minimal zu
                    // schmal; ohne Luft ragte er über den Rand und brach um (Vorlagen 03.12.)
                    const double pos = width - bf.leftMargin() - bf.rightMargin() - 0.3 * u;
                    if (pos > 1.0) {
                        tabs.removeIf([pos](const QTextOption::Tab& t) { return t.position >= pos; });
                        tabs << QTextOption::Tab(pos, QTextOption::RightTab);
                    }
                }
                // Hängender Einzug: der linke Einzug ist ein Tabstopp (wie Word), damit «1⇥Text» bündig zum Folgetext
                // steht (Vorlagen Teil L 03.12.: sprang auf den Standard-Tabstopp 12,5 mm)
                if (bf.textIndent() < 0.0) {
                    const double hang = -bf.textIndent(); // Qt misst Tabstopps ab dem Zeilenanfang
                    const bool taken = std::any_of(tabs.begin(), tabs.end(), [hang](const QTextOption::Tab& t) {
                        return std::abs(t.position - hang) < 0.01;
                    });
                    if (!taken) {
                        tabs << QTextOption::Tab(hang, QTextOption::LeftTab);
                        std::sort(tabs.begin(), tabs.end(), [](const QTextOption::Tab& a, const QTextOption::Tab& b) { return a.position < b.position; });
                    }
                }
                option.setTabs(tabs);
            }
            auto layout = std::make_unique<QTextLayout>(layoutText(block), block.charFormat().font());
            layout->setTextOption(option);
            layout->setFormats(block.textFormats());
            layout->setCacheEnabled(true);
            // Aufzählungszeichen und Initiale: Schrift des ersten Zeichens
            BlockExtra extra;
            const QTextCharFormat firstFormat = block.begin() != block.end() && block.begin().fragment().isValid()
                                                    ? block.begin().fragment().charFormat()
                                                    : block.charFormat();
            const QFont font = firstFormat.font();
            if (firstFormat.hasProperty(QTextFormat::ForegroundBrush) && firstFormat.foreground().style() != Qt::NoBrush)
                extra.color = Color::fromQColor(firstFormat.foreground().color());
            const double em = std::max(1, font.pixelSize());
            extra.leader = bf.stringProperty(TextObject::kTabLeaderProperty);
            extra.em = em;
            if (bf.property(TextObject::kBulletProperty).toBool()) {
                const QRawFont raw = QRawFont::fromFont(font);
                const QList<quint32> g = raw.glyphIndexesForString(QStringLiteral("•"));
                if (!g.isEmpty())
                    extra.bullet = raw.pathForGlyph(g.first());
                // Punkt wandert mit dem Absatzeinzug (Vorlagen Teil G: mit 3 mm Einzug stand er am Rand, Text 7–8 mm weiter)
                extra.bulletX = bf.leftMargin() + bf.textIndent() + em * 0.25;
                extra.bulletIndent = em * 1.1;
            }
            if (bf.property(TextObject::kNumberedProperty).toBool() && !bf.property(TextObject::kBulletProperty).toBool()) {
                // Nummer «1.» rechtsbündig vor dem hängenden Einzug, in der Schrift des ersten Zeichens
                ++number;
                const QRawFont raw = QRawFont::fromFont(font);
                const QList<quint32> g = raw.glyphIndexesForString(QStringLiteral("%1.").arg(number));
                const QList<QPointF> advances = raw.advancesForGlyphIndexes(g);
                double width = 0.0;
                for (int i = 0; i < g.size(); ++i) {
                    extra.bullet.addPath(raw.pathForGlyph(g[i]).translated(width, 0.0));
                    width += i < advances.size() ? advances[i].x() : 0.0;
                }
                extra.bulletIndent = std::max(em * 1.6, width + em * 0.45);
                extra.bulletX = bf.leftMargin() + bf.textIndent() + extra.bulletIndent - em * 0.35 - width;
            } else {
                number = 0;
            }
            if (const int lines = bf.property(TextObject::kDropCapProperty).toInt(); lines >= 2 && !block.text().isEmpty()) {
                // Initiale: Grossbuchstabe von der ersten Oberlänge bis zur Grundlinie der n-ten Zeile
                const QFontMetricsF fm(font);
                const double capH = std::max(1.0, fm.capHeight());
                const double big = (lines - 1) * fm.lineSpacing() + capH;
                QFont capFont = font;
                capFont.setPixelSize(std::max(1, int(std::lround(em * big / capH))));
                const QRawFont raw = QRawFont::fromFont(capFont);
                const QList<quint32> g = raw.glyphIndexesForString(block.text().left(1));
                if (!g.isEmpty()) {
                    extra.cap = raw.pathForGlyph(g.first());
                    const QList<QPointF> adv = raw.advancesForGlyphIndexes(g);
                    extra.capIndent = (adv.isEmpty() ? capFont.pixelSize() * 0.7 : adv.first().x()) + em * 0.15;
                    extra.dropLines = lines;
                }
            }
            m_blockStart.push_back(block.position());
            m_firstLine.push_back(int(m_lines.size()));
            // Absatzformat: Einzüge, Abstand davor/danach, Zeilenabstand (in Layout-Einheiten)
            const double leftIndent = bf.leftMargin();
            const double rightIndent = bf.rightMargin();
            const double firstIndent = bf.textIndent();
            const double before = blockIndex > 0 ? bf.topMargin() : 0.0;
            const double after = bf.bottomMargin();
            const double spacing = bf.lineHeightType() == QTextBlockFormat::ProportionalHeight && bf.lineHeight() > 0
                                       ? bf.lineHeight() / 100.0
                                       : 1.0;
            // Hurenkinder und Schusterjungen: nach dem Zeilenfall prüfen und den Absatz bei Bedarf mit früherem
            // Umbruch neu setzen (höchstens zweimal)
            const int keepFirst = wrap ? std::max(1, bf.intProperty(TextObject::kKeepFirstProperty)) : 1;
            const int keepLast = wrap ? std::max(1, bf.intProperty(TextObject::kKeepLastProperty)) : 1;
            // Grundlinienraster je Absatz: 0 alle Zeilen, 1 nur erste Zeile, 2 nicht (ROKA 03.12., wie InDesign)
            const int gridAlign = bf.intProperty(TextObject::kGridAlignProperty);
            const int region0 = region;
            const double y0 = y;
            const std::size_t lines0 = m_lines.size();
            const bool overflow0 = m_overflow;
            int forceBreak = -1; // vor dieser Zeile in den nächsten Bereich (Spalte, Rahmen)
            // Einzelnes Wort auf der letzten Zeile (ROKA 03.12., Video 70: auch das ist ein Hurenkind): die vorletzte Zeile
            // so schmal setzen, dass ihr letztes Wort mit hinunterkommt
            int runtLine = -1;
            double runtWidth = 0.0;
            bool runtTried = false;
            for (int attempt = 0;; ++attempt) {
            region = region0;
            y = y0;
            m_lines.erase(m_lines.begin() + std::ptrdiff_t(lines0), m_lines.end());
            m_overflow = overflow0;
            layout->beginLayout();
            for (int index = 0;; ++index) {
                QTextLine line = layout->createLine();
                if (!line.isValid())
                    break;
                line.setLeadingIncluded(true);
                if (wrap && index == forceBreak && region < int(m_regions.size())) {
                    ++region;
                    y = 0.0;
                }
                // Einzug: Absatzeinzug, Aufzählung hängend, Initiale für ihre Zeilen
                const double indent = leftIndent + (index == 0 ? firstIndent : 0.0) + extra.bulletIndent
                                      + (index < extra.dropLines ? extra.capIndent : 0.0);
                // Abstand vor dem Absatz, ausser ganz oben in einem Rahmen
                if (index == 0 && y > 0.0)
                    y += before;
                int placed = 0;
                int placedRegion = 0;
                double x = 0.0;
                if (!wrap) {
                    line.setLineWidth(artisticWidth);
                    m_width = std::max(m_width, line.naturalTextWidth() + indent + rightIndent);
                } else {
                    placed = -1;
                    placedRegion = -1;
                    while (region < int(m_regions.size())) {
                        const Region& r = m_regions[std::size_t(region)];
                        line.setLineWidth(std::max(1.0, r.width - indent - rightIndent));
                        // Grundlinienraster: Zeile auf die nächste Linie unter ihrer Grundlinie
                        double top = y;
                        if (std::size_t(r.frame) < m_grids.size() && (gridAlign == 0 || (gridAlign == 1 && index == 0))) {
                            const std::vector<double>& grid = m_grids[std::size_t(r.frame)];
                            const auto it = std::lower_bound(grid.begin(), grid.end(), y + line.ascent() - kFitTolerance);
                            if (it != grid.end())
                                top = *it - line.ascent();
                        }
                        // Textumfluss: freie Strecke neben den Hindernissen, sonst ein Stück tiefer
                        bool fits = false;
                        const double minimum = std::max(indent + rightIndent + 3.0 * u, r.width * 0.15);
                        while (top + line.height() <= r.height + kFitTolerance) {
                            if (const auto span = freeSpan(r, top, top + line.height(), minimum)) {
                                if (span->first != r.x || span->second != r.width)
                                    line.setLineWidth(std::max(1.0, span->second - indent - rightIndent));
                                x = span->first;
                                fits = true;
                                break;
                            }
                            top += std::max(1.0 * u, line.height() / 4.0);
                        }
                        if (fits) {
                            placed = r.frame;
                            placedRegion = region;
                            y = top;
                            break;
                        }
                        ++region;
                        y = 0.0;
                    }
                    if (placed < 0)
                        m_overflow = true;
                }
                if (index == runtLine)
                    line.setLineWidth(std::max(1.0, std::min(line.width(), runtWidth)));
                // Erstes Zeichen einer Initiale wird nicht gezeichnet: Zeile um seine Breite nach links
                const double hidden = index == 0 && extra.dropLines > 0 ? line.cursorToX(1) - line.cursorToX(0) : 0.0;
                line.setPosition(QPointF(x + indent - hidden, y));
                y += line.height() * spacing;
                m_lines.push_back(Line{blockIndex, index, placed, placedRegion});
            }
            layout->endLayout();
            if (wrap && keepLast > 1 && !runtTried && layout->lineCount() >= 2) {
                runtTried = true;
                const QString text = layout->text();
                const QTextLine last = layout->lineAt(layout->lineCount() - 1);
                const QTextLine prev = layout->lineAt(layout->lineCount() - 2);
                const QString lastText = text.mid(last.textStart(), last.textLength()).trimmed();
                if (!lastText.isEmpty() && !lastText.contains(QLatin1Char(' '))) {
                    const QString prevText = text.mid(prev.textStart(), prev.textLength());
                    int end = int(prevText.size());
                    while (end > 0 && prevText.at(end - 1).isSpace())
                        --end;
                    const int space = end > 0 ? int(prevText.lastIndexOf(QLatin1Char(' '), end - 1)) : -1;
                    // vorne bleiben mindestens zwei Wörter, sonst entstünde dort dasselbe Problem
                    if (space > 0 && prevText.left(space).trimmed().contains(QLatin1Char(' '))) {
                        runtLine = layout->lineCount() - 2;
                        runtWidth = prev.cursorToX(prev.textStart() + space) - prev.x() + 0.01 * u;
                        continue;
                    }
                }
            }
            if (!wrap || attempt >= 3 || (keepFirst <= 1 && keepLast <= 1))
                break;
            // Wechsel des Bereichs innerhalb des Absatzes
            const int n = int(m_lines.size() - lines0);
            int firstChange = -1, lastChange = -1, beforeLast = 0;
            for (int i = 1; i < n; ++i) {
                const Line& a = m_lines[lines0 + std::size_t(i - 1)];
                const Line& b = m_lines[lines0 + std::size_t(i)];
                if (a.region >= 0 && b.region >= 0 && a.region != b.region) {
                    if (firstChange < 0)
                        firstChange = i;
                    else
                        beforeLast = lastChange;
                    lastChange = i;
                }
            }
            if (firstChange < 0)
                break;
            int want = -1;
            if (firstChange < keepFirst) {
                want = 0; // Schusterjunge: der ganze Absatz in den nächsten Bereich
            } else if (n - lastChange < keepLast) {
                // Hurenkind: so viele Zeilen mehr in den nächsten Bereich, dass am Ende genug beisammen sind
                want = lastChange - (keepLast - (n - lastChange));
                if (want - beforeLast < keepFirst)
                    want = beforeLast > 0 ? -1 : 0; // dann bliebe vorne zu wenig: ganz hinüber
            }
            // schon oben im Bereich: Verschieben bringt nichts
            if (want < 0 || want == forceBreak || (want == 0 && y0 <= 0.0))
                break;
            forceBreak = want;
            }
            y += after;
            m_layouts.push_back(std::move(layout));
            m_extras.push_back(extra);
        }
        m_height = y;
    };
    if (wrap) {
        run(0.0);
    } else {
        run(kUnbounded);
        run(std::max(1.0, std::ceil(m_width)));
    }
}

TextFlow::~TextFlow() = default;

QList<TextPiece> TextFlow::pieces(int frame) const
{
    // Glyphen je Formatbereich holen, damit jede Farbe ihren eigenen Pfad bekommt
    QList<TextPiece> pieces;
    auto pieceFor = [&pieces](const std::optional<Color>& color) -> TextPiece& {
        for (TextPiece& p : pieces) {
            if (p.color == color)
                return p;
        }
        pieces << TextPiece{QPainterPath(), color, {}, {}};
        pieces.last().path.setFillRule(Qt::WindingFill);
        pieces.last().extras.setFillRule(Qt::WindingFill);
        return pieces.last();
    };
    for (const Line& l : m_lines) {
        if (l.frame != frame)
            continue;
        const QTextLayout& layout = *m_layouts[std::size_t(l.block)];
        const QTextLine line = layout.lineAt(l.index);
        const int lineFrom = line.textStart();
        const int lineTo = lineFrom + line.textLength();
        const BlockExtra& extra = m_extras[std::size_t(l.block)];
        if (l.index == 0) {
            const double baseline = line.y() + line.ascent();
            const double rx = l.region >= 0 && std::size_t(l.region) < m_regions.size() ? m_regions[std::size_t(l.region)].x : 0.0;
            if (!extra.bullet.isEmpty()) {
                TextPiece& piece = pieceFor(extra.color);
                piece.path.addPath(extra.bullet.translated(rx + extra.bulletX, baseline));
                piece.extras.addPath(extra.bullet.translated(rx + extra.bulletX, baseline));
            }
            if (extra.dropLines > 0) {
                // Grundlinie der letzten Zeile, über die die Initiale reicht
                const QTextLine last = layout.lineAt(std::min(extra.dropLines, layout.lineCount()) - 1);
                TextPiece& piece = pieceFor(extra.color);
                piece.path.addPath(extra.cap.translated(rx + extra.bulletIndent, last.y() + last.ascent()));
                piece.extras.addPath(extra.cap.translated(rx + extra.bulletIndent, last.y() + last.ascent()));
            }
        }
        for (const QTextLayout::FormatRange& range : layout.formats()) {
            // Das erste Zeichen steht als Initiale schon da
            const int from = std::max(extra.dropLines > 0 ? 1 : 0, std::max(lineFrom, range.start));
            const int to = std::min(lineTo, range.start + range.length);
            if (from >= to)
                continue;
            const QTextCharFormat& cf = range.format;
            std::optional<Color> color;
            if (cf.hasProperty(QTextFormat::ForegroundBrush) && cf.foreground().style() != Qt::NoBrush)
                color = Color::fromQColor(cf.foreground().color());
            TextPiece& target = pieceFor(color);
            const bool marked = cf.background().style() != Qt::NoBrush;
            const bool warned = marked && cf.background().color() == TextObject::unknownFieldColor();
            // Hochgestellt (Fussnotennummer): Qt verkleinert nur; um ein Drittel der Schriftgrösse anheben
            const double raise = cf.verticalAlignment() == QTextCharFormat::AlignSuperScript
                                     ? -std::max(1, cf.font().pixelSize()) * 0.35
                                     : cf.verticalAlignment() == QTextCharFormat::AlignSubScript ? std::max(1, cf.font().pixelSize()) * 0.15 : 0.0;
            for (QGlyphRun run : line.glyphRuns(from, to - from)) {
                if (raise != 0.0) {
                    QList<QPointF> shifted = run.positions();
                    for (QPointF& q : shifted)
                        q.ry() += raise;
                    run.setPositions(shifted);
                }
                const QRawFont font = run.rawFont();
                const QList<quint32> glyphs = run.glyphIndexes();
                const QList<QPointF> positions = run.positions();
                for (int i = 0; i < glyphs.size() && i < positions.size(); ++i)
                    target.path.addPath(font.pathForGlyph(glyphs[i]).translated(positions[i]));
                target.runs << run;
                if (marked && !positions.isEmpty())
                    (warned ? target.warnMarks : target.marks).addRoundedRect(run.boundingRect().adjusted(-0.15 * TextObject::kUnitsPerMm, 0.1 * TextObject::kUnitsPerMm,
                                                                           0.15 * TextObject::kUnitsPerMm, -0.1 * TextObject::kUnitsPerMm),
                                                0.4 * TextObject::kUnitsPerMm, 0.4 * TextObject::kUnitsPerMm);
                if (cf.fontUnderline() && !positions.isEmpty()) {
                    const QRectF box = run.boundingRect();
                    const double baseline = positions.first().y();
                    const double thickness = std::max(1.0, font.lineThickness());
                    const QRectF bar(box.left(), baseline + font.underlinePosition(), box.width(), thickness);
                    target.path.addRect(bar);
                    target.extras.addRect(bar);
                }
                if (cf.fontStrikeOut() && !positions.isEmpty()) {
                    // Durchgestrichen: Strich auf halber x-Höhe, so dick wie die Unterstreichung
                    const QRectF box = run.boundingRect();
                    const double baseline = positions.first().y();
                    const double thickness = std::max(1.0, font.lineThickness());
                    const QRectF bar(box.left(), baseline - font.xHeight() * 0.5 - thickness * 0.5, box.width(), thickness);
                    target.path.addRect(bar);
                    target.extras.addRect(bar);
                }
            }
        }
    }
    // Füllzeichen in Tabulatorlücken (Inhaltsverzeichnis «Kapitel ....... 12»): auf festem Raster, damit sie fluchten
    for (const Line& l : m_lines) {
        if (l.frame != frame)
            continue;
        const BlockExtra& extra = m_extras[std::size_t(l.block)];
        if (extra.leader.isEmpty())
            continue;
        const QTextLayout& layout = *m_layouts[std::size_t(l.block)];
        const QTextLine line = layout.lineAt(l.index);
        const QString text = layout.text();
        const double baseline = line.y() + line.ascent();
        for (int i = line.textStart(); i < line.textStart() + line.textLength(); ++i) {
            if (text.at(i) != QLatin1Char('\t'))
                continue;
            // cursorToX enthält die Lage der Zeile schon (Einzug); Video 69: Punkte bei Ebene 2 um den Einzug verschoben
            const double x0 = line.cursorToX(i) + extra.em * 0.3;
            const double x1 = line.cursorToX(i + 1) - extra.em * 0.3;
            if (x1 - x0 < extra.em * 0.5)
                continue;
            QPainterPath dots;
            const QChar kind = extra.leader.at(0);
            if (kind == QLatin1Char('_')) {
                dots.addRect(QRectF(x0, baseline - extra.em * 0.06, x1 - x0, extra.em * 0.05));
            } else {
                const double step = kind == QLatin1Char('-') ? extra.em * 0.6 : extra.em * 0.4;
                for (double x = std::ceil(x0 / step) * step; x <= x1; x += step) {
                    if (kind == QLatin1Char('-'))
                        dots.addRect(QRectF(x, baseline - extra.em * 0.28, extra.em * 0.32, extra.em * 0.06));
                    else
                        dots.addEllipse(QPointF(x, baseline - extra.em * 0.06), extra.em * 0.055, extra.em * 0.055);
                }
            }
            TextPiece& piece = pieceFor(extra.color);
            piece.path.addPath(dots);
            piece.extras.addPath(dots);
        }
    }
    const QTransform toMm = QTransform::fromScale(1.0 / TextObject::kUnitsPerMm, 1.0 / TextObject::kUnitsPerMm);
    for (TextPiece& p : pieces) {
        p.path = toMm.map(p.path);
        p.extras = toMm.map(p.extras);
        p.marks = toMm.map(p.marks);
        p.warnMarks = toMm.map(p.warnMarks);
    }
    return pieces;
}

QList<TextGlyph> TextFlow::glyphs(int frame) const
{
    QList<TextGlyph> out;
    const double u = TextObject::kUnitsPerMm;
    for (const Line& l : m_lines) {
        if (l.frame != frame)
            continue;
        const QTextLayout& layout = *m_layouts[std::size_t(l.block)];
        const QTextLine line = layout.lineAt(l.index);
        const double baseline = line.y() + line.ascent();
        for (const QTextLayout::FormatRange& range : layout.formats()) {
            const int from = std::max(line.textStart(), range.start);
            const int to = std::min(line.textStart() + line.textLength(), range.start + range.length);
            if (from >= to)
                continue;
            std::optional<Color> color;
            if (range.format.hasProperty(QTextFormat::ForegroundBrush) && range.format.foreground().style() != Qt::NoBrush)
                color = Color::fromQColor(range.format.foreground().color());
            for (const QGlyphRun& run : line.glyphRuns(from, to - from)) {
                const QRawFont font = run.rawFont();
                const QList<quint32> indexes = run.glyphIndexes();
                const QList<QPointF> positions = run.positions();
                const QList<QPointF> advances = font.advancesForGlyphIndexes(indexes);
                for (int i = 0; i < indexes.size() && i < positions.size(); ++i) {
                    const double adv = i < advances.size() ? advances[i].x() : 0.0;
                    QPainterPath p = font.pathForGlyph(indexes[i]).translated(positions[i]);
                    p = QTransform::fromScale(1.0 / u, 1.0 / u).map(p);
                    out << TextGlyph{p, color, (positions[i].x() + adv / 2.0) / u, baseline / u};
                }
            }
        }
    }
    return out;
}

QRectF TextFlow::extent() const
{
    return QRectF(0, 0, m_width / TextObject::kUnitsPerMm, m_height / TextObject::kUnitsPerMm);
}

std::pair<int, int> TextFlow::frameRange(int frame) const
{
    int first = -1;
    int last = -1;
    int after = m_endPosition;
    for (const Line& l : m_lines) {
        const QTextLine line = m_layouts[std::size_t(l.block)]->lineAt(l.index);
        const int start = m_blockStart[std::size_t(l.block)] + line.textStart();
        if (l.frame == frame) {
            if (first < 0)
                first = start;
            last = start + line.textLength();
        } else if (frameOrder(l.frame) > frame) {
            after = start;
            break;
        }
    }
    if (first < 0)
        return {after, after};
    // Bis zum Anfang des nächsten Rahmens, damit Absatzenden mitkommen
    return {first, std::max(last, after)};
}

int TextFlow::lineOf(int position) const
{
    if (m_lines.empty())
        return -1;
    position = std::clamp(position, 0, m_endPosition);
    const auto it = std::upper_bound(m_blockStart.begin(), m_blockStart.end(), position);
    const std::size_t block = std::size_t(std::max<std::ptrdiff_t>(0, (it - m_blockStart.begin()) - 1));
    const QTextLayout& layout = *m_layouts[block];
    const QTextLine line = layout.lineForTextPosition(position - m_blockStart[block]);
    const int index = line.isValid() ? line.lineNumber() : std::max(0, layout.lineCount() - 1);
    return m_firstLine[block] + index;
}

TextFlow::Caret TextFlow::caret(int position) const
{
    const int li = lineOf(position);
    if (li < 0)
        return {};
    const Line& l = m_lines[std::size_t(li)];
    const QTextLine line = m_layouts[std::size_t(l.block)]->lineAt(l.index);
    const double u = TextObject::kUnitsPerMm;
    const double x = line.cursorToX(std::clamp(position, 0, m_endPosition) - m_blockStart[std::size_t(l.block)]);
    return Caret{l.frame, QPointF(x / u, line.y() / u), line.height() / u, (line.y() + line.ascent()) / u};
}

int TextFlow::positionAt(int frame, const QPointF& local) const
{
    const QPointF p = local * TextObject::kUnitsPerMm;
    int best = -1;
    double bestDistance = 0.0;
    for (std::size_t i = 0; i < m_lines.size(); ++i) {
        if (m_lines[i].frame != frame)
            continue;
        const QTextLine line = m_layouts[std::size_t(m_lines[i].block)]->lineAt(m_lines[i].index);
        double d = p.y() < line.y() ? line.y() - p.y() : std::max(0.0, p.y() - line.y() - line.height());
        // Spalten: Zeilen anderer Spalten zählen als weit weg
        if (const int r = m_lines[i].region; r >= 0 && std::size_t(r) < m_regions.size()) {
            const Region& reg = m_regions[std::size_t(r)];
            if (p.x() < reg.x - 1.0 * TextObject::kUnitsPerMm || p.x() > reg.x + reg.width + 1.0 * TextObject::kUnitsPerMm)
                d += 1e6;
        }
        if (best < 0 || d < bestDistance) {
            best = int(i);
            bestDistance = d;
        }
    }
    if (best < 0) // leerer Rahmen: dort, wo der nächste Rahmen beginnt
        return frameRange(frame).first;
    const Line& l = m_lines[std::size_t(best)];
    const QTextLine line = m_layouts[std::size_t(l.block)]->lineAt(l.index);
    return m_blockStart[std::size_t(l.block)] + line.xToCursor(p.x());
}

QPainterPath TextFlow::selection(int frame, int from, int to) const
{
    QPainterPath marked;
    for (const Line& l : m_lines) {
        if (l.frame != frame)
            continue;
        const QTextLine line = m_layouts[std::size_t(l.block)]->lineAt(l.index);
        const int blockStart = m_blockStart[std::size_t(l.block)];
        const int lineStart = blockStart + line.textStart();
        const int lineEnd = lineStart + line.textLength();
        const int a = std::max(from, lineStart);
        const int b = std::min(to, lineEnd);
        if (a > b || (a == b && b != lineEnd))
            continue;
        const double x1 = line.cursorToX(a - blockStart);
        double x2 = line.cursorToX(b - blockStart);
        if (to > lineEnd) // Zeilenende mit markieren, wie in jedem Textprogramm
            x2 += line.height() * 0.25;
        marked.addRect(QRectF(QPointF(std::min(x1, x2), line.y()), QPointF(std::max(x1, x2), line.y() + line.height())));
    }
    const double s = 1.0 / TextObject::kUnitsPerMm;
    return QTransform::fromScale(s, s).map(marked);
}

int TextFlow::verticalMove(int position, int delta) const
{
    const int li = lineOf(position);
    const int target = li + delta;
    if (li < 0 || target < 0 || target >= int(m_lines.size()))
        return position;
    const Line& from = m_lines[std::size_t(li)];
    const Line& to = m_lines[std::size_t(target)];
    const double x = m_layouts[std::size_t(from.block)]->lineAt(from.index).cursorToX(position - m_blockStart[std::size_t(from.block)]);
    return m_blockStart[std::size_t(to.block)] + m_layouts[std::size_t(to.block)]->lineAt(to.index).xToCursor(x);
}

int TextFlow::lineStart(int position) const
{
    const int li = lineOf(position);
    if (li < 0)
        return position;
    const Line& l = m_lines[std::size_t(li)];
    return m_blockStart[std::size_t(l.block)] + m_layouts[std::size_t(l.block)]->lineAt(l.index).textStart();
}

int TextFlow::lineEnd(int position) const
{
    const int li = lineOf(position);
    if (li < 0)
        return position;
    const Line& l = m_lines[std::size_t(li)];
    const QTextLayout& layout = *m_layouts[std::size_t(l.block)];
    const QTextLine line = layout.lineAt(l.index);
    int end = line.textStart() + line.textLength();
    // Umbrochene Zeile: vor dem Leerzeichen, an dem sie bricht
    if (l.index + 1 < layout.lineCount() && end > line.textStart() && layout.text().at(end - 1).isSpace())
        --end;
    return m_blockStart[std::size_t(l.block)] + end;
}

} // namespace vek
