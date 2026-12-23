#pragma once

#include <QFrame>
#include <QList>
#include <QPointer>
#include <QStringList>

class QBoxLayout;
class QGridLayout;
class QHBoxLayout;
class QLabel;
class QMenu;
class QPushButton;
class QRadioButton;
class QSpinBox;
class QToolButton;

namespace vek {

// Abschnitt 3 «Gestalten» der Etiketten (ROKA 21.12.2026, neu gezeichnet 23.12.2026), im Andockfenster «Etiketten» bzw. im Register
// «Etiketten» von «Einfach»: eine Werkzeugzeile «Feld einfügen» (Menü) | «Wie die anderen», darunter die Eigenschaftszeilen Anzeige
// (◉ Daten ○ Platzhalter), Gilt für (◉ Alle ○ Nur dieses) und Gestaltung (Auswahl wie ein Kombinationsfeld) auf einer Fluchtlinie, dazu die
// Hinweiszeile. Die Navigation ‹ «n von m» › gehört zur Liste (navigationWidget). Sie kennt nur die Anzeige; Befehle meldet sie als Signale,
// das Hauptfenster führt sie am LabelModel aus.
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

    QToolButton* previousButton() const { return m_prev; }
    QToolButton* nextButton() const { return m_next; }
    QSpinBox* numberBox() const { return m_number; }
    // ‹ «n von m» ›: die Gruppe sitzt in der Werkzeugzeile des Abschnitts «Liste» direkt über der Tabelle (das Hauptfenster setzt sie dort ein)
    QWidget* navigationWidget() const { return m_rowA.data(); }
    QRadioButton* allButton() const { return m_all; }
    QRadioButton* onlyButton() const { return m_only; }
    QToolButton* resetButton() const { return m_reset; }
    QToolButton* fieldButton() const { return m_field; }
    QMenu* fieldMenu() const { return m_fieldMenu; }
    QRadioButton* dataButton() const { return m_data; }
    QRadioButton* namesButton() const { return m_names; }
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
    // Eigenschaftszeilen: der Kreis des ersten Optionsfelds steht genau auf der Linie der Auswahl «Gestaltung» (der Stil rückt ihn ein)
    void alignOptions();
    void arrange();
    QBoxLayout* m_outer = nullptr;
    QToolButton* m_prev = nullptr;
    QToolButton* m_next = nullptr;
    QSpinBox* m_number = nullptr;
    QRadioButton* m_all = nullptr;
    QRadioButton* m_only = nullptr;
    QToolButton* m_reset = nullptr;
    QRadioButton* m_data = nullptr;
    QRadioButton* m_names = nullptr;
    QLabel* m_hint = nullptr;
    QLabel* m_viewLabel = nullptr;
    QLabel* m_scopeLabel = nullptr;
    QLabel* m_designLabel = nullptr;
    QWidget* m_separator = nullptr;
    QToolButton* m_design = nullptr;
    QMenu* m_designMenu = nullptr;
    QMenu* m_designDelete = nullptr;
    QAction* m_designCopy = nullptr;
    QAction* m_designEmpty = nullptr;
    QAction* m_designRename = nullptr;
    QHBoxLayout* m_navLayout = nullptr;
    QToolButton* m_field = nullptr;
    QMenu* m_fieldMenu = nullptr;
    State m_state;
    QPointer<QWidget> m_rowA; // gehört dem Abschnitt «Liste», sobald er dort sitzt (dann kann er vor der Leiste verschwinden)
    bool m_busy = false;
    int m_total = 1;
};

} // namespace vek
