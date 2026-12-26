#include "Canvas.h"
#include "Theme.h"
#include "Language.h"
#include "Languages.h"

#include "Blur.h"

#include "GroupObject.h"
#include "Hyperlink.h"
#include "ImageObject.h"
#include "ImagePool.h"
#include "CurveObject.h"
#include "DimensionObject.h"
#include "InteractiveFillTool.h"
#include "ArtisticMediaTool.h"
#include "BezierTool.h"
#include "DrawingTools.h"
#include "ShapingTools.h"
#include "PerfectShapeTool.h"
#include "CutTools.h"
#include "DimensionTool.h"
#include "ConnectorTool.h"
#include "SmartDrawingTool.h"
#include "TableObject.h"
#include "CloneObject.h"
#include "PlacedPageObject.h"
#include "MockupObject.h"
#include "SuperClipObject.h"
#include "BlendObject.h"
#include "Object3D.h"
#include "Render3DQueue.h"
#include "Rotate3DTool.h"
#include "TableTool.h"
#include "MeshTool.h"
#include "PipetteTools.h"
#include "PerspectiveTool.h"
#include "ShadowTool.h"
#include "BlockShadowTool.h"
#include "InteractiveTools.h"
#include "Labels.h"
#include "Options.h"
#include "SuperClipBar.h"
#include "EffectTool.h"
#include "FreehandTool.h"
#include "LiveSketchTool.h"
#include "Outline.h"
#include "PathOps.h"
#include "PickTool.h"
#include "QrCodeObject.h"
#include "QrBillObject.h"
#include "ChartObject.h"
#include "ShapeTool.h"
#include "RectangleTool.h"
#include "TextObject.h"
#include "TextTool.h"
#include "ZoomTool.h"
#include "ObjectManager.h"
#include "PageLayout.h"
#include "Transaction.h"
#include "Serialization.h"
#include "BitmapEffect.h"
#include "Busy.h"
#include <numbers>
#include <QHelpEvent>
#include <QToolTip>
#include <QVariantAnimation>
#include <QCryptographicHash>
#include <QPointer>
#include <QThreadPool>
#include <QJsonArray>
#include <QJsonDocument>

#include <QFile>
#include <QHash>
#include <QPainterPathStroker>
#include <QFileInfo>
#include <QImageReader>
#include <QMimeData>
#include <QPaintEngine>
#include <QPaintEvent>
#include <QScreen>
#include <QWheelEvent>
#include <QPainterPathStroker>
#include <QLinearGradient>
#include <QLocale>
#include <QFontMetricsF>
#include <QtMath>

#include <algorithm>
#include <array>
#include <functional>
#include <cmath>

namespace vek {

namespace {
// Nur die geschlossenen Teilpfade (Ende = Anfang) eines Pfads (Definition weiter unten)
QPainterPath closedSubpaths(const QPainterPath& path);

// Ablage um die Seite, Seitenrand und -schatten: Oberfläche, folgen dem Farbschema (die Seite selbst nicht)
QColor deskColor()
{
    return theme::color(theme::Ui::Desk);
}
QColor pageBorderColor()
{
    return theme::color(theme::Ui::PageBorder);
}
QColor pageShadowColor()
{
    return theme::color(theme::Ui::PageShadow);
}
const QColor kGuide(0x2b, 0x5c, 0xd6);
const QColor kGuideSelected(0xe0, 0x20, 0x20);
constexpr double kMinZoom = 0.05; // Pixel je mm
constexpr double kMaxZoom = 2000.0;

} // namespace

Canvas::Canvas(Editor& editor, QWidget* parent)
    : QWidget(parent), m_editor(editor)
{
    m_tools[static_cast<std::size_t>(ToolId::Pick)] = std::make_unique<PickTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Shape)] = std::make_unique<ShapeTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Zoom)] = std::make_unique<ZoomTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Freehand)] = std::make_unique<FreehandTool>(*this, FreehandTool::Mode::Freehand);
    m_tools[static_cast<std::size_t>(ToolId::Line)] = std::make_unique<FreehandTool>(*this, FreehandTool::Mode::Line);
    m_tools[static_cast<std::size_t>(ToolId::Bezier)] = std::make_unique<BezierTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::LiveSketch)] = std::make_unique<LiveSketchTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Rotate3D)] = std::make_unique<Rotate3DTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::BSpline)] = std::make_unique<BSplineTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Pen)] = std::make_unique<BezierTool>(*this, true);
    using BM = BrushShapingTool::Mode;
    m_tools[static_cast<std::size_t>(ToolId::Smear)] = std::make_unique<BrushShapingTool>(*this, BM::Smear);
    m_tools[static_cast<std::size_t>(ToolId::Smudge)] = std::make_unique<BrushShapingTool>(*this, BM::Smudge);
    m_tools[static_cast<std::size_t>(ToolId::Roughen)] = std::make_unique<BrushShapingTool>(*this, BM::Roughen);
    m_tools[static_cast<std::size_t>(ToolId::Twirl)] = std::make_unique<BrushShapingTool>(*this, BM::Twirl);
    m_tools[static_cast<std::size_t>(ToolId::Attract)] = std::make_unique<BrushShapingTool>(*this, BM::Attract);
    m_tools[static_cast<std::size_t>(ToolId::Repel)] = std::make_unique<BrushShapingTool>(*this, BM::Repel);
    m_tools[static_cast<std::size_t>(ToolId::FreeTransform)] = std::make_unique<FreeTransformTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Polyline)] = std::make_unique<PolylineTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::SmartFill)] = std::make_unique<SmartFillTool>(*this);
    using PC = perfect::Category;
    m_tools[static_cast<std::size_t>(ToolId::PerfectBasic)] = std::make_unique<PerfectShapeTool>(*this, PC::Basic);
    m_tools[static_cast<std::size_t>(ToolId::PerfectArrow)] = std::make_unique<PerfectShapeTool>(*this, PC::Arrow);
    m_tools[static_cast<std::size_t>(ToolId::PerfectFlowchart)] = std::make_unique<PerfectShapeTool>(*this, PC::Flowchart);
    m_tools[static_cast<std::size_t>(ToolId::PerfectBanner)] = std::make_unique<PerfectShapeTool>(*this, PC::Banner);
    m_tools[static_cast<std::size_t>(ToolId::PerfectCallout)] = std::make_unique<PerfectShapeTool>(*this, PC::Callout);
    using TP = ThreePointTool::Shape;
    m_tools[static_cast<std::size_t>(ToolId::ThreePointCurve)] = std::make_unique<ThreePointTool>(*this, TP::Curve);
    m_tools[static_cast<std::size_t>(ToolId::ThreePointRectangle)] = std::make_unique<ThreePointTool>(*this, TP::Rectangle);
    m_tools[static_cast<std::size_t>(ToolId::ThreePointEllipse)] = std::make_unique<ThreePointTool>(*this, TP::Ellipse);
    m_tools[static_cast<std::size_t>(ToolId::VirtualDelete)] = std::make_unique<VirtualDeleteTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::ArtisticMedia)] = std::make_unique<ArtisticMediaTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Crop)] = std::make_unique<CropTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Knife)] = std::make_unique<KnifeTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Eraser)] = std::make_unique<EraserTool>(*this);
    using S = RectangleTool::Shape;
    m_tools[static_cast<std::size_t>(ToolId::Rectangle)] = std::make_unique<RectangleTool>(*this, S::Rectangle);
    m_tools[static_cast<std::size_t>(ToolId::Ellipse)] = std::make_unique<RectangleTool>(*this, S::Ellipse);
    m_tools[static_cast<std::size_t>(ToolId::Polygon)] = std::make_unique<RectangleTool>(*this, S::Polygon);
    m_tools[static_cast<std::size_t>(ToolId::Star)] = std::make_unique<RectangleTool>(*this, S::Star);
    m_tools[static_cast<std::size_t>(ToolId::ComplexStar)] = std::make_unique<RectangleTool>(*this, S::ComplexStar);
    m_tools[static_cast<std::size_t>(ToolId::Spiral)] = std::make_unique<RectangleTool>(*this, S::Spiral);
    m_tools[static_cast<std::size_t>(ToolId::GraphPaper)] = std::make_unique<RectangleTool>(*this, S::GraphPaper);
    m_tools[static_cast<std::size_t>(ToolId::Pan)] = std::make_unique<PanTool>(*this);
    using DM = DimensionTool::Mode;
    m_tools[static_cast<std::size_t>(ToolId::DimensionParallel)] = std::make_unique<DimensionTool>(*this, DM::Parallel);
    m_tools[static_cast<std::size_t>(ToolId::DimensionHV)] = std::make_unique<DimensionTool>(*this, DM::HorizontalVertical);
    m_tools[static_cast<std::size_t>(ToolId::DimensionAngle)] = std::make_unique<DimensionTool>(*this, DM::Angular);
    using CK = ConnectorObject::Kind;
    m_tools[static_cast<std::size_t>(ToolId::Connector)] = std::make_unique<ConnectorTool>(*this, CK::Straight);
    m_tools[static_cast<std::size_t>(ToolId::ConnectorAngle)] = std::make_unique<ConnectorTool>(*this, CK::RightAngle);
    m_tools[static_cast<std::size_t>(ToolId::ConnectorRound)] = std::make_unique<ConnectorTool>(*this, CK::RoundedRightAngle);
    m_tools[static_cast<std::size_t>(ToolId::SmartDrawing)] = std::make_unique<SmartDrawingTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Table)] = std::make_unique<TableTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Mesh)] = std::make_unique<MeshTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::ColorPipette)] = std::make_unique<ColorPipetteTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::AttributePipette)] = std::make_unique<AttributePipetteTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Perspective)] = std::make_unique<PerspectiveTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::DropShadow)] = std::make_unique<ShadowTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::BlockShadow)] = std::make_unique<BlockShadowTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Blend)] = std::make_unique<BlendTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Contour)] = std::make_unique<ContourTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Distort)] = std::make_unique<DistortTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Envelope)] = std::make_unique<EnvelopeTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Extrude)] = std::make_unique<ExtrudeTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::InteractiveFill)] = std::make_unique<InteractiveFillTool>(*this);
    m_tools[static_cast<std::size_t>(ToolId::Transparency)] = std::make_unique<EffectTool>(*this, Effect::Transparency);
    m_tools[static_cast<std::size_t>(ToolId::Blur)] = std::make_unique<EffectTool>(*this, Effect::Blur);
    m_tools[static_cast<std::size_t>(ToolId::Text)] = std::make_unique<TextTool>(*this);

    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    setAttribute(Qt::WA_OpaquePaintEvent);
    setAcceptDrops(true); // Bilder aus dem Dateimanager oder Browser hineinziehen
    auto refresh = [this] { update(); };
    // Mehrseitenansicht: Ansicht vor allen anderen Empfängern nachführen
    connect(&m_editor, &Editor::documentChanged, this, &Canvas::syncLayoutOrigin);
    connect(&m_editor, &Editor::currentPageChanged, this, [this] {
        syncLayoutOrigin();
        m_pageSelected = false;
    });
    connect(&m_editor, &Editor::documentReplaced, this, [this] {
        m_layoutMulti = false;
        m_pageSelected = false;
        syncLayoutOrigin();
    });
    connect(&m_editor, &Editor::documentChanged, this, [this] {
        m_effectCache.clear();
        m_fxKeys.clear();
        m_3dBackdrop.clear();
        m_3dBackdropOut.clear();
        m_3dSceneKeys.clear();
    });
    connect(&m_editor, &Editor::documentReplaced, this, [this] {
        m_effectCache.clear();
        m_fxKeys.clear();
        m_fxCache.clear();
        m_fxPending.clear();
        m_fxLatest.clear();
        m_fxBusy.reset();
        ++m_fxEpoch;
        m_blendCache.clear();
        m_3dBackdrop.clear();
        m_3dBackdropOut.clear();
        m_3dPreview.clear();
        m_3dProgress.clear();
        m_3dSceneKeys.clear();
        Render3DQueue::instance().clear();
    });
    // 3D-Objekte: neue Zwischenstände aus dem Hintergrund zeigen (Vorschaubilder der Bibliothek
    // haben das oberste Bit gesetzt)
    connect(&Render3DQueue::instance(), &Render3DQueue::updated, this, [this](quint64 slot) {
        if (!(slot >> 63))
            update();
    });
    connect(&m_editor, &Editor::documentChanged, this, refresh);
    connect(&m_editor, &Editor::guideSelectionChanged, this, refresh);
    connect(&m_editor, &Editor::selectionChanged, this, refresh);
    connect(&m_editor, &Editor::drawingSymmetryChanged, this, qOverload<>(&QWidget::update));
    connect(&m_editor, &Editor::currentPageChanged, this, [this](int index) {
        // Buch: Wechsel zur anderen Seite derselben Doppelseite (Seitenreiter, Tasten) lässt die Doppelseite stehen
        if (bookView() && !multiPageView() && !m_flip && m_lastBookPage >= 0 && m_lastBookPage != index) {
            const auto [left, right] = spreadOf(index);
            if (left >= 0 && right >= 0 && (m_lastBookPage == left || m_lastBookPage == right)) {
                const double width = m_editor.currentPage().size().width();
                m_origin.rx() += (index == right ? 1.0 : -1.0) * width * m_zoom;
                // Ablage auf dem Tisch bleibt liegen (ihre Lage zählt ab der aktuellen Seite)
                m_editor.shiftDesktop((index == right ? -1.0 : 1.0) * width);
            }
        }
        m_lastBookPage = index;
    });
    connect(&m_editor, &Editor::currentPageChanged, this, refresh);
    connect(&m_editor, &Editor::superClipEditChanged, this, refresh);
    m_clipBar = new SuperClipBar(*this);
    connect(&m_editor, &Editor::documentReplaced, this, [this] {
        m_fitPending = true;
        m_lastBookPage = -1;
        if (m_flipAnimation)
            m_flipAnimation->stop();
        m_flip.reset();
        update();
    });
    tool()->activate();
}

Canvas::~Canvas() = default;

void Canvas::setTool(ToolId id)
{
    if (id == m_toolId)
        return;
    tool()->deactivate();
    m_toolId = id;
    if (id == ToolId::Rectangle || id == ToolId::Ellipse || id == ToolId::Polygon || id == ToolId::Star
        || id == ToolId::ComplexStar || id == ToolId::Spiral || id == ToolId::GraphPaper || id == ToolId::Freehand || id == ToolId::Line || id == ToolId::Bezier
        || id == ToolId::ArtisticMedia || id == ToolId::LiveSketch)
        m_lastDrawingTool = id;
    // Werkzeuge ohne eigenen Zeiger dürfen nicht den des vorigen behalten (Perspektive zeigte die Pipette)
    setCursor(Qt::ArrowCursor);
    tool()->activate();
    emit toolChanged(id);
    update();
}

QTransform Canvas::viewTransform() const
{
    return QTransform(m_zoom, 0, 0, m_zoom, m_origin.x(), m_origin.y());
}

QPointF Canvas::toDoc(const QPointF& screen) const
{
    return (screen - m_origin) / m_zoom;
}

QPointF Canvas::toScreen(const QPointF& doc) const
{
    return doc * m_zoom + m_origin;
}

double Canvas::pixelsPerMm100() const
{
    // 100 % = wirkliche Grösse am Bildschirm ("Zoom relativ zu 1:1"), sonst 96 dpi; dazu die
    // Kalibrierung aus Optionen > Zoom/Schwenken > Lineale kalibrieren
    const Options& o = Options::instance();
    const double calibration = std::max(0.1, o.number(QStringLiteral("ws/tools/zoom/calibration")));
    const QScreen* sc = screen();
    if (!o.flag(QStringLiteral("ws/tools/zoom/relative")))
        return (sc ? sc->logicalDotsPerInchX() : 96.0) / 25.4 * calibration;
    return physicalPixelsPerMm() * calibration;
}

double Canvas::physicalPixelsPerMm() const
{
    // Wirkliche Pixeldichte des Bildschirms (Millimeter auf dem Lineal = Millimeter auf dem Bildschirm),
    // in geräteunabhängigen Pixeln
    const QScreen* s = screen();
    if (!s || s->physicalDotsPerInchX() < 20)
        return 96.0 / 25.4;
    return s->physicalDotsPerInchX() / s->devicePixelRatio() / 25.4;
}

double Canvas::zoomPercent() const
{
    return m_zoom / pixelsPerMm100() * 100.0;
}

void Canvas::setZoomPercent(double percent)
{
    zoomBy(percent / 100.0 * pixelsPerMm100() / m_zoom, rect().center());
}

void Canvas::setOrigin(const QPointF& origin)
{
    if (origin == m_origin)
        return;
    if (qEnvironmentVariableIsSet("VEK_VIEW_DEBUG"))
        qInfo("Canvas setOrigin %.1f,%.1f -> %.1f,%.1f bei %dx%d", m_origin.x(), m_origin.y(), origin.x(), origin.y(), width(),
              height());
    m_fitPending = false;
    m_origin = origin;
    update();
    emit viewChanged();
}

QRectF Canvas::scrollExtent() const
{
    const QSizeF page = m_editor.currentPage().size();
    QRectF extent(QPointF(0, 0), page);
    if (multiPageView()) {
        const QList<QRectF> layout = pageLayout();
        const QPointF here = layout.value(m_editor.currentPageIndex()).topLeft();
        for (const QRectF& r : layout)
            extent = extent.united(r.translated(-here));
    }
    for (const DrawObject* o : m_editor.pickableObjects())
        extent = extent.united(o->boundingRect());
    if (const auto [partner, offset] = facingPartner(); partner >= 0)
        extent = extent.united(QRectF(QPointF(offset, 0), page));
    if (const std::optional<QPointF> offset = compareOffset())
        extent = extent.united(extent.translated(*offset));
    const double margin = std::max(page.width(), page.height()) * 0.5;
    return extent.adjusted(-margin, -margin, margin, margin);
}

void Canvas::fitPage()
{
    if (bookView() && !multiPageView()) {
        const QSizeF size = m_editor.currentPage().size();
        QRectF area(QPointF(0, 0), size);
        if (const auto [partner, offset] = facingPartner(); partner >= 0)
            area = area.united(QRectF(QPointF(offset, 0), size));
        // Platz für ein ganzes Doppelblatt, damit beim Umblättern nichts springt
        const auto [left, right] = spreadOf(m_editor.currentPageIndex());
        if (left < 0 || right < 0)
            area = area.united(area.translated(left < 0 ? -size.width() : size.width(), 0));
        zoomToRect(area.adjusted(-size.width() * 0.06, -size.height() * 0.05, size.width() * 0.06, size.height() * 0.07));
        return;
    }
    const QSizeF page = m_editor.currentPage().size();
    zoomToRect(QRectF(QPointF(0, 0), page).adjusted(-page.width() * 0.04, -page.height() * 0.04,
                                                    page.width() * 0.04, page.height() * 0.04));
}

void Canvas::zoomToRect(const QRectF& docRect)
{
    if (docRect.width() <= 0 || docRect.height() <= 0 || width() <= 0 || height() <= 0)
        return;
    m_zoom = std::clamp(std::min(width() / docRect.width(), height() / docRect.height()), kMinZoom, kMaxZoom);
    m_origin = QPointF(width() / 2.0, height() / 2.0) - docRect.center() * m_zoom;
    if (qEnvironmentVariableIsSet("VEK_VIEW_DEBUG"))
        qInfo("Canvas einpassen bei %dx%d sichtbar %d -> Ursprung %.1f,%.1f", width(), height(), int(isVisible()), m_origin.x(),
              m_origin.y());
    update();
    emit viewChanged();
}

void Canvas::zoomBy(double factor, const QPointF& screenAnchor)
{
    const QPointF anchorDoc = toDoc(screenAnchor);
    m_zoom = std::clamp(m_zoom * factor, kMinZoom, kMaxZoom);
    m_origin = screenAnchor - anchorDoc * m_zoom; // Punkt unter dem Mauszeiger bleibt stehen
    update();
    emit viewChanged();
}

void Canvas::setGuidesVisible(bool visible)
{
    m_guidesVisible = visible;
    update();
}

void Canvas::setGuidePreview(std::optional<Guide> guide)
{
    m_guidePreview = guide;
    update();
}

int Canvas::guideAt(const QPointF& screen) const
{
    if (!m_guidesVisible)
        return -1;
    const QList<Guide>& guides = m_editor.guides();
    const QPointF doc = toDoc(screen);
    for (int i = guides.size() - 1; i >= 0; --i) {
        if (std::abs(guides[i].distance(doc)) * m_zoom <= 3.0)
            return i;
    }
    return -1;
}

bool Canvas::baselineGridShown() const
{
    // Zu dicht (unter 3 px Abstand): weder Linien noch Griffe
    return Options::instance().flag(QStringLiteral("doc/grid/baseline/show"))
        && m_baselinePreview.value_or(BaselineGrid::fromOptions()).step * m_zoom >= 3.0;
}

void Canvas::setBaselinePreview(std::optional<BaselineGrid> grid)
{
    m_baselinePreview = grid;
    update();
}

std::pair<double, double> Canvas::baselineHandleColumns(const QRectF& pageRect) const
{
    // Neben der Seite; ist der Rand nicht zu sehen, am Fensterrand über der Seite
    constexpr double kWidth = 12.0;
    return {std::max(pageRect.left(), kWidth), std::min(pageRect.right(), width() - kWidth)};
}

int Canvas::baselineHandleAt(const QPointF& screen) const
{
    if (m_toolId != ToolId::Pick || !baselineGridShown())
        return -1;
    const QRectF pageRect = viewTransform().mapRect(QRectF(QPointF(0, 0), m_editor.currentPage().size()));
    const auto [left, right] = baselineHandleColumns(pageRect);
    if (!(screen.x() >= left - 13.0 && screen.x() <= left + 1.0) && !(screen.x() >= right - 1.0 && screen.x() <= right + 13.0))
        return -1;
    const QList<double> lines = BaselineGrid::fromOptions().lines(m_editor.currentPage().size().height());
    int best = -1;
    double bestDistance = 5.0;
    for (int i = 0; i < lines.size(); ++i) {
        const double d = std::abs(toScreen(QPointF(0, lines[i])).y() - screen.y());
        if (d <= bestDistance) {
            best = i;
            bestDistance = d;
        }
    }
    return best;
}

void Canvas::paintBaselineGrid(QPainter& p, const QRectF& pageRect) const
{
    // Über dem Inhalt (wie Hilfslinien), sonst verdeckt ein Hintergrundobjekt die Linien;
    // einzeln verschobene Linien orange wie ihre Griffe
    const Options& opt = Options::instance();
    const QRectF shown = pageRect.intersected(paintArea());
    if (baselineGridShown() && !shown.isEmpty()) {
        const BaselineGrid grid = m_baselinePreview.value_or(BaselineGrid::fromOptions());
        const QColor color = opt.color(QStringLiteral("doc/grid/baseline/color")).darker(115);
        p.save();
        p.setRenderHint(QPainter::Antialiasing, false);
        const QList<double> lines = grid.lines(m_editor.currentPage().size().height());
        for (int i = 0; i < lines.size(); ++i) {
            const double sy = std::round(toScreen(QPointF(0, lines[i])).y()) + 0.5;
            if (sy < shown.top() || sy > shown.bottom())
                continue;
            p.setPen(QPen(grid.moved.contains(i) ? QColor(0xe0, 0x80, 0x00) : color, 1));
            p.drawLine(QPointF(pageRect.left(), sy), QPointF(pageRect.right(), sy));
        }
        p.restore();
    }
}

void Canvas::paintBaselineHandles(QPainter& p, const QRectF& pageRect) const
{
    if (m_toolId != ToolId::Pick || !baselineGridShown())
        return;
    const BaselineGrid grid = m_baselinePreview.value_or(BaselineGrid::fromOptions());
    const QList<double> lines = grid.lines(m_editor.currentPage().size().height());
    const auto [left, right] = baselineHandleColumns(pageRect);
    const QColor base = Options::instance().color(QStringLiteral("doc/grid/baseline/color")).darker(260);
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    for (int i = 0; i < lines.size(); ++i) {
        const double y = toScreen(QPointF(0, lines[i])).y();
        if (y < -6 || y > height() + 6)
            continue;
        // Erste und letzte Linie (dehnen/stauchen) gross, die übrigen klein; verschobene orange
        const bool end = i == 0 || i == lines.size() - 1;
        const double h = end ? 5.0 : 3.5;
        const double w = end ? 10.0 : 7.0;
        const QColor fill = grid.moved.contains(i) ? QColor(0xe0, 0x80, 0x00) : base;
        p.setPen(QPen(fill.darker(130), 1));
        p.setBrush(end ? fill : fill.lighter(150));
        p.drawPolygon(QPolygonF({QPointF(left - 1 - w, y - h), QPointF(left - 1, y), QPointF(left - 1 - w, y + h)}));
        p.drawPolygon(QPolygonF({QPointF(right + 1 + w, y - h), QPointF(right + 1, y), QPointF(right + 1 + w, y + h)}));
    }
    p.restore();
}

bool Canvas::guideSegment(const Guide& guide, double inset, QPointF* a, QPointF* b) const
{
    // Lange Strecke durch den Anker, dann auf das (verkleinerte) Fenster zuschneiden (Liang-Barsky)
    const QRectF box = QRectF(rect()).adjusted(inset, inset, -inset, -inset);
    const QPointF anchor = toScreen(guide.anchor);
    const QPointF d = guide.direction();
    const double reach = std::hypot(width(), height()) + std::hypot(anchor.x(), anchor.y());
    const QPointF p0 = anchor - d * reach;
    const QPointF delta = d * (2 * reach);
    double t0 = 0.0;
    double t1 = 1.0;
    const double p[4] = {-delta.x(), delta.x(), -delta.y(), delta.y()};
    const double q[4] = {p0.x() - box.left(), box.right() - p0.x(), p0.y() - box.top(), box.bottom() - p0.y()};
    for (int i = 0; i < 4; ++i) {
        if (p[i] == 0.0) {
            if (q[i] < 0)
                return false;
            continue;
        }
        const double t = q[i] / p[i];
        if (p[i] < 0)
            t0 = std::max(t0, t);
        else
            t1 = std::min(t1, t);
    }
    if (t0 > t1)
        return false;
    *a = p0 + delta * t0;
    *b = p0 + delta * t1;
    return true;
}

bool Canvas::offerPaletteColor(const std::optional<Color>& color, bool fill)
{
    return tool()->paletteColor(color, fill);
}

void Canvas::setViewState(const QVariant& state)
{
    const QVariantList v = state.toList();
    if (v.size() != 2)
        return;
    if (qEnvironmentVariableIsSet("VEK_VIEW_DEBUG"))
        qInfo("Canvas setViewState %.1f,%.1f -> %.1f,%.1f bei %dx%d", m_origin.x(), m_origin.y(), v[1].toPointF().x(),
              v[1].toPointF().y(), width(), height());
    m_fitPending = false;
    m_zoom = v[0].toDouble();
    m_origin = v[1].toPointF();
    update();
    emit viewChanged();
}

void Canvas::autoFit()
{
    multiPageView() ? fitAllPages() : fitPage();
    m_autoFitZoom = m_zoom;
    m_autoFitOrigin = m_origin;
}

void Canvas::resizeEvent(QResizeEvent* event)
{
    if (qEnvironmentVariableIsSet("VEK_VIEW_DEBUG"))
        qInfo("Canvas resize %dx%d -> %dx%d sichtbar %d einpassen %d Ursprung %.1f,%.1f", event->oldSize().width(),
              event->oldSize().height(), event->size().width(), event->size().height(), int(isVisible()), int(m_fitPending),
              m_origin.x(), m_origin.y());
    if (m_fitPending && width() > 0 && height() > 0) {
        m_fitPending = false;
        autoFit();
    } else if (m_autoFitZoom > 0 && m_zoom == m_autoFitZoom && m_origin == m_autoFitOrigin && width() > 0 && height() > 0) {
        autoFit();
    } else if (event->oldSize().isValid()) {
        // Die Mitte der Ansicht bleibt stehen: Andockfenster, Statusleiste oder «Fenster/Überlappend»
        // ändern die Grösse, und zurück auf die alte Grösse liegt die Seite wieder genau gleich.
        // So deckt sich die erste Einpassung (vor dem fertigen Fensteraufbau) auch mit einer späteren.
        const QSize delta = event->size() - event->oldSize();
        m_origin += QPointF(delta.width() / 2.0, delta.height() / 2.0);
        update();
    }
    emit viewChanged();
}

void Canvas::invalidateRenderCaches()
{
    m_effectCache.clear();
    m_blendCache.clear();
    m_clipContentCache.clear();
    m_clipMaskCache.clear();
    m_fxKeys.clear();
    m_fxCache.clear();
    m_fxPending.clear();
    m_fxLatest.clear();
    ++m_fxEpoch;
    update();
}

