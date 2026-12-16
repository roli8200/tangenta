#include "ImpositionDialog.h"
#include "Theme.h"

#include "Busy.h"
#include "Canvas.h"
#include "Document.h"
#include "Editor.h"
#include "ExpressionSpinBox.h"
#include "Output.h"
#include "PdfExport.h"
#include "PdfSettingsDialog.h"

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QEvent>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLocale>
#include <QMessageBox>
#include <QPainter>
#include <QPrintDialog>
#include <QPrinter>
#include <QPushButton>
#include <QSettings>
#include <QShortcut>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QStyle>
#include <QVBoxLayout>

namespace vek {

namespace {

struct Paper {
    const char* name;
    double w, h;
};
// Gängige Bogenformate (Hochformat-Masse); SRA = mit Platz für Anschnitt und Marken
const Paper kPapers[] = {{"A4", 210, 297},    {"A3", 297, 420},      {"SRA3", 320, 450},  {"A5", 148, 210},
                         {"SRA4", 225, 320},  {"A2", 420, 594},      {"Letter", 215.9, 279.4}, {"Tabloid", 279.4, 431.8}};

// Zielformate zum Verkleinern und Vergrössern (A4 -> A5 usw.), ohne Taschenrechner
const Paper kTargets[] = {{"A6", 105, 148}, {"A5", 148, 210}, {"A4", 210, 297}, {"A3", 297, 420}, {"A2", 420, 594}};

// Massstab, mit dem die Seite das Zielformat (gleich ausgerichtet wie die Seite) ausfüllt
double targetScale(const QSizeF& page, const Paper& target)
{
    if (page.isEmpty())
        return 1.0;
    const double shortSide = std::min(target.w, target.h), longSide = std::max(target.w, target.h);
    const QSizeF t = page.width() > page.height() ? QSizeF(longSide, shortSide) : QSizeF(shortSide, longSide);
    return std::min(t.width() / page.width(), t.height() / page.height());
}

const Paper* findTarget(const QString& name)
{
    for (const Paper& t : kTargets)
        if (name == QLatin1String(t.name))
            return &t;
    return nullptr;
}

} // namespace

// --- Vorschau ---------------------------------------------------------------------------------

ImpositionPreview::ImpositionPreview(Canvas& canvas, QWidget* parent) : QWidget(parent), m_canvas(canvas)
{
    setMinimumSize(120, 120);
}

void ImpositionPreview::setResult(const impose::Result& result, const QList<int>& pages)
{
    m_result = result;
    m_pages = pages;
    m_sheet = std::clamp(m_sheet, 0, std::max(0, int(result.sheets.size()) - 1));
    update();
}

void ImpositionPreview::setSheet(int sheet, bool back)
{
    m_sheet = sheet;
    m_back = back;
    update();
}

const QImage& ImpositionPreview::thumbnail(int documentPage)
{
    auto it = m_thumbs.find(documentPage);
    if (it == m_thumbs.end()) {
        // Miniatur mit 3 mm Rand für den Anschnitt
        const QSizeF size = m_canvas.editor().document().page(documentPage).size();
        const double pxPerMm = std::min(3.0, 600.0 / std::max(size.width(), size.height()));
        const double margin = 3.0;
        QImage img(QSize(int(std::ceil((size.width() + 2 * margin) * pxPerMm)), int(std::ceil((size.height() + 2 * margin) * pxPerMm))),
                   QImage::Format_ARGB32_Premultiplied);
        img.fill(Qt::transparent);
        QPainter p(&img);
        p.translate(margin * pxPerMm, margin * pxPerMm);
        m_canvas.renderPage(p, documentPage, pxPerMm, QPointF(0, 0), true);
        p.end();
        img.setText(QStringLiteral("pxPerMm"), QString::number(pxPerMm));
        it = m_thumbs.insert(documentPage, img);
    }
    return *it;
}

void ImpositionPreview::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.fillRect(rect(), palette().window());
    if (!m_result.ok() || m_sheet >= m_result.sheets.size()) {
        p.setPen(palette().text().color());
        p.drawText(rect().adjusted(20, 20, -20, -20), Qt::AlignCenter | Qt::TextWordWrap, m_result.error);
        return;
    }
    const impose::Sheet& sheet = m_result.sheets[m_sheet];
    const impose::Side& side = m_back && sheet.hasBack ? sheet.back : sheet.front;
    const QSizeF paper = m_result.sheet;
    const double scale = std::min((width() - 24) / paper.width(), (height() - 24) / paper.height());
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.translate((width() - paper.width() * scale) / 2, (height() - paper.height() * scale) / 2);
    p.fillRect(QRectF(QPointF(4, 4), paper * scale), QColor(0, 0, 0, 60));
    p.fillRect(QRectF(QPointF(0, 0), paper * scale), Qt::white);
    for (const impose::Placement& pl : side.pages) {
        const QRectF trim(pl.trim.topLeft() * scale, pl.trim.size() * scale);
        if (pl.page < 0 || pl.page >= m_pages.size()) {
            p.fillRect(trim, QBrush(QColor(200, 200, 200), Qt::BDiagPattern));
            p.setPen(QColor(120, 120, 120));
            p.drawText(trim, Qt::AlignCenter, tr("leer"));
            continue;
        }
        const int docPage = m_pages[pl.page];
        const QImage& img = thumbnail(docPage);
        const double pxPerMm = img.text(QStringLiteral("pxPerMm")).toDouble();
        p.save();
        const QRectF clip = QRectF(pl.trim.marginsAdded(pl.bleed).topLeft() * scale, pl.trim.marginsAdded(pl.bleed).size() * scale);
        const double k = scale / pxPerMm * m_result.scale;
        const QRectF target(-img.width() * k / 2, -img.height() * k / 2, img.width() * k, img.height() * k);
        p.restore();
        auto draw = [&] {
            p.save();
            p.translate((pl.trim.center() + QPointF(pl.shift, 0)) * scale);
            p.rotate(pl.rotation);
            p.drawImage(target, img);
            p.restore();
        };
        p.save();
        p.setClipRect(clip);
        if (m_result.mirrorBleed && !pl.bleed.isNull())
            output::paintMirroredBleed(p, trim, pl.bleed * scale, draw);
        draw();
        p.restore();
        // Seitennummer (Kopf oben bzw. unten); druckfertig: eine Seite je Blatt, die Nummer steht im Blätterer
        if (m_result.printReady)
            continue;
        p.save();
        QFont f = font();
        f.setPixelSize(std::max(10, int(trim.height() * 0.12)));
        f.setBold(true);
        p.setFont(f);
        const QString label = QString::number(pl.page + 1) + (pl.rotation == 180 ? QStringLiteral(" ↓") : QString());
        const QRectF badge = QFontMetricsF(f).boundingRect(label).adjusted(-6, -2, 6, 2);
        const QRectF at(trim.center() - badge.center(), badge.size());
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(255, 160, 0, 210));
        p.drawRoundedRect(at, 4, 4);
        p.setPen(Qt::black);
        p.drawText(at, Qt::AlignCenter, label);
        p.restore();
    }
    // Endformat dünn, Marken
    p.setPen(QPen(QColor(0, 120, 215, 120), 1, Qt::DotLine));
    p.setBrush(Qt::NoBrush);
    for (const impose::Placement& pl : side.pages)
        p.drawRect(QRectF(pl.trim.topLeft() * scale, pl.trim.size() * scale));
    p.setPen(QPen(Qt::black, 1));
    for (const QLineF& l : side.cropMarks)
        p.drawLine(QLineF(l.p1() * scale, l.p2() * scale));
    p.setPen(QPen(Qt::black, 1, Qt::DashLine));
    for (const QLineF& l : side.foldMarks)
        p.drawLine(QLineF(l.p1() * scale, l.p2() * scale));
}

