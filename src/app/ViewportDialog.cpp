#include "ViewportDialog.h"
#include "Theme.h"

#include "Canvas.h"
#include "TableFormula.h"

#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileInfo>
#include <QGridLayout>
#include <QGroupBox>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QRadioButton>
#include <QScreen>
#include <QLineEdit>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QRegion>
#include <QScrollBar>
#include <QSpinBox>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace vek {

namespace {
const QColor kFrame(0x1e, 0x6f, 0xd9);
const QColor kHeadTint(0x3d, 0x7b, 0xd6, 46);
const QColor kVeil(255, 255, 255, 150);
const QColor kHeaderFace(0xf3, 0xf4, 0xf6);
const QColor kHeaderLine(0xd1, 0xd5, 0xdb);
const QColor kHeaderMarked(0xd6, 0xe4, 0xf7);
constexpr int kGrab = 5; // Fangbereich an Rahmen und Griffen (Pixel)
} // namespace

// --- Vorschau -------------------------------------------------------------------------------------------

SheetPreview::SheetPreview(QWidget* parent) : QAbstractScrollArea(parent)
{
    setMouseTracking(true);
    viewport()->setMouseTracking(true);
    setMinimumHeight(180);
    setProperty("documentPreview", true);
    m_autoScroll.setInterval(40);
    connect(&m_autoScroll, &QTimer::timeout, this, [this] {
        if (m_drag == Drag::None) {
            m_autoScroll.stop();
            return;
        }
        // Maus ausserhalb: weiterrollen, Rahmen folgt
        const QRect area = viewport()->rect().adjusted(HeadWidth, HeadHeight, 0, 0);
        int dx = 0, dy = 0;
        if (m_lastPos.x() < area.left())
            dx = -std::max(4, area.left() - m_lastPos.x());
        else if (m_lastPos.x() > area.right())
            dx = std::max(4, m_lastPos.x() - area.right());
        if (m_lastPos.y() < area.top())
            dy = -std::max(4, area.top() - m_lastPos.y());
        else if (m_lastPos.y() > area.bottom())
            dy = std::max(4, m_lastPos.y() - area.bottom());
        if (dx == 0 && dy == 0) {
            m_autoScroll.stop();
            return;
        }
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() + dx);
        verticalScrollBar()->setValue(verticalScrollBar()->value() + dy);
        dragTo(m_lastPos);
    });
}

SheetPreview::~SheetPreview() = default;

void SheetPreview::setTable(const TableObject* table)
{
    m_render.reset();
    m_x.assign(1, 0.0);
    m_y.assign(1, 0.0);
    if (table) {
        m_render = std::make_unique<TableObject>(QSizeF(10, 10), 1, 1);
        m_render->copyContentFrom(*table);
        m_render->setStyle(table->style());
        m_render->setWindow(TableObject::Window{0, 0, 0, 0, 0, 0});
        // ausgeblendete Spalten/Zeilen schmal sichtbar (mind. 1 mm); dieselben Kanten für Zeichnen, Köpfe und Maus
        for (int c = 0; c < m_render->columns(); ++c) {
            const double w = std::max(1.0, table->columnWidths().value(c));
            m_render->setColumnWidth(c, w);
            m_x.push_back(m_x.back() + w * m_zoom);
        }
        for (int r = 0; r < m_render->rows(); ++r) {
            const double h = std::max(1.0, table->rowHeights().value(r));
            m_render->setRowHeight(r, h);
            m_y.push_back(m_y.back() + h * m_zoom);
        }
    }
    m_sel = QRect();
    updateScrollbars();
    viewport()->update();
}

void SheetPreview::setHeads(int rows, int columns)
{
    m_headRows = rows;
    m_headCols = columns;
    viewport()->update();
}

void SheetPreview::setSelection(const QRect& cells)
{
    m_sel = cells.normalized();
    viewport()->update();
}

void SheetPreview::updateScrollbars()
{
    const int w = int(std::ceil(m_x.back())), h = int(std::ceil(m_y.back()));
    const QSize area = viewport()->size() - QSize(HeadWidth, HeadHeight);
    horizontalScrollBar()->setRange(0, std::max(0, w - area.width()));
    verticalScrollBar()->setRange(0, std::max(0, h - area.height()));
    horizontalScrollBar()->setPageStep(std::max(1, area.width()));
    verticalScrollBar()->setPageStep(std::max(1, area.height()));
    horizontalScrollBar()->setSingleStep(24);
    verticalScrollBar()->setSingleStep(20);
}

void SheetPreview::resizeEvent(QResizeEvent* event)
{
    QAbstractScrollArea::resizeEvent(event);
    updateScrollbars();
}

