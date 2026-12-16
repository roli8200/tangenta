#pragma once

#include "Perspective.h"

#include <QDialog>

#include <array>

class QCheckBox;
class QLabel;
class QPushButton;

namespace vek {

// Frage beim Anlegen und Öffnen (ROKA 14.12.2026): «Wie möchten Sie an «<Name>» arbeiten?» mit zwei grossen Knöpfen
// «Einfach» und «Fortgeschritten» (Fokus auf der aktuellen Perspektive), dem Hinweis, wo man später wechselt, und
// «Nicht mehr fragen». Ein Klick wählt und schliesst; Esc behält die aktuelle Perspektive.
// Für Umsteiger (ROKA 15.12.2026): darunter ein kleiner Verweis «Sie kommen von Adobe Illustrator oder InDesign? …», der
// die beiden Perspektiven für Umsteiger als kleinere Knöpfe aufklappt (offen, wenn eine davon die aktuelle ist).
class PerspectiveDialog : public QDialog {
    Q_OBJECT

public:
    PerspectiveDialog(const QString& documentName, Perspective current, QWidget* parent = nullptr);

    Perspective choice() const { return m_choice; }
    bool dontAskAgain() const;
    QPushButton* button(Perspective p) const { return m_buttons[std::size_t(p)]; }
    QCheckBox* dontAskBox() const { return m_dontAsk; }
    // Verweis auf die Perspektiven für Umsteiger und das Aufklappen (wie ein Klick darauf)
    QLabel* switchersLink() const { return m_switchersLink; }
    void showSwitchers();
    bool switchersShown() const;

private:
    Perspective m_choice;
    std::array<QPushButton*, 4> m_buttons{};
    QLabel* m_switchersLink = nullptr;
    QWidget* m_switchers = nullptr;
    QCheckBox* m_dontAsk = nullptr;
};

} // namespace vek
