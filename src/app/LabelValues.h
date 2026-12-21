#pragma once

#include "TextObject.h"

#include <QHash>
#include <QList>
#include <QString>
#include <QStringList>

namespace vek::labelfill {

// Feldwerte auf dem Etikett (ROKA 21.12.2026, Entwurf 2.2): Beim Schreiben steht der Wert der Zeile statt des Platzhalters {Feld} im
// Text. Die Werte merkt sich das Textwerkzeug als Stücke, verfolgt sie während des Schreibens (trackChange) und rechnet am Ende
// den Text in die Vorlage mit den Platzhaltern und die neuen Werte zurück (valueBack). Kein Platzhalter geht dabei verloren.
struct ValuePiece {
    int pos = 0;       // Zeichenposition im Text des Dokuments (Absätze durch ein Zeichen getrennt)
    int length = 0;
    QString field;     // Name der Spalte
    QString token;     // der Platzhalter, wie er in der Vorlage stand (z. B. «{Titel}»)
    QString original;  // der Wert vor dem Schreiben
};

struct ValueView {
    QList<TextParagraph> paragraphs;
    QList<ValuePiece> pieces;
};
// Absätze mit den Werten des Datensatzes statt der Platzhalter. Felder ohne Wert im Datensatz bleiben stehen.
ValueView valueView(const QList<TextParagraph>& paragraphs, const TextObject::MergeRecord& record);

// Eine Änderung im Text des Dokuments verfolgen: removed Zeichen ab pos wurden durch added Zeichen (addedText) ersetzt.
//  - davor: die Stücke verschieben sich; am Anfang eines Stücks eingefügter Text gehört zum festen Text davor
//  - im Wert: der Wert wächst oder schrumpft; am Ende eingefügte Buchstaben und Ziffern gehören zum Wert, Leerzeichen und
//    Satzzeichen zum festen Text danach
//  - über die Grenze: das Stück bleibt mit dem Rest des Werts erhalten, der eingefügte Text gehört zum festen Text
void trackChange(QList<ValuePiece>& pieces, int pos, int removed, int added, const QString& addedText);

struct ValueResult {
    QList<TextParagraph> paragraphs;       // die Vorlage mit den Platzhaltern an ihren Stücken
    QHash<QString, QString> values;        // geänderte Werte je Spalte
    // Felder, deren Wert man ganz gelöscht hat: sie kommen aus der Vorlage weg, die Zelle bleibt (ROKA 21.12.: Feld löschen
    // löscht nie Daten). Ein Feld, dessen Wert schon vorher leer war, bleibt stehen.
    QStringList removed;
};
ValueResult valueBack(const QList<TextParagraph>& edited, const QList<ValuePiece>& pieces);

// Getippte {Name} in der Vorlage: Gross-/Kleinschreibung wie die Spalte (ohne Rücksicht auf sie verglichen). Namen ohne Spalte
// stehen danach in unknown (ohne Doppelte, in der Reihenfolge des Textes). Liefert true, wenn sich ein Name geändert hat.
bool adoptFields(QList<TextParagraph>& paragraphs, const QStringList& columns, QStringList* unknown);
// Alle {Name} der Absätze, in der Reihenfolge, ohne Doppelte
QStringList fieldNames(const QList<TextParagraph>& paragraphs);

} // namespace vek::labelfill
