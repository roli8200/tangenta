// Register «Elemente» der Perspektive «Einfach» (ROKA 15.12.2026): Suche, Abschnitte mit «Alle anzeigen», virtuelle
// Kachellisten und Vorschaubilder mit den echten Objekten (gerechnet, sobald eine Kachel zu sehen ist)
#include "SimpleElementsRegister.h"
#include "ElementData.h"
#include "SimpleGraphics.h"
#include "SimpleGraphicsPane.h"

#include "AiGenerate.h"
#include "BarcodeObject.h"
#include "Canvas.h"
#include "CurveObject.h"
#include "CiCascade.h"
#include "Document.h"
#include "Editor.h"
#include "GroupObject.h"
#include "Icons.h"
#include "QrBillObject.h"
#include "QrCodeObject.h"
#include "RectangleObject.h"
#include "Serialization.h"
#include "SimpleChartGallery.h"
#include "SimpleLibrary.h"
#include "SimpleMockups.h"
#include "SimpleRegisters.h"
#include "SimpleSidebar.h"
#include "SimpleUsage.h"
#include "SimpleTables.h"
#include "SimpleWidgets.h"
#include "SuperClipObject.h"
#include "TableObject.h"
#include "Theme.h"
#include "Transaction.h"

#include <QAction>
#include <QApplication>
#include <QComboBox>
#include <QElapsedTimer>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMimeData>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QScrollArea>
#include <QScopeGuard>
#include <QScrollBar>
#include <QSet>
#include <QStackedWidget>
#include <QStyle>
#include <QStyledItemDelegate>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <memory>

namespace vek::simple {

namespace {

constexpr int kIdRole = Qt::UserRole + 1;
constexpr int kGap = 8; // Abstand der Kacheln

// Spalten je Abschnitt (Übersicht und «Alle anzeigen»)
int columnsFor(Section s)
{
    switch (s) {
    case Section::Shapes: return 4;
    case Section::Lines: return 4;
    case Section::Strokes: return 3;
    case Section::Graphics: return 4;
    case Section::Icons: return 6;
    case Section::Stickers: return 3;
    case Section::Frames: return 3;
    case Section::Tables: return 2;
    case Section::Charts: return 4;
    case Section::Backgrounds: return 5;
    case Section::Mockups: return 2;
    case Section::More: return 2;
    }
    return 3;
}

int overviewRows(Section s)
{
    switch (s) {
    case Section::Shapes:
    case Section::Strokes:
    case Section::Graphics:
    case Section::Icons:
    case Section::Stickers:
    case Section::Mockups:
    case Section::Lines: // Linien und handgezeichnete Linien
    case Section::More:  // Tabelle, QR-Code, QR-Rechnung, Strichcode
    case Section::Frames: return 2;
    default: return 1;
    }
}

void clearBox(QVBoxLayout* box)
{
    while (QLayoutItem* item = box->takeAt(0)) {
        if (QWidget* w = item->widget()) {
            w->hide();
            w->setObjectName(QString());
            w->deleteLater();
        } else if (QLayout* l = item->layout()) {
            while (QLayoutItem* inner = l->takeAt(0)) {
                if (QWidget* w = inner->widget()) {
                    w->hide();
                    w->setObjectName(QString());
                    w->deleteLater();
                }
                delete inner;
            }
        }
        delete item;
    }
}

// Kleine Landschaft (Berge) als Zeichen für «hier kommt ein Foto hin»
void photoGlyph(QPainter& p, const QRectF& r, const QColor& ink)
{
    const double side = std::min(r.width(), r.height()) * 0.42;
    if (side < 6)
        return;
    const QRectF g(r.center().x() - side / 2, r.center().y() - side * 0.4, side, side * 0.8);
    QPainterPath hills;
    hills.moveTo(g.left(), g.bottom());
    hills.lineTo(g.left() + g.width() * 0.36, g.top() + g.height() * 0.38);
    hills.lineTo(g.left() + g.width() * 0.58, g.top() + g.height() * 0.66);
    hills.lineTo(g.left() + g.width() * 0.74, g.top() + g.height() * 0.5);
    hills.lineTo(g.right(), g.bottom());
    hills.closeSubpath();
    p.setPen(Qt::NoPen);
    QColor fill = ink;
    fill.setAlphaF(0.55);
    p.setBrush(fill);
    p.drawPath(hills);
    p.drawEllipse(QPointF(g.left() + g.width() * 0.78, g.top() + g.height() * 0.18), side * 0.09, side * 0.09);
}

// Fotorahmen (leere SuperClips) eines Objekts, auch in Gruppen
void collectFrames(const DrawObject& o, QList<QPainterPath>& out)
{
    for (const tables::PictureCell& cell : tables::emptyPictureCells(o))
        out << cell.shape;
    if (const auto* clip = node_cast<SuperClipObject>(&o)) {
        if (clip->frame())
            out << clip->frame()->path();
        return;
    }
    for (int i = 0; i < o.childCount(); ++i)
        if (const auto* child = node_cast<DrawObject>(o.child(i)))
            collectFrames(*child, out);
}

QRectF visualBounds(const DrawObject& o)
{
    QRectF r = o.boundingRect();
    double margin = 0.0;
    std::function<void(const DrawObject&)> walk = [&](const DrawObject& d) {
        if (d.style().stroke)
            margin = std::max(margin, d.style().strokeWidth * (d.style().startArrow || d.style().endArrow ? 3.0 : 0.7));
        for (int i = 0; i < d.childCount(); ++i)
            if (const auto* c = node_cast<DrawObject>(d.child(i)))
                walk(*c);
    };
    walk(o);
    return r.adjusted(-margin, -margin, margin, margin);
}

} // namespace

// --- Modell und Darstellung der Kacheln --------------------------------------------------------------------------------

class TileModel final : public QAbstractListModel {
public:
    TileModel(TileSource& source, QObject* parent)
        : QAbstractListModel(parent)
        , m_source(source)
    {
    }
    void setItems(const QList<int>& items)
    {
        beginResetModel();
        m_items = items;
        endResetModel();
    }
    const QList<int>& items() const { return m_items; }
    int rowCount(const QModelIndex& parent = QModelIndex()) const override { return parent.isValid() ? 0 : int(m_items.size()); }
    QVariant data(const QModelIndex& index, int role) const override
    {
        if (!index.isValid() || index.row() >= m_items.size())
            return {};
        const int item = m_items[index.row()];
        switch (role) {
        case Qt::ToolTipRole: return m_source.tileToolTip(item);
        case Qt::AccessibleTextRole: return m_source.tileName(item);
        case kIdRole: return m_source.tileId(item);
        case Qt::UserRole: return item;
        default: return {};
        }
    }
    Qt::ItemFlags flags(const QModelIndex& index) const override
    {
        if (!index.isValid() || index.row() >= m_items.size())
            return Qt::NoItemFlags;
        return m_source.tileEnabled(m_items[index.row()]) ? Qt::ItemIsEnabled : Qt::NoItemFlags;
    }
    void touch()
    {
        if (!m_items.isEmpty())
            emit dataChanged(index(0), index(int(m_items.size()) - 1));
    }

private:
    TileSource& m_source;
    QList<int> m_items;
};

class TileDelegate final : public QStyledItemDelegate {
public:
    TileDelegate(TileSource& source, TileView* view)
        : QStyledItemDelegate(view)
        , m_source(source)
        , m_view(view)
    {
    }
    QSize sizeHint(const QStyleOptionViewItem&, const QModelIndex&) const override { return m_view->tileSize(); }
    void paint(QPainter* p, const QStyleOptionViewItem& option, const QModelIndex& index) const override
    {
        const bool enabled = option.state & QStyle::State_Enabled;
        const bool hover = enabled && (option.state & QStyle::State_MouseOver);
        const int item = index.data(Qt::UserRole).toInt();
        // Markiert (aktueller Hintergrund): wie gewählte Kacheln anderswo, kräftiger Rahmen in der Akzentfarbe
        const bool marked = m_source.tileMarked(item);
        const double inset = marked ? 1.0 : 0.5;
        const QRectF r = QRectF(option.rect).adjusted(inset, inset, -inset, -inset);
        p->save();
        p->setRenderHint(QPainter::Antialiasing);
        p->setPen(QPen(hover || marked ? theme::color(theme::Ui::Accent) : theme::color(theme::Ui::FieldBorder), marked ? 2.0 : hover ? 1.5 : 1.0));
        p->setBrush(marked ? theme::color(theme::Ui::Checked) : hover ? theme::color(theme::Ui::Hover) : theme::color(theme::Ui::Field));
        const double radius = std::min(8.0, r.width() * 0.14);
        p->drawRoundedRect(r, radius, radius);
        const int pad = std::max(3, int(std::round(std::min(r.width(), r.height()) * 0.1)));
        const QSize inner = option.rect.size() - QSize(2 * pad, 2 * pad);
        const qreal dpr = m_view->devicePixelRatioF();
        const QPixmap pm = m_source.tileThumbnail(item, inner, dpr);
        if (!pm.isNull()) {
            if (!enabled)
                p->setOpacity(0.35);
            const QSizeF logical = QSizeF(pm.size()) / pm.devicePixelRatio();
            p->drawPixmap(QPointF(option.rect.center().x() + 1 - logical.width() / 2.0, option.rect.center().y() + 1 - logical.height() / 2.0), pm);
        } else {
            m_view->repaintSoon();
        }
        p->setOpacity(1.0);
        // Favorit: Stern oben rechts (immer, wenn Favorit; sonst unter der Maus zum Anklicken)
        if (const QString area = m_source.tileUsageArea(); !area.isEmpty() && enabled) {
            const bool favorite = Usage::instance().isFavorite(area, m_source.tileId(item));
            if (favorite || hover)
                paintFavoriteStar(*p, favoriteStarRect(option.rect), favorite);
        }
        p->restore();
    }

private:
    TileSource& m_source;
    TileView* m_view;
};

TileView::TileView(TileSource& source, int columns, bool scrolling, QWidget* parent)
    : QListView(parent)
    , m_source(source)
    , m_columns(std::max(1, columns))
    , m_scrolling(scrolling)
{
    setObjectName(QStringLiteral("simpleTiles"));
    m_model = new TileModel(source, this);
    setModel(m_model);
    setItemDelegate(new TileDelegate(source, this));
    setViewMode(QListView::IconMode);
    setMovement(QListView::Static);
    setResizeMode(QListView::Adjust);
    setFlow(QListView::LeftToRight);
    setWrapping(true);
    setUniformItemSizes(true);
    setSpacing(0);
    setSelectionMode(QAbstractItemView::NoSelection);
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setDragEnabled(false);
    setFrameShape(QFrame::NoFrame);
    setFocusPolicy(Qt::NoFocus);
    setMouseTracking(true);
    viewport()->setAttribute(Qt::WA_Hover);
    viewport()->setCursor(Qt::PointingHandCursor);
    viewport()->setAutoFillBackground(false);
    setAutoFillBackground(false);
    setStyleSheet(QStringLiteral("QListView { background: transparent; border: none; }"));
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(scrolling ? Qt::ScrollBarAsNeeded : Qt::ScrollBarAlwaysOff);
    setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    setSizePolicy(QSizePolicy::Expanding, scrolling ? QSizePolicy::Expanding : QSizePolicy::Fixed);
    if (scrolling)
        verticalScrollBar()->setSingleStep(24);
}

void TileView::setItems(const QList<int>& items)
{
    m_retries = 0;
    m_model->setItems(items);
    fit();
}

const QList<int>& TileView::items() const
{
    return m_model->items();
}

QString TileView::idAt(int row) const
{
    return m_model->index(row).data(kIdRole).toString();
}

int TileView::rowOf(const QString& id) const
{
    for (int i = 0; i < m_model->rowCount(); ++i)
        if (idAt(i) == id)
            return i;
    return -1;
}

QRect TileView::tileRect(int row) const
{
    return visualRect(m_model->index(row));
}

QRect TileView::starRect(int row) const
{
    return m_source.tileUsageArea().isEmpty() ? QRect() : favoriteStarRect(tileRect(row));
}

void TileView::repaintSoon()
{
    if (++m_retries > 60)
        return; // kommt nicht mehr (Quelle ohne Bild): nicht endlos
    QTimer::singleShot(80, viewport(), [this] { viewport()->update(); });
}

void TileView::refresh()
{
    m_retries = 0;
    m_model->touch();
    viewport()->update();
}

void TileView::fit()
{
    // Nicht rekursiv: Höhe und Raster ändern lösen Resize-Ereignisse aus, die wieder hierher führen (Querformat mit zwei
    // Spalten: Rollbalken des Registers erscheint und verschwindet). Dann einmal danach, ausserhalb dieser Kette
    if (m_fitting) {
        if (!m_refit) {
            m_refit = true;
            QTimer::singleShot(0, this, [this] {
                m_refit = false;
                fit();
            });
        }
        return;
    }
    m_fitting = true;
    const auto done = qScopeGuard([this] { m_fitting = false; });
    // Raster: je Spalte Kachel und Abstand (die Kachel steht mittig in ihrer Zelle); die Layoutfläche der Liste zieht bei
    // «Rollbalken nach Bedarf» dessen Breite ab, auch wenn er nicht zu sehen ist
    int available = m_scrolling ? viewport()->width() : width();
    if (m_scrolling && !verticalScrollBar()->isVisible())
        available -= style()->pixelMetric(QStyle::PM_ScrollBarExtent, nullptr, verticalScrollBar());
    if (!m_scrolling) {
        // Im Rollbereich des Registers: dessen Rollbalken immer abziehen. Sonst würden die Kacheln kleiner, sobald er
        // erscheint, der Inhalt passte wieder, er verschwände … (Rollbereich und Kacheln schaukeln sich bis zum Absturz auf)
        // Im QScrollArea nicht nach der Sichtbarkeit des Rollbalkens fragen: während der Rollbereich seinen Inhalt neu
        // einpasst, ist sie noch die alte, und Breite und Höhe schaukeln sich ohne Ende auf (Absturz beim Wechsel der
        // Fenstergrösse). Stattdessen die äussere Breite des Rollbereichs, als stünde der Rollbalken immer da
        for (QWidget* w = parentWidget(); w; w = w->parentWidget())
            if (auto* area = qobject_cast<QAbstractScrollArea*>(w)) {
                if (area->verticalScrollBarPolicy() == Qt::ScrollBarAsNeeded) {
                    const int extent = style()->pixelMetric(QStyle::PM_ScrollBarExtent, nullptr, area->verticalScrollBar());
                    auto* scroll = qobject_cast<QScrollArea*>(area);
                    if (scroll && scroll->widgetResizable() && scroll->widget() && scroll->widget()->isAncestorOf(this)) {
                        const int margins = scroll->widget()->width() - width(); // Ränder um diese Liste im Inhalt
                        available = area->width() - 2 * area->frameWidth() - extent - margins;
                    } else if (!area->verticalScrollBar()->isVisible()) {
                        available -= extent;
                    }
                }
                break;
            }
    }
    available = std::max(40, available - 1);
    const int cell = std::max(24, available / m_columns);
    const int tile = cell - kGap;
    m_tile = QSize(tile, std::max(16, int(std::lround(tile * m_aspect))));
    if (const QSize grid(cell, m_tile.height() + kGap); grid != gridSize())
        setGridSize(grid);
    if (!m_scrolling) {
        const int n = m_model->rowCount();
        int rows = (n + m_columns - 1) / m_columns;
        if (m_maxRows > 0)
            rows = std::min(rows, m_maxRows);
        const int height = std::max(0, rows * (m_tile.height() + kGap));
        if (height != minimumHeight() || height != maximumHeight())
            setFixedHeight(height);
    }
    doItemsLayout();
    viewport()->update();
}

void TileView::resizeEvent(QResizeEvent* event)
{
    QListView::resizeEvent(event);
    fit();
}

void TileView::mousePressEvent(QMouseEvent* event)
{
    m_dragging = false;
    m_pressed = QPersistentModelIndex();
    if (event->button() != Qt::LeftButton) {
        QListView::mousePressEvent(event);
        return;
    }
    m_pressPos = event->position().toPoint();
    const QModelIndex index = indexAt(m_pressPos);
    // Stern: Favorit an/aus (kein Einfügen, kein Ziehen)
    if (const QString area = m_source.tileUsageArea(); !area.isEmpty() && index.isValid() && (index.flags() & Qt::ItemIsEnabled)
        && starRect(index.row()).adjusted(-2, -2, 2, 2).contains(m_pressPos)) {
        Usage::instance().toggleFavorite(area, index.data(kIdRole).toString());
        viewport()->update();
        event->accept();
        return;
    }
    if (index.isValid() && (index.flags() & Qt::ItemIsEnabled))
        m_pressed = index;
    event->accept();
}

void TileView::mouseMoveEvent(QMouseEvent* event)
{
    if (m_pressed.isValid() && !m_dragging && (event->buttons() & Qt::LeftButton)
        && (event->position().toPoint() - m_pressPos).manhattanLength() >= QApplication::startDragDistance()) {
        m_dragging = true;
        const int item = m_pressed.data(Qt::UserRole).toInt();
        m_pressed = QPersistentModelIndex();
        auto* mime = new QMimeData;
        mime->setData(SimpleSidebar::mimeFormat(), m_source.tileDragData(item).toUtf8());
        simpledrag::start(this, mime, m_source.tileThumbnail(item, QSize(48, 48), devicePixelRatioF()));
        return;
    }
    QListView::mouseMoveEvent(event);
}

void TileView::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && !m_dragging && m_pressed.isValid() && indexAt(event->position().toPoint()) == QModelIndex(m_pressed)) {
        const QString id = m_pressed.data(kIdRole).toString();
        m_pressed = QPersistentModelIndex();
        emit elementActivated(id);
        event->accept();
        return;
    }
    m_pressed = QPersistentModelIndex();
    m_dragging = false;
    QListView::mouseReleaseEvent(event);
}

