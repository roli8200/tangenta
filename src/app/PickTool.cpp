#include "PickTool.h"
#include "PlacedPageObject.h"

#include "TableTool.h"
#include "Canvas.h"
#include "Editor.h"
#include "GroupObject.h"
#include "TextObject.h"
#include "Options.h"
#include "TextTool.h"
#include "QrCodeObject.h"
#include "QrBillObject.h"
#include "ChartObject.h"
#include "ImageObject.h"

#include "Theme.h"

#include <QGuiApplication>
#include <QLocale>
#include <QMenu>
#include <QPixmap>
#include <QtMath>

#include <algorithm>
#include <cmath>

namespace vek {

namespace {

constexpr double kHandleOffset = 7.0; // Abstand der Griffe vom Begrenzungsrechteck, px
constexpr double kHandleSize = 6.0;
constexpr double kHandleHit = 6.0;
constexpr double kDragThreshold = 3.0;
double angleStep()
{
    return std::max(0.1, Options::instance().number(QStringLiteral("ws/edit/angleStep")));
}

bool isCorner(int handle)
{
    return handle % 2 == 0;
}

// Kanten, die ein Griff bewegt (0 = oben links, im Uhrzeigersinn; gleiche Abstände beim Ändern der Grösse)
Qt::Edges handleEdges(int handle)
{
    static const Qt::Edges edges[] = {Qt::TopEdge | Qt::LeftEdge, Qt::TopEdge, Qt::TopEdge | Qt::RightEdge, Qt::RightEdge,
                                      Qt::BottomEdge | Qt::RightEdge, Qt::BottomEdge, Qt::BottomEdge | Qt::LeftEdge, Qt::LeftEdge};
    return handle >= 0 && handle < 8 ? edges[handle] : Qt::Edges();
}

double snapAngle(double degrees)
{
    return std::round(degrees / angleStep()) * angleStep();
}

// Strg beim Skalieren: ganzzahlige Vielfache (100 %, 200 %, -100 % = spiegeln)
double snapScale(double s)
{
    double r = std::round(s);
    if (r == 0.0)
        r = s < 0.0 ? -1.0 : 1.0;
    return r;
}

// Hilfslinie um einen freien Drehpunkt auf den Winkel angle (gegen den Uhrzeigersinn) drehen:
// der Ankerpunkt läuft mit, damit die Linie ihren Abstand zum Drehpunkt behält
Guide rotatedGuide(const Guide& start, const QPointF& pivot, double angle)
{
    const double t = qDegreesToRadians(start.angle - angle); // im Bild (y nach unten) im Uhrzeigersinn
    const QPointF v = start.anchor - pivot;
    Guide g = start;
    g.anchor = pivot + QPointF(v.x() * std::cos(t) - v.y() * std::sin(t), v.x() * std::sin(t) + v.y() * std::cos(t));
    g.angle = angle;
    return g;
}

double normalizeDegrees(double d)
{
    while (d > 180.0)
        d -= 360.0;
    while (d < -180.0)
        d += 360.0;
    return d;
}

void drawArrowHead(QPainter& p, const QPointF& tip, QPointF dir)
{
    const double len = std::hypot(dir.x(), dir.y());
    if (len == 0.0)
        return;
    dir /= len;
    const QPointF perp(-dir.y(), dir.x());
    const QPointF base = tip - dir * 4.0;
    p.drawPolygon(QPolygonF{tip, base + perp * 2.5, base - perp * 2.5});
}

// Gebogener Doppelpfeil an einer Ecke im Drehmodus
void drawRotateGlyph(QPainter& p, const QPointF& at, const QPointF& outward)
{
    const double theta = std::atan2(outward.y(), outward.x());
    const double radius = 10.0;
    const QPointF c = at - outward * 8.0;
    const double span = qDegreesToRadians(55.0);
    QPolygonF arc;
    for (int i = 0; i <= 10; ++i) {
        const double t = theta - span + 2.0 * span * i / 10.0;
        arc << c + QPointF(std::cos(t), std::sin(t)) * radius;
    }
    p.setBrush(Qt::NoBrush);
    p.drawPolyline(arc);
    p.setBrush(Qt::black);
    drawArrowHead(p, arc.first(), arc.first() - arc[1]);
    drawArrowHead(p, arc.last(), arc.last() - arc[arc.size() - 2]);
}

// Gerader Doppelpfeil an einer Seite im Drehmodus (Neigen)
void drawSkewGlyph(QPainter& p, const QPointF& at, bool horizontal)
{
    const QPointF d = horizontal ? QPointF(6, 0) : QPointF(0, 6);
    p.drawLine(at - d, at + d);
    p.setBrush(Qt::black);
    drawArrowHead(p, at + d, d);
    drawArrowHead(p, at - d, -d);
}

QCursor rotateCursor()
{
    static const QCursor cursor = [] {
        QPixmap pm(24, 24);
        pm.fill(Qt::transparent);
        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing);
        for (const auto& [color, width] : {std::pair{QColor(Qt::white), 3.5}, std::pair{QColor(Qt::black), 1.5}}) {
            p.setPen(QPen(color, width));
            p.setBrush(Qt::NoBrush);
            p.drawArc(QRectF(5, 5, 14, 14), 100 * 16, 290 * 16);
        }
        p.setPen(Qt::NoPen);
        p.setBrush(Qt::black);
        p.drawPolygon(QPolygonF{QPointF(10, 1), QPointF(15, 5), QPointF(10, 9)});
        return QCursor(pm, 12, 12);
    }();
    return cursor;
}

} // namespace

PickTool::PickTool(Canvas& canvas)
    : Tool(canvas)
{
    // Neue Auswahl beginnt immer im Skaliermodus, Drehpunkt in der Mitte
    QObject::connect(&canvas.editor(), &Editor::selectionChanged, &canvas, [this] {
        m_mode = Mode::Scale;
        m_centerSet = false;
        if (!editor().selection().isEmpty())
            m_canvas.setSelectedGuide(-1);
    });
}

Editor& PickTool::editor() const
{
    return m_canvas.editor();
}

void PickTool::activate()
{
    m_canvas.setCursor(Qt::ArrowCursor);
}

void PickTool::deactivate()
{
    cancelDrag();
}

QPointF PickTool::handleDocPoint(int handle, const QRectF& b) const
{
    switch (handle) {
    case TopLeft: return b.topLeft();
    case Top: return QPointF(b.center().x(), b.top());
    case TopRight: return b.topRight();
    case Right: return QPointF(b.right(), b.center().y());
    case BottomRight: return b.bottomRight();
    case Bottom: return QPointF(b.center().x(), b.bottom());
    case BottomLeft: return b.bottomLeft();
    case Left: return QPointF(b.left(), b.center().y());
    default: return b.center();
    }
}

QPointF PickTool::handleScreenPoint(int handle, const QRectF& bounds) const
{
    const QRectF r = m_canvas.viewTransform().mapRect(bounds).adjusted(-kHandleOffset, -kHandleOffset, kHandleOffset,
                                                                        kHandleOffset);
    return handleDocPoint(handle, r);
}

int PickTool::handleAt(const QPointF& screen) const
{
    if (editor().selection().isEmpty())
        return NoHandle;
    const QRectF bounds = editor().selectionBounds();
    for (int h = 0; h < HandleCount; ++h) {
        if (!handleShown(h))
            continue;
        const QPointF d = handleScreenPoint(h, bounds) - screen;
        if (std::abs(d.x()) <= kHandleHit && std::abs(d.y()) <= kHandleHit)
            return h;
    }
    return NoHandle;
}

bool PickTool::hitsCenter(const QPointF& screen) const
{
    const QPointF d = m_canvas.toScreen(rotationCenter()) - screen;
    return std::hypot(d.x(), d.y()) <= 7.0;
}

QPointF PickTool::rotationCenter() const
{
    return m_centerSet ? m_center : editor().selectionBounds().center();
}

void PickTool::beginPickTarget(std::function<void(NodeId)> done)
{
    m_placeInFront.reset();
    m_pickTarget = std::move(done);
    m_canvas.setCursor(Qt::PointingHandCursor);
}

void PickTool::beginPlaceRelative(bool inFront)
{
    if (editor().selection().isEmpty())
        return;
    m_placeInFront = inFront;
    m_canvas.setCursor(Qt::PointingHandCursor);
}

bool PickTool::selectionFullyLocked() const
{
    const Editor& ed = editor();
    return !ed.selection().isEmpty() && !ed.selectionHasUnlocked();
}

