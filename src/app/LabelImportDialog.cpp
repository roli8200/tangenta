#include "LabelImportDialog.h"

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QGuiApplication>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QRegularExpression>
#include <QScreen>
#include <QSignalBlocker>
#include <QTableWidget>
#include <QVBoxLayout>

#include <algorithm>

namespace vek {

namespace {

constexpr int kPreviewRows = 6;
constexpr int kMinColumnWidth = 130; // das Auswahlfeld über der Spalte braucht Platz
constexpr int kMaxColumnWidth = 280; // lange Zellen werden abgeschnitten, die Spalte bleibt handlich
constexpr int kWideColumns = 8;      // so viele Spalten sollen ohne Rollen sichtbar sein
constexpr int kRowHeaderWidth = 70;
constexpr int kDialogChrome = 60;    // Ränder des Dialogs

bool allBlank(const QStringList& row)
{
    for (const QString& c : row)
        if (!c.trimmed().isEmpty())
            return false;
    return true;
}

QStringList knownFields()
{
    return {LabelImportDialog::tr("Anrede"), LabelImportDialog::tr("Vorname"), LabelImportDialog::tr("Nachname"), LabelImportDialog::tr("Firma"), LabelImportDialog::tr("Strasse"),
            LabelImportDialog::tr("PLZ"), LabelImportDialog::tr("Ort"), LabelImportDialog::tr("Land"), LabelImportDialog::tr("E-Mail"), LabelImportDialog::tr("Telefon"), LabelImportDialog::tr("Text")};
}

} // namespace

int LabelImportDialog::preferredWidth(int columns, int availableWidth)
{
    const int wanted = kRowHeaderWidth + std::clamp(columns, 1, kWideColumns) * (kMinColumnWidth + 20) + kDialogChrome;
    int width = std::max(780, wanted);
    if (availableWidth > 0)
        width = std::min(width, availableWidth); // nie breiter als der Bildschirm
    return width;
}

QString LabelImportDialog::skipText()
{
    return tr("(nicht übernehmen)");
}

QString LabelImportDialog::columnName(int column)
{
    QString letters;
    for (int n = column; n >= 0; n = n / 26 - 1)
        letters.prepend(QChar(u'A' + n % 26));
    return tr("Spalte %1").arg(letters);
}

QStringList LabelImportDialog::guessFieldNames(const QList<QStringList>& rows, int columns)
{
    static const QRegularExpression email(QStringLiteral("^[^@\\s]+@[^@\\s]+\\.\\S+$"));
    static const QRegularExpression zip(QStringLiteral("^(?:[A-Za-z]{1,2}[- ])?[0-9]{4,5}$"));
    static const QRegularExpression zipCity(QStringLiteral("^(?:[A-Za-z]{1,2}[- ])?[0-9]{4,5}\\s+[^0-9\\s][^0-9]*$"));
    static const QRegularExpression phone(QStringLiteral("^\\+?[0-9][0-9\\s/().-]{5,}$"));
    static const QRegularExpression street(QStringLiteral("^\\S.*[^0-9\\s]\\.?\\s+[0-9]+\\s*[A-Za-z]?(?:\\s*[-/]\\s*[0-9]+[A-Za-z]?)?$"));
    static const QRegularExpression digit(QStringLiteral("[0-9]"));
    QStringList out;
    bool previousZip = false;
    for (int c = 0; c < columns; ++c) {
        QStringList values;
        for (const QStringList& r : rows) {
            const QString v = r.value(c).trimmed();
            if (!v.isEmpty())
                values << v;
            if (values.size() >= 100)
                break;
        }
        QString name;
        bool isZip = false;
        if (!values.isEmpty()) {
            auto share = [&values](auto pred) {
                int hits = 0;
                for (const QString& v : values)
                    hits += pred(v);
                return hits * 10 >= int(values.size()) * 6;
            };
            if (share([](const QString& v) { return email.match(v).hasMatch(); })) {
                name = tr("E-Mail");
            } else if (share([](const QString& v) { return zip.match(v).hasMatch(); })) {
                name = tr("PLZ");
                isZip = true;
            } else if (share([](const QString& v) { return zipCity.match(v).hasMatch(); })) {
                name = tr("PLZ Ort");
            } else if (share([](const QString& v) { return phone.match(v).hasMatch() && v.count(digit) >= 7; })) {
                name = tr("Telefon");
            } else if (share([](const QString& v) { return street.match(v).hasMatch(); })) {
                name = tr("Strasse");
            } else if (previousZip && share([](const QString& v) { return !v.contains(digit); })) {
                name = tr("Ort");
            }
        }
        previousZip = isZip;
        // Doppelte Namen: der zweite bekommt eine Nummer
        if (!name.isEmpty() && out.contains(name)) {
            int n = 2;
            while (out.contains(QStringLiteral("%1 %2").arg(name).arg(n)))
                ++n;
            name = QStringLiteral("%1 %2").arg(name).arg(n);
        }
        out << name;
    }
    return out;
}

LabelImportDialog::LabelImportDialog(const sheet::Data& data, const QString& source, const QString& sheetName, QWidget* parent)
    : QDialog(parent), m_data(data), m_source(source)
{
    setObjectName(QStringLiteral("simpleLabelImportDialog"));
    setWindowTitle(tr("Liste importieren"));
    setProperty("helpTopic", QStringLiteral("simple-labels-import"));
    setSizeGripEnabled(true);
    {
        const QScreen* screen = parent && parent->screen() ? parent->screen() : QGuiApplication::primaryScreen();
        const int available = screen ? screen->availableGeometry().width() * 19 / 20 : 0;
        int columns = 0;
        for (const QStringList& r : data.rows)
            columns = std::max(columns, int(r.size()));
        resize(preferredWidth(columns, available), 460);
    }
    // Leere Zeilen am Ende fallen weg; alle Zeilen gleich lang
    while (!m_data.rows.isEmpty() && allBlank(m_data.rows.last()))
        m_data.rows.removeLast();
    for (const QStringList& r : std::as_const(m_data.rows))
        m_columns = std::max(m_columns, int(r.size()));
    for (QStringList& r : m_data.rows)
        while (r.size() < m_columns)
            r << QString();

    auto* outer = new QVBoxLayout(this);
    outer->setSpacing(8);
    auto* intro = new QLabel(tr("Prüfen Sie, wie TANGENTA die Liste versteht. Der Name über einer Spalte wird zum Platzhalter im Etikett, z. B. {PLZ}."), this);
    intro->setObjectName(QStringLiteral("simpleLabelImportIntro"));
    intro->setWordWrap(true);
    outer->addWidget(intro);

    m_header = new QCheckBox(tr("Erste Zeile enthält die Spaltenüberschriften"), this);
    m_header->setObjectName(QStringLiteral("simpleLabelImportHeader"));
    m_header->setChecked(labelfill::guessHeader(m_data.rows));
    outer->addWidget(m_header);

    m_preview = new QTableWidget(this);
    m_preview->setObjectName(QStringLiteral("simpleLabelImportPreview"));
    m_preview->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_preview->setSelectionMode(QAbstractItemView::NoSelection);
    m_preview->setFocusPolicy(Qt::NoFocus);
    m_preview->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_preview->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded); // alle Spalten der Datei sind erreichbar
    m_preview->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_preview->setWordWrap(false);
    m_preview->setMinimumHeight(190);
    outer->addWidget(m_preview, 1);

