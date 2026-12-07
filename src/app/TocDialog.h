#pragma once

#include <QDialog>
#include <QJsonObject>
#include <QStringList>

class QCheckBox;
class QComboBox;
class QLineEdit;
class QTableWidget;

namespace vek {

// Dialog «Inhaltsverzeichnis» (ROKA 02.12.): welche Absatzstile auf welcher Ebene, Titel, Füllzeichen, Seitenzahlen.
// Liefert die Einstellungen für Editor::insertTableOfContents / updateTableOfContents.
class TocDialog : public QDialog {
    Q_OBJECT
public:
    TocDialog(const QStringList& paragraphStyles, const QJsonObject& current, QWidget* parent = nullptr);
    QJsonObject settings() const;
    QTableWidget* styleTable() const { return m_styles; }

private:
    QTableWidget* m_styles = nullptr;
    QLineEdit* m_title = nullptr;
    QComboBox* m_leader = nullptr;
    QCheckBox* m_pages = nullptr;
};

} // namespace vek
