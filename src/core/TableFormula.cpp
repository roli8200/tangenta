#include "TableFormula.h"

#include <QDate>
#include <QHash>
#include <QLocale>
#include <QMutex>
#include <QRegularExpression>
#include <QSet>

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>

namespace vek::tablecalc {

namespace {

// Schreibweise der Zahlen in der Region des Systems (QLocale(): Windows-Regionseinstellungen, in Tests
// QLocale::setDefault), je Gebietsschema einmal ermittelt
struct NumberStyle {
    QLocale key;                // QLocale() beim Ermitteln
    QLocale locale;             // dasselbe mit den üblichen Zahlenoptionen (mit Tausendertrennung)
    QLocale plain;              // ohne Tausendertrennung
    QString qtGroup;            // Tausendertrennzeichen, wie Qt es setzt
    QString group;              // in der Anzeige: ’ statt ' (de-CH, it-CH wie bisher)
    QString percentGap;         // zwischen Zahl und %
    QString ownCurrency;        // Währung der Region (ISO: CHF, EUR, USD …)
    bool currencyBefore = true; // ihr Zeichen vor dem Betrag
    bool currencyGap = true;    // mit Leerzeichen dazwischen
};

// Abstand vor dem % (Qt kennt kein Prozentmuster): Deutsch wie bisher «15 %» (auch de-CH, obwohl Windows dort «15%»
// schreibt); wie Windows mit geschütztem Leerzeichen Französisch ausser in der Schweiz, Spanisch, die nordischen
// Sprachen, Tschechisch und Slowakisch; Englisch, Italienisch, Portugiesisch, Chinesisch … ohne
QString percentGap(const QLocale& l)
{
    switch (l.language()) {
    case QLocale::German:
        return QStringLiteral(" ");
    case QLocale::French:
        return l.territory() == QLocale::Switzerland ? QString() : QString(QChar(0x00a0));
    case QLocale::Spanish:
    case QLocale::Swedish:
    case QLocale::NorwegianBokmal:
    case QLocale::NorwegianNynorsk:
    case QLocale::Danish:
    case QLocale::Finnish:
    case QLocale::Czech:
    case QLocale::Slovak:
        return QString(QChar(0x00a0));
    default:
        return {};
    }
}

NumberStyle makeStyle(const QLocale& l)
{
    NumberStyle s;
    s.key = l;
    s.locale = l;
    s.locale.setNumberOptions(QLocale::DefaultNumberOptions);
    s.plain = l;
    s.plain.setNumberOptions(QLocale::OmitGroupSeparator);
    s.qtGroup = l.groupSeparator();
    s.group = s.qtGroup == QLatin1String("'") ? QString(QChar(0x2019)) : s.qtGroup;
    s.percentGap = percentGap(l);
    s.ownCurrency = l.currencySymbol(QLocale::CurrencyIsoCode);
    // Stelle des Währungszeichens, wie die Region (unter Windows das System selbst) es setzt: «¤ 1.00», «1,00 ¤», «¤1.00»
    const QChar mark(0x00a4);
    const QString probe = l.toCurrencyString(1.0, QString(mark), 0);
    const qsizetype at = probe.indexOf(mark);
    if (at >= 0) {
        qsizetype digit = -1;
        for (qsizetype i = 0; i < probe.size(); ++i)
            if (probe[i].isDigit() && (digit < 0 || i < at))
                digit = i; // vorne: die erste Ziffer danach; hinten: die letzte davor
        if (digit >= 0) {
            s.currencyBefore = at < digit;
            const QString between = s.currencyBefore ? probe.mid(at + 1, digit - at - 1) : probe.mid(digit + 1, at - digit - 1);
            s.currencyGap = std::any_of(between.begin(), between.end(), [](QChar c) { return c.isSpace(); });
        }
    }
    return s;
}

std::shared_ptr<const NumberStyle> numberStyle()
{
    static QMutex mutex;
    static std::shared_ptr<const NumberStyle> cached;
    const QLocale now;
    QMutexLocker lock(&mutex);
    if (!cached || cached->key != now)
        cached = std::make_shared<const NumberStyle>(makeStyle(now));
    return cached;
}

// Zahl mit festen Nachkommastellen in der Schreibweise der Region; de-CH «1’234.50» wie bisher. Vorher stand hier fest
// die Schweizer Schreibweise (Video 54: ein deutsches System zeigte «CHF 67,50»); ROKA 16.12.2026: die Region gilt
QString localNumber(double value, int decimals, bool thousands)
{
    const std::shared_ptr<const NumberStyle> s = numberStyle();
    QString out = (thousands ? s->locale : s->plain).toString(value, 'f', decimals);
    if (!thousands || s->qtGroup.isEmpty())
        return out;
    if (!out.contains(s->qtGroup)) {
        // Qt trennt in manchen Regionen (it-CH, es …) erst ab fünf Stellen; Windows schon ab vier: 1’234.50
        qsizetype start = 0;
        while (start < out.size() && !out[start].isDigit())
            ++start;
        qsizetype end = start;
        while (end < out.size() && out[end].isDigit())
            ++end;
        for (qsizetype i = end - 3; i > start; i -= 3)
            out.insert(i, s->group);
        return out;
    }
    if (s->qtGroup != s->group)
        out.replace(s->qtGroup, s->group);
    return out;
}

// Prozent: «15.5 %» (de-CH), «15,5 %» (de-DE), «15.5%» (en-US)
QString localPercent(double value, int decimals)
{
    const std::shared_ptr<const NumberStyle> s = numberStyle();
    return localNumber(value * 100.0, decimals, false) + s->percentGap + s->locale.percent();
}

// Währung: die der Region steht, wo die Region sie hinsetzt; eine fremde wie bisher (CHF vorne mit Abstand, € hinten,
// $ vorne ohne Abstand). Das Minus steht vor der Zahl, bei angehängtem Zeichen vorne davor: «CHF -5.00», «-$5.00»
QString localCurrency(double value, int decimals, const QString& code)
{
    const std::shared_ptr<const NumberStyle> s = numberStyle();
    const QString amount = localNumber(std::abs(value), decimals, true);
    const QString sign = value < 0 ? s->locale.negativeSign() : QString();
    QString symbol = code;
    bool before = true, gap = true;
    if (code == QLatin1String("EUR")) {
        symbol = QStringLiteral("€");
        before = false;
    } else if (code == QLatin1String("USD")) {
        symbol = QStringLiteral("$");
        gap = false;
    }
    if (code == s->ownCurrency) {
        before = s->currencyBefore;
        gap = s->currencyGap;
    }
    const QString space = gap ? QStringLiteral(" ") : QString();
    if (!before)
        return sign + amount + space + symbol;
    return gap ? symbol + space + sign + amount : sign + symbol + amount;
}

// Schreibweise der Region (siehe parseNumber); Apostrophe und Leerräume sind schon entfernt
std::optional<double> regionNumber(const QString& t)
{
    const std::shared_ptr<const NumberStyle> s = numberStyle();
    if (!s->qtGroup.isEmpty() && t.contains(s->qtGroup)) {
        // Tausender beginnen nie mit einer Null (Qt liest «0.125» in Deutschland sonst als 125)
        qsizetype i = 0;
        while (i < t.size() && (t[i] == u'-' || t[i] == u'+' || t[i] == QChar(0x2212)))
            ++i;
        if (i < t.size() && t[i] == u'0')
            return std::nullopt;
    }
    bool ok = false;
    const double v = s->locale.toDouble(t, &ok);
    if (!ok)
        return std::nullopt;
    return v;
}

// Rückfall: Punkt oder Komma als Dezimalzeichen (C-Format, Dezimalkomma)
std::optional<double> plainNumber(QString t)
{
    const qsizetype dot = t.lastIndexOf(u'.'), comma = t.lastIndexOf(u',');
    if (dot >= 0 && comma >= 0) {
        // das hintere ist das Dezimalzeichen
        if (comma > dot) {
            t.remove(u'.');
            t.replace(u',', u'.');
        } else {
            t.remove(u',');
        }
    } else if (comma >= 0) {
        if (t.count(u',') > 1)
            t.remove(u','); // 1,234,567
        else
            t.replace(u',', u'.');
    }
    bool ok = false;
    const double v = t.toDouble(&ok);
    if (!ok)
        return std::nullopt;
    return v;
}

} // namespace

QString columnName(int column)
{
    QString name;
    int n = column + 1;
    while (n > 0) {
        const int rem = (n - 1) % 26;
        name.prepend(QChar(u'A' + rem));
        n = (n - 1) / 26;
    }
    return name;
}

QString cellName(int row, int column)
{
    return columnName(column) + QString::number(row + 1);
}

QString rangeName(int row0, int col0, int row1, int col1)
{
    const int r0 = std::min(row0, row1), r1 = std::max(row0, row1), c0 = std::min(col0, col1), c1 = std::max(col0, col1);
    if (r0 == r1 && c0 == c1)
        return cellName(r0, c0);
    return cellName(r0, c0) + QLatin1Char(':') + cellName(r1, c1);
}

bool parseCellName(const QString& name, int* row, int* column)
{
    int i = 0;
    const QString s = name.trimmed().toUpper();
    if (i < s.size() && s[i] == u'$')
        ++i;
    int col = 0, letters = 0;
    while (i < s.size() && s[i] >= u'A' && s[i] <= u'Z') {
        col = col * 26 + (s[i].unicode() - u'A' + 1);
        ++i;
        ++letters;
    }
    if (letters == 0 || letters > 3)
        return false;
    if (i < s.size() && s[i] == u'$')
        ++i;
    int r = 0, digits = 0;
    while (i < s.size() && s[i].isDigit()) {
        r = r * 10 + s[i].digitValue();
        ++i;
        ++digits;
    }
    if (digits == 0 || i != s.size() || r < 1)
        return false;
    *row = r - 1;
    *column = col - 1;
    return true;
}

std::optional<double> parseNumber(const QString& textIn)
{
    QString t = textIn.trimmed();
    if (t.isEmpty())
        return std::nullopt;
    bool percent = false;
    if (t.endsWith(u'%')) {
        percent = true;
        t.chop(1);
    }
    // trennen nur Tausender, nie Dezimalstellen
    t.remove(u'\'');
    t.remove(QChar(0x2019)); // ’ (Schweiz)
    t.remove(QChar(0x202f)); // schmales Leerzeichen (Französisch …)
    t.remove(QChar(0x00a0)); // geschütztes Leerzeichen (Österreich …)
    t.remove(u' ');
    if (t.isEmpty())
        return std::nullopt;
    std::optional<double> v = regionNumber(t);
    if (!v)
        v = plainNumber(t);
    if (!v || !std::isfinite(*v))
        return std::nullopt;
    return percent ? *v / 100.0 : *v;
}

QString numberText(double value)
{
    QString text = QString::number(value, 'g', 15);
    const std::optional<double> back = parseNumber(text);
    if (text.contains(u'.') && !text.contains(u'e') && (!back || std::abs(*back - value) > 1e-9 * std::max(1.0, std::abs(value))))
        text += u'0'; // «1.234» wäre in Deutschland 1234; «1.2340» nicht
    return text;
}

QString formatNumber(double value)
{
    if (!std::isfinite(value))
        return QStringLiteral("#ZAHL!");
    if (std::abs(value) < 1e-12)
        value = 0;
    // höchstens 10 Nachkommastellen, ohne Nullen am Ende
    int decimals = 0;
    for (; decimals < 10; ++decimals) {
        const double scaled = value * std::pow(10.0, decimals);
        if (std::abs(scaled - std::round(scaled)) < 1e-9 * std::max(1.0, std::abs(scaled)))
            break;
    }
    return localNumber(value, decimals, false);
}

std::optional<double> parseTime(const QString& textIn)
{
    QString t = textIn.trimmed();
    if (t.isEmpty() || !t.contains(u':'))
        return std::nullopt;
    double sign = 1;
    if (t.startsWith(u'-') || t.startsWith(u'+')) {
        sign = t.startsWith(u'-') ? -1 : 1;
        t.remove(0, 1);
    }
    const QStringList parts = t.split(u':');
    if (parts.size() < 2 || parts.size() > 3)
        return std::nullopt;
    double total = 0;
    const double unit[3] = {1.0 / 24.0, 1.0 / 1440.0, 1.0 / 86400.0};
    for (int i = 0; i < parts.size(); ++i) {
        bool ok = false;
        const int v = parts[i].toInt(&ok);
        if (!ok || v < 0 || (i > 0 && (v > 59 || parts[i].size() != 2)))
            return std::nullopt;
        total += v * unit[i];
    }
    return sign * total;
}

QString formatTime(double days)
{
    if (!std::isfinite(days))
        return QStringLiteral("#ZAHL!");
    const qint64 minutes = qint64(std::llround(std::abs(days) * 1440.0));
    return QStringLiteral("%1%2:%3").arg(days < 0 && minutes > 0 ? QStringLiteral("-") : QString()).arg(minutes / 60).arg(minutes % 60, 2, 10, QLatin1Char('0'));
}

std::optional<double> parseDate(const QString& textIn)
{
    const QString t = textIn.trimmed();
    if (t.size() < 6 || t.size() > 10)
        return std::nullopt;
    QDate d;
    for (const char* f : {"d.M.yyyy", "d.M.yy", "yyyy-MM-dd"}) {
        d = QDate::fromString(t, QLatin1String(f));
        if (d.isValid())
            break;
    }
    // Mit Schrägstrich (englisches Excel/Calc, Video 61): ist ein Teil grösser als 12, ist er der Tag; sonst entscheidet
    // das Gebietsschema (USA: Monat zuerst, Grossbritannien/Frankreich/Italien: Tag zuerst)
    if (!d.isValid() && t.count(u'/') == 2) {
        const QStringList parts = t.split(u'/');
        bool okA = false, okB = false, okY = false;
        const int a = parts[0].toInt(&okA), b = parts[1].toInt(&okB);
        int y = parts[2].toInt(&okY);
        if (okA && okB && okY && (parts[2].size() == 4 || parts[2].size() == 2)) {
            if (parts[2].size() == 2)
                y += y < 50 ? 2000 : 1900;
            bool monthFirst = QLocale().dateFormat(QLocale::ShortFormat).trimmed().startsWith(u'M');
            if (a > 12)
                monthFirst = false;
            else if (b > 12)
                monthFirst = true;
            d = monthFirst ? QDate(y, a, b) : QDate(y, b, a);
            if (d.isValid())
                return double(QDate(1899, 12, 30).daysTo(d));
        }
    }
    if (!d.isValid())
        return std::nullopt;
    if (d.year() < 1950 && t.count(u'.') == 2 && t.section(u'.', 2).size() == 2)
        d = d.addYears(100); // «26» = 2026
    return double(QDate(1899, 12, 30).daysTo(d));
}

bool looksNumeric(const QString& text)
{
    return parseNumber(text) || parseTime(text) || parseDate(text);
}

std::optional<QColor> formatColor(const Value& v, const QString& format)
{
    if (!format.startsWith(QLatin1String("xl:")) || (v.kind != Value::Kind::Number && v.kind != Value::Kind::Text))
        return std::nullopt;
    std::optional<QColor> color;
    formatExcel(v, format.mid(3), &color);
    return color;
}

QString formatValue(const Value& v, const QString& format)
{
    if (v.kind == Value::Kind::Empty)
        return {};
    if (format.startsWith(QLatin1String("xl:")))
        return v.kind == Value::Kind::Error ? v.text : formatExcel(v, format.mid(3));
    if (v.kind != Value::Kind::Number || format.isEmpty() || format == QLatin1String("x"))
        return v.kind == Value::Kind::Number ? (v.date ? QDate(1899, 12, 30).addDays(qint64(std::floor(v.number))).toString(QStringLiteral("dd.MM.yyyy"))
                                                : v.time ? formatTime(v.number) : formatNumber(v.number))
                                             : v.text;
    const QStringList p = format.split(u':');
    const QLocale locale; // Monats- und Tagesnamen
    auto decimals = [&p](const char* fallback) { return std::clamp(p.value(1, QString::fromLatin1(fallback)).toInt(), 0, 10); };
    const QString kind = p.value(0);
    if (kind == QLatin1String("n"))
        return localNumber(v.number, decimals("2"), p.value(2) == QLatin1String("1"));
    if (kind == QLatin1String("p"))
        return localPercent(v.number, decimals("0"));
    if (kind == QLatin1String("c"))
        return localCurrency(v.number, decimals("2"), p.value(2, QStringLiteral("CHF")));
    if (kind == QLatin1String("t")) {
        const qint64 seconds = qint64(std::llround(std::abs(v.number) * 86400.0));
        const QString sign = v.number < 0 && seconds > 0 ? QStringLiteral("-") : QString();
        if (p.value(1) == QLatin1String("hms"))
            return QStringLiteral("%1%2:%3:%4").arg(sign).arg(seconds / 3600).arg((seconds / 60) % 60, 2, 10, QLatin1Char('0')).arg(seconds % 60, 2, 10, QLatin1Char('0'));
        const qint64 minutes = qint64(std::llround(std::abs(v.number) * 1440.0));
        return QStringLiteral("%1%2:%3").arg(sign).arg(minutes / 60).arg(minutes % 60, 2, 10, QLatin1Char('0'));
    }
    if (kind == QLatin1String("d")) {
        const QDate d = QDate(1899, 12, 30).addDays(qint64(std::floor(v.number)));
        const QString style = p.value(1);
        if (style == QLatin1String("dmyy"))
            return d.toString(QStringLiteral("dd.MM.yy"));
        if (style == QLatin1String("long"))
            return locale.toString(d, QStringLiteral("d. MMMM yyyy"));
        if (style == QLatin1String("wd"))
            return locale.toString(d, QStringLiteral("dddd, dd.MM.yyyy"));
        return d.toString(QStringLiteral("dd.MM.yyyy"));
    }
    return formatNumber(v.number);
}


// --- Excel-Zahlenformate ------------------------------------------------------------------------------

namespace {

// Abschnitte «positiv;negativ;null;text», ausserhalb von Anführungszeichen und Klammern getrennt
QStringList excelSections(const QString& code)
{
    QStringList out;
    QString cur;
    bool quoted = false;
    int bracket = 0;
    for (int i = 0; i < code.size(); ++i) {
        const QChar ch = code[i];
        if (ch == u'\\' && i + 1 < code.size()) {
            cur += ch;
            cur += code[++i];
            continue;
        }
        if (ch == u'"')
            quoted = !quoted;
        else if (!quoted && ch == u'[')
            ++bracket;
        else if (!quoted && ch == u']')
            bracket = std::max(0, bracket - 1);
        if (ch == u';' && !quoted && bracket == 0) {
            out << cur;
            cur.clear();
            continue;
        }
        cur += ch;
    }
    out << cur;
    return out;
}

struct Section {
    QString body;               // ohne Farbe/Bedingung
    std::optional<QColor> color;
    QString currency;           // aus [$€-407]
};

Section parseSection(const QString& s)
{
    Section sec;
    QString body;
    for (int i = 0; i < s.size(); ++i) {
        if (s[i] == u'[') {
            const int end = int(s.indexOf(u']', i));
            if (end < 0)
                break;
            const QString tag = s.mid(i + 1, end - i - 1);
            const QString upper = tag.toUpper();
            static const QHash<QString, QColor> colors{{QStringLiteral("RED"), QColor(0xff, 0, 0)},     {QStringLiteral("ROT"), QColor(0xff, 0, 0)},
                                                       {QStringLiteral("BLUE"), QColor(0, 0, 0xff)},    {QStringLiteral("BLAU"), QColor(0, 0, 0xff)},
                                                       {QStringLiteral("GREEN"), QColor(0, 0x80, 0)},   {QStringLiteral("GRÜN"), QColor(0, 0x80, 0)},
                                                       {QStringLiteral("BLACK"), QColor(0, 0, 0)},      {QStringLiteral("SCHWARZ"), QColor(0, 0, 0)},
                                                       {QStringLiteral("WHITE"), QColor(0xff, 0xff, 0xff)}, {QStringLiteral("WEISS"), QColor(0xff, 0xff, 0xff)},
                                                       {QStringLiteral("YELLOW"), QColor(0xff, 0xff, 0)}, {QStringLiteral("GELB"), QColor(0xff, 0xff, 0)},
                                                       {QStringLiteral("MAGENTA"), QColor(0xff, 0, 0xff)}, {QStringLiteral("CYAN"), QColor(0, 0xff, 0xff)}};
            if (colors.contains(upper)) {
                sec.color = colors.value(upper);
            } else if (tag.startsWith(u'$')) {
                // [$€-407] -> €
                const QString sym = tag.mid(1).section(u'-', 0, 0);
                body += QLatin1Char('"') + sym + QLatin1Char('"');
            } else if (upper == QLatin1String("H") || upper == QLatin1String("HH") || upper == QLatin1String("M") || upper == QLatin1String("MM")
                       || upper == QLatin1String("S") || upper == QLatin1String("SS")) {
                body += QLatin1Char('[') + tag + QLatin1Char(']'); // abgelaufene Zeit
            }
            // Bedingungen ([>100]) und Gebietsschema übergehen
            i = end;
            continue;
        }
        body += s[i];
    }
    sec.body = body;
    return sec;
}

// Datum/Zeit im Format? (Buchstaben ausserhalb von Literalen)
bool isDateTimeFormat(const QString& body)
{
    bool quoted = false;
    for (int i = 0; i < body.size(); ++i) {
        const QChar ch = body[i].toLower();
        if (body[i] == u'\\') {
            ++i;
            continue;
        }
        if (body[i] == u'"') {
            quoted = !quoted;
            continue;
        }
        if (quoted)
            continue;
        if (ch == u'y' || ch == u'j' || ch == u'd' || ch == u't' || ch == u'h' || ch == u's' || ch == u'm' || ch == u'n' || ch == u'[')
            return true;
    }
    return false;
}

QString renderDateTime(double serial, const QString& body)
{
    const QLocale locale;
    const qint64 totalSeconds = qint64(std::llround(std::abs(serial) * 86400.0));
    const qint64 days = qint64(std::floor(std::abs(serial) + 1e-9));
    const QDate date = QDate(1899, 12, 30).addDays(days);
    const qint64 secOfDay = totalSeconds - days * 86400;
    QString out;
    bool quoted = false;
    bool lastWasHour = false;
    for (int i = 0; i < body.size();) {
        const QChar ch = body[i];
        if (ch == u'"') {
            const int end = int(body.indexOf(u'"', i + 1));
            out += body.mid(i + 1, (end < 0 ? body.size() : end) - i - 1);
            i = end < 0 ? int(body.size()) : end + 1;
            continue;
        }
        if (ch == u'\\' && i + 1 < body.size()) {
            out += body[i + 1];
            i += 2;
            continue;
        }
        if (ch == u'_' && i + 1 < body.size()) {
            out += u' ';
            i += 2;
            continue;
        }
        if (ch == u'[') {
            const int end = int(body.indexOf(u']', i));
            const QString tag = body.mid(i + 1, end - i - 1).toLower();
            if (tag.startsWith(u'h')) {
                out += QString::number(totalSeconds / 3600).rightJustified(int(tag.size()), u'0');
                lastWasHour = true;
            } else if (tag.startsWith(u'm'))
                out += QString::number(totalSeconds / 60).rightJustified(int(tag.size()), u'0');
            else if (tag.startsWith(u's'))
                out += QString::number(totalSeconds).rightJustified(int(tag.size()), u'0');
            i = end + 1;
            continue;
        }
        // gleiche Buchstaben zusammen
        const QChar l = ch.toLower();
        int n = 1;
        while (i + n < body.size() && body[i + n].toLower() == l)
            ++n;
        const QString rest = body.mid(i + n).toLower();
        if (l == u'y' || l == u'j') {
            out += n <= 2 ? date.toString(QStringLiteral("yy")) : date.toString(QStringLiteral("yyyy"));
        } else if (l == u'n') {
            // LibreOffice: NN/NNN kurzer, NNNN langer Wochentag
            out += locale.dayName(date.dayOfWeek(), n >= 4 ? QLocale::LongFormat : QLocale::ShortFormat);
        } else if (l == u'd' || l == u't') {
            if (n >= 4)
                out += locale.dayName(date.dayOfWeek(), QLocale::LongFormat);
            else if (n == 3)
                out += locale.dayName(date.dayOfWeek(), QLocale::ShortFormat);
            else
                out += n == 2 ? date.toString(QStringLiteral("dd")) : date.toString(QStringLiteral("d"));
        } else if (l == u'h') {
            const qint64 h = secOfDay / 3600;
            out += n >= 2 ? QString::number(h).rightJustified(2, u'0') : QString::number(h);
            lastWasHour = true;
        } else if (l == u'm') {
            // Minuten nach Stunden oder vor Sekunden, sonst Monat
            const bool minutes = lastWasHour || rest.trimmed().startsWith(QLatin1String(":s")) || rest.startsWith(u's') || rest.contains(QLatin1String("ss"));
            if (minutes && n <= 2) {
                const qint64 m = (secOfDay / 60) % 60;
                out += n == 2 ? QString::number(m).rightJustified(2, u'0') : QString::number(m);
            } else if (n >= 4) {
                out += locale.monthName(date.month(), QLocale::LongFormat);
            } else if (n == 3) {
                out += locale.monthName(date.month(), QLocale::ShortFormat);
            } else {
                out += n == 2 ? date.toString(QStringLiteral("MM")) : date.toString(QStringLiteral("M"));
            }
        } else if (l == u's') {
            const qint64 s = secOfDay % 60;
            out += n >= 2 ? QString::number(s).rightJustified(2, u'0') : QString::number(s);
        } else if (ch == u'/') {
            out += u'.'; // Datumstrenner des Gebietsschemas (de-CH)
        } else {
            out += body.mid(i, n);
        }
        // «m» nach Stunden sind Minuten; Doppelpunkt und Leerraum dazwischen ändern daran nichts
        if (l == u'h')
            lastWasHour = true;
        else if (l != u':' && !l.isSpace())
            lastWasHour = false;
        i += n;
    }
    Q_UNUSED(quoted);
    return out;
}

QString renderNumber(double v, const QString& body)
{
    // erstes Zahlenmuster (0 # ? . , %) finden; davor und danach Literale
    QString prefix, suffix, pattern;
    int stage = 0; // 0 vor, 1 im Muster, 2 danach
    for (int i = 0; i < body.size(); ++i) {
        const QChar ch = body[i];
        if (ch == u'"') {
            const int end = int(body.indexOf(u'"', i + 1));
            const QString lit = body.mid(i + 1, (end < 0 ? body.size() : end) - i - 1);
            (stage == 0 ? prefix : suffix) += lit;
            if (stage == 1)
                stage = 2;
            i = end < 0 ? int(body.size()) : end;
            continue;
        }
        if (ch == u'\\' && i + 1 < body.size()) {
            (stage == 0 ? prefix : suffix) += body[i + 1];
            if (stage == 1)
                stage = 2;
            ++i;
            continue;
        }
        if (ch == u'_' && i + 1 < body.size()) {
            (stage == 0 ? prefix : suffix) += u' ';
            if (stage == 1)
                stage = 2;
            ++i;
            continue;
        }
        if (ch == u'*') {
            ++i;
            continue;
        }
        const bool numeric = QStringLiteral("0#?.,%").contains(ch);
        if (numeric && stage < 2) {
            stage = 1;
            pattern += ch;
        } else if (ch == u'%' ) {
            suffix += ch;
            pattern += ch;
        } else {
            if (stage == 1)
                stage = 2;
            (stage == 0 ? prefix : suffix) += ch;
        }
    }
    if (pattern.isEmpty())
        return prefix + suffix; // nur Text (z.B. «"||"»)
    const bool percent = pattern.contains(u'%');
    const int dot = int(pattern.indexOf(u'.'));
    int decimals = 0;
    if (dot >= 0)
        for (int i = dot + 1; i < pattern.size(); ++i)
            if (pattern[i] == u'0' || pattern[i] == u'#' || pattern[i] == u'?')
                ++decimals;
    const bool thousands = pattern.left(dot < 0 ? pattern.size() : dot).contains(u',');
    QString num = localNumber(percent ? v * 100.0 : v, decimals, thousands);
    if (percent && !suffix.contains(u'%'))
        num += u'%';
    return prefix + num + suffix;
}

} // namespace

QString formatExcel(const Value& v, const QString& code, std::optional<QColor>* color)
{
    if (color)
        color->reset();
    const QStringList sections = excelSections(code);
    if (v.kind == Value::Kind::Text) {
        if (sections.size() >= 4) {
            const Section s = parseSection(sections[3]);
            if (color)
                *color = s.color;
            QString out = s.body;
            out.replace(u'@', v.text);
            out.remove(u'"');
            return out;
        }
        return v.text;
    }
    if (v.kind != Value::Kind::Number)
        return v.text;
    double x = v.number;
    QString chosen = sections.value(0);
    if (sections.size() >= 2 && x < 0) {
        chosen = sections[1];
        x = -x; // Abschnitt für negative Zahlen bringt sein Vorzeichen selbst mit
    } else if (sections.size() >= 3 && std::abs(x) < 1e-12) {
        chosen = sections[2];
    }
    const Section s = parseSection(chosen);
    if (color)
        *color = s.color;
    if (s.body.trimmed().isEmpty())
        return {}; // leerer Abschnitt: nichts anzeigen
    const QString lower = s.body.toLower();
    if (lower == QLatin1String("general") || lower == QLatin1String("standard"))
        return v.time ? formatTime(x) : formatNumber(x);
    if (s.body.contains(u'@'))
        return v.time ? formatTime(x) : formatNumber(x);
    if (isDateTimeFormat(s.body))
        return renderDateTime(x, s.body);
    return renderNumber(x, s.body);
}

namespace {

struct Val {
    double number = 0;
    QString error; // gesetzt: Fehler
    bool empty = false;
    bool text = false; // Text (str), keine Zahl
    bool time = false; // Zeit (in Tagen), Anzeige h:mm
    bool date = false; // Datum (Tage seit 30.12.1899)
    QString str;
    bool ok() const { return error.isEmpty(); }
    static Val err(const QString& e)
    {
        Val v;
        v.error = e;
        return v;
    }
    static Val num(double x, bool time = false)
    {
        Val v;
        v.number = x;
        v.time = time;
        return v;
    }
    static Val txt(const QString& s)
    {
        Val v;
        v.text = true;
        v.str = s;
        return v;
    }
};

QString shown(const Val& v)
{
    if (!v.ok())
        return v.error;
    if (v.empty)
        return {};
    if (v.text)
        return v.str;
    if (v.date)
        return QDate(1899, 12, 30).addDays(qint64(std::floor(v.number))).toString(QStringLiteral("dd.MM.yyyy"));
    return v.time ? formatTime(v.number) : formatNumber(v.number);
}

bool isSpillFormula(const QString& raw)
{
    static const QRegularExpression re(QStringLiteral("^=\\s*(SORTIEREN|SORT)\\s*\\("), QRegularExpression::CaseInsensitiveOption);
    return re.match(raw).hasMatch();
}

// Kriterium wie in Excel: «>5», «<=10», «<>0», «Montag», «Mo*», «» (leer)
bool matches(const Val& cell, const Val& criterion)
{
    if (!cell.ok())
        return false;
    if (!criterion.text) {
        // Zahl als Kriterium: gleich
        return !cell.empty && !cell.text && std::abs(cell.number - criterion.number) < 1e-12;
    }
    QString c = criterion.str;
    QString op = QStringLiteral("=");
    for (const QString& candidate : {QStringLiteral("<="), QStringLiteral(">="), QStringLiteral("<>"), QStringLiteral("<"),
                                     QStringLiteral(">"), QStringLiteral("=")})
        if (c.startsWith(candidate)) {
            op = candidate;
            c = c.mid(candidate.size());
            break;
        }
    const QString operand = c.trimmed();
    std::optional<double> n = parseNumber(operand);
    if (!n)
        n = parseTime(operand);
    if (n && !operand.isEmpty()) {
        if (cell.empty || cell.text)
            return op == QLatin1String("<>");
        const double a = cell.number, b = *n;
        if (op == QLatin1String("<"))
            return a < b;
        if (op == QLatin1String(">"))
            return a > b;
        if (op == QLatin1String("<="))
            return a <= b + 1e-12;
        if (op == QLatin1String(">="))
            return a >= b - 1e-12;
        if (op == QLatin1String("<>"))
            return std::abs(a - b) > 1e-12;
        return std::abs(a - b) < 1e-12;
    }
    const QString text = cell.empty ? QString() : shown(cell);
    if (operand.isEmpty())
        return op == QLatin1String("<>") ? !cell.empty : cell.empty;
    if (op == QLatin1String("<") || op == QLatin1String(">") || op == QLatin1String("<=") || op == QLatin1String(">=")) {
        const int cmp = QString::localeAwareCompare(text.toLower(), operand.toLower());
        return op == QLatin1String("<") ? cmp < 0 : op == QLatin1String(">") ? cmp > 0 : op == QLatin1String("<=") ? cmp <= 0 : cmp >= 0;
    }
    // Platzhalter * und ?
    const QRegularExpression re(QRegularExpression::anchoredPattern(QRegularExpression::wildcardToRegularExpression(
                                    operand, QRegularExpression::NonPathWildcardConversion)),
                                QRegularExpression::CaseInsensitiveOption);
    const bool same = re.isValid() ? re.match(text).hasMatch() : text.compare(operand, Qt::CaseInsensitive) == 0;
    return op == QLatin1String("<>") ? !same : same;
}

double percentile(QList<double> v, double k)
{
    std::sort(v.begin(), v.end());
    if (v.isEmpty())
        return 0;
    const double pos = std::clamp(k, 0.0, 1.0) * double(v.size() - 1);
    const int lo = int(std::floor(pos));
    const int hi = std::min(int(v.size()) - 1, lo + 1);
    return v[lo] + (v[hi] - v[lo]) * (pos - lo);
}

class Evaluator {
public:
    Evaluator(const std::function<QString(int, int)>& raw, int rows, int columns) : m_raw(raw), m_rows(rows), m_columns(columns)
    {
        for (int r = 0; r < rows && !m_hasSpill; ++r)
            for (int c = 0; c < columns && !m_hasSpill; ++c)
                m_hasSpill = isSpillFormula(raw(r, c));
    }

