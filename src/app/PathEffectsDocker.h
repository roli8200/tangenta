#pragma once

#include "Node.h"
#include "PathEffects.h"

#include <QHash>
#include <QWidget>

#include <optional>

class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QFormLayout;
class QLabel;
class QListWidget;
class QPushButton;
class QSpinBox;

namespace vek {

class Editor;

// Andockfenster "Pfadeffekte": Live-Pfadeffekte des gewählten Objekts (hinzufügen, ein-/ausschalten,
// Reihenfolge, Werte) und Symmetrie-Zeichnen (neu gezeichnete Formen werden gespiegelt oder um einen
// Mittelpunkt vervielfältigt, solange es eingeschaltet ist).
class PathEffectsDocker final : public QWidget {
    Q_OBJECT

public:
    explicit PathEffectsDocker(Editor& editor, QWidget* parent = nullptr);

    QComboBox* addType() const { return m_addType; }
    QPushButton* addButton() const { return m_add; }
    QListWidget* list() const { return m_list; }
    QCheckBox* symmetryOn() const { return m_symOn; }
    QCheckBox* perspectiveOn() const { return m_perspOn; }
    QComboBox* perspectivePlane() const { return m_perspPlane; }
    QComboBox* symmetryMode() const { return m_symMode; }
    QSpinBox* symmetryCount() const { return m_symCount; }
    // Wert eines Feldes des gewählten Effekts setzen (Tests): name wie im JSON
    bool setValue(const QString& name, double value);

private:
    void refresh();
    void rebuildForm();
    void store(const QList<PathEffect>& effects);
    QList<PathEffect> current() const;
    NodeId target() const;
    void updateSymmetry();

    Editor& m_editor;
    bool m_updating = false;
    QListWidget* m_list = nullptr;
    QComboBox* m_addType = nullptr;
    QPushButton* m_add = nullptr;
    QPushButton* m_remove = nullptr;
    QPushButton* m_up = nullptr;
    QPushButton* m_down = nullptr;
    QWidget* m_form = nullptr;
    QFormLayout* m_formLayout = nullptr;
    QLabel* m_hint = nullptr;
    QHash<QString, QDoubleSpinBox*> m_fields;
    QString m_formSignature; // Objekt, Zeile und Art: Formular nur bei Änderung neu aufbauen
    // Symmetrie-Zeichnen
    QCheckBox* m_symOn = nullptr;
    QComboBox* m_symMode = nullptr;
    QSpinBox* m_symCount = nullptr;
    QDoubleSpinBox* m_symAngle = nullptr;
    QDoubleSpinBox* m_symX = nullptr;
    QDoubleSpinBox* m_symY = nullptr;
    // Perspektivisch zeichnen
    QCheckBox* m_perspOn = nullptr;
    QComboBox* m_perspPlane = nullptr;
    std::optional<PathEffect> m_selectionPlane;
    void updatePerspective();
};

} // namespace vek
