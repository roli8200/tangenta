#pragma once

#include "PdfSettings.h"

#include <QFrame>
#include <QList>
#include <QString>
#include <QStringList>

#include <functional>

class QAbstractButton;
class QButtonGroup;
class QLabel;
class QLineEdit;
class QPushButton;
class QRadioButton;

namespace vek {

class Canvas;

namespace impose {
struct Settings;
}

// «Herunterladen» der Perspektive «Einfach» (ROKA 14.12.2026, Etappe B2): ein Zweck statt eines Formats. Alles läuft über
// die vorhandene Ausgabe (Ausschiessen › Für den Druck vorbereiten mit exportImposedPdf, pdfexport::exportPdf,
// output::exportImage, output::exportSvg); hier stehen nur die Vorgaben je Zweck.
namespace download {

enum class Purpose : int {
    PrintPdf, // PDF für die Druckerei: Endformat + Anschnitt (Vorgabe 3 mm), fehlender Anschnitt gespiegelt, Druckvorstufe
    SendPdf,  // PDF zum Verschicken: klein, Schriften eingebettet
    Png,      // Bild PNG, je Seite eine Datei
    Jpg,      // Bild JPG, je Seite eine Datei
    Svg,      // SVG, je Seite eine Datei
};

QList<Purpose> purposes();
QString title(Purpose purpose);
QString description(Purpose purpose);
QString suffix(Purpose purpose);
QString iconName(Purpose purpose);
// Filter des Dateidialogs
QString fileFilter(Purpose purpose);

// Anschnitt für die Druckerei: der des Dokuments (Optionen › Dokument › Seitengrösse), sonst 3 mm
double printBleed();
// Ausschiessen › Für den Druck vorbereiten: Endformat + Anschnitt, fehlender Anschnitt ergänzt, ohne Marken
impose::Settings printImposition(double bleed);
// PDF-Einstellungen: Druckerei = Voreinstellung «Druckvorstufe», Verschicken = klein (RGB, 150 dpi, Schriften eingebettet)
PdfSettings pdfSettings(Purpose purpose, const QList<int>& pages, int pageCount);
// Auflösung der Bilder (Bildschirmformate: genau ihre Pixel)
double imageDpi(const Canvas& canvas, int page);

// Dateien für Bild und SVG: eine Seite = path, mehrere = «Name-1.png», «Name-2.png» … (Seitennummer)
QStringList pageFiles(const QString& path, const QList<int>& pages);
// Schreibt die Datei(en); written = geschriebene Dateien, notes = was ohne Ghostscript fehlt
bool write(const Canvas& canvas, Purpose purpose, const QList<int>& pages, const QString& path, const QString& title,
           QStringList* written, QString* error = nullptr, QStringList* notes = nullptr);

// Wahl der Datei: Dateidialog; Tests setzen einen eigenen Anbieter (leer = Abbrechen)
using PathProvider = std::function<QString(QWidget* parent, Purpose purpose, const QString& suggestion)>;
void setPathProvider(PathProvider provider);
QString askPath(QWidget* parent, Purpose purpose, const QString& suggestion);

} // namespace download

// Aufklapper unter dem Knopf «Herunterladen»: Zwecke mit Kurzbeschreibung, Seiten (alle oder «1-3»), Knopf
// «Herunterladen». Das Hauptfenster fragt danach nach der Datei und schreibt sie.
class DownloadPanel : public QFrame {
    Q_OBJECT

public:
    DownloadPanel(int pageCount, int currentPage, QWidget* parent = nullptr);

    download::Purpose purpose() const;
    void setPurpose(download::Purpose purpose);
    // Gewählte Seiten (0-basiert); leer = ungültige Eingabe
    QList<int> pages() const;
    void setPagesText(const QString& text); // leer = alle
    QAbstractButton* purposeButton(download::Purpose purpose) const;
    QRadioButton* allPagesButton() const { return m_all; }
    QRadioButton* somePagesButton() const { return m_some; }
    QLineEdit* pagesField() const { return m_pages; }
    QPushButton* downloadButton() const { return m_go; }
    // «Vor dem Druck prüfen …» unter «PDF für die Druckerei» (Teil C)
    QPushButton* checkButton() const { return m_check; }
    // Unter anchor aufklappen, rechtsbündig
    void popup(QWidget* anchor);

signals:
    void downloadRequested(vek::download::Purpose purpose, const QList<int>& pages);
    void checkRequested(const QList<int>& pages);

private:
    void updateState();

    int m_pageCount = 1;
    QButtonGroup* m_purposes = nullptr;
    QRadioButton* m_all = nullptr;
    QRadioButton* m_some = nullptr;
    QLineEdit* m_pages = nullptr;
    QLabel* m_problem = nullptr;
    QPushButton* m_go = nullptr;
    QPushButton* m_check = nullptr;
};

} // namespace vek