    Val cellValue(int row, int column)
    {
        if (row < 0 || column < 0 || row >= m_rows || column >= m_columns)
            return Val::err(QStringLiteral("#BEZUG!"));
        const QString raw = m_raw(row, column);
        if (raw.trimmed().isEmpty()) {
            // leer, ausser ein SORTIEREN weiter oben/links fliesst hierher
            if (m_hasSpill)
                if (const std::optional<Val> s = spilled(row, column))
                    return *s;
            Val v;
            v.empty = true;
            return v;
        }
        if (raw.startsWith(u'=')) {
            const qint64 key = qint64(row) * 100000 + column;
            if (m_active.contains(key))
                return Val::err(QStringLiteral("#ZIRKEL!"));
            if (const auto it = m_done.constFind(key); it != m_done.constEnd()) {
                if (m_foreign.contains(key))
                    m_unsupported = true;
                return *it;
            }
            m_active.insert(key);
            const bool outer = m_unsupported;
            m_unsupported = false;
            Val v = formula(raw.mid(1));
            const bool foreign = m_unsupported;
            m_active.remove(key);
            // kann TANGENTA die Formel nicht (ganz) rechnen (fremde Funktion, anderes Blatt, Name): Ergebnis aus der
            // Datei; auch wenn ISTFEHLER/WENNFEHLER den Fehler verdeckt hätte
            bool resolved = false;
            if ((foreign || !v.ok()) && m_cached)
                if (const std::optional<QString> c = m_cached(row, column)) {
                    v = fromCached(*c);
                    resolved = true;
                }
            if (foreign && !resolved)
                m_foreign.insert(key);
            m_unsupported = outer || (foreign && !resolved);
            m_done.insert(key, v);
            return v;
        }
        if (const std::optional<double> n = parseNumber(raw))
            return Val::num(*n);
        if (const std::optional<double> t = parseTime(raw))
            return Val::num(*t, true);
        if (const std::optional<double> d = parseDate(raw)) {
            Val v = Val::num(*d);
            v.date = true;
            return v;
        }
        return Val::txt(raw);
    }

