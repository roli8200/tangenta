#pragma once

#include "LabelFill.h"
#include "SpreadsheetImport.h"

#include <QDialog>
#include <QStringList>

class QCheckBox;
class QComboBox;
class QLabel;
class QPushButton;
class QTableWidget;

namespace vek {

// «Liste importieren» (ROKA 21.12.2026): nach der Dateiwahl zeigt der Dialog die ersten Zeilen der Tabelle und lässt prüfen,
// ob die erste Zeile Spaltenüberschriften sind und wie jede Spalte heisst. Die Feldnamen werden die Spalten der Liste und
// damit die {Platzhalter} im Etikett. Gilt für CSV und Excel in «Einfach» wie in «Fortgeschritten».
class LabelImportDialog : public QDialog {
    Q_OBJECT

public:
    // source = Dateiname (Anzeige), sheetName = Blatt (Excel, Calc; sonst leer)
    LabelImportDialog(const sheet::Data& data, const QString& source, const QString& sheetName, QWidget* parent = nullptr);

    // Die Tabelle mit den gewählten Spalten und Namen (Überschrift immer als erste Zeile)
    labelfill::Table table() const;
    bool hasHeader() const;
    void setHasHeader(bool header);
    // Namen über den Spalten; «nicht übernehmen» steht als leerer Name in skipped
    QStringList fieldNames() const;
    void setFieldName(int column, const QString& name);
    bool isSkipped(int column) const;
    void skipColumn(int column);
    int columnCount() const { return m_columns; }
    // Zahl der Adressen (Zeilen mit Inhalt unter der Überschrift)
    int addressCount() const;

    QCheckBox* headerCheck() const { return m_header; }
    QTableWidget* preview() const { return m_preview; }
    QLabel* infoLabel() const { return m_info; }
    QPushButton* importButton() const { return m_import; }
    QComboBox* fieldBox(int column) const;
    // Text der Auswahl «nicht übernehmen»
    static QString skipText();

    // Namen der Felder aus dem Inhalt der Spalten raten (Zeilen ohne Überschrift); leer = nichts erkannt
    static QStringList guessFieldNames(const QList<QStringList>& dataRows, int columns);
    // Breite des Dialogs beim Öffnen: etwa 8 Spalten (weniger Spalten, schmaler, mindestens 780), nie breiter als availableWidth (0 = keine Grenze)
    static int preferredWidth(int columns, int availableWidth);
    // «Spalte A», «Spalte B» … «Spalte AA»
    static QString columnName(int column);

private:
    void rebuild();
    void updateState();
    int firstDataRow() const;

    sheet::Data m_data;
    QString m_source;
    int m_columns = 0;
    QCheckBox* m_header = nullptr;
    QLabel* m_info = nullptr;
    QLabel* m_count = nullptr;
    QTableWidget* m_preview = nullptr;
    QPushButton* m_import = nullptr;
    QList<QComboBox*> m_boxes;
    QList<bool> m_touched;  // Spalte hat der Benutzer selbst gewählt (bleibt beim Umschalten der Kopfzeile)
    QStringList m_choice;   // und was er gewählt hat
    bool m_busy = false;
};

} // namespace vek