// --- Dialog -----------------------------------------------------------------------------------

ImpositionDialog::ImpositionDialog(Canvas& canvas, const QString& title, QWidget* parent) : QDialog(parent), m_canvas(canvas), m_title(title)
{
    setWindowTitle(tr("Ausschiessen"));
    auto* main = new QHBoxLayout(this);
    auto* left = new QVBoxLayout;
    main->addLayout(left);
    auto* form = new QFormLayout;
    left->addLayout(form);

    m_layout = new QComboBox(this);
    for (impose::Layout l : {impose::Layout::PrintReady, impose::Layout::Booklet, impose::Layout::Signature8, impose::Layout::NUp,
                             impose::Layout::StepRepeat, impose::Layout::Single})
        m_layout->addItem(impose::layoutName(l), int(l));
    m_layout->setItemData(m_layout->findData(int(impose::Layout::PrintReady)),
                          tr("Jede Seite als eigenes PDF-Blatt im Endformat plus Anschnitt rundum, so wie Druckereien die Daten "
                             "verlangen (z.B. A3 + 2 mm = 301 x 424 mm). Endformat und Anschnitt stehen im PDF."),
                          Qt::ToolTipRole);
    form->addRow(tr("Anordnung:"), m_layout);

    m_paper = new QComboBox(this);
    for (const Paper& paper : kPapers)
        m_paper->addItem(QStringLiteral("%1 (%2 x %3 mm)").arg(QLatin1String(paper.name), QLocale().toString(paper.w), QLocale().toString(paper.h)),
                         QSizeF(paper.w, paper.h));
    m_paper->addItem(tr("Benutzerdefiniert"), QSizeF());
    form->addRow(tr("Papier:"), m_paper);
    auto* custom = new QHBoxLayout;
    m_paperW = new ExpressionSpinBox(this);
    m_paperH = new ExpressionSpinBox(this);
    for (QDoubleSpinBox* s : {m_paperW, m_paperH}) {
        s->setRange(20, 2000);
        s->setDecimals(1);
        s->setSuffix(tr(" mm"));
        custom->addWidget(s);
    }
    form->addRow(QString(), custom);

    const int pageCount = canvas.editor().document().pageCount();
    auto* range = new QHBoxLayout;
    m_from = new QSpinBox(this);
    m_to = new QSpinBox(this);
    for (QSpinBox* s : {m_from, m_to})
        s->setRange(1, pageCount);
    m_from->setValue(1);
    m_to->setValue(pageCount);
    range->addWidget(m_from);
    range->addWidget(new QLabel(tr("bis"), this));
    range->addWidget(m_to);
    form->addRow(tr("Seiten:"), range);

    // Verkleinern: z.B. A4-Seiten als Heft auf A4 quer (ROKA 28.11.)
    auto* scale = new QHBoxLayout;
    m_scaleMode = new QComboBox(this);
    m_scaleMode->addItem(tr("Originalgrösse (100 %)"), QStringLiteral("orig"));
    m_scaleMode->addItem(tr("Auf das Papier einpassen"), QStringLiteral("fit"));
    for (const Paper& t : kTargets)
        m_scaleMode->addItem(QLatin1String(t.name), QLatin1String(t.name)); // Text mit Prozent in update()
    m_scaleMode->addItem(tr("Benutzerdefiniert"), QStringLiteral("custom"));
    m_scaleMode->setToolTip(tr("Seiten verkleinert oder vergrössert ausschiessen, z.B. A4-Seiten auf A5"));
    m_scalePercent = new QSpinBox(this);
    m_scalePercent->setRange(5, 400);
    m_scalePercent->setSuffix(tr(" %"));
    m_scalePercent->setValue(100);
    scale->addWidget(m_scaleMode, 1);
    scale->addWidget(m_scalePercent);
    form->addRow(tr("Grösse:"), scale);

    m_flip = new QComboBox(this);
    m_flip->addItem(tr("an der kurzen Kante"), int(impose::Flip::ShortEdge));
    m_flip->addItem(tr("an der langen Kante"), int(impose::Flip::LongEdge));
    m_flip->setToolTip(tr("So wendet der Drucker das Blatt beim beidseitigen Druck. Beim Heft auf A4 quer: kurze Kante."));
    form->addRow(tr("Beidseitig wenden:"), m_flip);

    m_binding = new QComboBox(this);
    m_binding->addItem(tr("ineinander (Rückenheftung)"), true);
    m_binding->addItem(tr("hintereinander (Klebebindung)"), false);
    form->addRow(tr("Falzbogen:"), m_binding);

    auto* grid = new QHBoxLayout;
    m_columns = new QSpinBox(this);
    m_rows = new QSpinBox(this);
    for (QSpinBox* s : {m_columns, m_rows}) {
        s->setRange(0, 20);
        s->setSpecialValueText(tr("auto"));
        grid->addWidget(s);
    }
    form->addRow(tr("Spalten / Zeilen:"), grid);

    auto mm = [this](double max) {
        auto* s = new ExpressionSpinBox(this);
        s->setRange(0, max);
        s->setDecimals(1);
        s->setSingleStep(0.5);
        s->setSuffix(tr(" mm"));
        return s;
    };
    m_gap = mm(50);
    m_gap->setToolTip(tr("Abstand zwischen den Nutzen; beim Falzbogen der Kopfbeschnitt"));
    form->addRow(tr("Abstand:"), m_gap);
    m_bleed = mm(20);
    m_bleed->setToolTip(tr("So viel mm wird um jede Seite mitgedruckt und nach dem Druck weggeschnitten (Druckereien verlangen "
                           "meist 2 oder 3 mm)"));
    form->addRow(tr("Anschnitt:"), m_bleed);
    m_mirror = new QCheckBox(tr("Fehlenden Anschnitt ergänzen (Seitenrand spiegeln)"), this);
    m_mirror->setObjectName(QStringLiteral("mirrorBleed"));
    m_mirror->setToolTip(tr("Wo nichts über den Seitenrand hinausreicht, wird der äusserste Rand der Seite in den Anschnitt "
                            "gespiegelt. So bleibt nach dem Schneiden kein weisser Blitzer, auch wenn Bilder und Flächen genau an "
                            "der Seitenkante enden."));
    form->addRow(QString(), m_mirror);
    m_creep = mm(5);
    m_creep->setToolTip(tr("Bundzuwachs: Die Seiten des innersten Bogens rücken so viel zum Bund, damit sie nach dem Falzen "
                           "nicht über die äusseren hinausstehen"));
    form->addRow(tr("Bundzuwachs:"), m_creep);

    m_cropMarks = new QCheckBox(tr("Schnittmarken"), this);
    m_foldMarks = new QCheckBox(tr("Falzmarken"), this);
    m_info = new QCheckBox(tr("Dateiinformation"), this);
    auto* marks = new QVBoxLayout;
    for (QCheckBox* c : {m_cropMarks, m_foldMarks, m_info})
        marks->addWidget(c);
    form->addRow(tr("Marken:"), marks);

    m_summary = new QLabel(this);
    m_summary->setWordWrap(true);
    m_summary->setMinimumWidth(320);
    left->addWidget(m_summary);
    // Angebot, wenn die Seiten nicht (oder nur randlos) passen
    m_shrink = new QPushButton(this);
    m_shrink->setVisible(false);
    left->addWidget(m_shrink, 0, Qt::AlignLeft);
    connect(m_shrink, &QPushButton::clicked, this, [this] {
        // bis 100 %: «einpassen»; vergrösserte Seiten (z.B. A3 auf A2) auf den passenden Prozentwert
        if (m_result.fitScale <= 1.0) {
            m_scaleMode->setCurrentIndex(m_scaleMode->findData(QStringLiteral("fit")));
        } else {
            const int percent = int(std::lround(m_result.fitScale * 100));
            m_scaleMode->setCurrentIndex(m_scaleMode->findData(QStringLiteral("custom")));
            m_scalePercent->setValue(percent);
        }
    });
    left->addStretch(1);

    auto* buttons = new QDialogButtonBox(this);
    m_printButton = buttons->addButton(tr("Drucken …"), QDialogButtonBox::AcceptRole);
    m_pdfButton = buttons->addButton(tr("Als PDF speichern …"), QDialogButtonBox::ActionRole);
    buttons->addButton(tr("Schliessen"), QDialogButtonBox::RejectRole);
    m_saved = new QLabel(this);
    m_saved->setObjectName(QStringLiteral("savedNote"));
    m_saved->setWordWrap(true);
    m_saved->setTextInteractionFlags(Qt::TextSelectableByMouse);
    m_saved->hide();
    left->addWidget(m_saved);
    left->addWidget(buttons);
    connect(m_printButton, &QPushButton::clicked, this, &ImpositionDialog::print);
    connect(m_pdfButton, &QPushButton::clicked, this, &ImpositionDialog::savePdf);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    // Vorschau, gleich darunter der Blätterer durch alle Bogenseiten (beide zusammen mittig, layoutPreview)
    m_previewArea = new QWidget(this);
    m_previewArea->setMinimumSize(360, 420);
    m_previewArea->installEventFilter(this);
    main->addWidget(m_previewArea, 1);
    m_preview = new ImpositionPreview(canvas, m_previewArea);
    m_pager = new QWidget(m_previewArea);
    auto* nav = new QHBoxLayout(m_pager);
    nav->setContentsMargins(0, 0, 0, 0);
    QFont bold = font();
    bold.setBold(true);
    bold.setPointSizeF(bold.pointSizeF() * 1.15);
    m_prev = new QPushButton(style()->standardIcon(QStyle::SP_ArrowLeft), tr("Zurück"), m_pager);
    m_next = new QPushButton(style()->standardIcon(QStyle::SP_ArrowRight), tr("Weiter"), m_pager);
    m_next->setLayoutDirection(Qt::RightToLeft); // Pfeil rechts vom Text
    m_prev->setToolTip(tr("Vorherige Bogenseite (Bild auf)"));
    m_next->setToolTip(tr("Nächste Bogenseite (Bild ab)"));
    for (QPushButton* b : {m_prev, m_next}) {
        b->setFont(bold);
        b->setIconSize(QSize(20, 20));
        b->setMinimumSize(130, 36);
    }
    m_sheetLabel = new QLabel(m_pager);
    m_sheetLabel->setFont(bold);
    m_sheetLabel->setAlignment(Qt::AlignCenter);
    m_sheetLabel->setMinimumWidth(260);
    nav->addStretch(1);
    nav->addWidget(m_prev);
    nav->addWidget(m_sheetLabel);
    nav->addWidget(m_next);
    nav->addStretch(1);
    connect(m_prev, &QPushButton::clicked, this, [this] {
        m_sideIndex = std::max(0, m_sideIndex - 1);
        update();
    });
    connect(m_next, &QPushButton::clicked, this, [this] {
        m_sideIndex = std::min(m_sideCount - 1, m_sideIndex + 1);
        update();
    });
    connect(new QShortcut(QKeySequence(Qt::Key_PageUp), this), &QShortcut::activated, m_prev, &QPushButton::click);
    connect(new QShortcut(QKeySequence(Qt::Key_PageDown), this), &QShortcut::activated, m_next, &QPushButton::click);

    loadSettings();
    // Wechsel auf «Für den Druck vorbereiten»: übliche Werte der Druckereien (vor update() verbunden)
    connect(m_layout, &QComboBox::currentIndexChanged, this, [this] {
        if (m_loading || impose::Layout(m_layout->currentData().toInt()) != impose::Layout::PrintReady)
            return;
        const QSignalBlocker b1(m_bleed), b2(m_cropMarks), b3(m_info), b4(m_mirror);
        if (m_bleed->value() <= 0)
            m_bleed->setValue(2.0);
        m_cropMarks->setChecked(false);
        m_info->setChecked(false);
        m_mirror->setChecked(true);
    });
    for (QComboBox* c : {m_layout, m_paper, m_flip, m_binding, m_scaleMode})
        connect(c, &QComboBox::currentIndexChanged, this, [this] { update(); });
    for (QSpinBox* s : {m_from, m_to, m_columns, m_rows, m_scalePercent})
        connect(s, &QSpinBox::valueChanged, this, [this] { update(); });
    for (QDoubleSpinBox* s : {m_paperW, m_paperH, m_gap, m_bleed, m_creep})
        connect(s, &QDoubleSpinBox::valueChanged, this, [this] { update(); });
    for (QCheckBox* c : {m_cropMarks, m_foldMarks, m_info, m_mirror})
        connect(c, &QCheckBox::toggled, this, [this] { update(); });
    update();
    resize(1000, 640);
}

