// «Einfach» › Etiketten (ROKA 20.12.2026): Einstieg nach Zweck, die Liste «Was steht drauf?» rechts neben dem Etikett, die Bögen
// im Seitenstreifen, Platzhalter {Spalte} im Etikett. Die Tabelle steckt als JSON in doc/label/table (LabelFill.h); alle
// Änderungen gehen über Options::apply und sind damit einzelne Rückgängig-Schritte. Das Erkennen von Spalten steht in LabelFill.cpp.
#include "MainWindow.h"

#include "Canvas.h"
#include "Document.h"
#include "Editor.h"
#include "LabelFill.h"
#include "LabelPurposes.h"
#include "LabelImportDialog.h"
#include "LabelModel.h"
#include "LabelStrip.h"
#include "LabelUi.h"
#include "Labels.h"
#include "Icons.h"
#include "Options.h"
#include "Output.h"
#include "Page.h"
#include "Perspective.h"
#include "SimpleLabelPanel.h"
#include "SimpleSidebar.h"
#include "SimpleLabels.h"
#include "SimpleTopBar.h"
#include "SpreadsheetImport.h"
#include "TextObject.h"
#include "TextTool.h"
#include "Transaction.h"

#include <QAbstractItemDelegate>
#include <QAbstractItemView>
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
#include <QMenu>
#include <QRegularExpression>
#include <QScrollArea>
#include <QSpinBox>
#include <QStackedWidget>
#include <QStyle>
#include <QStatusBar>
#include <QTableWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <QScopeGuard>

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

// {name} {name} (nur Leerzeichen dazwischen) zu einem {name} zusammenziehen: aus {PLZ} {Ort} wurde zweimal «PLZ Ort»
bool collapseRepeated(QList<TextParagraph>& paras, const QString& name)
{
    bool any = false;
    const QString one = QStringLiteral("\\{\\s*%1\\s*\\}").arg(QRegularExpression::escape(name));
    const QRegularExpression re(QStringLiteral("(%1)[ \\t\\x{00A0}]+%1").arg(one));
    for (TextParagraph& p : paras)
        for (TextRun& r : p.runs) {
            const QString before = r.text;
            r.text.replace(re, QStringLiteral("\\1"));
            any = any || r.text != before;
        }
    return any;
}

