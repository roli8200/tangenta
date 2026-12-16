#pragma once

#include "TemplateLibrary.h"

#include <QImage>
#include <QList>
#include <QSizeF>
#include <QString>

namespace vek::templates {

// Seiten einer Vorlage (ROKA 15.12.2026, «Einfach» › Vorlagen und Startseite): Zahl und Vorschaubild je Seite, für die
// Seitenwahl, das Durchblättern beim Überfahren und die Detailansicht

// Zahl der Seiten (liest nur das Inhaltsverzeichnis der Datei; im Speicher gemerkt, Pfad + Änderungszeit); 0 = nicht lesbar
int pageCount(const QString& path);
// Vorschaubild einer Seite (maxSide = längere Seite in Pixeln). Seite 0 wie preview(); die übrigen gerechnet und auf der
// Platte gemerkt (Pfad + Änderungszeit + Seite), im Speicher die zuletzt gebrauchten
QImage pagePreview(const TemplateInfo& t, int page, int maxSide = 360);
// Ähnliche Vorlagen: gleiche Kategorie, gleiche Hauptfarbe (soweit schon gerechnet) und gleiches Seitenverhältnis zählen;
// beste zuerst, ohne t selbst
QList<TemplateInfo> similar(const TemplateInfo& t, const QList<TemplateInfo>& all, int count = 6);

} // namespace vek::templates