void SheetPreview::scrollContentsBy(int, int)
{
    viewport()->update();
}

double SheetPreview::contentX(int viewportX) const
{
    return viewportX - HeadWidth + horizontalScrollBar()->value();
}

double SheetPreview::contentY(int viewportY) const
{
    return viewportY - HeadHeight + verticalScrollBar()->value();
}

int SheetPreview::columnAt(double x) const
{
    const auto it = std::upper_bound(m_x.begin(), m_x.end(), x);
    return std::clamp(int(it - m_x.begin()) - 1, 0, std::max(0, int(m_x.size()) - 2));
}

int SheetPreview::rowAt(double y) const
{
    const auto it = std::upper_bound(m_y.begin(), m_y.end(), y);
    return std::clamp(int(it - m_y.begin()) - 1, 0, std::max(0, int(m_y.size()) - 2));
}

int SheetPreview::nearestColumnLine(double x) const
{
    const int c = columnAt(x);
    return std::abs(m_x[std::size_t(c)] - x) <= std::abs(m_x[std::size_t(c) + 1] - x) ? c : c + 1;
}

int SheetPreview::nearestRowLine(double y) const
{
    const int r = rowAt(y);
    return std::abs(m_y[std::size_t(r)] - y) <= std::abs(m_y[std::size_t(r) + 1] - y) ? r : r + 1;
}

QRectF SheetPreview::cellsOnScreen(const QRect& cells) const
{
    if (!cells.isValid() || m_x.size() < 2)
        return {};
    const double ox = HeadWidth - horizontalScrollBar()->value(), oy = HeadHeight - verticalScrollBar()->value();
    const int c1 = std::min(cells.right() + 1, int(m_x.size()) - 1), r1 = std::min(cells.bottom() + 1, int(m_y.size()) - 1);
    return QRectF(QPointF(ox + m_x[std::size_t(cells.left())], oy + m_y[std::size_t(cells.top())]),
                  QPointF(ox + m_x[std::size_t(c1)], oy + m_y[std::size_t(r1)]));
}

QRect SheetPreview::selectionOnScreen() const
{
    return cellsOnScreen(m_sel).toRect();
}

void SheetPreview::ensureVisible(int row, int column)
{
    if (m_x.size() < 2)
        return;
    row = std::clamp(row, 0, int(m_y.size()) - 2);
    column = std::clamp(column, 0, int(m_x.size()) - 2);
    const QSize area = viewport()->size() - QSize(HeadWidth, HeadHeight);
    QScrollBar* h = horizontalScrollBar();
    QScrollBar* v = verticalScrollBar();
    if (m_x[std::size_t(column)] < h->value())
        h->setValue(int(m_x[std::size_t(column)]));
    else if (m_x[std::size_t(column) + 1] > h->value() + area.width())
        h->setValue(int(std::ceil(m_x[std::size_t(column) + 1])) - area.width());
    if (m_y[std::size_t(row)] < v->value())
        v->setValue(int(m_y[std::size_t(row)]));
    else if (m_y[std::size_t(row) + 1] > v->value() + area.height())
        v->setValue(int(std::ceil(m_y[std::size_t(row) + 1])) - area.height());
}

QPoint SheetPreview::pointOf(int row, int column)
{
    ensureVisible(row, column);
    return cellsOnScreen(QRect(column, row, 1, 1)).center().toPoint();
}

