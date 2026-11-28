#pragma once

#include "Editor.h"

#include <QTreeWidget>

class QAction;

namespace vek {

// Objekt-Manager: zeigt Masterseite und alle Seiten mit Ebenen und Objekten als Baum.
// Auswahl ist in beide Richtungen mit der Zeichenfläche verbunden. Ebenen: Klick wählt die
// aktive Ebene (fett), die Spalten schalten Sichtbar, Drucken und Gesperrt; Doppelklick benennt
// Ebenen und Objekte um. Die Ebenen-Befehle stehen als Aktionen bereit (Leiste über dem Baum).
class ObjectManager : public QTreeWidget {
    Q_OBJECT

public:
    explicit ObjectManager(Editor& editor, QWidget* parent = nullptr);

    enum Column { NameColumn, VisibleColumn, PrintColumn, LockColumn };
    // Ebenen-Befehle (Leiste und Kontextmenü)
    QList<QAction*> layerActions() const { return m_layerActions; }
    QAction* newLayerAction() const { return m_newLayer; }
    // Ebene, auf die Löschen/Verschieben wirkt: gewählte Ebenenzeile, sonst die aktive Ebene
    NodeId targetLayer() const;
    QTreeWidgetItem* itemFor(NodeId id) const { return m_items.value(id); }

protected:
    void contextMenuEvent(QContextMenuEvent* event) override;

private:
    void rebuild();
    void syncSelectionFromEditor();
    void onItemSelectionChanged();
    void onItemClicked(QTreeWidgetItem* item, int column);
    void onItemChanged(QTreeWidgetItem* item, int column);
    void updateActions();
    QTreeWidgetItem* addNode(QTreeWidgetItem* parent, const Node& node);

    Editor& m_editor;
    QHash<NodeId, QTreeWidgetItem*> m_items;
    bool m_syncing = false;
    NodeId m_clickedLayer = InvalidNodeId;
    QAction* m_newLayer = nullptr;
    QAction* m_newMasterLayer = nullptr;
    QAction* m_deleteLayer = nullptr;
    QAction* m_layerUp = nullptr;
    QAction* m_layerDown = nullptr;
    QAction* m_moveToLayer = nullptr;
    QList<QAction*> m_layerActions;
};

// Anzeigename eines Knotens, z.B. "Rechteck" oder "Gruppe aus 3 Objekten"
QString displayName(const Node& node);

// Objekt-Manager mit Ebenenleiste darüber (Inhalt des Andockfensters)
QWidget* createObjectManagerPanel(Editor& editor, QWidget* parent, ObjectManager** manager = nullptr);

} // namespace vek
