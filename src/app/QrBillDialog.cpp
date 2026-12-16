#include "QrBillDialog.h"

#include "Document.h"
#include "Icons.h"
#include "Options.h"
#include "Page.h"
#include "TableObject.h"
#include "Theme.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QFrame>
#include <QGlyphRun>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPushButton>
#include <QTabWidget>
#include <QTableWidget>
#include <QToolButton>
#include <QToolTip>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <functional>

namespace vek {

namespace {

constexpr double kPreviewScale = 2.4; // px je mm

QString shortened(const QString& text, int length = 28)
{
    return text.size() > length ? text.left(length - 1) + QStringLiteral("…") : text;
}

} // namespace

// --- Zelle wählen -------------------------------------------------------------------

QList<const TableObject*> TableCellPicker::tables(const Document& doc)
{
    QList<const TableObject*> out;
    std::function<void(const Node&)> walk = [&](const Node& n) {
        if (const auto* t = node_cast<TableObject>(&n))
            out << t;
        for (int i = 0; i < n.childCount(); ++i)
            walk(*n.child(i));
    };
    for (int i = 0; i < doc.pageCount(); ++i)
        walk(doc.page(i));
    walk(doc.masterPage());
    return out;
}

QString TableCellPicker::tableName(const Document& doc, const TableObject& table)
{
    const Page* page = doc.pageOf(table.id());
    const int index = page ? doc.pageIndex(page->id()) : -1;
    const QString name = table.name().isEmpty() ? tr("Tabelle") : table.name();
    if (index < 0)
        return tr("%1 (Masterseite)").arg(name);
    return tr("%1 (Seite %2)").arg(name).arg(index + 1);
}

TableCellPicker::TableCellPicker(const Document& doc, const std::optional<QrBillObject::CellLink>& current, bool preferTotal, QWidget* parent)
    : QDialog(parent), m_doc(doc), m_tables(tables(doc)), m_preferTotal(preferTotal)
{
    setWindowTitle(tr("Wert aus Tabelle"));
    auto* main = new QVBoxLayout(this);
    auto* explain = new QLabel(tr("Zelle anklicken, deren Wert in die QR-Rechnung kommt. Ändert sich die Tabelle, "
                                  "folgt die QR-Rechnung."),
                               this);
    explain->setWordWrap(true);
    main->addWidget(explain);
    auto* form = new QFormLayout;
    main->addLayout(form);
    m_tableBox = new QComboBox(this);
    m_tableBox->setObjectName(QStringLiteral("qrbill-pick-table"));
    for (const TableObject* t : std::as_const(m_tables))
        m_tableBox->addItem(tableName(doc, *t));
    form->addRow(tr("Tabelle:"), m_tableBox);
    m_cells = new QTableWidget(this);
    m_cells->setObjectName(QStringLiteral("qrbill-pick-cells"));
    m_cells->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_cells->setSelectionMode(QAbstractItemView::SingleSelection);
    m_cells->setMinimumSize(560, 260);
    main->addWidget(m_cells, 1);
    m_info = new QLabel(this);
    main->addWidget(m_info);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    main->addWidget(buttons);

    connect(m_tableBox, &QComboBox::currentIndexChanged, this, &TableCellPicker::showTable);
    connect(m_cells, &QTableWidget::currentCellChanged, this, &TableCellPicker::updateInfo);
    connect(m_cells, &QTableWidget::cellDoubleClicked, this, &QDialog::accept);

    int start = 0;
    if (current)
        for (int i = 0; i < m_tables.size(); ++i)
            if (m_tables[i]->id() == current->table)
                start = i;
    m_tableBox->setCurrentIndex(start);
    if (start == 0)
        showTable(start); // sonst schon über currentIndexChanged
    if (current && start < m_tables.size() && m_tables[start]->id() == current->table)
        select(current->row, current->column);
    buttons->button(QDialogButtonBox::Ok)->setEnabled(!m_tables.isEmpty());
    if (m_tables.isEmpty())
        m_info->setText(tr("Das Dokument enthält keine Tabelle."));
}

void TableCellPicker::showTable(int index)
{
    m_cells->clear();
    const TableObject* t = m_tables.value(index);
    if (!t) {
        m_cells->setRowCount(0);
        m_cells->setColumnCount(0);
        return;
    }
    // grosse importierte Tabellen: nur der Anfang (eine Rechnung hat selten so viele Zeilen)
    const int rows = std::min(t->rows(), 2000);
    m_cells->setRowCount(rows);
    m_cells->setColumnCount(t->columns());
    QStringList columns;
    for (int c = 0; c < t->columns(); ++c)
        columns << QrBillObject::cellAddress(0, c).chopped(1);
    m_cells->setHorizontalHeaderLabels(columns);
    const auto calc = t->calculator();
    int totalRow = -1, totalColumn = -1;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < t->columns(); ++c) {
            if (t->isCovered(r, c))
                continue;
            auto* item = new QTableWidgetItem(shortened(t->displayText(*calc, r, c)));
            if (t->isNumericCell(r, c)) {
                item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
                // unterste Zahl der am weitesten rechts liegenden Spalte mit Zahlen: meist das Total
                if (c > totalColumn || (c == totalColumn && r > totalRow)) {
                    totalRow = r;
                    totalColumn = c;
                }
            }
            m_cells->setItem(r, c, item);
        }
    m_cells->resizeColumnsToContents();
    if (m_preferTotal && totalRow >= 0)
        select(totalRow, totalColumn);
    updateInfo();
}