void TileView::leaveEvent(QEvent* event)
{
    QListView::leaveEvent(event);
    viewport()->update();
}

bool TileView::viewportEvent(QEvent* event)
{
    return QListView::viewportEvent(event);
}

// --- Vorschaubilder mit der echten Darstellung -----------------------------------------------------------------------

// Unsichtbare Zeichenfläche auf einem kleinen Dokument: die Objekte werden wie auf der Seite gezeichnet
struct ElementsRegister::Renderer {
    Editor editor;
    std::unique_ptr<Canvas> canvas;
    Renderer() { canvas = std::make_unique<Canvas>(editor); }
    ~Renderer() { canvas.reset(); }

    // Objekte (Seitenkoordinaten) in bounds auf ein Bild der Grösse px (Gerätepixel); map: Seite → Bild
    QImage render(std::vector<std::unique_ptr<DrawObject>> objects, const QRectF& bounds, const QSize& px, double pad, QTransform* map)
    {
        QImage img(px, QImage::Format_ARGB32_Premultiplied);
        img.fill(Qt::transparent);
        if (bounds.width() <= 0 || bounds.height() <= 0 || objects.empty())
            return img;
        auto doc = std::make_unique<Document>(bounds.size());
        const NodeId layer = doc->page(0).child(0)->id();
        {
            Transaction tx(*doc, QStringLiteral("Vorschau"));
            for (std::unique_ptr<DrawObject>& o : objects) {
                o->applyTransform(QTransform::fromTranslate(-bounds.left(), -bounds.top()));
                tx.insert(layer, -1, std::move(o));
            }
            tx.commit();
        }
        editor.setDocument(std::move(doc), QString());
        const double scale = std::min(px.width() * (1.0 - 2 * pad) / bounds.width(), px.height() * (1.0 - 2 * pad) / bounds.height());
        const QPointF offset((px.width() - bounds.width() * scale) / 2.0, (px.height() - bounds.height() * scale) / 2.0);
        QPainter p(&img);
        p.setRenderHint(QPainter::Antialiasing);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        canvas->renderPage(p, 0, scale, offset, false);
        p.end();
        if (map)
            *map = QTransform::fromTranslate(-bounds.left(), -bounds.top()) * QTransform::fromScale(scale, scale) * QTransform::fromTranslate(offset.x(), offset.y());
        return img;
    }
};

