#include "TableObject.h"

#include <QFont>
#include <QFontMetricsF>
#include <QGlyphRun>
#include <QRawFont>

#include "TableFormula.h"

#include <QJsonArray>
#include <QObject>
#include <QPolygonF>

#include <cmath>
#include <numeric>

namespace vek {

namespace {

QList<double> even(double total, int n)
{
    return QList<double>(std::max(1, n), total / std::max(1, n));
}

double sum(const QList<double>& v)
{
    return std::accumulate(v.begin(), v.end(), 0.0);
}

} // namespace

TableObject::TableObject(const QSizeF& size, int rows, int columns)
    : m_colWidths(even(size.width(), columns)), m_rowHeights(even(size.height(), rows)),
      m_cells(std::max(1, rows) * std::max(1, columns))
{
    Style s;
    s.fill = Fill::none();
    s.stroke = Color(0, 0, 0);
    s.strokeWidth = 0.2;
    setStyle(s);
}

QSizeF TableObject::size() const
{
    double h = 0, w = 0;
    for (int r = 0; r < rows(); ++r)
        h += shownHeight(r);
    for (int c = 0; c < columns(); ++c)
        w += shownWidth(c);
    return QSizeF(w, h);
}

bool TableObject::rowVisible(int row) const
{
    if (m_viewCount <= 0 || row < m_headRows)
        return true;
    return row >= m_viewFirst && row < m_viewFirst + m_viewCount;
}

bool TableObject::columnVisible(int column) const
{
    if (m_viewColCount <= 0 || column < m_headCols)
        return true;
    return column >= m_viewFirstCol && column < m_viewFirstCol + m_viewColCount;
}

double TableObject::headerHeight() const
{
    double h = 0;
    for (int r = 0; r < std::min(m_headRows, rows()); ++r)
        h += m_rowHeights.value(r);
    return m_viewCount > 0 ? h : 0.0;
}

double TableObject::headerWidth() const
{
    double w = 0;
    for (int c = 0; c < std::min(m_headCols, columns()); ++c)
        w += m_colWidths.value(c);
    return m_viewColCount > 0 ? w : 0.0;
}

namespace {
// Fenster first..first+count-1 hinter den festen Köpfen; alles sichtbar -> 0
void clampView(int total, int head, int& first, int& count)
{
    head = std::clamp(head, 0, std::max(0, total - 1));
    count = std::max(0, count);
    if (count > 0)
        count = std::min(count, total - head);
    if (count <= 0 || (count >= total - head)) {
        first = 0;
        count = 0; // alles sichtbar: kein Ausschnitt
        return;
    }
    first = std::clamp(first, head, std::max(head, total - count));
}
} // namespace

TableObject::Window TableObject::window() const
{
    return {m_viewFirst, m_viewCount, m_headRows, m_viewFirstCol, m_viewColCount, m_headCols};
}

void TableObject::setWindow(const Window& w)
{
    setRowView(w.firstRow, w.rowCount, w.headRows);
    setColumnView(w.firstCol, w.colCount, w.headCols);
}

std::unique_ptr<tablecalc::Calculator> TableObject::calculator() const
{
    return std::make_unique<tablecalc::Calculator>(rawFn(), rows(), columns(), cachedFn());
}

TableObject::Window TableObject::normalized(Window w, int rows, int columns)
{
    w.headRows = std::clamp(w.headRows, 0, std::max(0, rows - 1));
    w.headCols = std::clamp(w.headCols, 0, std::max(0, columns - 1));
    clampView(rows, w.headRows, w.firstRow, w.rowCount);
    clampView(columns, w.headCols, w.firstCol, w.colCount);
    return w;
}

void TableObject::setViewport(int first, int count, bool header)
{
    setRowView(first, count, header ? std::max(1, m_headRows) : 0);
}

void TableObject::setRowView(int first, int count, int headerRows)
{
    m_headRows = std::clamp(headerRows, 0, std::max(0, rows() - 1));
    clampView(rows(), m_headRows, first, count);
    m_viewFirst = first;
    m_viewCount = count;
    invalidate();
}

void TableObject::setColumnView(int first, int count, int headerColumns)
{
    m_headCols = std::clamp(headerColumns, 0, std::max(0, columns() - 1));
    clampView(columns(), m_headCols, first, count);
    m_viewFirstCol = first;
    m_viewColCount = count;
    invalidate();
}

void TableObject::setColumnWidth(int column, double width)
{
    if (column < 0 || column >= columns())
        return;
    m_colWidths[column] = std::max(1.0, width);
    invalidate();
}

void TableObject::setRowHeight(int row, double height)
{
    if (row < 0 || row >= rows())
        return;
    m_rowHeights[row] = std::max(1.0, height);
    invalidate();
}

void TableObject::setCellFormat(int row, int column, bool bold, int align, int valign)
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return;
    const auto [r, c] = anchorOf(row, column);
    Cell& cell = m_cells[index(r, c)];
    cell.bold = bold;
    cell.align = std::clamp(align, 0, 3);
    cell.valign = std::clamp(valign, 0, 2);
    invalidate();
}

void TableObject::setCellNumberFormat(int row, int column, const QString& format)
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return;
    const auto [r, c] = anchorOf(row, column);
    m_cells[index(r, c)].numberFormat = format;
    invalidate();
}

bool TableObject::isNumericCell(int row, int column) const
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return false;
    const QString text = m_cells[index(row, column)].text;
    if (m_cells[index(row, column)].numberFormat == QLatin1String("x"))
        return false;
    if (!text.startsWith(u'='))
        return tablecalc::looksNumeric(text);
    return cellValue(row, column).kind == tablecalc::Value::Kind::Number;
}

void TableObject::setCellRotation(int row, int column, int degrees)
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return;
    const auto [r, c] = anchorOf(row, column);
    m_cells[index(r, c)].rotate = degrees == 90 ? 90 : 0;
    invalidate();
}

void TableObject::setCellBorder(int row, int column, int side, int code)
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns() || side < 0 || side > 3)
        return;
    const auto [r, c] = anchorOf(row, column);
    m_cells[index(r, c)].borders[std::size_t(side)] = validBorder(code);
    invalidate();
}

std::optional<Color> TableObject::borderColor(int code)
{
    if (!(code & 0x10))
        return std::nullopt;
    const quint32 v = quint32(code);
    return Color(std::uint8_t(v >> 24), std::uint8_t(v >> 16), std::uint8_t(v >> 8), 255);
}

int TableObject::borderCode(int style, const std::optional<Color>& color)
{
    // Schwarz ist die Vorgabe: ohne Farbe speichern
    if (!color || style <= 1 || (color->r == 0 && color->g == 0 && color->b == 0))
        return style;
    return int((quint32(color->r) << 24) | (quint32(color->g) << 16) | (quint32(color->b) << 8) | 0x10u | quint32(style));
}

int TableObject::validBorder(int code)
{
    const int style = borderStyle(code);
    if (style > 5)
        return 0;
    return (code & 0x10) ? code : style;
}

int TableObject::borderRank(int code)
{
    switch (borderStyle(code)) {
    case 0: return 0;
    case 1: return 1;
    case 5: return 2;
    case 2: return 3;
    case 3: return 4;
    case 4: return 5;
    default: return 0;
    }
}

double TableObject::borderWidth(int code)
{
    switch (borderStyle(code)) {
    case 5:
        return 0.25 * 25.4 / 72.0;
    case 2:
        return 0.75 * 25.4 / 72.0;
    case 3:
        return 1.5 * 25.4 / 72.0;
    case 4:
        return 2.5 * 25.4 / 72.0;
    default:
        return 0.0;
    }
}

