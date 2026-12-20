// «Einfach» › Etiketten (ROKA 20.12.2026): Einstieg nach Zweck, die Liste «Was steht drauf?» rechts neben dem Etikett, die Bögen
// im Seitenstreifen, Platzhalter {Spalte} im Etikett. Die Tabelle steckt als JSON in doc/label/table (LabelFill.h); alle
// Änderungen gehen über Options::apply und sind damit einzelne Rückgängig-Schritte. Das Erkennen von Spalten steht in LabelFill.cpp.
#include "MainWindow.h"

#include "Canvas.h"
#include "Document.h"
#include "Editor.h"
#include "LabelFill.h"
#include "LabelPurposes.h"
#include "Labels.h"
#include "Options.h"
#include "Output.h"
#include "Page.h"
#include "Perspective.h"
#include "SimpleLabelPanel.h"
#include "SimpleLabels.h"
#include "SimpleTopBar.h"
#include "SpreadsheetImport.h"
#include "TextObject.h"
#include "TextTool.h"
#include "Transaction.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDialogButtonBox>
#include <QDockWidget>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QSpinBox>
#include <QSplitter>
#include <QStatusBar>
#include <QTableWidget>
#include <QTimer>
#include <QVBoxLayout>

namespace vek {

namespace {

void collectTexts(const Node* node, QList<NodeId>& out)
{
    for (int i = 0; i < node->childCount(); ++i) {
        const Node* child = node->child(i);
        if (node_cast<TextObject>(child))
            out << child->id();
        collectTexts(child, out);
    }
}

QString plainOf(const QList<TextParagraph>& paras)
{
    QStringList lines;
    for (const TextParagraph& p : paras) {
        QString line;
        for (const TextRun& r : p.runs)
            line += r.text;
        lines << line;
    }
    return lines.join(QLatin1Char('\n'));
}

// {name} in allen Läufen des Texts durch {neu} ersetzen (Schrift der Läufe bleibt)
bool renameInParagraphs(QList<TextParagraph>& paras, const QString& from, const QString& to)
{
    bool any = false;
    const QRegularExpression re(QStringLiteral("\\{\\s*%1\\s*\\}").arg(QRegularExpression::escape(from)));
    for (TextParagraph& p : paras)
        for (TextRun& r : p.runs)
            if (r.text.contains(re)) {
                r.text.replace(re, QStringLiteral("{%1}").arg(to));
                any = true;
            }
    return any;
}

// Alle {Namen} in den Läufen
QStringList placeholdersIn(const QList<TextParagraph>& paras)
{
    QStringList out;
    for (const TextParagraph& p : paras)
        for (const TextRun& r : p.runs)
            for (const QString& n : TextObject::mergeFieldNames(r.text))
                if (!out.contains(n))
                    out << n;
    return out;
}

// Zahlen von bis mit Vorsatz und Stellen: «INV-001» … «INV-120»
QString nt(const char* text) { return QCoreApplication::translate("vek::MainWindow", text); }

class NumbersDialog : public QDialog {
public:
    explicit NumbersDialog(QWidget* parent) : QDialog(parent)
    {
        setObjectName(QStringLiteral("labelNumbersDialog"));
        setWindowTitle(nt("Nummern erzeugen"));
        auto* form = new QFormLayout(this);
        m_prefix = new QLineEdit(QStringLiteral("INV-"), this);
        m_prefix->setObjectName(QStringLiteral("labelNumbersPrefix"));
        m_from = new QSpinBox(this);
        m_from->setObjectName(QStringLiteral("labelNumbersFrom"));
        m_from->setRange(0, 999999);
        m_from->setValue(1);
        m_to = new QSpinBox(this);
        m_to->setObjectName(QStringLiteral("labelNumbersTo"));
        m_to->setRange(0, 999999);
        m_to->setValue(24);
        m_digits = new QSpinBox(this);
        m_digits->setObjectName(QStringLiteral("labelNumbersDigits"));
        m_digits->setRange(1, 8);
        m_digits->setValue(3);
        form->addRow(nt("Vorsatz:"), m_prefix);
        form->addRow(nt("Von:"), m_from);
        form->addRow(nt("Bis:"), m_to);
        form->addRow(nt("Stellen:"), m_digits);
        auto* box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
        form->addRow(box);
        connect(box, &QDialogButtonBox::accepted, this, &QDialog::accept);
        connect(box, &QDialogButtonBox::rejected, this, &QDialog::reject);
    }
    QString prefix() const { return m_prefix->text(); }
    int from() const { return m_from->value(); }
    int to() const { return m_to->value(); }
    int digits() const { return m_digits->value(); }

private:
    QLineEdit* m_prefix;
    QSpinBox* m_from;
    QSpinBox* m_to;
    QSpinBox* m_digits;
};

} // namespace

QList<NodeId> MainWindow::labelTextObjects()
{
    QList<NodeId> ids;
    collectTexts(&m_editor.currentPage(), ids);
    return ids;
}

SimpleLabelPanel* MainWindow::labelPanel() const
{
    return m_labelPanel;
}

SimpleLabelSheets* MainWindow::labelSheets() const
{
    return m_labelSheets;
}

SimpleLabelBand* MainWindow::labelBand() const
{
    return m_labelBand;
}

QDockWidget* MainWindow::labelDock() const
{
    return m_labelDock;
}

// --- Dokument anlegen und Bogen wechseln ---------------------------------------------------------------------------------

void MainWindow::newLabelDocument()
{
    SimpleLabelDialog dialog(SimpleLabelDialog::Mode::Create, LabelChoice(), this);
    if (dialog.exec() != QDialog::Accepted || !dialog.hasStock())
        return;
    const LabelChoice choice = dialog.choice();
    // Absender: «Meine Adresse» einmal erfragen, wenn nichts hinterlegt ist
    QStringList address = labelMyAddress();
    if (choice.purpose == LabelPurpose::Sender && address.isEmpty()) {
        LabelMyAddressDialog ask(this);
        if (ask.exec() == QDialog::Accepted) {
            ask.remember();
            address = ask.lines();
        }
    }
    rememberLabelStock(choice.stock);
    createDocument(choice.stock.label, 1, false, false, QJsonObject::fromVariantMap(labelChoiceOptions(choice)));
    buildLabelDesign(m_editor, choice.purpose, choice.stock, address);
    m_editor.document().setClean(); // das gestaltete Etikett ist der Anfang, nicht eine Änderung
    m_labelRecord = 0;
    updateLabelMode();
    updateLabelTable();
    // Adressen: gleich die Liste holen oder «Später»
    if (choice.purpose == LabelPurpose::Addresses) {
        QMessageBox ask(QMessageBox::Question, tr("Adressen"), tr("Möchten Sie jetzt eine Liste mit Adressen holen?"), QMessageBox::NoButton, this);
        ask.setObjectName(QStringLiteral("simpleLabelImportOffer"));
        QPushButton* now = ask.addButton(tr("Importieren …"), QMessageBox::AcceptRole);
        ask.addButton(tr("Später"), QMessageBox::RejectRole);
        ask.exec();
        if (ask.clickedButton() == now)
            importLabelFile();
    }
}

void MainWindow::editLabelSheet()
{
    if (m_documentless || Options::instance().integer(QStringLiteral("doc/label/labels")) != 1)
        return;
    SimpleLabelDialog dialog(SimpleLabelDialog::Mode::Edit, labelChoiceFromOptions(), this);
    if (dialog.exec() != QDialog::Accepted || !dialog.hasStock())
        return;
    const LabelChoice choice = dialog.choice();
    rememberLabelStock(choice.stock);
    const std::size_t mark = m_editor.document().undoMark();
    Options::instance().apply(labelStockChangeOptions(choice.stock), tr("Etikettenbogen"));
    // Jede Seite ist ein Etikett: bei einem anderen Bogen auf dessen Grösse bringen
    if (choice.stock.label != m_editor.currentPage().size())
        m_editor.setPageSize(choice.stock.label, true);
    m_editor.document().mergeUndo(mark, tr("Etikettenbogen"));
    if (m_simpleTopBar)
        m_simpleTopBar->refresh();
    updateLabelTable();
}

// --- Tabelle schreiben -----------------------------------------------------------------------------------------------------

labelfill::Table MainWindow::labelTable(labelfill::Settings* settings) const
{
    return labelfill::tableFromOptions(settings);
}

void MainWindow::storeLabelTable(const labelfill::Table& table, const labelfill::Settings& settings, const QString& label)
{
    Options::instance().apply({{QStringLiteral("doc/label/table"), table.isEmpty() ? QString() : labelfill::toJson(table, settings)}}, label);
}

void MainWindow::addLabelRow()
{
    labelfill::Settings st;
    labelfill::Table t = labelTable(&st);
    if (t.isEmpty())
        return;
    const int row = t.addRow();
    storeLabelTable(t, st, tr("Zeile hinzufügen"));
    m_labelRecord = row;
    updateLabelTable();
    if (m_labelPanel && m_labelPanel->table()->rowCount() > row) {
        m_labelPanel->table()->setCurrentCell(row, 0);
        m_labelPanel->table()->editItem(m_labelPanel->table()->item(row, 0));
    }
}

void MainWindow::deleteLabelRows(const QList<int>& rows)
{
    labelfill::Settings st;
    labelfill::Table t = labelTable(&st);
    if (t.isEmpty() || rows.isEmpty())
        return;
    t.removeRows(rows);
    // Die Liste behält immer eine Zeile zum Weiterschreiben
    if (t.rowCount() == 0)
        t.addRow();
    storeLabelTable(t, st, tr("Zeilen löschen"));
    m_labelRecord = std::clamp(m_labelRecord, 0, std::max(0, t.rowCount() - 1));
    updateLabelTable();
}

void MainWindow::setLabelCell(int row, int column, const QString& text)
{
    labelfill::Settings st;
    labelfill::Table t = labelTable(&st);
    if (t.isEmpty() || row < 0 || column < 0 || column >= t.columnCount())
        return;
    t.setCell(row, column, text);
    // Schreibt man in die letzte Zeile, kommt darunter eine neue leere (wie in einer Tabellenkalkulation)
    if (row == t.rowCount() - 1 && !text.trimmed().isEmpty())
        t.addRow();
    storeLabelTable(t, st, tr("Liste bearbeiten"));
    updateLabelTable();
}

void MainWindow::setLabelCount(int row, int count)
{
    labelfill::Settings st;
    labelfill::Table t = labelTable(&st);
    if (t.isEmpty() || row < 0 || row >= t.rowCount())
        return;
    t.setCount(row, count);
    storeLabelTable(t, st, tr("Anzahl ändern"));
    updateLabelTable();
}

void MainWindow::pasteLabelCells(int row, int column, const QList<QStringList>& cells)
{
    labelfill::Settings st;
    labelfill::Table t = labelTable(&st);
    if (t.isEmpty() || cells.isEmpty())
        return;
    // Aus Excel kopierte Zellen oder eine Liste von Zeilen: ab der Zelle, nötigenfalls neue Zeilen; leere Schlussszeile bleibt
    int r = row;
    for (const QStringList& line : cells) {
        while (r >= t.rowCount())
            t.addRow();
        for (int k = 0; k < line.size() && column + k < t.columnCount(); ++k)
            t.setCell(r, column + k, line[k].trimmed());
        ++r;
    }
    if (!t.rowIsEmpty(t.rowCount() - 1))
        t.addRow();
    storeLabelTable(t, st, tr("Einfügen"));
    updateLabelTable();
}

void MainWindow::setLabelSingleCount(int count)
{
    // Ohne Liste: 0 = ganzer Bogen (fill 1), sonst n-mal (fill 2)
    QVariantMap map{{QStringLiteral("doc/label/fill"), count == 0 ? 1 : 2}};
    if (count > 0)
        map.insert(QStringLiteral("doc/label/repeat"), count);
    Options::instance().apply(map, tr("Anzahl ändern"));
    updateLabelTable();
}

void MainWindow::createLabelList()
{
    if (!labelfill::tableFromOptions().isEmpty())
        return;
    QStringList columns = labelPurposeInfo(labelPurposeFromKey(Options::instance().text(QStringLiteral("doc/label/purpose")))).columns;
    if (columns.isEmpty())
        columns = {tr("Text")};
    labelfill::Table t = labelfill::Table::withColumns(columns);
    t.addRow();
    Options::instance().apply({{QStringLiteral("doc/label/table"), labelfill::toJson(t, labelfill::Settings())},
                               {QStringLiteral("doc/label/fill"), 0}},
                              tr("Liste anlegen"));
    m_labelRecord = 0;
    updateLabelTable();
}

// --- Spalten -----------------------------------------------------------------------------------------------------------------

QString MainWindow::addLabelColumn(const QString& name)
{
    labelfill::Settings st;
    labelfill::Table t = labelTable(&st);
    if (t.isEmpty())
        return {};
    const QString actual = t.addColumn(name.isEmpty() ? tr("Neue Spalte") : name);
    storeLabelTable(t, st, tr("Spalte hinzufügen"));
    updateLabelTable();
    return actual;
}

QString MainWindow::renameLabelColumn(int column, const QString& name)
{
    labelfill::Settings st;
    labelfill::Table t = labelTable(&st);
    if (t.isEmpty() || column < 0 || column >= t.columnCount())
        return {};
    const QString old = t.columns().value(column);
    const std::size_t mark = m_editor.document().undoMark();
    const QString renamed = t.renameColumn(column, name);
    storeLabelTable(t, st, tr("Spalte umbenennen"));
    // Die Platzhalter im Etikett ziehen mit
    if (!renamed.isEmpty() && renamed != old) {
        Transaction tx(m_editor.document(), tr("Spalte umbenennen"));
        bool any = false;
        for (NodeId id : labelTextObjects()) {
            const auto* text = m_editor.document().findAs<TextObject>(id);
            if (!text)
                continue;
            QList<TextParagraph> paras = text->paragraphs();
            if (renameInParagraphs(paras, old, renamed)) {
                tx.modify<TextObject>(id, [&](TextObject& o) { o.setParagraphs(paras); });
                any = true;
            }
        }
        if (any)
            tx.commit();
    }
    m_editor.document().mergeUndo(mark, tr("Spalte umbenennen"));
    updateLabelTable();
    return renamed;
}

void MainWindow::removeLabelColumn(int column)
{
    labelfill::Settings st;
    labelfill::Table t = labelTable(&st);
    if (t.isEmpty() || column < 0 || column >= t.columnCount() || t.columnCount() < 2)
        return;
    t.removeColumn(column);
    storeLabelTable(t, st, tr("Spalte löschen"));
    updateLabelTable(); // verwaiste Platzhalter meldet die Liste
}

QStringList MainWindow::labelOrphans()
{
    const labelfill::Table t = labelfill::tableFromOptions();
    if (t.isEmpty())
        return {};
    const QStringList names = t.columns();
    QStringList orphans;
    for (NodeId id : labelTextObjects())
        if (const auto* text = m_editor.document().findAs<TextObject>(id))
            for (const QString& n : placeholdersIn(text->paragraphs()))
                if (!names.contains(n, Qt::CaseSensitive) && !orphans.contains(n))
                    orphans << n;
    return orphans;
}

bool MainWindow::createLabelNumbers(const QString& prefix, int from, int to, int digits)
{
    if (to < from || to - from > 20000)
        return false;
    labelfill::Settings st;
    labelfill::Table t = labelTable(&st);
    if (t.isEmpty()) {
        t = labelfill::Table::withColumns({tr("Nummer")});
    }
    t.makeHeader();
    // Zeilen mit einer leeren ersten Zelle gelten als frei: die Nummern ersetzen die Liste
    labelfill::Table made = labelfill::Table::withColumns(t.columns());
    for (int n = from; n <= to; ++n) {
        QStringList row;
        row << prefix + QStringLiteral("%1").arg(n, digits, 10, QLatin1Char('0'));
        made.addRow(-1, row);
    }
    made.source = t.source;
    storeLabelTable(made, st, tr("Nummern erzeugen"));
    m_labelRecord = 0;
    updateLabelTable();
    return true;
}

void MainWindow::askLabelNumbers()
{
    NumbersDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted)
        createLabelNumbers(dialog.prefix(), dialog.from(), dialog.to(), dialog.digits());
}

