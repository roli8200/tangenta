#include "SimpleLabelPanel.h"

#include "Canvas.h"
#include "Editor.h"
#include "LabelModel.h"
#include "Labels.h"
#include "Options.h"
#include "Theme.h"

#include <QApplication>
#include <QClipboard>
#include <QEvent>
#include <QHelpEvent>
#include <QHBoxLayout>
#include <QHeaderView>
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
#include <QTableWidget>
#include <QTimer>
#include <QToolButton>
#include <QToolTip>
#include <QVBoxLayout>

#include <algorithm>

namespace vek {

// --- Liste --------------------------------------------------------------------------------------------------------------------

SimpleLabelPanel::SimpleLabelPanel(QWidget* parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("simpleLabelPanel"));
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(8, 8, 8, 8);
    outer->setSpacing(6);
    auto* title = new QLabel(tr("Was steht drauf?"), this);
    title->setObjectName(QStringLiteral("simpleLabelPanelTitle"));
    QFont f = title->font();
    f.setBold(true);
    f.setPointSizeF(f.pointSizeF() * 1.15);
    title->setFont(f);
    outer->addWidget(title);

    m_stack = new QStackedWidget(this);
    outer->addWidget(m_stack, 1);

    // Seite 0: die Liste
    auto* listPage = new QWidget(m_stack);
    auto* lv = new QVBoxLayout(listPage);
    lv->setContentsMargins(0, 0, 0, 0);
    lv->setSpacing(6);
    auto* top = new QHBoxLayout;
    top->setSpacing(4);
    m_import = new QToolButton(listPage);
    m_import->setObjectName(QStringLiteral("simpleLabelImport"));
    m_import->setText(tr("Importieren …"));
    m_import->setToolTip(tr("Eine Liste aus einer Datei holen (CSV, Excel, Calc)"));
    m_import->setToolButtonStyle(Qt::ToolButtonTextOnly);
    m_import->setCursor(Qt::PointingHandCursor);
    m_addRow = new QPushButton(tr("+ Zeile"), listPage);
    m_addRow->setObjectName(QStringLiteral("simpleLabelAddRow"));
    m_addRow->setToolTip(tr("Eine leere Zeile ans Ende setzen. Aus Excel kopierte Zellen lassen sich auch einfügen (Strg+V)."));
    m_delete = new QPushButton(tr("Zeilen löschen"), listPage);
    m_delete->setObjectName(QStringLiteral("simpleLabelDeleteRows"));
    m_delete->setToolTip(tr("Die gewählten Zeilen löschen (Entf)"));
    top->addWidget(m_import);
    top->addWidget(m_addRow);
    top->addStretch(1);
    lv->addLayout(top);
    auto* second = new QHBoxLayout;
    second->setSpacing(4);
    m_field = new QToolButton(listPage);
    m_field->setObjectName(QStringLiteral("simpleLabelField"));
    m_field->setText(tr("Feld einfügen"));
    m_field->setToolTip(tr("Ein Feld der Liste ins Etikett setzen, z. B. {Vorname}"));
    m_field->setPopupMode(QToolButton::InstantPopup);
    m_fieldMenu = new QMenu(m_field);
    m_fieldMenu->setObjectName(QStringLiteral("simpleLabelFieldMenu"));
    m_field->setMenu(m_fieldMenu);
    m_columns = new QToolButton(listPage);
    m_columns->setObjectName(QStringLiteral("simpleLabelColumns"));
    m_columns->setText(tr("Spalte"));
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
    second->addWidget(m_delete);
    second->addWidget(m_columns);
    second->addStretch(1);
    lv->addLayout(second);
    auto* third = new QHBoxLayout; // «Nummern erzeugen …» in eigener Zeile: sonst wird die Zeile zu breit
    third->addWidget(m_field);
    third->addWidget(m_numbers);
    third->addStretch(1);
    lv->addLayout(third);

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
    explain->setWordWrap(true);
    explain->setEnabled(false);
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
        setStyleSheet(theme::css(QStringLiteral(R"(
            QFrame#simpleLabelWarning { background: @{#fff3e0|#4a3a20}; border: 1px solid @warning; border-radius: 4px; }
            QFrame#simpleLabelWarning QLabel { color: @warning; }
            QLabel#simpleLabelSummary { color: @mutedText; }
            QToolButton#simpleLabelImport { background: @blue; color: @{#ffffff|#0f2340}; border: 0; border-radius: 4px; padding: 5px 12px; font-weight: 600; }
            QToolButton#simpleLabelImport:hover { background: @darkBlue; }
        )")));
    });