void PickTool::mousePress(QMouseEvent* event, const QPointF& doc)
{
    Editor& ed = editor();
    if (event->button() == Qt::RightButton && (transforming() || m_drag == Drag::Pending)
        && (event->buttons() & Qt::LeftButton)) {
        // Rechtsklick während des Ziehens: beim Loslassen eine Kopie ablegen, Original bleibt
        if (m_drag == Drag::Pending) {
            m_drag = Drag::Move;
            m_canvas.setCursor(Qt::SizeAllCursor);
        }
        m_leaveCopy = !m_leaveCopy;
        m_canvas.update();
        return;
    }
    if (event->button() == Qt::RightButton) {
        if (const int line = m_canvas.baselineHandleAt(event->position()); line >= 0) {
            emit m_canvas.baselineContextMenuRequested(line, event->globalPosition().toPoint());
            return;
        }
    }
    if (event->button() == Qt::RightButton && m_canvas.guidesVisible()) {
        if (const int guide = guideUnder(event->position(), event->modifiers()); guide >= 0) {
            m_canvas.setSelectedGuide(guide);
            emit m_canvas.guideContextMenuRequested(guide, event->globalPosition().toPoint());
            return;
        }
    }
    if (event->button() == Qt::RightButton) {
        // Kontextmenü: ein nicht gewähltes Objekt unter der Maus wird gewählt.
        // Das Menü kommt beim Loslassen; zieht man vorher, wird es das Menü "Hierher kopieren …"
        const DrawObject* hit = ed.objectAt(doc, m_canvas.pixelsToDoc(4.0));
        if (hit && !ed.isSelected(hit->id()))
            ed.setSelection({hit->id()});
        if (ed.selection().isEmpty()) {
            if (beginner()) // «Einfach»: Einfügen und Co. auch ohne Auswahl
                emit m_canvas.contextMenuRequested(event->globalPosition().toPoint());
            return;
        }
        m_pressDoc = m_currentDoc = doc;
        m_pressScreen = event->position();
        m_preview = QTransform();
        m_drag = hit && !selectionFullyLocked() ? Drag::RightPending : Drag::None;
        m_dragBounds = ed.selectionBounds();
        if (m_drag == Drag::RightPending)
            prepareSnapping();
        else
            emit m_canvas.contextMenuRequested(event->globalPosition().toPoint());
        return;
    }
    if (event->button() != Qt::LeftButton)
        return;
    if (m_pickTarget) {
        const std::function<void(NodeId)> done = std::move(m_pickTarget);
        m_pickTarget = nullptr;
        m_canvas.setCursor(Qt::ArrowCursor);
        if (const DrawObject* target = ed.objectAt(doc, m_canvas.pixelsToDoc(4.0)))
            done(target->id());
        return;
    }
    if (m_placeInFront) {
        const bool inFront = *m_placeInFront;
        m_placeInFront.reset();
        m_canvas.setCursor(Qt::ArrowCursor);
        const DrawObject* target = ed.objectAt(doc, m_canvas.pixelsToDoc(4.0));
        if (target && !ed.isSelected(target->id()))
            ed.placeSelectionRelativeTo(target->id(), inFront);
        return;
    }
    m_pressDoc = doc;
    m_currentDoc = doc;
    m_pressScreen = event->position();
    m_preview = QTransform();
    m_clickOnSelected = false;

    if (const int sel = m_canvas.selectedGuide(); sel >= 0 && m_guideRotateMode) {
        const Guide g = ed.guides().value(sel);
        const QPointF pos = event->position();
        QPointF a;
        QPointF b;
        const QPointF pivot = m_canvas.toScreen(guidePivot(g));
        if (std::hypot(pos.x() - pivot.x(), pos.y() - pivot.y()) <= 7.0) {
            m_drag = Drag::GuideAnchor;
        } else if (m_canvas.guideSegment(g, 16.0, &a, &b)
                   && (std::hypot(pos.x() - a.x(), pos.y() - a.y()) <= 9.0
                       || std::hypot(pos.x() - b.x(), pos.y() - b.y()) <= 9.0)) {
            m_drag = Drag::GuideRotate;
        }
        if (m_drag == Drag::GuideAnchor || m_drag == Drag::GuideRotate) {
            m_guide = sel;
            m_guideStart = m_guideCurrent = g;
            m_guidePivotStart = guidePivot(g);
            return;
        }
    }

    if (const int line = m_canvas.baselineHandleAt(event->position()); line >= 0) {
        m_baseline = line;
        m_baselineStart = m_baselineCurrent = BaselineGrid::fromOptions();
        m_baselineMoved = false;
        m_drag = Drag::Baseline;
        return;
    }

    // Untere Lasche eines ausgewählten Mengentextrahmens: verknüpfen
    if (const QList<TextFrameGeometry> frames = beginner() ? QList<TextFrameGeometry>() : selectedTextChain(); !frames.isEmpty()) {
        if (const int tab = m_canvas.textLinkTabAt(event->position(), frames); tab >= 0) {
            const NodeId from = frames[tab].id;
            m_canvas.setTool(ToolId::Text);
            m_canvas.textTool().beginLinking(from, true);
            return;
        }
    }

    if (!ed.selection().isEmpty() && !selectionFullyLocked()) {
        if (beginner() && hitsRotateHandle(event->position())) {
            m_drag = Drag::Rotate;
            m_dragBounds = ed.selectionBounds();
            m_rotateCenter = m_dragBounds.center();
            return;
        }
        if (m_mode == Mode::Rotate && hitsCenter(event->position())) {
            m_drag = Drag::Center;
            return;
        }
        const int h = handleAt(event->position());
        if (h != NoHandle) {
            m_drag = Drag::Handle;
            m_handle = h;
            m_dragBounds = ed.selectionBounds();
            prepareSnapping();
            return;
        }
    }

    const bool shift = event->modifiers() & Qt::ShiftModifier;
    // Strg+Klick wählt ein Objekt innerhalb einer Gruppe (Video 65: ging nur über den Objekt-Manager). Bei der
    // Belegung «Windows-Standard» ist Strg das Duplizieren beim Ziehen; dort bleibt es bei der ganzen Gruppe
    const bool windowsKeys = Options::instance().integer(QStringLiteral("ws/tools/pick/modifiers")) == 1;
    // Hilfslinien liegen über den Objekten (ROKA 14.12.2026: ging nur ausserhalb der Seite oder über leerem Grund)
    const int guideHit = guideUnder(event->position(), event->modifiers());
    const DrawObject* hit = guideHit >= 0                                                  ? nullptr
                            : (event->modifiers() & Qt::ControlModifier) && !windowsKeys ? ed.innermostObjectAt(doc, m_canvas.pixelsToDoc(4.0))
                                                                                          : ed.objectAt(doc, m_canvas.pixelsToDoc(4.0));
    if (hit) {
        const bool wasSelected = ed.isSelected(hit->id());
        if (shift) {
            QList<NodeId> ids = ed.selection();
            if (wasSelected)
                ids.removeAll(hit->id());
            else
                ids.append(hit->id());
            ed.setSelection(ids);
        } else if (!wasSelected) {
            ed.setSelection({hit->id()});
        } else {
            m_clickOnSelected = true;
        }
        // Gesperrte Objekte bleiben stehen
        m_drag = selectionFullyLocked() ? Drag::None : Drag::Pending;
        m_dragBounds = ed.selectionBounds();
        prepareSnapping();
    } else if (const int guide = guideHit >= 0 ? guideHit : m_canvas.guideAt(event->position()); guide >= 0) {
        m_guideClickOnSelected = guide == m_canvas.selectedGuide();
        if (!m_guideClickOnSelected) {
            m_guideRotateMode = false;
            m_guidePivot.reset();
        }
        m_canvas.setSelectedGuide(guide);
        m_guide = guide;
        m_guideStart = m_guideCurrent = ed.guides().at(guide);
        m_guideMoved = false;
        m_drag = Drag::Guide;
    } else {
        m_guideRotateMode = false;
        m_guidePivot.reset();
        m_canvas.setSelectedGuide(-1);
        m_addToSelection = shift;
        if (!shift)
            ed.clearSelection();
        m_drag = Drag::Marquee;
    }
    m_canvas.update();
}

void PickTool::prepareSnapping()
{
    const Editor& ed = editor();
    m_snapEngine.emplace(m_canvas, ed.selection());
    m_snapEngine->prepareSpacing(m_canvas, ed.selection()); // gleiche Abstände, Seitenmitte (B3)
    m_snapSources.clear();
    m_baselineSources.clear();
    for (const DrawObject* o : ed.selectedObjects()) {
        const QPainterPath path = o->snapPath();
        for (int i = 0; i < path.elementCount() && m_snapSources.size() < 400; ++i) {
            const QPainterPath::Element e = path.elementAt(i);
            if (e.isMoveTo() || e.isLineTo()) {
                m_snapSources.append(e);
            } else if (e.isCurveTo() && i + 2 < path.elementCount()) {
                m_snapSources.append(path.elementAt(i + 2));
                i += 2;
            }
        }
    }
    // Optionen > An Objekten ausrichten > Textbasislinie: Anfang und Ende jeder Grundlinie, auch in Gruppen
    if (Options::instance().text(QStringLiteral("ws/snap/modes")).split(QLatin1Char(',')).contains(QLatin1String("baseline"))) {
        std::function<void(const Node*)> addBaselines = [&](const Node* n) {
            if (const auto* text = node_cast<TextObject>(n)) {
                for (const QLineF& line : text->baselines())
                    if (m_snapSources.size() < 400) {
                        m_snapSources << line.p1() << line.p2();
                        m_baselineSources << line.p1();
                    }
            } else if (node_cast<GroupObject>(n)) {
                for (int i = 0; i < n->childCount(); ++i)
                    addBaselines(n->child(i));
            }
        };
        for (const DrawObject* o : ed.selectedObjects())
            addBaselines(o);
    }
    const QRectF b = ed.selectionBounds();
    m_snapSources << b.center() << b.topLeft() << b.topRight() << b.bottomLeft() << b.bottomRight();
}

