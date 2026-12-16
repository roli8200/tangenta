#include "SimplePageStrip.h"

#include "Canvas.h"
#include "Editor.h"
#include "Icons.h"
#include "PagesDocker.h"
#include "Serialization.h"
#include "Theme.h"

#include <QComboBox>
#include <QCryptographicHash>
#include <QDockWidget>
#include <QHBoxLayout>
#include <QJsonDocument>
#include <QLineEdit>
#include <QMainWindow>
#include <QMenu>
#include <QPainter>
#include <QScrollBar>
#include <QStyle>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

#include <cmath>

namespace vek {

namespace {

// Höhe der Miniaturen im Streifen (kompakt: kCompactExtent, die Nummer steht dann in der Miniatur)
constexpr int kExtent = 64;
constexpr int kCompactExtent = 40;
// Eintrag hat seine Miniatur (sonst Platzhalter)
constexpr int kRenderedRole = Qt::UserRole + 1;

// Kennung des sichtbaren Inhalts einer Seite (wie das Andockfenster Seiten): unverändert = Miniatur bleibt
QByteArray pageSignature(const Document& doc, int index)
{
    QByteArray data = QJsonDocument(serial::toJson(doc.page(index))).toJson(QJsonDocument::Compact);
    data += QJsonDocument(serial::toJson(doc.masterPage())).toJson(QJsonDocument::Compact);
    return QCryptographicHash::hash(data, QCryptographicHash::Md5);
}

} // namespace

SimplePageStrip::SimplePageStrip(Editor& editor, Canvas& canvas, QWidget* parent)
    : QWidget(parent), m_editor(editor), m_canvas(canvas)
{
    setObjectName(QStringLiteral("simplePageStripContent"));
    auto* row = new QHBoxLayout(this);
    row->setContentsMargins(8, 4, 8, 4);
    row->setSpacing(8);

    m_list = new PageThumbnailList(this);
    m_list->setObjectName(QStringLiteral("simplePageList"));
    m_list->setViewMode(QListView::IconMode);
    m_list->setFlow(QListView::LeftToRight);
    m_list->setWrapping(false);
    m_list->setMovement(QListView::Static);
    m_list->setDragEnabled(false); // eigenes Ziehen (PageThumbnailList), wie im Andockfenster Seiten
    m_list->setDragDropMode(QAbstractItemView::NoDragDrop);
    m_list->setSpacing(4);
    m_list->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_list->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_list->setFrameShape(QFrame::NoFrame);
    m_list->setContextMenuPolicy(Qt::CustomContextMenu);
    // so breit wie die Seiten (rebuild), «+» gleich dahinter; bei vielen Seiten rollt der Streifen
    m_list->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    {
        // Höhe und Raster nach der Grösse der Miniaturen (applyExtent); keine weisse Fläche um die Liste
        theme::bind(m_list, [this] {
            m_list->setStyleSheet(theme::css(QStringLiteral(
                "QListWidget#simplePageList { background: transparent; }"
                "QListWidget#simplePageList::item { border: 2px solid transparent; border-radius: 4px; color: @mutedText; }"
                "QListWidget#simplePageList::item:selected { border-color: @accent; background: @checked; color: @text; }"
                "QListWidget#simplePageList::item:hover:!selected { background: @hover; }")));
        });
    }
    row->addWidget(m_list);

    m_add = new QToolButton(this);
    m_add->setObjectName(QStringLiteral("simpleAddPage"));
    m_add->setText(QStringLiteral("+"));
    m_add->setToolTip(tr("Seite hinzufügen (gleiche Grösse, nach der aktuellen)"));
    m_add->setAccessibleName(tr("Seite hinzufügen"));
    {
        QFont f = m_add->font();
        f.setPointSizeF(f.pointSizeF() * 1.8);
        m_add->setFont(f);
    }
    theme::bind(m_add, [this] {
        m_add->setStyleSheet(theme::css(QStringLiteral(
            "QToolButton#simpleAddPage { border: 2px dashed @fieldBorder; border-radius: 6px; color: @mutedText; background: transparent; }"
            "QToolButton#simpleAddPage:hover { border-color: @accent; color: @accent; background: @hover; }")));
    });
    connect(m_add, &QToolButton::clicked, this, [this] {
        m_editor.insertPage(m_editor.currentPageIndex() + 1); // Grösse der aktuellen Seite, ein Rückgängig-Schritt
        m_canvas.fitPage();
    });
    row->addWidget(m_add, 0, Qt::AlignVCenter);
    row->addStretch(1);
    row->addSpacing(12);

    auto* right = new QVBoxLayout;
    right->setSpacing(4);
    m_right = right;
    m_grid = new QToolButton(this);
    m_grid->setObjectName(QStringLiteral("simpleGridView"));
    m_grid->setIcon(icon(QStringLiteral("pages-multi")));
    m_grid->setIconSize(QSize(20, 20));
    m_grid->setText(tr("Rasteransicht"));
    m_grid->setToolTip(tr("Alle Seiten nebeneinander zeigen und bearbeiten (Mehrseitenansicht)"));
    m_grid->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    m_grid->setCheckable(true);
    m_grid->setAutoRaise(true);
    connect(m_grid, &QToolButton::clicked, this, [this](bool on) {
        m_canvas.setMultiPageView(on);
        if (on)
            m_canvas.fitAllPages();
        else
            m_canvas.fitPage();
    });
    right->addWidget(m_grid);

    m_zoom = new QComboBox(this);
    m_zoom->setObjectName(QStringLiteral("simpleZoom"));
    m_zoom->setEditable(true);
    m_zoom->setInsertPolicy(QComboBox::NoInsert);
    m_zoom->setToolTip(tr("Zoomstufe"));
    m_zoom->setMinimumWidth(110);
    m_zoom->addItem(tr("Seite einpassen"), -1.0);
    for (double z : {25.0, 50.0, 75.0, 100.0, 150.0, 200.0, 400.0})
        m_zoom->addItem(QStringLiteral("%1 %").arg(z), z);
    connect(m_zoom, &QComboBox::activated, this, [this](int index) {
        const double z = m_zoom->itemData(index).toDouble();
        if (z < 0)
            m_canvas.multiPageView() ? m_canvas.fitAllPages() : m_canvas.fitPage();
        else
            m_canvas.setZoomPercent(z);
        m_canvas.setFocus();
    });
    connect(m_zoom->lineEdit(), &QLineEdit::editingFinished, this, [this] {
        QString text = m_zoom->currentText();
        text.remove(QLatin1Char('%')).replace(QLatin1Char(','), QLatin1Char('.'));
        bool ok = false;
        const double z = text.trimmed().toDouble(&ok);
        if (ok && z > 0)
            m_canvas.setZoomPercent(z);
        m_canvas.setFocus();
    });
    right->addWidget(m_zoom);
    row->addLayout(right);

    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    m_timer->setInterval(200);
    connect(m_timer, &QTimer::timeout, this, &SimplePageStrip::updateThumbnails);

    connect(m_list, &QListWidget::currentItemChanged, this, [this](QListWidgetItem* item) {
        if (item && PagesDocker::pageOf(item) != m_editor.currentPageIndex()) {
            m_editor.setCurrentPageIndex(PagesDocker::pageOf(item));
            if (!m_canvas.multiPageView())
                m_canvas.fitPage();
        }
    });
    connect(m_list, &PageThumbnailList::pageMoveRequested, this, [this](int from, int to) { m_editor.movePage(from, to); });
    connect(m_list, &QListWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
        if (const QListWidgetItem* item = m_list->itemAt(pos))
            showPageMenu(PagesDocker::pageOf(item), m_list->viewport()->mapToGlobal(pos));
    });
    connect(&m_editor, &Editor::documentChanged, this, &SimplePageStrip::rebuild);
    connect(&m_editor, &Editor::documentReplaced, this, [this] {
        m_thumbnails.clear();
        rebuild();
    });
    connect(&m_editor, &Editor::currentPageChanged, this, [this] {
        const QSignalBlocker block(m_list);
        if (QListWidgetItem* item = m_list->item(m_editor.currentPageIndex()))
            m_list->setCurrentItem(item);
    });
    connect(&m_canvas, &Canvas::viewChanged, this, &SimplePageStrip::syncZoom);
    connect(m_list->horizontalScrollBar(), &QScrollBar::rangeChanged, this, [this] { fitListHeight(); });
    applyExtent();
    rebuild();
    syncZoom();
}

