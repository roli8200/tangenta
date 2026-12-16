#include "ObjectManager.h"

#include "CurveObject.h"
#include "GroupObject.h"
#include "PlacedPageObject.h"
#include "Icons.h"
#include "RectangleObject.h"

#include <QAction>
#include <QContextMenuEvent>
#include <QFileInfo>
#include <QHash>
#include <QHeaderView>
#include <QMenu>
#include <QToolBar>
#include <QVBoxLayout>

namespace vek {

QString displayName(const Node& node)
{
    if (!node.name().isEmpty())
        return node.name();
    if (auto* page = node_cast<Page>(&node)) {
        if (page->master())
            return QObject::tr("Masterseite");
        // Sprachfassung: Nummer ihrer Originalseite (die Fassungen stehen im Baum hinter allen Originalseiten)
        int number = page->indexInParent();
        if (page->isVariant() && page->parent())
            for (int i = 0; i < page->parent()->childCount(); ++i)
                if (page->parent()->child(i)->id() == page->variantOf()) {
                    number = i;
                    break;
                }
        return QObject::tr("Seite %1").arg(number);
    }
    // Platzierte Seite: «Seite 3 aus flyer.vek»
    if (const auto* placedPage = node_cast<PlacedPageObject>(&node)) {
        const QString page = placedPage->pageNumber() > 0 ? QObject::tr("Seite %1").arg(placedPage->pageNumber()) : QObject::tr("Seite");
        if (!placedPage->isExternal())
            return QObject::tr("%1 aus diesem Dokument").arg(page);
        const QString file = QFileInfo(placedPage->absoluteFile().isEmpty() ? placedPage->file() : placedPage->absoluteFile()).fileName();
        return QObject::tr("%1 aus %2").arg(page, file);
    }
    if (node_cast<GroupObject>(&node))
        return QObject::tr("Gruppe aus %1 Objekten").arg(node.childCount());
    if (node_cast<RectangleObject>(&node))
        return QObject::tr("Rechteck");
    if (node_cast<CurveObject>(&node))
        return QObject::tr("Kurve");
    // Übrige Arten in der Sprache der Oberfläche (typeName ist der englische Dateischlüssel)
    static const QHash<QString, const char*> names = {
        {QStringLiteral("barcode"), QT_TRANSLATE_NOOP("QObject", "Strichcode")},
        {QStringLiteral("blend"), QT_TRANSLATE_NOOP("QObject", "Überblendung")},
        {QStringLiteral("clone"), QT_TRANSLATE_NOOP("QObject", "Klon")},
        {QStringLiteral("connector"), QT_TRANSLATE_NOOP("QObject", "Verbindungslinie")},
        {QStringLiteral("dimension"), QT_TRANSLATE_NOOP("QObject", "Bemassung")},
        {QStringLiteral("ellipse"), QT_TRANSLATE_NOOP("QObject", "Ellipse")},
        {QStringLiteral("image"), QT_TRANSLATE_NOOP("QObject", "Bild")},
        {QStringLiteral("layer"), QT_TRANSLATE_NOOP("QObject", "Ebene")},
        {QStringLiteral("perfectshape"), QT_TRANSLATE_NOOP("QObject", "Perfekte Form")},
        {QStringLiteral("polygon"), QT_TRANSLATE_NOOP("QObject", "Polygon")},
        {QStringLiteral("qrcode"), QT_TRANSLATE_NOOP("QObject", "QR-Code")},
        {QStringLiteral("qrbill"), QT_TRANSLATE_NOOP("QObject", "QR-Rechnung")},
        {QStringLiteral("chart"), QT_TRANSLATE_NOOP("QObject", "Diagramm")},
        {QStringLiteral("superclip"), QT_TRANSLATE_NOOP("QObject", "SuperClip")},
        {QStringLiteral("table"), QT_TRANSLATE_NOOP("QObject", "Tabelle")},
        {QStringLiteral("text"), QT_TRANSLATE_NOOP("QObject", "Text")},
    };
    if (const char* n = names.value(node.typeName()))
        return QObject::tr(n);
    return node.typeName();
}

ObjectManager::ObjectManager(Editor& editor, QWidget* parent)
    : QTreeWidget(parent), m_editor(editor)
{
    setColumnCount(4);
    setHeaderHidden(true);
    header()->setStretchLastSection(false);
    header()->setSectionResizeMode(NameColumn, QHeaderView::Stretch);
    for (int c : {VisibleColumn, PrintColumn, LockColumn}) {
        header()->setSectionResizeMode(c, QHeaderView::Fixed);
        header()->resizeSection(c, 24);
    }
    setSelectionMode(QAbstractItemView::ExtendedSelection);
    setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);

