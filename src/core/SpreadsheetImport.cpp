#include "SpreadsheetImport.h"
#include "TableFormula.h"
#include "TableObject.h"

#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QObject>
#include <QRegularExpression>
#include <QStringDecoder>
#include <QXmlStreamReader>

#include <miniz.h>

#include <algorithm>

namespace vek::sheet {

namespace {

QByteArray unzip(const QByteArray& archive, const QString& name, bool* ok)
{
    mz_zip_archive zip;
    mz_zip_zero_struct(&zip);
    *ok = false;
    if (!mz_zip_reader_init_mem(&zip, archive.constData(), size_t(archive.size()), 0))
        return {};
    size_t size = 0;
    void* p = mz_zip_reader_extract_file_to_heap(&zip, name.toUtf8().constData(), &size, 0);
    QByteArray out;
    if (p) {
        out = QByteArray(static_cast<const char*>(p), qsizetype(size));
        mz_free(p);
        *ok = true;
    }
    mz_zip_reader_end(&zip);
    return out;
}

QStringList zipNames(const QByteArray& archive)
{
    QStringList list;
    mz_zip_archive zip;
    mz_zip_zero_struct(&zip);
    if (!mz_zip_reader_init_mem(&zip, archive.constData(), size_t(archive.size()), 0))
        return list;
    const mz_uint count = mz_zip_reader_get_num_files(&zip);
    for (mz_uint i = 0; i < count; ++i) {
        char name[512];
        if (mz_zip_reader_get_filename(&zip, i, name, sizeof(name)) > 0)
            list << QString::fromUtf8(name);
    }
    mz_zip_reader_end(&zip);
    return list;
}

// Leere Zeilen/Spalten am Ende weg, alle Zeilen gleich lang
void tidy(Data& d)
{
    while (!d.rows.isEmpty() && std::all_of(d.rows.last().begin(), d.rows.last().end(), [](const QString& s) { return s.trimmed().isEmpty(); }))
        d.rows.removeLast();
    int cols = 0;
    for (QStringList& row : d.rows) {
        while (!row.isEmpty() && row.last().trimmed().isEmpty())
            row.removeLast();
        cols = std::max(cols, int(row.size()));
    }
    for (QStringList& row : d.rows)
        while (row.size() < cols)
            row << QString();
}

// «B3» -> Spalte 1
int columnOf(const QString& ref)
{
    int col = 0;
    for (const QChar ch : ref) {
        if (ch < u'A' || ch > u'Z')
            break;
        col = col * 26 + (ch.unicode() - u'A' + 1);
    }
    return col - 1;
}

int rowOf(const QString& ref)
{
    QString digits;
    for (const QChar ch : ref)
        if (ch.isDigit())
            digits += ch;
    return digits.toInt() - 1;
}

void put(Data& d, int row, int col, const QString& text)
{
    if (row < 0 || col < 0 || row > 5000 || col > 500)
        return;
    while (d.rows.size() <= row)
        d.rows << QStringList();
    QStringList& r = d.rows[row];
    while (r.size() <= col)
        r << QString();
    r[col] = text;
}

// Zahl aus Excel/Calc («0.1», «1.5E-3», immer mit Punkt) kurz darstellen, so dass die Region sie genau so zurückliest
QString number(const QString& v)
{
    bool ok = false;
    const double x = v.toDouble(&ok);
    return ok ? tablecalc::numberText(x) : v;
}

} // namespace

int Data::columns() const
{
    int c = 0;
    for (const QStringList& r : rows)
        c = std::max(c, int(r.size()));
    return c;
}

QStringList suffixes()
{
    return {QStringLiteral("csv"), QStringLiteral("tsv"), QStringLiteral("xlsx"), QStringLiteral("ods")};
}

bool isSpreadsheet(const QString& path)
{
    return suffixes().contains(QFileInfo(path).suffix().toLower());
}

namespace {

// Excel: Blattname -> Datei im Archiv (workbook.xml und seine Beziehungen)
QList<std::pair<QString, QString>> xlsxSheets(const QByteArray& bytes)
{
    QList<std::pair<QString, QString>> sheets;
    bool ok = false;
    const QByteArray workbook = unzip(bytes, QStringLiteral("xl/workbook.xml"), &ok);
    if (!ok)
        return sheets;
    QHash<QString, QString> targets;
    const QByteArray rels = unzip(bytes, QStringLiteral("xl/_rels/workbook.xml.rels"), &ok);
    if (ok) {
        QXmlStreamReader r(rels);
        while (!r.atEnd()) {
            r.readNext();
            if (r.isStartElement() && r.name() == QLatin1String("Relationship")) {
                QString target = r.attributes().value(QLatin1String("Target")).toString();
                if (target.startsWith(u'/'))
                    target = target.mid(1);
                else if (!target.startsWith(QLatin1String("xl/")))
                    target = QStringLiteral("xl/") + target;
                targets.insert(r.attributes().value(QLatin1String("Id")).toString(), target);
            }
        }
    }
    QXmlStreamReader r(workbook);
    int n = 0;
    while (!r.atEnd()) {
        r.readNext();
        if (r.isStartElement() && r.name() == QLatin1String("sheet")) {
            ++n;
            const auto attrs = r.attributes();
            QString id;
            for (const QXmlStreamAttribute& a : attrs)
                if (a.name() == QLatin1String("id"))
                    id = a.value().toString();
            sheets.append({attrs.value(QLatin1String("name")).toString(),
                           targets.value(id, QStringLiteral("xl/worksheets/sheet%1.xml").arg(n))});
        }
    }
    return sheets;
}

} // namespace

QStringList xlsxSheetNames(const QByteArray& bytes)
{
    QStringList names;
    for (const auto& [name, file] : xlsxSheets(bytes))
        names << name;
    return names;
}

QStringList odsSheetNames(const QByteArray& bytes)
{
    QStringList names;
    bool ok = false;
    const QByteArray xml = unzip(bytes, QStringLiteral("content.xml"), &ok);
    if (!ok)
        return names;
    QXmlStreamReader r(xml);
    int depth = 0;
    while (!r.atEnd()) {
        r.readNext();
        if (r.isStartElement() && r.name() == QLatin1String("table") && r.namespaceUri().contains(QLatin1String("table"))) {
            if (depth++ == 0)
                names << r.attributes().value(QLatin1String("table:name")).toString();
        } else if (r.isEndElement() && r.name() == QLatin1String("table") && r.namespaceUri().contains(QLatin1String("table"))) {
            --depth;
        }
    }
    return names;
}

QStringList sheetNames(const QString& path)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return {};
    const QString suffix = QFileInfo(path).suffix().toLower();
    if (suffix == QLatin1String("xlsx"))
        return xlsxSheetNames(f.readAll());
    if (suffix == QLatin1String("ods"))
        return odsSheetNames(f.readAll());
    return {};
}