// {name} vom Etikett nehmen, samt einem Leerzeichen daneben; ein Absatz, der dadurch leer wird, entfällt
bool removeFromParagraphs(QList<TextParagraph>& paras, const QString& name)
{
    bool any = false;
    const QRegularExpression re(QStringLiteral("\\{\\s*%1\\s*\\}[ \\t]?").arg(QRegularExpression::escape(name)));
    for (int i = int(paras.size()) - 1; i >= 0; --i) {
        TextParagraph& p = paras[i];
        bool hit = false;
        for (TextRun& r : p.runs)
            if (r.text.contains(re)) {
                r.text.remove(re);
                hit = true;
            }
        if (!hit)
            continue;
        any = true;
        // Rest am Zeilenende: «{Name} {Vorname}» ohne den zweiten Namen endet auf ein Leerzeichen
        for (int k = int(p.runs.size()) - 1; k >= 0; --k) {
            QString& t = p.runs[k].text;
            while (t.endsWith(QLatin1Char(' ')))
                t.chop(1);
            if (!t.isEmpty())
                break;
        }
        QString all;
        for (const TextRun& r : std::as_const(p.runs))
            all += r.text;
        if (all.trimmed().isEmpty() && paras.size() > 1)
            paras.removeAt(i);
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

// Eine offene Zelle der Liste (Andockfenster, Register in «Einfach») übernehmen, bevor ein Kurzbefehl die Liste neu
// aufbaut: Strg+Enter beim Tippen in der letzten Zelle verlor sonst ihren Wert (ROKA 24.12.2026, aus Short 95-4)
void commitOpenCell()
{
    QWidget* editor = QApplication::focusWidget();
    for (QWidget* w = editor; w; w = w->parentWidget())
        if (auto* view = qobject_cast<QAbstractItemView*>(w)) {
            if (editor != view && view->viewport()->isAncestorOf(editor)) // ein Zellen-Editor liegt im Anzeigebereich
                if (QAbstractItemDelegate* delegate = view->itemDelegateForIndex(view->currentIndex())) {
                    emit delegate->commitData(editor);
                    emit delegate->closeEditor(editor, QAbstractItemDelegate::NoHint);
                }
            return;
        }
}

class NumbersDialog : public QDialog {
public:
    explicit NumbersDialog(QWidget* parent) : QDialog(parent)
    {
        setObjectName(QStringLiteral("labelNumbersDialog"));
        setWindowTitle(nt(QT_TRANSLATE_NOOP("vek::MainWindow", "Nummern erzeugen")));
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
        form->addRow(nt(QT_TRANSLATE_NOOP("vek::MainWindow", "Vorsatz:")), m_prefix);
        form->addRow(nt(QT_TRANSLATE_NOOP("vek::MainWindow", "Von:")), m_from);
        form->addRow(nt(QT_TRANSLATE_NOOP("vek::MainWindow", "Bis:")), m_to);
        form->addRow(nt(QT_TRANSLATE_NOOP("vek::MainWindow", "Stellen:")), m_digits);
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
    {
        // Das Etikett entsteht als Gestaltung, nicht als Abweichung des ersten Etiketts («Nur dieses» ist hier schon die Vorgabe)
        const labelmodel::Suppress quiet;
        buildLabelDesign(m_editor, choice.purpose, choice.stock, address);
    }
    m_editor.document().setClean(); // das gestaltete Etikett ist der Anfang, nicht eine Änderung
    m_labelRecord = 0;
    updateLabelMode();
    updateLabelTable();
    // Adressen: gleich die Liste holen oder «Später»
    if (choice.purpose == LabelPurpose::Addresses) {
        QMessageBox ask(QMessageBox::Question, tr("Adressen"), tr("Möchten Sie jetzt eine Liste mit Adressen holen?"), QMessageBox::NoButton, this);
        ask.setObjectName(QStringLiteral("simpleLabelImportOffer"));
        ask.setInformativeText(tr("Sie können die Liste jederzeit mit «Importieren …» im Andockfenster Etiketten oder unter Extras › Etiketten › Liste importieren … holen."));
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
    // Etikett für Etikett: die Seite im Editor folgt der Liste (gebundener Text), alles in einem Undo-Schritt
    if (!table.isEmpty() && labelmodel::storeTable(m_editor.document(), table, settings, label))
        return;
    Options::instance().apply({{QStringLiteral("doc/label/table"), table.isEmpty() ? QString() : labelfill::toJson(table, settings)}}, label);
}

void MainWindow::addLabelRow()
{
    labelfill::Settings st;
    labelfill::Table t = labelTable(&st);
    if (t.isEmpty())
        return;
    const int row = t.addRow();
    {
        // ein neues Etikett aus der Liste gehört zur Gestaltung des jetzigen
        const labelmodel::State model = labelmodel::read(m_editor.document());
        if (model.valid)
            t.setDesign(row, labelmodel::designIndex(model, model.cur));
    }
    t.setDeviation(row, QJsonObject{{QStringLiteral("keep"), true}}); // ein Etikett, das man angelegt hat, wird auch leer gedruckt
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
    // Aus Excel kopierte Zellen oder eine Liste von Zeilen: ab der Zelle, nötigenfalls neue Zeilen; leere Schlussszeile bleibt.
    // Zeilen, die vorher leer waren, werden wie mit «+ Etikett» angelegt: die übrigen Spalten (zum Beispiel das Jahr der
    // Ordnerrücken) und die Gestaltung kommen von der Zeile darüber; bei einer importierten Liste nur die gebundenen
    // Textspalten, sonst stünde die Adresse doppelt da
    QStringList base;
    int baseDesign = 0;
    if (row > 0 && row - 1 < t.rowCount() && !t.rowIsEmpty(row - 1)) {
        base = t.row(row - 1);
        baseDesign = t.design(row - 1);
        if (!t.source.isEmpty()) {
            const QStringList cols = t.columns();
            for (int c = 0; c < base.size() && c < cols.size(); ++c)
                if (!t.bind.contains(cols[c]))
                    base[c].clear();
        }
    }
    int r = row;
    for (const QStringList& line : cells) {
        while (r >= t.rowCount())
            t.addRow();
        const bool fresh = t.rowIsEmpty(r);
        for (int k = 0; k < line.size() && column + k < t.columnCount(); ++k)
            t.setCell(r, column + k, line[k].trimmed());
        if (fresh && !base.isEmpty()) {
            for (int c = 0; c < base.size() && c < t.columnCount(); ++c)
                if ((c < column || c >= column + line.size()) && t.cell(r, c).isEmpty())
                    t.setCell(r, c, base[c]);
            t.setDesign(r, baseDesign);
        }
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
    m_labelDataForced = true;
    if (labelAvailable()) {
        // Etikett für Etikett: die Ansicht wird je Dokument gemerkt
        labelmodel::setNamesView(m_editor.document(), !data);
        m_labelDataView = data;
        updateLabelTable();
        return;
    }
    if (m_labelDataView == data) {
        updateLabelTable();
        return;
    }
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
    // Spaltenüberschriften und Feldnamen prüfen lassen (statt still zu raten)
    LabelImportDialog check(data, QFileInfo(path).fileName(), name, this);
    if (check.exec() != QDialog::Accepted)
        return false;
    labelfill::Table table = check.table();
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
    // 1. Platzhalter im Etikett, die es in der neuen Liste nicht gibt: nach der Rolle («Name» für {Nachname}; «PLZ Ort» für {PLZ} und {Ort}),
    //    sonst, wenn auch die Rolle unbekannt ist, der Reihe nach auf die Spalten, die sonst nirgends vorkommen. Platzhalter mit bekannter
    //    Rolle ohne passende Spalte ({Vorname} bei einer Liste ohne Vornamen) kommen vom Etikett weg.
    QStringList present;
    for (NodeId id : ids)
        if (const auto* t = m_editor.document().findAs<TextObject>(id))
            for (const QString& n : placeholdersIn(t->paragraphs()))
                if (!present.contains(n))
                    present << n;
    QHash<QString, QString> rename;
    QStringList dropFields;
    QSet<QString> shared; // Spalten, die mehrere Platzhalter aufnehmen ({PLZ} und {Ort} → «PLZ Ort»)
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
            const QString role = labelfill::columnRole(n);
            if (role.isEmpty()) {
                for (int c = 0; c < names.size(); ++c)
                    if (!used.contains(names[c])) {
                        rename.insert(n, names[c]);
                        used.insert(names[c]);
                        break;
                    }
                if (!rename.contains(n))
                    dropFields << n;
                continue;
            }
            for (int c = 0; c < names.size(); ++c)
                if (labelfill::columnRoleSet(names[c]).contains(role) && labelfill::columnRoleSet(names[c]).size() > 1) {
                    rename.insert(n, names[c]);
                    shared.insert(names[c]);
                    break;
                }
            if (!rename.contains(n))
                dropFields << n;
        }
    }
    // Unveränderte Vorlage (Adressen): der Text ist noch so, wie ihn der Zweck angelegt hat oder wie ihn ein früherer Import baute
    bool rebuild = false;
    TextParagraph rebuildBase;
    if (ids.size() == 1 && Options::instance().text(QStringLiteral("doc/label/purpose")) == QLatin1String("addresses")) {
        if (const auto* t = m_editor.document().findAs<TextObject>(ids.first()); t && !t->paragraphs().isEmpty()) {
            const QString plain = plainOf(t->paragraphs());
            const TextParagraph base = t->paragraphs().first();
            const LabelPurposeInfo& info = labelPurposeInfo(LabelPurpose::Addresses);
            const labelfill::Table stock = labelfill::Table::withColumns(info.columns);
            rebuild = plain == plainOf(labelfill::addressLayout(stock, CharFormat()))
                      || (old.columnCount() > 0 && (plain == plainOf(labelfill::addressLayout(old, CharFormat())) || plain == plainOf(labelfill::listLayout(old, base))));
            if (rebuild)
                rebuildBase = base;
        }
    }
    // Texte anfassen: Umbenennen, sonst Beispiel erkennen bzw. Adressblock
    {
        Transaction tx(m_editor.document(), tr("Liste importieren"));
        bool changed = false;
        if (rebuild) {
            // Adressblock aus den Spalten der Liste: eine Zeile je Spalte
            const QList<TextParagraph> paras = labelfill::listLayout(table, rebuildBase);
            tx.modify<TextObject>(ids.first(), [&](TextObject& o) { o.setParagraphs(paras); });
            changed = true;
        } else if (!present.isEmpty()) {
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
                for (const QString& column : std::as_const(shared))
                    any = collapseRepeated(paras, column) || any;
                for (const QString& n : std::as_const(dropFields))
                    any = removeFromParagraphs(paras, n) || any;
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
    QVariantMap importMap{{QStringLiteral("doc/label/table"), labelfill::toJson(table, settings)}, {QStringLiteral("doc/label/fill"), 0}};
    if (replace || old.isEmpty()) {
        // Neue Liste: die jetzige Seite ist die Gestaltung, alle Etiketten beginnen ohne eigene Werte
        importMap.insert(QStringLiteral("doc/label/design"), QString());
        importMap.insert(QStringLiteral("doc/label/designs"), QString());
        importMap.insert(QStringLiteral("doc/label/cur"), 0);
        importMap.insert(QStringLiteral("doc/label/v"), 0);
    }
    Options::instance().apply(importMap, tr("Liste importieren"));
    m_editor.document().mergeUndo(mark, tr("Liste importieren"));
    m_labelRecord = 0;
    updateLabelMode();
    updateLabelTable();
    showLabelBand();
    // Hinweis: was der Import vom Etikett genommen hat und welche Spalten dort fehlen
    if (!rebuild) {
        QStringList notes;
        if (!dropFields.isEmpty()) {
            QStringList shown;
            for (const QString& n : std::as_const(dropFields))
                shown << QStringLiteral("{%1}").arg(n);
            notes << tr("Vom Etikett entfernt: %1 (nicht in der Liste).").arg(shown.join(QStringLiteral(", ")));
        }
        QStringList absent;
        for (const QString& n : names)
            if (!labelfill::isCountColumn(n) && !labelFieldUsed(n))
                absent << QStringLiteral("«%1»").arg(n);
        if (!absent.isEmpty() && !present.isEmpty())
            notes << tr("Nicht auf dem Etikett: %1. Mit «Feld einfügen» ergänzen.").arg(absent.join(QStringLiteral(", ")));
        if (!notes.isEmpty()) {
            m_labelNote = notes.join(QLatin1Char(' '));
            m_labelNoteUndo = false;
            m_labelNoteMark = m_editor.document().undoMark();
            updateLabelTable();
        }
    }
    return true;
}

// --- Etikettenleiste ---------------------------------------------------------------------------------------------------------

bool MainWindow::labelAvailable() const
{
    return !m_documentless && !m_startOverlay && labelmodel::available(m_editor.document());
}

void MainWindow::goLabel(int row)
{
    Document& doc = m_editor.document();
    const labelmodel::State st = labelmodel::read(doc);
    if (!st.valid)
        return;
    row = std::clamp(row, 0, labelmodel::labelCount(st) - 1);
    if (row == st.cur)
        return;
    m_labelNote.clear();
    // Wechsel und die nächste Änderung bilden einen Rückgängig-Schritt; mehrere Wechsel hintereinander ebenso, ein einzelner Wechsel
    // bleibt der eigene Schritt «Etikett wechseln» (mergeLabelUndo schliesst ab)
    m_labelInGo = true;
    if (!m_labelGoOpen || doc.undoMark() != m_labelGoLast) {
        m_labelGoMark = doc.undoMark();
        m_labelGoOpen = true;
    }
    labelmodel::clearKept(); // der Hinweis «behalten ihre eigene …» endet mit dem Wechsel
    labelmodel::go(doc, row);
    if (doc.undoMark() > m_labelGoMark + 1 && doc.mergeUndo(m_labelGoMark, tr("Etikett wechseln")))
        m_labelGoMark = doc.undoMark() - 1; // die zusammengefassten Schritte zählen im Verlauf als einer
    m_labelGoLast = doc.undoMark();
    m_labelInGo = false;
    m_labelRecord = row;
    updateLabelTable();
}

void MainWindow::applyLabelValues(const QHash<QString, QString>& values)
{
    labelfill::Settings st;
    const labelfill::Table t = labelTable(&st);
    if (t.isEmpty() || t.rowCount() < 1)
        return;
    const int row = std::clamp(m_labelRecord, 0, t.rowCount() - 1);
    const QStringList cols = t.columns();
    for (auto it = values.cbegin(); it != values.cend(); ++it) {
        const qsizetype c = cols.indexOf(it.key());
        if (c >= 0)
            setLabelCell(row, int(c), it.value());
    }
}

void MainWindow::labelFieldsChanged(const QStringList& typed, const QStringList& removed)
{
    if (m_documentless || Options::instance().integer(QStringLiteral("doc/label/labels")) != 1)
        return;
    labelfill::Settings st;
    labelfill::Table table = labelTable(&st);
    auto hasColumn = [](const labelfill::Table& t, const QString& name) {
        for (const QString& c : t.columns())
            if (c.compare(name, Qt::CaseInsensitive) == 0)
                return true;
        return false;
    };
    // Neue Platzhalter: eine leere Spalte, wenn die Liste leer ist oder von Hand getippt wurde; bei einer importierten Liste nicht
    QStringList created, missing, dropped;
    for (const QString& name : typed) {
        table = labelTable(&st);
        if (hasColumn(table, name))
            continue;
        if (!table.isEmpty() && !table.source.isEmpty()) {
            missing << name;
            continue;
        }
        if (table.isEmpty() && !ensureLabelList(nullptr))
            continue;
        const QString actual = addLabelColumn(name);
        if (!actual.isEmpty()) {
            created << actual;
            m_labelAutoColumns.insert(actual);
        }
    }
    // Eine selbst angelegte Spalte, die leer ist und die kein Platzhalter mehr braucht (Vertippt), geht wieder
    for (const QString& name : QStringList(m_labelAutoColumns.begin(), m_labelAutoColumns.end())) {
        table = labelTable(&st);
        const int c = int(table.columns().indexOf(name));
        if (c < 0) {
            m_labelAutoColumns.remove(name);
            continue;
        }
        bool empty = true;
        for (int r = 0; r < table.rowCount() && empty; ++r)
            empty = table.cell(r, c).isEmpty();
        if (!empty) {
            m_labelAutoColumns.remove(name); // jetzt mit Daten: nie mehr von selbst
            continue;
        }
        if (table.columnCount() < 2 || table.bind.contains(name) || created.contains(name) || labelFieldUsed(name) || !table.source.isEmpty())
            continue;
        removeLabelColumn(c);
        m_labelAutoColumns.remove(name);
        dropped << name;
    }
    QStringList notes;
    if (!created.isEmpty())
        notes << tr("Neue Spalte «%1» in der Liste: tragen Sie dort die Werte ein.").arg(created.join(QStringLiteral("», «")));
    if (!missing.isEmpty())
        notes << tr("Die importierte Liste hat keine Spalte «%1». Vorhandene Spalten: %2").arg(missing.join(QStringLiteral("», «")), labelTable().columns().join(QStringLiteral(", ")));
    if (!dropped.isEmpty())
        notes << tr("Leere Spalte «%1» wieder entfernt.").arg(dropped.join(QStringLiteral("», «")));
    if (notes.isEmpty() && !removed.isEmpty()) {
        const labelmodel::State model = labelmodel::read(m_editor.document());
        const bool all = !model.valid || model.scope == 0;
        QStringList names;
        for (const QString& n : removed)
            names << QStringLiteral("{%1}").arg(n);
        notes << (all ? tr("Feld %1 vom Etikett entfernt (für alle). Die Daten in der Liste bleiben.")
                      : tr("Feld %1 vom Etikett entfernt (nur dieses). Die Daten in der Liste bleiben.")).arg(names.join(QStringLiteral(", ")));
    }
    m_labelNote = notes.join(QLatin1Char(' '));
    m_labelNoteUndo = !created.isEmpty();
    m_labelNoteMark = m_editor.document().undoMark();
    updateLabelTable();
}

bool MainWindow::labelFieldUsed(const QString& name)
{
    const QString curly = QLatin1Char('{') + name + QLatin1Char('}');
    const QString guillemets = QChar(0x00AB) + name + QChar(0x00BB);
    auto has = [&](const QString& s) { return s.contains(curly, Qt::CaseInsensitive) || s.contains(guillemets, Qt::CaseInsensitive); };
    const Options& o = Options::instance();
    if (has(o.text(QStringLiteral("doc/label/design"))) || has(o.text(QStringLiteral("doc/label/designs"))) || has(o.text(QStringLiteral("doc/label/table"))))
        return true;
    for (NodeId id : labelTextObjects())
        if (const auto* t = m_editor.document().findAs<TextObject>(id))
            if (has(t->plainText()))
                return true;
    return false;
}

void MainWindow::undoLabelNote()
{
    Document& doc = m_editor.document();
    if (m_labelNoteMark == doc.undoMark() && doc.canUndo())
        doc.undo();
    m_labelNote.clear();
    m_labelNoteUndo = false;
    updateLabelTable();
}

void MainWindow::removeLabelColumnAsk(int column)
{
    const labelfill::Table t = labelTable();
    if (t.isEmpty() || column < 0 || column >= t.columnCount())
        return;
    bool data = false;
    for (int r = 0; r < t.rowCount() && !data; ++r)
        data = !t.cell(r, column).isEmpty();
    const QString name = t.columns().value(column);
    if (data
        && QMessageBox::question(this, tr("Spalte löschen"), tr("Die Spalte «%1» enthält Daten. Sie gehen mit der Spalte verloren (Rückgängig bringt sie zurück). Löschen?").arg(name))
               != QMessageBox::Yes)
        return;
    m_labelAutoColumns.remove(name);
    removeLabelColumn(column);
}

void MainWindow::mergeLabelUndo()
{
    if (!m_labelGoOpen || m_labelInGo)
        return;
    Document& doc = m_editor.document();
    const std::size_t pushed = doc.undoMark();
    if (pushed == m_labelGoLast && !doc.canRedo())
        return; // nichts Neues (Ansicht, Schalter)
    m_labelGoOpen = false;
    if (pushed > m_labelGoLast && !doc.canRedo())
        doc.mergeUndo(m_labelGoMark, doc.undoText());
}

bool MainWindow::ensureLabelList(std::size_t* mark)
{
    Document& doc = m_editor.document();
    if (labelmodel::available(doc))
        return true;
    if (mark)
        *mark = doc.undoMark();
    // die Anzahl des ersten Etiketts (ganzer Bogen oder n-mal) bleibt ihm
    const int oldFill = Options::instance().integer(QStringLiteral("doc/label/fill"));
    const int oldRepeat = Options::instance().integer(QStringLiteral("doc/label/repeat"));
    createLabelList();
    labelfill::Settings st;
    labelfill::Table t = labelTable(&st);
    if (t.isEmpty())
        return false;
    if (oldFill == 1)
        t.setCount(0, 0);
    else if (oldFill == 2 && oldRepeat > 1)
        t.setCount(0, oldRepeat);
    t.setDeviation(0, QJsonObject{{QStringLiteral("keep"), true}});
    storeLabelTable(t, st, tr("Liste anlegen"));
    return labelmodel::available(doc);
}

void MainWindow::goDesign(int index)
{
    const labelmodel::State st = labelmodel::read(m_editor.document());
    if (!st.valid)
        return;
    // zum ersten Etikett dieser Gestaltung (das jetzige, wenn es schon dazu gehört)
    if (labelmodel::designIndex(st, st.cur) == index)
        return;
    for (int r = 0, n = labelmodel::labelCount(st); r < n; ++r)
        if (labelmodel::designIndex(st, r) == index) {
            goLabel(r);
            return;
        }
}

void MainWindow::newDesign(bool copy)
{
    if (m_documentless || m_startOverlay || Options::instance().integer(QStringLiteral("doc/label/labels")) != 1
        || m_editor.document().pageCount() != 1)
        return;
    if (m_canvas->textTool().editing())
        m_canvas->textTool().finishEditing();
    Document& doc = m_editor.document();
    std::size_t mark = doc.undoMark();
    const bool created = !labelmodel::available(doc);
    if (created && !ensureLabelList(&mark))
        return;
    const int row = labelmodel::newDesign(doc, copy);
    if (row < 0)
        return;
    if (created)
        doc.mergeUndo(mark, tr("Neue Gestaltung"));
    labelmodel::clearKept();
    m_labelRecord = row;
    updateLabelTable();
}

void MainWindow::renameDesign()
{
    Document& doc = m_editor.document();
    const labelmodel::State st = labelmodel::read(doc);
    if (!st.valid)
        return;
    const int index = labelmodel::designIndex(st, st.cur);
    bool ok = false;
    const QString name = QInputDialog::getText(this, tr("Gestaltung umbenennen"), tr("Name der Gestaltung:"), QLineEdit::Normal,
                                               labelmodel::designName(st, index), &ok)
                             .trimmed();
    if (ok && !name.isEmpty())
        renameDesignTo(index, name);
}

void MainWindow::renameDesignTo(int index, const QString& name)
{
    if (labelmodel::renameDesign(m_editor.document(), index, name))
        updateLabelTable();
}

void MainWindow::deleteDesign(int index)
{
    if (labelmodel::deleteDesign(m_editor.document(), index))
        updateLabelTable();
}

// Liegt der Fokus in einem Element des Etiketten-Bereichs (Liste, Gestalten, Bogen, Hinweisband)?
bool MainWindow::labelAreaHasFocus() const
{
    QWidget* focus = QApplication::focusWidget();
    if (!focus)
        return false;
    for (const QWidget* area : {static_cast<const QWidget*>(m_labelPanel), static_cast<const QWidget*>(m_labelStrip),
                                static_cast<const QWidget*>(m_labelSheets), static_cast<const QWidget*>(m_labelBandBar),
                                static_cast<const QWidget*>(m_labelDesignSection)})
        if (area && (area == focus || area->isAncestorOf(focus)))
            return true;
    return false;
}

// Nach Strg+Enter bleibt der Fokus in der Liste: nächste Zeile, gleiche Spalte, zum Weitertippen. Sonst fiele er mit der neu
// aufgebauten Liste auf einen Knopf, und weitere Buchstaben lösten Werkzeugkürzel aus (ROKA 25.12.2026).
void MainWindow::focusLabelList(int column)
{
    if (!m_labelPanel || !labelmodel::read(m_editor.document()).valid)
        return;
    QTableWidget* table = m_labelPanel->table();
    const int row = labelmodel::read(m_editor.document()).cur;
    if (!table->isVisible() || row < 0 || row >= table->rowCount() || table->columnCount() < 1)
        return;
    const int col = std::clamp(column, 0, table->columnCount() - 1);
    table->setCurrentCell(row, col);
    table->setFocus();
    if (QTableWidgetItem* item = table->item(row, col))
        if (item->flags() & Qt::ItemIsEditable)
            table->editItem(item);
}

void MainWindow::newLabel()
{
    commitOpenCell();
    const bool keepFocusInList = labelAreaHasFocus();
    const int focusColumn = m_labelPanel ? std::max(0, m_labelPanel->table()->currentColumn()) : 0;
    const auto focusList = qScopeGuard([&] {
        if (keepFocusInList)
            focusLabelList(focusColumn);
    });
    if (m_documentless || m_startOverlay || Options::instance().integer(QStringLiteral("doc/label/labels")) != 1
        || m_editor.document().pageCount() != 1)
        return;
    if (m_canvas->textTool().editing())
        m_canvas->textTool().finishEditing(); // der Text, an dem man schreibt, gehört noch zum jetzigen Etikett
    Document& doc = m_editor.document();
    if (!labelmodel::available(doc)) {
        // Noch keine Liste (Absender): sie entsteht mit dem zweiten Etikett, das erste bleibt ein gedrucktes Etikett
        std::size_t mark = 0;
        if (!ensureLabelList(&mark))
            return;
        const int row = labelmodel::newLabel(doc);
        doc.mergeUndo(mark, tr("Neues Etikett"));
        m_labelRecord = row;
        updateLabelTable();
        return;
    }
    const int row = labelmodel::newLabel(doc);
    if (row < 0)
        return;
    m_labelRecord = row;
    // Den ersten Text markieren: gleich überschreiben
    const QList<NodeId> texts = labelTextObjects();
    if (!texts.isEmpty())
        m_editor.setSelection({texts.first()});
    updateLabelTable();
}

void MainWindow::setLabelScope(int scope)
{
    if (!labelAvailable())
        return;
    labelmodel::setScope(m_editor.document(), scope);
    updateLabelTable();
}

void MainWindow::alsoChangeThere()
{
    if (!labelAvailable())
        return;
    if (labelmodel::alsoThere(m_editor.document()))
        updateLabelTable();
}

void MainWindow::resetLabelObjects(const QList<NodeId>& ids)
{
    if (!labelAvailable() || ids.isEmpty())
        return;
    QStringList list;
    for (const NodeId id : ids)
        list << QString::number(id);
    if (labelmodel::resetObjects(m_editor.document(), list))
        updateLabelTable();
}

QAction* MainWindow::addLabelObjectAction(QMenu& menu)
{
    if (!labelAvailable())
        return nullptr;
    const labelmodel::State st = labelmodel::read(m_editor.document());
    QList<NodeId> ids;
    for (const DrawObject* o : m_editor.selectedObjects())
        if (labelmodel::objectDeviates(st, st.cur, QString::number(o->id())))
            ids << o->id();
    if (ids.isEmpty())
        return nullptr;
    menu.addSeparator();
    QAction* a = menu.addAction(tr("Wie bei allen"), this, [this, ids] { resetLabelObjects(ids); });
    a->setObjectName(QStringLiteral("labelMenuResetObject"));
    a->setStatusTip(tr("Die eigenen Werte dieses Objekts auf diesem Etikett entfernen: es sieht wieder aus wie bei den anderen"));
    return a;
}

void MainWindow::resetLabel()
{
    if (!labelAvailable())
        return;
    if (labelmodel::resetLabel(m_editor.document()))
        updateLabelTable();
}

// --- Hinweisband -------------------------------------------------------------------------------------------------------------

void MainWindow::showLabelBand()
{
    // in «Fortgeschritten» mit dem Andockfenster, in «Einfach» mit dem Register «Etiketten» (auch wenn es gerade zu ist)
    const bool simple = m_perspectives && m_perspectives->current() == Perspective::Simple;
    if (!m_labelBand || m_labelBandDone.contains(&m_editor.document()) || !m_labelDock || (!simple && !m_labelDock->isVisible()))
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

// Mindestbreite der Spalte mit den Abschnitten: nach dem Inhalt (nichts abgeschnitten), mindestens so breit, dass die Liste drei Spalten
// zeigt und die Eigenschaftszeilen nicht gedrängt stehen (das Andockfenster fiel sonst nach dem Wechsel der Perspektive schmal aus)
static int labelColumnMinimum(QScrollArea* scroll)
{
    return std::max(376, scroll->widget()->minimumSizeHint().width() + scroll->style()->pixelMetric(QStyle::PM_ScrollBarExtent, nullptr, scroll) + 2);
}

// Die Abschnitte nach dem Arbeitsablauf setzen: 1 Bogen, 2 Liste (mit der Blätterzeile in ihrer Werkzeugzeile), 3 Gestalten, 4 Drucken,
// untereinander im Rollbereich. Der Rollbereich steht in «Fortgeschritten» im Andockfenster, in «Einfach» im Register «Etiketten» der
// Seitenleiste (ROKA 23.12.2026).
void MainWindow::placeLabelSections(bool simple)
{
    if (!m_labelPanel || !m_labelSheets || !m_labelScroll || !m_labelScroll->widget() || !m_labelDock || !m_labelDock->widget())
        return;
    auto* host = qobject_cast<QVBoxLayout*>(m_labelScroll->widget()->layout());
    if (!host)
        return;
    while (QLayoutItem* item = host->takeAt(0))
        delete item; // die Widgets bleiben
    host->addWidget(m_labelSheets->sheetPart());
    host->addWidget(m_labelPanel, 3);
    host->addWidget(m_labelDesignSection);
    host->addWidget(m_labelSheets, 2);
    m_labelSheets->setMinimumWidth(0);
    m_labelDesignHeader->setCollapsible(!simple);
    if (m_labelStrip)
        m_labelStrip->setVisible(simple || m_labelDesignHeader->isOpen()); // in «Einfach» immer offen
    QWidget* target = simple && m_labelRegisterHost ? m_labelRegisterHost : m_labelDock->widget();
    if (m_labelScroll->parentWidget() != target && target->layout())
        target->layout()->addWidget(m_labelScroll);
    m_labelScroll->show();
    m_labelSheets->sheetPart()->show();
    m_labelPanel->show();
    m_labelSheets->show();
    if (m_labelStrip && m_labelStrip->navigationWidget())
        m_labelPanel->setNavigation(m_labelStrip->navigationWidget());
}

void MainWindow::applyLabelDockMode(bool simple)
{
    if (!m_labelDock || m_labelDockMode == (simple ? 0 : 1))
        return;
    m_labelDockMode = simple ? 0 : 1;
    m_labelDockPlaced = false;
    if (simple) {
        // «Einfach»: fest rechts, ohne Titelleiste; die obere Leiste trägt Bogen, Platzhalter und Felder
        if (m_labelDock->isFloating())
            m_labelDock->setFloating(false);
        m_labelDock->setFeatures(QDockWidget::NoDockWidgetFeatures);
        m_labelDock->setAllowedAreas(Qt::RightDockWidgetArea);
        m_labelDock->setTitleBarWidget(new QWidget(m_labelDock));
        if (m_labelPanel)
            m_labelPanel->setDockMode(false);
        if (m_labelSheets)
            m_labelSheets->setDockMode(false);
        placeLabelSections(true);
        m_labelDock->toggleViewAction()->setVisible(false);
        m_labelDock->hide(); // die Etiketten stehen im Register «Etiketten» der Seitenleiste
    } else {
        // «Fortgeschritten»: ein normales Andockfenster mit Etikettenkarte oben; Liste über den Bögen, damit es schmal bleibt
        m_labelDock->setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
        m_labelDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
        m_labelDock->setTitleBarWidget(nullptr);
        if (m_labelPanel)
            m_labelPanel->setDockMode(true);
        if (m_labelSheets)
            m_labelSheets->setDockMode(true);
        placeLabelSections(false);
        m_labelDock->toggleViewAction()->setVisible(true);
        m_labelDock->toggleViewAction()->setIcon(icon(QStringLiteral("docker")));
        if (m_dockerMenu && !m_dockerMenu->actions().contains(m_labelDock->toggleViewAction()))
            m_dockerMenu->addAction(m_labelDock->toggleViewAction());
        // Mindestbreite nach dem Inhalt: Knöpfe und Texte werden nie abgeschnitten
        if (auto* scroll = m_labelScroll; scroll && scroll->widget())
            scroll->setMinimumWidth(labelColumnMinimum(scroll));
    }
}

void MainWindow::updateLabelMode()
{
    if (!m_labelDock)
        return;
    const bool simple = m_perspectives && m_perspectives->current() == Perspective::Simple;
    applyLabelDockMode(simple);
    const bool labels = !m_documentless && !m_startOverlay && Options::instance().integer(QStringLiteral("doc/label/labels")) == 1;
    // In «Fortgeschritten» öffnet es sich mit dem Etikettendokument von selbst, ausser der Benutzer hat es dafür geschlossen
    const bool closedByUser = !simple && m_labelDockClosed.contains(&m_editor.document());
    const bool show = labels && !closedByUser && !simple; // das Andockfenster gibt es nur in «Fortgeschritten»
    const bool simpleShow = simple && labels;
    // «Einfach»: das Register «Etiketten» zeigt die Abschnitte oder den leeren Zustand; ein Etikettendokument öffnet es einmal von selbst
    if (m_labelRegister) {
        m_labelRegister->setCurrentIndex(labels ? 1 : 0);
        if (simple && labels && !m_labelRegisterOpened && m_simpleSidebar) {
            m_labelRegisterOpened = true;
            m_simpleSidebar->setCurrent(QStringLiteral("etiketten"));
        }
    }
    const bool pagesToo = simpleShow && m_editor.document().pageCount() > 1; // ältere Dokumente mit mehreren Etiketten
    // Das Andockfenster (nur «Fortgeschritten»): beim ersten Zeigen nach einem Wechsel der Perspektive rechts einsetzen und auf seine Breite
    // bringen (der Wechsel stellt sonst eine alte, schmale Breite her)
    if (!show) {
        if (m_labelDock->isVisible())
            m_labelDock->hide();
    } else if (!m_labelDock->isVisible() || !m_labelDockPlaced) {
        if (!m_labelDockPlaced) {
            addDockWidget(Qt::RightDockWidgetArea, m_labelDock, Qt::Horizontal);
            m_labelDockPlaced = true;
        }
        m_labelDock->setVisible(true);
        auto widen = [this] {
            if (m_labelDock && m_labelDock->isVisible() && !m_labelDock->isFloating())
                resizeDocks({m_labelDock}, {std::clamp(int(this->width() * 0.28), 384, 440)}, Qt::Horizontal);
        };
        widen();
        // nach dem Wechsel der Perspektive nochmals (bis dahin belegt die Seitenleiste von «Einfach» noch Platz); dann die Seite neu einpassen
        QTimer::singleShot(0, this, widen);
        QTimer::singleShot(150, this, [this] {
            if (m_labelDock && m_labelDock->isVisible() && !m_documentless)
                m_canvas->fitPage();
        });
    }
    // Der Seitenstreifen zeigt in einem Etikettendokument die Bögen (rechts): die Seiten bleiben nur bei mehreren
    if (m_simplePageDock) {
        if (simpleShow && !pagesToo && m_simplePageDock->isVisible()) {
            m_simplePageDock->hide();
            m_labelHidPageStrip = true;
        } else if ((!simpleShow || pagesToo) && m_labelHidPageStrip) {
            m_labelHidPageStrip = false;
            if (simple && !m_documentless && !m_startOverlay)
                m_simplePageDock->show();
        }
    }
    if ((!labels || (!simple && !show)) && m_labelBandBar)
        m_labelBandBar->hide();
    // Abschnitt 3 «Gestalten»: jedes Etikettendokument mit einer Seite hat ihn (Andockfenster bzw. Register «Etiketten»)
    const bool stripOn = labels && m_editor.document().pageCount() == 1;
    if (m_labelDesignSection)
        m_labelDesignSection->setVisible(stripOn);
    // Mindestbreite der Spalte nach dem Inhalt: nichts wird abgeschnitten (Andockfenster und Register «Etiketten»)
    if (m_labelDock)
        if (auto* scroll = m_labelScroll; scroll && scroll->widget())
            scroll->setMinimumWidth(labelColumnMinimum(scroll));
    updateLabelActions();
}

void MainWindow::showLabelDock(bool show)
{
    if (!m_labelDock || m_documentless || Options::instance().integer(QStringLiteral("doc/label/labels")) != 1)
        return;
    if (m_perspectives && m_perspectives->current() == Perspective::Simple)
        return; // dort steht die Liste immer rechts
    if (show)
        m_labelDockClosed.remove(&m_editor.document());
    else
        m_labelDockClosed.insert(&m_editor.document());
    updateLabelMode();
    if (show) {
        m_labelDock->raise();
        if (m_labelDock->isFloating())
            m_labelDock->activateWindow();
    }
}

// --- Menüs: Datei › Neue Etiketten …, Extras › Etiketten ---------------------------------------------------------------------

void MainWindow::createLabelActions()
{
    auto make = [this](const QString& iconName, const QString& text, const QString& objectName, const QString& tip, const QString& keywords) {
        auto* a = new QAction(icon(iconName), text, this);
        a->setObjectName(objectName);
        a->setStatusTip(tip);
        a->setProperty("labelTip", tip);
        a->setProperty("commandKeywords", keywords);
        return a;
    };
    const QString words = tr("Etikett Etiketten Aufkleber Adressetiketten Label Labels Sticker Avery Zweckform Herma Versand Adressen");
    m_labelNewAction = make(QStringLiteral("doc-new"), tr("Neue &Etiketten …"), QStringLiteral("fileNewLabels"),
                            tr("Etikettenbogen anlegen: Zweck und Bogen wählen, die Liste mit Adressen holen"), words);
    connect(m_labelNewAction, &QAction::triggered, this, [this] { withPerspectiveQuestion([this] { newLabelDocument(); }, tr("Etiketten")); });
    m_labelNewAction->setProperty("withoutDocument", true);

    m_labelImportAction = make(QStringLiteral("doc-import"), tr("Liste &importieren …"), QStringLiteral("labelsImport"),
                               tr("Adressen aus CSV oder Excel holen; Sie prüfen vorher die Spaltenüberschriften"), words + tr(" CSV Excel Seriendruck"));
    connect(m_labelImportAction, &QAction::triggered, this, &MainWindow::importLabelFile);
    m_labelSheetAction = make(QStringLiteral("page-resize"), tr("Etikettenbogen &wechseln …"), QStringLiteral("labelsSheet"),
                              tr("Anderen Etikettenbogen wählen"), words);
    connect(m_labelSheetAction, &QAction::triggered, this, &MainWindow::editLabelSheet);
    m_labelDockAction = make(QStringLiteral("docker"), tr("&Andockfenster Etiketten"), QStringLiteral("labelsDock"),
                             tr("Liste, Bögen und Ablauf der Etiketten rechts zeigen oder verbergen"), words + tr(" Liste Bogen"));
    m_labelDockAction->setCheckable(true);
    connect(m_labelDockAction, &QAction::triggered, this, [this](bool on) { showLabelDock(on); });
    m_labelProofAction = make(QStringLiteral("doc-print-preview"), tr("&Probedruck"), QStringLiteral("labelsProof"),
                              tr("Zuerst auf Normalpapier drucken: der Bogen mit den Umrissen der Etiketten"), words + tr(" Test"));
    connect(m_labelProofAction, &QAction::triggered, this, [this] { printLabelSheets(true); });
    m_labelPrintAction = make(QStringLiteral("doc-print"), tr("Etiketten &drucken …"), QStringLiteral("labelsPrint"),
                              tr("Die Bögen auf die Etiketten drucken"), words);
    connect(m_labelPrintAction, &QAction::triggered, this, [this] { printLabelSheets(false); });

    m_labelNewShortcut = make(QStringLiteral("doc-new"), tr("&Neues Etikett"), QStringLiteral("labelsNewLabel"),
                              tr("Ein neues Etikett hinter dem jetzigen anlegen, als Kopie; schaltet auf «Nur dieses Etikett»"),
                              words + tr(" einzeln"));
    m_labelNewShortcut->setShortcuts({QKeySequence(Qt::CTRL | Qt::Key_Return), QKeySequence(Qt::CTRL | Qt::Key_Enter)});
    connect(m_labelNewShortcut, &QAction::triggered, this, &MainWindow::newLabel);

    m_labelMenu = new QMenu(tr("E&tiketten"), this);
    m_labelMenu->setObjectName(QStringLiteral("menu-labels"));
    m_labelMenu->setIcon(icon(QStringLiteral("doc-new")));
    m_labelMenu->addAction(m_labelNewAction);
    m_labelMenu->addAction(m_labelNewShortcut);
    m_labelMenu->addSeparator();
    m_labelMenu->addAction(m_labelImportAction);
    m_labelMenu->addAction(m_labelSheetAction);
    m_labelMenu->addAction(m_labelDockAction);
    m_labelMenu->addSeparator();
    m_labelMenu->addAction(m_labelProofAction);
    m_labelMenu->addAction(m_labelPrintAction);
    updateLabelActions();
}

void MainWindow::updateLabelActions()
{
    if (!m_labelImportAction)
        return;
    const bool labels = !m_documentless && !m_startOverlay && Options::instance().integer(QStringLiteral("doc/label/labels")) == 1;
    const bool simple = m_perspectives && m_perspectives->current() == Perspective::Simple;
    const QString why = tr("Nur in einem Etikettendokument: legen Sie es mit Datei › Neue Etiketten … an.");
    for (QAction* a : {m_labelImportAction, m_labelSheetAction, m_labelDockAction, m_labelProofAction, m_labelPrintAction, m_labelNewShortcut}) {
        bool on = labels;
        QString tip = on ? a->property("labelTip").toString() : why;
        if (a == m_labelDockAction && labels && simple) {
            on = false;
            tip = tr("In «Einfach» steht die Liste immer rechts; das Andockfenster gibt es in «Fortgeschritten».");
        }
        a->setEnabled(on);
        a->setStatusTip(tip);
        a->setToolTip(tip);
    }
    if (m_labelDock)
        m_labelDockAction->setChecked(m_labelDock->isVisible());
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
    // Etikett für Etikett: das Etikett im Editor ist Zeile cur der Liste, seine Werte stehen darauf
    const labelmodel::State model = labelmodel::read(m_editor.document());
    const bool strip = labelAvailable();
    if (strip && model.valid)
        m_labelRecord = model.cur;
    if (strip)
        m_labelDataView = !labelmodel::namesView(m_editor.document());
    // Felder, die die Liste nicht kennt, sind am Bildschirm als unbekannt markiert
    TextObject::setKnownFields(list ? table.columns() : QStringList());
    // Platzhalter hinterlegt (nur Bildschirm) oder die Werte der gewählten Zeile; ältere Dokumente (mehrere Seiten) zeigen Platzhalter
    const bool values = m_labelDataView && (strip || m_labelDataForced);
    TextObject::setHighlightFields(list && !values);
    TextObject::setMarkMergedValues(list && values);
    if (list && values) {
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
    // Abschnitt 3 «Gestalten» zeigt den Zustand des jetzigen Etiketts
    {
        LabelStrip::State ss;
        ss.total = model.valid ? labelmodel::labelCount(model) : 1;
        ss.current = model.valid ? model.cur : 0;
        ss.scope = model.valid ? model.scope : labelmodel::defaultScope(Options::instance().text(QStringLiteral("doc/label/purpose")));
        ss.deviates = model.valid && labelmodel::rowDeviates(model, model.cur);
        if (model.valid) {
            for (int d = 0; d < labelmodel::designCount(model); ++d) {
                ss.designNames << labelmodel::designName(model, d);
                ss.designLabels << labelmodel::designLabels(model, d);
            }
            ss.design = labelmodel::designIndex(model, model.cur);
        }
        ss.fieldsAsNames = !m_labelDataView;
        ss.hasFields = list;
        // Hinweiszeile nach einer «Alle»-Änderung: wer seine eigenen Werte behielt (12 s, oder bis zum nächsten Wechsel)
        bool canAlso = false;
        QString hint;
        if (!m_labelNote.isEmpty())
            hint = m_labelNote;
        else if (strip && model.valid && !m_editor.document().canRedo())
            hint = labelmodel::keptHint(labelmodel::keptOverrides(), &canAlso);
        if (hint != m_labelHint) {
            m_labelHint = hint;
            if (!m_labelHintTimer) {
                m_labelHintTimer = new QTimer(this);
                m_labelHintTimer->setSingleShot(true);
                m_labelHintTimer->setInterval(12000);
                connect(m_labelHintTimer, &QTimer::timeout, this, [this] {
                    labelmodel::clearKept();
                    m_labelNote.clear();
                    updateLabelTable();
                });
            }
            if (hint.isEmpty())
                m_labelHintTimer->stop();
            else
                m_labelHintTimer->start();
        }
        ss.hint = hint;
        ss.columns = list ? table.columns() : QStringList();
        ss.alsoThere = canAlso && m_labelNote.isEmpty();
        ss.hintUndo = m_labelNoteUndo && !m_labelNote.isEmpty() && m_labelNoteMark == m_editor.document().undoMark();
        if (m_labelStrip)
            m_labelStrip->setState(ss);
    }
    if (m_simpleTopBar) {
        m_simpleTopBar->refresh();
        m_simpleTopBar->setLabelColumns(list ? table.columns() : QStringList(), m_labelDataView);
    }
    if (m_labelSheets && labels) {
        // «Avery Zweckform 3474 · 70 × 37 mm · 24 je Bogen» (Kopfzeile des Abschnitts «Bogen»)
        const LabelStock stock = labelStockFromOptions(Options::instance());
        const QSizeF size = m_editor.currentPage().size();
        QStringList parts;
        parts << (stock.name.isEmpty() ? tr("Etikett") : stock.fullName().section(QLatin1String(" ("), 0, 0));
        parts << tr("%1 × %2 mm").arg(labelNumber(size.width(), 1), labelNumber(size.height(), 1));
        if (stock.perSheet() > 0 && !stock.name.isEmpty())
            parts << tr("%1 je Bogen").arg(stock.perSheet());
        m_labelSheets->setSheetText(parts.join(QStringLiteral(" · ")));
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
        if (model.valid) {
            // Textspalten: der Text der Gestaltung, zu der die Zeile gehört, ist der geerbte Wert
            const QStringList cols = table.columns();
            for (int r = 0; r < table.rowCount(); ++r) {
                const QJsonObject design = labelmodel::designOf(model, r);
                if (design.isEmpty())
                    continue;
                for (auto it = model.table.bind.cbegin(); it != model.table.bind.cend(); ++it) {
                    const qsizetype c = cols.indexOf(it.key());
                    if (c >= 0)
                        state.inherited[r].insert(int(c), labelmodel::plainText(labelmodel::findNode(design, it.value()).value(QStringLiteral("paragraphs")).toArray()));
                }
            }
        }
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
        if (m_labelSheets)
            m_labelSheets->setPrintInfo(state.summary);
    }
    // Andere Zeile oder andere Ansicht: Zwischenbilder von Effekten gelten für die vorige (der Text im Objekt hat sich nicht geändert)
    const quint64 previewKey = (list ? quint64(TextObject::mergeRecord().id) : 0) ^ (quint64(values) << 62) ^ (quint64(list && !values) << 61);
    if (previewKey != m_labelPreviewKey) {
        m_labelPreviewKey = previewKey;
        m_canvas->invalidateRenderCaches();
    }
    m_canvas->update();
}

} // namespace vek