impose::Settings ImpositionDialog::settings() const
{
    impose::Settings s;
    s.layout = impose::Layout(m_layout->currentData().toInt());
    const QSizeF paper = m_paper->currentData().toSizeF();
    s.paper = paper.isEmpty() ? QSizeF(m_paperW->value(), m_paperH->value()) : paper;
    s.flip = impose::Flip(m_flip->currentData().toInt());
    s.nested = m_binding->currentData().toBool();
    s.columns = m_columns->value();
    s.rows = m_rows->value();
    s.gap = m_gap->value();
    s.bleed = m_bleed->value();
    s.creep = m_creep->value();
    const QString mode = m_scaleMode->currentData().toString();
    s.fit = mode == QLatin1String("fit");
    if (mode == QLatin1String("custom"))
        s.scale = m_scalePercent->value() / 100.0;
    else if (const Paper* target = findTarget(mode))
        s.scale = targetScale(m_canvas.editor().document().page(std::min(m_from->value(), m_to->value()) - 1).size(), *target);
    s.cropMarks = m_cropMarks->isChecked();
    s.foldMarks = m_foldMarks->isChecked();
    s.info = m_info->isChecked();
    s.mirrorBleed = m_mirror->isChecked();
    return s;
}

void ImpositionDialog::update()
{
    if (m_loading)
        return;
    const impose::Settings s = settings();
    const bool printReady = s.layout == impose::Layout::PrintReady;
    const bool custom = m_paper->currentData().toSizeF().isEmpty();
    m_paper->setEnabled(!printReady); // das Blatt ergibt sich aus Endformat und Anschnitt
    m_paperW->setEnabled(custom && !printReady);
    m_paperH->setEnabled(custom && !printReady);
    m_gap->setEnabled(!printReady && s.layout != impose::Layout::Single && s.layout != impose::Layout::Booklet);
    m_foldMarks->setVisible(!printReady && s.layout != impose::Layout::Single); // dort gibt es keine Falze (Video 58)
    m_mirror->setEnabled(s.bleed > 0);
    const bool duplexLayout = s.layout == impose::Layout::Booklet || s.layout == impose::Layout::Signature8;
    m_flip->setEnabled(duplexLayout);
    m_creep->setEnabled(duplexLayout);
    m_binding->setEnabled(s.layout == impose::Layout::Signature8);
    m_columns->setEnabled(s.layout == impose::Layout::NUp || s.layout == impose::Layout::StepRepeat);
    m_rows->setEnabled(m_columns->isEnabled());
    const QString mode = m_scaleMode->currentData().toString();
    m_scalePercent->setEnabled(mode == QLatin1String("custom"));
    m_pages.clear();
    for (int i = std::min(m_from->value(), m_to->value()); i <= std::max(m_from->value(), m_to->value()); ++i)
        m_pages << i - 1;
    const QSizeF page = m_canvas.editor().document().page(m_pages.value(0)).size();
    // Zielformate mit dem Massstab für diese Seiten beschriften
    for (const Paper& t : kTargets)
        m_scaleMode->setItemText(m_scaleMode->findData(QLatin1String(t.name)),
                                 tr("Auf %1 (%2 x %3 mm): %4 %")
                                     .arg(QLatin1String(t.name), QLocale().toString(t.w), QLocale().toString(t.h))
                                     .arg(std::lround(targetScale(page, t) * 100)));
    m_result = impose::arrange(s, int(m_pages.size()), page);
    if (mode != QLatin1String("custom")) {
        const QSignalBlocker block(m_scalePercent);
        m_scalePercent->setValue(int(std::lround(m_result.scale * 100)));
    }
    // Verkleinern anbieten, wenn die Seiten nicht oder nur randlos passen
    const int fitPercent = int(std::lround(m_result.fitScale * 100));
    const bool tooBig = !m_result.ok() && m_result.fitScale > 0 && m_result.fitScale < m_result.scale;
    const bool tight = m_result.ok() && !m_result.warning.isEmpty() && m_result.fitScale > 0 && m_result.fitScale < m_result.scale;
    m_shrink->setVisible(mode != QLatin1String("fit") && (tooBig || tight));
    m_shrink->setText(tooBig ? tr("Seiten auf %1 % verkleinern, damit sie passen").arg(fitPercent)
                             : tr("Seiten auf %1 % verkleinern, damit Rand und Marken Platz haben").arg(fitPercent));
    QString text = impose::describe(m_result);
    if (m_result.ok() && s.layout == impose::Layout::Booklet)
        text += tr(".<br>Nach dem Drucken die Bogen in dieser Reihenfolge ineinanderlegen, in der Mitte falzen und heften.");
    if (m_result.ok() && s.layout == impose::Layout::Signature8)
        text += s.nested ? tr(".<br>Jeden Bogen zuerst quer (Köpfe aufeinander), dann längs falzen; Falzbogen ineinanderstecken, "
                              "heften und an Kopf und Vorderkante beschneiden.")
                         : tr(".<br>Jeden Bogen zuerst quer, dann längs falzen; Falzbogen der Reihe nach stapeln, binden und beschneiden.");
    if (m_result.ok() && printReady)
        text += tr(".<br>Jede Seite wird ein eigenes PDF-Blatt; die Druckerei schneidet auf das Endformat.");
    if (m_result.ok() && s.mirrorBleed && s.bleed > 0)
        text += tr("<br>Wo nichts über den Seitenrand reicht, wird der Rand in den Anschnitt gespiegelt.");
    if (!m_result.warning.isEmpty())
        text += QStringLiteral("<br><span style='color:%1'>%2</span>")
                    .arg(theme::pick(QColor(0xb3, 0x5c, 0x00), theme::color(theme::Ui::Warning)).name(), m_result.warning);
    if (!m_result.ok())
        text = QStringLiteral("<span style='color:%1'>%2</span>")
                   .arg(theme::pick(QColor(0xb0, 0x00, 0x20), theme::color(theme::Ui::Error)).name(), m_result.error);
    m_summary->setText(text);
    // Bogenseiten der Reihe nach, wie sie aus dem Drucker kommen
    QList<std::pair<int, bool>> sides;
    for (int i = 0; i < m_result.sheets.size(); ++i) {
        sides.append({i, false});
        if (m_result.sheets[i].hasBack)
            sides.append({i, true});
    }
    m_sideCount = int(sides.size());
    m_sideIndex = std::clamp(m_sideIndex, 0, std::max(0, m_sideCount - 1));
    const auto [sheet, back] = sides.value(m_sideIndex, {0, false});
    QString where;
    if (m_result.ok())
        where = m_result.duplex ? tr("Bogen %1 von %2, %3").arg(sheet + 1).arg(m_result.sheets.size()).arg(back ? tr("Rückseite") : tr("Vorderseite"))
                                : tr("Bogen %1 von %2").arg(sheet + 1).arg(m_result.sheets.size());
    m_sheetLabel->setText(where);
    m_prev->setEnabled(m_sideIndex > 0);
    m_next->setEnabled(m_sideIndex + 1 < m_sideCount);
    m_printButton->setEnabled(m_result.ok());
    m_pdfButton->setEnabled(m_result.ok());
    m_preview->setResult(m_result, m_pages);
    m_preview->setSheet(sheet, back);
    layoutPreview();
    storeSettings();
}