Data read(const QString& path, const QString& sheet)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        Data d;
        d.error = QObject::tr("%1 lässt sich nicht öffnen.").arg(QFileInfo(path).fileName());
        return d;
    }
    const QByteArray bytes = f.readAll();
    const QString suffix = QFileInfo(path).suffix().toLower();
    if (suffix == QLatin1String("xlsx"))
        return readXlsx(bytes, sheet);
    if (suffix == QLatin1String("ods"))
        return readOds(bytes, sheet);
    return readCsv(bytes);
}

Data readCsv(const QByteArray& bytes)
{
    Data d;
    // UTF-8 (auch mit BOM), sonst Windows-1252 (Excel speichert CSV gern so)
    QString text;
    {
        QStringDecoder utf8(QStringDecoder::Utf8);
        text = utf8.decode(bytes);
        d.encoding = QStringLiteral("UTF-8");
        if (utf8.hasError()) {
            text = QString::fromLatin1(bytes);
            d.encoding = QStringLiteral("Windows-1252");
        }
    }
    if (text.startsWith(QChar(0xfeff)))
        text.remove(0, 1);
    // Trennzeichen: das häufigste von ; , Tab in der ersten Zeile (ausserhalb von Anführungszeichen)
    QChar sep = u';';
    {
        int counts[3] = {0, 0, 0};
        bool quoted = false;
        for (const QChar ch : text) {
            if (ch == u'"')
                quoted = !quoted;
            else if (!quoted && (ch == u'\n' || ch == u'\r'))
                break;
            else if (!quoted)
                counts[ch == u';' ? 0 : ch == u',' ? 1 : ch == u'\t' ? 2 : 0] += (ch == u';' || ch == u',' || ch == u'\t');
        }
        const int best = int(std::max_element(counts, counts + 3) - counts);
        sep = best == 0 ? u';' : best == 1 ? u',' : u'\t';
    }
    d.delimiter = QString(sep);
    parseDelimited(text, sep, d);
    tidy(d);
    return d;
}

void completeMeasures(sheet::Data& d)
{
    int cols = 0;
    for (const QStringList& r : d.rows)
        cols = std::max(cols, int(r.size()));
    if (d.columnWidths.isEmpty())
        for (int c = 0; c < cols; ++c) {
            int chars = 2;
            for (const QStringList& r : d.rows)
                for (const QString& line : r.value(c).split(QLatin1Char('\n')))
                    chars = std::max(chars, int(line.startsWith(u'=') ? 8 : line.size()));
            d.columnWidths << std::clamp(chars * 2.0 + 4.0, 12.0, 60.0);
        }
    if (d.rowHeights.isEmpty())
        for (int r = 0; r < d.rows.size(); ++r)
            d.rowHeights << 7.0;
}

Data readTsv(const QString& text)
{
    // Zwischenablage von Excel und Calc: Tabulator zwischen den Zellen, Zeilenende zwischen den Zeilen; Zellen mit
    // Tabulator, Zeilenumbruch oder Anführungszeichen stehen in Anführungszeichen
    Data d;
    QString t = text;
    if (t.startsWith(QChar(0xfeff)))
        t.remove(0, 1);
    parseDelimited(t, u'\t', d);
    tidy(d);
    return d;
}

void parseDelimited(const QString& text, QChar sep, Data& d)
{
    QStringList row;
    QString cell;
    bool quoted = false;
    for (qsizetype i = 0; i < text.size(); ++i) {
        const QChar ch = text[i];
        if (quoted) {
            if (ch == u'"') {
                if (i + 1 < text.size() && text[i + 1] == u'"') {
                    cell += u'"';
                    ++i;
                } else {
                    quoted = false;
                }
            } else {
                cell += ch;
            }
        } else if (ch == u'"') {
            quoted = true;
        } else if (ch == sep) {
            row << cell;
            cell.clear();
        } else if (ch == u'\n' || ch == u'\r') {
            if (ch == u'\r' && i + 1 < text.size() && text[i + 1] == u'\n')
                ++i;
            row << cell;
            cell.clear();
            d.rows << row;
            row.clear();
        } else {
            cell += ch;
        }
    }
    if (!cell.isEmpty() || !row.isEmpty()) {
        row << cell;
        d.rows << row;
    }
}

