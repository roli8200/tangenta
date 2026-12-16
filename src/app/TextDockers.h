#pragma once

#include <QWidget>

class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QListWidget;
class QPushButton;
class QCheckBox;
class QSpinBox;

namespace vek {

class Canvas;
class Editor;
struct TextParagraph;
struct StyleSheet;

// Andockfenster "Texteigenschaften": Zeichenabstand, Zeilenabstand, Abstand vor/nach Absätzen,
// Einzüge, Spalten im Mengentextrahmen und Textumfluss der gewählten Objekte. Beim Bearbeiten
// im Textwerkzeug wirkt es auf die markierten Absätze bzw. Zeichen, sonst auf ganze Texte.
class TextPropertiesDocker final : public QWidget {
    Q_OBJECT

public:
    TextPropertiesDocker(Editor& editor, Canvas& canvas, QWidget* parent = nullptr);

    QDoubleSpinBox* tracking() const { return m_tracking; }
    QDoubleSpinBox* lineSpacing() const { return m_lineSpacing; }
    QDoubleSpinBox* spaceBefore() const { return m_before; }
    QDoubleSpinBox* spaceAfter() const { return m_after; }
    QDoubleSpinBox* indentLeft() const { return m_left; }
    QDoubleSpinBox* indentRight() const { return m_right; }
    QDoubleSpinBox* indentFirst() const { return m_first; }
    QSpinBox* columns() const { return m_columns; }
    QDoubleSpinBox* gutter() const { return m_gutter; }
    QComboBox* wrapMode() const { return m_wrap; }
    QDoubleSpinBox* wrapOffset() const { return m_wrapOffset; }

private:
    void refresh();
    void applyParagraph(const std::function<void(TextParagraph&)>& fn, const QString& label);
    void applyTracking();
    void applyColumns();
    void applyWrap();

    Editor& m_editor;
    Canvas& m_canvas;
    bool m_updating = false;
    QDoubleSpinBox* m_tracking = nullptr;
    QDoubleSpinBox* m_lineSpacing = nullptr;
    QDoubleSpinBox* m_before = nullptr;
    QDoubleSpinBox* m_after = nullptr;
    QDoubleSpinBox* m_left = nullptr;
    QDoubleSpinBox* m_right = nullptr;
    QDoubleSpinBox* m_first = nullptr;
    QCheckBox* m_keep = nullptr;
    QSpinBox* m_keepLines = nullptr;
    QCheckBox* m_rightTab = nullptr;
    QComboBox* m_gridAlign = nullptr;
    QComboBox* m_leader = nullptr;
    QSpinBox* m_columns = nullptr;
    QDoubleSpinBox* m_gutter = nullptr;
    QComboBox* m_wrap = nullptr;
    QDoubleSpinBox* m_wrapOffset = nullptr;
    QWidget* m_textGroup = nullptr;
    QWidget* m_frameGroup = nullptr;
};

// Absatz- bzw. Zeichenstil im Textwerkzeug zuweisen: auf die Absätze an der Schreibmarke bzw. die markierten Zeichen.
// false, wenn gerade kein Text bearbeitet wird (dann gilt der Stil für die gewählten Objekte)
bool applyTextStyleAtCursor(Canvas& canvas, const StyleSheet& sheet, const QString& kind, const QString& name);

// Andockfenster "Stile": Absatz-, Zeichen-, Objekt- und Farbstile anlegen (aus der Auswahl),
// zuweisen (Doppelklick), neu festlegen, umbenennen und löschen. Ändert sich ein Stil, folgen
// alle Objekte, die ihn verwenden.
class StylesDocker final : public QWidget {
    Q_OBJECT

public:
    StylesDocker(Editor& editor, Canvas& canvas, QWidget* parent = nullptr);

    // "paragraph", "character", "object", "color"
    QString kind() const;
    void setKind(const QString& kind);
    QListWidget* list() const { return m_list; }
    // Ohne Rückfrage (für Tests und Skripte)
    bool createFromSelection(const QString& name);
    void applyCurrent(bool fill = true);

private:
    void refresh();
    QString currentName() const;
    void create();
    void edit();
    bool editTextStyle(const QString& original);
    void redefine();
    void rename();
    void remove();

    Editor& m_editor;
    Canvas& m_canvas;
    QComboBox* m_kind = nullptr;
    QListWidget* m_list = nullptr;
    QPushButton* m_new = nullptr;
    QPushButton* m_redefine = nullptr;
    QPushButton* m_apply = nullptr;
    QPushButton* m_applyStroke = nullptr;
    QPushButton* m_edit = nullptr;
    QPushButton* m_rename = nullptr;
    QPushButton* m_delete = nullptr;
    QLabel* m_hint = nullptr;
};

} // namespace vek
