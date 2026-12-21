#include "Editor.h"
#include "LabelModel.h"

#include "BlurBake.h"
#include "ChartObject.h"
#include "ConnectorObject.h"
#include "ImageObject.h"
#include "ImagePool.h"
#include "Options.h"
#include <QTextDocument>
#include <QTextCursor>
#include "CloneObject.h"
#include "SuperClipObject.h"
#include "BlendObject.h"
#include "Canvas.h"
#include <functional>
#include "Outline.h"
#include "TableObject.h"
#include "TextObject.h"

#include "GroupObject.h"
#include "RectangleObject.h"
#include "PathOps.h"
#include "Serialization.h"
#include "TiledClones.h"
#include "Transaction.h"
#include "Languages.h"

#include <QClipboard>
#include <QCursor>
#include <QGuiApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QMimeData>
#include <QPainterPathStroker>
#include <QSet>

#include <algorithm>
#include <numeric>

namespace vek {

namespace {

// Pfad aus Kindindizes von der Wurzel: ergibt die Zeichenreihenfolge im ganzen Dokument
QList<int> treePath(const Node* n)
{
    QList<int> path;
    for (; n && n->parent(); n = n->parent())
        path.prepend(n->indexInParent());
    return path;
}

// Oberste sichtbare, nicht gesperrte Ebene einer Seite
NodeId topEditableLayer(const Page& page)
{
    for (int i = page.childCount() - 1; i >= 0; --i) {
        auto* layer = node_cast<Layer>(page.child(i));
        if (layer && layer->visible() && !layer->locked())
            return layer->id();
    }
    return InvalidNodeId;
}

} // namespace

Editor::Editor(QObject* parent)
    : QObject(parent)
{
    m_slots.emplace_back();
    setDocument(std::make_unique<Document>(), QString());
}

Editor::~Editor() = default;

void Editor::setDocument(std::unique_ptr<Document> doc, const QString& filePath)
{
    m_slots[std::size_t(m_active)].view = QVariant();
    install(std::move(doc), filePath);
}

void Editor::install(std::unique_ptr<Document> doc, const QString& filePath)
{
    if (m_doc)
        m_doc->disconnect(this);
    m_doc = std::move(doc);
    labelmodel::install(*m_doc); // Etiketten: Änderungen der Seite in die Liste zurückrechnen
    m_filePath = filePath;
    m_doc->setFileName(filePath); // Textvariable «Dateiname»
    m_currentPage = 0;
    m_selection.clear();
    m_selectedGuide = -1;
    m_clipEdit = InvalidNodeId;
    connect(m_doc.get(), &Document::changed, this, &Editor::onDocumentChanged);
    connect(m_doc.get(), &Document::modifiedChanged, this, &Editor::modifiedChanged);
    emit documentReplaced();
    emit currentPageChanged(m_currentPage);
    emit selectionChanged();
}

void Editor::parkActive()
{
    DocumentSlot& slot = m_slots[std::size_t(m_active)];
    m_doc->disconnect(this);
    slot.filePath = m_filePath;
    slot.page = m_currentPage;
    slot.selection = m_selection;
    slot.doc = std::move(m_doc);
}

void Editor::addDocument(std::unique_ptr<Document> doc, const QString& filePath)
{
    parkActive();
    m_slots.emplace_back();
    m_active = int(m_slots.size()) - 1;
    install(std::move(doc), filePath);
}

void Editor::activateDocument(int index)
{
    if (index == m_active || index < 0 || index >= documentCount())
        return;
    parkActive();
    m_active = index;
    DocumentSlot& slot = m_slots[std::size_t(index)];
    const int page = slot.page;
    const QList<NodeId> selection = slot.selection;
    install(std::move(slot.doc), slot.filePath);
    if (page > 0 && page < m_doc->pageCount())
        setCurrentPageIndex(page);
    setSelection(selection);
}

void Editor::closeActiveDocument()
{
    if (documentCount() == 1) {
        setDocument(std::make_unique<Document>(), QString());
        return;
    }
    // Das ruhende Nachbardokument wird aktiv, erst danach fällt das alte weg
    const int closing = m_active;
    activateDocument(closing > 0 ? closing - 1 : 1);
    m_slots.erase(m_slots.begin() + closing);
    if (m_active > closing)
        --m_active;
}

void Editor::syncLinkedEffects()
{
    if (m_syncingEffects)
        return;
    QList<std::pair<NodeId, NodeId>> stale; // Ziel, Quelle
    for (const DrawObject* o : m_doc->allObjects()) {
        const NodeId source = o->effectSource();
        if (source == InvalidNodeId)
            continue;
        const auto* src = m_doc->findAs<DrawObject>(source);
        if (!src || src == o)
            continue;
        std::unique_ptr<Node> probe = serial::fromJson(serial::toJson(*o));
        auto* copy = dynamic_cast<DrawObject*>(probe.get());
        if (!copy)
            continue;
        copy->copyEffects(*src);
        if (serial::properties(*copy) != serial::properties(*o))
            stale << std::pair{o->id(), source};
    }
    if (stale.isEmpty())
        return;
    m_syncingEffects = true;
    Transaction tx(*m_doc, tr("Verknüpfte Effekte"));
    for (const auto& [target, source] : stale) {
        const DrawObject* src = m_doc->findAs<DrawObject>(source);
        tx.modify<DrawObject>(target, [src](DrawObject& d) { d.copyEffects(*src); });
    }
    tx.commitWithoutUndo();
    m_syncingEffects = false;
}

void Editor::linkEffectsFrom(NodeId source)
{
    const DrawObject* src = m_doc->findAs<DrawObject>(source);
    if (!src)
        return;
    Transaction tx(*m_doc, tr("Effekt klonen (verknüpft)"));
    for (NodeId id : topLevelSelection())
        if (id != source && !isLocked(id))
            tx.modify<DrawObject>(id, [src, source](DrawObject& o) {
                o.copyEffects(*src);
                o.setEffectSource(source);
            });
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::unlinkEffects()
{
    Transaction tx(*m_doc, tr("Effektverknüpfung lösen"));
    for (NodeId id : topLevelSelection())
        if (m_doc->findAs<DrawObject>(id)->effectSource() != InvalidNodeId)
            tx.modify<DrawObject>(id, [](DrawObject& o) { o.setEffectSource(InvalidNodeId); });
    if (!tx.isEmpty())
        tx.commit();
}

NodeId Editor::createTiledClones(const TileSettings& s)
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.size() != 1)
        return InvalidNodeId;
    const auto* original = m_doc->findAs<DrawObject>(ids.first());
    if (!original || node_cast<CloneObject>(original))
        return InvalidNodeId;
    const QRectF box = original->boundingRect();
    Transaction tx(*m_doc, tr("Kachel-Klone"));
    auto group = std::make_unique<GroupObject>();
    group->setName(tr("Kachel-Klone"));
    const NodeId groupId = tx.insert(original->parent()->id(), original->indexInParent() + 1, std::move(group));
    for (int r = 0; r < s.rows; ++r)
        for (int c = 0; c < s.columns; ++c) {
            if (r == 0 && c == 0)
                continue; // dort steht das Original
            const QTransform t = tiles::tileTransform(s, box, r, c);
            if (s.linked) {
                auto clone = std::make_unique<CloneObject>(original->id(), false);
                clone->setTransform(t);
                tx.insert(groupId, -1, std::move(clone));
                continue;
            }
            std::unique_ptr<Node> copy = serial::fromJson(serial::toJson(*original), serial::Ids::Drop);
            auto* d = dynamic_cast<DrawObject*>(copy.get());
            if (!d)
                continue;
            d->applyTransform(t);
            // Farbton je Spalte/Zeile drehen (einfarbige Füllung und Kontur)
            if (const double hue = c * s.hueColumn + r * s.hueRow; hue != 0.0) {
                auto shift = [hue](const Color& col) {
                    QColor q = col.toQColor();
                    float h, sat, v, a;
                    q.getHsvF(&h, &sat, &v, &a);
                    q.setHsvF(std::fmod(std::max(0.0f, h) + float(hue / 360.0) + 10.0f, 1.0f), sat, v, a);
                    return Color::fromQColor(q);
                };
                Style st = d->style();
                if (st.fill.type == Fill::Type::Solid)
                    st.fill.color = shift(st.fill.color);
                if (st.stroke)
                    st.stroke = shift(*st.stroke);
                d->setStyle(st);
            }
            tx.insert(groupId, -1, std::move(copy));
        }
    tx.commit();
    setSelection({groupId});
    return groupId;
}

void Editor::syncFieldContext() const
{
    TextObject::setDefaultFieldContext({m_currentPage + 1, m_doc->pageCount()});
}

void Editor::onDocumentChanged()
{
    syncFieldContext();
    syncLinkedEffects();
    // Nach Undo/Redo können ausgewählte Objekte verschwunden oder auf eine andere Seite
    // gewandert sein.
    const int pageCount = m_doc->pageCount();
    if (m_currentPage >= pageCount) {
        m_currentPage = pageCount - 1;
        emit currentPageChanged(m_currentPage);
    }
    QList<NodeId> kept;
    for (NodeId id : std::as_const(m_selection)) {
        const Page* p = m_doc->pageOf(id);
        if (node_cast<DrawObject>(m_doc->find(id)) && (p == &m_doc->masterPage() || p == &currentPage()))
            kept.append(id);
    }
    if (m_selectedGuide >= guides().size()) {
        m_selectedGuide = -1;
        emit guideSelectionChanged(-1);
    }
    const bool selectionChangedNow = kept != m_selection;
    m_selection = kept;
    if (m_clipEdit != InvalidNodeId && !m_doc->findAs<SuperClipObject>(m_clipEdit)) {
        m_clipEdit = InvalidNodeId;
        emit superClipEditChanged(InvalidNodeId);
    }
    emit documentChanged();
    if (selectionChangedNow)
        emit selectionChanged();
}

void Editor::setCurrentPageIndex(int index)
{
    index = std::clamp(index, 0, m_doc->pageCount() - 1);
    if (index == m_currentPage)
        return;
    m_currentPage = index;
    syncFieldContext();
    // Die Liste der sichtbaren Hilfslinien wechselt mit der Seite
    if (m_selectedGuide >= 0) {
        m_selectedGuide = -1;
        emit guideSelectionChanged(-1);
    }
    // Objekte der Masterseite bleiben ausgewählt, die der alten Seite nicht
    QList<NodeId> kept;
    for (NodeId id : std::as_const(m_selection)) {
        if (m_doc->pageOf(id) == &m_doc->masterPage())
            kept.append(id);
    }
    m_selection = kept;
    emit currentPageChanged(index);
    emit selectionChanged();
}

NodeId Editor::activeLayer() const
{
    if (const auto* layer = m_doc->findAs<Layer>(m_activeLayer); layer && layer->visible() && !layer->locked()) {
        const Page* page = m_doc->pageOf(m_activeLayer);
        if (page && (page == &currentPage() || page->master()) && layer->name() != QLatin1String("Symbole"))
            return m_activeLayer;
    }
    return topEditableLayer(currentPage());
}

void Editor::setActiveLayer(NodeId layer)
{
    if (m_activeLayer == layer)
        return;
    m_activeLayer = layer;
    emit documentChanged(); // Objekt-Manager zeigt die aktive Ebene fett
}

NodeId Editor::addLayer(const QString& name, bool master)
{
    const Page& page = master ? m_doc->masterPage() : currentPage();
    // Über der aktiven Ebene, sonst zuoberst
    int index = page.childCount();
    if (const Node* active = m_doc->find(m_activeLayer); active && active->parent() == &page)
        index = active->indexInParent() + 1;
    auto layer = std::make_unique<Layer>();
    layer->setName(name);
    Transaction tx(*m_doc, tr("Neue Ebene"));
    const NodeId id = tx.insert(page.id(), index, std::move(layer));
    tx.commit();
    m_activeLayer = id;
    emit documentChanged();
    return id;
}

bool Editor::deleteLayer(NodeId id)
{
    const auto* layer = m_doc->findAs<Layer>(id);
    if (!layer)
        return false;
    const Node* page = layer->parent();
    int layers = 0;
    for (int i = 0; i < page->childCount(); ++i)
        layers += node_cast<Layer>(page->child(i)) ? 1 : 0;
    if (layers <= 1)
        return false;
    QList<NodeId> keep;
    for (NodeId s : m_selection)
        if (!layer->isAncestorOf(m_doc->find(s)))
            keep << s;
    setSelection(keep);
    Transaction tx(*m_doc, tr("Ebene löschen"));
    tx.remove(id);
    tx.commit();
    if (m_activeLayer == id)
        m_activeLayer = InvalidNodeId;
    return true;
}

void Editor::setLayerVisible(NodeId id, bool on)
{
    Transaction tx(*m_doc, on ? tr("Ebene einblenden") : tr("Ebene ausblenden"));
    tx.modify<Layer>(id, [on](Layer& l) { l.setVisible(on); });
    tx.commit();
    dropUneditableFromSelection();
}

void Editor::setLayerLocked(NodeId id, bool on)
{
    Transaction tx(*m_doc, on ? tr("Ebene sperren") : tr("Ebene entsperren"));
    tx.modify<Layer>(id, [on](Layer& l) { l.setLocked(on); });
    tx.commit();
    dropUneditableFromSelection();
}

void Editor::setLayerPrintable(NodeId id, bool on)
{
    Transaction tx(*m_doc, on ? tr("Ebene drucken") : tr("Ebene nicht drucken"));
    tx.modify<Layer>(id, [on](Layer& l) { l.setPrintable(on); });
    tx.commit();
}

void Editor::moveLayer(NodeId id, int delta)
{
    const auto* layer = m_doc->findAs<Layer>(id);
    if (!layer)
        return;
    const Node* page = layer->parent();
    const int from = layer->indexInParent();
    const int to = std::clamp(from + delta, 0, page->childCount() - 1);
    if (to == from)
        return;
    Transaction tx(*m_doc, tr("Ebene verschieben"));
    tx.move(id, page->id(), to);
    tx.commit();
}

void Editor::renameNode(NodeId id, const QString& name)
{
    const Node* node = m_doc->find(id);
    if (!node || node->name() == name)
        return;
    Transaction tx(*m_doc, tr("Umbenennen"));
    tx.modify<Node>(id, [&name](Node& n) { n.setName(name); });
    tx.commit();
}

void Editor::moveSelectionToLayer(NodeId id)
{
    const auto* layer = m_doc->findAs<Layer>(id);
    if (!layer || layer->locked())
        return;
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty())
        return;
    Transaction tx(*m_doc, tr("Auf Ebene verschieben"));
    for (NodeId o : ids)
        if (m_doc->find(o)->parent() != layer)
            tx.move(o, id, m_doc->find(id)->childCount());
    tx.commit();
    if (!layer->visible())
        dropUneditableFromSelection();
}

NodeId Editor::insertPageNumber(bool allPages, const CharFormat& format)
{
    NodeId layer = activeLayer();
    const QString layerName = tr("Seitenzahlen");
    if (allPages) {
        layer = InvalidNodeId;
        const Page& master = m_doc->masterPage();
        for (int i = 0; i < master.childCount(); ++i)
            if (const auto* l = node_cast<Layer>(master.child(i)); l && l->name() == layerName)
                layer = l->id();
        if (layer == InvalidNodeId)
            layer = addLayer(layerName, true);
    }
    if (layer == InvalidNodeId)
        return InvalidNodeId;
    const std::size_t mark = m_doc->undoMark();
    auto text = std::make_unique<TextObject>(TextObject::Kind::Artistic);
    text->setPlainText(QString(QChar(TextObject::kPageNumberField)), format);
    text->setAlignment(TextParagraph::Align::Center);
    // Wie neuer Text aus dem Textwerkzeug: schwarz bzw. in der Farbe des CI-Grundstils gefüllt, ohne Kontur
    text->setStyle(newTextStyle());
    const QSizeF page = currentPage().size();
    const QRectF box = text->localPath().boundingRect();
    text->setTransform(QTransform::fromTranslate(page.width() / 2.0 - box.center().x(), page.height() - 10.0 - box.bottom()));
    Transaction tx(*m_doc, tr("Seitenzahl einfügen"));
    const NodeId id = tx.insert(layer, m_doc->find(layer)->childCount(), std::move(text));
    tx.commit();
    m_doc->mergeUndo(mark, tr("Seitenzahl einfügen"));
    setSelection({id});
    return id;
}

void Editor::setDrawingPerspective(const std::optional<PathEffect>& plane)
{
    m_drawingPerspective = plane;
    emit drawingSymmetryChanged();
}

std::optional<PathEffect> Editor::perspectivePlaneFromSelection() const
{
    const QList<const DrawObject*> sel = selectedObjects();
    if (sel.size() != 1)
        return std::nullopt;
    QPolygonF quad;
    if (const auto* curve = node_cast<CurveObject>(sel.first());
        curve && curve->subPaths().size() == 1 && curve->subPaths().first().nodes.size() == 4) {
        for (const CurveNode& n : curve->subPaths().first().nodes)
            quad << curve->transform().map(n.point);
    } else if (sel.first()->path().toSubpathPolygons().size() == 1) {
        // Sonst: die vier Punkte, die den Ecken des Rahmens am nächsten liegen
        const QPolygonF poly = sel.first()->path().toSubpathPolygons().first();
        const QRectF b = poly.boundingRect();
        for (const QPointF& corner : {b.topLeft(), b.topRight(), b.bottomRight(), b.bottomLeft()}) {
            QPointF best = poly.first();
            for (const QPointF& p : poly)
                if (QLineF(p, corner).length() < QLineF(best, corner).length())
                    best = p;
            quad << best;
        }
    } else {
        return std::nullopt;
    }
    // Reihenfolge: oben links, oben rechts, unten rechts, unten links (nach Winkel um die Mitte)
    QPointF c;
    for (const QPointF& p : quad)
        c += p / 4.0;
    std::sort(quad.begin(), quad.end(), [c](const QPointF& a, const QPointF& b) {
        return std::atan2(a.y() - c.y(), a.x() - c.x()) < std::atan2(b.y() - c.y(), b.x() - c.x());
    });
    // atan2 aufsteigend beginnt links (–180°); oben links ist der Punkt mit kleinstem x + y
    int start = 0;
    for (int i = 1; i < 4; ++i)
        if (quad[i].x() + quad[i].y() < quad[start].x() + quad[start].y())
            start = i;
    QPolygonF ordered;
    for (int i = 0; i < 4; ++i)
        ordered << quad[(start + i) % 4];
    PathEffect e;
    e.type = PathEffect::Type::Perspective;
    e.quad = ordered;
    e.reference = ordered.boundingRect();
    if (e.homography().isIdentity())
        return std::nullopt;
    return e;
}

PathEffect Editor::perspectivePreset(int which) const
{
    const QSizeF s = currentPage().size();
    const double w = s.width(), h = s.height();
    PathEffect e;
    e.type = PathEffect::Type::Perspective;
    switch (which) {
    case 1: // Wand links: rechte Kante kürzer (fluchtet nach rechts)
        e.quad = QPolygonF{QPointF(0.08 * w, 0.15 * h), QPointF(0.5 * w, 0.32 * h), QPointF(0.5 * w, 0.68 * h), QPointF(0.08 * w, 0.85 * h)};
        break;
    case 2: // Wand rechts
        e.quad = QPolygonF{QPointF(0.5 * w, 0.32 * h), QPointF(0.92 * w, 0.15 * h), QPointF(0.92 * w, 0.85 * h), QPointF(0.5 * w, 0.68 * h)};
        break;
    default: // Boden: hinten schmal, vorn breit
        e.quad = QPolygonF{QPointF(0.3 * w, 0.5 * h), QPointF(0.7 * w, 0.5 * h), QPointF(0.98 * w, 0.92 * h), QPointF(0.02 * w, 0.92 * h)};
        break;
    }
    e.reference = e.quad.boundingRect();
    return e;
}

void Editor::setDrawingSymmetry(const std::optional<PathEffect>& symmetry)
{
    m_drawingSymmetry = symmetry;
    emit drawingSymmetryChanged();
}

void Editor::setPathEffects(NodeId id, const QList<PathEffect>& effects)
{
    const auto* o = m_doc->findAs<DrawObject>(id);
    if (!o || isLocked(id) || o->pathEffects() == effects)
        return;
    Transaction tx(*m_doc, tr("Pfadeffekt"));
    tx.modify<DrawObject>(id, [&effects](DrawObject& d) { d.setPathEffects(effects); });
    tx.commit();
}

bool Editor::addPathEffect(const PathEffect& effect)
{
    QList<NodeId> targets = topLevelSelection();
    PathEffect e = effect;
    // Muster entlang Pfad mit zwei oder mehr Objekten: das oberste ist das Muster
    if (e.type == PathEffect::Type::PatternAlongPath && e.pattern.isEmpty()) {
        if (targets.size() < 2)
            return false;
        // Baumreihenfolge: das letzte liegt zuoberst
        const DrawObject* top = m_doc->findAs<DrawObject>(targets.last());
        e.pattern = top->path();
        targets.removeAll(top->id());
    }
    // Symmetrie ohne Mittelpunkt: Mitte der Auswahl
    if ((e.type == PathEffect::Type::Mirror || e.type == PathEffect::Type::RotateCopies) && e.center.isNull())
        e.center = selectionBounds().center();
    Transaction tx(*m_doc, tr("Pfadeffekt hinzufügen"));
    for (NodeId id : targets) {
        if (isLocked(id) || node_cast<GroupObject>(m_doc->find(id)))
            continue;
        tx.modify<DrawObject>(id, [&e](DrawObject& d) {
            QList<PathEffect> list = d.pathEffects();
            list << e;
            d.setPathEffects(list);
        });
    }
    if (tx.isEmpty())
        return false;
    tx.commit();
    setSelection(targets);
    return true;
}

void Editor::dropUneditableFromSelection()
{
    QList<NodeId> keep;
    for (NodeId s : m_selection) {
        bool ok = true;
        for (const Node* n = m_doc->find(s); n && ok; n = n->parent())
            if (const auto* l = node_cast<Layer>(n))
                ok = l->visible() && !l->locked();
        if (ok)
            keep << s;
    }
    if (keep.size() != m_selection.size())
        setSelection(keep);
}

QList<const DrawObject*> Editor::selectedObjects() const
{
    QList<const DrawObject*> result;
    for (NodeId id : m_selection) {
        if (auto* o = m_doc->findAs<DrawObject>(id))
            result.append(o);
    }
    return result;
}

QRectF Editor::selectionBounds() const
{
    QRectF r;
    for (const DrawObject* o : selectedObjects())
        r = r.isNull() ? o->boundingRect() : r.united(o->boundingRect());
    return r;
}

void Editor::setSelection(const QList<NodeId>& ids, bool marquee)
{
    if (!ids.isEmpty() && m_selectedGuide >= 0) {
        m_selectedGuide = -1;
        emit guideSelectionChanged(-1);
    }
    m_marquee = marquee;
    if (ids == m_selection)
        return;
    m_selection = ids;
    emit selectionChanged();
}

NodeId Editor::alignReference() const
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.size() < 2)
        return InvalidNodeId;
    if (!m_marquee) {
        // Zuletzt gewählt: nach Auswahlreihenfolge, nicht nach Lage im Dokument
        for (auto it = m_selection.crbegin(); it != m_selection.crend(); ++it)
            if (ids.contains(*it))
                return *it;
        return ids.last();
    }
    // Auswahlrahmen: das Objekt oben links (kleinster Abstand der linken oberen Ecke zum Ursprung
    // der Auswahl)
    const QRectF all = selectionBounds();
    NodeId best = InvalidNodeId;
    double bestDist = 0.0;
    for (NodeId id : ids) {
        const QRectF r = m_doc->findAs<DrawObject>(id)->boundingRect();
        const double d = std::hypot(r.left() - all.left(), r.top() - all.top());
        if (best == InvalidNodeId || d < bestDist - 1e-9) {
            best = id;
            bestDist = d;
        }
    }
    return best;
}