namespace {

// --- Excel: Formate (styles.xml) ---------------------------------------------------------------------

struct XlsxFont {
    bool bold = false;
    std::optional<QColor> color;
    QString name;
    double size = 0;
};

struct XlsxXf {
    int numFmt = 0, font = 0, fill = 0, border = 0;
    int align = 0, valign = 2, rotate = 0;
    bool wrap = false;
};

struct XlsxStyles {
    QHash<int, QString> numFmts;
    QList<XlsxFont> fonts;
    QList<std::optional<QColor>> fills;
    QList<std::array<int, 4>> borders;
    QList<XlsxXf> xfs;
    QList<CellStyle> dxfs;
    QList<QColor> theme; // Designfarben in Excel-Reihenfolge (0 lt1, 1 dk1, 2 lt2, 3 dk2, 4-9 accent, 10 hlink …)
};

// Standardpalette für «indexed»-Farben (Excel 97)
const QRgb kIndexed[] = {0x000000, 0xFFFFFF, 0xFF0000, 0x00FF00, 0x0000FF, 0xFFFF00, 0xFF00FF, 0x00FFFF, 0x000000, 0xFFFFFF, 0xFF0000, 0x00FF00,
                         0x0000FF, 0xFFFF00, 0xFF00FF, 0x00FFFF, 0x800000, 0x008000, 0x000080, 0x808000, 0x800080, 0x008080, 0xC0C0C0, 0x808080,
                         0x9999FF, 0x993366, 0xFFFFCC, 0xCCFFFF, 0x660066, 0xFF8080, 0x0066CC, 0xCCCCFF, 0x000080, 0xFF00FF, 0xFFFF00, 0x00FFFF,
                         0x800080, 0x800000, 0x008080, 0x0000FF, 0x00CCFF, 0xCCFFFF, 0xCCFFCC, 0xFFFF99, 0x99CCFF, 0xFF99CC, 0xCC99FF, 0xFFCC99,
                         0x3366FF, 0x33CCCC, 0x99CC00, 0xFFCC00, 0xFF9900, 0xFF6600, 0x666699, 0x969696, 0x003366, 0x339966, 0x003300, 0x333300,
                         0x993300, 0x993366, 0x333399, 0x333333};

// Excel-Tönung: Helligkeit gegen Schwarz (negativ) oder Weiss (positiv) verschieben
QColor applyTint(const QColor& c, double tint)
{
    if (std::abs(tint) < 1e-9)
        return c;
    float h, s, l, a;
    c.toHsl().getHslF(&h, &s, &l, &a);
    l = tint < 0 ? float(l * (1.0 + tint)) : float(l * (1.0 - tint) + tint);
    return QColor::fromHslF(h, s, std::clamp(l, 0.0f, 1.0f), a).toRgb();
}

std::optional<QColor> xlsxColor(const QXmlStreamAttributes& a, const QList<QColor>& theme = {})
{
    const double tint = a.value(QLatin1String("tint")).toDouble();
    const QString rgb = a.value(QLatin1String("rgb")).toString();
    if (rgb.size() == 8)
        return applyTint(QColor(QStringLiteral("#") + rgb.mid(2)), tint);
    if (rgb.size() == 6)
        return applyTint(QColor(QStringLiteral("#") + rgb), tint);
    bool ok = false;
    const int t = a.value(QLatin1String("theme")).toInt(&ok);
    if (ok && t >= 0 && t < theme.size())
        return applyTint(theme[t], tint);
    const int idx = a.value(QLatin1String("indexed")).toInt(&ok);
    if (ok && idx >= 0 && idx < int(std::size(kIndexed)))
        return applyTint(QColor::fromRgb(kIndexed[idx]), tint);
    return std::nullopt; // automatisch
}

// Designfarben aus xl/theme/theme1.xml; Excel zählt lt1/dk1 und lt2/dk2 vertauscht
QList<QColor> parseTheme(const QByteArray& xml)
{
    QHash<QString, QColor> named;
    QXmlStreamReader r(xml);
    QString current;
    bool inScheme = false;
    while (!r.atEnd()) {
        r.readNext();
        if (r.isStartElement()) {
            const QString name = r.name().toString();
            if (name == QLatin1String("clrScheme"))
                inScheme = true;
            else if (inScheme && current.isEmpty() && name != QLatin1String("srgbClr") && name != QLatin1String("sysClr"))
                current = name;
            else if (inScheme && !current.isEmpty() && name == QLatin1String("srgbClr"))
                named.insert(current, QColor(QStringLiteral("#") + r.attributes().value(QLatin1String("val")).toString()));
            else if (inScheme && !current.isEmpty() && name == QLatin1String("sysClr"))
                named.insert(current, QColor(QStringLiteral("#") + r.attributes().value(QLatin1String("lastClr")).toString()));
        } else if (r.isEndElement()) {
            if (r.name() == QLatin1String("clrScheme"))
                break;
            if (r.name().toString() == current)
                current.clear();
        }
    }
    QList<QColor> out;
    const char* order[] = {"lt1", "dk1", "lt2", "dk2", "accent1", "accent2", "accent3", "accent4", "accent5", "accent6", "hlink", "folHlink"};
    for (const char* key : order)
        out << named.value(QLatin1String(key), QColor(Qt::black));
    return out;
}

// Datumsformat (nicht reine Zeit): Jahr oder Tag im Muster ausserhalb von Text und Klammern
bool isDateFormat(const QString& code)
{
    bool quoted = false;
    int bracket = 0;
    for (int i = 0; i < code.size(); ++i) {
        const QChar ch = code[i];
        if (ch == u'\\') {
            ++i;
            continue;
        }
        if (ch == u'"')
            quoted = !quoted;
        else if (!quoted && ch == u'[')
            ++bracket;
        else if (!quoted && ch == u']')
            bracket = std::max(0, bracket - 1);
        else if (!quoted && bracket == 0) {
            const QChar l = ch.toLower();
            if (l == u'y' || l == u'd' || l == u'j')
                return true;
        }
    }
    return false;
}

int borderCode(const QString& style)
{
    if (style.isEmpty() || style == QLatin1String("none"))
        return 0;
    if (style == QLatin1String("hair"))
        return 5;
    if (style == QLatin1String("medium") || style == QLatin1String("mediumDashed") || style == QLatin1String("mediumDashDot"))
        return 3;
    if (style == QLatin1String("thick") || style == QLatin1String("double"))
        return 4;
    return 2;
}

QString builtinFormat(int id)
{
    switch (id) {
    case 1: return QStringLiteral("0");
    case 2: return QStringLiteral("0.00");
    case 3: return QStringLiteral("#,##0");
    case 4: return QStringLiteral("#,##0.00");
    case 9: return QStringLiteral("0%");
    case 10: return QStringLiteral("0.00%");
    case 14: return QStringLiteral("dd.mm.yyyy");
    case 15: return QStringLiteral("d. mmm yy");
    case 16: return QStringLiteral("d. mmm");
    case 17: return QStringLiteral("mmm yy");
    case 18: case 20: return QStringLiteral("h:mm");
    case 19: case 21: return QStringLiteral("h:mm:ss");
    case 22: return QStringLiteral("dd.mm.yyyy h:mm");
    case 45: return QStringLiteral("mm:ss");
    case 46: return QStringLiteral("[h]:mm:ss");
    case 49: return QStringLiteral("@");
    default: return {};
    }
}

XlsxStyles parseStyles(const QByteArray& xml, const QList<QColor>& theme)
{
    XlsxStyles st;
    st.theme = theme;
    QXmlStreamReader r(xml);
    enum Block { None, Fonts, Fills, Borders, CellXfs, Dxfs } block = None;
    XlsxFont font;
    std::optional<QColor> fill;
    std::array<int, 4> border{0, 0, 0, 0};
    CellStyle dxf;
    bool inDxfFont = false, inDxfFill = false;
    int borderSide = -1; // Seite, deren <color> gerade gelesen wird
    while (!r.atEnd()) {
        r.readNext();
        const auto name = r.name();
        if (r.isStartElement()) {
            const QXmlStreamAttributes a = r.attributes();
            if (name == QLatin1String("numFmt")) {
                st.numFmts.insert(a.value(QLatin1String("numFmtId")).toInt(), a.value(QLatin1String("formatCode")).toString());
            } else if (name == QLatin1String("fonts")) {
                block = Fonts;
            } else if (name == QLatin1String("fills")) {
                block = Fills;
            } else if (name == QLatin1String("borders")) {
                block = Borders;
            } else if (name == QLatin1String("cellXfs")) {
                block = CellXfs;
            } else if (name == QLatin1String("cellStyleXfs")) {
                block = None;
            } else if (name == QLatin1String("dxfs")) {
                block = Dxfs;
            } else if (block == Fonts && name == QLatin1String("font")) {
                font = XlsxFont();
            } else if (block == Fonts && name == QLatin1String("b")) {
                font.bold = a.value(QLatin1String("val")).toString() != QLatin1String("false") && a.value(QLatin1String("val")).toString() != QLatin1String("0");
            } else if (block == Fonts && name == QLatin1String("color")) {
                font.color = xlsxColor(a, theme);
            } else if (block == Fonts && name == QLatin1String("sz")) {
                font.size = a.value(QLatin1String("val")).toDouble();
            } else if (block == Fonts && name == QLatin1String("name")) {
                font.name = a.value(QLatin1String("val")).toString();
            } else if (block == Fills && name == QLatin1String("fill")) {
                fill.reset();
            } else if (block == Fills && name == QLatin1String("patternFill")) {
                if (a.value(QLatin1String("patternType")) == QLatin1String("none"))
                    fill.reset();
            } else if (block == Fills && name == QLatin1String("fgColor")) {
                fill = xlsxColor(a, theme);
            } else if (block == Borders && name == QLatin1String("border")) {
                border = {0, 0, 0, 0};
            } else if (block == Borders && (name == QLatin1String("top") || name == QLatin1String("right") || name == QLatin1String("bottom")
                                            || name == QLatin1String("left"))) {
                const int side = name == QLatin1String("top") ? 0 : name == QLatin1String("right") ? 1 : name == QLatin1String("bottom") ? 2 : 3;
                // keine Linie im Excel-Format heisst bei TANGENTA «keine» (Code 1), nicht Gitter
                const int code = borderCode(a.value(QLatin1String("style")).toString());
                border[std::size_t(side)] = code == 0 ? 1 : code;
                borderSide = code == 0 ? -1 : side;
            } else if (block == Borders && name == QLatin1String("color") && borderSide >= 0) {
                // Linienfarbe (Excel: oft grau oder hellgrau statt schwarz)
                if (const std::optional<QColor> c = xlsxColor(a, theme)) {
                    int& code = border[std::size_t(borderSide)];
                    code = TableObject::borderCode(code, Color::fromQColor(*c));
                }
            } else if (block == CellXfs && name == QLatin1String("xf")) {
                XlsxXf xf;
                xf.numFmt = a.value(QLatin1String("numFmtId")).toInt();
                xf.font = a.value(QLatin1String("fontId")).toInt();
                xf.fill = a.value(QLatin1String("fillId")).toInt();
                xf.border = a.value(QLatin1String("borderId")).toInt();
                st.xfs << xf;
            } else if (block == CellXfs && name == QLatin1String("alignment") && !st.xfs.isEmpty()) {
                XlsxXf& xf = st.xfs.last();
                const QString h = a.value(QLatin1String("horizontal")).toString(), v = a.value(QLatin1String("vertical")).toString();
                xf.align = h == QLatin1String("left") ? 1 : h == QLatin1String("center") || h == QLatin1String("centerContinuous") ? 2 : h == QLatin1String("right") ? 3 : 0;
                xf.valign = v == QLatin1String("center") ? 1 : v == QLatin1String("bottom") || v.isEmpty() ? 2 : 0;
                const int rot = a.value(QLatin1String("textRotation")).toInt();
                xf.rotate = rot == 90 || rot == 255 ? 90 : 0;
                const QString wrap = a.value(QLatin1String("wrapText")).toString();
                xf.wrap = wrap == QLatin1String("true") || wrap == QLatin1String("1");
            } else if (block == Dxfs && name == QLatin1String("dxf")) {
                dxf = CellStyle();
            } else if (block == Dxfs && name == QLatin1String("font")) {
                inDxfFont = true;
            } else if (block == Dxfs && name == QLatin1String("fill")) {
                inDxfFill = true;
            } else if (block == Dxfs && inDxfFont && name == QLatin1String("b")) {
                dxf.bold = true;
            } else if (block == Dxfs && inDxfFont && name == QLatin1String("color")) {
                dxf.color = xlsxColor(a, theme);
            } else if (block == Dxfs && inDxfFill && (name == QLatin1String("bgColor") || name == QLatin1String("fgColor"))) {
                if (const std::optional<QColor> c = xlsxColor(a, theme); c && (!dxf.fill || name == QLatin1String("bgColor")))
                    dxf.fill = c;
            }
        } else if (r.isEndElement()) {
            if (block == Fonts && name == QLatin1String("font"))
                st.fonts << font;
            else if (block == Fills && name == QLatin1String("fill"))
                st.fills << fill;
            else if (block == Borders && name == QLatin1String("border"))
                st.borders << border;
            else if (block == Borders && (name == QLatin1String("top") || name == QLatin1String("right") || name == QLatin1String("bottom")
                                          || name == QLatin1String("left")))
                borderSide = -1;
            else if (block == Dxfs && name == QLatin1String("dxf"))
                st.dxfs << dxf;
            else if (block == Dxfs && name == QLatin1String("font"))
                inDxfFont = false;
            else if (block == Dxfs && name == QLatin1String("fill"))
                inDxfFill = false;
            else if (name == QLatin1String("fonts") || name == QLatin1String("fills") || name == QLatin1String("borders")
                     || name == QLatin1String("cellXfs") || name == QLatin1String("dxfs"))
                block = None;
        }
    }
    return st;
}

CellStyle styleOf(const XlsxStyles& st, int index)
{
    CellStyle s;
    if (index < 0 || index >= st.xfs.size())
        return s;
    const XlsxXf& xf = st.xfs[index];
    const XlsxFont font = st.fonts.value(xf.font);
    s.bold = font.bold;
    // Schwarz ist die Vorgabe: nicht als eigene Farbe speichern
    if (font.color && font.color->rgb() != qRgb(0, 0, 0))
        s.color = font.color;
    s.fill = st.fills.value(xf.fill);
    s.borders = st.borders.value(xf.border, {0, 0, 0, 0});
    s.align = xf.align;
    s.valign = xf.valign;
    s.rotate = xf.rotate;
    s.wrap = xf.wrap || xf.rotate != 0;
    s.size = font.size;
    const QString code = st.numFmts.contains(xf.numFmt) ? st.numFmts.value(xf.numFmt) : builtinFormat(xf.numFmt);
    if (!code.isEmpty() && code.compare(QLatin1String("General"), Qt::CaseInsensitive) != 0)
        s.numberFormat = QStringLiteral("xl:") + code;
    return s;
}

} // namespace

