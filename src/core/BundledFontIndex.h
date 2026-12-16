#pragma once

#include <QList>
#include <QString>
#include <QStringList>

namespace vek::bundledfonts {

// Verzeichnis der mitgelieferten Schriften (nur Qt Core): fonts-index.json aus tools/fonts/fetch_fonts.py, gruppiert
// nach packaging/fonts/fonts-approved.json. Wird vom Programm (BundledFonts.h) und vom Windows-Setup
// (src/setup) gleich gelesen, damit FONTS=… überall dieselben Familien meint.

struct Face {
    QString family;
    QString style;
    QString label; // Schnitt innerhalb der Familie (z.B. «Condensed Black Italic»)
    QString fullName;
    QString kind; // TrueType oder OpenType (Name des Registry-Werts «<Voller Name> (<kind>)»)
    QString file; // relativ zum Schriftenordner
    QString license;
    QString category;
    qint64 bytes = 0;
};

struct Family {
    QString name;
    QString category;
    QString license;
    QList<Face> faces;
    qint64 bytes = 0;
};

// Familien nach Kategorie und Name sortiert; Windows-Familien wie «Barlow Black» gehören zu «Barlow» (Liste
// fonts-approved.json im Schriftenordner oder approvedFile, sonst der Name aus dem Index). Schnitte ohne Datei fehlen.
QList<Family> families(const QString& folder, const QString& approvedFile = {});
// Reihenfolge der Kategorien im Index (san, ser, dis, hand, tech, dek, hist) und ihr Schlüssel für FONTS=
QStringList categories();
QString categoryKey(const QString& category);
// Empfohlene Familien (packaging/fonts/fonts-recommended.json, als Ressource :/fonts/fonts-recommended.json):
// Vorauswahl «Empfohlen» im Setup, FONTS=Recommended und Knopf «Empfohlen» im Schriftendialog
QStringList recommended();

// Familien zu einer Angabe wie bei FONTS=: All, None, Recommended, Gruppen (Sans, Serif, Display, Script, Mono,
// Decorative, Historic), Familiennamen («Open Sans», gross/klein egal) oder @Datei (eine Angabe je Zeile),
// getrennt durch Komma, Strichpunkt oder Zeilenwechsel. Default, Ask und leer: alle, wenn defaultIsAll, sonst keine.
// Unbekannte Wörter landen in unknown. Ergebnis: Familiennamen in der Reihenfolge von all.
QStringList familiesForSpec(const QList<Family>& all, const QString& spec, bool defaultIsAll, QStringList* unknown = nullptr);
// Kürzeste Angabe für eine Auswahl: All, None oder ganze Gruppen plus einzelne Familien («Sans,Lora,Caveat»)
QString specFor(const QList<Family>& all, const QStringList& selectedFamilies);

} // namespace vek::bundledfonts
