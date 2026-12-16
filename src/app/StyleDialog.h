#pragma once

#include "StyleSheet.h"

#include <QDialog>

class QButtonGroup;
class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QSpinBox;
class QToolButton;

namespace vek {

class Editor;
class FontBox;

// Dialog «Absatzstil» bzw. «Zeichenstil» (ROKA 03.12., Vorbild Word «Formatvorlage ändern»): Name, Ausgehend von,
// Stil für folgenden Absatz, Schrift, Grösse, Schnitt, Farbe, Zeichenabstand, Ausrichtung, Abstände, Einzüge,
// Aufzählung, Initiale, Hurenkinder/Schusterjungen, rechter Tabulator mit Füllzeichen; Vorschau und Beschreibung.
class StyleDialog : public QDialog {
    Q_OBJECT
public:
    // kind «paragraph» oder «character»; original = Name des bearbeiteten Stils (leer = neuer Stil)
    StyleDialog(const Editor& editor, const QString& kind, const QString& original, const CharFormat& chars,
                const TextParagraph& paragraph, QWidget* parent = nullptr);

    QString name() const;
    QString nextStyle() const; // nur Absatzstile; leer = derselbe
    CharFormat chars() const;
    TextParagraph paragraph() const;
    // für Tests
    QLineEdit* nameEdit() const { return m_name; }
    QDoubleSpinBox* sizeBox() const { return m_size; }
    QDoubleSpinBox* spaceBeforeBox() const { return m_before; }
    QLabel* summaryLabel() const { return m_summary; }
    QComboBox* gridAlignBox() const { return m_gridAlign; }
    // Stil durch das CI gesperrt: alles ausgegraut, nur «Schliessen» (ROKA 07.12.2026)
    bool isCiLocked() const { return m_ciLocked; }
    // Zeilenabstand so, dass eine Zeile genau einen Rasterschritt hoch ist (Knopf «Zeilenabstand = Raster»)
    void fitLineSpacingToGrid();

private:
    void load(const CharFormat& chars, const TextParagraph& paragraph);
    void updatePreview();
    QString summary() const;

    const Editor& m_editor;
    QString m_kind;
    QString m_original;
    std::optional<Color> m_color;
    QString m_colorStyle; // Farbstil der Schriftfarbe (Verweis), leer = Farbe als Wert
    QLineEdit* m_name = nullptr;
    QComboBox* m_basedOn = nullptr;
    QComboBox* m_next = nullptr;
    FontBox* m_font = nullptr;
    QDoubleSpinBox* m_size = nullptr;
    QToolButton* m_bold = nullptr;
    QToolButton* m_italic = nullptr;
    QToolButton* m_underline = nullptr;
    QToolButton* m_colorButton = nullptr;
    QCheckBox* m_objectColor = nullptr;
    QDoubleSpinBox* m_tracking = nullptr;
    QButtonGroup* m_align = nullptr;
    QButtonGroup* m_spacingPreset = nullptr;
    QDoubleSpinBox* m_lineSpacing = nullptr;
    QDoubleSpinBox* m_before = nullptr;
    QDoubleSpinBox* m_after = nullptr;
    QDoubleSpinBox* m_left = nullptr;
    QDoubleSpinBox* m_right = nullptr;
    QDoubleSpinBox* m_first = nullptr;
    QCheckBox* m_bullet = nullptr;
    QSpinBox* m_dropCap = nullptr;
    QCheckBox* m_keep = nullptr;
    QSpinBox* m_keepLines = nullptr;
    QCheckBox* m_rightTab = nullptr;
    QComboBox* m_leader = nullptr;
    QComboBox* m_gridAlign = nullptr;
    QLabel* m_gridHint = nullptr;
    void updateGridHint();
    QLabel* m_preview = nullptr;
    QLabel* m_summary = nullptr;
    TextParagraph m_rest; // Felder ohne eigenes Bedienelement (Tabulatoren, Anker …)
    bool m_ciLocked = false;
};

} // namespace vek
