#include "PrintMerge.h"

#include <optional>

#include "QrBillObject.h"

#include "Busy.h"
#include "Canvas.h"
#include "Editor.h"
#include "Labels.h"
#include "Options.h"
#include "Output.h"

#include <QApplication>
#include <QDialogButtonBox>
#include <QDir>
#include <QRegularExpression>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPageLayout>
#include <QPageSize>
#include <QPainter>
#include <QPdfWriter>
#include <QPrintDialog>
#include <QPrinter>
#include <QPushButton>
#include <QSpinBox>
#include <QStringDecoder>
#include <QTableWidget>
#include <QVBoxLayout>

namespace vek {

namespace merge {

TextObject::MergeRecord Data::record(int row) const
{
    TextObject::MergeRecord r;
    if (row < 0 || row >= rows.size())
        return r;
    r.id = row + 1;
    for (int i = 0; i < fields.size(); ++i)
        r.values.insert(fields[i], rows[row].value(i));
    return r;
}

Data parseCsv(const QString& textIn)
{
    QString text = textIn;
    if (text.startsWith(QChar(0xFEFF)))
        text.remove(0, 1);
    // Trennzeichen: das häufigste der ersten Zeile ausserhalb von Anführungszeichen
    const QString first = text.section(QLatin1Char('\n'), 0, 0);
    QChar sep = QLatin1Char(';');
    int best = -1;
    for (QChar c : {QChar(QLatin1Char(';')), QChar(QLatin1Char(',')), QChar(QLatin1Char('\t'))}) {
        const int n = int(first.count(c));
        if (n > best) {
            best = n;
            sep = c;
        }
    }
    QList<QStringList> table;
    QStringList row;
    QString cell;
    bool quoted = false;
    for (int i = 0; i < text.size(); ++i) {
        const QChar c = text[i];
        if (quoted) {
            if (c == QLatin1Char('"')) {
                if (i + 1 < text.size() && text[i + 1] == QLatin1Char('"')) {
                    cell += c;
                    ++i;
                } else {
                    quoted = false;
                }
            } else {
                cell += c;
            }
        } else if (c == QLatin1Char('"')) {
            quoted = true;
        } else if (c == sep) {
            row << cell;
            cell.clear();
        } else if (c == QLatin1Char('\n') || c == QLatin1Char('\r')) {
            if (c == QLatin1Char('\r') && i + 1 < text.size() && text[i + 1] == QLatin1Char('\n'))
                ++i;
            row << cell;
            cell.clear();
            if (!(row.size() == 1 && row.first().isEmpty()))
                table << row;
            row.clear();
        } else {
            cell += c;
        }
    }
    if (!cell.isEmpty() || !row.isEmpty()) {
        row << cell;
        table << row;
    }
    Data d;
    if (table.isEmpty())
        return d;
    for (const QString& f : table.takeFirst())
        d.fields << f.trimmed();
    d.rows = table;
    return d;
}

Data readCsv(const QString& path, QString* error)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        if (error)
            *error = QObject::tr("%1 lässt sich nicht lesen.").arg(QDir::toNativeSeparators(path));
        return {};
    }
    const QByteArray bytes = f.readAll();
    QStringDecoder utf8(QStringDecoder::Utf8);
    QString text = utf8(bytes);
    if (utf8.hasError())
        text = QString::fromLatin1(bytes); // ältere Excel-Exporte
    Data d = parseCsv(text);
    if (d.fields.isEmpty() && error)
        *error = QObject::tr("In %1 stehen keine Daten.").arg(QFileInfo(path).fileName());
    return d;
}

QStringList documentFields(const Document& doc)
{
    QStringList out;
    auto add = [&out](const QString& text) {
        for (const QString& name : TextObject::mergeFieldNames(text))
            if (!out.contains(name))
                out << name;
    };
    for (const DrawObject* o : doc.allObjects()) {
        if (const auto* t = node_cast<TextObject>(o))
            add(t->plainText());
        else if (const auto* bill = node_cast<QrBillObject>(o))
            // QR-Rechnung: Betrag, Adresse, Referenz … je Datensatz
            for (const QString& value : bill->values())
                add(value);
    }
    return out;
}

