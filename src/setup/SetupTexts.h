#pragma once

#include <QLocale>
#include <QString>
#include <QStringList>

namespace vek::setup {

// Texte des Setups in sieben Sprachen (de, en, fr, it, es, pt, zh). Eigene Tabelle statt translations/*.ts: das
// Setup ist ein eigenes kleines Programm und bringt seine Texte selbst mit (übernommen aus
// packaging/windows/loc/*.wxl, neue Texte übersetzt). Platzhalter %1, %2 wie bei QString::arg.

// Unterstützte Sprachen in Tabellenreihenfolge
QStringList languages();
// Sprache des Setups: erste passende aus den Oberflächensprachen von Windows, sonst Englisch
QString pickLanguage(const QStringList& uiLanguages);
void setLanguage(const QString& language);
QString language();
// Text zum Schlüssel in der aktuellen Sprache (fehlt er, Englisch, dann Deutsch, dann der Schlüssel)
QString text(const char* key);
// Gibt es den Schlüssel? (Modellbeschreibungen, Kategorien, Bildtexte aus dem Manifest)
bool hasText(const QString& key);
QString text(const QString& key);
// Zahlenformat der Sprache des Setups (de-DE, en-US, fr-FR, it-IT, es-ES, pt-PT, zh-CN)
QLocale locale();
// Grösse lesbar in der Sprache des Setups («1,5 MB», «340 MB», «1,2 GB»; ohne Tausendertrennzeichen)
QString formatBytes(qint64 bytes);
// Alle Schlüssel (Tests: jede Sprache vollständig)
QStringList keys();
QString textIn(const QString& key, const QString& language);

} // namespace vek::setup
