#pragma once

#include <QToolBar>

#include <functional>

class QAction;
class QLabel;
class QToolButton;

namespace vek {

class Editor;

// Obere Leiste der Perspektive «Einfach» (ROKA 14.12.2026, Etappe B2), unter der Menüleiste: «Startseite», Rückgängig,
// Wiederholen, Name und Format des Dokuments («A3 Hochformat · 297 × 420 mm», laufend nachgeführt), «Grösse ändern …»
// und rechts der Akzentknopf «Herunterladen». Gehört nur zu «Einfach» (PerspectiveManager::registerWidget).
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
    QToolButton* resizeButton() const { return m_resize; }
    QToolButton* downloadButton() const { return m_download; }
    // «Suchen»: Befehlssuche (Teil C, ROKA 15.12.2026)
    QToolButton* searchButton() const { return m_search; }
    QLabel* nameLabel() const { return m_name; }
    QLabel* formatLabel() const { return m_format; }

signals:
    void startPageRequested(bool show);
    void resizeRequested();
    void downloadRequested();
    void searchRequested();

private:
    Editor& m_editor;
    std::function<QString()> m_nameProvider;
    QToolButton* m_start = nullptr;
    QToolButton* m_undo = nullptr;
    QToolButton* m_redo = nullptr;
    QToolButton* m_resize = nullptr;
    QToolButton* m_download = nullptr;
    QToolButton* m_search = nullptr;
    QLabel* m_name = nullptr;
    QLabel* m_format = nullptr;
};

} // namespace vek