    void setCached(const CachedFn& cached) { m_cached = cached; }

    static Val fromCached(const QString& c)
    {
        if (c.isEmpty()) {
            Val v;
            v.empty = true;
            return v;
        }
        bool ok = false;
        const double x = c.toDouble(&ok); // Excel speichert mit Punkt
        if (ok)
            return Val::num(x);
        return Val::txt(c);
    }

    Val formula(const QString& text)
    {
        const QString saved = m_s;
        const int savedPos = m_pos;
        m_s = text;
        m_pos = 0;
        // deutsche Schreibweise: mit Semikolon als Trennzeichen ist das Komma das Dezimalzeichen
        const bool savedSemicolons = m_semicolons;
        m_semicolons = text.contains(u';');
        Val v = comparison();
        skipSpace();
        if (m_pos < m_s.size()) {
            m_unsupported = true; // Rest, den TANGENTA nicht lesen kann (Blattbezug, Matrix …)
            if (v.ok())
                v = Val::err(QStringLiteral("#FEHLER!"));
        }
        m_s = saved;
        m_pos = savedPos;
        m_semicolons = savedSemicolons;
        return v;
    }

    Val evaluateText(const QString& f) { return formula(f); }

    // SORTIEREN(Bereich; [Spalte]; [1 = aufsteigend, -1 = absteigend]): Werte als Tabelle
    QList<QList<Val>> sortMatrix(const QString& raw)
    {
        static const QRegularExpression re(
            QStringLiteral("^=\\s*(?:SORTIEREN|SORT)\\s*\\(\\s*\\$?([A-Z]+)\\$?(\\d+)\\s*:\\s*\\$?([A-Z]+)\\$?(\\d+)\\s*(?:[;,]\\s*(-?\\d+)\\s*)?(?:[;,]\\s*(-?\\d+)\\s*)?\\)\\s*$"),
            QRegularExpression::CaseInsensitiveOption);
        const QRegularExpressionMatch m = re.match(raw);
        if (!m.hasMatch())
            return {};
        int r0 = 0, c0 = 0, r1 = 0, c1 = 0;
        if (!parseCellName(m.captured(1) + m.captured(2), &r0, &c0) || !parseCellName(m.captured(3) + m.captured(4), &r1, &c1))
            return {};
        if (r0 > r1)
            std::swap(r0, r1);
        if (c0 > c1)
            std::swap(c0, c1);
        const int key = std::clamp(m.captured(5).isEmpty() ? 1 : m.captured(5).toInt(), 1, c1 - c0 + 1) - 1;
        const bool descending = !m.captured(6).isEmpty() && m.captured(6).toInt() < 0;
        QList<QList<Val>> rows;
        for (int r = r0; r <= r1; ++r) {
            QList<Val> row;
            for (int c = c0; c <= c1; ++c)
                row << cellValue(r, c);
            rows << row;
        }
        std::stable_sort(rows.begin(), rows.end(), [key, descending](const QList<Val>& a, const QList<Val>& b) {
            const Val& x = a[key];
            const Val& y = b[key];
            // Zahlen vor Text, Leeres ans Ende (wie Excel)
            auto rank = [](const Val& v) { return v.empty ? 2 : v.text ? 1 : 0; };
            if (rank(x) != rank(y))
                return rank(x) < rank(y);
            bool less = false;
            if (rank(x) == 0)
                less = descending ? x.number > y.number : x.number < y.number;
            else if (rank(x) == 1) {
                const int cmp = QString::localeAwareCompare(x.str.toLower(), y.str.toLower());
                less = descending ? cmp > 0 : cmp < 0;
            }
            return less;
        });
        return rows;
    }

private:
    // Argument einer Funktion: Werte eines Bereichs oder ein Einzelwert
    struct Arg {
        QList<Val> values;
        bool range = false;
    };