Data readXlsx(const QByteArray& bytes, const QString& sheet)
{
    Data d;
    bool ok = false;
    // geteilte Texte
    QStringList shared;
    {
        const QByteArray xml = unzip(bytes, QStringLiteral("xl/sharedStrings.xml"), &ok);
        if (ok) {
            QXmlStreamReader r(xml);
            QString current;
            bool inSi = false;
            while (!r.atEnd()) {
                r.readNext();
                if (r.isStartElement() && r.name() == QLatin1String("si")) {
                    inSi = true;
                    current.clear();
                } else if (r.isEndElement() && r.name() == QLatin1String("si")) {
                    inSi = false;
                    shared << current;
                } else if (inSi && r.isStartElement() && r.name() == QLatin1String("t")) {
                    current += r.readElementText();
                }
            }
        }
    }
    // gewähltes (sonst erstes) Blatt laut workbook.xml und seinen Beziehungen, sonst sheet1.xml bzw. das erste
    // unter xl/worksheets
    QString sheetPath = QStringLiteral("xl/worksheets/sheet1.xml");
    const QList<std::pair<QString, QString>> sheets = xlsxSheets(bytes);
    for (const auto& [name, file] : sheets)
        if (sheet.isEmpty() || name == sheet) {
            sheetPath = file;
            break;
        }
    if (!sheet.isEmpty() && std::none_of(sheets.begin(), sheets.end(), [&sheet](const auto& s) { return s.first == sheet; })) {
        d.error = QObject::tr("Das Tabellenblatt «%1» gibt es in der Datei nicht.").arg(sheet);
        return d;
    }
    const QStringList names = zipNames(bytes);
    if (!names.contains(sheetPath)) {
        sheetPath.clear();
        for (const QString& n : names)
            if (n.startsWith(QLatin1String("xl/worksheets/")) && n.endsWith(QLatin1String(".xml"))) {
                sheetPath = n;
                break;
            }
    }
    const QByteArray xml = sheetPath.isEmpty() ? QByteArray() : unzip(bytes, sheetPath, &ok);
    if (sheetPath.isEmpty() || !ok) {
        d.error = QObject::tr("Die Excel-Datei enthält kein lesbares Tabellenblatt.");
        return d;
    }
    // Formate der Arbeitsmappe
    XlsxStyles styles;
    {
        bool okStyles = false, okTheme = false;
        const QByteArray themeXml = unzip(bytes, QStringLiteral("xl/theme/theme1.xml"), &okTheme);
        const QList<QColor> theme = okTheme ? parseTheme(themeXml) : QList<QColor>();
        const QByteArray stylesXml = unzip(bytes, QStringLiteral("xl/styles.xml"), &okStyles);
        if (okStyles)
            styles = parseStyles(stylesXml, theme);
        if (!styles.fonts.isEmpty()) {
            d.fontFamily = styles.fonts.first().name;
            d.fontSize = styles.fonts.first().size;
        }
    }
    // Excel-Spaltenbreite (Zeichen) -> mm: Pixel = Breite x 7 + 5 (96 dpi); Zeilenhöhe in Punkt
    auto widthMm = [](double chars) { return std::max(0.5, (std::floor(chars * 7.0 + 5.0)) * 25.4 / 96.0); };
    double defaultWidth = widthMm(8.43), defaultHeight = 12.75 * 25.4 / 72.0;
    QHash<int, double> widths, heights;
    int maxRow = -1, maxCol = -1; // Ausdehnung inkl. gestalteter leerer Zellen
    QXmlStreamReader r(xml);
    QString ref, type, value, formula;
    int styleIndex = 0;
    bool inCell = false, inRule = false;
    int nextRow = 0, nextCol = 0;
    ConditionalRule rule;
    QRect ruleRange;
    auto rangeOf = [](const QString& text) {
        const QString a = text.section(u':', 0, 0), b = text.section(u':', 1, 1);
        const int c0 = columnOf(a), r0 = rowOf(a);
        const int c1 = b.isEmpty() ? c0 : columnOf(b), r1 = b.isEmpty() ? r0 : rowOf(b);
        return QRect(QPoint(std::min(c0, c1), std::min(r0, r1)), QPoint(std::max(c0, c1), std::max(r0, r1)));
    };
    while (!r.atEnd()) {
        r.readNext();
        if (r.isStartElement() && r.name() == QLatin1String("pane")) {
            const auto a = r.attributes();
            if (a.value(QLatin1String("state")).startsWith(QLatin1String("frozen"))) {
                d.frozenRows = int(a.value(QLatin1String("ySplit")).toDouble());
                d.frozenCols = int(a.value(QLatin1String("xSplit")).toDouble());
            }
        } else if (r.isStartElement() && r.name() == QLatin1String("sheetFormatPr")) {
            if (const double w = r.attributes().value(QLatin1String("defaultColWidth")).toDouble(); w > 0)
                defaultWidth = widthMm(w);
            if (const double h = r.attributes().value(QLatin1String("defaultRowHeight")).toDouble(); h > 0)
                defaultHeight = h * 25.4 / 72.0;
        } else if (r.isStartElement() && r.name() == QLatin1String("col")) {
            const auto a = r.attributes();
            const int from = a.value(QLatin1String("min")).toInt() - 1, to = std::min(a.value(QLatin1String("max")).toInt() - 1, 500);
            const bool hidden = a.value(QLatin1String("hidden")) == QLatin1String("true") || a.value(QLatin1String("hidden")) == QLatin1String("1");
            for (int c = std::max(0, from); c <= to; ++c)
                widths.insert(c, hidden ? 0.5 : widthMm(a.value(QLatin1String("width")).toDouble()));
        } else if (r.isStartElement() && r.name() == QLatin1String("mergeCell")) {
            d.merges << rangeOf(r.attributes().value(QLatin1String("ref")).toString());
        } else if (r.isStartElement() && r.name() == QLatin1String("conditionalFormatting")) {
            // mehrere Bereiche möglich («A4:P34 R4:R34»): der erste
            ruleRange = rangeOf(r.attributes().value(QLatin1String("sqref")).toString().section(u' ', 0, 0));
        } else if (r.isStartElement() && r.name() == QLatin1String("cfRule")) {
            inRule = r.attributes().value(QLatin1String("type")) == QLatin1String("expression");
            rule = ConditionalRule();
            rule.range = ruleRange;
            rule.style = styles.dxfs.value(r.attributes().value(QLatin1String("dxfId")).toInt());
        } else if (inRule && r.isStartElement() && r.name() == QLatin1String("formula")) {
            rule.formula = r.readElementText();
        } else if (r.isEndElement() && r.name() == QLatin1String("cfRule")) {
            if (inRule && !rule.formula.isEmpty())
                d.rules << rule;
            inRule = false;
        } else if (r.isStartElement() && r.name() == QLatin1String("row")) {
            const QString rr = r.attributes().value(QLatin1String("r")).toString();
            nextRow = rr.isEmpty() ? nextRow : rr.toInt() - 1;
            nextCol = 0;
            const auto a = r.attributes();
            if (a.value(QLatin1String("hidden")) == QLatin1String("true") || a.value(QLatin1String("hidden")) == QLatin1String("1"))
                heights.insert(nextRow, 0.5);
            else if (const double h = a.value(QLatin1String("ht")).toDouble(); h > 0)
                heights.insert(nextRow, h * 25.4 / 72.0);
        } else if (r.isEndElement() && r.name() == QLatin1String("row")) {
            ++nextRow;
        } else if (r.isStartElement() && r.name() == QLatin1String("c")) {
            inCell = true;
            ref = r.attributes().value(QLatin1String("r")).toString();
            type = r.attributes().value(QLatin1String("t")).toString();
            styleIndex = r.attributes().value(QLatin1String("s")).toInt();
            value.clear();
            formula.clear();
        } else if (inCell && r.isStartElement() && r.name() == QLatin1String("v")) {
            value = r.readElementText();
        } else if (inCell && r.isStartElement() && r.name() == QLatin1String("f")) {
            formula = r.readElementText();
        } else if (inCell && r.isStartElement() && r.name() == QLatin1String("t")) {
            value += r.readElementText(); // inlineStr
        } else if (r.isEndElement() && r.name() == QLatin1String("c")) {
            inCell = false;
            const int row = ref.isEmpty() ? nextRow : rowOf(ref);
            const int col = ref.isEmpty() ? nextCol : columnOf(ref);
            nextCol = col + 1;
            QString text;
            if (styleIndex > 0 || !styles.xfs.isEmpty()) {
                const CellStyle cs = styleOf(styles, styleIndex);
                d.styles.insert(Data::key(row, col), cs);
                // gestaltete leere Zellen (Hintergrund, Rahmen) gehören zur Tabelle
                if (cs.fill || cs.borders != std::array<int, 4>{1, 1, 1, 1}) {
                    maxRow = std::max(maxRow, row);
                    maxCol = std::max(maxCol, col);
                }
            }
            if (!formula.isEmpty()) {
                text = QLatin1Char('=') + formula; // englische Funktionsnamen, wie TANGENTA sie auch versteht
                // Ergebnis, wie Excel/Calc es gespeichert hat (Rückfall für Funktionen, die TANGENTA nicht kennt)
                d.cached.insert(Data::key(row, col), type == QLatin1String("s") ? shared.value(value.toInt()) : value);
            } else if (type == QLatin1String("s"))
                text = shared.value(value.toInt());
            else if (type == QLatin1String("b"))
                text = value == QLatin1String("1") ? QObject::tr("WAHR") : QObject::tr("FALSCH");
            else if (type == QLatin1String("str") || type == QLatin1String("inlineStr") || type == QLatin1String("e"))
                text = value;
            else
                text = number(value);
            put(d, row, col, text);
        }
    }
    if (r.hasError() && d.rows.isEmpty())
        d.error = QObject::tr("Die Excel-Datei ist beschädigt.");
    tidy(d);
    // gestaltete leere Zellen am Rand nicht abschneiden; verbundene Bereiche ganz einschliessen
    for (const QRect& m : std::as_const(d.merges)) {
        maxRow = std::max(maxRow, m.bottom());
        maxCol = std::max(maxCol, m.right());
    }
    while (d.rows.size() <= maxRow)
        d.rows << QStringList();
    const int cols = std::max(d.columns(), maxCol + 1);
    for (QStringList& row : d.rows)
        while (row.size() < cols)
            row << QString();
    for (int c = 0; c < cols; ++c)
        d.columnWidths << widths.value(c, defaultWidth);
    for (int rr = 0; rr < d.rows.size(); ++rr)
        d.rowHeights << heights.value(rr, defaultHeight);
    // Datumssystem 1904 (alte Mac-Dateien, auch von LibreOffice übernommen): Tageszahlen auf 1900 umrechnen,
    // damit Datumsformate und Formeln (WOCHENTAG …) stimmen
    bool okBook = false;
    const QByteArray book = unzip(bytes, QStringLiteral("xl/workbook.xml"), &okBook);
    static const QRegularExpression date1904(QStringLiteral("date1904\\s*=\\s*[\"'](true|1)[\"']"));
    if (okBook && date1904.match(QString::fromUtf8(book)).hasMatch()) {
        for (auto it = d.styles.cbegin(); it != d.styles.cend(); ++it) {
            if (!it.value().numberFormat.startsWith(QLatin1String("xl:")) || !isDateFormat(it.value().numberFormat.mid(3)))
                continue;
            const int row = int(it.key() >> 32), col = int(it.key() & 0xffffffffu);
            bool ok = false;
            if (row < d.rows.size() && col < d.rows[row].size()) {
                const double v = d.rows[row][col].toDouble(&ok);
                if (ok)
                    d.rows[row][col] = number(QString::number(v + 1462, 'g', 15));
            }
            if (const auto c = d.cached.find(it.key()); c != d.cached.end()) {
                const double v = c.value().toDouble(&ok);
                if (ok)
                    c.value() = QString::number(v + 1462, 'g', 15);
            }
        }
    }
    return d;
}