bool ImpositionDialog::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_previewArea && event->type() == QEvent::Resize)
        layoutPreview();
    return QDialog::eventFilter(watched, event);
}

// Vorschau so hoch wie der Bogen braucht, der Blätterer direkt darunter, beide zusammen senkrecht mittig
void ImpositionDialog::layoutPreview()
{
    if (!m_previewArea || !m_preview || !m_pager)
        return;
    const int w = m_previewArea->width(), h = m_previewArea->height();
    const int pagerHeight = m_pager->sizeHint().height();
    const int gap = 6;
    const int available = std::max(120, h - pagerHeight - gap);
    const QSizeF paper = m_result.ok() ? m_result.sheet : QSizeF(1, 1);
    const double scale = std::min((w - 24) / paper.width(), (available - 24) / paper.height());
    const int previewHeight = std::clamp(int(std::ceil(paper.height() * scale)) + 24 + 6, 120, available);
    const int top = std::max(0, (h - previewHeight - gap - pagerHeight) / 2);
    m_preview->setGeometry(0, top, w, previewHeight);
    m_pager->setGeometry(0, top + previewHeight + gap, w, pagerHeight);
}

void ImpositionDialog::print()
{
    QPrinter printer(QPrinter::HighResolution);
    printer.setDocName(m_title);
    output::setupImposedPrinter(printer, settings(), m_result);
    QPrintDialog dialog(&printer, this);
    dialog.setWindowTitle(tr("Ausgeschossen drucken"));
    if (dialog.exec() != QDialog::Accepted)
        return;
    // Der Druckerdialog darf Papier und Duplex nicht verstellen: Bogen wie berechnet
    output::setupImposedPrinter(printer, settings(), m_result);
    QString error;
    bool ok = false;
    {
        busy::Scope busy(tr("Wird gedruckt …"));
        ok = output::printImposed(m_canvas, printer, m_result, m_pages, m_info->isChecked() ? m_title : QString(), &error);
    }
    if (!ok)
        QMessageBox::warning(this, tr("Drucken"), error);
    else
        accept();
}