    std::optional<Val> spilled(int row, int column)
    {
        for (int r = row; r >= 0; --r)
            for (int c = column; c >= 0; --c) {
                if (r == row && c == column)
                    continue;
                const QString raw = m_raw(r, c);
                if (!isSpillFormula(raw))
                    continue;
                const qint64 key = qint64(r) * 100000 + c;
                if (m_active.contains(key))
                    return Val::err(QStringLiteral("#ZIRKEL!"));
                m_active.insert(key);
                const QList<QList<Val>> m = sortMatrix(raw);
                m_active.remove(key);
                if (row - r < m.size() && column - c < m.value(0).size())
                    return m[row - r][column - c];
            }
        return std::nullopt;
    }

    void skipSpace()
    {
        while (m_pos < m_s.size() && m_s[m_pos].isSpace())
            ++m_pos;
    }
    bool take(QChar c)
    {
        skipSpace();
        if (m_pos < m_s.size() && m_s[m_pos] == c) {
            ++m_pos;
            return true;
        }
        return false;
    }
    bool take(const char* s)
    {
        skipSpace();
        const QString t = QString::fromLatin1(s);
        if (m_s.mid(m_pos, t.size()) == t) {
            m_pos += int(t.size());
            return true;
        }
        return false;
    }

    static Val numeric(const Val& v)
    {
        if (!v.ok())
            return v;
        if (v.text) {
            // Text, der wie eine Zahl aussieht, rechnet mit
            if (const std::optional<double> n = parseNumber(v.str))
                return Val::num(*n);
            if (const std::optional<double> t = parseTime(v.str))
                return Val::num(*t, true);
            return Val::err(QStringLiteral("#WERT!"));
        }
        Val n = Val::num(v.empty ? 0.0 : v.number, v.time);
        n.date = v.date;
        return n;
    }

