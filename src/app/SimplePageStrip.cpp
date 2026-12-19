#include "SimplePageStrip.h"

#include "Canvas.h"
#include "Editor.h"
#include "Icons.h"
#include "PagesDocker.h"
#include "Serialization.h"
#include "Theme.h"

#include <QActionGroup>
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
#include <QSettings>
#include <QStyle>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>

#include <cmath>

namespace vek {

namespace {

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
    m_row = row;
    m_placement = storedPlacement();
    loadExtent();

    m_list = new PageThumbnailList(this);
    m_list->setObjectName(QStringLiteral("simplePageList"));
    m_list->setViewMode(QListView::IconMode);
    m_list->setWrapping(false);
    m_list->setMovement(QListView::Static);
    m_list->setDragEnabled(false); // eigenes Ziehen (PageThumbnailList), wie im Andockfenster Seiten
    m_list->setDragDropMode(QAbstractItemView::NoDragDrop);
    m_list->setSpacing(4);
    // Einträge einzeln gross (nicht gleich gross): die Liste behält sonst die Grösse aus der Zeit vor einer Grössenänderung
    m_list->setUniformItemSizes(false);
    m_list->setFrameShape(QFrame::NoFrame);
    m_list->setContextMenuPolicy(Qt::CustomContextMenu);
    // Richtung, Rollbalken und Grösse je Lage (applyOrientation): so lang wie die Seiten (fitList), «+» gleich dahinter;
    // bei vielen Seiten rollt der Streifen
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
    row->addWidget(m_list, 100); // nimmt den Platz bis zu seiner Länge, den Rest der Abstand dahinter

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
    // Lage des Streifens: Ansicht › Seiten rechts / Seiten unten, auch im Kontextmenü des Streifens
    auto* placements = new QActionGroup(this);
    placements->setExclusive(true);
    auto placementAction = [this, placements](const QString& iconName, const QString& text, const QString& tip, const QString& name,
                                              Placement p) {
        auto* a = new QAction(icon(iconName), text, this);
        a->setObjectName(name);
        a->setStatusTip(tip);
        a->setCheckable(true);
        a->setChecked(p == m_placement);
        placements->addAction(a);
        connect(a, &QAction::triggered, this, [this, p] { setPlacement(p); });
        return a;
    };
    m_rightAction = placementAction(QStringLiteral("pagestrip-right"), tr("Seiten rechts"),
                                    tr("Seitenstreifen senkrecht rechts: mehr Höhe für die Seite (Hochformate, Breitbildschirme)"),
                                    QStringLiteral("viewPageStripRight"), Placement::Right);
    m_bottomAction = placementAction(QStringLiteral("pagestrip-bottom"), tr("Seiten unten"),
                                     tr("Seitenstreifen waagrecht unter der Seite: mehr Breite für die Seite (Querformate)"),
                                     QStringLiteral("viewPageStripBottom"), Placement::Bottom);
    setContextMenuPolicy(Qt::CustomContextMenu);
    connect(this, &QWidget::customContextMenuRequested, this, [this](const QPoint& pos) { showStripMenu(mapToGlobal(pos)); });
    // feine Linie zur Zeichenfläche hin (paintEvent)
    theme::bind(this, [this] { update(); });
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
    // gezogene Grösse merken, erst wenn das Ziehen ruht
    m_sizeTimer = new QTimer(this);
    m_sizeTimer->setSingleShot(true);
    m_sizeTimer->setInterval(250);
    connect(m_sizeTimer, &QTimer::timeout, this, [this] { QSettings().setValue(extentKey(m_placement), m_extent); });
    // Fenstergrösse ändert sich: das ist kein Ziehen am Streifen (eventFilter)
    m_settleTimer = new QTimer(this);
    m_settleTimer->setSingleShot(true);
    m_settleTimer->setInterval(250);
    connect(m_settleTimer, &QTimer::timeout, this, [this] {
        m_windowSettling = false;
        if (m_dockShifted) { // ein anderes Andockfenster hat den Streifen verdrängt: seine Breite bzw. Höhe gilt weiter
            m_dockShifted = false;
            fitDock();
        }
    });

