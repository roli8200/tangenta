#include "AiGenerateDialog.h"

#include "AiImageDialog.h"
#include "Icons.h"
#include "SimpleWidgets.h"
#include "Theme.h"

#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QFormLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QListWidget>
#include <QPainter>
#include <QPainterPath>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QResizeEvent>
#include <QSettings>
#include <QSignalBlocker>
#include <QStackedWidget>
#include <QTextCursor>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <initializer_list>

namespace vek {

namespace {

const QString kSheet = QStringLiteral(R"(
    QFrame#aiGenerateNotice, QFrame#aiGenerateAccessHint { border: 1px solid @fieldBorder; border-radius: 8px; background: @bar; }
    QToolButton[chip="true"] { border: 1px solid @fieldBorder; border-radius: 13px; padding: 3px 12px; background: @field; color: @text; }
    QToolButton[chip="true"]:hover { background: @hover; border-color: @hoverBorder; }
    QToolButton[chip="true"]:checked { border: 2px solid @accent; padding: 2px 11px; background: @checked; color: @text; }
    QToolButton[chip="true"]:disabled { color: @faintText; }
    QListWidget#aiGenerateVariants { border: 1px solid @fieldBorder; border-radius: 8px; background: @panel; padding: 6px; }
    QListWidget#aiGenerateVariants::item { border: 3px solid transparent; border-radius: 6px; }
    QListWidget#aiGenerateVariants::item:selected { border-color: @accent; background: @checked; }
    QLabel#aiGeneratePlaceholder { border: 1px solid @fieldBorder; border-radius: 8px; background: @panel; }
)");

QLabel* sectionTitle(const QString& text, QWidget* parent)
{
    auto* l = new QLabel(text, parent);
    QFont f = l->font();
    f.setBold(true);
    l->setFont(f);
    return l;
}

QToolButton* chip(const QString& text, const QString& name, QWidget* parent)
{
    auto* b = new QToolButton(parent);
    b->setObjectName(name);
    b->setProperty("chip", true);
    b->setText(text);
    b->setCheckable(true);
    b->setCursor(Qt::PointingHandCursor);
    b->setMinimumHeight(28);
    return b;
}

} // namespace

AiGenerateDialog::AiGenerateDialog(const aigen::Target& target, const QSizeF& pageSize, const QString& pageName, bool print, QWidget* parent)
    : QDialog(parent), m_target(target), m_page(pageSize), m_print(print)
{
    setWindowTitle(tr("Bild mit KI erzeugen"));
    setProperty("helpTopic", QStringLiteral("dlg-ai-generate"));
    m_ratios = aigen::ratios(target, pageSize, pageName);
    QSettings settings;

    auto* main = new QVBoxLayout(this);
    main->setContentsMargins(18, 16, 18, 14);
    main->setSpacing(12);
    // Kopf: Symbol, Titel, eine Zeile Erklärung
    auto* head = new QHBoxLayout;
    head->setSpacing(12);
    auto* glyph = new QLabel(this);
    glyph->setPixmap(icon(QStringLiteral("bitmap-ai")).pixmap(36, 36));
    glyph->setFixedSize(36, 36);
    head->addWidget(glyph, 0, Qt::AlignTop);
    auto* headText = new QVBoxLayout;
    headText->setSpacing(2);
    auto* title = new QLabel(tr("Bild mit KI erzeugen"), this);
    QFont tf = title->font();
    tf.setBold(true);
    tf.setPointSizeF(tf.pointSizeF() * 1.3);
    title->setFont(tf);
    headText->addWidget(title);
    auto* intro = new QLabel(tr("Beschreiben Sie, was das Bild zeigen soll. Die KI malt Varianten, Sie wählen eine aus."), this);
    intro->setWordWrap(true);
    theme::bind(intro, [intro] { intro->setStyleSheet(theme::hintStyle()); });
    headText->addWidget(intro);
    head->addLayout(headText, 1);
    main->addLayout(head);

    auto* body = new QHBoxLayout;
    body->setSpacing(18);
    main->addLayout(body, 1);

    // --- links: Eingaben (feste Breite, rechts wachsen die Varianten mit dem Fenster) ----------------------------------
    auto* leftPane = new QWidget(this);
    leftPane->setFixedWidth(420);
    auto* left = new QVBoxLayout(leftPane);
    left->setContentsMargins(0, 0, 0, 0);
    left->setSpacing(6);
    body->addWidget(leftPane, 0);
    left->addWidget(sectionTitle(tr("Was soll das Bild zeigen?"), this));
    m_description = new QPlainTextEdit(this);
    m_description->setObjectName(QStringLiteral("aiGenerateDescription"));
    m_description->setPlaceholderText(tr("Zum Beispiel: Sonnenblumenfeld im Abendlicht, im Hintergrund Berge"));
    m_description->setTabChangesFocus(true);
    m_description->setFixedHeight(m_description->fontMetrics().lineSpacing() * 4 + 14);
    m_description->setToolTip(tr("Eingabe erzeugt die Bilder, Umschalt+Eingabe beginnt eine neue Zeile"));
    m_description->installEventFilter(this);
    left->addWidget(m_description);

    left->addSpacing(4);
    left->addWidget(sectionTitle(tr("Stil"), this));
    auto* styleBox = new QWidget(this);
    auto* flow = new FlowLayout(styleBox, 6);
    flow->setContentsMargins(0, 0, 0, 0);
    m_styleGroup = new QButtonGroup(this);
    m_styleGroup->setExclusive(true);
    for (const aigen::Style& s : aigen::styles()) {
        QToolButton* b = chip(aigen::styleName(s), QStringLiteral("aiGenerateStyle-") + s.key, styleBox);
        b->setProperty("styleKey", s.key);
        m_styleGroup->addButton(b);
        flow->addWidget(b);
        m_styleChips << b;
    }
    left->addWidget(styleBox);

    left->addSpacing(4);
    auto* form = new QFormLayout;
    m_form = form;
    form->setContentsMargins(0, 0, 0, 0);
    form->setHorizontalSpacing(10);
    form->setVerticalSpacing(8);
    form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_ratio = new QComboBox(this);
    m_ratio->setObjectName(QStringLiteral("aiGenerateRatio"));
    for (const aigen::Ratio& r : std::as_const(m_ratios))
        m_ratio->addItem(r.label, r.key);
    m_ratio->setToolTip(tr("Das Bild entsteht in diesem Seitenverhältnis; vorgewählt ist der gewählte Rahmen, das gewählte Bild "
                           "oder die Seite"));
    form->addRow(tr("Seitenverhältnis:"), m_ratio);
    auto* counts = new QWidget(this);
    auto* countRow = new QHBoxLayout(counts);
    countRow->setContentsMargins(0, 0, 0, 0);
    countRow->setSpacing(6);
    m_countGroup = new QButtonGroup(this);
    m_countGroup->setExclusive(true);
    // Ab einer Variante (ROKA 24.12.2026: Bilder kosten; wer genau weiss, was er will, zahlt nur eines)
    for (int n = 1; n <= 4; ++n) {
        QToolButton* b = chip(QString::number(n), QStringLiteral("aiGenerateCount%1").arg(n), counts);
        b->setToolTip(n == 1 ? tr("1 Variante: die KI malt ein Bild") : tr("%1 Varianten: die KI malt %1 Bilder, abgerechnet wird jedes").arg(n));
        b->setMinimumWidth(40);
        m_countGroup->addButton(b, n);
        countRow->addWidget(b);
        m_countChips << b;
    }
    countRow->addStretch(1);
    form->addRow(tr("Varianten:"), counts);
    m_accountRow = new QWidget(this);
    auto* accountRow = new QHBoxLayout(m_accountRow);
    accountRow->setContentsMargins(0, 0, 0, 0);
    accountRow->setSpacing(6);
    m_account = new QComboBox(m_accountRow);
    m_account->setObjectName(QStringLiteral("aiGenerateAccount"));
    m_imageModel = new QComboBox(m_accountRow);
    m_imageModel->setObjectName(QStringLiteral("aiGenerateModel"));
    m_imageModel->setEditable(true);
    m_imageModel->setToolTip(tr("Bildmodell des Anbieters; eigene Namen lassen sich eintippen"));
    m_quality = new QComboBox(m_accountRow);
    m_quality->setObjectName(QStringLiteral("aiGenerateQuality"));
    m_quality->addItem(tr("Hoch"), QStringLiteral("high"));
    m_quality->addItem(tr("Mittel"), QStringLiteral("medium"));
    m_quality->addItem(tr("Niedrig"), QStringLiteral("low"));
    m_quality->setToolTip(tr("Qualität bei OpenAI: höher ist genauer, dauert länger und kostet mehr"));
    m_quality->setCurrentIndex(std::clamp(settings.value(QStringLiteral("aiGenerate/quality"), 1).toInt(), 0, 2));
    accountRow->addWidget(m_account, 3);
    accountRow->addWidget(m_imageModel, 3);
    accountRow->addWidget(m_quality, 2);
    form->addRow(tr("KI-Zugang:"), m_accountRow);
    left->addLayout(form);

    // Wohin die Beschreibung geht und wer abrechnet
    m_noticeBox = new QFrame(this);
    m_noticeBox->setObjectName(QStringLiteral("aiGenerateNotice"));
    auto* noticeRow = new QHBoxLayout(m_noticeBox);
    noticeRow->setContentsMargins(10, 8, 10, 8);
    noticeRow->setSpacing(8);
    auto* noticeIcon = new QLabel(m_noticeBox);
    noticeIcon->setPixmap(icon(QStringLiteral("ai-assistant")).pixmap(20, 20));
    noticeIcon->setFixedSize(20, 20);
    noticeRow->addWidget(noticeIcon, 0, Qt::AlignTop);
    m_notice = new QLabel(m_noticeBox);
    m_notice->setObjectName(QStringLiteral("aiGenerateNoticeText"));
    m_notice->setWordWrap(true);
    m_notice->setTextFormat(Qt::RichText);
    noticeRow->addWidget(m_notice, 1);
    left->addWidget(m_noticeBox);
    // Ohne Zugang: Hinweis mit «KI einrichten …»
    m_hint = new QFrame(this);
    m_hint->setObjectName(QStringLiteral("aiGenerateAccessHint"));
    auto* hintRows = new QVBoxLayout(m_hint);
    hintRows->setContentsMargins(10, 8, 10, 8);
    auto* hintText = new QLabel(tr("Dafür braucht es einen KI-Zugang mit Bildmodell (OpenAI oder Google Gemini) und API-Schlüssel. "
                                   "Abgerechnet wird beim Anbieter."),
                                m_hint);
    hintText->setWordWrap(true);
    auto* setup = new QPushButton(icon(QStringLiteral("ai-assistant")), tr("KI einrichten …"), m_hint);
    setup->setObjectName(QStringLiteral("aiGenerateSetup"));
    setup->setAutoDefault(false);
    setup->setToolTip(tr("Öffnet Extras › Optionen › Global › KI"));
    hintRows->addWidget(hintText);
    hintRows->addWidget(setup, 0, Qt::AlignLeft);
    left->addWidget(m_hint);
    connect(setup, &QPushButton::clicked, this, &AiGenerateDialog::accountSetupRequested);

    m_generate = new QPushButton(icon(QStringLiteral("bitmap-ai")), tr("Bilder erzeugen"), this);
    m_generate->setObjectName(QStringLiteral("aiGenerateStart"));
    m_generate->setAutoDefault(false);
    m_generate->setMinimumHeight(40);
    {
        QFont strong = m_generate->font();
        strong.setBold(true);
        m_generate->setFont(strong);
    }
    left->addSpacing(2);
    left->addWidget(m_generate);
    // Angebot für den Druck
    m_upscale = new QCheckBox(tr("Danach die Auflösung für den Druck erhöhen"), this);
    m_upscale->setObjectName(QStringLiteral("aiGenerateUpscale"));
    m_upscale->setToolTip(tr("Öffnet nach dem Einsetzen «Auflösung mit KI erhöhen»: mehr Pixel für 300 dpi, auf diesem Rechner und ohne Kosten"));
    m_upscale->setChecked(settings.value(QStringLiteral("aiGenerate/upscale"), true).toBool());
    m_dpiNote = new QLabel(this);
    m_dpiNote->setObjectName(QStringLiteral("aiGenerateDpiNote"));
    m_dpiNote->setWordWrap(true);
    theme::bind(m_dpiNote, [this] { m_dpiNote->setStyleSheet(theme::hintStyle() + QStringLiteral(" font-size: 11px;")); });
    left->addWidget(m_upscale);
    left->addWidget(m_dpiNote);
    m_upscale->setVisible(m_print);
    m_dpiNote->setVisible(m_print);
    left->addStretch(1);

    // --- rechts: Varianten ---------------------------------------------------------------------------------------------
    auto* right = new QVBoxLayout;
    right->setSpacing(6);
    body->addLayout(right, 1);
    right->addWidget(sectionTitle(tr("Varianten"), this));
    m_stack = new QStackedWidget(this);
    m_placeholder = new QLabel(m_stack);
    m_placeholder->setObjectName(QStringLiteral("aiGeneratePlaceholder"));
    m_placeholder->setAlignment(Qt::AlignCenter);
    m_placeholder->setMinimumSize(360, 300);
    m_stack->addWidget(m_placeholder);
    m_list = new QListWidget(m_stack);
    m_list->setObjectName(QStringLiteral("aiGenerateVariants"));
    m_list->setViewMode(QListView::IconMode);
    m_list->setMovement(QListView::Static);
    m_list->setResizeMode(QListView::Adjust);
    m_list->setSelectionMode(QAbstractItemView::SingleSelection);
    m_list->setUniformItemSizes(true);
    m_list->setSpacing(6);
    m_list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_list->setProperty("documentPreview", true); // Bilder der KI behalten ihre Farben
    m_list->viewport()->installEventFilter(this); // Vorschaugrösse folgt der Fläche
    m_stack->addWidget(m_list);
    right->addWidget(m_stack, 1);
    m_status = new QLabel(this);
    m_status->setObjectName(QStringLiteral("aiGenerateStatus"));
    m_status->setWordWrap(true);
    theme::bind(m_status, [this] { m_status->setStyleSheet(theme::hintStyle()); });
    m_status->setText(tr("Tipp: Nennen Sie Motiv, Umgebung, Licht und Stimmung, zum Beispiel «Hund am Strand, Morgenlicht, ruhige Stimmung»."));
    right->addWidget(m_status);

    // --- unten: Knöpfe ---------------------------------------------------------------------------------------------------
    auto* buttons = new QHBoxLayout;
    buttons->setSpacing(8);
    buttons->addStretch(1);
    auto* cancel = new QPushButton(tr("Abbrechen"), this);
    cancel->setObjectName(QStringLiteral("aiGenerateCancel"));
    cancel->setAutoDefault(false);
    buttons->addWidget(cancel);
    const bool targeted = target.kind != aigen::TargetKind::Page;
    m_insert = new QPushButton(targeted ? tr("Als neues Bild einfügen") : tr("Einfügen"), this);
    m_insert->setObjectName(QStringLiteral("aiGenerateInsert"));
    m_insert->setAutoDefault(false);
    m_insert->setToolTip(tr("Die gewählte Variante kommt als neues Bild mitten auf die Seite"));
    buttons->addWidget(m_insert);
    if (targeted) {
        const bool frame = target.kind == aigen::TargetKind::Frame;
        m_place = new QPushButton(frame ? tr("In den Rahmen setzen") : tr("Bild ersetzen"), this);
        m_place->setObjectName(QStringLiteral("aiGeneratePlace"));
        m_place->setAutoDefault(false);
        m_place->setToolTip(frame ? tr("Die gewählte Variante füllt den gewählten Fotorahmen")
                                  : tr("Die gewählte Variante ersetzt das gewählte Bild; Lage und Grösse bleiben"));
        buttons->addWidget(m_place);
        connect(m_place, &QPushButton::clicked, this, [this, frame] { finish(frame ? aigen::Placement::Frame : aigen::Placement::Replace); });
    }
    QPushButton* primary = m_place ? m_place : m_insert;
    {
        QFont strong = primary->font();
        strong.setBold(true);
        primary->setFont(strong);
        primary->setMinimumWidth(150);
    }
    main->addLayout(buttons);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_insert, &QPushButton::clicked, this, [this] { finish(aigen::Placement::Insert); });