    auto make = [this](const QString& iconName, const QString& text, auto slot) {
        auto* a = new QAction(icon(iconName), text, this);
        a->setToolTip(text);
        connect(a, &QAction::triggered, this, slot);
        m_layerActions << a;
        return a;
    };
    m_newLayer = make(QStringLiteral("layer-new"), tr("Neue Ebene"), [this] {
        m_editor.addLayer(tr("Ebene %1").arg(m_editor.currentPage().childCount() + 1));
    });
    m_newMasterLayer = make(QStringLiteral("layer-master-new"), tr("Neue Masterebene (auf allen Seiten)"), [this] {
        m_editor.addLayer(tr("Masterebene %1").arg(m_editor.document().masterPage().childCount() + 1), true);
    });
    m_deleteLayer = make(QStringLiteral("layer-delete"), tr("Ebene löschen"), [this] { m_editor.deleteLayer(targetLayer()); });
    m_layerUp = make(QStringLiteral("layer-up"), tr("Ebene nach oben"), [this] { m_editor.moveLayer(targetLayer(), 1); });
    m_layerDown = make(QStringLiteral("layer-down"), tr("Ebene nach unten"), [this] { m_editor.moveLayer(targetLayer(), -1); });
    m_moveToLayer = make(QStringLiteral("layer-move-to"), tr("Auswahl auf die aktive Ebene verschieben"), [this] {
        m_editor.moveSelectionToLayer(targetLayer());
    });

    connect(&m_editor, &Editor::documentChanged, this, &ObjectManager::rebuild);
    connect(&m_editor, &Editor::documentReplaced, this, &ObjectManager::rebuild);
    connect(&m_editor, &Editor::currentPageChanged, this, &ObjectManager::rebuild);
    connect(&m_editor, &Editor::selectionChanged, this, &ObjectManager::syncSelectionFromEditor);
    connect(&m_editor, &Editor::selectionChanged, this, &ObjectManager::updateActions);
    connect(this, &QTreeWidget::itemSelectionChanged, this, &ObjectManager::onItemSelectionChanged);
    connect(this, &QTreeWidget::itemClicked, this, &ObjectManager::onItemClicked);
    connect(this, &QTreeWidget::itemChanged, this, &ObjectManager::onItemChanged);
    rebuild();
}

NodeId ObjectManager::targetLayer() const
{
    if (node_cast<Layer>(m_editor.document().find(m_clickedLayer)))
        return m_clickedLayer;
    return m_editor.activeLayer();
}

void ObjectManager::updateActions()
{
    const auto* layer = m_editor.document().findAs<Layer>(targetLayer());
    int siblings = 0;
    if (layer)
        for (int i = 0; i < layer->parent()->childCount(); ++i)
            siblings += node_cast<Layer>(layer->parent()->child(i)) ? 1 : 0;
    m_deleteLayer->setEnabled(layer && siblings > 1);
    m_layerUp->setEnabled(layer && layer->indexInParent() < layer->parent()->childCount() - 1);
    m_layerDown->setEnabled(layer && layer->indexInParent() > 0);
    m_moveToLayer->setEnabled(layer && !layer->locked() && !m_editor.selection().isEmpty());
}

QTreeWidgetItem* ObjectManager::addNode(QTreeWidgetItem* parent, const Node& node)
{
    auto* item = new QTreeWidgetItem(parent);
    item->setText(NameColumn, displayName(node));
    item->setData(NameColumn, Qt::UserRole, QVariant::fromValue<qulonglong>(node.id()));
    const bool selectable = node_cast<DrawObject>(&node) != nullptr;
    if (!selectable)
        item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
    if (selectable || node_cast<Layer>(&node))
        item->setFlags(item->flags() | Qt::ItemIsEditable);
    if (auto* layer = node_cast<Layer>(&node)) {
        if (!layer->visible())
            item->setForeground(NameColumn, palette().color(QPalette::Disabled, QPalette::Text));
        item->setIcon(VisibleColumn, icon(layer->visible() ? QStringLiteral("layer-visible") : QStringLiteral("layer-hidden")));
        item->setToolTip(VisibleColumn, layer->visible() ? tr("Sichtbar (klicken zum Ausblenden)") : tr("Verborgen (klicken zum Einblenden)"));
        QIcon print = icon(QStringLiteral("doc-print"));
        item->setIcon(PrintColumn, layer->printable() ? print : QIcon(print.pixmap(16, QIcon::Disabled)));
        item->setToolTip(PrintColumn, layer->printable() ? tr("Wird gedruckt und exportiert") : tr("Wird nicht gedruckt"));
        item->setIcon(LockColumn, icon(layer->locked() ? QStringLiteral("lock") : QStringLiteral("unlock")));
        item->setToolTip(LockColumn, layer->locked() ? tr("Gesperrt (klicken zum Entsperren)") : tr("Bearbeitbar (klicken zum Sperren)"));
        if (node.id() == m_editor.activeLayer()) {
            QFont f = item->font(NameColumn);
            f.setBold(true);
            item->setFont(NameColumn, f);
            item->setToolTip(NameColumn, tr("Aktive Ebene: neue Objekte kommen hierher"));
        }
    } else if (const auto* object = node_cast<DrawObject>(&node); object && object->hidden()) {
        // In «Einfach» › Ebenen ausgeblendetes Objekt: grau, Auge zum Einblenden (sonst bleibt die Spalte leer)
        item->setForeground(NameColumn, palette().color(QPalette::Disabled, QPalette::Text));
        item->setIcon(VisibleColumn, icon(QStringLiteral("layer-hidden")));
        item->setToolTip(VisibleColumn, tr("Verborgen (klicken zum Einblenden)"));
    }
    m_items.insert(node.id(), item);
    for (int i = node.childCount() - 1; i >= 0; --i) // vorderstes Objekt oben
        addNode(item, *node.child(i));
    return item;
}

