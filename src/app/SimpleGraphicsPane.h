#pragma once

#include <QHash>
#include <QList>
#include <QPointer>
#include <QString>
#include <QWidget>

class QLabel;
class QScrollArea;
class QStackedWidget;
class QToolButton;
class QVBoxLayout;

namespace vek::simple {

class ElementsRegister;
class TileView;

// «Alle anzeigen» des Abschnitts «Grafiken» (ROKA 15.12.2026): die Themen untereinander (Überschrift, eine Reihe
// Kacheln, «Alle anzeigen ›»), ein Thema mit allen Grafiken in einer rollenden, virtuellen Liste und Stil-Chips
// (Alle, Plastisch, Gezeichnet, Flach), Treffer der Suche im Abschnitt ebenso. Der Kopf des Registers («‹ Elemente»,
// Titel) zeigt im Thema «‹ Grafiken» und den Namen des Themas.
class GraphicsPane : public QWidget {
public:
    GraphicsPane(ElementsRegister& reg, QToolButton* back, QLabel* title, QWidget* parent);

    // Themen (query leer) bzw. Treffer der Suche im Abschnitt
    void showQuery(const QString& query);
    // Ein Thema mit allen Grafiken
    void openSet(const QString& id);
    // Im Thema oder in den Treffern: zurück zu den Themen (true); sonst false (der Kopf führt zur Übersicht)
    bool back();
    // Anderer Abschnitt: Kopf des Registers wieder für alle Abschnitte
    void leave();

    QString currentSet() const { return m_set; }
    QString page() const; // "sets", "set:<id>" oder "results"
    // Stil der Liste: 0 alle, 1 plastisch, 2 gezeichnet, 3 flach
    void setStyleFilter(int style);
    int styleFilter() const { return m_style; }

    // Für das Register (Vorschaubilder) und Tests
    QList<TileView*> views() const;
    TileView* listView() const { return m_list; }
    TileView* setTiles(const QString& id) const { return m_setViews.value(id); }
    QToolButton* showAllButton(const QString& id) const { return m_showAll.value(id); }
    QList<QToolButton*> styleChips() const { return m_chips; }
    QLabel* missingLabel() const { return m_missing; }

private:
    void buildSets();
    void fillList();
    void updateHead();
    QList<int> catalogItems(const QList<int>& graphics) const;

    ElementsRegister& m_reg;
    QPointer<QToolButton> m_back;
    QPointer<QLabel> m_title;
    QStackedWidget* m_stack = nullptr;
    QScrollArea* m_setsPage = nullptr;
    QWidget* m_listPage = nullptr;
    QWidget* m_chipRow = nullptr;
    QLabel* m_count = nullptr;
    QLabel* m_missing = nullptr;
    TileView* m_list = nullptr;
    QList<QToolButton*> m_chips;
    QHash<QString, TileView*> m_setViews;
    QHash<QString, QToolButton*> m_showAll;
    QList<TileView*> m_setOrder;
    bool m_built = false;
    QString m_set;   // offenes Thema
    QString m_query; // Suche im Abschnitt
    int m_style = 0;
};

} // namespace vek::simple