QHash<int, QPainterPath> TableObject::borderPaths() const
{
    // Einzelstrecken des Rasters; verbundene Zellen haben keine Linien im Innern, ausgeblendete Zeilen keine
    QHash<int, QPainterPath> out;
    QList<int> shownCols;
    QList<double> xs{0.0};
    for (int c = 0; c < columns(); ++c)
        if (columnVisible(c)) {
            shownCols << c;
            xs << xs.last() + m_colWidths[c];
        }
    QList<int> shown;
    QList<double> ys{0.0};
    for (int r = 0; r < rows(); ++r)
        if (rowVisible(r)) {
            shown << r;
            ys << ys.last() + m_rowHeights[r];
        }
    auto resolve = [](int a, int b) { return (a == 0 && b == 0) ? 0 : borderRank(a) >= borderRank(b) ? a : b; };
    // verbundene Zellen: Rahmen der Zelle oben links und der eigene (Excel speichert ihn je Randzelle)
    auto code = [this, resolve](int r, int c, int side) {
        const auto [ar, ac] = anchorOf(r, c);
        const int anchor = m_cells[index(ar, ac)].borders[std::size_t(side)];
        if (ar == r && ac == c)
            return anchor;
        return resolve(anchor, m_cells[index(r, c)].borders[std::size_t(side)]);
    };
    // Tabellenstil: welche Gitterlinien (Code 0) bleiben; eigene Rahmen der Zellen bleiben immer
    const bool styled = m_look.active() && m_look.lines != Lines::All;
    const bool rounded = m_look.active() && m_look.radius > 0.0;
    auto keepGrid = [&](bool vertical, bool outer, int above, int below) {
        if (rounded && outer)
            return false; // der gerundete Umriss kommt unten als Ganzes
        if (!styled)
            return true;
        switch (m_look.lines) {
        case Lines::Rows: return !vertical && !outer;
        case Lines::FrameRows: return outer || !vertical;
        case Lines::Header: {
            if (vertical || outer || above < 0 || below < 0)
                return false;
            const RowRole a = rowRole(above), b = rowRole(below);
            const bool headA = a == RowRole::Title || a == RowRole::Header, headB = b == RowRole::Title || b == RowRole::Header;
            return (headA && !headB) || (b == RowRole::Total && a != RowRole::Total);
        }
        case Lines::None: return false;
        case Lines::All: return true;
        }
        return true;
    };
    auto add = [&out, &keepGrid](int c, const QPointF& p1, const QPointF& p2, bool vertical, bool outer, int above = -1, int below = -1) {
        if (borderStyle(c) == 1)
            return; // keine Linie
        if (c == 0 && !keepGrid(vertical, outer, above, below))
            return;
        QPainterPath& path = out[c];
        path.moveTo(p1);
        path.lineTo(p2);
    };
    for (int i = 0; i < shown.size(); ++i) {
        const int r = shown[i];
        const double y0 = ys[i], y1 = ys[i + 1];
        for (int j = 0; j < shownCols.size(); ++j) {
            const int c = shownCols[j];
            const double x0 = xs[j], x1 = xs[j + 1];
            // links
            if (j == 0)
                add(code(r, c, 3), QPointF(x0, y0), QPointF(x0, y1), true, true);
            else if (anchorOf(r, shownCols[j - 1]) != anchorOf(r, c))
                add(resolve(code(r, shownCols[j - 1], 1), code(r, c, 3)), QPointF(x0, y0), QPointF(x0, y1), true, false);
            if (j == shownCols.size() - 1)
                add(code(r, c, 1), QPointF(x1, y0), QPointF(x1, y1), true, true);
            // oben
            if (i == 0)
                add(code(r, c, 0), QPointF(x0, y0), QPointF(x1, y0), false, true);
            else if (anchorOf(shown[i - 1], c) != anchorOf(r, c))
                add(resolve(code(shown[i - 1], c, 2), code(r, c, 0)), QPointF(x0, y0), QPointF(x1, y0), false, false, shown[i - 1], r);
            if (i == shown.size() - 1)
                add(code(r, c, 2), QPointF(x0, y1), QPointF(x1, y1), false, true);
        }
    }
    // Gerundete Ecken: der Umriss als Ganzes, wenn die Linienart einen Rahmen hat
    if (rounded && (m_look.lines == Lines::All || m_look.lines == Lines::FrameRows))
        out[0].addPath(outline());
    return out;
}

void TableObject::copyContentFrom(const TableObject& o)
{
    m_colWidths = o.m_colWidths;
    m_rowHeights = o.m_rowHeights;
    m_cells = o.m_cells;
    m_format = o.m_format;
    m_link = o.m_link;
    m_linkSheet = o.m_linkSheet;
    m_rules = o.m_rules;
    m_margin = o.m_margin;
    m_viewFirst = o.m_viewFirst;
    m_viewCount = o.m_viewCount;
    m_headRows = o.m_headRows;
    m_viewFirstCol = o.m_viewFirstCol;
    m_viewColCount = o.m_viewColCount;
    m_headCols = o.m_headCols;
    m_look = o.m_look;
    spansChanged();
}

void TableObject::mergeEditsFrom(const TableObject& base, const TableObject& edited)
{
    const int rowCount = std::min({rows(), base.rows(), edited.rows()});
    const int colCount = std::min({columns(), base.columns(), edited.columns()});
    for (int r = 0; r < rowCount; ++r)
        for (int c = 0; c < colCount; ++c) {
            const Cell& e = edited.m_cells[edited.index(r, c)];
            if (e == base.m_cells[base.index(r, c)])
                continue;
            Cell& mine = m_cells[index(r, c)];
            const int rowSpan = mine.rowSpan, colSpan = mine.colSpan;
            mine = e;
            mine.rowSpan = rowSpan;
            mine.colSpan = colSpan;
        }
    for (int c = 0; c < colCount && c < m_colWidths.size(); ++c)
        if (edited.m_colWidths.value(c) != base.m_colWidths.value(c))
            m_colWidths[c] = edited.m_colWidths.value(c);
    for (int r = 0; r < rowCount && r < m_rowHeights.size(); ++r)
        if (edited.m_rowHeights.value(r) != base.m_rowHeights.value(r))
            m_rowHeights[r] = edited.m_rowHeights.value(r);
    if (!(edited.window() == base.window()))
        setWindow(edited.window());
    spansChanged();
}

bool TableObject::sameContent(const TableObject& o) const
{
    return m_colWidths == o.m_colWidths && m_rowHeights == o.m_rowHeights && m_cells == o.m_cells && m_link == o.m_link && m_linkSheet == o.m_linkSheet && m_rules == o.m_rules && m_margin == o.m_margin
           && m_viewFirst == o.m_viewFirst && m_viewCount == o.m_viewCount && m_headRows == o.m_headRows && m_viewFirstCol == o.m_viewFirstCol
           && m_viewColCount == o.m_viewColCount && m_headCols == o.m_headCols && m_look == o.m_look
           && m_format.family == o.m_format.family && m_format.sizePt == o.m_format.sizePt;
}

QPainterPath TableObject::localPath() const
{
    QPainterPath p;
    p.addRect(QRectF(QPointF(0, 0), size()));
    return p;
}

bool TableObject::hitTest(const QPointF& point, double tolerance, bool) const
{
    const QRectF r = transform().mapRect(QRectF(QPointF(0, 0), size())).adjusted(-tolerance, -tolerance, tolerance, tolerance);
    return transform().map(QPolygonF(QRectF(QPointF(0, 0), size()))).containsPoint(point, Qt::OddEvenFill) || r.contains(point);
}

void TableObject::applyTransform(const QTransform& m)
{
    DrawObject::applyTransform(m);
    QSizeF s = size();
    const QSizeF before = s;
    absorbScale(s);
    if (s != before && before.width() > 0 && before.height() > 0) {
        // auch die Zeilen ausserhalb des Ausschnitts, damit sie im gleichen Verhältnis bleiben
        for (double& w : m_colWidths)
            w *= s.width() / before.width();
        for (double& h : m_rowHeights)
            h *= s.height() / before.height();
        invalidate();
    }
}

void TableObject::setRows(int rows)
{
    rows = std::clamp(rows, 1, 200);
    if (rows == this->rows())
        return;
    const double height = sum(m_rowHeights);
    const int cols = columns();
    QList<Cell> cells(rows * cols);
    for (int r = 0; r < std::min(rows, this->rows()); ++r)
        for (int c = 0; c < cols; ++c)
            cells[r * cols + c] = m_cells[index(r, c)];
    m_cells = cells;
    m_rowHeights = even(height, rows);
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            m_cells[r * cols + c].rowSpan = std::min(m_cells[r * cols + c].rowSpan, rows - r);
    spansChanged();
}

void TableObject::setColumns(int columns)
{
    columns = std::clamp(columns, 1, 200);
    if (columns == this->columns())
        return;
    const double width = sum(m_colWidths);
    QList<Cell> cells(rows() * columns);
    for (int r = 0; r < rows(); ++r)
        for (int c = 0; c < std::min(columns, this->columns()); ++c)
            cells[r * columns + c] = m_cells[index(r, c)];
    m_cells = cells;
    m_colWidths = even(width, columns);
    for (int r = 0; r < rows(); ++r)
        for (int c = 0; c < columns; ++c)
            m_cells[r * columns + c].colSpan = std::min(m_cells[r * columns + c].colSpan, columns - c);
    spansChanged();
}

TableObject::Cell TableObject::cell(int row, int column) const
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return {};
    return m_cells.value(index(row, column));
}

void TableObject::setCellText(int row, int column, const QString& text)
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return;
    m_cells[index(row, column)].text = text;
    invalidate();
}

int TableObject::pasteValues(const QList<QStringList>& values, int row, int column)
{
    if (values.isEmpty() || row < 0 || column < 0)
        return 0;
    int width = 0;
    for (const QStringList& r : values)
        width = std::max(width, int(r.size()));
    // Fehlende Zeilen und Spalten anhängen, Format wie die bisher letzte (ohne Text, ohne Verbindung)
    auto blank = [](Cell k) {
        k.text.clear();
        k.rowSpan = 1;
        k.colSpan = 1;
        return k;
    };
    while (rows() < row + values.size()) {
        const int last = rows() - 1;
        insertRow(rows());
        for (int c = 0; c < columns(); ++c)
            m_cells[index(rows() - 1, c)] = blank(m_cells[index(last, c)]);
    }
    while (columns() < column + width) {
        const int last = columns() - 1;
        insertColumn(columns());
        for (int r = 0; r < rows(); ++r)
            m_cells[index(r, columns() - 1)] = blank(m_cells[index(r, last)]);
    }
    int written = 0;
    for (int r = 0; r < values.size(); ++r)
        for (int c = 0; c < values[r].size(); ++c) {
            const int tr = row + r, tc = column + c;
            if (anchorOf(tr, tc) != std::pair{tr, tc})
                continue; // von einer verbundenen Zelle verdeckt
            m_cells[index(tr, tc)].text = values[r][c];
            ++written;
        }
    spansChanged();
    invalidate();
    return written;
}