// --- Register -------------------------------------------------------------------------------------------------------------

ElementsRegister::ElementsRegister(SimpleSidebar& bar, QWidget* parent)
    : QWidget(parent)
    , m_bar(bar)
{
    setObjectName(QStringLiteral("simpleElements"));
    auto* box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    box->setSpacing(0);
    // Suche über alles
    auto* searchRow = new QWidget(this);
    auto* searchBox = new QVBoxLayout(searchRow);
    searchBox->setContentsMargins(12, 4, 12, 6);
    m_search = new QLineEdit(searchRow);
    m_search->setObjectName(QStringLiteral("simpleElementSearch"));
    m_search->setPlaceholderText(SimpleSidebar::tr("Formen, Symbole, Sticker … suchen"));
    m_search->setClearButtonEnabled(true);
    m_search->addAction(icon(QStringLiteral("zoom-in")), QLineEdit::LeadingPosition);
    m_search->setMinimumHeight(30);
    searchBox->addWidget(m_search);
    box->addWidget(searchRow);
    m_pages = new QStackedWidget(this);
    box->addWidget(m_pages, 1);

    m_searchTimer = new QTimer(this);
    m_searchTimer->setSingleShot(true);
    m_searchTimer->setInterval(160);
    connect(m_searchTimer, &QTimer::timeout, this, &ElementsRegister::runSearch);
    connect(m_search, &QLineEdit::textChanged, this, [this] { m_searchTimer->start(); });
    connect(m_search, &QLineEdit::returnPressed, this, [this] {
        // Eingabe: das erste Ergebnis einfügen
        runSearch();
        if (!m_resultViews.isEmpty() && !m_resultViews.first()->items().isEmpty())
            activate(m_resultViews.first()->idAt(0));
    });

    m_queueTimer = new QTimer(this);
    m_queueTimer->setSingleShot(true);
    m_queueTimer->setInterval(0);
    connect(m_queueTimer, &QTimer::timeout, this, &ElementsRegister::renderQueued);
    m_contextTimer = new QTimer(this);
    m_contextTimer->setSingleShot(true);
    m_contextTimer->setInterval(300);
    connect(m_contextTimer, &QTimer::timeout, this, [this] { updateContext(); });
    auto later = [this] {
        if (m_built)
            m_contextTimer->start();
    };
    connect(&m_bar.editor(), &Editor::documentChanged, this, later);
    connect(&m_bar.editor(), &Editor::documentReplaced, this, later);
    connect(&m_bar.editor(), &Editor::currentPageChanged, this, later);
    theme::bind(this, [this] {
        setStyleSheet(registerStyleSheet() + theme::css(QStringLiteral(
                                                 "QToolButton#simpleShowAll, QToolButton#simpleGroupAll { border: none; background: transparent;"
                                                 " color: @accent; padding: 2px 2px; font-size: 11px; }"
                                                 "QToolButton#simpleShowAll:hover, QToolButton#simpleGroupAll:hover { text-decoration: underline; }"
                                                 "QToolButton#simpleElementsBack { border: none; background: transparent; color: @accent; padding: 3px 2px;"
                                                 " font-weight: bold; }"
                                                 "QToolButton#simpleElementsBack:hover { text-decoration: underline; }")));
        if (m_built)
            updateContext(true);
    });
}

ElementsRegister::~ElementsRegister() = default;

void ElementsRegister::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    ensureBuilt();
    refreshStates();
}

void ElementsRegister::ensureBuilt()
{
    if (m_built)
        return;
    m_built = true;
    m_catalog = std::make_unique<Catalog>();
    m_colors = elementColors(m_bar.editor());

    // Übersicht
    m_overviewPage = new QScrollArea(m_pages);
    m_overviewPage->setObjectName(QStringLiteral("simpleElementsOverview"));
    m_overviewPage->setWidgetResizable(true);
    m_overviewPage->setFrameShape(QFrame::NoFrame);
    m_overviewPage->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_pages->addWidget(m_overviewPage);
    buildOverview();

    // Suchergebnisse
    m_resultsPage = new QScrollArea(m_pages);
    m_resultsPage->setObjectName(QStringLiteral("simpleElementsResults"));
    m_resultsPage->setWidgetResizable(true);
    m_resultsPage->setFrameShape(QFrame::NoFrame);
    m_resultsPage->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_resultsBody = new QWidget(m_resultsPage);
    m_resultsBox = new QVBoxLayout(m_resultsBody);
    m_resultsBox->setContentsMargins(12, 2, 12, 12);
    m_resultsBox->setSpacing(4);
    m_resultsPage->setWidget(m_resultsBody);
    m_pages->addWidget(m_resultsPage);

    // «Alle anzeigen»
    m_sectionPage = new QWidget(m_pages);
    m_sectionPage->setObjectName(QStringLiteral("simpleElementsSection"));
    auto* page = new QVBoxLayout(m_sectionPage);
    page->setContentsMargins(0, 0, 0, 0);
    page->setSpacing(4);
    auto* head = new QHBoxLayout;
    head->setContentsMargins(8, 0, 12, 0);
    m_back = new QToolButton(m_sectionPage);
    m_back->setObjectName(QStringLiteral("simpleElementsBack"));
    m_back->setText(SimpleSidebar::tr("‹ Elemente"));
    m_back->setToolTip(SimpleSidebar::tr("Zurück zur Übersicht der Elemente"));
    m_back->setCursor(Qt::PointingHandCursor);
    connect(m_back, &QToolButton::clicked, this, [this] {
        if (!m_group.isEmpty()) {
            openGroup(QString());
            return;
        }
        // Grafiken: aus einem Thema zurück zu den Themen
        if (m_section == Section::Graphics && m_graphicsPane && m_graphicsPane->back())
            return;
        if (m_search->text().trimmed().isEmpty()) {
            showOverview();
        } else {
            m_pages->setCurrentWidget(m_resultsPage);
            setProperty("helpTopic", QVariant());
        }
    });
    head->addWidget(m_back);
    head->addStretch(1);
    m_sectionTitle = new QLabel(m_sectionPage);
    m_sectionTitle->setObjectName(QStringLiteral("simpleElementsSectionTitle"));
    QFont tf = m_sectionTitle->font();
    tf.setBold(true);
    m_sectionTitle->setFont(tf);
    head->addWidget(m_sectionTitle);
    page->addLayout(head);
    auto* scoped = new QHBoxLayout;
    scoped->setContentsMargins(12, 0, 12, 0);
    m_sectionSearch = new QLineEdit(m_sectionPage);
    m_sectionSearch->setObjectName(QStringLiteral("simpleElementSectionSearch"));
    m_sectionSearch->setClearButtonEnabled(true);
    m_sectionSearch->addAction(icon(QStringLiteral("zoom-in")), QLineEdit::LeadingPosition);
    m_sectionSearch->setMinimumHeight(28);
    scoped->addWidget(m_sectionSearch);
    page->addLayout(scoped);
    auto* sectionTimer = new QTimer(this);
    sectionTimer->setSingleShot(true);
    sectionTimer->setInterval(160);
    connect(sectionTimer, &QTimer::timeout, this, &ElementsRegister::fillSection);
    connect(m_sectionSearch, &QLineEdit::textChanged, sectionTimer, qOverload<>(&QTimer::start));
    // Symbole: Umriss oder gefüllt, Kategorie
    m_iconFilters = new QWidget(m_sectionPage);
    auto* filters = new QHBoxLayout(m_iconFilters);
    filters->setContentsMargins(12, 2, 12, 2);
    filters->setSpacing(6);
    auto chip = [this](const QString& text, const QString& name) {
        auto* b = new QToolButton(m_iconFilters);
        b->setObjectName(name);
        b->setProperty("chip", true);
        b->setText(text);
        b->setCheckable(true);
        b->setAutoExclusive(true);
        b->setCursor(Qt::PointingHandCursor);
        b->setFixedHeight(24);
        connect(b, &QToolButton::toggled, this, [this](bool on) {
            if (on)
                fillSection();
        });
        return b;
    };
    m_outlineChip = chip(SimpleSidebar::tr("Umriss"), QStringLiteral("simpleIconsOutline"));
    m_filledChip = chip(SimpleSidebar::tr("Gefüllt"), QStringLiteral("simpleIconsFilled"));
    m_outlineChip->setChecked(true);
    filters->addWidget(m_outlineChip);
    filters->addWidget(m_filledChip);
    m_iconCategory = new QComboBox(m_iconFilters);
    m_iconCategory->setObjectName(QStringLiteral("simpleIconsCategory"));
    m_iconCategory->addItem(SimpleSidebar::tr("Alle Kategorien"), QString());
    {
        QList<std::pair<QString, QString>> cats;
        QSet<QString> seen;
        for (const icons::Icon& ic : icons::all())
            if (!ic.category.isEmpty() && !seen.contains(ic.category)) {
                seen.insert(ic.category);
                cats.append({icons::categoryName(ic.category), ic.category});
            }
        std::sort(cats.begin(), cats.end(), [](const auto& a, const auto& b) { return QString::localeAwareCompare(a.first, b.first) < 0; });
        for (const auto& [name, key] : std::as_const(cats))
            m_iconCategory->addItem(name, key);
    }
    m_iconCategory->setMaxVisibleItems(16);
    connect(m_iconCategory, &QComboBox::currentIndexChanged, this, [this] { fillSection(); });
    filters->addWidget(m_iconCategory, 1);
    page->addWidget(m_iconFilters);
    m_iconPane = new QWidget(m_sectionPage);
    auto* iconHolder = new QHBoxLayout(m_iconPane);
    iconHolder->setContentsMargins(8, 0, 4, 8);
    m_iconView = new TileView(*this, columnsFor(Section::Icons), true, m_iconPane);
    m_iconView->setObjectName(QStringLiteral("simpleIconTiles"));
    connect(m_iconView, &TileView::elementActivated, this, &ElementsRegister::activate);
    iconHolder->addWidget(m_iconView);
    page->addWidget(m_iconPane, 1);
    m_graphicsPane = new GraphicsPane(*this, m_back, m_sectionTitle, m_sectionPage);
    m_graphicsPane->hide();
    page->addWidget(m_graphicsPane, 1);
    m_sectionScroll = new QScrollArea(m_sectionPage);
    m_sectionScroll->setObjectName(QStringLiteral("simpleElementsSectionScroll"));
    m_sectionScroll->setWidgetResizable(true);
    m_sectionScroll->setFrameShape(QFrame::NoFrame);
    m_sectionScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_sectionBody = new QWidget(m_sectionScroll);
    m_sectionBox = new QVBoxLayout(m_sectionBody);
    m_sectionBox->setContentsMargins(12, 2, 12, 12);
    m_sectionBox->setSpacing(4);
    m_sectionScroll->setWidget(m_sectionBody);
    page->addWidget(m_sectionScroll, 1);
    m_pages->addWidget(m_sectionPage);

    for (QScrollArea* area : {m_overviewPage, m_resultsPage, m_sectionScroll}) {
        area->viewport()->setAutoFillBackground(false);
        area->widget()->setAutoFillBackground(false);
    }
    m_pages->setCurrentWidget(m_overviewPage);
    updateContext(true);
}

