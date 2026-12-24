#pragma once

#include <QCoreApplication>
#include <QString>

#include <initializer_list>

namespace vek {

// Übersetzen in eigenen Hilfsfunktionen (freie Funktionen, Klassen ohne Q_OBJECT): lupdate legt solche Texte unter dem
// Kontext ab, in dem der Aufruf steht (Namensraum oder Klasse), die Hilfsfunktion fragt aber unter einem festen Kontext.
// Darum alle in Frage kommenden Kontexte der Reihe nach; der erste mit einer Übersetzung gilt (ROKA 24.12.2026: Druckprüfung,
// Herunterladen und CI-Meldungen blieben in der englischen Oberfläche deutsch)
inline QString translateIn(std::initializer_list<const char*> contexts, const char* text, const char* comment = nullptr, int n = -1)
{
    const QString source = QCoreApplication::translate("vek::untranslated", text, comment, n);
    for (const char* context : contexts) {
        const QString translated = QCoreApplication::translate(context, text, comment, n);
        if (translated != source)
            return translated;
    }
    return source;
}

} // namespace vek