void PickTool::mouseMove(QMouseEvent* event, const QPointF& doc)
{
    m_hover = doc;
    if (Options::instance().flag(QStringLiteral("ws/tools/pick/crosshair")))
        m_canvas.update();
    if ((m_drag == Drag::Move || m_drag == Drag::Handle) && !m_dragTimer.isValid())
        m_dragTimer.start();
    m_currentDoc = doc;
    switch (m_drag) {
    case Drag::None:
        updateHoverCursor(event->position(), doc);
        return;
    case Drag::Pending: {
        const QPointF d = event->position() - m_pressScreen;
        if (std::abs(d.x()) + std::abs(d.y()) < kDragThreshold || editor().selection().isEmpty())
            return;
        m_drag = Drag::Move;
        m_canvas.setCursor(Qt::SizeAllCursor);
        break;
    }
    case Drag::RightPending: {
        const QPointF d = event->position() - m_pressScreen;
        if (std::abs(d.x()) + std::abs(d.y()) < kDragThreshold)
            return;
        m_drag = Drag::RightMove;
        m_canvas.setCursor(Qt::SizeAllCursor);
        break;
    }
    case Drag::Center:
        m_center = doc;
        m_centerSet = true;
        m_canvas.update();
        return;
    case Drag::Guide: {
        const QPointF d = event->position() - m_pressScreen;
        if (!m_guideMoved && std::abs(d.x()) + std::abs(d.y()) < kDragThreshold)
            return;
        m_guideMoved = true;
        // Verschieben senkrecht zur Linie; der Anker gleitet nicht entlang der Linie
        const QPointF n = m_guideStart.normal();
        m_guideCurrent = m_guideStart;
        m_guideCurrent.anchor += n * QPointF::dotProduct(doc - m_pressDoc, n);
        // an Objekten, Seite und anderen Hilfslinien einrasten (Ausrichten an)
        if (const std::optional<double> snap = SnapEngine::snapGuide(m_canvas, m_guideCurrent, m_guide))
            m_guideCurrent.anchor += n * *snap;
        m_canvas.setGuidePreview(m_guideCurrent);
        return;
    }
    case Drag::GuideRotate: {
        const QPointF c = m_guidePivotStart;
        const QPointF a = m_pressDoc - c;
        const QPointF b = doc - c;
        // Bildschirmwinkel (y nach unten) im Uhrzeigersinn; Hilfslinienwinkel gegen den Uhrzeigersinn
        const double turned = qRadiansToDegrees(std::atan2(b.y(), b.x()) - std::atan2(a.y(), a.x()));
        double angle = normalizeDegrees(m_guideStart.angle - turned);
        if (event->modifiers() & Qt::ControlModifier)
            angle = snapAngle(angle);
        m_guideCurrent = rotatedGuide(m_guideStart, c, angle);
        m_canvas.setGuidePreview(m_guideCurrent);
        return;
    }
    case Drag::GuideAnchor:
        // Drehpunkt frei verschieben, auch neben die Linie; die Hilfslinie selbst bleibt
        m_guidePivot = doc;
        m_canvas.update();
        return;
    case Drag::Baseline: {
        if (!m_baselineMoved && std::abs(event->position().y() - m_pressScreen.y()) < kDragThreshold)
            return;
        m_baselineMoved = true;
        dragBaseline(doc, event->modifiers());
        m_canvas.setBaselinePreview(m_baselineCurrent);
        return;
    }
    default:
        break;
    }
    if (m_drag == Drag::Move || m_drag == Drag::Handle || m_drag == Drag::RightMove || m_drag == Drag::Rotate)
        m_preview = computePreview(doc, event->modifiers());
    m_canvas.update();
}

void PickTool::mouseDoubleClick(QMouseEvent* event, const QPointF& doc)
{
    if (event->button() != Qt::LeftButton)
        return;
    // Doppelklick auf den Griff einer verschobenen Grundlinie: zurück an ihren Platz
    if (const int line = m_canvas.baselineHandleAt(event->position()); line >= 0) {
        m_drag = Drag::None;
        const BaselineGrid grid = BaselineGrid::fromOptions();
        if (grid.moved.contains(line))
            Options::instance().apply(grid.withLineAt(line, grid.regular(line)).toOptions(), QObject::tr("Grundlinie zurücksetzen"));
        return;
    }
    // Platzierte Seite: Quelle bearbeiten (dieses Dokument: zur Seite, andere Datei: öffnen)
    if (const auto* placedPage = node_cast<PlacedPageObject>(editor().objectAt(doc, m_canvas.pixelsToDoc(3.0)))) {
        m_drag = Drag::None;
        emit m_canvas.objectEditRequested(placedPage->id());
        return;
    }
    if (const DrawObject* code = editor().objectAt(doc, m_canvas.pixelsToDoc(3.0));
        code && (node_cast<QrCodeObject>(code) || node_cast<QrBillObject>(code) || node_cast<ChartObject>(code)) && !editor().isLocked(code->id())) {
        m_drag = Drag::None;
        emit m_canvas.objectEditRequested(code->id());
        return;
    }
    // Bitmap: Bildanpassungseditor (Optionen › Arbeitsbereich › Bearbeiten › «Doppelklicken, um Bitmaps zu bearbeiten»)
    if (const auto* image = node_cast<ImageObject>(editor().objectAt(doc, m_canvas.pixelsToDoc(3.0)));
        image && !editor().isLocked(image->id()) && Options::instance().flag(QStringLiteral("ws/edit/dblClickBitmap"))) {
        m_drag = Drag::None;
        emit m_canvas.objectEditRequested(image->id());
        return;
    }
    // Tabelle: Doppelklick in eine Zelle schreibt hinein (wie in Word)
    if (const auto* table = node_cast<TableObject>(editor().objectAt(doc, m_canvas.pixelsToDoc(3.0)));
        table && !editor().isLocked(table->id())) {
        const auto [r, c] = table->cellAt(table->transform().inverted().map(doc));
        if (r >= 0) {
            m_drag = Drag::None;
            const NodeId id = table->id();
            m_canvas.setTool(ToolId::Table);
            m_canvas.tableTool().beginEditing(id, r, c);
            return;
        }
    }
    const auto* text = node_cast<TextObject>(editor().objectAt(doc, m_canvas.pixelsToDoc(3.0)));
    if (!text || editor().isLocked(text->id()))
        return;
    m_drag = Drag::None;
    const NodeId id = text->id();
    m_canvas.setTool(ToolId::Text);
    m_canvas.textTool().beginEditing(id, doc);
}

void PickTool::rightRelease(QMouseEvent* event, const QPointF& doc)
{
    Editor& ed = editor();
    const Drag drag = m_drag;
    const QTransform move = drag == Drag::RightMove ? computePreview(doc, event->modifiers()) : QTransform();
    m_drag = Drag::None;
    m_preview = QTransform();
    m_snapEngine.reset();
    m_snapResult = SnapResult();
    m_canvas.setCursor(Qt::ArrowCursor);
    m_canvas.update();
    if (drag == Drag::RightPending) {
        emit m_canvas.contextMenuRequested(event->globalPosition().toPoint());
        return;
    }
    if (drag != Drag::RightMove)
        return;
    // Ziel: oberstes nicht ausgewähltes Objekt unter der Maus
    NodeId target = 0;
    const QList<const DrawObject*> objects = ed.pickableObjects();
    for (auto it = objects.rbegin(); it != objects.rend(); ++it)
        if (!ed.isSelected((*it)->id()) && (*it)->hitTest(doc, m_canvas.pixelsToDoc(4.0), ed.treatAllObjectsAsFilled())) {
            target = (*it)->id();
            break;
        }
    QMenu menu(&m_canvas);
    auto add = [&](const QString& text, DropAction action, bool needsTarget) {
        QAction* a = menu.addAction(text);
        a->setData(int(action));
        a->setEnabled(!needsTarget || target != 0);
        return a;
    };
    add(QObject::tr("Hierher &verschieben"), DropAction::Move, false);
    add(QObject::tr("Hierher &kopieren"), DropAction::Copy, false);
    menu.addSeparator();
    add(QObject::tr("&Füllung hierher kopieren"), DropAction::CopyFill, true);
    add(QObject::tr("K&ontur hierher kopieren"), DropAction::CopyOutline, true);
    // Textbaustein gezogen: auch nur die Texteigenschaften (Schrift, Grösse, Absatz; ROKA 27.11.)
    const QList<NodeId> dragged = ed.selection();
    if (!dragged.isEmpty() && ed.document().findAs<TextObject>(dragged.first())) {
        QAction* text = add(QObject::tr("&Texteigenschaften hierher kopieren"), DropAction::CopyText, true);
        text->setEnabled(target != 0 && ed.document().findAs<TextObject>(target));
    }
    add(QObject::tr("&Alle Eigenschaften hierher kopieren"), DropAction::CopyAll, true);
    menu.addSeparator();
    add(QObject::tr("&SuperClip innen"), DropAction::SuperClipInside, true);
    menu.addSeparator();
    menu.addAction(QObject::tr("Abbrechen"));
    if (const QAction* chosen = menu.exec(event->globalPosition().toPoint()); chosen && chosen->data().isValid())
        rightDrop(DropAction(chosen->data().toInt()), target, move);
}

