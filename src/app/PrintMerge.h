#pragma once

#include "TextObject.h"

#include <QDialog>
#include <QList>
#include <QString>
#include <QStringList>

class QLabel;
class QLineEdit;
class QPrinter;
class QSpinBox;
class QTableWidget;

namespace vek {

class Canvas;
class Document;
class Editor;

// Seriendruck (Datei > Seriendruck …): Platzhalter {Feldname} in Texten werden je Datensatz einer
// CSV-Datei ersetzt; ausgegeben wird das ganze Dokument einmal je Datensatz, als ein PDF oder gedruckt.
namespace merge {

struct Data {
    QStringList fields;
    QList<QStringList> rows;
    // Datensatz row (0-basiert) für TextObject::MergeScope; id = row + 1
    TextObject::MergeRecord record(int row) const;
};

// CSV mit Kopfzeile; Trennzeichen (; , Tab) wird erkannt, Anführungszeichen wie üblich; UTF-8, sonst Latin-1
Data readCsv(const QString& path, QString* error = nullptr);
Data parseCsv(const QString& text);
// Alle {Felder} in den Texten des Dokuments
QStringList documentFields(const Document& doc);
// Datensätze (0-basiert) mal alle Seiten: ein PDF bzw. ein Druckauftrag
bool writePdf(const Canvas& canvas, const Data& data, const QList<int>& rows, const QString& path, QString* error = nullptr);
bool print(const Canvas& canvas, QPrinter& printer, const Data& data, const QList<int>& rows, QString* error = nullptr);

} // namespace merge

class PrintMergeDialog final : public QDialog {
    Q_OBJECT

public:
    PrintMergeDialog(Editor& editor, Canvas& canvas, QWidget* parent = nullptr);
    ~PrintMergeDialog() override;

    bool loadFile(const QString& path);
    void setData(const merge::Data& data);
    // Name des Dokuments für den Vorschlag beim Speichern als PDF (wie Speichern unter, ohne Endung)
    void setDocumentName(const QString& name) { m_documentName = name; }
    const merge::Data& data() const { return m_data; }
    // Vorschau: Datensatz 1..n auf der Zeichenfläche
    void preview(int record);
    QSpinBox* recordBox() const { return m_record; }
    QLineEdit* rangeEdit() const { return m_range; }
    // "1-3, 5" -> 0-basierte Datensätze (leer = alle)
    QList<int> selectedRows() const;

private:
    void refresh();
    void exportPdf();
    void printAll();

    Editor& m_editor;
    Canvas& m_canvas;
    merge::Data m_data;
    QLabel* m_file = nullptr;
    QLabel* m_status = nullptr;
    QTableWidget* m_table = nullptr;
    QSpinBox* m_record = nullptr;
    QLineEdit* m_range = nullptr;
    QString m_documentName;
};

} // namespace vek