Data readOds(const QByteArray& bytes, const QString& sheet)
{
    Data d;
    bool ok = false;
    const QByteArray xml = unzip(bytes, QStringLiteral("content.xml"), &ok);
    if (!ok) {
        d.error = QObject::tr("Die Calc-Datei enthält keinen lesbaren Inhalt.");
        return d;
    }
    // «of:=SUM([.A1:.B3])» -> «=SUM(A1:B3)»
    static const QRegularExpression ref(QStringLiteral("\\[\\.?\\$?([A-Z]+)\\$?(\\d+)(?::\\.?\\$?([A-Z]+)\\$?(\\d+))?\\]"));
    auto convert = [](QString f) {
        if (f.startsWith(QLatin1String("of:")))
            f.remove(0, 3);
        QString out;
        qsizetype last = 0;
        auto it = ref.globalMatch(f);
        while (it.hasNext()) {
            const auto m = it.next();
            out += f.mid(last, m.capturedStart() - last);
            out += m.captured(1) + m.captured(2);
            if (m.capturedLength(3) > 0)
                out += QLatin1Char(':') + m.captured(3) + m.captured(4);
            last = m.capturedEnd();
        }
        out += f.mid(last);
        return out.startsWith(u'=') ? out : QLatin1Char('=') + out;
    };
    QXmlStreamReader r(xml);
    int row = -1, col = 0, tables = 0, depth = 0;
    int pendingEmptyRows = 0;
    bool done = false, active = false, found = false;
    while (!r.atEnd() && !done) {
        r.readNext();
        if (r.isStartElement() && r.name() == QLatin1String("table") && r.namespaceUri().contains(QLatin1String("table"))) {
            // gewähltes (sonst erstes) Blatt
            if (depth++ == 0) {
                ++tables;
                const QString name = r.attributes().value(QLatin1String("table:name")).toString();
                active = sheet.isEmpty() ? tables == 1 : name == sheet;
                found = found || active;
            }
        } else if (r.isEndElement() && r.name() == QLatin1String("table") && r.namespaceUri().contains(QLatin1String("table"))) {
            if (--depth == 0 && active)
                done = true;
        } else if (!active) {
            continue;
        } else if (r.isStartElement() && r.name() == QLatin1String("table-row")) {
            const int repeat = std::max(1, r.attributes().value(QLatin1String("table:number-rows-repeated")).toInt());
            row += 1 + pendingEmptyRows;
            pendingEmptyRows = 0;
            col = 0;
            // wiederholte (meist leere) Zeilen erst einrechnen, wenn danach noch Inhalt kommt
            if (repeat > 1)
                pendingEmptyRows = std::min(repeat - 1, 5000);
            Q_UNUSED(repeat);
        } else if (r.isStartElement() && (r.name() == QLatin1String("table-cell") || r.name() == QLatin1String("covered-table-cell"))) {
            const auto attrs = r.attributes();
            const int repeat = std::clamp(attrs.value(QLatin1String("table:number-columns-repeated")).toInt(), 1, 500);
            const QString formula = attrs.value(QLatin1String("table:formula")).toString();
            const int spanCols = attrs.value(QLatin1String("table:number-columns-spanned")).toInt();
            const int spanRows = attrs.value(QLatin1String("table:number-rows-spanned")).toInt();
            if (spanCols > 1 || spanRows > 1)
                d.merges << QRect(col, row, std::max(1, spanCols), std::max(1, spanRows));
            const QString type = attrs.value(QLatin1String("office:value-type")).toString();
            const QString value = attrs.value(QLatin1String("office:value")).toString();
            // Text der Zelle: alle text:p, mit Zeilenumbruch verbunden
            QStringList paragraphs;
            const QString element = r.name().toString();
            while (!r.atEnd()) {
                r.readNext();
                if (r.isStartElement() && r.name() == QLatin1String("p"))
                    paragraphs << r.readElementText(QXmlStreamReader::IncludeChildElements);
                else if (r.isEndElement() && r.name() == element)
                    break;
            }
            QString text;
            if (!formula.isEmpty()) {
                text = convert(formula);
                d.cached.insert(Data::key(row, col), !value.isEmpty() ? value : paragraphs.join(QLatin1Char('\n')));
            } else if ((type == QLatin1String("float") || type == QLatin1String("percentage") || type == QLatin1String("currency")) && !value.isEmpty())
                text = number(value);
            else
                text = paragraphs.join(QLatin1Char('\n'));
            if (!text.isEmpty()) {
                for (int k = 0; k < repeat; ++k)
                    put(d, row, col + k, text);
            }
            col += repeat;
        }
    }
    if (r.hasError() && d.rows.isEmpty())
        d.error = QObject::tr("Die Calc-Datei ist beschädigt.");
    else if (!sheet.isEmpty() && !found)
        d.error = QObject::tr("Das Tabellenblatt «%1» gibt es in der Datei nicht.").arg(sheet);
    tidy(d);
    return d;
}

} // namespace vek::sheet
