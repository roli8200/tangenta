// Diagramme in der Eigenschaftsleiste (ROKA 15.12.2026): «Fortgeschritten» bekommt nach den typeigenen Feldern
// (ChartObject::propertyDescriptors) den Knopf «Farben», «Einfach» eine kurze Leiste mit Typ, Farben, Legende und
// «Daten bearbeiten …».
#include "PropertyBar.h"

#include "Canvas.h"
#include "ChartDialog.h"
#include "ChartObject.h"
#include "ColorDialog.h"
#include "Editor.h"
#include "Icons.h"
#include "SimpleColorPopup.h"

#include <QActionGroup>
#include <QHBoxLayout>
#include <QMenu>
#include <QToolButton>

namespace vek {

namespace {

const ChartObject* selectedChart(const Editor& editor)
{
    const QList<const DrawObject*> objects = editor.selectedObjects();
    return objects.size() == 1 ? node_cast<ChartObject>(objects.first()) : nullptr;
}

} // namespace

void PropertyBar::fillChartColorMenu(QMenu* menu, QWidget* anchor, bool simple)
{
    menu->clear();
    const ChartObject* chart = selectedChart(m_editor);
    if (!chart)
        return;
    const NodeId id = chart->id();
    // Farbreihen: Hausfarben, Dokumentfarben, mitgelieferte
    auto* group = new QActionGroup(menu);
    for (const chartui::SchemeChoice& s : chartui::colorSchemes(m_editor)) {
        QAction* a = menu->addAction(chartui::colorsIcon(s.colors, QSize(16, 16)), s.label);
        a->setCheckable(true);
        a->setChecked(chart->colorScheme() == s.id);
        a->setObjectName(QStringLiteral("chartScheme-") + s.id);
        group->addAction(a);
        connect(a, &QAction::triggered, this, [this, id, s] {
            m_editor.modifyObject(id, [&s](DrawObject& o) {
                if (auto* c = node_cast<ChartObject>(&o)) {
                    c->setColors(s.colors);
                    c->setColorScheme(s.id);
                }
            }, tr("Diagrammfarben"));
            refresh();
        });
    }
    menu->addSeparator();
    // Je Reihe (Kreis, Ring: je Kategorie) eine eigene Farbe
    const int slotCount = std::min(chart->colorSlots(), 12);
    for (int i = 0; i < slotCount; ++i) {
        const QString name = chart->colorSlotName(i).isEmpty() ? tr("Reihe %1").arg(i + 1) : chart->colorSlotName(i);
        QAction* a = menu->addAction(chartui::colorsIcon({chart->color(i)}, QSize(16, 16)), tr("Farbe von «%1» …").arg(name));
        a->setObjectName(QStringLiteral("chartSlotColor%1").arg(i));
        connect(a, &QAction::triggered, this, [this, id, i, name, anchor, simple] {
            auto apply = [this, id, i](const Color& color) {
                m_editor.modifyObject(id, [i, color](DrawObject& o) {
                    if (auto* c = node_cast<ChartObject>(&o))
                        c->setColor(i, color);
                }, tr("Diagrammfarbe"));
                refresh();
            };
            const auto* c = node_cast<ChartObject>(m_editor.document().find(id));
            if (!c)
                return;
            if (simple) {
                auto* popup = new SimpleColorPopup(m_editor, tr("Farbe von «%1»").arg(name), false, anchor);
                connect(popup, &SimpleColorPopup::colorChosen, this, [apply](std::optional<Color> color, const QString&) {
                    if (color)
                        apply(*color);
                });
                popup->popup(anchor);
            } else if (const std::optional<Color> color = ColorDialog::getColor(this, tr("Farbe von «%1»").arg(name), c->color(i))) {
                apply(*color);
            }
        });
    }
}

QToolButton* PropertyBar::addChartColorsButton(bool simple)
{
    QToolButton* b = simple ? addCompactButton(QStringLiteral("chart-colors"), tr("Farben"), tr("Farben des Diagramms"), {})
                            : addButton(QStringLiteral("chart-colors"), tr("Farben des Diagramms"), {});
    b->setObjectName(simple ? QStringLiteral("compactChartColors") : QStringLiteral("chartColors"));
    b->setPopupMode(QToolButton::InstantPopup);
    auto* menu = new QMenu(b);
    connect(menu, &QMenu::aboutToShow, this, [this, menu, b, simple] { fillChartColorMenu(menu, b, simple); });
    b->setMenu(menu);
    m_refreshers.append([this, b] {
        if (const ChartObject* c = selectedChart(m_editor)) {
            QList<Color> shown;
            for (int i = 0; i < std::min(c->colorSlots(), 4); ++i)
                shown << c->color(i);
            if (shown.size() < 2)
                shown << c->color(1);
            b->setIcon(chartui::colorsIcon(shown, QSize(22, 22)));
        }
    });
    return b;
}

void PropertyBar::buildChartSection()
{
    addChartColorsButton(false);
}

void PropertyBar::buildCompactChart()
{
    // Typ: Menü mit den sieben Arten
    QToolButton* type = addCompactButton(QStringLiteral("chart-column"), tr("Typ"), tr("Art des Diagramms"), {});
    type->setObjectName(QStringLiteral("compactChartKind"));
    type->setPopupMode(QToolButton::InstantPopup);
    auto* kinds = new QMenu(type);
    auto* kindGroup = new QActionGroup(kinds);
    for (int k = 0; k < chart::kKindCount; ++k) {
        const auto kind = chart::Kind(k);
        QAction* a = kinds->addAction(icon(chartui::kindIconName(kind)), chartui::kindCommandText(kind));
        a->setCheckable(true);
        a->setData(k);
        a->setObjectName(QStringLiteral("compactChartKind-") + chart::kindId(kind));
        kindGroup->addAction(a);
        connect(a, &QAction::triggered, this, [this, k] {
            m_editor.setObjectProperty(QStringLiteral("chartKind"), k, tr("Diagrammart"));
            refresh();
        });
    }
    type->setMenu(kinds);

    QToolButton* data = addCompactButton(QStringLiteral("chart-data"), tr("Daten bearbeiten …"), tr("Diagrammdaten bearbeiten …"),
                                         [this] { emit objectActionRequested(ChartObject::EditAction); });
    data->setObjectName(QStringLiteral("compactChartData"));

    addChartColorsButton(true);

    // Legende: keine, oben, rechts, unten
    QToolButton* legend = addCompactButton(QStringLiteral("chart-legend"), tr("Legende"), tr("Legende des Diagramms"), {});
    legend->setObjectName(QStringLiteral("compactChartLegend"));
    legend->setPopupMode(QToolButton::InstantPopup);
    auto* legends = new QMenu(legend);
    auto* legendGroup = new QActionGroup(legends);
    const QStringList legendTexts{tr("Keine Legende"), tr("Oben"), tr("Rechts"), tr("Unten")};
    for (int i = 0; i < legendTexts.size(); ++i) {
        QAction* a = legends->addAction(legendTexts[i]);
        a->setCheckable(true);
        a->setData(i);
        legendGroup->addAction(a);
        connect(a, &QAction::triggered, this, [this, i] {
            m_editor.setObjectProperty(QStringLiteral("chartLegend"), i, tr("Legende"));
            refresh();
        });
    }
    legend->setMenu(legends);

    // Werte an den Marken, gestapelt (nur wo es passt)
    QToolButton* labels = addCompactButton(QStringLiteral("chart-labels"), QString(), tr("Werte anzeigen"), {});
    labels->setObjectName(QStringLiteral("compactChartLabels"));
    labels->setCheckable(true);
    connect(labels, &QToolButton::clicked, this, [this](bool on) { m_editor.setObjectProperty(QStringLiteral("chartLabels"), on, tr("Werte anzeigen")); });
    QToolButton* stacked = addCompactButton(QStringLiteral("chart-stacked"), QString(), tr("Gestapelt"), {});
    stacked->setObjectName(QStringLiteral("compactChartStacked"));
    stacked->setCheckable(true);
    connect(stacked, &QToolButton::clicked, this, [this](bool on) { m_editor.setObjectProperty(QStringLiteral("chartStacked"), on, tr("Gestapelt")); });



    m_refreshers.append([=, this] {
        const ChartObject* c = selectedChart(m_editor);
        if (!c)
            return;
        type->setIcon(icon(chartui::kindIconName(c->kind())));
        type->setToolTip(tr("Art des Diagramms: %1").arg(chartui::kindCommandText(c->kind())));
        for (QAction* a : kindGroup->actions())
            a->setChecked(a->data().toInt() == int(c->kind()));
        const bool progress = c->kind() == chart::Kind::Progress;
        legend->setVisible(!progress);
        labels->setVisible(!progress);
        for (QAction* a : legendGroup->actions())
            a->setChecked(a->data().toInt() == int(c->legend()));
        labels->setChecked(c->valueLabels());
        stacked->setVisible(chart::canStack(c->kind()));
        stacked->setChecked(c->stacked());
        const bool locked = m_editor.isLocked(c->id());
        for (QToolButton* b : {type, legend, labels, stacked, data})
            b->setEnabled(!locked);
    });
}

} // namespace vek
