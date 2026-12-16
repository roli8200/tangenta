#pragma once

#include "DrawObject.h"

namespace vek {

// Gruppe von Zeichenobjekten. Hat keine eigene Geometrie und keine eigene Transformation:
// Transformationen wirken direkt auf die Kinder. Deshalb muss eine
// Transformation einer Gruppe mit Transaction::modifySubtree() erfolgen.
class GroupObject final : public DrawObject {
public:
    QString typeName() const override { return QStringLiteral("group"); }
    bool canContain(const Node& child) const override { return node_cast<DrawObject>(&child) != nullptr; }

    QPainterPath localPath() const override { return path(); }
    QPainterPath path() const override;
    QRectF boundingRect() const override;
    bool hitTest(const QPointF& point, double tolerance, bool treatAsFilled) const override;

    void applyTransform(const QTransform& m) override;
    void setStyle(const Style& s) override;
    void editStyle(const std::function<void(Style&)>& fn) override;

    // Hauptfarbe (Abzeichen und Sticker aus «Einfach» › Elemente, ROKA 15.12.2026): eine neue Füllfarbe der Gruppe färbt
    // nur die Teile in dieser Farbe um (Flächen, Konturen, Schrift); Schrift und Verzierungen in anderen Farben bleiben.
    // Leer = gewöhnliche Gruppe
    const std::optional<Color>& accent() const { return m_accent; }
    void setAccent(const std::optional<Color>& color) { m_accent = color; }
    // Hauptfarbe wechseln: Füllungen, Konturen und Schriftfarben in der Hauptfarbe (auch in verschachtelten Gruppen) werden
    // to; false = keine Hauptfarbe
    bool recolorAccent(const Color& to);

    void writeProperties(QJsonObject& out) const override;
    void readProperties(const QJsonObject& in) override;

private:
    std::optional<Color> m_accent;
};

} // namespace vek