// --- Felder im Etikett -----------------------------------------------------------------------------------------------------

void MainWindow::insertLabelField(const QString& column)
{
    if (m_documentless || column.isEmpty())
        return;
    const QString field = QStringLiteral("{%1}").arg(column);
    // Beim Schreiben: an der Schreibmarke
    if (m_canvas->textTool().editing() && m_canvas->currentTool() == &m_canvas->textTool()) {
        m_canvas->textTool().typeText(field);
        return;
    }
    // Sonst als neue Zeile ins Etikett: unter den vorhandenen Texten, in ihrer Schrift
    const QSizeF page = m_editor.currentPage().size();
    CharFormat format(QApplication::font().family(), std::clamp(page.height() * 0.2 / 0.3528 / 1.3 * 0.9, 7.0, 12.0));
    double bottom = 2.0, left = 3.0, width = std::max(10.0, page.width() - 6.0);
    TextParagraph::Align align = TextParagraph::Align::Left;
    for (NodeId id : labelTextObjects()) {
        const auto* text = m_editor.document().findAs<TextObject>(id);
        if (!text || text->plainText().trimmed().isEmpty())
            continue;
        const QRectF box = text->path().boundingRect();
        if (box.bottom() >= bottom) {
            bottom = box.bottom();
            left = box.left();
            width = std::max(10.0, box.width());
            if (!text->paragraphs().isEmpty() && !text->paragraphs().first().runs.isEmpty()) {
                format = text->paragraphs().first().runs.first().format;
                align = text->paragraphs().first().align;
            }
        }
    }
    auto text = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(width, std::max(5.0, page.height() - bottom - 1.0)));
    TextParagraph p;
    p.align = align;
    p.runs = {TextRun{field, format}};
    text->setParagraphs({p});
    text->setTransform(QTransform::fromTranslate(left, std::min(bottom + 0.5, std::max(0.0, page.height() - 6.0))));
    const NodeId id = m_editor.addObject(std::move(text), tr("Feld einfügen"));
    if (id != InvalidNodeId)
        m_editor.setSelection({id});
    updateLabelTable();
}

