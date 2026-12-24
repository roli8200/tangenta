#include "SimpleLabelPanel.h"

#include "Canvas.h"
#include "Editor.h"
#include "LabelModel.h"
#include "Labels.h"
#include "LabelUi.h"
#include "Options.h"
#include "Theme.h"

#include <QCoreApplication>
#include <QAbstractButton>
#include <QApplication>
#include <QClipboard>
#include <QEvent>
#include <QHelpEvent>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QGridLayout>
#include <QInputDialog>
#include <QKeyEvent>
#include <QLabel>
#include <QMenu>
#include <QMouseEvent>
#include <QPainter>
#include <QPushButton>
#include <QFontMetrics>
#include <QScrollArea>
#include <QScrollBar>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QStackedWidget>
#include <QStyledItemDelegate>
#include <QStyle>
#include <QTableWidget>
#include <QTimer>
#include <QToolButton>
#include <QToolTip>
#include <QVBoxLayout>
#include <QWheelEvent>

#include <algorithm>

namespace vek {

// --- Liste --------------------------------------------------------------------------------------------------------------------

namespace {

// Zeilen der Liste flach markieren (ganze Zeile, ohne die Pille mancher Systemstile): Hintergrund, Warnfarbe und Auswahl zeichnet der
// Delegierte selbst, den Text der Stil ohne Auswahlzustand (so bleibt geerbter grauer Text auch in der gewählten Zeile grau)
class FlatRowDelegate final : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override
    {
        const QVariant background = index.data(Qt::BackgroundRole);
        if (background.canConvert<QBrush>() && background.value<QBrush>().style() != Qt::NoBrush)
            painter->fillRect(option.rect, background.value<QBrush>());
        if (option.state & QStyle::State_Selected)
            painter->fillRect(option.rect, theme::pick(QColor(0xd6, 0xe4, 0xf7), QColor(0x27, 0x40, 0x60)));
        QStyleOptionViewItem opt(option);
        opt.state &= ~(QStyle::State_Selected | QStyle::State_HasFocus | QStyle::State_MouseOver);
        QStyledItemDelegate::paint(painter, opt, index);
    }

protected:
    void initStyleOption(QStyleOptionViewItem* option, const QModelIndex& index) const override
    {
        QStyledItemDelegate::initStyleOption(option, index);
        option->backgroundBrush = Qt::NoBrush; // schon gezeichnet
    }
};

} // namespace