void SheetPreview::paintEvent(QPaintEvent*)
{
    QPainter p(viewport());
    // Tabelle wie auf der Seite (Dokumentvorschau): bleibt im dunklen Farbschema hell
    p.fillRect(viewport()->rect(), Qt::white);
    if (!m_render || m_x.size() < 2)
        return;
    const QRect area = viewport()->rect().adjusted(HeadWidth, HeadHeight, 0, 0);
    const double hx = horizontalScrollBar()->value(), vy = verticalScrollBar()->value();
    const int c0 = columnAt(hx), c1 = columnAt(hx + area.width());
    const int r0 = rowAt(vy), r1 = rowAt(vy + area.height());
    // nur der sichtbare Teil wird gerechnet und gesetzt
    const TableObject::Window part{r0, r1 - r0 + 1, 0, c0, c1 - c0 + 1, 0};
    if (!(m_render->window() == TableObject::normalized(part, m_render->rows(), m_render->columns())))
        m_render->setWindow(part);
    const double ox = HeadWidth - hx, oy = HeadHeight - vy;

    p.save();
    p.setClipRect(area);
    // feines Gitter zur Orientierung (wie in Excel), darüber die Tabelle genau wie auf der Seite
    p.setPen(QPen(QColor(0xe5, 0xe7, 0xeb), 1));
    for (int c = c0; c <= c1 + 1 && c < int(m_x.size()); ++c)
        p.drawLine(QPointF(ox + m_x[std::size_t(c)], area.top()), QPointF(ox + m_x[std::size_t(c)], area.bottom()));
    for (int r = r0; r <= r1 + 1 && r < int(m_y.size()); ++r)
        p.drawLine(QPointF(area.left(), oy + m_y[std::size_t(r)]), QPointF(area.right(), oy + m_y[std::size_t(r)]));
    p.setRenderHint(QPainter::Antialiasing);
    const QTransform toScreen = QTransform::fromScale(m_zoom, m_zoom) * QTransform::fromTranslate(ox + m_x[std::size_t(c0)], oy + m_y[std::size_t(r0)]);
    Canvas::paintTable(p, *m_render, toScreen, m_zoom);
    p.setRenderHint(QPainter::Antialiasing, false);

    // feste Köpfe blau, was nicht sichtbar sein wird blass, Ausschnitt mit Rahmen und Griffen
    const QRectF all = cellsOnScreen(QRect(QPoint(0, 0), QPoint(int(m_x.size()) - 2, int(m_y.size()) - 2)));
    QRegion shown;
    if (m_headRows > 0) {
        const QRectF band(all.left(), all.top(), all.width(), m_y[std::size_t(std::min(m_headRows, int(m_y.size()) - 1))]);
        p.fillRect(band, kHeadTint);
        shown += band.toAlignedRect();
    }
    if (m_headCols > 0) {
        const QRectF band(all.left(), all.top(), m_x[std::size_t(std::min(m_headCols, int(m_x.size()) - 1))], all.height());
        p.fillRect(band, kHeadTint);
        shown += band.toAlignedRect();
    }
    const QRectF frame = cellsOnScreen(m_sel);
    if (frame.isValid())
        shown += frame.toAlignedRect();
    const QRegion veil = QRegion(area) - shown;
    for (const QRect& r : veil)
        p.fillRect(r, kVeil);
    if (frame.isValid()) {
        p.setPen(QPen(kFrame, 2));
        p.setBrush(Qt::NoBrush);
        p.drawRect(frame.adjusted(1, 1, -1, -1));
        // Griffe an Ecken und Kantenmitten wie bei einem Rechteck in TANGENTA
        const QPointF handles[] = {frame.topLeft(),
                                   QPointF(frame.center().x(), frame.top()),
                                   frame.topRight(),
                                   QPointF(frame.right(), frame.center().y()),
                                   frame.bottomRight(),
                                   QPointF(frame.center().x(), frame.bottom()),
                                   frame.bottomLeft(),
                                   QPointF(frame.left(), frame.center().y())};
        p.setPen(QPen(kFrame, 1));
        p.setBrush(Qt::white);
        for (const QPointF& h : handles)
            p.drawRect(QRectF(h - QPointF(3.5, 3.5), QSizeF(7, 7)));
    }
    p.restore();

    // Spaltenbuchstaben und Zeilennummern (markierter Bereich hervorgehoben)
    QFont small = font();
    small.setPointSizeF(small.pointSizeF() * 0.85);
    p.setFont(small);
    p.fillRect(QRect(0, 0, viewport()->width(), HeadHeight), kHeaderFace);
    p.fillRect(QRect(0, 0, HeadWidth, viewport()->height()), kHeaderFace);
    p.save();
    p.setClipRect(QRect(HeadWidth, 0, viewport()->width() - HeadWidth, HeadHeight));
    for (int c = c0; c <= c1 && c + 1 < int(m_x.size()); ++c) {
        const QRectF cell(ox + m_x[std::size_t(c)], 0, m_x[std::size_t(c) + 1] - m_x[std::size_t(c)], HeadHeight);
        if (m_sel.isValid() && c >= m_sel.left() && c <= m_sel.right())
            p.fillRect(cell, kHeaderMarked);
        p.setPen(kHeaderLine);
        p.drawLine(cell.topRight(), cell.bottomRight());
        p.setPen(QColor(0x37, 0x41, 0x51));
        if (cell.width() > 12)
            p.drawText(cell, Qt::AlignCenter, tablecalc::columnName(c));
    }
    p.restore();
    p.save();
    p.setClipRect(QRect(0, HeadHeight, HeadWidth, viewport()->height() - HeadHeight));
    for (int r = r0; r <= r1 && r + 1 < int(m_y.size()); ++r) {
        const QRectF cell(0, oy + m_y[std::size_t(r)], HeadWidth, m_y[std::size_t(r) + 1] - m_y[std::size_t(r)]);
        if (m_sel.isValid() && r >= m_sel.top() && r <= m_sel.bottom())
            p.fillRect(cell, kHeaderMarked);
        p.setPen(kHeaderLine);
        p.drawLine(cell.bottomLeft(), cell.bottomRight());
        p.setPen(QColor(0x37, 0x41, 0x51));
        if (cell.height() > 9)
            p.drawText(cell.adjusted(0, 0, -4, 0), Qt::AlignRight | Qt::AlignVCenter, QString::number(r + 1));
    }
    p.restore();
    p.setPen(kHeaderLine);
    p.drawLine(QPoint(0, HeadHeight - 1), QPoint(viewport()->width(), HeadHeight - 1));
    p.drawLine(QPoint(HeadWidth - 1, 0), QPoint(HeadWidth - 1, viewport()->height()));
}