void MainWindow::setLabelDataView(bool data)
{
    if (m_labelDataView == data)
        return;
    m_labelDataView = data;
    updateLabelTable();
}

// --- Importieren -------------------------------------------------------------------------------------------------------------

void MainWindow::importLabelFile()
{
    if (m_documentless || Options::instance().integer(QStringLiteral("doc/label/labels")) != 1)
        return;
    QString filter;
    for (const QString& s : sheet::suffixes())
        filter += QStringLiteral("*.") + s + QLatin1Char(' ');
    const QString path = QFileDialog::getOpenFileName(this, tr("Liste importieren"), QString(), tr("Tabellen (%1);;Alle Dateien (*)").arg(filter.trimmed()));
    if (path.isEmpty())
        return;
    loadLabelTable(path);
}

bool MainWindow::loadLabelTable(const QString& path, const QString& sheetName)
{
    QString name = sheetName;
    const QStringList sheets = sheet::sheetNames(path);
    if (name.isEmpty() && sheets.size() > 1) {
        bool ok = false;
        name = QInputDialog::getItem(this, tr("Tabellenblatt wählen"), tr("Blatt mit der Liste:"), sheets, 0, false, &ok);
        if (!ok)
            return false;
    }
    const sheet::Data data = sheet::read(path, name);
    if (!data.error.isEmpty() || data.rows.isEmpty()) {
        QMessageBox::warning(this, tr("Importieren"), data.error.isEmpty() ? tr("In der Tabelle stehen keine Daten.") : data.error);
        return false;
    }
    labelfill::Table table = labelfill::tableFromSheet(data, QFileInfo(path).fileName());
    // Schon Zeilen in der Liste: ersetzen oder anhängen?
    bool replace = true;
    const labelfill::Table old = labelfill::tableFromOptions();
    bool hasRows = false;
    for (int r = 0; r < old.rowCount(); ++r)
        hasRows = hasRows || !old.rowIsEmpty(r);
    if (hasRows) {
        QMessageBox ask(QMessageBox::Question, tr("Importieren"), tr("Die Liste enthält schon Zeilen. Sollen sie ersetzt werden?"),
                        QMessageBox::NoButton, this);
        ask.setObjectName(QStringLiteral("simpleLabelImportAsk"));
        QPushButton* replaceButton = ask.addButton(tr("Ersetzen"), QMessageBox::AcceptRole);
        QPushButton* append = ask.addButton(tr("Anhängen"), QMessageBox::ActionRole);
        ask.addButton(tr("Abbrechen"), QMessageBox::RejectRole);
        ask.exec();
        if (ask.clickedButton() == append)
            replace = false;
        else if (ask.clickedButton() != replaceButton)
            return false;
    }
    return importLabelTable(table, replace);
}