    connect(m_list, &QListWidget::currentItemChanged, this, [this](QListWidgetItem* item) {
        if (item && PagesDocker::pageOf(item) != m_editor.currentPageIndex()) {
            m_editor.setCurrentPageIndex(PagesDocker::pageOf(item));
            if (!m_canvas.multiPageView())
                m_canvas.fitPage();
        }
    });
    // Doppelklick: die Seite einpassen (wie im Andockfenster Seiten)
    connect(m_list, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem* item) {
        m_editor.setCurrentPageIndex(PagesDocker::pageOf(item));
        m_canvas.multiPageView() ? m_canvas.fitAllPages() : m_canvas.fitPage();
    });
    connect(m_list, &PageThumbnailList::pageMoveRequested, this, [this](int from, int to) { m_editor.movePage(from, to); });
    connect(m_list, &QListWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
        if (const QListWidgetItem* item = m_list->itemAt(pos))
            showPageMenu(PagesDocker::pageOf(item), m_list->viewport()->mapToGlobal(pos));
        else
            showStripMenu(m_list->viewport()->mapToGlobal(pos));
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
    // Rollbalken nötig oder nicht mehr: Platz dafür (fitList)
    connect(m_list->horizontalScrollBar(), &QScrollBar::rangeChanged, this, [this] { fitList(); });
    connect(m_list->verticalScrollBar(), &QScrollBar::rangeChanged, this, [this] { fitList(); });
    applyOrientation();
    syncZoom();
}

SimplePageStrip::Placement SimplePageStrip::storedPlacement()
{
    QSettings s;
    // Ältere Versionen hatten den Streifen nur unten: einmal auf die neue Vorgabe rechts, danach gilt die Wahl
    if (s.value(QLatin1String(kPlacementVersionKey)).toInt() < kPlacementVersion) {
        s.setValue(QLatin1String(kPlacementVersionKey), kPlacementVersion);
        s.setValue(QLatin1String(kPlacementKey), QStringLiteral("right"));
        return Placement::Right;
    }
    return s.value(QLatin1String(kPlacementKey)).toString() == QLatin1String("bottom") ? Placement::Bottom : Placement::Right;
}

void SimplePageStrip::setPlacement(Placement placement)
{
    QSettings s;
    s.setValue(QLatin1String(kPlacementKey), placement == Placement::Right ? QStringLiteral("right") : QStringLiteral("bottom"));
    s.setValue(QLatin1String(kPlacementVersionKey), kPlacementVersion);
    if (placement != m_placement) {
        if (m_sizeTimer->isActive()) { // gezogene Grösse noch ungemerkt: der alten Lage zuschreiben
            m_sizeTimer->stop();
            s.setValue(extentKey(m_placement), m_extent);
        }
        m_tracking = false; // die Lage wechselt: das Andockfenster hat vorübergehend eine fremde Grösse
        m_placement = placement;
        loadExtent();
        applyOrientation();
        updateAutoExtent();
    }
    applyPlacement();
}

void SimplePageStrip::applyOrientation()
{
    const bool vertical = isVertical();
    m_list->setFlow(vertical ? QListView::TopToBottom : QListView::LeftToRight);
    m_list->setHorizontalScrollBarPolicy(vertical ? Qt::ScrollBarAlwaysOff : Qt::ScrollBarAsNeeded);
    m_list->setVerticalScrollBarPolicy(vertical ? Qt::ScrollBarAsNeeded : Qt::ScrollBarAlwaysOff);
    m_list->setSizePolicy(vertical ? QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred) : QSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed));
    m_row->setDirection(vertical ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight);
    m_row->setAlignment(m_add, vertical ? Qt::AlignHCenter : Qt::AlignVCenter); // rechts: mittig unter den Miniaturen (fitList)
    m_row->setAlignment(m_list, vertical ? Qt::AlignHCenter : Qt::Alignment()); // rechts breiter gezogen: Liste bleibt mittig
    m_zoom->setMinimumWidth(vertical ? 0 : 110);
    if (!vertical)
        m_list->setLeftInset(0);
    m_rightAction->setChecked(vertical);
    m_bottomAction->setChecked(!vertical);
    applyExtent();
    rebuild();
    update();
}

