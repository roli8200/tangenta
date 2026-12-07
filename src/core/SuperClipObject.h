#pragma once

#include "DrawObject.h"

namespace vek {

// SuperClip: ein Rahmen (erstes Kind, beliebiges Objekt) zeigt Inhalte
// (weitere Kinder) nur innerhalb seiner Form. Wie eine Gruppe ohne eigene Transformation; die
// Kinder liegen in Seitenkoordinaten. Mit "Inhalt sperren" (Vorgabe) bewegen sich die Inhalte
// mit dem Rahmen, sonst bleiben sie stehen.
// Ist der Rahmen ein Bild (auch in einer Gruppe), schneidet seine Deckkraft statt des Bildrechtecks: ein
// freigestelltes Foto wird so zur Maske. «Aussen zeigen» stanzt die Form aus den Inhalten aus (Loch statt
// Ausschnitt); ein ausgeblendeter Rahmen wirkt nur als Maske und wird nicht gezeichnet.
class SuperClipObject final : public DrawObject {
public:
    QString typeName() const override { return QStringLiteral("superclip"); }
    bool canContain(const Node& child) const override { return node_cast<DrawObject>(&child) != nullptr; }

    const DrawObject* frame() const;
    QList<const DrawObject*> contents() const;

    QPainterPath localPath() const override { return path(); }
    QPainterPath path() const override;
    QRectF boundingRect() const override;
    bool hitTest(const QPointF& point, double tolerance, bool treatAsFilled) const override;
    void applyTransform(const QTransform& m) override;
    void setStyle(const Style& s) override;

    bool contentsLocked() const { return m_locked; }
    void setContentsLocked(bool on) { m_locked = on; }
    // Inhalte nur ausserhalb der Rahmenform zeigen (ausstanzen)
    bool cutOut() const { return m_cutOut; }
    void setCutOut(bool on) { m_cutOut = on; }
    // Rahmen nicht zeichnen, nur als Maske verwenden
    bool frameHidden() const { return m_frameHidden; }
    void setFrameHidden(bool on) { m_frameHidden = on; }

    void writeProperties(QJsonObject& out) const override;
    void readProperties(const QJsonObject& in) override;

private:
    bool m_locked = true;
    bool m_cutOut = false;
    bool m_frameHidden = false;
};

} // namespace vek