void PickTool::rightDrop(DropAction action, NodeId target, const QTransform& move)
{
    Editor& ed = editor();
    const QList<NodeId> sel = ed.selection();
    if (sel.isEmpty())
        return;
    const int pen = Editor::CopyOutlinePen | Editor::CopyOutlineColor;
    switch (action) {
    case DropAction::Move:
        if (!move.isIdentity())
            ed.transformSelection(move, QObject::tr("Verschieben"));
        break;
    case DropAction::Copy: ed.duplicateSelectionWith(move, QObject::tr("Kopieren")); break;
    case DropAction::CopyFill: ed.copyPropertiesTo(sel.first(), target, Editor::CopyFill); break;
    case DropAction::CopyOutline: ed.copyPropertiesTo(sel.first(), target, pen); break;
    case DropAction::CopyAll: ed.copyPropertiesTo(sel.first(), target, pen | Editor::CopyFill | Editor::CopyText); break;
    case DropAction::SuperClipInside: ed.placeInsideFrame(target); break;
    case DropAction::CopyText: ed.copyPropertiesTo(sel.first(), target, Editor::CopyText); break;
    }
}

void PickTool::mouseRelease(QMouseEvent* event, const QPointF& doc)
{
    if (event->button() == Qt::RightButton) {
        if (transforming() || m_drag == Drag::Pending)
            return; // Rechtsklick während des linken Ziehens: schon beim Drücken behandelt
        rightRelease(event, doc);
        return;
    }
    if (event->button() != Qt::LeftButton)
        return;
    Editor& ed = editor();
    switch (m_drag) {
    case Drag::Pending:
        // Zweiter Klick auf die bestehende Auswahl: Skalieren <-> Drehen/Neigen (Einsteiger drehen am Drehgriff)
        if (m_clickOnSelected && !beginner())
            m_mode = m_mode == Mode::Scale ? Mode::Rotate : Mode::Scale;
        break;
    case Drag::Rotate:
        m_preview = computePreview(doc, event->modifiers());
        commitPreview();
        break;
    case Drag::Move:
    case Drag::Handle:
        m_preview = computePreview(doc, event->modifiers());
        if (m_drag == Drag::Handle && beginner() && !m_leaveCopy && m_stamps.isEmpty() && commitBeginnerHandle()) {
            // Einsteiger: Ecke samt Schrift, Seitengriff an Grafiktext = Textfeld
        } else if (Options::instance().integer(QStringLiteral("ws/tools/pick/modifiers")) == 1
            && (event->modifiers() & Qt::ControlModifier) && !m_preview.isIdentity() && m_stamps.isEmpty())
            ed.duplicateSelectionWith(m_preview, QObject::tr("Duplizieren"));
        else if (m_leaveCopy || !m_stamps.isEmpty())
            ed.transformSelectionStamped(m_stamps, m_preview, m_leaveCopy, m_leaveCopy ? QObject::tr("Kopieren") : dragLabel());
        else
            commitPreview();
        if (m_clipDrop != ClipDrop::None && m_drag == Drag::Move) {
            // Rahmen: oberstes nicht gewähltes Objekt unter der Maus
            NodeId frame = 0;
            const QList<const DrawObject*> objects = ed.pickableObjects();
            for (auto it = objects.rbegin(); it != objects.rend(); ++it)
                if (!ed.isSelected((*it)->id()) && (*it)->hitTest(doc, m_canvas.pixelsToDoc(4.0), true)) {
                    frame = (*it)->id();
                    break;
                }
            if (frame != 0) {
                const std::size_t mark = ed.document().undoMark();
                if (ed.placeInsideFrame(frame, m_clipDrop == ClipDrop::Replace) != InvalidNodeId)
                    ed.document().mergeUndo(mark, m_clipDrop == ClipDrop::Replace ? QObject::tr("Inhalt ersetzen") : QObject::tr("In Rahmen platzieren"));
            }
        }
        m_clipDrop = ClipDrop::None;
        break;
    case Drag::Marquee: {
        // «Einfach»: ein Klick (ohne Ziehen) auf eine Stelle, an der nur der Hintergrund liegt, wählt ihn (ROKA 19.12.2026)
        if (const QPointF d = event->position() - m_pressScreen; beginner() && !m_addToSelection
            && std::abs(d.x()) + std::abs(d.y()) < kDragThreshold) {
            const DrawObject* bg = ed.pageBackground();
            if (bg && bg->hitTest(m_pressDoc, m_canvas.pixelsToDoc(4.0), true) && ed.selectPageBackground())
                break;
        }
        // Nur vollständig umschlossene Objekte
        const QRectF area = QRectF(m_pressDoc, doc).normalized();
        QList<NodeId> ids = m_addToSelection ? ed.selection() : QList<NodeId>();
        for (const DrawObject* o : ed.pickableObjects()) {
            if (area.contains(o->boundingRect()) && !ids.contains(o->id()))
                ids.append(o->id());
        }
        ed.setSelection(ids, true);
        break;
    }
    case Drag::Guide: {
        m_canvas.setGuidePreview(std::nullopt);
        if (!m_guideMoved) {
            // Zweiter Klick auf die ausgewählte Hilfslinie: Drehgriffe ein/aus
            if (m_guideClickOnSelected) {
                m_guideRotateMode = !m_guideRotateMode;
                m_guidePivot.reset();
            }
        } else if (!m_canvas.rect().contains(event->position().toPoint())) {
            // Zurück ins Lineal (aus der Zeichenfläche hinaus) gezogen: löschen
            ed.removeGuide(m_guide);
        } else {
            ed.setGuide(m_guide, m_guideCurrent, QObject::tr("Hilfslinie verschieben"));
            m_guidePivot.reset();
        }
        break;
    }
    case Drag::GuideRotate:
        m_canvas.setGuidePreview(std::nullopt);
        if (event->modifiers() & Qt::ControlModifier) // wie beim Objektdrehen: Strg beim Loslassen zählt
            m_guideCurrent = rotatedGuide(m_guideStart, m_guidePivotStart, snapAngle(m_guideCurrent.angle));
        ed.setGuide(m_guide, m_guideCurrent, QObject::tr("Hilfslinie drehen"));
        break;
    case Drag::GuideAnchor:
        m_canvas.update();
        break;
    case Drag::Baseline:
        m_canvas.setBaselinePreview(std::nullopt);
        if (m_baselineMoved) // Umschalt/Strg beim Loslassen zählen auch
            dragBaseline(doc, event->modifiers());
        if (m_baselineMoved && !(m_baselineCurrent == m_baselineStart))
            Options::instance().apply(m_baselineCurrent.toOptions(), m_baselineLabel);
        break;
    case Drag::Center:
    case Drag::None:
    case Drag::RightPending:
    case Drag::RightMove:
        break;
    }
    m_drag = Drag::None;
    m_handle = NoHandle;
    m_preview = QTransform();
    m_leaveCopy = false;
    m_stamps.clear();
    m_dragTimer.invalidate();
    m_snapEngine.reset();
    m_snapResult = SnapResult();
    m_canvas.update();
    updateHoverCursor(event->position(), doc);
}