void SimplePageStrip::applyExtent()
{
    m_extent = m_compact ? kCompactExtent : kExtent;
    const int line = m_list->fontMetrics().lineSpacing();
    m_list->setIconSize(QSize(m_extent, m_extent));
    // Zeile so hoch wie eine Miniatur mit Nummer (kompakt: Nummer in der Miniatur)
    m_list->setGridSize(m_compact ? QSize(m_extent + 12, m_extent + 8) : QSize(m_extent + 18, m_extent + line + 10));
    fitListHeight();
    m_add->setFixedSize(m_extent * 3 / 4, m_extent);
    m_grid->setToolButtonStyle(m_compact ? Qt::ToolButtonIconOnly : Qt::ToolButtonTextBesideIcon);
    if (m_right)
        m_right->setDirection(m_compact ? QBoxLayout::LeftToRight : QBoxLayout::TopToBottom);
    if (auto* row = qobject_cast<QBoxLayout*>(layout()))
        row->setContentsMargins(8, m_compact ? 2 : 4, 8, m_compact ? 2 : 4);
}

void SimplePageStrip::fitListHeight()
{
    const int line = m_list->fontMetrics().lineSpacing();
    if (!m_compact) {
        m_list->setFixedHeight(m_extent + 2 * line + 14);
        return;
    }
    // Kompakt: Platz für den Rollbalken nur, wenn die Seiten nicht in den Streifen passen
    const bool overflow = m_list->horizontalScrollBar()->maximum() > 0;
    m_list->setFixedHeight(m_extent + 12 + (overflow ? style()->pixelMetric(QStyle::PM_ScrollBarExtent, nullptr, m_list) : 0));
}

