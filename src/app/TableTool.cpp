#include "TableTool.h"
#include "ViewportDialog.h"

#include "Canvas.h"
#include "Options.h"
#include "Serialization.h"
#include "SpreadsheetImport.h"
#include "TableFormula.h"

#include <QApplication>
#include <QClipboard>
#include <QColorDialog>
#include <QGuiApplication>
#include <QKeyEvent>
#include <QMenu>
#include <QMimeData>
#include <QMouseEvent>
#include <QPainter>
#include <QWheelEvent>

#include <utility>

namespace vek {

TableTool::TableTool(Canvas& canvas) : Tool(canvas)
{
    m_follow = QObject::connect(&canvas.editor(), &Editor::documentChanged, &canvas, [this] { followDocument(); });
}

TableTool::~TableTool()
{
    QObject::disconnect(m_follow);
}

namespace {

std::unique_ptr<TableObject> cloneTable(const TableObject& t)
{
    std::unique_ptr<Node> copy = serial::fromJson(serial::toJson(t), serial::Ids::Keep);
    return std::unique_ptr<TableObject>(static_cast<TableObject*>(copy.release()));
}

} // namespace

bool TableTool::releasesShortcut(const QKeyEvent* event) const
{
    // Tabelle > Zellen verbinden; Strg+B/L/E/R formatiert das Werkzeug selbst
    return editing() && (event->modifiers() & Qt::ControlModifier) && event->key() == Qt::Key_M;
}

void TableTool::followDocument()
{
    if (!m_proto || !m_base)
        return;
    const auto* current = m_canvas.editor().document().findAs<TableObject>(m_target);
    if (!current) {
        // Tabelle weg (z.B. rückgängig gemacht): Bearbeitung ohne Übernahme beenden
        m_proto.reset();
        m_base.reset();
        m_target = 0;
        m_canvas.setHiddenObject(0);
        m_canvas.update();
        return;
    }
    if (current->sameContent(*m_base) && current->transform() == m_base->transform() && current->style() == m_base->style())
        return;
    std::unique_ptr<TableObject> fresh = cloneTable(*current);
    fresh->mergeEditsFrom(*m_base, *m_proto);
    m_base = cloneTable(*current);
    m_proto = std::move(fresh);
    m_row = std::clamp(m_row, 0, m_proto->rows() - 1);
    m_col = std::clamp(m_col, 0, m_proto->columns() - 1);
    m_anchorRow = std::clamp(m_anchorRow, 0, m_proto->rows() - 1);
    m_anchorCol = std::clamp(m_anchorCol, 0, m_proto->columns() - 1);
    m_canvas.update();
}

void TableTool::activate()
{
    m_canvas.setCursor(Qt::CrossCursor);
}

void TableTool::deactivate()
{
    finishEditing();
    m_dragging = false;
    m_snap = SnapResult();
}

QPointF TableTool::snapped(const QPointF& doc)
{
    m_snap = SnapEngine(m_canvas).snap(doc);
    return m_snap.snapped() ? m_snap.point : doc;
}

void TableTool::beginEditing(NodeId table, int row, int column)
{
    const auto* original = m_canvas.editor().document().findAs<TableObject>(table);
    if (!original || m_canvas.editor().isLocked(table))
        return;
    if (m_target != table) {
        finishEditing();
        m_proto = cloneTable(*original);
        m_base = cloneTable(*original);
        m_target = table;
        m_canvas.setHiddenObject(table);
    }
    m_row = std::clamp(row, 0, m_proto->rows() - 1);
    m_col = std::clamp(column, 0, m_proto->columns() - 1);
    m_anchorRow = m_row;
    m_anchorCol = m_col;
    m_contentSelected = false; // wie in Calc: Schreibmarke am Ende des Inhalts
    m_canvas.update();
}

QString TableTool::currentText() const
{
    return m_proto ? m_proto->cell(m_row, m_col).text : QString();
}

bool TableTool::wantsReference() const
{
    if (!m_proto)
        return false;
    const QString text = currentText();
    if (!text.startsWith(u'='))
        return false;
    if (!m_lastReference.isEmpty() && text.endsWith(m_lastReference))
        return true; // ein anderer Klick ersetzt den eben eingefügten Bezug
    const QString trimmed = text.trimmed();
    return QStringLiteral("=(;,+-*/^:").contains(trimmed.back());
}

void TableTool::updateReference(int row, int column)
{
    m_pointRow2 = row;
    m_pointCol2 = column;
    m_lastReference = tablecalc::rangeName(m_pointRow, m_pointCol, m_pointRow2, m_pointCol2);
    m_proto->setCellText(m_row, m_col, m_pointPrefix + m_lastReference);
    m_canvas.update();
}

TableObject::Range TableTool::selection() const
{
    if (!m_proto)
        return {};
    TableObject::Range r{std::min(m_row, m_anchorRow), std::min(m_col, m_anchorCol), std::max(m_row, m_anchorRow),
                         std::max(m_col, m_anchorCol)};
    // Verbundene Zellen ganz einschliessen
    bool grown = true;
    while (grown) {
        grown = false;
        for (int row = r.row0; row <= r.row1; ++row)
            for (int col = r.col0; col <= r.col1; ++col) {
                const auto [ar, ac] = m_proto->anchorOf(row, col);
                const TableObject::Cell a = m_proto->cell(ar, ac);
                const TableObject::Range span{ar, ac, ar + a.rowSpan - 1, ac + a.colSpan - 1};
                if (span.row0 < r.row0 || span.col0 < r.col0 || span.row1 > r.row1 || span.col1 > r.col1) {
                    r = {std::min(r.row0, span.row0), std::min(r.col0, span.col0), std::max(r.row1, span.row1), std::max(r.col1, span.col1)};
                    grown = true;
                }
            }
    }
    return r;
}

void TableTool::selectRange(const TableObject::Range& range)
{
    if (!m_proto)
        return;
    m_anchorRow = std::clamp(range.row0, 0, m_proto->rows() - 1);
    m_anchorCol = std::clamp(range.col0, 0, m_proto->columns() - 1);
    m_row = std::clamp(range.row1, 0, m_proto->rows() - 1);
    m_col = std::clamp(range.col1, 0, m_proto->columns() - 1);
    m_canvas.update();
}

void TableTool::finishEditing()
{
    if (!m_proto)
        return;
    Editor& ed = m_canvas.editor();
    const std::unique_ptr<TableObject> result = std::move(m_proto);
    m_base.reset();
    const NodeId target = m_target;
    m_target = 0;
    m_canvas.setHiddenObject(0);
    const auto* original = ed.document().findAs<TableObject>(target);
    if (!original)
        return;
    // Zellen, Spaltenbreiten, Zeilenhöhen, Format und Ausschnitt in einem Rückgängig-Schritt
    if (!original->sameContent(*result))
        ed.modifyTable(target, [&result](TableObject& t) { t.copyContentFrom(*result); }, QObject::tr("Tabelle bearbeiten"));
    ed.setSelection({target});
    m_canvas.update();
}

double TableTool::localPerPixelX() const
{
    if (!m_proto)
        return 1.0;
    const QTransform m = m_proto->transform() * m_canvas.viewTransform();
    const double len = std::hypot(m.m11(), m.m12());
    return len > 1e-9 ? 1.0 / len : 1.0;
}

double TableTool::localPerPixelY() const
{
    if (!m_proto)
        return 1.0;
    const QTransform m = m_proto->transform() * m_canvas.viewTransform();
    const double len = std::hypot(m.m21(), m.m22());
    return len > 1e-9 ? 1.0 / len : 1.0;
}

QRectF TableTool::gripRect() const
{
    // unter der Tabelle mittig: ziehen ändert die Anzahl sichtbarer Zeilen
    const QSizeF s = m_proto->size();
    const double w = 44 * localPerPixelX(), h = 9 * localPerPixelY();
    // unter der waagrechten Bildlaufleiste, wenn es eine gibt
    const double below = m_proto->viewColumnCount() > 0 ? 22 : 6;
    return QRectF(s.width() / 2 - w / 2, s.height() + below * localPerPixelY(), w, h);
}

QRectF TableTool::scrollbarRect() const
{
    // rechts neben der Tabelle, über den Zeilen des Ausschnitts (ohne stehende Kopfzeilen)
    const QSizeF s = m_proto->size();
    const double top = m_proto->headerHeight();
    return QRectF(s.width() + 6 * localPerPixelX(), top, 10 * localPerPixelX(), std::max(0.0, s.height() - top));
}

QRectF TableTool::hScrollbarRect() const
{
    // unter der Tabelle, unter den Spalten des Ausschnitts (ohne feste Spalten links)
    const QSizeF s = m_proto->size();
    const double left = m_proto->headerWidth();
    return QRectF(left, s.height() + 6 * localPerPixelY(), std::max(0.0, s.width() - left), 10 * localPerPixelY());
}

void TableTool::revealCurrent()
{
    if (!m_proto)
        return;
    TableObject::Window w = m_proto->window();
    bool moved = false;
    if (!m_proto->rowVisible(m_row)) {
        w.firstRow = m_row < w.firstRow ? m_row : m_row - w.rowCount + 1;
        moved = true;
    }
    if (!m_proto->columnVisible(m_col)) {
        w.firstCol = m_col < w.firstCol ? m_col : m_col - w.colCount + 1;
        moved = true;
    }
    if (moved)
        m_proto->setWindow(w);
}

TableTool::Hit TableTool::hitTest(const QPointF& doc) const
{
    Hit hit;
    if (!m_proto)
        return hit;
    const QPointF local = m_proto->transform().inverted().map(doc);
    const double px = localPerPixelX(), py = localPerPixelY();
    const QSizeF s = m_proto->size();
    const double headH = ColumnHeaderHeight * py, headW = RowHeaderWidth * px;
    if (m_proto->rows() > 1 && gripRect().adjusted(-3 * px, -3 * py, 3 * px, 3 * py).contains(local))
        return {Hit::Grip, -1};
    if (m_proto->viewCount() > 0 && scrollbarRect().adjusted(-2 * px, 0, 2 * px, 0).contains(local))
        return {Hit::Scrollbar, -1};
    if (m_proto->viewColumnCount() > 0 && hScrollbarRect().adjusted(0, -2 * py, 0, 2 * py).contains(local))
        return {Hit::HScrollbar, -1};
    const bool inColumns = local.x() >= -headW && local.x() <= s.width() + 3 * px;
    const bool inRows = local.y() >= -headH && local.y() <= s.height() + 3 * py;
    // Spaltenkanten: im Kopf oder auf der Gitterlinie in der Tabelle
    if (inRows && local.x() >= 0) {
        double x = 0;
        for (int c = 0; c < m_proto->columns(); ++c) {
            if (!m_proto->columnVisible(c))
                continue;
            x += m_proto->columnWidths()[c];
            if (std::abs(local.x() - x) <= 3 * px)
                return {Hit::ColumnEdge, c};
        }
    }
    if (inColumns && local.y() >= 0) {
        double y = 0;
        for (int r = 0; r < m_proto->rows(); ++r) {
            if (!m_proto->rowVisible(r))
                continue;
            y += m_proto->rowHeights()[r];
            if (std::abs(local.y() - y) <= 3 * py)
                return {Hit::RowEdge, r};
        }
    }
    if (local.y() < 0 && local.y() >= -headH && local.x() < 0 && local.x() >= -headW)
        return {Hit::Corner, -1};
    if (local.y() < 0 && local.y() >= -headH && local.x() >= 0 && local.x() <= s.width()) {
        const auto [r, c] = m_proto->cellAt(QPointF(local.x(), 0.01));
        Q_UNUSED(r);
        return {Hit::ColumnHeader, c};
    }
    if (local.x() < 0 && local.x() >= -headW && local.y() >= 0 && local.y() <= s.height()) {
        const auto [r, c] = m_proto->cellAt(QPointF(0.01, local.y()));
        Q_UNUSED(c);
        return {Hit::RowHeader, r};
    }
    return hit;
}

void TableTool::updateHoverCursor(const QPointF& doc)
{
    switch (hitTest(doc).kind) {
    case Hit::ColumnEdge:
        m_canvas.setCursor(Qt::SplitHCursor);
        break;
    case Hit::RowEdge:
    case Hit::Grip:
        m_canvas.setCursor(Qt::SplitVCursor);
        break;
    case Hit::ColumnHeader:
    case Hit::RowHeader:
    case Hit::Corner:
    case Hit::Scrollbar:
        m_canvas.setCursor(Qt::PointingHandCursor);
        break;
    default:
        m_canvas.setCursor(m_proto && m_proto->cellAt(m_proto->transform().inverted().map(doc)).first >= 0 ? Qt::IBeamCursor : Qt::CrossCursor);
    }
}

void TableTool::formatSelection(int bold, int align, int valign)
{
    if (!m_proto)
        return;
    const TableObject::Range sel = selection();
    for (int r = sel.row0; r <= sel.row1; ++r)
        for (int c = sel.col0; c <= sel.col1; ++c) {
            if (m_proto->isCovered(r, c))
                continue;
            const TableObject::Cell cell = m_proto->cell(r, c);
            m_proto->setCellFormat(r, c, bold < 0 ? cell.bold : bold == 1, align < 0 ? cell.align : align, valign < 0 ? cell.valign : valign);
        }
    m_canvas.update();
}

void TableTool::fillFormatMenu(QMenu* menu, int parts, bool flat)
{
    if (!m_proto)
        return;
    const TableObject::Cell here = m_proto->cell(m_row, m_col);
    // Aktionen wirken auf den markierten Bereich; nach Ende der Bearbeitung nichts mehr tun
    auto act = [this](auto fn) {
        return [this, fn] {
            if (m_proto) {
                fn();
                m_canvas.update();
            }
        };
    };
    auto forSelection = [this](auto fn) {
        const TableObject::Range sel = selection();
        for (int r = sel.row0; r <= sel.row1; ++r)
            for (int c = sel.col0; c <= sel.col1; ++c)
                if (!m_proto->isCovered(r, c))
                    fn(r, c);
    };
    auto sub = [menu, flat](const QString& title) { return flat ? menu : menu->addMenu(title); };
    auto separate = [menu]() {
        if (!menu->actions().isEmpty() && !menu->actions().last()->isSeparator())
            menu->addSeparator();
    };

    if (parts & FormatNumber) {
        // Zahlenformat wie in Excel (ganze Spalte: Spaltenkopf anklicken). Die Beispiele in der Schreibweise der Region,
        // so wie die Zelle sie zeigen wird (de-CH 1’234.50, de-DE 1.234,50)
        QMenu* number = sub(QObject::tr("&Zahlenformat"));
        auto sample = [](double x, const QString& code) {
            tablecalc::Value v;
            v.kind = tablecalc::Value::Kind::Number;
            v.number = x;
            return tablecalc::formatValue(v, code);
        };
        const std::pair<QString, QString> formats[] = {
            {QObject::tr("Standard"), QString()},
            {QObject::tr("Zahl (%1)").arg(sample(1234, QStringLiteral("n:0:0"))), QStringLiteral("n:0:0")},
            {QObject::tr("Zahl (%1)").arg(sample(1234.5, QStringLiteral("n:2:0"))), QStringLiteral("n:2:0")},
            {QObject::tr("Zahl mit Tausendertrennzeichen (%1)").arg(sample(1234.5, QStringLiteral("n:2:1"))), QStringLiteral("n:2:1")},
            {QObject::tr("Prozent (%1)").arg(sample(0.15, QStringLiteral("p:0"))), QStringLiteral("p:0")},
            {QObject::tr("Prozent (%1)").arg(sample(0.155, QStringLiteral("p:1"))), QStringLiteral("p:1")},
            {QObject::tr("Währung CHF (%1)").arg(sample(1234.5, QStringLiteral("c:2:CHF"))), QStringLiteral("c:2:CHF")},
            {QObject::tr("Währung Euro (%1)").arg(sample(1234.5, QStringLiteral("c:2:EUR"))), QStringLiteral("c:2:EUR")},
            {QObject::tr("Währung Dollar (%1)").arg(sample(1234.5, QStringLiteral("c:2:USD"))), QStringLiteral("c:2:USD")},
            {QObject::tr("Uhrzeit (8:45)"), QStringLiteral("t:hm")},
            {QObject::tr("Uhrzeit mit Sekunden (8:45:30)"), QStringLiteral("t:hms")},
            {QObject::tr("Datum (28.11.2026)"), QStringLiteral("d:dmy")},
            {QObject::tr("Datum kurz (28.11.26)"), QStringLiteral("d:dmyy")},
            {QObject::tr("Datum lang (28. November 2026)"), QStringLiteral("d:long")},
            {QObject::tr("Datum mit Wochentag (Samstag, 28.11.2026)"), QStringLiteral("d:wd")},
            {QObject::tr("Text"), QStringLiteral("x")}};
        for (const auto& [label, code] : formats) {
            QAction* a = number->addAction(label, act([this, forSelection, code] {
                forSelection([this, code](int r, int c) { m_proto->setCellNumberFormat(r, c, code); });
            }));
            a->setCheckable(true);
            a->setChecked(here.numberFormat == code);
        }
    }
    if (parts & FormatText) {
        separate();
        QAction* bold = menu->addAction(QObject::tr("&Fett"), act([this, here] { formatSelection(here.bold ? 0 : 1, -1, -1); }));
        bold->setCheckable(true);
        bold->setChecked(here.bold);
        bold->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_B));
        QMenu* align = sub(QObject::tr("&Ausrichten"));
        if (flat)
            align->addSeparator();
        const std::pair<QString, int> aligns[] = {{QObject::tr("Automatisch (Zahlen rechts)"), 0}, {QObject::tr("&Links"), 1},
                                                  {QObject::tr("&Zentriert"), 2}, {QObject::tr("&Rechts"), 3}};
        for (const auto& [label, value] : aligns) {
            QAction* a = align->addAction(label, act([this, value] { formatSelection(-1, value, -1); }));
            a->setCheckable(true);
            a->setChecked(here.align == value);
        }
        align->addSeparator();
        const std::pair<QString, int> valigns[] = {{QObject::tr("&Oben"), 0}, {QObject::tr("&Mitte"), 1}, {QObject::tr("&Unten"), 2}};
        for (const auto& [label, value] : valigns) {
            QAction* a = align->addAction(label, act([this, value] { formatSelection(-1, -1, value); }));
            a->setCheckable(true);
            a->setChecked(here.valign == value);
        }
        if (flat)
            align->addSeparator();
        QAction* vertical = menu->addAction(QObject::tr("Text &senkrecht"), act([this, forSelection, here] {
            forSelection([this, here](int r, int c) { m_proto->setCellRotation(r, c, here.rotate == 90 ? 0 : 90); });
        }));
        vertical->setCheckable(true);
        vertical->setChecked(here.rotate == 90);
    }
    if (parts & FormatBorders) {
        separate();
        QMenu* borders = sub(QObject::tr("&Rahmen"));
        auto frame = [this, act](int code, bool outer, bool inner, int onlySide) {
            return act([this, code, outer, inner, onlySide] {
                const TableObject::Range sel = selection();
                for (int r = sel.row0; r <= sel.row1; ++r)
                    for (int c = sel.col0; c <= sel.col1; ++c) {
                        const bool edge[4] = {r == sel.row0, c == sel.col1, r == sel.row1, c == sel.col0};
                        for (int side = 0; side < 4; ++side) {
                            if (onlySide >= 0 && side != onlySide)
                                continue;
                            if (onlySide >= 0 ? edge[side] : (edge[side] ? outer : inner))
                                m_proto->setCellBorder(r, c, side, code);
                        }
                    }
            });
        };
        borders->addAction(QObject::tr("Aussen &dünn"), frame(2, true, false, -1));
        borders->addAction(QObject::tr("Aussen &mittel"), frame(3, true, false, -1));
        borders->addAction(QObject::tr("Aussen &kräftig"), frame(4, true, false, -1));
        borders->addAction(QObject::tr("&Alle Linien dünn"), frame(2, true, true, -1));
        borders->addAction(QObject::tr("Alle Linien m&ittel"), frame(3, true, true, -1));
        borders->addSeparator();
        borders->addAction(QObject::tr("&Oben kräftig"), frame(4, true, false, 0));
        borders->addAction(QObject::tr("&Unten kräftig"), frame(4, true, false, 2));
        borders->addAction(QObject::tr("&Links kräftig"), frame(4, true, false, 3));
        borders->addAction(QObject::tr("&Rechts kräftig"), frame(4, true, false, 1));
        borders->addSeparator();
        borders->addAction(QObject::tr("&Keine Linien"), frame(1, true, true, -1));
        borders->addAction(QObject::tr("&Gitter wie die Tabelle"), frame(0, true, true, -1));
    }
    if (parts & FormatColors) {
        separate();
        menu->addAction(QObject::tr("&Hintergrundfarbe …"), [this, here] {
            const QColor c = QColorDialog::getColor(here.fill ? here.fill->toQColor() : QColor(Qt::white), &m_canvas, QObject::tr("Hintergrundfarbe"));
            if (c.isValid() && m_proto)
                paletteColor(Color::fromQColor(c), true);
        });
        menu->addAction(QObject::tr("&Schriftfarbe …"), [this, here] {
            const QColor c = QColorDialog::getColor(here.textColor ? here.textColor->toQColor() : QColor(Qt::black), &m_canvas, QObject::tr("Schriftfarbe"));
            if (c.isValid() && m_proto)
                paletteColor(Color::fromQColor(c), false);
        });
        menu->addAction(QObject::tr("Farben &entfernen"), act([this] {
            paletteColor(std::nullopt, true);
            paletteColor(std::nullopt, false);
        }));
    }
    if (parts & FormatViewport) {
        separate();
        // grafisch: Vorschau wie in Excel, Bereich mit der Maus markieren
        menu->addAction(QObject::tr("Ausschnitt &festlegen …"), act([this] { editTableWindow(&m_canvas, *m_proto); }));
        menu->addAction(QObject::tr("Nur &markierten Bereich zeigen"), act([this] {
            const TableObject::Range sel = selection();
            TableObject::Window w = m_proto->window();
            // was vor der Markierung liegt, bleibt nur als feste Kopfzeilen/-spalten stehen
            if (sel.row0 < w.headRows)
                w.headRows = 0;
            if (sel.col0 < w.headCols)
                w.headCols = 0;
            const bool wholeRows = sel.col0 == 0 && sel.col1 == m_proto->columns() - 1;
            const bool wholeColumns = sel.row0 == 0 && sel.row1 == m_proto->rows() - 1;
            if (!wholeColumns) {
                w.firstRow = sel.row0;
                w.rowCount = sel.row1 - sel.row0 + 1;
            }
            if (!wholeRows) {
                w.firstCol = sel.col0;
                w.colCount = sel.col1 - sel.col0 + 1;
            }
            m_proto->setWindow(w);
        }));
        QAction* all = menu->addAction(QObject::tr("Alle Zeilen und Spalten zeigen"), act([this] {
            TableObject::Window w = m_proto->window();
            w.rowCount = w.colCount = 0;
            m_proto->setWindow(w);
        }));
        all->setEnabled(m_proto->viewCount() > 0 || m_proto->viewColumnCount() > 0);
        QAction* header = menu->addAction(QObject::tr("Kopfzeile beim Blättern stehen lassen"),
                                          act([this] { m_proto->setViewport(m_proto->viewFirst(), m_proto->viewCount(), !m_proto->viewHeader()); }));
        header->setCheckable(true);
        header->setChecked(m_proto->viewHeader());
    }
}