    // Vergleich: = <> < > <= >= (Ergebnis 1 oder 0, für WENN)
    Val comparison()
    {
        Val left = concat();
        if (!left.ok())
            return left;
        const char* ops[] = {"<=", ">=", "<>", "<", ">", "="};
        for (const char* op : ops) {
            if (!take(op))
                continue;
            const Val right = concat();
            if (!right.ok())
                return right;
            int cmp = 0;
            const bool textual = (left.text && !numeric(left).ok()) || (right.text && !numeric(right).ok());
            if (textual) {
                cmp = QString::localeAwareCompare(shown(left).toLower(), shown(right).toLower());
            } else {
                const double a = numeric(left).number, b = numeric(right).number;
                cmp = std::abs(a - b) < 1e-12 ? 0 : (a < b ? -1 : 1);
            }
            const QString o = QString::fromLatin1(op);
            const bool r = o == QLatin1String("<=") ? cmp <= 0 : o == QLatin1String(">=") ? cmp >= 0 : o == QLatin1String("<>") ? cmp != 0
                         : o == QLatin1String("<")  ? cmp < 0  : o == QLatin1String(">")  ? cmp > 0  : cmp == 0;
            return Val::num(r ? 1 : 0);
        }
        return left;
    }

    // Text verbinden: ="Total "&A1
    Val concat()
    {
        Val left = expression();
        while (left.ok() && take(u'&')) {
            const Val right = expression();
            if (!right.ok())
                return right;
            left = Val::txt(shown(left) + shown(right));
        }
        return left;
    }

    Val expression()
    {
        Val first = term();
        if (!first.ok())
            return first;
        skipSpace();
        if (m_pos >= m_s.size() || (m_s[m_pos] != u'+' && m_s[m_pos] != u'-'))
            return first; // Text bleibt Text (für Vergleiche)
        Val left = numeric(first);
        while (left.ok()) {
            if (take(u'+')) {
                const Val r = numeric(term());
                if (!r.ok())
                    return r;
                left.number += r.number;
                left.time = left.time || r.time;
                left.date = left.date || r.date; // Datum + Tage = Datum
            } else if (take(u'-')) {
                const Val r = numeric(term());
                if (!r.ok())
                    return r;
                left.number -= r.number;
                left.time = left.time || r.time;
                left.date = left.date && !r.date; // Datum - Datum = Tage
            } else {
                break;
            }
        }
        return left;
    }

    Val term()
    {
        Val first = power();
        if (!first.ok())
            return first;
        skipSpace();
        if (m_pos >= m_s.size() || (m_s[m_pos] != u'*' && m_s[m_pos] != u'/'))
            return first;
        Val left = numeric(first);
        while (left.ok()) {
            if (take(u'*')) {
                const Val r = numeric(power());
                if (!r.ok())
                    return r;
                left.number *= r.number;
                left.time = left.time != r.time; // Zeit mal Zahl bleibt Zeit
                left.date = false;
            } else if (take(u'/')) {
                const Val r = numeric(power());
                if (!r.ok())
                    return r;
                if (r.number == 0)
                    return Val::err(QStringLiteral("#DIV/0!"));
                left.number /= r.number;
                left.time = left.time && !r.time; // Zeit durch Zeit ist eine Zahl
                left.date = false;
            } else {
                break;
            }
        }
        return left;
    }