void ObjectManager::rebuild()
{
    m_syncing = true;
    clear();
    m_items.clear();
    const Document& doc = m_editor.document();
    auto* root = invisibleRootItem();
    addNode(root, doc.masterPage())->setExpanded(true);
    for (int i = 0; i < doc.pageCount(); ++i) {
        QTreeWidgetItem* item = addNode(root, doc.page(i));
        const bool current = i == m_editor.currentPageIndex();
        QFont f = item->font(NameColumn);
        f.setBold(current);
        item->setFont(NameColumn, f);
        item->setExpanded(current);
    }
    for (auto it = m_items.cbegin(); it != m_items.cend(); ++it)
        if (node_cast<Layer>(doc.find(it.key())))
            it.value()->setExpanded(true);
    m_syncing = false;
    syncSelectionFromEditor();
    updateActions();
}

void ObjectManager::syncSelectionFromEditor()
{
    m_syncing = true;
    clearSelection();
    for (NodeId id : m_editor.selection()) {
        if (QTreeWidgetItem* item = m_items.value(id)) {
            item->setSelected(true);
            scrollToItem(item);
        }
    }
    m_syncing = false;
}

void ObjectManager::onItemSelectionChanged()
{
    if (m_syncing)
        return;
    const Document& doc = m_editor.document();
    QList<NodeId> ids;
    int targetPage = -1;
    for (QTreeWidgetItem* item : selectedItems()) {
        const NodeId id = item->data(NameColumn, Qt::UserRole).toULongLong();
        const Page* page = doc.pageOf(id);
        if (page && !page->master())
            targetPage = doc.pageIndex(page->id());
        ids.append(id);
    }
    // Objekt auf einer anderen Seite gewählt: dorthin wechseln
    if (targetPage >= 0 && targetPage != m_editor.currentPageIndex())
        m_editor.setCurrentPageIndex(targetPage);
    m_editor.setSelection(ids);
}

void ObjectManager::onItemClicked(QTreeWidgetItem* item, int column)
{
    const NodeId id = item->data(NameColumn, Qt::UserRole).toULongLong();
    if (const auto* object = m_editor.document().findAs<DrawObject>(id); object && object->hidden() && column == VisibleColumn) {
        m_editor.setObjectHidden(id, false);
        return;
    }
    const auto* layer = m_editor.document().findAs<Layer>(id);
    if (!layer)
        return;
    m_clickedLayer = id;
    switch (column) {
    case VisibleColumn:
        m_editor.setLayerVisible(id, !layer->visible());
        break;
    case PrintColumn:
        m_editor.setLayerPrintable(id, !layer->printable());
        break;
    case LockColumn:
        m_editor.setLayerLocked(id, !layer->locked());
        break;
    default: {
        // Ebene einer anderen Seite: dorthin wechseln, dann aktiv setzen
        const Page* page = m_editor.document().pageOf(id);
        if (page && !page->master() && m_editor.document().pageIndex(page->id()) != m_editor.currentPageIndex())
            m_editor.setCurrentPageIndex(m_editor.document().pageIndex(page->id()));
        m_editor.setActiveLayer(id);
        break;
    }
    }
    updateActions();
}

void ObjectManager::onItemChanged(QTreeWidgetItem* item, int column)
{
    if (m_syncing || column != NameColumn)
        return;
    const NodeId id = item->data(NameColumn, Qt::UserRole).toULongLong();
    const Node* node = m_editor.document().find(id);
    const QString text = item->text(NameColumn).trimmed();
    if (!node || text == displayName(*node))
        return;
    // Leer: zurück zum Standardnamen (nicht bei Ebenen)
    if (text.isEmpty() && node_cast<Layer>(node)) {
        rebuild();
        return;
    }
    m_editor.renameNode(id, text);
}

void ObjectManager::contextMenuEvent(QContextMenuEvent* event)
{
    if (QTreeWidgetItem* item = itemAt(event->pos())) {
        const NodeId id = item->data(NameColumn, Qt::UserRole).toULongLong();
        if (node_cast<Layer>(m_editor.document().find(id)))
            m_clickedLayer = id;
    }
    updateActions();
    QMenu menu(this);
    menu.addActions(m_layerActions);
    menu.exec(event->globalPos());
}

QWidget* createObjectManagerPanel(Editor& editor, QWidget* parent, ObjectManager** manager)
{
    auto* panel = new QWidget(parent);
    auto* layout = new QVBoxLayout(panel);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    auto* tree = new ObjectManager(editor, panel);
    auto* bar = new QToolBar(panel);
    bar->setIconSize(QSize(18, 18));
    bar->addActions(tree->layerActions());
    layout->addWidget(bar);
    layout->addWidget(tree, 1);
    if (manager)
        *manager = tree;
    return panel;
}

} // namespace vek