void TableTool::showContextMenu(const QPoint& global)
{
    if (!m_proto)
        return;
    QMenu menu;
    fillFormatMenu(&menu, FormatAll, false);
    menu.exec(global);
}

bool TableTool::beginEditingSelected(bool wholeTable)
{
    if (m_proto)
        return true;
    const QList<const DrawObject*> objects = m_canvas.editor().selectedObjects();
    const auto* table = objects.size() == 1 ? node_cast<TableObject>(objects.first()) : nullptr;
    if (!table || m_canvas.editor().isLocked(table->id()))
        return false;
    const NodeId id = table->id();
    m_canvas.setTool(ToolId::Table);
    beginEditing(id, 0, 0);
    if (wholeTable && m_proto)
        selectRange({0, 0, m_proto->rows() - 1, m_proto->columns() - 1});
    return m_proto != nullptr;
}

bool TableTool::wheel(QWheelEvent* event, const QPointF& doc)
{
    // Mausrad über einer Tabelle mit Ausschnitt: Zeilen blättern; Umschalt oder waagrechtes Rad: Spalten
    if (!m_proto || (m_proto->viewCount() <= 0 && m_proto->viewColumnCount() <= 0))
        return false;
    const QPointF local = m_proto->transform().inverted().map(doc);
    const QSizeF s = m_proto->size();
    if (local.x() < 0 || local.y() < 0 || local.x() > s.width() + 20 * localPerPixelX() || local.y() > s.height() + 20 * localPerPixelY())
        return false;
    const QPoint delta = event->angleDelta();
    const bool sideways = (event->modifiers() & Qt::ShiftModifier) || std::abs(delta.x()) > std::abs(delta.y());
    const int amount = sideways ? (std::abs(delta.x()) > std::abs(delta.y()) ? delta.x() : delta.y()) : delta.y();
    if (amount == 0)
        return false;
    TableObject::Window w = m_proto->window();
    if (sideways && w.colCount > 0)
        w.firstCol += amount > 0 ? -1 : 1;
    else if (!sideways && w.rowCount > 0)
        w.firstRow += amount > 0 ? -3 : 3;
    else
        return false;
    m_proto->setWindow(w);
    m_canvas.update();
    return true;
}