void SimplePageStrip::applyPlacement()
{
    auto* main = m_dock ? qobject_cast<QMainWindow*>(m_dock->parentWidget()) : nullptr;
    // Nur der gezeigte Streifen («Einfach»): die Lagen der anderen Perspektiven bleiben unberührt
    if (!main || !m_dock->isVisibleTo(main))
        return;
    const Qt::DockWidgetArea area = isVertical() ? Qt::RightDockWidgetArea : Qt::BottomDockWidgetArea;
    // Nie vor dem ersten Zeigen umhängen (ROKA 18.12.2026: Absturz beim Start, sonst der Streifen wieder unten): Qt
    // behält die verborgen wiederhergestellte Lage eines maximierten Fensters bis nach dem Zeigen (restoredState, mit
    // Zeigern auf die Einträge der Andockfenster) und spielt sie dann ein; addDockWidget löscht den alten Eintrag des
    // Streifens, die Kopie zeigt ins Leere. Qt verwirft sie spätestens 150 ms nach dem Zeigen, darum etwas danach.
    if (!main->isVisible()) {
        if (!m_placementPending) {
            m_placementPending = true;
            main->installEventFilter(this);
        }
        return;
    }
    if (main->dockWidgetArea(m_dock) == area) {
        fitDock(); // gemerkte Grösse (auch beim Start mit der Lage aus dem Zustand des Fensters)
        return;
    }
    if (isVertical())
        main->addDockWidget(area, m_dock, Qt::Horizontal); // eigene Spalte am Rand: andere Andockfenster rechts bleiben daneben
    else
        main->addDockWidget(area, m_dock);
    fitDock();
}

void SimplePageStrip::fitDock()
{
    // Das Andockfenster behält sonst seine Grösse: auf die des Streifens bringen. Bis sie steht, ist das Ziehen nicht zu
    // lesen (sonst würde die vorläufige Grösse als Wahl gemerkt); die Nummer verwirft ältere, noch laufende Aufträge
    m_tracking = false;
    const int serial = ++m_fitSerial;
    QTimer::singleShot(0, this, [this, serial] {
        if (serial != m_fitSerial)
            return;
        auto* main = m_dock ? qobject_cast<QMainWindow*>(m_dock->parentWidget()) : nullptr;
        if (!main || !m_dock->isVisible())
            return;
        // Noch nicht in der Lage des Streifens (Start, applyPlacement wartet): nichts anfassen, das Umhängen ruft fitDock
        if (main->dockWidgetArea(m_dock) != (isVertical() ? Qt::RightDockWidgetArea : Qt::BottomDockWidgetArea))
            return;
        const int length = perpLength(m_extent, m_overflow);
        // Kurz auf genau diese Grösse festnageln: Qt nimmt resizeDocks sonst bei einem eben verlegten Andockfenster nicht an
        if (isVertical())
            setFixedWidth(length);
        else
            setFixedHeight(length);
        if (isVertical())
            main->resizeDocks({m_dock.data()}, {length}, Qt::Horizontal);
        else
            main->resizeDocks({m_dock.data()}, {length}, Qt::Vertical);
        QTimer::singleShot(150, this, [this, serial] {
            if (serial != m_fitSerial)
                return;
            fitList(); // Grenzen statt fester Grösse: der Streifen lässt sich wieder ziehen
            if (isVisible())
                m_tracking = true;
        });
    });
}

void SimplePageStrip::updateAutoExtent()
{
    // Ohne eigene Wahl: kleine Miniaturen in kleinen Fenstern, damit die Seite gross bleibt
    if (m_userSized || !m_watched)
        return;
    const bool small = isVertical() ? m_watched->width() < kCompactNarrowerThan : m_watched->height() < kCompactBelow;
    const int extent = small ? kMinExtent : kDefaultExtent;
    if (extent == m_extent)
        return;
    setExtent(extent);
    fitDock();
}

QString SimplePageStrip::extentKey(Placement placement)
{
    return QLatin1String(placement == Placement::Right ? kExtentKeyRight : kExtentKeyBottom);
}

void SimplePageStrip::loadExtent()
{
    const int stored = QSettings().value(extentKey(m_placement)).toInt();
    m_userSized = stored > 0;
    m_extent = stored > 0 ? std::clamp(stored, kMinExtent, kMaxExtent) : kDefaultExtent;
    m_compact = compactFor(m_extent);
}

