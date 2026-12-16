// Kontextleiste der Perspektive «Einfach» für Linien (ROKA 15.12.2026, Elemente Runde 3): Linienanfang und Linienende
// einzeln, mit allen Linienenden (Pfeile offen und gefüllt, Kreis, Ring, Quadrat, Raute, Querstrich …) in Kacheln. Sie
// stehen im Menü «Linienenden» (buildCompactLineStyle, PropertyBarCompactExtras.cpp) unter der schnellen Wahl; die
// Strichart hat dort ihren eigenen Knopf. Gilt für jede ausgewählte offene Linie, nicht nur für die aus dem Register.
#include "PropertyBar.h"

#include "Editor.h"
#include "Outline.h"
#include "Theme.h"

#include <QGridLayout>
#include <QLabel>
#include <QMenu>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWidgetAction>

#include <algorithm>
#include <functional>

namespace vek {

void PropertyBar::buildCompactLineEnds()
{
    const QSize arrowSize(34, 16);
    // Das Menü «Linienenden» der Strichart-Knöpfe; fehlt es, ein eigener Knopf
    QToolButton* host = nullptr;
    for (QToolButton* b : m_host->findChildren<QToolButton*>(QStringLiteral("compactLineEnds")))
        host = b;
    if (!host) {
        host = addCompactButton(QStringLiteral("line-ends"), QString(), tr("Linienenden"), {});
        host->setObjectName(QStringLiteral("compactLineEnds"));
        host->setPopupMode(QToolButton::InstantPopup);
        host->setMenu(new QMenu(host));
    }
    QMenu* menu = host->menu();
    if (!menu->actions().isEmpty())
        menu->addSeparator();

    auto* panel = new QWidget(menu);
    panel->setObjectName(QStringLiteral("compactLineEndsPanel"));
    auto* column = new QVBoxLayout(panel);
    column->setContentsMargins(8, 4, 8, 8);
    column->setSpacing(2);
    QList<QToolButton*> startButtons, endButtons;
    // Eine Seite: Überschrift und alle Linienenden als Kacheln; ein Klick wendet an und schliesst
    auto side = [&](const QString& title, bool atStart, QList<QToolButton*>& buttons) {
        auto* label = new QLabel(title, panel);
        label->setStyleSheet(QStringLiteral("font-weight: bold; padding-top: 4px;"));
        column->addWidget(label);
        auto* grid = new QGridLayout;
        grid->setSpacing(2);
        const int columns = 4;
        for (int i = 0; i < outline::arrowCount(); ++i) {
            auto* b = new QToolButton(panel);
            b->setObjectName(QStringLiteral("%1-%2").arg(atStart ? QStringLiteral("compactLineStart") : QStringLiteral("compactLineEnd")).arg(i));
            b->setIcon(arrowIcon(i, atStart, arrowSize));
            b->setIconSize(arrowSize);
            b->setAutoRaise(true);
            b->setCheckable(true);
            b->setToolTip(QStringLiteral("%1: %2").arg(title, outline::arrowName(i)));
            b->setAccessibleName(b->toolTip());
            b->setFixedSize(arrowSize + QSize(12, 10));
            connect(b, &QToolButton::clicked, this, [this, menu, atStart, i] {
                menu->close();
                if (atStart)
                    m_editor.setSelectionOutlineShape(std::nullopt, i, std::nullopt);
                else
                    m_editor.setSelectionOutlineShape(std::nullopt, std::nullopt, i);
                refresh();
            });
            grid->addWidget(b, i / columns, i % columns);
            buttons << b;
        }
        column->addLayout(grid);
    };
    side(tr("Anfang"), true, startButtons);
    side(tr("Ende"), false, endButtons);
    auto* action = new QWidgetAction(menu);
    action->setDefaultWidget(panel);
    menu->addAction(action);

    // Die Kacheln zeigen die Wahl der ersten Linie
    m_refreshers.append([this, startButtons, endButtons] {
        const QList<const DrawObject*> objects = m_editor.selectedObjects();
        const Style s = objects.isEmpty() ? m_editor.defaultStyle() : objects.first()->style();
        for (int i = 0; i < startButtons.size(); ++i) {
            startButtons[i]->setChecked(i == s.startArrow);
            endButtons[i]->setChecked(i == s.endArrow);
        }
    });
}

} // namespace vek
