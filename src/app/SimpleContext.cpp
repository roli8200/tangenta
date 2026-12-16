// Gemeinsame Befehle der Kontextleiste und des Kontextmenüs von «Einfach» (ROKA 15.12.2026)
#include "SimpleContext.h"

#include "Canvas.h"
#include "Icons.h"
#include "PickTool.h"

#include <QCursor>

namespace vek::simple {

QList<PageAlignment> pageAlignments()
{
    using H = align::H;
    using V = align::V;
    return {
        {QStringLiteral("simpleAlignLeft"), QStringLiteral("obj-align-left"), QObject::tr("Links"), H::Left, V::None},
        {QStringLiteral("simpleAlignCenter"), QStringLiteral("obj-align-hcenter"), QObject::tr("Zentriert"), H::Center, V::None},
        {QStringLiteral("simpleAlignRight"), QStringLiteral("obj-align-right"), QObject::tr("Rechts"), H::Right, V::None},
        {QStringLiteral("simpleAlignTop"), QStringLiteral("obj-align-top"), QObject::tr("Oben"), H::None, V::Top},
        {QStringLiteral("simpleAlignMiddle"), QStringLiteral("obj-align-vcenter"), QObject::tr("Mitte"), H::None, V::Center},
        {QStringLiteral("simpleAlignBottom"), QStringLiteral("obj-align-bottom"), QObject::tr("Unten"), H::None, V::Bottom},
    };
}

QList<ArrangeStep> arrangeSteps()
{
    using A = Editor::Arrange;
    return {
        {QStringLiteral("simpleToFront"), QStringLiteral("arrange-front"), QObject::tr("Ganz nach vorne"), A::ToLayerFront},
        {QStringLiteral("simpleForward"), QStringLiteral("arrange-forward"), QObject::tr("Nach vorne"), A::ForwardOne},
        {QStringLiteral("simpleBackward"), QStringLiteral("arrange-backward"), QObject::tr("Nach hinten"), A::BackOne},
        {QStringLiteral("simpleToBack"), QStringLiteral("arrange-back"), QObject::tr("Ganz nach hinten"), A::ToLayerBack},
    };
}

bool startFormatTransfer(Canvas& canvas, const std::function<void(const QString&)>& message)
{
    Editor& ed = canvas.editor();
    const QList<NodeId> selection = ed.selection();
    auto tell = [&message](const QString& text) {
        if (message)
            message(text);
    };
    if (selection.size() != 1) {
        tell(QObject::tr("Wählen Sie zuerst genau ein Objekt aus, dessen Format Sie übertragen möchten."));
        return false;
    }
    const NodeId source = selection.first();
    if (canvas.toolId() != ToolId::Pick)
        canvas.setTool(ToolId::Pick);
    canvas.pickTool().beginPickTarget([&canvas, source, message](NodeId target) {
        Editor& editor = canvas.editor();
        const bool done = editor.transferFormat(source, target);
        if (done)
            editor.setSelection({target});
        if (message)
            message(done ? QObject::tr("Format übertragen.") : QObject::tr("Dieses Objekt hat das Format schon oder ist gesperrt."));
    });
    // Farbroller als Mauszeiger, bis das Ziel angeklickt ist
    canvas.setCursor(QCursor(icon(QStringLiteral("format-painter")).pixmap(24, 24), 5, 21));
    tell(QObject::tr("Klicken Sie auf das Objekt, das dieses Format bekommen soll (Esc bricht ab)."));
    return true;
}

} // namespace vek::simple
