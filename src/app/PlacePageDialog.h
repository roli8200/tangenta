#pragma once

#include "Node.h"

#include <QDialog>

#include <memory>

class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;
class QRadioButton;

namespace vek {

class Editor;

// Datei > Seite platzieren …: Quelle wählen («Dieses Dokument» oder eine .vek-Datei), dann die Seite aus einer Liste
// mit Vorschaubildern. Seiten, die sich selbst zeigen würden, sind gesperrt.
class PlacePageDialog : public QDialog {
    Q_OBJECT

public:
    explicit PlacePageDialog(Editor& editor, QWidget* parent = nullptr);
    ~PlacePageDialog() override;

    // Quelle: leer = dieses Dokument
    void setSourceFile(const QString& path);
    QString sourceFile() const;
    // Gewählte Seite (Id der Originalseite in der Quelle), InvalidNodeId = keine
    NodeId pageId() const;
    void selectPage(int index);
    QListWidget* pageList() const { return m_pages; }
    // Warum die Liste leer ist (Datei unlesbar), sonst leer
    QString problem() const { return m_problem; }

private:
    void fillPages();
    void browse();
    void updateButtons();

    Editor& m_editor;
    QRadioButton* m_thisDocument = nullptr;
    QRadioButton* m_otherFile = nullptr;
    QLineEdit* m_path = nullptr;
    QPushButton* m_browse = nullptr;
    QListWidget* m_pages = nullptr;
    QLabel* m_info = nullptr;
    QPushButton* m_ok = nullptr;
    QString m_file;
    QString m_problem;
};

} // namespace vek
