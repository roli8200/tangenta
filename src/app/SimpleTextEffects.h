#pragma once

#include "SimpleElements.h"

#include <QFrame>
#include <QHash>
#include <QImage>
#include <QList>
#include <QString>

#include <functional>

class QLabel;
class QSlider;
class QToolButton;

namespace vek {

class Canvas;
class Editor;
class TextObject;

// Texteffekte in «Einfach» (ROKA 16.12.2026, Lücken zum Online-Gestaltungsprogramm, Teil B, Punkt 4): eine Galerie in der
// Kontextleiste für Text mit Vorschaubildern und einem Regler «Stärke». Gebaut auf den vorhandenen Effekten: hinterlegter
// Schatten (Schatten, Anheben, Leuchten, Versetzt), Kontur des Textes (Hohl, Kontur), Blockschatten (Hintergrund, Block)
// und Hülle (Bogen, Welle, Wölbung, Perspektive). Ein Stil und eine Form lassen sich kombinieren; der Text bleibt Text.
namespace simple::texteffects {

enum class Kind { Style, Shape };

struct Effect {
    QString id;      // none, shadow, lift, hollow, outline, glow, splice, highlight, block; straight, arc, wave, bulge, perspective
    Kind kind = Kind::Style;
    QString name;    // Oberfläche
    QString tip;     // eine Zeile
    int minimum = 0; // Stärke (Bogen −100 … 100: unten herum)
    int maximum = 100;
    int standard = 50;
    bool adjustable() const { return id != QLatin1String("none") && id != QLatin1String("straight"); }
};
const QList<Effect>& effects();
const Effect* find(const QString& id);

// Erkannter Effekt eines Textes (aus seinen Effekten, auch wenn sie in «Fortgeschritten» gesetzt wurden) und Stärke
struct State {
    QString style = QStringLiteral("none");
    int styleAmount = 0;
    QString shape = QStringLiteral("straight");
    int shapeAmount = 0;
};
State stateOf(const TextObject& text);

// Effekt auf einen Text legen; der bisherige Effekt derselben Art geht weg. colors: Farben des Dokuments (Kontur,
// Hintergrund, Block). Schriftgrösse und Skalierung bestimmen die Masse
void apply(TextObject& text, const QString& id, int amount, const ElementColors& colors);
// Auf die gewählten Texte, ein Rückgängig-Schritt («Texteffekt «Schatten»»); false = kein (entsperrter) Text gewählt
bool applyToSelection(Editor& editor, const QString& id, int amount);
// Vorschau: die ersten Zeichen des Textes in seiner Schrift und Farbe mit diesem Effekt, auf Papier (helle Schrift auf
// Grau); logische Grösse size
QPixmap preview(const TextObject& text, const QString& id, int amount, const ElementColors& colors, const QSize& size, qreal dpr);

// Aufklapper «Effekte» (objectName simpleTextEffects): Kacheln je Effekt (simpleTextEffect-<id>), Regler «Stärke»
// (simpleTextEffectStrength); jeder Klick ein Rückgängig-Schritt, Ziehen am Regler zusammen einer
class EffectsPopup : public QFrame {
    Q_OBJECT
public:
    EffectsPopup(Editor& editor, QWidget* parent);
    void popup(QWidget* anchor);
    QToolButton* tile(const QString& id) const { return m_tiles.value(id); }
    QSlider* strength() const { return m_strength; }
    // Effekt, auf den der Regler wirkt
    QString focusEffect() const { return m_focus; }
    // Wie ein Klick auf die Kachel
    void choose(const QString& id);

signals:
    void changed();

private:
    void sync();
    void setFocusEffect(const QString& id);
    Editor& m_editor;
    QHash<QString, QToolButton*> m_tiles;
    QSlider* m_strength = nullptr;
    QLabel* m_strengthLabel = nullptr;
    QLabel* m_strengthValue = nullptr;
    QString m_focus;
    std::size_t m_mark = 0;
};

// Knopf «Effekte» der Kontextleiste (objectName compactTextEffects); öffnet den Aufklapper. changed nach jeder Änderung
QToolButton* button(Editor& editor, QWidget* parent, std::function<void()> changed);
void refreshButton(QToolButton* button, const Editor& editor);

} // namespace simple::texteffects
} // namespace vek