    // Erkanntes: Quelle, Trennzeichen, Zeichensatz; darunter die Zahl der Adressen
    QStringList notes;
    notes << source;
    if (!sheetName.isEmpty())
        notes << tr("Blatt: %1").arg(sheetName);
    if (!data.delimiter.isEmpty()) {
        const QString d = data.delimiter == QLatin1String(";") ? tr("Semikolon") : data.delimiter == QLatin1String(",") ? tr("Komma") : tr("Tabulator");
        notes << tr("Trennzeichen: %1").arg(d);
    }
    if (!data.encoding.isEmpty())
        notes << tr("Zeichensatz: %1").arg(data.encoding);
    m_info = new QLabel(notes.join(QStringLiteral(" · ")), this);
    m_info->setObjectName(QStringLiteral("simpleLabelImportInfo"));
    m_info->setWordWrap(true);
    outer->addWidget(m_info);
    m_count = new QLabel(this);
    m_count->setObjectName(QStringLiteral("simpleLabelImportCount"));
    outer->addWidget(m_count);

    auto* buttons = new QDialogButtonBox(this);
    m_import = buttons->addButton(tr("Importieren"), QDialogButtonBox::AcceptRole);
    m_import->setObjectName(QStringLiteral("simpleLabelImportAccept"));
    m_import->setDefault(true);
    QPushButton* cancel = buttons->addButton(tr("Abbrechen"), QDialogButtonBox::RejectRole);
    cancel->setObjectName(QStringLiteral("simpleLabelImportCancel"));
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    outer->addWidget(buttons);

