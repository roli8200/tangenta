#pragma once

#include "Page.h"

#include <QDialog>
#include <QList>
#include <QSizeF>

class QCheckBox;
class QDoubleSpinBox;
class QSpinBox;

namespace vek {

class Editor;

// «Spalten und Ränder …» (ROKA 15.12.2026, «Einfach», Teil C): Hilfslinien für Rand und Spalten in einem Schritt,
// mit Vorschau. Rechnet wie Optionen › Hilfslinien › Voreinstellungen › Benutzerdefiniert (Options::presetGuides) und
// ersetzt nur die Hilfslinien einer Voreinstellung; eigene, von Hand gezogene bleiben.
class SimpleColumnsDialog : public QDialog {
    Q_OBJECT

public:
    // Ergebnis von exec(): Accepted = setzen, Removed = Spalten und Ränder entfernen
    enum { Removed = 2 };

    SimpleColumnsDialog(const QSizeF& pageSize, QWidget* parent = nullptr);

    double margin() const;
    void setMargin(double mm);
    int columns() const;
    void setColumns(int count);
    double gutter() const;
    void setGutter(double mm);
    bool allPages() const;
    void setAllPages(bool on);
    // Hilfslinien nach den Feldern (Seitenkoordinaten, als Voreinstellung markiert)
    QList<Guide> guides() const;

    // Hilfslinien setzen (ein Rückgängig-Schritt): bisherige Voreinstellungs-Linien weg, guides auf alle Seiten bzw.
    // nur die aktuelle; blendet die Hilfslinien ein, falls sie aus sind
    static void apply(Editor& editor, const QList<Guide>& guides, bool allPages);
    // Alle Hilfslinien einer Voreinstellung entfernen (eigene bleiben)
    static void remove(Editor& editor);

private:
    void remember() const;

    QSizeF m_page;
    QDoubleSpinBox* m_margin = nullptr;
    QSpinBox* m_columns = nullptr;
    QDoubleSpinBox* m_gutter = nullptr;
    QCheckBox* m_allPages = nullptr;
    QWidget* m_preview = nullptr;
};

} // namespace vek
