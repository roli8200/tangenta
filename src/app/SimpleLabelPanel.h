#pragma once

#include "LabelFill.h"
#include "Output.h"

#include <QFrame>
#include <QHash>
#include <QImage>
#include <QPointer>
#include <QSet>
#include <QWidget>

class QComboBox;
class QLabel;
class QMenu;
class QPushButton;
class QScrollArea;
class QSpinBox;
class QStackedWidget;
class QTableWidget;
class QTimer;
class QToolButton;
class QVBoxLayout;

namespace vek {

class Canvas;

// Die Liste «Was steht drauf?» rechts neben dem Etikett (ROKA 20.12.2026): eine echte Tabelle mit den Spalten der Liste und
// «Anzahl». Sie kennt nur die Anzeige; Änderungen meldet sie als Signale, das Hauptfenster schreibt sie ins Dokument
// (doc/label/table, ein Rückgängig-Schritt je Änderung). Ohne Liste (Absender) zeigt sie «Dasselbe Etikett auf allen Plätzen»
// mit der Anzahl und «Liste anlegen».
class SimpleLabelPanel : public QWidget {
    Q_OBJECT

public:
    explicit SimpleLabelPanel(QWidget* parent = nullptr);

    // Zustand zeigen: hasList = Liste vorhanden; tooLong = Zeilen (Nummern der Liste), die auch verkleinert nicht passen;
    // singleCount = Anzahl ohne Liste (0 = ganzer Bogen); inventory = «Nummern erzeugen …» gleich sichtbar; summary = Zeile unten
    struct State {
        bool hasList = false;
        labelfill::Table table;
        QList<int> tooLong;
        QStringList orphans; // Platzhalter im Etikett ohne Spalte in der Liste
        int singleCount = 0;
        bool inventory = false;
        QString summary;
        int currentRow = -1;
        // Spalten mit festem Text auf dem Etikett (Textspalten): Text der Gestaltung. Eine leere Zelle gilt als «wie alle» und zeigt ihn grau.
        // Zeile -> (Spalte -> Text): jede Zeile erbt aus der Gestaltung, zu der sie gehört
        QHash<int, QHash<int, QString>> inherited;
    };
    void setState(const State& state);

    QTableWidget* table() const { return m_table; }
    QToolButton* importButton() const { return m_import; }
    QPushButton* addRowButton() const { return m_addRow; }
    QPushButton* deleteButton() const { return m_delete; }
    QToolButton* fieldButton() const { return m_field; }
    QToolButton* columnButton() const { return m_columns; }
    QPushButton* numbersButton() const { return m_numbers; }
    QPushButton* createListButton() const { return m_createList; }
    QSpinBox* countBox() const { return m_count; }
    QLabel* summaryLabel() const { return m_summary; }
    QFrame* warningLabel() const { return m_warning; }
    // Zeilen der Auswahl (Nummern der Liste, aufsteigend)
    QList<int> selectedRows() const;
    // Spalte «Anzahl»: Text einer Zahl, «ganzer Bogen» = 0; -1 = ungültig
    static int parseCount(const QString& text);
    static QString countText(int count);

signals:
    void importRequested();
    void createListRequested();
    void addRowRequested();
    void deleteRowsRequested(const QList<int>& rows);
    void cellEdited(int row, int column, const QString& text);
    void countEdited(int row, int count);
    void singleCountChanged(int count); // ohne Liste
    void insertFieldRequested(const QString& column);
    void addColumnRequested();
    void renameColumnRequested(int column);
    void removeColumnRequested(int column);
    void numbersRequested();
    void rowSelected(int row);
    void pasted(int row, int column, const QList<QStringList>& cells);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void rebuildFieldMenu();
    void fillItem(int row, int column, const QString& text, bool warn);
    void showColumnMenu(const QPoint& globalPos, int column);

    QStackedWidget* m_stack = nullptr;
    QTableWidget* m_table = nullptr;
    QToolButton* m_import = nullptr;
    QPushButton* m_addRow = nullptr;
    QPushButton* m_delete = nullptr;
    QToolButton* m_field = nullptr;
    QToolButton* m_columns = nullptr;
    QPushButton* m_numbers = nullptr;
    QPushButton* m_createList = nullptr;
    QSpinBox* m_count = nullptr;
    QLabel* m_summary = nullptr;
    QFrame* m_warning = nullptr;
    QLabel* m_warningText = nullptr;
    QMenu* m_fieldMenu = nullptr;
    QStringList m_names;
    bool m_busy = false;
    bool m_inventory = false;
};

// Der Seitenstreifen der Etiketten: die fertigen Bögen mit den echten Daten (Bogen 1, Bogen 2 …). Ein Klick auf ein Etikett führt zu
// ihm, ein Klick auf einen freien Platz legt ein neues Etikett an; mit «Benutzte Plätze …» (Markiermodus, «Fertig») schaltet ein Klick
// auf einen Platz des ersten Bogens «schon benutzt» um (ersetzt «Beginnen bei Etikett Nr.»). Das jetzige Etikett hat einen Rahmen,
// Etiketten mit eigenen Werten einen Punkt. Drucken und Probedruck darunter. Die Bögen werden erst gezeichnet, wenn sie sichtbar sind.
class SimpleLabelSheets : public QWidget {
    Q_OBJECT

public:
    explicit SimpleLabelSheets(Canvas& canvas, QWidget* parent = nullptr);

