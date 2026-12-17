// tangenta-element-export: Elementdaten (resources/elements) schreiben, normieren und als Kontaktbögen zeichnen
// (src/app/ElementExport.h). Ohne Bildschirm.
#include "ElementExport.h"

#include <QApplication>

int main(int argc, char* argv[])
{
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM"))
        qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    QStringList args = QCoreApplication::arguments();
    args.removeFirst();
    return vek::simple::elementexport::run(args);
}