TileView* ElementsRegister::addTiles(QVBoxLayout* box, QWidget* parent, Section section, bool scrolling, int maxRows)
{
    // Tabellen in «Alle anzeigen»: eine breite Kachel je Zeile (die Tabelle bleibt lesbar), sonst zwei
    const bool wideTables = section == Section::Tables && parent == m_sectionBody;
    auto* view = new TileView(*this, wideTables ? 1 : columnsFor(section), scrolling, parent);
    view->setMaxRows(maxRows);
    if (section == Section::Backgrounds) {
        const QSizeF page = m_bar.editor().currentPage().size();
        view->setAspect(std::clamp(page.height() / std::max(1.0, page.width()), 0.6, 1.5));
    } else if (section == Section::Strokes) {
        view->setAspect(0.62); // Striche sind breit: flache Kacheln, die Zeichen werden grösser
    } else if (section == Section::Lines) {
        view->setAspect(0.5); // Linien ebenso
    } else if (section == Section::Tables) {
        view->setAspect(wideTables ? 0.4 : 0.62); // Tabellen sind breiter als hoch
    } else if (section == Section::Mockups) {
        view->setAspect(0.74); // Fotos: etwas breiter als hoch
    } else if (section == Section::More) {
        view->setAspect(0.78); // Vorschau mit Namen darunter
    }
    connect(view, &TileView::elementActivated, this, &ElementsRegister::activate);
    box->addWidget(view);
    return view;
}

QList<int> ElementsRegister::overviewItems(Section section) const
{
    // Formen, Linien, Rahmen: die nützlichsten (Bibliothek, Runde 3)
    if (const QStringList ids = library::overviewIds(section); !ids.isEmpty()) {
        QList<int> out;
        for (const QString& id : ids)
            if (const int i = m_catalog->indexOf(id); i >= 0)
                out << i;
        if (!out.isEmpty())
            return out;
    }
    const QList<int> all = m_catalog->section(section);
    if (section == Section::Backgrounds) {
        // Entfernen, zwei Farben, ein Verlauf in der Hauptfarbe, ein Verlauf, ein Muster
        QList<int> out;
        for (const QString& id : {QStringLiteral("bg-none"), QStringLiteral("bg-grad-doc0"), QStringLiteral("bg-grad-1"), QStringLiteral("bg-pattern-0")})
            if (const int i = m_catalog->indexOf(id); i >= 0)
                out << i;
        for (int i : all)
            if (m_catalog->elements()[i].id.startsWith(QLatin1String("bg-solid-")) && out.size() < 5) {
                out.insert(1, i);
                break;
            }
        return out;
    }
    if (section == Section::Graphics) {
        // Gemischt aus den Themen und Sammlungen (graphics-keywords.txt «!overview»)
        QList<int> out;
        for (int i : graphics::overview())
            if (const int k = m_catalog->indexOf(graphics::elementId(i)); k >= 0)
                out << k;
        return out.mid(0, columnsFor(section) * overviewRows(section));
    }
    if (section == Section::Tables || section == Section::Charts) {
        // Tabellen: zwei bunte Beispiele; Diagramme: je eine Art (Säulen, Linie, Kreis, Ring) statt vier Säulen
        const QStringList ids = section == Section::Tables ? tables::overviewIds()
                                                           : QStringList{QStringLiteral("chart-column"), QStringLiteral("chart-line"),
                                                                         QStringLiteral("chart-pie"), QStringLiteral("chart-donut")};
        QList<int> out;
        for (const QString& id : ids)
            if (const int i = m_catalog->indexOf(id); i >= 0)
                out << i;
        return out;
    }
    if (section == Section::Icons) {
        // Eine bunte Auswahl der nützlichsten im Umriss (nicht Telefon in fünf Fassungen)
        QList<int> out;
        for (const char* name : {"phone", "mail", "map-pin", "clock", "calendar", "world-www", "heart", "star", "home", "car",
                                 "shopping-cart", "camera"})
            if (const int i = m_catalog->indexOf(QStringLiteral("icon-o-") + QLatin1String(name)); i >= 0)
                out << i;
        return out;
    }
    if (section == Section::Mockups) {
        // Aus jeder Gruppe das erste Foto (Flyer, Laptop, Tasse, Plakat …), dann der Reihe nach
        const int count = columnsFor(section) * overviewRows(section);
        QList<int> out;
        QSet<QString> groups;
        for (int i : all)
            if (const QString& g = m_catalog->elements()[i].group; !groups.contains(g) && out.size() < count) {
                groups.insert(g);
                out << i;
            }
        for (int i : all)
            if (out.size() < count && !out.contains(i))
                out << i;
        return out;
    }
    return all.mid(0, columnsFor(section) * overviewRows(section));
}

namespace {
// Datenpaket eines Abschnitts (ElementData.h); leer = Abschnitt ohne Daten
QString dataKey(Section section)
{
    switch (section) {
    case Section::Shapes: return QStringLiteral("shapes");
    case Section::Lines: return QStringLiteral("lines");
    case Section::Strokes: return QStringLiteral("strokes");
    case Section::Stickers: return QStringLiteral("stickers");
    case Section::Frames: return QStringLiteral("frames");
    case Section::Backgrounds: return QStringLiteral("backgrounds");
    case Section::More: return QStringLiteral("more");
    default: return {};
    }
}
} // namespace

void ElementsRegister::buildOverview()
{
    auto* body = new QWidget(m_overviewPage);
    auto* box = new QVBoxLayout(body);
    box->setContentsMargins(12, 0, 12, 12);
    box->setSpacing(4);
    // Favoriten und «Zuletzt verwendet» zuoberst (SimpleUsage.h), nur wenn es welche gibt
    auto* usage = new UsageSections(*this, QStringLiteral("elemente"), [this](const QString& id) { return m_catalog->indexOf(id); }, 4, body);
    connect(usage, &UsageSections::activated, this, &ElementsRegister::activate);
    box->addWidget(usage);
    for (int s = 0; s < SectionCount; ++s) {
        const Section section = Section(s);
        auto* head = new QHBoxLayout;
        head->setContentsMargins(0, s == 0 ? 0 : 8, 0, 0);
        QLabel* label = sectionLabel(sectionName(section), body);
        label->setObjectName(QStringLiteral("simpleSection-") + sectionKey(section));
        head->addWidget(label, 1);
        if (section != Section::More) {
            auto* all = new QToolButton(body);
            all->setObjectName(QStringLiteral("simpleShowAll"));
            all->setProperty("section", sectionKey(section));
            all->setText(SimpleSidebar::tr("Alle anzeigen ›"));
            all->setToolTip(SimpleSidebar::tr("Alle %1 zeigen").arg(sectionName(section)));
            all->setCursor(Qt::PointingHandCursor);
            connect(all, &QToolButton::clicked, this, [this, section] { openSection(section); });
            head->addWidget(all, 0, Qt::AlignBottom);
            m_showAll.insert(s, all);
        }
        box->addLayout(head);
        if (section == Section::Graphics && !graphics::available()) {
            // Ohne Datenpaket: ein Hinweis statt leerer Kacheln
            auto* missing = new QLabel(SimpleSidebar::tr("Die Grafiken sind nicht installiert (Datei «graphics/graphics.pack» fehlt)."), body);
            missing->setObjectName(QStringLiteral("simpleGraphicsMissing"));
            missing->setWordWrap(true);
            theme::bind(missing, [missing] { missing->setStyleSheet(theme::hintStyle() + QStringLiteral(" font-size: 11px;")); });
            box->addWidget(missing);
            if (QToolButton* all = m_showAll.value(s))
                all->hide();
            continue;
        }
        if (const QString key = dataKey(section); !key.isEmpty() && !elementdata::available(key)) {
            // Datenpaket des Abschnitts fehlt (data/elements-<abschnitt>.rcc): Hinweis statt leerer Kacheln
            auto* missing = new QLabel(elementdata::missingHint(sectionName(section), key), body);
            missing->setObjectName(QStringLiteral("simpleDataMissing-") + key);
            missing->setWordWrap(true);
            theme::bind(missing, [missing] { missing->setStyleSheet(theme::hintStyle() + QStringLiteral(" font-size: 11px;")); });
            box->addWidget(missing);
            if (QToolButton* all = m_showAll.value(s))
                all->hide();
            continue;
        }
        if (section == Section::Mockups && m_catalog->section(section).isEmpty()) {
            // Bibliothek fehlt (mockups.tgm): Hinweis statt Kacheln
            auto* missing = new QLabel(SimpleSidebar::tr("Die Mockup-Fotos fehlen (Datei mockups.tgm). Installieren Sie TANGENTA neu, um sie zu erhalten."), body);
            missing->setObjectName(QStringLiteral("simpleMockupsMissing"));
            missing->setWordWrap(true);
            theme::bind(missing, [missing] { missing->setStyleSheet(theme::hintStyle()); });
            box->addWidget(missing);
            if (QToolButton* all = m_showAll.value(s))
                all->hide();
            continue;
        }
        TileView* view = addTiles(box, body, section, false, overviewRows(section));
        view->setObjectName(QStringLiteral("simpleOverview-") + sectionKey(section));
        view->setItems(overviewItems(section));
        m_overview.insert(s, view);
        // Nach den Grafiken: Bild mit KI erzeugen (AiGenerate.h)
        if (section == Section::Graphics)
            box->addWidget(aigen::elementsBlock(body));
    }
    auto* hint = new QLabel(SimpleSidebar::tr("Klick fügt mitten auf der Seite ein, Ziehen legt es an die Stelle. Ein Foto auf einen Rahmen "
                                              "ziehen füllt ihn; die Farbe ändern Sie oben in der Kontextleiste."),
                            body);
    hint->setWordWrap(true);
    theme::bind(hint, [hint] { hint->setStyleSheet(theme::hintStyle() + QStringLiteral(" font-size: 11px;")); });
    box->addSpacing(6);
    box->addWidget(hint);
    box->addStretch(1);
    m_overviewPage->setWidget(body);
}

