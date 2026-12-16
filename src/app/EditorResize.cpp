// «Grösse ändern …» der Perspektive «Einfach» (ROKA 14.12.2026): Seiten auf ein neues Format, Inhalt eingepasst
#include "Editor.h"
#include "Transaction.h"

#include <algorithm>

namespace vek {

QTransform Editor::fitTransform(const QSizeF& from, const QSizeF& to)
{
    if (from.width() <= 0.0 || from.height() <= 0.0 || to.width() <= 0.0 || to.height() <= 0.0)
        return {};
    // Gleichmässig, so gross wie möglich, ohne über den Rand zu ragen; in der Mitte
    const double k = std::min(to.width() / from.width(), to.height() / from.height());
    return QTransform(k, 0, 0, k, (to.width() - from.width() * k) / 2.0, (to.height() - from.height() * k) / 2.0);
}

bool Editor::scaleDocumentToPageSize(const QSizeF& size, const QString& label)
{
    if (size.width() < 1.0 || size.height() < 1.0 || refuseCiPage())
        return false;
    Transaction tx(*m_doc, label.isEmpty() ? tr("Grösse ändern") : label);
    auto scalePage = [&](const Page& page) {
        const QTransform m = fitTransform(page.size(), size);
        tx.modify<Page>(page.id(), [&](Page& p) {
            p.setSize(size);
            for (Guide& g : p.guides())
                g.anchor = m.map(g.anchor);
        });
        if (m.isIdentity())
            return;
        for (int l = 0; l < page.childCount(); ++l) {
            const Node* layer = page.child(l);
            for (int i = 0; i < layer->childCount(); ++i)
                if (node_cast<DrawObject>(layer->child(i)))
                    tx.modifySubtree<DrawObject>(layer->child(i)->id(), [&m](DrawObject& o) { o.applyTransform(m); });
        }
    };
    // Masterseite (Objekte auf allen Seiten, Arbeitsfläche), jede Seite in jeder Sprache
    scalePage(m_doc->masterPage());
    for (int i = 0; i < m_doc->originalPageCount(); ++i) {
        const Page& original = m_doc->originalPage(i);
        scalePage(original);
        for (const Page* v : m_doc->variants(original.id()))
            scalePage(*v);
    }
    tx.commit();
    return true;
}

} // namespace vek