    theme::bind(this, [this] {
        setStyleSheet(theme::css(kSheet));
        updatePlaceholder();
    });

    // Vorgaben
    setStyle(settings.value(QStringLiteral("aiGenerate/style"), QStringLiteral("photo")).toString());
    setCount(settings.value(QStringLiteral("aiGenerate/count"), 2).toInt());
    m_ratio->setCurrentIndex(0);

    connect(m_description, &QPlainTextEdit::textChanged, this, &AiGenerateDialog::updateButtons);
    connect(m_ratio, &QComboBox::currentIndexChanged, this, [this] {
        updatePlaceholder();
        updateNotice();
    });
    connect(m_countGroup, &QButtonGroup::idClicked, this, [this] {
        updatePlaceholder();
        updateNotice();
    });
    connect(m_account, &QComboBox::currentIndexChanged, this, [this] {
        fillImageModels();
        updateNotice();
    });
    connect(m_imageModel, &QComboBox::currentTextChanged, this, &AiGenerateDialog::updateNotice);
    connect(m_generate, &QPushButton::clicked, this, &AiGenerateDialog::generate);
    connect(m_list, &QListWidget::currentRowChanged, this, [this](int row) {
        m_current = row;
        updateButtons();
    });
    connect(m_list, &QListWidget::itemDoubleClicked, this, [this] {
        if (QPushButton* p = m_place ? m_place : m_insert; p->isEnabled())
            p->click();
    });
    reloadAccounts();
    updatePlaceholder();
    updateNotice();
    updateButtons();
    resize(1000, 640);
}

