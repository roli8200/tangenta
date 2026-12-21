#include "Transaction.h"

#include "Serialization.h"
#include "TextObject.h"

#include <cmath>
#include <functional>
#include <utility>

namespace vek {

namespace {

void collectProperties(const Node& node, bool subtree, QJsonObject& out)
{
    out[QString::number(node.id())] = serial::properties(node);
    if (subtree) {
        for (int i = 0; i < node.childCount(); ++i)
            collectProperties(*node.child(i), true, out);
    }
}

// Grafiktext zentriert/rechtsbündig: Mitte bzw. rechte Kante bleiben stehen, wenn der Text länger oder kürzer wird
// (ROKA 06.12.). Anker der neuen Ausrichtung; ändert fn selbst die Lage, bleibt sie, wie sie ist.
struct ArtisticAnchor {
    bool active = false;
    QRectF extent;
    QTransform transform;
};

ArtisticAnchor anchorOf(const Node& node)
{
    ArtisticAnchor a;
    const auto* t = dynamic_cast<const TextObject*>(&node);
    if (!t || t->kind() != TextObject::Kind::Artistic || t->onPath() || t->hasEnvelope())
        return a;
    a.active = true;
    a.extent = t->frameRect();
    a.transform = t->transform();
    return a;
}

void keepAnchor(Node& node, const ArtisticAnchor& before)
{
    auto* t = dynamic_cast<TextObject*>(&node);
    if (!before.active || !t || t->kind() != TextObject::Kind::Artistic || t->onPath() || t->hasEnvelope()
        || t->transform() != before.transform || t->paragraphs().isEmpty())
        return;
    const double k = TextObject::anchorFactor(t->paragraphs().first().align);
    if (k == 0.0)
        return;
    const QRectF after = t->frameRect();
    const double dx = (before.extent.left() + k * before.extent.width()) - (after.left() + k * after.width());
    if (std::abs(dx) > 1e-9)
        t->setTransform(QTransform::fromTranslate(dx, 0) * t->transform());
}

} // namespace

Transaction::Transaction(Document& doc, const QString& label)
    : m_doc(doc)
{
    Q_ASSERT(!doc.m_inTransaction); // keine verschachtelten Transaktionen
    m_doc.m_inTransaction = true;
    m_set.label = label;
}

Transaction::~Transaction()
{
    if (m_open)
        rollback();
}

NodeId Transaction::insert(NodeId parentId, int index, std::unique_ptr<Node> node)
{
    Q_ASSERT(m_open);
    const Node* parent = m_doc.find(parentId);
    if (!parent || !node || !parent->canContain(*node))
        return InvalidNodeId;
    const NodeId id = m_doc.insertNode(parentId, index, std::move(node));
    const Node* inserted = m_doc.find(id);
    std::function<void(const Node&)> noteCopies = [&](const Node& n) {
        if (n.copiedFrom() != InvalidNodeId) {
            m_copyMap.insert(QString::number(n.copiedFrom()), QString::number(n.id()));
            m_copied.append(n.id());
        }
        for (int i = 0; i < n.childCount(); ++i)
            noteCopies(*n.child(i));
    };
    noteCopies(*inserted);

    Change c;
    c.kind = Change::Kind::Insert;
    c.id = id;
    c.parentId = parentId;
    c.index = inserted->indexInParent();
    c.after = serial::toJson(*inserted);
    m_set.changes.push_back(std::move(c));
    return id;
}

void Transaction::remove(NodeId id)
{
    Q_ASSERT(m_open);
    const Node* node = m_doc.find(id);
    if (!node || !node->parent())
        return;
    Change c;
    c.kind = Change::Kind::Remove;
    c.id = id;
    c.parentId = node->parent()->id();
    c.index = node->indexInParent();
    c.before = serial::toJson(*node);
    m_doc.detachNode(id);
    m_set.changes.push_back(std::move(c));
}

void Transaction::move(NodeId id, NodeId newParentId, int index)
{
    Q_ASSERT(m_open);
    const Node* node = m_doc.find(id);
    const Node* newParent = m_doc.find(newParentId);
    if (!node || !node->parent() || !newParent || !newParent->canContain(*node) || node == newParent
        || node->isAncestorOf(newParent))
        return;

    Change out;
    out.kind = Change::Kind::Remove;
    out.id = id;
    out.parentId = node->parent()->id();
    out.index = node->indexInParent();
    out.before = serial::toJson(*node);
    std::unique_ptr<Node> owned = m_doc.detachNode(id);
    m_set.changes.push_back(std::move(out));

    const NodeId sameId = m_doc.insertNode(newParentId, index, std::move(owned));
    Q_ASSERT(sameId == id);
    const Node* moved = m_doc.find(sameId);
    Change in;
    in.kind = Change::Kind::Insert;
    in.id = sameId;
    in.parentId = newParentId;
    in.index = moved->indexInParent();
    in.after = serial::toJson(*moved);
    m_set.changes.push_back(std::move(in));
}

void Transaction::modifyImpl(NodeId id, bool subtree, const std::function<void(Node&)>& fn)
{
    Q_ASSERT(m_open);
    Node* node = m_doc.findMutable(id);
    if (!node)
        return;
    Change c;
    c.kind = Change::Kind::Modify;
    c.id = id;
    collectProperties(*node, subtree, c.before);
    const ArtisticAnchor anchor = subtree ? ArtisticAnchor() : anchorOf(*node);
    fn(*node);
    keepAnchor(*node, anchor);
    collectProperties(*node, subtree, c.after);
    if (c.before != c.after)
        m_set.changes.push_back(std::move(c));
}

void Transaction::relinkCopies()
{
    // Kopierter Text am Pfad, Klon, Verbinder, verknüpfter Effekt: zeigt das Original auf ein mitkopiertes Objekt,
    // zeigt die Kopie auf dessen Kopie (Fehlerbericht 05.12.: duplizierte Seite folgte dem Pfad der alten Seite).
    // Verweise nach aussen bleiben; Textketten («next») löst serial::fromJson schon beim Einlesen.
    const QHash<QString, QString> map = std::exchange(m_copyMap, {});
    const QList<NodeId> copied = std::exchange(m_copied, {});
    for (const NodeId id : copied) {
        Node* node = m_doc.findMutable(id);
        if (!node)
            continue;
        node->setCopiedFrom(InvalidNodeId);
        const QJsonObject props = serial::properties(*node);
        bool changed = false;
        const QJsonObject relinked = serial::rewriteReferences(props, [&](const QString& key, const QString& target) {
            const auto it = map.constFind(target);
            if (key == QLatin1String("next") || it == map.constEnd() || it.value() == target)
                return target;
            changed = true;
            return it.value();
        }).toObject();
        if (changed)
            modifyImpl(id, false, [&relinked](Node& n) { n.readProperties(relinked); });
    }
}

void Transaction::commit()
{
    Q_ASSERT(m_open);
    if (!m_copied.isEmpty())
        relinkCopies();
    // Haken (Etiketten): darf über modify() weitere Änderungen in dasselbe ChangeSet legen
    if (m_doc.m_commitHook && !m_doc.m_inHook && !m_set.changes.empty()) {
        m_doc.m_inHook = true;
        m_doc.m_commitHook(*this);
        m_doc.m_inHook = false;
    }
    m_open = false;
    m_doc.m_inTransaction = false;
    if (!m_set.changes.empty())
        m_doc.commitChanges(std::move(m_set));
}

void Transaction::commitWithoutUndo()
{
    Q_ASSERT(m_open);
    if (!m_copied.isEmpty())
        relinkCopies();
    m_open = false;
    m_doc.m_inTransaction = false;
    for (const Change& c : m_set.changes)
        if (c.kind == Change::Kind::Modify)
            m_doc.touch(c);
    if (!m_set.changes.empty())
        m_doc.commitWithoutUndo();
    m_set.changes.clear();
}

void Transaction::rollback()
{
    Q_ASSERT(m_open);
    for (auto it = m_set.changes.rbegin(); it != m_set.changes.rend(); ++it)
        m_doc.apply(*it, false);
    m_set.changes.clear();
    m_open = false;
    m_doc.m_inTransaction = false;
}

} // namespace vek
