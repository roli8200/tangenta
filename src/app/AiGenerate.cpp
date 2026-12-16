#include "AiGenerate.h"

#include "AiGenerateDialog.h"
#include "AiImageDialog.h"
#include "Canvas.h"
#include "Editor.h"
#include "GroupObject.h"
#include "Icons.h"
#include "ImageObject.h"
#include "ImagePool.h"
#include "MainWindow.h"
#include "PageFormats.h"
#include "SimpleImageTools.h"
#include "SimpleRegisters.h"
#include "SimpleSidebar.h"
#include "SuperClipObject.h"
#include "Theme.h"
#include "Transaction.h"
#include "Upscale.h"

#include <QAction>
#include <QCoreApplication>
#include <QLabel>
#include <QLocale>
#include <QMainWindow>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace vek::aigen {

namespace {

QString trGen(const char* text)
{
    return QCoreApplication::translate("vek::AiGenerateDialog", text);
}

// Verhältnis zweier Seitenverhältnisse (gleich = 0), unabhängig von der Richtung
double ratioDistance(double a, double b)
{
    return std::abs(std::log(std::max(1e-6, a)) - std::log(std::max(1e-6, b)));
}

double ratioOf(const QSizeF& size)
{
    return size.height() > 1e-9 ? size.width() / size.height() : 1.0;
}

} // namespace

const QList<Style>& styles()
{
    // Reihenfolge wie die Chips im Dialog; die ersten fünf aus dem Auftrag (Foto, Illustration, Aquarell, Flach, 3D)
    static const QList<Style> list{
        {QStringLiteral("photo"), QT_TRANSLATE_NOOP("vek::AiGenerateDialog", "Foto"),
         "Style: a realistic, high-quality photograph with natural light, sharp focus and true-to-life colours."},
        {QStringLiteral("illustration"), QT_TRANSLATE_NOOP("vek::AiGenerateDialog", "Illustration"),
         "Style: a modern digital illustration with clean shapes, harmonious colours and soft shading."},
        {QStringLiteral("watercolor"), QT_TRANSLATE_NOOP("vek::AiGenerateDialog", "Aquarell"),
         "Style: a loose watercolour painting on textured paper with transparent washes and soft edges."},
        {QStringLiteral("flat"), QT_TRANSLATE_NOOP("vek::AiGenerateDialog", "Flach"),
         "Style: a flat vector-style graphic with simple geometric shapes, solid colours, no gradients and no texture."},
        {QStringLiteral("3d"), QT_TRANSLATE_NOOP("vek::AiGenerateDialog", "3D"),
         "Style: a 3D render with soft studio lighting, smooth materials and gentle shadows."},
        {QStringLiteral("drawing"), QT_TRANSLATE_NOOP("vek::AiGenerateDialog", "Zeichnung"),
         "Style: a hand-drawn pencil and ink drawing on white paper."},
        {QStringLiteral("oil"), QT_TRANSLATE_NOOP("vek::AiGenerateDialog", "Ölgemälde"),
         "Style: an oil painting on canvas with visible brushstrokes."},
        {QStringLiteral("comic"), QT_TRANSLATE_NOOP("vek::AiGenerateDialog", "Comic"),
         "Style: a comic illustration with bold black outlines and bright, flat colours."},
    };
    return list;
}

const Style* findStyle(const QString& key)
{
    for (const Style& s : styles())
        if (s.key == key)
            return &s;
    return nullptr;
}

QString styleName(const Style& style)
{
    return trGen(style.name);
}

// --- Ziel -----------------------------------------------------------------------------------------------------------

namespace {

// Gewählter Fotorahmen wie in der Seitenleiste (SimpleSidebar::selectedPhotoFrame), hier ohne Seitenleiste
const SuperClipObject* selectedFrame(const Editor& editor)
{
    const QList<const DrawObject*> selection = editor.selectedObjects();
    if (selection.size() != 1)
        return nullptr;
    const DrawObject* o = selection.first();
    if (const auto* clip = node_cast<SuperClipObject>(o))
        return SimpleSidebar::isPhotoFrame(*clip) && clip->frame() ? clip : nullptr;
    if (node_cast<GroupObject>(o)) {
        // Polaroid: Karte und Rahmen als Gruppe; genau ein Fotorahmen darin
        const SuperClipObject* found = nullptr;
        for (int i = 0; i < o->childCount(); ++i)
            if (const auto* clip = node_cast<SuperClipObject>(o->child(i)); clip && SimpleSidebar::isPhotoFrame(*clip) && clip->frame()) {
                if (found)
                    return nullptr;
                found = clip;
            }
        return found;
    }
    return nullptr;
}

} // namespace