SimpleLabelPanel::SimpleLabelPanel(QWidget* parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("simpleLabelPanel"));
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(labelui::kMargin, 4, labelui::kMargin, labelui::kMargin);
    outer->setSpacing(labelui::kGap);
    // Kopfzeile des Abschnitts «Liste»: Titel, rechts leise «13 Zeilen · adressen.csv»; im Andockfenster klappt sie auf und zu
    m_header = new LabelSectionHeader(tr("2  Liste"), QStringLiteral("list"), this);
    outer->addWidget(m_header);
    m_body = new QWidget(this);
    m_body->setObjectName(QStringLiteral("simpleLabelPanelBody"));
    auto* bodyLayout = new QVBoxLayout(m_body);
    bodyLayout->setContentsMargins(0, 0, 0, 0);
    bodyLayout->setSpacing(0);
    outer->addWidget(m_body, 1);

    m_stack = new QStackedWidget(m_body);
    bodyLayout->addWidget(m_stack, 1);

    // Seite 0: die Liste
    auto* listPage = new QWidget(m_stack);
    auto* lv = new QVBoxLayout(listPage);
    lv->setContentsMargins(0, 0, 0, 0);
    lv->setSpacing(labelui::kTight);
    // Eine flache Werkzeugzeile: Importieren | Neues Etikett, Zeile löschen | Spalten (Menü), bei Inventar Nummern; rechts ‹ n von m ›
    auto* top = new QHBoxLayout;
    top->setContentsMargins(0, 0, 0, 0);
    top->setSpacing(2);
    m_import = labelui::toolButton(listPage, QStringLiteral("simpleLabelImport"), QStringLiteral("label-import"), tr("Importieren …"),
                                   tr("Liste importieren: aus einer Datei holen (CSV, Excel, Calc)"));
    m_addRow = labelui::toolButton(listPage, QStringLiteral("simpleLabelAddRow"), QStringLiteral("label-row-add"), tr("Neues Etikett"),
                                   tr("Neues Etikett: eine neue Zeile hinter der gewählten (%1). Aus Excel kopierte Zellen lassen sich auch einfügen (Strg+V).")
                                       .arg(QKeySequence(Qt::CTRL | Qt::Key_Return).toString(QKeySequence::NativeText)));
    m_delete = labelui::toolButton(listPage, QStringLiteral("simpleLabelDeleteRows"), QStringLiteral("label-row-delete"), tr("Zeile löschen"),
                                   tr("Zeile löschen: die gewählten Zeilen (Entf)"));
    m_columns = labelui::toolButton(listPage, QStringLiteral("simpleLabelColumns"), QStringLiteral("label-columns"), tr("Spalten"),
                                    tr("Spalten: hinzufügen, umbenennen oder löschen"));
    m_columns->setPopupMode(QToolButton::InstantPopup);
    auto* colMenu = new QMenu(m_columns);
    colMenu->setObjectName(QStringLiteral("simpleLabelColumnMenu"));
    colMenu->addAction(tr("Spalte hinzufügen …"), this, [this] { emit addColumnRequested(); });
    colMenu->addAction(tr("Spalte umbenennen …"), this, [this] {
        if (m_table->currentColumn() >= 0 && m_table->currentColumn() < m_names.size())
            emit renameColumnRequested(m_table->currentColumn());
    });
    colMenu->addAction(tr("Spalte löschen"), this, [this] {
        if (m_table->currentColumn() >= 0 && m_table->currentColumn() < m_names.size())
            emit removeColumnRequested(m_table->currentColumn());
    });
    colMenu->addSeparator();
    colMenu->addAction(tr("Nummern erzeugen …"), this, [this] { emit numbersRequested(); });
    m_columns->setMenu(colMenu);
    m_numbers = labelui::toolButton(listPage, QStringLiteral("simpleLabelNumbers"), QStringLiteral("page-number"), tr("Nummern erzeugen …"),
                                    tr("Nummern erzeugen: fortlaufend, z. B. INV-001 bis INV-120"));
    auto group = [top, listPage] {
        top->addSpacing(labelui::kTight - 2);
        top->addWidget(labelui::separator(listPage), 0, Qt::AlignVCenter);
        top->addSpacing(labelui::kTight - 2);
    };
    top->addWidget(m_import);
    group();
    top->addWidget(m_addRow);
    top->addWidget(m_delete);
    group();
    top->addWidget(m_columns);
    top->addWidget(m_numbers);
    top->addStretch(1);
    // Blätterzeile ‹ «n von m» › rechts in derselben Zeile (die Leiste setzt sie ein, setNavigation)
    m_navHost = new QWidget(listPage);
    m_navHost->setObjectName(QStringLiteral("simpleLabelNavigation"));
    auto* navLayout = new QHBoxLayout(m_navHost);
    navLayout->setContentsMargins(0, 0, 0, 0);
    top->addWidget(m_navHost);
    lv->addLayout(top);
    // Freundlicher Platzhalter, solange die Liste leer ist
    m_empty = new QLabel(tr("Noch keine Liste · Importieren … oder direkt Zeilen tippen"), listPage);
    m_empty->setObjectName(QStringLiteral("simpleLabelEmpty"));
    m_empty->setWordWrap(true);
    m_empty->setProperty("muted", true);
    m_empty->hide();
    lv->addWidget(m_empty);

    m_table = new QTableWidget(listPage);
    m_table->setObjectName(QStringLiteral("simpleLabelTable"));
    m_table->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows); // die ganze Zeile ist das Etikett
    m_table->setAlternatingRowColors(false);
    m_table->setItemDelegate(new FlatRowDelegate(m_table));
    m_table->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed | QAbstractItemView::AnyKeyPressed);
    m_table->verticalHeader()->setDefaultSectionSize(labelui::kRow);
    m_table->verticalHeader()->setSectionsClickable(true);
    m_table->verticalHeader()->setDefaultAlignment(Qt::AlignCenter);
    m_table->horizontalHeader()->setSectionsClickable(true);
    m_table->horizontalHeader()->setHighlightSections(false);
    m_table->verticalHeader()->setHighlightSections(false);
    m_table->horizontalHeader()->setStretchLastSection(false);
    m_table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_table->horizontalHeader()->setFixedHeight(labelui::kRow + 2);
    m_table->horizontalHeader()->setContextMenuPolicy(Qt::CustomContextMenu);
    m_table->horizontalHeader()->setToolTip(tr("Klick: Feld ins Etikett einfügen. Doppelklick: Spalte umbenennen."));
    m_table->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_table->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_table->installEventFilter(this);
    lv->addWidget(m_table, 1);

    // Warnung unter der Liste: schmale Meldungszeile
    m_warning = new QFrame(listPage);
    m_warning->setObjectName(QStringLiteral("simpleLabelWarning"));
    auto* wl = new QHBoxLayout(m_warning);
    wl->setContentsMargins(8, 4, 8, 4);
    m_warningText = new QLabel(m_warning);
    m_warningText->setWordWrap(true);
    wl->addWidget(m_warningText);
    m_warning->setVisible(false);
    lv->addSpacing(labelui::kTight);
    lv->addWidget(m_warning);
    m_summary = new QLabel(listPage);
    m_summary->setObjectName(QStringLiteral("simpleLabelSummary"));
    m_summary->setWordWrap(true);
    lv->addWidget(m_summary);
    m_stack->addWidget(listPage);

    // Seite 1: ohne Liste. Eigenschaftszeile «Anzahl», darunter die Erklärung und der Link «Liste anlegen»
    auto* single = new QWidget(m_stack);
    auto* sv = new QVBoxLayout(single);
    sv->setContentsMargins(0, 0, 0, 0);
    sv->setSpacing(labelui::kTight);
    auto* same = new QLabel(tr("Dasselbe Etikett auf allen Plätzen"), single);
    same->setObjectName(QStringLiteral("simpleLabelSame"));
    same->setFixedHeight(labelui::kRow);
    sv->addWidget(same);
    auto* row = new QHBoxLayout;
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(0);
    row->addWidget(labelui::propertyLabel(tr("Anzahl"), single));
    m_count = new QSpinBox(single);
    m_count->setObjectName(QStringLiteral("simpleLabelSingleCount"));
    m_count->setRange(0, 9999);
    m_count->setSpecialValueText(tr("ganzer Bogen"));
    m_count->setValue(0);
    m_count->setFixedHeight(labelui::kRow);
    m_count->setMinimumWidth(136); // «ganzer Bogen» und die Pfeile, auch im Stil von Windows 11
    row->addWidget(m_count);
    row->addStretch(1);
    sv->addLayout(row);
    auto* explain = new QLabel(tr("Das Etikett wird so oft gedruckt, wie Sie hier angeben, oder auf alle freien Plätze des Bogens."), single);
    explain->setObjectName(QStringLiteral("simpleLabelExplain"));
    explain->setWordWrap(true);
    sv->addWidget(explain);
    m_createList = labelui::linkButton(single, QStringLiteral("simpleLabelCreateList"), tr("Liste anlegen"),
                                       tr("Für jedes Etikett eine Zeile: Namen, Adressen oder Nummern aus einer Liste"));
    auto* cl = new QHBoxLayout;
    cl->setContentsMargins(0, 0, 0, 0);
    cl->addWidget(m_createList);
    cl->addStretch(1);
    sv->addLayout(cl);
    sv->addStretch(1);
    m_stack->addWidget(single);

    theme::bind(this, [this] {
        setStyleSheet(labelui::css() + theme::css(QStringLiteral(R"(
            QFrame#simpleLabelWarning { background: @{#fff4e5|#3a2f1e}; border: 1px solid @{#f0c890|#6a5328}; border-radius: 2px; }
            QFrame#simpleLabelWarning QLabel { color: @warning; }
            QLabel#simpleLabelSummary, QLabel#simpleLabelEmpty, QLabel#simpleLabelExplain, QLabel#simpleLabelSame { color: @mutedText; }
            QTableWidget#simpleLabelTable { border: 1px solid @fieldBorder; background: @field; color: @text; gridline-color: @{#e6e8ec|#2f343d}; }
            QTableWidget#simpleLabelTable QHeaderView { background: @bar; border: 0; }
            QTableWidget#simpleLabelTable QHeaderView::section:horizontal { background: @bar; color: @text; border: 0;
                border-right: 1px solid @{#e1e4e8|#363c46}; border-bottom: 1px solid @barBorder; padding: 0 6px; }
            QTableWidget#simpleLabelTable QHeaderView::section:vertical { background: @bar; color: @mutedText; border: 0;
                border-right: 1px solid @barBorder; border-bottom: 1px solid @{#e6e8ec|#2f343d}; padding: 0 5px; }
            QTableWidget#simpleLabelTable QTableCornerButton::section { background: @bar; border: 0; border-right: 1px solid @barBorder;
                border-bottom: 1px solid @barBorder; }
        )")) + labelui::scrollBarCss());
    });

    labelui::setAccent(m_import, false);
    m_table->setMinimumHeight(m_table->verticalHeader()->defaultSectionSize() * 6 + 8 + 10); // Kopf, fünf Zeilen und der schmale Rollbalken
    connect(m_header, &LabelSectionHeader::toggled, this, [this] {
        applyOpen();
        emit openChanged(isOpenNow());
    });
    setDockMode(false);
    connect(m_import, &QToolButton::clicked, this, &SimpleLabelPanel::importRequested);
    connect(m_createList, &QToolButton::clicked, this, &SimpleLabelPanel::createListRequested);
    connect(m_addRow, &QToolButton::clicked, this, &SimpleLabelPanel::addRowRequested);
    connect(m_delete, &QToolButton::clicked, this, [this] { emit deleteRowsRequested(selectedRows()); });
    connect(m_numbers, &QToolButton::clicked, this, &SimpleLabelPanel::numbersRequested);
    connect(m_count, &QSpinBox::valueChanged, this, [this](int n) {
        if (!m_busy)
            emit singleCountChanged(n);
    });
    connect(m_table, &QTableWidget::cellChanged, this, [this](int row, int column) {
        if (m_busy)
            return;
        const QTableWidgetItem* item = m_table->item(row, column);
        if (!item)
            return;
        if (column == m_names.size()) {
            const int n = parseCount(item->text());
            if (n < 0) {
                const QSignalBlocker b(m_table);
                m_table->item(row, column)->setText(item->data(Qt::UserRole).toString());
                return;
            }
            emit countEdited(row, n);
        } else {
            // Geerbter (grauer) Text unverändert: die Zelle bleibt leer
            const QVariant inherited = item->data(Qt::UserRole + 1);
            if (inherited.isValid() && item->text() == inherited.toString())
                return;
            emit cellEdited(row, column, item->text());
        }
    });
    connect(m_table, &QTableWidget::currentCellChanged, this, [this](int row, int, int, int) {
        if (!m_busy && row >= 0)
            emit rowSelected(row);
    });
    // Klick auf den Spaltenkopf fügt das Feld ein, Doppelklick benennt um (Klick erst nach dem Doppelklickabstand)
    auto* headerTimer = new QTimer(this);
    headerTimer->setSingleShot(true);
    auto pending = std::make_shared<int>(-1);
    connect(headerTimer, &QTimer::timeout, this, [this, pending] {
        if (*pending >= 0 && *pending < m_names.size())
            emit insertFieldRequested(m_names[*pending]);
        *pending = -1;
    });
    connect(m_table->horizontalHeader(), &QHeaderView::sectionClicked, this, [this, headerTimer, pending](int column) {
        if (column >= m_names.size())
            return;
        *pending = column;
        headerTimer->start(QApplication::doubleClickInterval());
    });
    connect(m_table->horizontalHeader(), &QHeaderView::sectionDoubleClicked, this, [this, headerTimer, pending](int column) {
        headerTimer->stop();
        *pending = -1;
        if (column < m_names.size())
            emit renameColumnRequested(column);
    });
    connect(m_table->horizontalHeader(), &QWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
        const int column = m_table->horizontalHeader()->logicalIndexAt(pos);
        if (column >= 0 && column < m_names.size())
            showColumnMenu(m_table->horizontalHeader()->mapToGlobal(pos), column);
    });
    m_table->viewport()->installEventFilter(this);
}

void SimpleLabelPanel::setNavigation(QWidget* navigation)
{
    if (!navigation)
        return;
    // Eine Blätterzeile: die der anderen Leiste (Einfach oder Andockfenster) geht zurück zu ihrem Besitzer
    QLayout* layout = m_navHost->layout();
    for (int i = layout->count() - 1; i >= 0; --i)
        if (QWidget* old = layout->itemAt(i)->widget(); old && old != navigation) {
            layout->removeWidget(old);
            old->hide();
            old->setParent(nullptr);
        }
    layout->addWidget(navigation);
    navigation->show();
}

void SimpleLabelPanel::showColumnMenu(const QPoint& globalPos, int column)
{
    QMenu menu(this);
    menu.setObjectName(QStringLiteral("simpleLabelHeaderMenu"));
    menu.addAction(tr("Feld {%1} einfügen").arg(m_names.value(column)), this, [this, column] { emit insertFieldRequested(m_names.value(column)); });
    menu.addAction(tr("Spalte umbenennen …"), this, [this, column] { emit renameColumnRequested(column); });
    menu.addAction(tr("Spalte «%1» löschen").arg(m_names.value(column)), this, [this, column] { emit removeColumnRequested(column); });
    menu.exec(globalPos);
}

int SimpleLabelPanel::parseCount(const QString& text)
{
    const QString t = text.trimmed().toLower();
    if (t.isEmpty())
        return 1;
    if (t.startsWith(QLatin1String("ganz")) || t.startsWith(QLatin1String("bogen")) || t.startsWith(QLatin1String("alle")) || t == QLatin1String("0"))
        return 0;
    bool ok = false;
    const int n = t.toInt(&ok);
    return ok && n >= 1 && n <= 9999 ? n : -1;
}

QString SimpleLabelPanel::countText(int count)
{
    return count == 0 ? tr("ganzer Bogen") : QString::number(count);
}

QList<int> SimpleLabelPanel::selectedRows() const
{
    QSet<int> rows;
    for (const QModelIndex& index : m_table->selectionModel()->selectedIndexes())
        rows.insert(index.row());
    if (rows.isEmpty() && m_table->currentRow() >= 0)
        rows.insert(m_table->currentRow());
    QList<int> out(rows.cbegin(), rows.cend());
    std::sort(out.begin(), out.end());
    return out;
}

void SimpleLabelPanel::fillItem(int row, int column, const QString& text, bool warn)
{
    QTableWidgetItem* item = m_table->item(row, column);
    if (!item) {
        item = new QTableWidgetItem;
        m_table->setItem(row, column, item);
    }
    if (item->text() != text)
        item->setText(text);
    item->setData(Qt::UserRole, text);
    if (column == m_names.size())
        item->setTextAlignment(Qt::AlignCenter);
    if (warn) {
        item->setBackground(theme::pick(QColor(0xff, 0xd9, 0xb0), QColor(0x6b, 0x4a, 0x20)));
        item->setToolTip(tr("Passt auch verkleinert nicht auf das Etikett: kürzen oder ein grösseres Etikett wählen."));
    } else {
        item->setData(Qt::BackgroundRole, QVariant());
        item->setToolTip(QString());
    }
}

void SimpleLabelPanel::setState(const State& state)
{
    m_busy = true;
    m_inventory = state.inventory;
    m_stack->setCurrentIndex(state.hasList ? 0 : 1);
    m_count->setValue(state.singleCount);
    m_summary->setText(state.summary);
    m_summary->setVisible(false); // die Zusammenfassung steht leise in der Kopfzeile «4 Drucken»
    if (state.hasList) {
        const QStringList names = state.table.columns();
        const int rows = state.table.rowCount();
        const bool sameShape = names == m_names && m_table->rowCount() == rows;
        if (!sameShape) {
            const int row = m_table->currentRow(), col = m_table->currentColumn();
            m_names = names;
            m_table->setColumnCount(names.size() + 1);
            m_table->setRowCount(rows);
            QStringList heads = names;
            heads << tr("Anzahl");
            m_table->setHorizontalHeaderLabels(heads);
            for (int c = 0; c < names.size(); ++c)
                m_table->horizontalHeaderItem(c)->setToolTip(tr("Feld {%1}: Klick fügt es ins Etikett ein").arg(names[c]));
            m_table->horizontalHeaderItem(names.size())->setToolTip(tr("Wie oft das Etikett gedruckt wird (ganzer Bogen = alle freien Plätze)"));
            m_table->setWordWrap(false);
            // Spalten so breit wie ihr Inhalt (gekappt), die letzte Spalte der Liste füllt den Rest; «Anzahl» schmal am Ende (fitColumns)
            QHeaderView* head = m_table->horizontalHeader();
            head->setMinimumSectionSize(48);
            for (int c = 0; c < names.size(); ++c)
                head->setSectionResizeMode(c, QHeaderView::Interactive);
            head->setSectionResizeMode(names.size(), QHeaderView::Fixed);
            m_table->setColumnWidth(names.size(), 64);
            m_fitColumns = true;
            if (row >= 0 && row < rows && col >= 0 && col <= names.size())
                m_table->setCurrentCell(row, col);
        }
        const QSet<int> warn(state.tooLong.cbegin(), state.tooLong.cend());
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < names.size(); ++c) {
                fillItem(r, c, state.table.cell(r, c), warn.contains(r));
                // Textspalte: eigene Werte fett, geerbte (leere Zelle = wie alle) grau mit dem Text der Gestaltung
                QTableWidgetItem* item = m_table->item(r, c);
                QFont f = item->font();
                const auto rowInherited = state.inherited.constFind(r);
                const auto inherited = rowInherited == state.inherited.cend() ? QHash<int, QString>::const_iterator() : rowInherited->constFind(c);
                if (rowInherited != state.inherited.cend() && inherited != rowInherited->cend()) {
                    const bool own = !state.table.cell(r, c).isEmpty();
                    if (!own)
                        item->setText(*inherited);
                    item->setData(Qt::UserRole + 1, own ? QVariant() : QVariant(*inherited));
                    item->setForeground(own ? QBrush() : QBrush(theme::color(theme::Ui::FaintText)));
                    f.setBold(own);
                } else {
                    item->setData(Qt::UserRole + 1, QVariant());
                    item->setForeground(QBrush());
                    f.setBold(false);
                }
                item->setFont(f);
            }
            fillItem(r, names.size(), countText(state.table.count(r)), warn.contains(r));
        }
        if (m_fitColumns) {
            m_fitColumns = false;
            m_contentWidths.clear();
            for (int c = 0; c < names.size(); ++c) {
                m_table->resizeColumnToContents(c); // Inhalt und Kopf
                m_contentWidths << std::clamp(m_table->columnWidth(c) + 4, 56, 180);
            }
            for (int c = 0; c < names.size(); ++c)
                m_table->setColumnWidth(c, m_contentWidths[c]);
            fitColumns();
        }
        if (state.currentRow >= 0 && state.currentRow < rows && m_table->currentRow() != state.currentRow)
            m_table->setCurrentCell(state.currentRow, std::max(0, m_table->currentColumn()));
        QStringList messages;
        if (!warn.isEmpty())
            messages << tr("%n Zeile(n) passen auch verkleinert nicht auf das Etikett (orange)", nullptr, int(warn.size()));
        for (const QString& name : state.orphans)
            messages << tr("Im Etikett steht {%1}, aber die Liste hat keine Spalte «%1».").arg(name);
        m_warning->setVisible(!messages.isEmpty());
        m_warningText->setText(messages.join(QLatin1Char('\n')));
    } else {
        m_names.clear();
        m_table->setRowCount(0);
        m_table->setColumnCount(0);
        m_warning->setVisible(false);
    }
    m_numbers->setVisible(m_inventory);
    // Kopfzeile: «13 Zeilen · adressen.csv»; der Platzhalter und der blaue Knopf gelten, solange die Liste leer ist
    int filled = 0;
    if (state.hasList)
        for (int r = 0; r < state.table.rowCount(); ++r)
            filled += !state.table.rowIsEmpty(r);
    QStringList info;
    if (state.hasList && filled > 0)
        info << (filled == 1 ? tr("1 Zeile") : tr("%1 Zeilen").arg(filled));
    if (state.hasList && !state.table.source.isEmpty())
        info << state.table.source;
    m_header->setInfo(info.join(QStringLiteral(" · ")));
    m_empty->setVisible(state.hasList && filled == 0);
    // Leere Liste: «Importieren …» mit Text und blau (der eine Weg weiter); sonst nur das Symbol in der Werkzeugzeile
    const bool emptyList = state.hasList && filled == 0;
    m_import->setToolButtonStyle(emptyList ? Qt::ToolButtonTextBesideIcon : Qt::ToolButtonIconOnly);
    labelui::setAccent(m_import, emptyList);
    labelui::repolish(m_import);
    m_busy = false;
}

