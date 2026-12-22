#include "SimpleLabelPanel.h"

#include "Canvas.h"
#include "Editor.h"
#include "LabelModel.h"
#include "Labels.h"
#include "LabelUi.h"
#include "Options.h"
#include "Theme.h"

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

SimpleLabelPanel::SimpleLabelPanel(QWidget* parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("simpleLabelPanel"));
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(8, 4, 8, 8);
    outer->setSpacing(8);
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
    lv->setSpacing(8);
    // Eine Werkzeugzeile: Importieren …, + Zeile, Zeile löschen, Spalte ▾ (Feld einfügen steht in der Etikettenleiste bzw. oben)
    auto* top = new QHBoxLayout;
    top->setSpacing(4);
    m_import = new QToolButton(listPage);
    m_import->setObjectName(QStringLiteral("simpleLabelImport"));
    m_import->setText(tr("Importieren …"));
    m_import->setToolTip(tr("Eine Liste aus einer Datei holen (CSV, Excel, Calc)"));
    m_import->setToolButtonStyle(Qt::ToolButtonTextOnly);
    m_addRow = new QPushButton(tr("+ Etikett"), listPage);
    m_addRow->setObjectName(QStringLiteral("simpleLabelAddRow"));
    m_addRow->setToolTip(tr("Ein neues Etikett (eine neue Zeile) hinter dem gewählten anlegen (%1). Aus Excel kopierte Zellen lassen sich auch einfügen (Strg+V).")
                             .arg(QKeySequence(Qt::CTRL | Qt::Key_Return).toString(QKeySequence::NativeText)));
    m_delete = new QPushButton(tr("Zeile löschen"), listPage);
    m_delete->setObjectName(QStringLiteral("simpleLabelDeleteRows"));
    m_delete->setToolTip(tr("Die gewählten Zeilen löschen (Entf)"));
    m_columns = new QToolButton(listPage);
    m_columns->setObjectName(QStringLiteral("simpleLabelColumns"));
    m_columns->setText(tr("Spalte ▾"));
    m_columns->setToolTip(tr("Spalten hinzufügen, umbenennen oder löschen"));
    m_columns->setToolButtonStyle(Qt::ToolButtonTextOnly);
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
    m_numbers = new QPushButton(tr("Nummern erzeugen …"), listPage);
    m_numbers->setObjectName(QStringLiteral("simpleLabelNumbers"));
    m_numbers->setToolTip(tr("Fortlaufende Nummern anlegen, z. B. INV-001 bis INV-120"));
    top->addWidget(m_import);
    top->addWidget(m_addRow);
    top->addWidget(m_delete);
    top->addWidget(m_columns);
    top->addStretch(1);
    lv->addLayout(top);
    auto* second = new QHBoxLayout; // «Nummern erzeugen …» nur bei der Inventarliste, in eigener Zeile
    second->addWidget(m_numbers);
    second->addStretch(1);
    lv->addLayout(second);
    // Freundlicher Platzhalter, solange die Liste leer ist
    m_empty = new QLabel(tr("Noch keine Liste · Importieren … oder direkt Zeilen tippen"), listPage);
    m_empty->setObjectName(QStringLiteral("simpleLabelEmpty"));
    m_empty->setWordWrap(true);
    m_empty->setProperty("muted", true);
    m_empty->hide();
    lv->addWidget(m_empty);

    // Blätterzeile ◀ «n von m» ▶ direkt über der Tabelle (die Leiste setzt sie ein, setNavigation)
    m_navHost = new QWidget(listPage);
    m_navHost->setObjectName(QStringLiteral("simpleLabelNavigation"));
    auto* navLayout = new QHBoxLayout(m_navHost);
    navLayout->setContentsMargins(0, 0, 0, 0);
    lv->addWidget(m_navHost);
    lv->setSpacing(6);

    m_table = new QTableWidget(listPage);
    m_table->setObjectName(QStringLiteral("simpleLabelTable"));
    m_table->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_table->setSelectionBehavior(QAbstractItemView::SelectItems);
    m_table->setAlternatingRowColors(true);
    m_table->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed | QAbstractItemView::AnyKeyPressed);
    m_table->verticalHeader()->setDefaultSectionSize(26);
    m_table->verticalHeader()->setSectionsClickable(true);
    m_table->horizontalHeader()->setSectionsClickable(true);
    m_table->horizontalHeader()->setHighlightSections(false);
    m_table->horizontalHeader()->setStretchLastSection(false);
    m_table->horizontalHeader()->setContextMenuPolicy(Qt::CustomContextMenu);
    m_table->horizontalHeader()->setToolTip(tr("Klick: Feld ins Etikett einfügen. Doppelklick: Spalte umbenennen."));
    m_table->installEventFilter(this);
    lv->addWidget(m_table, 1);

    // Warnung unter der Liste
    m_warning = new QFrame(listPage);
    m_warning->setObjectName(QStringLiteral("simpleLabelWarning"));
    auto* wl = new QHBoxLayout(m_warning);
    wl->setContentsMargins(8, 4, 8, 4);
    m_warningText = new QLabel(m_warning);
    m_warningText->setWordWrap(true);
    wl->addWidget(m_warningText);
    m_warning->setVisible(false);
    lv->addWidget(m_warning);
    m_summary = new QLabel(listPage);
    m_summary->setObjectName(QStringLiteral("simpleLabelSummary"));
    m_summary->setWordWrap(true);
    lv->addWidget(m_summary);
    m_stack->addWidget(listPage);

    // Seite 1: ohne Liste
    auto* single = new QWidget(m_stack);
    auto* sv = new QVBoxLayout(single);
    sv->setContentsMargins(0, 6, 0, 0);
    sv->setSpacing(8);
    auto* same = new QLabel(tr("Dasselbe Etikett auf allen Plätzen"), single);
    same->setObjectName(QStringLiteral("simpleLabelSame"));
    QFont sf = same->font();
    sf.setBold(true);
    same->setFont(sf);
    sv->addWidget(same);
    auto* row = new QHBoxLayout;
    row->addWidget(new QLabel(tr("Anzahl:"), single));
    m_count = new QSpinBox(single);
    m_count->setObjectName(QStringLiteral("simpleLabelSingleCount"));
    m_count->setRange(0, 9999);
    m_count->setSpecialValueText(tr("ganzer Bogen"));
    m_count->setValue(0);
    m_count->setMinimumWidth(130);
    row->addWidget(m_count);
    row->addStretch(1);
    sv->addLayout(row);
    auto* explain = new QLabel(tr("Das Etikett wird so oft gedruckt, wie Sie hier angeben, oder auf alle freien Plätze des Bogens."), single);
    explain->setObjectName(QStringLiteral("simpleLabelExplain"));
    explain->setWordWrap(true);
    sv->addWidget(explain);
    m_createList = new QPushButton(tr("Liste anlegen"), single);
    m_createList->setObjectName(QStringLiteral("simpleLabelCreateList"));
    m_createList->setToolTip(tr("Für jedes Etikett eine Zeile: Namen, Adressen oder Nummern aus einer Liste"));
    auto* cl = new QHBoxLayout;
    cl->addWidget(m_createList);
    cl->addStretch(1);
    sv->addLayout(cl);
    sv->addStretch(1);
    m_stack->addWidget(single);

    theme::bind(this, [this] {
        setStyleSheet(labelui::buttonCss() + theme::css(QStringLiteral(R"(
            QFrame#simpleLabelWarning { background: @{#fff3e0|#4a3a20}; border: 1px solid @warning; border-radius: 4px; }
            QFrame#simpleLabelWarning QLabel { color: @warning; }
            QLabel#simpleLabelSummary, QLabel#simpleLabelEmpty, QLabel#simpleLabelExplain { color: @mutedText; }
        )")));
    });

    // Knöpfe: gleicher Stil und gleiche Höhe; schneiden ihren Text nie ab (Mindestbreite nach Text und Rand)
    labelui::style(m_import, true); // blau nur, solange die Liste leer ist (setState)
    for (QAbstractButton* b : std::initializer_list<QAbstractButton*>{m_addRow, m_delete, m_columns, m_numbers})
        labelui::style(b);
    labelui::style(m_createList, true);
    fitButtons();
    m_table->setMinimumHeight(m_table->verticalHeader()->defaultSectionSize() * 6 + 6); // Kopf und mindestens fünf Zeilen
    connect(m_header, &LabelSectionHeader::toggled, this, [this] {
        applyOpen();
        emit openChanged(isOpenNow());
    });
    setDockMode(false);
    connect(m_import, &QToolButton::clicked, this, &SimpleLabelPanel::importRequested);
    connect(m_createList, &QPushButton::clicked, this, &SimpleLabelPanel::createListRequested);
    connect(m_addRow, &QPushButton::clicked, this, &SimpleLabelPanel::addRowRequested);
    connect(m_delete, &QPushButton::clicked, this, [this] { emit deleteRowsRequested(selectedRows()); });
    connect(m_numbers, &QPushButton::clicked, this, &SimpleLabelPanel::numbersRequested);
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
            // Spalten füllen die Breite (mindestens so breit, dass ein Wort lesbar ist, sonst rollt die Liste), «Anzahl» schmal
            QHeaderView* head = m_table->horizontalHeader();
            head->setMinimumSectionSize(64);
            for (int c = 0; c < names.size(); ++c)
                head->setSectionResizeMode(c, QHeaderView::Stretch);
            head->setSectionResizeMode(names.size(), QHeaderView::Fixed);
            m_table->setColumnWidth(names.size(), 72);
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
    labelui::setAccent(m_import, state.hasList && filled == 0);
    m_busy = false;
}

// Mindestbreite nach Text und Rand: der Text wird nie abgeschnitten. Die Schriftgrösse und der Stil stehen erst fest, wenn das Fenster
// sie vorgibt; darum auch beim Zeigen (und mit Reserve, das Raster der Plattformstile schwankt).
void SimpleLabelPanel::fitButtons()
{
    for (QAbstractButton* b : std::initializer_list<QAbstractButton*>{m_import, m_addRow, m_delete, m_columns, m_numbers, m_createList}) {
        b->setMinimumWidth(0);
        b->ensurePolished();
        b->setMinimumWidth(std::max(b->sizeHint().width(), b->minimumSizeHint().width()) + 4);
    }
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
    setMaximumHeight(open ? QWIDGETSIZE_MAX : m_header->sizeHint().height() + 8);
}

bool SimpleLabelPanel::eventFilter(QObject* watched, QEvent* event)
{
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
            QToolTip::showText(e->globalPosition().toPoint(), tr("Schon benutzter Platz: mit «Benutzte Plätze markieren» wieder frei machen"), this);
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

SimpleLabelSheets::SimpleLabelSheets(Canvas& canvas, QWidget* parent) : QWidget(parent), m_canvas(canvas)
{
    setObjectName(QStringLiteral("simpleLabelSheets"));
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(6, 4, 6, 8);
    outer->setSpacing(8);
    // Abschnitt 1 «Bogen» (eigenes Widget, das Hauptfenster setzt es an den Anfang): Titel, rechts leise «Avery Zweckform 3474 · 70 × 37 mm · 24 je Bogen»,
    // darunter «Bogen wechseln …»
    m_sheetPart = new QWidget;
    m_sheetPart->setObjectName(QStringLiteral("simpleLabelSheetPart"));
    auto* partLayout = new QVBoxLayout(m_sheetPart);
    partLayout->setContentsMargins(6, 4, 6, 4);
    partLayout->setSpacing(6);
    m_sheetHeader = new LabelSectionHeader(tr("1  Bogen"), QStringLiteral("sheetinfo"), m_sheetPart);
    partLayout->addWidget(m_sheetHeader);
    m_sheetBody = new QWidget(m_sheetPart);
    m_sheetBody->setObjectName(QStringLiteral("simpleLabelSheetPartBody"));
    auto* sheetBodyLayout = new QHBoxLayout(m_sheetBody);
    sheetBodyLayout->setContentsMargins(0, 0, 0, 0);
    m_change = new QPushButton(tr("Bogen wechseln …"), m_sheetBody);
    sheetBodyLayout->addWidget(m_change);
    sheetBodyLayout->addStretch(1);
    // schmale Spalte («Einfach»): der Bogentext steht unter der Kopfzeile statt rechts in ihr
    m_sheetNote = new QLabel(m_sheetPart);
    m_sheetNote->setObjectName(QStringLiteral("simpleLabelSheetNote"));
    m_sheetNote->setWordWrap(true);
    m_sheetNote->setProperty("muted", true);
    partLayout->addWidget(m_sheetNote);
    partLayout->addWidget(m_sheetBody);
    // Abschnitt 4 «Drucken» (ROKA 22.12.2026): eine ruhige Karte mit dem ganzen jetzigen Bogen als Papier (weicher Schatten, mittig,
    // nichts abgeschnitten). Oben in der Karte eine schmale Leiste: «Bogen 1 von 2» mit ‹ ›, rechts der Schalter «Benutzte Plätze
    // markieren». Im Markiermodus wird die Leiste hellblau, zeigt die Anleitung und «Fertig», die Karte bekommt einen blauen Rand.
    // Unter der Karte rechts «Probedruck» und «Drucken» (blau).
    m_header = new LabelSectionHeader(tr("4  Drucken"), QStringLiteral("sheets"), this);
    outer->addWidget(m_header);
    m_body = new QWidget(this);
    m_body->setObjectName(QStringLiteral("simpleLabelSheetsBody"));
    auto* body = new QVBoxLayout(m_body);
    body->setContentsMargins(0, 2, 0, 0);
    body->setSpacing(10);
    outer->addWidget(m_body, 1);
    m_printNote = new QLabel(m_body);
    m_printNote->setObjectName(QStringLiteral("simpleLabelPrintNote"));
    m_printNote->setWordWrap(true);
    m_printNote->setProperty("muted", true);
    body->addWidget(m_printNote);
    m_hint = new QLabel(m_body);
    m_hint->setObjectName(QStringLiteral("simpleLabelSheetsHint"));
    m_hint->setWordWrap(true);
    m_hint->setProperty("muted", true);
    body->addWidget(m_hint);
    m_card = new QFrame(m_body);
    m_card->setObjectName(QStringLiteral("simpleLabelSheetCard"));
    auto* card = new QVBoxLayout(m_card);
    card->setContentsMargins(1, 1, 1, 1);
    card->setSpacing(0);
    m_bar = new QWidget(m_card);
    m_bar->setObjectName(QStringLiteral("simpleLabelSheetBar"));
    m_bar->setAttribute(Qt::WA_StyledBackground, true);
    m_barGrid = new QGridLayout(m_bar);
    m_barGrid->setContentsMargins(12, 6, 6, 6);
    m_barGrid->setHorizontalSpacing(4);
    m_barGrid->setVerticalSpacing(6);
    m_pageLabel = new QLabel(m_bar);
    m_pageLabel->setObjectName(QStringLiteral("simpleLabelPageLabel"));
    m_prevSheet = new QToolButton(m_bar);
    m_prevSheet->setObjectName(QStringLiteral("simpleLabelPrevSheet"));
    m_prevSheet->setText(QStringLiteral("‹"));
    m_prevSheet->setToolTip(tr("Vorheriger Bogen"));
    m_nextSheet = new QToolButton(m_bar);
    m_nextSheet->setObjectName(QStringLiteral("simpleLabelNextSheet"));
    m_nextSheet->setText(QStringLiteral("›"));
    m_nextSheet->setToolTip(tr("Nächster Bogen"));
    m_barSpring = new QWidget(m_bar);
    m_barSpring->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);
    m_markText = new QLabel(m_bar);
    m_markText->setObjectName(QStringLiteral("simpleLabelMarkText"));
    m_markText->setWordWrap(true);
    m_markText->setTextFormat(Qt::RichText);
    m_markText->setText(QStringLiteral("<b>%1</b> %2").arg(tr("Benutzte Plätze:").toHtmlEscaped(),
                                                           tr("Klicken Sie auf die schon beklebten Plätze.").toHtmlEscaped()));
    m_usedButton = new QPushButton(m_bar);
    m_usedButton->setObjectName(QStringLiteral("simpleLabelUsedButton"));
    m_usedDone = new QPushButton(tr("Fertig"), m_bar);
    m_usedDone->setObjectName(QStringLiteral("simpleLabelUsedDone"));
    m_usedDone->setToolTip(tr("Markieren beenden"));
    m_paper = new SheetPaper(*this);
    m_paper->setParent(m_card);
    m_paper->setMinimumHeight(170);
    card->addWidget(m_bar);
    card->addWidget(m_paper, 1);
    body->addWidget(m_card, 1);
    // Unter der Karte: «Probedruck» (hell) und «Drucken» (blau), rechts; in der schmalen Spalte untereinander
    m_change->setObjectName(QStringLiteral("simpleLabelSheetChange"));
    m_change->setToolTip(tr("Anderen Etikettenbogen wählen"));
    m_proof = new QPushButton(tr("Probedruck"), m_body);
    m_proof->setObjectName(QStringLiteral("simpleLabelProof"));
    m_proof->setToolTip(tr("Auf Normalpapier drucken, mit den Rändern aller Etiketten, und gegen das Licht an den Bogen halten"));
    m_print = new QPushButton(tr("Drucken"), m_body);
    m_print->setObjectName(QStringLiteral("simpleLabelPrint"));
    m_print->setToolTip(tr("Die Bögen auf Etikettenpapier drucken"));
    m_buttons = new QGridLayout;
    m_buttons->setHorizontalSpacing(8);
    m_buttons->setVerticalSpacing(6);
    body->addLayout(m_buttons);
    labelui::style(m_change);
    for (QAbstractButton* b : {static_cast<QAbstractButton*>(m_usedButton), static_cast<QAbstractButton*>(m_usedDone),
                               static_cast<QAbstractButton*>(m_proof), static_cast<QAbstractButton*>(m_print),
                               static_cast<QAbstractButton*>(m_prevSheet), static_cast<QAbstractButton*>(m_nextSheet)}) {
        b->setCursor(Qt::PointingHandCursor);
        b->setFocusPolicy(Qt::NoFocus);
    }
    // «accent» kennzeichnet wie bei den anderen Abschnitten den einen blauen Knopf (eigener Stil unten, nicht labelui)
    m_print->setProperty("accent", true);
    m_usedDone->setProperty("accent", true);
    theme::bind(this, [this] {
        setStyleSheet(theme::css(QStringLiteral(R"(
            QLabel[muted="true"] { color: @mutedText; }
            QFrame#simpleLabelSheetCard { background: @{#e9ecf1|#1b1f26}; border: 1px solid @{#d9dee6|#2e3440}; border-radius: 8px; }
            QFrame#simpleLabelSheetCard[marking="true"] { border-color: @blue; }
            QWidget#simpleLabelSheetBar { background: transparent; border: 0; border-bottom: 1px solid @{#d9dee6|#2e3440};
                                          border-top-left-radius: 7px; border-top-right-radius: 7px; }
            QWidget#simpleLabelSheetBar[marking="true"] { background: @{#e2ecfa|#1f3149}; border-bottom-color: @{#bccfeb|#34507a}; }
            QLabel#simpleLabelPageLabel { color: @mutedText; font-weight: 600; }
            QLabel#simpleLabelMarkText { color: @text; background: transparent; }
            QToolButton#simpleLabelPrevSheet, QToolButton#simpleLabelNextSheet {
                border: 0; border-radius: 11px; padding: 0; min-width: 22px; max-width: 22px; min-height: 22px; max-height: 22px;
                background: transparent; color: @text; font-size: 16px; }
            QToolButton#simpleLabelPrevSheet:hover, QToolButton#simpleLabelNextSheet:hover { background: @{#dce1e8|#2b323d}; }
            QToolButton#simpleLabelPrevSheet:disabled, QToolButton#simpleLabelNextSheet:disabled { color: @disabledText; }
            QPushButton#simpleLabelUsedButton {
                background: @{#ffffff|#262c36}; border: 1px solid @{#cdd3dc|#3a4250}; border-radius: 12px; padding: 0 12px;
                min-height: 24px; max-height: 24px; color: @text; }
            QPushButton#simpleLabelUsedButton:hover { border-color: @blue; color: @blue; }
            QPushButton#simpleLabelUsedButton:pressed { background: @{#eef3fb|#22344d}; }
            QPushButton#simpleLabelUsedDone {
                background: @blue; border: 1px solid @blue; border-radius: 12px; padding: 0 16px; min-height: 24px; max-height: 24px;
                color: @{#ffffff|#0f2340}; font-weight: 600; }
            QPushButton#simpleLabelUsedDone:hover { background: @darkBlue; border-color: @darkBlue; }
            QPushButton#simpleLabelProof {
                background: @{#ffffff|#262c36}; border: 1px solid @{#cdd3dc|#3a4250}; border-radius: 6px; padding: 0 18px;
                min-height: 30px; max-height: 30px; color: @text; }
            QPushButton#simpleLabelProof:hover { background: @{#f4f6f9|#2d3440}; border-color: @{#b5bdc9|#4a5363}; }
            QPushButton#simpleLabelProof:pressed { background: @{#e9ecf1|#232831}; }
            QPushButton#simpleLabelPrint {
                background: @blue; border: 1px solid @blue; border-radius: 6px; padding: 0 26px; min-height: 30px; max-height: 30px;
                color: @{#ffffff|#0f2340}; font-weight: 600; }
            QPushButton#simpleLabelPrint:hover { background: @darkBlue; border-color: @darkBlue; }
            QPushButton#simpleLabelProof:disabled, QPushButton#simpleLabelPrint:disabled {
                background: @{#e6e9ee|#22272f}; border-color: @{#e6e9ee|#22272f}; color: @disabledText; }
        )")));
        fitButtons();
    });
    theme::bind(m_sheetPart, [this] {
        m_sheetPart->setStyleSheet(labelui::buttonCss() + theme::css(QStringLiteral("QLabel[muted=\"true\"] { color: @mutedText; }")));
        fitButtons();
    });
    connect(m_usedButton, &QPushButton::clicked, this, [this] { setUsedMode(true); });
    connect(m_usedDone, &QPushButton::clicked, this, [this] { setUsedMode(false); });
    connect(m_prevSheet, &QToolButton::clicked, this, [this] { showSheet(m_page - 1); });
    connect(m_nextSheet, &QToolButton::clicked, this, [this] { showSheet(m_page + 1); });
    connect(m_print, &QPushButton::clicked, this, &SimpleLabelSheets::printRequested);
    connect(m_proof, &QPushButton::clicked, this, &SimpleLabelSheets::proofRequested);
    connect(m_change, &QPushButton::clicked, this, &SimpleLabelSheets::sheetRequested);
    for (LabelSectionHeader* h : {m_header, m_sheetHeader})
        connect(h, &LabelSectionHeader::toggled, this, [this] {
            applyOpen();
            emit openChanged(isOpenNow());
        });
    setUsedMode(false);
    setDockMode(false);
    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    m_timer->setInterval(250);
    connect(m_timer, &QTimer::timeout, this, &SimpleLabelSheets::rebuild);
}

// Andockfenster (Fortgeschritten): beide Abschnitte zuklappbar, die Leiste der Karte in einer Zeile, «Probedruck» und «Drucken» rechts
// nebeneinander. «Einfach» (schmale Spalte): immer offen, die Leiste zweizeilig, die Knöpfe untereinander.
void SimpleLabelSheets::setDockMode(bool dock)
{
    m_dock = dock;
    m_header->setCollapsible(dock);
    m_sheetHeader->setCollapsible(dock);
    m_sheetHeader->setInfo(dock ? m_sheetText : QString());
    m_sheetNote->setVisible(!dock);
    m_sheetNote->setText(m_sheetText);
    m_printNote->setVisible(!dock);
    m_printNote->setText(m_printText);
    m_header->setInfo(dock ? m_printText : QString());
    while (m_buttons->count() > 0)
        delete m_buttons->takeAt(0);
    while (m_barGrid->count() > 0)
        delete m_barGrid->takeAt(0);
    m_hint->setVisible(!dock && !m_usedMode);
    // Leiste: «Bogen 1 von 2» ‹ › … «Benutzte Plätze markieren»; im Markiermodus Anleitung … «Fertig» (Feder und Anleitung teilen
    // sich eine Zelle, sichtbar ist je eines)
    for (int c = 0; c < 6; ++c)
        m_barGrid->setColumnStretch(c, c == 3 ? 1 : 0);
    if (dock) {
        m_barGrid->addWidget(m_pageLabel, 0, 0);
        m_barGrid->addWidget(m_prevSheet, 0, 1);
        m_barGrid->addWidget(m_nextSheet, 0, 2);
        m_barGrid->addWidget(m_barSpring, 0, 3);
        m_barGrid->addWidget(m_markText, 0, 0, 1, 4);
        m_barGrid->addWidget(m_usedButton, 0, 4);
        m_barGrid->addWidget(m_usedDone, 0, 5);
        m_buttons->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum), 0, 0);
        m_buttons->addWidget(m_proof, 0, 1);
        m_buttons->addWidget(m_print, 0, 2);
        m_buttons->setColumnStretch(0, 1);
    } else {
        m_barGrid->addWidget(m_pageLabel, 0, 0);
        m_barGrid->addWidget(m_prevSheet, 0, 1);
        m_barGrid->addWidget(m_nextSheet, 0, 2);
        m_barGrid->addWidget(m_barSpring, 0, 3);
        m_barGrid->addWidget(m_markText, 0, 0, 1, 6);
        m_barGrid->addWidget(m_usedButton, 1, 0, 1, 6);
        m_barGrid->addWidget(m_usedDone, 1, 0, 1, 6, Qt::AlignRight);
        m_buttons->addWidget(m_proof, 0, 0, 1, 3);
        m_buttons->addWidget(m_print, 1, 0, 1, 3);
        m_buttons->setColumnStretch(0, 0);
    }
    applyOpen();
}

void SimpleLabelSheets::fitButtons()
{
    for (QPushButton* b : {m_change, m_usedButton, m_usedDone, m_proof, m_print}) {
        if (!b)
            continue;
        b->setMinimumWidth(0);
        b->ensurePolished();
        b->setMinimumWidth(std::max(b->sizeHint().width(), b->minimumSizeHint().width()) + 4);
    }
}

void SimpleLabelSheets::showEvent(QShowEvent* e)
{
    QWidget::showEvent(e);
    fitButtons();
}

void SimpleLabelSheets::setSheetText(const QString& text)
{
    m_sheetText = text;
    m_sheetHeader->setInfo(m_dock ? text : QString());
    m_sheetNote->setText(text);
}

void SimpleLabelSheets::setPrintInfo(const QString& text)
{
    m_printText = text;
    m_header->setInfo(m_dock ? text : QString());
    m_printNote->setText(text);
}

bool SimpleLabelSheets::isOpenNow() const
{
    return !m_dock || m_header->isOpen();
}

void SimpleLabelSheets::applyOpen()
{
    const bool open = isOpenNow();
    m_body->setVisible(open);
    setMaximumHeight(open ? QWIDGETSIZE_MAX : m_header->sizeHint().height() + 12);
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

// Markiermodus: die Leiste wird hellblau mit Anleitung und «Fertig», die Karte bekommt einen blauen Rand, der erste Bogen steht da,
// Drucken wartet bis «Fertig»
void SimpleLabelSheets::setUsedMode(bool on)
{
    m_usedMode = on;
    if (on)
        m_page = 0;
    if (m_bar) {
        m_pageLabel->setVisible(!on);
        m_barSpring->setVisible(!on);
        m_usedButton->setVisible(!on);
        m_markText->setVisible(on);
        m_usedDone->setVisible(on);
        for (QWidget* w : {static_cast<QWidget*>(m_card), m_bar})
            if (w->property("marking").toBool() != on) {
                w->setProperty("marking", on);
                w->style()->unpolish(w);
                w->style()->polish(w);
            }
    }
    if (m_hint) {
        m_hint->setVisible(!m_dock && !on); // im Andockfenster nie (spart Höhe), im Markiermodus erklärt die Leiste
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

// Der Schalter sagt, was gilt: «Benutzte Plätze markieren» oder «9 Plätze schon benutzt» (ein Klick ändert sie)
void SimpleLabelSheets::updateUsedTexts()
{
    if (!m_usedButton)
        return;
    const int n = int(m_used.size());
    m_usedButton->setText(n == 0 ? tr("Benutzte Plätze markieren") : n == 1 ? tr("1 Platz schon benutzt") : tr("%1 Plätze schon benutzt").arg(n));
    m_usedButton->setToolTip(n == 0 ? tr("Plätze markieren, die auf dem Bogen schon beklebt sind; die Etiketten rücken nach")
                                    : tr("Benutzte Plätze ändern"));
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
