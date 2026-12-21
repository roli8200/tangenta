#pragma once

#include <QFrame>
#include <QList>
#include <QPointer>
#include <QStringList>

class QBoxLayout;
class QHBoxLayout;
class QLabel;
class QMenu;
class QPushButton;
class QSpinBox;
class QToolButton;

namespace vek {

// Die Etikettenleiste = Abschnitt «Gestalten» (ROKA 21.12.2026): «Daten | Platzhalter», «Feld einfügen ▾», Schalter «Alle | Nur dieses», «Wie die anderen»,
// Gestaltung und die Hinweiszeile. In «Einfach» steht sie über dem Etikett, in den anderen Perspektiven als Abschnitt 3 im Andockfenster «Etiketten».
// Die Navigation ◀ «n von m» ▶ gehört zur Liste (navigationWidget). Sie kennt nur die Anzeige; Befehle meldet sie als Signale, das Hauptfenster führt sie am LabelModel aus.
class LabelStrip : public QFrame {
    Q_OBJECT

public:
    explicit LabelStrip(QWidget* parent = nullptr);
    ~LabelStrip() override;

    struct State {
        int current = 0;          // 0-basiert
        int total = 1;            // Zahl der Etiketten
        int scope = 0;            // 0 Alle, 1 Nur dieses
        bool deviates = false;    // das Etikett hat eigene Werte («Wie die anderen» wirkt)
        bool fieldsAsNames = false; // «Felder als {Name} zeigen»
        bool hasFields = false;   // die Liste hat Spalten, die als Felder vorkommen können
        QString hint;             // nicht modale Zeile unter der Leiste (leer = keine)
        bool hintUndo = false;    // an die Hinweiszeile schliesst «Rückgängig» an (neue Spalte angelegt)
        bool alsoThere = false;   // an die Hinweiszeile schliesst «Auch dort ändern» an
        QStringList designNames;  // Namen der Gestaltungen (mindestens eine)
        QList<int> designLabels;  // Zahl der Etiketten je Gestaltung («Löschen» nur ohne)
        int design = 0;           // Gestaltung des jetzigen Etiketts
        QStringList columns;      // Felder der Liste («Feld einfügen ▾» im Andockfenster)
    };
    void setState(const State& state);
    // Schmal (Andockfenster): eine Karte aus vier Zeilen; sonst eine Zeile über dem Etikett
    void setCompact(bool compact);
    bool compact() const { return m_compact; }

    QToolButton* previousButton() const { return m_prev; }
    QToolButton* nextButton() const { return m_next; }
    QSpinBox* numberBox() const { return m_number; }
    // ◀ «n von m» ▶: die Gruppe sitzt im Abschnitt «Liste» direkt über der Tabelle (das Hauptfenster setzt sie dort ein)
    QWidget* navigationWidget() const { return m_rowA.data(); }
    QPushButton* allButton() const { return m_all; }
    QPushButton* onlyButton() const { return m_only; }
    QPushButton* resetButton() const { return m_reset; }
    QToolButton* fieldButton() const { return m_field; }
    QMenu* fieldMenu() const { return m_fieldMenu; }
    QPushButton* dataButton() const { return m_data; }
    QPushButton* namesButton() const { return m_names; }
    QLabel* hintLabel() const { return m_hint; }
    QToolButton* designButton() const { return m_design; }
    QMenu* designMenu() const { return m_designMenu; }
    QMenu* designDeleteMenu() const { return m_designDelete; }
    QAction* designCopyAction() const { return m_designCopy; }
    QAction* designEmptyAction() const { return m_designEmpty; }
    QAction* designRenameAction() const { return m_designRename; }

signals:
    void goRequested(int row);
    void scopeChanged(int scope);
    void resetRequested();
    // Link «Auch dort ändern» in der Hinweiszeile
    void alsoThereRequested();
    void undoHintRequested();
    void fieldNamesChanged(bool names);
    // «Feld einfügen ▾» (Andockfenster): das Feld mit diesem Spaltennamen ins Etikett setzen
    void fieldRequested(const QString& column);
    // Gestaltung wählen (zum ersten Etikett dieser Gestaltung), neu (Kopie der jetzigen | leer), umbenennen, löschen
    void designChosen(int index);
    void newDesignRequested(bool copy);
    void renameDesignRequested();
    void deleteDesignRequested(int index);

private:
    QBoxLayout* m_outer = nullptr;
    QToolButton* m_prev = nullptr;
    QToolButton* m_next = nullptr;
    QSpinBox* m_number = nullptr;
    QPushButton* m_all = nullptr;
    QPushButton* m_only = nullptr;
    QPushButton* m_reset = nullptr;
    QPushButton* m_data = nullptr;
    QPushButton* m_names = nullptr;
    QLabel* m_hint = nullptr;
    QLabel* m_step = nullptr;
    QToolButton* m_design = nullptr;
    QMenu* m_designMenu = nullptr;
    QMenu* m_designDelete = nullptr;
    QAction* m_designCopy = nullptr;
    QAction* m_designEmpty = nullptr;
    QAction* m_designRename = nullptr;
    QWidget* m_viewRow = nullptr;
    QHBoxLayout* m_navLayout = nullptr;
    QToolButton* m_field = nullptr;
    QMenu* m_fieldMenu = nullptr;
    State m_state;
    bool m_compact = false;
    QPointer<QWidget> m_rowA; // gehört dem Abschnitt «Liste», sobald er dort sitzt (dann kann er vor der Leiste verschwinden)
    QWidget* m_rowB = nullptr;
    bool m_busy = false;
    int m_total = 1;
};

} // namespace vek