void TableTool::step(int direction)
{
    if (!m_proto)
        return;
    m_contentSelected = false;
    const int cols = m_proto->columns();
    const int count = m_proto->rows() * cols;
    // Tabulatorreihenfolge: 0 = links nach rechts, 1 = rechts nach links (je von oben nach unten)
    const bool rightToLeft = Options::instance().integer(QStringLiteral("ws/tools/table/tabOrder")) == 1;
    int index = m_row * cols + (rightToLeft ? cols - 1 - m_col : m_col);
    // Verdeckte Zellen verbundener Bereiche überspringen
    for (int guard = 0; guard < count; ++guard) {
        index = ((index + direction) % count + count) % count;
        m_row = index / cols;
        m_col = rightToLeft ? cols - 1 - index % cols : index % cols;
        if (!m_proto->isCovered(m_row, m_col))
            break;
    }
    m_anchorRow = m_row;
    m_anchorCol = m_col;
    m_lastReference.clear();
    revealCurrent();
    m_canvas.update();
}

void TableTool::mousePress(QMouseEvent* event, const QPointF& doc)
{
    m_contentSelected = false; // ein Klick hebt die Markierung des Zellinhalts auf
    if (event->button() == Qt::RightButton && m_proto) {
        const auto [r, c] = m_proto->cellAt(m_proto->transform().inverted().map(doc));
        if (r >= 0) {
            if (!selection().contains(r, c)) {
                m_row = m_anchorRow = r;
                m_col = m_anchorCol = c;
            }
            m_canvas.update();
            showContextMenu(event->globalPosition().toPoint());
            return;
        }
    }
    if (event->button() != Qt::LeftButton)
        return;
    if (m_proto) {
        const Hit hit = hitTest(doc);
        const QPointF local = m_proto->transform().inverted().map(doc);
        switch (hit.kind) {
        case Hit::ColumnEdge:
            m_drag = hit;
            m_dragStartLocal = local.x();
            m_dragStartSize = m_proto->columnWidths()[hit.index];
            return;
        case Hit::RowEdge:
            m_drag = hit;
            m_dragStartLocal = local.y();
            m_dragStartSize = m_proto->rowHeights()[hit.index];
            return;
        case Hit::Grip:
        case Hit::Scrollbar:
            m_drag = hit;
            m_dragStartLocal = local.y();
            m_dragStartFirst = m_proto->viewFirst();
            return;
        case Hit::HScrollbar:
            m_drag = hit;
            m_dragStartLocal = local.x();
            m_dragStartFirst = m_proto->viewFirstColumn();
            return;
        case Hit::ColumnHeader:
            // ganze Spalte markieren (Umschalt: bis hierher erweitern)
            if (!(event->modifiers() & Qt::ShiftModifier))
                m_anchorCol = hit.index;
            m_anchorRow = 0;
            m_col = hit.index;
            m_row = m_proto->rows() - 1;
            m_canvas.update();
            return;
        case Hit::RowHeader:
            if (!(event->modifiers() & Qt::ShiftModifier))
                m_anchorRow = hit.index;
            m_anchorCol = 0;
            m_row = hit.index;
            m_col = m_proto->columns() - 1;
            m_canvas.update();
            return;
        case Hit::Corner:
            selectRange({0, 0, m_proto->rows() - 1, m_proto->columns() - 1});
            return;
        case Hit::None:
            break;
        }
    }
    Editor& ed = m_canvas.editor();
    const double tolerance = m_canvas.pixelsToDoc(3.0);
    // In der bearbeiteten Tabelle: nur die Zelle wechseln
    if (m_proto) {
        const auto [r, c] = m_proto->cellAt(m_proto->transform().inverted().map(doc));
        if (r >= 0 && wantsReference() && (r != m_row || c != m_col || !m_lastReference.isEmpty())) {
            // Formel: Bezug einsetzen statt die Zelle zu wechseln
            QString text = currentText();
            if (!m_lastReference.isEmpty() && text.endsWith(m_lastReference))
                text.chop(m_lastReference.size());
            m_pointPrefix = text;
            m_pointRow = r;
            m_pointCol = c;
            m_pointing = true;
            updateReference(r, c);
            return;
        }
        if (r >= 0) {
            m_lastReference.clear();
            m_row = r;
            m_col = c;
            if (!(event->modifiers() & Qt::ShiftModifier)) {
                m_anchorRow = r;
                m_anchorCol = c;
            }
            m_selecting = true;
            m_canvas.update();
            return;
        }
    }
    if (const auto* table = node_cast<TableObject>(ed.objectAt(doc, tolerance))) {
        const auto [r, c] = table->cellAt(table->transform().inverted().map(doc));
        if (r >= 0) {
            beginEditing(table->id(), r, c);
            m_selecting = true; // gleich weiterziehen markiert einen Bereich
            return;
        }
    }
    finishEditing();
    m_dragging = true;
    m_start = m_current = snapped(doc);
}