void TableObject::setCellFill(int row, int column, std::optional<Color> fill)
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return;
    m_cells[index(row, column)].fill = fill;
    invalidate(); // gezeigte Füllung (Tabellenstil, Etiketten) neu bestimmen
}

void TableObject::setTextFormat(const CharFormat& f)
{
    m_format = f;
    invalidate();
}

QRectF TableObject::spanRect(int row, int column, int rowSpan, int colSpan) const
{
    double x = 0, y = 0, w = 0, h = 0;
    for (int c = 0; c < column; ++c)
        x += shownWidth(c);
    for (int r = 0; r < row; ++r)
        y += shownHeight(r);
    for (int c = column; c < column + colSpan; ++c)
        w += shownWidth(c);
    for (int r = row; r < row + rowSpan; ++r)
        h += shownHeight(r);
    return QRectF(x, y, w, h);
}

QRectF TableObject::cellRect(int row, int column) const
{
    const auto [ar, ac] = anchorOf(row, column);
    if (ar < 0)
        return QRectF();
    const Cell& a = m_cells[index(ar, ac)];
    return spanRect(ar, ac, a.rowSpan, a.colSpan);
}

void TableObject::rebuildAnchors() const
{
    const int n = int(m_cells.size()), cols = columns();
    m_anchors.assign(std::size_t(n), -1);
    for (int i = 0; i < n; ++i) {
        const Cell& k = m_cells[i];
        if (k.rowSpan <= 1 && k.colSpan <= 1)
            continue;
        const int r = i / cols, c = i % cols;
        for (int rr = r; rr < std::min(rows(), r + k.rowSpan); ++rr)
            for (int cc = c; cc < std::min(cols, c + k.colSpan); ++cc) {
                const int j = rr * cols + cc;
                if (j != i && m_anchors[std::size_t(j)] < 0)
                    m_anchors[std::size_t(j)] = i;
            }
    }
    m_anchorsDirty = false;
}

std::pair<int, int> TableObject::anchorOf(int row, int column) const
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return {-1, -1};
    // Eine verbundene Zelle weiter oben/links, die bis hierher reicht? (Verzeichnis statt Suche: grosse Tabellen)
    if (m_anchorsDirty || m_anchors.size() != std::size_t(m_cells.size()))
        rebuildAnchors();
    const int a = m_anchors[std::size_t(index(row, column))];
    return a < 0 ? std::pair{row, column} : std::pair{a / columns(), a % columns()};
}

void TableObject::forEachShownCell(const std::function<void(int, int, const QRectF&)>& fn) const
{
    std::vector<int> shownCols;
    std::vector<double> xs; // linke Kante je Spalte (sichtbare fortlaufend)
    xs.resize(std::size_t(columns()) + 1, 0.0);
    double x = 0;
    for (int c = 0; c < columns(); ++c) {
        xs[std::size_t(c)] = x;
        if (columnVisible(c)) {
            shownCols.push_back(c);
            x += m_colWidths[c];
        }
    }
    xs[std::size_t(columns())] = x;
    std::vector<double> ys(std::size_t(rows()) + 1, 0.0);
    double y = 0;
    for (int r = 0; r < rows(); ++r) {
        ys[std::size_t(r)] = y;
        y += shownHeight(r);
    }
    ys[std::size_t(rows())] = y;
    for (int r = 0; r < rows(); ++r) {
        if (!rowVisible(r))
            continue;
        for (int c : shownCols) {
            const auto [ar, ac] = anchorOf(r, c);
            if (ar != r || ac != c)
                continue; // überdeckt: die verbundene Zelle zeichnet die Fläche
            const Cell& k = m_cells[index(r, c)];
            const int r1 = std::min(rows(), r + k.rowSpan), c1 = std::min(columns(), c + k.colSpan);
            fn(r, c, QRectF(QPointF(xs[std::size_t(c)], ys[std::size_t(r)]), QPointF(xs[std::size_t(c1)], ys[std::size_t(r1)])));
        }
    }
}

bool TableObject::isCovered(int row, int column) const
{
    return anchorOf(row, column) != std::pair{row, column};
}

void TableObject::insertRow(int at)
{
    at = std::clamp(at, 0, rows());
    const int cols = columns();
    const double height = m_rowHeights.value(std::min(at, rows() - 1), 10.0);
    // Verbundene Zellen, in die eingefügt wird, wachsen mit
    for (int r = 0; r < rows(); ++r)
        for (int c = 0; c < cols; ++c) {
            Cell& k = m_cells[index(r, c)];
            if (r < at && r + k.rowSpan > at)
                ++k.rowSpan;
        }
    QList<Cell> row(cols);
    for (int c = cols - 1; c >= 0; --c)
        m_cells.insert(at * cols, row[c]);
    m_rowHeights.insert(at, height);
    spansChanged();
}

void TableObject::insertColumn(int at)
{
    at = std::clamp(at, 0, columns());
    const int oldCols = columns();
    const double width = m_colWidths.value(std::min(at, oldCols - 1), 20.0);
    for (int r = 0; r < rows(); ++r)
        for (int c = 0; c < oldCols; ++c) {
            Cell& k = m_cells[r * oldCols + c];
            if (c < at && c + k.colSpan > at)
                ++k.colSpan;
        }
    QList<Cell> cells;
    for (int r = 0; r < rows(); ++r)
        for (int c = 0; c <= oldCols; ++c)
            cells << (c == at ? Cell() : m_cells[r * oldCols + (c > at ? c - 1 : c)]);
    m_cells = cells;
    m_colWidths.insert(at, width);
    spansChanged();
}

void TableObject::removeRow(int at)
{
    if (rows() <= 1 || at < 0 || at >= rows())
        return;
    const int cols = columns();
    for (int r = 0; r < rows(); ++r)
        for (int c = 0; c < cols; ++c) {
            Cell& k = m_cells[index(r, c)];
            if (r < at && r + k.rowSpan > at)
                --k.rowSpan;
            else if (r == at && k.rowSpan > 1 && at + 1 < rows()) {
                // Anker wandert eine Zeile tiefer
                Cell moved = k;
                --moved.rowSpan;
                m_cells[index(at + 1, c)] = moved;
            }
        }
    m_cells.remove(at * cols, cols);
    m_rowHeights.removeAt(at);
    spansChanged();
}

void TableObject::removeColumn(int at)
{
    if (columns() <= 1 || at < 0 || at >= columns())
        return;
    const int oldCols = columns();
    for (int r = 0; r < rows(); ++r)
        for (int c = 0; c < oldCols; ++c) {
            Cell& k = m_cells[r * oldCols + c];
            if (c < at && c + k.colSpan > at)
                --k.colSpan;
            else if (c == at && k.colSpan > 1 && at + 1 < oldCols) {
                Cell moved = k;
                --moved.colSpan;
                m_cells[r * oldCols + at + 1] = moved;
            }
        }
    QList<Cell> cells;
    for (int r = 0; r < rows(); ++r)
        for (int c = 0; c < oldCols; ++c)
            if (c != at)
                cells << m_cells[r * oldCols + c];
    m_cells = cells;
    m_colWidths.removeAt(at);
    spansChanged();
}

void TableObject::distributeRows(int from, int to)
{
    from = std::clamp(from, 0, rows() - 1);
    to = std::clamp(to, from, rows() - 1);
    double total = 0;
    for (int r = from; r <= to; ++r)
        total += m_rowHeights[r];
    for (int r = from; r <= to; ++r)
        m_rowHeights[r] = total / (to - from + 1);
    invalidate();
}

void TableObject::distributeColumns(int from, int to)
{
    from = std::clamp(from, 0, columns() - 1);
    to = std::clamp(to, from, columns() - 1);
    double total = 0;
    for (int c = from; c <= to; ++c)
        total += m_colWidths[c];
    for (int c = from; c <= to; ++c)
        m_colWidths[c] = total / (to - from + 1);
    invalidate();
}