void Canvas::paintEvent(QPaintEvent*)
{
    const TextObject::ScreenScope screen; // Felder {Spalte} der Etiketten erscheinen hinterlegt (nur hier, nie in der Ausgabe)
    if (m_flip) {
        QPainter p(this);
        paintFlip(p);
        return;
    }
    if (m_fitPending && isVisible()) {
        m_fitPending = false;
        autoFit();
    }
    QPainter p(this);
    const bool book = bookView() && !multiPageView();
    m_skipDesktop = book; // Buch: Ablage liegt auf dem Tisch, wird unten ohne Zuschnitt gezeichnet
    if (book)
        paintBookTable(p);
    else
        p.fillRect(rect(), deskColor());

    const Page& page = m_editor.currentPage();
    const QRectF pageRect = viewTransform().mapRect(QRectF(QPointF(0, 0), page.size()));
    const Options& opt = Options::instance();
    const bool border = opt.flag(QStringLiteral("doc/page/showBorder"));
    const ViewMode mode = viewMode();
    // Kantenglättung nur in Erweitert (und im Pixelmodus über das Zwischenbild)
    const bool draft = mode != ViewMode::Enhanced;
    // Doppelseiten: Partnerseite daneben (nur Anzeige; Klick darauf wechselt die Seite)
    // Mehrseitenansicht: alle übrigen Seiten an ihrer Lage im Arbeitsbereich
    const bool multi = multiPageView();
    const QList<QRectF> layout = multi ? pageLayout() : QList<QRectF>();
    if (multi)
        paintOtherPages(p, layout);
    const auto [partner, partnerOffset] = facingPartner();
    QRectF paper; // Buch: Papier der Doppelseite; was darüber hinausragt (Anschnitt), ist beschnitten (Video 57)
    if (book) {
        // Buch: Schatten unter der Doppelseite, zuerst beide Papiere, damit Objekte über den Bund auf beiden Seiten sichtbar sind
        paper = pageRect;
        if (partner >= 0)
            paper = paper.united(pageRect.translated(partnerOffset * m_zoom, 0));
        paintBookShadow(p, paper);
        paintBackground(p, pageRect);
    }
    if (partner >= 0) {
        const QRectF partnerRect = pageRect.translated(partnerOffset * m_zoom, 0);
        if (border && !book)
            p.fillRect(partnerRect.translated(4, 4), pageShadowColor());
        p.save();
        if (book)
            p.setClipRect(paper, Qt::IntersectClip);
        p.translate(partnerOffset * m_zoom, 0);
        paintBackground(p, pageRect);
        p.setRenderHint(QPainter::Antialiasing, !draft);
        const TextObject::FieldScope fields(partner + 1, m_editor.document().pageCount());
        paintPage(p, m_editor.document().masterPage());
        paintPage(p, m_editor.document().page(partner));
        p.restore();
        if (border && !book) {
            p.setPen(QPen(pageBorderColor(), 1));
            p.setBrush(Qt::NoBrush);
            p.drawRect(partnerRect);
        }
    }
    paintCompare(p, pageRect, border);
    if (border && !book)
        p.fillRect(pageRect.translated(4, 4), pageShadowColor());
    // Hintergrund der Seite (Dokument > Hintergrund: Farbe oder Bitmap); im Buch schon vor der Partnerseite
    if (!book)
        paintBackground(p, pageRect);
    paintGrid(p, pageRect);

    if (mode == ViewMode::Pixel) {
        // Pixel: die Seite so, wie sie als Bitmap mit 96 dpi aussähe, vergrössert ohne Glättung
        const double pxPerMm = 96.0 / 25.4;
        const QRectF visible = pageRect.intersected(QRectF(rect()));
        if (!visible.isEmpty()) {
            const QRectF docArea(toDoc(visible.topLeft()), toDoc(visible.bottomRight()));
            const QSize size(std::max(1, int(std::ceil(docArea.width() * pxPerMm))), std::max(1, int(std::ceil(docArea.height() * pxPerMm))));
            QImage pixels(size, QImage::Format_ARGB32_Premultiplied);
            pixels.fill(Qt::transparent);
            {
                QPainter q(&pixels);
                renderPage(q, m_editor.currentPageIndex(), pxPerMm, -docArea.topLeft() * pxPerMm, false);
            }
            p.save();
            p.setRenderHint(QPainter::SmoothPixmapTransform, false);
            p.drawImage(QRectF(toScreen(docArea.topLeft()), QSizeF(size.width() / pxPerMm * m_zoom, size.height() / pxPerMm * m_zoom)), pixels);
            p.restore();
        }
    } else {
        p.setRenderHint(QPainter::Antialiasing, !draft); // Entwurf/Normal ohne Kantenglättung
        p.save();
        if (book)
            p.setClipRect(paper, Qt::IntersectClip);
        const TextObject::FieldScope fields(m_editor.currentPageIndex() + 1, m_editor.document().pageCount());
        paintPage(p, m_editor.document().masterPage());
        paintPage(p, page);
        // Doppelseiten-Dokument: was von der Nachbarseite über den Bund reicht, liegt auch hier über den eigenen Objekten
        // (wie im Druck); in der Buchansicht deckte sonst ein Hintergrund der aktuellen Seite das Bild zu (Video 57)
        if (!multi && spreadsDocument()) {
            if (const auto spread = bookPartner(m_editor.currentPageIndex())) {
                p.save();
                p.setClipRect(pageRect, Qt::IntersectClip);
                p.translate(spread->second * m_zoom, 0);
                const TextObject::FieldScope partnerFields(spread->first + 1, m_editor.document().pageCount());
                paintPageWithin(p, m_editor.document().page(spread->first), QRectF(QPointF(-spread->second, 0), page.size()));
                p.restore();
            }
        }
        p.restore();
        if (book) {
            // Ablage (ROKA 01.12.): Skizzen und Notizen auf dem Tisch neben dem Buch, sichtbar, nicht gedruckt
            m_skipDesktop = false;
            paintDesktop(p);
        }
        p.setRenderHint(QPainter::Antialiasing, false);
    }
    m_skipDesktop = false;

    // Randanschnitt: gestrichelter Rahmen ausserhalb der Seite
    const double bleed = opt.number(QStringLiteral("doc/page/bleed"));
    if (bleed > 0 && opt.flag(QStringLiteral("doc/page/showBleed"))) {
        p.setPen(QPen(QColor(0xc0, 0x30, 0x30), 1, Qt::DashLine));
        p.setBrush(Qt::NoBrush);
        p.drawRect(pageRect.adjusted(-bleed * m_zoom, -bleed * m_zoom, bleed * m_zoom, bleed * m_zoom));
    }
    // Sicherheitsabstand (ROKA 15.12.2026, «Einfach»): gestrichelte Linie innen; was wichtig ist, gehört innerhalb davon
    if (opt.flag(QStringLiteral("ws/display/safetyMargin"))) {
        const double safety = std::max(0.0, opt.number(QStringLiteral("ws/display/safetyDistance"))) * m_zoom;
        if (safety > 0 && pageRect.width() > 2 * safety && pageRect.height() > 2 * safety) {
            QPen pen(QColor(0xe0, 0x7a, 0x10), 1, Qt::DashLine);
            pen.setDashPattern({6, 4});
            p.setPen(pen);
            p.setBrush(Qt::NoBrush);
            p.drawRect(pageRect.adjusted(safety, safety, -safety, -safety));
        }
    }

    // Etikettenmodus: Form des Etiketts als Hilfslinie (nicht gedruckt); was ausserhalb liegt, wird abgeschnitten
    if (border && opt.integer(QStringLiteral("doc/label/labels")) == 1 && !multi) {
        const LabelStock stock = labelStockFromOptions(opt);
        if ((stock.shape != LabelShape::Rectangle || stock.corner > 0.01) && !stock.label.isEmpty() && page.size().width() > 0) {
            const double scale = pageRect.width() / page.size().width();
            QPainterPath shape = QTransform().translate(pageRect.left(), pageRect.top()).scale(scale, scale).map(stock.outline());
            QPainterPath outside;
            outside.addRect(pageRect);
            outside = outside.subtracted(shape);
            p.save();
            p.setRenderHint(QPainter::Antialiasing, true);
            p.fillPath(outside, QColor(0, 0, 0, 38));
            QPen pen(QColor(0x2b, 0x8c, 0xd6), 1.5, Qt::DashLine);
            pen.setDashPattern({5, 3});
            p.setPen(pen);
            p.setBrush(Qt::NoBrush);
            p.drawPath(shape);
            p.restore();
        }
    }
    if (border && !book) {
        p.setPen(QPen(pageBorderColor(), 1));
        p.setBrush(Qt::NoBrush);
        p.drawRect(pageRect);
    }
    if (book)
        paintBookDecor(p, pageRect);
    paintCompareLabels(p, pageRect);
    paintSourceChanges(p);

    if (multi)
        paintPageLabels(p, layout);
    paintSuperClipEdit(p);
    paintBaselineGrid(p, pageRect);
    paintGuides(p);
    paintBaselineHandles(p, pageRect);
    p.setRenderHint(QPainter::Antialiasing);
    // Perspektivisch zeichnen: die Ebene als Raster
    if (const std::optional<PathEffect>& plane = m_editor.drawingPerspective()) {
        const QTransform h = plane->homography();
        const QRectF r = plane->reference;
        p.save();
        p.setPen(QPen(QColor(60, 140, 220, 150), 1));
        for (int i = 0; i <= 8; ++i) {
            const double t = i / 8.0;
            p.drawLine(toScreen(h.map(QPointF(r.left() + t * r.width(), r.top()))), toScreen(h.map(QPointF(r.left() + t * r.width(), r.bottom()))));
            p.drawLine(toScreen(h.map(QPointF(r.left(), r.top() + t * r.height()))), toScreen(h.map(QPointF(r.right(), r.top() + t * r.height()))));
        }
        p.setPen(QPen(QColor(60, 140, 220), 2));
        QPolygonF outline;
        for (const QPointF& q : plane->quad)
            outline << toScreen(q);
        p.drawPolygon(outline);
        p.restore();
    }
    // Symmetrie-Zeichnen: Achse bzw. Mittelpunkt mit Speichen
    if (const std::optional<PathEffect>& sym = m_editor.drawingSymmetry()) {
        p.save();
        p.setPen(QPen(QColor(226, 116, 12), 1, Qt::DashDotLine));
        const QPointF c = toScreen(sym->center);
        const double reach = std::hypot(width(), height());
        auto ray = [&](double degrees) {
            const double a = qDegreesToRadians(degrees);
            p.drawLine(c, c + QPointF(std::cos(a), std::sin(a)) * reach);
        };
        if (sym->type == PathEffect::Type::Mirror) {
            ray(sym->angle);
            ray(sym->angle + 180);
        } else {
            for (int i = 0; i < std::max(1, sym->count); ++i)
                ray(-90 + 360.0 * i / std::max(1, sym->count));
        }
        p.setPen(QPen(QColor(226, 116, 12), 2));
        p.drawEllipse(c, 5, 5);
        p.restore();
    }
    if (m_toolOverlay)
        tool()->paintOverlay(p);
    // Seitengrösse ziehen: neue Seitenfläche gestrichelt
    if (m_pageDragRect) {
        p.setPen(QPen(previewColor(), 1, Qt::DashLine));
        p.setBrush(Qt::NoBrush);
        p.drawRect(viewTransform().mapRect(*m_pageDragRect));
    }
    updateClipBar();
}

void Canvas::updateClipBar()
{
    // Ausgewählter SuperClip (Auswahlwerkzeug) bzw. der, dessen Inhalt man gerade bearbeitet
    const NodeId editing = m_editor.editedSuperClip();
    const SuperClipObject* clip = m_editor.document().findAs<SuperClipObject>(editing);
    if (!clip && m_toolId == ToolId::Pick) {
        const QList<const DrawObject*> sel = m_editor.selectedObjects();
        clip = sel.size() == 1 ? node_cast<SuperClipObject>(sel.first()) : nullptr;
    }
    const bool show = clip != nullptr;
    const bool locked = clip && clip->contentsLocked();
    const bool cutOut = clip && clip->cutOut();
    const bool frameHidden = clip && clip->frameHidden();
    QPoint pos;
    if (clip) {
        const QRectF r = viewTransform().mapRect(clip->boundingRect());
        const QSize s = m_clipBar->sizeHint();
        pos = QPoint(int(r.center().x() - s.width() / 2.0), int(r.bottom() + 14));
        pos.setX(std::clamp(pos.x(), 2, std::max(2, width() - s.width() - 2)));
        pos.setY(std::clamp(pos.y(), 2, std::max(2, height() - s.height() - 2)));
    }
    const ClipBarState state{show, pos, editing != InvalidNodeId, locked, cutOut, frameHidden};
    if (state == m_clipBarState)
        return;
    m_clipBarState = state;
    // Nicht mitten im Zeichnen umbauen
    QMetaObject::invokeMethod(
        this,
        [this, state] {
            m_clipBar->sync(state.editing, state.locked, state.cutOut, state.frameHidden);
            m_clipBar->move(state.pos);
            m_clipBar->setVisible(state.show);
        },
        Qt::QueuedConnection);
}

void Canvas::paintSuperClipEdit(QPainter& p) const
{
    // SuperClip bearbeiten: ganzer Inhalt blass (auch ausserhalb), Rahmen gestrichelt blau
    const auto* clip = m_editor.document().findAs<SuperClipObject>(m_editor.editedSuperClip());
    if (!clip || !clip->frame())
        return;
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    p.setOpacity(0.35);
    for (const DrawObject* c : clip->contents())
        paintObject(p, *c);
    p.setOpacity(1.0);
    p.setPen(QPen(previewColor(), 1.5, Qt::DashLine));
    p.setBrush(Qt::NoBrush);
    p.drawPath(viewTransform().map(clip->frame()->path()));
    p.restore();
}

void Canvas::paintGuides(QPainter& p) const
{
    auto line = [&](const Guide& g, const QColor& color) {
        QPointF a;
        QPointF b;
        if (!guideSegment(g, 0.0, &a, &b))
            return;
        QPen pen(color, 1, Qt::DashLine);
        pen.setDashPattern({4, 3});
        p.setPen(pen);
        if (g.isHorizontal() || g.isVertical()) { // pixelgenau, ohne Kantenglättung
            a = QPointF(std::round(a.x()) + 0.5, std::round(a.y()) + 0.5);
            b = QPointF(std::round(b.x()) + 0.5, std::round(b.y()) + 0.5);
            if (g.isHorizontal())
                b.setY(a.y());
            else
                b.setX(a.x());
        }
        p.drawLine(a, b);
    };
    if (m_guidesVisible) {
        const QList<Guide>& guides = m_editor.guides();
        for (int i = 0; i < guides.size(); ++i)
            line(guides[i], i == m_editor.selectedGuide() ? kGuideSelected
                            : Options::instance().color(guides[i].preset || guides[i].layout ? QStringLiteral("doc/guides/presetColor")
                                                                         : QStringLiteral("doc/guides/color")));
    }
    if (m_guidePreview)
        line(*m_guidePreview, previewColor());
}

QImage Canvas::backgroundImage() const
{
    const QString source = Options::instance().text(QStringLiteral("doc/background/bitmap"));
    if (source != m_backgroundSource) {
        m_backgroundSource = source;
        if (source.startsWith(QLatin1String("pool:")))
            m_backgroundImage = imagepool::displayImage(source.mid(5));
        else
            m_backgroundImage = source.isEmpty() ? QImage() : QImage(source).convertToFormat(QImage::Format_ARGB32_Premultiplied);
    }
    return m_backgroundImage;
}

void Canvas::paintBackground(QPainter& p, const QRectF& pageRect) const
{
    const Options& opt = Options::instance();
    const int type = opt.integer(QStringLiteral("doc/background/type"));
    p.fillRect(pageRect, type == 1 ? opt.color(QStringLiteral("doc/background/color")) : QColor(Qt::white));
    if (type != 2)
        return;
    const QImage image = backgroundImage();
    if (image.isNull())
        return;
    // Standardgrösse = Auflösung der Datei (sonst 96 dpi), sonst angepasste Grösse; gekachelt
    QSizeF tile;
    if (opt.flag(QStringLiteral("doc/background/customSize"))) {
        tile = QSizeF(opt.number(QStringLiteral("doc/background/width")), opt.number(QStringLiteral("doc/background/height")));
        // Seitenverhältnis beibehalten: die Höhe folgt der Breite im Verhältnis der Bilddatei
        if (opt.flag(QStringLiteral("doc/background/keepRatio")) && tile.width() > 0 && image.width() > 0)
            tile.setHeight(tile.width() * image.height() / double(image.width()));
    } else {
        const double dpm = image.dotsPerMeterX() > 0 ? image.dotsPerMeterX() : 96.0 / 0.0254;
        tile = QSizeF(image.width() / dpm * 1000.0, image.height() / dpm * 1000.0);
    }
    if (tile.width() <= 0.01 || tile.height() <= 0.01)
        return;
    const double scale = pageRect.width() / std::max(1e-9, m_editor.currentPage().size().width()); // px je mm
    const QSizeF tilePx = tile * scale;
    if (tilePx.width() < 2 || tilePx.height() < 2)
        return;
    p.save();
    p.setClipRect(pageRect, Qt::IntersectClip);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    for (double y = pageRect.top(); y < pageRect.bottom(); y += tilePx.height())
        for (double x = pageRect.left(); x < pageRect.right(); x += tilePx.width())
            p.drawImage(QRectF(QPointF(x, y), tilePx), image);
    p.restore();
}

void Canvas::setCompareLanguage(const QString& code)
{
    if (code == m_compareLanguage)
        return;
    m_compareLanguage = code;
    update();
    emit viewChanged();
}

std::optional<QPointF> Canvas::compareOffset() const
{
    const Document& doc = m_editor.document();
    if (m_compareLanguage.isEmpty() || m_rendering || multiPageView() || !doc.isMultilingual()
        || !doc.languages().contains(m_compareLanguage) || m_compareLanguage == doc.activeLanguage())
        return std::nullopt;
    const QSizeF size = m_editor.currentPage().size();
    // Abstand: genug für den Sprachnamen über der zweiten Zeile, auch klein gezoomt
    const double label = (QFontMetricsF(font()).height() * 1.6 + 14.0) / std::max(1e-3, m_zoom);
    const double gap = std::max({12.0, std::max(size.width(), size.height()) * 0.06, label});
    // Mit Doppelseiten darunter (Zeile je Sprache), sonst daneben; im Buch immer ein zweites Büchlein darunter
    if (facingPartner().first >= 0 || bookView())
        return QPointF(0, size.height() + gap);
    return QPointF(size.width() + gap, 0);
}

void Canvas::fitCompare()
{
    const std::optional<QPointF> offset = compareOffset();
    if (!offset) {
        fitPage();
        return;
    }
    const QSizeF size = m_editor.currentPage().size();
    QRectF area(QPointF(0, 0), size);
    if (const auto [partner, partnerOffset] = facingPartner(); partner >= 0)
        area = area.united(QRectF(QPointF(partnerOffset, 0), size));
    area = area.united(area.translated(*offset));
    const double margin = std::max(area.width(), area.height()) * 0.04;
    zoomToRect(area.adjusted(-margin, -margin * 2.5, margin, margin));
}

void Canvas::paintCompare(QPainter& p, const QRectF& pageRect, bool border)
{
    const std::optional<QPointF> offset = compareOffset();
    if (!offset)
        return;
    const Document& doc = m_editor.document();
    const ViewMode mode = viewMode();
    const int current = m_editor.currentPageIndex();
    const auto [partner, partnerOffset] = facingPartner();
    QList<std::pair<int, QPointF>> pages{{current, *offset}};
    if (partner >= 0)
        pages.append({partner, *offset + QPointF(partnerOffset, 0)});
    // Buch (ROKA 01.12.): die zweite Sprache als zweites Büchlein auf dem Tisch, beschnitten, mit Bund und Buchblock,
    // ohne Eselsohren (es blättert mit dem oberen mit)
    const bool book = bookView() && !multiPageView();
    QRectF paper;
    for (const auto& [index, shift] : pages)
        paper = paper.united(pageRect.translated(shift * m_zoom));
    if (book)
        paintBookShadow(p, paper);
    for (const auto& [index, shift] : pages) {
        const QRectF rect = pageRect.translated(shift * m_zoom);
        if (border && !book)
            p.fillRect(rect.translated(4, 4), pageShadowColor());
        p.save();
        if (book)
            p.setClipRect(paper, Qt::IntersectClip);
        p.translate(shift * m_zoom);
        paintBackground(p, pageRect);
        p.setRenderHint(QPainter::Antialiasing, mode == ViewMode::Enhanced);
        const TextObject::FieldScope fields(index + 1, doc.pageCount());
        paintPage(p, doc.masterPage());
        paintPage(p, doc.page(index, m_compareLanguage));
        p.restore();
        if (border && !book) {
            p.setPen(QPen(pageBorderColor(), 1));
            p.setBrush(Qt::NoBrush);
            p.drawRect(rect);
        }
    }
    if (book)
        paintBookDecor(p, pageRect.translated(*offset * m_zoom), false);
}

void Canvas::paintCompareLabels(QPainter& p, const QRectF& pageRect)
{
    const std::optional<QPointF> offset = compareOffset();
    if (!offset)
        return;
    const Document& doc = m_editor.document();
    const auto [partner, partnerOffset] = facingPartner();
    // Sprachnamen über der ersten Seite jeder Zeile bzw. Spalte
    p.save();
    QFont f = font();
    f.setWeight(QFont::DemiBold);
    p.setFont(f);
    const double lift = QFontMetricsF(f).height() * 0.5 + 6;
    const QRectF left = partner >= 0 && partnerOffset < 0 ? pageRect.translated(partnerOffset * m_zoom, 0) : pageRect;
    auto label = [&](const QRectF& over, const QString& code, const QColor& color) {
        p.setPen(color);
        p.drawText(QPointF(over.left(), over.top() - lift), doclang::displayName(code));
    };
    // stehen auf der Ablage: Farben der Oberfläche
    label(left, doc.activeLanguage(), theme::color(theme::Ui::Blue));
    label(left.translated(*offset * m_zoom), m_compareLanguage, theme::color(theme::Ui::MutedText));
    p.restore();
}

std::pair<int, double> Canvas::facingPartner() const
{
    if (bookView() && !m_rendering && !multiPageView()) {
        const auto partner = bookPartner(m_editor.currentPageIndex());
        return partner ? *partner : std::pair<int, double>{-1, 0.0};
    }
    const Options& opt = Options::instance();
    if (!opt.flag(QStringLiteral("doc/layout/facing")) || m_rendering || multiPageView())
        return {-1, 0.0};
    const int n = m_editor.currentPageIndex();
    const int count = m_editor.document().pageCount();
    // Beginnen bei rechter Seite: Seite 1 allein rechts, dann Paare (2,3), (4,5) …
    const bool startRight = opt.integer(QStringLiteral("doc/layout/startOn")) == 1;
    const bool left = startRight ? n % 2 == 1 : n % 2 == 0;
    const int partner = left ? n + 1 : n - 1;
    if (partner < 0 || partner >= count)
        return {-1, 0.0};
    const double width = m_editor.currentPage().size().width();
    return {partner, left ? width : -width};
}

void Canvas::paintObjectDirect(QPainter& p, const DrawObject& o) const
{
    m_rendering = true;
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    paintObject(p, o);
    p.restore();
    m_rendering = false;
}

void Canvas::paintObjectPreview(QPainter& p, const DrawObject& o, const QTransform& extra) const
{
    // Ansicht vorübergehend so verschieben, dass das Objekt an der neuen Lage erscheint
    // (reine Verschiebung; bei Drehen/Skalieren genügt der blaue Umriss)
    if (extra.type() > QTransform::TxTranslate)
        return;
    auto* self = const_cast<Canvas*>(this);
    const QPointF origin = m_origin;
    self->m_origin += QPointF(extra.dx(), extra.dy()) * m_zoom;
    m_rendering = true;
    p.save();
    p.setOpacity(0.6);
    p.setRenderHint(QPainter::Antialiasing);
    paintObject(p, o);
    p.restore();
    m_rendering = false;
    self->m_origin = origin;
}

void Canvas::renderPage(QPainter& p, int pageIndex, double pxPerMm, const QPointF& offset, bool background) const
{
    const int index = std::clamp(pageIndex, 0, m_editor.document().pageCount() - 1);
    renderPageNode(p, m_editor.document().page(index), index, pxPerMm, offset, background);
}

void Canvas::renderPageNode(QPainter& p, const Page& page, int pageIndex, double pxPerMm, const QPointF& offset, bool background) const
{
    // Ansicht vorübergehend auf das Gerät umstellen (const: wird danach wiederhergestellt)
    auto* self = const_cast<Canvas*>(this);
    const double zoom = m_zoom;
    const QPointF origin = m_origin;
    const QList<NodeId> hidden = m_hidden;
    self->m_zoom = pxPerMm;
    self->m_origin = offset;
    self->m_hidden.clear();
    m_rendering = true;
    m_output = true;
    m_renderArea = QRectF(QPointF(0, 0), QSizeF(p.device()->width(), p.device()->height()));
    const QRectF pageRect = viewTransform().mapRect(QRectF(QPointF(0, 0), page.size()));
    if (background && Options::instance().flag(QStringLiteral("doc/background/printExport")))
        paintBackground(p, pageRect);
    p.setRenderHint(QPainter::Antialiasing);
    // Eine lose Seite (Etikett mit eigenen Werten, LabelModel) gehört nicht zum Dokument: Seitennummer nach pageIndex
    const bool inDocument = m_editor.document().pageIndex(page.id()) >= 0 && m_editor.document().find(page.id()) == &page;
    const TextObject::FieldScope fields((inDocument ? m_editor.document().pageIndex(page.id()) : pageIndex) + 1, m_editor.document().pageCount());
    paintPage(p, m_editor.document().masterPage());
    paintPage(p, page);
    // Buch: was von der anderen Seite der Doppelseite über den Bund reicht, gehört auch auf diese Seite – unabhängig
    // von der Ansicht, sonst änderte das Ausschalten der Buchansicht das Druckergebnis
    if (spreadsDocument() && inDocument) {
        const int index = m_editor.document().pageIndex(page.id());
        if (const auto partner = bookPartner(index)) {
            p.save();
            p.setClipRect(pageRect, Qt::IntersectClip);
            self->m_origin = offset + QPointF(partner->second * pxPerMm, 0);
            const TextObject::FieldScope partnerFields(partner->first + 1, m_editor.document().pageCount());
            paintPageWithin(p, m_editor.document().page(partner->first), QRectF(QPointF(-partner->second, 0), page.size()));
            self->m_origin = offset;
            p.restore();
        }
    }
    m_renderArea.reset();
    m_rendering = false;
    m_output = false;
    self->m_zoom = zoom;
    self->m_origin = origin;
    self->m_hidden = hidden;
}

void Canvas::paintGrid(QPainter& p, const QRectF& pageRect) const
{
    const Options& opt = Options::instance();
    const QRectF shown = pageRect.intersected(paintArea());
    // Pixelgitter (96 dpi) ab 800 %
    if (opt.flag(QStringLiteral("doc/grid/pixel/show")) && zoomPercent() >= 800.0 && !shown.isEmpty()) {
        QColor c = opt.color(QStringLiteral("doc/grid/pixel/color"));
        c.setAlphaF(std::clamp(opt.number(QStringLiteral("doc/grid/pixel/opacity")) / 100.0, 0.0, 1.0));
        p.save();
        p.setRenderHint(QPainter::Antialiasing, false);
        p.setPen(QPen(c, 1));
        const double px = 25.4 / 96.0;
        const QRectF d(toDoc(shown.topLeft()), toDoc(shown.bottomRight()));
        for (double x = std::ceil(d.left() / px) * px; x <= d.right(); x += px)
            p.drawLine(QPointF(std::round(toScreen(QPointF(x, 0)).x()) + 0.5, shown.top()), QPointF(std::round(toScreen(QPointF(x, 0)).x()) + 0.5, shown.bottom()));
        for (double y = std::ceil(d.top() / px) * px; y <= d.bottom(); y += px)
            p.drawLine(QPointF(shown.left(), std::round(toScreen(QPointF(0, y)).y()) + 0.5), QPointF(shown.right(), std::round(toScreen(QPointF(0, y)).y()) + 0.5));
        p.restore();
    }
    if (!opt.flag(QStringLiteral("doc/grid/show")))
        return;
    const bool spacing = opt.integer(QStringLiteral("doc/grid/mode")) == 1;
    const double h = opt.number(QStringLiteral("doc/grid/h"));
    const double v = opt.number(QStringLiteral("doc/grid/v"));
    if (h <= 0 || v <= 0)
        return;
    QSizeF step = spacing ? QSizeF(h, v) : QSizeF(1.0 / h, 1.0 / v);
    // Zu dicht: nur jede n-te Linie beim Herauszoomen
    while (step.width() * m_zoom < 6.0)
        step.rwidth() *= 2.0;
    while (step.height() * m_zoom < 6.0)
        step.rheight() *= 2.0;
    const QRectF visible = pageRect.intersected(paintArea());
    if (visible.isEmpty())
        return;
    const QRectF doc = QRectF(toDoc(visible.topLeft()), toDoc(visible.bottomRight()));
    p.save();
    p.setRenderHint(QPainter::Antialiasing, false);
    const QColor color(0xc8, 0xd2, 0xe6);
    const int firstX = int(std::ceil(doc.left() / step.width()));
    const int lastX = int(std::floor(doc.right() / step.width()));
    const int firstY = int(std::ceil(doc.top() / step.height()));
    const int lastY = int(std::floor(doc.bottom() / step.height()));
    if (opt.integer(QStringLiteral("doc/grid/dots")) == 1) {
        p.setPen(QPen(color.darker(130), 1));
        for (int i = firstX; i <= lastX; ++i)
            for (int j = firstY; j <= lastY; ++j)
                p.drawPoint(toScreen(QPointF(i * step.width(), j * step.height())).toPoint());
    } else {
        p.setPen(QPen(color, 1));
        for (int i = firstX; i <= lastX; ++i) {
            const double x = std::round(toScreen(QPointF(i * step.width(), 0)).x()) + 0.5;
            p.drawLine(QPointF(x, visible.top()), QPointF(x, visible.bottom()));
        }
        for (int j = firstY; j <= lastY; ++j) {
            const double y = std::round(toScreen(QPointF(0, j * step.height())).y()) + 0.5;
            p.drawLine(QPointF(visible.left(), y), QPointF(visible.right(), y));
        }
    }
    p.restore();
}

void Canvas::paintPage(QPainter& p, const Page& page) const
{
    for (int l = 0; l < page.childCount(); ++l) {
        auto* layer = node_cast<Layer>(page.child(l));
        if (!layer || !layer->visible() || (m_output && !layer->printable()))
            continue;
        if (m_skipDesktop && page.master() && layer->name() == Editor::desktopLayerName())
            continue;
        for (int i = 0; i < layer->childCount(); ++i) {
            auto* o = node_cast<DrawObject>(layer->child(i));
            if (o && !m_hidden.contains(o->id()) && (m_renderFilter.isEmpty() || m_renderFilter.contains(o->id())))
                paintObject(p, *o);
        }
    }
}

void Canvas::paintDesktop(QPainter& p) const
{
    const Layer* desktop = m_editor.desktopLayer();
    if (m_output || !desktop || !desktop->visible())
        return;
    for (int i = 0; i < desktop->childCount(); ++i) {
        auto* o = node_cast<DrawObject>(desktop->child(i));
        if (o && !m_hidden.contains(o->id()) && (m_renderFilter.isEmpty() || m_renderFilter.contains(o->id())))
            paintObject(p, *o);
    }
}

const QList<doclang::SourceChange>& Canvas::sourceChanges() const
{
    static const QList<doclang::SourceChange> none;
    const Document& doc = m_editor.document();
    if (m_output || m_rendering || !doc.isMultilingual() || doc.activeLanguage() == doc.originalLanguage())
        return none;
    const Page& page = m_editor.currentPage();
    const Page* original = page.isVariant() ? doc.findAs<Page>(page.variantOf()) : nullptr;
    if (!original || page.sourceSnapshot().isEmpty() || page.sourceHash() == doc.contentHash(*original))
        return none;
    // Nur neu rechnen, wenn sich Original oder Fassung geändert haben
    const QString key = doc.contentHash(*original) + QLatin1Char('/') + doc.contentHash(page) + QLatin1Char('/') + QString::number(page.id());
    if (key != m_changesKey) {
        m_changesKey = key;
        m_changes = doclang::sourceChanges(doc, page);
    }
    return m_changes;
}

