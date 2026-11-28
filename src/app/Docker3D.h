#pragma once

#include "Node.h"
#include "Scene3D.h"

#include <QVariant>
#include <QWidget>

#include <functional>
#include <vector>

class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QFormLayout;
class QLabel;
class QListWidget;
class QPushButton;
class QTabWidget;
class QToolButton;

namespace vek {

class Canvas;
class Editor;
class MaterialBrowser;
class Object3D;

// Andockfenster "3D": alles am gewählten 3D-Objekt einstellen. Oben die Körperwahl (eine Gruppe
// ist ein Körper), darunter Reiter für Form (Tiefe, Abschrägung, Grundkörper, Lage), Material
// (Bibliothek, Oberfläche, Muster), Licht und Szene (Kamera, HDRI-Umgebung, Schatten auf der
// Seite, Qualität). Jede Änderung ist ein Rückgängig-Schritt (Editor::set3DScene).
class Object3DDocker final : public QWidget {
    Q_OBJECT

public:
    Object3DDocker(Editor& editor, Canvas& canvas, QWidget* parent = nullptr);

    // Für Tests: Felder über ihren Namen (objectName) setzen, Körper/Teil/Licht wählen
    bool setField(const QString& name, const QVariant& value);
    QVariant field(const QString& name) const;
    void selectBody(int index);  // -1 = alle
    void selectPart(int index);  // -1 = alle
    void selectLight(int index);
    bool applyLibraryMaterial(const QString& id);
    bool applyEnvironment(const QString& id); // leer = Studio
    QTabWidget* tabs() const { return m_tabs; }
    QPushButton* convertButton() const { return m_convert; }
    QPushButton* revertButton() const { return m_revert; }
    MaterialBrowser* materials() const { return m_materials; }
    MaterialBrowser* environments() const { return m_environments; }
    QLabel* status() const { return m_status; }

private:
    struct Field {
        QWidget* widget = nullptr;
        QFormLayout* form = nullptr;
        std::function<QVariant(const d3::Scene&)> get;
        std::function<void(d3::Scene&, const QVariant&)> set;
        std::function<bool(const d3::Scene&)> visible;
        QString label;
    };
    const Object3D* target() const;
    void refresh();
    void updateStatus();
    void change(const std::function<void(d3::Scene&)>& fn, const QString& label);
    void store(const Field& f, const QVariant& value);
    QWidget* addSpin(QFormLayout* form, const QString& name, const QString& label, double min, double max, const QString& suffix,
                     int decimals, std::function<double(const d3::Scene&)> get, std::function<void(d3::Scene&, double)> set,
                     std::function<bool(const d3::Scene&)> visible = {});
    QWidget* addCheck(QFormLayout* form, const QString& name, const QString& label, std::function<bool(const d3::Scene&)> get,
                      std::function<void(d3::Scene&, bool)> set, std::function<bool(const d3::Scene&)> visible = {});
    QWidget* addCombo(QFormLayout* form, const QString& name, const QString& label, const QStringList& items,
                      std::function<int(const d3::Scene&)> get, std::function<void(d3::Scene&, int)> set,
                      std::function<bool(const d3::Scene&)> visible = {});
    QWidget* addColor(QFormLayout* form, const QString& name, const QString& label, std::function<Color(const d3::Scene&)> get,
                      std::function<void(d3::Scene&, const Color&)> set, std::function<bool(const d3::Scene&)> visible = {});

    // Körper, Teile und Licht im gewählten Bereich
    void forBodies(d3::Scene& s, const std::function<void(d3::Body&)>& fn) const;
    const d3::Body* firstBody(const d3::Scene& s) const;
    void forParts(d3::Scene& s, const std::function<void(d3::Part&)>& fn) const;
    const d3::Part* firstPart(const d3::Scene& s) const;
    d3::Light* light(d3::Scene& s) const;
    const d3::Light* light(const d3::Scene& s) const;

    QWidget* buildShapeTab();
    QWidget* buildMaterialTab();
    QWidget* buildLightTab();
    QWidget* buildSceneTab();

    Editor& m_editor;
    Canvas& m_canvas;
    bool m_updating = false;
    int m_body = -1;
    int m_part = -1;
    int m_light = 0;
    std::vector<Field> m_fields;
    QLabel* m_title = nullptr;
    QLabel* m_hint = nullptr;
    QPushButton* m_convert = nullptr;
    QPushButton* m_convertEach = nullptr;
    QPushButton* m_revert = nullptr;
    QComboBox* m_bodies = nullptr;
    QLabel* m_bodyLabel = nullptr;
    NodeId m_lastTarget = InvalidNodeId;
    QComboBox* m_parts = nullptr;
    QListWidget* m_lights = nullptr;
    QPushButton* m_addLight = nullptr;
    QPushButton* m_removeLight = nullptr;
    QTabWidget* m_tabs = nullptr;
    MaterialBrowser* m_materials = nullptr;
    MaterialBrowser* m_environments = nullptr;
    QLabel* m_status = nullptr;
};

} // namespace vek