Target target(const Editor& editor)
{
    Target t;
    t.size = editor.currentPage().size();
    if (const SuperClipObject* clip = selectedFrame(editor); clip && !editor.isLocked(clip->id())) {
        t.kind = TargetKind::Frame;
        t.id = clip->id();
        t.size = clip->frame()->boundingRect().size();
        return t;
    }
    if (const ImageObject* image = editor.selectedImage(); image && !editor.isLocked(image->id())) {
        t.kind = TargetKind::Image;
        t.id = image->id();
        t.size = upscale::placedSize(image->size(), image->transform());
    }
    return t;
}

NodeId emptyPhotoFrame(const Editor& editor)
{
    const SuperClipObject* clip = selectedFrame(editor);
    return clip && clip->contents().isEmpty() && !editor.isLocked(clip->id()) ? clip->id() : InvalidNodeId;
}

// --- Seitenverhältnis ----------------------------------------------------------------------------------------------

QString ratioText(double r)
{
    struct Known {
        double value;
        const char* text;
    };
    static const Known known[] = {{1.0, "1:1"}, {3.0 / 2.0, "3:2"}, {2.0 / 3.0, "2:3"}, {4.0 / 3.0, "4:3"}, {3.0 / 4.0, "3:4"},
                                  {16.0 / 9.0, "16:9"}, {9.0 / 16.0, "9:16"}, {5.0 / 4.0, "5:4"}, {4.0 / 5.0, "4:5"}, {21.0 / 9.0, "21:9"}};
    for (const Known& k : known)
        if (ratioDistance(r, k.value) < 0.012)
            return QString::fromLatin1(k.text);
    if (ratioDistance(r, 1.0 / std::sqrt(2.0)) < 0.012)
        return QCoreApplication::translate("vek::AiGenerateDialog", "A-Format hoch");
    if (ratioDistance(r, std::sqrt(2.0)) < 0.012)
        return QCoreApplication::translate("vek::AiGenerateDialog", "A-Format quer");
    const QLocale locale;
    return r >= 1.0 ? QStringLiteral("%1 : 1").arg(locale.toString(r, 'f', 2)) : QStringLiteral("1 : %1").arg(locale.toString(1.0 / r, 'f', 2));
}

QList<Ratio> ratios(const Target& target, const QSizeF& pageSize, const QString& pageName)
{
    QList<Ratio> list;
    if (target.kind == TargetKind::Frame)
        list << Ratio{QStringLiteral("frame"),
                      QCoreApplication::translate("vek::AiGenerateDialog", "Wie der Rahmen (%1)").arg(ratioText(ratioOf(target.size))),
                      ratioOf(target.size)};
    else if (target.kind == TargetKind::Image)
        list << Ratio{QStringLiteral("image"),
                      QCoreApplication::translate("vek::AiGenerateDialog", "Wie das Bild (%1)").arg(ratioText(ratioOf(target.size))),
                      ratioOf(target.size)};
    list << Ratio{QStringLiteral("page"),
                  QCoreApplication::translate("vek::AiGenerateDialog", "Wie die Seite (%1)").arg(pageName.isEmpty() ? ratioText(ratioOf(pageSize)) : pageName),
                  ratioOf(pageSize)};
    list << Ratio{QStringLiteral("1:1"), QCoreApplication::translate("vek::AiGenerateDialog", "Quadratisch (1:1)"), 1.0}
         << Ratio{QStringLiteral("3:2"), QCoreApplication::translate("vek::AiGenerateDialog", "Querformat (3:2)"), 3.0 / 2.0}
         << Ratio{QStringLiteral("2:3"), QCoreApplication::translate("vek::AiGenerateDialog", "Hochformat (2:3)"), 2.0 / 3.0}
         << Ratio{QStringLiteral("16:9"), QCoreApplication::translate("vek::AiGenerateDialog", "Breitbild (16:9)"), 16.0 / 9.0};
    return list;
}

QSize openAiSize(double ratio)
{
    // gpt-image: 1024 × 1024, 1536 × 1024, 1024 × 1536 – das nächste Verhältnis, der Rest wird zugeschnitten
    const QList<QSize> sizes{{1024, 1024}, {1536, 1024}, {1024, 1536}};
    QSize best = sizes.first();
    for (const QSize& s : sizes)
        if (ratioDistance(ratioOf(QSizeF(s)), ratio) < ratioDistance(ratioOf(QSizeF(best)), ratio))
            best = s;
    return best;
}