bool MainWindow::importLabelTable(const labelfill::Table& tableIn, bool replace)
{
    labelfill::Table table = tableIn;
    if (table.isEmpty() || table.rowCount() < 1) {
        QMessageBox::warning(this, tr("Importieren"), tr("In der Tabelle stehen keine Zeilen."));
        return false;
    }
    if (m_documentless || Options::instance().integer(QStringLiteral("doc/label/labels")) != 1)
        return false;
    labelfill::Settings settings;
    const labelfill::Table old = labelfill::tableFromOptions(&settings);
    const std::size_t mark = m_editor.document().undoMark();
    if (!replace && !old.isEmpty()) {
        // Anhängen: Spalten nach dem Namen zuordnen, unbekannte Spalten kommen dazu
        labelfill::Table merged = old;
        QStringList incoming = table.columns();
        QList<int> target;
        for (const QString& name : std::as_const(incoming)) {
            int at = -1;
            const QStringList have = merged.columns();
            for (int c = 0; c < have.size(); ++c)
                if (have[c].compare(name, Qt::CaseInsensitive) == 0)
                    at = c;
            if (at < 0) {
                merged.addColumn(name);
                at = merged.columnCount() - 1;
            }
            target << at;
        }
        // Eine leere Schlusszeile der alten Liste entfällt
        while (merged.rowCount() > 0 && merged.rowIsEmpty(merged.rowCount() - 1))
            merged.removeRows({merged.rowCount() - 1});
        for (int r = 0; r < table.rowCount(); ++r) {
            const int row = merged.addRow();
            for (int c = 0; c < target.size(); ++c)
                merged.setCell(row, target[c], table.cell(r, c));
        }
        merged.addRow();
        table = merged;
    } else {
        table.makeHeader();
        table.source = tableIn.source;
    }
    const QStringList names = table.columns();
    const QStringList roles = labelfill::columnRoles(table);
    QList<NodeId> ids = labelTextObjects();
    // 1. Platzhalter im Etikett, die es in der neuen Liste nicht gibt: nach der Rolle («Name» für {Nachname}), dann der
    //    Reihe nach auf die Spalten, die sonst nirgends vorkommen
    QStringList present;
    for (NodeId id : ids)
        if (const auto* t = m_editor.document().findAs<TextObject>(id))
            for (const QString& n : placeholdersIn(t->paragraphs()))
                if (!present.contains(n))
                    present << n;
    QHash<QString, QString> rename;
    if (!present.isEmpty()) {
        QStringList orphans;
        QSet<QString> used;
        for (const QString& n : std::as_const(present))
            if (names.contains(n))
                used.insert(n);
            else
                orphans << n;
        for (const QString& n : std::as_const(orphans)) {
            const QString role = labelfill::columnRole(n);
            for (int c = 0; c < names.size() && !role.isEmpty(); ++c)
                if (roles[c] == role && !used.contains(names[c])) {
                    rename.insert(n, names[c]);
                    used.insert(names[c]);
                    break;
                }
        }
        for (const QString& n : std::as_const(orphans)) {
            if (rename.contains(n))
                continue;
            for (int c = 0; c < names.size(); ++c)
                if (!used.contains(names[c])) {
                    rename.insert(n, names[c]);
                    used.insert(names[c]);
                    break;
                }
        }
    }
    // Texte anfassen: Umbenennen, sonst Beispiel erkennen bzw. Adressblock
    {
        Transaction tx(m_editor.document(), tr("Liste importieren"));
        bool changed = false;
        if (!present.isEmpty()) {
            for (NodeId id : ids) {
                const auto* t = m_editor.document().findAs<TextObject>(id);
                if (!t)
                    continue;
                QList<TextParagraph> paras = t->paragraphs();
                bool any = false;
                // gleichzeitig umbenennen (über Zwischennamen), sonst überschreibt ein Name den anderen
                int k = 0;
                QHash<QString, QString> temp;
                for (auto it = rename.cbegin(); it != rename.cend(); ++it)
                    temp.insert(it.key(), QStringLiteral("\u0001%1\u0001").arg(k++));
                for (auto it = rename.cbegin(); it != rename.cend(); ++it)
                    any = renameInParagraphs(paras, it.key(), temp.value(it.key())) || any;
                for (auto it = rename.cbegin(); it != rename.cend(); ++it)
                    renameInParagraphs(paras, temp.value(it.key()), it.value());
                if (any) {
                    tx.modify<TextObject>(id, [&](TextObject& o) { o.setParagraphs(paras); });
                    changed = true;
                }
            }
        } else {
            bool empty = true;
            for (NodeId id : ids)
                if (const auto* t = m_editor.document().findAs<TextObject>(id))
                    empty = empty && t->plainText().trimmed().isEmpty();
            if (empty) {
                // Etikett leer: ein Block aus den erkannten Spalten
                const QSizeF page = m_editor.currentPage().size();
                const double pt = std::clamp(page.height() / 5.0 * 2.835 * 0.55, 6.0, 16.0);
                auto text = std::make_unique<TextObject>(TextObject::Kind::Paragraph,
                                                         QSizeF(std::max(10.0, page.width() - 6), std::max(8.0, page.height() - 6)));
                text->setParagraphs(labelfill::addressLayout(table, CharFormat(QApplication::font().family(), pt)));
                text->setTransform(QTransform::fromTranslate(3, 3));
                tx.commit();
                const NodeId added = m_editor.addObject(std::move(text), tr("Adresse"));
                Q_UNUSED(added);
                ids = labelTextObjects();
                changed = false;
            } else {
                // Beispieladresse auf dem Etikett: Zeile der Liste mit den meisten Treffern, Stücke werden zu Platzhaltern
                QString sample;
                QList<std::pair<NodeId, int>> offsets;
                for (NodeId id : ids) {
                    const auto* t = m_editor.document().findAs<TextObject>(id);
                    if (!t)
                        continue;
                    const QString plain = plainOf(t->paragraphs());
                    if (plain.trimmed().isEmpty())
                        continue;
                    if (!sample.isEmpty())
                        sample += QLatin1Char('\n');
                    offsets.append({id, int(sample.size())});
                    sample += plain;
                }
                const labelfill::Mapping mapping = labelfill::detect(sample, table);
                for (int k = 0; k < offsets.size(); ++k) {
                    const NodeId id = offsets[k].first;
                    const int begin = offsets[k].second;
                    const auto* t = m_editor.document().findAs<TextObject>(id);
                    const int end = begin + int(plainOf(t->paragraphs()).size());
                    labelfill::Mapping part;
                    for (labelfill::Piece p : mapping.pieces)
                        if (p.pos >= begin && p.pos + p.length <= end) {
                            p.pos -= begin;
                            part.pieces.append(p);
                        }
                    bool any = false;
                    for (const labelfill::Piece& p : part.pieces)
                        any = any || p.column >= 0;
                    if (!any)
                        continue;
                    tx.modify<TextObject>(id, [&](TextObject& o) { labelfill::applyMapping(o, part, table); });
                    changed = true;
                }
            }
        }
        if (changed)
            tx.commit();
    }
    // Tabelle und Voreinstellungen: jede Zeile ein Etikett
    if (replace || old.isEmpty())
        table.counts.clear();
    else
        table.counts = old.counts;
    if (!replace && !old.isEmpty())
        table.header = true;
    if (!table.rowIsEmpty(table.rowCount() - 1) || table.rowCount() == 0)
        table.addRow(); // leere Schlusszeile zum Weiterschreiben
    Options::instance().apply({{QStringLiteral("doc/label/table"), labelfill::toJson(table, settings)}, {QStringLiteral("doc/label/fill"), 0}},
                              tr("Liste importieren"));
    m_editor.document().mergeUndo(mark, tr("Liste importieren"));
    m_labelRecord = 0;
    updateLabelMode();
    updateLabelTable();
    showLabelBand();
    return true;
}