AiGenerateDialog::~AiGenerateDialog()
{
    if (m_job)
        m_job->abort();
    saveSettings();
}

// --- Eingaben --------------------------------------------------------------------------------------------------------

QString AiGenerateDialog::description() const
{
    return m_description->toPlainText().trimmed();
}

void AiGenerateDialog::setDescription(const QString& text)
{
    m_description->setPlainText(text);
    QTextCursor end = m_description->textCursor();
    end.movePosition(QTextCursor::End);
    m_description->setTextCursor(end);
}

QString AiGenerateDialog::styleKey() const
{
    QAbstractButton* b = m_styleGroup->checkedButton();
    return b ? b->property("styleKey").toString() : QString();
}

void AiGenerateDialog::setStyle(const QString& key)
{
    for (QToolButton* b : std::as_const(m_styleChips))
        if (b->property("styleKey").toString() == key) {
            b->setChecked(true);
            return;
        }
    if (!m_styleChips.isEmpty() && !m_styleGroup->checkedButton())
        m_styleChips.first()->setChecked(true);
}

QString AiGenerateDialog::ratioKey() const
{
    return m_ratio->currentData().toString();
}

void AiGenerateDialog::setRatio(const QString& key)
{
    if (const int i = m_ratio->findData(key); i >= 0)
        m_ratio->setCurrentIndex(i);
}