QString geminiAspect(double ratio)
{
    // Seitenverhältnisse, die Gemini für Bilder kennt (imageConfig.aspectRatio)
    static const char* const aspects[] = {"1:1", "2:3", "3:2", "3:4", "4:3", "4:5", "5:4", "9:16", "16:9", "21:9"};
    QString best;
    double bestDistance = 1e9;
    for (const char* a : aspects) {
        const QStringList parts = QString::fromLatin1(a).split(QLatin1Char(':'));
        const double value = parts[0].toDouble() / parts[1].toDouble();
        if (const double d = ratioDistance(value, ratio); d < bestDistance) {
            bestDistance = d;
            best = QString::fromLatin1(a);
        }
    }
    return best;
}

QSize cropSize(const QSize& size, double ratio)
{
    if (size.isEmpty() || ratio <= 0)
        return size;
    const double current = double(size.width()) / size.height();
    if (std::abs(current - ratio) < 1e-9)
        return size;
    if (current > ratio) // zu breit: links und rechts weg
        return {std::clamp(int(std::lround(size.height() * ratio)), 1, size.width()), size.height()};
    return {size.width(), std::clamp(int(std::lround(size.width() / ratio)), 1, size.height())};
}

QImage cropToRatio(const QImage& image, double ratio)
{
    const QSize s = cropSize(image.size(), ratio);
    if (s == image.size())
        return image;
    return image.copy(QRect(QPoint((image.width() - s.width()) / 2, (image.height() - s.height()) / 2), s));
}

// --- Auftrag ---------------------------------------------------------------------------------------------------------

QString prompt(const QString& description, const QString& styleKey, double ratio)
{
    QString text = QStringLiteral("Create an image of the following description (it may be written in German or another language): ");
    text += description.trimmed();
    if (!text.endsWith(QLatin1Char('.')))
        text += QLatin1Char('.');
    if (const Style* s = findStyle(styleKey))
        text += QLatin1Char(' ') + QString::fromLatin1(s->prompt);
    const QString format = ratio > 1.05 ? QStringLiteral("landscape") : ratio < 0.95 ? QStringLiteral("portrait") : QStringLiteral("square");
    text += QStringLiteral(" Compose it for a %1 format with an aspect ratio of about %2; keep the main subject well inside the frame, "
                           "the edges may be cropped slightly.")
                .arg(format, QString::number(ratio, 'f', 2));
    text += QStringLiteral(" Do not add any text, letters, logos, watermarks, signatures or borders unless the description asks for them.");
    return text;
}

QString objectName(const QString& description, const QString& provider, const QString& model)
{
    QString d = description.simplified();
    if (d.size() > 60) {
        // an der Wortgrenze kürzen
        int cut = int(d.lastIndexOf(QLatin1Char(' '), 58));
        if (cut < 30)
            cut = 58;
        d = d.left(cut) + QStringLiteral(" …");
    }
    const QString source = model.isEmpty() ? provider : QStringLiteral("%1, %2").arg(provider, model);
    return QCoreApplication::translate("vek::AiGenerateDialog", "KI-Bild (%1): %2").arg(source, d);
}

// --- Einfügen --------------------------------------------------------------------------------------------------------

QSizeF insertSize(const QSizeF& pageSize, double ratio, bool fillPage)
{
    if (fillPage)
        return pageSize;
    const QSizeF box = pageSize * 0.6;
    QSizeF size(box.width(), box.width() / std::max(1e-6, ratio));
    if (size.height() > box.height())
        size = QSizeF(box.height() * ratio, box.height());
    return size;
}

double dpiFor(const QSize& pixels, const QSizeF& mm)
{
    return mm.width() > 1e-9 ? pixels.width() / (mm.width() / 25.4) : 0.0;
}