void ElementsRegister::setSearchText(const QString& text)
{
    ensureBuilt();
    {
        const QSignalBlocker block(m_search);
        m_search->setText(text);
    }
    m_searchTimer->stop();
    runSearch();
}

void ElementsRegister::showOverview()
{
    ensureBuilt();
    m_pages->setCurrentWidget(m_overviewPage);
    setProperty("helpTopic", QVariant());
}

QString ElementsRegister::currentPage() const
{
    if (!m_built || m_pages->currentWidget() == m_overviewPage)
        return QStringLiteral("overview");
    if (m_pages->currentWidget() == m_resultsPage)
        return QStringLiteral("results");
    return QStringLiteral("section:") + sectionKey(m_section);
}

void ElementsRegister::runSearch()
{
    ensureBuilt();
    const QString query = m_search->text().trimmed();
    if (query.isEmpty()) {
        showOverview();
        return;
    }
    clearBox(m_resultsBox);
    m_resultViews.clear();
    m_resultSections.clear();
    const QList<Catalog::Group> groups = m_catalog->search(query);
    for (const Catalog::Group& g : groups) {
        auto* head = new QHBoxLayout;
        head->setContentsMargins(0, m_resultSections.isEmpty() ? 0 : 8, 0, 0);
        head->addWidget(sectionLabel(QStringLiteral("%1 · %2").arg(sectionName(g.section)).arg(g.items.size()), m_resultsBody), 1);
        const int rows = g.section == Section::Icons ? 3 : 2;
        const int shown = columnsFor(g.section) * rows;
        if (g.items.size() > shown) {
            auto* all = new QToolButton(m_resultsBody);
            all->setObjectName(QStringLiteral("simpleShowAll"));
            all->setProperty("section", sectionKey(g.section));
            all->setText(SimpleSidebar::tr("Alle %1 ›").arg(g.items.size()));
            all->setCursor(Qt::PointingHandCursor);
            const Section section = g.section;
            connect(all, &QToolButton::clicked, this, [this, section, query] { openSection(section, query); });
            head->addWidget(all, 0, Qt::AlignBottom);
        }
        m_resultsBox->addLayout(head);
        TileView* view = addTiles(m_resultsBox, m_resultsBody, g.section, false, rows);
        view->setItems(g.items.mid(0, shown));
        m_resultViews << view;
        m_resultSections << g.section;
    }
    if (groups.isEmpty()) {
        auto* none = new QLabel(SimpleSidebar::tr("Nichts gefunden. Versuchen Sie ein anderes Wort, zum Beispiel «Pfeil», «Herz» oder «Sale»."),
                                m_resultsBody);
        none->setObjectName(QStringLiteral("simpleElementsNothing"));
        none->setWordWrap(true);
        theme::bind(none, [none] { none->setStyleSheet(theme::hintStyle()); });
        m_resultsBox->addWidget(none);
        // Vorschlag: das Gesuchte von der KI malen lassen (AiGenerate.h)
        m_resultsBox->addSpacing(6);
        m_resultsBox->addWidget(aigen::searchSuggestion(query, m_resultsBody));
    }
    m_resultsBox->addStretch(1);
    m_pages->setCurrentWidget(m_resultsPage);
    setProperty("helpTopic", QVariant());
    m_resultsPage->verticalScrollBar()->setValue(0);
}

void ElementsRegister::openSection(Section section, const QString& query)
{
    ensureBuilt();
    m_section = section;
    m_group.clear();
    m_back->setText(SimpleSidebar::tr("‹ Elemente"));
    if (m_graphicsPane)
        m_graphicsPane->leave(); // Grafiken beginnen bei den Themen
    m_sectionTitle->setText(sectionName(section));
    m_sectionSearch->setPlaceholderText(SimpleSidebar::tr("In «%1» suchen").arg(sectionName(section)));
    {
        const QSignalBlocker block(m_sectionSearch);
        m_sectionSearch->setText(query);
    }
    if (section == Section::Icons) {
        const QSignalBlocker a(m_outlineChip), b(m_filledChip), c(m_iconCategory);
        m_outlineChip->setChecked(true);
        m_iconCategory->setCurrentIndex(0);
    }
    m_pages->setCurrentWidget(m_sectionPage);
    // «?» der Seitenleiste: Abschnitt der Hilfe zu diesem Teil (Etappe C2: simple-elemente-<Abschnitt>)
    setProperty("helpTopic", QStringLiteral("simple-elemente-") + sectionKey(section));
    fillSection();
}

void ElementsRegister::openGroup(const QString& group)
{
    ensureBuilt();
    // Zurück zu allen Gruppen: dort weiter, wo man war (ROKA 18.12.2026: sonst stand die Liste wieder ganz oben)
    const bool back = group.isEmpty() && !m_group.isEmpty();
    if (!group.isEmpty() && m_group.isEmpty())
        m_groupsScroll = m_sectionScroll->verticalScrollBar()->value();
    m_group = group;
    m_back->setText(group.isEmpty() ? SimpleSidebar::tr("‹ Elemente") : QStringLiteral("‹ ") + sectionName(m_section));
    m_back->setToolTip(group.isEmpty() ? SimpleSidebar::tr("Zurück zur Übersicht der Elemente") : SimpleSidebar::tr("Zurück zu allen Gruppen"));
    m_sectionTitle->setText(group.isEmpty() ? sectionName(m_section) : group);
    {
        const QSignalBlocker block(m_sectionSearch);
        m_sectionSearch->clear();
    }
    fillSection();
    if (back && m_groupsScroll > 0) {
        // sobald die Liste wieder so lang ist (die Kacheln passen ihre Höhe erst nach dem Aufbau an); höchstens eine Sekunde
        QScrollBar* bar = m_sectionScroll->verticalScrollBar();
        const int value = m_groupsScroll;
        auto connection = std::make_shared<QMetaObject::Connection>();
        auto apply = [bar, value, connection] {
            bar->setValue(value);
            if (bar->value() == value)
                QObject::disconnect(*connection);
        };
        *connection = connect(bar, &QScrollBar::rangeChanged, bar, apply);
        QTimer::singleShot(0, bar, apply);
        QTimer::singleShot(1000, bar, [connection] { QObject::disconnect(*connection); });
    }
}