double AiGenerateDialog::ratio() const
{
    return m_ratios.value(std::max(0, m_ratio->currentIndex())).value;
}

int AiGenerateDialog::count() const
{
    return std::clamp(m_countGroup->checkedId(), 1, 4);
}

void AiGenerateDialog::setCount(int n)
{
    if (QAbstractButton* b = m_countGroup->button(std::clamp(n, 1, 4)))
        b->setChecked(true);
    updatePlaceholder();
    updateNotice();
}

bool AiGenerateDialog::upscaleAfter() const
{
    return m_print && m_upscale->isChecked();
}

QString AiGenerateDialog::currentPrompt() const
{
    return aigen::prompt(description(), styleKey(), ratio());
}

double AiGenerateDialog::expectedDpi() const
{
    // Pixel nach dem Zuschnitt auf das Seitenverhältnis (Grössen wie bei OpenAI; Gemini liefert ähnlich viele)
    const double r = ratio();
    const QSize pixels = aigen::cropSize(aigen::openAiSize(r), r);
    QSizeF mm;
    if (m_target.kind == aigen::TargetKind::Page) {
        mm = aigen::insertSize(m_page, r, ratioKey() == QLatin1String("page"));
    } else {
        // Rahmen bzw. Bild: deckend (der Rahmen schneidet ab, was übersteht)
        const double s = std::max(m_target.size.width() / pixels.width(), m_target.size.height() / pixels.height());
        mm = QSizeF(pixels.width() * s, pixels.height() * s);
    }
    return aigen::dpiFor(pixels, mm);
}

