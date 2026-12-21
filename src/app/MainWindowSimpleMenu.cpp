// Kontextmenü der Perspektive «Einfach» (ROKA 15.12.2026, Lücken zum Online-Gestaltungsprogramm, Teil A): nur was
// Einsteiger brauchen; «Alle Befehle …» öffnet danach das volle Kontextmenü von «Fortgeschritten»
#include "MainWindow.h"

#include "Canvas.h"
#include "ChartObject.h"
#include "Icons.h"
#include "ImageObject.h"
#include "SimpleContext.h"
#include "SimpleStyles.h"

#include <QMenu>
#include <QStatusBar>

namespace vek {

QAction* MainWindow::fillSimpleContextMenu(QMenu& menu, const QPoint&)
{
    updateActions();
    menu.setObjectName(QStringLiteral("simpleContextMenu"));
    // Der gewählte Seitenhintergrund zählt wie ein Klick ins Leere (er hat sein eigenes Menü unten)
    const bool any = !m_editor.selection().isEmpty() && !m_editor.pageBackgroundSelected();
    const bool movable = any && m_editor.selectionHasUnlocked();
    if (!any) {
        // Ins Leere geklickt: einfügen oder alles auswählen
        menu.addAction(m_paste);
        if (auto* all = findChild<QAction*>(QStringLiteral("editSelectAll")))
            menu.addAction(all);
        // Hintergrund der Seite (ROKA 19.12.2026): wählen (Kontextleiste «Hintergrund») oder entfernen
        if (m_editor.pageBackground()) {
            menu.addSeparator();
            QAction* edit = menu.addAction(icon(QStringLiteral("fill-bucket")), tr("Hintergrund bearbeiten"), this, [this] {
                if (m_canvas->toolId() != ToolId::Pick)
                    m_canvas->setTool(ToolId::Pick);
                m_editor.selectPageBackground();
            });
            edit->setObjectName(QStringLiteral("simpleMenuEditBackground"));
            QAction* remove = menu.addAction(icon(QStringLiteral("edit-delete")), tr("Hintergrund entfernen"), this,
                                             [this] { m_editor.removePageBackground(tr("Hintergrund entfernen")); });
            remove->setObjectName(QStringLiteral("simpleMenuRemoveBackground"));
        }
    } else {
        // Diagramm: seine Daten zuoberst (wie im vollen Menü und in der Kontextleiste)
        if (const QList<const DrawObject*> sel = m_editor.selectedObjects(); sel.size() == 1 && node_cast<ChartObject>(sel.first())) {
            const NodeId id = sel.first()->id();
            QAction* data = menu.addAction(icon(QStringLiteral("chart-data")), tr("Diagrammdaten bearbeiten …"), this, [this, id] { editChart(id); });
            data->setObjectName(QStringLiteral("chartEditData"));
            data->setEnabled(!m_editor.isLocked(id));
            menu.addSeparator();
        }
        menu.addAction(m_copy);
        menu.addAction(m_paste);
        if (auto* duplicate = findChild<QAction*>(QStringLiteral("editDuplicate")))
            menu.addAction(duplicate);
        menu.addAction(m_delete);
        menu.addSeparator();
        QAction* painter = menu.addAction(icon(QStringLiteral("format-painter")), tr("Format übertragen"), this, [this] {
            simple::startFormatTransfer(*m_canvas, [this](const QString& text) { statusBar()->showMessage(text, 10000); });
        });
        painter->setObjectName(QStringLiteral("simpleMenuFormatPainter"));
        painter->setEnabled(m_editor.selection().size() == 1);
        QMenu* alignMenu = menu.addMenu(icon(QStringLiteral("obj-align-page")), tr("An Seite ausrichten"));
        alignMenu->setObjectName(QStringLiteral("simpleMenuAlign"));
        alignMenu->setEnabled(movable);
        for (const simple::PageAlignment& a : simple::pageAlignments()) {
            QAction* entry = alignMenu->addAction(icon(a.iconName), a.text, this, [this, h = a.h, v = a.v] { m_editor.alignSelectionToPage(h, v); });
            entry->setObjectName(a.id);
        }
        QMenu* layerMenu = menu.addMenu(icon(QStringLiteral("arrange-front")), tr("Ebene"));
        layerMenu->setObjectName(QStringLiteral("simpleMenuLayer"));
        for (const simple::ArrangeStep& s : simple::arrangeSteps()) {
            QAction* entry = layerMenu->addAction(icon(s.iconName), s.text, this, [this, how = s.how] { m_editor.arrangeSelection(how); });
            entry->setObjectName(s.id);
            entry->setEnabled(m_editor.canArrange(s.how));
        }
        // Link und Alternativtext (Teil D, MainWindowLinks.cpp)
        for (QAction* a : {m_hyperlink, m_altText})
            if (a)
                menu.addAction(a);
        // Foto: seine Farben als Palette aufs ganze Dokument (Teil B, SimpleStyles.h)
        if (const QList<const DrawObject*> sel = m_editor.selectedObjects(); sel.size() == 1)
            if (const auto* image = node_cast<ImageObject>(sel.first())) {
                const std::optional<simple::docstyle::Palette> palette = simple::docstyle::photoPalette(m_editor, image->key());
                QAction* colors = menu.addAction(icon(QStringLiteral("color-palettes")), tr("Farben des Fotos übernehmen"), this, [this, palette] {
                    if (!palette)
                        return;
                    const int n = simple::docstyle::applyPalette(m_editor, *palette);
                    statusBar()->showMessage(tr("Farben des Fotos: %n Objekt(e) umgefärbt.", nullptr, n), 10000);
                });
                colors->setObjectName(QStringLiteral("simpleMenuPhotoColors"));
                colors->setStatusTip(tr("Die Hauptfarben des Fotos als Farbpalette auf das ganze Dokument"));
                colors->setEnabled(palette.has_value() && simple::docstyle::foreignColorsAllowed(m_editor));
            }
        menu.addSeparator();
        // Wie gewohnt nur der passende der beiden Einträge
        menu.addAction(m_editor.selectionHasUnlocked() ? m_lock : m_unlock);
        menu.addAction(m_ungroup->isEnabled() && !m_group->isEnabled() ? m_ungroup : m_group);
    }
    addLabelObjectAction(menu);
    menu.addSeparator();
    QAction* all = menu.addAction(tr("Alle Befehle …"));
    all->setObjectName(QStringLiteral("simpleMenuAllCommands"));
    all->setStatusTip(tr("Das volle Kontextmenü wie in «Fortgeschritten»"));
    return all;
}

void MainWindow::showSimpleContextMenu(const QPoint& globalPos)
{
    QMenu menu(this); // erbt das Stylesheet des Fensters
    QAction* all = fillSimpleContextMenu(menu, globalPos);
    if (menu.exec(globalPos) == all)
        showAdvancedContextMenu(globalPos);
}

} // namespace vek