void TableTool::mouseMove(QMouseEvent* event, const QPointF& doc)
{
    if (m_proto && m_drag.kind != Hit::None) {
        const QPointF local = m_proto->transform().inverted().map(doc);
        if (m_drag.kind == Hit::ColumnEdge) {
            m_proto->setColumnWidth(m_drag.index, m_dragStartSize + local.x() - m_dragStartLocal);
        } else if (m_drag.kind == Hit::RowEdge) {
            m_proto->setRowHeight(m_drag.index, m_dragStartSize + local.y() - m_dragStartLocal);
        } else if (m_drag.kind == Hit::Grip) {
            // so viele Zeilen ab der ersten sichtbaren, wie bis zur Maus Platz haben
            const int heads = m_proto->headerRows();
            const int first = m_proto->viewCount() > 0 ? m_proto->viewFirst() : heads;
            double y = 0;
            for (int r = 0; r < std::min(heads, first); ++r)
                y += m_proto->rowHeights().value(r);
            int count = 0;
            for (int r = first; r < m_proto->rows() && y + m_proto->rowHeights()[r] * 0.5 < local.y(); ++r) {
                y += m_proto->rowHeights()[r];
                ++count;
            }
            m_proto->setRowView(first, std::max(1, count), heads);
        } else if (m_drag.kind == Hit::Scrollbar) {
            const QRectF bar = scrollbarRect();
            const int lowest = m_proto->headerRows();
            const int total = std::max(1, m_proto->rows() - lowest);
            const double perRow = bar.height() / total;
            if (perRow > 0)
                m_proto->setRowView(m_dragStartFirst + int(std::lround((local.y() - m_dragStartLocal) / perRow)), m_proto->viewCount(), lowest);
        } else if (m_drag.kind == Hit::HScrollbar) {
            const QRectF bar = hScrollbarRect();
            const int lowest = m_proto->headerColumns();
            const int total = std::max(1, m_proto->columns() - lowest);
            const double perColumn = bar.width() / total;
            if (perColumn > 0)
                m_proto->setColumnView(m_dragStartFirst + int(std::lround((local.x() - m_dragStartLocal) / perColumn)), m_proto->viewColumnCount(),
                                       lowest);
        }
        m_canvas.update();
        return;
    }
    if (m_proto && !(event->buttons() & Qt::LeftButton))
        updateHoverCursor(doc);
    if (m_pointing && m_proto) {
        const auto [r, c] = m_proto->cellAt(m_proto->transform().inverted().map(doc));
        if (r >= 0 && (r != m_pointRow2 || c != m_pointCol2))
            updateReference(r, c);
        return;
    }
    if (m_selecting && m_proto) {
        // Ziehen über Zellen markiert einen Bereich
        const auto [r, c] = m_proto->cellAt(m_proto->transform().inverted().map(doc));
        if (r >= 0 && (r != m_row || c != m_col)) {
            m_row = r;
            m_col = c;
            m_canvas.update();
        }
        return;
    }
    m_current = snapped(doc);
    m_canvas.update();
}