void Editor::alignSelection(align::H h, align::V v, AlignTo to, const QPointF& point)
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty() || (h == align::H::None && v == align::V::None))
        return;
    const QRectF page(QPointF(0, 0), currentPage().size());
    NodeId reference = InvalidNodeId;
    QRectF ref;
    switch (to) {
    case AlignTo::ActiveObjects:
        reference = alignReference();
        if (reference == InvalidNodeId)
            ref = page; // ein einzelnes Objekt richtet sich an der Seite aus
        else
            ref = m_doc->findAs<DrawObject>(reference)->boundingRect();
        break;
    case AlignTo::PageEdge: ref = page; break;
    case AlignTo::PageCenter: ref = QRectF(page.center(), QSizeF(0, 0)); break;
    case AlignTo::Point: ref = QRectF(point, QSizeF(0, 0)); break;
    case AlignTo::Grid: break;
    }
    QSizeF grid;
    if (to == AlignTo::Grid) {
        const Options& o = Options::instance();
        const double gh = o.number(QStringLiteral("doc/grid/h")), gv = o.number(QStringLiteral("doc/grid/v"));
        if (gh <= 0 || gv <= 0)
            return;
        grid = o.integer(QStringLiteral("doc/grid/mode")) == 1 ? QSizeF(gh, gv) : QSizeF(1.0 / gh, 1.0 / gv);
    }
    Transaction tx(*m_doc, tr("Ausrichten"));
    for (NodeId id : ids) {
        if (id == reference)
            continue;
        const QRectF r = m_doc->findAs<DrawObject>(id)->boundingRect();
        const QPointF d = to == AlignTo::Grid ? align::toGrid(r, grid, h, v) : align::offset(r, ref, h, v);
        if (std::abs(d.x()) < 1e-9 && std::abs(d.y()) < 1e-9)
            continue;
        const QTransform m = QTransform::fromTranslate(d.x(), d.y());
        tx.modifySubtree<DrawObject>(id, [&m](DrawObject& o) { o.applyTransform(m); });
    }
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::distributeSelection(align::Spread h, align::Spread v, bool toPage)
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.size() < 2 || (h == align::Spread::None && v == align::Spread::None))
        return;
    QList<QRectF> rects;
    for (NodeId id : ids)
        rects << m_doc->findAs<DrawObject>(id)->boundingRect();
    const QRectF extent = toPage ? QRectF(QPointF(0, 0), currentPage().size()) : selectionBounds();
    const QList<QPointF> moves = align::distribute(rects, extent, h, v);
    Transaction tx(*m_doc, tr("Verteilen"));
    for (int i = 0; i < ids.size(); ++i) {
        const QPointF d = moves[i];
        if (std::abs(d.x()) < 1e-9 && std::abs(d.y()) < 1e-9)
            continue;
        const QTransform m = QTransform::fromTranslate(d.x(), d.y());
        tx.modifySubtree<DrawObject>(ids[i], [&m](DrawObject& o) { o.applyTransform(m); });
    }
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::selectAll()
{
    QList<NodeId> ids;
    for (const DrawObject* o : pickableObjects()) {
        if (m_doc->pageOf(o->id()) == &currentPage())
            ids.append(o->id());
    }
    setSelection(ids);
}

QList<const DrawObject*> Editor::pickableObjects() const
{
    QList<const DrawObject*> result;
    // SuperClip bearbeiten: nur seine Inhalte
    if (const auto* clip = m_doc->findAs<SuperClipObject>(m_clipEdit))
        return clip->contents();
    for (const Page* page : {&m_doc->masterPage(), &currentPage()}) {
        for (int l = 0; l < page->childCount(); ++l) {
            auto* layer = node_cast<Layer>(page->child(l));
            if (!layer || !layer->visible() || layer->locked())
                continue;
            for (int i = 0; i < layer->childCount(); ++i) {
                if (auto* o = node_cast<DrawObject>(layer->child(i)); o && !o->hidden()) // ausgeblendete: nicht anklickbar
                    result.append(o);
            }
        }
    }
    return result;
}

const DrawObject* Editor::objectAt(const QPointF& point, double tolerance) const
{
    const QList<const DrawObject*> objects = pickableObjects();
    for (auto it = objects.rbegin(); it != objects.rend(); ++it) {
        if ((*it)->hitTest(point, tolerance, m_treatAllAsFilled))
            return *it;
    }
    return nullptr;
}

const DrawObject* Editor::innermostObjectAt(const QPointF& point, double tolerance) const
{
    const DrawObject* hit = objectAt(point, tolerance);
    while (const auto* group = node_cast<GroupObject>(hit)) {
        const DrawObject* inner = nullptr;
        for (int i = group->childCount() - 1; i >= 0 && !inner; --i)
            if (const auto* o = node_cast<DrawObject>(group->child(i)); o && o->hitTest(point, tolerance, m_treatAllAsFilled))
                inner = o;
        if (!inner)
            break;
        hit = inner;
    }
    return hit;
}

QList<NodeId> Editor::topLevelSelection(bool includeLocked) const
{
    QList<const DrawObject*> objects = selectedObjects();
    QList<NodeId> result;
    for (const DrawObject* o : objects) {
        const bool coveredByAncestor = std::any_of(objects.begin(), objects.end(),
                                                   [o](const DrawObject* other) { return other->isAncestorOf(o); });
        if (!coveredByAncestor && (includeLocked || !isLocked(o->id())))
            result.append(o->id());
    }
    std::sort(result.begin(), result.end(),
              [this](NodeId a, NodeId b) { return treePath(m_doc->find(a)) < treePath(m_doc->find(b)); });
    return result;
}

NodeId Editor::addObject(std::unique_ptr<DrawObject> object, const QString& label)
{
    const NodeId layer = activeLayer();
    if (layer == InvalidNodeId)
        return InvalidNodeId;
    const bool shape = node_cast<CurveObject>(object.get()) || node_cast<RectangleObject>(object.get())
                       || node_cast<EllipseObject>(object.get()) || node_cast<PolygonObject>(object.get());
    // Perspektivisch zeichnen: die Form in flache Ebenenkoordinaten zurückrechnen, damit sie mit dem
    // Effekt genau dort erscheint, wo sie gezeichnet wurde (Rechteck: gezogene Ecken bleiben die Ecken)
    if (m_drawingPerspective && shape) {
        const QTransform h = m_drawingPerspective->homography();
        bool invertible = false;
        const QTransform flat = h.inverted(&invertible);
        if (invertible && !h.isIdentity()) {
            if (auto* curve = node_cast<CurveObject>(object.get())) {
                const QTransform t = curve->transform();
                QList<SubPath> paths = curve->subPaths();
                for (SubPath& sp : paths)
                    for (CurveNode& n : sp.nodes) {
                        n.point = flat.map(t.map(n.point));
                        n.c1 = flat.map(t.map(n.c1));
                        n.c2 = flat.map(t.map(n.c2));
                    }
                curve->setSubPaths(paths);
                curve->setTransform(QTransform());
            } else if (const QRectF box = object->path().boundingRect(); m_dragCorners && box.width() > 0 && box.height() > 0) {
                // die beiden gezogenen Ecken (je nach Zugrichtung z.B. links unten und rechts oben) landen genau dort
                auto nearestCorner = [&box](const QPointF& p) {
                    QPointF best = box.topLeft();
                    for (const QPointF& c : {box.topRight(), box.bottomLeft(), box.bottomRight()})
                        if (QLineF(c, p).length() < QLineF(best, p).length())
                            best = c;
                    return best;
                };
                const QPointF from = nearestCorner(m_dragCorners->first), to = nearestCorner(m_dragCorners->second);
                const QPointF fromFlat = flat.map(from), toFlat = flat.map(to);
                const double dx = to.x() - from.x(), dy = to.y() - from.y();
                if (std::abs(dx) > 1e-9 && std::abs(dy) > 1e-9) {
                    QTransform fit;
                    fit.translate(fromFlat.x(), fromFlat.y());
                    fit.scale((toFlat.x() - fromFlat.x()) / dx, (toFlat.y() - fromFlat.y()) / dy);
                    fit.translate(-from.x(), -from.y());
                    object->applyTransform(fit);
                }
            } else {
                const QRectF target = QRectF(flat.map(box.topLeft()), flat.map(box.bottomRight())).normalized();
                if (box.width() > 0 && box.height() > 0) {
                    QTransform fit;
                    fit.translate(target.left(), target.top());
                    fit.scale(target.width() / box.width(), target.height() / box.height());
                    fit.translate(-box.left(), -box.top());
                    object->applyTransform(fit);
                }
            }
        }
    }
    m_dragCorners.reset(); // gilt nur für dieses Objekt
    // Symmetrie-Zeichnen: neue Formen bekommen den Symmetrie-Effekt (vor der Perspektive: Kopien auf der Ebene)
    if ((m_drawingSymmetry || m_drawingPerspective) && shape) {
        QList<PathEffect> effects = object->pathEffects();
        if (m_drawingSymmetry) {
            PathEffect sym = *m_drawingSymmetry;
            if (m_drawingPerspective) {
                bool ok = false;
                sym.center = m_drawingPerspective->homography().inverted(&ok).map(sym.center);
            }
            effects << sym;
        }
        if (m_drawingPerspective)
            effects << *m_drawingPerspective;
        object->setPathEffects(effects);
    }
    Transaction tx(*m_doc, label);
    const NodeId id = tx.insert(layer, -1, std::move(object));
    tx.commit();
    setSelection({id});
    return id;
}

NodeId Editor::importImage(const QByteArray& encoded, std::optional<QPointF> center, const QString& name)
{
    // Rohdateien zu entwickeln dauert einige Sekunden
    QGuiApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
    const QString key = imagepool::add(encoded);
    QGuiApplication::restoreOverrideCursor();
    if (key.isEmpty())
        return InvalidNodeId;
    // Grösse ohne das Bild zu dekodieren (bei 8-Bit-Fotos wäre image() eine 16-Bit-Kopie)
    const QSize pixels = imagepool::size(key);
    const double dpm = imagepool::dotsPerMeterX(key) > 0 ? imagepool::dotsPerMeterX(key) : 96.0 / 0.0254;
    const QSizeF size(pixels.width() / dpm * 1000.0, pixels.height() / dpm * 1000.0);
    const QPointF c = center.value_or(QRectF(QPointF(0, 0), currentPage().size()).center());
    auto object = std::make_unique<ImageObject>(key, size);
    object->setTransform(QTransform::fromTranslate(c.x() - size.width() / 2.0, c.y() - size.height() / 2.0));
    object->setName(name);
    return addObject(std::move(object), tr("Importieren"));
}

NodeId Editor::importGroup(std::unique_ptr<GroupObject> group, bool centerOnPage, const QString& label)
{
    if (!group || group->childCount() == 0)
        return InvalidNodeId;
    if (centerOnPage) {
        const QRectF b = group->boundingRect();
        const QPointF d = QRectF(QPointF(0, 0), currentPage().size()).center() - b.center();
        group->applyTransform(QTransform::fromTranslate(d.x(), d.y()));
    }
    // Ein einzelnes Objekt ohne Gruppe einfügen
    if (group->childCount() == 1) {
        std::unique_ptr<Node> only = serial::fromJson(serial::toJson(*group->child(0), serial::Ids::Drop), serial::Ids::Drop);
        if (auto* o = node_cast<DrawObject>(only.get())) {
            only.release();
            return addObject(std::unique_ptr<DrawObject>(o), label);
        }
    }
    return addObject(std::move(group), label);
}

QList<int> Editor::importPages(std::vector<ImportedPage> pages, std::optional<QPointF> at, const QString& label)
{
    std::erase_if(pages, [](const ImportedPage& p) { return !p.group || p.group->childCount() == 0; });
    if (pages.empty())
        return {};
    const int index = currentPageIndex();
    if (pages.size() == 1) {
        std::unique_ptr<GroupObject> group = std::move(pages.front().group);
        if (at) {
            const QPointF d = *at - group->boundingRect().center();
            group->applyTransform(QTransform::fromTranslate(d.x(), d.y()));
        }
        return importGroup(std::move(group), !at, label) != InvalidNodeId ? QList<int>{index} : QList<int>{};
    }
    // Leere aktuelle Seite: nimmt die erste Seite auf
    const Page& current = currentPage();
    bool currentEmpty = !current.master() && topEditableLayer(current) != InvalidNodeId;
    for (int i = 0; currentEmpty && i < current.childCount(); ++i)
        if (const auto* layer = node_cast<Layer>(current.child(i)); layer && layer->childCount() > 0)
            currentEmpty = false;
    clearSelection();
    Transaction tx(*m_doc, label);
    QList<int> filled;
    QList<NodeId> newPages;
    int last = index;
    for (std::size_t k = 0; k < pages.size(); ++k) {
        NodeId layer = InvalidNodeId;
        if (k == 0 && currentEmpty) {
            layer = topEditableLayer(currentPage());
            filled << index;
        } else {
            ++last;
            const QSizeF size = pages[k].size.isValid() && pages[k].size.width() > 1 ? pages[k].size : currentPage().size();
            // +1: Kind 0 der Wurzel ist die Masterseite
            const NodeId page = tx.insert(m_doc->root().id(), last + 1, createPage(size, tr("Ebene 1")));
            layer = m_doc->find(page)->child(0)->id();
            filled << last;
            newPages << page;
        }
        // wie Gruppierung aufheben: die Objekte einzeln auf die Ebene
        const NodeId groupId = tx.insert(layer, -1, std::move(pages[k].group));
        const Node* inserted = m_doc->find(groupId);
        int pos = inserted->indexInParent();
        while (inserted->childCount() > 0)
            tx.move(inserted->child(0)->id(), layer, pos++);
        tx.remove(groupId);
    }
    doclang::addVariantsFor(tx, *m_doc, newPages); // mehrsprachig: neue Seiten in jeder Sprache
    tx.commit();
    setCurrentPageIndex(filled.first());
    return filled;
}

QList<NodeId> Editor::importObjects(std::unique_ptr<GroupObject> group, const QString& label)
{
    const NodeId layer = activeLayer();
    if (layer == InvalidNodeId || !group || group->childCount() == 0)
        return {};
    // Wie Einfügen und Gruppierung aufheben, aber in einem Schritt
    Transaction tx(*m_doc, label);
    const NodeId groupId = tx.insert(layer, -1, std::move(group));
    const Node* inserted = m_doc->find(groupId);
    int index = inserted->indexInParent();
    QList<NodeId> ids;
    while (inserted->childCount() > 0) {
        const NodeId child = inserted->child(0)->id();
        tx.move(child, layer, index++);
        ids.append(child);
    }
    tx.remove(groupId);
    tx.commit();
    setSelection(ids);
    return ids;
}

NodeId Editor::importImage(const QImage& image, std::optional<QPointF> center)
{
    return image.isNull() ? InvalidNodeId : importImage(imagepool::encoded(imagepool::addImage(image)), center);
}

void Editor::transformSelection(const QTransform& m, const QString& label)
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty() || m.isIdentity())
        return;
    remember(label, [this, m, label] { transformSelection(m, label); });
    Transaction tx(*m_doc, label);
    for (NodeId id : ids)
        tx.modifySubtree<DrawObject>(id, [&m](DrawObject& o) { o.applyTransform(m); });
    tx.commit();
}

QList<Guide> Editor::guides() const
{
    return m_doc->masterPage().guides() + currentPage().guides();
}

std::pair<NodeId, int> Editor::guideSlot(int index) const
{
    const int global = int(m_doc->masterPage().guides().size());
    if (index < global)
        return {m_doc->masterPage().id(), index};
    return {currentPage().id(), index - global};
}

void Editor::replaceGuides(const QList<Guide>& global, const QList<Guide>& currentPageOnly)
{
    if (global == m_doc->masterPage().guides() && currentPageOnly == currentPage().guides())
        return;
    if (m_selectedGuide >= 0) {
        m_selectedGuide = -1;
        emit guideSelectionChanged(-1);
    }
    Transaction tx(*m_doc, tr("Hilfslinien"));
    tx.modify<Page>(m_doc->masterPage().id(), [&global](Page& p) { p.guides() = global; });
    tx.modify<Page>(currentPage().id(), [&currentPageOnly](Page& p) { p.guides() = currentPageOnly; });
    tx.commit();
}

bool Editor::isGuidePageSpecific(int index) const
{
    return index >= int(m_doc->masterPage().guides().size()) && index < int(guides().size());
}

void Editor::setGuidePageSpecific(int index, bool pageSpecific)
{
    if (index < 0 || index >= int(guides().size()) || isGuidePageSpecific(index) == pageSpecific)
        return;
    const Guide guide = guides().at(index);
    const auto [page, local] = guideSlot(index);
    Transaction tx(*m_doc, pageSpecific ? tr("Hilfslinie nur auf dieser Seite") : tr("Hilfslinie auf allen Seiten"));
    tx.modify<Page>(page, [local](Page& p) { p.guides().removeAt(local); });
    const NodeId target = pageSpecific ? currentPage().id() : m_doc->masterPage().id();
    tx.modify<Page>(target, [&guide](Page& p) { p.guides().append(guide); });
    tx.commit();
    // Neue Lage in der Liste: am Ende der globalen bzw. ganz am Ende
    const int newIndex = pageSpecific ? int(guides().size()) - 1 : int(m_doc->masterPage().guides().size()) - 1;
    m_selectedGuide = newIndex;
    emit guideSelectionChanged(newIndex);
}

void Editor::addGuide(const Guide& guide)
{
    Transaction tx(*m_doc, tr("Hilfslinie erstellen"));
    tx.modify<Page>(m_doc->masterPage().id(), [&guide](Page& p) { p.guides().append(guide); });
    tx.commit();
}

void Editor::setGuide(int index, const Guide& guide, const QString& label)
{
    if (index < 0 || index >= guides().size() || guides().at(index) == guide)
        return;
    const auto [page, local] = guideSlot(index);
    Transaction tx(*m_doc, label);
    tx.modify<Page>(page, [&, local](Page& p) { p.guides()[local] = guide; });
    tx.commit();
}

void Editor::setSelectedGuide(int index)
{
    if (index >= guides().size())
        index = -1;
    if (index >= 0 && !m_selection.isEmpty()) {
        m_selection.clear();
        emit selectionChanged();
    }
    if (index == m_selectedGuide)
        return;
    m_selectedGuide = index;
    emit guideSelectionChanged(index);
}

void Editor::removeGuide(int index)
{
    if (index < 0 || index >= guides().size())
        return;
    if (index == m_selectedGuide) {
        m_selectedGuide = -1;
        emit guideSelectionChanged(-1);
    }
    const auto [page, local] = guideSlot(index);
    Transaction tx(*m_doc, tr("Hilfslinie löschen"));
    tx.modify<Page>(page, [local](Page& p) { p.guides().removeAt(local); });
    tx.commit();
}

void Editor::setSelectionBounds(const QRectF& target)
{
    const QRectF current = selectionBounds();
    if (current.isNull() || target.width() <= 0.0 || target.height() <= 0.0)
        return;
    // Linien ohne Ausdehnung in einer Richtung nur verschieben, nicht skalieren
    QRectF from = current;
    QRectF to = target;
    if (from.width() == 0.0)
        to.setWidth(0.0);
    if (from.height() == 0.0)
        to.setHeight(0.0);
    transformSelection(xform::rectToRect(from, to), tr("Grösse und Lage"));
}

void Editor::scaleSelection(double sx, double sy)
{
    const QRectF b = selectionBounds();
    if (b.isNull() || sx == 0.0 || sy == 0.0)
        return;
    transformSelection(xform::scaling(sx, sy, b.center()), tr("Skalieren"));
}

void Editor::rotateSelectionTo(double degreesCcw)
{
    const QList<const DrawObject*> objects = selectedObjects();
    if (objects.size() != 1)
        return;
    // intern im Uhrzeigersinn (y nach unten), angezeigt gegen den Uhrzeigersinn
    const double delta = -degreesCcw - objects.first()->rotationAngle();
    transformSelection(xform::rotation(delta, selectionBounds().center()), tr("Drehen"));
}

void Editor::mirrorSelection(Qt::Orientation orientation)
{
    const QRectF b = selectionBounds();
    if (b.isNull())
        return;
    const bool horizontal = orientation == Qt::Horizontal;
    transformSelection(xform::scaling(horizontal ? -1.0 : 1.0, horizontal ? 1.0 : -1.0, b.center()),
                       tr("Spiegeln"));
}

void Editor::setSelectionOutlinePen(const Style& pen)
{
    auto apply = [&pen](Style& s) {
        const Fill fill = s.fill;
        s = pen;
        s.fill = fill;
    };
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty()) {
        apply(m_defaultStyle);
        return;
    }
    Transaction tx(*m_doc, tr("Konturstift"));
    for (NodeId id : ids)
        tx.modifySubtree<DrawObject>(id, [&](DrawObject& o) {
            o.editStyle([&](Style& s) { apply(s); });
        });
    tx.commit();
}

void Editor::setSelectionOutlineShape(std::optional<int> dash, std::optional<int> startArrow,
                                      std::optional<int> endArrow)
{
    auto apply = [&](Style& s) {
        if (dash)
            s.dash = *dash;
        if (startArrow)
            s.startArrow = *startArrow;
        if (endArrow)
            s.endArrow = *endArrow;
    };
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty()) {
        apply(m_defaultStyle); // ohne Auswahl: Vorgabe für neue Objekte
        return;
    }
    Transaction tx(*m_doc, startArrow || endArrow ? tr("Pfeilspitze") : tr("Linienstil"));
    for (NodeId id : ids) {
        tx.modifySubtree<DrawObject>(id, [&](DrawObject& o) {
            o.editStyle([&](Style& s) { apply(s); });
        });
    }
    tx.commit();
}

void Editor::setSelectionStrokeWidth(double width)
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty()) {
        m_defaultStyle.strokeWidth = width;
        return;
    }
    remember(tr("Konturbreite"), [this, width] { setSelectionStrokeWidth(width); });
    Transaction tx(*m_doc, tr("Konturbreite"));
    for (NodeId id : ids) {
        tx.modifySubtree<DrawObject>(id, [width](DrawObject& o) {
            o.editStyle([&](Style& s) {
                s.strokeWidth = width;
                if (!s.stroke) // Breite wählen schaltet die Kontur ein
                    s.stroke = Color(0, 0, 0);
            });
        });
    }
    tx.commit();
}

void Editor::setObjectProperty(const QString& id, const QVariant& value, const QString& label)
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty())
        return;
    Transaction tx(*m_doc, label);
    for (NodeId objectId : ids) {
        auto apply = [&](DrawObject& o) { o.setPropertyValue(id, value); };
        // Überblendung über den ganzen Pfad verschiebt Start und Ende mit
        if (node_cast<BlendObject>(m_doc->find(objectId)))
            tx.modifySubtree<DrawObject>(objectId, apply);
        else
            tx.modify<DrawObject>(objectId, apply);
    }
    tx.commit();
}

const QString& Editor::clipboardMime()
{
    static const QString mime = QStringLiteral("application/x-vektoreditor-objects");
    return mime;
}

QMimeData* Editor::selectionMimeData() const
{
    const QList<NodeId> ids = topLevelSelection(true);
    if (ids.isEmpty())
        return nullptr;
    QJsonArray objects;
    // Mit Ids: beim Einfügen bekommen die Objekte neue, Verweise innerhalb der Auswahl (Text am Pfad, Klone,
    // Verbinder) zeigen dann auf die eingefügten Kopien (Transaction::relinkCopies)
    for (NodeId id : ids)
        objects.append(placedPagesForClipboard(serial::toJson(*m_doc->find(id))));
    auto* mime = new QMimeData;
    mime->setData(clipboardMime(), QJsonDocument(objects).toJson(QJsonDocument::Compact));
    return mime;
}