int SimplePageStrip::perpLength(int extent, bool overflow) const
{
    const bool compact = compactFor(extent);
    const int scrollBar = style()->pixelMetric(QStyle::PM_ScrollBarExtent, nullptr, m_list);
    if (isVertical()) {
        // Liste (Raster einer Miniatur, bei Rollbalken rechts dieser und links gleich viel Rand) und Ränder des Streifens
        const int list = extent + (compact ? 12 : 18) + 2 * m_list->spacing() + 8 + (overflow ? 2 * scrollBar : 0);
        return list + 2 * (compact ? 4 : 6);
    }
    const int list = compact ? extent + 12 + (overflow ? scrollBar : 0) : extent + 2 * m_list->fontMetrics().lineSpacing() + 14;
    return list + 2 * (compact ? 2 : 4);
}

int SimplePageStrip::extentForLength(int length) const
{
    // Umkehrung von perpLength: erst die grossen Miniaturen (mit Nummer darunter), reicht es dafür nicht, die kompakten
    const int big = length - (perpLength(kCompactBelowExtent, m_overflow) - kCompactBelowExtent);
    if (big >= kCompactBelowExtent)
        return std::clamp(big, kMinExtent, kMaxExtent);
    const int small = length - (perpLength(kMinExtent, m_overflow) - kMinExtent);
    return std::clamp(small, kMinExtent, kCompactBelowExtent - 1);
}

void SimplePageStrip::centerThumbnails(int listWidth, bool retry)
{
    QTimer::singleShot(0, this, [this, listWidth, retry] {
        if (!isVertical() || m_list->count() == 0)
            return;
        m_list->doItemsLayout(); // nach einer Grössenänderung ist die Auslegung der Liste sonst noch die alte
        m_list->horizontalScrollBar()->setValue(0); // war der Rand links zu breit, hat die Liste seitlich gerollt
        const QRect item = m_list->visualItemRect(m_list->item(0));
        if (item.width() < m_list->iconSize().width()) {
            // Der alte Rand links klemmt die breiter gewordenen Miniaturen ein: ohne Rand noch einmal messen
            if (retry && m_list->leftInset() > 0) {
                m_list->setLeftInset(0);
                centerThumbnails(listWidth, false);
            }
            return;
        }
        if (item.width() > m_list->gridSize().width())
            return;
        m_add->setFixedWidth(item.width());
        m_list->setLeftInset(std::max(0, (listWidth - item.width()) / 2 - item.left()));
    });
}

void SimplePageStrip::setExtent(int extent)
{
    extent = std::clamp(extent, kMinExtent, kMaxExtent);
    if (extent == m_extent)
        return;
    const bool wasCompact = m_compact;
    m_extent = extent;
    applyExtent();
    if (m_compact != wasCompact)
        rebuild(); // Nummer unter bzw. in der Miniatur
    m_dirty = true;
    scheduleThumbnails(); // entprellt: in der neuen Auflösung neu zeichnen
    updateGeometry();
}

void SimplePageStrip::resizeEvent(QResizeEvent* e)
{
    QWidget::resizeEvent(e);
    // Gemessen erst nach der Auslegung (nicht mitten darin)
    if (m_tracking && !m_measurePending) {
        m_measurePending = true;
        QTimer::singleShot(0, this, &SimplePageStrip::measureSize);
    }
}

void SimplePageStrip::hideEvent(QHideEvent* e)
{
    QWidget::hideEvent(e);
    m_tracking = false; // beim Zeigen setzt applyPlacement die Grösse neu
}

void SimplePageStrip::measureSize()
{
    m_measurePending = false;
    if (!m_tracking || m_windowSettling || !isVisible())
        return;
    const int extent = extentForLength(isVertical() ? width() : height());
    if (std::abs(extent - m_extent) < 2)
        return; // ein Punkt Abweichung der Andockfenster-Grösse ist kein Ziehen
    m_userSized = true; // am Streifen gezogen: die Wahl gilt, die Vorgabe nach dem Fenster nicht mehr
    setExtent(extent);
    m_sizeTimer->start();
}

void SimplePageStrip::paintEvent(QPaintEvent* e)
{
    QWidget::paintEvent(e);
    // feine Linie zur Zeichenfläche hin
    QPainter p(this);
    p.setPen(QPen(theme::color(theme::Ui::BarBorder), 1));
    if (isVertical())
        p.drawLine(0, 0, 0, height() - 1);
    else
        p.drawLine(0, 0, width() - 1, 0);
}