void Canvas::paintSourceChanges(QPainter& p) const
{
    const QList<doclang::SourceChange>& changes = sourceChanges();
    if (changes.isEmpty())
        return;
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    QFont small = font();
    small.setPointSizeF(std::max(7.0, small.pointSizeF() * 0.85));
    p.setFont(small);
    const QFontMetricsF fm(small);
    for (const doclang::SourceChange& c : changes) {
        QColor color(0xe0, 0x8a, 0x1e); // wie «veraltet» in der Sprachleiste
        QString label = tr("geändert");
        Qt::PenStyle style = Qt::SolidLine;
        switch (c.kind) {
        case doclang::SourceChange::Kind::Text:
            label = tr("Text geändert");
            break;
        case doclang::SourceChange::Kind::Changed:
            break;
        case doclang::SourceChange::Kind::Added:
            color = QColor(0x1e, 0x84, 0x49);
            label = tr("neu im Original");
            style = Qt::DashLine;
            break;
        case doclang::SourceChange::Kind::Removed:
            color = QColor(0xc0, 0x39, 0x2b);
            label = tr("im Original gelöscht");
            style = Qt::DashLine;
            break;
        }
        const QRectF r = viewTransform().mapRect(c.rect).adjusted(-4, -4, 4, 4);
        QColor wash = color;
        wash.setAlpha(28);
        p.setPen(QPen(color, 2, style));
        p.setBrush(wash);
        p.drawRoundedRect(r, 3, 3);
        const QRectF tag(r.left(), r.top() - fm.height() - 4, fm.horizontalAdvance(label) + 10, fm.height() + 4);
        p.setPen(Qt::NoPen);
        p.setBrush(color);
        p.drawRoundedRect(tag, 3, 3);
        p.setPen(Qt::white);
        p.drawText(tag, Qt::AlignCenter, label);
    }
    p.restore();
}

void Canvas::paintPageWithin(QPainter& p, const Page& page, const QRectF& within) const
{
    // etwas Spielraum für Kontur, Schatten und Unschärfe, die über das Begrenzungsrechteck hinausreichen
    const QRectF area = within.adjusted(-5, -5, 5, 5);
    for (int l = 0; l < page.childCount(); ++l) {
        auto* layer = node_cast<Layer>(page.child(l));
        if (!layer || !layer->visible() || (m_output && !layer->printable()))
            continue;
        for (int i = 0; i < layer->childCount(); ++i) {
            auto* o = node_cast<DrawObject>(layer->child(i));
            if (o && !m_hidden.contains(o->id()) && (m_renderFilter.isEmpty() || m_renderFilter.contains(o->id()))
                && o->boundingRect().intersects(area))
                paintObject(p, *o);
        }
    }
}

Canvas::ViewMode Canvas::viewMode() const
{
    // Drucken und Exportieren immer in voller Qualität
    if (m_output)
        return ViewMode::Enhanced;
    return ViewMode(std::clamp(Options::instance().integer(QStringLiteral("doc/general/viewMode")), 0, 5));
}

void Canvas::paintPlacedPage(QPainter& p, const PlacedPageObject& o, bool wireframe, bool simple) const
{
    using S = PlacedPageObject::Status;
    const bool top = m_placedContext.isEmpty();
    const placed::Context ctx = top ? m_editor.placedContext() : m_placedContext.last();
    const placed::Source src = placed::resolve(o, ctx, m_editor.document().activeLanguage());
    const QPainterPath frame = viewTransform().map(o.path());
    const Style& s = o.style();
    // Füllung des Objekts als Hintergrund der Seite
    if (!wireframe && !s.fill.isNone()) {
        QBrush brush = s.fill.brush(o.localPath().boundingRect());
        brush.setTransform(brush.transform() * o.transform() * viewTransform());
        p.fillPath(frame, brush);
    }
    // Selbstbezug: oben erkennt ihn das Dokument (placed::resolveAll), verschachtelt die Liste der Seiten in Arbeit
    const std::pair<const Document*, const Page*> key{src.doc, src.page};
    const bool cycle = (top && o.status() == S::Cycle) || (src.page && m_placedStack.contains(key)) || m_placedStack.size() >= 8;
    if (src.page && !cycle) {
        p.save();
        p.setClipPath(frame, Qt::IntersectClip);
        // Der Maler bildet die Seite der Quelle ab: Code zeichnet weiter in Ansichtskoordinaten (wie bei der
        // gedrehten Extrusion), Text bleibt Text, Pfade bleiben Vektoren
        p.setTransform(viewTransform().inverted() * o.transform() * viewTransform(), true);
        ++m_warp;
        m_placedStack.append(key);
        m_placedContext.append(src.context(ctx));
        {
            // Seitenzahl-Felder und Variablen: die Seite in ihrem eigenen Dokument
            const TextObject::FieldScope fields(src.pageIndex + 1, src.doc->pageCount());
            for (const Layer* l : placed::layers(src, o.includeMaster())) {
                if (m_output && !l->printable())
                    continue;
                for (int i = 0; i < l->childCount(); ++i)
                    if (const auto* c = node_cast<DrawObject>(l->child(i))) {
                        if (wireframe)
                            paintWireframe(p, *c, simple);
                        else
                            paintObject(p, *c);
                    }
            }
        }
        m_placedContext.removeLast();
        m_placedStack.removeLast();
        --m_warp;
        p.restore();
    }
    if (wireframe) {
        p.save();
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(Qt::black, 0));
        p.drawPath(frame);
        p.restore();
    } else if (s.stroke) {
        strokeStyled(p, frame, s, m_zoom, true, o.path(), viewTransform());
    }
    // Warnzeichen nur am Bildschirm und nur am Objekt dieses Dokuments
    if (m_output || m_rendering || !top)
        return;
    const QString name = QFileInfo(o.file().isEmpty() ? o.absoluteFile() : o.file()).fileName();
    if (cycle)
        paintPlacedWarning(p, o, tr("Seite zeigt sich selbst"), true);
    else if (src.status == S::PageMissing)
        paintPlacedWarning(p, o, tr("Quellseite fehlt"), true);
    else if (src.status == S::Missing)
        paintPlacedWarning(p, o, src.page ? tr("Datei fehlt: %1 (letzter Stand)").arg(name) : tr("Datei fehlt: %1").arg(name), !src.page);
    else if (!src.page)
        paintPlacedWarning(p, o, tr("Quelle nicht geladen: %1").arg(name), false);
}

void Canvas::paintPlacedWarning(QPainter& p, const PlacedPageObject& o, const QString& text, bool error) const
{
    const QColor color = error ? QColor(0xc0, 0x39, 0x2b) : QColor(0xe0, 0x8a, 0x1e);
    const QPainterPath frame = viewTransform().map(o.path());
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    if (error) {
        // Nichts zu zeigen: Platzhalter wie ein fehlendes Bild (Kreuz)
        QColor wash = color;
        wash.setAlpha(24);
        p.fillPath(frame, wash);
        const QPolygonF corners = viewTransform().map(o.transform().map(QPolygonF(o.frame())));
        if (corners.size() >= 4) {
            p.setPen(QPen(color, 1));
            p.drawLine(corners[0], corners[2]);
            p.drawLine(corners[1], corners[3]);
        }
    }
    p.setPen(QPen(color, 2, Qt::DashLine));
    p.setBrush(Qt::NoBrush);
    p.drawPath(frame);
    QFont small = font();
    small.setPointSizeF(std::max(7.0, small.pointSizeF() * 0.85));
    p.setFont(small);
    const QFontMetricsF fm(small);
    const QString label = QStringLiteral("⚠ ") + text;
    const QRectF box = frame.boundingRect();
    const QRectF tag(box.left(), box.top(), fm.horizontalAdvance(label) + 12, fm.height() + 6);
    p.setPen(Qt::NoPen);
    p.setBrush(color);
    p.drawRoundedRect(tag, 3, 3);
    p.setPen(Qt::white);
    p.drawText(tag, Qt::AlignCenter, label);
    p.restore();
}

void Canvas::paintWireframe(QPainter& p, const DrawObject& o, bool simple) const
{
    if (const auto* group = node_cast<GroupObject>(&o)) {
        for (int i = 0; i < group->childCount(); ++i)
            if (const auto* c = node_cast<DrawObject>(group->child(i)))
                paintWireframe(p, *c, simple);
        return;
    }
    if (const auto* clip = node_cast<SuperClipObject>(&o)) {
        for (int i = 0; i < clip->childCount(); ++i)
            if (const auto* c = node_cast<DrawObject>(clip->child(i)))
                paintWireframe(p, *c, simple);
        return;
    }
    if (const auto* clone = node_cast<CloneObject>(&o)) {
        if (const auto shown = clone->rendered())
            paintWireframe(p, *shown, simple);
        return;
    }
    if (const auto* placedPage = node_cast<PlacedPageObject>(&o)) {
        paintPlacedPage(p, *placedPage, true, simple);
        return;
    }
    // Umriss zeigt Bitmaps in Graustufen, einfacher Umriss nur ihren Rahmen
    if (const auto* image = node_cast<ImageObject>(&o); image && !simple) {
        const QImage gray = image->displayImage().convertToFormat(QImage::Format_Grayscale8);
        const QTransform toScreen = o.transform() * viewTransform();
        p.save();
        p.setClipPath(toScreen.map(o.localPath()), Qt::IntersectClip);
        p.setTransform(QTransform::fromScale(image->size().width() / std::max(1, gray.width()),
                                             image->size().height() / std::max(1, gray.height())) * toScreen, true);
        p.drawImage(QPointF(0, 0), gray);
        p.restore();
    }
    QPainterPath path = o.path();
    if (const auto* text = node_cast<TextObject>(&o)) {
        path = QPainterPath();
        for (const TextObject::Piece& piece : text->shownPieces())
            path.addPath(o.transform().map(piece.path));
    }
    p.save();
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(Qt::black, 0)); // Haarlinie
    p.drawPath(viewTransform().map(path));
    p.restore();
}

void Canvas::setEffectPreview(NodeId id, Effect effect, const Ramp& ramp)
{
    EffectPreview& preview = m_effectPreview[id];
    (effect == Effect::Blur ? preview.blur : preview.transparency) = ramp;
    update();
}

void Canvas::clearEffectPreview()
{
    if (m_effectPreview.isEmpty())
        return;
    m_effectPreview.clear();
    update();
}

void Canvas::paintObject(QPainter& p, const DrawObject& o) const
{
    if (o.hidden()) // ausgeblendet («Einfach» › Ebenen): auch nicht in Druck und Export
        return;
    if (const auto* clone = node_cast<CloneObject>(&o)) {
        if (const auto shown = clone->rendered())
            paintObject(p, *shown);
        return;
    }
    if (const ViewMode mode = viewMode(); mode == ViewMode::SimpleWireframe || mode == ViewMode::Wireframe) {
        paintWireframe(p, o, mode == ViewMode::SimpleWireframe);
        return;
    }
    if (m_wireLens) {
        // Unter einer Drahtmodell-Linse: Flächen und Umrisse in den Farben der Linse
        if (node_cast<GroupObject>(&o) || node_cast<SuperClipObject>(&o) || node_cast<BlendObject>(&o)) {
            paintObjectSharp(p, o);
            return;
        }
        const QPainterPath screen = viewTransform().map(o.path());
        if (!o.style().fill.isNone() || node_cast<TextObject>(&o))
            p.fillPath(screen, m_wireLens->second);
        p.strokePath(screen, QPen(m_wireLens->first, 1.0));
        return;
    }
    paintUnderlay(p, o);
    // Gedrehte Extrusion: vordere Flächen über dem Objekt, das Objekt selbst projektiv verzerrt
    struct FrontFaces {
        const Canvas* canvas;
        QPainter& p;
        QList<ExtrusionFace> faces;
        ~FrontFaces()
        {
            if (faces.isEmpty())
                return;
            p.save();
            p.setRenderHint(QPainter::Antialiasing);
            for (const ExtrusionFace& f : std::as_const(faces)) {
                if (!f.front)
                    continue;
                p.setPen(QPen(f.color.darker(130), 0));
                p.setBrush(f.color);
                p.drawPolygon(canvas->viewTransform().map(f.polygon));
            }
            p.restore();
        }
    } frontFaces{this, p, {}};
    struct Warp {
        const Canvas* canvas;
        QPainter& p;
        bool on = false;
        ~Warp()
        {
            if (on) {
                p.restore();
                --canvas->m_warp;
            }
        }
    } warp{this, p};
    if (o.extrusion().active && o.extrusion().isRotated()) {
        frontFaces.faces = extrusionModel(o, o.extrusion());
        const QTransform face = o.extrusion().faceTransform(o.boundingRect().center());
        p.save();
        p.setTransform(viewTransform().inverted() * face * viewTransform(), true);
        warp.on = true;
        ++m_warp;
    }
    QList<ContourStep> contour;
    if (o.contour().active)
        contour = contourSteps(o, o.contour());
    // Innenschatten über allem, was zum Objekt gehört (auch über den inneren Konturstufen)
    struct Inner {
        const Canvas* canvas;
        QPainter& p;
        const DrawObject& o;
        ~Inner()
        {
            if (o.shadow().active && o.shadow().inner && canvas->m_noInner != &o && canvas->viewMode() != ViewMode::Draft)
                canvas->paintInnerShadow(p, o, o.shadow());
        }
    } inner{this, p, o};
    struct FrontContour {
        const Canvas* canvas;
        QPainter& p;
        const QList<ContourStep>& steps;
        double width;
        ~FrontContour()
        {
            for (const ContourStep& s : steps) {
                if (!s.front)
                    continue;
                p.fillPath(canvas->viewTransform().map(s.path), s.fill.toQColor());
                if (s.stroke)
                    p.strokePath(canvas->viewTransform().map(s.path), QPen(s.stroke->toQColor(), width));
            }
        }
    } frontContour{this, p, contour, std::max(1.0, o.style().strokeWidth * m_zoom)};
    if (o.lens().isActive()) {
        paintLens(p, o);
        return;
    }
    Ramp blur = o.blurRamp();
    Ramp alpha = o.transparency();
    if (const auto it = m_effectPreview.constFind(o.id()); it != m_effectPreview.constEnd()) {
        blur = it->blur.value_or(blur);
        alpha = it->transparency.value_or(alpha);
    }
    // Entwurfsansicht: Effekte nicht berechnen
    // Entwurf und Normal: ohne Unschärfe/Transparenz-Berechnung wie die einfachen klassischen Ansichten
    const bool draft = !m_rendering && (viewMode() == ViewMode::Draft || viewMode() == ViewMode::Normal);
    const bool blurred = blur.isActive() && !draft;
    const bool transparent = alpha.isActive() && !draft;
    const BlendMode blend = draft ? BlendMode::Normal : o.blendMode();
    if (!blurred && !transparent && blend == BlendMode::Normal) {
        paintObjectBody(p, o);
        return;
    }
    if (blend != BlendMode::Normal && !blurred && (!transparent || alpha.type == Ramp::Type::Uniform)
        && !node_cast<GroupObject>(&o) && !node_cast<SuperClipObject>(&o) && !node_cast<BlendObject>(&o)) {
        // SVG: einfache Objekte bleiben Vektoren und bekommen mix-blend-mode
        const double op = p.opacity() * (transparent ? std::clamp(1.0 - alpha.from / 100.0, 0.0, 1.0) : 1.0);
        if (const std::optional<double> mark = svgBlendMark(p, op, blend)) {
            p.save();
            p.setOpacity(*mark);
            paintObjectBody(p, o);
            p.restore();
            return;
        }
    }
    if (!blurred && blend == BlendMode::Normal && alpha.type == Ramp::Type::Uniform) {
        // Gleichmässige Transparenz: einfach mit geringerer Deckkraft malen
        p.save();
        p.setOpacity(p.opacity() * std::clamp(1.0 - alpha.from / 100.0, 0.0, 1.0));
        paintObjectBody(p, o);
        p.restore();
        return;
    }
    // Objekt in ein Zwischenbild malen, weichzeichnen bzw. maskieren, einsetzen. Nur der
    // sichtbare Teil samt dem Rand, aus dem der Weichzeichner noch Farbe holt, wird berechnet.
    const double sigma = blur.maximum() * m_zoom;
    const double reach = 3.0 * sigma;
    const double pad = reach + std::max(1.0, o.style().strokeWidth * m_zoom);
    // Bitmap-Effekte reichen über das Objekt hinaus: ihr Rasterbild bestimmt die Fläche
    const QRectF objectArea = showsBitmapEffects(o) ? liveEffectRaster(o).rect : o.boundingRect();
    QRectF area = viewTransform().mapRect(objectArea).adjusted(-pad, -pad, pad, pad);
    // Verzerrt (gedrehte Extrusion) liegt das Sichtbare anderswo: grosszügig begrenzen
    const QRectF visible = paintArea().adjusted(-reach, -reach, reach, reach);
    area = area.intersected(m_warp > 0 ? visible.adjusted(-visible.width(), -visible.height(), visible.width(), visible.height()) : visible);
    if (area.isEmpty())
        return;
    const QRect target = area.toAlignedRect();
    const qreal deviceDpr = p.device() ? p.device()->devicePixelRatioF() : 1.0;
    // Während ein Effekt-Griff gezogen wird: Vorschau mit einem Viertel der Auflösung
    const bool preview = m_effectPreview.contains(o.id()) && !m_rendering;
    if (!preview && !m_rendering) {
        const auto it = m_effectCache.constFind(o.id());
        if (it != m_effectCache.constEnd() && it->target == target && it->view == viewTransform() && it->dpr == deviceDpr) {
            drawBlended(p, it->image, target.topLeft(), blend, o, Backdrop::Underlay);
            return;
        }
    }
    const qreal dpr = preview ? deviceDpr * 0.25 : deviceDpr;
    QImage image((QSizeF(target.size()) * dpr).toSize().expandedTo(QSize(1, 1)), QImage::Format_ARGB32_Premultiplied);
    image.setDevicePixelRatio(dpr);
    image.fill(Qt::transparent);
    {
        QPainter ip(&image);
        ip.setRenderHints(p.renderHints());
        ip.translate(-target.topLeft());
        paintObjectBody(ip, o);
    }
    // Pixelmitte -> lokale Koordinaten des Objekts, für die Verläufe
    const QTransform toLocal = (o.transform() * viewTransform()).inverted();
    const QRectF bounds = o.localPath().boundingRect();
    const QPointF origin = target.topLeft();
    auto local = [&](double x, double y) { return toLocal.map(origin + QPointF(x, y) / dpr); };
    if (blur.isGradient()) {
        const double scale = m_zoom * dpr;
        rampBlur(image, [&](double x, double y) { return blur.valueAt(local(x, y), bounds) * scale; },
                 blur.minimum() * scale, sigma * dpr);
    } else if (blurred) {
        gaussianBlur(image, sigma * dpr);
    }
    if (transparent)
        applyOpacity(image, [&](double x, double y) { return 1.0 - alpha.valueAt(local(x, y), bounds) / 100.0; });
    if (preview) {
        p.save();
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        drawBlended(p, image, target.topLeft(), blend, o, Backdrop::Underlay);
        p.restore();
        return;
    }
    drawBlended(p, image, target.topLeft(), blend, o, Backdrop::Underlay);
    if (!m_rendering)
        m_effectCache.insert(o.id(), EffectCache{image, target, viewTransform(), deviceDpr});
}

// --- Bitmap-Effekte (Effektstapel) ----------------------------------------------------------

bool Canvas::showsBitmapEffects(const DrawObject& o) const
{
    // Entwurfsansicht rechnet keine Effekte; Drahtmodell kommt gar nicht bis hierher
    return o.hasBitmapEffects() && (m_rendering || viewMode() != ViewMode::Draft);
}

QByteArray Canvas::fxKey(const DrawObject& o) const
{
    // Nur Objekte im Dokument merken sich ihren Schlüssel (Klon-Ansichten sind Wegwerfobjekte)
    const bool inDocument = o.id() != InvalidNodeId && m_editor.document().find(o.id()) == &o;
    if (inDocument)
        if (const auto it = m_fxKeys.constFind(o.id()); it != m_fxKeys.constEnd())
            return *it;
    const QByteArray key = QCryptographicHash::hash(QJsonDocument(serial::toJson(o)).toJson(QJsonDocument::Compact), QCryptographicHash::Md5);
    if (inDocument)
        m_fxKeys.insert(o.id(), key);
    return key;
}

// Hält die Statusleisten-Anzeige «Effekt wird berechnet», solange Live-Effekte im Hintergrund rechnen
class BusyScopeHolder {
public:
    BusyScopeHolder() : scope(QCoreApplication::translate("vek::Canvas", "Effekt wird berechnet …"), busy::Kind::Background) {}
    busy::Scope scope;
};

Canvas::EffectRaster Canvas::rasterizeWithEffects(const DrawObject& o, double pxPerMm, int count, bool silhouette) const
{
    const EffectSource source = effectSource(o, pxPerMm, count, silhouette);
    if (source.image.isNull())
        return {};
    return {fx::applyStack(source.image, source.stack, source.pxPerMm / fx::referencePxPerMm()), source.rect};
}

