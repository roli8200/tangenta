#pragma once

#include <QColor>
#include <QImage>
#include <QString>
#include <QStringList>

namespace vek::templates {

// Suche und Farbfilter der Startseite (Perspektiven B3, ROKA 14.12.2026): Formate und Vorlagen nach Name, Kategorie
// und Stichwörtern in der Sprache der Oberfläche; Hauptfarbe je Vorschaubild, einmal gerechnet und zwischengespeichert.
// Ohne Oberfläche, damit auch die Seitenleiste von «Einfach» (B1) dieselbe Suche verwenden kann.

// Hauptfarbe eines Vorschaubilds
enum class ColorBucket { Unknown = -1, Red, Orange, Yellow, Green, Blue, Violet, Dark, Light };
inline constexpr int ColorBucketCount = 8;
// Wo genug Farbe ist, der Farbton mit dem grössten Gewicht (kräftige Flächen zählen mehr als blasse); überwiegend
// dunkle Bilder sind Dunkel; sonst Hell bzw. Dunkel nach der Mehrheit der unbunten Fläche
ColorBucket colorBucket(const QImage& image);
QString colorBucketName(ColorBucket bucket);  // «Rot», «Orange» …
QColor colorBucketSwatch(ColorBucket bucket); // Farbe des Filterknopfs

// Zwischenspeicher der Hauptfarben (Pfad + Änderungszeit), Datei template-colors.json unter CacheLocation.
// Nur aus dem Hauptfaden aufrufen.
ColorBucket cachedColor(const QString& path); // Unknown = noch nicht gerechnet
void storeColor(const QString& path, ColorBucket bucket);
void saveColorCache(); // geänderte Einträge schreiben

// Vereinheitlicht für die Suche: Kleinbuchstaben ohne Akzente, ä/ae → a, ö/oe → o, ü/ue → u, ß → ss, Bindestriche als
// Leerzeichen (beide Seiten gleich behandelt: «Broschuere» findet «Broschüre»)
QString foldForSearch(const QString& text);
// Wörter einer Suche (Leerzeichen, Komma, Strichpunkt, Bindestrich trennen), vereinheitlicht
QStringList searchWords(const QString& query);
// Stichwörter zur Kategorie in der Sprache der Oberfläche; kennt die Kategorien aller Sprachordner (Plakate, Posters,
// Affiches, Manifesti …)
QString categoryKeywords(const QString& category);

// Vereinheitlichte Felder eines Eintrags
struct SearchFields {
    QString title;
    QString category;
    QString keywords;
};
SearchFields searchFields(const QString& title, const QString& category, const QString& keywords);
// 0 = passt nicht (ein Wort kommt nirgends vor); sonst grösser = besser: Wortanfang im Titel vor Titel, Kategorie,
// Stichwort
int matchScore(const QStringList& words, const SearchFields& fields);

} // namespace vek::templates