    connect(m_header, &QCheckBox::toggled, this, [this] { rebuild(); });
    rebuild();
}

int LabelImportDialog::firstDataRow() const
{
    return m_header->isChecked() ? 1 : 0;
}

bool LabelImportDialog::hasHeader() const
{
    return m_header->isChecked();
}

void LabelImportDialog::setHasHeader(bool header)
{
    m_header->setChecked(header); // rebuild über das Signal
}

QComboBox* LabelImportDialog::fieldBox(int column) const
{
    return m_boxes.value(column);
}

void LabelImportDialog::rebuild()
{
    m_busy = true;
    while (m_touched.size() < m_columns) {
        m_touched << false;
        m_choice << QString();
    }
    const bool header = m_header->isChecked();
    const int first = firstDataRow();
    // Namen: Überschrift, sonst aus dem Inhalt erraten, sonst «Spalte A» …
    const QList<QStringList> body = m_data.rows.mid(first);
    const QStringList guessed = guessFieldNames(body, m_columns);
    QStringList names;
    for (int c = 0; c < m_columns; ++c) {
        QString n = header ? m_data.rows.value(0).value(c).trimmed() : QString();
        if (n.isEmpty())
            n = guessed.value(c);
        if (n.isEmpty())
            n = columnName(c);
        names << n;
    }
    // Vorschau: Zeile «Feld» (Auswahlfelder), die Überschrift, dann die ersten Zeilen
    const int shown = std::min(kPreviewRows, int(body.size()));
    const int extra = header ? 1 : 0;
    m_preview->clear();
    m_preview->setColumnCount(m_columns);
    m_preview->setRowCount(1 + extra + shown);
    m_boxes.clear();
    QStringList rowLabels{tr("Feld")};
    if (header)
        rowLabels << tr("Überschrift");
    for (int r = 0; r < shown; ++r)
        rowLabels << QString::number(r + 1);
    m_preview->setVerticalHeaderLabels(rowLabels);
    QStringList columnLabels;
    for (int c = 0; c < m_columns; ++c)
        columnLabels << QString(columnName(c)).section(QLatin1Char(' '), -1);
    m_preview->setHorizontalHeaderLabels(columnLabels);
    QFont italic = m_preview->font();
    italic.setItalic(true);
    for (int c = 0; c < m_columns; ++c) {
        auto* box = new QComboBox;
        box->setObjectName(QStringLiteral("simpleLabelImportField-%1").arg(c));
        box->setEditable(true);
        box->setInsertPolicy(QComboBox::NoInsert);
        box->setMinimumContentsLength(10);
        box->addItem(skipText());
        box->addItems(knownFields());
        // Was der Benutzer gewählt hat (auch «nicht übernehmen»), bleibt beim Umschalten der Kopfzeile; nur unberührte Spalten werden neu zugeordnet
        box->setCurrentText(m_touched.value(c) ? m_choice.value(c) : names[c]);
        box->setToolTip(tr("Name des Felds; wählen oder selbst eintippen"));
        connect(box, &QComboBox::currentTextChanged, this, [this, c](const QString& text) {
            if (!m_busy && c < m_touched.size()) {
                m_touched[c] = true;
                m_choice[c] = text;
            }
            updateState();
        });
        m_preview->setCellWidget(0, c, box);
        m_boxes << box;
        if (header) {
            auto* item = new QTableWidgetItem(m_data.rows.value(0).value(c));
            item->setFont(italic);
            m_preview->setItem(1, c, item);
        }
        for (int r = 0; r < shown; ++r)
            m_preview->setItem(1 + extra + r, c, new QTableWidgetItem(body[r].value(c)));
    }
    // Breite nach dem Inhalt, mit Mindest- und Höchstbreite
    m_preview->resizeColumnsToContents();
    for (int c = 0; c < m_columns; ++c)
        m_preview->setColumnWidth(c, std::clamp(m_preview->columnWidth(c), kMinColumnWidth, kMaxColumnWidth));
    m_preview->resizeRowToContents(0);
    m_preview->setRowHeight(0, std::max(m_preview->rowHeight(0), 30));
    m_busy = false;
    updateState();
}