// Mindestbreite nach Text und Rand: der Text wird nie abgeschnitten. Die Schriftgrösse und der Stil stehen erst fest, wenn das Fenster
// sie vorgibt; darum auch beim Zeigen (und mit Reserve, das Raster der Plattformstile schwankt).
void SimpleLabelPanel::fitButtons()
{
    // Werkzeugknöpfe richten sich nach ihrem Inhalt (Symbol oder Symbol und Text, je nach Zustand); der Link schneidet seinen Text nie ab
    for (QAbstractButton* b : std::initializer_list<QAbstractButton*>{m_import, m_addRow, m_delete, m_columns, m_numbers})
        b->setMinimumWidth(labelui::kRow);
    m_createList->setMinimumWidth(0);
    m_createList->ensurePolished();
    m_createList->setMinimumWidth(m_createList->sizeHint().width());
}

void SimpleLabelPanel::showEvent(QShowEvent* e)
{
    QWidget::showEvent(e);
    fitButtons();
}

void SimpleLabelPanel::setDockMode(bool dock)
{
    m_dock = dock;
    m_header->setCollapsible(dock);
    applyOpen();
}

bool SimpleLabelPanel::isOpenNow() const
{
    return !m_dock || m_header->isOpen();
}

// Zugeklappt (nur im Andockfenster): der Inhalt verschwindet, der Abschnitt ist nur noch so hoch wie seine Kopfzeile
void SimpleLabelPanel::applyOpen()
{
    const bool open = isOpenNow();
    m_body->setVisible(open);
    const QMargins m = layout()->contentsMargins();
    setMaximumHeight(open ? QWIDGETSIZE_MAX : m_header->height() + m.top() + m.bottom());
}