namespace {

QPageLayout layoutFor(const QSizeF& mm)
{
    return QPageLayout(QPageSize(mm, QPageSize::Millimeter), QPageLayout::Portrait, QMarginsF());
}

// Alle Datensätze mal alle Seiten auf ein Gerät, das newPage() kann
template <typename Device>
bool paintAll(const Canvas& canvas, Device& device, QPainter& p, const Data& data, const QList<int>& rows, double pxPerMm, bool setLayout)
{
    const Document& doc = canvas.editor().document();
    bool first = true;
    int done = 0;
    for (int row : rows) {
        busy::step(done++, int(rows.size())); // Fortschritt je Datensatz unten rechts
        const TextObject::MergeRecord record = data.record(row);
        const TextObject::MergeScope scope(record);
        for (int page = 0; page < doc.pageCount(); ++page) {
            if (!first) {
                if (setLayout)
                    device.setPageLayout(layoutFor(doc.page(page).size()));
                if (!device.newPage())
                    return false;
            }
            first = false;
            canvas.renderPage(p, page, pxPerMm, QPointF(0, 0), true);
        }
    }
    return true;
}

// Etikettenmodus: jeder Datensatz (mal Seiten des Dokuments) kommt auf das nächste Etikett; Startplatz und Ränder der Optionen
// gelten, «füllt den Bogen» und «n-mal» nicht (ein Datensatz, ein Etikett)
output::Imposition labelImposition(const Canvas& canvas, const QList<int>& rows)
{
    QList<std::pair<int, int>> items;
    const int pageCount = canvas.editor().document().pageCount();
    for (int row : rows)
        for (int page = 0; page < pageCount; ++page)
            items.append({page, row});
    LabelPrintSettings settings = labelPrintSettingsFromOptions(Options::instance());
    settings.fill = 0;
    return output::imposeLabels(labelStockFromOptions(Options::instance()), settings, items);
}

std::function<std::shared_ptr<void>(int)> recordScope(const Data& data)
{
    // Der Datensatz muss so lange leben wie der Gültigkeitsbereich (MergeScope merkt sich nur einen Zeiger)
    struct Held {
        TextObject::MergeRecord record;
        std::optional<TextObject::MergeScope> scope;
    };
    return [&data](int row) -> std::shared_ptr<void> {
        auto held = std::make_shared<Held>();
        held->record = data.record(row);
        held->scope.emplace(held->record);
        return held;
    };
}

QList<int> allRows(const Data& data, const QList<int>& rows)
{
    if (!rows.isEmpty())
        return rows;
    QList<int> all;
    for (int i = 0; i < data.rows.size(); ++i)
        all << i;
    return all;
}

} // namespace

bool writePdf(const Canvas& canvas, const Data& data, const QList<int>& rowsIn, const QString& path, QString* error)
{
    const QList<int> rows = allRows(data, rowsIn);
    if (rows.isEmpty()) {
        if (error)
            *error = QObject::tr("Keine Datensätze.");
        return false;
    }
    if (output::labelModeActive())
        return output::writeSheetsPdf(canvas, labelImposition(canvas, rows), path, error, recordScope(data));
    QPdfWriter writer(path);
    writer.setResolution(600);
    writer.setCreator(QStringLiteral("TANGENTA"));
    writer.setTitle(QFileInfo(path).completeBaseName());
    writer.setPageLayout(layoutFor(canvas.editor().document().page(0).size()));
    QPainter p;
    if (!p.begin(&writer)) {
        if (error)
            *error = QObject::tr("%1 lässt sich nicht schreiben.").arg(QDir::toNativeSeparators(path));
        return false;
    }
    // Text als Text (Glyphen, Schrift eingebettet) wie beim PDF-Export – vorher als Kurven, 5,7 MB für 48 Seiten (Video 62)
    auto& c = const_cast<Canvas&>(canvas);
    c.setTextAsGlyphs(true);
    const bool ok = paintAll(canvas, writer, p, data, rows, writer.resolution() / 25.4, true);
    p.end();
    c.setTextAsGlyphs(false);
    return ok;
}