void TableCellPicker::select(int row, int column)
{
    m_cells->setCurrentCell(row, column);
    if (QTableWidgetItem* item = m_cells->item(row, column))
        m_cells->scrollToItem(item);
    updateInfo();
}

std::optional<QrBillObject::CellLink> TableCellPicker::link() const
{
    const TableObject* t = m_tables.value(m_tableBox->currentIndex());
    const int row = m_cells->currentRow(), column = m_cells->currentColumn();
    if (!t || row < 0 || column < 0)
        return std::nullopt;
    return QrBillObject::CellLink{t->id(), row, column};
}

void TableCellPicker::updateInfo()
{
    const std::optional<QrBillObject::CellLink> l = link();
    const TableObject* t = m_tables.value(m_tableBox->currentIndex());
    if (!l || !t) {
        m_info->setText(m_tables.isEmpty() ? tr("Das Dokument enthält keine Tabelle.") : tr("Keine Zelle gewählt."));
        return;
    }
    m_info->setText(tr("Zelle %1: %2").arg(l->address(), t->displayText(l->row, l->column)));
}

// --- Dialog -------------------------------------------------------------------------

QrBillDialog::QrBillDialog(const QrBillObject& initial, const Document& doc, const QString& pageLanguage, bool inserting, QWidget* parent)
    : QDialog(parent), m_doc(doc), m_pageLanguage(pageLanguage), m_values(initial.values()), m_links(initial.links())
{
    setWindowTitle(inserting ? tr("Schweizer QR-Rechnung einfügen") : tr("Schweizer QR-Rechnung bearbeiten"));
    auto* main = new QVBoxLayout(this);
    auto* row = new QHBoxLayout;
    main->addLayout(row);

    m_tabs = new QTabWidget(this);
    m_tabs->setUsesScrollButtons(false); // alle Registerkarten sichtbar
    row->addWidget(m_tabs, 1);
    auto page = [this](const QString& iconName, const QString& title) {
        auto* w = new QWidget(m_tabs);
        auto* v = new QVBoxLayout(w);
        m_tabs->addTab(w, icon(iconName), title);
        return std::pair<QWidget*, QVBoxLayout*>{w, v};
    };
    auto group = [](QWidget* parent, QVBoxLayout* v, const QString& title, const QString& name) {
        auto* box = new QGroupBox(title, parent);
        box->setObjectName(name);
        auto* form = new QFormLayout(box);
        form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        v->addWidget(box);
        return form;
    };
    auto note = [](const QString& text, QWidget* parent) {
        auto* label = new QLabel(text, parent);
        label->setWordWrap(true);
        theme::bind(label, [label] { label->setStyleSheet(theme::hintStyle()); });
        return label;
    };
    auto twoFields = [this](QWidget* parent, const QString& a, const QString& pa, const QString& b, const QString& pb, int stretchA,
                            int stretchB) {
        auto* w = new QWidget(parent);
        auto* h = new QHBoxLayout(w);
        h->setContentsMargins(0, 0, 0, 0);
        h->addWidget(fieldRow(a, pa, w), stretchA);
        h->addWidget(fieldRow(b, pb, w), stretchB);
        return w;
    };

    // Zahlungsempfänger: oben die Herkunft (Optionen oder nur diese Rechnung), darunter Konto und Adresse
    {
        auto [w, v] = page(QStringLiteral("qr-creditor"), tr("Zahlungsempfänger"));
        m_optionsFrame = new QFrame(w);
        m_optionsFrame->setObjectName(QStringLiteral("qrbill-options-frame"));
        auto* frame = new QVBoxLayout(m_optionsFrame);
        m_fromOptions = new QCheckBox(tr("Zahlungsempfänger aus den Optionen"), m_optionsFrame);
        m_fromOptions->setObjectName(QStringLiteral("qrbill-from-options"));
        m_fromOptions->setToolTip(tr("Konto und Adresse aus Extras › Optionen › Global › QR-Rechnung; die QR-Rechnung folgt "
                                     "jeder Änderung dort"));
        m_fromOptions->setChecked(initial.creditorFromOptions());
        frame->addWidget(m_fromOptions);
        m_optionsNote = new QLabel(m_optionsFrame);
        m_optionsNote->setObjectName(QStringLiteral("qrbill-options-note"));
        m_optionsNote->setWordWrap(true);
        frame->addWidget(m_optionsNote);
        auto* buttons = new QHBoxLayout;
        m_openOptions = new QPushButton(icon(QStringLiteral("options")), tr("In den Optionen eintragen …"), m_optionsFrame);
        m_openOptions->setObjectName(QStringLiteral("qrbill-open-options"));
        m_openOptions->setToolTip(tr("Extras › Optionen › Global › QR-Rechnung öffnen"));
        m_openOptions->hide();
        m_loadOptions = new QPushButton(icon(QStringLiteral("doc-import")), tr("Aus den Optionen übernehmen"), m_optionsFrame);
        m_loadOptions->setObjectName(QStringLiteral("qrbill-load-options"));
        m_saveOptions = new QPushButton(icon(QStringLiteral("doc-save")), tr("In den Optionen speichern"), m_optionsFrame);
        m_saveOptions->setObjectName(QStringLiteral("qrbill-save-options"));
        buttons->addWidget(m_openOptions);
        buttons->addWidget(m_loadOptions);
        buttons->addWidget(m_saveOptions);
        buttons->addStretch(1);
        frame->addLayout(buttons);
        v->addWidget(m_optionsFrame);

        QFormLayout* form = group(w, v, tr("Konto und Adresse"), QStringLiteral("qrbill-group-creditor"));
        form->addRow(tr("IBAN:"), fieldRow(QStringLiteral("account"), tr("CH.. .... .... .... .... . (IBAN oder QR-IBAN)"), w));
        form->addRow(tr("Name:"), fieldRow(QStringLiteral("creditorName"), tr("Inhaber des Kontos"), w));
        form->addRow(tr("Strasse, Nr.:"), twoFields(w, QStringLiteral("creditorStreet"), tr("Strasse oder Postfach"),
                                                     QStringLiteral("creditorBuilding"), tr("Nr."), 4, 1));
        form->addRow(tr("PLZ, Ort:"), twoFields(w, QStringLiteral("creditorPostalCode"), tr("PLZ"), QStringLiteral("creditorTown"), tr("Ort"), 1, 3));
        form->addRow(tr("Land:"), fieldRow(QStringLiteral("creditorCountry"), tr("CH"), w));
        v->addWidget(note(tr("Name und Adresse wie beim Konto hinterlegt. Seit November 2025 sind nur noch strukturierte "
                             "Adressen erlaubt (Strasse, Nummer, PLZ und Ort getrennt)."),
                          w));
        v->addStretch(1);
    }
    // Zahlungspflichtiger
    {
        auto [w, v] = page(QStringLiteral("qr-debtor"), tr("Zahlungspflichtiger"));
        QFormLayout* form = group(w, v, tr("Zahlbar durch"), QStringLiteral("qrbill-group-debtor"));
        form->addRow(tr("Name:"), fieldRow(QStringLiteral("debtorName"), tr("leer: Feld zum Ausfüllen von Hand"), w));
        form->addRow(tr("Strasse, Nr.:"),
                     twoFields(w, QStringLiteral("debtorStreet"), tr("Strasse oder Postfach"), QStringLiteral("debtorBuilding"), tr("Nr."), 4, 1));
        form->addRow(tr("PLZ, Ort:"), twoFields(w, QStringLiteral("debtorPostalCode"), tr("PLZ"), QStringLiteral("debtorTown"), tr("Ort"), 1, 3));
        form->addRow(tr("Land:"), fieldRow(QStringLiteral("debtorCountry"), tr("CH"), w));
        v->addWidget(note(tr("Felder dürfen Seriendruckfelder wie {Name} enthalten: Datei > Seriendruck setzt je Datensatz "
                             "die Werte ein. Ohne Zahler druckt der Zahlteil ein leeres Feld zum Ausfüllen von Hand."),
                          w));
        v->addStretch(1);
    }
    // Betrag und Währung, Referenz
    {
        auto [w, v] = page(QStringLiteral("qr-amount"), tr("Betrag und Referenz"));
        QFormLayout* amount = group(w, v, tr("Betrag und Währung"), QStringLiteral("qrbill-group-amount"));
        m_currency = new QComboBox(w);
        m_currency->setObjectName(QStringLiteral("qrbill-currency"));
        m_currency->addItems({QStringLiteral("CHF"), QStringLiteral("EUR")});
        m_currency->setCurrentIndex(initial.currency() == QLatin1String("EUR") ? 1 : 0);
        amount->addRow(tr("Währung:"), m_currency);
        amount->addRow(tr("Betrag:"), fieldRow(QStringLiteral("amount"), tr("leer: der Zahler trägt den Betrag ein"), w));
        QFormLayout* form = group(w, v, tr("Referenz"), QStringLiteral("qrbill-group-reference"));
        m_referenceType = new QComboBox(w);
        m_referenceType->setObjectName(QStringLiteral("qrbill-reference-type"));
        m_referenceType->addItems({tr("Ohne Referenz (NON)"), tr("QR-Referenz (QRR, nur mit QR-IBAN)"), tr("Creditor Reference (SCOR, ISO 11649)")});
        m_referenceType->setCurrentIndex(static_cast<int>(initial.referenceType()));
        form->addRow(tr("Referenzart:"), m_referenceType);
        auto* refRow = new QWidget(w);
        auto* refLayout = new QHBoxLayout(refRow);
        refLayout->setContentsMargins(0, 0, 0, 0);
        refLayout->addWidget(fieldRow(QStringLiteral("reference"), tr("z. B. Rechnungsnummer, Prüfziffer ergänzen"), refRow), 1);
        auto* complete = new QPushButton(tr("Prüfziffer ergänzen"), refRow);
        complete->setObjectName(QStringLiteral("qrbill-complete-reference"));
        complete->setToolTip(tr("QR-Referenz: mit Nullen auf 26 Ziffern auffüllen und die Prüfziffer anhängen; "
                                "Creditor Reference: RF und die zwei Prüfziffern voranstellen"));
        connect(complete, &QPushButton::clicked, this, &QrBillDialog::completeReference);
        refLayout->addWidget(complete);
        form->addRow(tr("Referenz:"), refRow);
        v->addWidget(note(tr("QR-IBAN (Institut 30000–31999) nur mit QR-Referenz und nur in CHF; "
                             "eine gewöhnliche IBAN mit Creditor Reference oder ohne Referenz."),
                          w));
        v->addStretch(1);
    }
    // Mitteilung und weitere Angaben
    {
        auto [w, v] = page(QStringLiteral("qr-message"), tr("Mitteilung"));
        QFormLayout* form = group(w, v, tr("Mitteilung"), QStringLiteral("qrbill-group-message"));
        form->addRow(tr("Mitteilung:"), fieldRow(QStringLiteral("message"), tr("z. B. Rechnung 2026-0147"), w));
        form->addRow(tr("Rechnungsinfo:"), fieldRow(QStringLiteral("billing"), tr("//S1/10/… (optional, für die Buchhaltung)"), w));
        QFormLayout* more = group(w, v, tr("Alternative Verfahren"), QStringLiteral("qrbill-group-alternatives"));
        more->addRow(tr("Verfahren 1:"), fieldRow(QStringLiteral("alternative1"), tr("alternatives Verfahren, z. B. eBill/B/…"), w));
        more->addRow(tr("Verfahren 2:"), fieldRow(QStringLiteral("alternative2"), QString(), w));
        v->addWidget(note(tr("Mitteilung und Rechnungsinformationen zusammen höchstens 140 Zeichen."), w));
        v->addStretch(1);
    }
    // Darstellung
    {
        auto [w, v] = page(QStringLiteral("page-settings"), tr("Darstellung"));
        QFormLayout* form = group(w, v, tr("Zahlteil"), QStringLiteral("qrbill-group-look"));
        m_language = new QComboBox(w);
        m_language->setObjectName(QStringLiteral("qrbill-language"));
        m_language->addItems({tr("Sprache der Seite"), tr("Deutsch"), tr("Französisch"), tr("Italienisch"), tr("Englisch"), tr("Rätoromanisch")});
        m_language->setCurrentIndex(initial.language().isEmpty() ? 0 : int(qrbill::languages().indexOf(qrbill::labelLanguage(initial.language()))) + 1);
        form->addRow(tr("Sprache:"), m_language);
        m_font = new QComboBox(w);
        m_font->addItems(QrBillObject::fontFamilies());
        m_font->setCurrentIndex(std::max(0, int(QrBillObject::fontFamilies().indexOf(initial.fontFamily()))));
        form->addRow(tr("Schrift:"), m_font);
        m_separator = new QComboBox(w);
        m_separator->addItems({tr("Ohne Trennlinien (perforiertes Papier)"), tr("Trennlinien mit Schere (PDF)"),
                               tr("Trennlinien mit Hinweis «Vor der Einzahlung abzutrennen» (PDF)")});
        m_separator->setCurrentIndex(static_cast<int>(initial.separator()));
        form->addRow(tr("Trennlinien:"), m_separator);
        m_background = new QCheckBox(tr("Weisser Hintergrund"), w);
        m_background->setChecked(initial.whiteBackground());
        form->addRow(QString(), m_background);
        v->addWidget(note(tr("Zahlteil mit Empfangsschein gehört an den unteren Rand der Seite (210 × 105 mm, nicht skalieren)."), w));
        v->addStretch(1);
    }

    // Rechts: Vorschau des Zahlteils und die Befunde der Prüfung
    auto* right = new QVBoxLayout;
    row->addLayout(right);
    auto* caption = new QLabel(tr("Vorschau des Zahlteils"), this);
    QFont bold = caption->font();
    bold.setBold(true);
    caption->setFont(bold);
    right->addWidget(caption);
    m_preview = new QLabel(this);
    m_preview->setObjectName(QStringLiteral("qrbill-preview"));
    m_preview->setFixedSize(int(QrBillObject::kWidth * kPreviewScale) + 2, int(QrBillObject::kHeight * kPreviewScale) + 2);
    m_preview->setFrameShape(QFrame::Box);
    m_preview->setAlignment(Qt::AlignCenter);
    right->addWidget(m_preview);
    m_status = new QLabel(this);
    m_status->setObjectName(QStringLiteral("qrbill-status"));
    m_status->setWordWrap(true);
    m_status->setFixedWidth(m_preview->width());
    m_status->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    right->addWidget(m_status, 1);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    main->addWidget(buttons);

    for (auto it = m_edits.cbegin(); it != m_edits.cend(); ++it) {
        if (!m_links.contains(it.key()))
            it.value()->setText(initial.value(it.key()));
        updateLinkRow(it.key());
        connect(it.value(), &QLineEdit::textChanged, this, &QrBillDialog::refresh);
    }
    // Eigene Felder des Zahlungsempfängers: die Kopie, solange die Angaben aus den Optionen kommen
    for (const QString& id : QrBillObject::creditorFields())
        if (!m_links.contains(id))
            m_ownCreditor.insert(id, initial.value(id));
    for (QComboBox* box : {m_currency, m_referenceType, m_language, m_font, m_separator})
        connect(box, &QComboBox::currentIndexChanged, this, &QrBillDialog::refresh);
    connect(m_background, &QCheckBox::toggled, this, &QrBillDialog::refresh);
    connect(m_fromOptions, &QCheckBox::toggled, this, &QrBillDialog::setFromOptions);
    connect(m_loadOptions, &QPushButton::clicked, this, &QrBillDialog::loadFromOptions);
    connect(m_saveOptions, &QPushButton::clicked, this, &QrBillDialog::saveToOptions);
    connect(m_openOptions, &QPushButton::clicked, this, [this] {
        if (!m_openOptionsFn)
            return;
        m_openOptionsFn();
        // Jetzt eingetragen und diese Rechnung hat noch keinen eigenen Zahlungsempfänger: die Angaben verwenden
        if (!usesOptions() && !qrbill::optionsCreditor().isEmpty() && typedCreditor().isEmpty())
            m_fromOptions->setChecked(true);
        showCreditor();
        refresh();
    });
    showCreditor();
    // Farben folgen dem Farbschema (auch die Zeichen in den Feldern)
    theme::bind(this, [this] { refresh(); });
}