void SimplePageStrip::applyExtent()
{
    m_compact = compactFor(m_extent);
    const int line = m_list->fontMetrics().lineSpacing();
    m_list->setIconSize(QSize(m_extent, m_extent));
    // Zeile so hoch wie eine Miniatur mit Nummer (kompakt: Nummer in der Miniatur)
    m_list->setGridSize(m_compact ? QSize(m_extent + 12, m_extent + 8) : QSize(m_extent + 18, m_extent + line + 10));
    const bool vertical = isVertical();
    m_add->setFixedSize(vertical ? QSize(m_extent, m_extent * 3 / 4) : QSize(m_extent * 3 / 4, m_extent));
    // Rechts: Rasteransicht und Zoom untereinander (kompakt nur das Symbol); unten kompakt in einer Zeile
    // (rechts nur bei genug Breite mit Text)
    m_grid->setToolButtonStyle(m_compact || (vertical && m_extent < 60) ? Qt::ToolButtonIconOnly
                               : vertical                              ? Qt::ToolButtonTextUnderIcon
                                                                       : Qt::ToolButtonTextBesideIcon);
    m_right->setDirection(m_compact && !vertical ? QBoxLayout::LeftToRight : QBoxLayout::TopToBottom);
    m_right->setAlignment(m_grid, vertical ? Qt::AlignHCenter : Qt::Alignment());
    if (vertical)
        m_row->setContentsMargins(m_compact ? 4 : 6, 8, m_compact ? 4 : 6, 8);
    else
        m_row->setContentsMargins(8, m_compact ? 2 : 4, 8, m_compact ? 2 : 4);
    fitList();
}

void SimplePageStrip::fitList()
{
    const QSize grid = m_list->gridSize();
    const int spacing = m_list->spacing();
    const int pages = std::max(1, m_list->count());
    const int scrollBar = style()->pixelMetric(QStyle::PM_ScrollBarExtent, nullptr, m_list);
    if (isVertical()) {
        // Breite nach der Grösse der Miniaturen; rollt der Streifen (die Seiten passen nicht hinein), rechts der Rollbalken
        // und links gleich viel Rand, so bleiben Miniaturen und «+» in der Mitte
        const bool overflow = m_list->verticalScrollBar()->maximum() > 0;
        const bool overflowChanged = overflow != m_overflow;
        m_overflow = overflow;
        if (overflowChanged)
            fitDock(); // der Rollbalken braucht Platz (oder gibt ihn frei): das Andockfenster folgt, die Miniaturen bleiben
        const int width = grid.width() + 2 * spacing + 8 + (overflow ? 2 * scrollBar : 0);
        m_list->setFixedWidth(width);
        // Miniaturen und «+» mittig im Streifen (ROKA 18./19.12.2026: «+» rechts daneben, dann alles zu weit links):
        // QListView setzt die Miniaturen an den linken Rand ihrer Rasterzelle, der Rand links vor der Liste rückt sie in die
        // Mitte; das «+» ist so breit wie eine Miniatur und steht mittig. Gemessen erst nach dem Auslegen der Liste
        // (fitList läuft auch mitten darin; die Liste dort zu befragen, stört ihre Auslegung)
        centerThumbnails(width, true);
        m_list->setMinimumHeight(grid.height() + spacing + 8);
        m_list->setMaximumHeight(pages * (grid.height() + spacing) + 2 * spacing + 8);
        m_zoom->setMinimumWidth(0);
        m_zoom->setFixedWidth(width);
        // Der Streifen lässt sich zwischen den kleinsten und grössten Miniaturen in der Breite ziehen
        setMinimumHeight(0);
        setMaximumHeight(QWIDGETSIZE_MAX);
        setMinimumWidth(perpLength(kMinExtent, overflow));
        setMaximumWidth(perpLength(kMaxExtent, overflow));
        return;
    }
    setMinimumWidth(0);
    setMaximumWidth(QWIDGETSIZE_MAX);
    m_zoom->setMaximumWidth(QWIDGETSIZE_MAX);
    m_zoom->setMinimumWidth(110);
    m_list->setMinimumWidth(grid.width() + spacing + 8);
    m_list->setMaximumWidth(pages * (grid.width() + spacing) + 2 * spacing + 8);
    // Kompakt: Platz für den Rollbalken nur, wenn die Seiten nicht in den Streifen passen
    const bool overflow = m_list->horizontalScrollBar()->maximum() > 0;
    const bool overflowChanged = overflow != m_overflow && m_compact;
    m_overflow = overflow;
    if (overflowChanged)
        fitDock();
    m_list->setFixedHeight(m_compact ? m_extent + 12 + (overflow ? scrollBar : 0) : m_extent + 2 * m_list->fontMetrics().lineSpacing() + 14);
    // Der Streifen lässt sich zwischen den kleinsten und grössten Miniaturen in der Höhe ziehen
    setMinimumHeight(perpLength(kMinExtent, overflow));
    setMaximumHeight(perpLength(kMaxExtent, overflow));
}