SheetPreview::Drag SheetPreview::hit(const QPoint& pos) const
{
    if (pos.y() < HeadHeight && pos.x() >= HeadWidth)
        return Drag::Columns;
    if (pos.x() < HeadWidth && pos.y() >= HeadHeight)
        return Drag::Rows;
    if (pos.x() < HeadWidth && pos.y() < HeadHeight)
        return Drag::None; // Ecke: alles
    const QRectF f = cellsOnScreen(m_sel);
    if (!f.isValid())
        return Drag::New;
    const bool nearL = std::abs(pos.x() - f.left()) <= kGrab, nearR = std::abs(pos.x() - f.right()) <= kGrab;
    const bool nearT = std::abs(pos.y() - f.top()) <= kGrab, nearB = std::abs(pos.y() - f.bottom()) <= kGrab;
    const bool inX = pos.x() >= f.left() - kGrab && pos.x() <= f.right() + kGrab;
    const bool inY = pos.y() >= f.top() - kGrab && pos.y() <= f.bottom() + kGrab;
    if (nearT && nearL)
        return Drag::TopLeft;
    if (nearT && nearR)
        return Drag::TopRight;
    if (nearB && nearL)
        return Drag::BottomLeft;
    if (nearB && nearR)
        return Drag::BottomRight;
    if (nearL && inY)
        return Drag::Left;
    if (nearR && inY)
        return Drag::Right;
    if (nearT && inX)
        return Drag::Top;
    if (nearB && inX)
        return Drag::Bottom;
    if (f.contains(pos))
        return Drag::Move;
    return Drag::New;
}

void SheetPreview::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton || m_x.size() < 2)
        return;
    const QPoint pos = event->position().toPoint();
    m_lastPos = pos;
    const int lastRow = int(m_y.size()) - 2, lastCol = int(m_x.size()) - 2;
    if (pos.x() < HeadWidth && pos.y() < HeadHeight) {
        m_sel = QRect(QPoint(0, 0), QPoint(lastCol, lastRow)); // Ecke: alles
        if (onChanged)
            onChanged(m_sel);
        viewport()->update();
        return;
    }
    m_drag = hit(pos);
    m_pressCell = QPoint(columnAt(contentX(pos.x())), rowAt(contentY(pos.y())));
    m_pressSel = m_sel;
    if (m_drag == Drag::Columns)
        m_sel = QRect(QPoint(m_pressCell.x(), 0), QPoint(m_pressCell.x(), lastRow));
    else if (m_drag == Drag::Rows)
        m_sel = QRect(QPoint(0, m_pressCell.y()), QPoint(lastCol, m_pressCell.y()));
    else if (m_drag == Drag::New)
        m_sel = QRect(m_pressCell, m_pressCell);
    if (onChanged)
        onChanged(m_sel);
    viewport()->update();
}