void SimplePageStrip::setCompact(bool on)
{
    if (on == m_compact)
        return;
    m_compact = on;
    applyExtent();
    m_thumbnails.clear(); // Miniaturen in der neuen Grösse
    rebuild();
    updateThumbnails();
    updateGeometry();
    // Das Andockfenster behält sonst seine Höhe: auf die neue Höhe des Streifens bringen
    QTimer::singleShot(0, this, [this] {
        auto* dock = qobject_cast<QDockWidget*>(parentWidget());
        auto* main = dock ? qobject_cast<QMainWindow*>(dock->parentWidget()) : nullptr;
        if (main && dock->isVisible())
            main->resizeDocks({dock}, {sizeHint().height()}, Qt::Vertical);
    });
}

bool SimplePageStrip::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_watched && (event->type() == QEvent::Resize || event->type() == QEvent::Show))
        setCompact(m_watched->height() < kCompactBelow);
    return QWidget::eventFilter(watched, event);
}

QDockWidget* SimplePageStrip::createDock(QMainWindow* window, SimplePageStrip* strip)
{
    auto* dock = new QDockWidget(tr("Seiten"), window);
    dock->setObjectName(QStringLiteral("simplePageStrip"));
    dock->setFeatures(QDockWidget::NoDockWidgetFeatures);
    dock->setAllowedAreas(Qt::BottomDockWidgetArea);
    dock->setTitleBarWidget(new QWidget(dock)); // ohne Titel: ein Streifen wie in Web-Programmen
    dock->setWidget(strip);
    window->addDockWidget(Qt::BottomDockWidgetArea, dock);
    return dock;
}

void SimplePageStrip::showPageMenu(int index, const QPoint& globalPos)
{
    if (index < 0 || index >= m_editor.document().pageCount())
        return;
    m_editor.setCurrentPageIndex(index);
    QMenu menu(this);
    menu.setObjectName(QStringLiteral("simplePageMenu"));
    QAction* duplicate = menu.addAction(icon(QStringLiteral("page-duplicate")), tr("Duplizieren"), this,
                                        [this, index] { m_editor.duplicatePage(index, true, true); });
    duplicate->setObjectName(QStringLiteral("simplePageDuplicate"));
    QAction* remove = menu.addAction(icon(QStringLiteral("page-delete")), tr("Löschen"), this, [this, index] { m_editor.deletePage(index); });
    remove->setObjectName(QStringLiteral("simplePageDelete"));
    remove->setEnabled(m_editor.document().pageCount() > 1);
    menu.exec(globalPos);
}

void SimplePageStrip::rebuild()
{
    const QSignalBlocker block(m_list);
    const Document& doc = m_editor.document();
    while (m_list->count() > doc.pageCount())
        delete m_list->takeItem(m_list->count() - 1);
    for (int i = 0; i < doc.pageCount(); ++i) {
        QListWidgetItem* item = i < m_list->count() ? m_list->item(i) : new QListWidgetItem(m_list);
        item->setData(Qt::UserRole, i); // wie PagesDocker::pageOf
        item->setText(m_compact ? QString() : QString::number(i + 1)); // kompakt: die Nummer steht in der Miniatur
        item->setData(Qt::AccessibleTextRole, QString::number(i + 1));
        item->setToolTip(m_canvas.pageTitle(i));
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignTop);
        if (!m_thumbnails.contains(doc.page(i).id())) {
            // Platzhalter in der Grösse der Miniatur (gleich grosse Einträge), die Miniatur folgt kurz danach
            QPixmap empty(m_extent, m_extent);
            empty.fill(Qt::transparent);
            item->setIcon(QIcon(empty));
            item->setData(kRenderedRole, false);
        }
    }
    if (QListWidgetItem* item = m_list->item(m_editor.currentPageIndex()))
        m_list->setCurrentItem(item);
    const int cell = m_list->gridSize().width() + m_list->spacing();
    m_list->setMinimumWidth(cell + 8);
    m_list->setMaximumWidth(std::max(1, doc.pageCount()) * cell + 2 * m_list->spacing() + 8);
    m_grid->setChecked(m_canvas.multiPageView());
    m_dirty = true;
    scheduleThumbnails();
}