Canvas::EffectSource Canvas::effectSource(const DrawObject& o, double pxPerMm, int count, bool silhouette) const
{
    const QList<BitmapEffect> stack = count < 0 ? o.bitmapEffects() : o.bitmapEffects().mid(0, count);
    // Rand für Kontur (Gehrung) und für Effekte, die über das Objekt hinaus wirken
    const double strokePad = o.style().stroke && !silhouette ? o.style().strokeWidth * 2.0 : 0.0;
    const double pad = strokePad + fx::margin(stack) / fx::referencePxPerMm();
    QRectF rect = o.boundingRect().adjusted(-pad, -pad, pad, pad);
    if (rect.width() <= 0.0 || rect.height() <= 0.0 || pxPerMm <= 0.0)
        return {};
    // Höchstens ~24 Megapixel; sehr grosse Objekte werden gröber gerastert
    constexpr double kMaxPixels = 24e6;
    double r = pxPerMm;
    if (rect.width() * rect.height() * r * r > kMaxPixels)
        r = std::sqrt(kMaxPixels / (rect.width() * rect.height()));
    const QSize size(std::max(1, int(std::ceil(rect.width() * r))), std::max(1, int(std::ceil(rect.height() * r))));
    rect.setSize(QSizeF(size) / r);
    QImage image(size, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    {
        // Ansicht vorübergehend auf das Bild umstellen (wie renderPage)
        auto* self = const_cast<Canvas*>(this);
        struct Restore {
            Canvas* c;
            double zoom;
            QPointF origin;
            std::optional<QRectF> area;
            bool rendering;
            ~Restore()
            {
                c->m_zoom = zoom;
                c->m_origin = origin;
                c->m_renderArea = area;
                c->m_rendering = rendering;
            }
        } restore{self, m_zoom, m_origin, m_renderArea, m_rendering};
        self->m_zoom = r;
        self->m_origin = -rect.topLeft() * r;
        m_renderArea = QRectF(QPointF(0, 0), QSizeF(size));
        m_rendering = true;
        QPainter ip(&image);
        ip.setRenderHint(QPainter::Antialiasing);
        if (silhouette)
            ip.fillPath(viewTransform().map(o.path()), Qt::black);
        else
            paintObjectSharp(ip, o);
    }
    return {image, rect, r, stack};
}

void Canvas::rememberEffect(quint64 slot, const QByteArray& key, double pxPerMm, const EffectRaster& raster) const
{
    QList<FxCache>& entries = m_fxCache[slot];
    entries.removeIf([&](const FxCache& e) { return e.key == key && e.pxPerMm == pxPerMm; });
    entries.prepend(FxCache{key, pxPerMm, raster});
    // Drei Stände je Objekt reichen für Rückgängig/Wiederholen und einen Zoomschritt; ältere nur, solange sie
    // zusammen höchstens 48 MB brauchen (ein grosses Objekt nah gezoomt hat bis 96 MB)
    qsizetype older = 0;
    for (qsizetype i = 1; i < entries.size(); ++i) {
        older += entries[i].raster.image.sizeInBytes();
        if (i >= 3 || older > 48ll * 1024 * 1024) {
            entries.resize(i);
            break;
        }
    }
}

bool Canvas::containsImage(const DrawObject& o)
{
    if (node_cast<ImageObject>(&o))
        return true;
    if (node_cast<GroupObject>(&o) || node_cast<SuperClipObject>(&o))
        for (int i = 0; i < o.childCount(); ++i)
            if (const auto* c = node_cast<DrawObject>(o.child(i)); c && containsImage(*c))
                return true;
    return false;
}

Canvas::EffectRaster Canvas::liveEffectRaster(const DrawObject& o, bool silhouette) const
{
    // Ausgabe: in deren Auflösung (höchstens 600 dpi). Bildschirm: Zoomstufe auf die nächste
    // Zweierpotenz aufgerundet, höchstens doppelte Referenzauflösung, damit nicht jeder
    // Zoomschritt neu rechnet
    double r = m_zoom;
    if (m_output) {
        r = std::min(m_zoom, 600.0 / 25.4);
    } else {
        const double wanted = std::max(1e-3, m_zoom * (m_rendering ? 1.0 : devicePixelRatioF()));
        r = std::clamp(std::pow(2.0, std::ceil(std::log2(wanted))), 0.25, 2.0 * fx::referencePxPerMm());
    }
    if (m_output)
        return rasterizeWithEffects(o, r, -1, silhouette);
    const quint64 slot = (quint64(o.id()) << 1) | (silhouette ? 1u : 0u);
    const QByteArray key = fxKey(o);
    const QList<FxCache> entries = m_fxCache.value(slot);
    for (const FxCache& e : entries)
        if (e.key == key && e.pxPerMm == r)
            return e.raster;
    // Seiten rendern (Export, Vorschaubilder) braucht das fertige Bild sofort
    if (m_rendering || o.id() == InvalidNodeId) {
        const EffectRaster raster = rasterizeWithEffects(o, r, -1, silhouette);
        if (o.id() != InvalidNodeId)
            rememberEffect(slot, key, r, raster);
        return raster;
    }
    // Bildschirm: im Hintergrund rechnen, das Fenster bleibt bedienbar
    const EffectSource source = effectSource(o, r, -1, silhouette);
    if (source.image.isNull())
        return {};
    const QByteArray job = QByteArray::number(slot) + '/' + key + '/' + QByteArray::number(r);
    if (!m_fxPending.contains(job)) {
        m_fxPending.insert(job);
        if (!m_fxBusy)
            m_fxBusy = std::make_shared<BusyScopeHolder>();
        QPointer<Canvas> self(const_cast<Canvas*>(this));
        const int epoch = m_fxEpoch;
        // eine neuere Bestellung für dasselbe Objekt überholt diese (Regler im Andockfenster, schnelles Rückgängig)
        auto obsolete = std::make_shared<std::atomic<bool>>(false);
        if (const auto previous = m_fxLatest.value(slot))
            previous->store(true);
        m_fxLatest.insert(slot, obsolete);
        QThreadPool::globalInstance()->start([self, source, slot, key, r, job, epoch, obsolete] {
            EffectRaster raster;
            if (!obsolete->load())
                raster = {fx::applyStack(source.image, source.stack, source.pxPerMm / fx::referencePxPerMm()), source.rect};
            QMetaObject::invokeMethod(
                qApp,
                [self, raster, slot, key, r, job, epoch] {
                    if (!self || epoch != self->m_fxEpoch)
                        return;
                    self->m_fxPending.remove(job);
                    if (!raster.image.isNull())
                        self->rememberEffect(slot, key, r, raster);
                    if (self->m_fxPending.isEmpty())
                        self->m_fxBusy.reset();
                    self->update();
                },
                Qt::QueuedConnection);
        });
    }
    // Bis das Ergebnis da ist: derselbe Inhalt in anderer Zoomstufe ...
    for (const FxCache& e : entries)
        if (e.key == key)
            return {e.raster.image, e.raster.rect};
    // ... oder nur verschoben: der letzte Stand am neuen Ort ...
    if (!entries.isEmpty()) {
        const FxCache& last = entries.first();
        if (last.pxPerMm == r && std::abs(last.raster.rect.width() - source.rect.width()) < 1e-6
            && std::abs(last.raster.rect.height() - source.rect.height()) < 1e-6)
            return {last.raster.image, source.rect};
    }
    // ... sonst das Objekt ohne Effekt
    return {source.image, source.rect};
}

void Canvas::paintObjectBody(QPainter& p, const DrawObject& o) const
{
    if (!showsBitmapEffects(o)) {
        paintObjectSharp(p, o);
        return;
    }
    const EffectRaster raster = liveEffectRaster(o);
    if (raster.image.isNull())
        return;
    p.save();
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.drawImage(viewTransform().mapRect(raster.rect), raster.image);
    p.restore();
}

namespace {

// Fläche (Kontur innen/aussen): Grundformen und Text immer, Kurven nur mit geschlossenem Teilpfad
bool isArea(const DrawObject& o)
{
    if (const auto* c = node_cast<CurveObject>(&o))
        return std::any_of(c->subPaths().begin(), c->subPaths().end(), [](const SubPath& s) { return s.closed; });
    return true;
}

} // namespace

void Canvas::strokeStyled(QPainter& p, const QPainterPath& screenPath, const Style& s, double zoom, bool closed,
                          const QPainterPath& arrowsPage, const QTransform& view)
{
    if (!s.stroke)
        return;
    const QColor color = s.stroke->toQColor();
    const bool sided = closed && s.position != Style::Position::Center;
    // Innen/aussen: doppelt so breit, die andere Hälfte wird weggeschnitten
    const double width = std::max(1.0, s.strokeWidth * zoom * (sided ? 2.0 : 1.0));
    QPen pen(color, width);
    pen.setJoinStyle(s.join == Style::Join::Round ? Qt::RoundJoin : s.join == Style::Join::Bevel ? Qt::BevelJoin : Qt::MiterJoin);
    pen.setCapStyle(s.cap == Style::Cap::Round ? Qt::RoundCap : s.cap == Style::Cap::Square ? Qt::SquareCap : Qt::FlatCap);
    const QList<double> dashes = outline::dashPattern(s.dash);
    if (!dashes.isEmpty())
        pen.setDashPattern(dashes);
    p.save();
    if (sided) {
        if (s.position == Style::Position::Inside) {
            p.setClipPath(screenPath, Qt::IntersectClip);
        } else {
            // Aussen: alles ausser der Fläche (gerade/ungerade über ein grosses Rechteck)
            QPainterPath outside;
            outside.addRect(screenPath.boundingRect().adjusted(-width * 4, -width * 4, width * 4, width * 4));
            outside.addPath(screenPath);
            outside.setFillRule(Qt::OddEvenFill);
            p.setClipPath(outside, Qt::IntersectClip);
        }
    }
    QPainterPath line = screenPath;
    if (!arrowsPage.isEmpty() && (s.startArrow > 0 || s.endArrow > 0)) {
        const outline::Stroke st = outline::withArrows(arrowsPage, s);
        line = view.map(st.line);
        p.fillPath(view.map(st.heads), color);
    }
    if (s.widthProfile.size() >= 2) {
        // Variable Konturbreite: Fläche entlang der Linie
        p.setRenderHint(QPainter::Antialiasing, true);
        p.fillPath(outline::variableStroke(line, s.widthProfile, width, s.cap == Style::Cap::Round), color);
    } else if (s.nibStretch < 99.999) {
        // Kalligrafische Spitze: rund in einem gestauchten, gedrehten Raum strichen
        QTransform nib;
        nib.rotate(-s.nibAngle);
        nib.scale(1.0, std::max(0.01, s.nibStretch / 100.0));
        QPainterPathStroker st(pen);
        st.setWidth(width);
        st.setCapStyle(pen.capStyle());
        st.setJoinStyle(Qt::RoundJoin);
        if (!dashes.isEmpty())
            st.setDashPattern(dashes);
        const QTransform toNib = nib.inverted();
        p.setRenderHint(QPainter::Antialiasing, true);
        QPainterPath shape = nib.map(st.createStroke(toNib.map(line)));
        shape.setFillRule(Qt::WindingFill);
        p.fillPath(shape, color);
    } else {
        p.strokePath(line, pen);
    }
    p.restore();
}

void Canvas::strokeOnly(QPainter& p, const DrawObject& o) const
{
    strokeStyled(p, viewTransform().map(o.path()), o.style(), m_zoom, isArea(o));
}

void Canvas::paintBelow(QPainter& p, const DrawObject& stop) const
{
    // Oberstes Objekt im Ebenenbaum, das stop enthält
    const Node* top = &stop;
    while (top->parent() && !node_cast<Layer>(top->parent()))
        top = top->parent();
    const Node* pageNode = top->parent() ? top->parent()->parent() : nullptr;
    auto paintUntil = [&](const Page& page) {
        for (int l = 0; l < page.childCount(); ++l) {
            auto* layer = node_cast<Layer>(page.child(l));
            if (!layer || !layer->visible() || (m_output && !layer->printable()))
                continue;
            for (int i = 0; i < layer->childCount(); ++i) {
                if (layer->child(i) == top)
                    return true;
                if (auto* d = node_cast<DrawObject>(layer->child(i)); d && !m_hidden.contains(d->id()))
                    paintObject(p, *d);
            }
        }
        return false;
    };
    if (pageNode != &m_editor.document().masterPage() && paintUntil(m_editor.document().masterPage()))
        return;
    if (const auto* page = node_cast<Page>(pageNode))
        paintUntil(*page);
}

void Canvas::paintLens(QPainter& p, const DrawObject& o) const
{
    const QPainterPath screenPath = viewTransform().map(o.path());
    const Lens& lens = o.lens();
    const QRectF lensRect = screenPath.boundingRect();
    // Fischauge holt Bildpunkte aus der ganzen Linse: dann die ganze Linse rechnen (begrenzt)
    QRectF area = lens.type == Lens::Type::FishEye ? lensRect.intersected(paintArea().adjusted(-2000, -2000, 2000, 2000))
                                                    : lensRect.intersected(paintArea());
    if (!area.isEmpty()) {
        const qreal dpr = p.device() ? p.device()->devicePixelRatioF() : 1.0;
        const QRect target = area.toAlignedRect();
        QImage below(target.size() * dpr, QImage::Format_ARGB32_Premultiplied);
        below.setDevicePixelRatio(dpr);
        // Mitte der Linse und Blickpunkt (Bildschirm)
        const QPointF center = lensRect.center();
        const QPointF view = lens.viewpoint ? center + lens.viewOffset * m_zoom : center;
        {
            QPainter q(&below);
            q.setRenderHint(QPainter::Antialiasing);
            q.translate(-target.topLeft());
            // Seitenhintergrund wie beim normalen Zeichnen
            const QRectF pageRect = viewTransform().mapRect(QRectF(QPointF(0, 0), m_editor.currentPage().size()));
            q.fillRect(QRectF(target), QColor(0, 0, 0, 0));
            paintBackground(q, pageRect);
            // Blickpunkt in die Mitte holen, beim Vergrössern um die Mitte skalieren
            const double f = lens.type == Lens::Type::Magnify ? std::max(1.0, lens.amount / 10.0) : 1.0;
            q.translate(center);
            q.scale(f, f);
            q.translate(-view);
            if (lens.type == Lens::Type::Wireframe)
                m_wireLens = std::pair{lens.color.toQColor(), lens.color2.toQColor()};
            paintBelow(q, o);
            m_wireLens.reset();
        }
        if (lens.type == Lens::Type::FishEye) {
            // Jeder Bildpunkt holt seine Farbe von der Stelle, die das Fischauge dorthin wölbt
            const QImage src = below;
            const QPointF origin = target.topLeft();
            const QSizeF radius(lensRect.width() / 2.0, lensRect.height() / 2.0);
            for (int y = 0; y < below.height(); ++y) {
                auto* line = reinterpret_cast<QRgb*>(below.scanLine(y));
                for (int x = 0; x < below.width(); ++x) {
                    const QPointF d = origin + QPointF(x + 0.5, y + 0.5) / dpr;
                    const QPointF s = (lens.fishEye(d, center, radius, false) - origin) * dpr;
                    const int sx = std::clamp(int(s.x()), 0, src.width() - 1), sy = std::clamp(int(s.y()), 0, src.height() - 1);
                    line[x] = reinterpret_cast<const QRgb*>(src.constScanLine(sy))[sx];
                }
            }
        } else if (lens.type == Lens::Type::BitmapEffect) {
            // Bitmap-Effekt: Filter auf das, was unter der Linse liegt
            below = lens.applyBitmapEffect(below, m_zoom * dpr);
        } else if (lens.changesColor()) {
            for (int y = 0; y < below.height(); ++y) {
                auto* line = reinterpret_cast<QRgb*>(below.scanLine(y));
                for (int x = 0; x < below.width(); ++x) {
                    const QRgb px = line[x];
                    const int a = qAlpha(px);
                    int r = qRed(px), g = qGreen(px), b = qBlue(px);
                    lens.filter(r, g, b, a);
                    line[x] = qRgba(r, g, b, a);
                }
            }
        }
        p.save();
        p.setClipPath(screenPath, Qt::IntersectClip);
        p.drawImage(QPointF(target.topLeft()), below);
        p.restore();
    }
    strokeOnly(p, o);
}

QRectF Canvas::shadowBounds(const DrawObject& o)
{
    const auto* image = node_cast<ImageObject>(&o);
    if (!image || image->size().isEmpty())
        return o.boundingRect();
    // kleine Fassung genügt: deckende Pixel (Alpha > 10 %) suchen
    const QImage small = image->displayImage(QSize(256, 256));
    if (small.isNull() || !small.hasAlphaChannel())
        return o.boundingRect();
    const QImage a = small.convertToFormat(QImage::Format_ARGB32);
    int left = a.width(), top = a.height(), right = -1, bottom = -1;
    for (int y = 0; y < a.height(); ++y) {
        const auto* line = reinterpret_cast<const QRgb*>(a.constScanLine(y));
        for (int x = 0; x < a.width(); ++x)
            if (qAlpha(line[x]) > 25) {
                left = std::min(left, x);
                right = std::max(right, x);
                top = std::min(top, y);
                bottom = std::max(bottom, y);
            }
    }
    if (right < 0)
        return o.boundingRect();
    const double sx = image->size().width() / a.width(), sy = image->size().height() / a.height();
    QRectF local(left * sx, top * sy, (right + 1 - left) * sx, (bottom + 1 - top) * sy);
    // nur, was der Rahmen zeigt
    local = local.intersected(CurveObject::toPainterPath(image->frame()).boundingRect());
    if (local.isEmpty())
        return o.boundingRect();
    return o.transform().mapRect(local);
}

QTransform Canvas::shadowTransform(const QRectF& b, const DropShadow& s)
{
    if (!s.perspective)
        return QTransform::fromTranslate(s.offset.x(), s.offset.y());
    // Perspektivisch: an der Unter- (bzw. Ober-)kante gespiegelt, gestreckt und geneigt
    const double baseY = s.fromTop ? b.top() : b.bottom();
    const double k = std::clamp(s.stretch, 1.0, 400.0) / 100.0;
    const double shear = std::tan(qDegreesToRadians(std::clamp(s.angle, -85.0, 85.0)));
    // y relativ zur Kante: Höhe h -> Länge k*h nach hinten (nach oben bei Unterkante)
    QTransform t = QTransform::fromTranslate(-b.center().x(), -baseY);
    t *= QTransform(1, 0, shear * k * (s.fromTop ? -1 : 1), k, 0, 0);
    t *= QTransform::fromTranslate(b.center().x(), baseY);
    return t;
}

QList<Canvas::ContourStep> Canvas::contourSteps(const DrawObject& o, const ContourEffect& c)
{
    QList<ContourStep> steps;
    QPainterPath base = o.path();
    base.setFillRule(Qt::WindingFill);
    const Color startFill = o.style().fill.representativeColor().value_or(Color(255, 255, 255));
    auto mix = [](const Color& a, const Color& b, double t) {
        auto ch = [t](int x, int y) { return std::uint8_t(std::lround(x + (y - x) * t)); };
        return Color(ch(a.r, b.r), ch(a.g, b.g), ch(a.b, b.b), ch(a.a, b.a));
    };
    const int n = std::clamp(c.steps, 1, 200);
    auto grown = [&base](double d) {
        QPainterPathStroker st;
        st.setWidth(2.0 * d);
        st.setJoinStyle(Qt::RoundJoin);
        // Zackige Umrisse (vektorisierte Bilder) hinterlassen beim Vereinigen feine Schlitze und
        // Löcher, die ein echter Abstand d nie hat: alles schmaler als d/4 schliessen
        return pathops::withoutHoles(base.united(st.createStroke(base)).simplified(), d / 4.0);
    };
    auto shrunk = [&base](double d) {
        QPainterPathStroker st;
        st.setWidth(2.0 * d);
        st.setJoinStyle(Qt::RoundJoin);
        return base.subtracted(st.createStroke(base)).simplified();
    };
    if (c.direction == ContourEffect::Direction::Outside) {
        // Aussen: grösste Stufe hinten, in der Endfarbe
        for (int k = n; k >= 1; --k) {
            const double t = double(k) / n;
            steps << ContourStep{grown(c.offset * k), mix(startFill, c.endFill, t),
                                 o.style().stroke ? std::optional<Color>(mix(*o.style().stroke, c.endStroke, t)) : std::nullopt, false};
        }
    } else {
        // Innen bzw. zur Mitte: bis die Form verschwindet (Mitte) oder n Stufen
        const QRectF b = base.boundingRect();
        const int count = c.direction == ContourEffect::Direction::Center
                              ? std::max(1, int(std::min(b.width(), b.height()) / 2.0 / std::max(0.01, c.offset)))
                              : n;
        for (int k = 1; k <= count; ++k) {
            const QPainterPath p = shrunk(c.offset * k);
            if (p.isEmpty())
                break;
            const double t = double(k) / count;
            steps << ContourStep{p, mix(startFill, c.endFill, t),
                                 o.style().stroke ? std::optional<Color>(mix(*o.style().stroke, c.endStroke, t)) : std::nullopt, true};
        }
    }
    return steps;
}

QPainterPath Canvas::objectArea(const DrawObject& o, bool withOutline)
{
    QPainterPath shape;
    if (const auto* text = node_cast<TextObject>(&o)) {
        for (const TextObject::Piece& piece : text->shownPieces())
            shape.addPath(o.transform().map(piece.path));
    } else {
        shape = o.path();
    }
    shape.setFillRule(Qt::WindingFill);
    const Style& st = o.style();
    if (withOutline && st.stroke && st.strokeWidth > 0) {
        QPainterPathStroker stroker;
        stroker.setWidth(st.strokeWidth);
        stroker.setJoinStyle(st.join == Style::Join::Round ? Qt::RoundJoin : st.join == Style::Join::Bevel ? Qt::BevelJoin : Qt::MiterJoin);
        stroker.setCapStyle(Qt::FlatCap);
        QPainterPath stroke = stroker.createStroke(shape);
        stroke.setFillRule(Qt::WindingFill);
        // Ungefüllte offene Linien: nur die Kontur zählt
        shape = (st.fill.isNone() ? stroke : shape.united(stroke)).simplified();
    }
    return shape;
}

QPainterPath Canvas::blockShadowShape(const DrawObject& o, const BlockShadow& s)
{
    struct Entry {
        QPainterPath area;
        BlockShadow settings;
        QPainterPath result;
    };
    // Kleiner Zwischenspeicher je Objekt (Zeiger + Kennung); geprüft wird am Inhalt
    static QHash<quintptr, Entry> cache;
    const QPainterPath area = objectArea(o, s.useOutline);
    const quintptr key = quintptr(&o) ^ (quintptr(o.id()) << 1);
    auto it = cache.find(key);
    if (it != cache.end() && it->settings == s && it->area == area)
        return it->result;
    if (cache.size() > 256)
        cache.clear();
    QPainterPath result = blockShadowPath(area, s);
    cache.insert(key, Entry{area, s, result});
    return result;
}

QList<std::pair<QPolygonF, QColor>> Canvas::extrusionFaces(const DrawObject& o, const Extrusion& e)
{
    QList<std::pair<QPolygonF, QColor>> faces;
    if (e.isRotated()) {
        for (const ExtrusionFace& f : extrusionModel(o, e))
            if (!f.front)
                faces << std::pair{f.polygon, f.color};
        return faces;
    }
    const QPointF center = o.boundingRect().center();
    const QPointF vp = center + e.vanish;
    const double f = std::clamp(e.depth, 0.0, 99.0) / 100.0;
    auto back = [&](const QPointF& p) { return e.parallel ? p + e.vanish * f : p + (vp - p) * f; };
    // Licht von oben links: Seitenflächen nach Richtung ihrer Kante heller/dunkler
    const QColor base = e.color.toQColor();
    for (const QPolygonF& poly : o.path().toSubpathPolygons()) {
        QPolygonF backFace;
        for (const QPointF& p : poly)
            backFace << back(p);
        faces << std::pair{backFace, base.darker(150)};
        QList<std::pair<double, std::pair<QPolygonF, QColor>>> sides;
        for (int i = 0; i + 1 < poly.size(); ++i) {
            const QPointF a = poly[i], b = poly[i + 1];
            if (QLineF(a, b).length() < 1e-9)
                continue;
            const QPolygonF quad({a, b, back(b), back(a)});
            QColor c = base;
            if (e.shade) {
                const QPointF edge = b - a;
                const double nx = edge.y(), ny = -edge.x(); // Aussennormale (Uhrzeigersinn egal: Betrag)
                const double len = std::hypot(nx, ny);
                const double light = (-nx * 0.7071 - ny * 0.7071) / std::max(1e-9, len);
                c = light > 0 ? base.lighter(100 + int(light * 40)) : base.darker(100 + int(-light * 50));
            }
            // Weiter vom Fluchtpunkt entfernte Flächen liegen vorn
            const QPointF mid = (a + b) / 2.0;
            sides << std::pair{-QLineF(mid, vp).length(), std::pair{quad, c}};
        }
        std::sort(sides.begin(), sides.end(), [](const auto& x, const auto& y) { return x.first < y.first; });
        for (const auto& s : sides)
            faces << s.second;
    }
    return faces;
}

QList<Canvas::ExtrusionFace> Canvas::extrusionModel(const DrawObject& o, const Extrusion& e)
{
    QList<ExtrusionFace> out;
    if (!e.isRotated()) {
        for (const auto& [poly, color] : extrusionFaces(o, e))
            out << ExtrusionFace{poly, color, false};
        return out;
    }
    // Gedreht: Flächen im Raum, nach Tiefe sortiert (Maleralgorithmus); was näher liegt als die
    // Vorderfläche, kommt über das Objekt
    const QPointF center = o.boundingRect().center();
    double r[3][3];
    e.rotation(r);
    auto rotate = [&r](double x, double y, double z) {
        return std::array<double, 3>{r[0][0] * x + r[0][1] * y + r[0][2] * z, r[1][0] * x + r[1][1] * y + r[1][2] * z,
                                     r[2][0] * x + r[2][1] * y + r[2][2] * z};
    };
    const QColor base = e.color.toQColor();
    const std::array<double, 3> depthAxis = rotate(0, 0, 1);
    const double toLight = 1.0 / std::sqrt(3.0); // Licht von oben links vorn
    QList<std::pair<double, ExtrusionFace>> faces;
    double frontDepth = 0.0;
    int frontCount = 0;
    for (const QPolygonF& poly : o.path().toSubpathPolygons()) {
        if (poly.size() < 2)
            continue;
        QPolygonF backFace;
        double backDepth = 0.0;
        QList<double> zFront, zBack;
        QPolygonF front;
        for (const QPointF& p : poly) {
            double z0 = 0.0, z1 = 0.0;
            front << e.project(center, p, 0.0, &z0);
            backFace << e.project(center, p, 1.0, &z1);
            zFront << z0;
            zBack << z1;
            backDepth += z1;
            frontDepth += z0;
            ++frontCount;
        }
        faces << std::pair{backDepth / poly.size(), ExtrusionFace{backFace, base.darker(150), false}};
        const QPointF centroid = poly.boundingRect().center();
        for (int i = 0; i + 1 < poly.size(); ++i) {
            const QPointF a = poly[i], b = poly[i + 1];
            if (QLineF(a, b).length() < 1e-9)
                continue;
            const QPolygonF quad({front[i], front[i + 1], backFace[i + 1], backFace[i]});
            QColor c = base;
            if (e.shade) {
                // Aussennormale im Raum: Kante x Tiefenachse, von der Mitte weg
                const std::array<double, 3> edge = rotate(b.x() - a.x(), b.y() - a.y(), 0);
                std::array<double, 3> n{edge[1] * depthAxis[2] - edge[2] * depthAxis[1], edge[2] * depthAxis[0] - edge[0] * depthAxis[2],
                                        edge[0] * depthAxis[1] - edge[1] * depthAxis[0]};
                const QPointF mid = (a + b) / 2.0 - centroid;
                const std::array<double, 3> m = rotate(mid.x(), mid.y(), 0);
                if (n[0] * m[0] + n[1] * m[1] + n[2] * m[2] < 0)
                    n = {-n[0], -n[1], -n[2]};
                const double len = std::max(1e-12, std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]));
                const double light = -(n[0] + n[1] + n[2]) * toLight / len;
                c = light > 0 ? base.lighter(100 + int(light * 40)) : base.darker(100 + int(-light * 50));
            }
            const double depth = (zFront[i] + zFront[i + 1] + zBack[i] + zBack[i + 1]) / 4.0;
            faces << std::pair{depth, ExtrusionFace{quad, c, false}};
        }
    }
    frontDepth /= std::max(1, frontCount);
    std::stable_sort(faces.begin(), faces.end(), [](const auto& x, const auto& y) { return x.first > y.first; });
    for (auto& [depth, face] : faces) {
        face.front = depth < frontDepth;
        out << face;
    }
    return out;
}

void Canvas::paintShadow(QPainter& p, const DrawObject& o, const DropShadow& s) const
{
    if (s.inner) {
        paintInnerShadow(p, o, s);
        return;
    }
    // Silhouette (Fläche samt Kontur) in Seitenkoordinaten
    QPainterPath shape = o.path();
    if (const auto* text = node_cast<TextObject>(&o)) {
        shape = QPainterPath();
        for (const TextObject::Piece& piece : text->shownPieces())
            shape.addPath(o.transform().map(piece.path));
    }
    if (o.style().stroke && o.style().strokeWidth > 0) {
        QPainterPathStroker st;
        st.setWidth(o.style().strokeWidth);
        st.setJoinStyle(Qt::MiterJoin);
        shape = shape.united(st.createStroke(shape));
    }
    shape.setFillRule(Qt::WindingFill);
    const QRectF bounds = shadowBounds(o);
    const QTransform toShadow = shadowTransform(bounds, s);
    const QPainterPath screen = (toShadow * viewTransform()).map(shape);
    const double sigma = std::max(0.0, s.feather * m_zoom / 2.0);
    const double pad = 3.0 * sigma + 2.0;
    QRectF area = screen.boundingRect().adjusted(-pad, -pad, pad, pad).intersected(paintArea().adjusted(-pad, -pad, pad, pad));
    if (area.isEmpty())
        return;
    const QRect target = area.toAlignedRect();
    QImage mask(target.size(), QImage::Format_ARGB32_Premultiplied);
    mask.fill(Qt::transparent);
    {
        QPainter q(&mask);
        q.setRenderHint(QPainter::Antialiasing);
        q.translate(-target.topLeft());
        QColor c = s.color.toQColor();
        // Freigestellte Bilder werfen den Schatten ihrer Deckkraft, nicht ihres Rahmens (Video 55)
        QImage pixels;
        const auto* image = node_cast<ImageObject>(&o);
        const QTransform localToScreen = o.transform() * toShadow * viewTransform();
        if (image && image->size().width() > 0 && image->size().height() > 0) {
            const QSizeF shown = localToScreen.mapRect(QRectF(QPointF(0, 0), image->size())).size();
            pixels = image->displayImage(QSize(std::max(1, int(std::ceil(shown.width()))), std::max(1, int(std::ceil(shown.height())))));
        }
        if (!pixels.isNull() && pixels.hasAlphaChannel()) {
            q.save();
            q.setClipPath(screen, Qt::IntersectClip); // zugeschnittener Rahmen samt Kontur
            q.setTransform(localToScreen, true);
            q.setRenderHint(QPainter::SmoothPixmapTransform);
            q.drawImage(QRectF(QPointF(0, 0), image->size()), pixels);
            q.restore();
            if (o.style().stroke && o.style().strokeWidth > 0) {
                // die Kontur liegt auf dem Rahmen und wirft ihren Schatten mit
                QPainterPathStroker st;
                st.setWidth(o.style().strokeWidth);
                st.setJoinStyle(Qt::MiterJoin);
                q.fillPath((toShadow * viewTransform()).map(st.createStroke(o.path())), Qt::black);
            }
            q.setCompositionMode(QPainter::CompositionMode_SourceIn);
            q.fillRect(QRectF(target), c);
            q.setCompositionMode(QPainter::CompositionMode_SourceOver);
        } else {
            q.fillPath(screen, c);
        }
        if (s.perspective && s.fade > 0) {
            // Ausblenden: zum fernen Ende hin durchsichtig (Ziel-Ausschnitt)
            const QRectF b = bounds;
            const QPointF nearPt = (toShadow * viewTransform()).map(QPointF(b.center().x(), s.fromTop ? b.top() : b.bottom()));
            const QPointF farPt = (toShadow * viewTransform()).map(QPointF(b.center().x(), s.fromTop ? b.bottom() : b.top()));
            QLinearGradient g(nearPt, farPt);
            g.setColorAt(0, QColor(0, 0, 0, 255));
            g.setColorAt(1, QColor(0, 0, 0, int(255 * (1.0 - std::clamp(s.fade, 0.0, 100.0) / 100.0))));
            q.setCompositionMode(QPainter::CompositionMode_DestinationIn);
            q.fillRect(QRectF(target), g);
        }
    }
    if (sigma > 0.3)
        gaussianBlur(mask, sigma);
    p.save();
    p.setOpacity(p.opacity() * std::clamp(s.opacity / 100.0, 0.0, 1.0));
    drawBlended(p, mask, target.topLeft(), s.blend, o, Backdrop::Below);
    p.restore();
}

void Canvas::paintInnerShadow(QPainter& p, const DrawObject& o, const DropShadow& s) const
{
    // Fläche des Objekts (ohne Kontur) in Seitenkoordinaten
    QPainterPath shape = o.path();
    if (const auto* text = node_cast<TextObject>(&o)) {
        shape = QPainterPath();
        for (const TextObject::Piece& piece : text->shownPieces())
            shape.addPath(o.transform().map(piece.path));
    }
    shape.setFillRule(Qt::WindingFill);
    const QPainterPath screen = viewTransform().map(shape);
    const double sigma = std::max(0.0, s.feather * m_zoom / 2.0);
    const QPointF shift = s.offset * m_zoom;
    QRectF area = screen.boundingRect().adjusted(-1, -1, 1, 1);
    if (m_warp == 0)
        area = area.intersected(paintArea());
    if (area.isEmpty())
        return;
    // Ringsum so viel Rand, dass der Weichzeichner und der Versatz Farbe von aussen holen
    const double pad = 3.0 * sigma + std::abs(shift.x()) + std::abs(shift.y()) + 2.0;
    const QRect target = area.adjusted(-pad, -pad, pad, pad).toAlignedRect();
    QImage mask(target.size().expandedTo(QSize(1, 1)), QImage::Format_ARGB32_Premultiplied);
    mask.fill(s.color.toQColor());
    {
        // Ausserhalb der versetzten Form liegt Schatten
        QPainter q(&mask);
        q.setRenderHint(QPainter::Antialiasing);
        q.translate(-target.topLeft());
        q.setCompositionMode(QPainter::CompositionMode_Clear);
        q.fillPath(screen.translated(shift), Qt::black);
    }
    if (sigma > 0.3)
        gaussianBlur(mask, sigma);
    {
        // Auf die Form beschneiden: ausserhalb löschen
        QPainter q(&mask);
        q.setRenderHint(QPainter::Antialiasing);
        q.translate(-target.topLeft());
        q.setCompositionMode(QPainter::CompositionMode_Clear);
        QPainterPath outside;
        outside.addRect(QRectF(target).adjusted(-2, -2, 2, 2));
        outside.addPath(screen);
        outside.setFillRule(Qt::OddEvenFill);
        q.fillPath(outside, Qt::black);
    }
    p.save();
    p.setOpacity(p.opacity() * std::clamp(s.opacity / 100.0, 0.0, 1.0));
    drawBlended(p, mask, target.topLeft(), s.blend, o, Backdrop::Whole);
    p.restore();
}

void Canvas::paintUnderlay(QPainter& p, const DrawObject& o) const
{
    if (o.shadow().active && !o.shadow().inner && viewMode() != ViewMode::Draft)
        paintShadow(p, o, o.shadow());
    // Blockschatten: eine Vektorfläche hinter dem Objekt (bleibt im PDF/SVG ein Pfad)
    if (o.blockShadow().active) {
        const QPainterPath shape = blockShadowShape(o, o.blockShadow());
        if (!shape.isEmpty()) {
            p.save();
            p.setRenderHint(QPainter::Antialiasing);
            p.setPen(Qt::NoPen);
            p.setBrush(o.blockShadow().color.toQColor());
            p.drawPath(viewTransform().map(shape));
            p.restore();
        }
    }
    // Extrusion und Kontur: hinten liegende Teile vor dem Objekt zeichnen
    if (o.extrusion().active) {
        p.save();
        p.setRenderHint(QPainter::Antialiasing);
        for (const ExtrusionFace& f : extrusionModel(o, o.extrusion())) {
            if (f.front)
                continue;
            p.setPen(QPen(f.color.darker(130), 0));
            p.setBrush(f.color);
            p.drawPolygon(viewTransform().map(f.polygon));
        }
        p.restore();
    }
    if (o.contour().active) {
        const QList<ContourStep> contour = contourSteps(o, o.contour());
        p.save();
        if (o.extrusion().active && o.extrusion().isRotated())
            p.setTransform(viewTransform().inverted() * o.extrusion().faceTransform(o.boundingRect().center()) * viewTransform(), true);
        for (const ContourStep& s : contour) {
            if (s.front)
                continue;
            p.fillPath(viewTransform().map(s.path), s.fill.toQColor());
            if (s.stroke)
                p.strokePath(viewTransform().map(s.path), QPen(s.stroke->toQColor(), std::max(1.0, o.style().strokeWidth * m_zoom)));
        }
        p.restore();
    }
}

void Canvas::drawBlended(QPainter& p, const QImage& layer, const QPointF& topLeft, BlendMode mode, const DrawObject& o,
                         Backdrop backdrop) const
{
    // Immer in die geräteunabhängige Grösse: bei einem Bild mit Pixelverhältnis unter 1 (gröbere Vorschau beim
    // Ziehen eines Griffs) malt drawImage(Punkt, Bild) sonst Pixel für Pixel, das Objekt schrumpft in die Ecke
    const QRectF dest(topLeft, layer.deviceIndependentSize());
    if (mode == BlendMode::Normal || layer.isNull()) {
        p.drawImage(dest, layer);
        return;
    }
    if (const std::optional<double> mark = svgBlendMark(p, p.opacity(), mode)) {
        p.save();
        p.setOpacity(*mark);
        p.drawImage(dest, layer);
        p.restore();
        return;
    }
    QPaintEngine* engine = p.paintEngine();
    if (engine && engine->type() == QPaintEngine::Raster) {
        if (const std::optional<QPainter::CompositionMode> qt = blending::painterMode(mode)) {
            p.save();
            p.setCompositionMode(*qt);
            p.drawImage(dest, layer);
            p.restore();
            return;
        }
        // Untergrund aus dem Gerät lesen und in Gerätepixeln mischen
        QPaintDevice* dev = engine->paintDevice();
        auto* image = dev && dev->devType() == QInternal::Image ? static_cast<QImage*>(dev) : nullptr;
        auto* pixmap = dev && dev->devType() == QInternal::Pixmap ? static_cast<QPixmap*>(dev) : nullptr;
        if (image || pixmap) {
            const QTransform dt = p.deviceTransform();
            const QRect bounds(QPoint(0, 0), image ? image->size() : pixmap->size());
            const QRect r = dt.mapRect(QRectF(topLeft, layer.deviceIndependentSize())).toAlignedRect() & bounds;
            if (r.isEmpty())
                return;
            const QImage back = image ? image->copy(r) : pixmap->copy(r).toImage();
            QImage src(r.size(), QImage::Format_ARGB32_Premultiplied);
            src.fill(Qt::transparent);
            {
                QPainter q(&src);
                q.setRenderHint(QPainter::SmoothPixmapTransform);
                q.setTransform(dt * QTransform::fromTranslate(-r.x(), -r.y()));
                q.drawImage(dest, layer);
            }
            const QImage mixed = blending::layer(mode, src, back);
            p.save();
            p.resetTransform();
            p.drawImage(r.topLeft(), mixed);
            p.restore();
            return;
        }
    }
    // PDF, SVG, Drucker: Untergrund neu zeichnen, Ergebnis als Bild. Bei verzerrtem Maler
    // (gedrehte Extrusion) passt der Untergrund nicht: dann ohne Mischmodus.
    if (m_warp > 0) {
        p.drawImage(dest, layer);
        return;
    }
    // Rechenaufwand begrenzen (PDF mit 1200 dpi): höchstens 4 Mio. Bildpunkte
    QImage source = layer;
    const double pixels = double(layer.width()) * layer.height();
    if (pixels > 4e6) {
        const double k = std::sqrt(4e6 / pixels);
        source = layer.scaled(std::max(1, int(layer.width() * k)), std::max(1, int(layer.height() * k)), Qt::IgnoreAspectRatio,
                              Qt::SmoothTransformation);
        source.setDevicePixelRatio(layer.devicePixelRatio() * source.width() / std::max(1, layer.width()));
    }
    QImage back(source.size(), QImage::Format_ARGB32_Premultiplied);
    back.setDevicePixelRatio(source.devicePixelRatio());
    back.fill(Qt::transparent);
    {
        QPainter q(&back);
        q.setRenderHint(QPainter::Antialiasing);
        q.translate(-topLeft);
        paintBackdrop(q, o, backdrop);
    }
    p.drawImage(dest, blending::layer(mode, source, back));
}

