#pragma once

#include "Color.h"
#include "Style.h"
#include "TextObject.h"

#include <QJsonObject>
#include <QList>
#include <QString>

namespace vek {

class DrawObject;
class Node;

// Stile eines Dokuments: Absatz-, Zeichen-, Objekt- und Farbstile. Objekte und Texte merken sich
// den Namen ihres Stils und tragen dessen Werte; ändert sich ein Stil, übernimmt das Dokument die
// neuen Werte in alles, was daran hängt (StyleSheet::restyle). Gespeichert in den Optionen der
// Masterseite («styles»), damit Änderungen rückgängig gemacht werden können.
struct ParagraphStyle {
    QString name;
    CharFormat chars;       // Schrift der Läufe ohne eigenen Zeichenstil
    TextParagraph paragraph; // Ausrichtung, Abstände, Einzüge (Läufe ungenutzt)
    QString next;            // Stil für den folgenden Absatz (Enter am Absatzende), leer = derselbe
};

struct CharacterStyle {
    QString name;
    CharFormat chars;
};

struct ObjectStyle {
    QString name;
    Style style;
};

struct ColorStyle {
    QString name;
    Color color;
};

struct StyleSheet {
    QList<ParagraphStyle> paragraphs;
    QList<CharacterStyle> characters;
    QList<ObjectStyle> objects;
    QList<ColorStyle> colors;

    bool isEmpty() const { return paragraphs.isEmpty() && characters.isEmpty() && objects.isEmpty() && colors.isEmpty(); }
    const ParagraphStyle* paragraph(const QString& name) const;
    const CharacterStyle* character(const QString& name) const;
    const ObjectStyle* object(const QString& name) const;
    const ColorStyle* color(const QString& name) const;

    QJsonObject toJson() const;
    static StyleSheet fromJson(const QJsonObject& json);

    // Stil anwenden: Werte übernehmen und den Namen merken
    void applyParagraph(TextParagraph& p, const QString& name) const;
    void applyCharacter(CharFormat& f, const QString& name) const;
    // Ein Objekt an den Stand des Stylesheets anpassen (Objekt-, Farb-, Text-Stile); true = geändert
    bool restyle(DrawObject& object) const;
    // Stil umbenennen bzw. löschen: Verweise in einem Objekt nachführen (Löschen: Werte bleiben); true = geändert
    static bool renameReferences(DrawObject& object, const QString& kind, const QString& from, const QString& to);
};

} // namespace vek
