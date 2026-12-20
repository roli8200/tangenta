#pragma once

#include "Labels.h"

#include <QList>
#include <QPixmap>
#include <QString>
#include <QStringList>

namespace vek {

class Editor;

// Etiketten in «Einfach» (ROKA 20.12.2026): Der Einstieg geht nach dem Zweck («Wofür brauchen Sie Etiketten?»), erst danach
// kommt der Bogen. Jeder Zweck bringt ein gestaltetes Etikett (Farben und Schriften aus dem Stil des Dokuments) und die
// passende Liste mit.
enum class LabelPurpose { Sender, Addresses, Captions, Jars, Spines, Badges, Inventory, Round, Custom };

struct LabelPurposeInfo {
    LabelPurpose id = LabelPurpose::Custom;
    QString key;          // im Dokument (doc/label/purpose)
    QString title;        // «Absender»
    QString text;         // eine Zeile unter dem Titel
    QStringList columns;  // Spalten der Liste, leer = ohne Liste (Absender, Eigene)
};
const QList<LabelPurposeInfo>& labelPurposes();
const LabelPurposeInfo& labelPurposeInfo(LabelPurpose purpose);
LabelPurpose labelPurposeFromKey(const QString& key);
// Kleines Beispieletikett für die Kachel
QPixmap labelPurposeIcon(LabelPurpose purpose, const QSize& size, qreal dpr = 1.0);

// Häufige Bögen für den Zweck (A4, verschiedene Grössen, bekannte Hersteller zuerst)
QList<LabelStock> labelStocksFor(LabelPurpose purpose);
// Zuletzt benutzte Bögen (Einstellungen, neueste zuerst) und merken
QList<LabelStock> recentLabelStocks();
void rememberLabelStock(const LabelStock& stock);

// «Meine Adresse» (Optionen › Global › Meine Adresse): Zeilen für den Absender; ohne eigene Angaben der Zahlungsempfänger der
// QR-Rechnung; leer = nichts hinterlegt
QStringList labelMyAddress();
void saveLabelMyAddress(const QString& name, const QString& street, const QString& postalCode, const QString& town);

// Das Etikett des Zwecks auf die aktuelle Seite des Dokuments setzen (ein Rückgängig-Schritt)
void buildLabelDesign(Editor& editor, LabelPurpose purpose, const LabelStock& stock, const QStringList& myAddress);

} // namespace vek