void ImpositionDialog::savePdf()
{
    QSettings store;
    const QString dir = store.value(QStringLiteral("files/exportDir"), QDir::homePath()).toString();
    const bool printReady = m_result.printReady;
    // Wie «Als PDF freigeben» mit PDF-Voreinstellung und «Einstellungen …» (Schriften als Kurven, Farben, PDF/X …);
    // Anschnitt und Marken bestimmt das Ausschiessen (ROKA 14.12.2026)
    PdfSaveDialog dialog(m_canvas, QDir(dir).filePath(m_title + (printReady ? tr(" – druckfertig.pdf") : tr(" – ausgeschossen.pdf"))), this);
    dialog.setWindowTitle(printReady ? tr("Druckfertiges PDF speichern") : tr("Ausgeschossen als PDF speichern"));
    dialog.setImposition(settings().bleed);
    if (dialog.exec() != QDialog::Accepted || dialog.selectedFiles().isEmpty())
        return;
    QString path = dialog.selectedFiles().first();
    if (QFileInfo(path).suffix().compare(QLatin1String("pdf"), Qt::CaseInsensitive) != 0)
        path += QStringLiteral(".pdf"); // ohne Endung getippt (wie beim Seriendruck, Video 62)
    PdfSettings::remember(dialog.settings(), dialog.presetName());
    // Lesezeichen je Bogenseite
    QStringList names;
    for (int s = 0; s < m_result.sheets.size(); ++s)
        for (bool back : {false, true}) {
            if (back && !m_result.sheets[s].hasBack)
                continue;
            names << (m_result.duplex ? tr("Bogen %1 von %2, %3").arg(s + 1).arg(m_result.sheets.size()).arg(back ? tr("Rückseite") : tr("Vorderseite"))
                                      : tr("Bogen %1 von %2").arg(s + 1).arg(m_result.sheets.size()));
        }
    QString error;
    QStringList notes;
    bool ok = false;
    {
        busy::Scope busy(tr("PDF wird geschrieben: %1 …").arg(QFileInfo(path).fileName()));
        ok = pdfexport::exportImposedPdf(m_canvas, path, m_result, m_pages, m_info->isChecked() ? m_title : QString(), names, dialog.settings(),
                                         &error, &notes);
    }
    if (!ok) {
        QMessageBox::warning(this, tr("Als PDF speichern"), error);
        return;
    }
    if (!notes.isEmpty())
        QMessageBox::information(this, tr("Als PDF speichern"),
                                 QCoreApplication::translate("vek::MainWindow", "Das PDF ist geschrieben, aber ohne Ghostscript fehlt: %1.")
                                     .arg(notes.join(QStringLiteral(", "))));
    // Rückmeldung mit Ort (Video 52: nach dem Speichern geschah sichtbar nichts)
    store.setValue(QStringLiteral("files/exportDir"), QFileInfo(path).absolutePath());
    m_saved->setText(tr("Gespeichert: %1").arg(QDir::toNativeSeparators(path)));
    m_saved->setToolTip(QDir::toNativeSeparators(path));
    m_saved->show();
}