void TableObject::merge(const Range& range)
{
    Range rg{std::clamp(std::min(range.row0, range.row1), 0, rows() - 1), std::clamp(std::min(range.col0, range.col1), 0, columns() - 1),
             std::clamp(std::max(range.row0, range.row1), 0, rows() - 1), std::clamp(std::max(range.col0, range.col1), 0, columns() - 1)};
    if (rg.row0 == rg.row1 && rg.col0 == rg.col1)
        return;
    QStringList texts;
    // wie Excel: die Zelle oben links gibt das Format vor (Schrift, Hintergrund, Ausrichtung, Zahlenformat …)
    const Cell first = m_cells[index(rg.row0, rg.col0)];
    for (int r = rg.row0; r <= rg.row1; ++r)
        for (int c = rg.col0; c <= rg.col1; ++c) {
            Cell& k = m_cells[index(r, c)];
            if (!k.text.isEmpty())
                texts << k.text;
            // Rahmen bleiben: die äusseren Zellen bilden den Rand des verbundenen Bereichs
            const std::array<int, 4> borders = k.borders;
            k = Cell();
            k.borders = borders;
        }
    Cell& a = m_cells[index(rg.row0, rg.col0)];
    const std::array<int, 4> ownBorders = a.borders;
    a = first;
    a.borders = ownBorders;
    a.text = texts.join(QLatin1Char(' '));
    if (texts.size() != 1 || texts.value(0) != first.text)
        a.hasCached = false, a.cached.clear(); // zusammengefügter Text: kein gespeichertes Ergebnis mehr
    a.rowSpan = rg.row1 - rg.row0 + 1;
    a.colSpan = rg.col1 - rg.col0 + 1;
    spansChanged();
}

void TableObject::unmerge(int row, int column)
{
    const auto [ar, ac] = anchorOf(row, column);
    if (ar < 0)
        return;
    Cell& a = m_cells[index(ar, ac)];
    a.rowSpan = 1;
    a.colSpan = 1;
    spansChanged();
}

void TableObject::splitIntoRows(int row, int column, int n)
{
    auto [ar, ac] = anchorOf(row, column);
    if (ar < 0 || n < 2)
        return;
    const Cell anchor = m_cells[index(ar, ac)];
    double total = 0;
    for (int r = ar; r < ar + anchor.rowSpan; ++r)
        total += m_rowHeights[r];
    const int extra = std::max(0, n - anchor.rowSpan);
    const int insertAt = ar + anchor.rowSpan;
    for (int i = 0; i < extra; ++i)
        insertRow(insertAt);
    // Nachbarn in den alten Zeilen, die dort enden, über die neuen Zeilen verlängern
    for (int r = ar; r < insertAt; ++r)
        for (int c = 0; c < columns(); ++c) {
            if (c >= ac && c < ac + anchor.colSpan)
                continue;
            Cell& k = m_cells[index(r, c)];
            if ((k.rowSpan > 1 || k.colSpan > 1 || !isCovered(r, c)) && r + k.rowSpan == insertAt)
                k.rowSpan += extra;
        }
    // Die Zelle selbst: n Zeilen mit je einer Zelle (Breite bleibt)
    const int span = anchor.rowSpan + extra;
    for (int i = 0; i < n; ++i) {
        Cell& k = m_cells[index(ar + i, ac)];
        k.rowSpan = (i == n - 1) ? span - (n - 1) : 1;
        k.colSpan = anchor.colSpan;
        if (i > 0) {
            k.text.clear();
            k.fill = anchor.fill;
        }
    }
    for (int r = ar; r < ar + span; ++r)
        m_rowHeights[r] = total / span;
    spansChanged();
}

void TableObject::splitIntoColumns(int row, int column, int n)
{
    auto [ar, ac] = anchorOf(row, column);
    if (ar < 0 || n < 2)
        return;
    const Cell anchor = m_cells[index(ar, ac)];
    double total = 0;
    for (int c = ac; c < ac + anchor.colSpan; ++c)
        total += m_colWidths[c];
    const int extra = std::max(0, n - anchor.colSpan);
    const int insertAt = ac + anchor.colSpan;
    for (int i = 0; i < extra; ++i)
        insertColumn(insertAt);
    for (int r = 0; r < rows(); ++r)
        for (int c = ac; c < insertAt; ++c) {
            if (r >= ar && r < ar + anchor.rowSpan)
                continue;
            Cell& k = m_cells[index(r, c)];
            if ((k.rowSpan > 1 || k.colSpan > 1 || !isCovered(r, c)) && c + k.colSpan == insertAt)
                k.colSpan += extra;
        }
    const int span = anchor.colSpan + extra;
    for (int i = 0; i < n; ++i) {
        Cell& k = m_cells[index(ar, ac + i)];
        k.colSpan = (i == n - 1) ? span - (n - 1) : 1;
        k.rowSpan = anchor.rowSpan;
        if (i > 0) {
            k.text.clear();
            k.fill = anchor.fill;
        }
    }
    for (int c = ac; c < ac + span; ++c)
        m_colWidths[c] = total / span;
    spansChanged();
}

std::pair<int, int> TableObject::cellAt(const QPointF& local) const
{
    if (local.x() < 0 || local.y() < 0)
        return {-1, -1};
    int col = -1, row = -1;
    double x = 0;
    for (int c = 0; c < columns(); ++c) {
        if (shownWidth(c) <= 0)
            continue; // ausserhalb des Ausschnitts
        x += shownWidth(c);
        if (local.x() <= x) {
            col = c;
            break;
        }
    }
    double y = 0;
    for (int r = 0; r < rows(); ++r) {
        if (shownHeight(r) <= 0)
            continue; // ausserhalb des Ausschnitts
        y += shownHeight(r);
        if (local.y() <= y) {
            row = r;
            break;
        }
    }
    return col < 0 || row < 0 ? std::pair{-1, -1} : anchorOf(row, col);
}

QPainterPath TableObject::gridPath() const
{
    // Rahmen jeder (Anker-)Zelle; verbundene Zellen haben keine Linien im Innern
    QPainterPath p;
    for (int r = 0; r < rows(); ++r)
        for (int c = 0; c < columns(); ++c)
            if (!isCovered(r, c) && cellRect(r, c).height() > 0)
                p.addRect(cellRect(r, c));
    return p;
}

void TableObject::setCellTextColor(int row, int column, std::optional<Color> color)
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return;
    const auto [r, c] = anchorOf(row, column);
    m_cells[index(r, c)].textColor = color;
    invalidate();
}

void TableObject::setData(const QList<QStringList>& data)
{
    int wanted = 0;
    for (const QStringList& row : data)
        wanted = std::max(wanted, int(row.size()));
    const int wantRows = std::max(1, int(data.size())), wantCols = std::max(1, wanted);
    if (wantRows != rows() || wantCols != columns()) {
        // in einem Schritt umbauen (grosse Tabellen: nicht Zeile für Zeile einfügen); neue Zeilen/Spalten so
        // hoch/breit wie die letzte, verbundene Zellen an den neuen Rand gekürzt
        const int oldRows = rows(), oldCols = columns();
        QList<Cell> cells(qsizetype(wantRows) * wantCols);
        for (int r = 0; r < std::min(oldRows, wantRows); ++r)
            for (int c = 0; c < std::min(oldCols, wantCols); ++c) {
                Cell k = m_cells[r * oldCols + c];
                k.rowSpan = std::min(k.rowSpan, wantRows - r);
                k.colSpan = std::min(k.colSpan, wantCols - c);
                cells[r * wantCols + c] = k;
            }
        m_cells = cells;
        const double lastW = m_colWidths.isEmpty() ? 20.0 : m_colWidths.last(), lastH = m_rowHeights.isEmpty() ? 7.0 : m_rowHeights.last();
        m_colWidths.resize(wantCols, lastW);
        m_rowHeights.resize(wantRows, lastH);
        for (int c = oldCols; c < wantCols; ++c)
            m_colWidths[c] = lastW;
        for (int r = oldRows; r < wantRows; ++r)
            m_rowHeights[r] = lastH;
        spansChanged();
    }
    for (int r = 0; r < rows(); ++r)
        for (int c = 0; c < columns(); ++c)
            if (!isCovered(r, c))
                m_cells[index(r, c)].text = data.value(r).value(c);
    invalidate();
}

std::function<QString(int, int)> TableObject::rawFn() const
{
    return [this](int r, int c) { return r >= 0 && c >= 0 && r < rows() && c < columns() ? m_cells[index(r, c)].text : QString(); };
}

tablecalc::CachedFn TableObject::cachedFn() const
{
    return [this](int r, int c) -> std::optional<QString> {
        if (r < 0 || c < 0 || r >= rows() || c >= columns() || !m_cells[index(r, c)].hasCached)
            return std::nullopt;
        return m_cells[index(r, c)].cached;
    };
}

tablecalc::Value TableObject::cellValue(int row, int column) const
{
    return tablecalc::evaluate(rawFn(), rows(), columns(), row, column, cachedFn());
}

void TableObject::setRules(const QList<Rule>& rules)
{
    m_rules = rules;
    invalidate();
}

TableObject::Shown TableObject::computeShown(int row, int column, const tablecalc::Value& value, tablecalc::Calculator& calc) const
{
    const Cell& cell = m_cells[index(row, column)];
    Shown s = baseShown(row, column);
    // Farbe aus dem Zahlenformat ([BLUE]+[h]:mm;[RED]-[h]:mm)
    if (const std::optional<QColor> c = tablecalc::formatColor(value, cell.numberFormat))
        s.color = Color::fromQColor(*c);
    // bedingte Formatierung: die erste zutreffende Regel je Eigenschaft
    if (!m_rules.isEmpty()) {
        bool fillSet = false, colorSet = false, boldSet = false;
        for (const Rule& rule : m_rules) {
            if (!rule.range.contains(column, row))
                continue;
            const QString f = tablecalc::shiftFormula(rule.formula, row - rule.range.top(), column - rule.range.left());
            const tablecalc::Value v = calc.formula(f);
            const bool truth = v.kind == tablecalc::Value::Kind::Number && std::abs(v.number) > 1e-12;
            if (!truth)
                continue;
            if (rule.fill && !fillSet) {
                (cell.chip ? s.chip : s.fill) = rule.fill; // Etikett: die Regel färbt die Marke
                fillSet = true;
            }
            if (rule.color && !colorSet) {
                s.color = rule.color;
                colorSet = true;
            }
            if (rule.bold && !boldSet) {
                s.bold = true;
                boldSet = true;
            }
        }
    }
    return s;
}