NodeId place(Editor& editor, const QImage& image, Placement how, const Target& target, bool fillPage, const QString& name,
             const QString& altText)
{
    if (image.isNull())
        return InvalidNodeId;
    const QString label = QCoreApplication::translate("vek::AiGenerateDialog", "Bild mit KI erzeugen");
    Document& doc = editor.document();
    switch (how) {
    case Placement::Insert: {
        const NodeId layer = editor.activeLayer();
        if (layer == InvalidNodeId)
            return InvalidNodeId;
        const QString key = imagepool::addImage(image, 8);
        if (key.isEmpty())
            return InvalidNodeId;
        const QSizeF page = editor.currentPage().size();
        const QSizeF size = insertSize(page, double(image.width()) / image.height(), fillPage);
        const QPointF c = QRectF(QPointF(0, 0), page).center();
        auto object = std::make_unique<ImageObject>(key, size);
        object->setTransform(QTransform::fromTranslate(c.x() - size.width() / 2.0, c.y() - size.height() / 2.0));
        object->setName(name);
        object->setAltText(altText);
        Transaction tx(doc, label);
        const NodeId id = tx.insert(layer, -1, std::move(object));
        tx.commit();
        editor.setSelection({id});
        return id;
    }
    case Placement::Frame: {
        if (target.kind != TargetKind::Frame || !doc.findAs<SuperClipObject>(target.id))
            return InvalidNodeId;
        const QString key = imagepool::addImage(image, 8);
        if (key.isEmpty())
            return InvalidNodeId;
        // vorhandener Befehl der Seitenleiste (deckend, mittig), dazu der Alternativtext: zusammen ein Schritt
        const std::size_t mark = doc.undoMark();
        const NodeId id = editor.fillPhotoFrame(target.id, imagepool::encoded(key), name, label);
        if (id == InvalidNodeId)
            return InvalidNodeId;
        if (!altText.isEmpty()) {
            Transaction tx(doc, label);
            tx.modify<DrawObject>(id, [&altText](DrawObject& o) { o.setAltText(altText); });
            tx.commit();
        }
        doc.mergeUndo(mark, label);
        return id;
    }
    case Placement::Replace: {
        const auto* old = target.kind == TargetKind::Image ? doc.findAs<ImageObject>(target.id) : nullptr;
        if (!old || editor.isLocked(target.id))
            return InvalidNodeId;
        // Lage, Grösse, Rahmen und Effekte bleiben: die Pixel bekommen das Seitenverhältnis des Bildes
        const QString key = imagepool::addImage(cropToRatio(image, ratioOf(old->size())), 8);
        if (key.isEmpty())
            return InvalidNodeId;
        Transaction tx(doc, label);
        tx.modify<ImageObject>(target.id, [&](ImageObject& o) {
            o.setKey(key);
            o.setName(name);
            o.setAltText(altText);
        });
        tx.commit();
        editor.setSelection({target.id});
        return target.id;
    }
    }
    return InvalidNodeId;
}

// --- Ablauf ----------------------------------------------------------------------------------------------------------

bool trigger(QWidget* from, const QString& description)
{
    QWidget* top = from ? from->window() : nullptr;
    auto* action = top ? top->findChild<QAction*>(QLatin1String(kActionName)) : nullptr;
    if (!action)
        return false;
    action->setProperty("description", description);
    action->trigger();
    return true;
}

void run(MainWindow& window, const QString& description)
{
    if (window.isDocumentless()) {
        window.statusBar()->showMessage(QCoreApplication::translate("vek::AiGenerateDialog", "Zuerst ein Dokument anlegen oder öffnen."), 6000);
        return;
    }
    Editor& editor = window.canvas()->editor();
    const Target where = target(editor);
    const QSizeF page = editor.currentPage().size();
    // Druck: Papierformate (Bildschirmformate in Pixeln brauchen keine 300 dpi)
    const std::optional<pageformat::Format> format = pageformat::match(page);
    const bool print = !(format && format->screen());
    AiGenerateDialog dialog(where, page, pageformat::name(page), print, &window);
    dialog.setDescription(description);
    QObject::connect(&dialog, &AiGenerateDialog::accountSetupRequested, &dialog, [&window, &dialog] {
        window.simpleImageTools()->setupAi();
        dialog.reloadAccounts();
    });
    if (dialog.exec() != QDialog::Accepted || dialog.resultImage().isNull())
        return;
    const NodeId id = place(editor, dialog.resultImage(), dialog.placement(), where, dialog.resultFillsPage(),
                            objectName(dialog.description(), dialog.resultProvider(), dialog.resultModel()), dialog.description());
    const auto* image = id != InvalidNodeId ? editor.document().findAs<ImageObject>(id) : nullptr;
    if (!image) {
        QMessageBox::warning(&window, QCoreApplication::translate("vek::AiGenerateDialog", "Bild mit KI erzeugen"), QCoreApplication::translate("vek::AiGenerateDialog", "Das Bild liess sich nicht einsetzen (Rahmen oder Bild gesperrt?)."));
        return;
    }
    const QSize pixels = image->pixelSize();
    const double dpi = upscale::effectiveDpi(pixels, image->size(), image->transform());
    window.statusBar()->showMessage(QCoreApplication::translate("vek::AiGenerateDialog", "KI-Bild eingesetzt: %1 × %2 Pixel, in dieser Grösse etwa %3 dpi.")
                                        .arg(pixels.width())
                                        .arg(pixels.height())
                                        .arg(qRound(dpi)),
                                    10000);
    // Für den Druck: «Auflösung mit KI erhöhen» mit dem neuen Bild (im Rahmen: das Bild darin)
    if (dialog.upscaleAfter() && print && dpi < 295.0) {
        const QList<NodeId> before = editor.selection();
        editor.setSelection({id});
        if (editor.selectedImage())
            window.upscaleImagesWithAi();
        if (where.kind == TargetKind::Frame && dialog.placement() == Placement::Frame)
            editor.setSelection(before);
    }
}