void TableTool::mouseRelease(QMouseEvent* event, const QPointF& doc)
{
    m_selecting = false;
    m_pointing = false;
    if (m_drag.kind != Hit::None) {
        m_drag = Hit();
        return;
    }
    if (event->button() != Qt::LeftButton || !m_dragging)
        return;
    m_dragging = false;
    m_current = snapped(doc);
    m_snap = SnapResult();
    const QRectF r = QRectF(m_start, m_current).normalized();
    m_canvas.update();
    const double minSize = m_canvas.pixelsToDoc(2.0);
    if (r.width() < minSize || r.height() < minSize)
        return;
    const Options& o = Options::instance();
    auto table = std::make_unique<TableObject>(r.size(), std::max(1, o.integer(QStringLiteral("ws/tools/table/rows"))),
                                               std::max(1, o.integer(QStringLiteral("ws/tools/table/cols"))));
    table->setTransform(QTransform::fromTranslate(r.left(), r.top()));
    Editor& ed = m_canvas.editor();
    const NodeId id = ed.addObject(std::move(table), QObject::tr("Tabelle erstellen"));
    // gleich in die erste Zelle schreiben (wie in Word); ein Klick wechselt die Zelle
    if (id != InvalidNodeId)
        beginEditing(id, 0, 0);
}