std::optional<Color> TableObject::shownFill(int row, int column) const
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return std::nullopt;
    textPieces(); // baut m_shown
    const std::size_t i = std::size_t(index(row, column));
    return i < m_shown.size() ? m_shown[i].fill : m_cells[index(row, column)].fill;
}

void TableObject::applySheet(const sheet::Data& d, double scale)
{
    // Masse und Inhalt
    int cols = 0;
    for (const QStringList& r : d.rows)
        cols = std::max(cols, int(r.size()));
    const int wantRows = std::max(1, int(d.rows.size())), wantCols = std::max(1, cols);
    // verbundene Zellen zuerst lösen, dann neu verbinden
    for (int r = 0; r < rows(); ++r)
        for (int c = 0; c < columns(); ++c)
            if (!isCovered(r, c) && (cell(r, c).rowSpan > 1 || cell(r, c).colSpan > 1))
                unmerge(r, c);
    setData(d.rows);
    Q_UNUSED(wantRows);
    Q_UNUSED(wantCols);
    if (!d.columnWidths.isEmpty())
        for (int c = 0; c < columns(); ++c)
            m_colWidths[c] = std::max(0.3, d.columnWidths.value(c, m_colWidths[c]) * scale);
    if (!d.rowHeights.isEmpty())
        for (int r = 0; r < rows(); ++r)
            m_rowHeights[r] = std::max(0.3, d.rowHeights.value(r, m_rowHeights[r]) * scale);
    if (!d.fontFamily.isEmpty())
        m_format.family = d.fontFamily;
    if (d.fontSize > 0)
        m_format.sizePt = d.fontSize * scale;
    // Formate je Zelle (Excel: ohne eigene Angabe keine Linien, wie beim Ausdruck ohne Gitter)
    const bool styled = !d.styles.isEmpty();
    for (int r = 0; r < rows(); ++r)
        for (int c = 0; c < columns(); ++c) {
            Cell& cell = m_cells[index(r, c)];
            const quint64 key = sheet::Data::key(r, c);
            cell.hasCached = d.cached.contains(key);
            cell.cached = d.cached.value(key);
            if (!styled)
                continue;
            sheet::CellStyle none;
            none.borders = {1, 1, 1, 1};
            const sheet::CellStyle s = d.styles.value(key, none);
            cell.bold = s.bold;
            cell.textColor = s.color ? std::optional<Color>(Color::fromQColor(*s.color)) : std::nullopt;
            cell.fill = s.fill ? std::optional<Color>(Color::fromQColor(*s.fill)) : std::nullopt;
            cell.align = s.align;
            cell.valign = s.valign;
            cell.rotate = s.rotate;
            cell.borders = s.borders;
            cell.numberFormat = s.numberFormat;
            cell.wrap = s.wrap;
            cell.sizePt = s.size > 0 && std::abs(s.size - d.fontSize) > 1e-6 ? s.size * scale : 0;
        }
    if (styled)
        m_margin = 0.6 * scale;
    for (const QRect& m : d.merges)
        if (m.right() < columns() && m.bottom() < rows() && (m.width() > 1 || m.height() > 1))
            merge({m.top(), m.left(), m.bottom(), m.right()});
    QList<Rule> rules;
    for (const sheet::ConditionalRule& cr : d.rules) {
        Rule rule;
        rule.range = cr.range;
        rule.formula = cr.formula;
        if (cr.style.fill)
            rule.fill = Color::fromQColor(*cr.style.fill);
        if (cr.style.color)
            rule.color = Color::fromQColor(*cr.style.color);
        rule.bold = cr.style.bold;
        rules << rule;
    }
    m_rules = rules;
    setWindow(window()); // Ausschnitt an neue Zeilen-/Spaltenzahl anpassen
    invalidate();
}

tablecalc::Value TableObject::value(int row, int column) const
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return {};
    return cellValue(row, column);
}

QString TableObject::displayText(int row, int column) const
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return {};
    tablecalc::Calculator calc(rawFn(), rows(), columns(), cachedFn());
    return displayWith(calc, row, column);
}

void TableObject::setCellMargin(double mm)
{
    m_margin = std::max(0.0, mm);
    invalidate();
}

QString TableObject::displayWith(tablecalc::Calculator& calc, int row, int column) const
{
    const QString text = m_cells[index(row, column)].text;
    if (row == m_rawRow && column == m_rawCol)
        return text;
    if (!text.startsWith(u'=')) {
        // leere Zelle: vielleicht fliesst ein SORTIEREN von oben/links hierher; Zahlen mit Zahlenformat
        const bool formatted = !m_cells[index(row, column)].numberFormat.isEmpty() && !text.trimmed().isEmpty();
        if (!formatted && (!text.trimmed().isEmpty() || !m_hasSpill))
            return text;
    }
    const QString format = m_cells[index(row, column)].numberFormat;
    if (format == QLatin1String("x"))
        return text; // Text: so, wie eingegeben
    if (format.isEmpty())
        return calc.display(row, column);
    return tablecalc::formatValue(calc.value(row, column), format);
}

void TableObject::setRawCell(int row, int column)
{
    if (row == m_rawRow && column == m_rawCol)
        return;
    m_rawRow = row;
    m_rawCol = column;
    invalidate();
}

namespace {
// Zeilenabstand der Schrift im Verhältnis zur Schriftgrösse (Arial ~1.15, Calibri ~1.22, Cambria noch mehr): so viel
// Platz braucht eine Zeile, sonst blendet der Mengentext sie aus
double lineFactor(const CharFormat& f)
{
    static QHash<QString, double> cache;
    const QString key = f.family + (f.bold ? QStringLiteral("|b") : QString()) + (f.italic ? QStringLiteral("|i") : QString());
    if (const auto it = cache.constFind(key); it != cache.constEnd())
        return *it;
    QFont font(f.family);
    font.setPixelSize(200);
    font.setBold(f.bold);
    font.setItalic(f.italic);
    const double ratio = std::clamp(QFontMetricsF(font).lineSpacing() / 200.0 * 1.03, 1.15, 2.0);
    cache.insert(key, ratio);
    return ratio;
}
} // namespace