bool SimplePageStrip::eventFilter(QObject* watched, QEvent* event)
{
    // Andere Andockfenster erscheinen oder verschwinden: Qt verteilt den Platz neu, das ist kein Ziehen am Streifen
    if ((event->type() == QEvent::Show || event->type() == QEvent::Hide) && watched != m_dock && qobject_cast<QDockWidget*>(watched)) {
        m_windowSettling = true;
        m_dockShifted = true;
        m_settleTimer->start();
    }
    if (watched == m_watched && (event->type() == QEvent::Resize || event->type() == QEvent::Show)) {
        if (event->type() == QEvent::Resize) {
            m_windowSettling = true;
            m_settleTimer->start();
        }
        updateAutoExtent();
    }
    if (m_placementPending && m_dock && watched == m_dock->parentWidget() && event->type() == QEvent::Show) {
        m_placementPending = false;
        if (watched != m_watched)
            watched->removeEventFilter(this);
        QTimer::singleShot(kPlacementSettleMs, this, [this] { applyPlacement(); });
    }
    return QWidget::eventFilter(watched, event);
}

QDockWidget* SimplePageStrip::createDock(QMainWindow* window, SimplePageStrip* strip)
{
    auto* dock = new QDockWidget(tr("Seiten"), window);
    dock->setObjectName(QStringLiteral("simplePageStrip"));
    dock->setFeatures(QDockWidget::NoDockWidgetFeatures);
    dock->setAllowedAreas(Qt::RightDockWidgetArea | Qt::BottomDockWidgetArea);
    dock->setTitleBarWidget(new QWidget(dock)); // ohne Titel: ein Streifen wie in Web-Programmen
    dock->setWidget(strip);
    // Zuerst unten wie bisher (Vorgaben der Perspektiven); rechts erst, wenn «Einfach» ihn zeigt (applyPlacement)
    window->addDockWidget(Qt::BottomDockWidgetArea, dock);
    strip->m_dock = dock;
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
    menu.addSeparator();
    menu.addAction(m_rightAction);
    menu.addAction(m_bottomAction);
    menu.exec(globalPos);
}

void SimplePageStrip::showStripMenu(const QPoint& globalPos)
{
    QMenu menu(this);
    menu.setObjectName(QStringLiteral("simpleStripMenu"));
    menu.addAction(m_rightAction);
    menu.addAction(m_bottomAction);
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
        // Neuer Eintrag ohne Bild (eine Seite davor eingefügt: die Miniatur der Seite liegt schon bereit) auch mit Platzhalter:
        // die Liste nimmt die Grösse aller Einträge vom letzten (gleich grosse Einträge), ohne Bild wären alle winzig
        if (!m_thumbnails.contains(doc.page(i).id()) || item->icon().isNull()) {
            // Platzhalter in der Grösse der Miniatur (gleich grosse Einträge), die Miniatur folgt kurz danach
            QPixmap empty(m_extent, m_extent);
            empty.fill(Qt::transparent);
            item->setIcon(QIcon(empty));
            item->setData(kRenderedRole, false);
        }
    }
    if (QListWidgetItem* item = m_list->item(m_editor.currentPageIndex()))
        m_list->setCurrentItem(item);
    fitList();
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
    if (auto* main = qobject_cast<QMainWindow*>(window())) {
        const auto docks = main->findChildren<QDockWidget*>(QString(), Qt::FindDirectChildrenOnly);
        for (QDockWidget* dock : docks)
            if (dock != m_dock)
                dock->installEventFilter(this);
    }
    updateAutoExtent();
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
        if (thumb.image.isNull() || thumb.signature != signature || thumb.extent != m_extent) {
            thumb = {renderThumbnail(i, m_extent), signature, m_extent};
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
    if (isVertical())
        centerThumbnails(m_list->maximumWidth(), true); // die Bilder ändern die Grösse der Einträge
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