// --- Einstiege in «Einfach» -------------------------------------------------------------------------------------------

namespace {

// Beispielsatz als Link in der Akzentfarbe, bricht in einer schmalen Seitenleiste um
QLabel* exampleLink(const QString& text, QWidget* parent)
{
    auto* l = new QLabel(parent);
    l->setWordWrap(true);
    l->setTextFormat(Qt::RichText);
    l->setTextInteractionFlags(Qt::LinksAccessibleByMouse | Qt::LinksAccessibleByKeyboard);
    l->setCursor(Qt::PointingHandCursor);
    theme::bind(l, [l, text] {
        l->setText(QStringLiteral("<a href=\"example\" style=\"color: %1; text-decoration: none;\">«%2»</a>")
                       .arg(theme::hex(theme::Ui::Accent), text.toHtmlEscaped()));
    });
    return l;
}

void openFrom(QWidget* from, const QString& description)
{
    if (!trigger(from, description))
        if (auto* window = qobject_cast<QMainWindow*>(from->window()))
            window->statusBar()->showMessage(QCoreApplication::translate("vek::AiGenerateDialog", "«Bild mit KI erzeugen» gibt es nur im Hauptfenster."), 6000);
}

} // namespace

QWidget* elementsBlock(QWidget* parent)
{
    auto* block = new QWidget(parent);
    block->setObjectName(QStringLiteral("simpleAiBlock"));
    auto* box = new QVBoxLayout(block);
    box->setContentsMargins(0, 8, 0, 0);
    box->setSpacing(4);
    box->addWidget(simple::sectionLabel(QCoreApplication::translate("vek::AiGenerateDialog", "KI-Bilder"), block));
    QPushButton* open = simple::bigButton(QCoreApplication::translate("vek::AiGenerateDialog", "Bild mit KI erzeugen …"),
                                          QCoreApplication::translate("vek::AiGenerateDialog", "Beschreiben, was das Bild zeigen soll: die KI malt 2 bis 4 Varianten"),
                                          icon(QStringLiteral("bitmap-ai")), block);
    open->setObjectName(QStringLiteral("simpleAiGenerate"));
    QObject::connect(open, &QPushButton::clicked, block, [block] { openFrom(block, QString()); });
    box->addWidget(open);
    // Beispiele wie im Vorbild: ein Klick öffnet den Dialog mit diesem Satz
    for (const QString& example : {QCoreApplication::translate("vek::AiGenerateDialog", "Sonnenblumenfeld im Abendlicht, im Hintergrund Berge"),
                                   QCoreApplication::translate("vek::AiGenerateDialog", "Bergsee mit Alpenpanorama im Herbst")}) {
        QLabel* link = exampleLink(example, block);
        link->setObjectName(QStringLiteral("simpleAiExample"));
        link->setToolTip(QCoreApplication::translate("vek::AiGenerateDialog", "Mit diesem Beispiel beginnen"));
        QObject::connect(link, &QLabel::linkActivated, block, [block, example] { openFrom(block, example); });
        box->addWidget(link);
    }
    return block;
}

QWidget* searchSuggestion(const QString& query, QWidget* parent)
{
    QPushButton* b = simple::bigButton(QCoreApplication::translate("vek::AiGenerateDialog", "Bild mit KI erzeugen: «%1»").arg(query.trimmed()),
                                       QCoreApplication::translate("vek::AiGenerateDialog", "Kein passendes Element? Die KI malt ein Bild nach Ihrer Beschreibung."),
                                       icon(QStringLiteral("bitmap-ai")), parent);
    b->setObjectName(QStringLiteral("simpleAiSuggestion"));
    theme::bind(b, [b] { b->setStyleSheet(simple::registerStyleSheet()); }); // auch ausserhalb der Register (Bildersuche)
    const QString text = query.trimmed();
    QObject::connect(b, &QPushButton::clicked, b, [b, text] { openFrom(b, text); });
    return b;
}

} // namespace vek::aigen