QList<TextObject::Piece> TableObject::textPieces() const
{
    if (!m_cache) {
        tablecalc::Calculator calc(rawFn(), rows(), columns(), cachedFn());
        m_hasSpill = false;
        for (const Cell& cell : m_cells)
            if (cell.text.startsWith(u'=') && (cell.text.contains(QLatin1String("SORT"), Qt::CaseInsensitive)))
                m_hasSpill = true;
        const std::size_t count = std::size_t(rows()) * std::size_t(columns());
        m_shown.assign(count, Shown());
        std::vector<QString> texts(count);
        std::vector<char> numeric(count, 0);
        for (int r = 0; r < rows(); ++r)
            for (int c = 0; c < columns(); ++c) {
                const Cell& cell = m_cells[index(r, c)];
                const std::size_t i = std::size_t(index(r, c));
                if (!rowVisible(r) || !columnVisible(c)) {
                    m_shown[i] = baseShown(r, c);
                    continue; // ausserhalb des Ausschnitts: nichts rechnen
                }
                texts[i] = displayWith(calc, r, c);
                const bool formula = cell.text.startsWith(u'=');
                const bool needsValue = formula || !m_rules.isEmpty() || cell.numberFormat.startsWith(QLatin1String("xl:"));
                const tablecalc::Value value = needsValue ? calc.value(r, c) : tablecalc::Value();
                numeric[i] = cell.numberFormat != QLatin1String("x")
                             && (formula ? value.kind == tablecalc::Value::Kind::Number : tablecalc::looksNumeric(cell.text));
                m_shown[i] = needsValue ? computeShown(r, c, value, calc) : baseShown(r, c);
            }
        if (m_layouts.size() > 4 * 4096)
            m_layouts.clear(); // sehr viel geblättert: Speicher begrenzen
        QList<TextObject::Piece> all;
        m_chips.clear();
        for (int r = 0; r < rows(); ++r) {
            for (int c = 0; c < columns(); ++c) {
                const QString& text = texts[std::size_t(index(r, c))];
                if (text.isEmpty() || isCovered(r, c))
                    continue;
                // ausgeblendete Spalten/Zeilen (Excel: fast null breit) zeigen keinen Text
                if (cellRect(r, c).width() < 1.0 || cellRect(r, c).height() < 1.0)
                    continue;
                // Mengentext im Zellrahmen (bricht um, Überlauf bleibt verborgen); Schriftfarbe, Fett und
                // Ausrichtung der Zelle (automatisch: Zahlen und Zeiten rechtsbündig wie in Excel)
                const Cell& cell = m_cells[index(r, c)];
                const bool vertical = cell.rotate == 90;
                CharFormat format = m_format;
                if (cell.sizePt > 0)
                    format.sizePt = cell.sizePt;
                const Shown& shown = m_shown[std::size_t(index(r, c))];
                if (shown.color)
                    format.color = shown.color;
                format.bold = format.bold || shown.bold;
                const bool isNumber = numeric[std::size_t(index(r, c))] || tablecalc::looksNumeric(text);
                const int align = cell.align != 0 ? cell.align : (isNumber ? 3 : 1);
                // Innenabstand quer zu den Zeilen so weit verkleinern, dass eine Zeile Platz hat (Excel-Zeilen sind
                // knapp: 12.75 pt für 10-pt-Schrift); reicht es nicht, ragt die Zeile mittig etwas über die Zelle
                QRectF full = cellRect(r, c);
                // nicht umbrechender Text (Excel) ragt wie dort in leere Nachbarzellen: links-, rechtsbündig
                // oder mittig gleich weit nach beiden Seiten
                if (!cell.wrap && !vertical && !isNumber && cell.colSpan == 1 && cell.rowSpan == 1) {
                    auto free = [&](int cc) {
                        return cc >= 0 && cc < columns() && !isCovered(r, cc) && m_cells[index(r, cc)].colSpan == 1
                               && m_cells[index(r, cc)].rowSpan == 1 && texts[std::size_t(index(r, cc))].isEmpty();
                    };
                    double toRight = 0, toLeft = 0;
                    if (align != 3)
                        for (int cc = c + 1; free(cc); ++cc)
                            toRight += shownWidth(cc);
                    if (align != 1)
                        for (int cc = c - 1; free(cc); --cc)
                            toLeft += shownWidth(cc);
                    if (align == 2)
                        toLeft = toRight = std::min(toLeft, toRight);
                    full.adjust(-toLeft, 0, toRight, 0);
                }
                const double margin = std::min(m_margin, full.width() / 4);
                const double lineMm = format.sizePt * 25.4 / 72.0 * lineFactor(format);
                const double stack = vertical ? full.width() : full.height();
                const double ms = std::clamp((stack - lineMm) / 2.0, 0.0, margin);
                const double frame = std::max(stack - 2 * ms, lineMm);
                const double start = (vertical ? full.center().x() : full.center().y()) - frame / 2;
                const QRectF cr = vertical ? QRectF(start, full.top() + margin, frame, full.height() - 2 * margin)
                                           : QRectF(full.left() + margin, start, full.width() - 2 * margin, frame);
                if (cr.width() <= 0 || cr.height() <= 0)
                    continue;
                CellLayout& slot = m_layouts[index(r, c)];
                const bool chip = cell.chip && !vertical && shown.chip.has_value();
                if (!(slot.valid && slot.text == text && slot.format == format && slot.frame.size() == cr.size() && slot.align == align
                      && slot.valign == cell.valign && slot.vertical == vertical && slot.margin == margin && slot.chipped == chip)) {
                    // Etikett: Text um den Rand der Marke schmaler gesetzt und nach innen gerückt
                    const double em = format.sizePt * 25.4 / 72.0;
                    const double chipPad = chip ? std::min(em * 0.55, cr.width() / 4.0) : 0.0;
                    const QSizeF frameSize = vertical ? cr.size().transposed() : QSizeF(cr.width() - 2.0 * chipPad, cr.height());
                    TextObject cellText(TextObject::Kind::Paragraph, frameSize);
                    cellText.setPlainText(text, format);
                    cellText.setAlignment(align == 2 ? TextParagraph::Align::Center : align == 3 ? TextParagraph::Align::Right : TextParagraph::Align::Left);
                    QList<TextObject::Piece> pieces = cellText.pieces();
                    double dy = 0;
                    if (cell.valign != 0) {
                        // Nach der Grundlinie der letzten Zeile (plus Unterlänge der Schrift) ausrichten, nicht nach der
                        // Tinte: sonst stehen Wörter mit g, p, y höher als ihre Nachbarn (Video 54)
                        double baseline = -1, descent = 0;
                        QRectF ink;
                        for (const TextObject::Piece& piece : std::as_const(pieces)) {
                            ink = ink.united(piece.path.boundingRect());
                            for (const QGlyphRun& run : piece.runs) {
                                for (const QPointF& at : run.positions())
                                    baseline = std::max(baseline, at.y());
                                descent = std::max(descent, run.rawFont().descent());
                            }
                        }
                        const double used = (baseline >= 0 ? (baseline + descent) / TextObject::kUnitsPerMm : ink.bottom()) + margin * 0.3;
                        const double room = vertical ? cr.width() : cr.height();
                        dy = std::max(0.0, cell.valign == 1 ? (room - used) / 2 : room - used);
                    }
                    const double dx = chipPad;
                    // senkrecht: um 90° gegen den Uhrzeigersinn (von unten nach oben lesen); relativ zum Rahmen
                    const QTransform place = vertical ? QTransform(0, -1, 1, 0, 0, cr.height()) : QTransform();
                    for (TextObject::Piece& piece : pieces) {
                        piece.path.translate(dx, dy);
                        piece.path = place.map(piece.path);
                    }
                    QRectF chipRect;
                    if (chip) {
                        // Marke: von der Grundlinie aus (gleich hoch, ob mit oder ohne Unterlängen), seitlich um die Schrift
                        QRectF ink;
                        double baseline = -1.0, cap = 0.0;
                        for (const TextObject::Piece& piece : std::as_const(pieces)) {
                            ink = ink.united(piece.path.boundingRect());
                            for (const QGlyphRun& run : piece.runs) {
                                for (const QPointF& at : run.positions())
                                    baseline = std::max(baseline, at.y());
                                cap = std::max(cap, run.rawFont().capHeight());
                            }
                        }
                        if (!ink.isEmpty() && baseline >= 0) {
                            const double base = baseline / TextObject::kUnitsPerMm + dy;
                            const double capMm = cap > 0 ? cap / TextObject::kUnitsPerMm : em * 0.7;
                            chipRect = QRectF(QPointF(ink.left() - chipPad, base - capMm - em * 0.36), QPointF(ink.right() + chipPad, base + em * 0.3));
                            // in der Zelle bleiben
                            const QRectF inside = full.translated(-cr.topLeft()).adjusted(0.3, 0.3, -0.3, -0.3);
                            chipRect = chipRect.intersected(inside);
                        }
                    }
                    slot = CellLayout{true, text, format, cr, align, cell.valign, vertical, margin, pieces, cellText.overflows(), chipRect, chip};
                }
                if (chip && !slot.chip.isEmpty()) {
                    QPainterPath pill;
                    const QRectF pr = slot.chip.translated(cr.topLeft());
                    const double radius = std::min(pr.height(), pr.width()) / 2.0;
                    pill.addRoundedRect(pr, radius, radius);
                    m_chips.append({pill, *shown.chip});
                }
                // je Zelle eigene Stücke: ein einziger Riesenpfad wäre beim geglätteten Zeichnen sehr langsam
                // (1500 Zellen: 1.8 s statt 0.1 s)
                for (const TextObject::Piece& piece : std::as_const(slot.pieces)) {
                    TextObject::Piece moved = piece;
                    moved.path = piece.path.translated(cr.topLeft());
                    all << moved;
                }
            }
        }
        m_cache = std::make_shared<const QList<TextObject::Piece>>(all);
    }
    return *m_cache;
}

QList<std::pair<int, int>> TableObject::overflowingCells() const
{
    textPieces(); // setzt die sichtbaren Zellen
    QList<std::pair<int, int>> out;
    for (int r = 0; r < rows(); ++r)
        for (int c = 0; c < columns(); ++c) {
            const auto it = m_layouts.constFind(index(r, c));
            // nur Zellen, die gerade gesetzt sind (leere, verdeckte und ausgeblendete Zellen haben keinen gültigen Satz)
            if (it == m_layouts.constEnd() || !it->valid || !it->overflow || m_cells[index(r, c)].text.isEmpty() || isCovered(r, c)
                || !rowVisible(r) || !columnVisible(c))
                continue;
            out.append({r, c});
        }
    return out;
}

// --- Tabellenstil, Etiketten und Bildzellen (ROKA 15.12.2026) ---------------------------------------------------------

void TableObject::setLook(const Look& look)
{
    m_look = look;
    m_look.titleRows = std::clamp(m_look.titleRows, 0, 50);
    m_look.headerRows = std::clamp(m_look.headerRows, 0, 50);
    m_look.totalRows = std::clamp(m_look.totalRows, 0, 50);
    m_look.radius = std::clamp(m_look.radius, 0.0, 50.0);
    invalidate();
}

