#pragma once

#include "Document.h"

#include <QDialog>

class QComboBox;
class QListWidget;

namespace vek {

// Dialog «Querverweis» (ROKA 02.12.): Ziel (Absatz mit Absatzstil oder Anker) und Form des Verweises
class CrossRefDialog : public QDialog {
    Q_OBJECT
public:
    enum class Form { Page, Text, TextAndPage, SeePage };
    // exclude: Text, der gerade bearbeitet wird (nicht als Ziel)
    CrossRefDialog(const Document& doc, NodeId exclude, QWidget* parent = nullptr);
    // gewähltes Ziel, nullopt = keins
    std::optional<Document::PlacedParagraph> target() const;
    Form form() const;
    QListWidget* list() const { return m_list; }
    QComboBox* formBox() const { return m_form; }

private:
    QList<Document::PlacedParagraph> m_targets;
    QListWidget* m_list = nullptr;
    QComboBox* m_form = nullptr;
};

} // namespace vek