void ElementsRegister::fillSection()
{
    if (!m_iconView || !m_sectionBox)
        return; // noch im Aufbau
    const bool iconsShown = m_section == Section::Icons;
    const bool graphicsShown = m_section == Section::Graphics;
    m_iconFilters->setVisible(iconsShown);
    m_iconPane->setVisible(iconsShown);
    m_sectionScroll->setVisible(!iconsShown && !graphicsShown);
    m_graphicsPane->setVisible(graphicsShown);
    m_sectionViews.clear();
    const QString query = m_sectionSearch->text().trimmed();
    if (graphicsShown) {
        // Themen, ein Thema bzw. Treffer: eigene Seite (SimpleGraphicsPane.cpp)
        m_graphicsPane->showQuery(query);
        return;
    }
    if (iconsShown) {
        const bool filled = m_filledChip->isChecked();
        const QString category = m_iconCategory->currentData().toString();
        QList<int> candidates;
        if (!query.isEmpty()) {
            for (const Catalog::Group& g : m_catalog->search(query, Section::Icons))
                candidates << g.items;
        } else {
            candidates = m_catalog->section(Section::Icons);
        }
        QList<int> items;
        for (int i : std::as_const(candidates)) {
            const Element& e = m_catalog->elements()[i];
            if (e.filled != filled)
                continue;
            if (!category.isEmpty() && icons::all()[e.icon].category != category)
                continue;
            items << i;
        }
        m_iconView->setItems(items);
        m_iconView->scrollToTop();
        m_sectionViews << m_iconView;
        return;
    }
    clearBox(m_sectionBox);
    if (!query.isEmpty()) {
        QList<int> items;
        for (const Catalog::Group& g : m_catalog->search(query, m_section))
            items << g.items;
        m_sectionBox->addWidget(sectionLabel(SimpleSidebar::tr("%n Treffer", nullptr, int(items.size())), m_sectionBody));
        TileView* view = addTiles(m_sectionBox, m_sectionBody, m_section, false, 0);
        view->setItems(items);
        m_sectionViews << view;
    } else {
        // Gruppen in der Reihenfolge ihres ersten Eintrags
        QStringList order;
        QHash<QString, QList<int>> groups;
        for (int i : m_catalog->section(m_section)) {
            const QString& g = m_catalog->elements()[i].group;
            if (!groups.contains(g))
                order << g;
            groups[g] << i;
        }
        // Viele Gruppen: je Gruppe eine Reihe mit «Alle anzeigen ›» (wie im Vorbild); eine Gruppe: alle ihre Einträge
        // (Formen, Striche, Sticker, Rahmen und Raster; die anderen Abschnitte zeigen weiter alles)
        const bool grouped = m_section == Section::Shapes || m_section == Section::Strokes || m_section == Section::Stickers
                             || m_section == Section::Frames;
        const bool compact = grouped && m_group.isEmpty() && order.size() >= 4 && m_catalog->section(m_section).size() > 48;
        if (!m_group.isEmpty() && groups.contains(m_group))
            order = QStringList{m_group};
        if (m_section == Section::Charts) {
            bool any = false;
            for (int i : m_catalog->section(Section::Charts))
                any = any || isEnabled(i);
            if (!any) {
                auto* later = new QLabel(SimpleSidebar::tr("Diagramme folgen in dieser Version."), m_sectionBody);
                later->setObjectName(QStringLiteral("simpleChartsLater"));
                later->setWordWrap(true);
                theme::bind(later, [later] { later->setStyleSheet(theme::hintStyle()); });
                m_sectionBox->addWidget(later);
            }
            // Eigene Zahlen: «Diagramm …» des Hauptfensters (Art wählen, Daten eingeben oder aus Excel/Calc einfügen)
            QPushButton* data = bigButton(SimpleSidebar::tr("Daten hinzufügen"), SimpleSidebar::tr("Eigene Zahlen eintippen oder einfügen"),
                                          icon(QStringLiteral("chart-data")), m_sectionBody);
            data->setObjectName(QStringLiteral("simpleChartData"));
            QWidget* top = m_bar.window();
            QAction* action = top ? top->findChild<QAction*>(charts::dataActionName()) : nullptr;
            data->setEnabled(action && action->isEnabled());
            connect(data, &QPushButton::clicked, this, [this] {
                QWidget* w = m_bar.window();
                if (QAction* a = w ? w->findChild<QAction*>(charts::dataActionName()) : nullptr; a && a->isEnabled())
                    a->trigger();
            });
            m_sectionBox->addWidget(data);
            m_sectionBox->addSpacing(4);
        }
        for (const QString& g : std::as_const(order)) {
            const QList<int> items = groups.value(g);
            if (compact) {
                auto* head = new QHBoxLayout;
                head->setContentsMargins(0, m_sectionViews.isEmpty() ? 0 : 6, 0, 0);
                head->addWidget(sectionLabel(g, m_sectionBody), 1);
                if (items.size() > columnsFor(m_section)) {
                    auto* all = new QToolButton(m_sectionBody);
                    all->setObjectName(QStringLiteral("simpleGroupAll"));
                    all->setProperty("group", g);
                    all->setText(SimpleSidebar::tr("Alle %1 ›").arg(items.size()));
                    all->setToolTip(SimpleSidebar::tr("Alle %1 zeigen").arg(g));
                    all->setCursor(Qt::PointingHandCursor);
                    connect(all, &QToolButton::clicked, this, [this, g] { openGroup(g); });
                    head->addWidget(all, 0, Qt::AlignBottom);
                }
                m_sectionBox->addLayout(head);
            } else if (!g.isEmpty() && order.size() > 1) {
                m_sectionBox->addWidget(sectionLabel(g, m_sectionBody));
            }
            TileView* view = addTiles(m_sectionBox, m_sectionBody, m_section, false, compact ? 1 : 0);
            // Raster zeigen die Seite: Kacheln im Seitenformat
            if (std::all_of(items.begin(), items.end(), [this](int i) { return m_catalog->elements()[i].id.startsWith(QLatin1String("grid-")); })) {
                const QSizeF page = m_bar.editor().currentPage().size();
                view->setAspect(std::clamp(page.height() / std::max(1.0, page.width()), 0.6, 1.5));
            }
            // Handgezeichnete Linien: wie bei den Strichen drei breite Kacheln je Reihe
            if (m_section == Section::Lines
                && std::all_of(items.begin(), items.end(), [this](int i) { return m_catalog->elements()[i].id.startsWith(QLatin1String("hand-")); })) {
                view->setColumns(3);
                view->setAspect(0.62);
            }
            view->setItems(compact ? items.mid(0, columnsFor(m_section)) : items);
            m_sectionViews << view;
        }
    }
    m_sectionBox->addStretch(1);
    m_sectionScroll->verticalScrollBar()->setValue(0);
}

void ElementsRegister::allViews(const std::function<void(TileView*)>& fn) const
{
    for (TileView* v : m_overview)
        fn(v);
    for (TileView* v : m_resultViews)
        fn(v);
    for (TileView* v : m_sectionViews)
        fn(v);
    if (m_graphicsPane)
        for (TileView* v : m_graphicsPane->views())
            fn(v);
}

void ElementsRegister::refreshStates()
{
    if (!m_built)
        return;
    allViews([](TileView* v) { v->refresh(); });
}

bool ElementsRegister::isEnabled(int item) const
{
    if (!m_catalog || item < 0 || item >= m_catalog->elements().size())
        return false;
    const Element& e = m_catalog->elements()[item];
    if (e.section != Section::Charts)
        return true;
    QWidget* top = m_bar.window();
    const auto* action = top ? top->findChild<QAction*>(chartAction(e.id)) : nullptr;
    return action && action->isEnabled();
}

QString ElementsRegister::toolTip(int item) const
{
    const Element& e = m_catalog->elements()[item];
    if (e.section == Section::Charts && !isEnabled(item))
        return SimpleSidebar::tr("Diagramme folgen in dieser Version.");
    if (e.id.startsWith(QLatin1String("grid-")) || e.id.startsWith(QLatin1String("frame-")))
        return SimpleSidebar::tr("%1\nFoto darauf ziehen füllt den Rahmen").arg(e.name);
    if (e.section == Section::Backgrounds && !e.id.isEmpty() && e.id == m_markedBackground)
        return SimpleSidebar::tr("%1\nDer aktuelle Hintergrund dieser Seite").arg(e.name);
    if (e.section == Section::Backgrounds && e.id != QLatin1String("bg-none"))
        return SimpleSidebar::tr("%1\nKlick setzt den Hintergrund der Seite").arg(e.name);
    if (e.section == Section::Mockups)
        return SimpleSidebar::tr("%1\nKlick legt Ihre Seite ins Foto (auf eine neue Seite); ist ein Mockup gewählt, wechselt nur das Foto.").arg(e.name);
    return e.name;
}

QString ElementsRegister::tileId(int item) const
{
    return m_catalog && item >= 0 && item < m_catalog->elements().size() ? m_catalog->elements()[item].id : QString();
}

QString ElementsRegister::tileName(int item) const
{
    return m_catalog && item >= 0 && item < m_catalog->elements().size() ? m_catalog->elements()[item].name : QString();
}

QString ElementsRegister::tileDragData(int item) const
{
    return QStringLiteral("shape:") + tileId(item);
}

bool ElementsRegister::tileMarked(int item) const
{
    return !m_markedBackground.isEmpty() && tileId(item) == m_markedBackground;
}

void ElementsRegister::updateMarkedBackground()
{
    QString marked;
    const Editor& ed = m_bar.editor();
    const DrawObject* bg = ed.pageBackground();
    // Unverändert: dieselbe Füllung wie der Eintrag (mit den Farben des Dokuments), deckend
    if (bg && m_catalog && bg->effect(Effect::Transparency).maximum() <= 0.0) {
        const Fill fill = bg->style().fill;
        const ElementColors colors = elementColors(ed);
        for (int i : m_catalog->section(Section::Backgrounds)) {
            const QString& id = m_catalog->elements()[i].id;
            if (id == QLatin1String("bg-none"))
                continue;
            if (const std::optional<Fill> f = backgroundFill(id, colors); f && *f == fill) {
                marked = id;
                break;
            }
        }
    }
    if (marked == m_markedBackground)
        return;
    m_markedBackground = marked;
    if (m_built)
        allViews([](TileView* v) { v->viewport()->update(); });
}

void ElementsRegister::activate(const QString& id)
{
    if (const int i = m_catalog ? m_catalog->indexOf(id) : -1; i >= 0 && !isEnabled(i))
        return;
    m_bar.insertElement(id);
    if (id.startsWith(QLatin1String("bg-")))
        updateMarkedBackground(); // gleich markieren
    if (id != QLatin1String("bg-none"))
        Usage::instance().noteUsed(QStringLiteral("elemente"), id); // «Zuletzt verwendet»
}

bool ElementsRegister::eventFilter(QObject* watched, QEvent* event)
{
    return QWidget::eventFilter(watched, event);
}

// --- Vorschaubilder --------------------------------------------------------------------------------------------------------