    Val power()
    {
        Val left = unary();
        while (left.ok() && take(u'^')) {
            const Val r = numeric(unary());
            if (!r.ok())
                return r;
            left = numeric(left);
            if (!left.ok())
                return left;
            left.number = std::pow(left.number, r.number);
            left.time = false;
        }
        return left;
    }

    Val unary()
    {
        if (take(u'-')) {
            Val v = numeric(unary());
            v.number = -v.number;
            return v;
        }
        if (take(u'+'))
            return numeric(unary());
        Val v = primary();
        // Prozentzeichen hinter einem Wert
        if (v.ok() && take(u'%')) {
            v = numeric(v);
            v.number /= 100.0;
        }
        return v;
    }

    // Zahl im Ausdruck: Ziffern mit Punkt oder Komma als Dezimalzeichen
    std::optional<double> number()
    {
        skipSpace();
        const int start = m_pos;
        int i = m_pos;
        while (i < m_s.size() && m_s[i].isDigit())
            ++i;
        if (i < m_s.size() && (m_s[i] == u'.' || (m_s[i] == u',' && i + 1 < m_s.size() && m_s[i + 1].isDigit() && (m_inArgs == 0 || m_semicolons))))
            for (++i; i < m_s.size() && m_s[i].isDigit();)
                ++i;
        if (i < m_s.size() && (m_s[i] == u'e' || m_s[i] == u'E') && i + 1 < m_s.size()
            && (m_s[i + 1].isDigit() || ((m_s[i + 1] == u'-' || m_s[i + 1] == u'+') && i + 2 < m_s.size() && m_s[i + 2].isDigit()))) {
            i += 2;
            while (i < m_s.size() && m_s[i].isDigit())
                ++i;
        }
        if (i == start)
            return std::nullopt;
        QString t = m_s.mid(start, i - start);
        t.replace(u',', u'.');
        bool ok = false;
        const double v = t.toDouble(&ok);
        if (!ok)
            return std::nullopt;
        m_pos = i;
        return v;
    }

    QString identifier()
    {
        skipSpace();
        int i = m_pos;
        while (i < m_s.size() && (m_s[i].isLetterOrNumber() || m_s[i] == u'$' || m_s[i] == u'_' || m_s[i] == u'.'))
            ++i;
        return m_s.mid(m_pos, i - m_pos);
    }

    Val primary()
    {
        skipSpace();
        if (m_pos >= m_s.size())
            return Val::err(QStringLiteral("#FEHLER!"));
        if (take(u'(')) {
            const Val v = comparison();
            if (!take(u')'))
                return Val::err(QStringLiteral("#FEHLER!"));
            return v;
        }
        if (m_s[m_pos].isDigit()) {
            // Zeit in der Formel: =C1-8:24
            int i = m_pos;
            while (i < m_s.size() && m_s[i].isDigit())
                ++i;
            if (i + 2 < m_s.size() && m_s[i] == u':' && m_s[i + 1].isDigit() && m_s[i + 2].isDigit()) {
                int end = i + 3;
                if (end + 2 < m_s.size() && m_s[end] == u':' && m_s[end + 1].isDigit() && m_s[end + 2].isDigit())
                    end += 3;
                if (const std::optional<double> t = parseTime(m_s.mid(m_pos, end - m_pos))) {
                    m_pos = end;
                    return Val::num(*t, true);
                }
            }
        }
        if (m_s[m_pos].isDigit() || m_s[m_pos] == u'.') {
            if (const std::optional<double> n = number())
                return Val::num(*n);
            return Val::err(QStringLiteral("#FEHLER!"));
        }
        if (m_s[m_pos] == u'"') {
            // Text in Anführungszeichen; "" steht für ein Anführungszeichen
            QString text;
            int i = m_pos + 1;
            while (i < m_s.size()) {
                if (m_s[i] == u'"') {
                    if (i + 1 < m_s.size() && m_s[i + 1] == u'"') {
                        text += u'"';
                        i += 2;
                        continue;
                    }
                    break;
                }
                text += m_s[i++];
            }
            if (i >= m_s.size())
                return Val::err(QStringLiteral("#FEHLER!"));
            m_pos = i + 1;
            return Val::txt(text);
        }
        QString id = identifier();
        // Bezug auf ein Blatt («Blatt1.A1») gibt es nicht: den Teil vor dem Punkt ignorieren
        // (Funktionsnamen mit Punkt wie STABW.S bleiben ganz)
        if (const int dot = int(id.lastIndexOf(u'.')); dot > 0 && dot + 1 < id.size()) {
            int rr = 0, cc = 0;
            if (parseCellName(id.mid(dot + 1), &rr, &cc)) {
                m_pos += dot + 1;
                id = id.mid(dot + 1);
            }
        }
        if (id.isEmpty()) {
            m_unsupported = true; // z.B. 'Blatt mit Leerzeichen'!A1
            return Val::err(QStringLiteral("#FEHLER!"));
        }
        m_pos += int(id.size());
        skipSpace();
        if (m_pos < m_s.size() && m_s[m_pos] == u'(')
            return function(id.toUpper());
        const QString upper = id.toUpper();
        if (upper == QLatin1String("WAHR") || upper == QLatin1String("TRUE"))
            return Val::num(1);
        if (upper == QLatin1String("FALSCH") || upper == QLatin1String("FALSE"))
            return Val::num(0);
        int row = 0, col = 0;
        if (!parseCellName(id, &row, &col)) {
            m_unsupported = true; // Name oder Bezug auf ein anderes Blatt
            return Val::err(QStringLiteral("#NAME?"));
        }
        if (m_pos < m_s.size() && m_s[m_pos] == u'!') {
            m_unsupported = true; // Blatt «A1»!…
            return Val::err(QStringLiteral("#NAME?"));
        }
        if (take(u':')) {
            identifier();
            return Val::err(QStringLiteral("#WERT!"));
        }
        return cellValue(row, col);
    }

    // Argument: Bereich «A1:B3» oder Ausdruck
    Arg argument()
    {
        Arg arg;
        skipSpace();
        const int start = m_pos;
        const QString id = identifier();
        int r0 = 0, c0 = 0;
        if (!id.isEmpty() && parseCellName(id, &r0, &c0)) {
            m_pos += int(id.size());
            if (take(u':')) {
                const QString id2 = identifier();
                int r1 = 0, c1 = 0;
                if (!parseCellName(id2, &r1, &c1)) {
                    arg.values << Val::err(QStringLiteral("#BEZUG!"));
                    return arg;
                }
                m_pos += int(id2.size());
                arg.range = true;
                for (int r = std::min(r0, r1); r <= std::max(r0, r1); ++r)
                    for (int c = std::min(c0, c1); c <= std::max(c0, c1); ++c)
                        arg.values << cellValue(r, c);
                return arg;
            }
            m_pos = start; // doch ein Ausdruck (A1*2)
        }
        arg.values << comparison();
        return arg;
    }