void Canvas::beginSvgBlendModes() const
{
    m_svgBlend = QList<SvgBlendMark>();
}

std::optional<double> Canvas::svgBlendMark(const QPainter& p, double opacity, BlendMode mode) const
{
    const QString css = blending::cssName(mode);
    if (!m_svgBlend || css.isEmpty() || !p.paintEngine() || p.paintEngine()->type() != QPaintEngine::SVG || m_svgBlend->size() >= 900)
        return std::nullopt;
    // Sechs gültige Stellen schreibt QSvgGenerator; 0,531001 … kommt als echte Deckkraft nicht vor
    const double mark = 0.531 + 1e-6 * double(m_svgBlend->size() + 1);
    m_svgBlend->append(SvgBlendMark{QString::number(mark), opacity, css});
    return mark;
}

QByteArray Canvas::svgWithBlendModes(const QByteArray& svg) const
{
    QByteArray out = svg;
    if (m_svgBlend) {
        for (const SvgBlendMark& m : std::as_const(*m_svgBlend)) {
            const QString with = (std::abs(m.opacity - 1.0) < 1e-9 ? QString() : QStringLiteral("opacity=\"%1\" ").arg(m.opacity))
                                 + QStringLiteral("style=\"mix-blend-mode:%1\"").arg(m.css);
            out.replace(QStringLiteral("opacity=\"%1\"").arg(m.mark).toUtf8(), with.toUtf8());
        }
    }
    m_svgBlend.reset();
    return out;
}

void Canvas::paintBackdrop(QPainter& q, const DrawObject& stop, Backdrop backdrop) const
{
    const Node* top = &stop;
    while (top->parent() && !node_cast<Layer>(top->parent()))
        top = top->parent();
    const Node* pageNode = top->parent() ? top->parent()->parent() : nullptr;
    const auto* ownPage = node_cast<Page>(pageNode);
    const bool onMaster = pageNode == &m_editor.document().masterPage();
    const QSizeF size = ownPage && !onMaster ? ownPage->size() : m_editor.currentPage().size();
    paintBackground(q, viewTransform().mapRect(QRectF(QPointF(0, 0), size)));
    auto paintStop = [&] {
        if (backdrop == Backdrop::Whole) {
            const DrawObject* before = m_noInner;
            m_noInner = &stop;
            paintObject(q, stop);
            m_noInner = before;
        } else if (backdrop == Backdrop::Underlay) {
            paintUnderlay(q, stop);
        }
    };
    // In d liegt stop: was davor gezeichnet wird
    std::function<void(const DrawObject&)> into = [&](const DrawObject& d) {
        if (d.shadow().active && !d.shadow().inner)
            paintShadow(q, d, d.shadow());
        auto children = [&](const QList<const DrawObject*>& list) {
            for (const DrawObject* c : list) {
                if (c == &stop) {
                    paintStop();
                    return;
                }
                if (c->isAncestorOf(&stop)) {
                    into(*c);
                    return;
                }
                paintObject(q, *c);
            }
        };
        if (const auto* clip = node_cast<SuperClipObject>(&d)) {
            const DrawObject* frame = clip->frame();
            if (!frame)
                return;
            if (frame == &stop || frame->isAncestorOf(&stop)) {
                children({frame});
                return;
            }
            if (!clip->frameHidden())
                paintObject(q, *frame);
            q.save();
            if (!containsImage(*frame)) {
                if (clip->cutOut()) {
                    QPainterPath outside;
                    outside.addRect(paintArea().adjusted(-10, -10, 10, 10));
                    outside.addPath(viewTransform().map(frame->path()).simplified());
                    outside.setFillRule(Qt::OddEvenFill);
                    q.setClipPath(outside, Qt::IntersectClip);
                } else {
                    q.setClipPath(viewTransform().map(frame->path()), Qt::IntersectClip);
                }
            }
            children(clip->contents());
            q.restore();
            return;
        }
        if (node_cast<GroupObject>(&d)) {
            QList<const DrawObject*> list;
            for (int i = 0; i < d.childCount(); ++i)
                if (const auto* c = node_cast<DrawObject>(d.child(i)))
                    list << c;
            children(list);
        }
    };
    auto paintUntil = [&](const Page& page) {
        for (int l = 0; l < page.childCount(); ++l) {
            auto* layer = node_cast<Layer>(page.child(l));
            if (!layer || !layer->visible() || (m_output && !layer->printable()))
                continue;
            for (int i = 0; i < layer->childCount(); ++i) {
                if (layer->child(i) == top) {
                    if (top == &stop)
                        paintStop();
                    else if (const auto* d = node_cast<DrawObject>(top))
                        into(*d);
                    return true;
                }
                if (auto* d = node_cast<DrawObject>(layer->child(i)); d && !m_hidden.contains(d->id()))
                    paintObject(q, *d);
            }
        }
        return false;
    };
    if (onMaster) {
        paintUntil(m_editor.document().masterPage());
        return;
    }
    if (paintUntil(m_editor.document().masterPage()))
        return;
    if (ownPage)
        paintUntil(*ownPage);
}

void Canvas::paintBevel(QPainter& p, const DrawObject& o) const
{
    const Bevel& bv = o.bevel();
    const QPainterPath screenPath = viewTransform().map(o.path());
    double widthPx = std::max(1.0, bv.width * m_zoom);
    // Das Höhenfeld braucht die Kanten: sichtbarer Teil plus so viel Rand, wie der Weichzeichner
    // reicht; bis zur Mitte die ganze Form (begrenzt)
    const double reach = bv.toCenter ? 3000.0 : 2.0 * widthPx + 2.0;
    QRectF area = screenPath.boundingRect().adjusted(-2, -2, 2, 2).intersected(paintArea().adjusted(-reach, -reach, reach, reach));
    if (area.isEmpty() || !area.intersects(paintArea()))
        return;
    const QRect target = area.toAlignedRect();
    QImage mask(target.size(), QImage::Format_Grayscale8);
    mask.fill(0);
    {
        QPainter q(&mask);
        q.setRenderHint(QPainter::Antialiasing);
        q.translate(-target.topLeft());
        q.fillPath(screenPath, Qt::white);
    }
    // Höhenfeld 0..1: Abstand: weichgezeichnete Form (am Rand 0, innen ab der Breite 1);
    // bis zur Mitte: Abstand zum Rand bezogen auf den grössten (Pyramide, First in der Mitte)
    QList<float> field;
    if (bv.toCenter) {
        float maxD = 0.0f;
        field = distanceToEdge(mask, &maxD);
        if (maxD > 0.0f) {
            for (float& d : field)
                d /= maxD;
            widthPx = maxD;
            // Glätten (getrennter Kastenfilter, dreimal ≈ Gauss): sonst zeigen schräge Kanten
            // Treppenstufen des Pixelrasters als Streifen und die Grate helle Linien
            const int w = target.width(), h = target.height();
            const int r = std::clamp(int(maxD / 30.0f), 2, 6);
            QList<float> tmp(field.size());
            auto boxPass = [r](const QList<float>& in, QList<float>& out, int len, int count, qsizetype step, qsizetype stride) {
                for (int line = 0; line < count; ++line) {
                    const qsizetype base = line * stride;
                    double sum = 0;
                    int n = 0;
                    for (int k = 0; k < std::min(r, len); ++k, ++n)
                        sum += in[base + k * step];
                    for (int k = 0; k < len; ++k) {
                        if (k + r < len) {
                            sum += in[base + (k + r) * step];
                            ++n;
                        }
                        if (k - r - 1 >= 0) {
                            sum -= in[base + (k - r - 1) * step];
                            --n;
                        }
                        out[base + k * step] = float(sum / n);
                    }
                }
            };
            for (int pass = 0; pass < 3; ++pass) {
                boxPass(field, tmp, w, h, 1, w);
                boxPass(tmp, field, h, w, w, 1);
            }
        }
    } else {
        QImage blurred = mask.convertToFormat(QImage::Format_ARGB32_Premultiplied);
        gaussianBlur(blurred, widthPx / 2.0);
        field.resize(qsizetype(target.width()) * target.height());
        for (int y = 0; y < blurred.height(); ++y) {
            const auto* line = reinterpret_cast<const QRgb*>(blurred.constScanLine(y));
            for (int x = 0; x < blurred.width(); ++x)
                field[qsizetype(y) * target.width() + x] = qAlpha(line[x]) / 255.0f;
        }
    }
    const double az = qDegreesToRadians(bv.direction), el = qDegreesToRadians(std::clamp(bv.altitude, 1.0, 89.0));
    // Licht in Bildschirmkoordinaten (y nach unten)
    const double lx = std::cos(az) * std::cos(el), ly = -std::sin(az) * std::cos(el), lz = std::sin(el);
    const double strength = std::clamp(bv.intensity / 100.0, 0.0, 1.0);
    const double relief = bv.style == Bevel::Style::Emboss ? 2.0 : 1.0;
    QImage shade(target.size(), QImage::Format_ARGB32_Premultiplied);
    shade.fill(Qt::transparent);
    const QColor light = bv.light.toQColor(), dark = bv.shadow.toQColor();
    const int fw = target.width(), fh = target.height();
    auto h = [&](int x, int y) {
        x = std::clamp(x, 0, fw - 1);
        y = std::clamp(y, 0, fh - 1);
        return double(field[qsizetype(y) * fw + x]);
    };
    for (int y = 0; y < shade.height(); ++y) {
        const uchar* m = mask.constScanLine(y);
        auto* out = reinterpret_cast<QRgb*>(shade.scanLine(y));
        for (int x = 0; x < shade.width(); ++x) {
            if (m[x] == 0)
                continue;
            // Normale aus dem Gefälle des Höhenfelds
            const double dx = (h(x + 1, y) - h(x - 1, y)) * widthPx * relief;
            const double dy = (h(x, y + 1) - h(x, y - 1)) * widthPx * relief;
            const double nl = std::sqrt(dx * dx + dy * dy + 1.0);
            double dot = (-dx * lx - dy * ly + lz) / nl - lz; // flach = 0
            // Licht- und Schattenseite gleich stark (die Lichtseite kann höchstens 1 - lz gewinnen)
            dot = dot > 0 ? dot / std::max(1e-6, 1.0 - lz) : dot / std::max(1e-6, lz + 1.0);
            const double v = std::clamp(dot * strength, -1.0, 1.0) * (m[x] / 255.0);
            const QColor& c = v > 0 ? light : dark;
            const int alpha = int(std::abs(v) * 255);
            out[x] = qRgba(c.red() * alpha / 255, c.green() * alpha / 255, c.blue() * alpha / 255, alpha);
        }
    }
    p.drawImage(target.topLeft(), shade);
}

void Canvas::paintObjectSharp(QPainter& p, const DrawObject& o) const
{
    if (const auto* object3d = node_cast<Object3D>(&o)) {
        paint3D(p, *object3d);
        return;
    }
    if (auto* blend = node_cast<BlendObject>(&o)) {
        // Überblendung: Pfad zuunterst, dann Start, Zwischenstufen, Ende (oder umgekehrt)
        const QList<const DrawObject*> parts = blend->paintOrder();
        auto paintParts = [&](QPainter& painter) {
            if (const DrawObject* guide = blend->pathObject())
                paintObject(painter, *guide);
            for (const DrawObject* part : parts)
                paintObject(painter, *part);
        };
        // Viele Stufen (z. B. 500 aus komplexen Kurven) brauchen Sekunden zum Rastern: am Bildschirm
        // einmal in ein Bild malen und wiederverwenden, bis sich die Überblendung oder die Ansicht ändert
        // (Auswahl wechseln, andere Objekte ändern malt sonst jedes Mal alles neu)
        if (!m_rendering && m_warp == 0 && parts.size() >= 40 && o.id() != InvalidNodeId) {
            double strokePad = 0.0;
            for (const DrawObject* end : {blend->start(), blend->end()})
                if (end && end->style().stroke)
                    strokePad = std::max(strokePad, end->style().strokeWidth);
            const double pad = strokePad * m_zoom + 2.0;
            const QRectF area = viewTransform().mapRect(o.boundingRect()).adjusted(-pad, -pad, pad, pad).intersected(paintArea());
            if (area.isEmpty())
                return;
            const QRect target = area.toAlignedRect();
            const qreal dpr = p.device() ? p.device()->devicePixelRatioF() : 1.0;
            const QByteArray key = fxKey(o) + QByteArray::number(int(viewMode()));
            const auto it = m_blendCache.constFind(o.id());
            if (it != m_blendCache.constEnd() && it->key == key && it->target == target && it->view == viewTransform() && it->dpr == dpr) {
                p.drawImage(target.topLeft(), it->image);
                return;
            }
            QImage image((QSizeF(target.size()) * dpr).toSize().expandedTo(QSize(1, 1)), QImage::Format_ARGB32_Premultiplied);
            image.setDevicePixelRatio(dpr);
            image.fill(Qt::transparent);
            {
                QPainter ip(&image);
                ip.setRenderHints(p.renderHints());
                ip.translate(-target.topLeft());
                paintParts(ip);
            }
            p.drawImage(target.topLeft(), image);
            m_blendCache.insert(o.id(), BlendCache{key, image, target, viewTransform(), dpr});
            return;
        }
        paintParts(p);
        return;
    }
    if (auto* clip = node_cast<SuperClipObject>(&o)) {
        // Rahmen, Inhalte nur in seiner Form (bzw. ausserhalb), Kontur des Rahmens obenauf
        const DrawObject* frame = clip->frame();
        if (!frame)
            return;
        const bool showFrame = !clip->frameHidden();
        QElapsedTimer benchClock;
        benchClock.start();
        static const bool bench = qEnvironmentVariableIsSet("VEK_BENCH_CLIP");
        auto lapClip = [&](const char* what) {
            if (bench)
                qInfo("SuperClip %s: %lld ms", what, benchClock.restart());
        };
        if (showFrame)
            paintObject(p, *frame);
        lapClip("Rahmen");
        const bool effects = showsBitmapEffects(*frame);
        // Text oder sehr verwinkelte Rahmen (Video 59: 6000 Zeichen als Maske) als gerasterte Maske statt als
        // Beschneidungspfad: der Zuschnitt mit Tausenden Teilformen dauerte bei jedem Neuzeichnen Sekunden
        // (nur am Bildschirm: PDF und Druck behalten den scharfen Vektor-Zuschnitt)
        const bool complexFrame = !m_output && !m_rendering && m_warp == 0
                                  && (node_cast<TextObject>(frame) || frame->path().elementCount() > 4000);
        const bool pixels = !effects && (containsImage(*frame) || complexFrame);
        if (effects || pixels) {
            // Rahmen mit Bitmap-Effekten (gerissener Rand, Unschärfe …) oder ein Bild (freigestelltes Foto): Inhalte
            // an der gerasterten Form beschneiden statt am Pfad, bei Bildern an ihrer Deckkraft
            EffectRaster mask;
            if (effects)
                mask = liveEffectRaster(*frame, true);
            QRectF contentArea;
            for (const DrawObject* c : clip->contents())
                contentArea = contentArea.united(viewTransform().mapRect(c->boundingRect()));
            const double pad = std::max(contentArea.width(), contentArea.height()) * 0.2 + 10.0 * m_zoom;
            contentArea.adjust(-pad, -pad, pad, pad); // Kontur, Schatten und Unschärfe der Inhalte
            const QRectF frameArea = viewTransform().mapRect(effects ? mask.rect : frame->boundingRect()).adjusted(-1, -1, 1, 1);
            QRectF area = clip->cutOut() ? contentArea : frameArea;
            QRectF full = contentArea.united(frameArea); // gerasterte Inhalte für beide Fälle (innen/aussen)
            if (m_warp == 0) {
                area = area.intersected(paintArea());
                full = full.intersected(paintArea());
            }
            if (area.isEmpty() || (effects && mask.image.isNull()))
                return;
            const QRect target = area.toAlignedRect();
            const qreal dpr = p.device() ? p.device()->devicePixelRatioF() : 1.0;
            const QSize pixelsSize = (QSizeF(target.size()) * dpr).toSize().expandedTo(QSize(1, 1));
            // gemeinsame Fläche für innen/aussen: Maske und Inhalte bleiben beim Umschalten gültig
            const QRect fullRect = full.toAlignedRect().united(target);
            const QSize fullSize = (QSizeF(fullRect.size()) * dpr).toSize().expandedTo(QSize(1, 1));
            const bool screenSil = !m_output && !m_rendering && m_warp == 0;
            QImage silhouette;
            if (pixels) {
                // Form des Rahmens samt Deckkraft der Bilder, ohne seine Effekte; am Bildschirm gemerkt
                const QByteArray frameKey = screenSil ? fxKey(*frame) : QByteArray();
                if (screenSil) {
                    const auto it = m_clipMaskCache.constFind(clip->id());
                    if (it != m_clipMaskCache.constEnd() && it->key == frameKey && it->view == viewTransform() && it->target == fullRect
                        && qFuzzyCompare(it->dpr, dpr))
                        silhouette = it->image;
                }
                if (silhouette.isNull()) {
                    silhouette = QImage(fullSize, QImage::Format_ARGB32_Premultiplied);
                    silhouette.setDevicePixelRatio(dpr);
                    silhouette.fill(Qt::transparent);
                    {
                        QPainter sp(&silhouette);
                        sp.setRenderHints(p.renderHints());
                        sp.translate(-fullRect.topLeft());
                        paintObjectSharp(sp, *frame);
                    }
                    if (screenSil) {
                        if (m_clipMaskCache.size() > 8)
                            m_clipMaskCache.clear();
                        m_clipMaskCache.insert(clip->id(), BlendCache{frameKey, silhouette, fullRect, viewTransform(), dpr});
                    }
                }
                lapClip("Maske");
            }
            // Inhalte gerastert: am Bildschirm gemerkt, solange Inhalte (Inhaltsschlüssel), Ansicht und Fläche gleich bleiben
            const bool screen = !m_output && !m_rendering && m_warp == 0;
            QByteArray contentKey;
            if (screen)
                for (const DrawObject* c : clip->contents())
                    contentKey += fxKey(*c);
            QImage contents;
            if (screen) {
                const auto it = m_clipContentCache.constFind(clip->id());
                if (it != m_clipContentCache.constEnd() && it->key == contentKey && it->view == viewTransform() && it->target == fullRect
                    && qFuzzyCompare(it->dpr, dpr))
                    contents = it->image;
            }
            if (contents.isNull()) {
                contents = QImage((QSizeF(fullRect.size()) * dpr).toSize().expandedTo(QSize(1, 1)), QImage::Format_ARGB32_Premultiplied);
                contents.setDevicePixelRatio(dpr);
                contents.fill(Qt::transparent);
                {
                    QPainter cp(&contents);
                    cp.setRenderHints(p.renderHints());
                    cp.translate(-fullRect.topLeft());
                    for (const DrawObject* c : clip->contents())
                        paintObject(cp, *c);
                }
                lapClip("Inhalte gerastert");
                if (screen) {
                    if (m_clipContentCache.size() > 8)
                        m_clipContentCache.clear();
                    m_clipContentCache.insert(clip->id(), BlendCache{contentKey, contents, fullRect, viewTransform(), dpr});
                }
            }
            QImage layer(pixelsSize, QImage::Format_ARGB32_Premultiplied);
            layer.setDevicePixelRatio(dpr);
            layer.fill(Qt::transparent);
            {
                QPainter lp(&layer);
                lp.setRenderHints(p.renderHints());
                lp.translate(-target.topLeft());
                lp.setCompositionMode(QPainter::CompositionMode_Source);
                lp.drawImage(QPointF(fullRect.topLeft()), contents);
                lp.setCompositionMode(QPainter::CompositionMode_SourceOver);
                lp.setCompositionMode(clip->cutOut() ? QPainter::CompositionMode_DestinationOut : QPainter::CompositionMode_DestinationIn);
                lp.setRenderHint(QPainter::SmoothPixmapTransform);
                if (effects)
                    lp.drawImage(viewTransform().mapRect(mask.rect), mask.image);
                else
                    lp.drawImage(QPointF(fullRect.topLeft()), silhouette);
            }
            p.drawImage(target.topLeft(), layer);
            lapClip(screen ? "maskiert (Bildschirm)" : "maskiert");
            return;
        }
        p.save();
        if (clip->cutOut()) {
            // ausstanzen: alles ausser der Rahmenform (Rechteck mit der Form als Loch)
            QPainterPath outside;
            outside.addRect(paintArea().adjusted(-10, -10, 10, 10).united(viewTransform().mapRect(clip->boundingRect()).adjusted(-10, -10, 10, 10)));
            outside.addPath(viewTransform().map(frame->path()).simplified());
            outside.setFillRule(Qt::OddEvenFill);
            p.setClipPath(outside, Qt::IntersectClip);
        } else {
            p.setClipPath(viewTransform().map(frame->path()), Qt::IntersectClip);
        }
        for (const DrawObject* c : clip->contents())
            paintObject(p, *c);
        p.restore();
        if (showFrame)
            strokeOnly(p, *frame);
        return;
    }
    if (const auto* placedPage = node_cast<PlacedPageObject>(&o)) {
        paintPlacedPage(p, *placedPage);
        return;
    }
    if (const auto* mockup = node_cast<MockupObject>(&o)) {
        paintMockup(p, *mockup);
        return;
    }
    if (auto* group = node_cast<GroupObject>(&o)) {
        for (int i = 0; i < group->childCount(); ++i) {
            if (auto* child = node_cast<DrawObject>(group->child(i)))
                paintObject(p, *child);
        }
        return;
    }
    if (const auto* sprayed = node_cast<CurveObject>(&o); sprayed && sprayed->media().hasPieces()) {
        // Sprühdose und Pinsel: jedes Teil in seiner Farbe
        const QTransform toScreen = o.transform() * viewTransform();
        for (const ArtPiece& piece : sprayed->mediaPieces())
            p.fillPath(toScreen.map(piece.path), piece.color.toQColor());
        return;
    }
    if (const auto* bill = node_cast<QrBillObject>(&o)) {
        // QR-Rechnung: immer schwarz auf Weiss (Implementation Guidelines); Beschriftung als echte Schrift im PDF
        const QTransform toScreen = o.transform() * viewTransform();
        const QrBillObject::Drawing& d = bill->drawing();
        if (!d.background.isEmpty())
            p.fillPath(toScreen.map(d.background), Qt::white);
        p.fillPath(toScreen.map(d.qr), Qt::black);
        p.fillPath(toScreen.map(d.ink), Qt::black);
        if (!d.alert.isEmpty())
            p.fillPath(toScreen.map(d.alert), QColor(0xC0, 0x39, 0x2B));
        if (!d.sample.isEmpty())
            p.fillPath(toScreen.map(d.sample), QrBillObject::sampleColor().toQColor());
        const bool asGlyphs = m_output && m_textAsGlyphs && !m_complexFillsAsBitmaps;
        for (const TextObject::Piece& piece : d.texts) {
            const QColor color = piece.color ? piece.color->toQColor() : QColor(Qt::black);
            if (asGlyphs && !piece.runs.isEmpty()) {
                p.save();
                p.setWorldTransform(QTransform::fromScale(1.0 / TextObject::kUnitsPerMm, 1.0 / TextObject::kUnitsPerMm) * toScreen * p.worldTransform());
                p.setPen(color);
                for (const QGlyphRun& run : piece.runs)
                    p.drawGlyphRun(QPointF(0, 0), run);
                p.restore();
            } else {
                p.fillPath(toScreen.map(piece.path), color);
            }
        }
        return;
    }
    if (const auto* chartObject = node_cast<ChartObject>(&o)) {
        // Diagramm: Flächen, Linien und Beschriftung (im PDF als echte Schrift)
        chart::paint(p, *chartObject, o.transform() * viewTransform(), m_output && m_textAsGlyphs && !m_complexFillsAsBitmaps);
        return;
    }
    const QPainterPath screenPath = viewTransform().map(o.path());
    const Style& s = o.style();
    if (const auto* code = node_cast<QrCodeObject>(&o); code && code->background())
        p.fillPath((o.transform() * viewTransform()).map(code->backgroundPath()), code->background()->toQColor());
    if (s.stroke && s.behindFill && !node_cast<ImageObject>(&o) && !node_cast<TableObject>(&o) && !node_cast<DimensionObject>(&o))
        strokeStyled(p, screenPath, s, m_zoom, isArea(o), o.path(), viewTransform());
    if (auto* image = node_cast<ImageObject>(&o)) {
        const QTransform toScreen = o.transform() * viewTransform();
        // Am Bildschirm und in Bildern (Effekt-Zwischenbilder, PNG-Export) nur die Auflösung, in der das Bild
        // zu sehen ist (ROKA 27.11.: ein 24-MP-Foto brauchte für die Anzeige immer 96 MB). PDF, Druck und SVG
        // bekommen das volle Bild.
        QImage pixels;
        QList<imagepool::Tile> tiles; // grosse Stufen: nur die sichtbaren Kacheln (wie Online-Karten)
        QSize tiledSize;
        const QSize full = image->pixelSize();
        const int device = p.device() ? p.device()->devType() : 0;
        if (full.isValid() && (device == QInternal::Widget || device == QInternal::Pixmap || device == QInternal::Image)) {
            // Alles in Gerätepixeln (ROKA 06.12., 4K): deviceTransform() enthält die Pixeldichte schon, ein QWidget meldet seine
            // Grösse aber in logischen Pixeln. Vorher galt bei Pixeldichte 2 nur das linke obere Viertel als sichtbar
            // (Kacheln rechts und unten fehlten) und die Pixeldichte zählte bei der Stufenwahl doppelt.
            const QTransform toDevice = QTransform::fromScale(image->size().width() / full.width(), image->size().height() / full.height())
                                        * toScreen * p.deviceTransform();
            const QSizeF shown = toDevice.mapRect(QRectF(QPointF(0, 0), QSizeF(full))).size();
            const QSize needed(int(std::ceil(shown.width())), int(std::ceil(shown.height())));
            const int level = imagepool::levelFor(image->key(), needed);
            const QSize levelSize = imagepool::levelSize(image->key(), level);
            if (std::max(levelSize.width(), levelSize.height()) > imagepool::kTiledSide) {
                tiledSize = levelSize;
                const QTransform levelToDevice = QTransform::fromScale(image->size().width() / levelSize.width(),
                                                                       image->size().height() / levelSize.height())
                                                 * toScreen * p.deviceTransform();
                bool invertible = false;
                const QTransform deviceToLevel = levelToDevice.inverted(&invertible);
                if (invertible) {
                    const qreal widgetScale = device == QInternal::Widget ? p.device()->devicePixelRatioF() : 1.0;
                    const QRectF visible(0, 0, p.device()->width() * widgetScale, p.device()->height() * widgetScale);
                    const QRect area = deviceToLevel.mapRect(visible).toAlignedRect().intersected(QRect(QPoint(0, 0), levelSize));
                    const int T = imagepool::kTileSide;
                    for (int row = area.top() / T; !area.isEmpty() && row <= area.bottom() / T; ++row)
                        for (int column = area.left() / T; column <= area.right() / T; ++column)
                            if (imagepool::Tile t = imagepool::tile(image->key(), level, column, row); !t.image.isNull())
                                tiles << t;
                }
            } else {
                pixels = image->displayImage(needed);
            }
        } else {
            pixels = image->displayImage();
        }
        p.save();
        p.setClipPath(toScreen.map(o.localPath()), Qt::IntersectClip);
        if (tiledSize.isValid()) {
            // Kacheln ohne Kantenglättung der Ränder: aneinanderstossende Rechtecke ohne Fuge
            p.setRenderHint(QPainter::SmoothPixmapTransform);
            p.setRenderHint(QPainter::Antialiasing, false);
            p.setTransform(QTransform::fromScale(image->size().width() / tiledSize.width(), image->size().height() / tiledSize.height())
                               * toScreen,
                           true);
            for (const imagepool::Tile& t : std::as_const(tiles))
                p.drawImage(QRectF(t.area), t.image, QRectF(t.source));
        } else if (pixels.isNull()) {
            // Fehlendes Bild: graue Fläche wie ein Platzhalter
            p.fillPath(toScreen.map(o.localPath()), QColor(0xd0, 0xd0, 0xd0));
        } else {
            p.setRenderHint(QPainter::SmoothPixmapTransform);
            // combine: Im Zwischenbild der Unschärfe ist der Maler schon verschoben
            p.setTransform(QTransform::fromScale(image->size().width() / pixels.width(),
                                                 image->size().height() / pixels.height())
                               * toScreen,
                           true);
            p.drawImage(QPointF(0, 0), pixels);
        }
        p.restore();
    } else if (auto* table = node_cast<TableObject>(&o)) {
        paintTable(p, *table, o.transform() * viewTransform(), m_zoom);
        return;
    } else if (auto* dim = node_cast<DimensionObject>(&o)) {
        // Bemassung: Linien mit der Kontur, Pfeile und Masszahl in der Konturfarbe gefüllt
        const QColor ink = s.stroke ? s.stroke->toQColor() : QColor(Qt::black);
        QPen pen(ink, std::max(1.0, s.strokeWidth * m_zoom));
        p.save();
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);
        p.drawPath(viewTransform().map(dim->linePath()));
        p.fillPath(viewTransform().map(dim->fillPath()), ink);
        p.restore();
        return;
    } else if (auto* text = node_cast<TextObject>(&o)) {
        // Text: Bereiche mit eigener Farbe zuerst, der Rest in der Objektfüllung
        const QTransform toScreen = o.transform() * viewTransform();
        // (Einsteiger: ein Textfeld, das mit dem Text wächst, zeigt keinen Rahmen; es ist immer genau so gross wie sein Text)
        if (!m_output && text->kind() == TextObject::Kind::Paragraph && !text->hasEnvelope()
            && Options::instance().flag(QStringLiteral("ws/text/frames/showFrames")) && !(m_beginnerHandles && text->growsWithText())) {
            // Mengentextrahmen gestrichelt (nur am Bildschirm); rot, wenn hier
            // Text abgeschnitten wird
            const QList<NodeId> chain = text->chain();
            const bool cut = text->overflows() && (chain.isEmpty() || chain.last() == text->id());
            p.save();
            p.setPen(QPen(cut ? QColor(0xe0, 0x30, 0x30) : QColor(0x9a, 0x9a, 0x9a), 1.0, Qt::DashLine));
            p.setBrush(Qt::NoBrush);
            p.drawPolygon(toScreen.map(QPolygonF(text->frameRect())));
            p.restore();
        }
        const bool asGlyphs = m_output && m_textAsGlyphs && text->exportableAsText() && !m_complexFillsAsBitmaps;
        for (const TextObject::Piece& piece : text->shownPieces()) {
            // Etiketten: die {Felder} dezent hinterlegt, nur am Bildschirm
            if (!m_output && !piece.marks.isEmpty())
                p.fillPath(toScreen.map(piece.marks), theme::pick(QColor(0x2f, 0x80, 0xed, 52), QColor(0x6a, 0xa8, 0xff, 80)));
            if (!m_output && !piece.warnMarks.isEmpty())
                p.fillPath(toScreen.map(piece.warnMarks), theme::pick(QColor(0xf5, 0x9e, 0x0b, 120), QColor(0xf5, 0xa6, 0x23, 130)));
            // Echte Schrift: einfarbige Bereiche als Glyphenläufe (die PDF-Ausgabe bettet die Schrift ein)
            const std::optional<QColor> solid = piece.color ? std::optional<QColor>(piece.color->toQColor())
                                                : s.fill.type == Fill::Type::Solid ? std::optional<QColor>(s.fill.color.toQColor())
                                                                                   : std::nullopt;
            if (asGlyphs && solid && !piece.runs.isEmpty()) {
                if (!piece.extras.isEmpty())
                    p.fillPath(toScreen.map(piece.extras), *solid);
                p.save();
                p.setWorldTransform(QTransform::fromScale(1.0 / TextObject::kUnitsPerMm, 1.0 / TextObject::kUnitsPerMm) * toScreen * p.worldTransform());
                p.setPen(*solid);
                for (const QGlyphRun& run : piece.runs)
                    p.drawGlyphRun(QPointF(0, 0), run);
                p.restore();
                continue;
            }
            if (piece.color) {
                p.fillPath(toScreen.map(piece.path), piece.color->toQColor());
            } else if (!s.fill.isNone()) {
                QBrush brush = s.fill.brush(o.localPath().boundingRect());
                brush.setTransform(brush.transform() * toScreen);
                p.fillPath(toScreen.map(piece.path), brush);
            }
        }
    } else if (!s.fill.isNone()) {
        // Verläufe liegen in lokalen Koordinaten und folgen der Objekttransformation
        QBrush brush = s.fill.brush(o.localPath().boundingRect());
        brush.setTransform(brush.transform() * o.transform() * viewTransform());
        // Entwurf: Verläufe und Maschen als gleichmässige Farbe
        if (viewMode() == ViewMode::Draft && (s.fill.isGradient() || s.fill.isMesh()))
            brush = QBrush(s.fill.representativeColor().value_or(Color(128, 128, 128)).toQColor());
        // Offene Kurven werden nur gefüllt, wenn das Dokument es will (Optionen > Dokument > Allgemein)
        const auto* curve = node_cast<CurveObject>(&o);
        const bool effects = std::any_of(o.pathEffects().cbegin(), o.pathEffects().cend(), [](const PathEffect& e) { return e.enabled; });
        if (curve && effects && !curve->media().isActive() && !Options::instance().flag(QStringLiteral("doc/general/fillOpenCurves"))) {
            // Pfadeffekte (z.B. Muster entlang einer offenen Linie) erzeugen eigene, geschlossene Formen: diese füllen
            // (Video 63: die Girlande blieb unsichtbar)
            p.fillPath(closedSubpaths(screenPath), brush);
        } else if (curve && !curve->media().isActive() && !Options::instance().flag(QStringLiteral("doc/general/fillOpenCurves"))) {
            QList<SubPath> closed;
            for (const SubPath& sp : curve->subPaths())
                if (sp.closed)
                    closed << sp;
            if (!closed.isEmpty())
                // Hüllen wirken auch auf die Füllung (vorher nur auf die Kontur: Form schien unverändert)
                p.fillPath((o.transform() * viewTransform()).map(o.enveloped(CurveObject::toPainterPath(closed))), brush);
        } else if (m_output && m_complexFillsAsBitmaps && brush.style() != Qt::SolidPattern && brush.style() != Qt::NoBrush) {
            // Verläufe, Muster und Maschen als Bild (300 dpi) in der Form – für ältere RIPs
            const QRectF device = p.worldTransform().mapRect(screenPath.boundingRect()).intersected(QRectF(QPointF(-1e5, -1e5), QSizeF(2e5, 2e5)));
            const double k = std::min(1.0, 300.0 / 25.4 / std::max(1e-6, m_zoom * std::sqrt(std::abs(p.worldTransform().determinant()))));
            QImage img(QSize(std::max(1, int(std::ceil(device.width() * k))), std::max(1, int(std::ceil(device.height() * k)))),
                       QImage::Format_ARGB32_Premultiplied);
            img.fill(Qt::transparent);
            {
                QPainter ip(&img);
                ip.setRenderHint(QPainter::Antialiasing);
                ip.scale(k, k);
                ip.translate(-device.topLeft());
                ip.setWorldTransform(p.worldTransform(), true);
                ip.fillPath(screenPath, brush);
            }
            p.save();
            p.setClipPath(screenPath, Qt::IntersectClip);
            p.setWorldTransform(QTransform());
            p.drawImage(device, img);
            p.restore();
        } else {
            if (s.fill.isMesh())
                p.setRenderHint(QPainter::SmoothPixmapTransform);
            p.fillPath(screenPath, brush);
        }
    }
    if (o.bevel().isActive())
        paintBevel(p, o);
    if (s.stroke && !s.behindFill)
        strokeStyled(p, screenPath, s, m_zoom, isArea(o), o.path(), viewTransform());
}

