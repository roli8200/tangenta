// Links und Alternativtext an Objekten (ROKA 15.12.2026, Teil D der Lücken zum Online-Gestaltungsprogramm)
#include "Editor.h"

#include "DrawObject.h"
#include "Transaction.h"

namespace vek {

void Editor::setObjectsHyperlink(const QList<NodeId>& ids, const QString& url)
{
    QList<NodeId> changed;
    for (NodeId id : ids)
        if (const auto* o = m_doc->findAs<DrawObject>(id); o && !isLocked(id) && o->hyperlink() != url)
            changed << id;
    if (changed.isEmpty())
        return;
    Transaction tx(*m_doc, url.isEmpty() ? tr("Link entfernen") : tr("Link"));
    for (NodeId id : std::as_const(changed))
        tx.modify<DrawObject>(id, [&url](DrawObject& o) { o.setHyperlink(url); });
    tx.commit();
}

void Editor::setObjectsAltText(const QList<NodeId>& ids, const QString& text)
{
    const QString value = text.trimmed();
    QList<NodeId> changed;
    for (NodeId id : ids)
        if (const auto* o = m_doc->findAs<DrawObject>(id); o && !isLocked(id) && o->altText() != value)
            changed << id;
    if (changed.isEmpty())
        return;
    Transaction tx(*m_doc, tr("Alternativtext"));
    for (NodeId id : std::as_const(changed))
        tx.modify<DrawObject>(id, [&value](DrawObject& o) { o.setAltText(value); });
    tx.commit();
}

} // namespace vek