    Val function(const QString& name)
    {
        // SORTIEREN als Einzelwert: der erste Wert (die übrigen fliessen in die Zellen daneben/darunter)
        if (name == QLatin1String("SORTIEREN") || name == QLatin1String("SORT")) {
            const int open = m_pos;
            int depth = 0, end = open;
            for (; end < m_s.size(); ++end) {
                if (m_s[end] == u'(')
                    ++depth;
                else if (m_s[end] == u')' && --depth == 0)
                    break;
            }
            if (end >= m_s.size())
                return Val::err(QStringLiteral("#FEHLER!"));
            const QList<QList<Val>> m = sortMatrix(QStringLiteral("=SORT") + m_s.mid(open, end - open + 1));
            m_pos = end + 1;
            if (m.isEmpty() || m.first().isEmpty())
                return Val::err(QStringLiteral("#WERT!"));
            return m.first().first();
        }
        take(u'(');
        QList<Arg> args;
        ++m_inArgs;
        if (!take(u')')) {
            while (true) {
                args << argument();
                if (take(u';') || (!m_semicolons && take(u',')))
                    continue;
                if (take(u')'))
                    break;
                --m_inArgs;
                return Val::err(QStringLiteral("#FEHLER!"));
            }
        }
        --m_inArgs;
        auto is = [&name](std::initializer_list<const char*> names) {
            for (const char* n : names)
                if (name == QString::fromUtf8(n))
                    return true;
            return false;
        };
        auto scalar = [&args](int i) { return i < args.size() && !args[i].values.isEmpty() ? args[i].values.first() : Val::err(QStringLiteral("#WERT!")); };

        // --- mit Kriterium: ZÄHLENWENN, SUMMEWENN, MITTELWERTWENN ---
        if (is({"ZÄHLENWENN", "COUNTIF", "SUMMEWENN", "SUMIF", "MITTELWERTWENN", "AVERAGEIF"})) {
            if (args.size() < 2)
                return Val::err(QStringLiteral("#WERT!"));
            const Val criterion = scalar(1);
            if (!criterion.ok())
                return criterion;
            const QList<Val>& test = args[0].values;
            const QList<Val>& take = args.size() > 2 ? args[2].values : args[0].values;
            int count = 0;
            double sum = 0;
            bool time = false;
            for (int i = 0; i < test.size(); ++i) {
                if (!matches(test[i], criterion))
                    continue;
                ++count;
                const Val v = take.value(i);
                if (v.ok() && !v.empty && !v.text) {
                    sum += v.number;
                    time = time || v.time;
                }
            }
            if (is({"ZÄHLENWENN", "COUNTIF"}))
                return Val::num(count);
            if (is({"SUMMEWENN", "SUMIF"}))
                return Val::num(sum, time);
            int numbers = 0;
            for (int i = 0; i < test.size(); ++i)
                if (matches(test[i], criterion) && take.value(i).ok() && !take.value(i).empty && !take.value(i).text)
                    ++numbers;
            if (numbers == 0)
                return Val::err(QStringLiteral("#DIV/0!"));
            return Val::num(sum / numbers, time);
        }
        if (is({"WAHR", "TRUE"}))
            return Val::num(1);
        if (is({"FALSCH", "FALSE"}))
            return Val::num(0);
        // --- Prüfungen und Logik (Fehler in den Argumenten zählen hier als Wert) ---
        if (is({"ISTFEHLER", "ISERROR", "ISTFEHL", "ISERR"}))
            return Val::num(scalar(0).ok() ? 0 : 1);
        if (is({"WENNFEHLER", "IFERROR"}))
            return scalar(0).ok() ? scalar(0) : scalar(1);
        if (is({"ISTTEXT", "ISTEXT"}))
            return Val::num(scalar(0).ok() && scalar(0).text ? 1 : 0);
        if (is({"ISTLEER", "ISBLANK"}))
            return Val::num(scalar(0).ok() && scalar(0).empty ? 1 : 0);
        if (is({"ISTZAHL", "ISNUMBER"}))
            return Val::num(scalar(0).ok() && !scalar(0).empty && !scalar(0).text ? 1 : 0);
        if (is({"UND", "AND", "ODER", "OR"})) {
            const bool any = is({"ODER", "OR"});
            bool result = !any;
            for (const Arg& a : args)
                for (const Val& v : a.values) {
                    if (!v.ok())
                        return v;
                    if (v.empty)
                        continue;
                    const Val n = numeric(v);
                    if (!n.ok())
                        return n;
                    const bool truth = std::abs(n.number) > 1e-12;
                    result = any ? (result || truth) : (result && truth);
                }
            return Val::num(result ? 1 : 0);
        }
        if (is({"NICHT", "NOT"})) {
            const Val n = numeric(scalar(0));
            return n.ok() ? Val::num(std::abs(n.number) > 1e-12 ? 0 : 1) : n;
        }
        if (is({"GROSS", "UPPER", "KLEIN", "LOWER"})) {
            const Val v = scalar(0);
            if (!v.ok())
                return v;
            const QString t = shown(v);
            return Val::txt(is({"GROSS", "UPPER"}) ? t.toUpper() : t.toLower());
        }
        if (is({"WOCHENTAG", "WEEKDAY", "JAHR", "YEAR", "MONAT", "MONTH", "TAG", "DAY"})) {
            const Val v = numeric(scalar(0));
            if (!v.ok())
                return v;
            const QDate d = QDate(1899, 12, 30).addDays(qint64(std::floor(v.number)));
            if (is({"JAHR", "YEAR"}))
                return Val::num(d.year());
            if (is({"MONAT", "MONTH"}))
                return Val::num(d.month());
            if (is({"TAG", "DAY"}))
                return Val::num(d.day());
            // Typ 1: So=1..Sa=7, 2: Mo=1..So=7, 3: Mo=0..So=6
            const int type = args.size() > 1 ? int(numeric(scalar(1)).number) : 1;
            const int iso = d.dayOfWeek(); // Mo=1..So=7
            return Val::num(type == 2 ? iso : type == 3 ? iso - 1 : iso % 7 + 1);
        }
        if (is({"DATUM", "DATE"})) {
            const Val y = numeric(scalar(0)), m = numeric(scalar(1)), d = numeric(scalar(2));
            for (const Val& v : {y, m, d})
                if (!v.ok())
                    return v;
            // Monate und Tage über das Jahr hinaus rollen weiter (wie Excel)
            const QDate first = QDate(int(y.number), 1, 1).addMonths(int(m.number) - 1);
            if (!first.isValid())
                return Val::err(QStringLiteral("#ZAHL!"));
            Val v = Val::num(double(QDate(1899, 12, 30).daysTo(first)) + d.number - 1);
            v.date = true;
            return v;
        }
        // --- WENN(Bedingung; dann; sonst) ---
        if (is({"WENN", "IF"})) {
            const Val cond = numeric(scalar(0));
            if (!cond.ok())
                return cond;
            if (std::abs(cond.number) > 1e-12)
                return args.size() > 1 ? scalar(1) : Val::num(1);
            return args.size() > 2 ? scalar(2) : Val::num(0);
        }
        // --- Zahlen sammeln: in Bereichen zählen nur Zahlen, Einzelwerte müssen Zahlen sein ---
        QList<double> numbers;
        int nonEmpty = 0, blanks = 0;
        bool anyTime = false, anyDate = false;
        for (const Arg& a : args)
            for (const Val& v : a.values) {
                if (!v.ok())
                    return v;
                if (v.empty)
                    ++blanks;
                else
                    ++nonEmpty;
                if (v.empty || v.text) {
                    if (!a.range && v.text && !is({"ANZAHL2", "COUNTA"})) {
                        const Val n = numeric(v);
                        if (!n.ok())
                            return n;
                        numbers << n.number;
                        anyTime = anyTime || n.time;
                    }
                    continue;
                }
                numbers << v.number;
                anyTime = anyTime || v.time;
                anyDate = anyDate || v.date;
            }
        // Ergebnis von MIN, MAX, MITTELWERT … über Daten ist wieder ein Datum
        auto result = [&anyTime, &anyDate](double x) {
            Val v = Val::num(x, anyTime);
            v.date = anyDate;
            return v;
        };
        auto sumOf = [&numbers] {
            double s = 0;
            for (double x : numbers)
                s += x;
            return s;
        };
        if (is({"SUMME", "SUM"}))
            return result(sumOf());
        if (is({"MITTELWERT", "AVERAGE"})) {
            if (numbers.isEmpty())
                return Val::err(QStringLiteral("#DIV/0!"));
            return result(sumOf() / numbers.size());
        }
        if (is({"MIN", "MAX"})) {
            if (numbers.isEmpty())
                return result(0);
            return result(name == QLatin1String("MIN") ? *std::min_element(numbers.begin(), numbers.end())
                                                      : *std::max_element(numbers.begin(), numbers.end()));
        }
        if (is({"MEDIAN"})) {
            if (numbers.isEmpty())
                return Val::err(QStringLiteral("#ZAHL!"));
            return result(percentile(numbers, 0.5));
        }
        if (is({"ANZAHL", "COUNT"}))
            return Val::num(numbers.size());
        if (is({"ANZAHL2", "COUNTA"}))
            return Val::num(nonEmpty);
        if (is({"ANZAHLLEEREZELLEN", "COUNTBLANK"}))
            return Val::num(blanks);
        if (is({"PRODUKT", "PRODUCT"})) {
            double p = numbers.isEmpty() ? 0 : 1;
            for (double x : numbers)
                p *= x;
            return result(p);
        }
        if (is({"STABW", "STABW.S", "STDEV", "STDEV.S"})) {
            if (numbers.size() < 2)
                return Val::err(QStringLiteral("#DIV/0!"));
            const double mean = sumOf() / numbers.size();
            double q = 0;
            for (double x : numbers)
                q += (x - mean) * (x - mean);
            return result(std::sqrt(q / (numbers.size() - 1)));
        }
        // Mittelwert ohne Ausreisser: P0595(Bereich) = Mittel der Werte zwischen 5. und 95. Perzentil (ROKA 28.11.);
        // GESTUTZTMITTEL/TRIMMEAN(Bereich; Anteil) wie Excel (Anteil verteilt auf oben und unten)
        static const QRegularExpression pBand(QStringLiteral("^P(\\d{2})(\\d{2})$"));
        if (const QRegularExpressionMatch bm = pBand.match(name); bm.hasMatch() || is({"GESTUTZTMITTEL", "TRIMMEAN"})) {
            QList<double> data;
            for (const Val& v : args.value(0).values)
                if (v.ok() && !v.empty && !v.text)
                    data << v.number;
            if (data.isEmpty())
                return Val::err(QStringLiteral("#ZAHL!"));
            std::sort(data.begin(), data.end());
            QList<double> kept;
            if (bm.hasMatch()) {
                const double lo = percentile(data, bm.captured(1).toInt() / 100.0), hi = percentile(data, bm.captured(2).toInt() / 100.0);
                if (lo > hi)
                    return Val::err(QStringLiteral("#ZAHL!"));
                for (double x : std::as_const(data))
                    if (x >= lo - 1e-12 && x <= hi + 1e-12)
                        kept << x;
            } else {
                const Val share = numeric(scalar(1));
                if (!share.ok())
                    return share;
                if (share.number < 0 || share.number >= 1)
                    return Val::err(QStringLiteral("#ZAHL!"));
                const int drop = int(std::floor(share.number * data.size() / 2.0));
                kept = data.mid(drop, data.size() - 2 * drop);
            }
            if (kept.isEmpty())
                return Val::err(QStringLiteral("#DIV/0!"));
            double s = 0;
            for (double x : std::as_const(kept))
                s += x;
            return result(s / kept.size());
        }
        // Perzentil: PERZENTIL/QUANTIL(Bereich; k 0..1) bzw. Kurzform P95(Bereich)
        static const QRegularExpression pShort(QStringLiteral("^P(\\d{1,2})$"));
        if (const QRegularExpressionMatch pm = pShort.match(name); pm.hasMatch() || is({"PERZENTIL", "PERCENTILE", "QUANTIL", "PERZENTIL.INKL", "PERCENTILE.INC"})) {
            QList<double> data;
            double k = 0;
            if (pm.hasMatch()) {
                k = pm.captured(1).toInt() / 100.0;
                data = numbers;
            } else {
                if (args.size() < 2)
                    return Val::err(QStringLiteral("#WERT!"));
                const Val kv = numeric(scalar(1));
                if (!kv.ok())
                    return kv;
                k = kv.number;
                for (const Val& v : args[0].values)
                    if (v.ok() && !v.empty && !v.text)
                        data << v.number;
            }
            if (data.isEmpty() || k < 0 || k > 1)
                return Val::err(QStringLiteral("#ZAHL!"));
            return result(percentile(data, k));
        }
        if (is({"RUNDEN", "ROUND", "AUFRUNDEN", "ROUNDUP", "ABRUNDEN", "ROUNDDOWN"})) {
            if (numbers.isEmpty())
                return Val::err(QStringLiteral("#WERT!"));
            const int digits = numbers.size() > 1 ? int(numbers[1]) : 0;
            const double f = std::pow(10.0, digits), x = numbers[0], a = std::abs(x) * f;
            const double sign = x < 0 ? -1 : 1;
            if (is({"AUFRUNDEN", "ROUNDUP"}))
                return result(sign * std::ceil(a - 1e-9) / f);
            if (is({"ABRUNDEN", "ROUNDDOWN"}))
                return result(sign * std::floor(a + 1e-9) / f);
            return result(std::round(x * f) / f);
        }
        if (is({"ABS"}) && !numbers.isEmpty())
            return result(std::abs(numbers[0]));
        if (is({"WURZEL", "SQRT"}) && !numbers.isEmpty()) {
            if (numbers[0] < 0)
                return Val::err(QStringLiteral("#ZAHL!"));
            return result(std::sqrt(numbers[0]));
        }
        if (is({"GANZZAHL", "INT"}) && !numbers.isEmpty())
            return result(std::floor(numbers[0]));
        m_unsupported = true; // Funktion, die TANGENTA nicht kennt
        return Val::err(QStringLiteral("#NAME?"));
    }