bool print(const Canvas& canvas, QPrinter& printer, const Data& data, const QList<int>& rowsIn, QString* error)
{
    const QList<int> rows = allRows(data, rowsIn);
    if (rows.isEmpty()) {
        if (error)
            *error = QObject::tr("Keine Datensätze.");
        return false;
    }
    if (output::labelModeActive())
        return output::printSheets(canvas, printer, labelImposition(canvas, rows), error, recordScope(data));
    printer.setFullPage(true);
    printer.setPageLayout(layoutFor(canvas.editor().document().page(0).size()));
    QPainter p;
    if (!p.begin(&printer)) {
        if (error)
            *error = QObject::tr("Der Drucker lässt sich nicht öffnen.");
        return false;
    }
    const bool ok = paintAll(canvas, printer, p, data, rows, printer.resolution() / 25.4, true);
    p.end();
    return ok;
}

} // namespace merge

// --- Dialog ---------------------------------------------------------------------------------------

PrintMergeDialog::PrintMergeDialog(Editor& editor, Canvas& canvas, QWidget* parent)
    : QDialog(parent), m_editor(editor), m_canvas(canvas)
{
    setWindowTitle(tr("Seriendruck"));
    setProperty("helpTopic", QStringLiteral("dlg-print-merge"));
    auto* layout = new QVBoxLayout(this);
    auto* intro = new QLabel(tr("Schreiben Sie Platzhalter wie {Name} in Ihre Texte. Jede Zeile der Datentabelle ergibt einen "
                                "Ausdruck des ganzen Dokuments, die Spaltenköpfe sind die Feldnamen."),
                             this);
    intro->setWordWrap(true);
    layout->addWidget(intro);
    if (output::labelModeActive()) {
        auto* labelNote = new QLabel(tr("Das Dokument ist ein Etikettenbogen: Jeder Datensatz kommt auf das nächste Etikett, ab dem Startplatz der "
                                        "Etiketten-Optionen."),
                                     this);
        labelNote->setWordWrap(true);
        layout->addWidget(labelNote);
    }
    auto* fileRow = new QHBoxLayout;
    auto* open = new QPushButton(tr("Datentabelle öffnen …"), this);
    m_file = new QLabel(tr("Keine Datentabelle"), this);
    fileRow->addWidget(open);
    fileRow->addWidget(m_file, 1);
    layout->addLayout(fileRow);
    m_table = new QTableWidget(this);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setMinimumSize(460, 180);
    layout->addWidget(m_table, 1);
    m_status = new QLabel(this);
    m_status->setWordWrap(true);
    layout->addWidget(m_status);
    auto* form = new QFormLayout;
    m_record = new QSpinBox(this);
    m_record->setRange(0, 0);
    m_record->setSpecialValueText(tr("Platzhalter zeigen"));
    form->addRow(tr("Vorschau Datensatz:"), m_record);
    m_range = new QLineEdit(this);
    m_range->setPlaceholderText(tr("alle, oder z.B. 1-3, 7"));
    form->addRow(tr("Datensätze:"), m_range);
    layout->addLayout(form);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, this);
    auto* pdf = buttons->addButton(tr("Als PDF speichern …"), QDialogButtonBox::ActionRole);
    auto* printButton = buttons->addButton(tr("Drucken …"), QDialogButtonBox::ActionRole);
    layout->addWidget(buttons);

    connect(open, &QPushButton::clicked, this, [this] {
        const QString path = QFileDialog::getOpenFileName(this, tr("Datentabelle öffnen"), QString(),
                                                          tr("Datentabellen (*.csv *.txt *.tsv);;Alle Dateien (*)"));
        if (!path.isEmpty())
            loadFile(path);
    });
    connect(m_record, &QSpinBox::valueChanged, this, &PrintMergeDialog::preview);
    connect(m_table, &QTableWidget::currentCellChanged, this, [this](int row) {
        if (row >= 0)
            m_record->setValue(row + 1);
    });
    connect(pdf, &QPushButton::clicked, this, &PrintMergeDialog::exportPdf);
    connect(printButton, &QPushButton::clicked, this, &PrintMergeDialog::printAll);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    refresh();
}

PrintMergeDialog::~PrintMergeDialog()
{
    // Vorschau beenden: wieder die Platzhalter
    TextObject::setDefaultMergeRecord({});
    m_canvas.update();
}

bool PrintMergeDialog::loadFile(const QString& path)
{
    QString error;
    const merge::Data d = merge::readCsv(path, &error);
    if (d.fields.isEmpty()) {
        m_status->setText(error);
        return false;
    }
    m_file->setText(QFileInfo(path).fileName());
    setData(d);
    return true;
}