// Die letzte Spalte der Liste füllt die freie Breite (die anderen bleiben, wie sie sind; reicht der Platz nicht, rollt die Liste seitwärts)
void SimpleLabelPanel::fitColumns()
{
    const int last = int(m_names.size()) - 1;
    if (last < 0 || m_contentWidths.size() != m_names.size())
        return;
    int others = 0;
    for (int c = 0; c < m_table->columnCount(); ++c)
        if (c != last)
            others += m_table->columnWidth(c);
    const int room = m_table->viewport()->width() - others;
    m_table->setColumnWidth(last, std::max(m_contentWidths[last], room));
}

bool SimpleLabelPanel::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_table && event->type() == QEvent::Resize)
        QTimer::singleShot(0, this, [this] { fitColumns(); });
    // Strg+V und Entf gehören der Liste, nicht den gleichnamigen Befehlen des Hauptfensters (sonst landet der Text in
    // «Fortgeschritten» auf der Zeichenfläche): die Kürzel zurückhalten, dann kommt der Tastendruck hier an
    if (watched == m_table && event->type() == QEvent::ShortcutOverride) {
        auto* key = static_cast<QKeyEvent*>(event);
        QWidget* focus = QApplication::focusWidget();
        const bool editing = focus && focus != m_table && m_table->isAncestorOf(focus);
        if (!editing && ((key->key() == Qt::Key_Delete && key->modifiers() == Qt::NoModifier) || key->matches(QKeySequence::Paste))) {
            event->accept();
            return true;
        }
    }
    if (watched == m_table && event->type() == QEvent::KeyPress) {
        auto* key = static_cast<QKeyEvent*>(event);
        QWidget* focus = QApplication::focusWidget();
        const bool editing = focus && focus != m_table && m_table->isAncestorOf(focus); // eine Zelle wird bearbeitet
        if (!editing && key->key() == Qt::Key_Delete && key->modifiers() == Qt::NoModifier) {
            emit deleteRowsRequested(selectedRows());
            return true;
        }
        if (!editing && key->matches(QKeySequence::Paste)) {
            const QString text = QApplication::clipboard()->text();
            if (!text.isEmpty()) {
                QList<QStringList> cells;
                QString body = text;
                body.replace(QStringLiteral("\r\n"), QStringLiteral("\n"));
                if (body.endsWith(QLatin1Char('\n')))
                    body.chop(1);
                for (const QString& line : body.split(QLatin1Char('\n')))
                    cells.append(line.split(QLatin1Char('\t')));
                emit pasted(std::max(0, m_table->currentRow()), std::max(0, m_table->currentColumn()), cells);
                return true;
            }
        }
    }
    return QWidget::eventFilter(watched, event);
}

// --- Bögen --------------------------------------------------------------------------------------------------------------------

class SheetView : public QWidget {
    Q_DECLARE_TR_FUNCTIONS(vek::SheetView) // ohne Q_OBJECT sonst unter «QWidget» übersetzt (blieb deutsch)

public:
    SheetView(SimpleLabelSheets& owner, int index) : QWidget(&owner), m_owner(owner), m_index(index)
    {
        setMouseTracking(true);
        setObjectName(QStringLiteral("simpleLabelSheet-%1").arg(index));
    }

    int slotAt(const QPoint& pos) const
    {
        const LabelStock& stock = m_owner.m_imposition->stock;
        const double px = width() / std::max(1.0, stock.sheet.width());
        const QPointF mm(pos.x() / px, pos.y() / px);
        for (int i = 0; i < stock.perSheet(); ++i) {
            QPainterPath path = stock.outline();
            path.translate(stock.labelOrigin(i));
            if (path.contains(mm))
                return i;
        }
        return -1;
    }

    QRectF slotRect(int slot) const
    {
        const LabelStock& stock = m_owner.m_imposition->stock;
        const double px = width() / std::max(1.0, stock.sheet.width());
        const QRectF mm = stock.labelRect(slot);
        return QRectF(mm.x() * px, mm.y() * px, mm.width() * px, mm.height() * px);
    }

    void invalidate()
    {
        m_image = QImage();
        update();
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        const qreal dpr = devicePixelRatioF();
        const int pxWidth = int(width() * dpr);
        if (m_image.isNull() || m_image.width() != pxWidth) {
            m_image = m_owner.renderSheet(m_index, pxWidth);
            m_image.setDevicePixelRatio(dpr);
        }
        p.drawImage(0, 0, m_image);
        const LabelStock& stock = m_owner.m_imposition->stock;
        p.setRenderHint(QPainter::Antialiasing, true);
        // Das jetzige Etikett mit Rahmen, Etiketten mit eigenen Werten mit orangem Punkt (alle Bögen)
        const double pxAll = width() / std::max(1.0, stock.sheet.width());
        for (auto it = m_owner.m_slotRows.value(m_index).cbegin(); it != m_owner.m_slotRows.value(m_index).cend(); ++it) {
            const int slot = it.key(), row = it.value();
            if (slot >= stock.perSheet())
                continue;
            if (row == m_owner.m_currentRow) {
                QPainterPath path = stock.outline();
                path.translate(stock.labelOrigin(slot));
                p.setBrush(Qt::NoBrush);
                p.setPen(QPen(theme::color(theme::Ui::Accent), 2.5));
                p.drawPath(QTransform::fromScale(pxAll, pxAll).map(path));
            }
            if (m_owner.m_deviating.contains(row)) {
                const QRectF r = slotRect(slot);
                const double d = std::clamp(std::min(r.width(), r.height()) * 0.16, 5.0, 9.0);
                p.setPen(QPen(Qt::white, 1));
                p.setBrush(QColor(0xe8, 0x89, 0x0c));
                p.drawEllipse(QPointF(r.right() - d * 1.1, r.top() + d * 1.1), d / 2, d / 2);
            }
        }
        if (m_index == 0) {
            // Benutzte Plätze: abgedunkelt mit Kreuz
            for (int slot : std::as_const(m_owner.m_used)) {
                if (slot >= stock.perSheet())
                    continue;
                const double px = width() / std::max(1.0, stock.sheet.width());
                QPainterPath path = stock.outline();
                path.translate(stock.labelOrigin(slot));
                const QPainterPath scaled = QTransform::fromScale(px, px).map(path);
                p.fillPath(scaled, QColor(60, 60, 60, 150));
                const QRectF r = slotRect(slot);
                p.setPen(QPen(QColor(255, 255, 255, 220), 1.5));
                const double m = std::min(r.width(), r.height()) * 0.25;
                p.drawLine(QPointF(r.center().x() - m, r.center().y() - m), QPointF(r.center().x() + m, r.center().y() + m));
                p.drawLine(QPointF(r.center().x() - m, r.center().y() + m), QPointF(r.center().x() + m, r.center().y() - m));
            }
        }
        {
            if (m_hover >= 0 && m_hover < stock.perSheet()) {
                QPainterPath path = stock.outline();
                path.translate(stock.labelOrigin(m_hover));
                const double px = width() / std::max(1.0, stock.sheet.width());
                p.setPen(QPen(theme::color(theme::Ui::Accent), 2));
                p.setBrush(Qt::NoBrush);
                p.drawPath(QTransform::fromScale(px, px).map(path));
            }
        }
    }