// --- Anfrage ---------------------------------------------------------------------------------------------------------

AiImageJob::Request AiGenerateDialog::request() const
{
    AiImageJob::Request r;
    if (const ai::Account* a = selectedAccount())
        r.account = *a;
    r.model = m_imageModel->currentText().trimmed();
    r.quality = r.account.kind == QLatin1String("openai") ? m_quality->currentData().toString() : QString();
    r.prompt = currentPrompt();
    r.count = count();
    r.size = aigen::openAiSize(ratio());
    r.aspect = aigen::geminiAspect(ratio());
    r.title = r.count == 1 ? tr("Die KI malt ein Bild") : tr("Die KI malt %1 Varianten").arg(r.count);
    return r;
}

void AiGenerateDialog::generate()
{
    const ai::Account* account = selectedAccount();
    if (busy() || !account || description().isEmpty())
        return;
    saveSettings();
    m_jobRatioKey = ratioKey();
    m_jobRatio = ratio();
    const ai::Kind* kind = ai::kind(account->kind);
    m_jobProvider = kind ? kind->name : account->displayName();
    m_job = new AiImageJob(request(), this);
    AiImageJob* job = m_job;
    connect(job, &AiImageJob::finishedAll, this, [this, job](const QList<QImage>& images) {
        const int before = variantCount();
        addResults(images, m_jobProvider, job->model());
        m_status->setText(variantCount() > before
                              ? tr("Neue Varianten von %1 (%2 s). Klicken Sie die gewünschte an.").arg(job->model()).arg(job->seconds())
                              : tr("Die KI hat kein Bild geliefert."));
        job->deleteLater();
        updateButtons();
    });
    connect(job, &AiImageJob::failed, this, [this, job](const QString& message) {
        m_status->setText(message);
        job->deleteLater();
        updatePlaceholder();
        updateButtons();
    });
    connect(job, &AiImageJob::cancelled, this, [this, job] {
        m_status->setText(tr("Abgebrochen."));
        job->deleteLater();
        updatePlaceholder();
        updateButtons();
    });
    m_status->setText(tr("Die Beschreibung geht an %1 (%2). Die KI malt; das dauert meist eine halbe bis zwei Minuten.")
                          .arg(m_jobProvider, job->model()));
    job->start();
    updatePlaceholder();
    updateButtons();
}