void LabelImportDialog::updateState()
{
    if (m_busy)
        return;
    int kept = 0;
    const QColor off = palette().color(QPalette::Disabled, QPalette::Text);
    for (int c = 0; c < m_boxes.size(); ++c) {
        const bool skipped = isSkipped(c);
        kept += !skipped;
        for (int r = 1; r < m_preview->rowCount(); ++r)
            if (QTableWidgetItem* item = m_preview->item(r, c))
                item->setData(Qt::ForegroundRole, skipped ? QVariant(QBrush(off)) : QVariant()); // Vorgabe folgt dem Farbschema
    }
    const int n = addressCount();
    m_count->setText(n == 1 ? tr("1 Adresse") : tr("%1 Adressen").arg(n));
    m_import->setEnabled(kept > 0 && n > 0);
}

int LabelImportDialog::addressCount() const
{
    int n = 0;
    for (int r = firstDataRow(); r < m_data.rows.size(); ++r)
        n += !allBlank(m_data.rows[r]);
    return n;
}

bool LabelImportDialog::isSkipped(int column) const
{
    const QComboBox* box = m_boxes.value(column);
    if (!box)
        return true;
    const QString text = box->currentText().trimmed();
    return text.isEmpty() || text == skipText();
}

void LabelImportDialog::skipColumn(int column)
{
    if (QComboBox* box = m_boxes.value(column))
        box->setCurrentText(skipText());
}

QStringList LabelImportDialog::fieldNames() const
{
    QStringList out;
    for (int c = 0; c < m_boxes.size(); ++c)
        out << (isSkipped(c) ? QString() : m_boxes[c]->currentText().trimmed());
    return out;
}

void LabelImportDialog::setFieldName(int column, const QString& name)
{
    if (QComboBox* box = m_boxes.value(column))
        box->setCurrentText(name);
}

labelfill::Table LabelImportDialog::table() const
{
    labelfill::Table t;
    t.source = m_source;
    t.header = true;
    QList<int> keep;
    QStringList head;
    for (int c = 0; c < m_boxes.size(); ++c) {
        if (isSkipped(c))
            continue;
        QString n = m_boxes[c]->currentText().trimmed();
        n.remove(QLatin1Char('{')).remove(QLatin1Char('}'));
        keep << c;
        head << (n.isEmpty() ? columnName(c) : n);
    }
    t.raw << head;
    t.raw[0] = t.columns(); // Namen eindeutig
    int last = m_data.rows.size();
    while (last > firstDataRow() && allBlank(m_data.rows[last - 1]))
        --last;
    for (int r = firstDataRow(); r < last; ++r) {
        QStringList row;
        for (int c : std::as_const(keep))
            row << m_data.rows[r].value(c);
        t.raw << row;
    }
    return t;
}

} // namespace vek