    void mouseMoveEvent(QMouseEvent* e) override
    {
        const int slot = slotAt(e->pos());
        if (slot != m_hover) {
            m_hover = slot;
            setCursor(slot >= 0 ? Qt::PointingHandCursor : Qt::ArrowCursor);
            update();
        }
    }

    void leaveEvent(QEvent*) override
    {
        m_hover = -1;
        update();
    }

    void mousePressEvent(QMouseEvent* e) override
    {
        if (e->button() != Qt::LeftButton)
            return;
        const int slot = slotAt(e->pos());
        if (slot < 0)
            return;
        if (m_owner.m_usedMode) {
            if (m_index != 0) {
                QToolTip::showText(e->globalPosition().toPoint(), tr("Nur im ersten Bogen können Plätze schon benutzt sein."), this);
                return;
            }
            m_owner.toggleSlot(slot);
            return;
        }
        const int row = m_owner.rowAtSlot(m_index, slot);
        if (row >= 0) {
            emit m_owner.labelClicked(row);
        } else if (m_index == 0 && m_owner.m_used.contains(slot)) {
            QToolTip::showText(e->globalPosition().toPoint(), tr("Schon benutzter Platz: mit «Benutzte Plätze» wieder frei machen"), this);
        } else if (m_owner.m_currentRow >= 0) {
            emit m_owner.freeSlotClicked();
        }
    }

    bool event(QEvent* e) override
    {
        if (e->type() == QEvent::ToolTip) {
            auto* help = static_cast<QHelpEvent*>(e);
            const int slot = slotAt(help->pos());
            if (slot < 0) {
                QToolTip::hideText();
                return true;
            }
            QString tip;
            const int row = m_owner.rowAtSlot(m_index, slot);
            if (m_owner.m_usedMode)
                tip = m_index != 0 ? tr("Nur im ersten Bogen können Plätze schon benutzt sein.")
                                   : m_owner.m_used.contains(slot) ? tr("Schon benutzt: Klick macht den Platz wieder frei")
                                                                  : tr("Klick: Platz als schon benutzt markieren");
            else if (row >= 0)
                tip = m_owner.m_deviating.contains(row) ? tr("Etikett %1 (mit eigenen Werten): Klick bearbeitet es").arg(row + 1)
                                                        : tr("Etikett %1: Klick bearbeitet es").arg(row + 1);
            else if (m_index == 0 && m_owner.m_used.contains(slot))
                tip = tr("Schon benutzt");
            else
                tip = tr("Freier Platz: Klick legt ein neues Etikett an");
            QToolTip::showText(help->globalPos(), tip, this);
            return true;
        }
        return QWidget::event(e);
    }

private:
    SimpleLabelSheets& m_owner;
    int m_index;
    int m_hover = -1;
    QImage m_image;
};

// Papierfläche der Karte: zeichnet unter dem jetzigen Bogen einen weichen Schatten; das Mausrad blättert (ab zwei Bögen)
class SheetPaper : public QWidget {
public:
    explicit SheetPaper(SimpleLabelSheets& owner) : QWidget(&owner), m_owner(owner)
    {
        setObjectName(QStringLiteral("simpleLabelPaper"));
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QWidget* v = m_owner.sheetWidget(m_owner.m_page);
        if (!v || !v->isVisible())
            return;
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);
        p.setPen(Qt::NoPen);
        const QRectF r(v->geometry());
        const int strength = theme::isDark() ? 2 : 1;
        for (int i = 9; i >= 1; --i) {
            p.setBrush(QColor(0, 0, 0, std::max(1, (10 - i) * strength)));
            p.drawRoundedRect(r.adjusted(-i, -i + 3, i, i + 3), i + 1, i + 1);
        }
    }

    void resizeEvent(QResizeEvent* e) override
    {
        QWidget::resizeEvent(e);
        m_owner.layoutSheets();
    }

    void wheelEvent(QWheelEvent* e) override
    {
        if (m_owner.m_usedMode || m_owner.m_sheets < 2) {
            e->ignore();
            return;
        }
        m_wheel += e->angleDelta().y();
        while (std::abs(m_wheel) >= 120) {
            m_owner.showSheet(m_owner.m_page + (m_wheel < 0 ? 1 : -1));
            m_wheel += m_wheel < 0 ? 120 : -120;
        }
        e->accept();
    }

private:
    SimpleLabelSheets& m_owner;
    int m_wheel = 0;
};

SimpleLabelSheets::~SimpleLabelSheets()
{
    if (m_sheetPart && !m_sheetPart->parentWidget())
        delete m_sheetPart.data(); // nie in ein Layout gesetzt
}

