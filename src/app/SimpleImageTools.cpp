#include "SimpleImageTools.h"

#include "Ai.h"
#include "AiArtDialog.h"
#include "AiExpandDialog.h"
#include "AiImageDialog.h"
#include "AiPanel.h"
#include "BitmapFilters.h"
#include "Busy.h"
#include "Canvas.h"
#include "CurveObject.h"
#include "CutTools.h"
#include "CutoutAssistant.h"
#include "Editor.h"
#include "ImageDialogs.h"
#include "ImageObject.h"
#include "MainWindow.h"
#include "Matting.h"
#include "Options.h"
#include "OptionsDialog.h"
#include "SimpleImagePages.h"
#include "SubjectFinder.h"

#include <QAction>
#include <QApplication>
#include <QDockWidget>
#include <QHBoxLayout>
#include <QLinearGradient>
#include <QMenu>
#include <QPainter>
#include <QPushButton>
#include <QStatusBar>
#include <QThread>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace vek {

namespace simpleimage {

namespace {

// Pixelwert, der bei einem Bild mit 1200 Pixeln langer Seite at beträgt (Werte der Effekte sind für etwa so grosse
// Fotos abgestimmt); so sieht das Ergebnis bei jeder Auflösung gleich aus
int px(double at, double longSide)
{
    return std::max(1, int(std::lround(at * longSide / 1200.0)));
}

int lerp(double from, double to, double t)
{
    return int(std::lround(from + (to - from) * t));
}

QList<Preset> makePresets()
{
    using V = QList<int>;
    QList<Preset> list;
    // Künstlerische Striche: Zeichenmodelle (Bleistift, Kohle), Malstile und Stiltransfer (Impressionismus mit Vorbild)
    list << Preset{QStringLiteral("pencil"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Bleistift"), Group::Art, QStringLiteral("art.sketch"), 100, true,
                   [](V& v, double, double l) { v[0] = std::min(20, px(3, l)); }};
    list << Preset{QStringLiteral("charcoal"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Kohle"), Group::Art, QStringLiteral("art.charcoal"), 100, true,
                   [](V& v, double, double l) { v[0] = std::min(20, px(3, l)); }};
    list << Preset{QStringLiteral("watercolor"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Aquarell"), Group::Art, QStringLiteral("art.watercolor"), 100,
                   true, [](V& v, double, double l) { v[0] = std::min(50, px(5, l)); }};
    list << Preset{QStringLiteral("oil"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Ölfarbe"), Group::Art, QStringLiteral("art.oilpaint"), 100, true};
    // Malstile des Impressionismus (Stil = Index der Auswahl im Effekt; Monet mit der Malstruktur des Vorbilds)
    const std::pair<const char*, int> painters[] = {{QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Monet"), 1},
                                                    {QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Renoir"), 2},
                                                    {QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Van Gogh"), 5},
                                                    {QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Seurat"), 6},
                                                    {QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Cézanne"), 7}};
    for (const auto& [name, style] : painters)
        list << Preset{QStringLiteral("painter-%1").arg(style), name, Group::Art, QStringLiteral("art.impressionism"), 100, true,
                       [style](V& v, double, double l) {
                           v[0] = std::clamp(px(16, l), 3, 100);
                           v[4] = style;
                       }};
    // Fotofilter: Bildanpassung, Schwarzweiss/Duoton, Unschärfe, Schärfe, Automatisch anpassen
    list << Preset{QStringLiteral("auto"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Automatisch"), Group::Photo, QStringLiteral("adjust.auto"), 100, true,
                   {}, QStringLiteral("adjust.lab")};
    list << Preset{QStringLiteral("warm"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Wärmer"), Group::Photo, QStringLiteral("adjust.lab"), 50, false,
                   [](V& v, double s, double) { v[0] = lerp(0, 60, s); }};
    list << Preset{QStringLiteral("cool"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Kühler"), Group::Photo, QStringLiteral("adjust.lab"), 50, false,
                   [](V& v, double s, double) { v[0] = lerp(0, -60, s); }};
    list << Preset{QStringLiteral("bright"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Heller"), Group::Photo, QStringLiteral("adjust.lab"), 50, false,
                   [](V& v, double s, double) {
                       v[3] = lerp(0, 50, s);
                       v[6] = lerp(0, 30, s);
                   }};
    list << Preset{QStringLiteral("vivid"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Kräftiger"), Group::Photo, QStringLiteral("adjust.lab"), 50, false,
                   [](V& v, double s, double) {
                       v[2] = lerp(0, 60, s);
                       v[4] = lerp(0, 25, s);
                   }};
    list << Preset{QStringLiteral("gray"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Schwarzweiss"), Group::Photo, QStringLiteral("mode.gray8"), 100, true,
                   {}, QStringLiteral("adjust.lab")};
    list << Preset{QStringLiteral("sepia"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Duoton"), Group::Photo, QStringLiteral("mode.duotone8"), 100, true};
    list << Preset{QStringLiteral("blur"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Unschärfe"), Group::Photo, QStringLiteral("blur.gaussian"), 40, false,
                   [](V& v, double s, double l) { v[0] = std::clamp(int(std::lround(l * (0.002 + 0.02 * s))), 1, 200); }};
    list << Preset{QStringLiteral("sharpen"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Schärfer"), Group::Photo, QStringLiteral("sharpen.unsharp"), 50, false,
                   [](V& v, double s, double l) {
                       v[0] = lerp(40, 300, s);
                       v[1] = std::clamp(px(1.5, l), 1, 50);
                       v[2] = 0;
                   }};
    // Kreativ (mit Farbtransformation)
    list << Preset{QStringLiteral("vignette"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Vignette"), Group::Creative, QStringLiteral("creative.vignette"),
                   60, false, [](V& v, double s, double) { v[0] = lerp(0, 100, s); }};
    list << Preset{QStringLiteral("frame"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Rahmen"), Group::Creative, QStringLiteral("creative.frame"), 30,
                   false, [](V& v, double s, double) { v[1] = lerp(3, 40, s); }};
    list << Preset{QStringLiteral("mosaic"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Mosaik"), Group::Creative, QStringLiteral("creative.mosaic"), 30,
                   false, [](V& v, double s, double l) { v[0] = std::clamp(int(std::lround(l * (0.004 + 0.04 * s))), 2, 200); }};
    list << Preset{QStringLiteral("crystal"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Kristalle"), Group::Creative, QStringLiteral("creative.crystallize"),
                   30, false, [](V& v, double s, double l) { v[0] = std::clamp(int(std::lround(l * (0.004 + 0.04 * s))), 2, 200); }};
    list << Preset{QStringLiteral("glass"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Glasblock"), Group::Creative, QStringLiteral("creative.glassblock"),
                   30, false, [](V& v, double s, double l) { v[0] = v[1] = std::clamp(int(std::lround(l * (0.02 + 0.15 * s))), 4, 2000); }};
    list << Preset{QStringLiteral("halftone"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Farbraster"), Group::Creative, QStringLiteral("color.halftone"),
                   30, false, [](V& v, double s, double l) { v[0] = std::clamp(int(std::lround(l * (0.003 + 0.02 * s))), 2, 100); }};
    list << Preset{QStringLiteral("poster"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Plakat"), Group::Creative, QStringLiteral("art.posterize"), 50,
                   false, [](V& v, double s, double) { v[0] = lerp(12, 2, s); }};
    list << Preset{QStringLiteral("solarize"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Solarisation"), Group::Creative, QStringLiteral("color.solarize"),
                   100, true};
    list << Preset{QStringLiteral("smoke"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Rauchglas"), Group::Creative, QStringLiteral("creative.smokedglass"),
                   50, false, [](V& v, double s, double) { v[0] = lerp(0, 100, s); }};
    // 3D
    list << Preset{QStringLiteral("emboss"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Relief"), Group::ThreeD, QStringLiteral("3d.emboss"), 30, false,
                   [](V& v, double s, double) { v[0] = lerp(5, 65, s); }};
    list << Preset{QStringLiteral("sphere"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Kugel"), Group::ThreeD, QStringLiteral("3d.sphere"), 60, false,
                   [](V& v, double s, double) { v[0] = lerp(0, 100, s); }};
    list << Preset{QStringLiteral("bulge"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Ausbuchten"), Group::ThreeD, QStringLiteral("3d.pinch"), 50, false,
                   [](V& v, double s, double) { v[0] = lerp(0, 100, s); }};
    list << Preset{QStringLiteral("pinch"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Einbuchten"), Group::ThreeD, QStringLiteral("3d.pinch"), 50, false,
                   [](V& v, double s, double) { v[0] = lerp(0, -100, s); }};
    list << Preset{QStringLiteral("rotate"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Drehen"), Group::ThreeD, QStringLiteral("3d.rotate"), 35, false,
                   [](V& v, double s, double) { v[0] = v[1] = lerp(0, 60, s); }};
    list << Preset{QStringLiteral("perspective"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Perspektive"), Group::ThreeD, QStringLiteral("3d.perspective"),
                   40, false, [](V& v, double s, double) { v[0] = lerp(0, 100, s); }};
    list << Preset{QStringLiteral("cylinder"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Zylinder"), Group::ThreeD, QStringLiteral("3d.cylinder"), 40,
                   false, [](V& v, double s, double) { v[0] = lerp(0, 100, s); }};
    list << Preset{QStringLiteral("pagecurl"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Seite aufrollen"), Group::ThreeD, QStringLiteral("3d.pagecurl"),
                   50, false, [](V& v, double s, double) { v[4] = v[5] = lerp(10, 90, s); }};
    return list;
}

QString trText(const char* text)
{
    return QCoreApplication::translate("vek::SimpleImageTools", text);
}

} // namespace

QList<Group> groups()
{
    return {Group::Art, Group::Photo, Group::Creative, Group::ThreeD};
}

QString groupName(Group group)
{
    switch (group) {
    case Group::Art: return trText(QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Künstlerische Striche"));
    case Group::Photo: return trText(QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Fotofilter"));
    case Group::Creative: return trText(QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Kreativ"));
    case Group::ThreeD: return trText(QT_TRANSLATE_NOOP("vek::SimpleImageTools", "3D"));
    }
    return {};
}

const QList<Preset>& presets()
{
    static const QList<Preset> list = makePresets();
    return list;
}

QList<const Preset*> presets(Group group)
{
    QList<const Preset*> out;
    for (const Preset& p : presets())
        if (p.group == group)
            out << &p;
    return out;
}

const Preset* findPreset(const QString& key)
{
    for (const Preset& p : presets())
        if (p.key == key)
            return &p;
    return nullptr;
}

QString presetName(const Preset& preset)
{
    return trText(preset.name);
}

BitmapEffect effectFor(const Preset& preset, int strength, const QSize& original)
{
    const fx::Definition* def = fx::find(preset.effect);
    if (!def)
        return {};
    BitmapEffect e = fx::defaults(*def);
    if (preset.setup) {
        // Mischen: der Effekt selbst immer voll, die Stärke mischt erst danach
        const double s = preset.mix ? 1.0 : std::clamp(strength, 0, 100) / 100.0;
        preset.setup(e.values, s, std::max(original.width(), original.height()));
    }
    return fx::normalized(e);
}

QImage mixed(const QImage& original, const QImage& effect, double t)
{
    if (t >= 0.999 || original.size() != effect.size())
        return effect.convertToFormat(QImage::Format_ARGB32_Premultiplied);
    QImage a = original.convertToFormat(QImage::Format_ARGB32_Premultiplied);
    const QImage b = effect.convertToFormat(QImage::Format_ARGB32_Premultiplied);
    if (t <= 0.001)
        return a;
    const int w = int(std::lround(t * 256));
    for (int y = 0; y < a.height(); ++y) {
        auto* d = reinterpret_cast<QRgb*>(a.scanLine(y));
        const auto* s = reinterpret_cast<const QRgb*>(b.constScanLine(y));
        for (int x = 0; x < a.width(); ++x) {
            auto mix = [w](int from, int to) { return from + (((to - from) * w) >> 8); };
            d[x] = qRgba(mix(qRed(d[x]), qRed(s[x])), mix(qGreen(d[x]), qGreen(s[x])), mix(qBlue(d[x]), qBlue(s[x])),
                         mix(qAlpha(d[x]), qAlpha(s[x])));
        }
    }
    return a;
}

QImage apply(const QImage& image, const Preset& preset, int strength, const QSize& original)
{
    if (image.isNull() || original.isEmpty())
        return image;
    const BitmapEffect e = effectFor(preset, strength, original);
    if (e.id.isEmpty())
        return image;
    const QImage out = fx::apply(image, e, double(image.width()) / original.width());
    return preset.mix ? mixed(image, out, std::clamp(strength, 0, 100) / 100.0) : out.convertToFormat(QImage::Format_ARGB32_Premultiplied);
}

QImage scaledCopy(const QImage& image, int longSide)
{
    if (image.isNull())
        return {};
    const QImage small = std::max(image.width(), image.height()) > longSide
        ? image.scaled(longSide, longSide, Qt::KeepAspectRatio, Qt::SmoothTransformation)
        : image;
    return small.convertToFormat(QImage::Format_ARGB32_Premultiplied);
}

const QList<TracePreset>& tracePresets()
{
    static const QList<TracePreset> list{
        {QStringLiteral("logo"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Logo"),
         QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Wenige klare Farbflächen mit glatten Kanten"), trace::Preset::Logo},
        {QStringLiteral("photo"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Foto detailliert"),
         QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Viele Farben und feine Einzelheiten"), trace::Preset::HighQuality},
        {QStringLiteral("lineart"), QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Strichzeichnung"),
         QT_TRANSLATE_NOOP("vek::SimpleImageTools", "Dunkle Linien auf hellem Grund, z.B. eine Skizze"), trace::Preset::LineArt}};
    return list;
}

QImage renderTrace(const trace::Result& result, const QSize& size)
{
    QImage out(size, QImage::Format_ARGB32_Premultiplied);
    out.fill(Qt::white);
    if (result.size.isEmpty())
        return out;
    QPainter p(&out);
    p.setRenderHint(QPainter::Antialiasing);
    p.scale(double(size.width()) / result.size.width(), double(size.height()) / result.size.height());
    // wie die Vorschau von SuperTrace: Mittellinien als Kontur, Verläufe linear, sonst Flächen
    for (const trace::Shape& shape : result.shapes) {
        const QPainterPath path = CurveObject::toPainterPath(shape.paths);
        if (shape.strokeWidth > 0.0) {
            p.strokePath(path, QPen(shape.color, shape.strokeWidth, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        } else if (shape.gradient) {
            QLinearGradient g(shape.gradient->start, shape.gradient->end);
            g.setColorAt(0.0, shape.gradient->from);
            g.setColorAt(1.0, shape.gradient->to);
            p.fillPath(path, g);
        } else {
            p.fillPath(path, shape.color);
        }
    }
    return out;
}

bool hasImageAccess()
{
    const QList<ai::Account> list = ai::accounts();
    return std::any_of(list.begin(), list.end(),
                       [](const ai::Account& a) { return a.kind != QLatin1String("claude_code") && !aiopt::imageModels(a.kind).isEmpty(); });
}

bool hasAnyAccess()
{
    return !ai::accounts().isEmpty();
}

} // namespace simpleimage

// --- Rahmen der einfachen Dialoge -----------------------------------------------------------------------------------

SimpleImageDialog::SimpleImageDialog(const QString& title, QWidget* parent) : QDialog(parent)
{
    setWindowTitle(title);
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 16, 16, 12);
    layout->setSpacing(12);
    m_buttons = new QHBoxLayout;
    m_more = new QPushButton(tr("Mehr …"), this);
    m_more->setObjectName(QStringLiteral("simpleMore"));
    m_more->setToolTip(tr("Öffnet den vollständigen Dialog aus «Fortgeschritten» mit allen Einstellungen"));
    m_more->setAutoDefault(false);
    m_cancel = new QPushButton(tr("Abbrechen"), this);
    m_cancel->setObjectName(QStringLiteral("simpleCancel"));
    m_cancel->setAutoDefault(false);
    m_apply = new QPushButton(tr("Anwenden"), this);
    m_apply->setObjectName(QStringLiteral("simpleApply"));
    m_apply->setDefault(true);
    for (QPushButton* b : {m_more, m_cancel, m_apply})
        b->setMinimumHeight(34);
    m_apply->setMinimumWidth(110);
    m_buttons->addWidget(m_more);
    m_buttons->addStretch(1);
    m_buttons->addWidget(m_cancel);
    m_buttons->addWidget(m_apply);
    layout->addLayout(m_buttons);
    connect(m_more, &QPushButton::clicked, this, [this] { done(More); });
    connect(m_cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_apply, &QPushButton::clicked, this, &QDialog::accept);
}

void SimpleImageDialog::setContent(QWidget* content)
{
    if (m_content)
        m_content->deleteLater();
    m_content = content;
    static_cast<QVBoxLayout*>(layout())->insertWidget(0, content, 1);
}

QPushButton* SimpleImageDialog::addButton(const QString& text)
{
    auto* b = new QPushButton(text, this);
    b->setAutoDefault(false);
    b->setMinimumHeight(34);
    m_buttons->insertWidget(1, b);
    return b;
}

// --- Werkzeuge ------------------------------------------------------------------------------------------------------

SimpleImageTools::SimpleImageTools(MainWindow& window) : QObject(&window), m_window(window)
{
    // Änderungen gebündelt melden: Auswahl, Dokument, Optionen (KI-Zugänge stehen dort)
    auto* later = new QTimer(this);
    later->setSingleShot(true);
    later->setInterval(0);
    connect(later, &QTimer::timeout, this, &SimpleImageTools::stateChanged);
    auto notify = [later] { later->start(); };
    Editor& ed = editor();
    connect(&ed, &Editor::selectionChanged, this, notify);
    connect(&ed, &Editor::documentChanged, this, notify);
    connect(&ed, &Editor::documentReplaced, this, notify);
    connect(&Options::instance(), &Options::changed, this, notify);
}

Editor& SimpleImageTools::editor() const
{
    return m_window.canvas()->editor();
}

const ImageObject* SimpleImageTools::image(QString* reason) const
{
    QString why;
    const ImageObject* img = nullptr;
    if (m_window.isDocumentless())
        why = tr("Zuerst ein Dokument anlegen oder öffnen.");
    else if (!(img = editor().selectedImage()))
        why = tr("Zuerst ein Bild (Foto) auf der Seite auswählen.");
    else if (!editor().selectionHasUnlocked()) {
        why = tr("Das Bild ist gesperrt. Zum Bearbeiten erst entsperren.");
        img = nullptr;
    }
    if (reason)
        *reason = why;
    return img;
}

bool SimpleImageTools::available(Need need, QString* reason) const
{
    QString why;
    switch (need) {
    case Need::Image:
        image(&why);
        break;
    case Need::AiImage:
        // erst der Zugang: ein anderes Bild zu wählen hilft dabei nicht
        if (!simpleimage::hasImageAccess())
            why = tr("Noch kein KI-Zugang mit Bildmodell (OpenAI oder Google Gemini). Einrichten unter Extras › Optionen › "
                     "Global › KI.");
        else
            image(&why);
        break;
    case Need::AiText:
        if (!simpleimage::hasAnyAccess())
            why = tr("Noch kein KI-Zugang. Einrichten unter Extras › Optionen › Global › KI.");
        else if (m_window.isDocumentless())
            why = tr("Zuerst ein Dokument anlegen oder öffnen.");
        else if (m_window.m_translateIndex >= 0)
            why = tr("Die Übersetzung läuft gerade.");
        break;
    case Need::Document:
        if (m_window.isDocumentless())
            why = tr("Zuerst ein Dokument anlegen oder öffnen.");
        break;
    case Need::Upscale:
        if (!upscaleAction())
            why = tr("In dieser Fassung noch nicht verfügbar");
        else
            image(&why);
        break;
    case Need::AiGenerate:
        if (!simpleimage::hasImageAccess())
            why = tr("Noch kein KI-Zugang mit Bildmodell (OpenAI oder Google Gemini). Einrichten unter Extras › Optionen › "
                     "Global › KI.");
        else if (m_window.isDocumentless())
            why = tr("Zuerst ein Dokument anlegen oder öffnen.");
        break;
    }
    if (reason)
        *reason = why;
    return why.isEmpty();
}

int SimpleImageTools::runDialog(SimpleImageDialog& dialog)
{
    m_dialog = &dialog;
    const int result = dialog.exec();
    m_dialog = nullptr;
    return result;
}

void SimpleImageTools::runFullEffect(const QString& id, const BitmapEffect& values)
{
    const fx::Definition* def = fx::find(id);
    const ImageObject* img = editor().selectedImage();
    if (!def || !img)
        return;
    if (def->dialog == fx::Dialog::None) {
        m_window.runBitmapEffect(id);
        return;
    }
    const std::unique_ptr<ImagePreviewDialog> dialog = createBitmapEffectDialog(*def, img->image(), img->image().width(), &m_window);
    if (!dialog)
        return;
    if (values.id == id)
        setBitmapEffectValues(*dialog, values);
    m_window.runImageDialog(fx::translate(def->name), *dialog);
}

bool SimpleImageTools::applyPixels(NodeId id, const QString& label, std::function<QImage()> job)
{
    busy::Scope busy(tr("Effekt wird berechnet: %1 …").arg(label));
    const QImage result = computeInBackground(&m_window, tr("Effekt wird berechnet: %1 …").arg(label), std::move(job));
    if (result.isNull() || !editor().document().findAs<ImageObject>(id))
        return false;
    editor().setImagePixels(id, result, label);
    return true;
}

void SimpleImageTools::effects(simpleimage::Group group)
{
    QString reason;
    const ImageObject* img = image(&reason);
    if (!img) {
        m_window.statusBar()->showMessage(reason, 6000);
        return;
    }
    const NodeId id = img->id();
    SimpleImageDialog dialog(tr("Effekte"), &m_window);
    dialog.setObjectName(QStringLiteral("simpleEffectsDialog"));
    dialog.setProperty("helpTopic", QStringLiteral("simple-image-effects"));
    auto* page = new SimpleEffectsPage(img->image(), group, &dialog);
    dialog.setContent(page);
    auto update = [&dialog, page] {
        dialog.applyButton()->setEnabled(page->currentPreset());
        dialog.moreButton()->setEnabled(page->currentPreset());
    };
    connect(page, &SimpleEffectsPage::presetChanged, &dialog, update);
    update();
    dialog.resize(940, 640);
    const int result = runDialog(dialog);
    const simpleimage::Preset* preset = page->currentPreset();
    if (!preset || !editor().document().findAs<ImageObject>(id))
        return;
    const int strength = page->strength();
    const QImage source = editor().document().findAs<ImageObject>(id)->image();
    if (result == QDialog::Accepted) {
        applyPixels(id, simpleimage::presetName(*preset),
                    [source, preset, strength] { return simpleimage::apply(source, *preset, strength, source.size()); });
    } else if (result == SimpleImageDialog::More) {
        // Voller Dialog mit den Werten der Vorgabe (bei «Mischen» die Werte des Effekts selbst)
        const QString full = preset->more.isEmpty() ? preset->effect : preset->more;
        runFullEffect(full, simpleimage::effectFor(*preset, strength, source.size()));
    }
}

void SimpleImageTools::straighten()
{
    QString reason;
    const ImageObject* img = image(&reason);
    if (!img) {
        m_window.statusBar()->showMessage(reason, 6000);
        return;
    }
    const NodeId id = img->id();
    SimpleImageDialog dialog(tr("Bild geraderichten"), &m_window);
    dialog.setObjectName(QStringLiteral("simpleStraightenDialog"));
    dialog.setProperty("helpTopic", QStringLiteral("simple-image-straighten"));
    auto* page = new SimpleStraightenPage(img->image(), &dialog);
    dialog.setContent(page);
    dialog.resize(720, 560);
    const int result = runDialog(dialog);
    const int angle = page->angle();
    if (result == QDialog::Accepted && angle != 0) {
        const QImage source = img->image();
        applyPixels(id, tr("Bild geraderichten"), [source, angle] { return filters::straighten(source, angle / 10.0, true); });
    } else if (result == SimpleImageDialog::More) {
        m_window.straightenImage(angle);
    }
}

void SimpleImageTools::crop()
{
    QString reason;
    const ImageObject* img = image(&reason);
    if (!img) {
        m_window.statusBar()->showMessage(reason, 6000);
        return;
    }
    // Das Beschneidungswerkzeug von «Fortgeschritten», der Rahmen liegt schon ums Bild
    const QRectF bounds = img->boundingRect();
    Canvas* canvas = m_window.canvas();
    canvas->setTool(ToolId::Crop);
    canvas->cropTool().setFrame(bounds);
    m_window.statusBar()->showMessage(tr("Zuschneiden: Rahmen an den Griffen anpassen, dann Doppelklick in den Rahmen oder Eingabe. "
                                         "Esc bricht ab."),
                                      15000);
}

void SimpleImageTools::traceImage()
{
    QString reason;
    const ImageObject* img = image(&reason);
    if (!img) {
        m_window.statusBar()->showMessage(reason, 6000);
        return;
    }
    const NodeId id = img->id();
    SimpleImageDialog dialog(tr("Nachzeichnen"), &m_window);
    dialog.setObjectName(QStringLiteral("simpleTraceDialog"));
    dialog.setProperty("helpTopic", QStringLiteral("simple-image-trace"));
    auto* page = new SimpleTracePage(img->image(), &dialog);
    dialog.setContent(page);
    dialog.resize(800, 560);
    const int result = runDialog(dialog);
    const trace::Preset preset = page->currentPreset().preset;
    if (result == QDialog::Accepted) {
        Options& options = Options::instance();
        options.set(QStringLiteral("ws/trace/lastPreset"), int(preset));
        trace::Settings settings = trace::presetSettings(preset);
        // Genauigkeit wie bei der Blitzvektorisierung (Optionen › SuperTrace › Leistung)
        settings.maxSide = 400 + 12 * std::clamp(options.integer(QStringLiteral("ws/trace/performance")), 0, 100);
        const QImage source = img->image();
        auto traced = std::make_shared<trace::Result>();
        busy::Scope busy(tr("Bild wird nachgezeichnet …"));
        // Rechnen im Hintergrund mit «Abbrechen» (das Bild als Zeichen, dass die Rechnung fertig ist)
        const QImage done = computeInBackground(&m_window, tr("Bild wird nachgezeichnet …"), [source, settings, traced] {
            *traced = trace::run(source, settings);
            QImage ok(1, 1, QImage::Format_ARGB32);
            ok.fill(Qt::white);
            return ok;
        });
        if (!done.isNull() && editor().document().findAs<ImageObject>(id))
            editor().vectorizeImage(id, *traced, false);
    } else if (result == SimpleImageDialog::More) {
        m_window.traceImage(int(preset), false);
    }
}

void SimpleImageTools::cutoutMore()
{
    QString reason;
    if (!image(&reason)) {
        m_window.statusBar()->showMessage(reason, 6000);
        return;
    }
    m_window.runCutoutAssistant();
}

void SimpleImageTools::cutout()
{
    QString reason;
    const ImageObject* img = image(&reason);
    if (!img) {
        m_window.statusBar()->showMessage(reason, 6000);
        return;
    }
    QString error;
    if (!matting::runtimeAvailable(&error)) {
        // ohne ONNX Runtime kein Modell: von Hand im Assistenten
        m_window.statusBar()->showMessage(tr("Freistellen mit KI geht auf diesem Rechner nicht (%1). Im Freistellungs-Assistenten "
                                             "markieren Sie das Motiv von Hand.")
                                              .arg(error),
                                          10000);
        cutoutMore();
        return;
    }
    const NodeId id = img->id();
    const QImage source = img->image();
    // Wie «Mit KI freistellen» im Assistenten: lokales Modell (fehlt es, wird nach Rückfrage geladen), dann die Kanten
    auto* finder = new SubjectFinder(&m_window);
    if (!finder->prepare(SubjectFinder::Method::Local)) {
        finder->deleteLater();
        return;
    }
    auto* progress = new AiProgressWindow(tr("Freistellen"), &m_window);
    progress->setAttribute(Qt::WA_DeleteOnClose);
    progress->setStageNames({tr("Modell laden"), tr("KI sucht das Motiv"), tr("Kanten berechnen")});
    progress->log(tr("Weg: KI auf diesem Rechner (kein Bild verlässt ihn)"));
    auto cancel = std::make_shared<std::atomic_bool>(false);
    QPointer<AiProgressWindow> window(progress);
    progress->onCancel = [finder = QPointer<SubjectFinder>(finder), cancel] {
        cancel->store(true);
        if (finder)
            finder->cancel();
    };
    progress->show();
    connect(finder, &SubjectFinder::status, progress, [window](const QString& text) {
        if (window)
            window->setWaiting(text);
    });
    connect(finder, &SubjectFinder::failed, this, [finder, window](const QString& message) {
        if (window)
            window->finish(false, message);
        finder->deleteLater();
    });
    connect(finder, &SubjectFinder::found, this, [this, finder, window, source, id, cancel](const QImage& mask) {
        finder->deleteLater();
        if (window) {
            window->log(tr("Die KI hat das Motiv gefunden."));
            window->setStep(tr("TANGENTA berechnet die Kanten …"), 0);
        }
        auto result = std::make_shared<QImage>();
        QPointer<SimpleImageTools> self(this);
        QThread* thread = QThread::create([source, mask, cancel, result, window] {
            cutout::Progress progress;
            progress.cancel = cancel.get();
            progress.report = [window](int percent) {
                QMetaObject::invokeMethod(qApp, [window, percent] {
                    if (window)
                        window->setStep(QCoreApplication::translate("vek::SimpleImageTools", "TANGENTA berechnet die Kanten …"), percent);
                });
            };
            *result = CutoutAssistant::cutOutWithMask(source, mask, progress);
        });
        connect(thread, &QThread::finished, thread, &QObject::deleteLater);
        connect(thread, &QThread::finished, this, [self, window, result, id, cancel] {
            if (cancel->load() || result->isNull()) {
                if (window)
                    window->finish(false, cancel->load() ? tr("Abgebrochen.") : tr("Die Kanten liessen sich nicht berechnen."));
                return;
            }
            if (window)
                window->finish(true, tr("Fertig."));
            if (self && self->editor().document().findAs<ImageObject>(id))
                self->editor().setImagePixels(id, *result, tr("Freistellen"));
        });
        thread->start();
    });
    finder->find(source, SubjectFinder::Method::Local);
}

void SimpleImageTools::enhance()
{
    QString reason;
    const ImageObject* img = image(&reason);
    if (!img) {
        m_window.statusBar()->showMessage(reason, 6000);
        return;
    }
    const NodeId id = img->id();
    // Rechenwerk: der volle Dialog, unsichtbar (dieselbe Anfrage, dieselbe Übertragung aufs Original); «Mehr …» zeigt
    // ihn dann mit den schon geholten Varianten
    auto engine = std::make_unique<AiImageDialog>(img->image(), &m_window);
    engine->setMethod(AiImageDialog::Method::Edit);
    engine->setApplyMode(AiImageDialog::Apply::Transfer);
    AiImageDialog* e = engine.get();
    static const aiopt::Goal goals[] = {aiopt::Goal::Natural, aiopt::Goal::Vivid, aiopt::Goal::Warm, aiopt::Goal::Cool, aiopt::Goal::Bright};
    SimpleAiPage::Engine work;
    work.start = [e](int choice, const QString&) {
        e->setGoal(goals[std::clamp(choice, 0, 4)]);
        e->editImage();
    };
    work.busy = [e] { return e->asking(); };
    work.variants = [e] { return e->variantCount(); };
    work.result = [e] {
        QApplication::setOverrideCursor(Qt::WaitCursor);
        const QImage r = e->result();
        QApplication::restoreOverrideCursor();
        return r;
    };
    SimpleImageDialog dialog(tr("Bild verbessern"), &m_window);
    dialog.setObjectName(QStringLiteral("simpleEnhanceDialog"));
    dialog.resize(920, 600);
    dialog.setProperty("helpTopic", QStringLiteral("simple-image-improve"));
    auto* page = new SimpleAiPage(img->image(), {tr("Natürlich"), tr("Kräftig"), tr("Warm"), tr("Kühl"), tr("Hell")}, QString(),
                                  tr("Mit KI verbessern"), work, &dialog);
    page->setObjectName(QStringLiteral("simpleEnhancePage"));
    dialog.setContent(page);
    enum { Local = 3 };
    QPushButton* local = dialog.addButton(tr("Ohne KI automatisch anpassen"));
    local->setObjectName(QStringLiteral("simpleAutoAdjust"));
    local->setToolTip(tr("Tonwerte und Farben gleich hier in TANGENTA ausgleichen, ohne KI und ohne Kosten"));
    connect(local, &QPushButton::clicked, &dialog, [&dialog] { dialog.done(Local); });
    auto update = [&dialog, page] { dialog.applyButton()->setEnabled(page->hasResult()); };
    connect(page, &SimpleAiPage::resultChanged, &dialog, update);
    connect(page, &SimpleAiPage::setupRequested, &dialog, [this, page, e] {
        setupAi();
        e->reloadAccounts();
        page->updateAccess();
    });
    update();
    const int result = runDialog(dialog);
    if (!editor().document().findAs<ImageObject>(id))
        return;
    if (result == QDialog::Accepted && page->hasResult()) {
        QImage pixels;
        {
            busy::Scope busy(tr("Effekt wird berechnet: %1 …").arg(tr("Bild mit KI optimieren")));
            pixels = work.result();
        }
        if (!pixels.isNull())
            editor().setImagePixels(id, pixels, tr("Bild mit KI optimieren"));
    } else if (result == Local) {
        m_window.runBitmapEffect(QStringLiteral("adjust.auto"));
    } else if (result == SimpleImageDialog::More) {
        connect(e, &AiImageDialog::accountSetupRequested, this, [this, e] {
            setupAi();
            e->reloadAccounts();
        });
        m_window.runImageDialog(tr("Bild mit KI optimieren"), *e);
    }
}

void SimpleImageTools::expand()
{
    QString reason;
    const ImageObject* img = image(&reason);
    if (!img) {
        m_window.statusBar()->showMessage(reason, 6000);
        return;
    }
    const NodeId id = img->id();
    const double bleed = Options::instance().number(QStringLiteral("doc/page/bleed"));
    const AiExpandDialog::Context context = AiExpandDialog::contextFor(*img, editor().currentPage().size(), bleed > 0 ? bleed : 2.0);
    if (context.image.isNull())
        return;
    auto engine = std::make_unique<AiExpandDialog>(context, &m_window);
    AiExpandDialog* e = engine.get();
    // Auswahl: Seitenrand mit Anschnitt, die ersten vier Seitenverhältnisse, Rahmen füllen (falls es einen gibt)
    struct Choice {
        AiExpandDialog::Target target;
        int aspect = -1;
    };
    QList<Choice> choices{{AiExpandDialog::Target::PageEdge}};
    QStringList names{tr("Bis zum Seitenrand mit Anschnitt")};
    const QStringList aspects = AiExpandDialog::aspectLabels();
    for (int i = 0; i < std::min<int>(4, int(aspects.size())); ++i) {
        choices << Choice{AiExpandDialog::Target::Aspect, i};
        names << tr("Seitenverhältnis %1").arg(aspects[i]);
    }
    if (!context.frame.isNull()) {
        choices << Choice{AiExpandDialog::Target::Frame};
        names << tr("Rahmen füllen");
    }
    // «Frei»: Ränder je Seite in mm, das geht im vollen Dialog
    choices << Choice{AiExpandDialog::Target::Free};
    names << tr("Frei (mm je Seite) …");
    auto select = [e, choices](int c) {
        const Choice& choice = choices[std::clamp(c, 0, int(choices.size()) - 1)];
        e->setTarget(choice.target);
        if (choice.aspect >= 0)
            e->setAspect(choice.aspect);
    };
    const QImage thumb = simpleimage::scaledCopy(context.image, 400);
    const QSize full = context.image.size();
    SimpleAiPage::Engine work;
    work.start = [e, select](int choice, const QString&) {
        select(choice);
        e->expand();
    };
    work.busy = [e] { return e->busy(); };
    work.variants = [e] { return e->variantCount(); };
    work.result = [e] { return e->resultImage(); };
    // Vorschau vor der Anfrage: das Bild in der neuen Fläche, der neue Rand als Schachbrett
    work.layout = [e, select, thumb, full](int choice) {
        select(choice);
        const QMargins m = e->pixelMargins();
        const QSize area(full.width() + m.left() + m.right(), full.height() + m.top() + m.bottom());
        const double f = double(thumb.width()) / full.width();
        QImage out(QSize(std::max(1, int(area.width() * f)), std::max(1, int(area.height() * f))), QImage::Format_ARGB32_Premultiplied);
        QPainter p(&out);
        const int s = 8;
        for (int y = 0; y < out.height(); y += s)
            for (int x = 0; x < out.width(); x += s)
                p.fillRect(QRect(x, y, s, s), (x / s + y / s) % 2 ? QColor(0xdd, 0xe3, 0xeb) : QColor(0xf4, 0xf6, 0xf9));
        p.drawImage(QPointF(m.left() * f, m.top() * f), thumb);
        return out;
    };
    work.summary = [e, select, full](int choice) {
        select(choice);
        const QMargins m = e->pixelMargins();
        if (m.isNull())
            return tr("Hier gibt es nichts zu erweitern: Das Bild reicht schon so weit oder liegt nicht am Seitenrand.");
        return tr("Neu %1 × %2 Pixel (bisher %3 × %4); die KI malt den karierten Rand dazu.")
            .arg(full.width() + m.left() + m.right())
            .arg(full.height() + m.top() + m.bottom())
            .arg(full.width())
            .arg(full.height());
    };
    work.canStart = [e, select](int choice) {
        select(choice);
        return !e->pixelMargins().isNull();
    };
    SimpleImageDialog dialog(tr("Bild erweitern"), &m_window);
    dialog.setObjectName(QStringLiteral("simpleExpandDialog"));
    dialog.resize(920, 600);
    dialog.setProperty("helpTopic", QStringLiteral("simple-image-expand"));
    auto* page = new SimpleAiPage(context.image, names, QString(), tr("Mit KI erweitern"), work, &dialog);
    page->setObjectName(QStringLiteral("simpleExpandPage"));
    dialog.setContent(page);
    connect(page->choiceButtons().constLast(), &QPushButton::clicked, &dialog, [&dialog, e] {
        e->setTarget(AiExpandDialog::Target::Free);
        dialog.done(SimpleImageDialog::More);
    });
    auto update = [&dialog, page] { dialog.applyButton()->setEnabled(page->hasResult()); };
    connect(page, &SimpleAiPage::resultChanged, &dialog, update);
    connect(page, &SimpleAiPage::setupRequested, &dialog, [this, page, e] {
        setupAi();
        e->reloadAccounts();
        page->updateAccess();
    });
    update();
    const int result = runDialog(dialog);
    if (!editor().document().findAs<ImageObject>(id))
        return;
    if (result == QDialog::Accepted && !e->resultImage().isNull()) {
        editor().expandImage(id, e->resultImage(), e->resultMargins(), tr("Bild mit KI erweitern"));
    } else if (result == SimpleImageDialog::More) {
        // «Frei» und alle Einstellungen: der volle Dialog, mit den schon geholten Varianten
        connect(e, &AiExpandDialog::accountSetupRequested, this, [this, e] {
            setupAi();
            e->reloadAccounts();
        });
        if (e->exec() == QDialog::Accepted && !e->resultImage().isNull() && editor().document().findAs<ImageObject>(id))
            editor().expandImage(id, e->resultImage(), e->resultMargins(), tr("Bild mit KI erweitern"));
    }
}

void SimpleImageTools::drawWithAi()
{
    QString reason;
    const ImageObject* img = image(&reason);
    if (!img) {
        m_window.statusBar()->showMessage(reason, 6000);
        return;
    }
    const NodeId id = img->id();
    auto engine = std::make_unique<AiArtDialog>(img->image(), &m_window);
    AiArtDialog* e = engine.get();
    static const AiArtDialog::Style styles[] = {AiArtDialog::Pencil, AiArtDialog::Charcoal, AiArtDialog::Ink, AiArtDialog::Watercolor,
                                                AiArtDialog::Impressionism};
    SimpleAiPage::Engine work;
    work.start = [e](int choice, const QString& wish) {
        e->setStyle(styles[std::clamp(choice, 0, 4)]);
        e->setWish(wish);
        e->draw();
    };
    work.busy = [e] { return e->busy(); };
    work.variants = [e] { return e->variantCount(); };
    work.result = [e] { return e->resultImage(); };
    SimpleImageDialog dialog(tr("Mit KI zeichnen lassen"), &m_window);
    dialog.setObjectName(QStringLiteral("simpleAiDrawDialog"));
    dialog.resize(920, 600);
    dialog.setProperty("helpTopic", QStringLiteral("simple-image-draw"));
    auto* page = new SimpleAiPage(img->image(), {tr("Bleistift"), tr("Kohle"), tr("Tusche"), tr("Aquarell"), tr("Impressionismus")},
                                  tr("Wunsch (freiwillig), z.B. «weicher Strich» oder «mehr Farbe»"), tr("Zeichnen lassen"), work, &dialog);
    page->setObjectName(QStringLiteral("simpleAiDrawPage"));
    dialog.setContent(page);
    auto update = [&dialog, page] { dialog.applyButton()->setEnabled(page->hasResult()); };
    connect(page, &SimpleAiPage::resultChanged, &dialog, update);
    connect(page, &SimpleAiPage::setupRequested, &dialog, [this, page, e] {
        setupAi();
        e->reloadAccounts();
        page->updateAccess();
    });
    update();
    const int result = runDialog(dialog);
    if (!editor().document().findAs<ImageObject>(id))
        return;
    if (result == QDialog::Accepted && !e->resultImage().isNull()) {
        editor().setImagePixels(id, e->resultImage(), tr("Mit KI zeichnen lassen"));
    } else if (result == SimpleImageDialog::More) {
        connect(e, &AiArtDialog::accountSetupRequested, this, [this, e] {
            setupAi();
            e->reloadAccounts();
        });
        if (e->exec() == QDialog::Accepted && !e->resultImage().isNull() && editor().document().findAs<ImageObject>(id))
            editor().setImagePixels(id, e->resultImage(), tr("Mit KI zeichnen lassen"));
    }
}

QAction* SimpleImageTools::upscaleAction() const
{
    return m_window.findChild<QAction*>(QStringLiteral("bitmapUpscale"));
}

void SimpleImageTools::upscale()
{
    // Auflösung mit KI erhöhen: der Dialog aus «Fortgeschritten» (Ziel-dpi, Qualität, alle Bilder unter … dpi);
    // die Aktion wird erst beim Klick gesucht, damit sie nach dem Zusammenführen ohne Änderung hier wirkt
    QString reason;
    if (!available(Need::Upscale, &reason)) {
        m_window.statusBar()->showMessage(reason, 6000);
        return;
    }
    if (QAction* action = upscaleAction())
        action->trigger();
}

void SimpleImageTools::translateText()
{
    QString reason;
    if (!available(Need::AiText, &reason)) {
        m_window.statusBar()->showMessage(reason, 6000);
        return;
    }
    const Document& doc = editor().document();
    if (!doc.isMultilingual() || doc.activeLanguage() == doc.originalLanguage()) {
        // erst eine Sprache anlegen (der Dialog bietet an, gleich alle Seiten mit der KI zu übersetzen)
        m_window.addLanguage();
        return;
    }
    QList<int> pages;
    for (int i = 0; i < doc.pageCount(); ++i)
        if (doc.variantState(i, editor().language()) != Document::VariantState::Translated)
            pages << i;
    if (pages.isEmpty()) {
        m_window.statusBar()->showMessage(tr("Alle Seiten sind in dieser Sprache schon übersetzt."), 6000);
        return;
    }
    m_window.startTranslation(pages);
}

void SimpleImageTools::showAssistant()
{
    if (!m_window.m_aiDock)
        return;
    m_window.m_aiDock->show();
    m_window.m_aiDock->raise();
    if (auto* input = m_window.m_aiPanel->findChild<QWidget*>(QStringLiteral("ai-input")))
        input->setFocus();
}

void SimpleImageTools::setupAi()
{
    QWidget* parent = QApplication::activeModalWidget() ? QApplication::activeModalWidget() : &m_window;
    OptionsDialog dialog(editor(), &m_window, parent);
    dialog.selectPage(MainWindow::tr("Global/KI"));
    dialog.exec();
    if (m_window.m_aiPanel)
        m_window.m_aiPanel->reloadAccounts();
    emit stateChanged();
}

void SimpleImageTools::showBitmapMenu(const QPoint& globalPos)
{
    // dieselben QAction wie in «Fortgeschritten» (das Menü hängt in «Einfach» unsichtbar am Fenster)
    if (auto* menu = m_window.findChild<QMenu*>(QStringLiteral("menu-bitmaps")))
        menu->popup(globalPos);
}

} // namespace vek
