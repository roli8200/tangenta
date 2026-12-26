#pragma once

#include <QStringList>
#include <QToolBar>

#include <functional>

class QAction;
class QLabel;
class QMenu;
class QToolButton;

namespace vek {

class Editor;

// Obere Leiste der Perspektive «Einfach» (ROKA 14.12.2026, Etappe B2), unter der Menüleiste: «Startseite», Rückgängig,
// Wiederholen, Name und Format des Dokuments («A3 Hochformat · 297 × 420 mm», laufend nachgeführt), «Grösse ändern …»
// und rechts «Suchen» (Herunterladen: Datei › Herunterladen …). Gehört nur zu «Einfach» (PerspectiveManager::registerWidget).
class SimpleTopBar : public QToolBar {
    Q_OBJECT

public:
    SimpleTopBar(Editor& editor, QAction* undo, QAction* redo, QWidget* parent = nullptr);

    // Name des Dokuments (Hauptfenster: documentBaseName)
    void setNameProvider(std::function<QString()> name);
    // Name und Format neu anzeigen (auch von selbst bei jeder Änderung des Dokuments)
    void refresh();
    // «Startseite» gedrückt zeigen, solange die Startseite offen ist
    void setStartPageShown(bool shown);

    QToolButton* startButton() const { return m_start; }
    QToolButton* undoButton() const { return m_undo; }
    QToolButton* redoButton() const { return m_redo; }
    // Werkzeuge (ROKA 26.12.2026): «Auswählen» (markieren, verschieben, Grösse, drehen, dehnen) und «Pfad bearbeiten»
    // (Punkte und Kurven, das Formwerkzeug F10); lösen die Werkzeug-Befehle des Hauptfensters aus und zeigen das aktive
    void setToolActions(QAction* pick, QAction* shape);
    QToolButton* pickToolButton() const { return m_pickTool; }
    QToolButton* shapeToolButton() const { return m_shapeTool; }
    QToolButton* resizeButton() const { return m_resize; }
    // «Etikettenbogen …»: nur in einem Etikettendokument sichtbar
    QToolButton* labelSheetButton() const { return m_labelSheet; }
    // Etiketten (ROKA 20.12.2026): «Platzhalter | Daten» über dem Etikett und «Feld einfügen ▾» (nur mit Liste sichtbar);
    // columns = Spalten der Liste (leer = ohne Liste)
    QToolButton* labelFieldButton() const { return m_fieldsButton; }
    void setLabelColumns(const QStringList& columns, bool dataView);
    // «Suchen»: Befehlssuche (Teil C, ROKA 15.12.2026)
    QToolButton* searchButton() const { return m_search; }
    // Zahnrad ganz rechts: Optionen (ROKA 20.12.2026)
    QToolButton* optionsButton() const { return m_options; }
    QLabel* nameLabel() const { return m_name; }
    QLabel* formatLabel() const { return m_format; }

signals:
    void startPageRequested(bool show);
    void resizeRequested();
    void labelSheetRequested();
    void labelFieldRequested(const QString& column); // «Feld einfügen»
    void searchRequested();
    void optionsRequested();

private:
    Editor& m_editor;
    std::function<QString()> m_nameProvider;
    QToolButton* m_start = nullptr;
    QToolButton* m_undo = nullptr;
    QToolButton* m_redo = nullptr;
    QToolButton* m_pickTool = nullptr;
    QToolButton* m_shapeTool = nullptr;
    QToolButton* m_resize = nullptr;
    QToolButton* m_labelSheet = nullptr;
    QToolButton* m_fieldsButton = nullptr;
    QMenu* m_fieldsMenu = nullptr;
    QList<QWidget*> m_labelWidgets;
    QToolButton* m_search = nullptr;
    QToolButton* m_options = nullptr;
    QLabel* m_name = nullptr;
    QLabel* m_format = nullptr;
};

} // namespace vek