namespace {

// Zeichen der Infoleiste (Markiermodus): blauer Kreis mit «i», geglättet und zum Farbschema
QPixmap infoPixmap(qreal dpr)
{
    QPixmap pm(QSize(16, 16) * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(Qt::NoPen);
    p.setBrush(theme::color(theme::Ui::Blue));
    p.drawEllipse(QRectF(1, 1, 14, 14));
    const QColor ink = theme::isDark() ? QColor(0x0f, 0x23, 0x40) : QColor(Qt::white);
    p.setBrush(ink);
    p.drawEllipse(QPointF(8, 4.8), 1.15, 1.15);
    p.setPen(QPen(ink, 1.9, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QPointF(8, 7.5), QPointF(8, 11.7));
    return pm;
}

} // namespace

SimpleLabelSheets::SimpleLabelSheets(Canvas& canvas, QWidget* parent) : QWidget(parent), m_canvas(canvas)
{
    setObjectName(QStringLiteral("simpleLabelSheets"));
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(labelui::kMargin, 4, labelui::kMargin, labelui::kMargin);
    outer->setSpacing(labelui::kGap);
    // Abschnitt 1 «Bogen» (eigenes Widget, das Hauptfenster setzt es an den Anfang): Titel, rechts leise «Avery Zweckform 3474 · 70 × 37 mm ·
    // 24 je Bogen» (in der schmalen Spalte darunter), darauf der Link «Bogen wechseln …»
    m_sheetPart = new QWidget;
    m_sheetPart->setObjectName(QStringLiteral("simpleLabelSheetPart"));
    auto* partLayout = new QVBoxLayout(m_sheetPart);
    partLayout->setContentsMargins(labelui::kMargin, 4, labelui::kMargin, labelui::kTight);
    partLayout->setSpacing(labelui::kGap);
    m_sheetHeader = new LabelSectionHeader(tr("1  Bogen"), QStringLiteral("sheetinfo"), m_sheetPart);
    partLayout->addWidget(m_sheetHeader);
    m_sheetBody = new QWidget(m_sheetPart);
    m_sheetBody->setObjectName(QStringLiteral("simpleLabelSheetPartBody"));
    // Eine Zeile: der Name des Bogens (bei Platzmangel gekürzt, ganz in der Kurzinfo), rechts der Link «Bogen wechseln …»; Grösse und Plätze
    // stehen leise rechts in der Kopfzeile
    auto* sheetBodyLayout = new QHBoxLayout(m_sheetBody);
    sheetBodyLayout->setContentsMargins(0, 0, 0, 0);
    sheetBodyLayout->setSpacing(labelui::kGap);
    m_sheetNote = new QLabel(m_sheetBody);
    m_sheetNote->setObjectName(QStringLiteral("simpleLabelSheetNote"));
    m_sheetNote->setFixedHeight(labelui::kRow);
    m_sheetNote->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
    m_sheetNote->installEventFilter(this);
    sheetBodyLayout->addWidget(m_sheetNote, 1);
    m_change = labelui::linkButton(m_sheetBody, QStringLiteral("simpleLabelSheetChange"), tr("Bogen wechseln …"), tr("Anderen Etikettenbogen wählen"));
    sheetBodyLayout->addWidget(m_change);
    partLayout->addWidget(m_sheetBody);

    // Abschnitt 4 «Drucken» (ROKA 23.12.2026): Werkzeugzeile «Benutzte Plätze» … «Bogen 1 von 2» ‹ ›, darunter das Papier auf einer
    // ruhigen Fläche, unten rechts «Probedruck» und «Drucken …»
    m_header = new LabelSectionHeader(tr("4  Drucken"), QStringLiteral("sheets"), this);
    outer->addWidget(m_header);
    m_body = new QWidget(this);
    m_body->setObjectName(QStringLiteral("simpleLabelSheetsBody"));
    auto* body = new QVBoxLayout(m_body);
    body->setContentsMargins(0, 0, 0, 0);
    body->setSpacing(labelui::kTight);
    outer->addWidget(m_body, 1);
    m_hint = new QLabel(m_body);
    m_hint->setObjectName(QStringLiteral("simpleLabelSheetsHint"));
    m_hint->setWordWrap(true);
    m_hint->setProperty("muted", true);
    body->addWidget(m_hint);
    // Werkzeugzeile und (im Markiermodus) die Infoleiste
    m_bar = new QWidget(m_body);
    m_bar->setObjectName(QStringLiteral("simpleLabelSheetBar"));
    auto* barLayout = new QVBoxLayout(m_bar);
    barLayout->setContentsMargins(0, 0, 0, 0);
    barLayout->setSpacing(labelui::kTight);
    m_toolRow = new QWidget(m_bar);
    m_toolRow->setObjectName(QStringLiteral("simpleLabelSheetTools"));
    m_toolRow->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed); // eine oder zwei Zeilen je nach Breite (arrangeBar)
    m_toolRow->installEventFilter(this);
    m_barGrid = new QGridLayout(m_toolRow);
    m_barGrid->setContentsMargins(0, 0, 0, 0);
    m_barGrid->setHorizontalSpacing(2);
    m_barGrid->setVerticalSpacing(labelui::kTight);
    // «Benutzte Plätze» und dahinter der quadratische Bleistift-Knopf (einrastend); ein Klick auf die Bezeichnung schaltet ebenso
    m_usedGroup = new QWidget(m_toolRow);
    m_usedGroup->setObjectName(QStringLiteral("simpleLabelUsedGroup"));
    auto* usedRow = new QHBoxLayout(m_usedGroup);
    usedRow->setContentsMargins(0, 0, 0, 0);
    usedRow->setSpacing(labelui::kTight + 2);
    m_usedLabel = new QLabel(tr("Benutzte Plätze"), m_usedGroup);
    m_usedLabel->setObjectName(QStringLiteral("simpleLabelUsedLabel"));
    m_usedLabel->setFixedHeight(labelui::kRow);
    m_usedLabel->setCursor(Qt::PointingHandCursor);
    m_usedLabel->installEventFilter(this);
    auto* pencil = static_cast<LabelToolButton*>(labelui::toolButton(m_usedGroup, QStringLiteral("simpleLabelUsedButton"), QStringLiteral("label-mark-used"),
                                                                     tr("Benutzte Plätze"), tr("Benutzte Plätze markieren")));
    pencil->setFramed(true);
    pencil->setCheckable(true);
    pencil->setFixedSize(labelui::kRow, labelui::kRow);
    m_usedButton = pencil;
    usedRow->addWidget(m_usedLabel);
    usedRow->addWidget(pencil);
    m_pageLabel = new QLabel(m_toolRow);
    m_pageLabel->setObjectName(QStringLiteral("simpleLabelPageLabel"));
    m_pageLabel->setProperty("muted", true);
    m_pageLabel->setFixedHeight(labelui::kRow);
    m_pageLabel->setContentsMargins(4, 0, 4, 0);
    m_prevSheet = labelui::toolButton(m_toolRow, QStringLiteral("simpleLabelPrevSheet"), QStringLiteral("chevron-left"), tr("Vorheriger Bogen"), QString());
    m_nextSheet = labelui::toolButton(m_toolRow, QStringLiteral("simpleLabelNextSheet"), QStringLiteral("chevron-right"), tr("Nächster Bogen"), QString());
    // Blättern als eine Gruppe ‹ Bogen 1 von 2 ›
    m_pager = new QWidget(m_toolRow);
    m_pager->setObjectName(QStringLiteral("simpleLabelSheetPager"));
    auto* pager = new QHBoxLayout(m_pager);
    pager->setContentsMargins(0, 0, 0, 0);
    pager->setSpacing(0);
    pager->addWidget(m_prevSheet);
    pager->addWidget(m_pageLabel);
    pager->addWidget(m_nextSheet);
    m_barSpring = new QWidget(m_toolRow);
    m_barSpring->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);
    barLayout->addWidget(m_toolRow);
    m_markBar = new QFrame(m_bar);
    m_markBar->setObjectName(QStringLiteral("simpleLabelMarkBar"));
    auto* mark = new QHBoxLayout(m_markBar);
    mark->setContentsMargins(8, 3, 4, 3);
    mark->setSpacing(labelui::kGap);
    m_markIcon = new QLabel(m_markBar);
    m_markIcon->setFixedSize(16, 16);
    m_markText = new QLabel(m_markBar);
    m_markText->setObjectName(QStringLiteral("simpleLabelMarkText"));
    m_markText->setWordWrap(true);
    m_markText->setText(tr("Klicken Sie auf die schon beklebten Plätze."));
    m_usedDone = labelui::linkButton(m_markBar, QStringLiteral("simpleLabelUsedDone"), tr("Fertig"), tr("Markieren beenden"));
    m_usedDone->setProperty("strong", true);
    mark->addWidget(m_markIcon, 0, Qt::AlignVCenter);
    mark->addWidget(m_markText, 1);
    mark->addWidget(m_usedDone, 0, Qt::AlignVCenter);
    barLayout->addWidget(m_markBar);
    body->addWidget(m_bar);
    // Ruhige Fläche mit dem Papier (eine Fläche, keine Karte in der Karte)
    m_card = new QFrame(m_body);
    m_card->setObjectName(QStringLiteral("simpleLabelSheetCard"));
    auto* card = new QVBoxLayout(m_card);
    card->setContentsMargins(1, 1, 1, 1);
    card->setSpacing(0);
    m_paper = new SheetPaper(*this);
    m_paper->setParent(m_card);
    m_paper->setMinimumHeight(170);
    card->addWidget(m_paper, 1);
    body->addWidget(m_card, 1);
    // Unten die Druckbefehle nebeneinander und gleich breit: «Probedruck» zurückhaltend, «Drucken …» als Hauptknopf (arrangePrint)
    body->addSpacing(labelui::kTight);
    auto* printRow = new QWidget(m_body);
    printRow->setObjectName(QStringLiteral("simpleLabelPrintRow"));
    m_buttons = new QGridLayout(printRow);
    m_buttons->setContentsMargins(0, 0, 0, 0);
    m_buttons->setHorizontalSpacing(labelui::kGap);
    m_buttons->setVerticalSpacing(labelui::kTight);
    m_proof = new QPushButton(tr("Probedruck"), printRow);
    m_proof->setObjectName(QStringLiteral("simpleLabelProof"));
    m_proof->setToolTip(tr("Auf Normalpapier drucken, mit den Rändern aller Etiketten, und gegen das Licht an den Bogen halten"));
    m_proof->setProperty("lprint", QStringLiteral("secondary"));
    m_print = new QPushButton(tr("Drucken …"), printRow);
    m_print->setObjectName(QStringLiteral("simpleLabelPrint"));
    m_print->setToolTip(tr("Die Bögen auf Etikettenpapier drucken"));
    m_print->setProperty("lprint", QStringLiteral("primary"));
    m_print->setProperty("accent", true); // der eine Hauptknopf des Abschnitts
    for (QPushButton* b : {m_proof, m_print}) {
        b->setCursor(Qt::PointingHandCursor);
        b->setFocusPolicy(Qt::NoFocus);
        b->setFixedHeight(labelui::kPrintRow);
    }
    body->addWidget(printRow);
    theme::bind(this, [this] {
        setStyleSheet(labelui::css() + theme::css(QStringLiteral(R"(
            QFrame#simpleLabelSheetCard { background: @{#eceef2|#1c2027}; border: 1px solid @{#d3d7dd|#353b46}; }
            QFrame#simpleLabelSheetCard[marking="true"] { border-color: @blue; }
            QFrame#simpleLabelMarkBar { background: @{#e8f1fc|#22344c}; border: 1px solid @{#a9c3e3|#3d5c86}; border-radius: 2px; }
            QLabel#simpleLabelMarkText { color: @text; background: transparent; }
        )")));
        m_markIcon->setPixmap(infoPixmap(m_markIcon->devicePixelRatioF()));
        fitButtons();
    });
    theme::bind(m_sheetPart, [this] {
        m_sheetPart->setStyleSheet(labelui::css());
        fitButtons();
    });
    connect(m_usedButton, &QAbstractButton::clicked, this, [this](bool checked) { setUsedMode(checked); });
    connect(m_usedDone, &QToolButton::clicked, this, [this] { setUsedMode(false); });
    connect(m_prevSheet, &QToolButton::clicked, this, [this] { showSheet(m_page - 1); });
    connect(m_nextSheet, &QToolButton::clicked, this, [this] { showSheet(m_page + 1); });
    connect(m_print, &QPushButton::clicked, this, &SimpleLabelSheets::printRequested);
    connect(m_proof, &QPushButton::clicked, this, &SimpleLabelSheets::proofRequested);
    connect(m_change, &QToolButton::clicked, this, &SimpleLabelSheets::sheetRequested);
    for (LabelSectionHeader* h : {m_header, m_sheetHeader})
        connect(h, &LabelSectionHeader::toggled, this, [this] {
            applyOpen();
            emit openChanged(isOpenNow());
        });
    setUsedMode(false);
    setDockMode(false);
    arrangeBar();
    arrangePrint();
    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    m_timer->setInterval(250);
    connect(m_timer, &QTimer::timeout, this, &SimpleLabelSheets::rebuild);
}

// Beide Perspektiven zeigen dieselbe Spalte (Andockfenster «Etiketten» bzw. Register «Etiketten» von «Einfach»): die Zusammenfassungen leise
// rechts in den Kopfzeilen, die Druckbefehle rechts. Andockfenster (Fortgeschritten): die Abschnitte klappen auf und zu. «Einfach»: immer
// offen, dazu der Hinweis, was ein Klick auf den Bogen tut.
void SimpleLabelSheets::setDockMode(bool dock)
{
    m_dock = dock;
    m_header->setCollapsible(dock);
    m_sheetHeader->setCollapsible(dock);
    m_header->setInfo(m_printText);
    m_hint->setVisible(!dock && !m_usedMode);
    m_printRows = 0;
    arrangePrint();
    applyOpen();
}

// Werkzeugzeile: eine Zeile, wenn «Benutzte Plätze» und ‹ Bogen 1 von 2 › nebeneinander passen, sonst zwei (das Blättern rechts darunter)
void SimpleLabelSheets::arrangeBar()
{
    if (!m_barGrid)
        return;
    const int pager = m_pager->sizeHint().width();
    const int used = m_usedGroup->sizeHint().width();
    m_toolRow->setMinimumWidth(std::max(used, pager));
    const int rows = m_toolRow->width() >= used + labelui::kGap + pager || m_toolRow->width() <= 0 ? 1 : 2;
    if (rows == m_barRows)
        return;
    m_barRows = rows;
    while (m_barGrid->count() > 0)
        delete m_barGrid->takeAt(0);
    m_barGrid->addWidget(m_usedGroup, 0, 0);
    m_barGrid->addWidget(m_barSpring, rows - 1, 1);
    m_barGrid->addWidget(m_pager, rows - 1, 2);
    for (int c = 0; c < 3; ++c)
        m_barGrid->setColumnStretch(c, c == 1 ? 1 : 0);
    m_barGrid->setColumnMinimumWidth(1, labelui::kGap);
}

// Druckbefehle nebeneinander, gleich breit und gleich hoch, rechtsbündig
void SimpleLabelSheets::arrangePrint()
{
    if (!m_buttons || m_printRows == 1)
        return;
    m_printRows = 1;
    while (m_buttons->count() > 0)
        delete m_buttons->takeAt(0);
    const int width = std::max(m_proof->sizeHint().width(), m_print->sizeHint().width());
    for (QPushButton* b : {m_proof, m_print}) {
        b->setFixedWidth(width);
        b->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    }
    m_buttons->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 0);
    m_buttons->addWidget(m_proof, 0, 1);
    m_buttons->addWidget(m_print, 0, 2);
    m_buttons->setColumnStretch(0, 1);
}

bool SimpleLabelSheets::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_usedLabel && event->type() == QEvent::MouseButtonRelease && static_cast<QMouseEvent*>(event)->button() == Qt::LeftButton
        && m_usedButton->isEnabled()) {
        m_usedButton->click();
        return true;
    }
    if (event->type() == QEvent::Resize) {
        if (watched == m_toolRow)
            arrangeBar();
        else if (watched == m_sheetNote)
            updateSheetNote();
    }
    return QWidget::eventFilter(watched, event);
}

