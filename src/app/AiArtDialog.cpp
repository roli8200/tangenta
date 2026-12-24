#include "AiArtDialog.h"

#include "AiImageDialog.h"
#include "Icons.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPushButton>
#include <QSettings>
#include <QSignalBlocker>
#include <QSlider>
#include <QStyle>
#include <QVBoxLayout>

namespace vek {

QStringList AiArtDialog::painters()
{
    return {QStringLiteral("Claude Monet"),    QStringLiteral("Pierre-Auguste Renoir"), QStringLiteral("Camille Pissarro"),
            QStringLiteral("Alfred Sisley"),   QStringLiteral("Vincent van Gogh"),      QStringLiteral("Georges Seurat"),
            QStringLiteral("Paul Cézanne")};
}

QList<AiArtDialog::Knob> AiArtDialog::knobs(Style style)
{
    // Nähe zum Foto für alle Stile; dann dieselben Regler wie bei Bitmaps > Künstlerische Striche
    QList<Knob> list{{QStringLiteral("fidelity"), tr("Nähe zum Foto"), tr("Wenig: freie Deutung des Motivs. Viel: Formen, Lage und "
                                                                        "Einzelheiten genau wie im Foto."), 70}};
    const Knob details{QStringLiteral("details"), tr("Details"), tr("Sparsam (nur die grossen Formen) … detailliert"), 50};
    const Knob loose{QStringLiteral("looseness"), tr("Lockerheit"), tr("Saubere, genaue Linien … lockere, schnelle Skizze"), 40};
    const Knob lights{QStringLiteral("lights"), tr("Lichter"), tr("Wie viel weisses Papier in den hellen Stellen bleibt"), 50};
    switch (style) {
    case Pencil:
        list << details << Knob{QStringLiteral("lines"), tr("Umrisse"), tr("Keine Umrisslinien … kräftige Konturen"), 60} << loose
             << Knob{QStringLiteral("shading"), tr("Schraffur"), tr("Nur Linien … dichte Schraffur und Kreuzschraffur"), 55}
             << Knob{QStringLiteral("hardness"), tr("Härte"), tr("Hart (2H, hell und fein) … weich (6B, dunkel)"), 50} << lights
             << Knob{QStringLiteral("openEdge"), tr("Offener Rand"), tr("Zeichnung läuft zum Blattrand hin aus"), 0};
        break;
    case Charcoal:
        list << details << Knob{QStringLiteral("edge"), tr("Kante"), tr("Kraft der Umrisse"), 50} << loose
             << Knob{QStringLiteral("size"), tr("Strichbreite"), tr("Kohlestift fein … breite Züge mit der Seite der Kohle"), 50}
             << Knob{QStringLiteral("smudge"), tr("Verwischen"), tr("Klare Striche … mit dem Finger verrieben"), 50} << lights;
        break;
    case Ink:
        list << details << Knob{QStringLiteral("weight"), tr("Linienstärke"), tr("Feine Feder … kräftiger Pinselstift"), 50} << loose
             << Knob{QStringLiteral("shading"), tr("Schraffur"), tr("Nur Linien … viel Schraffur und Punkte"), 50};
        break;
    case Watercolor:
        list << details << Knob{QStringLiteral("water"), tr("Wasser"), tr("Kontrolliert … nass in nass, verlaufen"), 50}
             << Knob{QStringLiteral("saturation"), tr("Farbkraft"), tr("Zarte Lasuren … kräftige Farben"), 50}
             << Knob{QStringLiteral("underdrawing"), tr("Vorzeichnung"), tr("Ohne … deutliche Bleistift-Vorzeichnung"), 40} << lights;
        break;
    case Impressionism:
        list << Knob{QStringLiteral("size"), tr("Strichgrösse"), tr("Kleine Tupfer … breite Pinselzüge"), 50}
             << Knob{QStringLiteral("length"), tr("Strichlänge"), tr("Kurze Tupfer … lange Züge"), 50} << loose
             << Knob{QStringLiteral("saturation"), tr("Farbkraft"), tr("Gedämpft … leuchtend"), 50}
             << Knob{QStringLiteral("canvas"), tr("Leinwand sichtbar"), tr("Deckend gemalt … Leinwand scheint durch"), 20};
        break;
    }
    return list;
}

namespace {

// Stellung eines Reglers als Satz: unter 35 «low», über 65 «high», sonst (um die Vorgabe) nichts; ganz aussen deutlicher
QString knobSentence(int value, int preset, const char* veryLow, const char* low, const char* high, const char* veryHigh)
{
    if (std::abs(value - preset) < 12)
        return {};
    if (value <= 15 && veryLow)
        return QString::fromLatin1(veryLow);
    if (value < 40 && low)
        return QString::fromLatin1(low);
    if (value >= 85 && veryHigh)
        return QString::fromLatin1(veryHigh);
    if (value > 60 && high)
        return QString::fromLatin1(high);
    return {};
}

} // namespace

QString AiArtDialog::prompt(Style style, int painter, const QString& wish, const QHash<QString, int>& values)
{
    QString text;
    switch (style) {
    case Pencil:
        text = QStringLiteral("Redraw this photo as a realistic hand-drawn graphite pencil sketch on white sketchbook paper: confident "
                              "contour lines with varied line weight, directional hatching and cross-hatching that follows the forms, "
                              "white paper left free in the highlights, a few construction lines. No colour.");
        break;
    case Charcoal:
        text = QStringLiteral("Redraw this photo as an expressive charcoal drawing on textured off-white paper: soft smudged mid-tones, "
                              "rich deep blacks, broad side strokes, crisp accents and lifted eraser highlights, visible paper grain. "
                              "No colour.");
        break;
    case Ink:
        text = QStringLiteral("Redraw this photo as a pen and ink drawing on white paper: clean confident lines, stippling and hatching "
                              "for the tones, solid blacks used sparingly, no grey wash. No colour.");
        break;
    case Watercolor:
        text = QStringLiteral("Repaint this photo as a loose watercolour painting on cold-press paper: transparent washes, soft wet-in-wet "
                              "edges, a light pencil underdrawing still visible, granulation, and white paper left for the highlights.");
        break;
    case Impressionism:
        text = QStringLiteral("Repaint this photo as an impressionist oil painting in the manner of %1: visible broken brushstrokes, "
                              "vibrant natural light and colour, painterly edges.")
                   .arg(painters().value(painter, painters().first()));
        break;
    }
    // Regler als Anweisungen
    QStringList extra;
    auto add = [&](const char* key, const char* veryLow, const char* low, const char* high, const char* veryHigh) {
        for (const Knob& k : knobs(style))
            if (k.key == QLatin1String(key) && values.contains(k.key)) {
                const QString s = knobSentence(values.value(k.key), k.value, veryLow, low, high, veryHigh);
                if (!s.isEmpty())
                    extra << s;
            }
    };
    add("details", "Only the few main shapes; leave out all small details, the background barely hinted.",
        "Simplify: keep the main shapes, leave out small details, background only hinted.",
        "Show fine details carefully, including small objects and textures.",
        "Very detailed and meticulous, every small object and texture rendered.");
    add("lines", "No contour lines at all; build the forms only with tone and hatching.", "Light, sparse contour lines.",
        "Strong, dark contour lines.", "Very bold, heavy dark outlines around every form.");
    add("edge", nullptr, "Soft, lost edges with few outlines.", "Strong, decisive outlines.", "Very bold, heavy charcoal outlines.");
    add("looseness", "Very clean, precise and controlled, like a careful study.", "Clean, controlled lines.",
        "Loose and quick, gestural, with searching lines and overshooting strokes.",
        "Very loose, fast and expressive, a spontaneous gesture sketch.");
    add("shading", "Pure line drawing without any shading.", "Very little shading.",
        "Rich tonal shading with dense hatching and cross-hatching.", "Dark, dense shading over most of the drawing.");
    add("hardness", "Hard 2H pencil: very light, fine, silvery grey lines.", "Fairly hard pencil: light grey lines.",
        "Soft pencil: dark, rich graphite.", "Very soft 8B pencil: deep, velvety black graphite.");
    add("lights", "Hardly any white paper left; tones cover the sheet.", "Little white paper left.",
        "Leave a lot of white paper in the light areas.", "Leave most of the sheet white paper; only the darks are drawn.");
    add("openEdge", nullptr, nullptr, "Vignette: the drawing fades out irregularly towards the edges of the paper.",
        "Strong vignette: an unfinished drawing in the middle of a mostly empty sheet.");
    add("size", "Fine marks only.", "Fairly small, fine marks.", "Broad strokes.", "Very broad, bold strokes.");
    add("smudge", "Crisp, unsmudged strokes.", "Little smudging.", "Heavily smudged and blended with the finger.",
        "Almost everything smudged into soft tonal masses.");
    add("weight", "Very fine technical pen lines.", "Fine pen lines.", "Bold brush pen lines.", "Very bold, heavy brush pen lines.");
    add("water", "Dry, controlled brushwork with crisp edges.", "Mostly controlled washes.", "Very wet, wet-in-wet, colours bleeding.",
        "Extremely wet, blooms and runs everywhere.");
    add("saturation", "Very muted, almost monochrome colours.", "Muted colours.", "Strong, saturated colours.",
        "Very vivid, intense colours.");
    add("underdrawing", "No pencil underdrawing.", "Hardly any pencil underdrawing.", "A clear pencil underdrawing showing through.",
        "A prominent pencil underdrawing, the painting only partly coloured in.");
    add("length", "Very short dabs.", "Short dabs.", "Long brushstrokes.", "Very long, sweeping brushstrokes.");
    add("canvas", nullptr, "Fully covered canvas.", "The bare canvas shows through between the strokes.",
        "Much bare canvas visible, a sketchy unfinished painting.");
    if (!extra.isEmpty())
        text += QLatin1Char(' ') + extra.join(QLatin1Char(' '));
    const int fidelity = values.value(QStringLiteral("fidelity"), 70);
    if (fidelity < 30)
        text += QStringLiteral(" Interpret the scene freely as an artist would; the composition may be simplified.");
    else
        text += QStringLiteral(" Keep the composition, perspective, proportions and every subject exactly where they are; it must read as "
                               "the same scene.");
    if (fidelity >= 85)
        text += QStringLiteral(" Stay very close to the photo in shapes and details.");
    text += QStringLiteral(" No text, no signature, no frame, no border.");
    if (!wish.trimmed().isEmpty())
        text += QStringLiteral(" Additionally: %1").arg(wish.trimmed());
    return text;
}

AiArtDialog::AiArtDialog(const QImage& image, QWidget* parent) : QDialog(parent), m_original(image)
{
    setWindowTitle(tr("Mit KI zeichnen lassen"));
    setProperty("helpTopic", QStringLiteral("dlg-ai-art"));
    m_thumb = image.scaled(560, 560, Qt::KeepAspectRatio, Qt::SmoothTransformation).convertToFormat(QImage::Format_ARGB32);
    QSettings settings;

    auto* main = new QVBoxLayout(this);
    auto* caption = new QLabel(tr("Vorschau: links das Original, rechts die Zeichnung der KI"), this);
    caption->setObjectName(QStringLiteral("artCaption"));
    main->addWidget(caption);
    auto* pictures = new QHBoxLayout;
    main->addLayout(pictures, 1);
    m_before = new QLabel(this);
    m_after = new QLabel(this);
    m_after->setObjectName(QStringLiteral("artResult"));
    for (QLabel* l : {m_before, m_after}) {
        l->setAlignment(Qt::AlignCenter);
        l->setMinimumSize(360, 300);
        pictures->addWidget(l, 1);
    }

    auto* bottom = new QHBoxLayout;
    main->addLayout(bottom);
    auto* form = new QFormLayout;
    bottom->addLayout(form, 1);
    // Regler neben dem Formular (darunter wäre der Dialog für 1366 x 768 zu hoch)
    m_knobBox = new QGroupBox(tr("Einstellungen"), this);
    m_knobBox->setObjectName(QStringLiteral("artKnobs"));
    m_knobForm = new QFormLayout(m_knobBox);
    m_knobForm->setVerticalSpacing(2);
    bottom->addWidget(m_knobBox, 1);
    m_style = new QComboBox(this);
    m_style->setObjectName(QStringLiteral("artStyle"));
    m_style->addItem(tr("Bleistiftskizze"), int(Pencil));
    m_style->addItem(tr("Kohlezeichnung"), int(Charcoal));
    m_style->addItem(tr("Tuschezeichnung"), int(Ink));
    m_style->addItem(tr("Wasserfarben"), int(Watercolor));
    m_style->addItem(tr("Impressionismus"), int(Impressionism));
    m_style->setCurrentIndex(std::clamp(settings.value(QStringLiteral("aiArt/style"), 0).toInt(), 0, m_style->count() - 1));
    form->addRow(tr("Stil:"), m_style);
    m_painter = new QComboBox(this);
    m_painter->addItems(painters());
    m_painter->setCurrentIndex(std::clamp(settings.value(QStringLiteral("aiArt/painter"), 0).toInt(), 0, m_painter->count() - 1));
    form->addRow(tr("Im Stil von:"), m_painter);
    m_wish = new QLineEdit(this);
    m_wish->setPlaceholderText(tr("leer = nur der Stil"));
    m_wish->setToolTip(tr("Zusätzlicher Wunsch, z.B. «Hintergrund nur angedeutet»"));
    form->addRow(tr("Wunsch:"), m_wish);
    auto* accountRow = new QHBoxLayout;
    m_account = new QComboBox(this);
    auto* setup = new QPushButton(tr("Einrichten …"), this);
    connect(setup, &QPushButton::clicked, this, &AiArtDialog::accountSetupRequested);
    accountRow->addWidget(m_account, 1);
    accountRow->addWidget(setup);
    form->addRow(tr("KI-Zugang:"), accountRow);
    auto* modelRow = new QHBoxLayout;
    m_imageModel = new QComboBox(this);
    m_imageModel->setEditable(true);
    m_quality = new QComboBox(this);
    m_quality->addItem(tr("Hoch"), QStringLiteral("high"));
    m_quality->addItem(tr("Mittel"), QStringLiteral("medium"));
    m_quality->addItem(tr("Niedrig"), QStringLiteral("low"));
    m_quality->setCurrentIndex(std::clamp(settings.value(QStringLiteral("aiOptimize/quality"), 1).toInt(), 0, 2));
    modelRow->addWidget(m_imageModel, 1);
    modelRow->addWidget(m_quality);
    form->addRow(tr("Bildmodell:"), modelRow);

    auto* right = new QVBoxLayout;
    bottom->addLayout(right);
    m_draw = new QPushButton(vek::icon(QStringLiteral("bitmap-ai")), tr("Zeichnen"), this);
    m_draw->setObjectName(QStringLiteral("draw"));
    m_draw->setDefault(true);
    right->addWidget(m_draw);
    auto* nav = new QHBoxLayout;
    m_prev = new QPushButton(QWidget::style()->standardIcon(QStyle::SP_ArrowLeft), QString(), this);
    m_next = new QPushButton(QWidget::style()->standardIcon(QStyle::SP_ArrowRight), QString(), this);
    m_variantLabel = new QLabel(this);
    m_variantLabel->setAlignment(Qt::AlignCenter);
    nav->addWidget(m_prev);
    nav->addWidget(m_variantLabel, 1);
    nav->addWidget(m_next);
    right->addLayout(nav);
    m_status = new QLabel(this);
    m_status->setObjectName(QStringLiteral("status"));
    m_status->setWordWrap(true);
    m_status->setMinimumWidth(300);
    right->addWidget(m_status);
    right->addStretch(1);
    auto* buttons = new QDialogButtonBox(this);
    m_apply = buttons->addButton(tr("Übernehmen"), QDialogButtonBox::AcceptRole);
    buttons->addButton(tr("Abbrechen"), QDialogButtonBox::RejectRole);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    right->addWidget(buttons);

    connect(m_style, &QComboBox::currentIndexChanged, this, [this] {
        rebuildKnobs();
        updateButtons();
    });
    connect(m_account, &QComboBox::currentIndexChanged, this, [this] { fillImageModels(); });
    connect(m_draw, &QPushButton::clicked, this, &AiArtDialog::draw);
    connect(m_prev, &QPushButton::clicked, this, [this] { showVariant(m_current - 1); });
    connect(m_next, &QPushButton::clicked, this, [this] { showVariant(m_current + 1); });
    reloadAccounts();
    rebuildKnobs();
    updatePreview();
    updateButtons();
    resize(1180, 700);
}

void AiArtDialog::rebuildKnobs()
{
    // Stellungen des bisherigen Stils merken, dann die Regler des neuen Stils (mit ihren gemerkten Werten) aufbauen
    QSettings settings;
    if (m_knobStyle >= 0)
        m_knobMemory.insert(m_knobStyle, m_knobs);
    if (m_knobStyle >= 0)
        for (auto it = m_knobs.cbegin(); it != m_knobs.cend(); ++it)
            settings.setValue(QStringLiteral("aiArt/knob/%1/%2").arg(m_knobStyle).arg(it.key()), it.value());
    while (m_knobForm->rowCount() > 0)
        m_knobForm->removeRow(0);
    m_knobs.clear();
    m_knobStyle = int(style());
    for (const Knob& k : knobs(style())) {
        const QVariant stored = m_knobMemory.value(m_knobStyle).contains(k.key)
                                    ? QVariant(m_knobMemory.value(m_knobStyle).value(k.key))
                                    : settings.value(QStringLiteral("aiArt/knob/%1/%2").arg(m_knobStyle).arg(k.key), k.value);
        const int value = std::clamp(stored.toInt(), 0, 100);
        m_knobs.insert(k.key, value);
        auto* row = new QHBoxLayout;
        auto* slider = new QSlider(Qt::Horizontal, m_knobBox);
        slider->setObjectName(QStringLiteral("knob-") + k.key);
        slider->setRange(0, 100);
        slider->setValue(value);
        slider->setToolTip(k.tooltip);
        auto* number = new QLabel(QString::number(value), m_knobBox);
        number->setMinimumWidth(QFontMetrics(number->font()).horizontalAdvance(QStringLiteral("100")) + 4);
        number->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        row->addWidget(slider, 1);
        row->addWidget(number);
        connect(slider, &QSlider::valueChanged, this, [this, key = k.key, number](int v) {
            m_knobs[key] = v;
            number->setText(QString::number(v));
        });
        auto* label = new QLabel(k.label + QLatin1Char(':'), m_knobBox);
        label->setToolTip(k.tooltip);
        m_knobForm->addRow(label, row);
    }
}

void AiArtDialog::setKnob(const QString& key, int value)
{
    if (auto* slider = m_knobBox->findChild<QSlider*>(QStringLiteral("knob-") + key))
        slider->setValue(value);
}

QHash<QString, int> AiArtDialog::knobValues() const
{
    return m_knobs;
}

QString AiArtDialog::currentPrompt() const
{
    return prompt(style(), m_painter->currentIndex(), m_wish->text(), m_knobs);
}

bool AiArtDialog::highFidelity() const
{
    return m_knobs.value(QStringLiteral("fidelity"), 70) >= 50;
}

AiArtDialog::~AiArtDialog()
{
    if (m_job)
        m_job->abort();
    saveSettings();
}

AiArtDialog::Style AiArtDialog::style() const
{
    return Style(m_style->currentData().toInt());
}

void AiArtDialog::setStyle(Style s, int painter)
{
    m_style->setCurrentIndex(m_style->findData(int(s)));
    m_painter->setCurrentIndex(std::clamp(painter, 0, m_painter->count() - 1));
}

void AiArtDialog::updatePreview()
{
    m_before->setPixmap(QPixmap::fromImage(m_thumb));
    if (m_current >= 0 && m_current < m_variants.size())
        m_after->setPixmap(QPixmap::fromImage(m_variants[m_current].scaled(m_thumb.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation)));
    else
        m_after->setText(tr("Hier erscheint die Zeichnung der KI."));
}

void AiArtDialog::updateButtons()
{
    const bool working = busy();
    m_painter->setEnabled(style() == Impressionism && !working);
    m_draw->setEnabled(!working && selectedAccount());
    m_draw->setText(m_variants.isEmpty() ? tr("Zeichnen") : tr("Weitere Variante"));
    m_prev->setVisible(!m_variants.isEmpty());
    m_next->setVisible(!m_variants.isEmpty());
    m_prev->setEnabled(m_current > 0);
    m_next->setEnabled(m_current + 1 < m_variants.size());
    m_variantLabel->setText(m_variants.isEmpty() ? QString() : tr("Variante %1 von %2").arg(m_current + 1).arg(m_variants.size()));
    m_apply->setEnabled(!working && m_current >= 0);
}

void AiArtDialog::showVariant(int index)
{
    if (index < 0 || index >= m_variants.size())
        return;
    m_current = index;
    updatePreview();
    updateButtons();
}

void AiArtDialog::setWish(const QString& wish)
{
    m_wish->setText(wish);
}

QImage AiArtDialog::resultImage() const
{
    return m_current >= 0 && m_current < m_variants.size() ? m_variants[m_current] : QImage();
}

void AiArtDialog::addResult(const QImage& answer, const QString& note)
{
    Q_UNUSED(note);
    if (m_content.isNull())
        aiopt::padForCloud(m_original, &m_content);
    QImage drawn = aiopt::unpadFromCloud(answer, m_content, m_original.size()).convertToFormat(QImage::Format_ARGB32);
    if (m_original.hasAlphaChannel()) {
        // freigestellte Bilder bleiben freigestellt: Deckkraft vom Original
        const QImage alpha = m_original.convertToFormat(QImage::Format_ARGB32);
        for (int y = 0; y < drawn.height(); ++y) {
            auto* d = reinterpret_cast<QRgb*>(drawn.scanLine(y));
            const auto* a = reinterpret_cast<const QRgb*>(alpha.constScanLine(y));
            for (int x = 0; x < drawn.width(); ++x)
                d[x] = qRgba(qRed(d[x]), qGreen(d[x]), qBlue(d[x]), qAlpha(a[x]));
        }
    }
    m_variants << drawn;
    m_current = int(m_variants.size()) - 1;
    updatePreview();
    updateButtons();
}

void AiArtDialog::draw()
{
    const ai::Account* account = selectedAccount();
    if (busy() || !account)
        return;
    saveSettings();
    AiImageJob::Request r;
    r.account = *account;
    r.model = m_imageModel->currentText();
    r.quality = m_quality->currentData().toString();
    r.prompt = currentPrompt();
    r.highFidelity = highFidelity();
    r.image = aiopt::padForCloud(m_original, &m_content);
    r.partialCrop = m_content;
    r.title = tr("Die KI zeichnet das Bild");
    m_job = new AiImageJob(r, this);
    connect(m_job, &AiImageJob::finished, this, [this, job = m_job.data()](const QImage& image) {
        addResult(image, job->model());
        m_status->setText(tr("Variante %1 von %2 · %3 · %4 s").arg(m_variants.size()).arg(m_variants.size()).arg(job->model()).arg(job->seconds()));
        job->deleteLater();
        updateButtons();
    });
    connect(m_job, &AiImageJob::failed, this, [this, job = m_job.data()](const QString& message) {
        m_status->setText(message);
        job->deleteLater();
        updateButtons();
    });
    connect(m_job, &AiImageJob::cancelled, this, [this, job = m_job.data()] {
        m_status->setText(tr("Abgebrochen."));
        job->deleteLater();
        updateButtons();
    });
    m_status->setText(tr("Bild wird an die KI (%1) geschickt … das dauert meist eine halbe bis zwei Minuten.").arg(m_job->model()));
    m_job->start();
    updateButtons();
}

void AiArtDialog::reloadAccounts()
{
    QSettings settings;
    const QString current = m_account->currentIndex() >= 0 ? m_account->currentData().toString()
                                                           : settings.value(QStringLiteral("aiOptimize/account"), ai::currentAccount().id).toString();
    QList<ai::Account> list;
    for (const ai::Account& a : ai::accounts())
        if (a.kind != QLatin1String("claude_code") && !aiopt::imageModels(a.kind).isEmpty())
            list << a;
    setAccounts(list);
    const int index = m_account->findData(current);
    if (index >= 0)
        m_account->setCurrentIndex(index);
    if (list.isEmpty())
        m_status->setText(tr("Noch kein passender KI-Zugang. Zum Zeichnen braucht es einen Zugang zu OpenAI oder Google Gemini mit "
                             "API-Schlüssel: „Einrichten …“."));
}

void AiArtDialog::setAccounts(const QList<ai::Account>& accounts)
{
    {
        const QSignalBlocker block(m_account);
        m_accounts = accounts;
        m_account->clear();
        for (const ai::Account& a : accounts)
            m_account->addItem(a.displayName(), a.id);
        m_account->setEnabled(!accounts.isEmpty());
    }
    m_status->clear();
    fillImageModels();
    updateButtons();
}

const ai::Account* AiArtDialog::selectedAccount() const
{
    const int index = m_account->currentIndex();
    return index >= 0 && index < m_accounts.size() ? &m_accounts[index] : nullptr;
}

void AiArtDialog::fillImageModels()
{
    const ai::Account* account = selectedAccount();
    const QString kind = account ? account->kind : QString();
    const QStringList models = aiopt::imageModels(kind);
    const QSignalBlocker block(m_imageModel);
    m_imageModel->clear();
    m_imageModel->addItems(models);
    const QString saved = QSettings().value(QStringLiteral("aiOptimize/imageModel/") + kind).toString();
    m_imageModel->setCurrentText(saved.isEmpty() && !models.isEmpty() ? models.first() : saved);
    m_quality->setVisible(kind == QLatin1String("openai"));
}

void AiArtDialog::saveSettings() const
{
    QSettings settings;
    settings.setValue(QStringLiteral("aiArt/style"), m_style->currentIndex());
    settings.setValue(QStringLiteral("aiArt/painter"), m_painter->currentIndex());
    for (auto it = m_knobs.cbegin(); it != m_knobs.cend(); ++it)
        settings.setValue(QStringLiteral("aiArt/knob/%1/%2").arg(m_knobStyle).arg(it.key()), it.value());
    if (const ai::Account* a = selectedAccount()) {
        settings.setValue(QStringLiteral("aiOptimize/account"), a->id);
        if (!m_imageModel->currentText().trimmed().isEmpty())
            settings.setValue(QStringLiteral("aiOptimize/imageModel/") + a->kind, m_imageModel->currentText().trimmed());
    }
    settings.setValue(QStringLiteral("aiOptimize/quality"), m_quality->currentIndex());
}

} // namespace vek
