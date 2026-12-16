// Links und Alternativtext (ROKA 15.12.2026, Teil D der Lücken zum Online-Gestaltungsprogramm): Befehle «Link …» und
// «Alternativtext …» im Menü Bearbeiten, im Kontextmenü und beim Schreiben; Strg+H
#include "MainWindow.h"

#include "Canvas.h"
#include "DrawObject.h"
#include "Editor.h"
#include "Hyperlink.h"
#include "Icons.h"
#include "LinkDialog.h"
#include "ObjectManager.h"
#include "Output.h"
#include "Page.h"
#include "TextTool.h"

#include <QAction>
#include <QImage>
#include <QMenu>
#include <QStatusBar>
#include <QTextCursor>

#include <algorithm>
#include <cmath>

namespace vek {

namespace {

QStringList pageNames(const Document& doc)
{
    QStringList names;
    for (int i = 0; i < doc.pageCount(); ++i)
        names << doc.page(i).name();
    return names;
}

QString shortened(QString text, int max = 40)
{
    text = text.simplified();
    return text.size() > max ? text.left(max - 1) + QChar(0x2026) : text;
}

} // namespace

void MainWindow::createLinkActions(QMenu* edit)
{
    // Strg+H («H» wie Hyperlink, ROKA 15.12.2026) in beiden Perspektiven; beim Schreiben fängt das Textwerkzeug die Taste ab
    // und verlinkt die Textstelle. Strg+K bleibt überall «Kombination aufheben».
    m_hyperlink = edit->addAction(icon(QStringLiteral("hyperlink")), tr("&Link …"), QKeySequence(Qt::CTRL | Qt::Key_H), this, [this] { editHyperlink(); });
    m_hyperlink->setObjectName(QStringLiteral("objectLink"));
    m_hyperlink->setStatusTip(tr("Webadresse, Mail, Telefonnummer oder Seite an die Auswahl bzw. den markierten Text hängen; im PDF anklickbar"));
    m_altText = edit->addAction(icon(QStringLiteral("alt-text")), tr("&Alternativtext …"), this, [this] { editAltText(); });
    m_altText->setObjectName(QStringLiteral("objectAltText"));
    m_altText->setStatusTip(tr("Kurze Beschreibung eines Bildes oder einer Grafik für Bildschirmleser (PDF, SVG, HTML)"));
    m_selectionActions << m_altText;
    m_canvas->textTool().setLinkRequest([this] { editHyperlink(); });
}

void MainWindow::editHyperlink()
{
    const Document& doc = m_editor.document();
    TextTool& tool = m_canvas->textTool();
    if (m_canvas->toolId() == ToolId::Text && tool.editing()) {
        // Textstelle: die Markierung, sonst der Link unter der Schreibmarke, sonst das Wort
        if (!tool.selectForLink()) {
            statusBar()->showMessage(tr("Markieren Sie zuerst den Text, der zum Link werden soll."), 6000);
            return;
        }
        const QString current = tool.currentFormat().hyperlink;
        const QString selected = tool.cursor().selectedText().replace(QChar::ParagraphSeparator, QLatin1Char(' '));
        LinkDialog dialog(current, pageNames(doc), tr("Für den markierten Text «%1»").arg(shortened(selected)), true, this);
        if (dialog.exec() != QDialog::Accepted)
            return;
        const QString url = dialog.url();
        const bool underline = dialog.underline();
        tool.applyFormat([&url, underline](CharFormat& f) {
            if (url.isEmpty() && !f.hyperlink.isEmpty())
                f.underline = false; // mit dem Link geht seine Unterstreichung
            f.hyperlink = url;
            if (!url.isEmpty() && underline)
                f.underline = true;
        });
        m_canvas->setFocus();
        m_canvas->update();
        return;
    }
    const QList<const DrawObject*> objects = m_editor.selectedObjects();
    if (objects.isEmpty()) {
        statusBar()->showMessage(tr("Wählen Sie zuerst ein Objekt aus oder markieren Sie beim Schreiben Text."), 6000);
        return;
    }
    QList<NodeId> ids;
    for (const DrawObject* o : objects)
        ids << o->id();
    const QString first = objects.first()->hyperlink();
    const bool same = std::all_of(objects.begin(), objects.end(), [&first](const DrawObject* o) { return o->hyperlink() == first; });
    const QString subject = objects.size() == 1 ? tr("Für «%1»").arg(shortened(displayName(*objects.first())))
                                                : tr("Für %1 markierte Objekte").arg(objects.size());
    LinkDialog dialog(same ? first : QString(), pageNames(doc), subject, false, this);
    if (dialog.exec() == QDialog::Accepted)
        m_editor.setObjectsHyperlink(ids, dialog.url());
}

void MainWindow::editAltText()
{
    const QList<const DrawObject*> objects = m_editor.selectedObjects();
    if (objects.isEmpty()) {
        statusBar()->showMessage(tr("Wählen Sie zuerst ein Bild oder eine Grafik aus."), 6000);
        return;
    }
    QList<NodeId> ids;
    for (const DrawObject* o : objects)
        ids << o->id();
    const QString first = objects.first()->altText();
    const bool same = std::all_of(objects.begin(), objects.end(), [&first](const DrawObject* o) { return o->altText() == first; });
    // Vorschau der Auswahl, damit man beschreibt, was man sieht (höchstens 160 px)
    QPixmap preview;
    {
        output::ExportOptions o;
        o.page = m_editor.currentPageIndex();
        o.only = ids;
        const QRectF area = output::exportArea(*m_canvas, o);
        const double longest = std::max(area.width(), area.height());
        if (longest > 0.01) {
            o.dpi = std::clamp(160.0 / (longest / 25.4), 5.0, 600.0);
            o.transparent = false;
            const QImage image = output::renderImage(*m_canvas, o);
            if (!image.isNull())
                preview = QPixmap::fromImage(image.scaled(QSize(160, 160), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        }
    }
    AltTextDialog dialog(same ? first : QString(), preview, this);
    if (dialog.exec() == QDialog::Accepted)
        m_editor.setObjectsAltText(ids, dialog.text());
}

} // namespace vek
