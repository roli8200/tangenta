#pragma once

#include "Labels.h"

#include <QDialog>
#include <QWidget>

#include <functional>
#include <optional>

class QCheckBox;
class QComboBox;
class QDialogButtonBox;
class QDoubleSpinBox;
class QFormLayout;
class QLabel;
class QLineEdit;
class QSpinBox;
class QTreeWidget;
class QTreeWidgetItem;

namespace vek {

class ExpressionSpinBox;

// Bogen mit allen Etiketten in ihrer Form (Ecken, Kreise, CD-Loch); die ersten usedSlots Plätze erscheinen als schon benutzt
class LabelSheetPreview : public QWidget {
    Q_OBJECT

public:
    explicit LabelSheetPreview(QWidget* parent = nullptr);
    void setStock(const LabelStock& stock);
    void setUsedSlots(int count);
    // Ein Etikett im Bogen hervorheben (-1 = keines)
    void setHighlight(int slot);
    QSize sizeHint() const override { return {190, 260}; }
    // Bogen in ein Bild zeichnen (auch für Tests und Bildschirmfotos)
    static QImage render(const LabelStock& stock, const QSize& size, int usedSlots = 0, int highlight = -1);

protected:
    void paintEvent(QPaintEvent*) override;

private:
    LabelStock m_stock;
    int m_used = 0;
    int m_highlight = -1;
};

// Baum der Etikettenarten (Eigene Etiketten, dann Hersteller und Produkte) mit Suchfeld; bleibt auch mit
// tausenden Einträgen flüssig (zugeklappt, Suchtreffer aufgeklappt)
class LabelCatalogWidget : public QWidget {
    Q_OBJECT

public:
    explicit LabelCatalogWidget(QWidget* parent = nullptr, bool withSearch = true);
    // Eigene Etiketten neu lesen
    void reload();
    void setFilter(const QString& query);
    // Eintrag wählen und zeigen, ohne stockChosen zu senden
    void setCurrent(const QString& fullName);
    QTreeWidget* tree() const { return m_tree; }
    QLineEdit* searchEdit() const { return m_search; }
    // Zahl der sichtbaren Produkte
    int visibleCount() const { return m_visible; }

signals:
    void stockChosen(const vek::LabelStock& stock);
    void stockActivated(const vek::LabelStock& stock);

private:
    void applyFilter();
    LabelStock stockOf(QTreeWidgetItem* item) const;

    QLineEdit* m_search = nullptr;
    QTreeWidget* m_tree = nullptr;
    QList<LabelStock> m_stocks;
    QList<QTreeWidgetItem*> m_makers;
    QList<QTreeWidgetItem*> m_items;
    QString m_query;
    QString m_currentName;
    int m_visible = 0;
    bool m_quiet = false;
};

// Dialog «Etikett anpassen»: Bogen, Raster, Form, Ränder und Abstände mit Vorschau und Prüfung; eigene Etiketten
class LabelStockDialog : public QDialog {
    Q_OBJECT

public:
    explicit LabelStockDialog(const LabelStock& stock, QWidget* parent = nullptr);
    LabelStock stock() const { return m_s; }
    // Eigene Etiketten wurden gespeichert oder gelöscht (der Baum muss sie neu lesen)
    bool customChanged() const { return m_customChanged; }
    LabelSheetPreview* preview() const { return m_preview; }

private:
    void recalc();
    void updateModeFields();
    void saveCustom();
    void removeCustom();
    ExpressionSpinBox* spin(double value, double max, int decimals, const QString& name);

    LabelStock m_s;
    bool m_busy = false;
    bool m_customChanged = false;
    QFormLayout* m_form = nullptr;
    QComboBox* m_sheet = nullptr;
    ExpressionSpinBox* m_sheetW = nullptr;
    ExpressionSpinBox* m_sheetH = nullptr;
    QComboBox* m_shape = nullptr;
    ExpressionSpinBox* m_w = nullptr;
    ExpressionSpinBox* m_h = nullptr;
    ExpressionSpinBox* m_diameter = nullptr;
    ExpressionSpinBox* m_hole = nullptr;
    ExpressionSpinBox* m_corner = nullptr;
    QSpinBox* m_cols = nullptr;
    QSpinBox* m_rows = nullptr;
    ExpressionSpinBox* m_left = nullptr;
    ExpressionSpinBox* m_right = nullptr;
    ExpressionSpinBox* m_top = nullptr;
    ExpressionSpinBox* m_bottom = nullptr;
    ExpressionSpinBox* m_hGap = nullptr;
    ExpressionSpinBox* m_vGap = nullptr;
    QCheckBox* m_equal = nullptr;
    QCheckBox* m_autoMargins = nullptr;
    QCheckBox* m_autoGap = nullptr;
    LabelSheetPreview* m_preview = nullptr;
    QLabel* m_problem = nullptr;
    QDialogButtonBox* m_box = nullptr;
    QPushButton* m_save = nullptr;
    QPushButton* m_remove = nullptr;
};

// Seite «Dokument › Etikett» der Optionen: Baum mit Suche, Vorschau, «Etikett anpassen …» und «Beim Drucken».
// Liest und schreibt die Werte über Funktionen (die noch nicht übernommenen Eingaben des Optionsfensters)
class LabelOptionsPanel : public QWidget {
    Q_OBJECT

public:
    using Getter = std::function<QVariant(const QString&)>;
    using Setter = std::function<void(const QString&, const QVariant&)>;
    LabelOptionsPanel(const Getter& get, const Setter& set, QWidget* parent = nullptr);
    // «Normales Papier»: alles ausgegraut
    void setLabelMode(bool on);
    // Der gewählte Bogen mit allen Anpassungen
    const LabelStock& stock() const { return m_stock; }
    LabelCatalogWidget* catalog() const { return m_catalog; }
    LabelSheetPreview* preview() const { return m_preview; }
    // Anpassen-Dialog öffnen (für Tests: der Dialog läuft mit exec)
    QPushButton* customizeButton() const { return m_customize; }

private:
    void choose(const LabelStock& stock, bool fromTree);
    void store();
    void showStock();

    Getter m_get;
    Setter m_set;
    LabelStock m_stock;
    LabelCatalogWidget* m_catalog = nullptr;
    LabelSheetPreview* m_preview = nullptr;
    QLabel* m_summary = nullptr;
    QPushButton* m_customize = nullptr;
    QWidget* m_body = nullptr;
    QSpinBox* m_start = nullptr;
    QComboBox* m_fill = nullptr;
    QSpinBox* m_repeat = nullptr;
    QCheckBox* m_marks = nullptr;
};

} // namespace vek