void SheetPreview::dragTo(const QPoint& pos)
{
    const int lastRow = int(m_y.size()) - 2, lastCol = int(m_x.size()) - 2;
    const double x = std::clamp(contentX(pos.x()), 0.0, m_x.back() - 0.01), y = std::clamp(contentY(pos.y()), 0.0, m_y.back() - 0.01);
    const QPoint cell(columnAt(x), rowAt(y));
    QRect s = m_pressSel.isValid() ? m_pressSel : QRect(cell, cell);
    // Kanten rasten an den Zelllinien ein; mindestens eine Zelle bleibt
    auto setLeft = [&] { s.setLeft(std::clamp(nearestColumnLine(x), 0, s.right())); };
    auto setRight = [&] { s.setRight(std::clamp(nearestColumnLine(x) - 1, s.left(), lastCol)); };
    auto setTop = [&] { s.setTop(std::clamp(nearestRowLine(y), 0, s.bottom())); };
    auto setBottom = [&] { s.setBottom(std::clamp(nearestRowLine(y) - 1, s.top(), lastRow)); };
    switch (m_drag) {
    case Drag::New:
        s = QRect(m_pressCell, cell).normalized();
        break;
    case Drag::Columns:
        s = QRect(QPoint(std::min(m_pressCell.x(), cell.x()), 0), QPoint(std::max(m_pressCell.x(), cell.x()), lastRow));
        break;
    case Drag::Rows:
        s = QRect(QPoint(0, std::min(m_pressCell.y(), cell.y())), QPoint(lastCol, std::max(m_pressCell.y(), cell.y())));
        break;
    case Drag::Move: {
        const QPoint d = cell - m_pressCell;
        const int dx = std::clamp(d.x(), -m_pressSel.left(), lastCol - m_pressSel.right());
        const int dy = std::clamp(d.y(), -m_pressSel.top(), lastRow - m_pressSel.bottom());
        s = m_pressSel.translated(dx, dy);
        break;
    }
    case Drag::Left: setLeft(); break;
    case Drag::Right: setRight(); break;
    case Drag::Top: setTop(); break;
    case Drag::Bottom: setBottom(); break;
    case Drag::TopLeft:
        setTop();
        setLeft();
        break;
    case Drag::TopRight:
        setTop();
        setRight();
        break;
    case Drag::BottomLeft:
        setBottom();
        setLeft();
        break;
    case Drag::BottomRight:
        setBottom();
        setRight();
        break;
    case Drag::None: return;
    }
    if (s != m_sel) {
        m_sel = s;
        if (onChanged)
            onChanged(m_sel);
        viewport()->update();
    }
}

void SheetPreview::mouseMoveEvent(QMouseEvent* event)
{
    const QPoint pos = event->position().toPoint();
    m_lastPos = pos;
    if (m_drag != Drag::None) {
        dragTo(pos);
        // über den Rand hinaus gezogen: weiterrollen
        const QRect area = viewport()->rect().adjusted(HeadWidth, HeadHeight, 0, 0);
        const bool outside = m_drag == Drag::Columns ? (pos.x() < area.left() || pos.x() > area.right())
                             : m_drag == Drag::Rows  ? (pos.y() < area.top() || pos.y() > area.bottom())
                                                     : !area.contains(pos);
        if (outside)
            m_autoScroll.start();
        return;
    }
    Qt::CursorShape shape = Qt::CrossCursor;
    switch (hit(pos)) {
    case Drag::Left:
    case Drag::Right: shape = Qt::SizeHorCursor; break;
    case Drag::Top:
    case Drag::Bottom: shape = Qt::SizeVerCursor; break;
    case Drag::TopLeft:
    case Drag::BottomRight: shape = Qt::SizeFDiagCursor; break;
    case Drag::TopRight:
    case Drag::BottomLeft: shape = Qt::SizeBDiagCursor; break;
    case Drag::Move: shape = Qt::SizeAllCursor; break;
    case Drag::Columns:
    case Drag::Rows: shape = Qt::PointingHandCursor; break;
    default: break;
    }
    viewport()->setCursor(shape);
}

void SheetPreview::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton)
        return;
    if (m_drag != Drag::None)
        dragTo(event->position().toPoint());
    m_drag = Drag::None;
    m_autoScroll.stop();
}

// --- Auswahl mit Feldern ---------------------------------------------------------------------------------

