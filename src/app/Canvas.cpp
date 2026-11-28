#include "Canvas.h"

#include "Blur.h"

#include "GroupObject.h"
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
#include "Options.h"
#include "SuperClipBar.h"
#include "EffectTool.h"
#include "FreehandTool.h"
#include "LiveSketchTool.h"
#include "Outline.h"
#include "PathOps.h"
#include "PickTool.h"
#include "QrCodeObject.h"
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
#include <QCryptographicHash>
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
#include <QtMath>

#include <algorithm>
#include <array>
#include <functional>
#include <cmath>

namespace vek {

namespace {

const QColor kDesktop(0xff, 0xff, 0xff);
const QColor kPageBorder(0x9a, 0x9a, 0x9a);
const QColor kPageShadow(0xc8, 0xc8, 0xc8);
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
        m_3dSceneKeys.clear();
    });
    connect(&m_editor, &Editor::documentReplaced, this, [this] {
        m_effectCache.clear();
        m_fxKeys.clear();
        m_fxCache.clear();
        m_blendCache.clear();
        m_3dBackdrop.clear();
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
    connect(&m_editor, &Editor::currentPageChanged, this, refresh);
    connect(&m_editor, &Editor::superClipEditChanged, this, refresh);
    m_clipBar = new SuperClipBar(*this);
    connect(&m_editor, &Editor::documentReplaced, this, [this] {
        m_fitPending = true;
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
    const double margin = std::max(page.width(), page.height()) * 0.5;
    return extent.adjusted(-margin, -margin, margin, margin);
}

void Canvas::fitPage()
{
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

void Canvas::resizeEvent(QResizeEvent* event)
{
    if (qEnvironmentVariableIsSet("VEK_VIEW_DEBUG"))
        qInfo("Canvas resize %dx%d -> %dx%d sichtbar %d einpassen %d Ursprung %.1f,%.1f", event->oldSize().width(),
              event->oldSize().height(), event->size().width(), event->size().height(), int(isVisible()), int(m_fitPending),
              m_origin.x(), m_origin.y());
    if (m_fitPending && width() > 0 && height() > 0) {
        m_fitPending = false;
        multiPageView() ? fitAllPages() : fitPage();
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

void Canvas::paintEvent(QPaintEvent*)
{
    if (m_fitPending && isVisible()) {
        m_fitPending = false;
        multiPageView() ? fitAllPages() : fitPage();
    }
    QPainter p(this);
    p.fillRect(rect(), kDesktop);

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
    if (partner >= 0) {
        const QRectF partnerRect = pageRect.translated(partnerOffset * m_zoom, 0);
        if (border)
            p.fillRect(partnerRect.translated(4, 4), kPageShadow);
        p.save();
        p.translate(partnerOffset * m_zoom, 0);
        paintBackground(p, pageRect);
        p.setRenderHint(QPainter::Antialiasing, !draft);
        const TextObject::FieldScope fields(partner + 1, m_editor.document().pageCount());
        paintPage(p, m_editor.document().masterPage());
        paintPage(p, m_editor.document().page(partner));
        p.restore();
        if (border) {
            p.setPen(QPen(kPageBorder, 1));
            p.setBrush(Qt::NoBrush);
            p.drawRect(partnerRect);
        }
    }
    if (border)
        p.fillRect(pageRect.translated(4, 4), kPageShadow);
    // Hintergrund der Seite (Dokument > Hintergrund: Farbe oder Bitmap)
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
        const TextObject::FieldScope fields(m_editor.currentPageIndex() + 1, m_editor.document().pageCount());
        paintPage(p, m_editor.document().masterPage());
        paintPage(p, page);
        p.setRenderHint(QPainter::Antialiasing, false);
    }

    // Randanschnitt: gestrichelter Rahmen ausserhalb der Seite
    const double bleed = opt.number(QStringLiteral("doc/page/bleed"));
    if (bleed > 0 && opt.flag(QStringLiteral("doc/page/showBleed"))) {
        p.setPen(QPen(QColor(0xc0, 0x30, 0x30), 1, Qt::DashLine));
        p.setBrush(Qt::NoBrush);
        p.drawRect(pageRect.adjusted(-bleed * m_zoom, -bleed * m_zoom, bleed * m_zoom, bleed * m_zoom));
    }

    if (border) {
        p.setPen(QPen(kPageBorder, 1));
        p.setBrush(Qt::NoBrush);
        p.drawRect(pageRect);
    }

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
    QPoint pos;
    if (clip) {
        const QRectF r = viewTransform().mapRect(clip->boundingRect());
        const QSize s = m_clipBar->sizeHint();
        pos = QPoint(int(r.center().x() - s.width() / 2.0), int(r.bottom() + 14));
        pos.setX(std::clamp(pos.x(), 2, std::max(2, width() - s.width() - 2)));
        pos.setY(std::clamp(pos.y(), 2, std::max(2, height() - s.height() - 2)));
    }
    const ClipBarState state{show, pos, editing != InvalidNodeId, locked};
    if (state == m_clipBarState)
        return;
    m_clipBarState = state;
    // Nicht mitten im Zeichnen umbauen
    QMetaObject::invokeMethod(
        this,
        [this, state] {
            m_clipBar->sync(state.editing, state.locked);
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
                            : Options::instance().color(guides[i].preset ? QStringLiteral("doc/guides/presetColor")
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

std::pair<int, double> Canvas::facingPartner() const
{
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
    const Page& page = m_editor.document().page(std::clamp(pageIndex, 0, m_editor.document().pageCount() - 1));
    const QRectF pageRect = viewTransform().mapRect(QRectF(QPointF(0, 0), page.size()));
    if (background && Options::instance().flag(QStringLiteral("doc/background/printExport")))
        paintBackground(p, pageRect);
    p.setRenderHint(QPainter::Antialiasing);
    const TextObject::FieldScope fields(m_editor.document().pageIndex(page.id()) + 1, m_editor.document().pageCount());
    paintPage(p, m_editor.document().masterPage());
    paintPage(p, page);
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
        for (int i = 0; i < layer->childCount(); ++i) {
            auto* o = node_cast<DrawObject>(layer->child(i));
            if (o && !m_hidden.contains(o->id()) && (m_renderFilter.isEmpty() || m_renderFilter.contains(o->id())))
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

Canvas::EffectRaster Canvas::rasterizeWithEffects(const DrawObject& o, double pxPerMm, int count, bool silhouette) const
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
    return {fx::applyStack(image, stack, r / fx::referencePxPerMm()), rect};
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
    if (const auto it = m_fxCache.constFind(slot); it != m_fxCache.constEnd() && it->key == key && it->pxPerMm == r)
        return it->raster;
    const EffectRaster raster = rasterizeWithEffects(o, r, -1, silhouette);
    if (o.id() != InvalidNodeId)
        m_fxCache.insert(slot, FxCache{key, r, raster});
    return raster;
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
    const QTransform toShadow = shadowTransform(o.boundingRect(), s);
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
        q.fillPath(screen, c);
        if (s.perspective && s.fade > 0) {
            // Ausblenden: zum fernen Ende hin durchsichtig (Ziel-Ausschnitt)
            const QRectF b = o.boundingRect();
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
            paintObject(q, *frame);
            q.save();
            q.setClipPath(viewTransform().map(frame->path()), Qt::IntersectClip);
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
        // Rahmen, Inhalte nur in seiner Form, Kontur des Rahmens obenauf
        const DrawObject* frame = clip->frame();
        if (!frame)
            return;
        paintObject(p, *frame);
        if (showsBitmapEffects(*frame)) {
            // Rahmen mit Bitmap-Effekten (gerissener Rand, Unschärfe …): Inhalte an der gerasterten
            // Form samt Effekten beschneiden statt am Pfad
            const EffectRaster mask = liveEffectRaster(*frame, true);
            QRectF area = viewTransform().mapRect(mask.rect);
            if (m_warp == 0)
                area = area.intersected(paintArea());
            if (area.isEmpty() || mask.image.isNull())
                return;
            const QRect target = area.toAlignedRect();
            const qreal dpr = p.device() ? p.device()->devicePixelRatioF() : 1.0;
            QImage layer((QSizeF(target.size()) * dpr).toSize().expandedTo(QSize(1, 1)), QImage::Format_ARGB32_Premultiplied);
            layer.setDevicePixelRatio(dpr);
            layer.fill(Qt::transparent);
            {
                QPainter lp(&layer);
                lp.setRenderHints(p.renderHints());
                lp.translate(-target.topLeft());
                for (const DrawObject* c : clip->contents())
                    paintObject(lp, *c);
                lp.setCompositionMode(QPainter::CompositionMode_DestinationIn);
                lp.setRenderHint(QPainter::SmoothPixmapTransform);
                lp.drawImage(viewTransform().mapRect(mask.rect), mask.image);
            }
            p.drawImage(target.topLeft(), layer);
            return;
        }
        p.save();
        p.setClipPath(viewTransform().map(frame->path()), Qt::IntersectClip);
        for (const DrawObject* c : clip->contents())
            paintObject(p, *c);
        p.restore();
        strokeOnly(p, *frame);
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
            const QTransform toDevice = QTransform::fromScale(image->size().width() / full.width(), image->size().height() / full.height())
                                        * toScreen * p.combinedTransform();
            const QSizeF shown = toDevice.mapRect(QRectF(QPointF(0, 0), QSizeF(full))).size() * p.device()->devicePixelRatio();
            const QSize needed(int(std::ceil(shown.width())), int(std::ceil(shown.height())));
            const int level = imagepool::levelFor(image->key(), needed);
            const QSize levelSize = imagepool::levelSize(image->key(), level);
            if (std::max(levelSize.width(), levelSize.height()) > imagepool::kTiledSide) {
                tiledSize = levelSize;
                const QTransform levelToDevice = QTransform::fromScale(image->size().width() / levelSize.width(),
                                                                       image->size().height() / levelSize.height())
                                                 * toScreen * p.combinedTransform();
                bool invertible = false;
                const QTransform deviceToLevel = levelToDevice.inverted(&invertible);
                if (invertible) {
                    const QRectF visible(0, 0, p.device()->width(), p.device()->height());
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
        if (!m_output && text->kind() == TextObject::Kind::Paragraph && !text->hasEnvelope()
            && Options::instance().flag(QStringLiteral("ws/text/frames/showFrames"))) {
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
        if (curve && !curve->media().isActive() && !Options::instance().flag(QStringLiteral("doc/general/fillOpenCurves"))) {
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

void Canvas::paintSnapHint(QPainter& p, const SnapResult& snap) const
{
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
    if (e->button() == Qt::MiddleButton) {
        m_panning = true;
        m_panStart = e->position();
        setCursor(Qt::ClosedHandCursor);
        return;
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
    // Doppelseiten: Klick auf die Partnerseite macht sie zur aktuellen, ohne dass sich die Ansicht verschiebt
    if (e->button() == Qt::LeftButton) {
        const auto [partner, offset] = facingPartner();
        if (partner >= 0) {
            const QRectF partnerRect = viewTransform().mapRect(QRectF(QPointF(offset, 0), m_editor.currentPage().size()));
            if (partnerRect.contains(e->position())) {
                m_origin.rx() += offset * m_zoom;
                m_editor.setCurrentPageIndex(partner);
                update();
                emit viewChanged();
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
        if (m_editor.relocateSelectionForDesktop(label))
            m_editor.document().mergeUndo(mark, label);
    }
}

void Canvas::leaveEvent(QEvent*)
{
    emit cursorMoved(QPointF(qQNaN(), qQNaN()));
}

void Canvas::paintTable(QPainter& p, const TableObject& table, const QTransform& toScreen, double zoom)
{
    // Tabelle: Zellhintergründe (eigene Farbe oder Objektfüllung), Text, dann das Gitter; nur sichtbare Zellen
    const Style& s = table.style();
    const QRectF bounds = table.localPath().boundingRect();
    table.forEachShownCell([&](int r, int c, const QRectF& rect) {
        QPainterPath cell;
        cell.addRect(rect);
        if (const std::optional<Color> fill = table.shownFill(r, c)) {
            p.fillPath(toScreen.map(cell), fill->toQColor());
        } else if (!s.fill.isNone()) {
            QBrush brush = s.fill.brush(bounds);
            brush.setTransform(brush.transform() * toScreen);
            p.fillPath(toScreen.map(cell), brush);
        }
    });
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
        || !droppedVectorFiles(e->mimeData()).isEmpty() || e->mimeData()->hasImage() || e->mimeData()->hasColor())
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
    if (e->type() == QEvent::ShortcutOverride
        && (tool()->capturesKeyboard() || tool()->claimsKey(static_cast<QKeyEvent*>(e)))) {
        e->accept();
        return true;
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
        frames << TextFrameGeometry{member, t->transform(), t->frameSize(), visible, t->baselineGridLines(), t->flowOptions().value(0)};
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
            p.fillRect(screenRect.translated(4, 4), kPageShadow);
        p.save();
        p.translate(delta);
        paintBackground(p, local);
        p.setRenderHint(QPainter::Antialiasing, !draft);
        const TextObject::FieldScope fields(i + 1, doc.pageCount());
        paintPage(p, doc.masterPage());
        paintPage(p, page);
        p.restore();
        if (border) {
            p.setPen(QPen(kPageBorder, 1));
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
            p.fillRect(label, QColor(0xd6, 0xe6, 0xfa));
            p.setPen(QPen(previewColor(), 1));
            p.setBrush(Qt::NoBrush);
            p.drawRect(page);
        }
        p.setPen(isCurrent ? previewColor() : QColor(0x70, 0x70, 0x70));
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

} // namespace

void Canvas::paint3D(QPainter& p, const Object3D& o) const
{
    const d3::Scene* preview = o.id() != InvalidNodeId ? preview3D(o.id()) : nullptr;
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
    if (m_output) {
        // Druck und Export: Ausgabeauflösung, vorerst höchstens 300 dpi
        r = std::min(scale, 300.0 / 25.4);
        maxPixels = 24e6;
    } else if (m_rendering) {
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
    // feiner (Glas, weiche Schatten rauschen sonst sichtbar). Druck und Export: Qualitätsstufe.
    const int samples = interactive ? 2 : (m_output || m_rendering ? 0 : 4 * d3::defaultSamples(scene.quality));

    // Was darunter liegt (Glas bricht es, Spiegel zeigen es), gröber gerastert
    QImage backdrop;
    QByteArray backdropKey;
    if (needsBackdrop(scene) && o.parent()) {
        const double rb = std::min(r, std::sqrt(0.8e6 / (area.width() * area.height())));
        auto it = m_3dBackdrop.find(o.id());
        if (o.id() == InvalidNodeId || it == m_3dBackdrop.end() || it->pxPerMm != rb || it->area != area) {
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
                m_3dBackdrop.insert(o.id(), b);
            backdrop = b.image;
            backdropKey = b.key;
        } else {
            backdrop = it->image;
            backdropKey = it->key;
        }
    }

    // Szene als Hash; für Objekte im Dokument gemerkt bis zur nächsten Änderung (grosse Profile,
    // z. B. Text, kosten sonst bei jedem Neuzeichnen)
    QByteArray sceneKey;
    const bool inDocument = !preview && o.id() != InvalidNodeId && m_editor.document().find(o.id()) == &o;
    if (inDocument)
        sceneKey = m_3dSceneKeys.value(o.id());
    if (sceneKey.isEmpty()) {
        sceneKey = QCryptographicHash::hash(QJsonDocument(scene.toJson()).toJson(QJsonDocument::Compact), QCryptographicHash::Md5);
        if (inDocument)
            m_3dSceneKeys.insert(o.id(), sceneKey);
    }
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
    if (m_output) {
        const d3::RenderResult res = queue.renderNow(make());
        image = res.image;
        imageArea = area;
    } else {
        Render3DQueue::Shot shot = m_rendering ? queue.shot(slot) : queue.request(slot, key, make, 0);
        if (m_rendering && shot.image.isNull()) {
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