bool TableTool::keyPress(QKeyEvent* e)
{
    if (!m_proto) {
        // ohne Bearbeitung: Esc zurück zum Auswahlwerkzeug (Video 61: das Tabellenwerkzeug blieb aktiv)
        if (e->key() == Qt::Key_Escape) {
            m_canvas.setTool(ToolId::Pick);
            return true;
        }
        return false;
    }
    if (e->matches(QKeySequence::SelectAll)) {
        // ganzer Inhalt der Zelle (nicht alle Objekte); die nächste Eingabe ersetzt ihn
        m_contentSelected = !currentText().isEmpty();
        m_canvas.update();
        return true;
    }
    if (e->key() == Qt::Key_Shift || e->key() == Qt::Key_Control || e->key() == Qt::Key_Alt || e->key() == Qt::Key_Meta)
        return false; // Umschalttasten allein lassen die Markierung stehen
    if (e->matches(QKeySequence::Paste)) {
        if (std::exchange(m_contentSelected, false))
            m_proto->setCellText(m_row, m_col, QString());
        pasteClipboard();
        return true;
    }
    if (e->modifiers() & Qt::ControlModifier) {
        // wie in Office: Strg+B fett, Strg+L/E/R links/zentriert/rechts
        switch (e->key()) {
        case Qt::Key_B:
            formatSelection(m_proto->cell(m_row, m_col).bold ? 0 : 1, -1, -1);
            return true;
        case Qt::Key_L:
            formatSelection(-1, 1, -1);
            return true;
        case Qt::Key_E:
            formatSelection(-1, 2, -1);
            return true;
        case Qt::Key_R:
            formatSelection(-1, 3, -1);
            return true;
        default:
            break;
        }
    }
    QString text = m_proto->cell(m_row, m_col).text;
    m_lastReference.clear(); // nach einer Taste fügt ein Klick wieder einen neuen Bezug an
    // Markierter Inhalt: Eingabe, Rückschritt und Entf ersetzen ihn; Bewegen und Esc lassen ihn stehen
    const bool replace = std::exchange(m_contentSelected, false);
    if (replace)
        text.clear();
    switch (e->key()) {
    case Qt::Key_Escape:
        // Bearbeitung abschliessen und zurück zum Auswahlwerkzeug; die Tabelle bleibt ausgewählt
        finishEditing();
        m_canvas.setTool(ToolId::Pick);
        return true;
    case Qt::Key_Tab:
    case Qt::Key_Backtab:
        if (e->key() == Qt::Key_Backtab || (e->modifiers() & Qt::ShiftModifier)) {
            step(-1);
        } else if (Options::instance().integer(QStringLiteral("ws/tools/table/tabMode")) == 1) {
            step(1);
        } else {
            m_proto->setCellText(m_row, m_col, text + QLatin1Char('\t'));
            m_canvas.update();
        }
        return true;
    case Qt::Key_Left:
        step(-1);
        return true;
    case Qt::Key_Right:
        step(1);
        return true;
    case Qt::Key_Up:
        m_row = m_proto->anchorOf((m_row + m_proto->rows() - 1) % m_proto->rows(), m_col).first;
        m_anchorRow = m_row;
        m_anchorCol = m_col;
        revealCurrent();
        m_canvas.update();
        return true;
    case Qt::Key_Down: {
        const TableObject::Cell here = m_proto->cell(m_row, m_col);
        m_row = m_proto->anchorOf((m_row + std::max(1, here.rowSpan)) % m_proto->rows(), m_col).first;
        m_anchorRow = m_row;
        m_anchorCol = m_col;
        revealCurrent();
        m_canvas.update();
        return true;
    }
    case Qt::Key_Backspace:
        if (replace || !text.isEmpty()) {
            if (!replace)
                text.chop(1);
            m_proto->setCellText(m_row, m_col, text);
            m_canvas.update();
        }
        return true;
    case Qt::Key_Delete:
        m_proto->setCellText(m_row, m_col, QString());
        m_canvas.update();
        return true;
    case Qt::Key_Return:
    case Qt::Key_Enter:
        if (e->modifiers() & (Qt::ShiftModifier | Qt::AltModifier)) {
            // Zeilenumbruch in der Zelle
            m_proto->setCellText(m_row, m_col, text + QLatin1Char('\n'));
        } else {
            // wie in Excel: Eingabe abschliessen, eine Zelle nach unten
            const TableObject::Cell here = m_proto->cell(m_row, m_col);
            const int below = m_row + std::max(1, here.rowSpan);
            if (below < m_proto->rows())
                m_row = m_proto->anchorOf(below, m_col).first;
            m_anchorRow = m_row;
            m_anchorCol = m_col;
        }
        m_canvas.update();
        return true;
    default:
        break;
    }
    const QString typed = e->text();
    if (typed.isEmpty() || !typed.at(0).isPrint() || (e->modifiers() & Qt::ControlModifier))
        return false;
    m_proto->setCellText(m_row, m_col, text + typed);
    m_canvas.update();
    return true;
}

void TableTool::pasteCells(const QList<QStringList>& rows)
{
    if (!m_proto || rows.isEmpty())
        return;
    if (rows.size() == 1 && rows.first().size() == 1) {
        m_proto->setCellText(m_row, m_col, m_proto->cell(m_row, m_col).text + rows.first().first());
        m_canvas.update();
        return;
    }
    int width = 0;
    for (const QStringList& r : rows)
        width = std::max(width, int(r.size()));
    m_proto->pasteValues(rows, m_row, m_col);
    // eingefügten Bereich markieren
    m_anchorRow = m_row + int(rows.size()) - 1;
    m_anchorCol = m_col + width - 1;
    m_canvas.update();
}

void TableTool::pasteClipboard()
{
    const QMimeData* mime = QGuiApplication::clipboard()->mimeData();
    if (!mime || !mime->hasText())
        return;
    QString text = mime->text();
    // Excel und Calc schliessen mit einem Zeilenende ab
    while (text.endsWith(QLatin1Char('\n')) || text.endsWith(QLatin1Char('\r')))
        text.chop(1);
    if (!text.contains(QLatin1Char('\t')) && !text.contains(QLatin1Char('\n'))) {
        pasteCells({{text}});
        return;
    }
    pasteCells(sheet::readTsv(text).rows);
}