    const std::function<QString(int, int)>& m_raw;
    int m_rows, m_columns;
    QString m_s;
    int m_pos = 0;
    int m_inArgs = 0;
    bool m_hasSpill = false;
    bool m_semicolons = false;
    CachedFn m_cached;
    bool m_unsupported = false;  // in der laufenden Formel: etwas, das TANGENTA nicht kennt
    QSet<qint64> m_foreign;      // Zellen mit solchen Formeln ohne gespeichertes Ergebnis
    QSet<qint64> m_active;
    QHash<qint64, Val> m_done;
};

} // namespace

QString shiftFormula(const QString& formula, int dRows, int dColumns)
{
    // Bezüge ausserhalb von Anführungszeichen; Spalte/Zeile mit $ bleiben fest
    static const QRegularExpression ref(QStringLiteral("(?<![A-Za-z0-9_!.])(\\$?)([A-Z]{1,3})(\\$?)(\\d+)(?![A-Za-z0-9_(])"));
    QString out;
    bool quoted = false;
    QString chunk;
    auto flush = [&] {
        if (quoted) {
            out += chunk;
        } else {
            QString shifted;
            qsizetype last = 0;
            auto it = ref.globalMatch(chunk);
            while (it.hasNext()) {
                const auto m = it.next();
                shifted += chunk.mid(last, m.capturedStart() - last);
                int row = 0, col = 0;
                parseCellName(m.captured(2) + m.captured(4), &row, &col);
                if (m.captured(1).isEmpty())
                    col += dColumns;
                if (m.captured(3).isEmpty())
                    row += dRows;
                shifted += m.captured(1) + columnName(std::max(0, col)) + m.captured(3) + QString::number(std::max(0, row) + 1);
                last = m.capturedEnd();
            }
            out += shifted + chunk.mid(last);
        }
        chunk.clear();
    };
    for (const QChar ch : formula) {
        if (ch == u'"') {
            if (!quoted) {
                flush();
                quoted = true;
                chunk += ch;
            } else {
                chunk += ch;
                flush();
                quoted = false;
            }
            continue;
        }
        chunk += ch;
    }
    flush();
    return out;
}

namespace {
Value toValue(const Val& v)
{
    Value out;
    if (!v.ok()) {
        out.kind = Value::Kind::Error;
        out.text = v.error;
    } else if (v.empty) {
        out.kind = Value::Kind::Empty;
    } else if (v.text) {
        out.kind = Value::Kind::Text;
        out.text = v.str;
    } else {
        out.kind = Value::Kind::Number;
        out.number = v.number;
        out.time = v.time;
        out.date = v.date;
    }
    return out;
}
} // namespace

struct Calculator::Impl {
    std::function<QString(int, int)> raw;
    CachedFn cached;
    Evaluator e; // hält einen Verweis auf raw: nach raw anlegen
    Impl(std::function<QString(int, int)> r, int rows, int columns, CachedFn c) : raw(std::move(r)), cached(std::move(c)), e(raw, rows, columns)
    {
        e.setCached(cached);
    }
};

Calculator::Calculator(std::function<QString(int, int)> raw, int rows, int columns, CachedFn cached)
    : m_impl(std::make_unique<Impl>(std::move(raw), rows, columns, std::move(cached)))
{
}

Calculator::~Calculator() = default;

Value Calculator::value(int row, int column)
{
    return toValue(m_impl->e.cellValue(row, column));
}

QString Calculator::display(int row, int column)
{
    const QString text = m_impl->raw(row, column);
    if (text.trimmed().isEmpty()) {
        const Val v = m_impl->e.cellValue(row, column); // vielleicht Ergebnis eines SORTIEREN
        return v.empty ? QString() : shown(v);
    }
    if (!text.startsWith(u'=') || text.size() < 2)
        return text;
    return shown(m_impl->e.cellValue(row, column));
}

Value Calculator::formula(const QString& formula)
{
    return toValue(m_impl->e.evaluateText(formula.startsWith(u'=') ? formula.mid(1) : formula));
}

Value evaluateFormula(const std::function<QString(int, int)>& raw, int rows, int columns, const QString& formula, const CachedFn& cached)
{
    Evaluator e(raw, rows, columns);
    e.setCached(cached);
    const QString f = formula.startsWith(u'=') ? formula.mid(1) : formula;
    // als Formel einer gedachten Zelle ausserhalb der Tabelle auswerten
    Value out;
    const auto v = e.evaluateText(f);
    if (!v.ok()) {
        out.kind = Value::Kind::Error;
        out.text = v.error;
    } else if (v.empty) {
        out.kind = Value::Kind::Empty;
    } else if (v.text) {
        out.kind = Value::Kind::Text;
        out.text = v.str;
    } else {
        out.kind = Value::Kind::Number;
        out.number = v.number;
        out.time = v.time;
        out.date = v.date;
    }
    return out;
}

Value evaluate(const std::function<QString(int, int)>& raw, int rows, int columns, int row, int column)
{
    return evaluate(raw, rows, columns, row, column, {});
}

Value evaluate(const std::function<QString(int, int)>& raw, int rows, int columns, int row, int column, const CachedFn& cached)
{
    Evaluator e(raw, rows, columns);
    e.setCached(cached);
    const Val v = e.cellValue(row, column);
    Value out;
    if (!v.ok()) {
        out.kind = Value::Kind::Error;
        out.text = v.error;
    } else if (v.empty) {
        out.kind = Value::Kind::Empty;
    } else if (v.text) {
        out.kind = Value::Kind::Text;
        out.text = v.str;
    } else {
        out.kind = Value::Kind::Number;
        out.number = v.number;
        out.time = v.time;
        out.date = v.date;
    }
    return out;
}

QString display(const std::function<QString(int, int)>& raw, int rows, int columns, int row, int column)
{
    return display(raw, rows, columns, row, column, {});
}

QString display(const std::function<QString(int, int)>& raw, int rows, int columns, int row, int column, const CachedFn& cached)
{
    const QString text = raw(row, column);
    Evaluator e(raw, rows, columns);
    e.setCached(cached);
    if (text.trimmed().isEmpty()) {
        // Ergebnis eines SORTIEREN weiter oben/links?
        const Val v = e.cellValue(row, column);
        return v.empty ? QString() : shown(v);
    }
    if (!text.startsWith(u'=') || text.size() < 2)
        return text;
    return shown(e.cellValue(row, column));
}

} // namespace vek::tablecalc