QTransform PickTool::computePreview(const QPointF& doc, Qt::KeyboardModifiers mods) const
{
    // Klassisch: Umschalt = von der Mitte, Strg = Beschränkung;
    // Windows-Standard: Umschalt = Beschränkung, Alt = von der Mitte (Strg = Kopie beim Loslassen)
    const bool windows = Options::instance().integer(QStringLiteral("ws/tools/pick/modifiers")) == 1;
    const bool shift = windows ? bool(mods & Qt::AltModifier) : bool(mods & Qt::ShiftModifier);
    const bool ctrl = windows ? bool(mods & Qt::ShiftModifier) : bool(mods & Qt::ControlModifier);
    QPointF delta = doc - m_pressDoc;
    m_snapResult = SnapResult();

    if (m_drag == Drag::Rotate) {
        // Drehgriff (Einsteiger): um die Mitte der Auswahl. Ein einzelnes Objekt rastet bei Vielfachen von 45° ein (3°
        // Fang), mit Umschalt in den Winkelschritten der Optionen
        const QPointF c = m_rotateCenter;
        const QPointF a = m_pressDoc - c;
        const QPointF n = doc - c;
        double deg = normalizeDegrees(qRadiansToDegrees(std::atan2(n.y(), n.x()) - std::atan2(a.y(), a.x())));
        const QList<const DrawObject*> objects = editor().selectedObjects();
        const double start = objects.size() == 1 ? objects.first()->rotationAngle() : 0.0;
        if (mods & (Qt::ShiftModifier | Qt::ControlModifier)) {
            deg = snapAngle(start + deg) - start;
        } else {
            const double magnet = std::round((start + deg) / 45.0) * 45.0;
            if (std::abs(start + deg - magnet) < 3.0)
                deg = magnet - start;
        }
        return xform::rotation(deg, c);
    }

    if (m_drag == Drag::Move || m_drag == Drag::RightMove) {
        // Gleiche Abstände (B3): nur Richtungen, die das übrige Einrasten nicht festgelegt hat
        bool lockX = false, lockY = false;
        if (ctrl) { // nur waagrecht oder senkrecht; die freie Richtung rastet weiter ein (ROKA 06.12.)
            const bool horizontal = std::abs(delta.x()) > std::abs(delta.y());
            lockX = !horizontal;
            lockY = horizontal;
            if (horizontal)
                delta.setY(0);
            else
                delta.setX(0);
            if (m_snapEngine) {
                SnapResult r;
                const QPointF snapped = m_snapEngine->snapDelta(m_snapSources, delta, &r);
                if (r.snapped() && std::abs(horizontal ? snapped.x() - delta.x() : snapped.y() - delta.y()) > 1e-9) {
                    if (horizontal)
                        delta.setX(snapped.x());
                    else
                        delta.setY(snapped.y());
                    m_snapResult = r;
                    lockX = lockY = true;
                }
            }
        } else if (m_snapEngine) {
            const QPointF raw = delta;
            delta = m_snapEngine->snapDelta(m_snapSources, delta, &m_snapResult);
            lockX = std::abs(delta.x() - raw.x()) > 1e-9;
            lockY = std::abs(delta.y() - raw.y()) > 1e-9;
            // Sonst rastet womöglich Mitte oder Rand des Textrahmens an einer Rasterlinie ein
            SnapResult base;
            if (const std::optional<double> y = m_snapEngine->snapBaselineY(m_baselineSources, QPointF(delta.x(), raw.y()), &base)) {
                delta.setY(*y);
                m_snapResult = base;
                lockY = true;
            }
        }
        if (m_snapEngine)
            delta = m_snapEngine->snapSpacing(m_dragBounds, delta, lockX, lockY, &m_snapResult);
        return xform::translation(delta);
    }

    const QRectF& b = m_dragBounds;
    const QPointF grabbed = handleDocPoint(m_handle, b);
    const QPointF anchor = shift ? b.center() : handleDocPoint((m_handle + 4) % HandleCount, b);

    if (m_mode == Mode::Scale) {
        if (isCorner(m_handle) && !ctrl) {
            // Ecke proportional (ROKA 06.12.): zuerst den Faktor aus der Diagonale, dann die so entstehende Ecke
            // einrasten. Rastet sie an einer senkrechten bzw. waagrechten Linie, bestimmt diese den Faktor; sonst
            // läge die Ecke nach der Projektion wieder neben der Hilfslinie.
            const QPointF v0 = grabbed - anchor;
            const double len2 = QPointF::dotProduct(v0, v0);
            double s = len2 > 0.0 ? QPointF::dotProduct(grabbed + delta - anchor, v0) / len2 : 1.0;
            if (m_snapEngine) {
                const QPointF corner = anchor + v0 * s;
                const SnapResult r = m_snapEngine->snap(corner);
                if (r.snapped()) {
                    const double dx = r.point.x() - corner.x(), dy = r.point.y() - corner.y();
                    const bool useX = std::abs(v0.x()) > 1e-9 && std::abs(dx) > 1e-9;
                    const bool useY = std::abs(v0.y()) > 1e-9 && std::abs(dy) > 1e-9;
                    const double sx = useX ? (r.point.x() - anchor.x()) / v0.x() : s;
                    const double sy = useY ? (r.point.y() - anchor.y()) / v0.y() : s;
                    // Beide Richtungen verschoben (Knoten): die mit der kleineren Änderung des Faktors
                    if (useX && (!useY || std::abs(sx - s) <= std::abs(sy - s)))
                        s = sx;
                    else if (useY)
                        s = sy;
                    m_snapResult = r;
                    m_snapResult.point = anchor + v0 * s;
                }
                // Gleiche Abstände (B3): bewegte Kante der Ecke einrasten; die Richtung mit der kleineren Änderung des
                // Faktors gilt (von der Mitte aus nur anzeigen)
                if (m_snapEngine->spacingEnabled() && !m_snapResult.snapped() && !shift && s > 0.0) {
                    const QPointF moved = anchor + v0 * s;
                    const QPointF c = m_snapEngine->snapSpacingEdges(xform::scaling(s, s, anchor).mapRect(b), handleEdges(m_handle),
                                                                     false, false, nullptr);
                    const double sx = c.x() != 0.0 && std::abs(v0.x()) > 1e-9 ? (moved.x() + c.x() - anchor.x()) / v0.x() : s;
                    const double sy = c.y() != 0.0 && std::abs(v0.y()) > 1e-9 ? (moved.y() + c.y() - anchor.y()) / v0.y() : s;
                    if (sx != s && (sy == s || std::abs(sx - s) <= std::abs(sy - s)))
                        s = sx;
                    else if (sy != s)
                        s = sy;
                }
                m_snapEngine->markSpacing(xform::scaling(s, s, anchor).mapRect(b), false, &m_snapResult);
            }
            return xform::scaling(s, s, anchor);
        }
        if (m_snapEngine && !ctrl) {
            m_snapResult = m_snapEngine->snap(grabbed + delta);
            if (m_snapResult.snapped())
                delta = m_snapResult.point - grabbed;
            // Gleiche Abstände (B3): die bewegte Kante (Seitengriff) einrasten, wenn sonst nichts eingerastet ist
            else if (!isCorner(m_handle) && !shift) {
                QRectF moved = b;
                if (m_handle == Left)
                    moved.setLeft(b.left() + delta.x());
                else if (m_handle == Right)
                    moved.setRight(b.right() + delta.x());
                else if (m_handle == Top)
                    moved.setTop(b.top() + delta.y());
                else
                    moved.setBottom(b.bottom() + delta.y());
                if (moved.width() > 0 && moved.height() > 0)
                    delta += m_snapEngine->snapSpacingEdges(moved, handleEdges(m_handle), false, false, nullptr);
            }
        }
        const QPointF v0 = grabbed - anchor;
        const QPointF v1 = grabbed + delta - anchor;
        double sx = 1.0;
        double sy = 1.0;
        if (isCorner(m_handle)) {
            // Ecke: proportional; Faktor = Projektion der Mausbewegung auf die Diagonale
            const double len2 = QPointF::dotProduct(v0, v0);
            double s = len2 > 0.0 ? QPointF::dotProduct(v1, v0) / len2 : 1.0;
            if (ctrl)
                s = snapScale(s);
            sx = sy = s;
        } else if (m_handle == Left || m_handle == Right) {
            sx = v0.x() != 0.0 ? v1.x() / v0.x() : 1.0;
            if (ctrl)
                sx = snapScale(sx);
        } else {
            sy = v0.y() != 0.0 ? v1.y() / v0.y() : 1.0;
            if (ctrl)
                sy = snapScale(sy);
        }
        if (m_snapEngine) // gleiche Abstände an der neuen Grösse anzeigen (B3)
            m_snapEngine->markSpacing(xform::scaling(sx, sy, anchor).mapRect(b), false, &m_snapResult);
        return xform::scaling(sx, sy, anchor);
    }

    // Dreh-/Neigemodus
    if (isCorner(m_handle)) {
        const QPointF c = rotationCenter();
        const QPointF a = m_pressDoc - c;
        const QPointF n = doc - c;
        double deg = normalizeDegrees(qRadiansToDegrees(std::atan2(n.y(), n.x()) - std::atan2(a.y(), a.x())));
        if (ctrl)
            deg = snapAngle(deg);
        return xform::rotation(deg, c);
    }
    if (m_handle == Top || m_handle == Bottom) {
        const double arm = grabbed.y() - anchor.y();
        if (arm == 0.0)
            return QTransform();
        double deg = qRadiansToDegrees(std::atan(delta.x() / arm));
        if (ctrl)
            deg = snapAngle(deg);
        return xform::skewing(deg, 0.0, anchor);
    }
    const double arm = grabbed.x() - anchor.x();
    if (arm == 0.0)
        return QTransform();
    double deg = qRadiansToDegrees(std::atan(delta.y() / arm));
    if (ctrl)
        deg = snapAngle(deg);
    return xform::skewing(0.0, deg, anchor);
}