    // Bögen neu berechnen (verzögert, nach einer Änderung); gleich = sofort
    void refresh(bool now = false);
    int sheetCount() const { return m_sheets; }
    // Plätze des ersten Bogens, die als benutzt gelten (0-basiert)
    QSet<int> usedSlots() const { return m_used; }
    // Platz des ersten Bogens umschalten (Klick im Bogen); meldet slotToggled
    void toggleSlot(int slot);
    // Platz eines Klicks (Bogen, Punkt im Widget) – für Tests: Mitte des Platzes
    QPoint slotCenter(int sheet, int slot) const;
    QWidget* sheetWidget(int sheet) const;
    QPushButton* printButton() const { return m_print; }
    QPushButton* proofButton() const { return m_proof; }
    QLabel* hintLabel() const { return m_hint; }
    QPushButton* usedButton() const { return m_usedButton; }
    // Markiermodus «Benutzte Plätze …»: Klick schaltet «schon benutzt» um; sonst führt ein Klick zum Etikett
    bool usedMode() const { return m_usedMode; }
    void setUsedMode(bool on);
    // Zeile (Etikett) auf einem Platz eines Bogens (-1 = leer oder benutzt) und Zeile des jetzigen Etiketts
    int rowAtSlot(int sheet, int slot) const;
    int currentRow() const { return m_currentRow; }
    bool rowDeviates(int row) const { return m_deviating.contains(row); }
    // Bogen als Bild (Tests und Bildschirmfotos)
    QImage renderSheet(int sheet, int width);

signals:
    void slotToggled(int slot);
    void labelClicked(int row);   // Klick auf ein Etikett im Bogen
    void freeSlotClicked();       // Klick auf einen freien Platz: neues Etikett
    void printRequested();
    void proofRequested();

protected:
    void resizeEvent(QResizeEvent* e) override;

private:
    friend class SheetView;
    void rebuild();

    Canvas& m_canvas;
    QScrollArea* m_scroll = nullptr;
    QWidget* m_host = nullptr;
    QVBoxLayout* m_hostLayout = nullptr;
    QLabel* m_hint = nullptr;
    QPushButton* m_usedButton = nullptr;
    QPushButton* m_print = nullptr;
    QPushButton* m_proof = nullptr;
    QTimer* m_timer = nullptr;
    std::shared_ptr<output::Imposition> m_imposition;
    QSet<int> m_used;
    bool m_usedMode = false;
    int m_currentRow = -1;
    QSet<int> m_deviating;          // Zeilen mit eigenen Werten (Punkt)
    QList<QHash<int, int>> m_slotRows; // je Bogen: Platz -> Zeile
    QList<QWidget*> m_views; // die Ansichten der Bögen (SheetView)
    int m_sheets = 0;
};

// Kopf des Andockfensters «Etiketten» in «Fortgeschritten» (ROKA 21.12.2026): was in «Einfach» die obere Leiste übernimmt, als Ablauf
// 1 Bogen, 2 Liste, 3 Gestalten, 4 Drucken. Er kennt nur die Anzeige; die Befehle meldet er als Signale.
class SimpleLabelDockHeader : public QWidget {
    Q_OBJECT

public:
    explicit SimpleLabelDockHeader(QWidget* parent = nullptr);

    // «Avery Zweckform 3474 · 70 × 37 mm · 24 je Bogen»
    void setSheetText(const QString& text);
    // Spalten der Liste (leer = noch keine Liste: Platzhalter und Felder gesperrt) und Ansicht
    void setColumns(const QStringList& columns, bool dataView);
    void setAddressCount(int rows);

    QLabel* sheetLabel() const { return m_sheet; }
    QPushButton* sheetButton() const { return m_sheetButton; }
    QPushButton* importButton() const { return m_import; }
    QPushButton* fieldButton() const { return m_field; }
    QPushButton* proofButton() const { return m_proof; }
    QPushButton* printButton() const { return m_print; }

signals:
    void sheetRequested();
    void importRequested();
    void fieldRequested(const QString& column);
    void proofRequested();
    void printRequested();

private:
    QLabel* m_sheet = nullptr;
    QLabel* m_count = nullptr;
    QPushButton* m_sheetButton = nullptr;
    QPushButton* m_import = nullptr;
    QPushButton* m_field = nullptr;
    QPushButton* m_proof = nullptr;
    QPushButton* m_print = nullptr;
    QMenu* m_fieldMenu = nullptr;
};

// Hinweisband unter der oberen Leiste, über dem Etikett: einmal je Dokument nach dem Import, schliessbar
class SimpleLabelBand : public QFrame {
    Q_OBJECT

public:
    explicit SimpleLabelBand(QWidget* parent);
    QPushButton* closeButton() const { return m_close; }
    QLabel* textLabel() const { return m_text; }

signals:
    void closed();

private:
    QLabel* m_text = nullptr;
    QPushButton* m_close = nullptr;
};

} // namespace vek