void ElementsRegister::updateContext(bool force)
{
    if (!m_catalog)
        return;
    const Editor& ed = m_bar.editor();
    m_colors = elementColors(ed);
    const QSizeF page = ed.currentPage().size();
    const QString key = QStringLiteral("%1 %2 %3 %4 %5 %6 %7x%8 %9")
                            .arg(m_colors.primary.toHex(), m_colors.second.toHex(), m_colors.text.toHex(), m_colors.light.toHex(),
                                 m_colors.dark.toHex(), m_colors.font)
                            .arg(std::lround(page.width()))
                            .arg(std::lround(page.height()))
                            .arg(theme::isDark() ? 1 : 0);
    // Farben der Hintergründe: CI-Farben und die eigene Dokumentpalette zuerst
    QList<Color> colors;
    const ci::Link link = ed.ciLink();
    if (!link.isEmpty())
        colors << link.colors();
    colors << ed.document().paletteColors();
    const bool backgrounds = m_catalog->setBackgroundColors(colors);
    updateMarkedBackground();
    if (key == m_context && !force && !backgrounds)
        return;
    m_context = key;
    m_thumbs.clear();
    m_queue.clear();
    if (backgrounds || force) {
        if (TileView* v = m_overview.value(int(Section::Backgrounds)))
            v->setItems(overviewItems(Section::Backgrounds));
        if (m_sectionPage && m_pages->currentWidget() == m_sectionPage && m_section == Section::Backgrounds)
            fillSection();
        if (m_resultsPage && m_pages->currentWidget() == m_resultsPage)
            runSearch();
    }
    // Seitenverhältnis der Hintergrund-Kacheln
    const double aspect = std::clamp(page.height() / std::max(1.0, page.width()), 0.6, 1.5);
    allViews([this, aspect](TileView* v) {
        if (!v->items().isEmpty() && m_catalog->elements()[v->items().first()].section == Section::Backgrounds)
            v->setAspect(aspect);
        v->refresh();
    });
}

QString ElementsRegister::cacheKey(int item, const QSize& size, qreal dpr) const
{
    return QStringLiteral("%1|%2x%3|%4").arg(m_catalog->elements()[item].id).arg(size.width()).arg(size.height()).arg(dpr);
}

QPixmap ElementsRegister::thumbnail(int item, const QSize& size, qreal dpr)
{
    if (!m_catalog || item < 0 || item >= m_catalog->elements().size() || size.isEmpty())
        return {};
    const QString key = cacheKey(item, size, dpr);
    if (const auto it = m_thumbs.constFind(key); it != m_thumbs.constEnd())
        return *it;
    const Element& e = m_catalog->elements()[item];
    // Einfache Zeichnungen gleich, Objekte mit der Zeichenfläche nach und nach
    const bool quick = e.section == Section::Icons || e.section == Section::Charts || e.section == Section::More || e.id == QLatin1String("bg-none");
    if (quick) {
        const QPixmap pm = QPixmap::fromImage(render(item, size, dpr));
        m_thumbs.insert(key, pm);
        return pm;
    }
    for (const Request& r : std::as_const(m_queue))
        if (r.key == key)
            return {};
    m_queue.append({item, size, dpr, key});
    if (!m_queueTimer->isActive())
        m_queueTimer->start();
    return {};
}

void ElementsRegister::renderQueued()
{
    QElapsedTimer clock;
    clock.start();
    while (!m_queue.isEmpty() && clock.elapsed() < 20) {
        const Request r = m_queue.takeFirst();
        if (r.item < m_catalog->elements().size())
            m_thumbs.insert(r.key, QPixmap::fromImage(render(r.item, r.size, r.dpr)));
    }
    allViews([](TileView* v) {
        if (v->isVisible())
            v->viewport()->update();
    });
    if (!m_queue.isEmpty())
        m_queueTimer->start();
}

void ElementsRegister::flushThumbnails()
{
    ensureBuilt();
    // Sichtbare Kacheln anfordern, dann alles rechnen
    allViews([this](TileView* v) {
        if (!v->isVisible())
            return;
        const QRect area = v->viewport()->rect();
        for (int row = 0; row < v->items().size(); ++row) {
            const QRect r = v->tileRect(row);
            if (!r.intersects(area))
                continue;
            const int pad = std::max(3, int(std::round(std::min(r.width(), r.height()) * 0.1)));
            thumbnail(v->items()[row], r.size() - QSize(2 * pad, 2 * pad), v->devicePixelRatioF());
        }
    });
    while (!m_queue.isEmpty()) {
        const Request r = m_queue.takeFirst();
        m_thumbs.insert(r.key, QPixmap::fromImage(render(r.item, r.size, r.dpr)));
    }
    m_queueTimer->stop();
    allViews([](TileView* v) { v->viewport()->update(); });
}