void AiGenerateDialog::addResults(const QList<QImage>& images, const QString& provider, const QString& model)
{
    const QString key = m_jobRatioKey.isEmpty() ? ratioKey() : m_jobRatioKey;
    const double r = m_jobRatioKey.isEmpty() ? ratio() : m_jobRatio;
    const int first = variantCount();
    for (const QImage& image : images)
        if (!image.isNull())
            m_variants << Variant{aigen::cropToRatio(image.convertToFormat(QImage::Format_RGB32), r), key, provider, model};
    m_jobRatioKey.clear();
    for (int i = first; i < variantCount(); ++i) {
        auto* item = new QListWidgetItem(m_list);
        // dasselbe Bild auch für «ausgewählt» (sonst tönt der Stil die Vorschau ein)
        const QPixmap thumb = QPixmap::fromImage(m_variants[i].image.scaled(600, 600, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        QIcon icon(thumb);
        icon.addPixmap(thumb, QIcon::Selected);
        item->setIcon(icon);
        item->setToolTip(tr("Variante %1 · %2 × %3 Pixel").arg(i + 1).arg(m_variants[i].image.width()).arg(m_variants[i].image.height()));
        item->setData(Qt::UserRole, i);
    }
    if (variantCount() > first)
        selectVariant(first);
    updatePlaceholder();
    layoutVariants();
    QTimer::singleShot(0, this, &AiGenerateDialog::layoutVariants); // nach dem Anordnen der Liste
    updateButtons();
}

void AiGenerateDialog::selectVariant(int index)
{
    if (index < 0 || index >= variantCount())
        return;
    m_list->setCurrentRow(index);
    m_current = index;
    updateButtons();
}

QImage AiGenerateDialog::resultImage() const
{
    return m_current >= 0 && m_current < variantCount() ? m_variants[m_current].image : QImage();
}

bool AiGenerateDialog::resultFillsPage() const
{
    return m_placement == aigen::Placement::Insert && m_current >= 0 && m_current < variantCount()
           && m_variants[m_current].ratioKey == QLatin1String("page");
}

QString AiGenerateDialog::resultProvider() const
{
    return m_current >= 0 && m_current < variantCount() ? m_variants[m_current].provider : QString();
}

QString AiGenerateDialog::resultModel() const
{
    return m_current >= 0 && m_current < variantCount() ? m_variants[m_current].model : QString();
}

void AiGenerateDialog::finish(aigen::Placement placement)
{
    if (resultImage().isNull() || busy())
        return;
    m_placement = placement;
    accept();
}

// --- Anzeige ---------------------------------------------------------------------------------------------------------

void AiGenerateDialog::updateButtons()
{
    const bool working = busy();
    const bool access = !m_accounts.isEmpty();
    m_hint->setVisible(!access);
    m_noticeBox->setVisible(access);
    m_form->setRowVisible(m_accountRow, access); // ohne Zugang nur der Hinweis mit «KI einrichten …»
    m_accountRow->setEnabled(access && !working);
    for (QWidget* w : std::initializer_list<QWidget*>{m_description, m_ratio})
        w->setEnabled(!working);
    for (QToolButton* b : std::as_const(m_styleChips))
        b->setEnabled(!working);
    for (QToolButton* b : std::as_const(m_countChips))
        b->setEnabled(!working);
    m_generate->setEnabled(!working && access && !description().isEmpty());
    m_generate->setText(working ? tr("Die KI malt …") : m_variants.isEmpty() ? tr("Bilder erzeugen") : tr("Weitere Varianten erzeugen"));
    m_generate->setToolTip(description().isEmpty() ? tr("Zuerst beschreiben, was das Bild zeigen soll")
                                                   : tr("Schickt die Beschreibung an den gewählten KI-Anbieter"));
    const bool chosen = !working && m_current >= 0;
    m_insert->setEnabled(chosen);
    if (m_place)
        m_place->setEnabled(chosen);
}

void AiGenerateDialog::updateNotice()
{
    const ai::Account* account = selectedAccount();
    if (account) {
        const ai::Kind* kind = ai::kind(account->kind);
        const QString provider = (kind ? kind->name : account->displayName()).toHtmlEscaped();
        const QString model = m_imageModel->currentText().trimmed().toHtmlEscaped();
        const QString name = model.isEmpty() ? tr("Vorgabe") : model;
        m_notice->setText(count() == 1
                              ? tr("Ihre Beschreibung wird an <b>%1</b> geschickt (Modell %2) und dort verarbeitet. Abgerechnet wird "
                                   "beim Anbieter nach Verbrauch, hier für ein Bild.")
                                    .arg(provider, name)
                              : tr("Ihre Beschreibung wird an <b>%1</b> geschickt (Modell %2) und dort verarbeitet. Jede Variante ist ein eigenes "
                                   "Bild; abgerechnet wird beim Anbieter nach Verbrauch, hier für %3 Bilder.")
                                    .arg(provider, name)
                                    .arg(count()));
    }
    m_quality->setVisible(account && account->kind == QLatin1String("openai"));
    // Hinweis zur Auflösung
    if (m_print) {
        const int dpi = int(std::lround(expectedDpi()));
        m_upscale->setEnabled(dpi < 295); // genügt die Auflösung, gibt es nichts hochzurechnen
        m_dpiNote->setText(dpi >= 295 ? tr("In dieser Grösse hat das Bild etwa %1 dpi; das genügt für den Druck.").arg(dpi)
                                      : tr("In dieser Grösse hat das Bild nur etwa %1 dpi; für den Druck braucht es rund 300 dpi. "
                                           "Das Hochrechnen läuft auf diesem Rechner und kostet nichts.")
                                            .arg(dpi));
    }
}

void AiGenerateDialog::updatePlaceholder()
{
    if (!m_variants.isEmpty()) {
        m_stack->setCurrentWidget(m_list);
        return;
    }
    m_stack->setCurrentWidget(m_placeholder);
    // So viele gestrichelte Felder im Seitenverhältnis, wie Varianten kommen
    const qreal dpr = devicePixelRatioF();
    const QSize area = m_placeholder->size().expandedTo(QSize(360, 300));
    QImage img(area * dpr, QImage::Format_ARGB32_Premultiplied);
    img.setDevicePixelRatio(dpr);
    img.fill(Qt::transparent);
    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing);
    const int n = count();
    const int cols = 2, rows = (n + 1) / 2;
    const double gap = 16, textSpace = 40;
    const double cellW = (area.width() - gap * (cols + 1)) / cols;
    const double cellH = (area.height() - textSpace - gap * (rows + 1)) / rows;
    const double r = ratio();
    QSizeF box(cellW, cellW / r);
    if (box.height() > cellH)
        box = QSizeF(cellH * r, cellH);
    const double gridW = cols * box.width() + (cols - 1) * gap;
    const double gridH = rows * box.height() + (rows - 1) * gap;
    const QPointF origin((area.width() - gridW) / 2.0, (area.height() - textSpace - gridH) / 2.0);
    const QColor line = theme::color(theme::Ui::FieldBorder);
    const QColor text = theme::color(theme::Ui::MutedText);
    QFont numberFont = font();
    numberFont.setPointSizeF(numberFont.pointSizeF() * 1.6);
    numberFont.setBold(true);
    for (int i = 0; i < n; ++i) {
        const int row = i / cols, col = i % cols;
        // ungerade Zahl: das letzte Feld mittig
        const double shift = (i == n - 1 && n % 2 == 1) ? (box.width() + gap) / 2.0 : 0.0;
        const QRectF cell(origin.x() + col * (box.width() + gap) + shift, origin.y() + row * (box.height() + gap), box.width(), box.height());
        p.setPen(QPen(line, 1.5, Qt::DashLine));
        p.setBrush(theme::color(theme::Ui::Field));
        p.drawRoundedRect(cell, 6, 6);
        p.setPen(text);
        p.setFont(numberFont);
        p.drawText(cell, Qt::AlignCenter, QString::number(i + 1));
    }
    p.setFont(font());
    p.setPen(text);
    const QString what = busy() ? (n == 1 ? tr("Die KI malt ein Bild …") : tr("Die KI malt %1 Varianten …").arg(n))
                                : tr("Hier erscheinen die Varianten (%1).").arg(aigen::ratioText(r));
    p.drawText(QRectF(0, area.height() - textSpace, area.width(), textSpace - 6), Qt::AlignCenter, what);
    p.end();
    m_placeholder->setPixmap(QPixmap::fromImage(img));
}

void AiGenerateDialog::layoutVariants()
{
    if (m_variants.isEmpty())
        return;
    // Spalten so wählen, dass die Vorschaubilder am grössten werden und bis zu vier ohne Rollen Platz haben (ab fünf
    // wird gerollt)
    const int n = std::min<int>(int(m_variants.size()), 4);
    const QSize area = m_list->viewport()->size() - QSize(16, 16);
    const int spacing = m_list->spacing() * 2 + 10;
    const double r = std::max(0.05, double(m_variants.first().image.width()) / std::max(1, m_variants.first().image.height()));
    QSizeF best(40, 40);
    for (int cols = 1; cols <= n; ++cols) {
        const int rows = (n + cols - 1) / cols;
        const double cellW = double(area.width()) / cols - spacing;
        const double cellH = double(area.height()) / rows - spacing;
        QSizeF box(cellW, cellW / r);
        if (box.height() > cellH)
            box = QSizeF(cellH * r, cellH);
        if (box.width() * box.height() > best.width() * best.height())
            best = box;
    }
    const QSize iconSize(std::max(40, int(best.width())), std::max(40, int(best.height())));
    m_list->setIconSize(iconSize);
    m_list->setGridSize(iconSize + QSize(spacing, spacing));
}

void AiGenerateDialog::resizeEvent(QResizeEvent* event)
{
    QDialog::resizeEvent(event);
    updatePlaceholder();
    layoutVariants();
}

bool AiGenerateDialog::eventFilter(QObject* watched, QEvent* event)
{
    if (m_list && watched == m_list->viewport() && event->type() == QEvent::Resize)
        layoutVariants();
    // Eingabe im Beschreibungsfeld erzeugt (Umschalt+Eingabe: neue Zeile)
    if (watched == m_description && event->type() == QEvent::KeyPress) {
        auto* key = static_cast<QKeyEvent*>(event);
        if ((key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter) && !(key->modifiers() & Qt::ShiftModifier)) {
            if (m_generate->isEnabled())
                generate();
            return true;
        }
    }
    return QDialog::eventFilter(watched, event);
}

// --- Zugänge ---------------------------------------------------------------------------------------------------------

void AiGenerateDialog::reloadAccounts()
{
    QSettings settings;
    const QString current = m_account->currentIndex() >= 0 ? m_account->currentData().toString()
                                                           : settings.value(QStringLiteral("aiOptimize/account"), ai::currentAccount().id).toString();
    QList<ai::Account> list;
    for (const ai::Account& a : ai::accounts())
        if (a.kind != QLatin1String("claude_code") && !aiopt::imageModels(a.kind).isEmpty())
            list << a;
    setAccounts(list);
    if (const int index = m_account->findData(current); index >= 0)
        m_account->setCurrentIndex(index);
}

void AiGenerateDialog::setAccounts(const QList<ai::Account>& accounts)
{
    {
        const QSignalBlocker block(m_account);
        m_accounts = accounts;
        m_account->clear();
        for (const ai::Account& a : accounts)
            m_account->addItem(a.displayName(), a.id);
    }
    fillImageModels();
    updateNotice();
    updateButtons();
}

const ai::Account* AiGenerateDialog::selectedAccount() const
{
    const int index = m_account->currentIndex();
    return index >= 0 && index < m_accounts.size() ? &m_accounts[index] : nullptr;
}

void AiGenerateDialog::fillImageModels()
{
    // dieselben Bildmodelle und dieselbe Wahl wie bei den anderen KI-Bildfunktionen
    const ai::Account* account = selectedAccount();
    const QString kind = account ? account->kind : QString();
    const QStringList models = aiopt::imageModels(kind);
    const QSignalBlocker block(m_imageModel);
    m_imageModel->clear();
    m_imageModel->addItems(models);
    const QString saved = QSettings().value(QStringLiteral("aiOptimize/imageModel/") + kind).toString();
    m_imageModel->setCurrentText(saved.isEmpty() && !models.isEmpty() ? models.first() : saved);
}

void AiGenerateDialog::saveSettings() const
{
    QSettings settings;
    settings.setValue(QStringLiteral("aiGenerate/style"), styleKey());
    settings.setValue(QStringLiteral("aiGenerate/count"), count());
    settings.setValue(QStringLiteral("aiGenerate/quality"), m_quality->currentIndex());
    if (m_print)
        settings.setValue(QStringLiteral("aiGenerate/upscale"), m_upscale->isChecked());
    if (const ai::Account* a = selectedAccount()) {
        settings.setValue(QStringLiteral("aiOptimize/account"), a->id);
        if (!m_imageModel->currentText().trimmed().isEmpty())
            settings.setValue(QStringLiteral("aiOptimize/imageModel/") + a->kind, m_imageModel->currentText().trimmed());
    }
}

} // namespace vek
