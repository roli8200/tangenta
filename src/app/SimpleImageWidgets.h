#pragma once

#include "SimpleImageTools.h"

#include <QFrame>
#include <QHash>
#include <QPushButton>
#include <QWidget>

class QLabel;
class QToolButton;
class QVBoxLayout;

namespace vek {

// Abschnitt der Kontextleiste von «Einfach» für ein ausgewähltes Bild (Stufe C setzt ihn mit
// PropertyBar::setImageSection ein): Verbessern, Erweitern, Freistellen, Effekte, Zuschneiden, Geraderichten,
// Nachzeichnen, Auflösung erhöhen, Mehr …. Knöpfe ohne Wirkung sind ausgegraut, der Tooltip sagt warum.
class SimpleImageBar : public QWidget {
    Q_OBJECT

public:
    explicit SimpleImageBar(SimpleImageTools& tools, QWidget* parent = nullptr);
    // Knöpfe: enhance, expand, cutout, effects, crop, straighten, trace, upscale, more (objectName simpleImage-<id>)
    QToolButton* button(const QString& id) const { return m_buttons.value(id); }
    QStringList ids() const;
    void refresh();

protected:
    void showEvent(QShowEvent* event) override;

private:
    QToolButton* add(const QString& id, const QString& iconName, const QString& text, const QString& tip);
    SimpleImageTools& m_tools;
    QHash<QString, QToolButton*> m_buttons;
    QHash<QString, QString> m_tips;
    QStringList m_order;
};

// Inhalt des Registers «KI» der Seitenleiste (Stufe C: SimpleSidebar::setRegisterWidget("ki", …)): grosse Knöpfe
// mit einer Zeile Beschreibung. Ohne Bild oder ohne KI-Zugang ausgegraut, statt der Beschreibung steht der Grund.
// Oben ein Hinweis mit «KI einrichten …», solange kein Zugang eingerichtet ist.
class SimpleKiPanel : public QWidget {
    Q_OBJECT

public:
    explicit SimpleKiPanel(SimpleImageTools& tools, QWidget* parent = nullptr);
    // Knöpfe: draw, enhance, expand, upscale, cutout, art, translate, assistant (objectName simpleKi-<id>)
    QPushButton* button(const QString& id) const { return m_buttons.value(id); }
    QStringList ids() const;
    // Grund, warum ein Knopf ausgegraut ist (leer = bereit)
    QString reason(const QString& id) const { return m_reasons.value(id); }
    QFrame* accessHint() const { return m_hint; }
    void refresh();

protected:
    void showEvent(QShowEvent* event) override;

private:
    void add(const QString& id, const QString& iconName, const QString& title, const QString& text, SimpleImageTools::Need need,
             std::function<void()> run);
    SimpleImageTools& m_tools;
    QHash<QString, QPushButton*> m_buttons;
    QHash<QString, QString> m_texts;
    QHash<QString, QString> m_reasons;
    QHash<QString, SimpleImageTools::Need> m_needs;
    QStringList m_order;
    QFrame* m_hint = nullptr;
    QVBoxLayout* m_column = nullptr; // im Rollbereich: das Register kann niedriger sein als alle Knöpfe
};

} // namespace vek