QString PickTool::dragLabel() const
{
    if (m_drag == Drag::Move)
        return QObject::tr("Verschieben");
    if (m_drag == Drag::Rotate)
        return QObject::tr("Drehen");
    if (m_mode == Mode::Scale)
        return isCorner(m_handle) ? QObject::tr("Skalieren") : QObject::tr("Strecken");
    return isCorner(m_handle) ? QObject::tr("Drehen") : QObject::tr("Neigen");
}

void PickTool::commitPreview()
{
    if (m_preview.isIdentity())
        return;
    const QString label = dragLabel();

    // Drehpunkt wandert beim Verschieben mit; nach Skalieren wieder in die Mitte
    if (m_drag == Drag::Move && m_centerSet)
        m_center = m_preview.map(m_center);
    else if (m_mode == Mode::Scale)
        m_centerSet = false;

    editor().transformSelection(m_preview, label);
}

void PickTool::cancelDrag()
{
    if (m_drag == Drag::Guide || m_drag == Drag::GuideRotate || m_drag == Drag::GuideAnchor)
        m_canvas.setGuidePreview(std::nullopt);
    if (m_drag == Drag::Baseline)
        m_canvas.setBaselinePreview(std::nullopt);
    m_drag = Drag::None;
    m_handle = NoHandle;
    m_preview = QTransform();
    m_leaveCopy = false;
    m_stamps.clear();
    m_snapEngine.reset();
    m_snapResult = SnapResult();
    m_canvas.update();
}

void PickTool::updateHoverCursor(const QPointF& screen, const QPointF& doc)
{
    if (m_pickTarget || m_placeInFront)
        return; // der Mauszeiger zeigt, dass ein Ziel gesucht wird (bis zum Klick oder Esc)
    const Editor& ed = editor();
    if (!ed.selection().isEmpty()) {
        if (beginner() && !selectionFullyLocked() && hitsRotateHandle(screen)) {
            m_canvas.setCursor(rotateCursor());
            return;
        }
        if (m_mode == Mode::Rotate && hitsCenter(screen)) {
            m_canvas.setCursor(Qt::CrossCursor);
            return;
        }
        const int h = handleAt(screen);
        if (h != NoHandle) {
            if (m_mode == Mode::Rotate) {
                if (isCorner(h))
                    m_canvas.setCursor(rotateCursor());
                else
                    m_canvas.setCursor(h == Top || h == Bottom ? Qt::SizeHorCursor : Qt::SizeVerCursor);
            } else if (h == TopLeft || h == BottomRight) {
                m_canvas.setCursor(Qt::SizeFDiagCursor);
            } else if (h == TopRight || h == BottomLeft) {
                m_canvas.setCursor(Qt::SizeBDiagCursor);
            } else {
                m_canvas.setCursor(h == Left || h == Right ? Qt::SizeHorCursor : Qt::SizeVerCursor);
            }
            return;
        }
    }
    if (m_canvas.baselineHandleAt(screen) >= 0) {
        m_canvas.setCursor(Qt::SizeVerCursor);
        return;
    }
    if (const int sel = m_canvas.selectedGuide(); sel >= 0 && m_guideRotateMode) {
        const Guide g = ed.guides().value(sel);
        QPointF a;
        QPointF b;
        const QPointF pivot = m_canvas.toScreen(guidePivot(g));
        if (std::hypot(screen.x() - pivot.x(), screen.y() - pivot.y()) <= 7.0) {
            m_canvas.setCursor(Qt::SizeAllCursor);
            return;
        }
        if (m_canvas.guideSegment(g, 16.0, &a, &b)
            && (std::hypot(screen.x() - a.x(), screen.y() - a.y()) <= 9.0
                || std::hypot(screen.x() - b.x(), screen.y() - b.y()) <= 9.0)) {
            m_canvas.setCursor(rotateCursor());
            return;
        }
    }
    if (const int g = guideUnder(screen, QGuiApplication::keyboardModifiers()); g >= 0) {
        const Guide guide = ed.guides().at(g);
        m_canvas.setCursor(guide.isHorizontal() ? Qt::SizeVerCursor
                           : guide.isVertical() ? Qt::SizeHorCursor
                                                : Qt::SizeAllCursor);
        return;
    }
    const DrawObject* hit = ed.objectAt(doc, m_canvas.pixelsToDoc(4.0));
    if (hit) {
        m_canvas.setCursor(ed.isSelected(hit->id()) ? Qt::SizeAllCursor : Qt::ArrowCursor);
        return;
    }
    m_canvas.setCursor(Qt::ArrowCursor);
}

int PickTool::guideUnder(const QPointF& screen, Qt::KeyboardModifiers modifiers) const
{
    // Mit Alt gilt der Klick dem Objekt, auch wenn genau dort eine Hilfslinie liegt
    return modifiers & Qt::AltModifier ? -1 : m_canvas.guideAt(screen);
}

bool PickTool::keyPress(QKeyEvent* event)
{
    Editor& ed = editor();
    if ((event->key() == Qt::Key_W || event->key() == Qt::Key_R) && m_drag == Drag::Move && !event->isAutoRepeat()) {
        // SuperClip beim Ziehen: W fügt hinzu, R ersetzt den Inhalt des Rahmens unter der Maus
        m_clipDrop = event->key() == Qt::Key_W ? ClipDrop::Add : ClipDrop::Replace;
        m_canvas.update();
        return true;
    }
    if (event->key() == Qt::Key_Space && transforming()) {
        // Leertaste während des Ziehens: Kopie in der aktuellen Lage stempeln und weiterziehen
        if (!event->isAutoRepeat() && !m_preview.isIdentity())
            m_stamps << m_preview;
        m_canvas.update();
        return true;
    }
    switch (event->key()) {
    case Qt::Key_Escape:
        if (m_placeInFront || m_pickTarget) {
            m_placeInFront.reset();
            m_pickTarget = nullptr;
            m_canvas.setCursor(Qt::ArrowCursor);
        } else if (m_drag != Drag::None) {
            cancelDrag();
        } else if (ed.editedSuperClip() != 0) {
            ed.endSuperClipEdit(); // SuperClip bearbeiten beenden wie "Fertig"
        } else {
            ed.clearSelection();
            m_canvas.setSelectedGuide(-1);
        }
        return true;
    default:
        return false;
    }
}

bool PickTool::claimsKey(const QKeyEvent* event) const
{
    return ((event->key() == Qt::Key_Space && transforming()) || ((event->key() == Qt::Key_W || event->key() == Qt::Key_R) && m_drag == Drag::Move));
}

bool PickTool::nudge(const QPointF& delta)
{
    Editor& ed = editor();
    if (ed.selection().isEmpty())
        return false;
    if (m_centerSet)
        m_center += delta;
    ed.transformSelection(xform::translation(delta), QObject::tr("Schubsen"));
    return true;
}

void PickTool::dragBaseline(const QPointF& doc, Qt::KeyboardModifiers mods)
{
    const double height = editor().currentPage().size().height();
    const double dy = doc.y() - m_pressDoc.y();
    const double y = m_baselineStart.line(m_baseline) + dy;
    const int count = m_baselineStart.count(height);
    if (mods & Qt::ShiftModifier) {
        m_baselineCurrent = m_baselineStart.shifted(dy);
        m_baselineLabel = QObject::tr("Grundlinienraster verschieben");
    } else if ((mods & Qt::ControlModifier) || (m_baseline > 0 && m_baseline < count - 1)) {
        m_baselineCurrent = m_baselineStart.withLineAt(m_baseline, y);
        m_baselineLabel = QObject::tr("Grundlinie verschieben");
    } else {
        m_baselineCurrent = m_baseline == 0 ? m_baselineStart.withFirstAt(y, height) : m_baselineStart.withLastAt(y, height);
        m_baselineLabel = QObject::tr("Grundlinienraster dehnen");
    }
}

QString PickTool::baselineTip() const
{
    const BaselineGrid& g = m_baselineCurrent;
    if (m_baselineLabel == QObject::tr("Grundlinie verschieben")) {
        const double offset = g.moved.value(m_baseline);
        return QObject::tr("Linie %1: %2 mm (%3%4 mm)")
            .arg(m_baseline + 1)
            .arg(g.line(m_baseline), 0, 'f', 1)
            .arg(offset >= 0 ? QStringLiteral("+") : QString())
            .arg(offset, 0, 'f', 1);
    }
    return QObject::tr("Oben %1 mm · Abstand %2 mm · Unten %3 mm")
        .arg(g.top, 0, 'f', 1)
        .arg(g.step, 0, 'f', 2)
        .arg(g.bottom, 0, 'f', 1);
}

