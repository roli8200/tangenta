// «Einfach» › Elemente › Grafiken › «Alle anzeigen»: Themen, ein Thema mit Stil-Chips und Treffer (SimpleGraphicsPane.h)
#include "SimpleGraphicsPane.h"

#include "SimpleElementsRegister.h"
#include "SimpleGraphics.h"
#include "SimpleRegisters.h"
#include "SimpleSidebar.h"
#include "Theme.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QScrollArea>
#include <QScrollBar>
#include <QStackedWidget>
#include <QToolButton>
#include <QVBoxLayout>

namespace vek::simple {

namespace {

constexpr int kColumns = 4;

bool matchesStyle(int style, graphics::Collection c)
{
    switch (style) {
    case 1: return c == graphics::Collection::FluentColor;
    case 2: return c == graphics::Collection::OpenMoji;
    case 3: return c == graphics::Collection::FluentFlat;
    default: return true;
    }
}

} // namespace

GraphicsPane::GraphicsPane(ElementsRegister& reg, QToolButton* back, QLabel* title, QWidget* parent)
    : QWidget(parent)
    , m_reg(reg)
    , m_back(back)
    , m_title(title)
{
    setObjectName(QStringLiteral("simpleGraphicsPane"));
    auto* box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    box->setSpacing(0);
    m_stack = new QStackedWidget(this);
    box->addWidget(m_stack);

    // Themen
    m_setsPage = new QScrollArea(m_stack);
    m_setsPage->setObjectName(QStringLiteral("simpleGraphicsSets"));
    m_setsPage->setWidgetResizable(true);
    m_setsPage->setFrameShape(QFrame::NoFrame);
    m_setsPage->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_stack->addWidget(m_setsPage);

    // Ein Thema bzw. Treffer: Stil-Chips, Anzahl, eine grosse virtuelle Liste
    m_listPage = new QWidget(m_stack);
    auto* list = new QVBoxLayout(m_listPage);
    list->setContentsMargins(0, 2, 0, 0);
    list->setSpacing(4);
    m_chipRow = new QWidget(m_listPage);
    auto* chips = new QHBoxLayout(m_chipRow);
    chips->setContentsMargins(12, 0, 12, 0);
    chips->setSpacing(4);
    // Vier Chips nebeneinander auch in der schmalen Seitenleiste (sonst kürzt Qt «Plastisch» zu «Pla…sch»)
    m_chipRow->setStyleSheet(QStringLiteral("QToolButton[chip=\"true\"] { padding: 2px 7px; }"));
    const QStringList names{SimpleSidebar::tr("Alle"), graphics::collectionName(graphics::Collection::FluentColor),
                            graphics::collectionName(graphics::Collection::OpenMoji), graphics::collectionName(graphics::Collection::FluentFlat)};
    const QStringList tips{SimpleSidebar::tr("Alle Stile"), SimpleSidebar::tr("Plastisch mit Verläufen und Licht (Microsoft Fluent Emoji)"),
                           SimpleSidebar::tr("Gezeichnet mit Kontur (OpenMoji)"), SimpleSidebar::tr("Flach in klaren Farben (Microsoft Fluent Emoji)")};
    for (int k = 0; k < names.size(); ++k) {
        auto* chip = new QToolButton(m_chipRow);
        chip->setObjectName(QStringLiteral("simpleGraphicsStyle%1").arg(k));
        chip->setProperty("chip", true);
        chip->setText(names[k]);
        chip->setToolTip(tips[k]);
        chip->setCheckable(true);
        chip->setAutoExclusive(true);
        chip->setCursor(Qt::PointingHandCursor);
        chip->setFixedHeight(24);
        connect(chip, &QToolButton::toggled, this, [this, k](bool on) {
            if (on && m_style != k) {
                m_style = k;
                fillList();
            }
        });
        chips->addWidget(chip);
        m_chips << chip;
    }
    m_chips.first()->setChecked(true);
    chips->addStretch(1);
    list->addWidget(m_chipRow);
    m_count = new QLabel(m_listPage);
    m_count->setObjectName(QStringLiteral("simpleGraphicsCount"));
    m_count->setContentsMargins(12, 2, 12, 0);
    theme::bind(m_count, [this] { m_count->setStyleSheet(theme::hintStyle() + QStringLiteral(" font-size: 11px;")); });
    list->addWidget(m_count);
    auto* holder = new QWidget(m_listPage);
    auto* hold = new QHBoxLayout(holder);
    hold->setContentsMargins(8, 0, 4, 8);
    m_list = new TileView(m_reg, kColumns, true, holder);
    m_list->setObjectName(QStringLiteral("simpleGraphicsList"));
    connect(m_list, &TileView::elementActivated, &m_reg, &ElementsRegister::activate);
    hold->addWidget(m_list);
    list->addWidget(holder, 1);
    m_stack->addWidget(m_listPage);
    m_stack->setCurrentWidget(m_setsPage);
}

QList<int> GraphicsPane::catalogItems(const QList<int>& graphicsIndices) const
{
    QList<int> out;
    out.reserve(graphicsIndices.size());
    for (int g : graphicsIndices)
        if (const int k = m_reg.catalog().indexOf(graphics::elementId(g)); k >= 0)
            out << k;
    return out;
}

void GraphicsPane::buildSets()
{
    if (m_built)
        return;
    m_built = true;
    auto* body = new QWidget(m_setsPage);
    auto* box = new QVBoxLayout(body);
    box->setContentsMargins(12, 0, 12, 12);
    box->setSpacing(4);
    if (!graphics::available()) {
        // Ohne Datenpaket (z.B. Paket ohne die Datei): sagen, was fehlt, statt einer leeren Seite
        m_missing = new QLabel(SimpleSidebar::tr("Die Grafiken sind nicht installiert: Die Datei «graphics/graphics.pack» fehlt neben dem "
                                                 "Programm. Installieren Sie TANGENTA neu oder reparieren Sie die Installation."),
                               body);
        m_missing->setObjectName(QStringLiteral("simpleGraphicsMissing"));
        m_missing->setWordWrap(true);
        theme::bind(m_missing, [this] { m_missing->setStyleSheet(theme::hintStyle()); });
        box->addWidget(m_missing);
    }
    bool first = true;
    for (const graphics::Set& set : graphics::sets()) {
        auto* head = new QHBoxLayout;
        head->setContentsMargins(0, first ? 2 : 10, 0, 0);
        first = false;
        QLabel* label = sectionLabel(set.name, body);
        label->setObjectName(QStringLiteral("simpleGraphicsSet-") + set.id);
        head->addWidget(label, 1);
        auto* all = new QToolButton(body);
        all->setObjectName(QStringLiteral("simpleShowAll"));
        all->setProperty("set", set.id);
        all->setText(SimpleSidebar::tr("Alle anzeigen ›"));
        all->setToolTip(SimpleSidebar::tr("Alle %n Grafiken zu «%1»", nullptr, int(set.items.size())).arg(set.name));
        all->setCursor(Qt::PointingHandCursor);
        const QString id = set.id;
        connect(all, &QToolButton::clicked, this, [this, id] { openSet(id); });
        head->addWidget(all, 0, Qt::AlignBottom);
        box->addLayout(head);
        auto* view = new TileView(m_reg, kColumns, false, body);
        view->setObjectName(QStringLiteral("simpleGraphicsTiles-") + set.id);
        view->setMaxRows(1);
        connect(view, &TileView::elementActivated, &m_reg, &ElementsRegister::activate);
        QList<int> row = set.showcase;
        for (int k = 0; row.size() < kColumns && k < set.items.size(); ++k)
            if (!row.contains(set.items[k]))
                row << set.items[k];
        view->setItems(catalogItems(row.mid(0, kColumns)));
        box->addWidget(view);
        m_setViews.insert(set.id, view);
        m_showAll.insert(set.id, all);
        m_setOrder << view;
    }
    if (graphics::available()) {
        // Herkunft und Lizenzen, kurz (vollständig im Fenster «Über TANGENTA» und in den Lizenzdateien)
        auto* credits = new QLabel(SimpleSidebar::tr("Grafiken: Microsoft Fluent Emoji (MIT) · OpenMoji – the open-source emoji and icon project. "
                                                     "License: CC BY-SA 4.0 · Simple Icons (CC0). Logos sind Marken ihrer Inhaber."),
                                   body);
        credits->setObjectName(QStringLiteral("simpleGraphicsCredits"));
        credits->setWordWrap(true);
        theme::bind(credits, [credits] { credits->setStyleSheet(theme::hintStyle() + QStringLiteral(" font-size: 11px;")); });
        box->addSpacing(8);
        box->addWidget(credits);
    }
    box->addStretch(1);
    m_setsPage->setWidget(body);
    m_setsPage->viewport()->setAutoFillBackground(false);
    body->setAutoFillBackground(false);
}

void GraphicsPane::showQuery(const QString& query)
{
    buildSets();
    m_query = query.trimmed();
    if (m_query.isEmpty() && m_set.isEmpty()) {
        m_stack->setCurrentWidget(m_setsPage);
        updateHead();
        return;
    }
    if (!m_query.isEmpty())
        m_set.clear();
    fillList();
}

void GraphicsPane::openSet(const QString& id)
{
    buildSets();
    if (!graphics::findSet(id))
        return;
    m_set = id;
    m_query.clear();
    {
        // Suche im Abschnitt leeren, ohne neu zu suchen (das Feld gehört dem Register)
        if (QLineEdit* search = m_reg.sectionSearchField()) {
            const QSignalBlocker block(search);
            search->clear();
        }
    }
    m_style = 0;
    {
        const QSignalBlocker block(m_chips.first());
        for (QToolButton* chip : std::as_const(m_chips)) {
            const QSignalBlocker b(chip);
            chip->setChecked(chip == m_chips.first());
        }
    }
    fillList();
}

void GraphicsPane::setStyleFilter(int style)
{
    if (style >= 0 && style < m_chips.size())
        m_chips[style]->setChecked(true); // toggled füllt die Liste
}

void GraphicsPane::fillList()
{
    const graphics::Set* set = m_set.isEmpty() ? nullptr : graphics::findSet(m_set);
    QList<int> items;
    if (!m_query.isEmpty()) {
        for (const Catalog::Group& g : m_reg.catalog().search(m_query, Section::Graphics))
            items << g.items;
    } else if (set) {
        items = catalogItems(set->items);
    }
    const bool logos = set && set->logos;
    m_chipRow->setVisible(!logos);
    if (!logos && m_style != 0) {
        QList<int> filtered;
        for (int k : std::as_const(items)) {
            const int g = m_reg.catalog().elements()[k].graphic;
            if (g >= 0 && matchesStyle(m_style, graphics::all()[g].collection))
                filtered << k;
        }
        items = filtered;
    }
    if (!m_query.isEmpty())
        m_count->setText(items.isEmpty() ? SimpleSidebar::tr("Keine Grafik gefunden. Versuchen Sie ein anderes Wort, zum Beispiel «Herz», «Katze» oder «Pizza».")
                                         : SimpleSidebar::tr("%n Treffer", nullptr, int(items.size())));
    else
        m_count->setText(SimpleSidebar::tr("%n Grafiken", nullptr, int(items.size())));
    m_count->setWordWrap(true);
    m_list->setItems(items);
    m_list->scrollToTop();
    m_stack->setCurrentWidget(m_listPage);
    updateHead();
}

bool GraphicsPane::back()
{
    if (m_stack->currentWidget() == m_setsPage)
        return false;
    m_set.clear();
    if (!m_query.isEmpty()) {
        m_query.clear();
        if (QLineEdit* search = m_reg.sectionSearchField()) {
            const QSignalBlocker block(search);
            search->clear();
        }
    }
    m_stack->setCurrentWidget(m_setsPage);
    updateHead();
    return true;
}

void GraphicsPane::leave()
{
    m_set.clear();
    m_query.clear();
    if (m_back)
        m_back->setText(SimpleSidebar::tr("‹ Elemente"));
    if (m_stack)
        m_stack->setCurrentWidget(m_setsPage);
}

void GraphicsPane::updateHead()
{
    const graphics::Set* set = m_set.isEmpty() ? nullptr : graphics::findSet(m_set);
    const bool inner = m_stack->currentWidget() == m_listPage;
    if (m_back) {
        m_back->setText(inner ? SimpleSidebar::tr("‹ Grafiken") : SimpleSidebar::tr("‹ Elemente"));
        m_back->setToolTip(inner ? SimpleSidebar::tr("Zurück zu allen Themen der Grafiken") : SimpleSidebar::tr("Zurück zur Übersicht der Elemente"));
    }
    if (m_title)
        m_title->setText(set ? set->name : sectionName(Section::Graphics));
}

QString GraphicsPane::page() const
{
    if (m_stack->currentWidget() == m_setsPage)
        return QStringLiteral("sets");
    return m_set.isEmpty() ? QStringLiteral("results") : QStringLiteral("set:") + m_set;
}

QList<TileView*> GraphicsPane::views() const
{
    if (!isVisible())
        return {};
    if (m_stack->currentWidget() == m_listPage)
        return {m_list};
    return m_setOrder;
}

} // namespace vek::simple