void SimpleLabelSheets::fitButtons()
{
    for (QAbstractButton* b : std::initializer_list<QAbstractButton*>{m_change, m_usedDone}) {
        if (!b)
            continue;
        b->setMinimumWidth(0);
        b->ensurePolished();
        b->setMinimumWidth(std::max(b->sizeHint().width(), b->minimumSizeHint().width()));
    }
    m_barRows = m_printRows = 0;
    arrangeBar();
    arrangePrint();
    updateSheetNote();
}

void SimpleLabelSheets::showEvent(QShowEvent* e)
{
    QWidget::showEvent(e);
    fitButtons();
}

void SimpleLabelSheets::setSheetText(const QString& text)
{
    m_sheetText = text;
    // «Avery 7160 · 64 × 38,1 mm · 21 je Bogen»: der Name steht in der Zeile, der Rest rechts in der Kopfzeile
    const QStringList parts = text.split(QStringLiteral(" · "));
    m_sheetHeader->setInfo(parts.mid(1).join(QStringLiteral(" · ")));
    updateSheetNote();
}

void SimpleLabelSheets::updateSheetNote()
{
    if (!m_sheetNote)
        return;
    const QString name = m_sheetText.section(QStringLiteral(" · "), 0, 0);
    m_sheetNote->setText(m_sheetNote->fontMetrics().elidedText(name, Qt::ElideRight, std::max(0, m_sheetNote->width())));
    m_sheetNote->setToolTip(m_sheetText);
}

void SimpleLabelSheets::setPrintInfo(const QString& text)
{
    m_printText = text;
    m_header->setInfo(text);
}

bool SimpleLabelSheets::isOpenNow() const
{
    return !m_dock || m_header->isOpen();
}

void SimpleLabelSheets::applyOpen()
{
    const bool open = isOpenNow();
    m_body->setVisible(open);
    const QMargins m = layout()->contentsMargins();
    setMaximumHeight(open ? QWIDGETSIZE_MAX : m_header->height() + m.top() + m.bottom());
    const bool sheetOpen = !m_dock || m_sheetHeader->isOpen();
    m_sheetBody->setVisible(sheetOpen);
}

void SimpleLabelSheets::refresh(bool now)
{
    if (now) {
        m_timer->stop();
        rebuild();
    } else {
        m_timer->start();
    }
}

void SimpleLabelSheets::rebuild()
{
    const Options& o = Options::instance();
    if (o.integer(QStringLiteral("doc/label/labels")) != 1 || m_canvas.editor().document().pageCount() < 1)
        return;
    QList<int> pages;
    for (int i = 0; i < m_canvas.editor().document().pageCount(); ++i)
        pages << i;
    m_imposition = std::make_shared<output::Imposition>(output::impose(m_canvas, pages));
    if (m_imposition->sheets.isEmpty())
        m_imposition->sheets.append(output::Sheet());
    // Benutzte Plätze: die gewählten und alle vor «Beginnen bei» (Dokumente aus dem früheren Stand)
    m_used = labelUsedSlots(o);
    const int start = std::max(1, o.integer(QStringLiteral("doc/label/start")));
    for (int i = 0; i < start - 1; ++i)
        m_used.insert(i);
    updateUsedTexts();
    m_sheets = int(m_imposition->sheets.size());
    // Platz -> Zeile der Liste (Etikett für Etikett) und welche Etiketten eigene Werte haben
    const labelmodel::State model = labelmodel::read(m_canvas.editor().document());
    m_currentRow = model.valid ? model.cur : -1;
    m_deviating.clear();
    if (model.valid)
        for (int r = 0; r < model.table.rowCount(); ++r)
            if (labelmodel::rowDeviates(model, r))
                m_deviating.insert(r);
    m_slotRows.clear();
    const LabelStock& stock = m_imposition->stock;
    for (int s = 0; s < m_sheets; ++s) {
        QHash<int, int> rows;
        const output::Sheet& sheet = m_imposition->sheets[s];
        if (model.valid && sheet.records.size() == sheet.pages.size())
            for (int k = 0; k < sheet.pages.size(); ++k)
                for (int slot = 0; slot < stock.perSheet(); ++slot)
                    if (QLineF(stock.labelOrigin(slot), sheet.pages[k].second).length() < 0.01) {
                        if (sheet.records[k] >= 0)
                            rows.insert(slot, sheet.records[k]);
                        break;
                    }
        m_slotRows << rows;
    }
    // Eine Ansicht je Bogen auf dem Papier; sichtbar ist nur der jetzige (‹ › oder Mausrad), im Markiermodus der erste
    for (QWidget* v : std::as_const(m_views)) {
        v->hide();
        v->deleteLater();
    }
    m_views.clear();
    for (int i = 0; i < m_sheets; ++i) {
        auto* view = new SheetView(*this, i);
        view->setParent(m_paper);
        m_views << view;
    }
    m_page = m_usedMode ? 0 : std::clamp(m_page, 0, std::max(0, m_sheets - 1));
    layoutSheets();
}