// Gleiche Abstände (Perspektiven B3): violette Strecke mit Endstrichen und dem Mass in mm, Seitenmitte gestrichelt
void Canvas::paintSpacingMarks(QPainter& p, const SnapResult& snap) const
{
    if (snap.gaps.isEmpty() && snap.centerLines.isEmpty())
        return;
    const QColor violet(0xb0, 0x30, 0xd0);
    p.save();
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(QPen(violet, 1, Qt::DashLine));
    for (const QLineF& l : snap.centerLines)
        p.drawLine(toScreen(l.p1()), toScreen(l.p2()));
    QFont f = font();
    f.setPointSizeF(f.pointSizeF() * 0.85);
    f.setBold(true);
    p.setFont(f);
    const QFontMetricsF fm(f);
    for (const spacing::Gap& g : snap.gaps) {
        const QPointF a = toScreen(g.line.p1()), b = toScreen(g.line.p2());
        const bool horizontal = std::abs(a.y() - b.y()) < std::abs(a.x() - b.x()) || g.line.dy() == 0.0;
        const QPointF tick = horizontal ? QPointF(0, 4) : QPointF(4, 0);
        p.setPen(QPen(violet, 1.5));
        p.drawLine(a, b);
        p.drawLine(a - tick, a + tick);
        p.drawLine(b - tick, b + tick);
        // Mass: eine Nachkommastelle, ganze Zahlen ohne
        const double rounded = std::round(g.length * 10.0) / 10.0;
        const QString text = uiLocale().toString(rounded, 'f', std::abs(rounded - std::round(rounded)) < 1e-9 ? 0 : 1) + QStringLiteral(" mm");
        const QSizeF size(fm.horizontalAdvance(text) + 8, fm.height() + 2);
        const QPointF mid = (a + b) / 2.0;
        // waagrecht unter der Strecke, senkrecht rechts daneben
        const QPointF centre = horizontal ? mid + QPointF(0, size.height() / 2.0 + 4) : mid + QPointF(size.width() / 2.0 + 6, 0);
        const QRectF box(centre - QPointF(size.width() / 2.0, size.height() / 2.0), size);
        p.setPen(Qt::NoPen);
        p.setBrush(violet);
        p.drawRoundedRect(box, 3, 3);
        p.setPen(Qt::white);
        p.drawText(box, Qt::AlignCenter, text);
        p.setBrush(Qt::NoBrush);
    }
    p.restore();
}

void Canvas::paintSnapHint(QPainter& p, const SnapResult& snap) const
{
    paintSpacingMarks(p, snap);
    if (!snap.snapped())
        return;
    const QPointF s = toScreen(snap.point);
    p.save();
    if (!snap.lines.isEmpty()) {
        QPen pen(snap.lineColor.isValid() ? snap.lineColor : previewColor(), 1, Qt::DashLine);
        p.setPen(pen);
        for (const QLineF& l : snap.lines)
            p.drawLine(toScreen(l.p1()), toScreen(l.p2()));
    }
    p.setPen(QPen(previewColor(), 1));
    p.setBrush(Qt::NoBrush);
    // Optionen > An Objekten ausrichten: Positionsmarkierung und Bildschirmtipp
    if (Options::instance().flag(QStringLiteral("ws/snap/markers")))
        p.drawRect(QRectF(s.x() - 4, s.y() - 4, 8, 8));
    if (!Options::instance().flag(QStringLiteral("ws/snap/screentip"))) {
        p.restore();
        return;
    }
    QFont f = font();
    f.setPointSizeF(f.pointSizeF() * 0.9);
    p.setFont(f);
    p.setPen(QColor(0x10, 0x30, 0x90));
    p.drawText(s + QPointF(8, -6), snap.hint);
    p.restore();
}

ShapeTool& Canvas::shapeTool() const
{
    return static_cast<ShapeTool&>(*m_tools[static_cast<std::size_t>(ToolId::Shape)]);
}

TableTool& Canvas::tableTool() const
{
    return static_cast<TableTool&>(*m_tools[static_cast<std::size_t>(ToolId::Table)]);
}

MeshTool& Canvas::meshTool() const
{
    return static_cast<MeshTool&>(*m_tools[static_cast<std::size_t>(ToolId::Mesh)]);
}

Rotate3DTool& Canvas::rotate3DTool() const
{
    return *static_cast<Rotate3DTool*>(m_tools[static_cast<std::size_t>(ToolId::Rotate3D)].get());
}

PickTool& Canvas::pickTool() const
{
    return static_cast<PickTool&>(*m_tools[static_cast<std::size_t>(ToolId::Pick)]);
}

CropTool& Canvas::cropTool() const
{
    return static_cast<CropTool&>(*m_tools[static_cast<std::size_t>(ToolId::Crop)]);
}

EraserTool& Canvas::eraserTool() const
{
    return static_cast<EraserTool&>(*m_tools[static_cast<std::size_t>(ToolId::Eraser)]);
}

ArtisticMediaTool& Canvas::mediaTool() const
{
    return static_cast<ArtisticMediaTool&>(*m_tools[static_cast<std::size_t>(ToolId::ArtisticMedia)]);
}

TextTool& Canvas::textTool() const
{
    return static_cast<TextTool&>(*m_tools[static_cast<std::size_t>(ToolId::Text)]);
}

void Canvas::mouseDoubleClickEvent(QMouseEvent* e)
{
    tool()->mouseDoubleClick(e, toDoc(e->position()));
}

void Canvas::mousePressEvent(QMouseEvent* e)
{
    // Ein Klick auf die Zeichenfläche holt die Tastatur immer zurück, auch aus einem Feld der
    // Eigenschaftsleiste (sonst ändert ein späteres Entf dort den Wert statt die Auswahl zu löschen);
    // ohne Fenstermanager muss das Fenster dazu ausdrücklich aktiv werden
    if (!hasFocus()) {
        if (!isActiveWindow())
            activateWindow();
        setFocus(Qt::MouseFocusReason);
    }
    if (m_flip)
        return;
    if (e->button() == Qt::MiddleButton) {
        m_panning = true;
        m_panStart = e->position();
        setCursor(Qt::ClosedHandCursor);
        return;
    }
    // Buch: Eselsohr umblättern
    if (e->button() == Qt::LeftButton) {
        if (const int curl = curlAt(e->position()); curl >= 0) {
            flipPage(curl == 1 ? 1 : -1);
            return;
        }
    }
    // Mehrseitenansicht: Griffe der markierten Seite, Seitennamen, Klick auf eine andere Seite
    if (multiPageView() && (e->button() == Qt::LeftButton || e->button() == Qt::RightButton)) {
        const QPointF pos = e->position();
        const bool left = e->button() == Qt::LeftButton;
        if (left && m_pageSelected) {
            m_pageHandle = pageHandleAt(pos);
            if (m_pageHandle >= 0) {
                m_pageDragStart = toDoc(pos);
                m_pageDragRect = QRectF(QPointF(0, 0), m_editor.currentPage().size());
                update();
                return;
            }
        }
        const int label = pageLabelAt(pos);
        if (label >= 0) {
            m_editor.clearSelection();
            m_editor.setCurrentPageIndex(label);
            setPageSelected(true);
            if (!left)
                emit pageContextMenuRequested(label, mapToGlobal(pos.toPoint()));
            return;
        }
        setPageSelected(false);
        const int target = pageAt(pos);
        if (target >= 0 && target != m_editor.currentPageIndex() && !keepsCurrentPage(pos))
            m_editor.setCurrentPageIndex(target);
    }
    // Sprachen nebeneinander: Klick auf die Vergleichsseite wechselt in diese Sprache
    if (e->button() == Qt::LeftButton) {
        if (const std::optional<QPointF> offset = compareOffset()) {
            const QSizeF size = m_editor.currentPage().size();
            const auto [partner, partnerOffset] = facingPartner();
            QList<std::pair<int, QRectF>> targets{{m_editor.currentPageIndex(), QRectF(*offset, size)}};
            if (partner >= 0)
                targets.append({partner, QRectF(*offset + QPointF(partnerOffset, 0), size)});
            for (const auto& [index, rect] : targets)
                if (viewTransform().mapRect(rect).contains(e->position())) {
                    emit compareLanguageClicked(m_compareLanguage, index);
                    return;
                }
        }
    }
    // Doppelseiten: Klick auf die Partnerseite macht sie zur aktuellen, ohne dass sich die Ansicht verschiebt. Ragt ein
    // Objekt über den Bund, gilt der Klick der Seite, zu der das getroffene Objekt gehört; zuerst die Seite unter dem
    // Mauszeiger, dann die andere (ROKA 26.12.2026: ein über den Rand geschobenes Bild liess sich nicht mehr markieren)
    if (e->button() == Qt::LeftButton) {
        const auto [partner, offset] = facingPartner();
        if (partner >= 0) {
            const QPointF pos = e->position();
            const QRectF partnerRect = viewTransform().mapRect(QRectF(QPointF(offset, 0), m_editor.currentPage().size()));
            const QPointF doc = toDoc(pos);
            const double tolerance = pixelsToDoc(3);
            const bool onSelection = !m_editor.selection().isEmpty()
                && viewTransform().mapRect(m_editor.selectionBounds()).adjusted(-12, -12, 12, 12).contains(pos);
            bool toPartner = false, partnerHit = false;
            if (!onSelection) {
                const bool currentHit = m_editor.objectAt(doc, tolerance) != nullptr;
                partnerHit = pageHasObjectAt(partner, doc - QPointF(offset, 0), tolerance);
                toPartner = partnerRect.contains(pos) ? partnerHit || !currentHit : !currentHit && partnerHit;
            }
            if (toPartner) {
                m_origin.rx() += offset * m_zoom;
                m_editor.shiftDesktop(-offset); // Ablage bleibt neben der Doppelseite liegen
                m_lastBookPage = partner;
                m_editor.setCurrentPageIndex(partner);
                update();
                emit viewChanged();
                // Buch: die ganze Doppelseite ist bearbeitbar, der Klick wirkt gleich auf der anderen Seite; ebenso ein
                // Klick auf ein Objekt der anderen Seite
                if (bookView() || partnerHit)
                    tool()->mousePress(e, toDoc(e->position()));
                return;
            }
        }
    }
    tool()->mousePress(e, toDoc(e->position()));
}

void Canvas::mouseMoveEvent(QMouseEvent* e)
{
    if (m_pageDragRect) {
        m_pageDragRect = draggedPageRect(toDoc(e->position()), e->modifiers());
        emit cursorMoved(toDoc(e->position()));
        update();
        return;
    }
    if (m_panning) {
        m_origin += e->position() - m_panStart;
        m_panStart = e->position();
        update();
        emit viewChanged();
        return;
    }
    emit cursorMoved(toDoc(e->position()));
    if (bookView() && !(e->buttons() & Qt::LeftButton))
        setCurlHover(curlAt(e->position()));
    tool()->mouseMove(e, toDoc(e->position()));
}

void Canvas::mouseReleaseEvent(QMouseEvent* e)
{
    if (e->button() == Qt::MiddleButton && m_panning) {
        m_panning = false;
        tool()->activate(); // Werkzeug-Cursor wiederherstellen
        return;
    }
    if (m_pageDragRect) {
        if (e->button() == Qt::LeftButton) {
            const QRectF area = draggedPageRect(toDoc(e->position()), e->modifiers());
            m_pageDragRect.reset();
            m_pageHandle = -1;
            if (area != QRectF(QPointF(0, 0), m_editor.currentPage().size())) {
                // Die Seite wächst nach links/oben: Ansicht so verschieben, dass alles stehen bleibt
                m_origin += area.topLeft() * m_zoom;
                m_editor.resizePage(m_editor.currentPageIndex(), area);
                emit viewChanged();
            }
            update();
        }
        return;
    }
    const bool relocate = multiPageView() && e->button() == Qt::LeftButton && m_toolId == ToolId::Pick;
    const bool desktop = !multiPageView() && e->button() == Qt::LeftButton && m_toolId == ToolId::Pick;
    const std::size_t mark = m_editor.document().undoMark();
    tool()->mouseRelease(e, toDoc(e->position()));
    if (relocate && m_editor.document().undoMark() != mark)
        moveSelectionToPageUnderIt(mark);
    // Arbeitsfläche: ganz neben die Seite geschoben = für alle Seiten sichtbar (ein Rückgängig-Schritt mit dem Verschieben)
    if (desktop && m_editor.document().undoMark() != mark) {
        const QString label = m_editor.document().undoText();
        QRectF keep(QPointF(0, 0), m_editor.currentPage().size());
        if (const auto [partner, partnerOffset] = facingPartner(); partner >= 0)
            keep = keep.united(keep.translated(partnerOffset, 0));
        if (m_editor.relocateSelectionForDesktop(label, keep))
            m_editor.document().mergeUndo(mark, label);
    }
}

void Canvas::leaveEvent(QEvent*)
{
    emit cursorMoved(QPointF(qQNaN(), qQNaN()));
    setCurlHover(-1);
}

void Canvas::paintTable(QPainter& p, const TableObject& table, const QTransform& toScreen, double zoom)
{
    // Tabelle: Zellhintergründe (eigene Farbe, Tabellenstil oder Objektfüllung), Etiketten, Bilder, Text, dann das Gitter;
    // nur sichtbare Zellen. Gerundete Ecken des Tabellenstils schneiden die Flächen zu.
    const Style& s = table.style();
    const QRectF bounds = table.localPath().boundingRect();
    const bool rounded = table.look().active() && table.look().radius > 0.0;
    p.save();
    if (rounded)
        p.setClipPath(toScreen.map(table.outline()), Qt::IntersectClip);
    // Nachbarzellen gleicher Farbe ohne helle Haarfuge (Kantenglättung): jede Zelle ragt einen Hauch in die nächste
    const double overlap = 0.75 / std::max(1e-6, std::sqrt(std::abs(toScreen.determinant())));
    table.forEachShownCell([&](int r, int c, const QRectF& rect) {
        QRectF area = rect;
        if (area.right() < bounds.right() - 1e-6)
            area.setRight(area.right() + overlap);
        if (area.bottom() < bounds.bottom() - 1e-6)
            area.setBottom(area.bottom() + overlap);
        QPainterPath cell;
        cell.addRect(area);
        if (const std::optional<Color> fill = table.shownFill(r, c)) {
            p.fillPath(toScreen.map(cell), fill->toQColor());
        } else if (!s.fill.isNone()) {
            QBrush brush = s.fill.brush(bounds);
            brush.setTransform(brush.transform() * toScreen);
            p.fillPath(toScreen.map(cell), brush);
        }
        // Bildzelle: das Bild füllt die Zelle bis auf den Innenabstand (Ausschnitt mittig, Seitenverhältnis bleibt)
        const TableObject::Cell& k = table.cell(r, c);
        if (k.picture && !k.image.isEmpty()) {
            const QRectF area = table.pictureRect(r, c);
            const QPolygonF quad = toScreen.map(QPolygonF(area));
            const QRectF device = quad.boundingRect();
            const QSize source = imagepool::size(k.image);
            if (!area.isEmpty() && source.width() > 0 && source.height() > 0 && device.width() >= 1.0) {
                const QImage img = imagepool::displayImage(k.image, device.size().toSize().expandedTo(QSize(1, 1)) * 2);
                if (!img.isNull()) {
                    const double scale = std::max(area.width() / img.width(), area.height() / img.height());
                    const QSizeF shown(img.width() * scale, img.height() * scale);
                    const QRectF target(area.center().x() - shown.width() / 2.0, area.center().y() - shown.height() / 2.0, shown.width(), shown.height());
                    QPainterPath clip;
                    const double radius = std::min(area.width(), area.height()) * 0.08;
                    clip.addRoundedRect(area, radius, radius);
                    p.save();
                    p.setClipPath(toScreen.map(clip), Qt::IntersectClip);
                    p.setTransform(toScreen, true);
                    p.setRenderHint(QPainter::SmoothPixmapTransform);
                    p.drawImage(target, img);
                    p.restore();
                }
            }
        }
    });
    for (const auto& [pill, color] : table.chipShapes())
        p.fillPath(toScreen.map(pill), color.toQColor());
    p.restore();
    const QColor ink = table.textFormat().color ? table.textFormat().color->toQColor() : QColor(Qt::black);
    for (const TextObject::Piece& piece : table.textPieces())
        p.fillPath(toScreen.map(piece.path), piece.color ? piece.color->toQColor() : ink);
    // Linien: Gitter mit der Kontur des Objekts, eigene Rahmen der Zellen in ihrer Stärke und Farbe
    const QHash<int, QPainterPath> borders = table.borderPaths();
    const QColor lineColor = s.stroke ? s.stroke->toQColor() : QColor(Qt::black);
    for (auto it = borders.constBegin(); it != borders.constEnd(); ++it) {
        if (it.key() == 0 && !s.stroke)
            continue;
        const double width = it.key() == 0 ? s.strokeWidth : TableObject::borderWidth(it.key());
        const std::optional<Color> own = TableObject::borderColor(it.key());
        QPen pen(own ? own->toQColor() : lineColor, std::max(1.0, width * zoom));
        pen.setCapStyle(Qt::SquareCap);
        pen.setJoinStyle(Qt::MiterJoin);
        p.strokePath(toScreen.map(it.value()), pen);
    }
}

void Canvas::wheelEvent(QWheelEvent* e)
{
    // Werkzeug zuerst (Tabelle mit Ausschnitt: Rad blättert Zeilen, Umschalt+Rad Spalten); Strg bleibt der Ansicht
    if (!(e->modifiers() & Qt::ControlModifier) && tool()->wheel(e, toDoc(e->position()))) {
        e->accept();
        return;
    }
    const double steps = e->angleDelta().y() / 120.0;
    if (e->modifiers() & Qt::ControlModifier) {
        m_origin.rx() += e->angleDelta().y() / 2.0; // Strg: waagrecht rollen
    } else if (e->modifiers() & Qt::ShiftModifier) {
        m_origin.ry() += e->angleDelta().y() / 2.0; // Umschalt: senkrecht rollen
    } else if (steps != 0.0 && Options::instance().integer(QStringLiteral("ws/display/wheel")) == 1) {
        m_origin.ry() += e->angleDelta().y() / 2.0; // Optionen: Mausrad = Bildlauf
    } else if (steps != 0.0) {
        zoomBy(std::pow(1.2, steps), e->position()); // Mausrad zoomt
        if (Options::instance().flag(QStringLiteral("ws/tools/zoom/wheelCenter"))) {
            // Stelle unter der Maus in die Mitte holen
            m_origin += QPointF(rect().center()) - e->position();
            update();
            emit viewChanged();
        }
        e->accept();
        return;
    }
    update();
    emit viewChanged();
    e->accept();
}

namespace {

// Lokale 3D-Modelle (OBJ, STL) in einem Ziehvorgang
QStringList droppedModelFiles(const QMimeData* data)
{
    QStringList files;
    for (const QUrl& url : data->urls()) {
        const QString suffix = QFileInfo(url.toLocalFile()).suffix().toLower();
        if (url.isLocalFile() && (suffix == QLatin1String("obj") || suffix == QLatin1String("stl")))
            files << url.toLocalFile();
    }
    return files;
}

// Vektordateien (wie MainWindow::vectorImportSuffixes; das Hauptfenster liest sie)
bool isVectorFile(const QString& suffix)
{
    static const QStringList vector{QStringLiteral("svg"), QStringLiteral("pdf"), QStringLiteral("ai"), QStringLiteral("eps"),
                                    QStringLiteral("ps"),  QStringLiteral("dxf"), QStringLiteral("cdr"), QStringLiteral("cmx")};
    return vector.contains(suffix);
}

QStringList droppedVectorFiles(const QMimeData* data)
{
    QStringList files;
    for (const QUrl& url : data->urls())
        if (url.isLocalFile() && isVectorFile(QFileInfo(url.toLocalFile()).suffix().toLower()))
            files << url.toLocalFile();
    return files;
}

// Lokale Bilddateien bzw. Bilddaten in einem Ziehvorgang (ohne Vektordateien, die liest das Hauptfenster)
QStringList droppedImageFiles(const QMimeData* data)
{
    QStringList files;
    const QStringList formats = imagepool::importSuffixes();
    for (const QUrl& url : data->urls()) {
        const QString suffix = QFileInfo(url.toLocalFile()).suffix().toLower();
        if (url.isLocalFile() && formats.contains(suffix) && !isVectorFile(suffix))
            files << url.toLocalFile();
    }
    return files;
}

} // namespace

void Canvas::dragEnterEvent(QDragEnterEvent* e)
{
    if (!droppedImageFiles(e->mimeData()).isEmpty() || !droppedModelFiles(e->mimeData()).isEmpty()
        || !droppedVectorFiles(e->mimeData()).isEmpty() || e->mimeData()->hasImage() || e->mimeData()->hasColor()
        || e->mimeData()->hasFormat(Editor::clipboardMime()))
        e->acceptProposedAction();
}

void Canvas::dragMoveEvent(QDragMoveEvent* e)
{
    e->acceptProposedAction();
}

void Canvas::dropEvent(QDropEvent* e)
{
    if (e->mimeData()->hasColor()) {
        // Farbe aus der Palette: zuerst das Werkzeug (Verlaufsknoten), sonst das Objekt darunter füllen
        const Color color = Color::fromQColor(qvariant_cast<QColor>(e->mimeData()->colorData()));
        bool used = tool()->colorDropped(color, e->position());
        if (!used) {
            if (const DrawObject* hit = m_editor.objectAt(toDoc(e->position()), pixelsToDoc(4.0)); hit && !m_editor.isLocked(hit->id())) {
                m_editor.setObjectFill(hit->id(), Fill::solid(color), tr("Füllung"));
                used = true;
            }
        }
        if (used)
            e->acceptProposedAction();
        return;
    }
    QPointF at = toDoc(e->position());
    // TANGENTA-Objekte (z.B. ein Logo aus dem Andockfenster Projekt/CI): mittig an der Ablagestelle
    if (e->mimeData()->hasFormat(Editor::clipboardMime())) {
        const QJsonArray objects = QJsonDocument::fromJson(e->mimeData()->data(Editor::clipboardMime())).array();
        if (!m_editor.insertObjects(objects, at, tr("Objekte einfügen")).isEmpty()) {
            e->acceptProposedAction();
            setTool(ToolId::Pick);
            activateWindow();
            setFocus();
        }
        return;
    }
    if (const QStringList vectors = droppedVectorFiles(e->mimeData()); !vectors.isEmpty()) {
        e->acceptProposedAction();
        setTool(ToolId::Pick);
        activateWindow();
        setFocus();
        // Erst nach dem Ablegen lesen: der Import kann nachfragen (Seiten, Schriften), mitten im Ziehen geht das nicht
        QMetaObject::invokeMethod(this, [this, vectors, at] { emit vectorFilesDropped(vectors, at); }, Qt::QueuedConnection);
        return;
    }
    if (const QStringList models = droppedModelFiles(e->mimeData()); !models.isEmpty()) {
        for (const QString& path : models)
            m_editor.import3DModel(path, nullptr, at);
        e->acceptProposedAction();
        return;
    }
    const QPointF step(m_editor.duplicateOffset());
    bool any = false;
    for (const QString& path : droppedImageFiles(e->mimeData())) {
        QFile file(path);
        if (file.open(QIODevice::ReadOnly) && m_editor.importImage(file.readAll(), at) != InvalidNodeId) {
            at += step; // mehrere Bilder leicht versetzt wie beim Duplizieren
            any = true;
        }
    }
    if (!any && e->mimeData()->hasImage())
        any = m_editor.importImage(qvariant_cast<QImage>(e->mimeData()->imageData()), at) != InvalidNodeId;
    if (any) {
        e->acceptProposedAction();
        setTool(ToolId::Pick);
        activateWindow();
        setFocus();
    }
}