ViewportPicker::ViewportPicker(QWidget* parent) : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    auto* hint = new QLabel(tr("Mit der Maus den Bereich markieren, der auf der Seite sichtbar sein soll (Anfang und Ende, "
                               "Zeilen und Spalten). Blau hinterlegt: feste Kopfzeilen und -spalten, die beim Blättern stehen bleiben."),
                            this);
    hint->setWordWrap(true);
    layout->addWidget(hint);
    auto* hint2 = new QLabel(tr("Den Rahmen an Ecken und Kanten ziehen, um ihn zu ändern, innen ziehen, um ihn zu verschieben. "
                                "Spaltenbuchstaben oder Zeilennummern anklicken wählt ganze Spalten oder Zeilen."),
                             this);
    hint2->setWordWrap(true);
    layout->addWidget(hint2);
    m_preview = new SheetPreview(this);
    m_preview->setObjectName(QStringLiteral("sheetPreview"));
    m_preview->onChanged = [this](const QRect& cells) { takeSelection(cells); };
    layout->addWidget(m_preview, 1);

    auto* fields = new QGridLayout;
    m_from = new QLineEdit(this);
    m_to = new QLineEdit(this);
    m_from->setPlaceholderText(QStringLiteral("A1"));
    m_to->setPlaceholderText(QStringLiteral("P34"));
    m_from->setMaximumWidth(80);
    m_to->setMaximumWidth(80);
    m_headRows = new QSpinBox(this);
    m_headCols = new QSpinBox(this);
    auto* all = new QPushButton(tr("&Alles zeigen"), this);
    auto* range = new QHBoxLayout;
    range->addWidget(new QLabel(tr("Sichtbar von"), this));
    range->addWidget(m_from);
    range->addWidget(new QLabel(tr("bis"), this));
    range->addWidget(m_to);
    range->addStretch(1);
    range->addWidget(all);
    fields->addLayout(range, 0, 0, 1, 5);
    fields->addWidget(new QLabel(tr("Feste Kopfzeilen:"), this), 1, 0);
    fields->addWidget(m_headRows, 1, 1);
    fields->addWidget(new QLabel(tr("Feste Spalten links:"), this), 1, 2);
    fields->addWidget(m_headCols, 1, 3);
    fields->setColumnStretch(4, 1);
    layout->addLayout(fields);
    m_summary = new QLabel(this);
    m_summary->setWordWrap(true);
    m_summary->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    // Platz für drei Zeilen: sonst springen Vorschau und Felder, wenn der Text kürzer wird («Alles zeigen»)
    m_summary->setMinimumHeight(m_summary->fontMetrics().lineSpacing() * 3 + 2);
    layout->addWidget(m_summary);

    connect(m_from, &QLineEdit::editingFinished, this, &ViewportPicker::takeFields);
    connect(m_to, &QLineEdit::editingFinished, this, &ViewportPicker::takeFields);
    connect(m_headRows, &QSpinBox::valueChanged, this, &ViewportPicker::takeHeads);
    connect(m_headCols, &QSpinBox::valueChanged, this, &ViewportPicker::takeHeads);
    connect(all, &QPushButton::clicked, this, [this] {
        m_window.firstRow = m_window.rowCount = 0;
        m_window.firstCol = m_window.colCount = 0;
        showWindow();
    });
}

ViewportPicker::~ViewportPicker() = default;

void ViewportPicker::setTable(const TableObject* table)
{
    m_rows = table ? table->rows() : 0;
    m_cols = table ? table->columns() : 0;
    m_preview->setTable(table);
    if (!table)
        return;
    m_updating = true;
    m_headRows->setRange(0, std::max(0, m_rows - 1));
    m_headCols->setRange(0, std::max(0, m_cols - 1));
    m_updating = false;
    setWindow(table->window());
}

void ViewportPicker::setWindow(const TableObject::Window& window)
{
    m_window = window;
    showWindow();
}

QRect ViewportPicker::selectionOf(const TableObject::Window& w) const
{
    // Rahmen = was auf der Seite sichtbar ist; schliesst das Fenster direkt an die Köpfe an, gehören sie dazu
    const int top = (w.rowCount == 0 || w.firstRow <= w.headRows) ? 0 : w.firstRow;
    const int bottom = w.rowCount == 0 ? m_rows - 1 : w.firstRow + w.rowCount - 1;
    const int left = (w.colCount == 0 || w.firstCol <= w.headCols) ? 0 : w.firstCol;
    const int right = w.colCount == 0 ? m_cols - 1 : w.firstCol + w.colCount - 1;
    return QRect(QPoint(left, top), QPoint(std::max(left, right), std::max(top, bottom)));
}

void ViewportPicker::showWindow()
{
    if (m_rows <= 0 || m_cols <= 0)
        return;
    m_window = TableObject::normalized(m_window, m_rows, m_cols);
    m_updating = true;
    m_headRows->setValue(m_window.headRows);
    m_headCols->setValue(m_window.headCols);
    m_preview->setHeads(m_window.headRows, m_window.headCols);
    const QRect sel = selectionOf(m_window);
    m_preview->setSelection(sel);
    // Anfang des Ausschnitts zeigen (die Zeile/Spalte davor als Orientierung)
    m_preview->ensureVisible(std::max(0, sel.top() - 1), std::max(0, sel.left() - 1));
    m_from->setText(tablecalc::columnName(sel.left()) + QString::number(sel.top() + 1));
    m_to->setText(tablecalc::columnName(sel.right()) + QString::number(sel.bottom() + 1));
    m_summary->setText(summary());
    m_updating = false;
    emit changed();
}

