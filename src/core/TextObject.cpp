#include "TextObject.h"

#include <QRegularExpression>

#include "Hyphenator.h"

#include <QFontDatabase>
#include <QMutex>
#include <QFont>
#include <QHash>
#include <QJsonArray>
#include <QLineF>
#include <QPolygonF>
#include <QTransform>
#include <QSet>
#include <QTextBlock>
#include <QTextCursor>
#include <QTextDocument>
#include <QTextBoundaryFinder>
#include <QTextDocumentFragment>

#include <algorithm>
#include <cmath>

namespace vek {

namespace {

// Schriftgrösse in pt bleibt exakt erhalten, auch wenn die Pixelgrösse gerundet ist
constexpr int kSizePtProperty = QTextFormat::UserProperty + 1;
// Zeichenabstand (1/1000 Geviert) und Stilnamen überstehen die Bearbeitung im QTextDocument
constexpr int kTrackingProperty = QTextFormat::UserProperty + 2;
constexpr int kCharStyleProperty = QTextFormat::UserProperty + 3;
constexpr int kParagraphStyleProperty = QTextFormat::UserProperty + 4;
// Farbstil der Textfarbe als «Name|#rrggbb»: wird die Farbe beim Bearbeiten geändert, gilt der Verweis nicht mehr
constexpr int kColorStyleProperty = QTextFormat::UserProperty + 8;
constexpr int kFieldProperty = TextObject::kFieldFormatProperty; // Feld (Seitenzahl …) beim Bearbeiten
constexpr int kVariableProperty = TextObject::kVariableFormatProperty; // Textvariable beim Bearbeiten (Angabe)
constexpr double kPtToUnits = 25.4 / 72.0 * TextObject::kUnitsPerMm;
// Mengentext mit automatischer Höhe: so hoch wird gesetzt, bevor die Höhe des Textes feststeht (mm)
constexpr double kGrowingFrameHeight = 100000.0;

QFont::Capitalization toQtCaps(CharFormat::Caps caps)
{
    switch (caps) {
    case CharFormat::Caps::Upper: return QFont::AllUppercase;
    case CharFormat::Caps::Lower: return QFont::AllLowercase;
    case CharFormat::Caps::SmallCaps: return QFont::SmallCaps;
    default: return QFont::MixedCase;
    }
}

CharFormat::Caps fromQtCaps(QFont::Capitalization caps)
{
    switch (caps) {
    case QFont::AllUppercase: return CharFormat::Caps::Upper;
    case QFont::AllLowercase: return CharFormat::Caps::Lower;
    case QFont::SmallCaps: return CharFormat::Caps::SmallCaps;
    default: return CharFormat::Caps::Normal;
    }
}

int pixelSize(double sizePt)
{
    return std::max(1, int(std::lround(sizePt * 25.4 / 72.0 * TextObject::kUnitsPerMm)));
}

// «Familie Schnitt» (z. B. «Sniglet ExtraBold», Vorlagen Teil M): kennt das System den Namen nicht als Familie, aber
// die Familie ohne den Schnitt, wird der Schnitt zur Stärke bzw. Kursiven. Ergebnis je Name zwischengespeichert.
struct ResolvedFamily {
    QString family;
    int weight = 0; // 0 = aus «fett» ableiten
    bool italic = false;
};

ResolvedFamily resolveFamily(const QString& name)
{
    static QHash<QString, ResolvedFamily> cache;
    static QMutex mutex;
    QMutexLocker lock(&mutex);
    if (auto it = cache.constFind(name); it != cache.constEnd())
        return *it;
    ResolvedFamily r{name, 0, false};
    if (!name.isEmpty() && !QFontDatabase::hasFamily(name)) {
        static const QList<std::pair<QString, int>> weights{
            {QStringLiteral("Thin"), 100},       {QStringLiteral("Hairline"), 100},  {QStringLiteral("ExtraLight"), 200},
            {QStringLiteral("UltraLight"), 200}, {QStringLiteral("Light"), 300},     {QStringLiteral("Regular"), 400},
            {QStringLiteral("Book"), 400},       {QStringLiteral("Normal"), 400},    {QStringLiteral("Medium"), 500},
            {QStringLiteral("SemiBold"), 600},   {QStringLiteral("DemiBold"), 600},  {QStringLiteral("Bold"), 700},
            {QStringLiteral("ExtraBold"), 800},  {QStringLiteral("UltraBold"), 800}, {QStringLiteral("Black"), 900},
            {QStringLiteral("Heavy"), 900}};
        QStringList words = name.split(QLatin1Char(' '), Qt::SkipEmptyParts);
        ResolvedFamily t{QString(), 0, false};
        while (words.size() > 1) {
            const QString last = words.last();
            if (last.compare(QLatin1String("Italic"), Qt::CaseInsensitive) == 0 || last.compare(QLatin1String("Oblique"), Qt::CaseInsensitive) == 0) {
                t.italic = true;
                words.removeLast();
                continue;
            }
            const auto w = std::find_if(weights.begin(), weights.end(),
                                        [&last](const auto& p) { return p.first.compare(last, Qt::CaseInsensitive) == 0; });
            if (w == weights.end())
                break;
            t.weight = w->second;
            words.removeLast();
        }
        const QString base = words.join(QLatin1Char(' '));
        if (base != name && QFontDatabase::hasFamily(base)) {
            t.family = base;
            r = t;
        }
    }
    cache.insert(name, r);
    return r;
}

QTextCharFormat toQtImpl(const CharFormat& f)
{
    QTextCharFormat cf;
    QFont font;
    const ResolvedFamily family = resolveFamily(f.family);
    font.setFamilies({family.family});
    font.setPixelSize(pixelSize(f.sizePt));
    const int weight = family.weight > 0 ? std::max(family.weight, f.bold ? 700 : 0) : (f.bold ? 700 : 400);
    if (family.weight > 0)
        font.setWeight(QFont::Weight(weight));
    else
        font.setBold(f.bold);
    // Variable Schriften: Stärke auch über die Gewichtsachse, sonst blieb «fett» bei manchen (Mulish, Red Hat Display)
    // wirkungslos und Schriften mit dünnem Grundzustand (Source Sans 3: ExtraLight) zu dünn; feste Schnitte ignorieren das
    font.setVariableAxis(QFont::Tag("wght"), float(weight));
    font.setItalic(f.italic || family.italic);
    font.setUnderline(f.underline);
    font.setStrikeOut(f.strikeout);
    font.setCapitalization(toQtCaps(f.caps));
    font.setHintingPreference(QFont::PreferNoHinting);
    font.setKerning(true);
    if (f.tracking != 0.0)
        font.setLetterSpacing(QFont::AbsoluteSpacing, pixelSize(f.sizePt) * f.tracking / 1000.0);
    cf.setFont(font, QTextCharFormat::FontPropertiesAll);
    cf.setProperty(kSizePtProperty, f.sizePt);
    if (f.tracking != 0.0)
        cf.setProperty(kTrackingProperty, f.tracking);
    if (!f.style.isEmpty())
        cf.setProperty(kCharStyleProperty, f.style);
    if (f.color)
        cf.setForeground(f.color->toQColor());
    if (!f.colorStyle.isEmpty())
        cf.setProperty(kColorStyleProperty, f.colorStyle + QLatin1Char('|') + (f.color ? f.color->toHex() : QString()));
    if (!f.hyperlink.isEmpty()) {
        cf.setAnchor(true);
        cf.setAnchorHref(f.hyperlink);
    }
    return cf;
}

CharFormat fromQtImpl(const QTextCharFormat& cf)
{
    CharFormat f;
    const QFont font = cf.font();
    if (!font.families().isEmpty())
        f.family = font.families().first();
    f.sizePt = cf.hasProperty(kSizePtProperty) ? cf.doubleProperty(kSizePtProperty)
                                               : font.pixelSize() / TextObject::kUnitsPerMm / 25.4 * 72.0;
    f.bold = font.bold();
    f.italic = font.italic();
    f.underline = cf.fontUnderline();
    f.strikeout = cf.fontStrikeOut();
    f.caps = fromQtCaps(cf.fontCapitalization());
    if (cf.hasProperty(QTextFormat::ForegroundBrush) && cf.foreground().style() != Qt::NoBrush)
        f.color = Color::fromQColor(cf.foreground().color());
    f.tracking = cf.doubleProperty(kTrackingProperty);
    f.style = cf.stringProperty(kCharStyleProperty);
    // Farbstil nur, solange die Farbe noch die des Farbstils ist (beim Bearbeiten umgefärbt: Wert statt Verweis)
    if (const QString link = cf.stringProperty(kColorStyleProperty); !link.isEmpty()) {
        const QString hex = link.section(QLatin1Char('|'), -1);
        if (hex == (f.color ? f.color->toHex() : QString()))
            f.colorStyle = link.section(QLatin1Char('|'), 0, -2);
    }
    if (cf.isAnchor())
        f.hyperlink = cf.anchorHref();
    return f;
}

Qt::Alignment alignToQt(TextParagraph::Align a)
{
    switch (a) {
    case TextParagraph::Align::Center: return Qt::AlignHCenter;
    case TextParagraph::Align::Right: return Qt::AlignRight;
    case TextParagraph::Align::Justify: return Qt::AlignJustify;
    default: return Qt::AlignLeft;
    }
}

TextParagraph::Align alignFromQt(Qt::Alignment a)
{
    if (a & Qt::AlignHCenter)
        return TextParagraph::Align::Center;
    if (a & Qt::AlignRight)
        return TextParagraph::Align::Right;
    if (a & Qt::AlignJustify)
        return TextParagraph::Align::Justify;
    return TextParagraph::Align::Left;
}

const char* alignName(TextParagraph::Align a)
{
    switch (a) {
    case TextParagraph::Align::Center: return "center";
    case TextParagraph::Align::Right: return "right";
    case TextParagraph::Align::Justify: return "justify";
    default: return "left";
    }
}

QTextBlockFormat blockFormat(const TextParagraph& p)
{
    QTextBlockFormat bf;
    bf.setAlignment(alignToQt(p.align));
    QList<QTextOption::Tab> tabs;
    for (double mm : p.tabs)
        tabs << QTextOption::Tab(mm * TextObject::kUnitsPerMm, QTextOption::LeftTab);
    bf.setTabPositions(tabs);
    if (p.bullet)
        bf.setProperty(TextObject::kBulletProperty, true);
    if (p.numbered)
        bf.setProperty(TextObject::kNumberedProperty, true);
    if (p.dropCap > 0)
        bf.setProperty(TextObject::kDropCapProperty, p.dropCap);
    if (p.keepFirst > 1)
        bf.setProperty(TextObject::kKeepFirstProperty, p.keepFirst);
    if (p.keepLast > 1)
        bf.setProperty(TextObject::kKeepLastProperty, p.keepLast);
    if (p.rightTab)
        bf.setProperty(TextObject::kRightTabProperty, true);
    if (p.gridAlign != TextParagraph::GridAlign::AllLines)
        bf.setProperty(TextObject::kGridAlignProperty, int(p.gridAlign));
    if (!p.tabLeader.isEmpty())
        bf.setProperty(TextObject::kTabLeaderProperty, p.tabLeader);
    if (!p.anchor.isEmpty())
        bf.setProperty(TextObject::kAnchorProperty, p.anchor);
    // Abstände in Layout-Einheiten; TextFlow setzt sie beim Zeilenfall um
    bf.setLeftMargin(p.indentLeft * TextObject::kUnitsPerMm);
    bf.setRightMargin(p.indentRight * TextObject::kUnitsPerMm);
    bf.setTextIndent(p.indentFirst * TextObject::kUnitsPerMm);
    bf.setTopMargin(p.spaceBefore * kPtToUnits);
    bf.setBottomMargin(p.spaceAfter * kPtToUnits);
    if (p.lineSpacing != 100.0)
        bf.setLineHeight(p.lineSpacing, QTextBlockFormat::ProportionalHeight);
    if (!p.style.isEmpty())
        bf.setProperty(kParagraphStyleProperty, p.style);
    return bf;
}

void readBlockFormat(const QTextBlockFormat& bf, TextParagraph& p)
{
    p.indentLeft = bf.leftMargin() / TextObject::kUnitsPerMm;
    p.indentRight = bf.rightMargin() / TextObject::kUnitsPerMm;
    p.indentFirst = bf.textIndent() / TextObject::kUnitsPerMm;
    p.spaceBefore = bf.topMargin() / kPtToUnits;
    p.spaceAfter = bf.bottomMargin() / kPtToUnits;
    p.lineSpacing = bf.lineHeightType() == QTextBlockFormat::ProportionalHeight ? bf.lineHeight() : 100.0;
    p.style = bf.stringProperty(kParagraphStyleProperty);
    p.keepFirst = std::max(1, bf.intProperty(TextObject::kKeepFirstProperty));
    p.keepLast = std::max(1, bf.intProperty(TextObject::kKeepLastProperty));
    p.rightTab = bf.boolProperty(TextObject::kRightTabProperty);
    p.gridAlign = TextParagraph::GridAlign(std::clamp(bf.intProperty(TextObject::kGridAlignProperty), 0, 2));
    p.tabLeader = bf.stringProperty(TextObject::kTabLeaderProperty);
    p.anchor = bf.stringProperty(TextObject::kAnchorProperty);
}

QJsonObject formatToJson(const CharFormat& f)
{
    QJsonObject o;
    o[QStringLiteral("font")] = f.family;
    o[QStringLiteral("size")] = f.sizePt;
    if (f.bold)
        o[QStringLiteral("bold")] = true;
    if (f.italic)
        o[QStringLiteral("italic")] = true;
    if (f.underline)
        o[QStringLiteral("underline")] = true;
    if (f.strikeout)
        o[QStringLiteral("strikeout")] = true;
    if (f.caps != CharFormat::Caps::Normal)
        o[QStringLiteral("caps")] = f.caps == CharFormat::Caps::Upper   ? QStringLiteral("upper")
                                    : f.caps == CharFormat::Caps::Lower ? QStringLiteral("lower")
                                                                        : QStringLiteral("smallcaps");
    if (f.color)
        o[QStringLiteral("color")] = f.color->toHex();
    if (f.tracking != 0.0)
        o[QStringLiteral("tracking")] = f.tracking;
    if (!f.style.isEmpty())
        o[QStringLiteral("charStyle")] = f.style;
    if (!f.colorStyle.isEmpty())
        o[QStringLiteral("colorStyle")] = f.colorStyle;
    if (!f.hyperlink.isEmpty())
        o[QStringLiteral("hyperlink")] = f.hyperlink;
    return o;
}

CharFormat formatFromJson(const QJsonObject& o)
{
    CharFormat f;
    f.family = o.value(QStringLiteral("font")).toString(f.family);
    f.sizePt = o.value(QStringLiteral("size")).toDouble(f.sizePt);
    f.bold = o.value(QStringLiteral("bold")).toBool();
    f.italic = o.value(QStringLiteral("italic")).toBool();
    f.underline = o.value(QStringLiteral("underline")).toBool();
    f.strikeout = o.value(QStringLiteral("strikeout")).toBool();
    {
        const QString caps = o.value(QStringLiteral("caps")).toString();
        f.caps = caps == QLatin1String("upper")       ? CharFormat::Caps::Upper
                 : caps == QLatin1String("lower")     ? CharFormat::Caps::Lower
                 : caps == QLatin1String("smallcaps") ? CharFormat::Caps::SmallCaps
                                                      : CharFormat::Caps::Normal;
    }
    if (o.contains(QStringLiteral("color")))
        f.color = Color::fromHex(o.value(QStringLiteral("color")).toString());
    f.tracking = o.value(QStringLiteral("tracking")).toDouble();
    f.style = o.value(QStringLiteral("charStyle")).toString();
    f.colorStyle = o.value(QStringLiteral("colorStyle")).toString();
    f.hyperlink = o.value(QStringLiteral("hyperlink")).toString();
    return f;
}

} // namespace

TextParagraph TextObject::paragraphFormat(const QTextBlockFormat& bf)
{
    TextParagraph p;
    p.align = alignFromQt(bf.alignment());
    for (const QTextOption::Tab& t : bf.tabPositions())
        p.tabs << t.position / kUnitsPerMm;
    p.bullet = bf.property(kBulletProperty).toBool();
    p.numbered = bf.property(kNumberedProperty).toBool();
    p.dropCap = bf.property(kDropCapProperty).toInt();
    readBlockFormat(bf, p);
    return p;
}

QTextBlockFormat TextObject::blockFormatFor(const TextParagraph& paragraph)
{
    return blockFormat(paragraph);
}

QTextCharFormat TextObject::toQtFormat(const CharFormat& format)
{
    return toQtImpl(format);
}

CharFormat TextObject::fromQtFormat(const QTextCharFormat& format)
{
    return fromQtImpl(format);
}

Qt::Alignment TextObject::toQtAlignment(TextParagraph::Align align)
{
    return alignToQt(align);
}

TextParagraph::Align TextObject::fromQtAlignment(Qt::Alignment align)
{
    return alignFromQt(align);
}

TextObject::TextObject(Kind kind, const QSizeF& frame) : m_kind(kind), m_frame(frame)
{
    setPlainText(QString(), CharFormat{QStringLiteral("Arial"), kind == Kind::Paragraph ? 12.0 : 24.0});
}

void TextObject::setFrameSize(const QSizeF& size)
{
    m_frame = size;
    invalidate();
}

void TextObject::setAutoHeight(bool on)
{
    if (m_autoHeight == on)
        return;
    if (!on && growsWithText())
        m_frame.setHeight(frameSize().height()); // fester Rahmen in der Höhe, die der Text gerade hat
    m_autoHeight = on;
    invalidate();
}

bool TextObject::growsWithText() const
{
    return m_kind == Kind::Paragraph && m_autoHeight && !m_chain && m_next == 0 && m_columns == 1;
}

QSizeF TextObject::frameSize() const
{
    if (growsWithText())
        return QSizeF(m_frame.width(), cache().autoHeight);
    return m_frame;
}

void TextObject::setParagraphs(const QList<TextParagraph>& paragraphs)
{
    m_paragraphs = paragraphs;
    if (m_paragraphs.isEmpty())
        m_paragraphs << TextParagraph{};
    for (TextParagraph& p : m_paragraphs) {
        if (p.runs.isEmpty())
            p.runs << TextRun{};
    }
    invalidate();
}

void TextObject::setPlainText(const QString& text, const CharFormat& format)
{
    QList<TextParagraph> list;
    for (const QString& line : text.split(QLatin1Char('\n'))) {
        TextParagraph p;
        p.runs << TextRun{line, format};
        list << p;
    }
    setParagraphs(list);
}

QString TextObject::plainText() const
{
    QStringList lines;
    for (const TextParagraph& p : m_paragraphs) {
        QString line;
        for (const TextRun& r : p.runs)
            line += r.text;
        lines << line;
    }
    return lines.join(QLatin1Char('\n'));
}

void TextObject::applyToAll(const std::function<void(CharFormat&)>& fn)
{
    for (TextParagraph& p : m_paragraphs) {
        for (TextRun& r : p.runs)
            fn(r.format);
    }
    invalidate();
}

void TextObject::applyToParagraphs(const std::function<void(TextParagraph&)>& fn)
{
    for (TextParagraph& p : m_paragraphs)
        fn(p);
    invalidate();
}

void TextObject::setAlignment(TextParagraph::Align align)
{
    for (TextParagraph& p : m_paragraphs)
        p.align = align;
    invalidate();
}

void TextObject::setFollowsBaselineGrid(bool on)
{
    if (m_followGrid != on) {
        m_followGrid = on;
        invalidate();
    }
}

void TextObject::setBaselineGridLines(const QList<double>& lines) const
{
    if (m_grid != lines) {
        m_grid = lines;
        invalidate();
    }
}

void TextObject::setColumns(int count, double gutterMm)
{
    m_columns = std::clamp(count, 1, 20);
    m_gutter = std::max(0.0, gutterMm);
    invalidate();
}

void TextObject::setWrapObstacles(const QPainterPath& area) const
{
    if (area == m_wrap)
        return;
    m_wrap = area;
    invalidate();
}

TextFlow::FrameOptions TextObject::ownOptions() const
{
    return TextFlow::FrameOptions{m_columns, m_gutter, m_wrap};
}

QList<TextFlow::FrameOptions> TextObject::flowOptions() const
{
    QList<TextFlow::FrameOptions> list{ownOptions()};
    list << m_followerOptions;
    return list;
}

QList<QList<double>> TextObject::flowGrids() const
{
    QList<QList<double>> grids{m_grid};
    grids << m_followerGrids;
    return grids;
}

void TextObject::setHyphenationLanguage(const QString& code) const
{
    if (m_hyphenLanguage != code) {
        m_hyphenLanguage = code;
        invalidate();
    }
}

void TextObject::setHyphenate(bool on)
{
    m_hyphenate = on;
    invalidate();
}

namespace {
bool s_highlightFields = false;
bool s_markMerged = false;
QStringList s_knownFields;
thread_local bool t_screenPaint = false;
thread_local bool t_nameFields = false; // fieldAt: eingesetzte Werte mit dem Feldnamen als Hinweistext bauen
bool highlightActive() { return s_highlightFields && t_screenPaint; }
bool markMergedActive() { return s_markMerged && t_screenPaint; }
// Unbekanntes Feld (Etiketten): nicht in der Liste, die Liste hat Spalten
bool unknownField(const QString& name)
{
    if (s_knownFields.isEmpty())
        return false;
    for (const QString& k : s_knownFields)
        if (k == name)
            return false;
    return true;
}
QTextCharFormat unknownFormat(QTextCharFormat f)
{
    f.setBackground(QColor(0xf5, 0x9e, 0x0b, 110)); // Warnfarbe
    return f;
}
const QRegularExpression& mergePattern();
} // namespace

std::unique_ptr<QTextDocument> TextObject::toDocument(bool withHyphens) const
{
    const Hyphenator* hyphenator = Hyphenator::forLanguage(m_hyphenLanguage);
    const bool hyphens = withHyphens && m_hyphenate && m_kind == Kind::Paragraph && hyphenator;
    auto doc = std::make_unique<QTextDocument>();
    doc->setUndoRedoEnabled(false);
    doc->setDocumentMargin(0);
    QTextCursor cursor(doc.get());
    int footnoteNumber = -1; // erste Nummer erst bei der ersten Fussnote holen
    const double shrink = shrinkScale();
    auto scaled = [shrink](CharFormat f) {
        f.sizePt *= shrink;
        return toQtImpl(f);
    };
    bool firstBlock = true;
    for (int i = 0; i < m_paragraphs.size(); ++i) {
        const TextParagraph& p = m_paragraphs[i];
        if (withHyphens && mergeRecord().id != 0 && hasFields()) {
            // Seriendruck: ein Absatz, der nur aus Feldern besteht und lauter leere Werte ergibt, entfällt (keine Leerzeile)
            QString before, after;
            for (const TextRun& r : p.runs) {
                before += r.text;
                after += applyMerge(r.text, mergeRecord());
            }
            if (before != after && after.trimmed().isEmpty() && !mergeFieldNames(before).isEmpty())
                continue;
        }
        const QTextCharFormat first = scaled(p.runs.isEmpty() ? CharFormat{} : p.runs.first().format);
        if (firstBlock) {
            firstBlock = false;
            cursor.setBlockFormat(blockFormat(p));
            cursor.setBlockCharFormat(first);
        } else {
            cursor.insertBlock(blockFormat(p), first);
        }
        for (const TextRun& run : p.runs) {
            const QTextCharFormat runFormat = scaled(run.format);
            if (!hasFields()) {
                cursor.insertText(hyphens ? hyphenator->withSoftHyphens(run.text) : run.text, runFormat);
                continue;
            }
            // Seriendruck: im Satz die Werte des Datensatzes
            TextRun merged = run;
            if (withHyphens)
                merged.text = applyMerge(run.text, mergeRecord());
            // Platzhalter-Vorschau: ohne Datensatz die {Felder} hinterlegt (nicht druckend, nur auf der Zeichenfläche)
            struct Segment {
                QString text;
                QTextCharFormat format;
            };
            QList<Segment> segments;
            if (withHyphens && mergeRecord().id == 0 && highlightActive() && merged.text.contains(QLatin1Char('{'))) {
                QTextCharFormat marked = runFormat;
                marked.setBackground(QColor(0x2f, 0x80, 0xed, 56));
                qsizetype last = 0;
                for (auto it = mergePattern().globalMatch(merged.text); it.hasNext();) {
                    const QRegularExpressionMatch m = it.next();
                    if (m.capturedStart() > last)
                        segments.append({merged.text.mid(last, m.capturedStart() - last), runFormat});
                    const QString fname = (m.capturedLength(1) > 0 ? m.captured(1) : m.captured(2)).trimmed();
                    segments.append({m.captured(0), unknownField(fname) ? unknownFormat(runFormat) : marked});
                    last = m.capturedEnd();
                }
                if (last < merged.text.size())
                    segments.append({merged.text.mid(last), runFormat});
            } else if (withHyphens && mergeRecord().id != 0 && (markMergedActive() || t_nameFields) && run.text.contains(QLatin1Char('{'))) {
                // Etikett für Etikett: die Werte aus der Liste dezent hinterlegt (nur Bildschirm)
                QTextCharFormat marked = runFormat;
                marked.setBackground(QColor(0x2f, 0x80, 0xed, 36));
                qsizetype last = 0;
                for (auto it = mergePattern().globalMatch(run.text); it.hasNext();) {
                    const QRegularExpressionMatch m = it.next();
                    if (m.capturedStart() > last)
                        segments.append({run.text.mid(last, m.capturedStart() - last), runFormat});
                    const QString name = (m.capturedLength(1) > 0 ? m.captured(1) : m.captured(2)).trimmed();
                    if (mergeRecord().values.contains(name)) {
                        QTextCharFormat named = marked;
                        named.setToolTip(name);
                        segments.append({mergeRecord().values.value(name), named});
                    }
                    else
                        segments.append({m.captured(0), mergeRecord().blankUnknown ? unknownFormat(runFormat) : runFormat});
                    last = m.capturedEnd();
                }
                if (last < run.text.size())
                    segments.append({run.text.mid(last), runFormat});
            } else {
                segments.append({merged.text, runFormat});
            }
            for (const Segment& segment : std::as_const(segments)) {
                const QString& segText = segment.text;
                const QTextCharFormat cf = segment.format;
                const FieldContext ctx = fieldContext();
                QString plain;
                auto flush = [&] {
                    if (!plain.isEmpty())
                        cursor.insertText(hyphens ? hyphenator->withSoftHyphens(plain) : plain, cf);
                    plain.clear();
                };
                for (qsizetype k = 0; k < segText.size(); ++k) {
                    const QChar ch = segText.at(k);
                    if (ch == QChar(kVariableStart)) {
                        const qsizetype end = segText.indexOf(QChar(kVariableEnd), k + 1);
                        if (end > k) {
                            flush();
                            const QString spec = segText.mid(k + 1, end - k - 1);
                            if (withHyphens && spec.startsWith(QLatin1String("fn:"))) {
                                // Fussnote: hochgestellte Nummer (fortlaufend im Dokument), Text als Eigenschaft für den Satz
                                if (footnoteNumber < 0)
                                    footnoteNumber = (m_variables ? m_variables(ctx.page, QStringLiteral("fnbase:%1").arg(chainHead())).toInt() : 0) + 1;
                                QTextCharFormat mark = cf;
                                mark.setVerticalAlignment(QTextCharFormat::AlignSuperScript);
                                mark.setProperty(kFootnoteFormatProperty, spec.mid(3));
                                cursor.insertText(QString::number(footnoteNumber++), mark);
                                k = end;
                                continue;
                            }
                            if (withHyphens) {
                                const QString value = m_variables ? m_variables(ctx.page, spec) : QString();
                                if (!value.isEmpty())
                                    cursor.insertText(value, cf);
                            } else {
                                QTextCharFormat field = cf;
                                field.setProperty(kVariableProperty, spec);
                                cursor.insertText(variableLabel(spec), field);
                            }
                            k = end;
                            continue;
                        }
                    }
                    if (ch != QChar(kPageNumberField) && ch != QChar(kPageCountField)) {
                        plain += ch;
                        continue;
                    }
                    flush();
                    if (withHyphens) {
                        cursor.insertText(QString::number(ch == QChar(kPageNumberField) ? ctx.page : ctx.count), cf);
                    } else {
                        QTextCharFormat field = cf;
                        field.setProperty(kFieldProperty, int(ch.unicode()));
                        cursor.insertText(QStringLiteral("#"), field);
                    }
                }
                flush();
            }
        }
    }
    prepareLayout(*doc);
    return doc;
}

void TextObject::prepareLayout(QTextDocument& doc) const
{
    QTextOption option = doc.defaultTextOption();
    option.setTabStopDistance(kDefaultTabMm * kUnitsPerMm);
    if (m_kind == Kind::Paragraph) {
        option.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        doc.setDefaultTextOption(option);
        doc.setTextWidth(std::max(1.0, m_frame.width() * kUnitsPerMm));
    } else {
        option.setWrapMode(QTextOption::NoWrap);
        doc.setDefaultTextOption(option);
        doc.setTextWidth(-1);
    }
}

void TextObject::setFromDocument(const QTextDocument& doc)
{
    QList<TextParagraph> list;
    QSet<QString> anchors;
    for (QTextBlock block = doc.begin(); block.isValid(); block = block.next()) {
        TextParagraph p;
        const QTextBlockFormat bf = block.blockFormat();
        p.align = alignFromQt(bf.alignment());
        for (const QTextOption::Tab& t : bf.tabPositions())
            p.tabs << t.position / kUnitsPerMm;
        p.bullet = bf.property(kBulletProperty).toBool();
        p.numbered = bf.property(kNumberedProperty).toBool();
        p.dropCap = bf.property(kDropCapProperty).toInt();
        readBlockFormat(bf, p);
        if (!p.anchor.isEmpty()) {
            if (anchors.contains(p.anchor))
                p.anchor.clear(); // Kopie durch Absatzumbruch: der erste behält den Anker
            else
                anchors.insert(p.anchor);
        }
        for (auto it = block.begin(); !it.atEnd(); ++it) {
            const QTextFragment fragment = it.fragment();
            if (!fragment.isValid())
                continue;
            const CharFormat f = fromQtImpl(fragment.charFormat());
            // Felder (beim Bearbeiten «#») wieder als Feldzeichen
            QString text = fragment.text();
            if (const int field = fragment.charFormat().property(kFieldProperty).toInt(); field > 0)
                text = QString(text.size(), QChar(char16_t(field)));
            if (const QString spec = fragment.charFormat().property(kVariableProperty).toString(); !spec.isEmpty()) {
                // ein Schild je Variable; nebeneinander gleiche teilen sich ein Fragment
                const qsizetype label = std::max<qsizetype>(1, variableLabel(spec).size());
                const qsizetype n = std::max<qsizetype>(1, (text.size() + label / 2) / label);
                text.clear();
                for (qsizetype i = 0; i < n; ++i)
                    text += variableText(spec);
            }
            // Nachbarn mit gleichem Format zusammenfassen
            if (!p.runs.isEmpty() && p.runs.last().format == f)
                p.runs.last().text += text;
            else
                p.runs << TextRun{text, f};
        }
        if (p.runs.isEmpty())
            p.runs << TextRun{QString(), fromQtImpl(block.charFormat())};
        list << p;
    }
    setParagraphs(list);
}

namespace {
TextObject::FieldContext s_defaultFields;
thread_local const TextObject::FieldContext* t_fields = nullptr;
TextObject::MergeRecord s_defaultMerge;
thread_local const TextObject::MergeRecord* t_merge = nullptr;
const QRegularExpression& mergePattern()
{
    // {Feldname} (ROKA 01.12.: geschweifte Klammern gibt es auf jeder Tastatur); «Feldname» aus älteren Dokumenten
    static const QRegularExpression re(QStringLiteral("\\{([^{}\n]{1,64})\\}|«([^«»\n]{1,64})»"));
    return re;
}
} // namespace

void TextObject::setDefaultMergeRecord(const MergeRecord& record)
{
    s_defaultMerge = record;
}

void TextObject::setHighlightFields(bool on)
{
    s_highlightFields = on;
}

void TextObject::setKnownFields(const QStringList& names)
{
    s_knownFields = names;
}

void TextObject::setMarkMergedValues(bool on)
{
    s_markMerged = on;
}

bool TextObject::markMergedValues()
{
    return s_markMerged;
}

bool TextObject::highlightFields()
{
    return s_highlightFields;
}

QString TextObject::fieldAt(const QPointF& docPoint) const
{
    if (m_kind != Kind::Paragraph || mergeRecord().id == 0 || !hasFields() || hasEnvelope() || fitted())
        return {};
    bool ok = false;
    const QPointF local = transform().inverted(&ok).map(docPoint);
    if (!ok)
        return {};
    const bool saved = t_nameFields;
    t_nameFields = true;
    const std::unique_ptr<QTextDocument> doc = toDocument(true);
    t_nameFields = saved;
    const QSizeF size = growsWithText() ? QSizeF(m_frame.width(), kGrowingFrameHeight) : m_frame;
    const TextFlow flow(*doc, {size}, true, flowGrids(), flowOptions());
    const int pos = flow.positionAt(0, local);
    // das Zeichen rechts oder links der Einfügemarke gehört zum Feld, wenn der Punkt in seinem Kasten liegt
    for (const int at : {pos, pos - 1}) {
        if (at < 0)
            continue;
        QTextCursor c(doc.get());
        c.setPosition(at + 1);
        const QString tip = c.charFormat().toolTip();
        if (tip.isEmpty())
            continue;
        const TextFlow::Caret a = flow.caret(at);
        const TextFlow::Caret b = flow.caret(at + 1);
        const bool sameLine = std::abs(a.top.y() - b.top.y()) < 0.01;
        const double left = std::min(a.top.x(), sameLine ? b.top.x() : a.top.x());
        const double right = sameLine ? std::max(a.top.x(), b.top.x()) : a.top.x() + 1.0;
        if (local.y() >= a.top.y() && local.y() <= a.top.y() + a.height && local.x() >= left && local.x() <= right)
            return tip;
    }
    return {};
}

TextObject::ScreenScope::ScreenScope() : m_saved(t_screenPaint)
{
    t_screenPaint = true;
}

TextObject::ScreenScope::~ScreenScope()
{
    t_screenPaint = m_saved;
}

namespace {
TextObject::ShrinkState s_defaultShrink;
thread_local const TextObject::ShrinkState* t_shrink = nullptr;
thread_local double t_forcedScale = 0.0;
const TextObject::ShrinkState& shrinkState()
{
    return t_shrink ? *t_shrink : s_defaultShrink;
}
} // namespace

void TextObject::setDefaultShrink(const ShrinkState& state)
{
    s_defaultShrink = state;
}

TextObject::ShrinkScope::ShrinkScope(const ShrinkState& state) : m_saved(t_shrink), m_state(state)
{
    t_shrink = &m_state;
}

TextObject::ShrinkScope::~ShrinkScope()
{
    t_shrink = m_saved;
}

bool TextObject::fitsAt(const QSizeF& page, double scale) const
{
    const double saved = t_forcedScale;
    t_forcedScale = scale;
    std::unique_ptr<QTextDocument> doc = toDocument(true);
    prepareLayout(*doc);
    t_forcedScale = saved;
    const double u = kUnitsPerMm;
    // Ohne boundingRect()/frameSize(): beide bauen den Zwischenspeicher, der nicht mit einem fremden Faktor gefüllt werden darf
    const QTransform t = transform();
    if (m_kind == Kind::Paragraph) {
        const double needed = doc->size().height() / u;
        const double available = m_autoHeight ? page.height() - t.dy() : m_frame.height();
        return needed <= available + 0.3;
    }
    return doc->idealWidth() / u <= page.width() - std::max(0.0, t.dx()) + 0.3;
}

double TextObject::shrinkScale() const
{
    if (t_forcedScale > 0)
        return t_forcedScale;
    const ShrinkState& st = shrinkState();
    // Auch Text ohne Platzhalter: der Wert einer gebundenen Textspalte steht als fester Text im Etikett (LabelModel)
    if (!st.on || mergeRecord().id == 0)
        return 1.0;
    if (fitsAt(st.page, 1.0))
        return 1.0;
    double lo = kMinShrink, hi = 1.0;
    if (!fitsAt(st.page, lo))
        return lo; // passt auch so nicht: zählt als «zu lang»
    for (int i = 0; i < 7; ++i) {
        const double mid = (lo + hi) / 2;
        (fitsAt(st.page, mid) ? lo : hi) = mid;
    }
    return lo;
}

const TextObject::MergeRecord& TextObject::mergeRecord()
{
    return t_merge ? *t_merge : s_defaultMerge;
}

TextObject::MergeScope::MergeScope(const MergeRecord& record)
    : m_saved(t_merge)
{
    t_merge = &record;
}

TextObject::MergeScope::~MergeScope()
{
    t_merge = m_saved;
}

QStringList TextObject::mergeFieldNames(const QString& text)
{
    QStringList out;
    for (auto it = mergePattern().globalMatch(text); it.hasNext();) {
        const QRegularExpressionMatch m = it.next();
        const QString name = (m.capturedLength(1) > 0 ? m.captured(1) : m.captured(2)).trimmed();
        if (!out.contains(name))
            out << name;
    }
    return out;
}

QString TextObject::applyMerge(const QString& text, const MergeRecord& record)
{
    if (record.id == 0 || (!text.contains(QLatin1Char('{')) && !text.contains(QChar(0x00AB))))
        return text;
    QString out;
    int last = 0;
    for (auto it = mergePattern().globalMatch(text); it.hasNext();) {
        const QRegularExpressionMatch m = it.next();
        const QString name = (m.capturedLength(1) > 0 ? m.captured(1) : m.captured(2)).trimmed();
        out += text.mid(last, m.capturedStart() - last);
        if (record.values.contains(name))
            out += record.values.value(name);
        else if (!(record.blankUnknown && !t_screenPaint))
            out += m.captured(0);
        last = m.capturedEnd();
    }
    return out + text.mid(last);
}

QString TextObject::resolvedFamily(const QString& name)
{
    return resolveFamily(name).family;
}

QString TextObject::variableText(const QString& spec)
{
    return QChar(kVariableStart) + spec + QChar(kVariableEnd);
}

QStringList TextObject::variableSpecs(const QString& text)
{
    QStringList out;
    qsizetype from = 0;
    while ((from = text.indexOf(QChar(kVariableStart), from)) >= 0) {
        const qsizetype end = text.indexOf(QChar(kVariableEnd), from + 1);
        if (end < 0)
            break;
        out << text.mid(from + 1, end - from - 1);
        from = end + 1;
    }
    return out;
}

QString TextObject::variableLabel(const QString& spec)
{
    const QString kind = spec.section(QLatin1Char(':'), 0, 0);
    QString name;
    if (kind == QLatin1String("heading"))
        name = QObject::tr("Kolumnentitel: %1").arg(spec.section(QLatin1Char(':'), 1, 1));
    else if (kind == QLatin1String("date"))
        name = QObject::tr("Datum");
    else if (kind == QLatin1String("file"))
        name = QObject::tr("Dateiname");
    else if (kind == QLatin1String("ref"))
        name = QObject::tr("Querverweis");
    else if (kind == QLatin1String("fn"))
        name = QObject::tr("Fussnote: %1").arg(spec.mid(3).left(24) + (spec.size() > 27 ? QStringLiteral("…") : QString()));
    else if (kind == QLatin1String("ci"))
        name = spec.section(QLatin1Char(':'), 1); // Textvariable aus dem CI: ihr Name, z. B. «‹Impressum›»
    else
        name = kind;
    return QStringLiteral("\u2039") + name + QStringLiteral("\u203A");
}

void TextObject::setVariableResolver(VariableResolver resolver, quint64 revision) const
{
    m_variables = std::move(resolver);
    m_variableRevision = revision;
}

bool TextObject::hasVariables() const
{
    if (m_hasVariables < 0) {
        m_hasVariables = 0;
        for (const TextParagraph& p : m_paragraphs)
            for (const TextRun& r : p.runs)
                if (r.text.contains(QChar(kVariableStart)))
                    m_hasVariables = 1;
    }
    return m_hasVariables == 1;
}

void TextObject::setDefaultFieldContext(const FieldContext& context)
{
    s_defaultFields = context;
}

TextObject::FieldContext TextObject::fieldContext()
{
    return t_fields ? *t_fields : s_defaultFields;
}

TextObject::FieldScope::FieldScope(int page, int count)
    : m_context{page, count}, m_saved(t_fields)
{
    t_fields = &m_context;
}

TextObject::FieldScope::~FieldScope()
{
    t_fields = m_saved;
}

bool TextObject::hasFields() const
{
    if (m_hasFields < 0) {
        m_hasFields = 0;
        for (const TextParagraph& p : m_paragraphs)
            for (const TextRun& r : p.runs)
                if (r.text.contains(QChar(kPageNumberField)) || r.text.contains(QChar(kPageCountField)) || r.text.contains(QChar(0x00AB))
                    || r.text.contains(QChar(kVariableStart))
                    || r.text.contains(QLatin1Char('{')))
                    m_hasFields = 1;
    }
    return m_hasFields == 1;
}

const TextObject::Cache& TextObject::cache() const
{
    if (hasFields()) {
        const FieldContext f = fieldContext();
        std::shared_ptr<const Cache>& slot = m_fieldCaches[{f.page, f.count, mergeRecord().id + (shrinkState().on ? 0x40000000 : 0) + (highlightActive() ? 0x20000000 + int(qHash(s_knownFields.join(QLatin1Char('|'))) & 0xFFFFF) : 0) + (t_screenPaint ? 0x10000000 : 0), hasVariables() ? m_variableRevision : 0}];
        if (!slot)
            slot = buildCache();
        m_cache = slot; // Folgerahmen teilen den zuletzt gesetzten
        return *slot;
    }
    if (!m_cache)
        m_cache = buildCache();
    return *m_cache;
}

std::shared_ptr<const TextObject::Cache> TextObject::buildCache() const
{
    {
        auto c = std::make_shared<Cache>();
        const std::unique_ptr<QTextDocument> doc = toDocument(true);
        QList<QSizeF> frames;
        const bool grows = growsWithText();
        if (m_kind == Kind::Paragraph)
            frames << (grows ? QSizeF(m_frame.width(), kGrowingFrameHeight) : m_frame) << m_followerSizes;
        // Fussnoten (Mengentext): Nummern im Text finden, je Rahmen unten Platz für ihre Texte lassen und neu setzen,
        // bis die Verteilung stabil ist
        struct Note {
            int position = 0;
            QString number, text;
            QTextCharFormat format;
        };
        QList<Note> notes;
        if (m_kind == Kind::Paragraph) {
            for (QTextBlock block = doc->begin(); block.isValid(); block = block.next())
                for (auto it = block.begin(); !it.atEnd(); ++it)
                    if (const QTextFragment fr = it.fragment(); fr.isValid() && fr.charFormat().hasProperty(kFootnoteFormatProperty))
                        notes << Note{fr.position(), fr.text(), fr.charFormat().property(kFootnoteFormatProperty).toString(), fr.charFormat()};
        }
        std::vector<double> reserved(std::size_t(frames.size()), 0.0);
        std::vector<std::unique_ptr<TextFlow>> noteFlows(std::size_t(frames.size()));
        std::vector<std::unique_ptr<QTextDocument>> notesDocs;
        std::unique_ptr<TextFlow> flowPtr;
        for (int pass = 0; pass < 4; ++pass) {
            QList<QSizeF> sized = frames;
            for (int i = 0; i < sized.size(); ++i)
                sized[i].setHeight(std::max(1.0, sized[i].height() - reserved[std::size_t(i)]));
            flowPtr = std::make_unique<TextFlow>(*doc, sized, m_kind == Kind::Paragraph, flowGrids(), flowOptions());
            if (notes.isEmpty())
                break;
            std::vector<double> needed(std::size_t(frames.size()), 0.0);
            for (int i = 0; i < frames.size(); ++i) {
                // Fussnotentexte dieses Rahmens: Nummer, Halbgeviert, Text; 80 % der Schrift
                auto notesDoc = std::make_unique<QTextDocument>();
                notesDoc->setDocumentMargin(0);
                QTextCursor nc(notesDoc.get());
                bool any = false;
                for (const Note& n : notes) {
                    if (flowPtr->caret(n.position).frame != i)
                        continue;
                    QTextCharFormat f = n.format;
                    f.clearProperty(kFootnoteFormatProperty);
                    f.setVerticalAlignment(QTextCharFormat::AlignNormal);
                    QFont font = f.font();
                    font.setPixelSize(std::max(1, int(std::lround(font.pixelSize() * 0.8))));
                    f.setFont(font);
                    if (any)
                        nc.insertBlock();
                    nc.setBlockCharFormat(f);
                    nc.insertText(n.number + QChar(0x2002) + n.text, f);
                    any = true;
                }
                if (!any) {
                    noteFlows[std::size_t(i)].reset();
                    continue;
                }
                auto nf = std::make_unique<TextFlow>(*notesDoc, QList<QSizeF>{QSizeF(frames[i].width(), 100000.0)}, true);
                needed[std::size_t(i)] = nf->extent().height() + 3.0; // Abstand und Trennlinie darüber
                noteFlows[std::size_t(i)] = std::move(nf);
                notesDocs.push_back(std::move(notesDoc));
            }
            if (needed == reserved)
                break;
            reserved = needed;
        }
        const TextFlow& flow = *flowPtr;
        // Automatische Höhe: so hoch wie der gesetzte Text, die Fussnoten darunter
        if (grows)
            c->autoHeight = flow.extent().height() + (reserved.empty() ? 0.0 : reserved.front());
        for (int i = 0; i < flow.frameCount(); ++i) {
            FrameContent f;
            f.pieces = flow.pieces(i);
            if (std::size_t(i) < noteFlows.size() && noteFlows[std::size_t(i)] && reserved[std::size_t(i)] > 0.0) {
                const double top = (grows && i == 0 ? c->autoHeight : frames[i].height()) - reserved[std::size_t(i)];
                Piece rule;
                rule.path.addRect(QRectF(0.0, top + 1.0, std::min(30.0, frames[i].width() * 0.3), 0.2));
                rule.extras = rule.path;
                f.pieces << rule;
                for (Piece p : noteFlows[std::size_t(i)]->pieces(0)) {
                    const QTransform shift = QTransform::fromTranslate(0.0, top + 3.0);
                    p.path = shift.map(p.path);
                    p.extras = shift.map(p.extras);
                    for (QGlyphRun& run : p.runs) {
                        QList<QPointF> pos = run.positions();
                        for (QPointF& q : pos)
                            q += QPointF(0.0, (top + 3.0) * kUnitsPerMm);
                        run.setPositions(pos);
                    }
                    f.pieces << p;
                }
            }
            f.all.setFillRule(Qt::WindingFill);
            for (const Piece& p : f.pieces)
                f.all.addPath(p.path);
            c->frames << f;
        }
        if (flow.frameCount() > 0)
            c->glyphs = flow.glyphs(0);
        c->extent = flow.extent();
        c->overflow = flow.overflows();
        return c;
    }
}

const TextObject::FrameContent* TextObject::content() const
{
    const Cache& c = m_source ? *m_source : cache();
    const int index = m_source ? m_chainIndex : 0;
    return index < c.frames.size() ? &c.frames[index] : nullptr;
}

const QList<TextObject::Piece>& TextObject::pieces() const
{
    static const QList<Piece> none;
    const FrameContent* c = content();
    return c ? c->pieces : none;
}

QPainterPath TextObject::localPath() const
{
    const FrameContent* c = content();
    return c ? c->all : QPainterPath();
}

bool TextObject::overflows() const
{
    return m_kind == Kind::Paragraph && (m_source ? m_source->overflow : cache().overflow);
}

void TextObject::clearChain() const
{
    if (!m_followerSizes.isEmpty() || !m_followerGrids.isEmpty() || !m_followerOptions.isEmpty()) {
        m_followerSizes.clear();
        m_followerGrids.clear();
        m_followerOptions.clear();
        invalidate();
    }
    m_chain.reset();
    m_chainIndex = 0;
    m_source.reset();
}

QList<QList<TextParagraph>> TextObject::paragraphsByFrame() const
{
    // Bereiche aus dem Satz mit Trennstellen, die weichen Trennstriche danach wieder entfernen
    const std::unique_ptr<QTextDocument> doc = toDocument(true);
    QList<QSizeF> frames{frameSize()};
    frames << m_followerSizes;
    const TextFlow flow(*doc, frames, true, flowGrids(), flowOptions());
    QList<QList<TextParagraph>> result;
    for (int i = 0; i < flow.frameCount(); ++i) {
        auto [from, to] = flow.frameRange(i);
        if (i == flow.frameCount() - 1)
            to = doc->characterCount() - 1;
        if (to > from && doc->findBlock(to).position() == to)
            --to; // Absatzende zwischen zwei Rahmen gehört zu keinem
        QTextCursor cursor(doc.get());
        cursor.setPosition(from);
        cursor.setPosition(std::max(from, to), QTextCursor::KeepAnchor);
        QTextDocument part;
        QTextCursor(&part).insertFragment(cursor.selection());
        TextObject piece(Kind::Paragraph, m_frame);
        piece.setFromDocument(part);
        QList<TextParagraph> paragraphs = piece.paragraphs();
        for (TextParagraph& p : paragraphs) {
            for (TextRun& r : p.runs)
                r.text.remove(QChar(QChar::SoftHyphen));
        }
        // Leerer Rahmen: Format des Kettenendes für die erste Zeile
        if (from == to && !m_paragraphs.isEmpty())
            paragraphs = {TextParagraph{{TextRun{QString(), m_paragraphs.last().runs.last().format}}, m_paragraphs.last().align, {}}};
        result << paragraphs;
    }
    return result;
}

void TextObject::linkChains(std::vector<const TextObject*> texts)
{
    // Feste Reihenfolge: Bei zwei Vorgängern (z.B. nach dem Kopieren) gewinnt der ältere
    std::sort(texts.begin(), texts.end(), [](const TextObject* a, const TextObject* b) { return a->id() < b->id(); });
    QHash<NodeId, const TextObject*> byId;
    for (const TextObject* t : texts) {
        if (t->kind() == Kind::Paragraph)
            byId.insert(t->id(), t);
    }
    QHash<NodeId, NodeId> previous;
    for (const TextObject* t : texts) {
        if (t->kind() == Kind::Paragraph && t->m_next != t->id() && byId.contains(t->m_next) && !previous.contains(t->m_next))
            previous.insert(t->m_next, t->id());
    }
    QSet<NodeId> linked;
    for (const TextObject* head : texts) {
        if (head->kind() != Kind::Paragraph || previous.contains(head->id()))
            continue;
        QList<NodeId> ids{head->id()};
        QList<const TextObject*> followers;
        QList<QSizeF> sizes;
        QList<QList<double>> grids;
        QList<TextFlow::FrameOptions> options;
        for (const TextObject* cur = head; cur->m_next != 0;) {
            const TextObject* next = byId.value(cur->m_next);
            if (!next || previous.value(next->id()) != cur->id() || ids.contains(next->id()))
                break;
            ids << next->id();
            followers << next;
            sizes << next->m_frame;
            grids << next->m_grid;
            options << next->ownOptions();
            cur = next;
        }
        if (followers.isEmpty())
            continue;
        if (head->m_followerSizes != sizes || head->m_followerGrids != grids || head->m_followerOptions != options) {
            head->m_followerSizes = sizes;
            head->m_followerGrids = grids;
            head->m_followerOptions = options;
            head->invalidate();
        }
        auto chain = std::make_shared<const QList<NodeId>>(ids);
        head->m_chain = chain;
        head->m_chainIndex = 0;
        head->m_source.reset();
        head->cache();
        for (int i = 0; i < followers.size(); ++i) {
            followers[i]->m_chain = chain;
            followers[i]->m_chainIndex = i + 1;
            followers[i]->m_source = head->m_cache;
        }
        for (NodeId id : ids)
            linked.insert(id);
    }
    for (const TextObject* t : texts) {
        if (!linked.contains(t->id()))
            t->clearChain();
    }
}

QRectF TextObject::frameRect() const
{
    if (m_kind == Kind::Paragraph)
        return QRectF(QPointF(0, 0), frameSize());
    return cache().extent;
}

void TextObject::setPathFit(NodeId pathObject, double offset, double distance, bool flip)
{
    m_pathId = pathObject;
    m_pathOffset = offset;
    m_pathDistance = distance;
    m_pathFlip = flip;
    if (!pathObject)
        m_pathShape = QPainterPath();
}

void TextObject::resolvePath(const std::function<const DrawObject*(NodeId)>& find) const
{
    const DrawObject* o = m_pathId && m_pathId != id() ? find(m_pathId) : nullptr;
    m_pathShape = o ? o->path() : QPainterPath();
}

const TextObject::FrameContent& TextObject::fittedContent() const
{
    const Cache& c = cache();
    FitCache& f = m_fit;
    if (f.source == m_cache && f.shape == m_pathShape && f.offset == m_pathOffset && f.distance == m_pathDistance && f.flip == m_pathFlip)
        return f.content;
    f.source = m_cache;
    f.shape = m_pathShape;
    f.offset = m_pathOffset;
    f.distance = m_pathDistance;
    f.flip = m_pathFlip;
    f.content = FrameContent();
    f.content.all.setFillRule(Qt::WindingFill);
    // Pfad fein als Linienzug mit Bogenlängen
    const QPainterPath fine = warpPath(m_pathShape, [](const QPointF& p) { return p; }, 0.2);
    const QList<QPolygonF> polys = fine.toSubpathPolygons();
    if (polys.isEmpty() || polys.first().size() < 2)
        return f.content;
    QPolygonF poly = polys.first();
    if (m_pathFlip)
        std::reverse(poly.begin(), poly.end());
    QList<double> len{0.0};
    for (int i = 1; i < poly.size(); ++i)
        len << len.last() + QLineF(poly[i - 1], poly[i]).length();
    // Geschlossene Formen: der Text läuft über den Anfang hinweg weiter
    const bool closed = poly.size() > 2 && QLineF(poly.first(), poly.last()).length() < 1e-6 && len.last() > 0;
    // Punkt und Richtung bei Bogenlänge s (offen: ausserhalb geradlinig weiter)
    auto at = [&](double s, QPointF* tangent) {
        if (closed)
            s -= std::floor(s / len.last()) * len.last();
        int i = 1;
        while (i < poly.size() - 1 && len[i] < s)
            ++i;
        const QPointF a = poly[i - 1], b = poly[i];
        const double seg = std::max(1e-9, len[i] - len[i - 1]);
        *tangent = (b - a) / seg;
        return a + *tangent * (s - len[i - 1]);
    };
    const double y0 = c.glyphs.isEmpty() ? 0.0 : c.glyphs.first().baseline;
    for (const TextGlyph& g : c.glyphs) {
        QPointF t;
        const QPointF p = at(m_pathOffset + g.center, &t);
        const QPointF up(t.y(), -t.x()); // links der Laufrichtung = oben
        const QTransform m = QTransform::fromTranslate(-g.center, -y0) * QTransform().rotateRadians(std::atan2(t.y(), t.x()))
                             * QTransform::fromTranslate(p.x() + up.x() * m_pathDistance, p.y() + up.y() * m_pathDistance);
        const QPainterPath placed = m.map(g.path);
        Piece* target = nullptr;
        for (Piece& piece : f.content.pieces)
            if (piece.color == g.color)
                target = &piece;
        if (!target) {
            f.content.pieces << Piece{QPainterPath(), g.color, {}, {}};
            f.content.pieces.last().path.setFillRule(Qt::WindingFill);
            target = &f.content.pieces.last();
        }
        target->path.addPath(placed);
        f.content.all.addPath(placed);
    }
    return f.content;
}

QPainterPath TextObject::path() const
{
    if (fitted())
        return fittedContent().all;
    return DrawObject::path();
}

QList<TextObject::Piece> TextObject::shownPieces() const
{
    if (fitted())
        return fittedContent().pieces;
    QList<Piece> list = pieces();
    if (hasEnvelope())
        for (Piece& p : list)
            p.path = enveloped(p.path);
    return list;
}

QPainterPath TextObject::snapPath() const
{
    if (hasEnvelope() || fitted()) {
        // Verformter Text: das Rechteck um die Glyphen genügt zum Einrasten
        QPainterPath box;
        box.addRect(path().boundingRect());
        return box;
    }
    QPainterPath frame;
    frame.addPolygon(transform().map(QPolygonF(frameRect())));
    frame.closeSubpath();
    return frame;
}

QList<QLineF> TextObject::baselines() const
{
    QList<QLineF> out;
    if (hasEnvelope() || fitted())
        return out;
    const std::unique_ptr<QTextDocument> doc = toDocument(true);
    QList<QSizeF> frames;
    if (m_kind == Kind::Paragraph)
        frames << frameSize() << m_followerSizes;
    const TextFlow flow(*doc, frames, m_kind == Kind::Paragraph, flowGrids(), flowOptions());
    const double width = frameRect().width();
    for (int pos = 0, n = 0; n < 1000; ++n) {
        const TextFlow::Caret c = flow.caret(flow.lineStart(pos));
        if (c.frame != 0)
            break;
        out << transform().map(QLineF(0, c.baseline, width, c.baseline));
        const int next = flow.lineBelow(pos);
        if (flow.lineStart(next) == flow.lineStart(pos))
            break;
        pos = next;
    }
    return out;
}

QRectF TextObject::boundingRect() const
{
    if (hasEnvelope() || fitted())
        return path().boundingRect();
    return transform().map(QPolygonF(frameRect())).boundingRect();
}

bool TextObject::hitTest(const QPointF& point, double tolerance, bool treatAsFilled) const
{
    if (hasEnvelope() || fitted())
        return path().boundingRect().adjusted(-tolerance, -tolerance, tolerance, tolerance).contains(point);
    // Wie gewohnt trifft man Text überall in seinem Rahmen, nicht nur auf den Glyphen
    const QPolygonF frame = transform().map(QPolygonF(frameRect().adjusted(-tolerance, -tolerance, tolerance, tolerance)));
    return frame.containsPoint(point, Qt::OddEvenFill) || DrawObject::hitTest(point, tolerance, treatAsFilled);
}

void TextObject::applyTransform(const QTransform& m)
{
    // Text an Pfad folgt nur dem Pfad
    if (m_pathId != 0)
        return;
    const bool grows = growsWithText();
    if (grows)
        m_frame.setHeight(frameSize().height()); // die Höhe, die der Text jetzt hat (Strecken in der Höhe)
    DrawObject::applyTransform(m);
    if (m_kind == Kind::Paragraph) {
        // Automatische Höhe: nur in der Höhe gestreckt (Griff oben oder unten) = fester Rahmen in der neuen Höhe;
        // Breite (Seitengriffe) und gleichmässiges Skalieren behalten sie
        const QTransform t = transform();
        const double lx = std::hypot(t.m11(), t.m12());
        const double ly = std::hypot(t.m21(), t.m22());
        const bool sheared = std::abs(t.m11() * t.m21() + t.m12() * t.m22()) > 1e-9 * lx * ly;
        const QSizeF before = m_frame;
        absorbScale(m_frame);
        if (grows && !sheared && std::abs(ly - 1.0) > 1e-6 && std::abs(ly - lx) > 1e-6)
            m_autoHeight = false;
        if (before != m_frame || grows)
            invalidate();
    }
}

void TextObject::writeProperties(QJsonObject& out) const
{
    DrawObject::writeProperties(out);
    out[QStringLiteral("kind")] = m_kind == Kind::Paragraph ? QStringLiteral("paragraph") : QStringLiteral("artistic");
    if (m_kind == Kind::Paragraph) {
        // Automatische Höhe: die gesetzte Höhe (ältere Versionen lesen einen festen Rahmen in dieser Grösse)
        out[QStringLiteral("width")] = m_frame.width();
        out[QStringLiteral("height")] = growsWithText() ? frameSize().height() : m_frame.height();
        if (m_autoHeight)
            out[QStringLiteral("autoHeight")] = true;
        if (m_hyphenate)
            out[QStringLiteral("hyphenate")] = true;
        if (!m_generator.isEmpty())
            out[QStringLiteral("generator")] = m_generator;
        if (!m_followGrid)
            out[QStringLiteral("baselineGrid")] = false;
        if (m_columns > 1) {
            out[QStringLiteral("columns")] = m_columns;
            out[QStringLiteral("gutter")] = m_gutter;
        }
        if (m_next != 0)
            out[QStringLiteral("next")] = QString::number(m_next); // als Text wie die Ids
    }
    QJsonArray paragraphs;
    for (const TextParagraph& p : m_paragraphs) {
        QJsonObject po;
        if (p.align != TextParagraph::Align::Left)
            po[QStringLiteral("align")] = QLatin1String(alignName(p.align));
        if (!p.tabs.isEmpty()) {
            QJsonArray tabs;
            for (double t : p.tabs)
                tabs << t;
            po[QStringLiteral("tabs")] = tabs;
        }
        if (p.bullet)
            po[QStringLiteral("bullet")] = true;
        if (p.numbered)
            po[QStringLiteral("numbered")] = true;
        if (p.dropCap > 0)
            po[QStringLiteral("dropCap")] = p.dropCap;
        if (p.lineSpacing != 100.0)
            po[QStringLiteral("lineSpacing")] = p.lineSpacing;
        if (p.spaceBefore != 0.0)
            po[QStringLiteral("spaceBefore")] = p.spaceBefore;
        if (p.keepFirst > 1)
            po[QStringLiteral("keepFirst")] = p.keepFirst;
        if (p.keepLast > 1)
            po[QStringLiteral("keepLast")] = p.keepLast;
        if (p.rightTab)
            po[QStringLiteral("rightTab")] = true;
        if (p.gridAlign == TextParagraph::GridAlign::FirstLine)
            po[QStringLiteral("grid")] = QStringLiteral("first");
        else if (p.gridAlign == TextParagraph::GridAlign::None)
            po[QStringLiteral("grid")] = QStringLiteral("none");
        if (!p.tabLeader.isEmpty())
            po[QStringLiteral("tabLeader")] = p.tabLeader;
        if (!p.anchor.isEmpty())
            po[QStringLiteral("anchor")] = p.anchor;
        if (p.spaceAfter != 0.0)
            po[QStringLiteral("spaceAfter")] = p.spaceAfter;
        if (p.indentLeft != 0.0)
            po[QStringLiteral("indentLeft")] = p.indentLeft;
        if (p.indentRight != 0.0)
            po[QStringLiteral("indentRight")] = p.indentRight;
        if (p.indentFirst != 0.0)
            po[QStringLiteral("indentFirst")] = p.indentFirst;
        if (!p.style.isEmpty())
            po[QStringLiteral("style")] = p.style;
        QJsonArray runs;
        for (const TextRun& r : p.runs) {
            QJsonObject ro = formatToJson(r.format);
            ro[QStringLiteral("text")] = r.text;
            runs << ro;
        }
        po[QStringLiteral("runs")] = runs;
        paragraphs << po;
    }
    out[QStringLiteral("paragraphs")] = paragraphs;
    if (!m_sampleText.isEmpty())
        out[QStringLiteral("sampleText")] = m_sampleText;
    if (m_pathId != 0) {
        out[QStringLiteral("onPath")] = QString::number(m_pathId);
        out[QStringLiteral("pathOffset")] = m_pathOffset;
        out[QStringLiteral("pathDistance")] = m_pathDistance;
        if (m_pathFlip)
            out[QStringLiteral("pathFlip")] = true;
    }
}

void TextObject::readProperties(const QJsonObject& in)
{
    DrawObject::readProperties(in);
    m_kind = in.value(QStringLiteral("kind")).toString() == QLatin1String("paragraph") ? Kind::Paragraph : Kind::Artistic;
    m_frame = QSizeF(in.value(QStringLiteral("width")).toDouble(), in.value(QStringLiteral("height")).toDouble());
    m_hyphenate = in.value(QStringLiteral("hyphenate")).toBool();
    m_autoHeight = m_kind == Kind::Paragraph && in.value(QStringLiteral("autoHeight")).toBool();
    m_generator = in.value(QStringLiteral("generator")).toObject();
    m_followGrid = in.value(QStringLiteral("baselineGrid")).toBool(true);
    m_columns = std::clamp(in.value(QStringLiteral("columns")).toInt(1), 1, 20);
    m_gutter = in.value(QStringLiteral("gutter")).toDouble(5.0);
    m_next = in.value(QStringLiteral("next")).toString().toULongLong();
    m_pathId = in.value(QStringLiteral("onPath")).toString().toULongLong();
    m_sampleText = in.value(QStringLiteral("sampleText")).toString();
    m_pathOffset = in.value(QStringLiteral("pathOffset")).toDouble();
    m_pathDistance = in.value(QStringLiteral("pathDistance")).toDouble();
    m_pathFlip = in.value(QStringLiteral("pathFlip")).toBool();
    m_pathShape = QPainterPath();
    QList<TextParagraph> list;
    for (const QJsonValue& pv : in.value(QStringLiteral("paragraphs")).toArray()) {
        const QJsonObject po = pv.toObject();
        TextParagraph p;
        const QString align = po.value(QStringLiteral("align")).toString();
        p.align = align == QLatin1String("center")    ? TextParagraph::Align::Center
                  : align == QLatin1String("right")   ? TextParagraph::Align::Right
                  : align == QLatin1String("justify") ? TextParagraph::Align::Justify
                                                      : TextParagraph::Align::Left;
        for (const QJsonValue& t : po.value(QStringLiteral("tabs")).toArray())
            p.tabs << t.toDouble();
        p.bullet = po.value(QStringLiteral("bullet")).toBool();
        p.numbered = po.value(QStringLiteral("numbered")).toBool();
        p.dropCap = std::clamp(po.value(QStringLiteral("dropCap")).toInt(), 0, 10);
        p.lineSpacing = std::clamp(po.value(QStringLiteral("lineSpacing")).toDouble(100.0), 10.0, 1000.0);
        p.spaceBefore = po.value(QStringLiteral("spaceBefore")).toDouble();
        p.keepFirst = std::max(1, po.value(QStringLiteral("keepFirst")).toInt(1));
        p.keepLast = std::max(1, po.value(QStringLiteral("keepLast")).toInt(1));
        p.rightTab = po.value(QStringLiteral("rightTab")).toBool();
        {
            const QString grid = po.value(QStringLiteral("grid")).toString();
            p.gridAlign = grid == QLatin1String("first") ? TextParagraph::GridAlign::FirstLine
                          : grid == QLatin1String("none") ? TextParagraph::GridAlign::None
                                                          : TextParagraph::GridAlign::AllLines;
        }
        p.tabLeader = po.value(QStringLiteral("tabLeader")).toString();
        p.anchor = po.value(QStringLiteral("anchor")).toString();
        p.spaceAfter = po.value(QStringLiteral("spaceAfter")).toDouble();
        p.indentLeft = po.value(QStringLiteral("indentLeft")).toDouble();
        p.indentRight = po.value(QStringLiteral("indentRight")).toDouble();
        p.indentFirst = po.value(QStringLiteral("indentFirst")).toDouble();
        p.style = po.value(QStringLiteral("style")).toString();
        for (const QJsonValue& rv : po.value(QStringLiteral("runs")).toArray()) {
            const QJsonObject ro = rv.toObject();
            p.runs << TextRun{ro.value(QStringLiteral("text")).toString(), formatFromJson(ro)};
        }
        list << p;
    }
    setParagraphs(list);
}

namespace {

QString paragraphText(const TextParagraph& p)
{
    QString text;
    for (const TextRun& r : p.runs)
        text += r.text;
    return text;
}

// Ausschnitt [from, to) eines Absatzes mit den Formaten der Läufe
TextParagraph sliceParagraph(const TextParagraph& p, int from, int to)
{
    TextParagraph out = p;
    out.runs.clear();
    out.dropCap = 0;
    int pos = 0;
    for (const TextRun& r : p.runs) {
        const int a = std::max(from, pos);
        const int b = std::min(to, pos + int(r.text.size()));
        if (a < b)
            out.runs << TextRun{r.text.mid(a - pos, b - a), r.format};
        pos += int(r.text.size());
    }
    if (out.runs.isEmpty())
        out.runs << TextRun{QString(), p.runs.isEmpty() ? CharFormat() : p.runs.first().format};
    return out;
}

} // namespace

std::vector<std::unique_ptr<TextObject>> TextObject::breakApart() const
{
    std::vector<std::unique_ptr<TextObject>> out;
    if (m_kind != Kind::Artistic || onPath())
        return out;
    // Teile als (Absatz, von, bis); Zeilen zuerst, dann Wörter, dann Zeichen
    struct Part {
        int paragraph;
        int from;
        int to;
    };
    QList<Part> parts;
    for (int i = 0; i < m_paragraphs.size(); ++i) {
        const QString text = paragraphText(m_paragraphs[i]);
        if (!text.trimmed().isEmpty())
            parts << Part{i, 0, int(text.size())};
    }
    if (parts.size() == 1) {
        const Part line = parts.takeFirst();
        const QString text = paragraphText(m_paragraphs[line.paragraph]);
        // Wörter: zusammenhängende Folgen ohne Leerraum
        for (int i = 0; i < text.size();) {
            if (text[i].isSpace()) {
                ++i;
                continue;
            }
            int j = i;
            while (j < text.size() && !text[j].isSpace())
                ++j;
            parts << Part{line.paragraph, i, j};
            i = j;
        }
        if (parts.size() == 1) {
            // Ein Wort: einzelne Zeichen (Graphem-Grenzen, damit Akzente beim Buchstaben bleiben)
            const Part word = parts.takeFirst();
            QTextBoundaryFinder finder(QTextBoundaryFinder::Grapheme, text);
            finder.setPosition(word.from);
            int a = word.from;
            while (a < word.to) {
                int b = finder.toNextBoundary();
                if (b < 0 || b > word.to)
                    b = word.to;
                parts << Part{line.paragraph, a, b};
                a = b;
            }
        }
    }
    if (parts.size() < 2)
        return {};

    // Lage: Anfang des Teils im Original (x am Zeichen, y auf der Grundlinie)
    const std::unique_ptr<QTextDocument> doc = toDocument();
    const TextFlow flow(*doc, {}, false);
    std::vector<int> blockStart;
    int start = 0;
    for (const TextParagraph& p : m_paragraphs) {
        blockStart.push_back(start);
        start += int(paragraphText(p).size()) + 1;
    }
    for (const Part& part : parts) {
        auto piece = std::make_unique<TextObject>(Kind::Artistic);
        piece->setParagraphs({sliceParagraph(m_paragraphs[part.paragraph], part.from, part.to)});
        piece->setStyle(style());
        piece->copyEffects(*this);
        const TextFlow::Caret original = flow.caret(blockStart[std::size_t(part.paragraph)] + part.from);
        const std::unique_ptr<QTextDocument> pieceDoc = piece->toDocument();
        const TextFlow pieceFlow(*pieceDoc, {}, false);
        const TextFlow::Caret own = pieceFlow.caret(0);
        const QPointF offset(original.top.x() - own.top.x(), original.baseline - own.baseline);
        piece->setTransform(QTransform::fromTranslate(offset.x(), offset.y()) * transform());
        out.push_back(std::move(piece));
    }
    return out;
}

} // namespace vek