void Editor::copySelection()
{
    if (QMimeData* mime = selectionMimeData())
        QGuiApplication::clipboard()->setMimeData(mime);
}

void Editor::cutSelection()
{
    copySelection();
    deleteSelection();
}

bool Editor::canPaste()
{
    const QMimeData* mime = QGuiApplication::clipboard()->mimeData();
    if (!mime)
        return false;
    return mime->hasFormat(clipboardMime()) || mime->hasImage() || mime->hasFormat(QStringLiteral("image/png"))
        || mime->hasFormat(QStringLiteral("image/svg+xml")) || mime->hasUrls() || !mime->text().trimmed().isEmpty();
}

void Editor::paste()
{
    const QMimeData* mime = QGuiApplication::clipboard()->mimeData();
    const NodeId layer = activeLayer();
    if (!mime || !mime->hasFormat(clipboardMime()) || layer == InvalidNodeId)
        return;
    const QJsonArray objects = QJsonDocument::fromJson(mime->data(clipboardMime())).array();
    QList<NodeId> pasted;
    Transaction tx(*m_doc, tr("Einfügen"));
    for (const QJsonValue& v : objects) {
        std::unique_ptr<Node> node = serial::fromJson(placedPagesFromClipboard(v.toObject()), serial::Ids::Drop);
        if (node && node_cast<DrawObject>(node.get()))
            pasted.append(tx.insert(layer, -1, std::move(node)));
    }
    tx.commit();
    setSelection(pasted);
}

void Editor::deleteSelection()
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty())
        return;
    Transaction tx(*m_doc, tr("Löschen"));
    closeTextChains(tx, ids);
    detachConnectors(tx, ids);
    for (NodeId id : ids)
        tx.remove(id);
    tx.commit();
    clearSelection();
}

void Editor::setNudge(double mm)
{
    if (mm <= 0.0 || mm == nudge())
        return;
    Transaction tx(*m_doc, tr("Verschiebungsabstand"));
    tx.modify<Page>(m_doc->masterPage().id(), [mm](Page& p) { p.setNudge(mm); });
    tx.commit();
}

void Editor::setDuplicateOffset(const QPointF& offset)
{
    if (offset == duplicateOffset())
        return;
    Transaction tx(*m_doc, tr("Duplikatabstand"));
    tx.modify<Page>(m_doc->masterPage().id(), [offset](Page& p) { p.setDuplicateOffset(offset); });
    tx.commit();
}

QList<NodeId> Editor::cutTargets(bool wholePageIfNoSelection) const
{
    QList<NodeId> result;
    // Gruppen werden aufgelöst: geschnitten wird jedes einzelne Objekt darin
    std::function<void(const Node*)> collect = [&](const Node* n) {
        if (node_cast<GroupObject>(n)) {
            for (int i = 0; i < n->childCount(); ++i)
                collect(n->child(i));
        } else if (node_cast<DrawObject>(n) && !isLocked(n->id())) {
            result.append(n->id());
        }
    };
    if (!m_selection.isEmpty()) {
        for (NodeId id : topLevelSelection())
            collect(m_doc->find(id));
        return result;
    }
    if (!wholePageIfNoSelection)
        return result;
    const Page& page = currentPage();
    for (int l = 0; l < page.childCount(); ++l) {
        auto* layer = node_cast<Layer>(page.child(l));
        if (!layer || !layer->visible() || layer->locked())
            continue;
        for (int i = 0; i < layer->childCount(); ++i)
            collect(layer->child(i));
    }
    return result;
}

bool Editor::replaceObjects(const QList<NodeId>& targets, const std::function<Replacement(const DrawObject&)>& fn,
                            const QString& label)
{
    Transaction tx(*m_doc, label);
    QList<NodeId> created;
    QList<NodeId> untouched;
    for (NodeId id : targets) {
        const DrawObject* o = m_doc->findAs<DrawObject>(id);
        if (!o)
            continue;
        Replacement replacement = fn(*o);
        if (!replacement) {
            untouched.append(id);
            continue;
        }
        const NodeId parent = o->parent()->id();
        int index = o->indexInParent();
        tx.remove(id);
        for (std::unique_ptr<DrawObject>& piece : *replacement)
            created.append(tx.insert(parent, index++, std::move(piece)));
    }
    if (tx.isEmpty())
        return false;
    tx.commit();
    // Bisher ausgewählte, unveränderte Objekte bleiben gewählt
    QList<NodeId> selection = created;
    for (NodeId id : m_selection) {
        if (untouched.contains(id))
            selection.append(id);
    }
    setSelection(selection);
    return true;
}

bool Editor::isLocked(NodeId id) const
{
    for (const Node* n = m_doc->find(id); n; n = n->parent()) {
        if (const auto* o = node_cast<DrawObject>(n); o && o->locked())
            return true;
    }
    return isPageBackground(id); // gesperrte Ebene «Hintergrund» (EditorSimple.cpp)
}

void Editor::setSelectionLocked(bool locked)
{
    Transaction tx(*m_doc, locked ? tr("Objekt sperren") : tr("Objekt entsperren"));
    for (NodeId id : topLevelSelection(true)) {
        if (m_doc->findAs<DrawObject>(id)->locked() != locked)
            tx.modify<DrawObject>(id, [locked](DrawObject& o) { o.setLocked(locked); });
    }
    if (tx.isEmpty())
        return;
    tx.commit();
    emit selectionChanged(); // Griffe, Menüs und Eigenschaftsleiste zeigen den neuen Zustand
}

bool Editor::selectionHasLocked() const
{
    const QList<NodeId> ids = topLevelSelection(true);
    return std::any_of(ids.begin(), ids.end(), [this](NodeId id) { return isLocked(id); });
}

bool Editor::selectionHasUnlocked() const
{
    return !topLevelSelection().isEmpty();
}

void Editor::reorder(Transaction& tx, NodeId parent, const QList<NodeId>& order)
{
    // Von vorn nach hinten: Platz i bekommt sein Objekt, davor steht schon alles richtig
    for (int i = 0; i < order.size(); ++i) {
        if (m_doc->find(order[i])->indexInParent() != i)
            tx.move(order[i], parent, i);
    }
}

namespace {

// Nächste sichtbare, nicht gesperrte Ebene derselben Seite darüber (up) bzw. darunter
const Layer* neighbourLayer(const Node* layer, bool up)
{
    const Node* page = layer->parent();
    for (int i = layer->indexInParent() + (up ? 1 : -1); i >= 0 && i < page->childCount(); i += up ? 1 : -1) {
        const auto* l = node_cast<Layer>(page->child(i));
        if (l && l->visible() && !l->locked())
            return l;
    }
    return nullptr;
}

} // namespace

bool Editor::canArrange(Arrange how) const
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty())
        return false;
    if (how == Arrange::Reverse)
        return ids.size() >= 2;
    // Nur anbieten, wenn sich etwas ändern würde (wie die grauen Einträge)
    for (NodeId id : ids) {
        const Node* n = m_doc->find(id);
        const Node* parent = n->parent();
        const int index = n->indexInParent();
        auto unselectedAt = [&](int i) {
            return i >= 0 && i < parent->childCount() && !ids.contains(parent->child(i)->id());
        };
        bool otherLayer = false;
        if (node_cast<Layer>(parent) && (how == Arrange::ToPageFront || how == Arrange::ToPageBack)) {
            const Node* page = parent->parent();
            otherLayer = parent != page->child(how == Arrange::ToPageFront ? page->childCount() - 1 : 0);
        }
        switch (how) {
        case Arrange::ToPageFront:
        case Arrange::ToLayerFront:
            for (int i = index + 1; i < parent->childCount(); ++i)
                otherLayer = otherLayer || unselectedAt(i);
            break;
        case Arrange::ToPageBack:
        case Arrange::ToLayerBack:
            for (int i = 0; i < index; ++i)
                otherLayer = otherLayer || unselectedAt(i);
            break;
        case Arrange::ForwardOne:
        case Arrange::BackOne: {
            // Ganz oben bzw. unten in der Ebene geht es in die nächste Ebene weiter
            const bool up = how == Arrange::ForwardOne;
            bool blocked = false;
            for (int i = index + (up ? 1 : -1); i >= 0 && i < parent->childCount(); i += up ? 1 : -1)
                blocked = blocked || unselectedAt(i);
            otherLayer = blocked || (node_cast<Layer>(parent) && neighbourLayer(parent, up));
            break;
        }
        case Arrange::Reverse:
            break;
        }
        if (otherLayer)
            return true;
    }
    return false;
}

void Editor::arrangeSelection(Arrange how)
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty())
        return;
    QString label;
    switch (how) {
    case Arrange::ToPageFront: label = tr("Nach vorn auf der Seite"); break;
    case Arrange::ToPageBack: label = tr("Nach hinten auf der Seite"); break;
    case Arrange::ToLayerFront: label = tr("Nach vorn auf der Ebene"); break;
    case Arrange::ToLayerBack: label = tr("Nach hinten auf der Ebene"); break;
    case Arrange::ForwardOne: label = tr("Eins nach vorn"); break;
    case Arrange::BackOne: label = tr("Eins nach hinten"); break;
    case Arrange::Reverse: label = tr("Reihenfolge umkehren"); break;
    }
    Transaction tx(*m_doc, label);
    // Auf der Seite: zuerst in die oberste bzw. unterste Ebene der Seite. In Gruppen bleibt
    // ein Objekt in seiner Gruppe.
    if (how == Arrange::ToPageFront || how == Arrange::ToPageBack) {
        for (NodeId id : ids) {
            const Node* parent = m_doc->find(id)->parent();
            if (!node_cast<Layer>(parent))
                continue;
            const Node* page = parent->parent();
            const Node* target = page->child(how == Arrange::ToPageFront ? page->childCount() - 1 : 0);
            if (target != parent)
                tx.move(id, target->id(), target->childCount());
        }
    }
    // Eins nach vorn/hinten: wer schon zuoberst bzw. zuunterst in seiner Ebene liegt, wechselt in
    // die nächste Ebene der Seite (dort zuunterst bzw. zuoberst), so geht es durch den ganzen Stapel
    QList<NodeId> stay = ids;
    if (how == Arrange::ForwardOne || how == Arrange::BackOne) {
        const bool up = how == Arrange::ForwardOne;
        QHash<NodeId, QList<NodeId>> crossing; // Zielebene -> Objekte in Stapelreihenfolge
        for (NodeId id : ids) {
            const Node* n = m_doc->find(id);
            const Node* parent = n->parent();
            if (!node_cast<Layer>(parent))
                continue;
            bool blocked = false;
            for (int i = n->indexInParent() + (up ? 1 : -1); i >= 0 && i < parent->childCount(); i += up ? 1 : -1)
                blocked = blocked || !ids.contains(parent->child(i)->id());
            if (blocked)
                continue;
            if (const Layer* target = neighbourLayer(parent, up)) {
                crossing[target->id()].append(id);
                stay.removeAll(id);
            }
        }
        for (auto it = crossing.cbegin(); it != crossing.cend(); ++it) {
            int at = up ? 0 : m_doc->find(it.key())->childCount();
            for (NodeId id : it.value())
                tx.move(id, it.key(), at++);
        }
    }
    QList<NodeId> parents;
    for (NodeId id : stay) {
        const NodeId p = m_doc->find(id)->parent()->id();
        if (!parents.contains(p))
            parents.append(p);
    }
    for (NodeId pid : parents) {
        const Node* parent = m_doc->find(pid);
        QList<NodeId> order;
        QList<NodeId> chosen;
        QList<NodeId> rest;
        for (int i = 0; i < parent->childCount(); ++i) {
            const NodeId id = parent->child(i)->id();
            order.append(id);
            (stay.contains(id) ? chosen : rest).append(id);
        }
        auto selected = [&stay](NodeId id) { return stay.contains(id); };
        switch (how) {
        case Arrange::ToPageFront:
        case Arrange::ToLayerFront:
            order = rest + chosen;
            break;
        case Arrange::ToPageBack:
        case Arrange::ToLayerBack:
            order = chosen + rest;
            break;
        case Arrange::ForwardOne:
            for (int i = int(order.size()) - 2; i >= 0; --i) {
                if (selected(order[i]) && !selected(order[i + 1]))
                    order.swapItemsAt(i, i + 1);
            }
            break;
        case Arrange::BackOne:
            for (int i = 1; i < order.size(); ++i) {
                if (selected(order[i]) && !selected(order[i - 1]))
                    order.swapItemsAt(i, i - 1);
            }
            break;
        case Arrange::Reverse: {
            qsizetype k = chosen.size();
            for (NodeId& id : order) {
                if (selected(id))
                    id = chosen[--k];
            }
            break;
        }
        }
        reorder(tx, pid, order);
    }
    if (tx.isEmpty())
        return;
    tx.commit();
}

void Editor::placeSelectionRelativeTo(NodeId target, bool inFront)
{
    const Node* t = m_doc->find(target);
    if (!t)
        return;
    QList<NodeId> ids;
    for (NodeId id : topLevelSelection()) {
        // Eine Gruppe lässt sich nicht vor ihr eigenes Kind legen
        if (id != target && !m_doc->find(id)->isAncestorOf(t))
            ids.append(id);
    }
    if (ids.isEmpty())
        return;
    const NodeId pid = t->parent()->id();
    Transaction tx(*m_doc, inFront ? tr("Vor Objekt") : tr("Hinter Objekt"));
    for (NodeId id : ids) {
        if (m_doc->find(id)->parent()->id() != pid)
            tx.move(id, pid, m_doc->find(pid)->childCount());
    }
    const Node* parent = m_doc->find(pid);
    QList<NodeId> order;
    for (int i = 0; i < parent->childCount(); ++i) {
        const NodeId id = parent->child(i)->id();
        if (!ids.contains(id))
            order.append(id);
    }
    qsizetype at = order.indexOf(target) + (inFront ? 1 : 0);
    for (NodeId id : ids)
        order.insert(at++, id);
    reorder(tx, pid, order);
    if (tx.isEmpty())
        return;
    tx.commit();
}

bool Editor::canCombineSelection() const
{
    const QList<NodeId> ids = topLevelSelection();
    return ids.size() >= 2; // Gruppen zählen mit ihrem Inhalt
}

void Editor::combineSelection()
{
    // Gruppen werden mit ihrem Inhalt kombiniert (z.B. Text, der in Kurven umgewandelt eine Gruppe
    // je Farbe ergibt); vorher blieb der Befehl dann ohne Wirkung
    const QList<NodeId> ids = topLevelSelection();
    QList<const DrawObject*> leaves;
    std::function<void(const DrawObject*)> collect = [&](const DrawObject* o) {
        if (node_cast<GroupObject>(o)) {
            for (int i = 0; i < o->childCount(); ++i)
                if (const auto* c = node_cast<DrawObject>(o->child(i)))
                    collect(c);
        } else {
            leaves << o;
        }
    };
    for (NodeId id : ids)
        collect(m_doc->findAs<DrawObject>(id));
    if (ids.size() < 2 || leaves.isEmpty())
        return;
    // Alle Linienzüge in einem Kurvenobjekt (Seitenkoordinaten); Füllung und Kontur vom
    // obersten Objekt
    QList<SubPath> paths;
    for (const DrawObject* o : std::as_const(leaves))
        paths += CurveObject::fromPath(o->path())->subPaths();
    const DrawObject* top = leaves.last();
    const DrawObject* topLevel = m_doc->findAs<DrawObject>(ids.last());
    auto combined = std::make_unique<CurveObject>(paths);
    combined->setStyle(top->style());
    combined->copyEffects(*top);
    combined->setName(top->name());
    Transaction tx(*m_doc, tr("Kombinieren"));
    for (int i = 0; i + 1 < ids.size(); ++i)
        tx.remove(ids[i]);
    const NodeId parent = topLevel->parent()->id();
    const int index = topLevel->indexInParent();
    tx.remove(ids.last());
    const NodeId id = tx.insert(parent, index, std::move(combined));
    tx.commit();
    setSelection({id});
}

namespace {

// Grafiktext lässt sich in Zeilen, Wörter oder Zeichen teilen
bool textBreaksApart(const DrawObject* o)
{
    const auto* t = node_cast<TextObject>(o);
    if (!t || t->kind() != TextObject::Kind::Artistic || t->onPath())
        return false;
    // ohne Satz geprüft (läuft bei jeder Auswahländerung): mehr als ein sichtbares Zeichen
    const QString text = t->plainText();
    return std::count_if(text.begin(), text.end(), [](QChar c) { return !c.isSpace(); }) > 1;
}

// Pinsel oder Sprühdose: lässt sich in Teile und Rückgrat trennen
bool hasMediaPieces(const DrawObject* o)
{
    const auto* c = node_cast<CurveObject>(o);
    return c && c->media().hasPieces();
}

} // namespace

// Teile eines Pinsel- oder Sprühstrichs als Gruppe farbiger Kurven (Seitenkoordinaten wie das Original)
static std::unique_ptr<GroupObject> mediaPiecesGroup(const CurveObject& curve)
{
    auto group = std::make_unique<GroupObject>();
    group->setName(curve.name());
    for (const ArtPiece& piece : curve.mediaPieces()) {
        std::unique_ptr<CurveObject> c = CurveObject::fromPath(piece.path);
        c->setTransform(curve.transform());
        Style s;
        s.fill = Fill::solid(piece.color);
        s.stroke.reset();
        c->setStyle(s);
        attachDetachedChild(*group, std::move(c));
    }
    return group;
}

bool Editor::applyMediaToSelection(const ArtisticMedia& media, const QString& label)
{
    if (!media.isActive())
        return false;
    Transaction tx(*m_doc, label);
    QList<NodeId> result;
    // Der Strich ist eine Fläche in der bisherigen Konturfarbe
    auto strokeStyle = [](const Style& old) {
        Style s = old;
        s.fill = Fill::solid(old.stroke.value_or(old.fill.representativeColor().value_or(Color(0, 0, 0))));
        s.stroke.reset();
        return s;
    };
    for (NodeId id : topLevelSelection()) {
        const DrawObject* o = m_doc->findAs<DrawObject>(id);
        if (!o)
            continue;
        if (const auto* curve = node_cast<CurveObject>(o)) {
            const bool wasMedia = curve->media().isActive();
            const Style style = wasMedia ? curve->style() : strokeStyle(curve->style());
            ArtisticMedia m = media;
            if (wasMedia && m.kind == ArtisticMedia::Kind::Pressure && m.pressure.isEmpty())
                m.pressure = curve->media().pressure;
            tx.modify<CurveObject>(id, [m, style](CurveObject& c) {
                c.setMedia(m);
                c.setStyle(style);
            });
            result.append(id);
            continue;
        }
        // Grundformen werden zur Kurve mit dem Strich
        if (node_cast<GroupObject>(o) || node_cast<ImageObject>(o) || node_cast<TextObject>(o) || node_cast<TableObject>(o)
            || o->localPath().isEmpty()) {
            result.append(id);
            continue;
        }
        std::unique_ptr<CurveObject> curve = CurveObject::fromPath(o->localPath());
        curve->setTransform(o->transform());
        curve->setStyle(strokeStyle(o->style()));
        curve->setName(o->name());
        curve->setMedia(media);
        const NodeId parent = o->parent()->id();
        const int index = o->indexInParent();
        tx.remove(id);
        result.append(tx.insert(parent, index, std::move(curve)));
    }
    if (tx.isEmpty())
        return false;
    tx.commit();
    setSelection(result);
    return true;
}

bool Editor::canBreakApartSelection() const
{
    for (NodeId id : topLevelSelection()) {
        const auto* c = m_doc->findAs<CurveObject>(id);
        if ((c && c->subPaths().size() > 1) || textBreaksApart(m_doc->findAs<DrawObject>(id)) || hasMediaPieces(c))
            return true;
        // Strg+K trennt auch Überblendung, Kontur, Extrusion und Blockschatten (separateEffects)
        const auto* o = m_doc->findAs<DrawObject>(id);
        if (o && (node_cast<BlendObject>(o) || o->contour().active || o->extrusion().active || o->blockShadow().active))
            return true;
    }
    return false;
}

void Editor::breakApartSelection()
{
    QList<NodeId> targets;
    for (NodeId id : topLevelSelection()) {
        const auto* c = m_doc->findAs<CurveObject>(id);
        if ((c && c->subPaths().size() > 1) || textBreaksApart(m_doc->findAs<DrawObject>(id)) || hasMediaPieces(c))
            targets.append(id);
    }
    // Jeder Linienzug wird ein eigenes Objekt mit Lage, Stil und Medien des Originals;
    // Grafiktext zerfällt in Zeilen, Wörter oder Zeichen (bleibt Text)
    replaceObjects(targets, [](const DrawObject& o) -> Replacement {
        std::vector<std::unique_ptr<DrawObject>> out;
        if (const auto* t = node_cast<TextObject>(&o)) {
            for (std::unique_ptr<TextObject>& piece : t->breakApart())
                out.push_back(std::move(piece));
            if (out.empty())
                return std::nullopt;
            return out;
        }
        const auto& c = static_cast<const CurveObject&>(o);
        if (c.media().hasPieces()) {
            // Pinsel/Sprühdose: Gruppe der Teile und das Rückgrat als gewöhnliche Linie
            out.push_back(mediaPiecesGroup(c));
            auto spine = std::make_unique<CurveObject>(c.subPaths());
            spine->setTransform(c.transform());
            Style s;
            s.fill = Fill::none();
            s.stroke = Color(0, 0, 0);
            s.strokeWidth = 0.2;
            spine->setStyle(s);
            spine->setName(c.name());
            out.push_back(std::move(spine));
            return out;
        }
        for (const SubPath& s : c.subPaths()) {
            auto piece = std::make_unique<CurveObject>(QList<SubPath>{s});
            piece->setTransform(c.transform());
            piece->setStyle(c.style());
            piece->copyEffects(c);
            piece->setMedia(c.media());
            out.push_back(std::move(piece));
        }
        return out;
    }, tr("Kombination aufheben"));
}

void Editor::duplicateSelection()
{
    const QList<NodeId> ids = topLevelSelection(true);
    if (ids.isEmpty())
        return;
    remember(tr("Duplizieren"), [this] { duplicateSelection(); });
    QList<NodeId> copies;
    Transaction tx(*m_doc, tr("Duplizieren"));
    for (NodeId id : ids) {
        const Node* original = m_doc->find(id);
        std::unique_ptr<Node> copy = serial::fromJson(serial::toJson(*original), serial::Ids::Drop);
        if (auto* obj = node_cast<DrawObject>(copy.get()))
            obj->applyTransform(xform::translation(duplicateOffset()));
        copies.append(tx.insert(original->parent()->id(), -1, std::move(copy)));
    }
    tx.commit();
    setSelection(copies);
}

void Editor::duplicateSelectionWith(const QTransform& m, const QString& label)
{
    const QList<NodeId> ids = topLevelSelection(true);
    if (ids.isEmpty())
        return;
    QList<NodeId> copies;
    Transaction tx(*m_doc, label);
    for (NodeId id : ids) {
        const Node* original = m_doc->find(id);
        std::unique_ptr<Node> copy = serial::fromJson(serial::toJson(*original), serial::Ids::Drop);
        if (auto* obj = node_cast<DrawObject>(copy.get()))
            obj->applyTransform(m);
        copies.append(tx.insert(original->parent()->id(), -1, std::move(copy)));
    }
    tx.commit();
    setSelection(copies);
}

void Editor::duplicateInPlace()
{
    if (topLevelSelection(true).isEmpty())
        return;
    remember(tr("An Ort und Stelle duplizieren"), [this] { duplicateInPlace(); });
    duplicateSelectionWith(QTransform(), tr("An Ort und Stelle duplizieren"));
}

