#pragma once

#include <functional>

#include <QList>
#include <QPainterPath>
#include <QPolygonF>
#include <QRectF>
#include <QStringList>
#include <QPointF>
#include <QSizeF>
#include <QString>

class QImage;
class QPainter;
class QPrinter;

#include "Imposition.h"
#include "Node.h"

#include <optional>

namespace vek {

class Canvas;
class Document;

// Ausgabe ausserhalb der Zeichenfläche: Drucken (mit Etiketten- und Layout-Ausschiessen) und Export als PDF, Bitmap, SVG und HTML. Alles läuft über Canvas::renderPage,
// damit Druck und Export genau so aussehen wie die Ansicht.
namespace output {

// Verteilung der Dokumentseiten auf Bögen: im Etikettenmodus ein Etikett je Seite, bei
// Layouts wie "Buch" mehrere Seiten nebeneinander, sonst eine Seite je Bogen
struct Sheet {
    QList<std::pair<int, QPointF>> pages; // Seitenindex, Lage der Seite auf dem Bogen (mm)
};
struct Imposition {
    QSizeF sheetSize; // mm
    QList<Sheet> sheets;
};
Imposition impose(const Canvas& canvas, const QList<int>& pages);
// Spalten x Zeilen je Bogen für die Layouts unter Dokument > Layout
QSizeF layoutSplit(int layoutType);

// Bogen in den Painter zeichnen, pxPerMm = Auflösung des Geräts
void paintSheet(const Canvas& canvas, QPainter& p, const Imposition& imposition, int sheet, double pxPerMm);
bool print(const Canvas& canvas, QPrinter& printer, const QList<int>& pages, QString* error = nullptr);

bool exportPdf(const Canvas& canvas, const QString& path, const QList<int>& pages, QString* error = nullptr);

// Ausschiessen für die Druckvorstufe (impose::arrange): pages bildet die Seitenfolge des
// Ausschiessens auf Dokumentseiten ab. Eine Bogenseite zeichnen (Seiten mit Anschnitt, gedreht,
// mit Bundzuwachs; Schnitt- und Falzmarken; Dateiinformation im Rand)
void paintImposedSide(const Canvas& canvas, QPainter& p, const impose::Result& result, const impose::Side& side, const QList<int>& pages,
                      double pxPerMm, const QString& info = QString());
// Drucken: je Bogen Vorder- und (beidseitig) Rückseite; Papier und Duplex stellt der Aufrufer
// am QPrinter ein (setupImposedPrinter). title leer = ohne Dateiinformation
void setupImposedPrinter(QPrinter& printer, const impose::Settings& settings, const impose::Result& result);
bool printImposed(const Canvas& canvas, QPrinter& printer, const impose::Result& result, const QList<int>& pages, const QString& title,
                  QString* error = nullptr);
bool exportImposedPdf(const Canvas& canvas, const QString& path, const impose::Result& result, const QList<int>& pages, const QString& title,
                      QString* error = nullptr);
// Fehlenden Anschnitt ergänzen: draw() zeichnet die Seite im aktuellen Koordinatensystem; vorher erscheint der
// Seitenrand gespiegelt in den acht Anschnittfeldern um trim (Gerätekoordinaten). Der Aufrufer zeichnet danach die
// Seite normal darüber, damit Objekte, die wirklich über den Rand reichen, gewinnen.
void paintMirroredBleed(QPainter& p, const QRectF& trim, const QMarginsF& bleed, const std::function<void()>& draw);
// Anklickbare Fläche im PDF (Links, ROKA 15.12.2026): Viereck auf dem Blatt in mm, Ursprung oben links
struct PdfLink {
    QString url;             // https:, http:, mailto:, tel:
    std::optional<int> page; // statt url: Sprung auf diese PDF-Seite (0-basiert)
    QPolygonF quad;          // vier Ecken, wie hyperlink::Area
    QString contents;        // Beschreibung für Bildschirmleser (Alternativtext), leer = Adresse
};
// Links einer Dokumentseite auf einem PDF-Blatt: offset = Lage des Seitenursprungs auf dem Blatt (mm), clip = sichtbarer
// Teil des Blatts (mm, leer = alles); targetPage bildet eine Dokumentseite auf die PDF-Seite ab (nullopt = nicht im
// PDF, der Seitenlink entfällt)
QList<PdfLink> pdfLinks(const Document& doc, int page, const QList<NodeId>& only, const QPointF& offset, const QRectF& clip,
                        const std::function<std::optional<int>(int)>& targetPage);
// Gemeinsamer Teil einer Linkfläche im PDF (Annotation bzw. pdfmark): /Rect, /QuadPoints, /Border, /F, /Contents.
// toPdf bildet Blatt-mm auf PDF-Punkte ab, clip (mm) beschneidet /Rect; leer = Fläche liegt ausserhalb
QString pdfLinkGeometry(const PdfLink& link, const std::function<QPointF(const QPointF&)>& toPdf, const QRectF& clip);
// Adresse als PDF-Zeichenkette (ASCII, Sonderzeichen als %XX, Klammern maskiert); Text als UTF-16 <FEFF…>
QString pdfUriString(const QString& url);
QString pdfTextString(const QString& text);
// SVG und HTML: Links als <a> über einer durchsichtigen Fläche, Alternativtexte als <title> und aria-label, vor dem
// schliessenden </svg> eingefügt. origin = Seitenpunkt (mm) in der linken oberen Ecke des SVG, pxPerMm = Massstab
QByteArray addSvgLinks(const QByteArray& svg, const Document& doc, int page, const QList<NodeId>& only, const QPointF& origin, double pxPerMm);

// Endformat (TrimBox) und Anschnitt (BleedBox) je Seite in ein PDF von QPdfWriter eintragen (inkrementell angehängt);
// alle Masse in mm mit Ursprung oben links, media = Grösse des PDF-Blatts. false = Datei unverändert.
// Leeres trim: Rahmen bleiben, wie sie sind; links: anklickbare Flächen dieser Seite (ohne Ghostscript)
struct PdfPageBoxes {
    QSizeF media;
    QRectF trim;
    QRectF bleed;
    // Blattgrösse genau auf media (mm) setzen, oben links verankert: QPdfWriter rundet auf ganze Punkte
    // (A5 wurde 420 x 595 pt = 148,2 x 209,9 mm, Video 66)
    bool exactMedia = false;
    QList<PdfLink> links;
};
bool addPdfPageBoxes(const QString& path, const QList<PdfPageBoxes>& boxes);

// Einstellungen des Exportdialogs. Mit "Nur markierte Objekte" (only nicht leer) wird nur das
// Rechteck um diese Objekte ausgegeben.
struct ExportOptions {
    enum class ColorMode { Rgb, Grayscale, BlackWhite };
    int page = 0;
    QList<int> pages;    // PDF: diese Seiten (leer = nur page)
    QList<NodeId> only;  // leer = ganze Seite
    QRectF area;         // ohne only: nur dieser Ausschnitt der Seite (mm), leer = ganze Seite
    double dpi = 300.0;
    bool transparent = false;
    int quality = 90;    // JPEG, WebP
    ColorMode colorMode = ColorMode::Rgb;
    // EPS/DXF: Auflösung, mit der durchsichtige Stellen (Transparenz, Schatten, Unschärfe,
    // Mischmodi) samt Untergrund gerastert werden
    double flattenDpi = 300.0;
};
// Ausgegebener Bereich in Seitenkoordinaten (mm): Seite oder Rechteck um die Objekte samt Kontur
QRectF exportArea(const Canvas& canvas, const ExportOptions& options);
// Bereich als Bild in der gewünschten Auflösung und Farbart
QImage renderImage(const Canvas& canvas, const ExportOptions& options, QString* error = nullptr);
// Bitmap nach Dateiendung: jpg, png, tif, webp, bmp, gif, ico, psd, pcx
bool exportImage(const Canvas& canvas, const QString& path, const ExportOptions& options, QString* error = nullptr);
QStringList imageExportSuffixes();
// PDF bzw. SVG mit Auswahl
bool exportPdf(const Canvas& canvas, const QString& path, const ExportOptions& options, QString* error = nullptr);
bool exportSvg(const Canvas& canvas, const QString& path, const ExportOptions& options, QString* error = nullptr);
QByteArray areaSvg(const Canvas& canvas, const ExportOptions& options);
// Encapsulated PostScript (Level 3): Pfade, Verläufe als Schattierung, Bilder. PostScript kennt keine
// Transparenz: Durchsichtiges wird reduziert wie in Illustrator – Deckendes bleibt Vektor,
// jede durchsichtige Stelle wird als Bild des fertigen Ergebnisses (flattenDpi) genau in ihrer Form
// beschnitten eingesetzt
QByteArray areaEps(const Canvas& canvas, const ExportOptions& options);
bool exportEps(const Canvas& canvas, const QString& path, const ExportOptions& options, QString* error = nullptr);
// AutoCAD DXF 2004 (mm), Ebenen wie im Dokument: Flächen als Schraffur (einfarbig oder Verlauf,
// mit Transparenz), Konturen als Linienzug oder Spline (Bézierkurven exakt) mit Linienstärke,
// Bilder als IMAGE mit PNG-Datei daneben (Beschneidung im Alphakanal). Was DXF nicht kennt
// (Mischmodi, Muster, mehrfarbige Verläufe) kommt gerastert als Bild in genau der Form.
// images: die zu speichernden PNG-Dateien (Name relativ zur Zeichnung)
QByteArray areaDxf(const Canvas& canvas, const ExportOptions& options, QList<std::pair<QString, QImage>>* images = nullptr,
                   const QString& imageBaseName = QString());
bool exportDxf(const Canvas& canvas, const QString& path, const ExportOptions& options, QString* error = nullptr);
// CDR in Version 16 (X6, Standard) oder 13 (X3): Kurven mit Füllung (einfarbig, Verlauf) und Kontur,
// je Objekt eine Gruppe, Ebenen wie im Dokument. Ganze Seite: alle Seiten; Auswahl oder Ausschnitt:
// nur diese. Durchsicht, Mischmodi und Bilder fehlen noch.
QByteArray areaCdr(const Canvas& canvas, const ExportOptions& options, QString* error = nullptr, bool version13 = false);
bool exportCdr(const Canvas& canvas, const QString& path, const ExportOptions& options, QString* error = nullptr,
               bool version13 = false);
// Umriss der Auswahl als eine Fläche in mm (Konturen als Flächen, Überlappungen vereinigt) – für
// den Export als Schriftzeichen
QPainterPath selectionOutline(const Canvas& canvas, const ExportOptions& options);
// Adobe Illustrator: PDF-kompatible AI-Datei (wie Illustrator selbst sie speichert)
bool exportAi(const Canvas& canvas, const QString& path, const ExportOptions& options, QString* error = nullptr);
// PNG, JPEG, TIFF, BMP … nach Dateiendung; transparent = ohne Hintergrund (falls das Format kann)
bool exportBitmap(const Canvas& canvas, const QString& path, int page, double dpi, bool transparent, QString* error = nullptr);
bool exportSvg(const Canvas& canvas, const QString& path, int page, QString* error = nullptr);
QByteArray pageSvg(const Canvas& canvas, int page);
// Eine HTML-Datei mit allen Seiten als eingebettetes SVG und Seitennavigation
bool exportHtml(const Canvas& canvas, const QString& path, const QString& title, QString* error = nullptr);

} // namespace output

} // namespace vek