void QrBillDialog::setOptionsOpener(std::function<void()> open)
{
    m_openOptionsFn = std::move(open);
    updateOptionsRow();
}

QWidget* QrBillDialog::fieldRow(const QString& id, const QString& placeholder, QWidget* parent)
{
    auto* w = new QWidget(parent);
    auto* h = new QHBoxLayout(w);
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(2);
    auto* edit = new QLineEdit(w);
    edit->setObjectName(QStringLiteral("qrbill-") + id);
    edit->setPlaceholderText(placeholder);
    // Zeichen am Feldende: Fehler (Gründe als Kurzinfo) bzw. gültige IBAN
    QAction* mark = edit->addAction(QIcon(), QLineEdit::TrailingPosition);
    mark->setObjectName(QStringLiteral("qrbill-mark-") + id);
    mark->setVisible(false);
    connect(mark, &QAction::triggered, edit, [edit, mark] { QToolTip::showText(edit->mapToGlobal(edit->rect().bottomRight()), mark->toolTip(), edit); });
    h->addWidget(edit, 1);
    auto* button = new QToolButton(w);
    button->setObjectName(QStringLiteral("qrbill-link-") + id);
    button->setAutoRaise(true);
    connect(button, &QToolButton::clicked, this, [this, id] {
        if (m_links.contains(id))
            setLink(id, std::nullopt);
        else
            pickCell(id);
    });
    h->addWidget(button);
    m_edits.insert(id, edit);
    m_linkButtons.insert(id, button);
    m_marks.insert(id, mark);
    return w;
}

