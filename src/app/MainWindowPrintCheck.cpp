// Vor dem Druck prüfen, Sicherheitsabstand und Spalten im Hauptfenster (ROKA 15.12.2026, Lücken zum
// Online-Gestaltungsprogramm, Teil C). Die Prüfung steht in PrintCheck.cpp, die Liste in PrintCheckDialog.cpp.
#include "MainWindow.h"

#include "Canvas.h"
#include "PrintCheck.h"
#include "PrintCheckDialog.h"
#include "SimpleColumnsDialog.h"
#include "SimpleDownload.h"

#include <QStatusBar>

namespace vek {

void MainWindow::showPrintCheck(const QList<int>& pages)
{
    if (m_documentless)
        return;
    const QList<int> chosen = pages.isEmpty() ? allPages() : pages;
    PrintCheckDialog dialog(*m_canvas, chosen, this);
    dialog.setUpscaleHandler([this] { upscaleImagesWithAi(); });
    bool download = false;
    connect(&dialog, &PrintCheckDialog::downloadRequested, this, [&download] { download = true; });
    dialog.exec();
    if (!download)
        return;
    // Eben geprüft: nicht gleich noch einmal fragen
    m_printChecked = true;
    downloadFor(int(download::Purpose::PrintPdf), chosen);
    m_printChecked = false;
}

bool MainWindow::checkBeforePrint(const QList<int>& pages)
{
    if (m_printChecked)
        return true;
    if (printcheck::problemCount(printcheck::run(*m_canvas, printcheck::settingsFor(pages))) == 0)
        return true; // nur Hinweise oder gar nichts: gleich herunterladen
    PrintCheckDialog dialog(*m_canvas, pages, this);
    dialog.setDownloadMode(true);
    dialog.setUpscaleHandler([this] { upscaleImagesWithAi(); });
    const bool go = dialog.exec() == QDialog::Accepted;
    if (dialog.cancelledByGoTo())
        statusBar()->showMessage(tr("Herunterladen abgebrochen: Das gewählte Objekt braucht noch Arbeit. Danach erneut «Herunterladen»."), 10000);
    return go;
}

void MainWindow::showColumnGuides()
{
    if (m_documentless)
        return;
    SimpleColumnsDialog dialog(m_editor.currentPage().size(), this);
    const int result = dialog.exec();
    if (result == QDialog::Accepted)
        SimpleColumnsDialog::apply(m_editor, dialog.guides(), dialog.allPages());
    else if (result == SimpleColumnsDialog::Removed)
        SimpleColumnsDialog::remove(m_editor);
    m_canvas->update();
}

} // namespace vek