bool Canvas::event(QEvent* e)
{
    // Beim Tippen gehören auch Tasten mit Menükürzel (Entf, Strg+A, Strg+C …) dem Werkzeug
    if (e->type() == QEvent::ShortcutOverride && tool()->capturesKeyboard() && tool()->releasesShortcut(static_cast<QKeyEvent*>(e)))
        return QWidget::event(e);
    if (e->type() == QEvent::ShortcutOverride
        && (tool()->capturesKeyboard() || tool()->claimsKey(static_cast<QKeyEvent*>(e)))) {
        e->accept();
        return true;
    }
    // Buch: Hinweis am Eselsohr
    if (e->type() == QEvent::ToolTip) {
        auto* help = static_cast<QHelpEvent*>(e);
        // Übersetzte Seite: was im Original geändert wurde, Wort für Wort
        for (const doclang::SourceChange& c : sourceChanges()) {
            if (!viewTransform().mapRect(c.rect).adjusted(-6, -6, 6, 6).contains(help->pos()))
                continue;
            QString html;
            switch (c.kind) {
            case doclang::SourceChange::Kind::Text:
                html = tr("<b>Text im Original geändert</b>") + QStringLiteral("<br>") + doclang::wordDiffHtml(c.before, c.after);
                break;
            case doclang::SourceChange::Kind::Changed:
                html = tr("<b>Im Original geändert</b><br>Lage, Grösse, Format oder Bild");
                break;
            case doclang::SourceChange::Kind::Added:
                html = tr("<b>Neu im Original</b>") + (c.after.isEmpty() ? QString() : QStringLiteral("<br>") + doclang::wordDiffHtml({}, c.after));
                break;
            case doclang::SourceChange::Kind::Removed:
                html = tr("<b>Im Original gelöscht</b>") + (c.before.isEmpty() ? QString() : QStringLiteral("<br>") + doclang::wordDiffHtml(c.before, {}));
                break;
            }
            html += QStringLiteral("<br><i>%1</i>").arg(tr("«Geändertes übersetzen» übernimmt nur diese Stellen; Ihre übrigen Korrekturen bleiben."));
            QToolTip::showText(help->globalPos(), QStringLiteral("<div style=\"max-width:420px\">%1</div>").arg(html), this);
            return true;
        }
        if (const int curl = curlAt(help->pos()); curl >= 0) {
            QToolTip::showText(help->globalPos(), curl == 1 ? tr("Umblättern (Bild ab)") : tr("Zurückblättern (Bild auf)"), this);
            return true;
        }
        // Etikett für Etikett: ein eingesetzter Wert nennt sein Feld
        if (TextObject::mergeRecord().id != 0) {
            const QPointF at = toDoc(help->pos());
            if (const auto* text = dynamic_cast<const TextObject*>(m_editor.objectAt(at, 0.5))) {
                const QString field = text->fieldAt(at);
                if (!field.isEmpty()) {
                    QToolTip::showText(help->globalPos(), tr("Feld: %1").arg(field), this);
                    return true;
                }
            }
        }
        // Link unter der Maus (ROKA 15.12.2026): die oberste Fläche gewinnt
        {
            const QPointF at = toDoc(help->pos());
            QString url;
            for (const hyperlink::Area& a : hyperlink::linkAreas(m_editor.document(), m_editor.currentPageIndex()))
                if (a.quad.containsPoint(at, Qt::OddEvenFill))
                    url = a.url;
            if (!url.isEmpty()) {
                QToolTip::showText(help->globalPos(), tr("Link: %1").arg(hyperlink::displayText(url)), this);
                return true;
            }
        }
    }
    // Tab wechselt sonst den Fokus, statt im Text einen Tabulator zu setzen
    if (e->type() == QEvent::KeyPress && tool()->capturesKeyboard()) {
        auto* key = static_cast<QKeyEvent*>(e);
        if (key->key() == Qt::Key_Tab || key->key() == Qt::Key_Backtab) {
            keyPressEvent(key);
            return true;
        }
    }
    return QWidget::event(e);
}

void Canvas::panBy(const QPointF& delta)
{
    m_origin += delta;
    update();
    emit viewChanged();
}

void Canvas::setHiddenObjects(const QList<NodeId>& ids)
{
    if (m_hidden == ids)
        return;
    m_hidden = ids;
    update();
}

namespace {

constexpr double kTextTab = 9.0; // Kantenlänge der Laschen, px

QPointF textTabPoint(const TextFrameGeometry& f, bool bottom, const QTransform& view)
{
    return (f.transform * view).map(QPointF(f.size.width() / 2.0, bottom ? f.size.height() : 0.0));
}

// Schnittpunkt der Strecke line mit dem Rand von frame, der am nächsten bei near liegt
std::optional<QPointF> frameEdgeHit(const QPolygonF& frame, const QLineF& line, const QPointF& near)
{
    std::optional<QPointF> best;
    for (int i = 0; i < frame.size(); ++i) {
        QPointF hit;
        const QLineF edge(frame[i], frame[(i + 1) % frame.size()]);
        if (line.intersects(edge, &hit) != QLineF::BoundedIntersection)
            continue;
        if (!best || QLineF(hit, near).length() < QLineF(*best, near).length())
            best = hit;
    }
    return best;
}

} // namespace

QList<TextFrameGeometry> Canvas::textChainGeometry(NodeId id) const
{
    const Document& doc = m_editor.document();
    const auto* text = doc.findAs<TextObject>(id);
    if (!text)
        return {};
    QList<NodeId> ids = text->chain();
    if (ids.isEmpty())
        ids = {id};
    QList<TextFrameGeometry> frames;
    for (NodeId member : ids) {
        const auto* t = doc.findAs<TextObject>(member);
        if (!t)
            continue;
        const Page* page = doc.pageOf(member);
        const bool visible = page == &m_editor.currentPage() || page == &doc.masterPage();
        frames << TextFrameGeometry{member,    t->transform(), t->frameSize(), visible, t->baselineGridLines(), t->flowOptions().value(0),
                                    t->growsWithText()};
    }
    return frames;
}

void Canvas::paintTextChain(QPainter& p, const QList<TextFrameGeometry>& frames, std::optional<bool> overflow) const
{
    if (frames.isEmpty() || !Options::instance().flag(QStringLiteral("ws/text/frames/showLinks")))
        return;
    bool overflowing = overflow.value_or(false);
    if (!overflow) {
        const auto* head = m_editor.document().findAs<TextObject>(frames.first().id);
        overflowing = head && head->overflows();
    }
    const QTransform view = viewTransform();
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    // Blaue Pfeile: von Rahmenmitte zu Rahmenmitte, nur zwischen den Rändern
    for (int i = 0; i + 1 < frames.size(); ++i) {
        if (!frames[i].visible || !frames[i + 1].visible)
            continue;
        const QPolygonF from = (frames[i].transform * view).map(QPolygonF(QRectF(QPointF(0, 0), frames[i].size)));
        const QPolygonF to = (frames[i + 1].transform * view).map(QPolygonF(QRectF(QPointF(0, 0), frames[i + 1].size)));
        const QLineF centers(from.boundingRect().center(), to.boundingRect().center());
        const std::optional<QPointF> exit = frameEdgeHit(from, centers, centers.p2());
        const std::optional<QPointF> entry = frameEdgeHit(to, centers, centers.p1());
        if (!exit || !entry)
            continue; // Rahmen überlappen
        const QPointF a = *exit;
        const QPointF b = *entry;
        const double length = std::hypot(b.x() - a.x(), b.y() - a.y());
        if (length < 1.0)
            continue;
        const QPointF d = (b - a) / length;
        const QPointF n(-d.y(), d.x());
        p.setPen(QPen(previewColor(), 1.2));
        p.drawLine(a, b);
        p.setPen(Qt::NoPen);
        p.setBrush(previewColor());
        p.drawPolygon(QPolygonF({b, b - d * 8.0 + n * 3.5, b - d * 8.0 - n * 3.5}));
    }
    // Laschen
    auto tab = [&](const QPointF& c, int glyph) {
        const QRectF box(c.x() - kTextTab / 2, c.y() - kTextTab / 2, kTextTab, kTextTab);
        p.setPen(QPen(QColor(0x30, 0x30, 0x30), 1.0));
        p.setBrush(Qt::white);
        p.drawRect(box);
        p.setPen(QPen(QColor(0x30, 0x30, 0x30), 1.0));
        if (glyph == 1) { // verknüpft: Textzeilen
            for (int k = 0; k < 3; ++k) {
                const double y = box.top() + 2.5 + k * 2.0;
                p.drawLine(QPointF(box.left() + 2, y), QPointF(box.right() - 2, y));
            }
        } else if (glyph == 2) { // Überlauf: Pfeil nach unten
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(0xd0, 0x20, 0x20));
            p.drawPolygon(QPolygonF({QPointF(box.left() + 1.5, box.top() + 2.5), QPointF(box.right() - 1.5, box.top() + 2.5),
                                     QPointF(box.center().x(), box.bottom() - 1.5)}));
        }
    };
    for (int i = 0; i < frames.size(); ++i) {
        if (!frames[i].visible)
            continue;
        const bool last = i + 1 == frames.size();
        tab(textTabPoint(frames[i], false, view), i > 0 ? 1 : 0);
        tab(textTabPoint(frames[i], true, view), !last ? 1 : overflowing ? 2 : 0);
    }
    p.restore();
}

int Canvas::textLinkTabAt(const QPointF& screen, const QList<TextFrameGeometry>& frames) const
{
    if (frames.isEmpty() || !frames.last().visible || !Options::instance().flag(QStringLiteral("ws/text/frames/showLinks")))
        return -1;
    const QPointF d = screen - textTabPoint(frames.last(), true, viewTransform());
    if (std::abs(d.x()) <= kTextTab / 2 + 1 && std::abs(d.y()) <= kTextTab / 2)
        return int(frames.size()) - 1;
    return -1;
}

void Canvas::togglePickTool()
{
    setTool(m_toolId == ToolId::Pick ? m_lastDrawingTool : ToolId::Pick);
}

void Canvas::nudge(int dx, int dy, int scale)
{
    // Verschiebungsabstand der Seite; Super-Schubsen ein Vielfaches, Mikro-Schubsen ein Bruchteil
    double step = m_editor.nudge();
    if (scale > 0)
        step *= std::max(1, Options::instance().integer(QStringLiteral("doc/rulers/super")));
    else if (scale < 0)
        step /= std::max(1, Options::instance().integer(QStringLiteral("doc/rulers/micro")));
    tool()->nudge(QPointF(dx * step, dy * step));
}

void Canvas::keyPressEvent(QKeyEvent* e)
{
    if (tool()->keyPress(e))
        return;
    // Werkzeugtasten (F6, F7, Y …), Leertaste und Schubsen sind Tastaturbefehle (Optionen > Befehle)
    QWidget::keyPressEvent(e);
}

// --- Mehrseitenansicht ---------------------------------------------------------------------------

namespace {

// Dokumentoption aus dem eigenen Dokument (Options hängt evtl. an einem anderen Editor)
QVariant documentOption(const Editor& editor, const QString& key)
{
    const QVariant fallback = Options::instance().defaultValue(key);
    const QJsonValue v = editor.document().masterPage().options().value(key);
    if (v.isUndefined())
        return fallback;
    QVariant result = v.toVariant();
    if (fallback.isValid())
        result.convert(fallback.metaType());
    return result;
}

} // namespace

// --- Buchansicht (ROKA 30.11.) -------------------------------------------------------------------
//
// Das Dokument liegt wie ein Büchlein auf dem Tisch: zuerst nur die Titelseite (rechts), dann Doppelseiten 2|3, 4|5 …,
// die Rückseite allein links. Ein Eselsohr unten rechts blättert vor, unten links zurück; das Blatt dreht sich dabei
// um den Rücken. Beide Seiten einer Doppelseite sind bearbeitbar; Objekte über den Bund erscheinen auf beiden Seiten.

namespace {

const QColor kPaper(0xfd, 0xfc, 0xf9);

// Tisch unter dem Büchlein: Oberfläche, im dunklen Schema dunkel
QBrush tableBrush(const QRectF& area)
{
    QLinearGradient g(area.topLeft(), area.bottomLeft());
    g.setColorAt(0, theme::pick(QColor(0xdc, 0xd7, 0xcf), QColor(0x45, 0x43, 0x40)));
    g.setColorAt(1, theme::pick(QColor(0xcc, 0xc5, 0xb9), QColor(0x36, 0x34, 0x31)));
    return g;
}

double easeInOut(double t)
{
    return t < 0.5 ? 4 * t * t * t : 1 - std::pow(-2 * t + 2, 3) / 2;
}

} // namespace

namespace {

// Nur die geschlossenen Teilpfade (Ende = Anfang) eines Pfads
QPainterPath closedSubpaths(const QPainterPath& path)
{
    QPainterPath out;
    out.setFillRule(path.fillRule());
    int start = -1;
    auto flush = [&](int begin, int end) { // Elemente [begin, end)
        if (begin < 0 || end - begin < 3)
            return;
        const QPointF first(path.elementAt(begin).x, path.elementAt(begin).y);
        const QPointF last(path.elementAt(end - 1).x, path.elementAt(end - 1).y);
        if (QLineF(first, last).length() > 1e-6)
            return;
        QPainterPath sub;
        sub.moveTo(first);
        for (int i = begin + 1; i < end; ++i) {
            const QPainterPath::Element e = path.elementAt(i);
            if (e.type == QPainterPath::CurveToElement && i + 2 < end) {
                const QPainterPath::Element c2 = path.elementAt(i + 1), to = path.elementAt(i + 2);
                sub.cubicTo(QPointF(e.x, e.y), QPointF(c2.x, c2.y), QPointF(to.x, to.y));
                i += 2;
            } else {
                sub.lineTo(QPointF(e.x, e.y));
            }
        }
        sub.closeSubpath();
        out.addPath(sub);
    };
    for (int i = 0; i < path.elementCount(); ++i) {
        if (path.elementAt(i).type == QPainterPath::MoveToElement) {
            flush(start, i);
            start = i;
        }
    }
    flush(start, path.elementCount());
    return out;
}

} // namespace

bool Canvas::bookView() const
{
    return documentOption(m_editor, QStringLiteral("doc/layout/book")).toBool();
}

bool Canvas::spreadsDocument() const
{
    return bookView() || documentOption(m_editor, QStringLiteral("doc/layout/spreads")).toBool();
}

void Canvas::setBookView(bool on)
{
    if (on != bookView()) {
        // Gehört zum Dokument (wird mitgespeichert), ist aber eine Ansicht: kein Rückgängig-Schritt
        const QString key = QStringLiteral("doc/layout/book");
        QJsonObject options = m_editor.document().masterPage().options();
        if (on) {
            options.insert(key, true);
            options.insert(QStringLiteral("doc/layout/spreads"), true); // bleibt, auch wenn die Ansicht wechselt
            options.remove(QStringLiteral("doc/layout/multiPage")); // schliessen sich aus
        } else {
            options.remove(key);
        }
        Transaction tx(m_editor.document(), tr("Buchansicht"));
        tx.modify<Page>(m_editor.document().masterPage().id(), [&options](Page& p) { p.setOptions(options); });
        tx.commitWithoutUndo();
    }
    m_curlHover[0] = m_curlHover[1] = 0.0;
    syncLayoutOrigin();
    setPageSelected(false);
    fitPage();
}

std::pair<int, int> Canvas::spreadOf(int index) const
{
    const int count = m_editor.document().pageCount();
    if (index < 0 || index >= count)
        return {-1, -1};
    if (index == 0)
        return {-1, 0}; // Titelseite allein rechts
    const int left = index % 2 == 1 ? index : index - 1;
    return {left, left + 1 < count ? left + 1 : -1};
}

std::optional<std::pair<int, double>> Canvas::bookPartner(int index) const
{
    const auto [left, right] = spreadOf(index);
    const double width = m_editor.document().page(std::max(0, index)).size().width();
    if (index == left && right >= 0)
        return std::pair{right, width};
    if (index == right && left >= 0)
        return std::pair{left, -width};
    return std::nullopt;
}

void Canvas::flipPage(int direction, bool animate)
{
    if (m_flip || !bookView() || direction == 0)
        return;
    const int count = m_editor.document().pageCount();
    const auto [left, right] = spreadOf(m_editor.currentPageIndex());
    // Erste Seite der nächsten bzw. vorigen Doppelseite
    int target = direction > 0 ? (right >= 0 ? right + 1 : count) : (left >= 0 ? left - 1 : -1);
    if (target < 0 || target >= count)
        return;
    const auto [toLeft, toRight] = spreadOf(target);
    const QSizeF size = m_editor.currentPage().size();
    const double w = size.width() * m_zoom;
    // Der Rücken bleibt am Bildschirm stehen
    const bool currentIsLeft = m_editor.currentPageIndex() == left;
    const double spine = m_origin.x() + (currentIsLeft ? w : 0.0);
    const int targetCurrent = toRight >= 0 ? toRight : toLeft;
    auto finish = [this, spine, w, toRight, targetCurrent] {
        m_flip.reset();
        m_origin.setX(toRight >= 0 ? spine : spine - w);
        m_lastBookPage = targetCurrent;
        m_editor.setCurrentPageIndex(targetCurrent);
        update();
        emit viewChanged();
    };
    if (!animate || !isVisible()) {
        finish();
        return;
    }
    // Bilder der Seiten in Bildschirmauflösung: was gerade aufliegt und was danach aufliegt
    const double dpr = devicePixelRatioF();
    auto snapshot = [&](int index) {
        if (index < 0)
            return QImage();
        QImage image((size * m_zoom * dpr).toSize().expandedTo(QSize(1, 1)), QImage::Format_ARGB32_Premultiplied);
        image.fill(kPaper);
        QPainter q(&image);
        renderPage(q, index, m_zoom * dpr, QPointF(0, 0), true);
        q.end();
        image.setDevicePixelRatio(dpr);
        return image;
    };
    Flip flip;
    flip.direction = direction;
    flip.spine = spine;
    flip.top = m_origin.y();
    flip.size = size * m_zoom;
    flip.fromLeft = snapshot(left);
    flip.fromRight = snapshot(right);
    flip.toLeft = snapshot(toLeft);
    flip.toRight = snapshot(toRight);
    m_flip = std::move(flip);
    if (!m_flipAnimation) {
        m_flipAnimation = new QVariantAnimation(this);
        m_flipAnimation->setDuration(520);
        m_flipAnimation->setStartValue(0.0);
        m_flipAnimation->setEndValue(1.0);
    }
    m_flipAnimation->disconnect(this);
    connect(m_flipAnimation, &QVariantAnimation::valueChanged, this, [this](const QVariant& v) {
        if (m_flip) {
            m_flip->t = v.toDouble();
            update();
        }
    });
    connect(m_flipAnimation, &QVariantAnimation::finished, this, finish);
    m_curlHover[0] = m_curlHover[1] = 0.0;
    m_flipAnimation->start();
}

void Canvas::paintBookTable(QPainter& p) const
{
    p.fillRect(rect(), tableBrush(rect()));
}

void Canvas::paintBookShadow(QPainter& p, const QRectF& spread) const
{
    // Weicher Schatten unter dem Buch (Licht von links oben)
    p.save();
    p.setPen(Qt::NoPen);
    for (int i = 10; i >= 1; --i) {
        const double grow = i * 1.6;
        p.setBrush(QColor(60, 48, 35, 7));
        p.drawRoundedRect(spread.adjusted(-grow, -grow, grow, grow).translated(4 + i * 0.5, 7 + i * 0.7), grow, grow);
    }
    p.restore();
}

void Canvas::paintBookDecor(QPainter& p, const QRectF& pageRect, bool curls)
{
    const int count = m_editor.document().pageCount();
    const int current = m_editor.currentPageIndex();
    const auto [left, right] = spreadOf(current);
    const double w = pageRect.width();
    const QRectF leftRect = current == left ? pageRect : pageRect.translated(-w, 0);
    const QRectF rightRect = current == right ? pageRect : pageRect.translated(w, 0);
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    // Buchblock: Kanten der Blätter links (schon gelesen) und rechts (noch vor einem)
    auto edges = [&](const QRectF& r, bool outerLeft, int pages) {
        const int lines = std::clamp((pages + 1) / 2, 0, 7);
        for (int i = 1; i <= lines; ++i) {
            const double x = outerLeft ? r.left() - i * 1.7 : r.right() + i * 1.7;
            p.setPen(QPen(i % 2 ? QColor(0xe9, 0xe5, 0xdc) : QColor(0xf7, 0xf5, 0xf0), 1.7));
            p.drawLine(QPointF(x, r.top() + i * 0.9), QPointF(x, r.bottom() + i * 0.9));
        }
    };
    if (left >= 0)
        edges(leftRect, true, left);
    if (right >= 0)
        edges(rightRect, false, count - 1 - right);
    else if (left >= 0)
        edges(leftRect, true, 0);
    // Bund: Schatten zur Mitte hin (nur am Bildschirm)
    const double gutter = std::clamp(w * 0.07, 10.0, 70.0);
    if (left >= 0 && right >= 0) {
        QLinearGradient l(QPointF(leftRect.right() - gutter, 0), QPointF(leftRect.right(), 0));
        l.setColorAt(0, QColor(0, 0, 0, 0));
        l.setColorAt(0.75, QColor(0, 0, 0, 14));
        l.setColorAt(1, QColor(0, 0, 0, 46));
        p.fillRect(QRectF(leftRect.right() - gutter, leftRect.top(), gutter, leftRect.height()), l);
        QLinearGradient r(QPointF(rightRect.left(), 0), QPointF(rightRect.left() + gutter * 0.6, 0));
        r.setColorAt(0, QColor(0, 0, 0, 34));
        r.setColorAt(0.35, QColor(0, 0, 0, 10));
        r.setColorAt(1, QColor(0, 0, 0, 0));
        p.fillRect(QRectF(rightRect.left(), rightRect.top(), gutter * 0.6, rightRect.height()), r);
    } else if (right >= 0) {
        // Titelseite: Falz des Umschlags links
        QLinearGradient c(QPointF(rightRect.left(), 0), QPointF(rightRect.left() + gutter * 0.45, 0));
        c.setColorAt(0, QColor(0, 0, 0, 40));
        c.setColorAt(0.25, QColor(255, 255, 255, 30));
        c.setColorAt(1, QColor(0, 0, 0, 0));
        p.fillRect(QRectF(rightRect.left(), rightRect.top(), gutter * 0.45, rightRect.height()), c);
    }
    p.restore();
    // Eselsohren: rechts vor, links zurück
    const bool forward = curls && right >= 0 && right + 1 < count;
    const bool back = curls && left >= 0;
    if (forward)
        paintCurl(p, rightRect, false, m_curlHover[1]);
    if (back)
        paintCurl(p, leftRect, true, m_curlHover[0]);
}

double Canvas::curlSize(double hover) const
{
    const QSizeF size = m_editor.currentPage().size() * m_zoom;
    const double base = std::clamp(std::min(size.width(), size.height()) * 0.055, 18.0, 40.0);
    return base * (1.0 + 0.85 * hover);
}