void SimplePageStrip::scheduleThumbnails()
{
    if (isVisible())
        m_timer->start();
}

void SimplePageStrip::showEvent(QShowEvent* e)
{
    QWidget::showEvent(e);
    if (QWidget* top = window(); top && top != m_watched) {
        if (m_watched)
            m_watched->removeEventFilter(this);
        m_watched = top;
        top->installEventFilter(this);
    }
    if (m_watched)
        setCompact(m_watched->height() < kCompactBelow);
    if (m_dirty)
        m_timer->start();
}

void SimplePageStrip::syncZoom()
{
    m_grid->setChecked(m_canvas.multiPageView());
    if (m_zoom->lineEdit()->hasFocus())
        return;
    m_zoom->setEditText(QStringLiteral("%1 %").arg(std::lround(m_canvas.zoomPercent())));
}

QImage SimplePageStrip::renderThumbnail(int index, int extent) const
{
    const QSizeF size = m_editor.document().page(index).size();
    const qreal dpr = devicePixelRatioF();
    const double scale = extent * dpr / std::max(size.width(), size.height());
    QImage image(std::max(1, int(std::round(size.width() * scale))), std::max(1, int(std::round(size.height() * scale))),
                 QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white);
    QPainter p(&image);
    m_canvas.renderPage(p, index, scale, QPointF(0, 0), true);
    p.setPen(QPen(QColor(0x9a, 0x9a, 0x9a), 0));
    p.setBrush(Qt::NoBrush);
    p.drawRect(QRectF(0.5, 0.5, image.width() - 1, image.height() - 1));
    p.end();
    image.setDevicePixelRatio(dpr);
    return image;
}

void SimplePageStrip::updateThumbnails()
{
    m_timer->stop();
    m_dirty = false;
    const Document& doc = m_editor.document();
    QHash<NodeId, Thumbnail> kept;
    for (int i = 0; i < doc.pageCount() && i < m_list->count(); ++i) {
        const NodeId id = doc.page(i).id();
        const QByteArray signature = pageSignature(doc, i);
        Thumbnail thumb = m_thumbnails.value(id);
        if (thumb.image.isNull() || thumb.signature != signature) {
            thumb = {renderThumbnail(i, m_extent), signature};
            ++m_rendered;
        }
        kept.insert(id, thumb);
        // Auf ein quadratisches Feld: Hoch- und Querformat stehen gleich
        const qreal dpr = thumb.image.devicePixelRatio();
        QPixmap cell(QSize(m_extent, m_extent) * dpr);
        cell.setDevicePixelRatio(dpr);
        cell.fill(Qt::transparent);
        QPainter p(&cell);
        const QSizeF logical = QSizeF(thumb.image.size()) / dpr;
        p.drawImage(QPointF((m_extent - logical.width()) / 2.0, (m_extent - logical.height()) / 2.0), thumb.image);
        if (m_compact) {
            // Seitennummer als kleines Schild unten rechts in der Miniatur
            p.setRenderHint(QPainter::Antialiasing);
            QFont f = font();
            f.setPixelSize(10);
            f.setBold(true);
            p.setFont(f);
            const QString number = QString::number(i + 1);
            const int w = QFontMetrics(f).horizontalAdvance(number) + 7;
            const QRectF badge(m_extent - w - 1, m_extent - 15, w, 14);
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(0x2b, 0x30, 0x38, 200));
            p.drawRoundedRect(badge, 4, 4);
            p.setPen(Qt::white);
            p.drawText(badge, Qt::AlignCenter, number);
        }
        p.end();
        // markiert ohne blaue Tönung (die Markierung zeigt der Rahmen)
        QIcon thumbIcon(cell);
        thumbIcon.addPixmap(cell, QIcon::Selected);
        m_list->item(i)->setIcon(thumbIcon);
        m_list->item(i)->setData(kRenderedRole, true);
    }
    m_thumbnails = kept;
}

int SimplePageStrip::thumbnailCount() const
{
    int n = 0;
    for (int i = 0; i < m_list->count(); ++i)
        if (m_list->item(i)->data(kRenderedRole).toBool())
            ++n;
    return n;
}

} // namespace vek