void PrintMergeDialog::setData(const merge::Data& data)
{
    m_data = data;
    m_table->clear();
    m_table->setColumnCount(int(data.fields.size()));
    m_table->setRowCount(int(data.rows.size()));
    m_table->setHorizontalHeaderLabels(data.fields);
    for (int r = 0; r < data.rows.size(); ++r)
        for (int c = 0; c < data.fields.size(); ++c)
            m_table->setItem(r, c, new QTableWidgetItem(data.rows[r].value(c)));
    m_table->resizeColumnsToContents();
    m_record->setRange(0, int(data.rows.size()));
    m_record->setValue(data.rows.isEmpty() ? 0 : 1);
    refresh();
}

void PrintMergeDialog::refresh()
{
    const QStringList used = merge::documentFields(m_editor.document());
    QStringList missing;
    for (const QString& f : used)
        if (!m_data.fields.contains(f))
            missing << QStringLiteral("{%1}").arg(f);
    QString text = used.isEmpty() ? tr("Im Dokument stehen noch keine Platzhalter.")
                                  : tr("Platzhalter im Dokument: %1").arg(QStringList(used).replaceInStrings(QRegularExpression(QStringLiteral("^(.*)$")), QStringLiteral("{\\1}")).join(QStringLiteral(", ")));
    if (!m_data.fields.isEmpty() && !missing.isEmpty())
        text += QLatin1Char('\n') + tr("Ohne Spalte in der Datentabelle: %1").arg(missing.join(QStringLiteral(", ")));
    if (!m_data.fields.isEmpty())
        text += QLatin1Char('\n') + tr("Datensätze: %1").arg(m_data.rows.size());
    m_status->setText(text);
}

void PrintMergeDialog::preview(int record)
{
    TextObject::setDefaultMergeRecord(m_data.record(record - 1));
    m_canvas.update();
}

QList<int> PrintMergeDialog::selectedRows() const
{
    QList<int> rows;
    const QString text = m_range->text().trimmed();
    if (text.isEmpty())
        return rows;
    for (const QString& part : text.split(QLatin1Char(','), Qt::SkipEmptyParts)) {
        const QStringList ends = part.trimmed().split(QLatin1Char('-'));
        bool okA = false, okB = true;
        const int a = ends.value(0).trimmed().toInt(&okA);
        const int b = ends.size() > 1 ? ends.value(1).trimmed().toInt(&okB) : a;
        if (!okA || !okB)
            continue;
        for (int i = std::max(1, a); i <= std::min(b, int(m_data.rows.size())); ++i)
            if (!rows.contains(i - 1))
                rows << i - 1;
    }
    return rows;
}

void PrintMergeDialog::exportPdf()
{
    if (m_data.rows.isEmpty()) {
        m_status->setText(tr("Öffnen Sie zuerst eine Datentabelle."));
        return;
    }
    QString path = QFileDialog::getSaveFileName(this, tr("Seriendruck als PDF"),
                                                m_documentName.isEmpty() ? QString() : m_documentName + QStringLiteral(".pdf"), tr("PDF (*.pdf)"));
    if (path.isEmpty())
        return;
    // Ohne Endung getippt: .pdf anhängen (Video 62: Datei «Einladungen» ohne Endung)
    if (QFileInfo(path).suffix().compare(QLatin1String("pdf"), Qt::CaseInsensitive) != 0)
        path += QStringLiteral(".pdf");
    QString error;
    bool ok = false;
    {
        busy::Scope busy(tr("Seriendruck wird als PDF geschrieben …"));
        ok = merge::writePdf(m_canvas, m_data, selectedRows(), path, &error);
    }
    if (!ok)
        QMessageBox::warning(this, tr("Seriendruck"), error);
    else
        m_status->setText(tr("Gespeichert: %1").arg(QDir::toNativeSeparators(path)));
}

void PrintMergeDialog::printAll()
{
    if (m_data.rows.isEmpty()) {
        m_status->setText(tr("Öffnen Sie zuerst eine Datentabelle."));
        return;
    }
    QPrinter printer(QPrinter::HighResolution);
    QPrintDialog dialog(&printer, this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    QString error;
    bool ok = false;
    {
        busy::Scope busy(tr("Seriendruck wird gedruckt …"));
        ok = merge::print(m_canvas, printer, m_data, selectedRows(), &error);
    }
    if (!ok)
        QMessageBox::warning(this, tr("Seriendruck"), error);
}

} // namespace vek
