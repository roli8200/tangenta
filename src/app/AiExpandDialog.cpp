#include "AiExpandDialog.h"
#include "Theme.h"

#include "AiImageDialog.h"
#include "AiImageJob.h"
#include "Busy.h"
#include "Icons.h"
#include "ImageObject.h"
#include "SuperClipObject.h"

#include <QBuffer>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QPainter>
#include <QPushButton>
#include <QSettings>
#include <QSignalBlocker>
#include <QStyle>
#include <QTimer>
#include <QVBoxLayout>

#include <cmath>

namespace vek {

namespace {

struct AspectChoice {
    const char* label;
    double ratio; // Breite / Höhe im Querformat
};
const AspectChoice kAspects[] = {{"1:1", 1.0},       {"4:3", 4.0 / 3.0}, {"3:2", 1.5},
                                 {"16:9", 16.0 / 9.0}, {"5:4", 1.25},      {"A4, A3 … (1:1,414)", 1.41421356}};

QByteArray pngOf(const QImage& image)
{
    QByteArray png;
    QBuffer buffer(&png);
    buffer.open(QIODevice::WriteOnly);
    image.save(&buffer, "PNG");
    return png;
}

// Schachbrett für den neuen, noch leeren Rand
void checker(QPainter& p, const QRect& r)
{
    p.save();
    p.setClipRect(r);
    const int s = 8;
    for (int y = r.top(); y < r.bottom(); y += s)
        for (int x = r.left(); x < r.right(); x += s)
            p.fillRect(QRect(x, y, s, s), ((x - r.left()) / s + (y - r.top()) / s) % 2 ? QColor(0xdd, 0xe3, 0xeb) : QColor(0xf4, 0xf6, 0xf9));
    p.restore();
}

} // namespace

AiExpandDialog::AiExpandDialog(const Context& context, QWidget* parent) : QDialog(parent), m_context(context)
{
    setWindowTitle(tr("Bild mit KI erweitern"));
    setProperty("helpTopic", QStringLiteral("dlg-ai-expand"));
    m_thumb = context.image.width() > 1400 || context.image.height() > 1400
        ? context.image.scaled(1400, 1400, Qt::KeepAspectRatio, Qt::SmoothTransformation).convertToFormat(QImage::Format_ARGB32)
        : context.image.convertToFormat(QImage::Format_ARGB32);
    QSettings settings;

    auto* main = new QHBoxLayout(this);
    m_preview = new QLabel(this);
    m_preview->setObjectName(QStringLiteral("expandPreview"));
    m_preview->setMinimumSize(440, 380);
    m_preview->setAlignment(Qt::AlignCenter);
    main->addWidget(m_preview, 1);

    auto* right = new QVBoxLayout;
    main->addLayout(right);
    auto* form = new QFormLayout;
    right->addLayout(form);

    m_target = new QComboBox(this);
    m_target->setObjectName(QStringLiteral("target"));
    m_target->addItem(tr("Rahmen füllen"), int(Target::Frame));
    m_target->addItem(tr("Bis zum Seitenrand mit Anschnitt"), int(Target::PageEdge));
    m_target->addItem(tr("Seitenverhältnis"), int(Target::Aspect));
    m_target->addItem(tr("Frei (mm je Seite)"), int(Target::Free));
    if (context.frame.isNull())
        m_target->removeItem(0); // kein Rahmen, der grösser ist als das Bild
    form->addRow(tr("Erweitern:"), m_target);

    m_bleed = new QDoubleSpinBox(this);
    m_bleed->setRange(0, 20);
    m_bleed->setDecimals(1);
    m_bleed->setSingleStep(0.5);
    m_bleed->setSuffix(tr(" mm"));
    m_bleed->setValue(settings.value(QStringLiteral("aiExpand/bleed"), context.bleed).toDouble());
    m_bleed->setToolTip(tr("So weit reicht das Bild über den Seitenrand hinaus (Druckereien verlangen meist 2 oder 3 mm)"));
    form->addRow(tr("Anschnitt:"), m_bleed);

    auto* aspectRow = new QHBoxLayout;
    m_aspect = new QComboBox(this);
    for (const AspectChoice& a : kAspects)
        m_aspect->addItem(QString::fromUtf8(a.label), a.ratio);
    m_aspect->setCurrentIndex(std::clamp(settings.value(QStringLiteral("aiExpand/aspect"), 3).toInt(), 0, m_aspect->count() - 1));
    m_orientation = new QComboBox(this);
    m_orientation->addItem(tr("quer"), false);
    m_orientation->addItem(tr("hoch"), true);
    m_orientation->setCurrentIndex(context.size.height() > context.size.width() ? 1 : 0);
    aspectRow->addWidget(m_aspect, 1);
    aspectRow->addWidget(m_orientation);
    form->addRow(tr("Seitenverhältnis:"), aspectRow);

    auto* sides = new QGridLayout;
    const QString names[4] = {tr("Links"), tr("Oben"), tr("Rechts"), tr("Unten")};
    const QString ids[4] = {QStringLiteral("left"), QStringLiteral("top"), QStringLiteral("right"), QStringLiteral("bottom")};
    for (int i = 0; i < 4; ++i) {
        m_side[i] = new QDoubleSpinBox(this);
        m_side[i]->setObjectName(ids[i]);
        m_side[i]->setRange(0, 2000);
        m_side[i]->setDecimals(1);
        m_side[i]->setSuffix(tr(" mm"));
        sides->addWidget(new QLabel(names[i], this), i / 2, (i % 2) * 2);
        sides->addWidget(m_side[i], i / 2, (i % 2) * 2 + 1);
    }
    form->addRow(tr("Neuer Rand:"), sides);

    m_summary = new QLabel(this);
    m_summary->setObjectName(QStringLiteral("summary"));
    m_summary->setWordWrap(true);
    form->addRow(QString(), m_summary);

    m_wish = new QLineEdit(this);
    m_wish->setPlaceholderText(tr("leer = Bild passend fortsetzen"));
    m_wish->setToolTip(tr("Was im neuen Rand zu sehen sein soll, z.B. «mehr Himmel» oder «Sandstrand»"));
    form->addRow(tr("Im neuen Rand:"), m_wish);

    auto* accountRow = new QHBoxLayout;
    m_account = new QComboBox(this);
    m_account->setObjectName(QStringLiteral("account"));
    auto* setup = new QPushButton(tr("Einrichten …"), this);
    setup->setToolTip(tr("KI-Zugänge unter Optionen > Global > KI"));
    connect(setup, &QPushButton::clicked, this, &AiExpandDialog::accountSetupRequested);
    accountRow->addWidget(m_account, 1);
    accountRow->addWidget(setup);
    form->addRow(tr("KI-Zugang:"), accountRow);
    auto* modelRow = new QHBoxLayout;
    m_imageModel = new QComboBox(this);
    m_imageModel->setEditable(true);
    m_imageModel->setToolTip(tr("Bildmodell des Anbieters; eigene Modellnamen lassen sich eintippen"));
    m_quality = new QComboBox(this);
    m_quality->addItem(tr("Hoch"), QStringLiteral("high"));
    m_quality->addItem(tr("Mittel"), QStringLiteral("medium"));
    m_quality->addItem(tr("Niedrig"), QStringLiteral("low"));
    m_quality->setCurrentIndex(std::clamp(settings.value(QStringLiteral("aiOptimize/quality"), 1).toInt(), 0, 2));
    modelRow->addWidget(m_imageModel, 1);
    modelRow->addWidget(m_quality);
    form->addRow(tr("Bildmodell:"), modelRow);

    m_expand = new QPushButton(vek::icon(QStringLiteral("bitmap-expand")), tr("Erweitern"), this);
    m_expand->setObjectName(QStringLiteral("expand"));
    m_expand->setDefault(true);
    right->addWidget(m_expand);

    auto* nav = new QHBoxLayout;
    m_prev = new QPushButton(style()->standardIcon(QStyle::SP_ArrowLeft), QString(), this);
    m_next = new QPushButton(style()->standardIcon(QStyle::SP_ArrowRight), QString(), this);
    m_prev->setToolTip(tr("Vorherige Variante"));
    m_next->setToolTip(tr("Nächste Variante"));
    m_variantLabel = new QLabel(this);
    m_variantLabel->setAlignment(Qt::AlignCenter);
    nav->addWidget(m_prev);
    nav->addWidget(m_variantLabel, 1);
    nav->addWidget(m_next);
    right->addLayout(nav);

    m_status = new QLabel(this);
    m_status->setObjectName(QStringLiteral("status"));
    m_status->setWordWrap(true);
    m_status->setMinimumWidth(340);
    right->addWidget(m_status);
    right->addStretch(1);

    auto* buttons = new QDialogButtonBox(this);
    m_apply = buttons->addButton(tr("Übernehmen"), QDialogButtonBox::AcceptRole);
    buttons->addButton(tr("Abbrechen"), QDialogButtonBox::RejectRole);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    right->addWidget(buttons);

    // Ziel wie zuletzt, sonst: Rahmen, wenn es einen gibt; sonst Seitenrand
    const int savedTarget = settings.value(QStringLiteral("aiExpand/target"), -1).toInt();
    int index = m_target->findData(savedTarget);
    if (index < 0)
        index = 0;
    if (!context.frame.isNull())
        index = m_target->findData(int(Target::Frame)); // ein zu grosser Rahmen ist fast immer der Anlass
    m_target->setCurrentIndex(index);

    connect(m_target, &QComboBox::currentIndexChanged, this, [this] { recompute(); });
    connect(m_bleed, &QDoubleSpinBox::valueChanged, this, [this] { recompute(); });
    connect(m_aspect, &QComboBox::currentIndexChanged, this, [this] { recompute(); });
    connect(m_orientation, &QComboBox::currentIndexChanged, this, [this] { recompute(); });
    for (QDoubleSpinBox* s : m_side)
        connect(s, &QDoubleSpinBox::valueChanged, this, [this] {
            if (m_loading)
                return;
            // Eigene Werte: Ziel «Frei»
            if (target() != Target::Free) {
                const QSignalBlocker block(m_target);
                m_target->setCurrentIndex(m_target->findData(int(Target::Free)));
            }
            recompute();
        });
    connect(m_account, &QComboBox::currentIndexChanged, this, [this] { fillImageModels(); });
    connect(m_expand, &QPushButton::clicked, this, &AiExpandDialog::expand);
    connect(m_prev, &QPushButton::clicked, this, [this] { showVariant(m_current - 1); });
    connect(m_next, &QPushButton::clicked, this, [this] { showVariant(m_current + 1); });

    reloadAccounts();
    m_loading = false;
    recompute();
    resize(1040, 620);
}

AiExpandDialog::~AiExpandDialog()
{
    if (m_job)
        m_job->abort();
    saveSettings();
}

AiExpandDialog::Target AiExpandDialog::target() const
{
    return Target(m_target->currentData().toInt());
}

AiExpandDialog::Context AiExpandDialog::contextFor(const ImageObject& image, const QSizeF& page, double bleed)
{
    Context context;
    context.image = image.image();
    context.size = image.size();
    context.transform = image.transform();
    context.page = page;
    context.bleed = bleed;
    // Rahmen: der eigene (mit dem Formwerkzeug grösser gezogen) oder der SuperClip-Rahmen, in dem das Bild steckt
    QMarginsF frame = expand::toFrame(image);
    if (const auto* clip = node_cast<SuperClipObject>(image.parent()); clip && clip->frame() && clip->frame() != &image) {
        const QMarginsF cover = expand::toCover(image.size(), image.transform(), clip->frame()->boundingRect());
        frame = QMarginsF(std::max(frame.left(), cover.left()), std::max(frame.top(), cover.top()), std::max(frame.right(), cover.right()),
                          std::max(frame.bottom(), cover.bottom()));
    }
    context.frame = frame;
    return context;
}

QStringList AiExpandDialog::aspectLabels()
{
    QStringList labels;
    for (const AspectChoice& a : kAspects)
        labels << QString::fromUtf8(a.label);
    return labels;
}

void AiExpandDialog::setAspect(int index)
{
    if (index >= 0 && index < m_aspect->count())
        m_aspect->setCurrentIndex(index);
}

void AiExpandDialog::setTarget(Target t)
{
    const int index = m_target->findData(int(t));
    if (index >= 0)
        m_target->setCurrentIndex(index);
}

QMarginsF AiExpandDialog::margins() const
{
    return expand::exactMargins(m_context.image.size(), m_context.size, m_pixels);
}

QMargins AiExpandDialog::pixelMargins() const
{
    return m_pixels;
}

QMarginsF AiExpandDialog::documentMargins() const
{
    return expand::toDocument(margins(), m_context.transform);
}

void AiExpandDialog::setDocumentMargins(const QMarginsF& doc)
{
    {
        const QSignalBlocker block(m_target);
        m_target->setCurrentIndex(m_target->findData(int(Target::Free)));
    }
    m_loading = true;
    const double v[4] = {doc.left(), doc.top(), doc.right(), doc.bottom()};
    for (int i = 0; i < 4; ++i)
        m_side[i]->setValue(v[i]);
    m_loading = false;
    recompute();
}

void AiExpandDialog::recompute()
{
    const Target t = target();
    m_bleed->setEnabled(t == Target::PageEdge);
    m_aspect->setEnabled(t == Target::Aspect);
    m_orientation->setEnabled(t == Target::Aspect);
    QMarginsF local;
    switch (t) {
    case Target::Frame:
        local = m_context.frame;
        break;
    case Target::PageEdge:
        local = expand::toPageEdge(m_context.size, m_context.transform, m_context.page, m_bleed->value());
        break;
    case Target::Aspect: {
        double ratio = m_aspect->currentData().toDouble();
        if (m_orientation->currentData().toBool())
            ratio = 1.0 / ratio;
        local = expand::toAspect(m_context.size, ratio);
        break;
    }
    case Target::Free:
        local = expand::fromDocument(QMarginsF(m_side[0]->value(), m_side[1]->value(), m_side[2]->value(), m_side[3]->value()),
                                     m_context.transform);
        break;
    }
    const QMargins before = m_pixels;
    m_pixels = expand::pixelMargins(m_context.image.size(), m_context.size, local);
    if (t != Target::Free) {
        // Felder zeigen, was das Ziel ergibt (mm im Dokument)
        const QMarginsF doc = documentMargins();
        const double v[4] = {doc.left(), doc.top(), doc.right(), doc.bottom()};
        const bool loading = m_loading;
        m_loading = true;
        for (int i = 0; i < 4; ++i) {
            const QSignalBlocker block(m_side[i]);
            m_side[i]->setValue(v[i]);
        }
        m_loading = loading;
    }
    const QMarginsF dm = documentMargins();
    const QMarginsF sizeDoc = expand::toDocument(QMarginsF(m_context.size.width(), m_context.size.height(), 0, 0), m_context.transform);
    QString text;
    if (m_pixels.isNull()) {
        text = t == Target::PageEdge ? tr("Das Bild liegt nicht nahe am Seitenrand: Es gibt nichts zu erweitern.")
             : t == Target::Frame    ? tr("Der Rahmen liegt schon im Bild.")
                                     : tr("Das Bild hat schon dieses Format.");
    } else {
        text = expand::describe(QSizeF(sizeDoc.left(), sizeDoc.top()), dm, m_context.image.size(), m_pixels);
        const QSize px = m_context.image.size();
        if (m_pixels.left() + m_pixels.right() > px.width() || m_pixels.top() + m_pixels.bottom() > px.height())
            text += QStringLiteral("<br><span style='color:%1'>%2</span>")
                        .arg(theme::pick(QColor(0xb3, 0x5c, 0x00), theme::color(theme::Ui::Warning)).name(),
                             tr("Der neue Rand ist grösser als das Bild selbst: Die KI muss viel erfinden."));
    }
    m_summary->setText(text);
    if (before != m_pixels && !m_variants.isEmpty()) {
        // Varianten gehören zu bestimmten Rändern
        m_variants.clear();
        m_current = -1;
        m_status->setText(tr("Ränder geändert: Die bisherigen Varianten wurden verworfen."));
    }
    updatePreview();
    updateButtons();
}

void AiExpandDialog::resizeEvent(QResizeEvent* event)
{
    QDialog::resizeEvent(event);
    // beim Öffnen hat das Vorschaufeld seine Grösse erst nach dem Layout (Video 58: Vorschau blieb klein)
    QTimer::singleShot(0, this, &AiExpandDialog::updatePreview);
}

void AiExpandDialog::updatePreview()
{
    const QSize area(m_context.image.width() + m_pixels.left() + m_pixels.right(),
                     m_context.image.height() + m_pixels.top() + m_pixels.bottom());
    const QSize box = m_preview->size().isEmpty() ? QSize(440, 380) : m_preview->size() - QSize(16, 16);
    const QSize fit = area.scaled(box, Qt::KeepAspectRatio);
    if (fit.isEmpty())
        return;
    const double k = double(fit.width()) / area.width();
    QPixmap pix(fit);
    pix.fill(Qt::transparent);
    QPainter p(&pix);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF orig(m_pixels.left() * k, m_pixels.top() * k, m_context.image.width() * k, m_context.image.height() * k);
    if (m_current >= 0 && m_current < m_variants.size()) {
        p.drawImage(QRectF(QPointF(0, 0), fit), m_variants[m_current].image);
    } else {
        checker(p, QRect(QPoint(0, 0), fit));
        p.drawImage(orig, m_thumb);
    }
    // Lage des Originals gestrichelt
    p.setPen(QPen(QColor(0x2f, 0x6f, 0xcf), 1.5, Qt::DashLine));
    p.setBrush(Qt::NoBrush);
    p.drawRect(orig.adjusted(0.5, 0.5, -0.5, -0.5));
    p.end();
    m_preview->setPixmap(pix);
}

void AiExpandDialog::updateButtons()
{
    const bool working = busy();
    const bool anything = !m_pixels.isNull();
    m_expand->setEnabled(!working && anything && selectedAccount());
    m_expand->setText(m_variants.isEmpty() ? tr("Erweitern") : tr("Weitere Variante"));
    m_prev->setEnabled(m_current > 0);
    m_next->setEnabled(m_current + 1 < m_variants.size());
    m_prev->setVisible(!m_variants.isEmpty());
    m_next->setVisible(!m_variants.isEmpty());
    m_variantLabel->setText(m_variants.isEmpty() ? QString()
                                                 : tr("Variante %1 von %2").arg(m_current + 1).arg(m_variants.size()));
    m_apply->setEnabled(!working && m_current >= 0);
    m_target->setEnabled(!working);
    for (QDoubleSpinBox* s : m_side)
        s->setEnabled(!working);
}

void AiExpandDialog::showVariant(int index)
{
    if (index < 0 || index >= m_variants.size())
        return;
    m_current = index;
    updatePreview();
    updateButtons();
}

QImage AiExpandDialog::resultImage() const
{
    return m_current >= 0 && m_current < m_variants.size() ? m_variants[m_current].image : QImage();
}

QMarginsF AiExpandDialog::resultMargins() const
{
    if (m_current < 0 || m_current >= m_variants.size())
        return {};
    return expand::exactMargins(m_context.image.size(), m_context.size, m_variants[m_current].pixels);
}

expand::Request AiExpandDialog::request() const
{
    const QSize area(m_context.image.width() + m_pixels.left() + m_pixels.right(),
                     m_context.image.height() + m_pixels.top() + m_pixels.bottom());
    return expand::prepare(m_context.image, m_pixels, aiopt::cloudSize(area));
}

void AiExpandDialog::addResult(const QImage& answer, const QString& note)
{
    // Antwort zur Anfrage, die unterwegs war (Tests ohne Anfrage: die aktuellen Ränder)
    if (m_sent.image.isNull()) {
        m_sent = request();
        m_sentPixels = m_pixels;
    }
    m_lastAnswer = answer;
    Variant v;
    v.pixels = m_sentPixels;
    v.note = note;
    {
        busy::Scope busy(tr("Neuer Rand wird eingesetzt …"));
        v.image = expand::compose(m_context.image, m_sentPixels, answer, m_sent);
    }
    m_sent = {};
    if (v.pixels != m_pixels)
        return; // Ränder inzwischen geändert
    m_variants << v;
    m_current = int(m_variants.size()) - 1;
    updatePreview();
    updateButtons();
}

void AiExpandDialog::reloadAccounts()
{
    QSettings settings;
    const QString current = m_account->currentIndex() >= 0 ? m_account->currentData().toString()
                                                           : settings.value(QStringLiteral("aiOptimize/account"), ai::currentAccount().id).toString();
    const QSignalBlocker block(m_account);
    m_accounts.clear();
    m_account->clear();
    for (const ai::Account& a : ai::accounts()) {
        if (a.kind == QLatin1String("claude_code") || aiopt::imageModels(a.kind).isEmpty())
            continue;
        m_accounts << a;
        m_account->addItem(a.displayName(), a.id);
        if (a.id == current)
            m_account->setCurrentIndex(m_account->count() - 1);
    }
    m_account->setEnabled(!m_accounts.isEmpty());
    const QString missing = tr("Noch kein passender KI-Zugang. Zum Erweitern braucht es einen Zugang zu OpenAI oder Google Gemini mit "
                               "API-Schlüssel: „Einrichten …“.");
    if (m_accounts.isEmpty())
        m_status->setText(missing);
    else if (m_status->text() == missing)
        m_status->clear(); // nach «Einrichten …» blieb der Hinweis stehen (Video 58)
    fillImageModels();
    updateButtons();
}

void AiExpandDialog::setAccounts(const QList<ai::Account>& accounts)
{
    const QSignalBlocker block(m_account);
    m_accounts = accounts;
    m_account->clear();
    for (const ai::Account& a : accounts)
        m_account->addItem(a.displayName(), a.id);
    m_account->setEnabled(!accounts.isEmpty());
    m_status->clear();
    fillImageModels();
    updateButtons();
}

const ai::Account* AiExpandDialog::selectedAccount() const
{
    const int index = m_account->currentIndex();
    return index >= 0 && index < m_accounts.size() ? &m_accounts[index] : nullptr;
}

void AiExpandDialog::fillImageModels()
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

void AiExpandDialog::saveSettings() const
{
    QSettings settings;
    settings.setValue(QStringLiteral("aiExpand/target"), m_target->currentData().toInt());
    settings.setValue(QStringLiteral("aiExpand/bleed"), m_bleed->value());
    settings.setValue(QStringLiteral("aiExpand/aspect"), m_aspect->currentIndex());
    if (const ai::Account* a = selectedAccount()) {
        settings.setValue(QStringLiteral("aiOptimize/account"), a->id);
        if (!m_imageModel->currentText().trimmed().isEmpty())
            settings.setValue(QStringLiteral("aiOptimize/imageModel/") + a->kind, m_imageModel->currentText().trimmed());
    }
    settings.setValue(QStringLiteral("aiOptimize/quality"), m_quality->currentIndex());
}

void AiExpandDialog::finishVariant(const QImage& image, const QString& note)
{
    Variant v;
    v.pixels = m_sentPixels;
    v.note = note;
    v.image = image;
    if (v.pixels != m_pixels)
        return; // Ränder inzwischen geändert
    m_variants << v;
    m_current = int(m_variants.size()) - 1;
    updatePreview();
    updateButtons();
}

void AiExpandDialog::sendStrip()
{
    const ai::Account* account = selectedAccount();
    if (!account || m_strips.isEmpty())
        return;
    m_strip = m_strips.takeFirst();
    const QRect crop = expand::stripCrop(m_stripImage.size(), m_strip);
    const QMargins margins = expand::stripMargins(m_strip);
    const QSize area(crop.width() + margins.left() + margins.right(), crop.height() + margins.top() + margins.bottom());
    m_sent = expand::prepare(m_stripImage.copy(crop), margins, aiopt::cloudSize(area));
    const bool gemini = account->kind == QLatin1String("gemini");
    AiImageJob::Request r;
    r.account = *account;
    r.model = m_imageModel->currentText();
    r.quality = m_quality->currentData().toString();
    r.prompt = expand::prompt(m_wish->text(), gemini);
    r.image = gemini ? expand::withGreyBorder(m_sent) : m_sent.image;
    r.mask = gemini ? QImage() : m_sent.mask;
    r.partialCrop = m_sent.content;
    const int done = m_stripCount - int(m_strips.size());
    r.title = tr("Die KI malt den neuen Rand (%1 von %2)").arg(done).arg(m_stripCount);
    m_job = new AiImageJob(r, this);
    connect(m_job, &AiImageJob::finished, this, [this, job = m_job.data()](const QImage& image) {
        {
            busy::Scope busy(tr("Neuer Rand wird eingesetzt …"));
            // Fehlersuche: Gesendetes, Maske, Antwort und Ergebnis je Streifen ablegen
            static const QString dump = qEnvironmentVariable("VEK_EXPAND_DUMP");
            const QString stem = dump.isEmpty() ? QString() : dump + QStringLiteral("/streifen-%1-").arg(int(m_strip.side));
            if (!stem.isEmpty()) {
                m_sent.image.save(stem + QStringLiteral("gesendet.png"));
                m_sent.mask.save(stem + QStringLiteral("maske.png"));
                image.save(stem + QStringLiteral("antwort.png"));
                qInfo("Streifen %d: Inhalt %d,%d %dx%d", int(m_strip.side), m_sent.content.x(), m_sent.content.y(), m_sent.content.width(),
                      m_sent.content.height());
            }
            m_stripImage = expand::applyStrip(m_stripImage, m_strip, image, m_sent);
            if (!stem.isEmpty())
                m_stripImage.save(stem + QStringLiteral("ergebnis.png"));
        }
        const QString model = job->model();
        const int seconds = job->seconds();
        job->deleteLater();
        if (m_stripImage.isNull()) {
            m_sent = {};
            m_status->setText(tr("Die Antwort der KI liess sich nicht einsetzen."));
            updateButtons();
            return;
        }
        if (!m_strips.isEmpty()) {
            sendStrip();
            return;
        }
        m_sent = {};
        finishVariant(m_stripImage, model);
        m_status->setText(tr("Variante %1 von %2 · %3 · %4 s").arg(m_variants.size()).arg(m_variants.size()).arg(model).arg(seconds));
        updateButtons();
    });
    connect(m_job, &AiImageJob::failed, this, [this, job = m_job.data()](const QString& message) {
        m_sent = {};
        m_strips.clear();
        m_status->setText(message);
        job->deleteLater();
        updateButtons();
    });
    connect(m_job, &AiImageJob::cancelled, this, [this, job = m_job.data()] {
        m_sent = {};
        m_strips.clear();
        m_status->setText(tr("Abgebrochen."));
        job->deleteLater();
        updateButtons();
    });
    m_status->setText(tr("Rand %1 von %2 wird an die KI (%3) geschickt …").arg(done).arg(m_stripCount).arg(m_job->model()));
    m_job->start();
    updateButtons();
}

void AiExpandDialog::expand()
{
    const ai::Account* account = selectedAccount();
    if (busy() || !account || m_pixels.isNull())
        return;
    saveSettings();
    m_sentPixels = m_pixels;
    // schmale Ränder einzeln, mit Ausschnitt nahe der Kante (Restnaht Video 58)
    if (expand::preferStrips(m_context.image.size(), m_pixels)) {
        m_strips = expand::strips(m_pixels);
        m_stripCount = int(m_strips.size());
        m_stripImage = m_context.image;
        sendStrip();
        return;
    }
    m_sent = request();
    const bool gemini = account->kind == QLatin1String("gemini");
    AiImageJob::Request r;
    r.account = *account;
    r.model = m_imageModel->currentText();
    r.quality = m_quality->currentData().toString();
    r.prompt = expand::prompt(m_wish->text(), gemini);
    r.image = gemini ? expand::withGreyBorder(m_sent) : m_sent.image;
    r.mask = gemini ? QImage() : m_sent.mask;
    r.partialCrop = m_sent.content;
    r.title = tr("Die KI malt den neuen Rand");
    m_job = new AiImageJob(r, this);
    connect(m_job, &AiImageJob::finished, this, [this, job = m_job.data()](const QImage& image) {
        addResult(image, job->model());
        m_status->setText(tr("Variante %1 von %2 · %3 · %4 s").arg(m_variants.size()).arg(m_variants.size()).arg(job->model()).arg(job->seconds()));
        job->deleteLater();
        updateButtons();
    });
    connect(m_job, &AiImageJob::failed, this, [this, job = m_job.data()](const QString& message) {
        m_sent = {};
        m_status->setText(message);
        job->deleteLater();
        updateButtons();
    });
    connect(m_job, &AiImageJob::cancelled, this, [this, job = m_job.data()] {
        m_sent = {};
        m_status->setText(tr("Abgebrochen."));
        job->deleteLater();
        updateButtons();
    });
    m_status->setText(tr("Bild wird an die KI (%1) geschickt … das dauert meist eine halbe bis zwei Minuten.").arg(m_job->model()));
    m_job->start();
    updateButtons();
}

} // namespace vek