void PickTool::paintOverlay(QPainter& p)
{
    const Editor& ed = editor();
    const QTransform view = m_canvas.viewTransform();
    p.save();
    // Eine Tabelle gewählt: Spalten- und Zeilenköpfe wie in Office
    if (ed.selection().size() == 1 && m_drag == Drag::None)
        if (const auto* table = ed.document().findAs<TableObject>(ed.selection().first()))
            TableTool::paintHeaders(p, m_canvas, *table, nullptr);

    // Grundlinienraster ziehen: Masse neben der Maus
    if (m_drag == Drag::Baseline && m_baselineMoved) {
        QFont f = m_canvas.font();
        f.setPointSizeF(f.pointSizeF() * 0.9);
        p.setFont(f);
        const QString tip = baselineTip();
        const QPointF at = m_canvas.toScreen(m_currentDoc) + QPointF(14, -10);
        QRectF box = QFontMetricsF(f).boundingRect(tip).adjusted(-4, -2, 4, 2);
        box.moveTopLeft(QPointF(std::min(at.x(), m_canvas.width() - box.width() - 4), at.y() - box.height()));
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(255, 255, 225));
        p.drawRect(box);
        p.setPen(QColor(0x10, 0x30, 0x90));
        p.drawText(box, Qt::AlignCenter, tip);
    }

    // Fadenkreuz über die ganze Zeichenfläche (Optionen > Hilfsmittel 'Auswahl')
    if (Options::instance().flag(QStringLiteral("ws/tools/pick/crosshair")) && !std::isnan(m_hover.x())) {
        p.setPen(QPen(QColor(0x60, 0x60, 0x60), 1, Qt::DotLine));
        const QPointF s = m_canvas.toScreen(m_hover);
        p.drawLine(QPointF(0, s.y()), QPointF(m_canvas.width(), s.y()));
        p.drawLine(QPointF(s.x(), 0), QPointF(s.x(), m_canvas.height()));
    }
    if ((m_drag == Drag::Move || m_drag == Drag::Handle || m_drag == Drag::RightMove || m_drag == Drag::Rotate) && !m_preview.isIdentity()) {
        // Vorschau: Original bleibt stehen, die neue Lage erscheint als blauer Umriss. "Komplexe
        // Objekte neu zeichnen": nach der Verzögerung erscheint das Objekt selbst
        const Options& opt = Options::instance();
        if (opt.flag(QStringLiteral("ws/tools/pick/redrawComplex"))
            && m_dragTimer.isValid() && m_dragTimer.elapsed() >= opt.number(QStringLiteral("ws/tools/pick/delay")) * 1000.0) {
            for (const DrawObject* o : ed.selectedObjects())
                m_canvas.paintObjectPreview(p, *o, m_preview);
        }
        // Gestempelte Kopien (Leertaste) erscheinen schon als Objekt
        for (const QTransform& stamp : m_stamps)
            for (const DrawObject* o : ed.selectedObjects())
                m_canvas.paintObjectPreview(p, *o, stamp);
        p.setPen(QPen(Canvas::previewColor(), 1.0));
        p.setBrush(Qt::NoBrush);
        const QTransform m = m_preview * view;
        for (const DrawObject* o : ed.selectedObjects())
            p.drawPath(m.map(node_cast<TextObject>(o) ? o->snapPath() : o->path()));
        if (m_leaveCopy && !std::isnan(m_hover.x())) {
            // Kopie beim Loslassen: Pluszeichen neben dem Mauszeiger
            const QPointF s = m_canvas.toScreen(m_hover) + QPointF(14, 14);
            p.setPen(QPen(Qt::white, 4.0));
            p.drawLine(s - QPointF(5, 0), s + QPointF(5, 0));
            p.drawLine(s - QPointF(0, 5), s + QPointF(0, 5));
            p.setPen(QPen(Qt::black, 1.5));
            p.drawLine(s - QPointF(5, 0), s + QPointF(5, 0));
            p.drawLine(s - QPointF(0, 5), s + QPointF(0, 5));
        }
        m_canvas.paintSnapHint(p, m_snapResult);
        if (m_drag == Drag::Rotate && !std::isnan(m_hover.x())) {
            // Winkel neben dem Mauszeiger, für Einsteiger im Uhrzeigersinn (eine Vierteldrehung nach rechts = 90°; die
            // Eigenschaftsleiste von «Fortgeschritten» zählt weiter gegen den Uhrzeigersinn)
            const QList<const DrawObject*> objects = ed.selectedObjects();
            const double turned = qRadiansToDegrees(std::atan2(m_preview.m12(), m_preview.m11()));
            double angle = objects.size() == 1 ? objects.first()->rotationAngle() + turned : turned;
            angle = std::fmod(std::fmod(angle, 360.0) + 360.0, 360.0);
            if (angle > 359.95)
                angle = 0.0;
            const QString tip = QStringLiteral("%1°").arg(QLocale().toString(angle, 'f', 0));
            QFont f = m_canvas.font();
            p.setFont(f);
            const QPointF at = m_canvas.toScreen(m_hover) + QPointF(16, 18);
            const QRectF box = QFontMetricsF(f).boundingRect(tip).adjusted(-6, -3, 6, 3).translated(at);
            p.setRenderHint(QPainter::Antialiasing);
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(0x2b, 0x2d, 0x31, 230));
            p.drawRoundedRect(box, 4, 4);
            p.setPen(Qt::white);
            p.drawText(box, Qt::AlignCenter, tip);
        }
    } else if (m_drag == Drag::Marquee) {
        QPen pen(QColor(80, 80, 80), 1.0, Qt::DashLine);
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);
        p.drawRect(QRectF(m_canvas.toScreen(m_pressDoc), m_canvas.toScreen(m_currentDoc)).normalized());
    } else if (beginner() && ed.pageBackgroundSelected()) {
        paintBackgroundMark(p);
    } else if (selectionFullyLocked()) {
        paintLockHandles(p, ed.selectionBounds());
    } else if (!ed.selection().isEmpty() && beginner()) {
        paintBeginnerHandles(p, ed.selectionBounds()); // ohne Laschen zum Verketten
    } else if (!ed.selection().isEmpty()) {
        paintHandles(p, ed.selectionBounds());
        m_canvas.paintTextChain(p, selectedTextChain(), std::nullopt);
    } else if (m_canvas.selectedGuide() >= 0 && m_drag != Drag::GuideRotate) {
        paintGuideHandles(p);
    }
    p.restore();
}

QList<TextFrameGeometry> PickTool::selectedTextChain() const
{
    const QList<const DrawObject*> objects = editor().selectedObjects();
    if (objects.size() != 1)
        return {};
    const auto* text = node_cast<TextObject>(objects.first());
    if (!text || text->kind() != TextObject::Kind::Paragraph || editor().isLocked(text->id()))
        return {};
    return m_canvas.textChainGeometry(text->id());
}

QPointF PickTool::guidePivot(const Guide& g) const
{
    return m_guidePivot.value_or(g.anchor);
}

// --- Griffe für Einsteiger («Einfach», ROKA 15.12.2026) ---------------------------------------------------------------

namespace {

constexpr double kRotateHandleRadius = 10.0; // px
constexpr double kRotateHandleGap = 26.0;    // Abstand der Mitte vom unteren Griff, px

bool containsText(const Node& n)
{
    if (node_cast<TextObject>(&n))
        return true;
    for (int i = 0; i < n.childCount(); ++i)
        if (containsText(*n.child(i)))
            return true;
    return false;
}

} // namespace

bool PickTool::beginner() const
{
    return m_canvas.beginnerHandles();
}

const TextObject* PickTool::widthAdjustableText() const
{
    const QList<const DrawObject*> objects = editor().selectedObjects();
    if (objects.size() != 1)
        return nullptr;
    const auto* text = node_cast<TextObject>(objects.first());
    return text && Editor::textWidthAdjustable(*text) ? text : nullptr;
}

bool PickTool::handleShown(int handle) const
{
    if (!beginner())
        return true;
    // Waagrechte bzw. senkrechte Linie: nur die Griffe an den Enden (Ecken und die Griffe der fehlenden Höhe bzw.
    // Breite lägen doppelt übereinander)
    const QRectF bounds = editor().selectionBounds();
    const bool flat = bounds.height() < 1e-3;
    const bool thin = bounds.width() < 1e-3;
    if (isCorner(handle))
        return !flat && !thin;
    if ((handle == Top || handle == Bottom) && flat)
        return false;
    if ((handle == Left || handle == Right) && thin)
        return false;
    // Text darin (auch in Gruppen): Seiten- und obere/untere Griffe würden die Schrift strecken
    const QList<const DrawObject*> objects = editor().selectedObjects();
    if (std::none_of(objects.begin(), objects.end(), [](const DrawObject* o) { return containsText(*o); }))
        return true;
    const TextObject* text = widthAdjustableText();
    if (!text)
        return false;
    if (handle == Left || handle == Right)
        return true; // Breite (Grafiktext wird zum Textfeld)
    return text->kind() == TextObject::Kind::Paragraph && !text->growsWithText(); // fester Rahmen: Höhe ohne Strecken
}