// Der jetzige Bogen so gross wie möglich und ganz sichtbar, mittig auf dem Papier (Rand für den Schatten); dazu die Leiste
void SimpleLabelSheets::layoutSheets()
{
    if (!m_paper)
        return;
    const bool many = m_sheets > 1;
    m_pageLabel->setText(many ? tr("Bogen %1 von %2").arg(m_page + 1).arg(m_sheets) : tr("Bogen 1"));
    m_prevSheet->setVisible(many && !m_usedMode);
    m_nextSheet->setVisible(many && !m_usedMode);
    m_prevSheet->setEnabled(m_page > 0);
    m_nextSheet->setEnabled(m_page + 1 < m_sheets);
    arrangeBar();
    if (!m_imposition)
        return;
    const QSizeF sheet = m_imposition->stock.sheet;
    const QRect area = m_paper->rect().adjusted(16, 14, -16, -18);
    const double scale = std::max(0.05, std::min(area.width() / std::max(1.0, sheet.width()), area.height() / std::max(1.0, sheet.height())));
    const QSize size(std::max(40, int(sheet.width() * scale)), std::max(40, int(sheet.height() * scale)));
    const QRect place(QPoint(area.x() + (area.width() - size.width()) / 2, area.y() + (area.height() - size.height()) / 2), size);
    for (int i = 0; i < m_views.size(); ++i) {
        QWidget* v = m_views[i];
        if (v->geometry() != place)
            v->setGeometry(place);
        v->setVisible(i == m_page);
    }
    m_paper->update();
}

void SimpleLabelSheets::showSheet(int sheet)
{
    const int page = std::clamp(sheet, 0, std::max(0, m_sheets - 1));
    if (page == m_page || (m_usedMode && page != 0))
        return;
    m_page = page;
    layoutSheets();
}

void SimpleLabelSheets::resizeEvent(QResizeEvent* e)
{
    QWidget::resizeEvent(e);
    layoutSheets();
}

QImage SimpleLabelSheets::renderSheet(int sheet, int width)
{
    if (!m_imposition || width < 1)
        return {};
    const LabelStock& stock = m_imposition->stock;
    const double pxPerMm = width / std::max(1.0, stock.sheet.width());
    QImage image(width, std::max(1, int(stock.sheet.height() * pxPerMm)), QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white);
    QPainter p(&image);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::TextAntialiasing, true);
    // Alle Plätze als feine Umrisse
    p.setPen(QPen(QColor(0xc4, 0xc9, 0xd1), 1));
    p.setBrush(Qt::NoBrush);
    for (int i = 0; i < stock.perSheet(); ++i) {
        QPainterPath path = stock.outline();
        path.translate(stock.labelOrigin(i));
        p.drawPath(QTransform::fromScale(pxPerMm, pxPerMm).map(path));
    }
    output::paintSheet(m_canvas, p, *m_imposition, sheet, pxPerMm);
    p.end();
    return image;
}

int SimpleLabelSheets::rowAtSlot(int sheet, int slot) const
{
    return m_slotRows.value(sheet).value(slot, -1);
}

// Markiermodus: der Umschalter rastet ein, die Infoleiste zeigt die Anleitung und «Fertig», die Fläche bekommt einen blauen Rand, der erste
// Bogen steht da, Drucken wartet bis «Fertig»
void SimpleLabelSheets::setUsedMode(bool on)
{
    m_usedMode = on;
    if (on)
        m_page = 0;
    if (m_bar) {
        {
            const QSignalBlocker block(m_usedButton);
            m_usedButton->setChecked(on);
        }
        m_markBar->setVisible(on);
        if (m_card->property("marking").toBool() != on) {
            m_card->setProperty("marking", on);
            labelui::repolish(m_card);
        }
    }
    if (m_hint) {
        m_hint->setVisible(!m_dock && !on); // im Andockfenster nie (spart Höhe), im Markiermodus erklärt die Infoleiste
        m_hint->setText(tr("Klick: Etikett bearbeiten · freier Platz: neues Etikett"));
    }
    for (QPushButton* b : {m_print, m_proof})
        if (b)
            b->setEnabled(!on);
    updateUsedTexts();
    layoutSheets();
    for (QWidget* v : std::as_const(m_views))
        v->update();
}

// Der Umschalter sagt, was gilt: «Benutzte Plätze» oder mit Zähler «Benutzte Plätze: 9» (ein Klick ändert sie)
void SimpleLabelSheets::updateUsedTexts()
{
    if (!m_usedButton)
        return;
    const int n = int(m_used.size());
    m_usedButton->setText(n == 0 ? tr("Benutzte Plätze") : tr("Benutzte Plätze: %1").arg(n));
    m_usedLabel->setText(m_usedButton->text());
    m_usedButton->setToolTip(tr("Benutzte Plätze markieren"));
    m_usedLabel->setToolTip(n == 0 ? tr("Plätze, die auf dem Bogen schon beklebt sind; die Etiketten rücken nach")
                            : n == 1 ? tr("1 Platz ist schon benutzt") : tr("%1 Plätze sind schon benutzt").arg(n));
    fitButtons();
}

void SimpleLabelSheets::toggleSlot(int slot)
{
    emit slotToggled(slot);
}

QWidget* SimpleLabelSheets::sheetWidget(int sheet) const
{
    return m_views.value(sheet);
}

QPoint SimpleLabelSheets::slotCenter(int sheet, int slot) const
{
    auto* view = static_cast<SheetView*>(sheetWidget(sheet));
    return view ? view->slotRect(slot).center().toPoint() : QPoint();
}

// --- Hinweisband --------------------------------------------------------------------------------------------------------------

SimpleLabelBand::SimpleLabelBand(QWidget* parent) : QFrame(parent)
{
    setObjectName(QStringLiteral("simpleLabelBand"));
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    auto* row = new QHBoxLayout(this);
    row->setContentsMargins(12, 4, 8, 4);
    m_text = new QLabel(this);
    m_text->setObjectName(QStringLiteral("simpleLabelBandText"));
    m_text->setTextFormat(Qt::PlainText);
    m_text->setMinimumWidth(1); // darf schmaler werden als der Text
    m_text->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    m_text->setText(tr("Die Spalten stehen als Platzhalter im Etikett, z. B. {Vorname}. Eigenen Text schreiben Sie einfach dazu.\n"
                       "Weitere Felder: Spaltenkopf anklicken oder «Feld einfügen»."));
    row->addWidget(m_text, 1);
    m_close = new QPushButton(tr("Verstanden"), this);
    m_close->setObjectName(QStringLiteral("simpleLabelBandClose"));
    m_close->setFlat(true);
    m_close->setCursor(Qt::PointingHandCursor);
    row->addWidget(m_close, 0, Qt::AlignVCenter);
    connect(m_close, &QPushButton::clicked, this, &SimpleLabelBand::closed); // die Leiste darum verbirgt sich selbst
    theme::bind(this, [this] {
        setStyleSheet(theme::css(QStringLiteral(R"(
            QFrame#simpleLabelBand { background: @{#e8f1fc|#24364f}; border: 1px solid @{#9fbbe0|#4a6a96}; border-radius: 4px; }
            QFrame#simpleLabelBand QLabel { color: @text; }
            QFrame#simpleLabelBand QPushButton { color: @blue; font-weight: 600; padding: 3px 10px; border: 0; }
            QFrame#simpleLabelBand QPushButton:hover { text-decoration: underline; }
        )")));
    });
}

} // namespace vek