    // Knöpfe schneiden ihren Text nie ab: Mindestbreite nach Text und Rand
    for (QAbstractButton* b : std::initializer_list<QAbstractButton*>{m_import, m_addRow, m_delete, m_numbers, m_createList}) {
        b->ensurePolished();
        b->setMinimumWidth(b->sizeHint().width() + 8);
    }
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

void SimpleLabelPanel::rebuildFieldMenu()
{
    m_fieldMenu->clear();
    for (const QString& name : std::as_const(m_names))
        m_fieldMenu->addAction(QStringLiteral("{%1}").arg(name), this, [this, name] { emit insertFieldRequested(name); });
    m_field->setEnabled(!m_names.isEmpty());
}

void SimpleLabelPanel::setState(const State& state)
{
    m_busy = true;
    m_inventory = state.inventory;
    m_stack->setCurrentIndex(state.hasList ? 0 : 1);
    m_count->setValue(state.singleCount);
    m_summary->setText(state.summary);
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
            rebuildFieldMenu();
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
        rebuildFieldMenu();
        m_warning->setVisible(false);
    }
    m_numbers->setVisible(m_inventory);
    m_busy = false;
}

bool SimpleLabelPanel::eventFilter(QObject* watched, QEvent* event)
{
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
            QToolTip::showText(e->globalPosition().toPoint(), tr("Schon benutzter Platz: mit «Benutzte Plätze …» wieder frei machen"), this);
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

SimpleLabelSheets::SimpleLabelSheets(Canvas& canvas, QWidget* parent) : QWidget(parent), m_canvas(canvas)
{
    setObjectName(QStringLiteral("simpleLabelSheets"));
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(6, 8, 6, 8);
    outer->setSpacing(6);
    auto* title = new QLabel(tr("Bögen"), this);
    QFont f = title->font();
    f.setBold(true);
    f.setPointSizeF(f.pointSizeF() * 1.15);
    title->setFont(f);
    outer->addWidget(title);
    m_hint = new QLabel(this);
    m_hint->setObjectName(QStringLiteral("simpleLabelSheetsHint"));
    m_hint->setWordWrap(true);
    m_hint->setEnabled(false);
    outer->addWidget(m_hint);
    m_usedButton = new QPushButton(tr("Benutzte Plätze …"), this);
    m_usedButton->setObjectName(QStringLiteral("simpleLabelUsedButton"));
    m_usedButton->setCheckable(true);
    m_usedButton->setFocusPolicy(Qt::NoFocus);
    m_usedButton->setToolTip(tr("Plätze markieren, die auf dem Bogen schon beklebt sind"));
    outer->addWidget(m_usedButton);
    connect(m_usedButton, &QPushButton::toggled, this, [this](bool on) { setUsedMode(on); });
    setUsedMode(false);
    m_scroll = new QScrollArea(this);
    m_scroll->setObjectName(QStringLiteral("simpleLabelSheetsScroll"));
    m_scroll->setWidgetResizable(true);
    m_scroll->setFrameShape(QFrame::NoFrame);
    m_scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_host = new QWidget;
    m_hostLayout = new QVBoxLayout(m_host);
    m_hostLayout->setContentsMargins(0, 0, 0, 0);
    m_hostLayout->setSpacing(8);
    m_scroll->setWidget(m_host);
    outer->addWidget(m_scroll, 1);
    auto* buttons = new QVBoxLayout; // untereinander: der Streifen darf schmal bleiben
    m_print = new QPushButton(tr("Drucken"), this);
    m_print->setObjectName(QStringLiteral("simpleLabelPrint"));
    m_print->setToolTip(tr("Die Bögen auf Etikettenpapier drucken"));
    m_proof = new QPushButton(tr("Probedruck"), this);
    m_proof->setObjectName(QStringLiteral("simpleLabelProof"));
    m_proof->setToolTip(tr("Auf Normalpapier drucken, mit den Rändern aller Etiketten, und gegen das Licht an den Bogen halten"));
    buttons->addWidget(m_print);
    buttons->addWidget(m_proof);
    outer->addLayout(buttons);
    connect(m_print, &QPushButton::clicked, this, &SimpleLabelSheets::printRequested);
    for (QPushButton* b : {m_print, m_proof}) {
        b->ensurePolished();
        b->setMinimumWidth(b->sizeHint().width() + 8);
    }
    connect(m_proof, &QPushButton::clicked, this, &SimpleLabelSheets::proofRequested);
    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    m_timer->setInterval(250);
    connect(m_timer, &QTimer::timeout, this, &SimpleLabelSheets::rebuild);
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
    // Vorhandene Ansichten behalten, wenn die Zahl gleich bleibt
    while (m_hostLayout->count() > 0) {
        QLayoutItem* item = m_hostLayout->takeAt(0);
        if (QWidget* w = item->widget())
            w->deleteLater();
        delete item;
    }
    m_views.clear();
    for (int i = 0; i < m_sheets; ++i) {
        auto* caption = new QLabel(tr("Bogen %1").arg(i + 1), m_host);
        caption->setObjectName(QStringLiteral("simpleLabelSheetCaption-%1").arg(i));
        caption->setEnabled(false);
        m_hostLayout->addWidget(caption);
        auto* view = new SheetView(*this, i);
        m_hostLayout->addWidget(view);
        view->setParent(m_host);
        m_views << view;
    }
    m_hostLayout->addStretch(1);
    // Grösse: Breite des Streifens, Höhe nach dem Bogen
    const int width = std::max(120, m_scroll->viewport()->width() - 4);
    const QSizeF sheet = m_imposition->stock.sheet;
    const int height = int(width * sheet.height() / std::max(1.0, sheet.width()));
    for (QWidget* v : std::as_const(m_views))
        v->setFixedSize(width, height);
    m_host->update();
}

void SimpleLabelSheets::resizeEvent(QResizeEvent* e)
{
    QWidget::resizeEvent(e);
    if (m_imposition) {
        const int width = std::max(120, m_scroll->viewport()->width() - 4);
        const QSizeF sheet = m_imposition->stock.sheet;
        const int height = int(width * sheet.height() / std::max(1.0, sheet.width()));
        for (QWidget* w : std::as_const(m_views)) {
            auto* v = static_cast<SheetView*>(w);
            if (v->width() != width) {
                v->setFixedSize(width, height);
                v->invalidate();
            }
        }
    }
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

void SimpleLabelSheets::setUsedMode(bool on)
{
    m_usedMode = on;
    if (m_usedButton) {
        const QSignalBlocker block(m_usedButton);
        m_usedButton->setChecked(on);
        m_usedButton->setText(on ? tr("Fertig") : tr("Benutzte Plätze …"));
    }
    if (m_hint) {
        m_hint->setEnabled(on);
        m_hint->setText(on ? tr("Klick auf einen Platz: schon benutzt oder wieder frei. Mit «Fertig» zurück.")
                           : tr("Klick: Etikett bearbeiten · Benutzte Plätze …"));
    }
    for (QWidget* v : std::as_const(m_views))
        v->update();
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

// --- Kopf des Andockfensters in «Fortgeschritten» -------------------------------------------------------------------------------

SimpleLabelDockHeader::SimpleLabelDockHeader(QWidget* parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("simpleLabelDockHeader"));
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(8, 8, 8, 4);
    outer->setSpacing(6);
    // Ein Schritt: Nummer und Name links, rechts Text und Knöpfe (die Knöpfe brechen bei schmalem Fenster nicht um, sondern stehen in eigenen Zeilen)
    auto step = [this, outer](int number, const QString& title, QVBoxLayout** content) {
        auto* row = new QHBoxLayout;
        row->setSpacing(8);
        auto* head = new QLabel(QStringLiteral("%1  %2").arg(number).arg(title), this);
        head->setObjectName(QStringLiteral("simpleLabelStep%1").arg(number));
        QFont f = head->font();
        f.setBold(true);
        head->setFont(f);
        head->setFixedWidth(QFontMetrics(f).horizontalAdvance(QStringLiteral("0  ") + tr("Gestalten")) + 6);
        head->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        auto* box = new QVBoxLayout;
        box->setSpacing(4);
        row->addWidget(head, 0, Qt::AlignTop);
        row->addLayout(box, 1);
        outer->addLayout(row);
        *content = box;
    };
    auto button = [this](const QString& name, const QString& text, const QString& tip) {
        auto* b = new QPushButton(text, this);
        b->setObjectName(name);
        b->setToolTip(tip);
        b->setCursor(Qt::PointingHandCursor);
        b->setFocusPolicy(Qt::NoFocus);
        b->ensurePolished();
        b->setMinimumWidth(b->sizeHint().width());
        return b;
    };
    QVBoxLayout* box = nullptr;
    // 1 Bogen
    step(1, tr("Bogen"), &box);
    m_sheet = new QLabel(this);
    m_sheet->setObjectName(QStringLiteral("simpleLabelDockSheet"));
    m_sheet->setWordWrap(true);
    box->addWidget(m_sheet);
    m_sheetButton = button(QStringLiteral("simpleLabelDockSheetButton"), tr("Wechseln …"), tr("Anderen Bogen wählen"));
    {
        auto* r = new QHBoxLayout;
        r->addWidget(m_sheetButton);
        r->addStretch(1);
        box->addLayout(r);
    }
    // 2 Liste
    step(2, tr("Liste"), &box);
    m_count = new QLabel(this);
    m_count->setObjectName(QStringLiteral("simpleLabelDockCount"));
    m_count->setWordWrap(true);
    box->addWidget(m_count);
    m_import = button(QStringLiteral("simpleLabelDockImport"), tr("Importieren …"), tr("Eine Liste aus einer Datei holen (CSV, Excel, Calc)"));
    {
        auto* r = new QHBoxLayout;
        r->addWidget(m_import);
        r->addStretch(1);
        box->addLayout(r);
    }
    // 3 Gestalten
    step(3, tr("Gestalten"), &box);
    {
        auto* r2 = new QHBoxLayout;
        m_field = button(QStringLiteral("simpleLabelDockField"), tr("Feld einfügen"), tr("Ein Feld der Liste ins Etikett setzen, z. B. {Vorname}"));
        m_fieldMenu = new QMenu(m_field);
        m_fieldMenu->setObjectName(QStringLiteral("simpleLabelDockFieldMenu"));
        m_field->setMenu(m_fieldMenu);
        r2->addWidget(m_field);
        r2->addStretch(1);
        box->addLayout(r2);
    }
    // 4 Drucken
    step(4, tr("Drucken"), &box);
    {
        auto* r = new QHBoxLayout;
        m_proof = button(QStringLiteral("simpleLabelDockProof"), tr("Probedruck"), tr("Zuerst auf Normalpapier: der Bogen mit den Umrissen der Etiketten"));
        r->addWidget(m_proof);
        r->addStretch(1);
        box->addLayout(r);
        auto* r2 = new QHBoxLayout;
        m_print = button(QStringLiteral("simpleLabelDockPrint"), tr("Etiketten drucken …"), tr("Die Bögen auf die Etiketten drucken"));
        r2->addWidget(m_print);
        r2->addStretch(1);
        box->addLayout(r2);
    }
    auto* line = new QFrame(this);
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);
    outer->addWidget(line);

    connect(m_sheetButton, &QPushButton::clicked, this, &SimpleLabelDockHeader::sheetRequested);
    connect(m_import, &QPushButton::clicked, this, &SimpleLabelDockHeader::importRequested);
    connect(m_proof, &QPushButton::clicked, this, &SimpleLabelDockHeader::proofRequested);
    connect(m_print, &QPushButton::clicked, this, &SimpleLabelDockHeader::printRequested);
    setColumns({}, false);
    setAddressCount(0);
}

void SimpleLabelDockHeader::setSheetText(const QString& text)
{
    m_sheet->setText(text);
    m_sheet->setToolTip(text);
}

void SimpleLabelDockHeader::setColumns(const QStringList& columns, bool dataView)
{
    const bool list = !columns.isEmpty();
    m_field->setEnabled(list);
    m_fieldMenu->clear();
    for (const QString& name : columns)
        m_fieldMenu->addAction(QStringLiteral("{%1}").arg(name), this, [this, name] { emit fieldRequested(name); });
    Q_UNUSED(dataView);
}

void SimpleLabelDockHeader::setAddressCount(int rows)
{
    m_count->setText(rows <= 0 ? tr("Noch keine Liste") : rows == 1 ? tr("1 Zeile") : tr("%1 Zeilen").arg(rows));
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