void ViewportPicker::takeSelection(const QRect& cells)
{
    if (m_updating || m_rows <= 0)
        return;
    // markierte Kopfzeilen gehören ohnehin dazu: das Fenster beginnt dahinter
    m_window.firstRow = std::max(cells.top(), m_window.headRows);
    m_window.rowCount = std::max(1, cells.bottom() - m_window.firstRow + 1);
    m_window.firstCol = std::max(cells.left(), m_window.headCols);
    m_window.colCount = std::max(1, cells.right() - m_window.firstCol + 1);
    m_window = TableObject::normalized(m_window, m_rows, m_cols);
    m_updating = true;
    m_from->setText(tablecalc::columnName(cells.left()) + QString::number(cells.top() + 1));
    m_to->setText(tablecalc::columnName(cells.right()) + QString::number(cells.bottom() + 1));
    m_summary->setText(summary());
    m_updating = false;
    emit changed();
}

void ViewportPicker::takeFields()
{
    if (m_updating || m_rows <= 0)
        return;
    int r0 = 0, c0 = 0, r1 = 0, c1 = 0;
    if (!tablecalc::parseCellName(m_from->text().trimmed().toUpper(), &r0, &c0) || !tablecalc::parseCellName(m_to->text().trimmed().toUpper(), &r1, &c1))
        return;
    if (r0 > r1)
        std::swap(r0, r1);
    if (c0 > c1)
        std::swap(c0, c1);
    r1 = std::min(r1, m_rows - 1);
    c1 = std::min(c1, m_cols - 1);
    m_window.firstRow = std::max(r0, m_window.headRows);
    m_window.rowCount = std::max(1, r1 - m_window.firstRow + 1);
    m_window.firstCol = std::max(c0, m_window.headCols);
    m_window.colCount = std::max(1, c1 - m_window.firstCol + 1);
    showWindow();
}

void ViewportPicker::takeHeads()
{
    if (m_updating || m_rows <= 0)
        return;
    m_window.headRows = m_headRows->value();
    m_window.headCols = m_headCols->value();
    showWindow();
}

QString ViewportPicker::summary() const
{
    if (m_rows <= 0)
        return {};
    const int rows = m_rows, cols = m_cols;
    QString rowText = m_window.rowCount > 0
                          ? tr("Zeilen %1–%2 von %3").arg(m_window.firstRow + 1).arg(m_window.firstRow + m_window.rowCount).arg(rows)
                          : tr("alle %1 Zeilen").arg(rows);
    if (m_window.rowCount > 0 && m_window.headRows > 0)
        rowText += m_window.headRows == 1 ? tr(", dazu Kopfzeile 1") : tr(", dazu Kopfzeilen 1–%1").arg(m_window.headRows);
    QString colText = m_window.colCount > 0 ? tr("Spalten %1–%2 von %3")
                                                  .arg(tablecalc::columnName(m_window.firstCol), tablecalc::columnName(m_window.firstCol + m_window.colCount - 1))
                                                  .arg(cols)
                                            : tr("alle %1 Spalten").arg(cols);
    if (m_window.colCount > 0 && m_window.headCols > 0)
        colText += m_window.headCols == 1 ? tr(", dazu feste Spalte A")
                                          : tr(", dazu feste Spalten A–%1").arg(tablecalc::columnName(m_window.headCols - 1));
    QString out = tr("Sichtbar: %1; %2.").arg(rowText, colText);
    if (m_window.rowCount > 0 || m_window.colCount > 0)
        out += QLatin1Char(' ') + tr("Auf der Seite blättern: Mausrad, Umschalt+Mausrad oder die Bildlaufleisten.");
    return out;
}

bool editTableWindow(QWidget* parent, TableObject& table)
{
    QDialog dialog(parent);
    dialog.setObjectName(QStringLiteral("tableWindowDialog"));
    dialog.setWindowTitle(QObject::tr("Ausschnitt festlegen"));
    dialog.resize(820, 600);
    auto* layout = new QVBoxLayout(&dialog);
    auto* picker = new ViewportPicker(&dialog);
    picker->setObjectName(QStringLiteral("viewportPicker"));
    picker->setTable(&table);
    layout->addWidget(picker, 1);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons->button(QDialogButtonBox::Ok)->setText(QObject::tr("Übernehmen"));
    buttons->button(QDialogButtonBox::Cancel)->setText(QObject::tr("Abbrechen"));
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    layout->addWidget(buttons);
    if (dialog.exec() != QDialog::Accepted)
        return false;
    table.setWindow(picker->window());
    return true;
}

// --- Dialog «Tabelle importieren» -----------------------------------------------------------------------

