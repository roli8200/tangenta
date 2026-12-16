#pragma once

#include "CiCascade.h"
#include "Project.h"

#include <QTreeWidget>
#include <QWidget>

#include <optional>

class QLabel;
class QListWidget;
class QToolButton;

namespace vek {

class Canvas;
class Editor;

// Baum der CI-Elemente: Logos lassen sich auf die Zeichenfläche ziehen (Objekte wie aus der Zwischenablage),
// Farben auf ein Objekt (füllt es)
class CiElementTree final : public QTreeWidget {
    Q_OBJECT
public:
    explicit CiElementTree(QWidget* parent = nullptr);

protected:
    QStringList mimeTypes() const override;
    QMimeData* mimeData(const QList<QTreeWidgetItem*>& items) const override;
};

// Andockfenster «Projekt/CI» (ROKA 07.12.2026): oben das offene Projekt mit seinen Dokumenten, darunter das CI des
// aktiven Dokuments (bzw. des Projekts) mit allen Elementen, ihrer Herkunft und dem Schloss. Doppelklick verwendet
// ein Element: Farbe füllt die Auswahl, Stil weist zu, Textvariable kommt an die Schreibmarke, Logo mitten auf die
// Seite (oder hineinziehen), Vorlage öffnet ein neues Dokument im Projekt.
class ProjectDocker final : public QWidget {
    Q_OBJECT
public:
    ProjectDocker(Editor& editor, Canvas& canvas, QWidget* parent = nullptr);

    void setProject(const std::optional<project::Project>& project, const ci::Resolved& projectCi = {});
    const std::optional<project::Project>& project() const { return m_project; }
    void refresh();

    // Für Tests
    QTreeWidget* elements() const { return m_elements; }
    QListWidget* documents() const { return m_documents; }
    QLabel* ciLabel() const { return m_ciLabel; }
    // Element in der Baumansicht (Art und Name), nullptr = keines
    QTreeWidgetItem* itemFor(ci::Kind kind, const QString& name) const;
    void useItem(QTreeWidgetItem* item);

signals:
    void newProjectRequested();
    void openProjectRequested();
    void closeProjectRequested();
    void newDocumentRequested();
    void openDocumentRequested(const QString& path);
    void templateRequested(const QString& path);
    void linkCiRequested();
    void ciEditorRequested();
    void checkRequested();
    void message(const QString& text);

private:
    Editor& m_editor;
    Canvas& m_canvas;
    std::optional<project::Project> m_project;
    ci::Resolved m_projectCi;
    QLabel* m_projectLabel = nullptr;
    QListWidget* m_documents = nullptr;
    QToolButton* m_newDocument = nullptr;
    QToolButton* m_closeProject = nullptr;
    QLabel* m_ciLabel = nullptr;
    CiElementTree* m_elements = nullptr;
    QToolButton* m_check = nullptr;
};

} // namespace vek