// --- Hinweisband -------------------------------------------------------------------------------------------------------------

void MainWindow::showLabelBand()
{
    if (!m_labelBand || m_labelBandDone.contains(&m_editor.document()) || !m_labelDock || !m_labelDock->isVisible())
        return;
    m_labelBandBar->show();
}

// --- Benutzte Plätze --------------------------------------------------------------------------------------------------------

void MainWindow::toggleLabelSlot(int slot)
{
    // «Beginnen bei» aus älteren Dokumenten zählt als benutzt: Plätze vor dem Startplatz
    const Options& o = Options::instance();
    QSet<int> used = labelUsedSlots(o);
    for (int i = 0; i < std::max(1, o.integer(QStringLiteral("doc/label/start"))) - 1; ++i)
        used.insert(i);
    if (used.contains(slot))
        used.remove(slot);
    else
        used.insert(slot);
    // «Beginnen bei» aus älteren Dokumenten steckt jetzt in der Menge der benutzten Plätze
    Options::instance().apply({{QStringLiteral("doc/label/used"), labelUsedSlotsText(used)}, {QStringLiteral("doc/label/start"), 1}},
                              tr("Benutzte Plätze"));
    updateLabelTable();
}

void MainWindow::printLabelSheets(bool proof)
{
    if (!proof) {
        printDocument();
        return;
    }
    // Probedruck: auf Normalpapier, mit den Rändern aller Etiketten
    const bool before = Options::instance().flag(QStringLiteral("doc/label/marks"));
    Options::instance().set(QStringLiteral("doc/label/marks"), true);
    printDocument();
    Options::instance().set(QStringLiteral("doc/label/marks"), before);
}

