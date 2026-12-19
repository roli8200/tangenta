#pragma once

#include "ChartObject.h"

#include <QDialog>
#include <QIcon>
#include <QTableWidget>

#include <functional>
#include <memory>

class QButtonGroup;
class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QFormLayout;
class QGridLayout;
class QLabel;
class QLineEdit;
class QSpinBox;
class QToolButton;

namespace vek {

class ColorButton;
class Editor;

// Diagramme (ROKA 15.12.2026): Bausteine für Dialog, Eigenschaftsleiste und Hauptfenster
namespace chartui {

// Neues Diagramm mit Beispieldaten für die aktuelle Seite: Grösse nach dem Seitenformat, Schrift des Dokuments,
// Farben aus dem CI bzw. der Dokumentpalette, Zahlen in der Sprache der Seite
std::unique_ptr<ChartObject> newChart(const Editor& editor, chart::Kind kind);

struct SchemeChoice {
    QString id; // «ci», «document», «standard», «blue» …
    QString label;
    QList<Color> colors;
};
// Farbreihen zur Wahl: Hausfarben (CI), Dokumentfarben (falls vorhanden), dann die mitgelieferten
QList<SchemeChoice> colorSchemes(const Editor& editor);

// Vorschaubild einer Art ohne Schrift, in den Farben colors
QIcon kindIcon(chart::Kind kind, const QList<Color>& colors, const QSize& size);
// Farbstreifen für Menüs und Listen
QIcon colorsIcon(const QList<Color>& colors, const QSize& size);
QString kindIconName(chart::Kind kind);       // «chart-column» …
QString kindCommandText(chart::Kind kind);    // «Säulendiagramm» …
QString kindActionName(chart::Kind kind);     // «insertChartColumn» …

} // namespace chartui

// Vorschau eines Diagramms auf einem Blatt
class ChartPreview final : public QWidget {
public:
    explicit ChartPreview(QWidget* parent = nullptr);
    void setChart(const ChartObject* chart);
    QSize sizeHint() const override { return {420, 300}; }

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    const ChartObject* m_chart = nullptr;
};


// Datengitter: Zeile 0 = Reihennamen, Spalte 0 = Kategorien. Strg+V fügt Tabellen aus Excel, LibreOffice Calc oder
// Text mit Tabulatoren ab der aktuellen Zelle ein, Strg+C kopiert die Markierung, Entf leert sie.
class ChartGrid final : public QTableWidget {
public:
    explicit ChartGrid(QWidget* parent = nullptr);
    std::function<void()> onPaste;
    std::function<void()> onEdited;

protected:
    void keyPressEvent(QKeyEvent* event) override;
};

// «Diagrammdaten …»: Art mit Vorschaubildern, Datengitter (Zeilen und Reihen hinzufügen und entfernen, Einfügen aus der
// Zwischenablage, Import von CSV, Excel und Calc), Darstellung und Farben, Vorschau. OK übernimmt alles in einem
// Rückgängig-Schritt (Aufrufer).
class ChartDialog final : public QDialog {
    Q_OBJECT

public:
    ChartDialog(const Editor& editor, const ChartObject& initial, bool inserting, QWidget* parent = nullptr);

    // Daten und Aussehen übernehmen (Grösse und Lage des Ziels bleiben)
    void applyTo(ChartObject& target) const;
    const ChartObject& chart() const { return *m_chart; }

    // Für Tests und Menüs
    ChartGrid* grid() const { return m_grid; }
    void setKind(chart::Kind kind);
    chart::Data gridData() const;
    void setGridData(const chart::Data& data);
    // Tabellenzeilen ab der aktuellen Zelle einfügen (replace: ganze Tabelle ersetzen, Kopfzeile und -spalte erkennen)
    void pasteRows(const QList<QStringList>& rows, bool replace);
    // Tabelle aus der Zwischenablage (Text mit Tabulatoren)
    void pasteFromClipboard(bool replace);
    // CSV, TSV, TXT, Excel (.xlsx), Calc (.ods)
    bool importFile(const QString& path, QString* error = nullptr);
    void addRow();
    void removeRows();
    void addSeries();
    void removeSeries();

protected:
    void changeEvent(QEvent* event) override;

private:
    void buildKinds(QLayout* into);
    void styleKindButtons();
    QWidget* buildDataPanel();
    QWidget* buildLookTab();
    QWidget* buildColorTab();
    void loadGrid(const chart::Data& data);
    void gridEdited();
    void syncControls();
    void refreshKindIcons();
    void rebuildColorButtons();
    void changed();
    void styleHeaderCells();

    const Editor& m_editor;
    std::unique_ptr<ChartObject> m_chart;
    bool m_updating = false;
    // Einfügen: solange niemand die Daten anfasst, bringt jede Art ihre eigenen Beispieldaten und ihren Titel mit
    bool m_inserting = false;
    bool m_dataTouched = false;
    QString m_sampleTitle;
    QButtonGroup* m_kinds = nullptr;
    ChartGrid* m_grid = nullptr;
    QLabel* m_gridInfo = nullptr;
    ChartPreview* m_preview = nullptr;
    QLineEdit* m_title = nullptr;
    QComboBox* m_legend = nullptr;
    QCheckBox* m_labels = nullptr;
    QCheckBox* m_gridLines = nullptr;
    QCheckBox* m_stacked = nullptr;
    QCheckBox* m_smooth = nullptr;
    QCheckBox* m_markers = nullptr;
    QComboBox* m_unit = nullptr;
    QSpinBox* m_decimals = nullptr;
    QDoubleSpinBox* m_start = nullptr;
    QDoubleSpinBox* m_hole = nullptr;
    QDoubleSpinBox* m_maximum = nullptr;
    QComboBox* m_progressStyle = nullptr;
    QCheckBox* m_threeD = nullptr;
    QLabel* m_depthLabel = nullptr;
    QDoubleSpinBox* m_depth = nullptr;
    QLabel* m_tiltLabel = nullptr;
    QDoubleSpinBox* m_tilt = nullptr;
    QComboBox* m_bodyShape = nullptr;
    QDoubleSpinBox* m_explode = nullptr;
    QComboBox* m_explodeSlice = nullptr;
    QFormLayout* m_lookForm = nullptr;
    QComboBox* m_scheme = nullptr;
    QGridLayout* m_colorGrid = nullptr;
    QWidget* m_colorBox = nullptr;
    ColorButton* m_textColor = nullptr;
    QCheckBox* m_backgroundOn = nullptr;
    ColorButton* m_background = nullptr;
    QDoubleSpinBox* m_fontSize = nullptr;
    QDoubleSpinBox* m_corner = nullptr;
    QDoubleSpinBox* m_lineWidth = nullptr;
    QFormLayout* m_colorForm = nullptr;
};

} // namespace vek