void QrBillDialog::pickCell(const QString& id)
{
    TableCellPicker picker(m_doc, m_links.contains(id) ? std::optional<QrBillObject::CellLink>(m_links.value(id)) : std::nullopt,
                           id == QLatin1String("amount"), this);
    if (picker.exec() == QDialog::Accepted)
        setLink(id, picker.link());
}

void QrBillDialog::setLink(const QString& id, const std::optional<QrBillObject::CellLink>& link)
{
    QLineEdit* edit = m_edits.value(id);
    if (!edit)
        return;
    const QSignalBlocker block(edit);
    if (link) {
        if (!m_links.contains(id))
            m_values.insert(id, edit->text());
        m_links.insert(id, *link);
    } else if (m_links.contains(id)) {
        m_links.remove(id);
        edit->setText(m_values.value(id));
    }
    updateLinkRow(id);
    refresh();
}

bool QrBillDialog::usesOptions() const
{
    return m_fromOptions && m_fromOptions->isChecked();
}

void QrBillDialog::updateLinkRow(const QString& id)
{
    QLineEdit* edit = m_edits.value(id);
    QToolButton* button = m_linkButtons.value(id);
    if (!edit || !button)
        return;
    const QSignalBlocker block(edit);
    // Konto und Adresse aus den Optionen (bzw. deren Kopie): gesperrt, ohne Verknüpfen
    const bool locked = QrBillObject::isCreditorField(id) && usesOptions();
    const bool fromOptions = locked && !qrbill::optionsCreditor().isEmpty();
    if (m_links.contains(id) && !fromOptions) {
        const QrBillObject::CellLink l = m_links.value(id);
        const auto* table = m_doc.findAs<TableObject>(l.table);
        const QString value = table && l.row < table->rows() && l.column < table->columns() ? table->displayText(l.row, l.column) : QString();
        edit->setText(table ? tr("%1, Zelle %2: %3").arg(TableCellPicker::tableName(m_doc, *table), l.address(), value)
                            : tr("Tabelle fehlt (Zelle %1)").arg(l.address()));
        edit->setReadOnly(true);
        button->setIcon(icon(QStringLiteral("text-unlink")));
        button->setToolTip(tr("Verknüpfung mit der Tabelle lösen"));
    } else {
        edit->setReadOnly(locked);
        button->setIcon(icon(QStringLiteral("tool-table")));
        button->setToolTip(tr("Aus Tabelle … (Wert einer Tabellenzelle übernehmen; die QR-Rechnung folgt der Tabelle)"));
    }
    button->setEnabled(!locked);
    if (locked)
        button->setToolTip(tr("Konto und Adresse kommen aus den Optionen"));
}