void Editor::transformSelectionStamped(const QList<QTransform>& stamps, const QTransform& final, bool finalAsCopy,
                                       const QString& label)
{
    const QList<NodeId> ids = topLevelSelection(true);
    if (ids.isEmpty())
        return;
    Transaction tx(*m_doc, label);
    auto insertCopies = [&](const QTransform& m) {
        QList<NodeId> copies;
        for (NodeId id : ids) {
            const Node* original = m_doc->find(id);
            std::unique_ptr<Node> copy = serial::fromJson(serial::toJson(*original), serial::Ids::Drop);
            if (auto* obj = node_cast<DrawObject>(copy.get()))
                obj->applyTransform(m);
            copies.append(tx.insert(original->parent()->id(), -1, std::move(copy)));
        }
        return copies;
    };
    for (const QTransform& m : stamps)
        insertCopies(m);
    QList<NodeId> selected = ids;
    if (finalAsCopy) {
        selected = insertCopies(final);
    } else if (!final.isIdentity()) {
        // gesperrte Objekte nicht verschieben (wie transformSelection)
        for (NodeId id : topLevelSelection())
            tx.modifySubtree<DrawObject>(id, [&final](DrawObject& o) { o.applyTransform(final); });
    }
    tx.commit();
    setSelection(selected);
}

void Editor::repeatLast()
{
    if (m_repeat) {
        const std::function<void()> fn = m_repeat; // fn trägt sich selbst wieder ein
        fn();
    }
}

void Editor::cloneSelection()
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty())
        return;
    QList<NodeId> clones;
    Transaction tx(*m_doc, tr("Klonen"));
    for (NodeId id : ids) {
        if (node_cast<CloneObject>(m_doc->find(id)))
            continue; // Klon eines Klons gibt es nicht
        const Node* original = m_doc->find(id);
        auto clone = std::make_unique<CloneObject>(id, false);
        clone->setTransform(xform::translation(duplicateOffset()));
        clones << tx.insert(original->parent()->id(), -1, std::move(clone));
    }
    if (clones.isEmpty())
        return;
    tx.commit();
    setSelection(clones);
}

void Editor::convertClonesToObjects()
{
    QList<NodeId> result;
    Transaction tx(*m_doc, tr("In Objekte zurückwandeln"));
    for (NodeId id : topLevelSelection()) {
        const auto* clone = m_doc->findAs<CloneObject>(id);
        if (!clone) {
            result << id;
            continue;
        }
        std::unique_ptr<DrawObject> obj = clone->detach();
        if (!obj)
            continue;
        const NodeId parent = clone->parent()->id();
        const int index = clone->indexInParent();
        tx.remove(id);
        result << tx.insert(parent, index, std::move(obj));
    }
    if (tx.isEmpty())
        return;
    tx.commit();
    setSelection(result);
}

NodeId Editor::symbolLayer(Transaction* tx)
{
    const Page& master = m_doc->masterPage();
    for (int i = 0; i < master.childCount(); ++i)
        if (const auto* l = node_cast<Layer>(master.child(i)); l && l->name() == QLatin1String("Symbole") && !l->visible())
            return l->id();
    if (!tx)
        return InvalidNodeId;
    auto layer = std::make_unique<Layer>();
    layer->setName(QStringLiteral("Symbole"));
    layer->setVisible(false);
    layer->setPrintable(false);
    layer->setLocked(true);
    return tx->insert(master.id(), -1, std::move(layer));
}

QList<NodeId> Editor::symbols() const
{
    QList<NodeId> ids;
    const NodeId layer = const_cast<Editor*>(this)->symbolLayer(nullptr);
    if (const Node* l = m_doc->find(layer))
        for (int i = 0; i < l->childCount(); ++i)
            ids << l->child(i)->id();
    return ids;
}

int Editor::symbolUses(NodeId symbol) const
{
    int n = 0;
    std::function<void(const Node&)> visit = [&](const Node& node) {
        if (const auto* c = node_cast<CloneObject>(&node); c && c->master() == symbol)
            ++n;
        for (int i = 0; i < node.childCount(); ++i)
            visit(*node.child(i));
    };
    visit(m_doc->root());
    return n;
}

NodeId Editor::createSymbol(const QString& name)
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty())
        return InvalidNodeId;
    Transaction tx(*m_doc, tr("Neues Symbol"));
    const NodeId layer = symbolLayer(&tx);
    const Node* front = m_doc->find(ids.last());
    const NodeId parent = front->parent()->id();
    const int index = front->indexInParent();
    NodeId master = ids.first();
    if (ids.size() > 1) {
        auto group = std::make_unique<GroupObject>();
        master = tx.insert(layer, -1, std::move(group));
        for (NodeId id : ids)
            tx.move(id, master, -1);
    } else {
        tx.move(master, layer, -1);
    }
    tx.modify<DrawObject>(master, [&name](DrawObject& o) { o.setName(name); });
    // Instanz an der alten Stelle; Symbolkoordinaten = Seitenkoordinaten der Vorlage
    const NodeId instance = tx.insert(parent, std::min(index, m_doc->find(parent)->childCount()),
                                      std::make_unique<CloneObject>(master, true));
    tx.commit();
    setSelection({instance});
    return master;
}

NodeId Editor::placeSymbol(NodeId symbol, const QPointF& center)
{
    const DrawObject* master = m_doc->findAs<DrawObject>(symbol);
    const NodeId layer = activeLayer();
    if (!master || layer == InvalidNodeId)
        return InvalidNodeId;
    const QPointF c = master->boundingRect().center();
    auto instance = std::make_unique<CloneObject>(symbol, true);
    instance->setTransform(QTransform::fromTranslate(center.x() - c.x(), center.y() - c.y()));
    Transaction tx(*m_doc, tr("Symbol einfügen"));
    const NodeId id = tx.insert(layer, -1, std::move(instance));
    tx.commit();
    setSelection({id});
    return id;
}

bool Editor::deleteSymbol(NodeId symbol)
{
    if (!symbols().contains(symbol) || symbolUses(symbol) > 0)
        return false;
    Transaction tx(*m_doc, tr("Symbol löschen"));
    tx.remove(symbol);
    tx.commit();
    return true;
}

void Editor::renameSymbol(NodeId symbol, const QString& name)
{
    if (!symbols().contains(symbol))
        return;
    Transaction tx(*m_doc, tr("Symbol umbenennen"));
    tx.modify<Node>(symbol, [&name](Node& n) { n.setName(name); });
    tx.commit();
}

NodeId Editor::placeInsideFrame(NodeId frameId, bool replace)
{
    const DrawObject* frameObj = m_doc->findAs<DrawObject>(frameId);
    QList<NodeId> contents;
    for (NodeId id : topLevelSelection())
        if (id != frameId)
            contents << id;
    if (!frameObj || contents.isEmpty() || isLocked(frameId))
        return InvalidNodeId;
    Transaction tx(*m_doc, replace ? tr("Inhalt ersetzen") : tr("In Rahmen platzieren"));
    NodeId clip = frameId;
    if (const auto* existing = node_cast<SuperClipObject>(frameObj); existing && replace) {
        // Alles ausser dem Rahmen (erstes Kind) entfernen
        QList<NodeId> old;
        for (int i = 1; i < existing->childCount(); ++i)
            old << existing->child(i)->id();
        for (NodeId id : old)
            tx.remove(id);
    }
    if (!node_cast<SuperClipObject>(frameObj)) {
        const NodeId parent = frameObj->parent()->id();
        const int index = frameObj->indexInParent();
        clip = tx.insert(parent, index, std::make_unique<SuperClipObject>());
        tx.move(frameId, clip, 0);
    }
    // Inhalt automatisch zentrieren (Optionen > Bearbeiten > SuperClip-Rahmen): 0 = wenn ganz
    // ausserhalb, 1 = immer, 2 = nie
    const int center = Options::instance().integer(QStringLiteral("ws/edit/superclipCenter"));
    const QRectF f = m_doc->findAs<DrawObject>(clip)->boundingRect();
    for (NodeId id : contents) {
        const QRectF r = m_doc->findAs<DrawObject>(id)->boundingRect();
        const bool outside = !r.intersects(f);
        tx.move(id, clip, -1);
        if (center == 1 || (center == 0 && outside)) {
            const QPointF d = f.center() - r.center();
            const QTransform m = QTransform::fromTranslate(d.x(), d.y());
            tx.modifySubtree<DrawObject>(id, [&m](DrawObject& o) { o.applyTransform(m); });
        }
    }
    tx.commit();
    setSelection({clip});
    return clip;
}

void Editor::extractContents()
{
    QList<NodeId> result;
    Transaction tx(*m_doc, tr("Inhalt extrahieren"));
    for (NodeId id : topLevelSelection()) {
        const auto* clip = m_doc->findAs<SuperClipObject>(id);
        if (!clip)
            continue;
        const NodeId parent = clip->parent()->id();
        int index = clip->indexInParent();
        // Rahmen an die Stelle des SuperClips, Inhalte darüber
        const NodeId frameId = clip->frame() ? clip->frame()->id() : InvalidNodeId;
        while (clip->childCount() > 0) {
            const NodeId c = clip->child(0)->id();
            tx.move(c, parent, ++index);
            if (c != frameId)
                result << c;
        }
        tx.remove(id);
    }
    if (tx.isEmpty())
        return;
    tx.commit();
    setSelection(result);
}

void Editor::createEmptySuperClipFrame()
{
    QList<NodeId> result;
    Transaction tx(*m_doc, tr("Leeren SuperClip-Rahmen erstellen"));
    for (NodeId id : topLevelSelection()) {
        const DrawObject* o = m_doc->findAs<DrawObject>(id);
        if (!o || node_cast<SuperClipObject>(o))
            continue;
        const NodeId clip = tx.insert(o->parent()->id(), o->indexInParent(), std::make_unique<SuperClipObject>());
        tx.move(id, clip, 0);
        result << clip;
    }
    if (result.isEmpty())
        return;
    tx.commit();
    setSelection(result);
}

