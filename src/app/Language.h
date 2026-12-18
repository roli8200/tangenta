#pragma once

#include <QList>
#include <QLocale>
#include <QString>
#include <QStringList>

namespace vek {

// Sprache der Oberfläche. Die Quelltexte sind deutsch; Englisch, Französisch, Italienisch, Spanisch,
// Portugiesisch (Brasilien) und vereinfachtes Chinesisch kommen als Übersetzung (translations/tangenta_<code>.ts, eingebettet als :/i18n/tangenta_<code>.qm).
// Gilt ab dem nächsten Start.
struct Language {
    QString code; // "de", "en", "fr", "it", "es", "pt", "zh"
    QString name; // in der eigenen Sprache, z.B. "Français"
};

QList<Language> languages();
// Installierte Sprachen (Auswahl im Menü und in den Optionen): Deutsch (Quelltext) und jede mit Sprachpaket
// lang/<code>.rcc neben dem Programm; das Setup installiert die Sprachen einzeln (UILANG, ROKA 18.12.2026)
QList<Language> installedLanguages();
// Sprache aus Wahl, Systemsprachen (QLocale::uiLanguages) und installierten Codes: die Wahl, wenn installiert; sonst
// die erste installierte Systemsprache, sonst Englisch, wenn installiert, sonst Deutsch. Ohne Fehlermeldung.
QString resolveLanguage(const QString& chosen, const QStringList& systemLanguages, const QStringList& installed);
// Gespeicherte Wahl, leer = Sprache des Systems
QString languageSetting();
void setLanguageSetting(const QString& code);
// Tatsächlich verwendete Sprache: Wahl, sonst Systemsprache, sonst Englisch, sonst Deutsch (je nur installierte)
QString activeLanguage();
// Zahlen in der Sprache der Oberfläche (Deutsch: 338,7), ohne Tausendertrennung; für Masse und Werte in den Anzeigen von
// «Einfach», der Startseite und den Abstandsmarken (die Regionaleinstellung des Systems kann davon abweichen)
QLocale uiLocale();
// Nach dem Anlegen der QApplication aufrufen: lädt die Übersetzungen von TANGENTA und Qt
void installTranslations();
// Schrift der Oberfläche für die Sprache: Chinesisch braucht chinesische Ersatzschriften, sonst
// nimmt Qt eine japanische, der die vereinfachten Zeichen fehlen
void applyLanguageFont(const QString& code);
// Deutsche Quelltexte mit Anzahl («%n Effekt(e)», «%n Stelle(n)», «%n Bild(er)»): Einzahl ohne, Mehrzahl mit
// der Endung in Klammern
QString germanPlural(const QString& text, int n);

} // namespace vek
