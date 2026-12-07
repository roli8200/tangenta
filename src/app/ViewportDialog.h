#pragma once

#include "SpreadsheetImport.h"
#include "TableObject.h"

#include <QAbstractScrollArea>
#include <QDialog>
#include <QTimer>
#include <QWidget>

#include <functional>
#include <memory>
#include <optional>
#include <vector>

class QComboBox;
class QLabel;
class QLineEdit;
class QRadioButton;
class QSpinBox;

namespace vek {

// Vorschau einer Tabelle zum Festlegen des Ausschnitts: zeichnet die Tabelle genau wie auf der Seite (nur den
// gerade sichtbaren Teil, auch bei sehr grossen Tabellen schnell), mit Spaltenbuchstaben und Zeilennummern.
// Der Ausschnitt ist ein Rahmen mit Griffen wie ein Rechteck in TANGENTA: an Ecken und Kanten ziehen ändert
// ihn, innen ziehen verschiebt ihn, ausserhalb ziehen markiert neu; Klick in die Köpfe wählt Spalten/Zeilen.
class SheetPreview : public QAbstractScrollArea {
public:
    explicit SheetPreview(QWidget* parent = nullptr);
    ~SheetPreview() override;

    void setTable(const TableObject* table); // Inhalt wird kopiert
    void setHeads(int rows, int columns);
    // markierter Bereich in Zellen (x = Spalte, y = Zeile, einschliesslich)
    void setSelection(const QRect& cells);
    QRect selection() const { return m_sel; }
    std::function<void(const QRect&)> onChanged; // während der Benutzer zieht

    // für Tests und Bedienung: Mitte einer Zelle bzw. Rahmen in Koordinaten des Ansichtsfensters
    QPoint pointOf(int row, int column);
    QRect selectionOnScreen() const;
    void ensureVisible(int row, int column);

    static constexpr int HeadWidth = 44;
    static constexpr int HeadHeight = 22;

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void scrollContentsBy(int dx, int dy) override;

private:
    enum class Drag { None, New, Move, Left, Right, Top, Bottom, TopLeft, TopRight, BottomLeft, BottomRight, Columns, Rows };
    Drag hit(const QPoint& p) const;
    void dragTo(const QPoint& p);
    void updateScrollbars();
    int columnAt(double contentX) const; // Zelle unter einer Inhaltsposition (begrenzt)
    int rowAt(double contentY) const;
    int nearestColumnLine(double contentX) const;
    int nearestRowLine(double contentY) const;
    double contentX(int viewportX) const;
    double contentY(int viewportY) const;
    QRectF cellsOnScreen(const QRect& cells) const;

    std::unique_ptr<TableObject> m_render; // Kopie, zeigt jeweils den sichtbaren Teil
    std::vector<double> m_x, m_y;          // Kanten in Pixeln (n + 1)
    double m_zoom = 3.4;                   // Pixel je mm
    int m_headRows = 0, m_headCols = 0;
    QRect m_sel;
    Drag m_drag = Drag::None;
    QPoint m_pressCell; // (Spalte, Zeile)
    QRect m_pressSel;
    QPoint m_lastPos;
    QTimer m_autoScroll;
};

// Ausschnitt grafisch festlegen: Vorschau (SheetPreview), darunter «Sichtbar von … bis …» zum Eintippen,
// feste Kopfzeilen/-spalten und eine Zusammenfassung
class ViewportPicker : public QWidget {
    Q_OBJECT
public:
    explicit ViewportPicker(QWidget* parent = nullptr);
    ~ViewportPicker() override;

    // Die Tabelle wird kopiert; null leert die Vorschau
    void setTable(const TableObject* table);
    void setWindow(const TableObject::Window& window);
    TableObject::Window window() const { return m_window; }
    QString summary() const;
    SheetPreview* preview() const { return m_preview; }
    QLineEdit* fromField() const { return m_from; }
    QLineEdit* toField() const { return m_to; }
    QSpinBox* headRowsBox() const { return m_headRows; }
    QSpinBox* headColumnsBox() const { return m_headCols; }

signals:
    void changed();

private:
    void takeSelection(const QRect& cells);
    void takeFields();
    void takeHeads();
    void showWindow();
    QRect selectionOf(const TableObject::Window& w) const;

    int m_rows = 0, m_cols = 0;
    SheetPreview* m_preview = nullptr;
    QLineEdit* m_from = nullptr;
    QLineEdit* m_to = nullptr;
    QSpinBox* m_headRows = nullptr;
    QSpinBox* m_headCols = nullptr;
    QLabel* m_summary = nullptr;
    TableObject::Window m_window;
    bool m_updating = false;
};

// Dialog «Ausschnitt festlegen» für eine Tabelle; true = übernommen
bool editTableWindow(QWidget* parent, TableObject& table);

// Dialog «Tabelle importieren»: Tabellenblatt (bei mehreren), Kopie oder Verknüpfung, sichtbarer Ausschnitt in der
// Vorschau. suggest liefert den Vorschlag für den Ausschnitt (passend zur Seite).
class TableImportDialog : public QDialog {
    Q_OBJECT
public:
    TableImportDialog(const QString& path, const QStringList& sheets, std::function<TableObject::Window(const sheet::Data&)> suggest,
                      QWidget* parent = nullptr);
    // Schon gelesene Daten (Zwischenablage): nur als Kopie, ohne Blattwahl
    TableImportDialog(const sheet::Data& data, const QString& source, std::function<TableObject::Window(const sheet::Data&)> suggest,
                      QWidget* parent = nullptr);
    ~TableImportDialog() override;
    bool linked() const;
    QString sheetName() const { return m_sheet; }
    // gelesene Daten des gewählten Blatts (Fehler in data().error)
    const sheet::Data& data() const { return m_data; }
    // gewählter Ausschnitt; leer, wenn das Blatt nicht gelesen werden konnte
    std::optional<TableObject::Window> window() const;
    ViewportPicker* picker() const { return m_picker; }

private:
    void load(const QString& name);
    void build(const QString& intro, const QStringList& sheets, bool canLink);
    void showData();

    QString m_path;
    QString m_sheet;
    sheet::Data m_data;
    std::function<TableObject::Window(const sheet::Data&)> m_suggest;
    std::unique_ptr<TableObject> m_preview;
    ViewportPicker* m_picker = nullptr;
    QRadioButton* m_link = nullptr;
};

} // namespace vek