void Editor::fitSuperClipContents(ClipFit fit)
{
    Transaction tx(*m_doc, tr("Inhalt anpassen"));
    for (NodeId id : topLevelSelection()) {
        const auto* clip = m_doc->findAs<SuperClipObject>(id);
        if (!clip || !clip->frame() || clip->contents().isEmpty())
            continue;
        const QRectF f = clip->frame()->boundingRect();
        QRectF c;
        for (const DrawObject* o : clip->contents())
            c = c.isNull() ? o->boundingRect() : c.united(o->boundingRect());
        if (c.width() <= 0 || c.height() <= 0)
            continue;
        double sx = 1.0, sy = 1.0;
        switch (fit) {
        case ClipFit::Center: break;
        case ClipFit::FitProportional: sx = sy = std::min(f.width() / c.width(), f.height() / c.height()); break;
        case ClipFit::FillProportional: sx = sy = std::max(f.width() / c.width(), f.height() / c.height()); break;
        case ClipFit::Stretch:
            sx = f.width() / c.width();
            sy = f.height() / c.height();
            break;
        }
        const QTransform m = QTransform::fromTranslate(-c.center().x(), -c.center().y()) * QTransform::fromScale(sx, sy)
                             * QTransform::fromTranslate(f.center().x(), f.center().y());
        for (const DrawObject* o : clip->contents())
            tx.modifySubtree<DrawObject>(o->id(), [&m](DrawObject& d) { d.applyTransform(m); });
    }
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::setSuperClipContentsLocked(bool locked)
{
    Transaction tx(*m_doc, locked ? tr("Inhalt in SuperClip sperren") : tr("Inhalt in SuperClip freigeben"));
    for (NodeId id : topLevelSelection())
        if (const auto* clip = m_doc->findAs<SuperClipObject>(id); clip && clip->contentsLocked() != locked)
            tx.modify<SuperClipObject>(id, [locked](SuperClipObject& c) { c.setContentsLocked(locked); });
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::setSuperClipCutOut(bool on)
{
    Transaction tx(*m_doc, on ? tr("SuperClip: aussen zeigen") : tr("SuperClip: innen zeigen"));
    for (NodeId id : topLevelSelection())
        if (const auto* clip = m_doc->findAs<SuperClipObject>(id); clip && clip->cutOut() != on)
            tx.modify<SuperClipObject>(id, [on](SuperClipObject& c) { c.setCutOut(on); });
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::setSuperClipFrameHidden(bool hidden)
{
    Transaction tx(*m_doc, hidden ? tr("SuperClip-Rahmen ausblenden") : tr("SuperClip-Rahmen zeigen"));
    for (NodeId id : topLevelSelection())
        if (const auto* clip = m_doc->findAs<SuperClipObject>(id); clip && clip->frameHidden() != hidden)
            tx.modify<SuperClipObject>(id, [hidden](SuperClipObject& c) { c.setFrameHidden(hidden); });
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::setSelectionLens(const Lens& lens)
{
    Transaction tx(*m_doc, tr("Linse"));
    for (NodeId id : topLevelSelection())
        tx.modify<DrawObject>(id, [&lens](DrawObject& o) { o.setLens(lens); });
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::setSelectionBevel(const Bevel& bevel)
{
    Transaction tx(*m_doc, tr("Abschrägung"));
    for (NodeId id : topLevelSelection())
        tx.modify<DrawObject>(id, [&bevel](DrawObject& o) { o.setBevel(bevel); });
    if (!tx.isEmpty())
        tx.commit();
}

NodeId Editor::blendObjects(NodeId from, NodeId to, int steps)
{
    const DrawObject* a = m_doc->findAs<DrawObject>(from);
    const DrawObject* b = m_doc->findAs<DrawObject>(to);
    if (!a || !b || from == to || isLocked(from) || isLocked(to))
        return InvalidNodeId;
    Transaction tx(*m_doc, tr("Überblendung"));
    const NodeId parent = b->parent()->id();
    const int index = b->indexInParent();
    auto blend = std::make_unique<BlendObject>();
    blend->setSteps(steps);
    const NodeId id = tx.insert(parent, index, std::move(blend));
    tx.move(from, id, 0);
    tx.move(to, id, 1);
    tx.commit();
    setSelection({id});
    return id;
}

bool Editor::blendAlongPath(NodeId blendId, NodeId pathId)
{
    const auto* blend = m_doc->findAs<BlendObject>(blendId);
    const DrawObject* guide = m_doc->findAs<DrawObject>(pathId);
    if (!blend || !guide || blendId == pathId || isLocked(blendId) || isLocked(pathId) || guide->parent() == blend
        || node_cast<BlendObject>(guide) || guide->path().isEmpty())
        return false;
    Transaction tx(*m_doc, tr("Überblendung an Pfad"));
    // Ein bisheriger Pfad kommt als eigenes Objekt neben die Überblendung
    if (const DrawObject* old = blend->pathObject())
        tx.move(old->id(), blend->parent()->id(), blend->indexInParent());
    tx.move(pathId, blendId, 2);
    tx.commit();
    setSelection({blendId});
    return true;
}

bool Editor::detachBlendPath(NodeId blendId)
{
    const auto* blend = m_doc->findAs<BlendObject>(blendId);
    if (!blend || !blend->pathObject() || isLocked(blendId))
        return false;
    Transaction tx(*m_doc, tr("Vom Pfad lösen"));
    const NodeId pathId = blend->pathObject()->id();
    tx.move(pathId, blend->parent()->id(), blend->indexInParent());
    tx.commit();
    setSelection({blendId});
    return true;
}

void Editor::setObjectContour(NodeId id, const ContourEffect& c, const QString& label)
{
    const DrawObject* o = m_doc->findAs<DrawObject>(id);
    if (!o || isLocked(id) || o->contour() == c)
        return;
    Transaction tx(*m_doc, label);
    tx.modify<DrawObject>(id, [&c](DrawObject& d) { d.setContour(c); });
    tx.commit();
}

void Editor::setSelectionContour(const ContourEffect& c, const QString& label)
{
    Transaction tx(*m_doc, label);
    for (NodeId id : topLevelSelection())
        if (m_doc->findAs<DrawObject>(id)->contour() != c)
            tx.modify<DrawObject>(id, [&c](DrawObject& d) { d.setContour(c); });
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::setObjectExtrusion(NodeId id, const Extrusion& e, const QString& label)
{
    const DrawObject* o = m_doc->findAs<DrawObject>(id);
    if (!o || isLocked(id) || o->extrusion() == e)
        return;
    Transaction tx(*m_doc, label);
    tx.modify<DrawObject>(id, [&e](DrawObject& d) { d.setExtrusion(e); });
    tx.commit();
}

void Editor::setSelectionExtrusion(const Extrusion& e, const QString& label)
{
    Transaction tx(*m_doc, label);
    for (NodeId id : topLevelSelection())
        if (m_doc->findAs<DrawObject>(id)->extrusion() != e)
            tx.modify<DrawObject>(id, [&e](DrawObject& d) { d.setExtrusion(e); });
    if (!tx.isEmpty())
        tx.commit();
}

NodeId Editor::insertGenerated(std::unique_ptr<DrawObject> object, NodeId above, const QList<NodeId>& replaced, const QString& label)
{
    const Node* anchor = m_doc->find(above);
    if (!object || !anchor || !anchor->parent())
        return InvalidNodeId;
    Transaction tx(*m_doc, label);
    const NodeId id = tx.insert(anchor->parent()->id(), anchor->indexInParent() + 1, std::move(object));
    for (NodeId r : replaced)
        if (m_doc->find(r) && !isLocked(r))
            tx.remove(r);
    tx.commit();
    setSelection({id});
    return id;
}

void Editor::setObjectBlockShadow(NodeId id, const BlockShadow& s, const QString& label)
{
    const DrawObject* o = m_doc->findAs<DrawObject>(id);
    if (!o || isLocked(id) || o->blockShadow() == s)
        return;
    Transaction tx(*m_doc, label);
    tx.modify<DrawObject>(id, [&s](DrawObject& d) { d.setBlockShadow(s); });
    tx.commit();
}

void Editor::setSelectionBlockShadow(const BlockShadow& s, const QString& label)
{
    Transaction tx(*m_doc, label);
    for (NodeId id : topLevelSelection())
        if (!isLocked(id) && m_doc->findAs<DrawObject>(id)->blockShadow() != s)
            tx.modify<DrawObject>(id, [&s](DrawObject& d) { d.setBlockShadow(s); });
    if (!tx.isEmpty())
        tx.commit();
}

NodeId Editor::replaceObjectWithCurve(NodeId id, const QList<SubPath>& paths, const QString& label)
{
    const DrawObject* o = m_doc->findAs<DrawObject>(id);
    if (!o || isLocked(id) || paths.isEmpty())
        return InvalidNodeId;
    if (node_cast<CurveObject>(o)) {
        Transaction tx(*m_doc, label);
        tx.modify<CurveObject>(id, [&paths](CurveObject& c) {
            c.setTransform(QTransform());
            c.setSubPaths(paths);
        });
        tx.commit();
        return id;
    }
    auto curve = std::make_unique<CurveObject>(paths);
    curve->setStyle(o->style());
    curve->copyEffects(*o);
    curve->setName(o->name());
    curve->setHyperlink(o->hyperlink()); // Link und Alternativtext bleiben beim Umwandeln
    curve->setAltText(o->altText());
    const NodeId parent = o->parent()->id();
    const int index = o->indexInParent();
    Transaction tx(*m_doc, label);
    tx.remove(id);
    const NodeId nid = tx.insert(parent, index, std::move(curve));
    tx.commit();
    setSelection({nid});
    return nid;
}

bool Editor::separateEffects()
{
    QList<NodeId> result;
    bool any = false;
    Transaction tx(*m_doc, tr("Trennen"));
    auto curveFrom = [](const QPainterPath& path, const Color& fill, std::optional<Color> stroke, double width) {
        auto c = CurveObject::fromPath(path);
        Style s;
        s.fill = Fill::solid(fill);
        s.stroke = stroke;
        s.strokeWidth = width;
        c->setStyle(s);
        return c;
    };
    for (NodeId id : topLevelSelection()) {
        const DrawObject* o = m_doc->findAs<DrawObject>(id);
        const NodeId parent = o->parent()->id();
        const int index = o->indexInParent();
        if (const auto* blend = node_cast<BlendObject>(o)) {
            // Gruppe aus Pfad, Start, Zwischenstufen (Kurven), Ende in Zeichenreihenfolge
            const NodeId group = tx.insert(parent, index, std::make_unique<GroupObject>());
            const NodeId startId = blend->start() ? blend->start()->id() : InvalidNodeId;
            const NodeId endId = blend->end() ? blend->end()->id() : InvalidNodeId;
            const NodeId pathId = blend->pathObject() ? blend->pathObject()->id() : InvalidNodeId;
            const bool reversed = blend->reversed();
            auto steps = blend->intermediates();
            if (reversed)
                std::reverse(steps.begin(), steps.end());
            if (pathId)
                tx.move(pathId, group, -1);
            if (const NodeId first = reversed ? endId : startId)
                tx.move(first, group, -1);
            for (const auto& s : steps) {
                auto c = std::make_unique<CurveObject>(s->subPaths());
                c->setStyle(s->style());
                tx.insert(group, -1, std::move(c));
            }
            if (const NodeId last = reversed ? startId : endId)
                tx.move(last, group, -1);
            tx.remove(id);
            result << group;
            any = true;
            continue;
        }
        if (o->contour().active || o->extrusion().active || o->blockShadow().active) {
            const NodeId group = tx.insert(parent, index, std::make_unique<GroupObject>());
            // Blockschatten zuhinterst als eine Kurve in seiner Farbe
            if (o->blockShadow().active) {
                const QPainterPath shadow = Canvas::blockShadowShape(*o, o->blockShadow());
                if (!shadow.isEmpty()) {
                    auto c = curveFrom(shadow, o->blockShadow().color, std::nullopt, 0.0);
                    c->setName(tr("Blockschatten"));
                    tx.insert(group, -1, std::move(c));
                }
            }
            // Gedrehte Extrusion: die Vorderfläche wird mit dem Körper gedreht (projektiv verzerrt),
            // Flächen vor ihr kommen über das Objekt
            const bool rotated = o->extrusion().active && o->extrusion().isRotated();
            const QTransform face = rotated ? o->extrusion().faceTransform(o->boundingRect().center()) : QTransform();
            QList<Canvas::ExtrusionFace> faces;
            if (o->extrusion().active)
                faces = Canvas::extrusionModel(*o, o->extrusion());
            auto insertFaces = [&](bool front) {
                for (const Canvas::ExtrusionFace& f : std::as_const(faces)) {
                    if (f.front != front)
                        continue;
                    QPainterPath p;
                    p.addPolygon(f.polygon);
                    p.closeSubpath();
                    tx.insert(group, -1, curveFrom(p, Color::fromQColor(f.color), Color::fromQColor(f.color.darker(130)), 0.1));
                }
            };
            insertFaces(false);
            QList<Canvas::ContourStep> steps;
            if (o->contour().active)
                steps = Canvas::contourSteps(*o, o->contour());
            for (const Canvas::ContourStep& s : std::as_const(steps))
                if (!s.front)
                    tx.insert(group, -1, curveFrom(face.map(s.path), s.fill, s.stroke, o->style().strokeWidth));
            if (rotated && !face.isAffine()) {
                // Perspektivisch verzerrt: als Kurve mit Stil und übrigen Effekten
                auto curve = CurveObject::fromPath(face.map(o->path()));
                curve->setStyle(o->style());
                curve->copyEffects(*o);
                curve->setContour(ContourEffect());
                curve->setExtrusion(Extrusion());
                curve->setBlockShadow(BlockShadow());
                curve->setName(o->name());
                tx.insert(group, -1, std::move(curve));
                tx.remove(id);
            } else {
                tx.move(id, group, -1);
                tx.modify<DrawObject>(id, [rotated, face](DrawObject& d) {
                    d.setContour(ContourEffect());
                    d.setExtrusion(Extrusion());
                    d.setBlockShadow(BlockShadow());
                    if (rotated)
                        d.applyTransform(face);
                });
            }
            for (const Canvas::ContourStep& s : std::as_const(steps))
                if (s.front)
                    tx.insert(group, -1, curveFrom(face.map(s.path), s.fill, s.stroke, o->style().strokeWidth));
            insertFaces(true);
            result << group;
            any = true;
            continue;
        }
        result << id;
    }
    if (!any)
        return false;
    tx.commit();
    setSelection(result);
    return true;
}

void Editor::setSelectionShadow(const DropShadow& shadow, const QString& label)
{
    Transaction tx(*m_doc, label);
    for (NodeId id : topLevelSelection())
        if (m_doc->findAs<DrawObject>(id)->shadow() != shadow)
            tx.modify<DrawObject>(id, [&shadow](DrawObject& o) { o.setShadow(shadow); });
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::setObjectShadow(NodeId id, const DropShadow& shadow, const QString& label)
{
    const DrawObject* o = m_doc->findAs<DrawObject>(id);
    if (!o || isLocked(id) || o->shadow() == shadow)
        return;
    Transaction tx(*m_doc, label);
    tx.modify<DrawObject>(id, [&shadow](DrawObject& d) { d.setShadow(shadow); });
    tx.commit();
}

void Editor::clearSelectionEffects()
{
    Transaction tx(*m_doc, tr("Effekt löschen"));
    for (NodeId id : topLevelSelection())
        if (m_doc->findAs<DrawObject>(id)->hasEffects())
            tx.modify<DrawObject>(id, [](DrawObject& o) { o.clearEffects(); });
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::copyEffectsFrom(NodeId source, const QString& label)
{
    const DrawObject* src = m_doc->findAs<DrawObject>(source);
    if (!src)
        return;
    Transaction tx(*m_doc, label);
    for (NodeId id : topLevelSelection())
        if (id != source)
            tx.modify<DrawObject>(id, [src](DrawObject& o) { o.copyEffects(*src); });
    if (!tx.isEmpty())
        tx.commit();
}

NodeId Editor::replaceSelectionWithImage(const QImage& pixels, const QRectF& bounds, const QString& label)
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty() || pixels.isNull())
        return InvalidNodeId;
    const QString key = imagepool::addImage(pixels);
    if (key.isEmpty())
        return InvalidNodeId;
    auto image = std::make_unique<ImageObject>(key, bounds.size());
    image->setTransform(QTransform::fromTranslate(bounds.left(), bounds.top()));
    const Node* front = m_doc->find(ids.last());
    const NodeId parent = front->parent()->id();
    const int index = front->indexInParent();
    Transaction tx(*m_doc, label);
    for (NodeId id : ids)
        tx.remove(id);
    const NodeId id = tx.insert(parent, std::min(index, m_doc->find(parent)->childCount()), std::move(image));
    tx.commit();
    setSelection({id});
    return id;
}

bool Editor::cropBitmapToFrame(NodeId id)
{
    const auto* image = m_doc->findAs<ImageObject>(id);
    if (!image || !image->isCropped() || isLocked(id))
        return false;
    const QImage pixels = image->image();
    const QSizeF size = image->size();
    if (pixels.isNull() || size.width() <= 0 || size.height() <= 0)
        return false;
    // Rahmen (lokal, mm) auf das Bild begrenzen und in Pixel umrechnen
    const QRectF box = CurveObject::toPainterPath(image->frame()).boundingRect().intersected(QRectF(QPointF(0, 0), size));
    if (box.isEmpty())
        return false;
    const double sx = pixels.width() / size.width(), sy = pixels.height() / size.height();
    const QRect px = QRectF(box.left() * sx, box.top() * sy, box.width() * sx, box.height() * sy).toAlignedRect().intersected(pixels.rect());
    const QImage cropped = pixels.copy(px);
    const QSizeF newSize(px.width() / sx, px.height() / sy);
    const QPointF shift(px.left() / sx, px.top() / sy);
    const QString key = imagepool::addImage(cropped, imagepool::sourceBits(image->key()));
    QList<SubPath> frame = image->frame();
    for (SubPath& sp : frame)
        for (CurveNode& n : sp.nodes) {
            n.point -= shift;
            n.c1 -= shift;
            n.c2 -= shift;
        }
    Transaction tx(*m_doc, tr("Bitmap zuschneiden"));
    tx.modify<ImageObject>(id, [&](ImageObject& o) {
        o.setKey(key);
        o.setSize(newSize);
        o.setFrame(frame);
        o.setTransform(QTransform::fromTranslate(shift.x(), shift.y()) * o.transform());
    });
    tx.commit();
    return true;
}

NodeId Editor::textToTable(const QString& separator)
{
    const QList<const DrawObject*> objects = selectedObjects();
    const auto* text = objects.size() == 1 ? node_cast<TextObject>(objects.first()) : nullptr;
    if (!text)
        return InvalidNodeId;
    QList<QStringList> rowsText;
    int cols = 1;
    for (const QString& line : text->plainText().split(QLatin1Char('\n'))) {
        const QStringList cells = separator.isEmpty() ? QStringList{line} : line.split(separator);
        rowsText << cells;
        cols = std::max(cols, int(cells.size()));
    }
    const QRectF box = text->boundingRect();
    const int rowCount = std::max(1, int(rowsText.size()));
    auto table = std::make_unique<TableObject>(QSizeF(std::max(box.width(), cols * 25.0), rowCount * 8.0), rowCount, cols);
    if (!text->paragraphs().isEmpty() && !text->paragraphs().first().runs.isEmpty()) {
        CharFormat f = text->paragraphs().first().runs.first().format;
        f.sizePt = std::min(f.sizePt, 12.0);
        table->setTextFormat(f);
    }
    for (int r = 0; r < rowsText.size(); ++r)
        for (int c = 0; c < rowsText[r].size(); ++c)
            table->setCellText(r, c, rowsText[r][c].trimmed());
    table->setTransform(QTransform::fromTranslate(box.left(), box.top()));
    Transaction tx(*m_doc, tr("Text in Tabelle konvertieren"));
    const NodeId parent = text->parent()->id();
    const int index = text->indexInParent();
    const NodeId oldId = text->id();
    tx.remove(oldId);
    const NodeId id = tx.insert(parent, index, std::move(table));
    tx.commit();
    setSelection({id});
    return id;
}

NodeId Editor::tableToText(const QString& separator)
{
    const QList<const DrawObject*> objects = selectedObjects();
    const auto* table = objects.size() == 1 ? node_cast<TableObject>(objects.first()) : nullptr;
    if (!table)
        return InvalidNodeId;
    QStringList lines;
    for (int r = 0; r < table->rows(); ++r) {
        QStringList cells;
        for (int c = 0; c < table->columns(); ++c)
            if (!table->isCovered(r, c))
                cells << table->cell(r, c).text;
        lines << cells.join(separator.isEmpty() ? QStringLiteral("\t") : separator);
    }
    auto text = std::make_unique<TextObject>(TextObject::Kind::Paragraph, table->size());
    text->setPlainText(lines.join(QLatin1Char('\n')), table->textFormat());
    text->setTransform(table->transform());
    Style s;
    s.fill = Fill::solid(Color(0, 0, 0));
    s.stroke.reset();
    text->setStyle(s);
    Transaction tx(*m_doc, tr("Tabelle in Text konvertieren"));
    const NodeId parent = table->parent()->id();
    const int index = table->indexInParent();
    tx.remove(table->id());
    const NodeId id = tx.insert(parent, index, std::move(text));
    tx.commit();
    setSelection({id});
    return id;
}

void Editor::setObjectStroke(NodeId id, const std::optional<Color>& color, const QString& label)
{
    if (!m_doc->findAs<DrawObject>(id) || isLocked(id))
        return;
    Transaction tx(*m_doc, label);
    tx.modifySubtree<DrawObject>(id, [&color](DrawObject& o) {
        o.editStyle([&](Style& s) {
            s.stroke = color;
            if (color && s.strokeWidth <= 0)
                s.strokeWidth = 0.2;
        });
    });
    tx.commit();
}

void Editor::applyAttributes(const DrawObject& source, NodeId target, int what)
{
    const DrawObject* t = m_doc->findAs<DrawObject>(target);
    if (!t || isLocked(target) || what == 0)
        return;
    Transaction tx(*m_doc, tr("Attribute übertragen"));
    if (what & 1) {
        std::optional<CharFormat> format;
        if (const auto* text = node_cast<TextObject>(&source); text && !text->paragraphs().isEmpty() && !text->paragraphs().first().runs.isEmpty())
            format = text->paragraphs().first().runs.first().format;
        const Style style = source.style();
        tx.modifySubtree<DrawObject>(target, [&](DrawObject& o) {
            o.setStyle(style);
            if (auto* text = node_cast<TextObject>(&o); text && format) {
                QList<TextParagraph> paragraphs = text->paragraphs();
                for (TextParagraph& p : paragraphs)
                    for (TextRun& r : p.runs)
                        r.format = *format;
                text->setParagraphs(paragraphs);
            }
        });
    }
    if (what & 2) {
        // Grösse und Drehung des Spenders, Mitte bleibt
        const QRectF r = t->boundingRect();
        const QPointF c = r.center();
        const double turn = source.rotationAngle() - t->rotationAngle();
        QTransform m = QTransform::fromTranslate(-c.x(), -c.y()) * QTransform().rotate(turn) * QTransform::fromTranslate(c.x(), c.y());
        tx.modifySubtree<DrawObject>(target, [&m](DrawObject& o) { o.applyTransform(m); });
        const QRectF now = m_doc->findAs<DrawObject>(target)->boundingRect();
        const QRectF want = source.boundingRect();
        if (now.width() > 0 && now.height() > 0 && want.width() > 0 && want.height() > 0) {
            const QPointF nc = now.center();
            const QTransform s = QTransform::fromTranslate(-nc.x(), -nc.y())
                                 * QTransform::fromScale(want.width() / now.width(), want.height() / now.height())
                                 * QTransform::fromTranslate(nc.x(), nc.y());
            tx.modifySubtree<DrawObject>(target, [&s](DrawObject& o) { o.applyTransform(s); });
        }
    }
    if (what & 4)
        tx.modify<DrawObject>(target, [&source](DrawObject& o) { o.copyEffects(source); });
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::renameObject(NodeId id, const QString& name)
{
    const Node* n = m_doc->find(id);
    if (!n || n->name() == name)
        return;
    Transaction tx(*m_doc, tr("Umbenennen"));
    tx.modify<Node>(id, [&name](Node& node) { node.setName(name); });
    tx.commit();
}

void Editor::copyPropertiesFrom(NodeId source, int what)
{
    const DrawObject* src = m_doc->findAs<DrawObject>(source);
    if (!src || what == 0)
        return;
    QList<NodeId> targets = topLevelSelection();
    targets.removeAll(source);
    copyProperties(*src, targets, what);
}

void Editor::copyPropertiesTo(NodeId source, NodeId target, int what)
{
    const DrawObject* src = m_doc->findAs<DrawObject>(source);
    if (!src || what == 0 || source == target || !m_doc->findAs<DrawObject>(target) || isLocked(target))
        return;
    copyProperties(*src, {target}, what);
}

void Editor::copyProperties(const DrawObject& src, const QList<NodeId>& targets, int what)
{
    const Style from = src.style();
    std::optional<CharFormat> textFormat;
    std::optional<TextParagraph> paragraphFormat; // Ausrichtung, Abstände, Einzüge … des ersten Absatzes
    if (const auto* t = node_cast<TextObject>(&src); t && !t->paragraphs().isEmpty() && !t->paragraphs().first().runs.isEmpty()) {
        textFormat = t->paragraphs().first().runs.first().format;
        paragraphFormat = t->paragraphs().first();
    }
    Transaction tx(*m_doc, tr("Eigenschaften kopieren"));
    for (NodeId id : targets) {
        tx.modifySubtree<DrawObject>(id, [&](DrawObject& o) {
            o.editStyle([&](Style& s) {
                if (what & CopyOutlinePen) {
                    s.strokeWidth = from.strokeWidth;
                    s.dash = from.dash;
                    s.startArrow = from.startArrow;
                    s.endArrow = from.endArrow;
                }
                if (what & CopyOutlineColor)
                    s.stroke = from.stroke;
                if (what & CopyFill)
                    s.fill = from.fill;
            });
            if ((what & CopyText) && textFormat) {
                if (auto* t = node_cast<TextObject>(&o)) {
                    QList<TextParagraph> paragraphs = t->paragraphs();
                    for (TextParagraph& p : paragraphs) {
                        // Absatzformat übernehmen, den eigenen Text behalten
                        QList<TextRun> runs = p.runs;
                        for (TextRun& r : runs)
                            r.format = *textFormat;
                        p = *paragraphFormat;
                        p.runs = runs;
                    }
                    t->setParagraphs(paragraphs);
                }
            }
        });
    }
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::selectAllText()
{
    selectWhere([](const DrawObject& o) { return node_cast<TextObject>(&o) != nullptr; });
}

int Editor::selectWhere(const std::function<bool(const DrawObject&)>& pred)
{
    QList<NodeId> ids;
    for (const DrawObject* o : pickableObjects())
        if (pred(*o))
            ids << o->id();
    setSelection(ids);
    return int(ids.size());
}

int Editor::replaceText(const QString& find, const QString& with, bool caseSensitive, bool wholeWords)
{
    if (find.isEmpty())
        return 0;
    QTextDocument::FindFlags flags;
    if (caseSensitive)
        flags |= QTextDocument::FindCaseSensitively;
    if (wholeWords)
        flags |= QTextDocument::FindWholeWords;
    int count = 0;
    Transaction tx(*m_doc, tr("Text ersetzen"));
    std::function<void(const Node&)> visit = [&](const Node& n) {
        if (const auto* t = node_cast<TextObject>(&n)) {
            const QList<NodeId> chain = t->chain();
            if (!chain.isEmpty() && chain.first() != t->id())
                return;
            std::unique_ptr<QTextDocument> d = t->toDocument();
            int here = 0;
            QTextCursor c(d.get());
            while (true) {
                c = d->find(find, c, flags);
                if (c.isNull())
                    break;
                c.insertText(with);
                ++here;
            }
            if (here > 0) {
                count += here;
                tx.modify<TextObject>(t->id(), [&d](TextObject& o) { o.setFromDocument(*d); });
            }
            return;
        }
        for (int i = 0; i < n.childCount(); ++i)
            visit(*n.child(i));
    };
    for (int p = 0; p < m_doc->pageCount(); ++p)
        visit(m_doc->page(p));
    visit(m_doc->masterPage());
    if (count > 0)
        tx.commit();
    return count;
}

void Editor::ungroupAll()
{
    QList<NodeId> released;
    Transaction tx(*m_doc, tr("Gruppierung aller Objekte aufheben"));
    std::function<void(NodeId)> release = [&](NodeId id) {
        const auto* group = m_doc->findAs<GroupObject>(id);
        if (!group) {
            released.append(id);
            return;
        }
        const NodeId parentId = group->parent()->id();
        int index = group->indexInParent();
        QList<NodeId> children;
        while (group->childCount() > 0) {
            const NodeId childId = group->child(0)->id();
            tx.move(childId, parentId, index++);
            children.append(childId);
        }
        tx.remove(id);
        for (NodeId c : children)
            release(c);
    };
    for (NodeId id : topLevelSelection())
        release(id);
    if (tx.isEmpty())
        return;
    tx.commit();
    setSelection(released);
}

void Editor::unlockAll()
{
    Transaction tx(*m_doc, tr("Alle Objekte freigeben"));
    std::function<void(const Node&)> visit = [&](const Node& n) {
        if (const auto* o = node_cast<DrawObject>(&n); o && o->locked())
            tx.modify<DrawObject>(o->id(), [](DrawObject& d) { d.setLocked(false); });
        for (int i = 0; i < n.childCount(); ++i)
            visit(*n.child(i));
    };
    visit(currentPage());
    visit(m_doc->masterPage());
    if (tx.isEmpty())
        return;
    tx.commit();
    emit selectionChanged();
}

void Editor::clearTransformations()
{
    Transaction tx(*m_doc, tr("Änderungen zurücknehmen"));
    for (NodeId id : topLevelSelection()) {
        const DrawObject* o = m_doc->findAs<DrawObject>(id);
        if (!o || node_cast<GroupObject>(o))
            continue;
        const QTransform t = o->transform();
        if (t.type() <= QTransform::TxTranslate)
            continue;
        // Mitte bleibt, Drehung/Neigung/Spiegelung/Streckung fallen weg
        const QPointF localCenter = o->localPath().boundingRect().center();
        const QPointF c = t.map(localCenter);
        const QTransform plain = QTransform::fromTranslate(c.x() - localCenter.x(), c.y() - localCenter.y());
        tx.modify<DrawObject>(id, [&plain](DrawObject& d) { d.setTransform(plain); });
    }
    if (!tx.isEmpty())
        tx.commit();
}

bool Editor::outlineToObject()
{
    QList<NodeId> created;
    Transaction tx(*m_doc, tr("Umriss in Objekt umwandeln"));
    for (NodeId id : topLevelSelection()) {
        const DrawObject* o = m_doc->findAs<DrawObject>(id);
        if (!o || !o->style().stroke || o->style().strokeWidth <= 0 || node_cast<GroupObject>(o))
            continue;
        const Style& s = o->style();
        // Kontur als Fläche: Strich (mit Linienstil) und Pfeilspitzen
        const outline::Stroke st = outline::withArrows(o->path(), s);
        QPainterPathStroker stroker;
        stroker.setWidth(s.strokeWidth);
        stroker.setJoinStyle(Qt::MiterJoin);
        const QList<double> dashes = outline::dashPattern(s.dash);
        stroker.setCapStyle(dashes.isEmpty() ? Qt::SquareCap : Qt::FlatCap);
        if (!dashes.isEmpty())
            stroker.setDashPattern(QList<qreal>(dashes.begin(), dashes.end()));
        QPainterPath area = stroker.createStroke(st.line).united(st.heads).simplified();
        auto shape = CurveObject::fromPath(area);
        Style fill;
        fill.fill = Fill::solid(*s.stroke);
        fill.stroke.reset();
        fill.strokeWidth = 0.0;
        shape->setStyle(fill);
        shape->setName(tr("Umriss"));
        const NodeId newId = tx.insert(o->parent()->id(), o->indexInParent() + 1, std::move(shape));
        created << newId;
        // Das Objekt selbst behält nur die Füllung; ohne Füllung verschwindet es
        if (s.fill.isNone()) {
            tx.remove(id);
        } else {
            tx.modify<DrawObject>(id, [](DrawObject& d) {
                Style ns = d.style();
                ns.stroke.reset();
                d.setStyle(ns);
            });
        }
    }
    if (created.isEmpty())
        return false;
    tx.commit();
    setSelection(created);
    return true;
}

bool Editor::joinCurves(double tolerance)
{
    // Offene Linienzüge der gewählten Kurven (Seitenkoordinaten)
    QList<NodeId> ids;
    QList<SubPath> open, closed;
    Style style;
    for (NodeId id : topLevelSelection()) {
        const auto* c = m_doc->findAs<CurveObject>(id);
        if (!c)
            continue;
        if (ids.isEmpty())
            style = c->style();
        ids << id;
        const QList<SubPath> parts = CurveObject::fromPath(c->path())->subPaths(); // Kopie: Temporäres lebt nicht weiter
        for (const SubPath& sp : parts)
            (sp.closed ? closed : open) << sp;
    }
    if (open.isEmpty())
        return false;
    auto dist = [](const QPointF& a, const QPointF& b) { return std::hypot(a.x() - b.x(), a.y() - b.y()); };
    auto reversed = [](const SubPath& sp) {
        CurveObject tmp(QList<SubPath>{sp});
        tmp.reverse(0);
        return tmp.subPaths().first();
    };
    auto append = [](SubPath& a, const SubPath& b) {
        // b beginnt am Ende von a: Anfangsknoten von b fällt mit dem Ende von a zusammen
        for (int i = 1; i < b.nodes.size(); ++i)
            a.nodes.append(b.nodes[i]);
    };
    bool merged = true;
    while (merged) {
        merged = false;
        for (int i = 0; i < open.size() && !merged; ++i) {
            for (int j = 0; j < open.size() && !merged; ++j) {
                if (i == j)
                    continue;
                SubPath& a = open[i];
                const SubPath b = open[j];
                const QPointF aEnd = a.nodes.last().point;
                if (dist(aEnd, b.nodes.first().point) <= tolerance) {
                    append(a, b);
                } else if (dist(aEnd, b.nodes.last().point) <= tolerance) {
                    append(a, reversed(b));
                } else {
                    continue;
                }
                open.removeAt(j);
                merged = true;
            }
        }
    }
    bool changed = false;
    for (SubPath& sp : open) {
        if (sp.nodes.size() > 2 && dist(sp.nodes.first().point, sp.nodes.last().point) <= tolerance) {
            // Ende auf den Anfang: geschlossen, das Schlusssegment gehört zum ersten Knoten
            const CurveNode last = sp.nodes.takeLast();
            sp.nodes.first().curveIn = last.curveIn;
            sp.nodes.first().c1 = last.c1;
            sp.nodes.first().c2 = last.c2;
            sp.closed = true;
            changed = true;
        }
    }
    int before = 0;
    for (NodeId id : ids)
        before += int(CurveObject::fromPath(m_doc->findAs<CurveObject>(id)->path())->subPaths().size());
    if (!changed && open.size() + closed.size() == before)
        return false;
    auto joined = std::make_unique<CurveObject>(closed + open);
    joined->setStyle(style);
    Transaction tx(*m_doc, tr("Kurven verbinden"));
    const Node* first = m_doc->find(ids.first());
    const NodeId parent = first->parent()->id();
    const int index = first->indexInParent();
    for (NodeId id : ids)
        tx.remove(id);
    const NodeId id = tx.insert(parent, std::min(index, m_doc->find(parent)->childCount()), std::move(joined));
    tx.commit();
    setSelection({id});
    return true;
}

void Editor::transformSelectionCopies(const QTransform& m, int copies, const QString& label)
{
    const QList<NodeId> ids = topLevelSelection(copies > 0);
    if (ids.isEmpty() || m.isIdentity())
        return;
    remember(label, [this, m, copies, label] { transformSelectionCopies(m, copies, label); });
    Transaction tx(*m_doc, label);
    if (copies <= 0) {
        for (NodeId id : ids)
            tx.modifySubtree<DrawObject>(id, [&m](DrawObject& o) { o.applyTransform(m); });
        tx.commit();
        return;
    }
    QList<NodeId> current = ids;
    for (int c = 0; c < copies; ++c) {
        QList<NodeId> next;
        for (NodeId id : current) {
            const Node* original = m_doc->find(id);
            std::unique_ptr<Node> copy = serial::fromJson(serial::toJson(*original), serial::Ids::Drop);
            if (auto* obj = node_cast<DrawObject>(copy.get()))
                obj->applyTransform(m);
            next << tx.insert(original->parent()->id(), -1, std::move(copy));
        }
        current = next;
    }
    tx.commit();
    setSelection(current);
}

bool Editor::canGroupSelection() const
{
    return topLevelSelection().size() >= 2;
}

bool Editor::canUngroupSelection() const
{
    for (NodeId id : topLevelSelection())
        if (m_doc->findAs<GroupObject>(id))
            return true;
    return false;
}

void Editor::groupSelection()
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.size() < 2)
        return;
    // Die Gruppe kommt an die Stelle des vordersten Objekts
    const Node* front = m_doc->find(ids.last());
    const NodeId parentId = front->parent()->id();
    Transaction tx(*m_doc, tr("Gruppieren"));
    const NodeId group = tx.insert(parentId, front->indexInParent() + 1, std::make_unique<GroupObject>());
    for (NodeId id : ids)
        tx.move(id, group, -1);
    tx.commit();
    setSelection({group});
}

void Editor::ungroupSelection()
{
    QList<NodeId> released;
    Transaction tx(*m_doc, tr("Gruppierung aufheben"));
    for (NodeId id : topLevelSelection()) {
        const auto* group = m_doc->findAs<GroupObject>(id);
        if (!group) {
            released.append(id);
            continue;
        }
        const NodeId parentId = group->parent()->id();
        int index = group->indexInParent();
        while (group->childCount() > 0) {
            const NodeId childId = group->child(0)->id();
            tx.move(childId, parentId, index++);
            released.append(childId);
        }
        tx.remove(id);
    }
    tx.commit();
    setSelection(released);
}

void Editor::setSelectionFill(const Fill& fill)
{
    if (refuseCiFill(fill)) // CI verbietet fremde Farben (ROKA 07.12.)
        return;
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty()) {
        m_defaultStyle.fill = fill;
        return;
    }
    remember(fill.isGradient() ? tr("Farbverlauf") : tr("Füllung"), [this, fill] { setSelectionFill(fill); });
    Transaction tx(*m_doc, fill.isGradient() ? tr("Farbverlauf") : tr("Füllung"));
    for (NodeId id : ids) {
        // Abzeichen und Sticker («Einfach»): nur die Teile in der Hauptfarbe, Schrift und Verzierungen bleiben
        if (const auto* group = m_doc->findAs<GroupObject>(id); group && group->accent() && fill.type == Fill::Type::Solid) {
            tx.modifySubtree<GroupObject>(id, [&fill](GroupObject& g) { g.recolorAccent(fill.color); });
            continue;
        }
        tx.modifySubtree<DrawObject>(id, [&fill](DrawObject& o) {
            o.editStyle([&](Style& s) { s.fill = fill; });
            // Ganzer Text gewählt: eigene Zeichenfarben weichen der neuen Füllung, sonst bleibt der Text unverändert
            if (auto* text = dynamic_cast<TextObject*>(&o)) {
                QList<TextParagraph> paragraphs = text->paragraphs();
                bool changed = false;
                for (TextParagraph& p : paragraphs)
                    for (TextRun& r : p.runs)
                        if (r.format.color) {
                            r.format.color.reset();
                            changed = true;
                        }
                if (changed)
                    text->setParagraphs(paragraphs);
            }
        });
    }
    tx.commit();
}

void Editor::setObjectEffect(NodeId id, Effect effect, const Ramp& ramp, const QString& label)
{
    const auto* o = m_doc->findAs<DrawObject>(id);
    if (!o || isLocked(id) || o->effect(effect) == ramp)
        return;
    Transaction tx(*m_doc, label);
    tx.modify<DrawObject>(id, [effect, &ramp](DrawObject& d) { d.setEffect(effect, ramp); });
    tx.commit();
}

void Editor::setSelectionEffect(Effect effect, const std::function<void(Ramp&)>& fn, const QString& label)
{
    Transaction tx(*m_doc, label);
    for (NodeId id : topLevelSelection()) {
        const auto* o = m_doc->findAs<DrawObject>(id);
        Ramp r = o->effect(effect);
        fn(r);
        if (r != o->effect(effect))
            tx.modify<DrawObject>(id, [effect, r](DrawObject& d) { d.setEffect(effect, r); });
    }
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::setSelectionBlendMode(BlendMode mode)
{
    Transaction tx(*m_doc, tr("Mischmodus"));
    for (NodeId id : topLevelSelection())
        if (m_doc->findAs<DrawObject>(id)->blendMode() != mode)
            tx.modify<DrawObject>(id, [mode](DrawObject& d) { d.setBlendMode(mode); });
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::setSelectionBlur(double mm)
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty())
        return;
    Transaction tx(*m_doc, tr("Unschärfe"));
    for (NodeId id : ids) {
        if (m_doc->findAs<DrawObject>(id)->blur() != mm)
            tx.modify<DrawObject>(id, [mm](DrawObject& o) { o.setBlur(mm); });
    }
    tx.commit();
}

void Editor::modifyCurve(NodeId id, const std::function<void(CurveObject&)>& fn, const QString& label)
{
    if (!m_doc->findAs<CurveObject>(id) || isLocked(id))
        return;
    Transaction tx(*m_doc, label);
    tx.modify<CurveObject>(id, fn);
    tx.commit();
}

void Editor::modifyObject(NodeId id, const std::function<void(DrawObject&)>& fn, const QString& label)
{
    if (!m_doc->findAs<DrawObject>(id) || isLocked(id))
        return;
    Transaction tx(*m_doc, label);
    tx.modify<DrawObject>(id, fn);
    tx.commit();
}

void Editor::modifyText(NodeId id, const std::function<void(TextObject&)>& fn, const QString& label)
{
    if (!m_doc->findAs<TextObject>(id) || isLocked(id))
        return;
    Transaction tx(*m_doc, label);
    tx.modify<TextObject>(id, fn);
    tx.commit();
}

NodeId Editor::importTable(const QList<QStringList>& rows, const QString& link, const QString& label, const QString& sheet)
{
    sheet::Data d;
    d.rows = rows;
    return importTable(d, link, label, sheet);
}

namespace {
using sheet::completeMeasures;

bool inWindow(int i, int first, int count, int heads)
{
    return count <= 0 || i < heads || (i >= first && i < first + count);
}
} // namespace

TableObject::Window Editor::defaultTableWindow(const sheet::Data& source) const
{
    sheet::Data d = source;
    completeMeasures(d);
    const int rows = int(d.rows.size()), cols = int(d.columnWidths.size());
    TableObject::Window w;
    w.headRows = d.frozenRows > 0 ? d.frozenRows : (rows > 1 ? 1 : 0);
    w.headCols = d.frozenCols;
    const QSizeF page = currentPage().size();
    const double maxWidth = std::max(40.0, page.width() - 20.0), maxHeight = std::max(40.0, page.height() - 20.0);
    // Spalten: höchstens auf 60 % verkleinern, sonst nur so viele zeigen, wie dann Platz haben
    double total = 0;
    for (double x : d.columnWidths)
        total += x;
    if (total > maxWidth / 0.6) {
        double used = 0;
        for (int c = 0; c < std::min(w.headCols, cols); ++c)
            used += d.columnWidths[c];
        w.firstCol = std::min(w.headCols, cols - 1);
        int count = 0;
        for (int c = w.firstCol; c < cols && used + d.columnWidths[c] <= maxWidth / 0.6; ++c, ++count)
            used += d.columnWidths[c];
        w.colCount = std::max(1, count);
        total = used;
    }
    const double scale = total > maxWidth ? maxWidth / total : 1.0;
    // Zeilen: so viele, wie unter die Kopfzeilen auf die Seite passen
    double height = 0;
    for (double h : d.rowHeights)
        height += h * scale;
    if (height > maxHeight) {
        double used = 0;
        for (int r = 0; r < std::min(w.headRows, rows); ++r)
            used += d.rowHeights[r] * scale;
        w.firstRow = std::min(w.headRows, rows - 1);
        int count = 0;
        for (int r = w.firstRow; r < rows && used + d.rowHeights[r] * scale <= maxHeight; ++r, ++count)
            used += d.rowHeights[r] * scale;
        w.rowCount = std::max(1, count);
    }
    return w;
}

NodeId Editor::importTable(const sheet::Data& source, const QString& link, const QString& label, const QString& sheet,
                           const std::optional<TableObject::Window>& chosen)
{
    sheet::Data d = source;
    int cols = 0;
    for (const QStringList& r : d.rows)
        cols = std::max(cols, int(r.size()));
    const int rows = int(d.rows.size());
    if (rows == 0 || cols == 0)
        return InvalidNodeId;
    const TableObject::Window window = chosen ? *chosen : defaultTableWindow(d);
    completeMeasures(d);
    // Masse des sichtbaren Ausschnitts; breiter als die Seite: Masse und Schrift gemeinsam verkleinern
    double total = 0, height = 0;
    for (int c = 0; c < cols; ++c)
        if (inWindow(c, window.firstCol, window.colCount, window.headCols))
            total += d.columnWidths.value(c, 15.0);
    for (int r = 0; r < rows; ++r)
        if (inWindow(r, window.firstRow, window.rowCount, window.headRows))
            height += d.rowHeights.value(r, 7.0);
    const QSizeF page = currentPage().size();
    const double maxWidth = std::max(40.0, page.width() - 20.0);
    const double scale = total > maxWidth ? maxWidth / total : 1.0;
    auto table = std::make_unique<TableObject>(QSizeF(std::max(1.0, total * scale), std::max(1.0, height * scale)), rows, cols);
    table->applySheet(d, scale);
    table->setWindow(window);
    table->setLink(link, link.isEmpty() ? QString() : sheet);
    const QSizeF shown = table->size();
    table->setTransform(QTransform::fromTranslate(page.width() / 2 - shown.width() / 2, std::max(10.0, page.height() / 2 - shown.height() / 2)));
    return addObject(std::move(table), label);
}

QStringList Editor::linkedSheets(const QString& path) const
{
    QStringList sheets;
    for (const DrawObject* o : m_doc->allObjects())
        if (const auto* t = node_cast<TableObject>(o); t && t->link() == path && !sheets.contains(t->linkSheet()))
            sheets << t->linkSheet();
    return sheets;
}

int Editor::refreshLinkedTables(const QString& path, const QList<QStringList>& rows, const QString& sheet)
{
    sheet::Data d;
    d.rows = rows;
    return refreshLinkedTables(path, d, sheet);
}

int Editor::refreshLinkedTables(const QString& path, const sheet::Data& data, const QString& sheet)
{
    QList<NodeId> targets;
    for (const DrawObject* o : m_doc->allObjects())
        if (const auto* t = node_cast<TableObject>(o); t && t->link() == path && t->linkSheet() == sheet) {
            // nur wenn sich Inhalt oder Ergebnisse geändert haben (sonst kein Rückgängig-Schritt beim Öffnen)
            const QList<QStringList>& rows = data.rows;
            bool same = t->rows() == std::max<int>(1, int(rows.size()));
            for (int r = 0; same && r < t->rows(); ++r)
                for (int c = 0; same && c < t->columns(); ++c) {
                    const TableObject::Cell cell = t->cell(r, c);
                    same = t->isCovered(r, c) || (cell.text == rows.value(r).value(c)
                                                  && cell.cached == data.cached.value(sheet::Data::key(r, c))
                                                  && cell.hasCached == data.cached.contains(sheet::Data::key(r, c)));
                }
            int cols = 0;
            for (const QStringList& row : rows)
                cols = std::max(cols, int(row.size()));
            same = same && t->columns() == std::max(1, cols);
            if (!same && !isLocked(t->id()))
                targets << t->id();
        }
    if (targets.isEmpty())
        return 0;
    Transaction tx(*m_doc, tr("Verknüpfte Tabelle aktualisieren"));
    for (NodeId id : targets)
        tx.modify<TableObject>(id, [&data](TableObject& t) {
            if (data.columnWidths.isEmpty() && data.styles.isEmpty()) {
                t.setData(data.rows); // CSV: nur Inhalt
                return;
            }
            // Grösse der Tabelle beibehalten: Masse aus der Datei im bisherigen Verhältnis
            double fileWidth = 0;
            for (double w : data.columnWidths)
                fileWidth += w;
            double current = 0;
            for (double w : t.columnWidths())
                current += w;
            const double scale = fileWidth > 0 ? current / fileWidth : 1.0;
            t.applySheet(data, scale);
        });
    tx.commit();
    return int(targets.size());
}

QStringList Editor::tableLinks() const
{
    QStringList links;
    for (const DrawObject* o : m_doc->allObjects())
        if (const auto* t = node_cast<TableObject>(o); t && !t->link().isEmpty() && !links.contains(t->link()))
            links << t->link();
    return links;
}

void Editor::modifyTable(NodeId id, const std::function<void(TableObject&)>& fn, const QString& label)
{
    if (!m_doc->findAs<TableObject>(id) || isLocked(id))
        return;
    Transaction tx(*m_doc, label);
    tx.modify<TableObject>(id, fn);
    tx.commit();
}

void Editor::setImageFrame(NodeId id, const QList<SubPath>& frame, const QString& label)
{
    const auto* image = m_doc->findAs<ImageObject>(id);
    if (!image || isLocked(id) || image->frame() == frame)
        return;
    Transaction tx(*m_doc, label);
    tx.modify<ImageObject>(id, [&frame](ImageObject& o) { o.setFrame(frame); });
    tx.commit();
}

const ImageObject* Editor::selectedImage() const
{
    const QList<const DrawObject*> objects = selectedObjects();
    return objects.size() == 1 ? node_cast<ImageObject>(objects.first()) : nullptr;
}

NodeId Editor::vectorizeImage(NodeId id, const trace::Result& result, bool deleteOriginal)
{
    const auto* image = m_doc->findAs<ImageObject>(id);
    if (!image || result.shapes.isEmpty() || result.size.isEmpty())
        return InvalidNodeId;
    // Pixel -> lokale mm des Bildes; die Transformation des Bildes gilt für alle Kurven
    const QTransform toMm = QTransform::fromScale(image->size().width() / result.size.width(),
                                                  image->size().height() / result.size.height());
    auto makeCurve = [&](const trace::Shape& shape) {
        QList<SubPath> paths = shape.paths;
        for (SubPath& path : paths) {
            for (CurveNode& n : path.nodes) {
                n.point = toMm.map(n.point);
                n.c1 = toMm.map(n.c1);
                n.c2 = toMm.map(n.c2);
            }
        }
        auto curve = std::make_unique<CurveObject>(paths);
        curve->setTransform(image->transform());
        Style s;
        if (shape.strokeWidth > 0.0) {
            // Mittellinie: Kontur in der gemessenen Strichbreite, runde Enden
            s.fill = Fill();
            s.stroke = Color::fromQColor(shape.color);
            s.strokeWidth = shape.strokeWidth * toMm.m11();
            s.cap = Style::Cap::Round;
            s.join = Style::Join::Round;
        } else if (shape.gradient) {
            // Verläufe erkennen: Verlaufsachse relativ zum Begrenzungsrechteck der Kurve
            s.fill = Fill::gradient(Fill::Type::Linear, Color::fromQColor(shape.gradient->from), Color::fromQColor(shape.gradient->to));
            const QRectF b = curve->localPath().boundingRect();
            auto relative = [&](const QPointF& px) {
                const QPointF mm = toMm.map(px);
                return QPointF(b.width() > 0 ? (mm.x() - b.left()) / b.width() : 0.5, b.height() > 0 ? (mm.y() - b.top()) / b.height() : 0.5);
            };
            s.fill.start = relative(shape.gradient->start);
            s.fill.end = relative(shape.gradient->end);
            s.stroke.reset();
        } else {
            s.fill = Fill::solid(Color::fromQColor(shape.color));
            s.stroke.reset();
        }
        curve->setStyle(s);
        return curve;
    };
    Transaction tx(*m_doc, tr("Bitmap vektorisieren"));
    const NodeId parent = image->parent()->id();
    const int index = image->indexInParent() + 1;
    NodeId traced = InvalidNodeId;
    if (result.shapes.size() == 1) {
        // Eine einzige Kurve ohne Gruppe
        traced = tx.insert(parent, index, makeCurve(result.shapes.first()));
    } else {
        traced = tx.insert(parent, index, std::make_unique<GroupObject>());
        // Farblich gruppieren: je Farbe eine Untergruppe, in der Reihenfolge des ersten Auftretens
        QHash<QRgb, NodeId> colorGroups;
        for (const trace::Shape& shape : result.shapes) {
            NodeId target = traced;
            if (result.groupByColor) {
                auto it = colorGroups.constFind(shape.color.rgb());
                if (it == colorGroups.constEnd())
                    it = colorGroups.insert(shape.color.rgb(), tx.insert(traced, -1, std::make_unique<GroupObject>()));
                target = *it;
            }
            tx.insert(target, -1, makeCurve(shape));
        }
    }
    if (deleteOriginal)
        tx.remove(id);
    tx.commit();
    setSelection({traced});
    return traced;
}

void Editor::setImagePixels(NodeId id, const QImage& pixels, const QString& label)
{
    const auto* image = m_doc->findAs<ImageObject>(id);
    if (!image || isLocked(id) || pixels.isNull())
        return;
    // Ein Effekt auf einem 8-Bit-Foto bleibt 8 Bit (sonst je Effekt ein 16-Bit-Bild: doppelt so viel Speicher)
    const QString key = imagepool::addImage(pixels, imagepool::sourceBits(image->key()));
    if (qEnvironmentVariableIsSet("VEK_POOL_DEBUG"))
        qInfo("setImagePixels %s: %s %dx%d -> %s", qPrintable(label), qPrintable(image->key().left(8)), pixels.width(), pixels.height(),
              qPrintable(key.left(8)));
    if (key.isEmpty() || key == image->key())
        return;
    Transaction tx(*m_doc, label);
    tx.modify<ImageObject>(id, [&key](ImageObject& o) { o.setKey(key); });
    tx.commit();
}

int Editor::setImageKeys(const QHash<NodeId, QString>& keys, const QString& label)
{
    QList<NodeId> ids;
    for (auto it = keys.begin(); it != keys.end(); ++it) {
        const auto* image = m_doc->findAs<ImageObject>(it.key());
        if (image && !isLocked(it.key()) && !it.value().isEmpty() && it.value() != image->key() && imagepool::contains(it.value()))
            ids << it.key();
    }
    if (ids.isEmpty())
        return 0;
    std::sort(ids.begin(), ids.end()); // feste Reihenfolge im Rückgängig-Schritt
    Transaction tx(*m_doc, label);
    for (NodeId id : std::as_const(ids))
        tx.modify<ImageObject>(id, [&keys, id](ImageObject& o) { o.setKey(keys.value(id)); });
    tx.commit();
    return int(ids.size());
}

int Editor::pasteTableValues(NodeId id, const QList<QStringList>& rows, int row, int column)
{
    const auto* table = m_doc->findAs<TableObject>(id);
    if (!table || isLocked(id) || rows.isEmpty())
        return 0;
    int written = 0;
    Transaction tx(*m_doc, tr("Werte einfügen"));
    tx.modify<TableObject>(id, [&](TableObject& t) { written = t.pasteValues(rows, row, column); });
    tx.commit();
    return written;
}

void Editor::expandImage(NodeId id, const QImage& pixels, const QMarginsF& margins, const QString& label)
{
    const auto* image = m_doc->findAs<ImageObject>(id);
    if (!image || isLocked(id) || pixels.isNull())
        return;
    const QString key = imagepool::addImage(pixels, imagepool::sourceBits(image->key()));
    if (key.isEmpty())
        return;
    const bool plainFrame = !image->isCropped();
    const QPointF shift(margins.left(), margins.top());
    QList<SubPath> frame = image->frame();
    for (SubPath& sp : frame)
        for (CurveNode& n : sp.nodes) {
            n.point += shift;
            n.c1 += shift;
            n.c2 += shift;
        }
    const QSizeF size(image->size().width() + margins.left() + margins.right(), image->size().height() + margins.top() + margins.bottom());
    Transaction tx(*m_doc, label);
    tx.modify<ImageObject>(id, [&](ImageObject& o) {
        o.setKey(key);
        o.setSize(size);
        if (plainFrame)
            o.resetFrame();
        else
            o.setFrame(frame);
        // Neuer Ursprung liegt margins links/oben vom alten: das Original bleibt, wo es war
        o.setTransform(QTransform::fromTranslate(-shift.x(), -shift.y()) * o.transform());
    });
    tx.commit();
}

QList<const TextObject*> Editor::selectedTexts() const
{
    QList<const TextObject*> list;
    for (const DrawObject* o : selectedObjects()) {
        const auto* t = node_cast<TextObject>(o);
        if (t && t->isFollower())
            t = m_doc->findAs<TextObject>(t->chainHead());
        if (t && !list.contains(t))
            list << t;
    }
    return list;
}

void Editor::closeTextChains(Transaction& tx, const QList<NodeId>& removed) const
{
    // Alle Textrahmen in den gelöschten Teilbäumen
    QSet<NodeId> gone;
    std::function<void(const Node*)> collect = [&](const Node* n) {
        gone.insert(n->id());
        for (int i = 0; i < n->childCount(); ++i)
            collect(n->child(i));
    };
    for (NodeId id : removed) {
        if (const Node* n = m_doc->find(id))
            collect(n);
    }
    QSet<NodeId> done;
    for (NodeId id : std::as_const(gone)) {
        const auto* t = m_doc->findAs<TextObject>(id);
        if (!t || t->chain().isEmpty() || done.contains(t->chainHead()))
            continue;
        const QList<NodeId> chain = t->chain();
        done.insert(chain.first());
        QList<NodeId> survivors;
        for (NodeId member : chain) {
            if (!gone.contains(member))
                survivors << member;
        }
        if (survivors.isEmpty())
            continue;
        const auto* head = m_doc->findAs<TextObject>(chain.first());
        for (int i = 0; i < survivors.size(); ++i) {
            const NodeId next = i + 1 < survivors.size() ? survivors[i + 1] : 0;
            const bool newHead = i == 0 && survivors[0] != chain.first();
            const auto* member = m_doc->findAs<TextObject>(survivors[i]);
            if (member->nextFrame() == next && !newHead)
                continue;
            tx.modify<TextObject>(survivors[i], [&](TextObject& o) {
                o.setNextFrame(next);
                if (newHead) {
                    o.setParagraphs(head->paragraphs());
                    o.setHyphenate(head->hyphenate());
                }
            });
        }
    }
}

void Editor::detachConnectors(Transaction& tx, const QList<NodeId>& removed) const
{
    QSet<NodeId> gone;
    std::function<void(const Node*)> collect = [&](const Node* n) {
        gone.insert(n->id());
        for (int i = 0; i < n->childCount(); ++i)
            collect(n->child(i));
    };
    for (NodeId id : removed)
        if (const Node* n = m_doc->find(id))
            collect(n);
    for (const DrawObject* o : pickableObjects()) {
        const auto* c = node_cast<ConnectorObject>(o);
        if (!c || gone.contains(c->id()) || !(gone.contains(c->start().target) || gone.contains(c->end().target)))
            continue;
        // Lage der Enden jetzt festhalten
        const QPainterPath path = c->path();
        ConnectorObject::End a = c->start();
        ConnectorObject::End b = c->end();
        if (gone.contains(a.target)) {
            a.point = path.elementCount() ? QPointF(path.elementAt(0)) : a.point;
            a.target = 0;
        }
        if (gone.contains(b.target)) {
            b.point = path.elementCount() ? QPointF(path.elementAt(path.elementCount() - 1)) : b.point;
            b.target = 0;
        }
        tx.modify<ConnectorObject>(c->id(), [a, b](ConnectorObject& x) { x.setEnds(a, b); });
    }
}

bool Editor::canBreakConnectors() const
{
    for (const DrawObject* o : selectedObjects())
        if (const auto* c = node_cast<ConnectorObject>(o); c && c->isAttached())
            return true;
    return false;
}

void Editor::breakConnectors()
{
    Transaction tx(*m_doc, tr("Verbindung trennen"));
    for (const DrawObject* o : selectedObjects()) {
        const auto* c = node_cast<ConnectorObject>(o);
        if (!c || !c->isAttached() || isLocked(c->id()))
            continue;
        const QPainterPath path = c->path();
        ConnectorObject::End a = c->start();
        ConnectorObject::End b = c->end();
        a.point = QPointF(path.elementAt(0));
        b.point = QPointF(path.elementAt(path.elementCount() - 1));
        a.target = 0;
        b.target = 0;
        tx.modify<ConnectorObject>(c->id(), [a, b](ConnectorObject& x) { x.setEnds(a, b); });
    }
    if (!tx.isEmpty())
        tx.commit();
}

bool Editor::canLinkTextFrame(NodeId from, NodeId to) const
{
    const auto* a = m_doc->findAs<TextObject>(from);
    const auto* b = m_doc->findAs<TextObject>(to);
    if (!a || !b || a == b || a->kind() != TextObject::Kind::Paragraph || b->kind() != TextObject::Kind::Paragraph)
        return false;
    if (isLocked(from) || isLocked(to) || b->isFollower() || a->chain().contains(to))
        return false;
    return a->nextFrame() == 0;
}

bool Editor::linkTextFrame(NodeId from, NodeId to)
{
    if (!canLinkTextFrame(from, to))
        return false;
    const auto* a = m_doc->findAs<TextObject>(from);
    const auto* b = m_doc->findAs<TextObject>(to);
    const NodeId headId = a->chainHead();
    const auto* head = m_doc->findAs<TextObject>(headId);
    Transaction tx(*m_doc, tr("Text verknüpfen"));
    if (!b->isEmpty()) {
        // Eigener Text des Zielrahmens kommt ans Ende des Kettentextes
        QList<TextParagraph> story = head->isEmpty() ? QList<TextParagraph>() : head->paragraphs();
        story << b->paragraphs();
        tx.modify<TextObject>(headId, [&story](TextObject& o) { o.setParagraphs(story); });
        tx.modify<TextObject>(to, [](TextObject& o) { o.setParagraphs({}); });
    }
    tx.modify<TextObject>(from, [to](TextObject& o) { o.setNextFrame(to); });
    tx.commit();
    return true;
}

NodeId Editor::linkNewTextFrame(NodeId from, const QRectF& rect)
{
    const auto* a = m_doc->findAs<TextObject>(from);
    const NodeId layer = activeLayer();
    if (!a || a->kind() != TextObject::Kind::Paragraph || a->nextFrame() != 0 || isLocked(from) || layer == InvalidNodeId
        || rect.isEmpty())
        return InvalidNodeId;
    auto frame = std::make_unique<TextObject>(TextObject::Kind::Paragraph, rect.size());
    frame->setTransform(QTransform::fromTranslate(rect.left(), rect.top()));
    frame->setStyle(a->style());
    Transaction tx(*m_doc, tr("Text verknüpfen"));
    const NodeId id = tx.insert(layer, -1, std::move(frame));
    tx.modify<TextObject>(from, [id](TextObject& o) { o.setNextFrame(id); });
    tx.commit();
    setSelection({id});
    return id;
}

bool Editor::canLinkSelectedTextFrames() const
{
    QList<NodeId> frames;
    for (const DrawObject* o : selectedObjects()) {
        if (const auto* t = node_cast<TextObject>(o); t && t->kind() == TextObject::Kind::Paragraph)
            frames << t->id();
    }
    for (int i = 0; i + 1 < frames.size(); ++i) {
        if (canLinkTextFrame(frames[i], frames[i + 1]))
            return true;
    }
    return false;
}

void Editor::linkSelectedTextFrames()
{
    QList<NodeId> frames;
    for (const DrawObject* o : selectedObjects()) {
        if (const auto* t = node_cast<TextObject>(o); t && t->kind() == TextObject::Kind::Paragraph)
            frames << t->id();
    }
    // Jedes Paar einzeln; ans Ende der bisherigen Kette des Vorgängers, damit die Reihenfolge stimmt
    for (int i = 0; i + 1 < frames.size(); ++i) {
        const auto* a = m_doc->findAs<TextObject>(frames[i]);
        const NodeId last = a && !a->chain().isEmpty() ? a->chain().last() : frames[i];
        linkTextFrame(last, frames[i + 1]);
    }
}

bool Editor::canUnlinkSelectedTextFrames() const
{
    for (const DrawObject* o : selectedObjects()) {
        if (const auto* t = node_cast<TextObject>(o); t && !t->chain().isEmpty())
            return true;
    }
    return false;
}

void Editor::unlinkSelectedTextFrames()
{
    QList<NodeId> heads;
    for (const DrawObject* o : selectedObjects()) {
        if (const auto* t = node_cast<TextObject>(o); t && !t->chain().isEmpty() && !heads.contains(t->chainHead()))
            heads << t->chainHead();
    }
    if (heads.isEmpty())
        return;
    Transaction tx(*m_doc, tr("Verknüpfung aufheben"));
    for (NodeId headId : heads) {
        const auto* head = m_doc->findAs<TextObject>(headId);
        const QList<NodeId> chain = head->chain();
        const QList<QList<TextParagraph>> parts = head->paragraphsByFrame();
        for (int i = 0; i < chain.size() && i < parts.size(); ++i) {
            const QList<TextParagraph> part = parts[i];
            const bool hyphenate = head->hyphenate();
            tx.modify<TextObject>(chain[i], [&part, hyphenate](TextObject& o) {
                o.setNextFrame(0);
                o.setParagraphs(part);
                o.setHyphenate(hyphenate);
            });
        }
    }
    tx.commit();
}

void Editor::applyTextFormat(const std::function<void(CharFormat&)>& fn, const QString& label)
{
    Transaction tx(*m_doc, label);
    for (const TextObject* t : selectedTexts()) {
        if (!isLocked(t->id()))
            tx.modify<TextObject>(t->id(), [&fn](TextObject& o) { o.applyToAll(fn); });
    }
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::applyParagraphFormat(const std::function<void(TextParagraph&)>& fn, const QString& label)
{
    Transaction tx(*m_doc, label);
    for (const TextObject* t : selectedTexts()) {
        if (!isLocked(t->id()))
            tx.modify<TextObject>(t->id(), [&fn](TextObject& o) { o.applyToParagraphs(fn); });
    }
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::setTextColumns(int count, double gutterMm)
{
    Transaction tx(*m_doc, tr("Spalten"));
    for (const TextObject* t : selectedTexts()) {
        if (!isLocked(t->id()) && t->kind() == TextObject::Kind::Paragraph)
            tx.modify<TextObject>(t->id(), [count, gutterMm](TextObject& o) { o.setColumns(count, gutterMm); });
    }
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::setTextWrap(DrawObject::TextWrap wrap, double offsetMm)
{
    Transaction tx(*m_doc, tr("Textumfluss"));
    for (const DrawObject* o : selectedObjects()) {
        if (!isLocked(o->id()))
            tx.modify<DrawObject>(o->id(), [wrap, offsetMm](DrawObject& d) { d.setTextWrap(wrap, offsetMm); });
    }
    if (!tx.isEmpty())
        tx.commit();
}

namespace {
// Hängt das Objekt an irgendeinem Stil? (spart das Durchrechnen aller übrigen)
bool usesStyles(const DrawObject& o)
{
    if (!o.objectStyle().isEmpty() || !o.fillColorStyle().isEmpty() || !o.strokeColorStyle().isEmpty())
        return true;
    if (const auto* t = dynamic_cast<const TextObject*>(&o))
        for (const TextParagraph& p : t->paragraphs()) {
            if (!p.style.isEmpty())
                return true;
            for (const TextRun& r : p.runs)
                if (!r.format.style.isEmpty() || !r.format.colorStyle.isEmpty())
                    return true;
        }
    return false;
}
} // namespace

StyleSheet Editor::styles() const
{
    return m_doc->styles();
}

void Editor::setPaletteColors(const QList<Color>& requested, const QString& label)
{
    // Gesperrte CI-Farben bleiben in der Palette (ROKA 07.12.)
    QList<Color> colors = requested;
    if (const ci::Link link = ciLink(); !link.isEmpty()) {
        QStringList kept;
        for (const ci::ResolvedElement& r : link.elements)
            if (const std::optional<Color> c = r.element.color(); c && r.element.locked && !colors.contains(*c)) {
                colors << *c;
                kept << r.element.name;
            }
        if (!kept.isEmpty())
            emit ciRefused(tr("«%1» ist gesperrt durch CI «%2» und bleibt in der Palette.").arg(kept.join(QStringLiteral("», «")), link.name));
    }
    if (colors == m_doc->paletteColors())
        return;
    QJsonArray json;
    for (const Color& c : colors)
        json.append(c.toHex());
    Transaction tx(*m_doc, label);
    tx.modify<Page>(m_doc->masterPage().id(), [&json](Page& p) {
        QJsonObject o = p.options();
        if (json.isEmpty())
            o.remove(QStringLiteral("palette"));
        else
            o[QStringLiteral("palette")] = json;
        p.setOptions(o);
    });
    tx.commit();
}

void Editor::setStyles(const StyleSheet& requested, const QString& label)
{
    // Gesperrte CI-Stile lassen sich nicht ändern oder löschen (ROKA 07.12.)
    StyleSheet sheet = requested;
    if (QString refused; enforceCiLocks(sheet, &refused))
        emit ciRefused(refused);
    sheet.syncColors(); // Stilfarben mit Farbstil folgen ihm (ROKA 08.12.)
    Transaction tx(*m_doc, label);
    const QJsonObject json = sheet.toJson();
    tx.modify<Page>(m_doc->masterPage().id(), [&json](Page& p) {
        QJsonObject o = p.options();
        if (json.isEmpty())
            o.remove(QStringLiteral("styles"));
        else
            o[QStringLiteral("styles")] = json;
        p.setOptions(o);
    });
    // Alles, was an einem Stil hängt, bekommt dessen Werte
    for (const DrawObject* o : m_doc->allObjects()) {
        if (!usesStyles(*o))
            continue;
        std::unique_ptr<Node> probe = serial::fromJson(serial::toJson(*o));
        auto* copy = dynamic_cast<DrawObject*>(probe.get());
        if (copy && sheet.restyle(*copy))
            tx.modify<DrawObject>(o->id(), [&sheet](DrawObject& d) { sheet.restyle(d); });
    }
    tx.commit();
}

bool Editor::defineStyleFromSelection(const QString& kind, const QString& name)
{
    if (QString by; isStyleCiLocked(kind, name, &by)) {
        emit ciRefused(tr("Der Stil «%1» ist gesperrt durch CI «%2».").arg(name, by));
        return false;
    }
    const QList<const DrawObject*> selection = selectedObjects();
    if (selection.isEmpty() || name.trimmed().isEmpty())
        return false;
    StyleSheet sheet = styles();
    const DrawObject* first = selection.first();
    const auto* text = dynamic_cast<const TextObject*>(first);
    auto put = [](auto& list, auto item) {
        for (auto& s : list)
            if (s.name == item.name) {
                s = item;
                return;
            }
        list << item;
    };
    if (kind == QLatin1String("paragraph") || kind == QLatin1String("character")) {
        if (!text || text->paragraphs().isEmpty())
            return false;
        const TextParagraph& p = text->paragraphs().first();
        CharFormat chars = p.runs.isEmpty() ? CharFormat() : p.runs.first().format;
        chars.style.clear();
        if (kind == QLatin1String("paragraph")) {
            TextParagraph layout = p;
            layout.runs.clear();
            layout.style.clear();
            put(sheet.paragraphs, ParagraphStyle{name, chars, layout});
        } else {
            put(sheet.characters, CharacterStyle{name, chars});
        }
    } else if (kind == QLatin1String("object")) {
        put(sheet.objects, ObjectStyle{name, first->style()});
    } else {
        return false;
    }
    setStyles(sheet, tr("Stil festlegen"));
    applyStyle(kind, name);
    return true;
}

void Editor::defineColorStyle(const QString& name, const Color& color)
{
    if (QString by; isStyleCiLocked(QStringLiteral("color"), name, &by)) {
        emit ciRefused(tr("Die Farbe «%1» ist gesperrt durch CI «%2».").arg(name, by));
        return;
    }
    if (refuseCiColor(color))
        return;
    StyleSheet sheet = styles();
    for (ColorStyle& c : sheet.colors)
        if (c.name == name) {
            c.color = color;
            setStyles(sheet, tr("Farbstil ändern"));
            return;
        }
    sheet.colors << ColorStyle{name, color};
    setStyles(sheet, tr("Farbstil anlegen"));
}

void Editor::applyStyle(const QString& kind, const QString& name, bool fill)
{
    const StyleSheet sheet = styles();
    Transaction tx(*m_doc, tr("Stil zuweisen"));
    for (const DrawObject* o : selectedObjects()) {
        if (isLocked(o->id()))
            continue;
        // Abzeichen und Sticker: die Farbe als Wert auf die Teile in der Hauptfarbe (ein Verweis färbte alles)
        if (const auto* group = node_cast<GroupObject>(o); group && group->accent() && kind == QLatin1String("color") && fill) {
            if (const ColorStyle* c = sheet.color(name)) {
                tx.modifySubtree<GroupObject>(o->id(), [c](GroupObject& g) { g.recolorAccent(c->color); });
                continue;
            }
        }
        tx.modify<DrawObject>(o->id(), [&](DrawObject& d) {
            if (kind == QLatin1String("object")) {
                d.setObjectStyle(name);
            } else if (kind == QLatin1String("color")) {
                if (fill)
                    d.setFillColorStyle(name);
                else
                    d.setStrokeColorStyle(name);
            } else if (auto* t = dynamic_cast<TextObject*>(&d)) {
                t->applyToParagraphs([&](TextParagraph& p) {
                    if (kind == QLatin1String("paragraph")) {
                        p.style = name;
                    } else {
                        for (TextRun& r : p.runs)
                            r.format.style = name;
                    }
                });
            }
            sheet.restyle(d);
        });
    }
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::renameStyle(const QString& kind, const QString& from, const QString& to)
{
    if (from == to || to.trimmed().isEmpty())
        return;
    if (QString by; isStyleCiLocked(kind, from, &by)) {
        emit ciRefused(tr("Der Stil «%1» ist gesperrt durch CI «%2».").arg(from, by));
        return;
    }
    StyleSheet sheet = styles();
    auto rename = [&](auto& list) {
        for (auto& s : list)
            if (s.name == from)
                s.name = to;
    };
    if (kind == QLatin1String("paragraph"))
        rename(sheet.paragraphs);
    else if (kind == QLatin1String("character"))
        rename(sheet.characters);
    else if (kind == QLatin1String("object"))
        rename(sheet.objects);
    else {
        rename(sheet.colors);
        sheet.renameColorReferences(from, to);
    }
    Transaction tx(*m_doc, tr("Stil umbenennen"));
    const QJsonObject json = sheet.toJson();
    tx.modify<Page>(m_doc->masterPage().id(), [&json](Page& p) {
        QJsonObject o = p.options();
        o[QStringLiteral("styles")] = json;
        p.setOptions(o);
    });
    for (const DrawObject* o : m_doc->allObjects()) {
        if (!usesStyles(*o))
            continue;
        std::unique_ptr<Node> probe = serial::fromJson(serial::toJson(*o));
        auto* copy = dynamic_cast<DrawObject*>(probe.get());
        if (copy && StyleSheet::renameReferences(*copy, kind, from, to))
            tx.modify<DrawObject>(o->id(), [&](DrawObject& d) { StyleSheet::renameReferences(d, kind, from, to); });
    }
    tx.commit();
}

void Editor::deleteStyle(const QString& kind, const QString& name)
{
    if (QString by; isStyleCiLocked(kind, name, &by)) {
        emit ciRefused(tr("Der Stil «%1» ist gesperrt durch CI «%2».").arg(name, by));
        return;
    }
    StyleSheet sheet = styles();
    auto drop = [&](auto& list) {
        list.erase(std::remove_if(list.begin(), list.end(), [&](const auto& s) { return s.name == name; }), list.end());
    };
    if (kind == QLatin1String("paragraph"))
        drop(sheet.paragraphs);
    else if (kind == QLatin1String("character"))
        drop(sheet.characters);
    else if (kind == QLatin1String("object"))
        drop(sheet.objects);
    else {
        drop(sheet.colors);
        sheet.renameColorReferences(name, QString()); // Stile behalten den Wert
    }
    Transaction tx(*m_doc, tr("Stil löschen"));
    const QJsonObject json = sheet.toJson();
    tx.modify<Page>(m_doc->masterPage().id(), [&json](Page& p) {
        QJsonObject o = p.options();
        o[QStringLiteral("styles")] = json;
        p.setOptions(o);
    });
    // Verweise lösen, die Werte bleiben am Objekt
    for (const DrawObject* o : m_doc->allObjects()) {
        if (!usesStyles(*o))
            continue;
        std::unique_ptr<Node> probe = serial::fromJson(serial::toJson(*o));
        auto* copy = dynamic_cast<DrawObject*>(probe.get());
        if (copy && StyleSheet::renameReferences(*copy, kind, name, QString()))
            tx.modify<DrawObject>(o->id(), [&](DrawObject& d) { StyleSheet::renameReferences(d, kind, name, QString()); });
    }
    tx.commit();
}

void Editor::setTextAlignment(TextParagraph::Align align)
{
    Transaction tx(*m_doc, tr("Ausrichtung"));
    for (const TextObject* t : selectedTexts()) {
        if (!isLocked(t->id()))
            tx.modify<TextObject>(t->id(), [align](TextObject& o) { o.setAlignment(align); });
    }
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::setTextHyphenation(bool on)
{
    Transaction tx(*m_doc, tr("Silbentrennung"));
    for (const TextObject* t : selectedTexts()) {
        if (!isLocked(t->id()) && t->kind() == TextObject::Kind::Paragraph && t->hyphenate() != on)
            tx.modify<TextObject>(t->id(), [on](TextObject& o) { o.setHyphenate(on); });
    }
    if (!tx.isEmpty())
        tx.commit();
}

void Editor::setTextBaselineGrid(bool on)
{
    QList<NodeId> frames;
    for (const TextObject* t : selectedTexts()) {
        const QList<NodeId> chain = t->chain();
        frames << (chain.isEmpty() ? QList<NodeId>{t->id()} : chain);
    }
    setTextBaselineGrid(frames, on);
}

void Editor::setTextBaselineGrid(const QList<NodeId>& frames, bool on)
{
    Transaction tx(*m_doc, tr("Am Grundlinienraster ausrichten"));
    for (NodeId id : frames) {
        const auto* t = m_doc->findAs<TextObject>(id);
        if (t && !isLocked(id) && t->kind() == TextObject::Kind::Paragraph && t->followsBaselineGrid() != on)
            tx.modify<TextObject>(id, [on](TextObject& o) { o.setFollowsBaselineGrid(on); });
    }
    if (!tx.isEmpty())
        tx.commit();
}

bool Editor::canConvertSelectionToCurves() const
{
    for (const DrawObject* o : selectedObjects()) {
        const auto* curve = node_cast<CurveObject>(o);
        if ((!curve || curve->media().isActive()) && !node_cast<GroupObject>(o))
            return true;
    }
    return false;
}

namespace {

// Diagramm in Kurven: je Fläche bzw. Linie eine Kurve in ihrer Farbe, je Beschriftung ein Grafiktext an der Stelle der
// Glyphen (bleibt als Text bearbeitbar)
void chartToGroup(Transaction& tx, NodeId group, const ChartObject& c)
{
    const ChartObject::Drawing& d = c.drawing();
    const QTransform t = c.transform();
    for (const ChartObject::Shape& s : d.shapes) {
        std::unique_ptr<CurveObject> curve = CurveObject::fromPath(s.path);
        if (!curve || curve->subPaths().isEmpty())
            continue;
        curve->setTransform(t);
        Style style;
        style.fill = s.fill ? Fill::solid(*s.fill) : Fill::none();
        style.stroke.reset();
        if (s.stroke && s.width > 0.0) {
            style.stroke = s.stroke;
            style.strokeWidth = s.width;
            style.cap = s.round ? Style::Cap::Round : Style::Cap::Flat;
            style.join = s.round ? Style::Join::Round : Style::Join::Miter;
        }
        curve->setStyle(style);
        tx.insert(group, -1, std::move(curve));
    }
    const QString family = c.fontFamily().isEmpty() ? CharFormat().family : c.fontFamily();
    for (qsizetype i = 0; i < d.labels.size() && i < d.texts.size(); ++i) {
        const ChartObject::Label& l = d.labels[i];
        auto text = std::make_unique<TextObject>(TextObject::Kind::Artistic);
        text->setPlainText(l.text, CharFormat(family, l.sizePt, l.bold, false, false, l.color));
        Style style;
        style.fill = Fill::solid(l.color);
        style.stroke.reset();
        text->setStyle(style);
        // Genau auf die Glyphen des Diagramms schieben
        QRectF have;
        for (const TextObject::Piece& piece : text->pieces())
            have = have.united(piece.path.boundingRect());
        const QRectF want = d.texts[i].path.boundingRect();
        const QPointF shift = have.isValid() && want.isValid() ? want.topLeft() - have.topLeft() : l.origin;
        text->setTransform(QTransform::fromTranslate(shift.x(), shift.y()) * t);
        text->setName(l.text);
        tx.insert(group, -1, std::move(text));
    }
}

} // namespace

void Editor::convertSelectionToCurves()
{
    const QList<NodeId> ids = topLevelSelection();
    Transaction tx(*m_doc, tr("In Kurven konvertieren"));
    QList<NodeId> result;
    for (NodeId id : ids) {
        const DrawObject* o = m_doc->findAs<DrawObject>(id);
        // Live-Pfadeffekte werden dauerhaft: Kurve aus dem Ergebnis, übrige Effekte bleiben
        if (o && o->hasPathEffects() && !node_cast<GroupObject>(o) && !node_cast<TextObject>(o)) {
            std::unique_ptr<CurveObject> curve = CurveObject::fromPath(o->path());
            if (curve) {
                curve->setStyle(o->style());
                curve->copyEffects(*o);
                curve->setPathEffects({});
                curve->setName(o->name());
                curve->setHyperlink(o->hyperlink());
                curve->setAltText(o->altText());
                const NodeId parent = o->parent()->id();
                const int index = o->indexInParent();
                tx.remove(id);
                result.append(tx.insert(parent, index, std::move(curve)));
                continue;
            }
        }
        const auto* existing = node_cast<CurveObject>(o);
        if (!o || (existing && !existing->media().isActive()) || node_cast<GroupObject>(o)) {
            result.append(id);
            continue;
        }
        const NodeId parent = o->parent()->id();
        const int index = o->indexInParent();
        if (const auto* chartObject = node_cast<ChartObject>(o)) {
            // Diagramm: eine gewöhnliche Gruppe aus Formen und Texten (Effekte wie Transparenz gehen an die Gruppe)
            auto group = std::make_unique<GroupObject>();
            group->copyEffects(*o);
            group->setName(o->name().isEmpty() ? tr("Diagramm") : o->name());
            group->setHyperlink(o->hyperlink());
            group->setAltText(o->altText());
            // Kopie zuerst: nach tx.remove gibt es das Diagramm nicht mehr
            const std::unique_ptr<Node> copy = serial::fromJson(serial::toJson(*chartObject));
            tx.remove(id);
            const NodeId groupId = tx.insert(parent, index, std::move(group));
            if (const auto* kept = node_cast<ChartObject>(copy.get()))
                chartToGroup(tx, groupId, *kept);
            result.append(groupId);
            continue;
        }
        if (o->blurRamp().isActive() && !node_cast<ImageObject>(o)) {
            // Unschärfe wird dauerhaft: Gruppe aus Stufenkonturen (bake::blurToContours)
            QList<bake::Part> parts;
            if (const auto* text = node_cast<TextObject>(o)) {
                for (const TextObject::Piece& piece : text->shownPieces()) {
                    const Fill fill = piece.color ? Fill::solid(*piece.color) : text->style().fill;
                    if (!fill.isNone())
                        parts << bake::Part{text->transform().map(piece.path), fill};
                }
            } else {
                const Style& s = o->style();
                if (!s.fill.isNone())
                    parts << bake::Part{o->path(), s.fill};
                if (s.stroke) {
                    QPainterPathStroker stroker;
                    stroker.setWidth(std::max(0.01, s.strokeWidth));
                    stroker.setJoinStyle(Qt::MiterJoin);
                    parts << bake::Part{stroker.createStroke(o->path()), Fill::solid(*s.stroke)};
                }
            }
            QGuiApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
            std::unique_ptr<GroupObject> group =
                bake::blurToContours(parts, o->blurRamp(), o->transform(), o->localPath().boundingRect(),
                                     m_shapeDefaults.blurSteps, m_shapeDefaults.blurBands);
            QGuiApplication::restoreOverrideCursor();
            if (group) {
                group->setEffect(Effect::Transparency, o->transparency());
                group->setName(o->name());
            }
            tx.remove(id); // erst jetzt: danach gibt es o nicht mehr
            if (group)
                result.append(tx.insert(parent, index, std::move(group)));
            continue;
        }
        if (const auto* text = node_cast<TextObject>(o)) {
            // Text: je Farbe eine Kurve; mehrere Farben ergeben eine Gruppe
            // Alles Nötige vor dem Entfernen kopieren: danach gibt es das Textobjekt nicht mehr
            const QTransform textTransform = text->transform();
            const Style textStyle = text->style();
            const Ramp textBlur = text->blurRamp();
            const Ramp textAlpha = text->transparency();
            const bool shaped = text->hasEnvelope();
            auto curveFor = [&](const TextObject::Piece& piece) {
                // Kurven füllen gerade-ungerade: überlappende Konturen (variable Schriften) erst vereinigen
                const QPainterPath glyphs = pathops::withoutOverlaps(piece.path, 0.002); // mm
                std::unique_ptr<CurveObject> c = shaped ? std::make_unique<CurveObject>(pathops::fitPath(glyphs))
                                                        : CurveObject::fromPath(glyphs);
                c->setTransform(textTransform);
                Style s = textStyle;
                if (piece.color)
                    s.fill = Fill::solid(*piece.color);
                c->setStyle(s);
                c->setEffect(Effect::Blur, textBlur);
                c->setEffect(Effect::Transparency, textAlpha);
                return c;
            };
            const QList<TextObject::Piece> pieces = text->shownPieces();
            tx.remove(id);
            if (pieces.size() == 1) {
                result.append(tx.insert(parent, index, curveFor(pieces.first())));
            } else if (pieces.size() > 1) {
                const NodeId group = tx.insert(parent, index, std::make_unique<GroupObject>());
                for (const TextObject::Piece& piece : pieces)
                    tx.insert(group, -1, curveFor(piece));
                result.append(group);
            }
            continue;
        }
        if (existing && existing->media().hasPieces()) {
            // Sprühdose und Pinsel: jedes Teil eine Kurve in seiner Farbe, zusammen eine Gruppe
            std::unique_ptr<GroupObject> group = mediaPiecesGroup(*existing);
            tx.remove(id);
            result.append(tx.insert(parent, index, std::move(group)));
            continue;
        }
        // Gleiche Grundform, Lage, Füllung, Kontur und Unschärfe; nur der Typ wechselt.
        // Künstlerische Medien werden aufgebrochen: der Umriss des Strichs wird zur Kurve.
        // Eine Hülle wird dabei dauerhaft: die Kurve bekommt die verformte Form
        std::unique_ptr<CurveObject> curve;
        if (o->hasEnvelope()) {
            const QPainterPath shaped = o->enveloped(o->localPath());
            curve = std::make_unique<CurveObject>(pathops::fitPath(shaped));
        } else {
            curve = existing ? std::make_unique<CurveObject>(pathops::fitRegion(o->localPath(), 0.02))
                             : CurveObject::fromPath(o->localPath());
        }
        curve->setTransform(o->transform());
        curve->setStyle(o->style());
        curve->copyEffects(*o);
        curve->setEnvelopes({});
        curve->setName(o->name());
        curve->setHyperlink(o->hyperlink());
        curve->setAltText(o->altText());
        tx.remove(id);
        result.append(tx.insert(parent, index, std::move(curve)));
    }
    if (tx.isEmpty())
        return;
    tx.commit();
    setSelection(result);
}

void Editor::setObjectFill(NodeId id, const Fill& fill, const QString& label)
{
    const DrawObject* o = m_doc->findAs<DrawObject>(id);
    if (!o || o->style().fill == fill || refuseCiFill(fill))
        return;
    Transaction tx(*m_doc, label);
    tx.modifySubtree<DrawObject>(id, [&fill](DrawObject& obj) {
        Style s = obj.style();
        s.fill = fill;
        obj.setStyle(s);
    });
    tx.commit();
}

QSizeF Editor::selectionLocalSize() const
{
    const QList<const DrawObject*> objects = selectedObjects();
    return objects.isEmpty() ? QSizeF(1, 1) : objects.first()->localPath().boundingRect().size();
}

void Editor::setSelectionStroke(std::optional<Color> color)
{
    if (refuseCiColor(color))
        return;
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty()) {
        m_defaultStyle.stroke = color;
        return;
    }
    remember(tr("Kontur"), [this, color] { setSelectionStroke(color); });
    Transaction tx(*m_doc, tr("Kontur"));
    for (NodeId id : ids) {
        tx.modifySubtree<DrawObject>(id, [&color](DrawObject& o) {
            o.editStyle([&](Style& s) { s.stroke = color; });
        });
    }
    tx.commit();
}

void Editor::moveSelectionToMaster()
{
    const NodeId layer = topEditableLayer(m_doc->masterPage());
    const QList<NodeId> ids = topLevelSelection();
    if (layer == InvalidNodeId || ids.isEmpty())
        return;
    Transaction tx(*m_doc, tr("Auf Masterseite verschieben"));
    for (NodeId id : ids)
        tx.move(id, layer, -1);
    tx.commit();
}

const Layer* Editor::desktopLayer() const
{
    const Page& master = m_doc->masterPage();
    const Layer* desktop = nullptr;
    for (int i = 0; i < master.childCount(); ++i)
        if (auto* l = node_cast<Layer>(master.child(i)); l && l->name() == desktopLayerName())
            desktop = l;
    return desktop;
}

void Editor::shiftDesktop(double dx)
{
    const Layer* desktop = desktopLayer();
    if (!desktop || desktop->childCount() == 0 || std::abs(dx) < 1e-9)
        return;
    // Gehört zur Ansicht (Ursprung der Doppelseite), darum kein Rückgängig-Schritt
    const QTransform m = QTransform::fromTranslate(dx, 0);
    Transaction tx(*m_doc, tr("Arbeitsfläche"));
    for (int i = 0; i < desktop->childCount(); ++i)
        if (node_cast<DrawObject>(desktop->child(i)))
            tx.modifySubtree<DrawObject>(desktop->child(i)->id(), [&m](DrawObject& o) { o.applyTransform(m); });
    tx.commitWithoutUndo();
}

bool Editor::relocateSelectionForDesktop(const QString& label, const QRectF& keep)
{
    const QRectF pageRect = keep.isValid() ? keep : QRectF(QPointF(0, 0), currentPage().size());
    const Page& master = m_doc->masterPage();
    const Layer* desktop = desktopLayer();
    QList<NodeId> toDesktop, toPage;
    for (NodeId id : topLevelSelection()) {
        const auto* o = m_doc->findAs<DrawObject>(id);
        if (!o || isLocked(id) || !node_cast<Layer>(o->parent()))
            continue;
        const bool onDesktop = desktop && o->parent() == desktop;
        const Page* page = m_doc->pageOf(id);
        const bool outside = !o->boundingRect().intersects(pageRect);
        if (outside && !onDesktop && page && !page->master())
            toDesktop << id;
        else if (!outside && onDesktop)
            toPage << id;
    }
    const NodeId pageLayer = activeLayer();
    if (toDesktop.isEmpty() && (toPage.isEmpty() || pageLayer == InvalidNodeId))
        return false;
    Transaction tx(*m_doc, label);
    NodeId desktopId = desktop ? desktop->id() : InvalidNodeId;
    if (!toDesktop.isEmpty() && desktopId == InvalidNodeId) {
        auto layer = std::make_unique<Layer>();
        layer->setName(desktopLayerName());
        layer->setPrintable(false);
        desktopId = tx.insert(master.id(), -1, std::move(layer));
    }
    for (NodeId id : std::as_const(toDesktop))
        tx.move(id, desktopId, -1);
    if (pageLayer != InvalidNodeId)
        for (NodeId id : std::as_const(toPage))
            tx.move(id, pageLayer, -1);
    tx.commit();
    return true;
}

void Editor::moveSelectionToCurrentPage()
{
    const NodeId layer = activeLayer();
    const QList<NodeId> ids = topLevelSelection();
    if (layer == InvalidNodeId || ids.isEmpty())
        return;
    Transaction tx(*m_doc, tr("Auf Seite verschieben"));
    for (NodeId id : ids)
        tx.move(id, layer, -1);
    tx.commit();
}

void Editor::insertPage(int index)
{
    index = std::clamp(index, 0, m_doc->pageCount());
    Transaction tx(*m_doc, tr("Seite einfügen"));
    // +1: Kind 0 der Wurzel ist die Masterseite; die Originalseiten stehen vor den Sprachfassungen
    const NodeId page = tx.insert(m_doc->root().id(), index + 1, createPage(currentPage().size(), tr("Ebene 1")));
    doclang::addVariantsFor(tx, *m_doc, {page}); // mehrsprachig: die Seite gibt es in jeder Sprache
    tx.commit();
    setCurrentPageIndex(index);
}

void Editor::deletePage(int index)
{
    if (m_doc->pageCount() <= 1 || index < 0 || index >= m_doc->pageCount())
        return;
    clearSelection();
    Transaction tx(*m_doc, tr("Seite löschen"));
    // In allen Sprachen: erst die Fassungen, dann das Original
    const Page& original = m_doc->originalPage(index);
    for (const Page* v : m_doc->variants(original.id()))
        tx.remove(v->id());
    tx.remove(original.id());
    tx.commit();
    setCurrentPageIndex(std::min(index, m_doc->pageCount() - 1));
}

namespace {

// Seite auf eine neue Grösse; Objekte und Hilfslinien um shift verschieben
void resizePageIn(Transaction& tx, const Page& page, const QSizeF& size, const QPointF& shift)
{
    tx.modify<Page>(page.id(), [&](Page& p) {
        p.setSize(size);
        for (Guide& g : p.guides())
            g.anchor += shift;
    });
    if (shift.isNull())
        return;
    for (int l = 0; l < page.childCount(); ++l) {
        const Node* layer = page.child(l);
        for (int i = 0; i < layer->childCount(); ++i) {
            if (node_cast<DrawObject>(layer->child(i)))
                tx.modifySubtree<DrawObject>(layer->child(i)->id(), [&shift](DrawObject& o) { o.applyTransform(xform::translation(shift)); });
        }
    }
}

} // namespace

void Editor::setPageSize(const QSizeF& size, bool allPages)
{
    if (refuseCiPage())
        return;
    // Etikettendokument: alle Gestaltungen liegen auf demselben Bogen und folgen der Grösse; der Haken rechnet hier nichts zurück
    const labelmodel::Suppress quiet;
    Transaction tx(*m_doc, tr("Seitengrösse"));
    // Wie im klassischen Vorbild wächst bzw. schrumpft die Seite nach allen Seiten gleich: der Inhalt bleibt in der Mitte
    // (ROKA 14.12.2026, Kalender: vorher blieb er oben links)
    auto resize = [&](const Page& page) {
        const QSizeF old = page.size();
        resizePageIn(tx, page, size, QPointF((size.width() - old.width()) / 2, (size.height() - old.height()) / 2));
    };
    // Eine Seite hat in jeder Sprache dieselbe Grösse
    auto resizeEverywhere = [&](const Page& page) {
        const Page& original = m_doc->originalOf(page);
        resize(original);
        for (const Page* v : m_doc->variants(original.id()))
            resize(*v);
    };
    if (allPages) {
        resize(m_doc->masterPage());
        for (int i = 0; i < m_doc->pageCount(); ++i)
            resizeEverywhere(m_doc->page(i));
    } else {
        resizeEverywhere(currentPage());
    }
    labelmodel::resizeDesigns(tx, *m_doc, size);
    tx.commit();
}

void Editor::renamePage(int index, const QString& name)
{
    if (index < 0 || index >= m_doc->pageCount() || m_doc->page(index).name() == name)
        return;
    Transaction tx(*m_doc, tr("Seite umbenennen"));
    tx.modify<Page>(m_doc->page(index).id(), [&name](Page& p) { p.setName(name); });
    tx.commit();
}

void Editor::insertPages(int index, int count)
{
    if (count <= 0)
        return;
    index = std::clamp(index, 0, m_doc->pageCount());
    Transaction tx(*m_doc, count == 1 ? tr("Seite einfügen") : tr("Seiten einfügen"));
    const QSizeF size = currentPage().size();
    QList<NodeId> added;
    for (int i = 0; i < count; ++i)
        added << tx.insert(m_doc->root().id(), index + 1 + i, createPage(size, tr("Ebene 1")));
    doclang::addVariantsFor(tx, *m_doc, added);
    tx.commit();
    setCurrentPageIndex(index);
}

int Editor::duplicatePage(int index, bool withContent, bool after)
{
    if (index < 0 || index >= m_doc->pageCount())
        return -1;
    // Mehrsprachig: das Original samt seinen Fassungen
    const Page& original = m_doc->originalPage(index);
    auto duplicate = [withContent](const Page& source) -> std::unique_ptr<Node> {
        if (withContent)
            return serial::fromJson(serial::toJson(source), serial::Ids::Drop);
        // Nur die Ebenen: Kopie mit leeren Ebenen gleicher Eigenschaften neu aufbauen
        auto empty = std::make_unique<Page>();
        empty->readProperties(serial::properties(source));
        for (int l = 0; l < source.childCount(); ++l) {
            auto layer = std::make_unique<Layer>();
            layer->readProperties(serial::properties(*source.child(l)));
            attachDetachedChild(*empty, std::move(layer));
        }
        return empty;
    };
    std::unique_ptr<Node> copy = duplicate(original);
    if (!copy)
        return -1;
    const int target = after ? index + 1 : index;
    Transaction tx(*m_doc, tr("Seite duplizieren"));
    const NodeId added = tx.insert(m_doc->root().id(), target + 1, std::move(copy));
    for (const Page* v : m_doc->variants(original.id())) {
        std::unique_ptr<Node> variantCopy = duplicate(*v);
        if (auto* page = dynamic_cast<Page*>(variantCopy.get())) {
            page->setVariantOf(added);
            tx.insert(m_doc->root().id(), -1, std::move(variantCopy));
        }
    }
    tx.commit();
    clearSelection();
    setCurrentPageIndex(target);
    return target;
}

void Editor::movePage(int from, int to)
{
    const int count = m_doc->pageCount();
    if (from < 0 || from >= count || to < 0 || to >= count || from == to)
        return;
    const NodeId current = currentPage().id();
    // Verschoben wird das Original; seine Fassungen folgen ihm in jeder Sprache
    const NodeId moved = m_doc->originalPage(from).id();
    Transaction tx(*m_doc, tr("Seite verschieben"));
    // +1: Kind 0 der Wurzel ist die Masterseite
    tx.move(moved, m_doc->root().id(), to + 1);
    // Aktuelle Seite folgt ihrer Seite, bevor das Dokument die Änderung meldet
    const int oldIndex = m_currentPage;
    m_currentPage = std::max(0, m_doc->pageIndex(current));
    tx.commit();
    if (m_currentPage != oldIndex)
        emit currentPageChanged(m_currentPage);
}

void Editor::setLanguage(const QString& code)
{
    if (code == m_doc->activeLanguage())
        return;
    clearSelection();
    if (m_clipEdit != InvalidNodeId) {
        m_clipEdit = InvalidNodeId;
        emit superClipEditChanged(InvalidNodeId);
    }
    m_doc->setActiveLanguage(code);
    syncFieldContext();
    emit currentPageChanged(m_currentPage);
}

bool Editor::addLanguage(const QString& code, const QString& originalCode)
{
    Transaction tx(*m_doc, tr("Sprache hinzufügen: %1").arg(doclang::displayName(code)));
    if (!doclang::addLanguage(tx, *m_doc, code, originalCode)) {
        tx.rollback();
        return false;
    }
    tx.commit();
    setLanguage(code);
    return true;
}

bool Editor::removeLanguage(const QString& code)
{
    if (m_doc->activeLanguage() == code)
        setLanguage(m_doc->originalLanguage());
    Transaction tx(*m_doc, tr("Sprache entfernen: %1").arg(doclang::displayName(code)));
    if (!doclang::removeLanguage(tx, *m_doc, code)) {
        tx.rollback();
        return false;
    }
    tx.commit();
    return true;
}

void Editor::refreshPageVariant(int index, bool translated)
{
    const QString code = m_doc->activeLanguage();
    if (index < 0 || index >= m_doc->originalPageCount() || code == m_doc->originalLanguage())
        return;
    clearSelection();
    Transaction tx(*m_doc, tr("Seite neu aus dem Original"));
    doclang::refreshVariant(tx, *m_doc, m_doc->originalPage(index).id(), code, translated);
    tx.commit();
}

void Editor::applyTranslation(int index, const QString& code, const PageTranslation& translation, bool refreshFirst)
{
    if (code.isEmpty() || index < 0 || index >= m_doc->originalPageCount() || code == m_doc->originalLanguage())
        return;
    clearSelection();
    const NodeId originalId = m_doc->originalPage(index).id();
    Transaction tx(*m_doc, tr("Seite übersetzen: %1").arg(doclang::displayName(code)));
    // Veraltete Fassung: zuerst eine frische Kopie des Originals; die Texte darin haben die Originale als Quelle
    NodeId variantId = InvalidNodeId;
    if (refreshFirst || !m_doc->variant(originalId, code))
        variantId = doclang::refreshVariant(tx, *m_doc, originalId, code, false);
    else
        variantId = m_doc->variant(originalId, code)->id();
    const Page* variant = m_doc->findAs<Page>(variantId);
    if (!variant) {
        tx.rollback();
        return;
    }
    // Die Übersetzung nennt die Objekte der Originalseite (bzw. der Fassung); auf die Fassung abbilden
    QHash<NodeId, NodeId> bySource;
    std::function<void(const Node&)> walk = [&](const Node& n) {
        bySource.insert(n.id(), n.id());
        if (n.sourceId() != InvalidNodeId)
            bySource.insert(n.sourceId(), n.id());
        for (int c = 0; c < n.childCount(); ++c)
            walk(*n.child(c));
    };
    walk(*variant);
    for (auto it = translation.texts.cbegin(); it != translation.texts.cend(); ++it) {
        const NodeId target = bySource.value(it.key(), InvalidNodeId);
        if (!m_doc->findAs<TextObject>(target))
            continue;
        const QList<TextParagraph> paragraphs = it.value();
        tx.modify<TextObject>(target, [&paragraphs](TextObject& t) { t.setParagraphs(paragraphs); });
    }
    for (auto it = translation.cells.cbegin(); it != translation.cells.cend(); ++it) {
        const NodeId target = bySource.value(it.key(), InvalidNodeId);
        if (!m_doc->findAs<TableObject>(target))
            continue;
        const auto cells = it.value();
        tx.modify<TableObject>(target, [&cells](TableObject& table) {
            for (auto c = cells.cbegin(); c != cells.cend(); ++c)
                if (c.key().first < table.rows() && c.key().second < table.columns())
                    table.setCellText(c.key().first, c.key().second, c.value());
        });
    }
    const QString hash = m_doc->contentHash(m_doc->originalPage(index));
    const QJsonObject snapshot = doclang::snapshotOf(m_doc->originalPage(index));
    tx.modify<Page>(variantId, [&hash, &snapshot](Page& p) {
        p.setTranslated(true);
        p.setSourceHash(hash);
        p.setSourceSnapshot(snapshot);
    });
    tx.commit();
}

QList<NodeId> Editor::takeOverSourceChanges(int index, const QString& code)
{
    if (code.isEmpty() || index < 0 || index >= m_doc->originalPageCount() || code == m_doc->originalLanguage())
        return {};
    const Page* variant = m_doc->variant(m_doc->originalPage(index).id(), code);
    if (!variant)
        return {};
    clearSelection();
    Transaction tx(*m_doc, tr("Änderungen aus dem Original übernehmen"));
    const QList<NodeId> ids = doclang::applySourceChanges(tx, *m_doc, *variant);
    tx.commit();
    return ids;
}

bool Editor::isPageLandscape(int index) const
{
    if (index < 0 || index >= m_doc->pageCount())
        return false;
    const QSizeF s = m_doc->page(index).size();
    return s.width() > s.height();
}

void Editor::setPageOrientation(int index, bool landscape)
{
    if (index < 0 || index >= m_doc->pageCount() || isPageLandscape(index) == landscape || refuseCiPage())
        return;
    const QSizeF s = m_doc->page(index).size();
    if (std::abs(s.width() - s.height()) < 1e-9)
        return;
    Transaction tx(*m_doc, tr("Seitenausrichtung"));
    tx.modify<Page>(m_doc->page(index).id(), [&s](Page& p) { p.setSize(s.transposed()); });
    tx.commit();
}

bool Editor::moveObjectsToPage(const QList<NodeId>& ids, int pageIndex, const QPointF& shift, const QString& label)
{
    if (pageIndex < 0 || pageIndex >= m_doc->pageCount())
        return false;
    const Page& target = m_doc->page(pageIndex);
    QList<NodeId> moving;
    for (NodeId id : ids) {
        const Node* n = m_doc->find(id);
        const Page* p = m_doc->pageOf(id);
        // Nur oberste Objekte normaler Seiten; Masterseite und Zielseite bleiben, wie sie sind
        if (n && node_cast<Layer>(n->parent()) && p && !p->master() && p != &target)
            moving.append(id);
    }
    if (moving.isEmpty())
        return false;
    const NodeId fallback = topEditableLayer(target);
    Transaction tx(*m_doc, label);
    for (NodeId id : moving) {
        // Gleichnamige Ebene der Zielseite, sonst die oberste bearbeitbare
        const QString layerName = m_doc->find(id)->parent()->name();
        NodeId layer = fallback;
        for (int l = 0; l < target.childCount(); ++l) {
            auto* candidate = node_cast<Layer>(target.child(l));
            if (candidate && !candidate->locked() && candidate->name() == layerName) {
                layer = candidate->id();
                break;
            }
        }
        if (layer == InvalidNodeId)
            continue;
        if (!shift.isNull())
            tx.modifySubtree<DrawObject>(id, [&shift](DrawObject& o) { o.applyTransform(xform::translation(shift)); });
        tx.move(id, layer, -1);
    }
    if (tx.isEmpty())
        return false;
    tx.commit();
    setCurrentPageIndex(pageIndex);
    setSelection(moving);
    return true;
}

void Editor::resizePage(int index, const QRectF& area)
{
    if (index < 0 || index >= m_doc->pageCount() || area.width() < 1.0 || area.height() < 1.0 || refuseCiPage())
        return;
    const QPointF shift = -area.topLeft();
    Transaction tx(*m_doc, tr("Seitengrösse"));
    auto resize = [&](const Page& page) { resizePageIn(tx, page, area.size(), shift); };
    if (m_pageSizeForAllPages) {
        resize(m_doc->masterPage());
        for (int i = 0; i < m_doc->pageCount(); ++i)
            resize(m_doc->page(i));
    } else {
        resize(m_doc->page(index));
    }
    tx.commit();
}

} // namespace vek