// --- Anzeige -----------------------------------------------------------------------------------------------------------------

void MainWindow::updateLabelMode()
{
    if (!m_labelDock)
        return;
    const bool simple = m_perspectives && m_perspectives->current() == Perspective::Simple;
    const bool labels = !m_documentless && !m_startOverlay && Options::instance().integer(QStringLiteral("doc/label/labels")) == 1;
    const bool show = simple && labels;
    const bool pagesToo = show && m_editor.document().pageCount() > 1; // ältere Dokumente mit mehreren Etiketten
    if (m_labelDock->isVisible() != show) {
        if (!show) {
            m_labelDock->hide();
        } else {
            addDockWidget(Qt::RightDockWidgetArea, m_labelDock, Qt::Horizontal);
            m_labelDock->setVisible(true);
            // Liste und Bögen nehmen etwa 40 % des Fensters, bei breitem Fenster etwas mehr
            const int width = std::clamp(int(this->width() * 0.4), 480, 620);
            resizeDocks({m_labelDock}, {width}, Qt::Horizontal);
            // Die Seite neu einpassen, wenn das Andockfenster Platz genommen hat
            QTimer::singleShot(150, this, [this] {
                if (m_labelDock && m_labelDock->isVisible() && !m_documentless)
                    m_canvas->fitPage();
            });
        }
    }
    // Der Seitenstreifen zeigt in einem Etikettendokument die Bögen (rechts): die Seiten bleiben nur bei mehreren
    if (m_simplePageDock) {
        if (show && !pagesToo && m_simplePageDock->isVisible()) {
            m_simplePageDock->hide();
            m_labelHidPageStrip = true;
        } else if ((!show || pagesToo) && m_labelHidPageStrip) {
            m_labelHidPageStrip = false;
            if (simple && !m_documentless && !m_startOverlay)
                m_simplePageDock->show();
        }
    }
    if (!show && m_labelBandBar)
        m_labelBandBar->hide();
}