QImage ElementsRegister::render(int item, const QSize& size, qreal dpr)
{
    const Element& e = m_catalog->elements()[item];
    const QSize px(std::max(1, int(std::lround(size.width() * dpr))), std::max(1, int(std::lround(size.height() * dpr))));
    QImage img(px, QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::transparent);
    const QColor ink = theme::color(theme::Ui::Text);
    const QColor tile = theme::color(theme::Ui::Field);
    auto finish = [&img, dpr]() {
        img.setDevicePixelRatio(dpr);
        return img;
    };
    auto readable = [&tile, &ink](const QColor& c) { return theme::contrast(c, tile) < 2.0 ? ink : c; };
    const QRectF all(0, 0, px.width(), px.height());

    // Symbole: Pfade direkt (dieselben wie beim Einfügen)
    if (e.section == Section::Icons) {
        QPainter p(&img);
        p.setRenderHint(QPainter::Antialiasing);
        const double side = std::min(px.width(), px.height()) * 0.86;
        const double s = side / 24.0;
        p.translate((px.width() - side) / 2.0, (px.height() - side) / 2.0);
        p.scale(s, s);
        const QColor color = readable((m_colors.ci ? m_colors.primary : m_colors.text).toQColor());
        const QPainterPath stroke = icons::strokePath(e.icon, e.filled);
        const QPainterPath area = icons::fillPath(e.icon, e.filled);
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(color, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawPath(stroke);
        p.setBrush(color);
        p.setPen(e.filled ? Qt::NoPen : QPen(color, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawPath(area);
        return finish();
    }
    // Mehr: echte Vorschau (Tabelle, QR-Code, QR-Rechnung, Strichcode mit Musterinhalt) auf einem weissen Blatt, darunter
    // der Name (ROKA 17.12.2026: Kacheln wie in den übrigen Abschnitten)
    if (e.section == Section::More) {
        std::unique_ptr<DrawObject> o;
        if (e.id == QLatin1String("more-qr")) {
            auto qr = std::make_unique<QrCodeObject>();
            qr->setSize(QSizeF(30, 30));
            o = std::move(qr);
        } else if (e.id == QLatin1String("more-qrbill")) {
            auto bill = std::make_unique<QrBillObject>();
            bill->setValue(QStringLiteral("account"), QStringLiteral("CH93 0076 2011 6238 5295 7"));
            bill->setValue(QStringLiteral("creditorName"), QStringLiteral("Muster AG"));
            bill->setValue(QStringLiteral("creditorStreet"), QStringLiteral("Musterstrasse"));
            bill->setValue(QStringLiteral("creditorBuilding"), QStringLiteral("1"));
            bill->setValue(QStringLiteral("creditorPostalCode"), QStringLiteral("1234"));
            bill->setValue(QStringLiteral("creditorTown"), QStringLiteral("Musterhausen"));
            o = std::move(bill);
        } else if (e.id == QLatin1String("more-barcode")) {
            auto code = std::make_unique<BarcodeObject>();
            code->setContent(barcode::Type::Ean13, QStringLiteral("761234567890"));
            code->setNaturalSize();
            o = std::move(code);
        } else {
            o = makeElement(e.id, m_bar.editor(), 60.0, m_colors);
        }
        QPainter p(&img);
        p.setRenderHint(QPainter::Antialiasing);
        const double caption = std::round(px.height() * 0.22);
        const QRectF card(px.width() * 0.04, px.height() * 0.03, px.width() * 0.92, px.height() - caption - px.height() * 0.05);
        p.setPen(theme::isDark() ? Qt::NoPen : QPen(QColor(0, 0, 0, 30), std::max(1.0, dpr * 0.8)));
        p.setBrush(QColor(255, 255, 255));
        p.drawRoundedRect(card, 4 * dpr, 4 * dpr);
        if (o) {
            if (!m_renderer)
                m_renderer = std::make_unique<Renderer>();
            const QRectF bounds = o->boundingRect();
            std::vector<std::unique_ptr<DrawObject>> objects;
            objects.push_back(std::move(o));
            const QImage art = m_renderer->render(std::move(objects), bounds, card.size().toSize(), 0.1, nullptr);
            p.drawImage(card.topLeft(), art);
        }
        QFont f = font();
        f.setPixelSize(std::max(8, int(std::lround(11.5 * dpr))));
        p.setFont(f);
        p.setPen(ink);
        const QRectF label(0, card.bottom(), px.width(), px.height() - card.bottom());
        p.drawText(label, Qt::AlignCenter, QFontMetrics(f).elidedText(e.name, Qt::ElideRight, px.width() - 4));
        return finish();
    }
    // Diagramme: das echte Diagramm der Vorlage ohne Schrift, in den Farben des Dokuments (SimpleChartGallery.cpp)
    if (e.section == Section::Charts) {
        img = charts::thumbnail(e.id, m_bar.editor(), px);
        return finish();
    }
    // Grafiken: mit der echten Darstellung (Verläufe, Unschärfe); dunkle Logos im dunklen Schema auf hellem Grund
    if (e.section == Section::Graphics) {
        if (!m_renderer)
            m_renderer = std::make_unique<Renderer>();
        std::unique_ptr<DrawObject> o = makeElement(e.id, m_bar.editor(), 60.0, m_colors);
        if (!o)
            return finish();
        const QRectF bounds = visualBounds(*o);
        const graphics::Graphic& g = graphics::all()[e.graphic];
        const bool chip = theme::isDark() && g.collection == graphics::Collection::SimpleIcons && g.brand
                          && theme::contrast(o->style().fill.representativeColor().value_or(*g.brand).toQColor(), tile) < 2.2;
        std::vector<std::unique_ptr<DrawObject>> objects;
        objects.push_back(std::move(o));
        const QImage art = m_renderer->render(std::move(objects), bounds, px, chip ? 0.2 : 0.04, nullptr);
        if (!chip) {
            img = art;
            return finish();
        }
        QPainter p(&img);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0xf4, 0xf5, 0xf7));
        const double side = std::min(all.width(), all.height()) * 0.92;
        const QRectF disc(all.center().x() - side / 2, all.center().y() - side / 2, side, side);
        p.drawRoundedRect(disc, side * 0.22, side * 0.22);
        p.drawImage(0, 0, art);
        p.end();
        return finish();
    }
    // Mockups: Foto mit dem Musterdesign (SimpleMockups.cpp)
    if (e.section == Section::Mockups) {
        img = mockups::thumbnail(e.id, px);
        if (img.isNull()) {
            img = QImage(px, QImage::Format_ARGB32_Premultiplied);
            img.fill(Qt::transparent);
        }
        return finish();
    }
    // Hintergrund entfernen: leere Seite, rot durchgestrichen
    if (e.id == QLatin1String("bg-none")) {
        QPainter p(&img);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF page = all.adjusted(all.width() * 0.08, all.height() * 0.06, -all.width() * 0.08, -all.height() * 0.06);
        p.setPen(QPen(theme::color(theme::Ui::MutedText), std::max(1.0, dpr), Qt::DashLine));
        p.setBrush(Qt::white);
        p.drawRect(page);
        p.setPen(QPen(QColor(0xd2, 0x3a, 0x2f), std::max(1.5, 2.0 * dpr), Qt::SolidLine, Qt::RoundCap));
        p.drawLine(page.bottomLeft() + QPointF(page.width() * 0.12, -page.height() * 0.12),
                   page.topRight() + QPointF(-page.width() * 0.12, page.height() * 0.12));
        return finish();
    }
    if (!m_renderer)
        m_renderer = std::make_unique<Renderer>();
    const Editor& ed = m_bar.editor();
    std::vector<std::unique_ptr<DrawObject>> objects;
    QList<QPainterPath> frames;
    QRectF bounds;
    double pad = 0.05;
    bool pageOutline = false;
    bool plainFrame = false; // das Element selbst ist ein Fotorahmen (kein Gerät, kein Papier …)
    bool fadeRight = false; // Tabelle rechts abgeschnitten: dort ausblenden
    if (e.section == Section::Backgrounds) {
        // Seitenform; Muster als Ausschnitt (sonst wären die Kacheln zu klein, um sie zu erkennen)
        const QSizeF page = ed.currentPage().size();
        const double aspect = page.height() / std::max(1.0, page.width());
        const bool pattern = e.id.startsWith(QLatin1String("bg-pattern-"));
        const QSizeF size = pattern ? QSizeF(70.0, 70.0 * aspect) : page;
        const std::optional<Fill> fill = backgroundFill(e.id, m_colors);
        if (fill) {
            auto r = std::make_unique<RectangleObject>(size);
            Style s;
            s.fill = *fill;
            s.stroke.reset();
            r->setStyle(s);
            objects.push_back(std::move(r));
        }
        bounds = QRectF(QPointF(0, 0), size);
        pad = 0.0;
        pageOutline = true;
    } else if (e.id.startsWith(QLatin1String("grid-"))) {
        const QSizeF page = ed.currentPage().size();
        auto sheet = std::make_unique<RectangleObject>(page);
        Style s;
        s.fill = Fill::solid(Color(255, 255, 255));
        s.stroke = Color(0xb8, 0xbe, 0xc6);
        s.strokeWidth = page.width() * 0.004;
        sheet->setStyle(s);
        objects.push_back(std::move(sheet));
        std::unique_ptr<DrawObject> grid = makeElement(e.id, ed, page.width() / 3.0, m_colors);
        if (grid) {
            collectFrames(*grid, frames);
            objects.push_back(std::move(grid));
        }
        bounds = QRectF(QPointF(0, 0), page);
        pad = 0.02;
    } else {
        // Formen, Linien, Sticker und Rahmen in einer festen Breite; Linien im Bildchen kräftiger (sonst nur Haarlinien)
        // Handgezeichnete Linien (hand-stroke-…) sind Striche: gefüllt wie dort
        const bool hand = e.id.startsWith(QLatin1String("hand-stroke-"));
        const bool thin = (e.section == Section::Lines && !hand) || e.id.startsWith(QLatin1String("brush-"));
        const double width = thin ? 24.0 : 60.0;
        std::unique_ptr<DrawObject> o = makeElement(e.id, ed, width, m_colors);
        if (o && thin) {
            Style st = o->style();
            st.strokeWidth *= 3.0;
            o->setStyle(st);
            if (auto* curve = dynamic_cast<CurveObject*>(o.get()); curve && curve->media().isActive()) {
                ArtisticMedia m = curve->media();
                m.width *= 1.4;
                curve->setMedia(m);
            }
        }
        if (o && (e.section == Section::Strokes || hand) && !thin) {
            // Feine Striche im Bildchen etwas kräftiger: eine Kontur in der Farbe der Fläche, etwa ein Bildpunkt breit
            const QRectF b = o->boundingRect();
            const double pxPerMm = std::min(px.width() * 0.9 / std::max(0.1, b.width()), px.height() * 0.9 / std::max(0.1, b.height()));
            Style st = o->style();
            st.stroke = st.fill.color;
            st.strokeWidth = 0.9 * dpr / std::max(1e-6, pxPerMm);
            st.join = Style::Join::Round;
            o->setStyle(st);
        }
        if (o) {
            plainFrame = node_cast<SuperClipObject>(o.get()) != nullptr;
            collectFrames(*o, frames);
            bounds = visualBounds(*o);
            objects.push_back(std::move(o));
        }
        if (thin)
            pad = 0.1;
        if (e.section == Section::Tables && !bounds.isEmpty()) {
            // Tabellen: Ausschnitt oben links im Seitenverhältnis der Kachel (wie gedruckt lesbar statt winzig ganz);
            // höchstens ein Drittel fällt rechts weg, der Rand dort blendet aus
            const double aspect = double(px.height()) / std::max(1, px.width());
            const double wanted = bounds.height() / aspect;
            if (wanted < bounds.width()) {
                const double width = std::max(wanted, bounds.width() * 0.68);
                fadeRight = width < bounds.width() - 1e-6;
                bounds.setWidth(width);
            }
            if (bounds.width() * aspect < bounds.height())
                bounds.setHeight(bounds.width() * aspect);
            pad = 0.045;
        }
    }
    if (objects.empty() || bounds.isEmpty())
        return finish();
    QTransform map;
    img = m_renderer->render(std::move(objects), bounds, px, pad, &map);
    if (theme::isDark() && e.section == Section::Frames && !e.id.startsWith(QLatin1String("grid-"))) {
        // Dunkle Gehäuse und Filmstreifen verschwänden auf der dunklen Kachel: ein feiner heller Saum
        QImage rim(img.size(), QImage::Format_ARGB32_Premultiplied);
        rim.fill(QColor(255, 255, 255, 70));
        {
            QPainter mask(&rim);
            mask.setCompositionMode(QPainter::CompositionMode_DestinationIn);
            mask.drawImage(0, 0, img);
        }
        QImage out(img.size(), QImage::Format_ARGB32_Premultiplied);
        out.fill(Qt::transparent);
        {
            QPainter op(&out);
            const double d = std::max(1.0, 1.1 * dpr);
            for (const QPointF& o : {QPointF(d, 0), QPointF(-d, 0), QPointF(0, d), QPointF(0, -d)})
                op.drawImage(o, rim);
            op.drawImage(0, 0, img);
        }
        img = out;
    }
    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing);
    if (fadeRight) {
        // Schnittkante weich: rechts die letzten 14 % durchsichtig werden lassen (passt zu jeder Kachelfarbe)
        QLinearGradient fade(QPointF(img.width() * 0.86, 0), QPointF(img.width() * (1.0 - pad * 0.5), 0));
        fade.setColorAt(0, QColor(0, 0, 0, 255));
        fade.setColorAt(1, QColor(0, 0, 0, 0));
        p.setCompositionMode(QPainter::CompositionMode_DestinationIn);
        p.fillRect(img.rect(), fade);
        p.setCompositionMode(QPainter::CompositionMode_SourceOver);
    }
    if (pageOutline) {
        p.setPen(QPen(QColor(0, 0, 0, 60), std::max(1.0, dpr * 0.8)));
        p.setBrush(Qt::NoBrush);
        p.drawRect(QRectF(img.rect()).adjusted(0.5, 0.5, -0.5, -0.5));
    }
    // Fotorahmen: gestrichelter Rand und Landschaft, wie der Platzhalter auf der Seite; Geräte, Papier und Ornamente
    // zeigen ihren Rand selbst (nur die Landschaft)
    const QColor frameInk(0x6a, 0x71, 0x7d);
    const bool grid = e.id.startsWith(QLatin1String("grid-"));
    for (const QPainterPath& f : std::as_const(frames)) {
        const QPainterPath mapped = map.map(f);
        // Raster: die Felder trennt schon der Abstand; das Zeichen nur in Feldern, die gross genug sind
        if (!grid && plainFrame) {
            p.setPen(QPen(frameInk, std::max(1.0, dpr * 0.9), Qt::DashLine));
            p.setBrush(Qt::NoBrush);
            p.drawPath(mapped);
        }
        const QRectF box = mapped.boundingRect();
        if (!grid || std::min(box.width(), box.height()) >= 16 * dpr)
            photoGlyph(p, box, frameInk);
    }
    p.end();
    return finish();
}

} // namespace vek::simple
