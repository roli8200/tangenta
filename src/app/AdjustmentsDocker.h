#pragma once

#include "BitmapEffect.h"

#include <QWidget>

#include <functional>

class QCheckBox;
class QComboBox;
class QLabel;
class QPushButton;
class QSlider;
class QSpinBox;
class QToolButton;

namespace vek {

class Editor;
class DrawObject;

// Andockfenster «Anpassungen» (ROKA 03.12.): die wichtigsten Korrekturen als
// aufklappbare Abschnitte mit Reglern direkt im Andockfenster – Weissabgleich, Licht, Farbe, Farbbalance. Jeder
// Abschnitt ist ein Effekt im nicht-destruktiven Effektstapel des ausgewählten Objekts (Bild oder Vektor), mit
// Ein/Aus und Zurücksetzen. Oben Vorgaben (eingebaut und eigene), unten «Alle zurücksetzen» und «Anwenden»
// (Objekt samt Effekten in ein Bild umwandeln).
class AdjustmentsDocker : public QWidget {
    Q_OBJECT

public:
    AdjustmentsDocker(Editor& editor, std::function<void()> applyEffects, QWidget* parent = nullptr);

    // Kennungen der Abschnitte in der Reihenfolge des Andockfensters
    static QStringList sectionIds();
    // Reglerwert setzen wie mit der Maus (für Tests): Abschnitt, Regler, Wert
    void setValue(const QString& id, int slider, int value);
    int value(const QString& id, int slider) const;
    void setSectionEnabled(const QString& id, bool on);
    void resetSection(const QString& id);
    void resetAll();
    // Vorgabe nach Name anwenden (eingebaut oder eigen)
    bool applyPreset(const QString& name);
    QComboBox* presetBox() const { return m_presets; }

private:
    struct Section {
        QString id;
        QWidget* body = nullptr;
        QToolButton* expand = nullptr;
        QCheckBox* enabled = nullptr;
        QToolButton* reset = nullptr;
        QList<QSlider*> sliders;
        QList<QSpinBox*> spins;
        QList<int> defaults;
    };
    const DrawObject* target() const;
    void reload();
    void commit(const QString& label);
    void fillPresets();
    void savePreset();
    QList<BitmapEffect> stackWithSections(const DrawObject* o) const;
    Section* section(const QString& id);
    const Section* section(const QString& id) const;

    Editor& m_editor;
    std::function<void()> m_applyEffects;
    QComboBox* m_presets = nullptr;
    QLabel* m_info = nullptr;
    QWidget* m_sectionsArea = nullptr;
    QPushButton* m_resetAll = nullptr;
    QPushButton* m_apply = nullptr;
    QList<Section> m_sections;
    bool m_loading = false;
};

} // namespace vek