void MainWindow::scheduleLabelRefresh()
{
    if (m_labelTimer)
        m_labelTimer->start();
}

QList<int> MainWindow::longLabelRows()
{
    labelfill::Settings settings;
    const labelfill::Table table = labelfill::tableFromOptions(&settings);
    QList<int> out;
    if (table.isEmpty())
        return out;
    const QSizeF page = m_editor.currentPage().size();
    for (int r : table.activeRows(settings.skipEmpty))
        for (NodeId id : labelTextObjects())
            if (const auto* t = m_editor.document().findAs<TextObject>(id))
                if (!labelfill::textFits(*t, table.record(r), page, settings.shrink)) {
                    out << r;
                    break;
                }
    return out;
}

void MainWindow::updateLabelTable()
{
    labelfill::Settings settings;
    const labelfill::Table table = labelfill::tableFromOptions(&settings);
    const bool labels = !m_documentless && Options::instance().integer(QStringLiteral("doc/label/labels")) == 1;
    const bool list = labels && !table.isEmpty();
    // Platzhalter hinterlegt (nur Bildschirm) oder die Werte der gewählten Zeile
    TextObject::setHighlightFields(list && !m_labelDataView);
    if (list && m_labelDataView) {
        m_labelRecord = std::clamp(m_labelRecord, 0, std::max(0, table.rowCount() - 1));
        TextObject::setDefaultMergeRecord(table.rowCount() > 0 ? table.record(m_labelRecord) : TextObject::MergeRecord());
        TextObject::setDefaultShrink({settings.shrink, m_editor.currentPage().size()});
        m_labelPreviewSet = true;
    } else {
        if (m_labelPreviewSet) {
            TextObject::setDefaultMergeRecord({});
            TextObject::setDefaultShrink({});
        }
        m_labelPreviewSet = false;
    }
    if (m_simpleTopBar) {
        m_simpleTopBar->refresh();
        m_simpleTopBar->setLabelColumns(list ? table.columns() : QStringList(), m_labelDataView);
    }
    if (labels && m_labelSheets)
        m_labelSheets->refresh(false);
    if (labels && m_labelPanel) {
        SimpleLabelPanel::State state;
        state.hasList = list;
        state.table = table;
        if (list)
            state.tooLong = longLabelRows();
        state.orphans = list ? labelOrphans() : QStringList();
        state.currentRow = m_labelRecord;
        const Options& o = Options::instance();
        const int fill = o.integer(QStringLiteral("doc/label/fill"));
        state.singleCount = fill == 1 ? 0 : fill == 2 ? std::max(1, o.integer(QStringLiteral("doc/label/repeat"))) : 1;
        state.inventory = o.text(QStringLiteral("doc/label/purpose")) == QLatin1String("inventory");
        // Zeile unten: wie viele Etiketten auf wie vielen Bögen
        if (list) {
            const output::Imposition imp = [&] {
                QList<int> pages;
                for (int i = 0; i < m_editor.document().pageCount(); ++i)
                    pages << i;
                return output::impose(*m_canvas, pages);
            }();
            int placed = 0;
            for (const output::Sheet& s : imp.sheets)
                placed += int(s.pages.size());
            state.summary = tr("%n Etikett(en) auf %1 Bogen", nullptr, placed).arg(int(imp.sheets.size()));
        }
        m_labelPanel->setState(state);
    }
    m_canvas->update();
}

} // namespace vek