namespace {

// Werte in der Reihenfolge von QrBillObject::creditorFields()
QStringList creditorValues(const qrbill::Creditor& c)
{
    return {c.account, c.address.name, c.address.street, c.address.building, c.address.postalCode, c.address.town, c.address.country};
}

// Zeichen am Feldende: roter Kreis mit Ausrufezeichen bzw. grüner mit Häkchen (gezeichnet, ohne Schrift)
QIcon markIcon(bool ok)
{
    QPixmap pixmap(32, 32);
    pixmap.fill(Qt::transparent);
    QPainter p(&pixmap);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    p.setBrush(theme::color(ok ? theme::Ui::Success : theme::Ui::Error));
    p.drawEllipse(QRectF(2.0, 2.0, 28.0, 28.0));
    p.setPen(QPen(Qt::white, 3.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    if (ok) {
        p.drawPolyline(QPolygonF{QPointF(9.5, 16.5), QPointF(14.0, 21.0), QPointF(22.5, 11.5)});
    } else {
        p.drawLine(QPointF(16.0, 8.5), QPointF(16.0, 17.5));
        p.drawPoint(QPointF(16.0, 23.0));
    }
    p.end();
    return QIcon(pixmap);
}

} // namespace

void QrBillDialog::showCreditor()
{
    const bool on = usesOptions();
    const QStringList options = creditorValues(qrbill::optionsCreditor());
    const bool fromOptions = on && !qrbill::optionsCreditor().isEmpty();
    for (int i = 0; i < QrBillObject::creditorFields().size(); ++i) {
        const QString& id = QrBillObject::creditorFields()[i];
        QLineEdit* edit = m_edits.value(id);
        if (!edit)
            continue;
        {
            const QSignalBlocker block(edit);
            if (fromOptions)
                edit->setText(options[i]);
            else if (on && !m_links.contains(id))
                edit->setText(m_ownCreditor.value(id));
        }
        updateLinkRow(id);
    }
    updateOptionsRow();
}

void QrBillDialog::setFromOptions(bool on)
{
    const QStringList& ids = QrBillObject::creditorFields();
    if (on) {
        // Eigene Angaben merken: Kopie für andere Rechner, zurück beim Ausschalten
        m_ownCreditor.clear();
        for (const QString& id : ids)
            if (!m_links.contains(id))
                m_ownCreditor.insert(id, m_edits.value(id)->text().trimmed());
    } else {
        // Wieder die eigenen Angaben; waren keine eingetragen, bleiben die aus den Optionen als eigene stehen
        bool ownEmpty = true;
        for (const QString& id : ids)
            if (id != QLatin1String("creditorCountry") && (m_links.contains(id) || !m_ownCreditor.value(id).isEmpty()))
                ownEmpty = false;
        for (const QString& id : ids) {
            QLineEdit* edit = m_edits.value(id);
            const QSignalBlocker block(edit);
            if (!ownEmpty && !m_links.contains(id))
                edit->setText(m_ownCreditor.value(id));
        }
    }
    showCreditor();
    refresh();
}

qrbill::Creditor QrBillDialog::typedCreditor() const
{
    // Eigene Felder, wie sie in die Rechnung kämen (Tabellenzellen und Seriendruck aufgelöst)
    QrBillObject sample;
    applyTo(sample);
    sample.setCreditorFromOptions(false);
    sample.resolve([this](NodeId id) { return m_doc.findAs<DrawObject>(id); }, m_pageLanguage);
    return sample.creditor();
}

void QrBillDialog::loadFromOptions()
{
    const qrbill::Creditor options = qrbill::optionsCreditor();
    if (options.isEmpty() || usesOptions())
        return;
    const QStringList values = creditorValues(options);
    for (int i = 0; i < QrBillObject::creditorFields().size(); ++i) {
        const QString& id = QrBillObject::creditorFields()[i];
        QLineEdit* edit = m_edits.value(id);
        const QSignalBlocker block(edit);
        m_links.remove(id);
        edit->setText(values[i]);
        updateLinkRow(id);
    }
    refresh();
}

void QrBillDialog::saveToOptions()
{
    const qrbill::Creditor c = typedCreditor();
    if (usesOptions() || c.isEmpty() || !qrbill::validateCreditor(c).isEmpty())
        return;
    Options::instance().setQrBillCreditor(c);
    // Diese Rechnung folgt ab jetzt den Optionen (gleiche Angaben)
    m_fromOptions->setChecked(true);
    m_optionsNote->setText(tr("In den Optionen gespeichert. Konto und Adresse kommen jetzt aus Extras › Optionen › Global › "
                              "QR-Rechnung; neue QR-Rechnungen und Vorlagen verwenden sie ebenfalls."));
}

void QrBillDialog::updateOptionsRow()
{
    if (!m_optionsNote)
        return;
    const bool on = usesOptions();
    const bool filled = !qrbill::optionsCreditor().isEmpty();
    QString text;
    theme::Ui color = theme::Ui::Hint;
    bool missing = false;
    if (on && filled) {
        text = tr("Konto und Adresse kommen aus Extras › Optionen › Global › QR-Rechnung und folgen jeder Änderung dort. "
                  "Gespeicherte Dokumente enthalten eine Kopie, damit andere Rechner dieselbe Rechnung zeigen.");
    } else if (on && !typedCreditor().isEmpty()) {
        text = tr("Auf diesem Rechner stehen in den Optionen noch keine Angaben: Die QR-Rechnung zeigt die mit dem Dokument "
                  "gespeicherte Kopie.");
        color = theme::Ui::Warning;
    } else if (on) {
        text = tr("Zahlungsempfänger fehlt: Unter Extras › Optionen › Global › QR-Rechnung sind noch keine Angaben eingetragen.");
        color = theme::Ui::Error;
        missing = true;
    } else {
        text = tr("Konto und Adresse gelten nur für diese QR-Rechnung.");
    }
    m_optionsNote->setText(text);
    m_optionsNote->setStyleSheet(color == theme::Ui::Hint ? theme::hintStyle() : QStringLiteral("color: %1;").arg(theme::hex(color)));
    m_optionsFrame->setStyleSheet(QStringLiteral("QFrame#qrbill-options-frame { border: 1px solid %1; border-radius: 4px; }")
                                      .arg(theme::hex(missing ? theme::Ui::Error : theme::Ui::FieldBorder)));
    m_openOptions->setVisible(bool(m_openOptionsFn));
    m_openOptions->setText(filled ? tr("Optionen ändern …") : tr("In den Optionen eintragen …"));
    // Knöpfe; ist einer grau, nennt seine Kurzinfo den Grund
    const QString alreadyOn = tr("Die Angaben kommen schon aus den Optionen («Zahlungsempfänger aus den Optionen» ist an)");
    m_loadOptions->setEnabled(!on && filled);
    m_loadOptions->setToolTip(on        ? alreadyOn
                              : !filled ? tr("In den Optionen stehen noch keine Angaben")
                                        : tr("Konto und Adresse aus den Optionen als eigene Angaben dieser QR-Rechnung einsetzen "
                                             "(spätere Änderungen der Optionen gelten dann nicht)"));
    QString saveTip = alreadyOn;
    bool canSave = false;
    if (!on) {
        const qrbill::Creditor c = typedCreditor();
        if (c.isEmpty() || !qrbill::validateCreditor(c).isEmpty())
            saveTip = tr("Erst gültige Angaben eintragen (Konto, Name, PLZ, Ort und Land)");
        else if (c == qrbill::optionsCreditor())
            saveTip = tr("Die Angaben stehen schon so in den Optionen");
        else {
            canSave = true;
            saveTip = tr("Konto und Adresse dieser QR-Rechnung unter Extras › Optionen › Global › QR-Rechnung speichern; neue "
                         "QR-Rechnungen und Vorlagen verwenden sie dann");
        }
    }
    m_saveOptions->setEnabled(canSave);
    m_saveOptions->setToolTip(saveTip);
}

void QrBillDialog::completeReference()

{
    QLineEdit* edit = m_edits.value(QStringLiteral("reference"));
    if (!edit || m_links.contains(QStringLiteral("reference")))
        return;
    const QString text = edit->text();
    QString done;
    switch (static_cast<qrbill::Reference>(m_referenceType->currentIndex())) {
    case qrbill::Reference::Qr: {
        // Nur Ziffern zählen: «2026-0147» wird «20260147»
        QString digits;
        for (const QChar c : text)
            if (c.isDigit())
                digits += c;
        if (digits.size() == 27 && qrbill::isValidQrReference(digits))
            done = digits;
        else
            done = qrbill::completeQrReference(digits.size() == 27 ? digits.left(26) : digits);
        break;
    }
    case qrbill::Reference::Creditor: {
        QString body;
        for (const QChar c : qrbill::compact(text))
            if (c.isLetterOrNumber() && c.unicode() < 128)
                body += c;
        done = qrbill::completeCreditorReference(body);
        break;
    }
    case qrbill::Reference::None: break;
    }
    if (!done.isEmpty())
        edit->setText(qrbill::referenceDisplay(static_cast<qrbill::Reference>(m_referenceType->currentIndex()), done));
}

void QrBillDialog::applyTo(QrBillObject& object) const
{
    const bool fromOptions = usesOptions();
    object.setCreditorFromOptions(fromOptions);
    for (auto it = m_edits.cbegin(); it != m_edits.cend(); ++it) {
        if (m_links.contains(it.key())) {
            object.setLink(it.key(), m_links.value(it.key()));
            object.setValue(it.key(), m_values.value(it.key()));
        } else {
            object.setLink(it.key(), std::nullopt);
            // Angaben aus den Optionen: die eigenen Felder bleiben (Kopie für andere Rechner)
            const bool own = fromOptions && QrBillObject::isCreditorField(it.key());
            object.setValue(it.key(), own ? m_ownCreditor.value(it.key()) : it.value()->text().trimmed());
        }
    }
    object.setCurrency(m_currency->currentIndex() == 1 ? QStringLiteral("EUR") : QStringLiteral("CHF"));
    object.setReferenceType(static_cast<qrbill::Reference>(m_referenceType->currentIndex()));
    object.setLanguage(m_language->currentIndex() <= 0 ? QString() : qrbill::languages().value(m_language->currentIndex() - 1));
    object.setFontFamily(m_font->currentText());
    object.setSeparator(static_cast<QrBillObject::Separator>(m_separator->currentIndex()));
    object.setWhiteBackground(m_background->isChecked());
}

QImage QrBillDialog::render(const QrBillObject& bill, double pxPerMm)
{
    const QrBillObject::Drawing& d = bill.drawing();
    QImage image(QSize(int(std::ceil(QrBillObject::kWidth * pxPerMm)), int(std::ceil(QrBillObject::kHeight * pxPerMm))), QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white);
    QPainter p(&image);
    p.setRenderHint(QPainter::Antialiasing);
    p.scale(pxPerMm, pxPerMm);
    p.fillPath(d.qr, Qt::black);
    p.fillPath(d.ink, Qt::black);
    p.fillPath(d.alert, QColor(0xC0, 0x39, 0x2B));
    p.fillPath(d.sample, QrBillObject::sampleColor().toQColor());
    for (const TextPiece& piece : d.texts)
        p.fillPath(piece.path, piece.color ? piece.color->toQColor() : QColor(Qt::black));
    return image;
}

void QrBillDialog::refresh()
{
    QrBillObject sample;
    applyTo(sample);
    sample.resolve([this](NodeId id) { return m_doc.findAs<DrawObject>(id); }, m_pageLanguage);
    m_previewImage = render(sample, kPreviewScale);
    m_preview->setPixmap(QPixmap::fromImage(m_previewImage));

    const QList<qrbill::Problem> problems = sample.problems();
    m_problemTexts.clear();
    QStringList bad;
    for (const qrbill::Problem& p : problems) {
        m_problemTexts << p.message;
        bad << p.field;
    }
    // Prüfung je Feld: roter Rahmen und Zeichen am Feldende mit den Gründen; verknüpfte und aus den Optionen
    // stammende Felder blau
    const bool fromOptions = usesOptions() && !qrbill::optionsCreditor().isEmpty();
    const QString iban = qrbill::compact(sample.creditor().account);
    for (auto it = m_edits.cbegin(); it != m_edits.cend(); ++it) {
        const QString& id = it.key();
        QStringList messages;
        for (const qrbill::Problem& p : problems)
            if (p.field == id)
                messages << p.message;
        const bool locked = QrBillObject::isCreditorField(id) && usesOptions();
        const bool linked = m_links.contains(id) && !(locked && fromOptions);
        QStringList css;
        if (linked || locked)
            css << QStringLiteral("color: %1").arg(theme::hex(theme::Ui::Blue));
        if (!messages.isEmpty())
            css << QStringLiteral("border: 1px solid %1").arg(theme::hex(theme::Ui::Error));
        it.value()->setStyleSheet(css.isEmpty() ? QString() : QStringLiteral("QLineEdit { %1; }").arg(css.join(QStringLiteral("; "))));
        QString tip = messages.join(QLatin1Char('\n'));
        if (tip.isEmpty() && locked)
            tip = fromOptions ? tr("Aus Extras › Optionen › Global › QR-Rechnung") : tr("Mit dem Dokument gespeicherte Kopie");
        if (!linked)
            it.value()->setToolTip(tip);
        QAction* mark = m_marks.value(id);
        if (!mark)
            continue;
        if (!messages.isEmpty()) {
            mark->setIcon(markIcon(false));
            mark->setToolTip(messages.join(QLatin1Char('\n')));
            mark->setVisible(true);
        } else if (id == QLatin1String("account") && qrbill::isValidIban(iban)) {
            mark->setIcon(markIcon(true));
            mark->setToolTip(qrbill::isQrIban(iban) ? tr("QR-IBAN gültig (nur mit QR-Referenz)") : tr("IBAN gültig"));
            mark->setVisible(true);
        } else {
            mark->setVisible(false);
        }
    }
    if (problems.isEmpty()) {
        const qr::Matrix& m = sample.matrix();
        m_status->setText(tr("Die QR-Rechnung ist gültig (Swiss QR Code Version %1, %2 × %2 Module, Fehlerkorrektur M).").arg(m.version).arg(m.size));
        m_status->setStyleSheet(QStringLiteral("color: %1").arg(theme::hex(theme::Ui::Success)));
    } else {
        QString html = QStringLiteral("<b>%1</b><ul style=\"margin-left:-20px\">").arg(tr("Noch nicht gültig:").toHtmlEscaped());
        for (const QString& text : std::as_const(m_problemTexts))
            html += QStringLiteral("<li>%1</li>").arg(text.toHtmlEscaped());
        m_status->setText(html + QStringLiteral("</ul>"));
        m_status->setStyleSheet(QStringLiteral("color: %1").arg(theme::hex(theme::Ui::Error)));
    }
    updateOptionsRow();
}

} // namespace vek