bool TableTool::paletteColor(const std::optional<Color>& color, bool fill)
{
    // Linksklick: Hintergrund, Rechtsklick: Schriftfarbe der aktuellen Zelle bzw. der markierten Zellen
    if (!m_proto)
        return false;
    const TableObject::Range sel = selection();
    for (int r = sel.row0; r <= sel.row1; ++r)
        for (int c = sel.col0; c <= sel.col1; ++c) {
            if (fill)
                m_proto->setCellFill(r, c, color);
            else
                m_proto->setCellTextColor(r, c, color);
        }
    m_canvas.update();
    return true;
}

void TableTool::paintHeaders(QPainter& p, const Canvas& canvas, const TableObject& t, const TableObject::Range* sel)
{
    // Kopfleisten wie in Excel: hellgrau, Trennlinien, Buchstaben bzw. Zahlen mittig; markierte Spalten und
    // Zeilen dunkler mit grüner Kante zur Tabelle
    p.save();
    p.setRenderHint(QPainter::Antialiasing, false);
    const QTransform m = t.transform() * canvas.viewTransform();
    const double sx = std::hypot(m.m11(), m.m12()), sy = std::hypot(m.m21(), m.m22());
    if (sx < 1e-9 || sy < 1e-9) {
        p.restore();
        return;
    }
    const double headH = ColumnHeaderHeight / sy, headW = RowHeaderWidth / sx;
    const QSizeF size = t.size();
    QFont f = canvas.font();
    f.setPointSizeF(std::max(7.0, f.pointSizeF() * 0.9));
    p.setFont(f);
    const QColor face(0xf3, 0xf3, 0xf3), faceSel(0xd2, 0xd2, 0xd2), line(0xc8, 0xc8, 0xc8), ink(0x44, 0x44, 0x44), accent(0x21, 0x73, 0x46);
    auto cellBox = [&](const QRectF& local, bool selected, const QString& label, bool bottomAccent) {
        const QPolygonF poly = m.map(QPolygonF(local));
        p.setPen(QPen(line, 1));
        p.setBrush(selected ? faceSel : face);
        p.drawPolygon(poly);
        if (selected) {
            p.setPen(QPen(accent, 2));
            if (bottomAccent)
                p.drawLine(poly[3], poly[2]);
            else
                p.drawLine(poly[1], poly[2]);
        }
        p.setPen(selected ? accent.darker(130) : ink);
        if (!label.isEmpty())
            p.drawText(poly.boundingRect(), Qt::AlignCenter, label);
    };
    double x = 0;
    for (int c = 0; c < t.columns(); ++c) {
        if (!t.columnVisible(c))
            continue;
        const double w = t.columnWidths()[c];
        const bool selected = sel && c >= sel->col0 && c <= sel->col1;
        cellBox(QRectF(x, -headH, w, headH), selected, tablecalc::columnName(c), true);
        x += w;
    }
    double y = 0;
    for (int r = 0; r < t.rows(); ++r) {
        if (!t.rowVisible(r))
            continue;
        const double h = t.rowHeights()[r];
        const bool selected = sel && r >= sel->row0 && r <= sel->row1;
        cellBox(QRectF(-headW, y, headW, h), selected, QString::number(r + 1), false);
        y += h;
    }
    // Ecke oben links (alles markieren) mit dem kleinen Dreieck wie in Excel
    const QPolygonF corner = m.map(QPolygonF(QRectF(-headW, -headH, headW, headH)));
    p.setPen(QPen(line, 1));
    p.setBrush(face);
    p.drawPolygon(corner);
    const QRectF cb = corner.boundingRect();
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0xb4, 0xb4, 0xb4));
    p.drawPolygon(QPolygonF({cb.bottomRight() - QPointF(3, 3), cb.bottomRight() - QPointF(3, 11), cb.bottomRight() - QPointF(11, 3)}));
    Q_UNUSED(size);
    p.restore();
}

std::optional<TableTool::Caret> TableTool::cellCaret() const
{
    if (!m_proto || !m_proto->rowVisible(m_row) || !m_proto->columnVisible(m_col))
        return std::nullopt;
    const double margin = m_proto->cellMargin();
    const QRectF cr = m_proto->cellRect(m_row, m_col).adjusted(margin, margin, -margin, -margin);
    const double lineHeight = m_proto->textFormat().sizePt * 25.4 / 72.0 * 1.2;
    QPointF top = cr.topLeft();
    Caret caret;
    if (const QString text = currentText(); !text.isEmpty()) {
        TextObject probe(TextObject::Kind::Paragraph, cr.size());
        probe.setPlainText(text.endsWith(u'\n') ? text + QStringLiteral("x") : text, m_proto->textFormat());
        // Ausrichtung wie in der Zelle (automatisch: Zahlen rechts, Text links); sonst stand die Schreibmarke bei einer
        // Zahl vor statt hinter ihr
        const TableObject::Cell& cell = m_proto->cell(m_row, m_col);
        const int align = cell.align != 0 ? cell.align : (m_proto->isNumericCell(m_row, m_col) ? 3 : 1);
        QList<TextParagraph> paragraphs = probe.paragraphs();
        for (TextParagraph& para : paragraphs)
            para.align = align == 2 ? TextParagraph::Align::Center : align == 3 ? TextParagraph::Align::Right : TextParagraph::Align::Left;
        probe.setParagraphs(paragraphs);
        QRectF ink;
        for (const TextObject::Piece& piece : probe.pieces())
            ink = ink.united(piece.path.boundingRect());
        // senkrecht wie in der Zelle (Mitte, unten)
        const double used = (text.count(u'\n') + 1) * lineHeight;
        const double dy = cell.valign == 1 ? (cr.height() - used) / 2.0 : cell.valign == 2 ? cr.height() - used : 0.0;
        ink.translate(0.0, std::max(0.0, dy));
        if (text.endsWith(u'\n')) {
            const double x = align == 3 ? cr.width() - 0.3 : align == 2 ? cr.width() / 2.0 : 0.0;
            top = QPointF(cr.left() + x, cr.top() + ink.bottom() - lineHeight * 0.85);
        } else if (!ink.isEmpty()) {
            top = QPointF(cr.left() + ink.right() + 0.3, cr.top() + ink.bottom() - lineHeight * 0.85);
        }
        if (m_contentSelected && !ink.isEmpty())
            caret.marked = QRectF(cr.left() + ink.left() - 0.4, cr.top() + ink.top() - 0.4, ink.width() + 0.8, ink.height() + 0.8).intersected(cr);
    }
    caret.line = QLineF(top, top + QPointF(0.0, lineHeight));
    return caret;
}