void ImpositionDialog::loadSettings()
{
    m_loading = true;
    QSettings st;
    st.beginGroup(QStringLiteral("impose"));
    m_layout->setCurrentIndex(std::max(0, m_layout->findData(st.value(QStringLiteral("layout"), int(impose::Layout::Booklet)).toInt())));
    m_paper->setCurrentIndex(std::clamp(st.value(QStringLiteral("paper"), 0).toInt(), 0, m_paper->count() - 1));
    m_paperW->setValue(st.value(QStringLiteral("paperW"), 320).toDouble());
    m_paperH->setValue(st.value(QStringLiteral("paperH"), 450).toDouble());
    m_flip->setCurrentIndex(st.value(QStringLiteral("flip"), 0).toInt());
    m_binding->setCurrentIndex(st.value(QStringLiteral("binding"), 0).toInt());
    m_columns->setValue(st.value(QStringLiteral("columns"), 0).toInt());
    m_rows->setValue(st.value(QStringLiteral("rows"), 0).toInt());
    m_gap->setValue(st.value(QStringLiteral("gap"), 0.0).toDouble());
    m_bleed->setValue(st.value(QStringLiteral("bleed"), 0.0).toDouble());
    m_creep->setValue(st.value(QStringLiteral("creep"), 0.0).toDouble());
    m_scaleMode->setCurrentIndex(std::max(0, m_scaleMode->findData(st.value(QStringLiteral("scaleMode"), QStringLiteral("orig")).toString())));
    m_scalePercent->setValue(st.value(QStringLiteral("scalePercent"), 100).toInt());
    m_cropMarks->setChecked(st.value(QStringLiteral("cropMarks"), true).toBool());
    m_foldMarks->setChecked(st.value(QStringLiteral("foldMarks"), true).toBool());
    m_info->setChecked(st.value(QStringLiteral("info"), true).toBool());
    m_mirror->setChecked(st.value(QStringLiteral("mirrorBleed"), true).toBool());
    m_loading = false;
}

