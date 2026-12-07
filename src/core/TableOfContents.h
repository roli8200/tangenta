#pragma once

#include "Document.h"
#include "TextObject.h"

#include <QJsonObject>
#include <QList>
#include <QString>

namespace vek::toc {

// Inhaltsverzeichnis (ROKA 02.12.): Absätze bestimmter Absatzstile werden zu Einträgen; die Seitenzahl jedes Eintrags ist
// eine Verweis-Variable (ref:<Anker>:page) und bleibt darum lebendig, der Text wird bei «Aktualisieren» neu übernommen.
struct Level {
    QString style; // Absatzstil
    int level = 1; // 1 … 4: Einzug und Schrift des Eintrags
};

struct Settings {
    QList<Level> levels;
    QString title;                     // leer = ohne Titel
    QString leader = QStringLiteral("."); // Füllzeichen vor der Seitenzahl («.», «_», «-», leer)
    bool pageNumbers = true;

    QJsonObject toJson() const;
    static Settings fromJson(const QJsonObject& json);
    bool isEmpty() const { return levels.isEmpty(); }
    int levelOf(const QString& style) const; // 0 = nicht im Verzeichnis
};

// Kennung des Generators im TextObject (TextObject::generator()["type"])
inline QString generatorType() { return QStringLiteral("toc"); }

// Absätze, die ins Verzeichnis gehören (in Lesereihenfolge), ohne die des Verzeichnisses selbst
QList<Document::PlacedParagraph> entries(const Document& doc, const Settings& settings, NodeId exclude);

// Absätze des Verzeichnisses; anchorOf liefert den Anker eines Eintrags (leer = ohne Seitenzahl)
QList<TextParagraph> build(const QList<Document::PlacedParagraph>& entries, const QList<QString>& anchors, const Settings& settings,
                           const CharFormat& base);

} // namespace vek::toc