TableObject::RowRole TableObject::rowRole(int row) const
{
    if (!m_look.active() || row < 0 || row >= rows())
        return RowRole::Body;
    const int n = rows();
    const int title = std::clamp(m_look.titleRows, 0, n);
    const int head = std::clamp(m_look.headerRows, 0, n - title);
    if (row < title)
        return RowRole::Title;
    if (row < title + head)
        return RowRole::Header;
    const int total = std::clamp(m_look.totalRows, 0, n - title - head);
    if (row >= n - total)
        return RowRole::Total;
    if (m_look.bands && (row - title - head) % 2 == 1)
        return RowRole::Band;
    return RowRole::Body;
}

Color TableObject::tint(const Color& a, double t)
{
    auto m = [t](int x) { return std::uint8_t(std::clamp(int(std::lround(x + (255 - x) * t)), 0, 255)); };
    return Color(m(a.r), m(a.g), m(a.b));
}

Color TableObject::inkOn(const Color& fill)
{
    auto lin = [](int v) {
        const double c = v / 255.0;
        return c <= 0.03928 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4);
    };
    const double l = 0.2126 * lin(fill.r) + 0.7152 * lin(fill.g) + 0.0722 * lin(fill.b);
    // Weiss, solange es genug Kontrast hat (3:1 für fette Schrift), sonst ein dunkles Grau
    return (1.05 / (l + 0.05)) >= 3.0 ? Color(255, 255, 255) : Color(0x1f, 0x29, 0x37);
}

std::optional<Color> TableObject::lookFill(int row, int) const
{
    if (!m_look.active())
        return std::nullopt;
    const Color& a = *m_look.accent;
    switch (rowRole(row)) {
    case RowRole::Title: return a;
    case RowRole::Header: return m_look.titleRows > 0 ? tint(a, 0.8) : a;
    case RowRole::Band: return tint(a, 0.91);
    case RowRole::Total: return tint(a, 0.84);
    case RowRole::Body: return std::nullopt;
    }
    return std::nullopt;
}

std::optional<Color> TableObject::lookTextColor(int row, int column) const
{
    const RowRole role = rowRole(row);
    if (role == RowRole::Title || (role == RowRole::Header && m_look.titleRows <= 0)) {
        if (const std::optional<Color> fill = lookFill(row, column))
            return inkOn(*fill);
    }
    return std::nullopt;
}

bool TableObject::lookBold(int row, int column) const
{
    if (!m_look.active())
        return false;
    const RowRole role = rowRole(row);
    if (role == RowRole::Title || role == RowRole::Header || role == RowRole::Total)
        return true;
    return m_look.firstColumn && column == 0;
}

TableObject::Shown TableObject::baseShown(int row, int column) const
{
    // Eigene Angaben der Zelle vor dem Tabellenstil; ein Etikett trägt seine Farbe als Marke
    const Cell& cell = m_cells[index(row, column)];
    Shown s;
    if (cell.chip) {
        s.chip = cell.fill;
        s.fill = lookFill(row, column);
    } else {
        s.fill = cell.fill ? cell.fill : lookFill(row, column);
    }
    s.color = cell.textColor ? cell.textColor : lookTextColor(row, column);
    s.bold = cell.bold || lookBold(row, column);
    return s;
}

void TableObject::setCellSize(int row, int column, double pt)
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return;
    const auto [r, c] = anchorOf(row, column);
    m_cells[index(r, c)].sizePt = std::max(0.0, pt);
    invalidate();
}

void TableObject::setCellChip(int row, int column, bool chip)
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return;
    const auto [r, c] = anchorOf(row, column);
    m_cells[index(r, c)].chip = chip;
    invalidate();
}

QList<std::pair<QPainterPath, Color>> TableObject::chipShapes() const
{
    textPieces(); // baut die Marken mit
    return m_chips;
}

void TableObject::setCellPicture(int row, int column, bool picture)
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return;
    const auto [r, c] = anchorOf(row, column);
    m_cells[index(r, c)].picture = picture;
    if (!picture)
        m_cells[index(r, c)].image.clear();
    invalidate();
}

void TableObject::setCellImage(int row, int column, const QString& key)
{
    if (row < 0 || column < 0 || row >= rows() || column >= columns())
        return;
    const auto [r, c] = anchorOf(row, column);
    m_cells[index(r, c)].picture = true;
    m_cells[index(r, c)].image = key;
    invalidate();
}

QRectF TableObject::pictureRect(int row, int column) const
{
    // Halber Innenabstand ringsum; höchstens anderthalbmal so breit wie hoch (ein Vorschaubild, kein Band), mittig
    const QRectF cell = cellRect(row, column);
    const double inset = std::min({std::max(m_margin * 0.5, 0.4), cell.width() / 4.0, cell.height() / 4.0});
    QRectF r = cell.adjusted(inset, inset, -inset, -inset);
    if (r.width() > r.height() * 1.5)
        r = QRectF(r.center().x() - r.height() * 0.75, r.top(), r.height() * 1.5, r.height());
    return r;
}

QPainterPath TableObject::outline() const
{
    const QRectF r(QPointF(0, 0), size());
    QPainterPath p;
    const double radius = m_look.active() ? std::min({m_look.radius, r.width() / 2.0, r.height() / 2.0}) : 0.0;
    if (radius > 1e-6)
        p.addRoundedRect(r, radius, radius);
    else
        p.addRect(r);
    return p;
}

QStringList TableObject::imageKeys() const
{
    QStringList keys;
    for (const Cell& c : m_cells)
        if (!c.image.isEmpty() && !keys.contains(c.image))
            keys << c.image;
    return keys;
}

QList<PropertyDescriptor> TableObject::propertyDescriptors() const
{
    using K = PropertyDescriptor::Kind;
    PropertyDescriptor rows{QStringLiteral("rows"), QObject::tr("Zeilen"), QStringLiteral("graph-rows"), K::Number};
    rows.minimum = 1;
    rows.maximum = 1048576; // wie Excel: importierte Tabellen haben oft Hunderte Zeilen
    rows.stackWithNext = true;
    PropertyDescriptor cols{QStringLiteral("columns"), QObject::tr("Spalten"), QStringLiteral("graph-columns"), K::Number};
    cols.minimum = 1;
    cols.maximum = 16384;
    // Schrift der Zellen (Video 61: nicht wählbar) und Grösse mit einer Nachkommastelle (8,5 pt zeigte «9»)
    PropertyDescriptor family{QStringLiteral("fontFamily"), QObject::tr("Schrift der Zellen"), QStringLiteral("font"), K::Font};
    family.separatorBefore = true;
    PropertyDescriptor size{QStringLiteral("fontSize"), QObject::tr("Schriftgrösse der Zellen (pt)"), QString(), K::Number};
    size.minimum = 1;
    size.maximum = 500;
    size.decimals = 1;
    return {rows, cols, family, size};
}

QVariant TableObject::propertyValue(const QString& id) const
{
    if (id == QLatin1String("rows"))
        return rows();
    if (id == QLatin1String("columns"))
        return columns();
    if (id == QLatin1String("fontSize"))
        return m_format.sizePt;
    if (id == QLatin1String("fontFamily"))
        return m_format.family;
    return {};
}

bool TableObject::setPropertyValue(const QString& id, const QVariant& value)
{
    if (id == QLatin1String("rows"))
        setRows(value.toInt());
    else if (id == QLatin1String("columns"))
        setColumns(value.toInt());
    else if (id == QLatin1String("fontSize")) {
        m_format.sizePt = std::max(1.0, value.toDouble());
        invalidate();
    } else if (id == QLatin1String("fontFamily")) {
        if (value.toString().trimmed().isEmpty())
            return false;
        m_format.family = value.toString().trimmed();
        invalidate();
    } else
        return false;
    return true;
}