TableImportDialog::TableImportDialog(const QString& path, const QStringList& sheets,
                                     std::function<TableObject::Window(const sheet::Data&)> suggest, QWidget* parent)
    : QDialog(parent), m_path(path), m_sheet(sheets.value(0)), m_suggest(std::move(suggest))
{
    build(tr("%1 als Tabelle einfügen.").arg(QFileInfo(path).fileName()), sheets, true);
}

TableImportDialog::TableImportDialog(const sheet::Data& data, const QString& source,
                                     std::function<TableObject::Window(const sheet::Data&)> suggest, QWidget* parent)
    : QDialog(parent), m_data(data), m_suggest(std::move(suggest))
{
    build(tr("%n Zeile(n) aus %1 als Tabelle einfügen. Die Formate kommen nicht mit; wählen Sie den sichtbaren Ausschnitt.", nullptr,
             int(data.rows.size()))
              .arg(source),
          {}, false);
}

void TableImportDialog::build(const QString& intro, const QStringList& sheets, bool canLink)
{
    setWindowTitle(tr("Tabelle importieren"));
    auto* layout = new QVBoxLayout(this);
    auto* introLabel = new QLabel(intro, this);
    introLabel->setWordWrap(true);
    layout->addWidget(introLabel);
    QComboBox* sheetBox = nullptr;
    if (sheets.size() > 1) {
        auto* row = new QHBoxLayout;
        row->addWidget(new QLabel(tr("Tabellenblatt:"), this));
        sheetBox = new QComboBox(this);
        sheetBox->setObjectName(QStringLiteral("sheetBox"));
        sheetBox->addItems(sheets);
        row->addWidget(sheetBox, 1);
        layout->addLayout(row);
    }
    auto* copy = new QRadioButton(tr("&Importieren: eine Kopie der Daten, unabhängig von der Datei"), this);
    m_link = new QRadioButton(tr("&Verknüpfen: ändert sich die Datei, übernimmt TANGENTA die Änderungen automatisch"), this);
    copy->setChecked(true);
    layout->addWidget(copy);
    layout->addWidget(m_link);
    copy->setVisible(canLink); // aus der Zwischenablage gibt es nur die Kopie
    m_link->setVisible(canLink);
    auto* box = new QGroupBox(tr("Sichtbarer Ausschnitt"), this);
    auto* boxLayout = new QVBoxLayout(box);
    m_picker = new ViewportPicker(box);
    m_picker->setObjectName(QStringLiteral("viewportPicker"));
    boxLayout->addWidget(m_picker);
    layout->addWidget(box, 1);
    if (m_path.isEmpty())
        showData();
    else
        load(m_sheet);
    if (sheetBox)
        connect(sheetBox, &QComboBox::currentTextChanged, this, [this](const QString& name) { load(name); });
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Ok)->setText(tr("Einfügen"));
    buttons->button(QDialogButtonBox::Cancel)->setText(tr("Abbrechen"));
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);
    // So gross, wie der Inhalt braucht (umbrochene Hinweise, Vorschau), mindestens 900 x 760, höchstens der
    // Bildschirm: sonst schieben sich bei der Standardgrösse die Felder über die Vorschau (Video 54)
    QSize want = sizeHint().expandedTo(QSize(900, 760));
    const QScreen* screen = parentWidget() ? parentWidget()->screen() : QGuiApplication::primaryScreen();
    if (screen)
        want = want.boundedTo(screen->availableGeometry().size() * 0.92);
    resize(want);
}

TableImportDialog::~TableImportDialog() = default;

void TableImportDialog::load(const QString& name)
{
    m_sheet = name;
    m_data = sheet::read(m_path, name);
    showData();
}

void TableImportDialog::showData()
{
    m_picker->setTable(nullptr);
    m_preview.reset();
    if (!m_data.error.isEmpty() || m_data.rows.isEmpty())
        return;
    // Vorschau: das Blatt mit Formaten, wie es eingefügt würde (ganzes Blatt, auch bei Ausschnitt)
    // Masse wie beim Einfügen (CSV und Zwischenablage haben keine: sonst sehr schmale Spalten, Video 61)
    sheet::Data shown = m_data;
    sheet::completeMeasures(shown);
    m_preview = std::make_unique<TableObject>(QSizeF(10, 10), 1, 1);
    m_preview->applySheet(shown);
    m_picker->setTable(m_preview.get());
    if (m_suggest)
        m_picker->setWindow(m_suggest(m_data));
}

bool TableImportDialog::linked() const
{
    return m_link->isChecked();
}

std::optional<TableObject::Window> TableImportDialog::window() const
{
    if (!m_preview)
        return std::nullopt;
    return m_picker->window();
}

} // namespace vek