void ImpositionDialog::storeSettings() const
{
    QSettings st;
    st.beginGroup(QStringLiteral("impose"));
    st.setValue(QStringLiteral("layout"), m_layout->currentData().toInt());
    st.setValue(QStringLiteral("paper"), m_paper->currentIndex());
    st.setValue(QStringLiteral("paperW"), m_paperW->value());
    st.setValue(QStringLiteral("paperH"), m_paperH->value());
    st.setValue(QStringLiteral("flip"), m_flip->currentIndex());
    st.setValue(QStringLiteral("binding"), m_binding->currentIndex());
    st.setValue(QStringLiteral("columns"), m_columns->value());
    st.setValue(QStringLiteral("rows"), m_rows->value());
    st.setValue(QStringLiteral("gap"), m_gap->value());
    st.setValue(QStringLiteral("bleed"), m_bleed->value());
    st.setValue(QStringLiteral("creep"), m_creep->value());
    st.setValue(QStringLiteral("scaleMode"), m_scaleMode->currentData().toString());
    st.setValue(QStringLiteral("scalePercent"), m_scalePercent->value());
    st.setValue(QStringLiteral("cropMarks"), m_cropMarks->isChecked());
    st.setValue(QStringLiteral("foldMarks"), m_foldMarks->isChecked());
    st.setValue(QStringLiteral("info"), m_info->isChecked());
    st.setValue(QStringLiteral("mirrorBleed"), m_mirror->isChecked());
}

} // namespace vek