void TableObject::writeProperties(QJsonObject& out) const
{
    DrawObject::writeProperties(out);
    QJsonArray cols, rowsArr, cells;
    for (double w : m_colWidths)
        cols << w;
    for (double h : m_rowHeights)
        rowsArr << h;
    for (const Cell& c : m_cells) {
        QJsonObject o;
        if (!c.text.isEmpty())
            o[QStringLiteral("text")] = c.text;
        if (c.fill)
            o[QStringLiteral("fill")] = c.fill->toHex();
        if (c.textColor)
            o[QStringLiteral("color")] = c.textColor->toHex();
        if (c.bold)
            o[QStringLiteral("bold")] = true;
        if (c.align != 0)
            o[QStringLiteral("align")] = c.align;
        if (c.valign != 0)
            o[QStringLiteral("valign")] = c.valign;
        if (c.rotate != 0)
            o[QStringLiteral("rotate")] = c.rotate;
        if (!c.numberFormat.isEmpty())
            o[QStringLiteral("format")] = c.numberFormat;
        if (c.hasCached)
            o[QStringLiteral("cached")] = c.cached;
        if (c.sizePt > 0)
            o[QStringLiteral("size")] = c.sizePt;
        if (!c.wrap)
            o[QStringLiteral("wrap")] = false;
        if (c.borders != std::array<int, 4>{0, 0, 0, 0})
            o[QStringLiteral("borders")] = QJsonArray{c.borders[0], c.borders[1], c.borders[2], c.borders[3]};
        if (c.rowSpan > 1)
            o[QStringLiteral("rowSpan")] = c.rowSpan;
        if (c.colSpan > 1)
            o[QStringLiteral("colSpan")] = c.colSpan;
        if (c.chip)
            o[QStringLiteral("chip")] = true;
        if (c.picture)
            o[QStringLiteral("picture")] = true;
        if (!c.image.isEmpty())
            o[QStringLiteral("imageKey")] = c.image; // «imageKey»: wie Bitmap-Muster (CI-Pakete sammeln die Bilder so)
        cells << o;
    }
    out[QStringLiteral("columns")] = cols;
    out[QStringLiteral("rows")] = rowsArr;
    out[QStringLiteral("cells")] = cells;
    out[QStringLiteral("font")] = m_format.family;
    out[QStringLiteral("size")] = m_format.sizePt;
    if (!m_link.isEmpty())
        out[QStringLiteral("link")] = m_link;
    if (!m_linkSheet.isEmpty())
        out[QStringLiteral("linkSheet")] = m_linkSheet;
    if (m_margin != kCellMargin)
        out[QStringLiteral("margin")] = m_margin;
    if (!m_rules.isEmpty()) {
        QJsonArray rules;
        for (const Rule& r : m_rules) {
            QJsonObject o{{QStringLiteral("range"), QJsonArray{r.range.x(), r.range.y(), r.range.width(), r.range.height()}},
                          {QStringLiteral("formula"), r.formula}};
            if (r.fill)
                o[QStringLiteral("fill")] = r.fill->toHex();
            if (r.color)
                o[QStringLiteral("color")] = r.color->toHex();
            if (r.bold)
                o[QStringLiteral("bold")] = true;
            rules << o;
        }
        out[QStringLiteral("rules")] = rules;
    }
    if (m_headRows != 1)
        out[QStringLiteral("headRows")] = m_headRows;
    if (m_viewColCount > 0) {
        out[QStringLiteral("viewFirstCol")] = m_viewFirstCol;
        out[QStringLiteral("viewColCount")] = m_viewColCount;
    }
    if (m_headCols > 0)
        out[QStringLiteral("headCols")] = m_headCols;
    if (m_viewCount > 0) {
        out[QStringLiteral("viewFirst")] = m_viewFirst;
        out[QStringLiteral("viewCount")] = m_viewCount;
        out[QStringLiteral("viewHeader")] = m_headRows > 0;
    }
    // Tabellenstil nur, wenn gesetzt (ältere Programme übergehen ihn)
    if (m_look.active()) {
        static const char* const lines[] = {"all", "rows", "frameRows", "header", "none"};
        QJsonObject look{{QStringLiteral("accent"), m_look.accent->toHex()}, {QStringLiteral("lines"), QLatin1String(lines[int(m_look.lines)])}};
        if (m_look.titleRows > 0)
            look[QStringLiteral("titleRows")] = m_look.titleRows;
        if (m_look.headerRows > 0)
            look[QStringLiteral("headerRows")] = m_look.headerRows;
        if (m_look.bands)
            look[QStringLiteral("bands")] = true;
        if (m_look.totalRows > 0)
            look[QStringLiteral("totalRows")] = m_look.totalRows;
        if (m_look.firstColumn)
            look[QStringLiteral("firstColumn")] = true;
        if (m_look.radius > 0.0)
            look[QStringLiteral("radius")] = m_look.radius;
        out[QStringLiteral("look")] = look;
    }
}

void TableObject::readProperties(const QJsonObject& in)
{
    DrawObject::readProperties(in);
    m_colWidths.clear();
    m_rowHeights.clear();
    m_cells.clear();
    spansChanged(); // verbundene Zellen und Text neu bestimmen
    for (const QJsonValue& v : in.value(QStringLiteral("columns")).toArray())
        m_colWidths << v.toDouble();
    for (const QJsonValue& v : in.value(QStringLiteral("rows")).toArray())
        m_rowHeights << v.toDouble();
    if (m_colWidths.isEmpty())
        m_colWidths << 10.0;
    if (m_rowHeights.isEmpty())
        m_rowHeights << 10.0;
    const QJsonArray cells = in.value(QStringLiteral("cells")).toArray();
    m_cells = QList<Cell>(rows() * columns());
    for (int i = 0; i < m_cells.size() && i < cells.size(); ++i) {
        const QJsonObject o = cells[i].toObject();
        m_cells[i].text = o.value(QStringLiteral("text")).toString();
        if (o.contains(QStringLiteral("fill")))
            m_cells[i].fill = Color::fromHex(o.value(QStringLiteral("fill")).toString());
        if (o.contains(QStringLiteral("color")))
            m_cells[i].textColor = Color::fromHex(o.value(QStringLiteral("color")).toString());
        m_cells[i].bold = o.value(QStringLiteral("bold")).toBool();
        m_cells[i].align = std::clamp(o.value(QStringLiteral("align")).toInt(), 0, 3);
        m_cells[i].valign = std::clamp(o.value(QStringLiteral("valign")).toInt(), 0, 2);
        m_cells[i].rotate = o.value(QStringLiteral("rotate")).toInt() == 90 ? 90 : 0;
        m_cells[i].numberFormat = o.value(QStringLiteral("format")).toString();
        m_cells[i].hasCached = o.contains(QStringLiteral("cached"));
        m_cells[i].cached = o.value(QStringLiteral("cached")).toString();
        m_cells[i].sizePt = o.value(QStringLiteral("size")).toDouble();
        m_cells[i].wrap = o.value(QStringLiteral("wrap")).toBool(true);
        const QJsonArray borders = o.value(QStringLiteral("borders")).toArray();
        for (int k = 0; k < 4 && k < borders.size(); ++k)
            m_cells[i].borders[std::size_t(k)] = validBorder(borders[k].toInt());
        m_cells[i].rowSpan = std::max(1, o.value(QStringLiteral("rowSpan")).toInt(1));
        m_cells[i].colSpan = std::max(1, o.value(QStringLiteral("colSpan")).toInt(1));
        m_cells[i].chip = o.value(QStringLiteral("chip")).toBool();
        m_cells[i].picture = o.value(QStringLiteral("picture")).toBool();
        m_cells[i].image = o.value(QStringLiteral("imageKey")).toString();
    }
    m_format = CharFormat(in.value(QStringLiteral("font")).toString(QStringLiteral("Arial")), in.value(QStringLiteral("size")).toDouble(10.0));
    m_link = in.value(QStringLiteral("link")).toString();
    m_linkSheet = in.value(QStringLiteral("linkSheet")).toString();
    m_margin = in.value(QStringLiteral("margin")).toDouble(kCellMargin);
    m_rules.clear();
    for (const QJsonValue& v : in.value(QStringLiteral("rules")).toArray()) {
        const QJsonObject o = v.toObject();
        const QJsonArray range = o.value(QStringLiteral("range")).toArray();
        Rule r;
        r.range = QRect(range.at(0).toInt(), range.at(1).toInt(), range.at(2).toInt(), range.at(3).toInt());
        r.formula = o.value(QStringLiteral("formula")).toString();
        if (o.contains(QStringLiteral("fill")))
            r.fill = Color::fromHex(o.value(QStringLiteral("fill")).toString());
        if (o.contains(QStringLiteral("color")))
            r.color = Color::fromHex(o.value(QStringLiteral("color")).toString());
        r.bold = o.value(QStringLiteral("bold")).toBool();
        m_rules << r;
    }
    m_viewFirst = in.value(QStringLiteral("viewFirst")).toInt();
    m_viewCount = in.value(QStringLiteral("viewCount")).toInt();
    // ältere Dateien: nur «viewHeader» (erste Zeile steht oder nicht)
    m_headRows = in.contains(QStringLiteral("headRows")) ? in.value(QStringLiteral("headRows")).toInt()
                                                         : (in.value(QStringLiteral("viewHeader")).toBool(true) ? 1 : 0);
    m_viewFirstCol = in.value(QStringLiteral("viewFirstCol")).toInt();
    m_viewColCount = in.value(QStringLiteral("viewColCount")).toInt();
    m_headCols = in.value(QStringLiteral("headCols")).toInt();
    m_look = Look();
    if (const QJsonObject look = in.value(QStringLiteral("look")).toObject(); !look.isEmpty()) {
        m_look.accent = Color::fromHex(look.value(QStringLiteral("accent")).toString());
        m_look.titleRows = std::clamp(look.value(QStringLiteral("titleRows")).toInt(), 0, 50);
        m_look.headerRows = std::clamp(look.value(QStringLiteral("headerRows")).toInt(), 0, 50);
        m_look.bands = look.value(QStringLiteral("bands")).toBool();
        m_look.totalRows = std::clamp(look.value(QStringLiteral("totalRows")).toInt(), 0, 50);
        m_look.firstColumn = look.value(QStringLiteral("firstColumn")).toBool();
        m_look.radius = std::clamp(look.value(QStringLiteral("radius")).toDouble(), 0.0, 50.0);
        const QString lines = look.value(QStringLiteral("lines")).toString();
        static const char* const names[] = {"all", "rows", "frameRows", "header", "none"};
        for (int k = 0; k < 5; ++k)
            if (lines == QLatin1String(names[k]))
                m_look.lines = Lines(k);
    }
    invalidate();
}

} // namespace vek
