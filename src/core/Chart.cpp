#include "Chart.h"

#include <QObject>
#include <QRegularExpression>

#include <algorithm>
#include <array>

namespace vek::chart {

namespace {

constexpr std::array<const char*, kKindCount> kKindIds{"column", "bar", "line", "area", "pie", "donut", "progress"};

bool sameValue(double a, double b)
{
    return (isEmpty(a) && isEmpty(b)) || a == b;
}

// Nachkommastellen, die x braucht (höchstens max)
int decimalsOf(double x, int max)
{
    for (int d = 0; d <= max; ++d) {
        const double scaled = std::abs(x) * std::pow(10.0, d);
        if (std::abs(scaled - std::round(scaled)) < 1e-6 * std::max(1.0, scaled))
            return d;
    }
    return max;
}

QLocale plainLocale(const QLocale& locale, double value)
{
    QLocale l = locale;
    l.setNumberOptions(std::abs(value) >= 10000.0 ? QLocale::DefaultNumberOptions : QLocale::OmitGroupSeparator);
    return l;
}

QString withUnit(const QString& number, const QString& unit, const QLocale& locale)
{
    const QString u = unit.trimmed();
    if (u.isEmpty())
        return number;
    if (unitBefore(u))
        return (u == QLatin1String("$") || u == QStringLiteral("£")) ? u + number : u + QLatin1Char(' ') + number;
    if (u == QLatin1String("%") && locale.language() == QLocale::English)
        return number + u;
    return number + QLatin1Char(' ') + u;
}

// Einheit neben einer Zahl in einer Zelle (leer = keine)
bool isUnit(const QString& textIn)
{
    const QString text = textIn.trimmed();
    if (text.isEmpty())
        return true;
    static const QStringList units{QStringLiteral("%"),   QStringLiteral("‰"),     QStringLiteral("chf"),  QStringLiteral("fr."),
                                   QStringLiteral("sfr."), QStringLiteral("eur"),   QStringLiteral("usd"),  QStringLiteral("gbp"),
                                   QStringLiteral("kg"),  QStringLiteral("g"),     QStringLiteral("t"),    QStringLiteral("km"),
                                   QStringLiteral("m"),   QStringLiteral("cm"),    QStringLiteral("mm"),   QStringLiteral("l"),
                                   QStringLiteral("h"),   QStringLiteral("min"),   QStringLiteral("s"),    QStringLiteral("stk."),
                                   QStringLiteral("std."), QStringLiteral("°"),    QStringLiteral("°c"),   QStringLiteral("pt"),
                                   QStringLiteral("m²"),  QStringLiteral("m2"),    QStringLiteral("kwh"),  QStringLiteral("x")};
    if (units.contains(text.toLower()))
        return true;
    // Währungszeichen ($, €, £ …), auch mehrere
    return std::all_of(text.begin(), text.end(), [](QChar ch) { return ch.category() == QChar::Symbol_Currency || ch.isSpace(); });
}

} // namespace

QString kindId(Kind kind)
{
    return QLatin1String(kKindIds[std::size_t(std::clamp(int(kind), 0, kKindCount - 1))]);
}

Kind kindFromId(const QString& id)
{
    for (int i = 0; i < kKindCount; ++i)
        if (id == QLatin1String(kKindIds[std::size_t(i)]))
            return Kind(i);
    return Kind::Column;
}

QString kindLabel(Kind kind)
{
    // Kommentar «Diagramm»: dieselben Wörter sind auch Formnamen (Kreis = Pie, nicht Circle)
    switch (kind) {
    case Kind::Column: return QObject::tr("Säulen", "Diagramm");
    case Kind::Bar: return QObject::tr("Balken", "Diagramm");
    case Kind::Line: return QObject::tr("Linie", "Diagramm");
    case Kind::Area: return QObject::tr("Fläche", "Diagramm");
    case Kind::Pie: return QObject::tr("Kreis", "Diagramm");
    case Kind::Donut: return QObject::tr("Ring", "Diagramm");
    case Kind::Progress: return QObject::tr("Fortschritt", "Diagramm");
    }
    return {};
}

bool isCartesian(Kind kind)
{
    return kind == Kind::Column || kind == Kind::Bar || kind == Kind::Line || kind == Kind::Area;
}

bool canStack(Kind kind)
{
    return kind == Kind::Column || kind == Kind::Bar || kind == Kind::Area;
}

// --- Daten -----------------------------------------------------------------------------------------------------------

bool operator==(const Series& a, const Series& b)
{
    if (a.name != b.name || a.values.size() != b.values.size())
        return false;
    for (qsizetype i = 0; i < a.values.size(); ++i)
        if (!sameValue(a.values[i], b.values[i]))
            return false;
    return true;
}

bool operator==(const Data& a, const Data& b)
{
    return a.categories == b.categories && a.series == b.series;
}

double Data::value(int s, int c) const
{
    if (s < 0 || s >= series.size() || c < 0 || c >= series[s].values.size())
        return empty();
    return series[s].values[c];
}

void Data::normalize()
{
    if (categories.size() > kMaxCategories)
        categories = categories.mid(0, kMaxCategories);
    if (series.size() > kMaxSeries)
        series = series.mid(0, kMaxSeries);
    for (Series& s : series) {
        if (s.values.size() > categories.size())
            s.values = s.values.mid(0, categories.size());
        while (s.values.size() < categories.size())
            s.values << empty();
    }
}

bool Data::hasValues() const
{
    for (const Series& s : series)
        for (double v : s.values)
            if (!isEmpty(v))
                return true;
    return false;
}

// --- Achsenteilung ---------------------------------------------------------------------------------------------------

double niceNumber(double x, bool round)
{
    if (!(x > 0.0) || !std::isfinite(x))
        return 1.0;
    const double exponent = std::floor(std::log10(x));
    const double power = std::pow(10.0, exponent);
    const double f = x / power;
    double nice = 10.0;
    if (round)
        nice = f < 1.5 ? 1.0 : f < 2.25 ? 2.0 : f < 3.5 ? 2.5 : f < 7.5 ? 5.0 : 10.0;
    else
        nice = f <= 1.0 ? 1.0 : f <= 2.0 ? 2.0 : f <= 2.5 ? 2.5 : f <= 5.0 ? 5.0 : 10.0;
    return nice * power;
}

Ticks niceTicks(double lo, double hi, int target, bool includeZero)
{
    if (!std::isfinite(lo) || !std::isfinite(hi)) {
        lo = 0.0;
        hi = 1.0;
    }
    if (hi < lo)
        std::swap(lo, hi);
    if (includeZero) {
        lo = std::min(lo, 0.0);
        hi = std::max(hi, 0.0);
    }
    if (hi - lo < 1e-12) {
        const double span = std::abs(lo) > 1e-12 ? std::abs(lo) * 0.5 : 1.0;
        if (includeZero && lo >= 0.0)
            hi = lo + span;
        else if (includeZero)
            lo = hi - span;
        else {
            lo -= span;
            hi += span;
        }
    }
    target = std::max(2, target);
    const double range = niceNumber(hi - lo, false);
    const double step = niceNumber(range / double(target - 1), true);
    Ticks t;
    t.step = step;
    t.min = std::floor(lo / step + 1e-9) * step;
    t.max = std::ceil(hi / step - 1e-9) * step;
    if (t.max - t.min < step * 0.5)
        t.max = t.min + step;
    t.decimals = decimalsOf(step, 6);
    const int count = int(std::lround((t.max - t.min) / step));
    for (int i = 0; i <= count; ++i) {
        double v = t.min + i * step;
        v = std::round(v / step) * step;
        if (std::abs(v) < step * 1e-9)
            v = 0.0; // kein «-0»
        t.values << v;
    }
    return t;
}

// --- Stapel ----------------------------------------------------------------------------------------------------------

QList<double> stackTotals(const Data& data, bool positive)
{
    QList<double> totals(data.categoryCount(), 0.0);
    for (const Series& s : data.series)
        for (int c = 0; c < data.categoryCount() && c < s.values.size(); ++c) {
            const double v = s.values[c];
            if (!isEmpty(v) && (positive ? v > 0.0 : v < 0.0))
                totals[c] += v;
        }
    return totals;
}

QList<QList<std::pair<double, double>>> stackRanges(const Data& data)
{
    QList<QList<std::pair<double, double>>> out(data.seriesCount());
    QList<double> up(data.categoryCount(), 0.0), down(data.categoryCount(), 0.0);
    for (int s = 0; s < data.seriesCount(); ++s) {
        out[s].resize(data.categoryCount());
        for (int c = 0; c < data.categoryCount(); ++c) {
            const double v = data.value(s, c);
            if (isEmpty(v) || v == 0.0) {
                out[s][c] = {up[c], up[c]};
            } else if (v > 0.0) {
                out[s][c] = {up[c], up[c] + v};
                up[c] += v;
            } else {
                out[s][c] = {down[c], down[c] + v};
                down[c] += v;
            }
        }
    }
    return out;
}

std::pair<double, double> valueRange(const Data& data, bool stacked)
{
    double lo = 0.0, hi = 0.0;
    bool any = false;
    if (stacked) {
        for (double v : stackTotals(data, true))
            hi = std::max(hi, v);
        for (double v : stackTotals(data, false))
            lo = std::min(lo, v);
        return {lo, hi};
    }
    for (const Series& s : data.series)
        for (int c = 0; c < data.categoryCount() && c < s.values.size(); ++c) {
            const double v = s.values[c];
            if (isEmpty(v))
                continue;
            lo = any ? std::min(lo, v) : v;
            hi = any ? std::max(hi, v) : v;
            any = true;
        }
    return {lo, hi};
}

// --- Zahlen ----------------------------------------------------------------------------------------------------------

bool unitBefore(const QString& unit)
{
    static const QStringList before{QStringLiteral("CHF"), QStringLiteral("Fr."), QStringLiteral("SFr."), QStringLiteral("USD"),
                                    QStringLiteral("GBP"), QStringLiteral("$"), QStringLiteral("£")};
    return before.contains(unit.trimmed());
}

QString formatNumber(double value, const QLocale& locale, int decimals, const QString& unit)
{
    if (isEmpty(value) || !std::isfinite(value))
        return {};
    const int d = decimals >= 0 ? std::min(decimals, 6) : decimalsOf(value, 2);
    QString text = plainLocale(locale, value).toString(value, 'f', d);
    // «-0» nach dem Runden vermeiden
    if (std::abs(value) * std::pow(10.0, d) < 0.5)
        text = plainLocale(locale, 0.0).toString(0.0, 'f', d);
    return withUnit(text, unit, locale);
}

QString formatCompact(double value, const QLocale& locale, const QString& unit)
{
    const double a = std::abs(value);
    double scaled = value;
    QString suffix;
    if (a >= 1e9) {
        scaled = value / 1e9;
        suffix = QObject::tr("Mrd.", "Milliarden, Achsenbeschriftung");
    } else if (a >= 1e6) {
        scaled = value / 1e6;
        suffix = QObject::tr("Mio.", "Millionen, Achsenbeschriftung");
    } else if (a >= 1e4) {
        scaled = value / 1e3;
        suffix = QObject::tr("Tsd.", "Tausend, Achsenbeschriftung");
    }
    if (suffix.isEmpty())
        return formatNumber(value, locale, -1, unit);
    const QString number = plainLocale(locale, 0.0).toString(scaled, 'f', decimalsOf(scaled, 1)) + QLatin1Char(' ') + suffix;
    return withUnit(number, unit, locale);
}

std::optional<double> parseNumber(const QString& textIn, const QLocale& locale)
{
    QString text = textIn.trimmed();
    if (text.isEmpty())
        return std::nullopt;
    text.replace(QChar(0x2212), QLatin1Char('-')); // Minuszeichen
    // Wissenschaftliche Schreibweise aus CSV (1.5E+3)
    static const QRegularExpression scientific(QStringLiteral("^[-+]?\\d*[.,]?\\d+[eE][-+]?\\d+$"));
    if (scientific.match(text).hasMatch()) {
        bool ok = false;
        const double v = QString(text).replace(QLatin1Char(','), QLatin1Char('.')).toDouble(&ok);
        return ok ? std::optional<double>(v) : std::nullopt;
    }
    bool negative = false;
    if (text.startsWith(QLatin1Char('(')) && text.endsWith(QLatin1Char(')'))) {
        negative = true; // Buchhaltung: (12,50)
        text = text.mid(1, text.size() - 2).trimmed();
    }
    // Einheit davor oder dahinter (CHF 12, 12 %, 12 kg), dazwischen nur die Zahl: «Q1» oder «Jan 2025» sind keine Zahlen
    qsizetype first = -1, last = -1;
    for (qsizetype i = 0; i < text.size(); ++i)
        if (text[i].isDigit()) {
            if (first < 0)
                first = i;
            last = i;
        }
    if (first < 0)
        return std::nullopt;
    while (first > 0 && (text[first - 1] == QLatin1Char('-') || text[first - 1] == QLatin1Char('+') || text[first - 1] == QLatin1Char('.')
                         || text[first - 1] == QLatin1Char(',')))
        --first;
    if (!isUnit(text.left(first)) || !isUnit(text.mid(last + 1)))
        return std::nullopt;
    QString kept;
    for (const QChar ch : text.mid(first, last - first + 1)) {
        if (ch.isDigit() || ch == QLatin1Char('.') || ch == QLatin1Char(',') || ch == QLatin1Char('-') || ch == QLatin1Char('+'))
            kept += ch;
        else if (ch.isSpace() || ch == QLatin1Char('\'') || ch == QChar(0x2019) || ch == QChar(0x02BC) || ch == QChar(0x00A0) || ch == QChar(0x202F))
            continue; // Tausender-Apostroph, Leerzeichen
        else
            return std::nullopt;
    }
    if (kept.startsWith(QLatin1Char('-'))) {
        negative = !negative;
        kept.remove(0, 1);
    } else if (kept.startsWith(QLatin1Char('+'))) {
        kept.remove(0, 1);
    }
    if (kept.isEmpty() || kept.contains(QLatin1Char('-')) || kept.contains(QLatin1Char('+')))
        return std::nullopt;
    bool digit = false;
    for (const QChar ch : std::as_const(kept))
        digit = digit || ch.isDigit();
    if (!digit)
        return std::nullopt;
    const qsizetype dots = kept.count(QLatin1Char('.')), commas = kept.count(QLatin1Char(','));
    QChar decimal;
    if (dots > 0 && commas > 0) {
        decimal = kept.lastIndexOf(QLatin1Char('.')) > kept.lastIndexOf(QLatin1Char(',')) ? QLatin1Char('.') : QLatin1Char(',');
        if (kept.count(decimal) > 1)
            return std::nullopt;
    } else if (dots + commas == 1) {
        const QChar sep = dots ? QLatin1Char('.') : QLatin1Char(',');
        const qsizetype at = kept.indexOf(sep);
        const qsizetype after = kept.size() - at - 1;
        const QString localeDecimal = locale.decimalPoint();
        // «1.234» im Deutschen bzw. «1,234» im Englischen: Tausendertrenner
        const bool grouping = after == 3 && at >= 1 && at <= 3 && localeDecimal != QString(sep);
        if (!grouping)
            decimal = sep;
    }
    QString plain;
    for (const QChar ch : std::as_const(kept)) {
        if (ch.isDigit())
            plain += ch;
        else if (ch == decimal)
            plain += QLatin1Char('.');
        // sonst Tausendertrenner: weglassen
    }
    bool ok = false;
    const double v = plain.toDouble(&ok);
    if (!ok)
        return std::nullopt;
    return negative ? -v : v;
}

// --- Kreis -----------------------------------------------------------------------------------------------------------

QList<std::pair<double, double>> pieAngles(const QList<double>& values, double startAngle)
{
    double total = 0.0;
    for (double v : values)
        if (!isEmpty(v) && v > 0.0)
            total += v;
    QList<std::pair<double, double>> out;
    double angle = startAngle;
    for (double v : values) {
        const double sweep = total > 0.0 && !isEmpty(v) && v > 0.0 ? 360.0 * v / total : 0.0;
        out << std::pair{angle, sweep};
        angle += sweep;
    }
    return out;
}

QList<std::pair<double, double>> pieAngles(const QList<double>& values, double startAngle, double sweep)
{
    QList<std::pair<double, double>> out = pieAngles(values, 0.0);
    const double k = std::clamp(sweep, 1.0, 360.0) / 360.0;
    for (auto& [a, s] : out) {
        a = startAngle + a * k;
        s *= k;
    }
    return out;
}

QRectF arcBounds(double start, double sweep, double inner)
{
    sweep = std::clamp(sweep, 0.0, 360.0);
    inner = std::clamp(inner, 0.0, 1.0);
    auto at = [](double r, double degrees) {
        const double a = degrees * M_PI / 180.0;
        return QPointF(r * std::sin(a), -r * std::cos(a));
    };
    double left = 0.0, right = 0.0, top = 0.0, bottom = 0.0;
    bool first = true;
    auto take = [&](const QPointF& p) {
        if (first) {
            left = right = p.x();
            top = bottom = p.y();
            first = false;
            return;
        }
        left = std::min(left, p.x());
        right = std::max(right, p.x());
        top = std::min(top, p.y());
        bottom = std::max(bottom, p.y());
    };
    const int steps = std::max(2, int(std::ceil(sweep)));
    for (int i = 0; i <= steps; ++i) {
        const double a = start + sweep * i / steps;
        take(at(1.0, a));
        take(at(inner, a));
    }
    if (inner <= 0.0)
        take(QPointF(0.0, 0.0));
    return QRectF(QPointF(left, top), QPointF(right, bottom));
}

QList<double> pieShares(const QList<double>& values)
{
    double total = 0.0;
    for (double v : values)
        if (!isEmpty(v) && v > 0.0)
            total += v;
    QList<double> out;
    for (double v : values)
        out << (total > 0.0 && !isEmpty(v) && v > 0.0 ? v / total * 100.0 : 0.0);
    return out;
}

Data percentData(const Data& data)
{
    Data out = data;
    for (int c = 0; c < data.categoryCount(); ++c) {
        double total = 0.0;
        for (int s = 0; s < data.seriesCount(); ++s)
            if (const double v = data.value(s, c); !isEmpty(v))
                total += std::abs(v);
        for (int s = 0; s < out.seriesCount(); ++s) {
            if (c >= out.series[s].values.size())
                continue;
            const double v = out.series[s].values[c];
            if (!isEmpty(v))
                out.series[s].values[c] = total > 0.0 ? v / total * 100.0 : 0.0;
        }
    }
    return out;
}

// --- Linien ----------------------------------------------------------------------------------------------------------

QPainterPath smoothPath(const QList<QPointF>& p)
{
    QPainterPath path;
    const qsizetype n = p.size();
    if (n == 0)
        return path;
    path.moveTo(p[0]);
    if (n == 2)
        path.lineTo(p[1]);
    if (n <= 2)
        return path;
    QList<double> slope(n - 1), tangent(n);
    for (qsizetype i = 0; i + 1 < n; ++i) {
        const double dx = p[i + 1].x() - p[i].x();
        slope[i] = std::abs(dx) < 1e-12 ? 0.0 : (p[i + 1].y() - p[i].y()) / dx;
    }
    tangent[0] = slope[0];
    tangent[n - 1] = slope[n - 2];
    for (qsizetype i = 1; i + 1 < n; ++i)
        tangent[i] = slope[i - 1] * slope[i] > 0.0 ? (slope[i - 1] + slope[i]) / 2.0 : 0.0;
    for (qsizetype i = 0; i + 1 < n; ++i) {
        if (std::abs(slope[i]) < 1e-12) {
            tangent[i] = tangent[i + 1] = 0.0;
            continue;
        }
        const double a = tangent[i] / slope[i], b = tangent[i + 1] / slope[i];
        const double s = a * a + b * b;
        if (s > 9.0) {
            const double tau = 3.0 / std::sqrt(s);
            tangent[i] = tau * a * slope[i];
            tangent[i + 1] = tau * b * slope[i];
        }
    }
    for (qsizetype i = 0; i + 1 < n; ++i) {
        const double dx = (p[i + 1].x() - p[i].x()) / 3.0;
        path.cubicTo(QPointF(p[i].x() + dx, p[i].y() + tangent[i] * dx), QPointF(p[i + 1].x() - dx, p[i + 1].y() - tangent[i + 1] * dx), p[i + 1]);
    }
    return path;
}

// --- Tabellen --------------------------------------------------------------------------------------------------------

Data fromRows(const QList<QStringList>& rowsIn, const QLocale& locale)
{
    // Leere Zeilen und Spalten am Ende weg
    QList<QStringList> rows = rowsIn;
    auto blank = [](const QStringList& r) {
        return std::all_of(r.begin(), r.end(), [](const QString& s) { return s.trimmed().isEmpty(); });
    };
    while (!rows.isEmpty() && blank(rows.last()))
        rows.removeLast();
    int columns = 0;
    for (const QStringList& r : std::as_const(rows))
        for (int c = int(r.size()) - 1; c >= 0; --c)
            if (!r[c].trimmed().isEmpty()) {
                columns = std::max(columns, c + 1);
                break;
            }
    Data d;
    if (rows.isEmpty() || columns == 0)
        return d;
    auto cell = [&rows](int r, int c) { return c < rows[r].size() ? rows[r][c].trimmed() : QString(); };
    auto numeric = [&](int r, int c) { return parseNumber(cell(r, c), locale).has_value(); };
    // Jahreszahl wie «2026»: ganze Zahl von 1800 bis 2200, ohne Tausender- oder Dezimalzeichen
    auto year = [&](int r, int c) {
        const QString s = cell(r, c);
        const std::optional<double> v = parseNumber(s, locale);
        return v && *v == std::floor(*v) && *v >= 1800.0 && *v <= 2200.0 && !s.contains(QLatin1Char('.')) && !s.contains(QLatin1Char(','));
    };
    // Kopfspalte: Text (keine Zahl) in der ersten Spalte unterhalb der ersten Zeile, oder dort nur Jahreszahlen unter
    // einer Ecke ohne Zahl («Jahr» oder leer), wie aus Calc kopiert: «Jahr | Mitglieder», «2020 | 112», …
    bool labelColumn = false;
    if (columns > 1) {
        for (int r = rows.size() > 1 ? 1 : 0; r < rows.size() && !labelColumn; ++r)
            labelColumn = !cell(r, 0).isEmpty() && !numeric(r, 0);
        if (!labelColumn && rows.size() > 2 && !numeric(0, 0)) {
            int years = 0;
            bool onlyYears = true;
            for (int r = 1; r < rows.size() && onlyYears; ++r) {
                if (cell(r, 0).isEmpty())
                    continue;
                onlyYears = year(r, 0);
                ++years;
            }
            labelColumn = onlyYears && years >= 2;
        }
    }
    const int firstSeries = labelColumn ? 1 : 0;
    // Kopfzeile: keine Zahl in den Wertespalten der ersten Zeile, oder (bei einer Kopfspalte) die Ecke ist leer wie in
    // Excel, oder dort stehen nur Jahreszahlen («2025», «2026»)
    bool header = false;
    if (rows.size() > 1) {
        bool text = true, years = true, any = false;
        for (int c = firstSeries; c < columns; ++c) {
            if (cell(0, c).isEmpty())
                continue;
            any = true;
            text = text && !numeric(0, c);
            years = years && year(0, c);
        }
        header = text || (labelColumn && any && (cell(0, 0).isEmpty() || years));
    }
    const int firstRow = header ? 1 : 0;
    for (int r = firstRow; r < rows.size() && d.categories.size() < kMaxCategories; ++r)
        d.categories << (labelColumn ? cell(r, 0) : QString::number(r - firstRow + 1));
    for (int c = firstSeries; c < columns && d.series.size() < kMaxSeries; ++c) {
        Series s;
        s.name = header ? cell(0, c) : QString();
        bool any = !s.name.isEmpty();
        for (int r = firstRow; r < firstRow + d.categories.size(); ++r) {
            const std::optional<double> v = parseNumber(cell(r, c), locale);
            s.values << v.value_or(empty());
            any = any || v.has_value();
        }
        if (!any)
            continue; // ganz leere Spalte
        if (s.name.isEmpty())
            s.name = QObject::tr("Reihe %1").arg(d.series.size() + 1);
        d.series << s;
    }
    d.normalize();
    return d;
}

QList<QStringList> toRows(const Data& data, const QLocale& locale)
{
    QList<QStringList> rows;
    QStringList head{QString()};
    for (const Series& s : data.series)
        head << s.name;
    rows << head;
    QLocale plain = locale;
    plain.setNumberOptions(QLocale::OmitGroupSeparator);
    for (int c = 0; c < data.categoryCount(); ++c) {
        QStringList row{data.categories[c]};
        for (int s = 0; s < data.seriesCount(); ++s) {
            const double v = data.value(s, c);
            row << (isEmpty(v) ? QString() : plain.toString(v, 'f', QLocale::FloatingPointShortest));
        }
        rows << row;
    }
    return rows;
}

Data sampleData(Kind kind)
{
    Data d;
    switch (kind) {
    case Kind::Pie:
    case Kind::Donut:
        d.categories = {QObject::tr("Online"), QObject::tr("Laden"), QObject::tr("Telefon"), QObject::tr("Andere")};
        d.series << Series{QObject::tr("Anteil"), {42, 28, 18, 12}};
        break;
    case Kind::Progress:
        d.categories = {QObject::tr("Ziel erreicht")};
        d.series << Series{QObject::tr("Fortschritt"), {72}};
        break;
    case Kind::Line:
    case Kind::Area:
        d.categories = {QObject::tr("Jan"), QObject::tr("Feb"), QObject::tr("Mär"), QObject::tr("Apr"), QObject::tr("Mai"), QObject::tr("Jun")};
        d.series << Series{QObject::tr("2025"), {8, 11, 10, 14, 13, 17}} << Series{QObject::tr("2026"), {10, 13, 15, 16, 19, 23}};
        break;
    default:
        d.categories = {QObject::tr("Q1"), QObject::tr("Q2"), QObject::tr("Q3"), QObject::tr("Q4")};
        d.series << Series{QObject::tr("2025"), {12, 16, 14, 19}} << Series{QObject::tr("2026"), {14, 19, 18, 24}};
        break;
    }
    return d;
}

// --- Farben ----------------------------------------------------------------------------------------------------------

QList<Scheme> schemes()
{
    auto hex = [](std::initializer_list<const char*> list) {
        QList<Color> out;
        for (const char* h : list)
            out << Color::fromHex(QLatin1String(h)).value_or(Color());
        return out;
    };
    return {
        // Geprüfte Reihenfolge: benachbarte Farben auch bei Farbfehlsichtigkeit unterscheidbar
        {QStringLiteral("standard"), QObject::tr("Standard"),
         hex({"#257de0", "#f47230", "#00b894", "#f2a600", "#ee7fac", "#008a17", "#6a4ce2", "#ec4647"})},
        {QStringLiteral("blue"), QObject::tr("Blautöne"), hex({"#0e3d7e", "#1b64be", "#338ced", "#84b9f3", "#b6d5f8", "#0f4a96"})},
        {QStringLiteral("warm"), QObject::tr("Warm"), hex({"#b3261e", "#e4572e", "#f47230", "#f2a600", "#f6c95d", "#8c1d18"})},
        {QStringLiteral("green"), QObject::tr("Grüntöne"), hex({"#0b5d1e", "#008a17", "#3fae49", "#8bc34a", "#c5e1a5", "#06401a"})},
        {QStringLiteral("gray"), QObject::tr("Graustufen"), hex({"#262626", "#555555", "#808080", "#a6a6a6", "#cccccc", "#404040"})},
    };
}

QList<Color> defaultColors()
{
    return schemes().first().colors;
}

Color mix(const Color& a, const Color& b, double t)
{
    t = std::clamp(t, 0.0, 1.0);
    auto ch = [t](int x, int y) { return std::uint8_t(std::clamp(int(std::lround(x + (y - x) * t)), 0, 255)); };
    return Color(ch(a.r, b.r), ch(a.g, b.g), ch(a.b, b.b), a.a);
}

double luminance(const Color& c)
{
    auto lin = [](int v) {
        const double s = v / 255.0;
        return s <= 0.03928 ? s / 12.92 : std::pow((s + 0.055) / 1.055, 2.4);
    };
    return 0.2126 * lin(c.r) + 0.7152 * lin(c.g) + 0.0722 * lin(c.b);
}

QList<Color> seriesColorsFrom(const QList<Color>& source, bool foreign, int wanted)
{
    QList<Color> unique;
    for (Color c : source) {
        c.a = 255;
        if (!unique.contains(c))
            unique << c;
    }
    QList<Color> colored, plain;
    for (const Color& c : std::as_const(unique)) {
        if (luminance(c) > 0.82)
            continue; // fast Weiss: auf hellem Papier unsichtbar
        const QColor q = c.toQColor();
        (q.hsvSaturationF() < 0.15 ? plain : colored) << c;
    }
    QList<Color> out = colored;
    if (out.size() < 2)
        out += plain; // nur Graue: dann eben diese
    if (out.size() >= wanted)
        return out;
    if (foreign) {
        for (const Color& c : defaultColors()) {
            if (out.size() >= wanted)
                break;
            const bool close = std::any_of(out.begin(), out.end(), [&c](const Color& o) {
                return std::abs(o.r - c.r) + std::abs(o.g - c.g) + std::abs(o.b - c.b) < 60;
            });
            if (!close)
                out << c;
        }
        return out;
    }
    // Nur Hausfarben erlaubt: hellere Stufen derselben Farben (erlaubt sind sie trotzdem nicht immer, aber besser als
    // gleiche Farben für verschiedene Reihen)
    if (out.isEmpty())
        return unique;
    const QList<Color> base = out;
    for (double t : {0.45, 0.7})
        for (const Color& c : base) {
            if (out.size() >= wanted)
                return out;
            out << mix(c, Color(255, 255, 255), t);
        }
    return out;
}

} // namespace vek::chart