QPointF PickTool::rotateHandlePoint(const QRectF& bounds) const
{
    const QPointF bottom = handleScreenPoint(Bottom, bounds);
    if (bottom.y() + kRotateHandleGap + kRotateHandleRadius + 2.0 <= m_canvas.height())
        return bottom + QPointF(0, kRotateHandleGap);
    return handleScreenPoint(Top, bounds) - QPointF(0, kRotateHandleGap); // unten kein Platz: darüber
}

bool PickTool::hitsRotateHandle(const QPointF& screen) const
{
    if (editor().selection().isEmpty())
        return false;
    const QPointF d = rotateHandlePoint(editor().selectionBounds()) - screen;
    return std::hypot(d.x(), d.y()) <= kRotateHandleRadius + 2.0;
}

bool PickTool::commitBeginnerHandle()
{
    Editor& ed = editor();
    if (m_preview.isIdentity())
        return true;
    if (isCorner(m_handle)) {
        // Ecke: gleichmässig, die Schrift von Textfeldern und Mengentext wächst mit
        m_centerSet = false;
        ed.scaleSelectionWithText(m_preview, m_preview.m11(), QObject::tr("Skalieren"));
        return true;
    }
    const TextObject* text = widthAdjustableText();
    if (!text || (m_handle != Left && m_handle != Right) || text->kind() != TextObject::Kind::Artistic)
        return false; // Mengentext: der Rahmen nimmt die Breite auf (wie bisher)
    // Grafiktext am Seitengriff: wird zum Textfeld in der neuen Breite
    const QRectF moved = m_preview.mapRect(m_dragBounds);
    m_centerSet = false;
    return ed.setTextFrameSpan(text->id(), moved.left(), moved.right(), m_handle == Left, QObject::tr("Textbreite"));
}

void PickTool::paintBeginnerHandles(QPainter& p, const QRectF& bounds) const
{
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    const QColor accent = theme::color(theme::Ui::Accent);
    // Rahmen durch die Griffe
    const QRectF box = m_canvas.viewTransform().mapRect(bounds).adjusted(-kHandleOffset, -kHandleOffset, kHandleOffset, kHandleOffset);
    p.setPen(QPen(accent, 1.0));
    p.setBrush(Qt::NoBrush);
    p.drawRect(box);
    p.setPen(QPen(accent, 1.2));
    p.setBrush(Qt::white);
    for (int h = 0; h < HandleCount; ++h) {
        if (!handleShown(h))
            continue;
        const QPointF c = handleScreenPoint(h, bounds);
        if (isCorner(h)) {
            p.drawEllipse(c, 5.0, 5.0);
        } else {
            // Seiten: kleine Balken längs der Kante
            const bool horizontal = h == Top || h == Bottom;
            const QSizeF s = horizontal ? QSizeF(16, 6) : QSizeF(6, 16);
            p.drawRoundedRect(QRectF(c - QPointF(s.width() / 2, s.height() / 2), s), 3, 3);
        }
    }
    // Drehgriff: Kreis mit Pfeil
    const QPointF r = rotateHandlePoint(bounds);
    p.setPen(QPen(QColor(0, 0, 0, 40), 3.0));
    p.drawEllipse(r, kRotateHandleRadius, kRotateHandleRadius);
    p.setPen(QPen(accent, 1.2));
    p.setBrush(Qt::white);
    p.drawEllipse(r, kRotateHandleRadius, kRotateHandleRadius);
    QPen glyph(QColor(0x3a, 0x3d, 0x42), 1.4);
    glyph.setCapStyle(Qt::RoundCap);
    p.setPen(glyph);
    p.setBrush(Qt::NoBrush);
    const QRectF arc(r.x() - 5.0, r.y() - 5.0, 10.0, 10.0);
    p.drawArc(arc, 60 * 16, 280 * 16);
    // Pfeilspitze am Bogenende (oben rechts)
    const double t = qDegreesToRadians(60.0);
    const QPointF tip(r.x() + 5.0 * std::cos(t), r.y() - 5.0 * std::sin(t));
    p.setBrush(QColor(0x3a, 0x3d, 0x42));
    p.setPen(Qt::NoPen);
    p.drawPolygon(QPolygonF{tip + QPointF(-3.2, -1.6), tip + QPointF(1.6, -0.4), tip + QPointF(-0.8, 3.0)});
    p.restore();
}

void PickTool::paintGuideHandles(QPainter& p) const
{
    const Guide g = editor().guides().value(m_canvas.selectedGuide());
    QPointF a;
    QPointF b;
    if (!m_canvas.guideSegment(g, 16.0, &a, &b))
        return;
    p.setPen(QPen(Qt::black, 1.0));
    const QPointF n = g.normal(); // Bildschirm und Dokument haben dieselbe Achsrichtung
    if (m_guideRotateMode) {
        drawRotateGlyph(p, a, -g.direction());
        drawRotateGlyph(p, b, g.direction());
        const QPointF c = m_canvas.toScreen(guidePivot(g));
        p.setBrush(Qt::white);
        p.drawEllipse(c, 5.0, 5.0);
        p.setBrush(Qt::black);
        p.drawEllipse(c, 1.5, 1.5);
    } else {
        // kleine Doppelpfeile quer zur Linie an beiden Enden: Hilfslinie ist ausgewählt
        for (const QPointF& end : {a, b}) {
            p.drawLine(end - n * 6.0, end + n * 6.0);
            p.setBrush(Qt::black);
            drawArrowHead(p, end + n * 6.0, n);
            drawArrowHead(p, end - n * 6.0, -n);
        }
    }
}

void PickTool::paintLockHandles(QPainter& p, const QRectF& bounds) const
{
    // Kleine Schlösser statt Griffe
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    for (int h = 0; h < HandleCount; ++h) {
        const QPointF c = handleScreenPoint(h, bounds);
        p.setPen(QPen(Qt::black, 1.2));
        p.setBrush(Qt::NoBrush);
        p.drawArc(QRectF(c.x() - 2.5, c.y() - 5.5, 5.0, 6.0), 0, 180 * 16);
        p.setPen(Qt::NoPen);
        p.setBrush(Qt::black);
        p.drawRect(QRectF(c.x() - 3.5, c.y() - 2.0, 7.0, 5.0));
    }
    p.restore();
}

void PickTool::paintBackgroundMark(QPainter& p) const
{
    // Seitenumriss in der Akzentfarbe, knapp ausserhalb der Seite (der Hintergrund bleibt gesperrt: keine Griffe)
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF page = m_canvas.viewTransform().mapRect(QRectF(QPointF(0, 0), editor().currentPage().size()));
    QColor accent = theme::color(theme::Ui::Accent);
    p.setPen(QPen(accent, 2.0));
    p.setBrush(Qt::NoBrush);
    p.drawRect(page.adjusted(-1.5, -1.5, 1.5, 1.5));
    accent.setAlpha(70);
    p.setPen(QPen(accent, 5.0));
    p.drawRect(page.adjusted(-5.0, -5.0, 5.0, 5.0));
    p.restore();
}

void PickTool::paintHandles(QPainter& p, const QRectF& bounds) const
{
    p.setPen(QPen(Qt::black, 1.0));
    if (m_mode == Mode::Scale) {
        p.setBrush(Qt::black);
        for (int h = 0; h < HandleCount; ++h) {
            const QPointF c = handleScreenPoint(h, bounds);
            p.drawRect(QRectF(c.x() - kHandleSize / 2, c.y() - kHandleSize / 2, kHandleSize, kHandleSize));
        }
        const QPointF c = m_canvas.toScreen(bounds.center());
        p.drawLine(c + QPointF(-3, -3), c + QPointF(3, 3));
        p.drawLine(c + QPointF(-3, 3), c + QPointF(3, -3));
        return;
    }

    const QPointF outward[] = {{-1, -1}, {0, -1}, {1, -1}, {1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}};
    for (int h = 0; h < HandleCount; ++h) {
        const QPointF at = handleScreenPoint(h, bounds);
        if (isCorner(h))
            drawRotateGlyph(p, at, outward[h] / std::sqrt(2.0));
        else
            drawSkewGlyph(p, at, h == Top || h == Bottom);
    }
    const QPointF c = m_canvas.toScreen(rotationCenter());
    p.setBrush(Qt::white);
    p.drawEllipse(c, 5.0, 5.0);
    p.setBrush(Qt::black);
    p.drawEllipse(c, 1.5, 1.5);
}

} // namespace vek
