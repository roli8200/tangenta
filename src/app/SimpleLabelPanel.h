#pragma once

#include "LabelFill.h"
#include "LabelUi.h"
#include "Output.h"

#include <QFrame>
#include <QHash>
#include <QImage>
#include <QPointer>
#include <QSet>
#include <QWidget>

class QComboBox;
class QGridLayout;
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

// Der Abschnitt «Liste» (früher «Was steht drauf?») rechts neben dem Etikett (ROKA 20.12.2026): eine echte Tabelle mit den Spalten der Liste und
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
    QToolButton* columnButton() const { return m_columns; }
    QPushButton* numbersButton() const { return m_numbers; }
    QPushButton* createListButton() const { return m_createList; }
    QSpinBox* countBox() const { return m_count; }
    QLabel* summaryLabel() const { return m_summary; }
    QFrame* warningLabel() const { return m_warning; }
    LabelSectionHeader* header() const { return m_header; }
    QLabel* emptyLabel() const { return m_empty; }
    // Andockfenster (Fortgeschritten): Kopfzeile klappt auf und zu; sonst (Einfach) immer offen
    void setDockMode(bool dock);
    bool isOpenNow() const;
    void fitButtons();
    // Blätterzeile ◀ n von m ▶ direkt über die Tabelle setzen (die Gruppe gehört der Etikettenleiste, das Panel übernimmt sie)
    void setNavigation(QWidget* navigation);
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
    void openChanged(bool open);
    void addColumnRequested();
    void renameColumnRequested(int column);
    void removeColumnRequested(int column);
    void numbersRequested();
    void rowSelected(int row);
    void pasted(int row, int column, const QList<QStringList>& cells);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
    void showEvent(QShowEvent* e) override;

private:
    void applyOpen();
    void fillItem(int row, int column, const QString& text, bool warn);
    void showColumnMenu(const QPoint& globalPos, int column);

    QStackedWidget* m_stack = nullptr;
    QTableWidget* m_table = nullptr;
    QToolButton* m_import = nullptr;
    QPushButton* m_addRow = nullptr;
    QPushButton* m_delete = nullptr;
    QToolButton* m_columns = nullptr;
    QPushButton* m_numbers = nullptr;
    QPushButton* m_createList = nullptr;
    QSpinBox* m_count = nullptr;
    QLabel* m_summary = nullptr;
    QFrame* m_warning = nullptr;
    QLabel* m_warningText = nullptr;
    LabelSectionHeader* m_header = nullptr;
    QWidget* m_body = nullptr;
    QWidget* m_navHost = nullptr;
    QLabel* m_empty = nullptr;
    bool m_dock = false;
    QStringList m_names;
    bool m_busy = false;
    bool m_inventory = false;
};

// Der Seitenstreifen der Etiketten: die fertigen Bögen mit den echten Daten (Bogen 1, Bogen 2 …). Ein Klick auf ein Etikett führt zu
// ihm, ein Klick auf einen freien Platz legt ein neues Etikett an. Abschnitt 4 «Drucken» folgt dem Ablauf (ROKA 22.12.2026): über der
// Vorschau der angebrochene Bogen («Bogen schon angebrochen?» bzw. «9 Plätze schon benutzt» und «Benutzte Plätze markieren …»), dann
// die Bögen, unten abgesetzt «Probedruck» und «Drucken». Im Markiermodus steht über der Vorschau ein blaues Band mit der Anleitung und
// «Fertig», die Vorschau hat einen blauen Rahmen und ein Klick auf einen Platz des ersten Bogens schaltet «schon benutzt» um (ersetzt
// «Beginnen bei Etikett Nr.»); Drucken und Probedruck warten bis «Fertig». Das jetzige Etikett hat einen Rahmen, Etiketten mit eigenen
// Werten einen Punkt. Die Bögen werden erst gezeichnet, wenn sie sichtbar sind.
class SimpleLabelSheets : public QWidget {
    Q_OBJECT

public:
    explicit SimpleLabelSheets(Canvas& canvas, QWidget* parent = nullptr);
    ~SimpleLabelSheets() override;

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
    LabelSectionHeader* header() const { return m_header; }
    // Abschnitt 1 «Bogen» (Kopfzeile, Bogentext, «Bogen wechseln …»): eigenes Widget, das das Hauptfenster vor die Liste setzt
    QWidget* sheetPart() const { return m_sheetPart.data(); }
    LabelSectionHeader* sheetHeader() const { return m_sheetHeader; }
    QPushButton* changeButton() const { return m_change; }
    // Andockfenster (Fortgeschritten): zuklappbar, «Bogen wechseln …», Knöpfe nebeneinander; sonst (Einfach) schmale Spalte, untereinander
    void setDockMode(bool dock);
    // «Avery Zweckform 3474 · 70 × 37 mm · 24 je Bogen» (Kopfzeile, nur im Andockfenster)
    void setSheetText(const QString& text);
    // Leise Zusammenfassung in der Kopfzeile «Drucken»: «7 Etiketten auf 1 Bogen»
    void setPrintInfo(const QString& text);
    bool isOpenNow() const;
    void fitButtons();
    QPushButton* printButton() const { return m_print; }
    QPushButton* proofButton() const { return m_proof; }
    QLabel* hintLabel() const { return m_hint; }
    // «Benutzte Plätze markieren …» (startet den Markiermodus) und «Fertig» im blauen Band (beendet ihn)
    QPushButton* usedButton() const { return m_usedButton; }
    QPushButton* usedDoneButton() const { return m_usedDone; }
    QWidget* usedRow() const { return m_usedRow; }
    QWidget* usedBand() const { return m_usedBand; }
    QLabel* usedInfoLabel() const { return m_usedInfo; }
    QLabel* usedBandLabel() const { return m_usedBandText; }
    // Markiermodus: Klick schaltet «schon benutzt» um; sonst führt ein Klick zum Etikett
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
    void sheetRequested();
    void openChanged(bool open);

protected:
    void resizeEvent(QResizeEvent* e) override;
    void showEvent(QShowEvent* e) override;

private:
    friend class SheetView;
    void rebuild();
    void applyOpen();
    void updateUsedTexts();

    Canvas& m_canvas;
    QScrollArea* m_scroll = nullptr;
    QWidget* m_host = nullptr;
    QVBoxLayout* m_hostLayout = nullptr;
    QLabel* m_hint = nullptr;
    LabelSectionHeader* m_header = nullptr;
    QPointer<QWidget> m_sheetPart;
    LabelSectionHeader* m_sheetHeader = nullptr;
    QWidget* m_sheetBody = nullptr;
    QWidget* m_body = nullptr;
    QGridLayout* m_buttons = nullptr;
    QPushButton* m_change = nullptr;
    QString m_sheetText;
    QString m_printText;
    QLabel* m_sheetNote = nullptr;
    QLabel* m_printNote = nullptr;
    bool m_dock = false;
    QPushButton* m_usedButton = nullptr;
    QWidget* m_usedRow = nullptr;
    QGridLayout* m_usedGrid = nullptr;
    QLabel* m_usedInfo = nullptr;
    QFrame* m_usedBand = nullptr;
    QGridLayout* m_usedBandGrid = nullptr;
    QLabel* m_usedBandText = nullptr;
    QPushButton* m_usedDone = nullptr;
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