void TableTool::paintOverlay(QPainter& p)
{
    p.save();
    const QTransform view = m_canvas.viewTransform();
    if (m_proto) {
        // Arbeitskopie an Stelle der verborgenen Tabelle, aktuelle Zelle hervorgehoben; dort steht die Formel
        m_proto->setRawCell(m_row, m_col);
        m_canvas.paintObjectDirect(p, *m_proto);
        const QTransform toScreen = m_proto->transform() * view;
        // Schreibmarke hinter dem Text der Zelle (nicht, wenn die Zelle ausserhalb des Ausschnitts liegt)
        if (const std::optional<Caret> caret = cellCaret()) {
            if (!caret->marked.isEmpty()) {
                // Strg+A: ganzer Inhalt markiert (Farbe der Textmarkierung)
                QColor highlight = QApplication::palette().color(QPalette::Highlight);
                highlight.setAlpha(110);
                p.setPen(Qt::NoPen);
                p.setBrush(highlight);
                p.drawPolygon(toScreen.map(QPolygonF(caret->marked)));
            }
            p.setPen(QPen(QColor(20, 20, 20), 1.5));
            p.drawLine(toScreen.map(caret->line));
        }
        // Bezug der Formel gestrichelt
        if (!m_lastReference.isEmpty() && currentText().endsWith(m_lastReference)) {
            const QRectF rr = m_proto->cellRect(std::min(m_pointRow, m_pointRow2), std::min(m_pointCol, m_pointCol2))
                                  .united(m_proto->cellRect(std::max(m_pointRow, m_pointRow2), std::max(m_pointCol, m_pointCol2)));
            QPen dash(QColor(0x2e, 0x9d, 0x5b), 2.0, Qt::DashLine);
            p.setPen(dash);
            p.setBrush(QColor(0x2e, 0x9d, 0x5b, 0x20));
            p.drawPolygon(toScreen.map(QPolygonF(rr)));
        }
        const TableObject::Range sel = selection();
        paintHeaders(p, m_canvas, *m_proto, &sel);
        // Ausschnitt: Griff unter der Tabelle, Bildlaufleiste rechts
        if (m_proto->rows() > 1) {
            p.setRenderHint(QPainter::Antialiasing);
            const QPolygonF grip = toScreen.map(QPolygonF(gripRect()));
            p.setPen(QPen(QColor(0x9a, 0xa3, 0xad), 1));
            p.setBrush(QColor(0xf3, 0xf4, 0xf6));
            QPainterPath gp;
            gp.addRoundedRect(grip.boundingRect(), 4, 4);
            p.drawPath(gp);
            const QRectF gb = grip.boundingRect();
            p.setPen(QPen(QColor(0x6b, 0x72, 0x80), 1));
            for (int k = -1; k <= 1; ++k)
                p.drawLine(QPointF(gb.center().x() - 10, gb.center().y() + k * 2.0), QPointF(gb.center().x() + 10, gb.center().y() + k * 2.0));
            if (m_proto->viewColumnCount() > 0) {
                const int lowest = m_proto->headerColumns();
                const int total = std::max(1, m_proto->columns() - lowest);
                const QRectF bar = hScrollbarRect();
                const double perColumn = bar.width() / total;
                const QRectF thumb(bar.left() + (m_proto->viewFirstColumn() - lowest) * perColumn, bar.top(),
                                   std::max(bar.width() * 0.08, m_proto->viewColumnCount() * perColumn), bar.height());
                p.setPen(Qt::NoPen);
                p.setBrush(QColor(0xe5, 0xe7, 0xeb));
                QPainterPath track;
                track.addRoundedRect(toScreen.map(QPolygonF(bar)).boundingRect(), 5, 5);
                p.drawPath(track);
                p.setBrush(QColor(0x9c, 0xa3, 0xaf));
                QPainterPath th;
                th.addRoundedRect(toScreen.map(QPolygonF(thumb)).boundingRect().adjusted(0, 1, 0, -1), 4, 4);
                p.drawPath(th);
            }
            if (m_proto->viewCount() > 0 || m_proto->viewColumnCount() > 0) {
                // Lage des Ausschnitts neben dem Griff
                QStringList where;
                if (m_proto->viewCount() > 0)
                    where << QObject::tr("Zeilen %1–%2 von %3").arg(m_proto->viewFirst() + 1).arg(m_proto->viewFirst() + m_proto->viewCount()).arg(m_proto->rows());
                if (m_proto->viewColumnCount() > 0)
                    where << QObject::tr("Spalten %1–%2 von %3")
                                 .arg(tablecalc::columnName(m_proto->viewFirstColumn()),
                                      tablecalc::columnName(m_proto->viewFirstColumn() + m_proto->viewColumnCount() - 1))
                                 .arg(m_proto->columns());
                QFont f = m_canvas.font();
                f.setPointSizeF(f.pointSizeF() * 0.9);
                p.setFont(f);
                p.setPen(QColor(0x4b, 0x55, 0x63));
                p.drawText(QPointF(gb.right() + 8, gb.center().y() + 4), where.join(QStringLiteral(" · ")));
            }
            if (m_proto->viewCount() > 0) {
                const int lowest = m_proto->headerRows();
                const int total = std::max(1, m_proto->rows() - lowest);
                const QRectF bar = scrollbarRect();
                const double perRow = bar.height() / total;
                const QRectF thumb(bar.left(), bar.top() + (m_proto->viewFirst() - lowest) * perRow, bar.width(),
                                   std::max(bar.height() * 0.08, m_proto->viewCount() * perRow));
                p.setPen(Qt::NoPen);
                p.setBrush(QColor(0xe5, 0xe7, 0xeb));
                QPainterPath track;
                track.addRoundedRect(toScreen.map(QPolygonF(bar)).boundingRect(), 5, 5);
                p.drawPath(track);
                p.setBrush(QColor(0x9c, 0xa3, 0xaf));
                QPainterPath th;
                th.addRoundedRect(toScreen.map(QPolygonF(thumb)).boundingRect().adjusted(1, 0, -1, 0), 4, 4);
                p.drawPath(th);
            }
        }
        const QRectF r = m_proto->cellRect(sel.row0, sel.col0).united(m_proto->cellRect(sel.row1, sel.col1));
        const QPolygonF cell = (m_proto->transform() * view).map(QPolygonF(r));
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(Canvas::previewColor(), 2.0));
        p.setBrush(QColor(0x40, 0x80, 0xff, 0x28));
        p.drawPolygon(cell);
    }
    if (m_dragging) {
        const QRectF r = QRectF(m_start, m_current).normalized();
        if (r.width() > 0 && r.height() > 0) {
            const Options& o = Options::instance();
            TableObject preview(r.size(), std::max(1, o.integer(QStringLiteral("ws/tools/table/rows"))),
                                std::max(1, o.integer(QStringLiteral("ws/tools/table/cols"))));
            p.setPen(QPen(Canvas::previewColor(), 1.0));
            p.setBrush(Qt::NoBrush);
            p.drawPath((QTransform::fromTranslate(r.left(), r.top()) * view).map(preview.gridPath()));
        }
    }
    m_canvas.paintSnapHint(p, m_snap);
    p.restore();
}

} // namespace vek
