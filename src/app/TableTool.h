#pragma once

#include <QLineF>
#include <QRectF>

#include <optional>

#include "SnapEngine.h"
#include "TableObject.h"
#include "Tool.h"

#include <memory>

class QMenu;

namespace vek {

// Hilfsmittel 'Tabelle': Ziehen legt eine Tabelle mit den Zeilen/Spalten aus
// den Optionen an. Klick in eine Zelle einer bestehenden Tabelle beginnt die Bearbeitung dieser
// Zelle; Tippen schreibt hinein, Tab springt je nach Option zur nächsten Zelle oder fügt ein
// Tabulatorzeichen ein, Umschalt+Tab zurück, Pfeiltasten wechseln die Zelle bei leerem Text.
// Eine Palettenfarbe (Linksklick) färbt den Hintergrund der aktuellen Zelle. Esc oder ein Klick
// ausserhalb beendet die Bearbeitung; erst dann entsteht ein Rückgängig-Schritt.
class TableTool final : public Tool {
public:
    explicit TableTool(Canvas& canvas);
    ~TableTool() override;

    void activate() override;
    void deactivate() override;
    void mousePress(QMouseEvent* event, const QPointF& doc) override;
    void mouseMove(QMouseEvent* event, const QPointF& doc) override;
    void mouseRelease(QMouseEvent* event, const QPointF& doc) override;
    bool keyPress(QKeyEvent* event) override;
    bool wheel(QWheelEvent* event, const QPointF& doc) override;
    bool capturesKeyboard() const override { return editing(); }
    bool releasesShortcut(const QKeyEvent* event) const override;
    bool paletteColor(const std::optional<Color>& color, bool fill) override;
    void paintOverlay(QPainter& p) override;

    bool editing() const { return m_proto != nullptr; }
    // Strg+A beim Schreiben in einer Zelle: der ganze Inhalt der Zelle ist markiert, die nächste Eingabe ersetzt ihn
    bool cellContentSelected() const { return m_proto && m_contentSelected; }
    // Schreibmarke (senkrechte Linie hinter dem Text, wie die Zelle ausgerichtet) und der markierte Inhalt (Strg+A),
    // lokal in der Tabelle; leer ohne Bearbeitung oder ausserhalb des Ausschnitts
    struct Caret {
        QLineF line;
        QRectF marked;
    };
    std::optional<Caret> cellCaret() const;
    NodeId target() const { return m_target; }
    int row() const { return m_row; }
    int column() const { return m_col; }
    void beginEditing(NodeId table, int row, int column);
    void finishEditing();
    // Markierter Zellbereich (Umschalt+Klick oder Ziehen erweitert)
    TableObject::Range selection() const;
    void selectRange(const TableObject::Range& range);
    // Text der aktuellen Zelle während der Bearbeitung (Formel roh)
    QString currentText() const;
    // Zellen aus der Zwischenablage (Excel, Calc) ab der aktuellen Zelle einsetzen; Formatierung bleibt, der eingefügte
    // Bereich wird markiert. Nur ein Wert ohne Tabulator/Zeilenumbruch: an den Text der Zelle anhängen
    void pasteCells(const QList<QStringList>& rows);
    void pasteClipboard();
    // Zeigt die Formel der aktuellen Zelle gerade auf Zellen (Klick/Ziehen fügt Bezüge ein)?
    bool pointing() const { return m_pointing; }
    // Arbeitskopie während der Bearbeitung (für Tests und das Zellmenü)
    TableObject* workingCopy() const { return m_proto.get(); }
    // Zellformat für den markierten Bereich (Fett, Ausrichtung); -1 = unverändert
    void formatSelection(int bold, int align, int valign);
    // Befehle zum Formatieren der markierten Zellen (Rechtsklick-Menü und Menü «Tabelle»); flat: ohne Untermenüs
    enum FormatParts { FormatNumber = 1, FormatText = 2, FormatBorders = 4, FormatColors = 8, FormatViewport = 16, FormatAll = 31 };
    void fillFormatMenu(QMenu* menu, int parts, bool flat);
    // Gewählte Tabelle zum Bearbeiten öffnen (Menü «Tabelle» ohne Bearbeitung); wholeTable: alles markieren
    bool beginEditingSelected(bool wholeTable);

    // Spalten- und Zeilenköpfe wie in Office (A B C … / 1 2 3 …) um die Tabelle; sel = markierter Bereich
    static void paintHeaders(QPainter& p, const Canvas& canvas, const TableObject& table, const TableObject::Range* sel);
    // Kopfgrössen in Bildschirmpixeln
    static constexpr double ColumnHeaderHeight = 20.0;
    static constexpr double RowHeaderWidth = 36.0;

private:
    // Nächste/vorige Zelle in Tabulatorreihenfolge
    void step(int direction);
    QPointF snapped(const QPointF& doc);

    // Formel: Klick oder Ziehen über Zellen setzt den Bezug ein (wie in Excel «=SUMME(» und Zellen markieren)
    bool wantsReference() const;
    void updateReference(int row, int column);
    bool m_pointing = false;
    QString m_pointPrefix;     // Formel vor dem eingefügten Bezug
    QString m_lastReference;   // zuletzt eingefügter Bezug (ein neuer Klick ersetzt ihn)
    int m_pointRow = 0, m_pointCol = 0, m_pointRow2 = 0, m_pointCol2 = 0;

    // Kopfzeilen, Spaltenbreite/Zeilenhöhe, Ausschnitt
    struct Hit {
        enum Kind { None, ColumnHeader, RowHeader, Corner, ColumnEdge, RowEdge, Grip, Scrollbar, HScrollbar } kind = None;
        int index = -1;
    };
    Hit hitTest(const QPointF& doc) const;
    // Pixel -> lokale Tabellenmasse (x bzw. y), für Köpfe und Fangbereiche
    double localPerPixelX() const;
    double localPerPixelY() const;
    QRectF scrollbarRect() const;  // lokal
    QRectF hScrollbarRect() const; // lokal, unter der Tabelle (Spaltenausschnitt)
    QRectF gripRect() const;       // lokal
    // markierte Zelle in den Ausschnitt holen (Pfeiltasten, Tabulator)
    void revealCurrent();
    void showContextMenu(const QPoint& global);
    void updateHoverCursor(const QPointF& doc);
    Hit m_drag;
    double m_dragStartLocal = 0;
    double m_dragStartSize = 0;
    int m_dragStartFirst = 0;

    std::unique_ptr<TableObject> m_proto; // Arbeitskopie während der Bearbeitung
    std::unique_ptr<TableObject> m_base;  // Stand im Dokument, auf dem die Arbeitskopie aufbaut
    QMetaObject::Connection m_follow;
    // Hat sich die Tabelle im Dokument geändert (Eigenschaftsleiste, verknüpfte Datei, Skript), die Arbeitskopie
    // auf den neuen Stand setzen und die eigenen Eingaben darauf übernehmen
    void followDocument();
    NodeId m_target = 0;
    int m_row = 0;
    int m_col = 0;
    int m_anchorRow = 0; // anderes Ende des markierten Bereichs
    int m_anchorCol = 0;
    bool m_contentSelected = false; // Inhalt der aktuellen Zelle markiert (Strg+A)
    bool m_selecting = false;
    bool m_dragging = false;
    QPointF m_start;
    QPointF m_current;
    SnapResult m_snap;
};

} // namespace vek