void Canvas::paintCurl(QPainter& p, const QRectF& page, bool leftSide, double hover)
{
    // Eselsohr wie bei einem echten Büchlein: die Ecke ist umgeschlagen. Darunter kommt das Papier der nächsten Seite
    // zum Vorschein (im Schatten der Klappe), die Klappe zeigt die Rückseite des Blatts: hell an der Falz, zur
    // gerundeten Spitze hin wärmer, mit Lichtkante an der Falz und weichem Schatten auf der Seite.
    const double s = curlSize(hover);
    const double sx = leftSide ? 1.0 : -1.0; // Richtung ins Blatt hinein
    const QPointF c = leftSide ? page.bottomLeft() : page.bottomRight();
    const QPointF a(c.x() + sx * s, c.y()); // Falz unten
    const QPointF b(c.x(), c.y() - s);      // Falz an der Aussenkante
    const QPointF tip(c.x() + sx * s, c.y() - s);
    const double round = s * 0.18;
    // Klappe: Dreieck a, Spitze, b mit gerundeter Spitze
    QPainterPath flap;
    flap.moveTo(a);
    flap.lineTo(tip + QPointF(0, round));
    flap.quadTo(tip, tip + QPointF(-sx * round, 0));
    flap.lineTo(b);
    flap.closeSubpath();
    QPainterPath corner;
    corner.moveTo(a);
    corner.lineTo(c);
    corner.lineTo(b);
    corner.closeSubpath();
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    // 1. Darunter: die nächste Seite, zur Falz hin im Schatten der angehobenen Klappe
    p.fillPath(corner, QColor(0xee, 0xea, 0xe1));
    const QPointF fold = (a + b) / 2.0;
    QLinearGradient under(fold, c);
    under.setColorAt(0, QColor(60, 45, 30, 70));
    under.setColorAt(0.45, QColor(60, 45, 30, 18));
    under.setColorAt(1, QColor(60, 45, 30, 0));
    p.fillPath(corner, under);
    // 2. Weicher Schatten der Klappe auf der Seite (nur ausserhalb der Klappe, innerhalb der Seite)
    {
        QPainterPath area;
        area.addRect(page);
        p.save();
        p.setClipPath(area.subtracted(flap).subtracted(corner));
        QPainterPath edges;
        edges.moveTo(a);
        edges.lineTo(tip + QPointF(0, round));
        edges.quadTo(tip, tip + QPointF(-sx * round, 0));
        edges.lineTo(b);
        p.setBrush(Qt::NoBrush);
        for (int i = 6; i >= 1; --i) {
            p.setPen(QPen(QColor(40, 30, 20, 12 + (6 - i) * 4), i * 1.7, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            p.drawPath(edges.translated(sx * 0.8, -0.8));
        }
        p.restore();
    }
    // 3. Klappe: Rückseite des Papiers
    QLinearGradient back(fold, tip);
    back.setColorAt(0, QColor(0xff, 0xff, 0xfe));
    back.setColorAt(0.55, hover > 0.01 ? QColor(0xf1, 0xf4, 0xf9) : QColor(0xf4, 0xf1, 0xea));
    back.setColorAt(1, QColor(0xd2, 0xc8, 0xb6));
    p.fillPath(flap, back);
    // feine Wölbung: Glanz entlang der Falz, Kante zur Seite
    QLinearGradient shine(fold, fold + (tip - fold) * 0.35);
    shine.setColorAt(0, QColor(255, 255, 255, 150));
    shine.setColorAt(1, QColor(255, 255, 255, 0));
    p.fillPath(flap, shine);
    p.setPen(QPen(QColor(140, 124, 100, 200), 0.9));
    p.setBrush(Qt::NoBrush);
    p.drawPath(flap);
    p.setPen(QPen(QColor(255, 255, 255, 230), 1.1, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(a + (b - a) * 0.04, b + (a - b) * 0.04);
    // 4. Unter der Maus: kleiner Pfeil in Blätterrichtung
    if (hover > 0.25) {
        const int alpha = int(255 * std::min(1.0, (hover - 0.25) / 0.5));
        const QPointF m = tip + (fold - tip) * 0.42;
        const double h = s * 0.14;
        p.setPen(QPen(QColor(0x2f, 0x6f, 0xcf, alpha), std::max(1.6, s * 0.045), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        const double dir = leftSide ? 1.0 : -1.0; // rechts «›» (weiter), links «‹» (zurück)
        p.drawPolyline(QPolygonF{m + QPointF(dir * h * 0.5, -h), m + QPointF(-dir * h * 0.5, 0), m + QPointF(dir * h * 0.5, h)});
    }
    p.restore();
}

int Canvas::curlAt(const QPointF& pos) const
{
    if (!bookView() || m_flip || multiPageView())
        return -1;
    const QRectF pageRect = viewTransform().mapRect(QRectF(QPointF(0, 0), m_editor.currentPage().size()));
    const int count = m_editor.document().pageCount();
    const int current = m_editor.currentPageIndex();
    const auto [left, right] = spreadOf(current);
    const double w = pageRect.width();
    const QRectF leftRect = current == left ? pageRect : pageRect.translated(-w, 0);
    const QRectF rightRect = current == right ? pageRect : pageRect.translated(w, 0);
    const double reach = curlSize(1.0) * 1.15;
    // Dreieck an der Ecke (etwas grosszügiger als das sichtbare Eselsohr)
    auto inCorner = [&](const QPointF& corner, bool leftSide) {
        const double dx = leftSide ? pos.x() - corner.x() : corner.x() - pos.x();
        const double dy = corner.y() - pos.y();
        return dx >= -4 && dy >= -4 && dx + dy <= reach;
    };
    if (right >= 0 && right + 1 < count && inCorner(rightRect.bottomRight(), false))
        return 1;
    if (left >= 0 && inCorner(leftRect.bottomLeft(), true))
        return 0;
    return -1;
}

void Canvas::setCurlHover(int side)
{
    // Weiches Anheben des Eselsohrs unter der Maus
    for (int i = 0; i < 2; ++i) {
        const double target = i == side ? 1.0 : 0.0;
        if (std::abs(m_curlHover[i] - target) < 1e-3)
            continue;
        if (!m_curlAnimation[i]) {
            m_curlAnimation[i] = new QVariantAnimation(this);
            m_curlAnimation[i]->setDuration(160);
            m_curlAnimation[i]->setEasingCurve(QEasingCurve::OutCubic);
            connect(m_curlAnimation[i], &QVariantAnimation::valueChanged, this, [this, i](const QVariant& v) {
                m_curlHover[i] = v.toDouble();
                update();
            });
        }
        if (m_curlAnimation[i]->endValue().toDouble() == target && m_curlAnimation[i]->state() == QAbstractAnimation::Running)
            continue;
        m_curlAnimation[i]->stop();
        m_curlAnimation[i]->setStartValue(m_curlHover[i]);
        m_curlAnimation[i]->setEndValue(target);
        m_curlAnimation[i]->start();
    }
    if (side >= 0 && !m_curlCursor) {
        m_curlCursor = true;
        m_cursorBeforeCurl = cursor();
        setCursor(Qt::PointingHandCursor);
    } else if (side < 0 && m_curlCursor) {
        m_curlCursor = false;
        setCursor(m_cursorBeforeCurl);
    }
}

void Canvas::paintFlip(QPainter& p)
{
    const Flip& f = *m_flip;
    const double t = easeInOut(std::clamp(f.t, 0.0, 1.0));
    const double w = f.size.width(), h = f.size.height();
    const QRectF leftRect(f.spine - w, f.top, w, h);
    const QRectF rightRect(f.spine, f.top, w, h);
    paintBookTable(p);
    const bool forward = f.direction > 0;
    // Was liegen bleibt bzw. darunter zum Vorschein kommt; nur darunter Schatten (das Blatt wirft seinen eigenen)
    const QImage& staticLeft = forward ? f.fromLeft : f.toLeft;
    const QImage& staticRight = forward ? f.toRight : f.fromRight;
    QRectF lying;
    auto unite = [&lying](const QRectF& r) { lying = lying.isNull() ? r : lying.united(r); };
    if (!staticLeft.isNull())
        unite(leftRect);
    if (!staticRight.isNull())
        unite(rightRect);
    if (!lying.isNull())
        paintBookShadow(p, lying);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    if (!staticLeft.isNull())
        p.drawImage(leftRect, staticLeft);
    if (!staticRight.isNull())
        p.drawImage(rightRect, staticRight);
    // Das drehende Blatt: erst die Vorderseite, die sich zum Rücken hin verkürzt, dann die Rückseite auf der anderen Seite
    const double phase = std::cos(t * std::numbers::pi);
    const double width = std::abs(phase) * w;
    const double lift = 1.0 + 0.05 * std::sin(t * std::numbers::pi); // hebt sich zur Mitte hin an
    const bool firstHalf = phase > 0;
    const QImage& face = forward ? (firstHalf ? f.fromRight : f.toLeft) : (firstHalf ? f.fromLeft : f.toRight);
    const bool onRight = forward ? firstHalf : !firstHalf;
    const QRectF sheet(onRight ? f.spine : f.spine - width, f.top - h * (lift - 1) / 2, width, h * lift);
    // Schatten des Blatts auf die darunterliegende Seite
    if (width > 1) {
        const double reach = (1.0 - std::abs(phase)) * w * 0.35 + 8;
        const QRectF under = onRight ? QRectF(sheet.right(), f.top, reach, h) : QRectF(sheet.left() - reach, f.top, reach, h);
        QLinearGradient g(onRight ? under.topLeft() : under.topRight(), onRight ? under.topRight() : under.topLeft());
        g.setColorAt(0, QColor(0, 0, 0, int(70 * (1 - std::abs(phase)) + 15)));
        g.setColorAt(1, QColor(0, 0, 0, 0));
        p.fillRect(under, g);
    }
    if (width > 0.5) {
        if (!face.isNull())
            p.drawImage(sheet, face);
        else
            p.fillRect(sheet, kPaper);
        // Je steiler das Blatt steht, desto dunkler
        QLinearGradient shade(onRight ? sheet.topLeft() : sheet.topRight(), onRight ? sheet.topRight() : sheet.topLeft());
        const int dark = int(110 * (1 - std::abs(phase)));
        shade.setColorAt(0, QColor(0, 0, 0, dark));
        shade.setColorAt(1, QColor(0, 0, 0, dark / 3));
        p.fillRect(sheet, shade);
        p.setPen(QPen(QColor(120, 108, 92, 90), 1));
        p.setBrush(Qt::NoBrush);
        p.drawRect(sheet);
    }
}

bool Canvas::multiPageView() const
{
    return documentOption(m_editor, QStringLiteral("doc/layout/multiPage")).toBool();
}

void Canvas::setMultiPageView(bool on)
{
    if (on != multiPageView()) {
        // Wird mit dem Dokument gespeichert, ist aber nur eine Ansicht: kein Rückgängig-Schritt, und
        // das Dokument gilt deswegen nicht als geändert
        const QString key = QStringLiteral("doc/layout/multiPage");
        QJsonObject options = m_editor.document().masterPage().options();
        if (on == Options::instance().defaultValue(key).toBool())
            options.remove(key);
        else
            options.insert(key, on);
        if (on)
            options.remove(QStringLiteral("doc/layout/book")); // Buch- und Mehrseitenansicht schliessen sich aus
        Transaction tx(m_editor.document(), tr("Mehrseitenansicht"));
        tx.modify<Page>(m_editor.document().masterPage().id(), [&options](Page& p) { p.setOptions(options); });
        tx.commitWithoutUndo();
    }
    syncLayoutOrigin();
    setPageSelected(false);
    if (on)
        fitAllPages();
    else
        fitPage();
}

QList<QRectF> Canvas::pageLayout() const
{
    const Document& doc = m_editor.document();
    QList<QSizeF> sizes;
    for (int i = 0; i < doc.pageCount(); ++i)
        sizes.append(doc.page(i).size());
    if (!multiPageView()) {
        QList<QRectF> result;
        for (const QSizeF& s : sizes)
            result.append(QRectF(QPointF(0, 0), s));
        return result;
    }
    auto option = [this](const char* key) { return documentOption(m_editor, QLatin1String(key)); };
    pagelayout::Settings s;
    s.arrangement = pagelayout::Arrangement(std::clamp(option("doc/layout/multiArrangement").toInt(), 0, 2));
    s.columns = std::max(1, option("doc/layout/multiColumns").toInt());
    s.spacing = std::max(0.0, option("doc/layout/multiSpacing").toDouble());
    s.facing = option("doc/layout/facing").toBool();
    s.startRight = option("doc/layout/startOn").toInt() == 1;
    return pagelayout::arrange(sizes, s);
}

QRectF Canvas::pageRect(int index) const
{
    const QList<QRectF> layout = pageLayout();
    if (index < 0 || index >= layout.size())
        return {};
    return layout[index].translated(-layout.value(m_editor.currentPageIndex()).topLeft());
}

int Canvas::pageAt(const QPointF& screen) const
{
    const QPointF doc = toDoc(screen);
    if (!multiPageView())
        return QRectF(QPointF(0, 0), m_editor.currentPage().size()).contains(doc) ? m_editor.currentPageIndex() : -1;
    const QList<QRectF> layout = pageLayout();
    const QPointF base = layout.value(m_editor.currentPageIndex()).topLeft();
    for (int i = 0; i < layout.size(); ++i) {
        if (layout[i].translated(-base).contains(doc))
            return i;
    }
    return -1;
}

namespace {


// Griffpunkte einer Seite im Uhrzeigersinn ab oben links
std::array<QPointF, 8> handlePoints(const QRectF& r)
{
    return {r.topLeft(), QPointF(r.center().x(), r.top()), r.topRight(), QPointF(r.right(), r.center().y()),
            r.bottomRight(), QPointF(r.center().x(), r.bottom()), r.bottomLeft(), QPointF(r.left(), r.center().y())};
}

} // namespace

QRectF Canvas::labelRectAbove(const QRectF& page) const
{
    // Namensfeld im Abstand über der Seite; ist der Abstand am Bildschirm zu klein, keines
    const double gap = std::max(0.0, documentOption(m_editor, QStringLiteral("doc/layout/multiSpacing")).toDouble()) * m_zoom;
    const double height = std::min(16.0, gap - 2.0);
    if (height < 7.0)
        return {};
    return QRectF(page.left(), page.top() - height - 1.0, std::max(page.width(), 60.0), height);
}

QRectF Canvas::pageLabelRect(int index) const
{
    if (!multiPageView() || index < 0 || index >= m_editor.document().pageCount())
        return {};
    return labelRectAbove(viewTransform().mapRect(pageRect(index)));
}

int Canvas::pageLabelAt(const QPointF& screen) const
{
    if (!multiPageView())
        return -1;
    const QList<QRectF> layout = pageLayout();
    const QPointF base = layout.value(m_editor.currentPageIndex()).topLeft();
    for (int i = 0; i < layout.size(); ++i) {
        const QRectF label = labelRectAbove(viewTransform().mapRect(layout[i].translated(-base)));
        if (!label.isEmpty() && label.contains(screen))
            return i;
    }
    return -1;
}

QString Canvas::pageTitle(int index) const
{
    const Page& page = m_editor.document().page(index);
    if (page.name().isEmpty())
        return tr("Seite %1").arg(index + 1);
    return tr("%1: %2").arg(index + 1).arg(page.name());
}

void Canvas::fitAllPages()
{
    const QList<QRectF> layout = pageLayout();
    QRectF all;
    for (const QRectF& r : layout)
        all = all.isNull() ? r : all.united(r);
    all.translate(-layout.value(m_editor.currentPageIndex()).topLeft());
    const double margin = std::max(all.width(), all.height()) * 0.03;
    zoomToRect(all.adjusted(-margin, -2 * margin, margin, margin));
}

void Canvas::setPageSelected(bool on)
{
    if (m_pageSelected == on)
        return;
    m_pageSelected = on;
    update();
}

int Canvas::pageHandleAt(const QPointF& screen) const
{
    if (!m_pageSelected || !multiPageView())
        return -1;
    const auto points = handlePoints(viewTransform().mapRect(QRectF(QPointF(0, 0), m_editor.currentPage().size())));
    for (int i = 0; i < 8; ++i) {
        if (std::abs(points[i].x() - screen.x()) <= 5 && std::abs(points[i].y() - screen.y()) <= 5)
            return i;
    }
    return -1;
}

QRectF Canvas::draggedPageRect(const QPointF& doc, Qt::KeyboardModifiers mods) const
{
    QRectF r(QPointF(0, 0), m_editor.currentPage().size());
    const QPointF d = doc - m_pageDragStart;
    const int h = m_pageHandle;
    // Umschalt: gegenüberliegende Kante spiegelbildlich mit (Seite bleibt mittig)
    const bool sym = mods & Qt::ShiftModifier;
    if (h == 0 || h == 6 || h == 7) {
        r.setLeft(r.left() + d.x());
        if (sym)
            r.setRight(r.right() - d.x());
    }
    if (h == 2 || h == 3 || h == 4) {
        r.setRight(r.right() + d.x());
        if (sym)
            r.setLeft(r.left() - d.x());
    }
    if (h == 0 || h == 1 || h == 2) {
        r.setTop(r.top() + d.y());
        if (sym)
            r.setBottom(r.bottom() - d.y());
    }
    if (h == 4 || h == 5 || h == 6) {
        r.setBottom(r.bottom() + d.y());
        if (sym)
            r.setTop(r.top() - d.y());
    }
    r = r.normalized();
    if (r.width() < 1.0)
        r.setWidth(1.0);
    if (r.height() < 1.0)
        r.setHeight(1.0);
    return r;
}

void Canvas::syncLayoutOrigin()
{
    const bool multi = multiPageView();
    const QPointF offset = multi ? pageLayout().value(m_editor.currentPageIndex()).topLeft() : QPointF();
    if (multi && m_layoutMulti && offset != m_layoutOffset) {
        m_origin += (offset - m_layoutOffset) * m_zoom;
        emit viewChanged();
    }
    m_layoutMulti = multi;
    m_layoutOffset = offset;
    if (!multi)
        m_pageSelected = false;
}

void Canvas::paintOtherPages(QPainter& p, const QList<QRectF>& layout) const
{
    const Document& doc = m_editor.document();
    const int current = m_editor.currentPageIndex();
    const QPointF base = layout.value(current).topLeft();
    const bool border = Options::instance().flag(QStringLiteral("doc/page/showBorder"));
    const bool draft = viewMode() != ViewMode::Enhanced;
    for (int i = 0; i < layout.size() && i < doc.pageCount(); ++i) {
        if (i == current)
            continue;
        const Page& page = doc.page(i);
        const QPointF delta = (layout[i].topLeft() - base) * m_zoom;
        const QRectF local = viewTransform().mapRect(QRectF(QPointF(0, 0), page.size()));
        const QRectF screenRect = local.translated(delta);
        if (!screenRect.adjusted(-8, -24, 8, 8).intersects(QRectF(rect())))
            continue;
        if (border)
            p.fillRect(screenRect.translated(4, 4), pageShadowColor());
        p.save();
        p.translate(delta);
        paintBackground(p, local);
        p.setRenderHint(QPainter::Antialiasing, !draft);
        const TextObject::FieldScope fields(i + 1, doc.pageCount());
        paintPage(p, doc.masterPage());
        paintPage(p, page);
        p.restore();
        if (border) {
            p.setPen(QPen(pageBorderColor(), 1));
            p.setBrush(Qt::NoBrush);
            p.drawRect(screenRect);
        }
    }
}

void Canvas::paintPageLabels(QPainter& p, const QList<QRectF>& layout) const
{
    const int current = m_editor.currentPageIndex();
    const QPointF base = layout.value(current).topLeft();
    p.save();
    QFont f = font();
    f.setPointSizeF(std::max(6.0, f.pointSizeF() * 0.9));
    p.setFont(f);
    for (int i = 0; i < layout.size(); ++i) {
        const QRectF page = viewTransform().mapRect(layout[i].translated(-base));
        const QRectF label = labelRectAbove(page);
        if (label.isEmpty() || !label.intersects(QRectF(rect())))
            continue;
        const bool isCurrent = i == current;
        if (isCurrent && m_pageSelected) {
            p.fillRect(label, theme::pick(QColor(0xd6, 0xe6, 0xfa), QColor(0x34, 0x44, 0x5c)));
            p.setPen(QPen(previewColor(), 1));
            p.setBrush(Qt::NoBrush);
            p.drawRect(page);
        }
        p.setPen(isCurrent ? previewColor() : theme::pick(QColor(0x70, 0x70, 0x70), QColor(0xb4, 0xb9, 0xc0)));
        const QString text = p.fontMetrics().elidedText(pageTitle(i), Qt::ElideRight, int(label.width()) - 4);
        p.drawText(label.adjusted(2, 0, -2, 0), Qt::AlignLeft | Qt::AlignVCenter, text);
    }
    // Griffe der markierten Seite
    if (m_pageSelected) {
        const auto points = handlePoints(viewTransform().mapRect(QRectF(QPointF(0, 0), m_editor.currentPage().size())));
        p.setPen(QPen(previewColor(), 1));
        p.setBrush(Qt::white);
        for (const QPointF& pt : points)
            p.drawRect(QRectF(pt - QPointF(3.5, 3.5), QSizeF(7, 7)));
    }
    p.restore();
}

bool Canvas::keepsCurrentPage(const QPointF& screen) const
{
    if (!m_editor.selection().isEmpty()) {
        const QRectF b = viewTransform().mapRect(m_editor.selectionBounds()).adjusted(-12, -12, 12, 12);
        if (b.contains(screen))
            return true;
    }
    const DrawObject* o = m_editor.objectAt(toDoc(screen), pixelsToDoc(3));
    return o && m_editor.document().pageOf(o->id()) == &m_editor.currentPage();
}

bool Canvas::pageHasObjectAt(int page, const QPointF& point, double tolerance) const
{
    const Document& doc = m_editor.document();
    if (page < 0 || page >= doc.pageCount())
        return false;
    const Page& p = doc.page(page);
    for (int l = 0; l < p.childCount(); ++l) {
        const auto* layer = node_cast<Layer>(p.child(l));
        if (!layer || !layer->visible() || layer->locked())
            continue;
        for (int i = 0; i < layer->childCount(); ++i)
            if (const auto* o = node_cast<DrawObject>(layer->child(i)); o && !o->hidden() && o->hitTest(point, tolerance, false))
                return true;
    }
    return false;
}

void Canvas::moveSelectionToPageUnderIt(std::size_t undoMark)
{
    if (m_editor.selection().isEmpty())
        return;
    const QList<QRectF> layout = pageLayout();
    const int current = m_editor.currentPageIndex();
    const QPointF base = layout.value(current).topLeft();
    const QPointF center = m_editor.selectionBounds().center() + base;
    int target = -1;
    for (int i = 0; i < layout.size(); ++i) {
        if (layout[i].contains(center))
            target = i;
    }
    if (target < 0 || target == current)
        return;
    Document& doc = m_editor.document();
    const QString label = doc.undoText();
    if (m_editor.moveObjectsToPage(m_editor.selection(), target, base - layout[target].topLeft(), label))
        doc.mergeUndo(undoMark, label);
}

// --- 3D-Objekte ------------------------------------------------------------------------------

void Canvas::set3DPreview(NodeId id, const std::optional<d3::Scene>& scene, bool interactive)
{
    if (scene)
        m_3dPreview.insert(id, *scene);
    else
        m_3dPreview.remove(id);
    m_3dInteractive = scene && interactive;
    update();
}

const d3::Scene* Canvas::preview3D(NodeId id) const
{
    const auto it = m_3dPreview.constFind(id);
    return it == m_3dPreview.constEnd() ? nullptr : &*it;
}

bool Canvas::rendering3D(int* done, int* total) const
{
    int d = 0, t = 0;
    for (const auto& [a, b] : std::as_const(m_3dProgress)) {
        d += a;
        t += b;
    }
    if (done)
        *done = d;
    if (total)
        *total = t;
    return t > 0 && d < t;
}

namespace {

bool needsBackdrop(const d3::Scene& scene)
{
    for (const d3::Body& b : scene.bodies)
        for (const d3::Part& p : b.parts)
            if (p.material.transparency > 0.0 || p.material.reflection > 0.0)
                return true;
    return false;
}

// Gerät des Malers: Bild, Drucker oder Vektorformat (PDF, SVG, EPS/DXF über VectorRecorder)
output3d::Device deviceOf(const QPainter& p)
{
    const QPaintEngine* engine = p.paintEngine();
    switch (engine ? engine->type() : QPaintEngine::Raster) {
    case QPaintEngine::Raster: return output3d::Device::Image;
    case QPaintEngine::Pdf:
    case QPaintEngine::SVG:
    case QPaintEngine::Picture:
    case QPaintEngine::User: return output3d::Device::Vector;
    default: return output3d::Device::Printer;
    }
}

} // namespace

QByteArray Canvas::sceneKey3D(const Object3D& o, const d3::Scene& scene, bool preview) const
{
    // Für Objekte im Dokument gemerkt bis zur nächsten Änderung (grosse Profile, z. B. Text, kosten sonst bei jedem
    // Neuzeichnen). Ohne die Ausgabeeinstellungen: sie ändern das Bild auf dem Bildschirm nicht.
    QByteArray key;
    const bool inDocument = !preview && o.id() != InvalidNodeId && m_editor.document().find(o.id()) == &o;
    if (inDocument)
        key = m_3dSceneKeys.value(o.id());
    if (key.isEmpty()) {
        QJsonObject json = scene.toJson();
        json.remove(QStringLiteral("output"));
        key = QCryptographicHash::hash(QJsonDocument(json).toJson(QJsonDocument::Compact), QCryptographicHash::Md5);
        if (inDocument)
            m_3dSceneKeys.insert(o.id(), key);
    }
    return key;
}

Canvas::Backdrop3D Canvas::backdrop3D(const Object3D& o, const QRectF& area, double r, bool output) const
{
    // Was darunter liegt (Glas bricht es, Spiegel zeigen es), gröber gerastert; die Ausgabe feiner als der Bildschirm
    const double rb = std::min(r, std::sqrt((output ? 6e6 : 0.8e6) / (area.width() * area.height())));
    QHash<NodeId, Backdrop3D>& cache = output ? m_3dBackdropOut : m_3dBackdrop;
    auto it = cache.find(o.id());
    if (o.id() != InvalidNodeId && it != cache.end() && it->pxPerMm == rb && it->area == area)
        return *it;
    Backdrop3D b;
    b.pxPerMm = rb;
    b.area = area;
    b.image = QImage(std::max(1, int(std::ceil(area.width() * rb))), std::max(1, int(std::ceil(area.height() * rb))),
                     QImage::Format_ARGB32_Premultiplied);
    b.image.fill(Qt::white);
    {
        auto* self = const_cast<Canvas*>(this);
        struct Restore {
            Canvas* c;
            double zoom;
            QPointF origin;
            std::optional<QRectF> renderArea;
            bool rendering;
            ~Restore()
            {
                c->m_zoom = zoom;
                c->m_origin = origin;
                c->m_renderArea = renderArea;
                c->m_rendering = rendering;
            }
        } restore{self, m_zoom, m_origin, m_renderArea, m_rendering};
        // Seitenkoordinaten unverändert, der Maler bildet sie in die Szenenebene ab
        self->m_zoom = 1.0;
        self->m_origin = QPointF();
        m_renderArea = QRectF(QPointF(-1e6, -1e6), QSizeF(2e6, 2e6));
        m_rendering = true;
        QPainter bp(&b.image);
        bp.setRenderHint(QPainter::Antialiasing);
        bp.scale(rb, rb);
        bp.translate(-area.topLeft());
        bp.setTransform(o.transform().inverted(), true);
        paintBackdrop(bp, o, Backdrop::Below);
    }
    b.key = QCryptographicHash::hash(QByteArrayView(reinterpret_cast<const char*>(b.image.constBits()), b.image.sizeInBytes()),
                                     QCryptographicHash::Md5);
    if (o.id() != InvalidNodeId)
        cache.insert(o.id(), b);
    return b;
}

output3d::Job Canvas::outputJob3D(const Object3D& o, double pageScale, double zoom, output3d::Device device) const
{
    output3d::Job job;
    const d3::Scene& scene = o.scene();
    const QRectF bounds = o.renderBounds();
    if (scene.bodies.isEmpty() || bounds.isEmpty())
        return job;
    // Auflösung je mm der Szenenebene: Vektorformate die der Szene (Druckauflösung), Drucker und Bilder ihre eigene,
    // höchstens die der Szene. Auf 0,01 dpi gerundet, damit Vorbereitung und Ausgabe denselben Schlüssel finden.
    const d3::PrintOutput& po = scene.output;
    const double dpiMax = std::clamp(po.dpi, 72.0, 2400.0);
    const double dpi = device == output3d::Device::Vector ? dpiMax : std::min(dpiMax, zoom * 25.4);
    double r = std::round(dpi * pageScale * 100.0) / 100.0 / 25.4;
    if (bounds.width() * bounds.height() * r * r > output3d::kMaxPixels)
        r = std::floor(std::sqrt(output3d::kMaxPixels / (bounds.width() * bounds.height())) * 25.4 * 100.0) / 100.0 / 25.4;
    r = std::max(r, 1e-3);
    const QSize size(std::max(1, int(std::ceil(bounds.width() * r))), std::max(1, int(std::ceil(bounds.height() * r))));
    const QRectF area(bounds.topLeft(), QSizeF(size) / r);
    job.request.scene = scene;
    job.request.area = area;
    job.request.size = size;
    job.request.samples = po.samples;
    job.silhouette = po.sharpEdges && device != output3d::Device::Image;
    if (po.mode == d3::PrintOutput::Mode::Vector && d3::vectorApplies(scene)) {
        // Vektor vereinfacht: unabhängig von Gerät und Auflösung (Flächen werden in einem festen Raster bestimmt)
        job.vector = true;
        job.request.area = bounds;
        job.request.size = QSize(std::max(1, int(std::ceil(bounds.width() * 20.0))), std::max(1, int(std::ceil(bounds.height() * 20.0))));
        QCryptographicHash hash(QCryptographicHash::Md5);
        hash.addData(sceneKey3D(o, scene, false));
        hash.addData(QJsonDocument(po.toJson()).toJson(QJsonDocument::Compact));
        hash.addData(QStringLiteral("vector %1 %2 %3 %4").arg(bounds.x(), 0, 'g', 12).arg(bounds.y(), 0, 'g', 12)
                         .arg(bounds.width(), 0, 'g', 12).arg(bounds.height(), 0, 'g', 12).toUtf8());
        job.key = hash.result();
        return job;
    }
    QByteArray backdropKey;
    if (needsBackdrop(scene) && o.parent()) {
        const Backdrop3D b = backdrop3D(o, area, r, true);
        job.request.backdrop = b.image;
        job.request.backdropRect = area;
        backdropKey = b.key;
    }
    QCryptographicHash hash(QCryptographicHash::Md5);
    hash.addData(sceneKey3D(o, scene, false));
    hash.addData(QJsonDocument(po.toJson()).toJson(QJsonDocument::Compact));
    hash.addData(QStringLiteral("print %1 %2 %3 %4 %5 %6 %7")
                     .arg(area.x(), 0, 'g', 12)
                     .arg(area.y(), 0, 'g', 12)
                     .arg(size.width())
                     .arg(size.height())
                     .arg(r, 0, 'g', 12)
                     .arg(job.silhouette)
                     .arg(output3d::tileSize())
                     .toUtf8());
    hash.addData(backdropKey);
    job.key = hash.result();
    return job;
}

bool Canvas::prepare3DOutput(const QList<int>& pages, double pxPerMm, output3d::Device device, QString* error) const
{
    const Document& doc = m_editor.document();
    QList<output3d::Job> jobs;
    {
        // Zustand der Ausgabe wie in renderPage (nicht druckbare Ebenen fehlen auch im Hintergrund von Glas)
        auto* self = const_cast<Canvas*>(this);
        struct Restore {
            Canvas* c;
            bool output;
            QList<NodeId> hidden;
            ~Restore()
            {
                c->m_output = output;
                c->m_hidden = hidden;
            }
        } restore{self, m_output, m_hidden};
        m_output = true;
        self->m_hidden.clear();
        std::function<void(const DrawObject&)> visit = [&](const DrawObject& d) {
            if (const auto* o = node_cast<Object3D>(&d)) {
                output3d::Job job = outputJob3D(*o, std::sqrt(std::abs(o->transform().determinant())), pxPerMm, device);
                if (!job.key.isEmpty())
                    jobs << job;
            }
            for (int i = 0; i < d.childCount(); ++i)
                if (const auto* c = node_cast<DrawObject>(d.child(i)))
                    visit(*c);
        };
        auto visitPage = [&](const Page& page) {
            for (int l = 0; l < page.childCount(); ++l) {
                auto* layer = node_cast<Layer>(page.child(l));
                if (!layer || !layer->visible() || !layer->printable())
                    continue;
                for (int i = 0; i < layer->childCount(); ++i)
                    if (auto* o = node_cast<DrawObject>(layer->child(i)); o && (m_renderFilter.isEmpty() || m_renderFilter.contains(o->id())))
                        visit(*o);
            }
        };
        visitPage(doc.masterPage());
        QSet<int> seen;
        for (int index : pages)
            if (index >= 0 && index < doc.pageCount() && !seen.contains(index)) {
                seen.insert(index);
                visitPage(doc.page(index));
            }
    }
    if (jobs.isEmpty())
        return true;
    return output3d::renderAll(window(), jobs, error);
}

void Canvas::paint3D(QPainter& p, const Object3D& o) const
{
    if (m_output) {
        // Druck und Export (Stufe 5): Ausgabeauflösung in Kacheln, Körper mit der Silhouette als Vektorpfad beschnitten
        const output3d::Job job = outputJob3D(o, std::sqrt(std::abs(o.transform().determinant())), m_zoom, deviceOf(p));
        if (job.key.isEmpty())
            return;
        std::shared_ptr<const output3d::Shot> shot = output3d::find(job.key);
        if (!shot)
            shot = output3d::render(job);
        if (shot) {
            p.save();
            p.setTransform(o.transform() * viewTransform(), true);
            output3d::paint(p, *shot);
            p.restore();
            return;
        }
    }
    const d3::Scene* preview = !m_output && o.id() != InvalidNodeId ? preview3D(o.id()) : nullptr;
    const d3::Scene& scene = preview ? *preview : o.scene();
    const QRectF bounds = preview ? Object3D::boundsOf(scene) : o.renderBounds();
    if (scene.bodies.isEmpty() || bounds.isEmpty())
        return;
    const bool interactive = preview && m_3dInteractive && !m_rendering;
    const QTransform toView = o.transform() * viewTransform();
    const double scale = std::sqrt(std::abs(toView.determinant()));
    const qreal dpr = (!m_rendering && p.device()) ? p.device()->devicePixelRatioF() : 1.0;
    // Auflösung des Bildes (Bildpunkte je mm der Szenenebene)
    double r = 0.0;
    double maxPixels = 4e6;
    if (m_rendering) {
        r = scale;
    } else {
        // Zweierpotenz: nicht bei jedem Zoomschritt neu rechnen
        r = std::pow(2.0, std::ceil(std::log2(std::max(1e-3, scale * dpr))));
        if (interactive) {
            r *= 0.5;
            maxPixels = 0.6e6;
        }
    }
    if (bounds.width() * bounds.height() * r * r > maxPixels)
        r = std::sqrt(maxPixels / (bounds.width() * bounds.height()));
    r = std::max(r, 1e-3);
    const QSize size(std::max(1, int(std::ceil(bounds.width() * r))), std::max(1, int(std::ceil(bounds.height() * r))));
    const QRectF area(bounds.topLeft(), QSizeF(size) / r);
    // Ansicht: viermal so viele Abtastwerte wie die Qualitätsstufe; das Bild wird im Hintergrund schrittweise
    // feiner (Glas, weiche Schatten rauschen sonst sichtbar). Vorschaubilder: Qualitätsstufe.
    const int samples = interactive ? 2 : (m_rendering ? 0 : 4 * d3::defaultSamples(scene.quality));

    QImage backdrop;
    QByteArray backdropKey;
    if (needsBackdrop(scene) && o.parent()) {
        const Backdrop3D b = backdrop3D(o, area, r, false);
        backdrop = b.image;
        backdropKey = b.key;
    }
    const QByteArray sceneKey = sceneKey3D(o, scene, preview != nullptr);
    QCryptographicHash hash(QCryptographicHash::Md5);
    hash.addData(sceneKey);
    hash.addData(QStringLiteral("%1 %2 %3 %4 %5 %6").arg(area.x()).arg(area.y()).arg(size.width()).arg(size.height()).arg(samples).arg(r).toUtf8());
    hash.addData(backdropKey);
    const QByteArray key = hash.result();
    auto make = [&] {
        d3::RenderRequest req;
        req.scene = scene;
        req.area = area;
        req.size = size;
        req.samples = samples;
        req.backdrop = backdrop;
        req.backdropRect = area;
        return req;
    };
    const quint64 slot = o.id() != InvalidNodeId ? quint64(o.id()) : ((quint64(qHash(key)) & 0x3fffffffffffffffULL) | (1ULL << 62));

    QImage image;
    QRectF imageArea;
    Render3DQueue& queue = Render3DQueue::instance();
    {
        Render3DQueue::Shot shot = m_rendering ? queue.shot(slot) : queue.request(slot, key, make, 0);
        // Vorschaubilder warten nicht, während die Ausgabe im Hintergrund rechnet (sonst stünde das Fenster still)
        if (m_rendering && shot.image.isNull() && !output3d::busy()) {
            // Vorschaubilder (Seiten, Vollbild): einmal schnell rechnen
            d3::RenderRequest req = make();
            req.samples = 4;
            const d3::RenderResult res = queue.renderNow(req);
            shot.image = res.image;
            shot.area = area;
        }
        if (!m_rendering && o.id() != InvalidNodeId) {
            if (shot.current && (shot.finished || !shot.error.isEmpty()))
                m_3dProgress.remove(o.id());
            else
                m_3dProgress.insert(o.id(), {shot.current ? shot.done : 0, std::max(1, shot.current ? shot.total : 1)});
        }
        image = shot.image;
        imageArea = shot.area;
    }
    if (image.isNull()) {
        // Noch nichts gerechnet: Umriss in der Farbe des ersten Teils
        const d3::Material m = scene.bodies.first().parts.isEmpty() ? d3::Material() : scene.bodies.first().parts.first().material;
        const QPainterPath outline = d3::layout(scene).outline(scene, false);
        const QRectF b = outline.boundingRect();
        QLinearGradient g(b.topLeft(), b.bottomRight());
        g.setColorAt(0.0, m.color.toQColor().lighter(130));
        g.setColorAt(1.0, m.color.toQColor().darker(150));
        p.save();
        p.setRenderHint(QPainter::Antialiasing);
        p.setTransform(toView, true);
        p.setPen(Qt::NoPen);
        p.setBrush(g);
        p.drawPath(outline);
        p.restore();
        return;
    }
    p.save();
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.setTransform(toView, true);
    p.drawImage(imageArea, image);
    p.restore();
}

} // namespace vek
