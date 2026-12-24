// Druckdialog «Drucken» (ROKA 20.12.2026): Reiter Allgemein, Farbe, Layout, Probleme und eine Vorschau rechts.
// Die Auswertung der Einstellungen steht in printdlg (ohne Oberfläche), der Dialog zeigt und druckt.
#include "PrintDialog.h"

#include "Busy.h"
#include "Canvas.h"
#include "DrawObject.h"
#include "Editor.h"
#include "ImpositionDialog.h"
#include "Options.h"

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QFrame>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPageSize>
#include <QPainter>
#include <QPrintDialog>
#include <QPrintPreviewDialog>
#include <QPrinter>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QSettings>
#include <QSpinBox>
#include <QStyle>
#include <QStackedWidget>
#include <QTabBar>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <set>

namespace vek {

namespace printdlg {

namespace {

constexpr const char* kStyleGroup = "print/styles";

QVariantMap styleMap(const Settings& s)
{
    return {{QStringLiteral("paper"), s.paper},       {QStringLiteral("orientation"), s.orientation},
            {QStringLiteral("scale"), s.scale},       {QStringLiteral("percent"), s.percent},
            {QStringLiteral("duplex"), s.duplex},     {QStringLiteral("color"), s.color},
            {QStringLiteral("bitmap"), s.asBitmap},   {QStringLiteral("dpi"), s.dpi},
            {QStringLiteral("collate"), s.collate}};
}

} // namespace

Settings defaults()
{
    return Settings();
}

Settings load()
{
    Options& o = Options::instance();
    Settings s;
    if (!o.flag(QStringLiteral("doc/print/saved"))) {
        // Noch nie eingestellt: Vorgabe aus den Optionen
        if (o.flag(QStringLiteral("global/print/currentOnly")))
            s.range = Range::Current;
        const int style = o.integer(QStringLiteral("global/print/style"));
        if (style > 0) {
            const QStringList names = styleNames();
            if (style - 1 < names.size())
                if (const auto loaded = loadStyle(names.at(style - 1)))
                    return *loaded;
        }
        return s;
    }
    s.range = Range(std::clamp(o.integer(QStringLiteral("doc/print/range")), 0, 3));
    s.pages = o.text(QStringLiteral("doc/print/pages"));
    s.parity = Parity(std::clamp(o.integer(QStringLiteral("doc/print/parity")), 0, 2));
    s.copies = std::clamp(o.integer(QStringLiteral("doc/print/copies")), 1, 999);
    s.collate = o.flag(QStringLiteral("doc/print/collate"));
    s.paper = o.text(QStringLiteral("doc/print/paper"));
    s.orientation = std::clamp(o.integer(QStringLiteral("doc/print/orientation")), 0, 2);
    s.scale = std::clamp(o.integer(QStringLiteral("doc/print/scale")), 0, 2);
    s.percent = std::clamp(o.integer(QStringLiteral("doc/print/percent")), 10, 400);
    s.duplex = std::clamp(o.integer(QStringLiteral("doc/print/duplex")), 0, 2);
    s.color = std::clamp(o.integer(QStringLiteral("doc/print/color")), 0, 2);
    s.asBitmap = o.flag(QStringLiteral("doc/print/bitmap"));
    s.dpi = std::clamp(o.integer(QStringLiteral("doc/print/dpi")), 72, 1200);
    return s;
}

void store(const Settings& s)
{
    Options& o = Options::instance();
    const QVariantMap map{{QStringLiteral("doc/print/saved"), true},
                          {QStringLiteral("doc/print/range"), int(s.range)},
                          {QStringLiteral("doc/print/pages"), s.pages},
                          {QStringLiteral("doc/print/parity"), int(s.parity)},
                          {QStringLiteral("doc/print/copies"), s.copies},
                          {QStringLiteral("doc/print/collate"), s.collate},
                          {QStringLiteral("doc/print/paper"), s.paper},
                          {QStringLiteral("doc/print/orientation"), s.orientation},
                          {QStringLiteral("doc/print/scale"), s.scale},
                          {QStringLiteral("doc/print/percent"), s.percent},
                          {QStringLiteral("doc/print/duplex"), s.duplex},
                          {QStringLiteral("doc/print/color"), s.color},
                          {QStringLiteral("doc/print/bitmap"), s.asBitmap},
                          {QStringLiteral("doc/print/dpi"), s.dpi}};
    // Nur schreiben, was sich ändert (jede Änderung ist ein Rückgängig-Schritt und macht das Dokument «geändert»)
    QVariantMap changed;
    for (auto it = map.begin(); it != map.end(); ++it)
        if (o.value(it.key()) != it.value())
            changed.insert(it.key(), it.value());
    if (!changed.isEmpty())
        o.apply(changed, QObject::tr("Druckeinstellungen"));
}

QList<int> parsePages(const QString& text, int pageCount, bool* ok)
{
    QList<int> out;
    bool good = true;
    static const QRegularExpression partRe(QStringLiteral("^(\\d*)\\s*(-|–)?\\s*(\\d*)$"));
    const QStringList parts = text.split(QRegularExpression(QStringLiteral("[,;]")), Qt::SkipEmptyParts);
    for (const QString& raw : parts) {
        const QString part = raw.trimmed();
        if (part.isEmpty())
            continue;
        const QRegularExpressionMatch m = partRe.match(part);
        if (!m.hasMatch()) {
            good = false;
            continue;
        }
        const bool dash = !m.captured(2).isEmpty();
        const QString a = m.captured(1), b = m.captured(3);
        int from = 0, to = 0;
        if (!dash) {
            if (a.isEmpty()) {
                good = false;
                continue;
            }
            from = to = a.toInt();
        } else {
            if (a.isEmpty() && b.isEmpty()) {
                good = false;
                continue;
            }
            from = a.isEmpty() ? 1 : a.toInt();
            to = b.isEmpty() ? pageCount : b.toInt();
            if (from > to)
                std::swap(from, to);
        }
        if (from < 1 || from > pageCount || to < 1) {
            good = false;
            continue;
        }
        to = std::min(to, pageCount);
        for (int n = from; n <= to; ++n)
            if (!out.contains(n - 1))
                out << n - 1;
    }
    if (out.isEmpty())
        good = false;
    if (ok)
        *ok = good;
    return good ? out : QList<int>();
}

QList<int> pagesFor(const Settings& s, int pageCount, int currentPage)
{
    QList<int> pages;
    switch (s.range) {
    case Range::All:
        for (int i = 0; i < pageCount; ++i)
            pages << i;
        break;
    case Range::Current:
    case Range::Selection:
        if (pageCount > 0)
            pages << std::clamp(currentPage, 0, pageCount - 1);
        return pages;
    case Range::Pages:
        pages = parsePages(s.pages, pageCount);
        break;
    }
    if (s.parity != Parity::Both) {
        const int remainder = s.parity == Parity::Odd ? 1 : 0; // Seitenzahl (ab 1), nicht der Index
        pages.erase(std::remove_if(pages.begin(), pages.end(), [remainder](int index) { return (index + 1) % 2 != remainder; }), pages.end());
    }
    return pages;
}

output::PrintOptions toOptions(const Settings& s, const QList<NodeId>& selection)
{
    output::PrintOptions o;
    o.orientation = s.orientation == 1   ? output::PrintOptions::Orientation::Portrait
                    : s.orientation == 2 ? output::PrintOptions::Orientation::Landscape
                                         : output::PrintOptions::Orientation::Auto;
    o.scale = s.scale == 1   ? output::PrintOptions::Scale::Fit
              : s.scale == 2 ? output::PrintOptions::Scale::Custom
                             : output::PrintOptions::Scale::Actual;
    o.customPercent = s.percent;
    o.color = s.color == 1   ? output::PrintOptions::Color::Gray
              : s.color == 2 ? output::PrintOptions::Color::BlackWhite
                             : output::PrintOptions::Color::Color;
    o.asBitmap = s.asBitmap;
    o.bitmapDpi = s.dpi;
    o.copies = s.copies;
    o.collate = s.collate;
    if (s.range == Range::Selection)
        o.only = selection;
    return o;
}

QList<printcheck::Finding> paperFindings(const output::Imposition& imp, const QList<int>& pageOfSheet, const QSizeF& paperPortrait,
                                         const output::PrintOptions& options)
{
    QList<int> mismatch, clipped, shrunk;
    double smallest = 1.0;
    for (int s = 0; s < imp.sheets.size(); ++s) {
        const QSizeF sheet = imp.sizeOf(s);
        const output::SheetPlan plan = output::planSheet(sheet, output::paperForSheet(sheet, paperPortrait, options), options);
        const int page = pageOfSheet.value(s, s);
        if (plan.orientationMismatch)
            mismatch << page;
        if (plan.clipped)
            clipped << page;
        else if (plan.shrunk) {
            shrunk << page;
            smallest = std::min(smallest, plan.scale);
        }
    }
    auto pagesText = [](const QList<int>& pages) {
        QStringList parts;
        for (int i = 0; i < pages.size() && i < 8; ++i)
            parts << QString::number(pages.at(i) + 1);
        return parts.join(QStringLiteral(", ")) + (pages.size() > 8 ? QStringLiteral(" …") : QString());
    };
    QList<printcheck::Finding> list;
    auto add = [&](printcheck::Severity severity, const QString& title, const QString& detail, int page) {
        printcheck::Finding f;
        f.kind = printcheck::Kind::General;
        f.severity = severity;
        f.title = title;
        f.detail = detail;
        f.page = page;
        list << f;
    };
    if (!mismatch.isEmpty())
        add(printcheck::Severity::Warning,
            mismatch.size() == 1 ? QObject::tr("Seite %1 und Papier sind verschieden ausgerichtet").arg(mismatch.first() + 1)
                                 : QObject::tr("%1 Seiten und das Papier sind verschieden ausgerichtet").arg(mismatch.size()),
            QObject::tr("Die Ausrichtung des Papiers ist fest eingestellt (Seite %1). Wählen Sie «Ausrichtung anpassen», damit sich das Papier nach der Seite richtet.")
                .arg(pagesText(mismatch)),
            mismatch.first());
    if (!clipped.isEmpty())
        add(printcheck::Severity::Warning,
            clipped.size() == 1 ? QObject::tr("Seite %1 ist grösser als das Papier").arg(clipped.first() + 1)
                                : QObject::tr("%1 Seiten sind grösser als das Papier").arg(clipped.size()),
            QObject::tr("Bei dieser Grösse wird der Rand abgeschnitten (Seite %1). Wählen Sie «An Papier anpassen» oder ein grösseres Papier.")
                .arg(pagesText(clipped)),
            clipped.first());
    if (!shrunk.isEmpty())
        add(printcheck::Severity::Info,
            QObject::tr("Verkleinert auf %1 %").arg(int(std::lround(smallest * 100.0))),
            QObject::tr("Seite %1 wird kleiner als das Original gedruckt.").arg(pagesText(shrunk)), shrunk.first());
    return list;
}

QString standardStyleName()
{
    return QObject::tr("TANGENTA-Standard");
}

QStringList styleNames()
{
    QSettings store;
    store.beginGroup(QString::fromLatin1(kStyleGroup));
    QStringList names = store.childKeys();
    names.sort(Qt::CaseInsensitive);
    return names;
}

std::optional<Settings> loadStyle(const QString& name)
{
    if (name == standardStyleName())
        return defaults();
    QSettings store;
    store.beginGroup(QString::fromLatin1(kStyleGroup));
    if (!store.contains(name))
        return std::nullopt;
    const QJsonObject obj = QJsonDocument::fromJson(store.value(name).toString().toUtf8()).object();
    if (obj.isEmpty())
        return std::nullopt;
    Settings s;
    s.paper = obj.value(QStringLiteral("paper")).toString();
    s.orientation = std::clamp(obj.value(QStringLiteral("orientation")).toInt(0), 0, 2);
    s.scale = std::clamp(obj.value(QStringLiteral("scale")).toInt(0), 0, 2);
    s.percent = std::clamp(obj.value(QStringLiteral("percent")).toInt(100), 10, 400);
    s.duplex = std::clamp(obj.value(QStringLiteral("duplex")).toInt(0), 0, 2);
    s.color = std::clamp(obj.value(QStringLiteral("color")).toInt(0), 0, 2);
    s.asBitmap = obj.value(QStringLiteral("bitmap")).toBool();
    s.dpi = std::clamp(obj.value(QStringLiteral("dpi")).toInt(300), 72, 1200);
    s.collate = obj.value(QStringLiteral("collate")).toBool(true);
    return s;
}

void saveStyle(const QString& name, const Settings& s)
{
    if (name.trimmed().isEmpty() || name == standardStyleName())
        return;
    QSettings store;
    store.beginGroup(QString::fromLatin1(kStyleGroup));
    store.setValue(name.trimmed(), QString::fromUtf8(QJsonDocument(QJsonObject::fromVariantMap(styleMap(s))).toJson(QJsonDocument::Compact)));
}

void removeStyle(const QString& name)
{
    QSettings store;
    store.beginGroup(QString::fromLatin1(kStyleGroup));
    store.remove(name);
}

bool matchesStyle(const Settings& s, const Settings& style)
{
    return styleMap(s) == styleMap(style);
}

} // namespace printdlg

// --- Vorschau ---------------------------------------------------------------------------------------------------------

PrintPreview::PrintPreview(QWidget* parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("printPreview"));
    setMinimumSize(minimumSizeHint());
}

void PrintPreview::setContent(const QImage& sheet, const QSizeF& sheetMm, const output::SheetPlan& plan, double marginMm, bool warn)
{
    m_sheet = sheet;
    m_sheetMm = sheetMm;
    m_plan = plan;
    m_margin = marginMm;
    m_warn = warn;
    update();
}

void PrintPreview::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    // Ruhiger Grund: Fensterfarbe mit dünnem Rahmen
    p.setPen(palette().color(QPalette::Mid));
    p.drawRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5));
    const QSizeF paper = m_plan.paper;
    if (paper.isEmpty())
        return;
    const QRectF area = QRectF(rect()).adjusted(14, 14, -16, -16);
    const double s = std::max(0.01, std::min(area.width() / paper.width(), area.height() / paper.height()));
    const QRectF sheetRect(area.center().x() - paper.width() * s / 2.0, area.center().y() - paper.height() * s / 2.0, paper.width() * s,
                           paper.height() * s);
    p.fillRect(sheetRect.translated(2, 2), QColor(0, 0, 0, 45));
    p.fillRect(sheetRect, Qt::white);
    p.save();
    p.setClipRect(sheetRect);
    if (!m_sheet.isNull() && !m_sheetMm.isEmpty()) {
        p.translate(sheetRect.topLeft() + m_plan.offset * s);
        if (m_plan.rotate) {
            p.translate(m_sheetMm.height() * m_plan.scale * s, 0);
            p.rotate(90);
        }
        const QRectF placed(0, 0, m_sheetMm.width() * m_plan.scale * s, m_sheetMm.height() * m_plan.scale * s);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        p.drawImage(placed, m_sheet);
        p.setPen(QPen(QColor(150, 150, 150), 0));
        p.setBrush(Qt::NoBrush);
        p.drawRect(placed);
    }
    p.restore();
    if (m_margin > 0.05) {
        // Nicht bedruckbarer Rand des Druckers
        const double m = m_margin * s;
        const QBrush hatch(QColor(110, 110, 110, 130), Qt::BDiagPattern);
        p.fillRect(QRectF(sheetRect.left(), sheetRect.top(), sheetRect.width(), m), hatch);
        p.fillRect(QRectF(sheetRect.left(), sheetRect.bottom() - m, sheetRect.width(), m), hatch);
        p.fillRect(QRectF(sheetRect.left(), sheetRect.top() + m, m, sheetRect.height() - 2 * m), hatch);
        p.fillRect(QRectF(sheetRect.right() - m, sheetRect.top() + m, m, sheetRect.height() - 2 * m), hatch);
    }
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(m_warn ? QColor(0xd9, 0x48, 0x2b) : QColor(130, 130, 130), m_warn ? 2.0 : 1.0));
    p.drawRect(sheetRect);
}

void PrintPreview::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    emit resized();
}

bool PrintPreview::dark() const
{
    return palette().color(QPalette::Window).lightness() < 128;
}

CollateSketch::CollateSketch(QWidget* parent) : QWidget(parent)
{
    setFixedSize(sizeHint());
}

void CollateSketch::setCollate(bool on)
{
    m_collate = on;
    update();
}

void CollateSketch::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const QColor line = palette().color(QPalette::WindowText);
    p.setPen(QPen(line, 1));
    p.setBrush(palette().color(QPalette::Base));
    // Ein Stapel: Blätter von hinten nach vorn, jedes etwas nach links unten versetzt
    auto stack = [&](double x, const QStringList& backToFront) {
        const int n = int(backToFront.size());
        for (int i = 0; i < n; ++i) {
            const QRectF r(x + (n - 1 - i) * 5, 4 + i * 5, 16, 22);
            p.drawRect(r);
            p.drawText(r, Qt::AlignCenter, backToFront.at(i));
        }
    };
    if (m_collate) {
        // Sortiert: zwei Sätze, in jedem liegt 1 oben, dann 2, dann 3
        stack(10, {QStringLiteral("3"), QStringLiteral("2"), QStringLiteral("1")});
        stack(62, {QStringLiteral("3"), QStringLiteral("2"), QStringLiteral("1")});
    } else {
        // Unsortiert: drei Stapel mit je zwei gleichen Seiten
        for (int i = 0; i < 3; ++i)
            stack(6 + i * 34, {QString::number(i + 1), QString::number(i + 1)});
    }
}

// --- Dialog ----------------------------------------------------------------------------------------------------------

PrintDialog::PrintDialog(Canvas& canvas, const QString& documentName, QWidget* parent)
    : QDialog(parent), m_canvas(canvas), m_editor(canvas.editor()), m_documentName(documentName)
{
    setObjectName(QStringLiteral("printDialog"));
    setWindowTitle(tr("Drucken"));
    setProperty("helpTopic", QStringLiteral("dlg-print"));
    m_timer.setSingleShot(true);
    m_timer.setInterval(150);
    connect(&m_timer, &QTimer::timeout, this, [this] { refreshNow(); });
    build();
    m_loading = true;
    const QString last = Options::instance().text(QStringLiteral("global/print/printer"));
    const QStringList names = QPrinterInfo::availablePrinterNames();
    setPrinter(names.contains(last) ? last : QPrinterInfo::defaultPrinterName());
    readSettingsToWidgets(printdlg::load());
    m_loading = false;
    refreshStyleCombo();
    enableRangeWidgets();
    // Die Prüfung kann dauern: erst den Dialog zeigen
    m_timer.start(0);
}

PrintDialog::~PrintDialog() = default;

void PrintDialog::setOutputFile(const QString& path)
{
    m_outputFile = path;
    m_loading = true;
    const printdlg::Settings keep = fromWidgets();
    setPrinter(QString());
    readSettingsToWidgets(keep);
    m_loading = false;
    changed();
}

void PrintDialog::build()
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(10, 10, 10, 10);
    root->setSpacing(8);
    // Reiter über die ganze Breite, darunter Inhalt links und die Vorschau rechts
    m_tabs = new QTabBar(this);
    m_tabs->setObjectName(QStringLiteral("printTabs"));
    m_tabs->setExpanding(false);
    m_tabs->setDrawBase(false);
    m_stack = new QStackedWidget(this);
    for (auto build : {&PrintDialog::buildGeneral, &PrintDialog::buildColor, &PrintDialog::buildLayout, &PrintDialog::buildProblems})
        m_stack->addWidget((this->*build)());
    m_tabs->addTab(tr("Allgemein"));
    m_tabs->addTab(tr("Farbe"));
    m_tabs->addTab(tr("Layout"));
    m_tabs->addTab(tr("Keine Probleme"));
    connect(m_tabs, &QTabBar::currentChanged, m_stack, &QStackedWidget::setCurrentIndex);
    root->addWidget(m_tabs);
    root->setSpacing(0);

    auto* pane = new QFrame(this);
    pane->setFrameShape(QFrame::StyledPanel);
    auto* paneLayout = new QHBoxLayout(pane);
    paneLayout->setContentsMargins(10, 10, 10, 10);
    paneLayout->setSpacing(12);
    // Links die Einstellungen in ihrer natürlichen Breite; wird der Dialog grösser, wächst nur die Vorschau
    paneLayout->addWidget(m_stack, 0);
    // Vorschau: ein ruhiges Feld rechts, auf- und zuklappbar
    m_previewPanel = new QWidget(pane);
    auto* right = new QVBoxLayout(m_previewPanel);
    right->setContentsMargins(0, 0, 0, 0);
    right->setSpacing(6);
    m_preview = new PrintPreview(m_previewPanel);
    right->addWidget(m_preview, 1);
    m_previewInfo = new QLabel(m_previewPanel);
    m_previewInfo->setObjectName(QStringLiteral("printPreviewInfo"));
    m_previewInfo->setAlignment(Qt::AlignCenter);
    m_previewInfo->setWordWrap(true);
    right->addWidget(m_previewInfo);
    auto* pager = new QHBoxLayout;
    pager->setSpacing(4);
    m_prev = new QPushButton(QStringLiteral("◀"), m_previewPanel);
    m_next = new QPushButton(QStringLiteral("▶"), m_previewPanel);
    m_prev->setToolTip(tr("Vorheriges Blatt"));
    m_next->setToolTip(tr("Nächstes Blatt"));
    for (QPushButton* b : {m_prev, m_next})
        b->setFixedSize(34, 24);
    pager->addStretch();
    pager->addWidget(m_prev);
    pager->addWidget(m_next);
    pager->addStretch();
    right->addLayout(pager);
    m_previewPanel->setMinimumWidth(250);
    m_previewPanel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    paneLayout->addWidget(m_previewPanel, 1);
    // Grössere Vorschau: Bild in der neuen Auflösung (verzögert, solange am Rand gezogen wird)
    auto* sharpen = new QTimer(this);
    sharpen->setSingleShot(true);
    sharpen->setInterval(150);
    connect(sharpen, &QTimer::timeout, this, [this] {
        if (!m_loading && previewOpen())
            refreshPreview();
    });
    connect(m_preview, &PrintPreview::resized, sharpen, qOverload<>(&QTimer::start));
    root->addWidget(pane, 1);
    root->addSpacing(8);

    // Druckstil unter den Reitern
    auto* styleRow = new QHBoxLayout;
    styleRow->setSpacing(8);
    auto* styleLabel = new QLabel(tr("Druckstil:"), this);
    styleRow->addWidget(styleLabel);
    m_style = new QComboBox(this);
    m_style->setObjectName(QStringLiteral("printStyle"));
    styleRow->addWidget(m_style, 1);
    m_styleSave = new QPushButton(tr("Speichern unter …"), this);
    m_styleDelete = new QPushButton(tr("Löschen"), this);
    styleRow->addWidget(m_styleSave);
    styleRow->addWidget(m_styleDelete);
    root->addLayout(styleRow);
    root->addSpacing(8);

    // Knöpfe unten: links Druckvorschau und «»», rechts Drucken, Abbrechen, Übernehmen, Hilfe
    auto* buttons = new QHBoxLayout;
    buttons->setSpacing(8);
    auto* preview = new QPushButton(tr("Druckvorschau"), this);
    preview->setToolTip(tr("Die grosse Vorschau mit diesen Einstellungen"));
    m_previewToggle = new QPushButton(QStringLiteral("»"), this);
    m_previewToggle->setCheckable(true);
    m_previewToggle->setFixedWidth(34);
    m_previewToggle->setToolTip(tr("Vorschau rechts ein- oder ausblenden"));
    buttons->addWidget(preview);
    buttons->addWidget(m_previewToggle);
    buttons->addStretch();
    m_print = new QPushButton(tr("Drucken"), this);
    m_print->setDefault(true);
    auto* cancel = new QPushButton(tr("Abbrechen"), this);
    auto* apply = new QPushButton(tr("Übernehmen"), this);
    apply->setToolTip(tr("Einstellungen merken, ohne zu drucken"));
    auto* help = new QPushButton(tr("Hilfe"), this);
    buttons->addWidget(m_print);
    buttons->addWidget(cancel);
    buttons->addWidget(apply);
    buttons->addWidget(help);
    root->addLayout(buttons);

    connect(m_prev, &QPushButton::clicked, this, [this] { setPreviewSheet(m_sheet - 1); });
    connect(m_next, &QPushButton::clicked, this, [this] { setPreviewSheet(m_sheet + 1); });
    connect(preview, &QPushButton::clicked, this, [this] { showFullPreview(); });
    connect(m_previewToggle, &QPushButton::toggled, this, [this](bool open) { setPreviewOpen(open); });
    connect(m_print, &QPushButton::clicked, this, [this] {
        // «In Datei drucken (PDF)»: Dateiname erfragen, dann wie ein Drucker
        bool tempFile = false;
        if (m_toFile->isChecked() && m_outputFile.isEmpty()) {
            QSettings store;
            const QString dir = store.value(QStringLiteral("files/exportDir"), QDir::homePath()).toString();
            QString path = QFileDialog::getSaveFileName(this, tr("In PDF-Datei drucken"), QDir(dir).filePath(m_documentName + QStringLiteral(".pdf")),
                                                        tr("PDF-Dateien (*.pdf)"));
            if (path.isEmpty())
                return;
            if (QFileInfo(path).suffix().compare(QLatin1String("pdf"), Qt::CaseInsensitive) != 0)
                path += QStringLiteral(".pdf");
            store.setValue(QStringLiteral("files/exportDir"), QFileInfo(path).absolutePath());
            m_tempFile = tempFile = true;
            setOutputFile(path);
        }
        QString error;
        const bool ok = printNow(&error);
        if (tempFile) {
            m_tempFile = false;
            if (!ok) {
                setOutputFile(QString());
                m_toFile->setChecked(true);
            }
        }
        if (ok) {
            remember();
            accept();
        } else if (!error.isEmpty()) {
            QMessageBox::warning(this, tr("Drucken"), error);
        }
    });
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(apply, &QPushButton::clicked, this, [this] { remember(); });
    connect(help, &QPushButton::clicked, this, [this] { emit helpRequested(QStringLiteral("dlg-print")); });
    connect(m_style, &QComboBox::activated, this, [this](int index) {
        const QString key = m_style->itemData(index).toString();
        if (key == QLatin1String("custom"))
            return;
        const auto loaded = printdlg::loadStyle(key == QLatin1String("standard") ? printdlg::standardStyleName() : key);
        if (!loaded)
            return;
        // Nur die Teile, die ein Stil enthält; Bereich, Seiten und Kopien bleiben
        printdlg::Settings merged = fromWidgets();
        merged.paper = loaded->paper;
        merged.orientation = loaded->orientation;
        merged.scale = loaded->scale;
        merged.percent = loaded->percent;
        merged.duplex = loaded->duplex;
        merged.color = loaded->color;
        merged.asBitmap = loaded->asBitmap;
        merged.dpi = loaded->dpi;
        merged.collate = loaded->collate;
        setSettings(merged);
    });
    connect(m_styleSave, &QPushButton::clicked, this, [this] { saveStyleAs(); });
    connect(m_styleDelete, &QPushButton::clicked, this, [this] { deleteStyle(); });

    // Einheitliche Höhe der Felder
    const int fieldHeight = 26;
    for (QComboBox* c : findChildren<QComboBox*>())
        c->setMinimumHeight(fieldHeight);
    for (QLineEdit* e : findChildren<QLineEdit*>())
        e->setMinimumHeight(fieldHeight);
    for (QSpinBox* s : findChildren<QSpinBox*>())
        s->setMinimumHeight(fieldHeight);
    for (QPushButton* b : findChildren<QPushButton*>())
        if (b != m_prev && b != m_next)
            b->setMinimumHeight(fieldHeight + 2);

    QSettings store;
    const bool open = store.value(QStringLiteral("print/previewOpen"), true).toBool();
    m_previewToggle->setChecked(open);
    setPreviewOpen(open);
    resize(open ? 880 : 620, 470);
}

void PrintDialog::setPreviewOpen(bool open)
{
    if (m_previewPanel->isVisibleTo(this) == open && m_previewPanelSet)
        return;
    m_previewPanelSet = true;
    const int delta = m_previewPanel->width() + 12;
    // Mit Vorschau bleibt die linke Seite gleich breit, ohne füllt sie den Dialog
    m_stack->setSizePolicy(open ? QSizePolicy::Fixed : QSizePolicy::Preferred, QSizePolicy::Preferred);
    m_previewPanel->setVisible(open);
    if (isVisible())
        resize(std::max(minimumSizeHint().width(), width() + (open ? delta : -delta)), height());
    QSettings().setValue(QStringLiteral("print/previewOpen"), open);
    if (open)
        m_timer.start(0);
    if (m_previewToggle->isChecked() != open)
        m_previewToggle->setChecked(open);
}

namespace {

// Gruppe mit gleich breiter Beschriftungsspalte
QGridLayout* groupGrid(QGroupBox* box, int labelWidth)
{
    auto* g = new QGridLayout(box);
    g->setContentsMargins(10, 8, 10, 10);
    g->setHorizontalSpacing(8);
    g->setVerticalSpacing(6);
    g->setColumnMinimumWidth(0, labelWidth);
    return g;
}

QLabel* rowLabel(const QString& text, QWidget* parent)
{
    auto* l = new QLabel(text, parent);
    l->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    return l;
}

} // namespace

QWidget* PrintDialog::buildGeneral()
{
    auto* page = new QWidget(this);
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(10);

    auto* target = new QGroupBox(tr("Ziel"), page);
    auto* form = groupGrid(target, 70);
    form->setColumnStretch(1, 1);
    form->addWidget(rowLabel(tr("Drucker:"), target), 0, 0);
    m_printerCombo = new QComboBox(target);
    m_printerCombo->setObjectName(QStringLiteral("printPrinter"));
    form->addWidget(m_printerCombo, 0, 1);
    m_printerSettings = new QPushButton(tr("Druckereinstellungen …"), target);
    form->addWidget(m_printerSettings, 0, 2);
    form->addWidget(rowLabel(tr("Seite:"), target), 1, 0);
    m_orientation = new QComboBox(target);
    // Der erste Eintrag bekommt später die wirksame Ausrichtung in Klammern: Breite gleich für den längeren Text bemessen
    // (die linke Seite des Dialogs ist so breit wie ihr Inhalt)
    // (die linke Seite des Dialogs ist so breit wie ihr Inhalt); in Zeichen, damit die Schrift nach dem Polieren zählt
    const int fitChars = int(std::max(tr("Ausrichtung anpassen (%1)").arg(tr("Querformat")).size(),
                                      tr("Ausrichtung anpassen (%1)").arg(tr("Hochformat")).size()));
    m_orientation->addItems({tr("Ausrichtung anpassen"), tr("Hochformat"), tr("Querformat")});
    m_orientation->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_orientation->setMinimumContentsLength(fitChars + 3);
    form->addWidget(m_orientation, 1, 1);
    form->addWidget(rowLabel(tr("Status:"), target), 2, 0);
    m_status = new QLabel(target);
    form->addWidget(m_status, 2, 1, 1, 2);
    form->addWidget(rowLabel(tr("Position:"), target), 3, 0);
    m_location = new QLabel(target);
    form->addWidget(m_location, 3, 1, 1, 2);
    form->addWidget(rowLabel(tr("Kommentar:"), target), 4, 0);
    m_comment = new QLabel(target);
    form->addWidget(m_comment, 4, 1);
    m_toFile = new QCheckBox(tr("In Datei drucken (PDF)"), target);
    form->addWidget(m_toFile, 4, 2, Qt::AlignRight);
    // Ohne Drucker (Linux ohne CUPS) ist der Haken der einzige Weg: «Drucken» muss ihm folgen
    connect(m_toFile, &QCheckBox::toggled, this, [this] {
        if (!m_loading)
            m_timer.start(0);
    });
    v->addWidget(target);

    auto* lower = new QHBoxLayout;
    lower->setSpacing(10);
    auto* range = new QGroupBox(tr("Druckbereich"), page);
    auto* rg = groupGrid(range, 0);
    rg->setColumnStretch(0, 1);
    rg->setColumnStretch(1, 1);
    m_rangeAll = new QRadioButton(tr("Alle Seiten"), range);
    m_rangeCurrent = new QRadioButton(tr("Aktuelle Seite"), range);
    m_rangeSelection = new QRadioButton(tr("Auswahl"), range);
    m_rangePages = new QRadioButton(tr("Seiten:"), range);
    m_pagesEdit = new QLineEdit(range);
    m_pagesEdit->setObjectName(QStringLiteral("printPages"));
    m_pagesEdit->setPlaceholderText(QStringLiteral("1-3, 5"));
    m_parity = new QComboBox(range);
    m_parity->addItems({tr("Gerade und ungerade"), tr("Nur ungerade"), tr("Nur gerade")});
    rg->addWidget(m_rangeAll, 0, 0);
    rg->addWidget(m_rangeSelection, 0, 1);
    rg->addWidget(m_rangeCurrent, 1, 0);
    rg->addWidget(m_rangePages, 2, 0);
    rg->addWidget(m_pagesEdit, 2, 1);
    rg->addWidget(m_parity, 3, 0, 1, 2);
    rg->setRowStretch(4, 1);
    m_rangeSelection->setEnabled(!m_editor.selection().isEmpty());
    lower->addWidget(range, 3);

    auto* copies = new QGroupBox(tr("Kopien"), page);
    auto* cg = groupGrid(copies, 0);
    cg->setColumnStretch(0, 1);
    auto* copiesRow = new QHBoxLayout;
    copiesRow->setSpacing(10);
    copiesRow->addWidget(new QLabel(tr("Anzahl der Kopien:"), copies));
    m_copies = new QSpinBox(copies);
    m_copies->setRange(1, 999);
    copiesRow->addWidget(m_copies);
    copiesRow->addStretch();
    cg->addLayout(copiesRow, 0, 0);
    m_sketch = new CollateSketch(copies);
    cg->addWidget(m_sketch, 1, 0, Qt::AlignCenter);
    m_collate = new QCheckBox(tr("Sortieren"), copies);
    m_collate->setChecked(true);
    cg->addWidget(m_collate, 2, 0);
    cg->setRowStretch(3, 1);
    lower->addWidget(copies, 2);
    v->addLayout(lower);

    // Als Bild drucken
    auto* bitmapRow = new QHBoxLayout;
    bitmapRow->setSpacing(8);
    m_bitmap = new QCheckBox(tr("Als Bild drucken:"), page);
    m_dpi = new QComboBox(page);
    for (int dpi : {150, 300, 600, 1200})
        m_dpi->addItem(QString::number(dpi), dpi);
    m_dpi->setCurrentIndex(1);
    m_dpi->setEnabled(false);
    bitmapRow->addWidget(m_bitmap);
    bitmapRow->addWidget(m_dpi);
    bitmapRow->addWidget(new QLabel(tr("dpi"), page));
    bitmapRow->addStretch();
    v->addLayout(bitmapRow);
    v->addStretch(1);

    auto changedAny = [this] { changed(); };
    connect(m_printerCombo, &QComboBox::activated, this, [this] {
        const QString name = m_printerCombo->currentData().toString();
        const printdlg::Settings keep = fromWidgets();
        m_loading = true;
        setPrinter(name);
        readSettingsToWidgets(keep);
        m_loading = false;
        changed();
    });
    connect(m_printerSettings, &QPushButton::clicked, this, [this] { showPrinterDialog(); });
    connect(m_orientation, &QComboBox::currentIndexChanged, this, changedAny);
    for (QRadioButton* r : {m_rangeAll, m_rangeCurrent, m_rangeSelection, m_rangePages})
        connect(r, &QRadioButton::toggled, this, [this] {
            enableRangeWidgets();
            changed();
        });
    connect(m_pagesEdit, &QLineEdit::textChanged, this, changedAny);
    connect(m_parity, &QComboBox::currentIndexChanged, this, changedAny);
    connect(m_copies, &QSpinBox::valueChanged, this, [this](int n) {
        m_collate->setEnabled(n > 1);
        changed();
    });
    connect(m_collate, &QCheckBox::toggled, this, [this](bool on) {
        m_sketch->setCollate(on);
        changed();
    });
    m_collate->setEnabled(false);
    return page;
}

QWidget* PrintDialog::buildColor()
{
    auto* page = new QWidget(this);
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(10);
    auto* group = new QGroupBox(tr("Farbausgabe"), page);
    auto* g = new QVBoxLayout(group);
    g->setContentsMargins(10, 8, 10, 10);
    g->setSpacing(6);
    m_colorColor = new QRadioButton(tr("Farbe"), group);
    m_colorGray = new QRadioButton(tr("Graustufen"), group);
    m_colorBw = new QRadioButton(tr("Schwarzweiss"), group);
    m_colorColor->setChecked(true);
    g->addWidget(m_colorColor);
    g->addWidget(m_colorGray);
    g->addWidget(m_colorBw);
    auto* note = new QLabel(tr("Graustufen und Schwarzweiss rechnet TANGENTA selbst um; die Seite wird dafür als Bild gedruckt (Auflösung unter «Als Bild drucken» im Reiter Allgemein)."), group);
    note->setWordWrap(true);
    g->addWidget(note);
    v->addWidget(group);
    v->addStretch(1);
    for (QRadioButton* r : {m_colorColor, m_colorGray, m_colorBw})
        connect(r, &QRadioButton::toggled, this, [this] { changed(); });
    connect(m_bitmap, &QCheckBox::toggled, this, [this](bool on) {
        m_dpi->setEnabled(on || !m_colorColor->isChecked());
        changed();
    });
    connect(m_colorColor, &QRadioButton::toggled, this, [this] { m_dpi->setEnabled(m_bitmap->isChecked() || !m_colorColor->isChecked()); });
    connect(m_dpi, &QComboBox::currentIndexChanged, this, [this] { changed(); });
    return page;
}

QWidget* PrintDialog::buildLayout()
{
    auto* page = new QWidget(this);
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(10);

    auto* size = new QGroupBox(tr("Papier und Grösse"), page);
    auto* g = groupGrid(size, 70);
    g->setColumnStretch(1, 1);
    g->addWidget(rowLabel(tr("Papier:"), size), 0, 0);
    m_paper = new QComboBox(size);
    m_paper->setObjectName(QStringLiteral("printPaper"));
    g->addWidget(m_paper, 0, 1, 1, 2);
    g->addWidget(rowLabel(tr("Grösse:"), size), 1, 0);
    m_scale = new QComboBox(size);
    m_scale->addItems({tr("Tatsächliche Grösse (100 %)"), tr("An Papier anpassen"), tr("Eigene Grösse")});
    g->addWidget(m_scale, 1, 1);
    m_percent = new QSpinBox(size);
    m_percent->setRange(10, 400);
    m_percent->setSuffix(QStringLiteral(" %"));
    m_percent->setValue(100);
    m_percent->setEnabled(false);
    g->addWidget(m_percent, 1, 2);
    g->addWidget(rowLabel(tr("Position:"), size), 2, 0);
    g->addWidget(new QLabel(tr("Zentriert"), size), 2, 1, 1, 2);
    v->addWidget(size);

    auto* duplex = new QGroupBox(tr("Beidseitig"), page);
    auto* d = groupGrid(duplex, 70);
    d->setColumnStretch(1, 1);
    d->addWidget(rowLabel(tr("Beidseitig:"), duplex), 0, 0);
    m_duplex = new QComboBox(duplex);
    m_duplex->addItems({tr("Aus"), tr("Lange Kante"), tr("Kurze Kante")});
    d->addWidget(m_duplex, 0, 1);
    v->addWidget(duplex);

    auto* group = new QGroupBox(tr("Ausschiessen"), page);
    auto* gl = new QVBoxLayout(group);
    gl->setContentsMargins(10, 8, 10, 10);
    gl->setSpacing(6);
    m_layoutInfo = new QLabel(group);
    m_layoutInfo->setObjectName(QStringLiteral("printLayoutInfo"));
    m_layoutInfo->setWordWrap(true);
    m_layoutInfo->setTextFormat(Qt::PlainText);
    gl->addWidget(m_layoutInfo);
    m_impose = new QPushButton(tr("Ausschiessen …"), group);
    m_impose->setToolTip(tr("Seiten auf Bogen verteilen, mit Schnittmarken, Anschnitt und Falzmarken drucken"));
    gl->addWidget(m_impose, 0, Qt::AlignLeft);
    v->addWidget(group);
    v->addStretch(1);

    connect(m_paper, &QComboBox::currentIndexChanged, this, [this] { changed(); });
    connect(m_scale, &QComboBox::currentIndexChanged, this, [this] {
        m_percent->setEnabled(m_scale->currentIndex() == 2);
        changed();
    });
    connect(m_percent, &QSpinBox::valueChanged, this, [this] { changed(); });
    connect(m_duplex, &QComboBox::currentIndexChanged, this, [this] { changed(); });
    connect(m_impose, &QPushButton::clicked, this, [this] {
        ImpositionDialog dialog(m_canvas, m_documentName, this);
        dialog.exec();
    });
    return page;
}

QWidget* PrintDialog::buildProblems()
{
    auto* page = new QWidget(this);
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(8);
    m_problemSummary = new QLabel(page);
    m_problemSummary->setWordWrap(true);
    v->addWidget(m_problemSummary);
    m_problems = new QListWidget(page);
    m_problems->setObjectName(QStringLiteral("printProblems"));
    m_problems->setWordWrap(true);
    m_problems->setSelectionMode(QAbstractItemView::SingleSelection);
    v->addWidget(m_problems, 1);
    auto* hint = new QLabel(tr("Ein Klick auf einen Befund zeigt die Stelle im Dokument."), page);
    hint->setWordWrap(true);
    v->addWidget(hint);
    connect(m_problems, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) { goToFinding(item->data(Qt::UserRole).toInt()); });
    return page;
}

void PrintDialog::setPrinter(const QString& name)
{
    m_info = QPrinterInfo();
    m_printerCombo->blockSignals(true);
    m_printerCombo->clear();
    if (!m_outputFile.isEmpty()) {
        m_printer = std::make_unique<QPrinter>(QPrinter::HighResolution);
        m_printer->setOutputFormat(QPrinter::PdfFormat);
        m_printer->setOutputFileName(m_outputFile);
        m_printerCombo->addItem(tr("PDF-Datei"), QString());
        m_printerCombo->setEnabled(false);
        m_printerSettings->setEnabled(false);
    } else {
        const QStringList names = QPrinterInfo::availablePrinterNames();
        for (const QString& n : names)
            m_printerCombo->addItem(n, n);
        m_printerCombo->setEnabled(!names.isEmpty());
        m_printerSettings->setEnabled(!names.isEmpty());
        if (names.isEmpty()) {
            m_printerCombo->addItem(tr("(Kein Drucker eingerichtet)"), QString());
            m_printer = std::make_unique<QPrinter>(QPrinter::HighResolution);
        } else {
            const QString chosen = names.contains(name) ? name : names.first();
            m_printerCombo->setCurrentIndex(m_printerCombo->findData(chosen));
            m_info = QPrinterInfo::printerInfo(chosen);
            m_printer = std::make_unique<QPrinter>(m_info, QPrinter::HighResolution);
        }
    }
    m_printerCombo->blockSignals(false);
    m_printer->setDocName(m_documentName);
    fillPapers();
    // Status, Ort, Kommentar
    if (m_info.isNull()) {
        m_status->setText(m_outputFile.isEmpty() ? tr("Kein Drucker") : tr("Bereit"));
        m_location->clear();
        m_comment->clear();
    } else {
        QString state;
        switch (m_info.state()) {
        case QPrinter::Idle: state = tr("Bereit"); break;
        case QPrinter::Active: state = tr("Druckt"); break;
        case QPrinter::Aborted: state = tr("Abgebrochen"); break;
        case QPrinter::Error: state = tr("Fehler"); break;
        }
        m_status->setText(m_info.isDefault() ? tr("Standarddrucker; %1").arg(state) : state);
        m_location->setText(m_info.location());
        m_comment->setText(m_info.description());
    }
    for (QLabel* l : {m_status, m_location, m_comment})
        if (l->text().isEmpty())
            l->setText(QStringLiteral("–"));
    // «In Datei drucken»: ein von aussen gesetzter Ausgabeweg (Tests) steht fest
    if (!m_tempFile) {
        m_toFile->setChecked(!m_outputFile.isEmpty());
        m_toFile->setEnabled(m_outputFile.isEmpty());
    }
    // Beidseitig nur, wenn der Drucker es kann
    const bool duplex = !m_info.isNull() && m_info.supportedDuplexModes().contains(QPrinter::DuplexLongSide);
    m_duplex->setEnabled(duplex || !m_outputFile.isEmpty());
    if (!m_duplex->isEnabled())
        m_duplex->setCurrentIndex(0);
    syncPrinter();
}

void PrintDialog::fillPapers()
{
    const QString keep = m_paper->currentData().toString();
    m_paper->blockSignals(true);
    m_paper->clear();
    m_paper->addItem(tr("Wie Dokument"), QString());
    QList<QPageSize> sizes;
    if (!m_info.isNull())
        sizes = m_info.supportedPageSizes();
    if (sizes.isEmpty())
        for (QPageSize::PageSizeId id : {QPageSize::A3, QPageSize::A4, QPageSize::A5, QPageSize::A6, QPageSize::B5, QPageSize::Letter,
                                          QPageSize::Legal, QPageSize::Tabloid})
            sizes << QPageSize(id);
    std::set<int> seen;
    for (const QPageSize& size : sizes) {
        if (size.id() == QPageSize::Custom || !seen.insert(int(size.id())).second)
            continue;
        m_paper->addItem(size.name(), QString::number(int(size.id())));
    }
    const int at = m_paper->findData(keep);
    m_paper->setCurrentIndex(at >= 0 ? at : 0);
    m_paper->blockSignals(false);
}

QSizeF PrintDialog::paperPortrait() const
{
    const QString id = m_paper->currentData().toString();
    if (!id.isEmpty()) {
        const QSizeF size = QPageSize(QPageSize::PageSizeId(id.toInt())).size(QPageSize::Millimeter);
        return QSizeF(std::min(size.width(), size.height()), std::max(size.width(), size.height()));
    }
    // Wie Dokument, aber der Drucker hat das Papier nicht: sein Standardpapier
    QPageSize def = m_info.isNull() ? QPageSize(QPageSize::A4) : m_info.defaultPageSize();
    if (!def.isValid())
        def = QPageSize(QPageSize::A4);
    const QSizeF size = def.size(QPageSize::Millimeter);
    return QSizeF(std::min(size.width(), size.height()), std::max(size.width(), size.height()));
}

bool PrintDialog::likeDocumentSupported() const
{
    if (m_info.isNull() || m_imposition.sheets.isEmpty())
        return true;
    const QSizeF sheet = m_imposition.sizeOf(0);
    for (const QPageSize& size : m_info.supportedPageSizes()) {
        const QSizeF s = size.size(QPageSize::Millimeter);
        if ((std::abs(s.width() - sheet.width()) < 1.5 && std::abs(s.height() - sheet.height()) < 1.5)
            || (std::abs(s.width() - sheet.height()) < 1.5 && std::abs(s.height() - sheet.width()) < 1.5))
            return true;
    }
    return false;
}

void PrintDialog::syncPrinter()
{
    // Papier aus der Liste auf den Drucker (ohne «Wie Dokument»; das stellt output::print je Bogen)
    const QString id = m_paper->currentData().toString();
    if (!id.isEmpty())
        m_printer->setPageSize(QPageSize(QPageSize::PageSizeId(id.toInt())));
}

printdlg::Settings PrintDialog::settings() const
{
    return fromWidgets();
}

printdlg::Settings PrintDialog::fromWidgets() const
{
    printdlg::Settings s;
    s.paper = m_paper->currentData().toString();
    s.orientation = m_orientation->currentIndex();
    s.scale = m_scale->currentIndex();
    s.percent = m_percent->value();
    s.range = m_rangeSelection->isChecked() ? printdlg::Range::Selection
              : m_rangeCurrent->isChecked() ? printdlg::Range::Current
              : m_rangePages->isChecked()   ? printdlg::Range::Pages
                                            : printdlg::Range::All;
    s.pages = m_pagesEdit->text();
    s.parity = printdlg::Parity(m_parity->currentIndex());
    s.copies = m_copies->value();
    s.collate = m_collate->isChecked();
    s.duplex = m_duplex->currentIndex();
    s.color = m_colorGray->isChecked() ? 1 : m_colorBw->isChecked() ? 2 : 0;
    s.asBitmap = m_bitmap->isChecked();
    s.dpi = m_dpi->currentData().toInt();
    return s;
}

void PrintDialog::setSettings(const printdlg::Settings& s)
{
    m_loading = true;
    readSettingsToWidgets(s);
    m_loading = false;
    changed();
}

void PrintDialog::readSettingsToWidgets(const printdlg::Settings& s)
{
    const bool was = m_loading;
    m_loading = true;
    const int paper = m_paper->findData(s.paper);
    m_paper->setCurrentIndex(paper >= 0 ? paper : 0);
    m_orientation->setCurrentIndex(s.orientation);
    m_scale->setCurrentIndex(s.scale);
    m_percent->setValue(s.percent);
    m_percent->setEnabled(s.scale == 2);
    QRadioButton* range = s.range == printdlg::Range::Selection && m_rangeSelection->isEnabled() ? m_rangeSelection
                          : s.range == printdlg::Range::Current                                    ? m_rangeCurrent
                          : s.range == printdlg::Range::Pages                                      ? m_rangePages
                                                                                                    : m_rangeAll;
    range->setChecked(true);
    m_pagesEdit->setText(s.pages);
    m_parity->setCurrentIndex(int(s.parity));
    m_copies->setValue(s.copies);
    m_collate->setChecked(s.collate);
    m_collate->setEnabled(s.copies > 1);
    m_sketch->setCollate(s.collate);
    m_duplex->setCurrentIndex(m_duplex->isEnabled() ? s.duplex : 0);
    (s.color == 1 ? m_colorGray : s.color == 2 ? m_colorBw : m_colorColor)->setChecked(true);
    m_bitmap->setChecked(s.asBitmap);
    const int dpi = m_dpi->findData(s.dpi);
    m_dpi->setCurrentIndex(dpi >= 0 ? dpi : 1);
    m_dpi->setEnabled(s.asBitmap || s.color != 0);
    enableRangeWidgets();
    m_loading = was;
}

void PrintDialog::enableRangeWidgets()
{
    m_pagesEdit->setEnabled(m_rangePages->isChecked());
    m_parity->setEnabled(m_rangeAll->isChecked() || m_rangePages->isChecked());
}

QList<int> PrintDialog::pages() const
{
    return printdlg::pagesFor(fromWidgets(), m_editor.document().pageCount(), m_editor.currentPageIndex());
}

output::PrintOptions PrintDialog::options() const
{
    output::PrintOptions o = printdlg::toOptions(fromWidgets(), m_editor.selection());
    o.paperLikeDocument = m_paper->currentData().toString().isEmpty() && likeDocumentSupported();
    return o;
}

void PrintDialog::changed()
{
    if (m_loading)
        return;
    refreshStyleCombo();
    m_timer.start();
}

void PrintDialog::flush()
{
    if (m_timer.isActive()) {
        m_timer.stop();
        refreshNow();
    }
}

void PrintDialog::setPreviewSheet(int sheet)
{
    flush();
    m_sheet = std::clamp(sheet, 0, std::max(0, int(m_imposition.sheets.size()) - 1));
    refreshPreview();
}

void PrintDialog::refreshNow()
{
    const printdlg::Settings s = fromWidgets();
    // Druckbereich: ungültige Eingabe rot
    bool pagesOk = true;
    if (s.range == printdlg::Range::Pages)
        printdlg::parsePages(s.pages, m_editor.document().pageCount(), &pagesOk);
    m_pagesEdit->setStyleSheet(pagesOk ? QString() : QStringLiteral("QLineEdit { border: 1px solid #d9482b; }"));
    const QList<int> list = pages();
    const QString key = QString::number(int(s.range)) + QLatin1Char('|') + s.pages + QLatin1Char('|') + QString::number(int(s.parity)) + QLatin1Char('|')
                        + QString::number(m_editor.currentPageIndex()) + QLatin1Char('|')
                        + QString::number(m_editor.selection().size());
    m_imposition = list.isEmpty() ? output::Imposition() : output::impose(m_canvas, list);
    m_pageOfSheet.clear();
    for (const output::Sheet& sheet : m_imposition.sheets)
        m_pageOfSheet << (sheet.pages.isEmpty() ? 0 : sheet.pages.first().first);
    m_sheet = std::clamp(m_sheet, 0, std::max(0, int(m_imposition.sheets.size()) - 1));
    if (m_sheetKey != key) {
        m_sheetKey = key;
        m_sheetImage = QImage();
    }
    m_print->setEnabled(!list.isEmpty() && pagesOk && (!m_outputFile.isEmpty() || !m_info.isNull() || m_toFile->isChecked()));
    syncPrinter();
    refreshLayoutInfo();
    refreshProblems();
    refreshPreview();
}

void PrintDialog::refreshLayoutInfo()
{
    static const QStringList kLayouts = {tr("Ganze Seite"), tr("Buch"), tr("Heft"), tr("Klappkarte"), tr("Faltkarte horizontal"),
                                         tr("Faltkarte vertikal"), tr("Parallelfalz")};
    Options& o = Options::instance();
    QStringList lines;
    if (output::labelModeActive()) {
        const QString name = o.text(QStringLiteral("doc/label/name"));
        lines << tr("Etikettenbogen: %1").arg(name.isEmpty() ? tr("eigener Bogen") : name);
    } else {
        lines << tr("Layout: %1").arg(kLayouts.value(o.integer(QStringLiteral("doc/layout/type")), kLayouts.first()));
    }
    if (!m_imposition.sheets.isEmpty()) {
        const QSizeF size = m_imposition.sizeOf(0);
        lines << tr("Bogen: %1 × %2 mm").arg(size.width(), 0, 'f', 1).arg(size.height(), 0, 'f', 1);
        lines << tr("%1 Seiten auf %2 Bogen").arg(pages().size()).arg(m_imposition.sheets.size());
    }
    m_layoutInfo->setText(lines.join(QLatin1Char('\n')));
}

void PrintDialog::refreshProblems()
{
    const QList<int> list = pages();
    QList<printcheck::Finding> findings;
    int checked = 0;
    if (!list.isEmpty()) {
        printcheck::Settings cs = printcheck::settingsFor(list);
        cs.preflight = false; // Vorabkontrolle des PDF (Schriften, RGB …) gehört nicht zum Drucken auf Papier
        for (const printcheck::Finding& f : printcheck::run(m_canvas, cs))
            if (f.kind != printcheck::Kind::MissingBleed) // Anschnitt braucht nur die Druckerei
                findings << f;
        checked = int(findings.size()); // danach die Papier-Befunde: nennen ihre Seiten selbst
        const output::PrintOptions opts = options();
        findings << printdlg::paperFindings(m_imposition, m_pageOfSheet, paperPortrait(), opts);
        if (m_paper->currentData().toString().isEmpty() && !likeDocumentSupported() && !m_imposition.sheets.isEmpty()) {
            printcheck::Finding f;
            f.severity = printcheck::Severity::Warning;
            f.title = tr("Der Drucker hat kein Papier in der Grösse der Seite");
            f.detail = tr("Die Seite wird auf das Standardpapier des Druckers gesetzt. Wählen Sie unter «Papier» eine Grösse, die der Drucker kennt.");
            findings << f;
        }
    }
    m_findings = findings;
    m_problemCount = printcheck::problemCount(findings);
    m_problems->clear();
    for (int i = 0; i < findings.size(); ++i) {
        const printcheck::Finding& f = findings.at(i);
        auto* item = new QListWidgetItem(f.severity == printcheck::Severity::Info
                                             ? style()->standardIcon(QStyle::SP_MessageBoxInformation)
                                             : style()->standardIcon(f.severity == printcheck::Severity::Error ? QStyle::SP_MessageBoxCritical
                                                                                                                : QStyle::SP_MessageBoxWarning),
                                         f.page >= 0 && i < checked ? tr("Seite %1: %2").arg(f.page + 1).arg(f.title) : f.title, m_problems);
        item->setToolTip(f.detail);
        item->setData(Qt::UserRole, i);
        if (!f.detail.isEmpty())
            item->setText(item->text() + QLatin1Char('\n') + f.detail);
    }
    const int tab = 3;
    if (m_problemCount == 0) {
        m_tabs->setTabText(tab, tr("Keine Probleme"));
        m_tabs->setTabIcon(tab, QIcon());
        m_problemSummary->setText(findings.isEmpty() ? tr("Die Prüfung hat nichts gefunden.") : tr("Nur Hinweise, nichts Störendes."));
    } else {
        m_tabs->setTabText(tab, m_problemCount == 1 ? tr("1 Problem") : tr("%1 Probleme").arg(m_problemCount));
        m_tabs->setTabIcon(tab, style()->standardIcon(QStyle::SP_MessageBoxWarning));
        m_problemSummary->setText(m_problemCount == 1 ? tr("Ein Problem für den gewählten Druckbereich:")
                                                       : tr("%1 Probleme für den gewählten Druckbereich:").arg(m_problemCount));
    }
}

bool PrintDialog::goToFinding(int index)
{
    if (index < 0 || index >= m_findings.size())
        return false;
    const printcheck::Finding f = m_findings.at(index);
    if (f.page >= 0 && f.page != m_editor.currentPageIndex())
        m_editor.setCurrentPageIndex(f.page);
    const auto* object = f.object != InvalidNodeId ? m_editor.document().findAs<DrawObject>(f.object) : nullptr;
    if (object) {
        m_editor.setSelection({f.object});
        const QRectF visible = m_canvas.viewTransform().inverted().mapRect(QRectF(m_canvas.rect()));
        if (!visible.contains(object->boundingRect()))
            m_canvas.fitPage();
    }
    m_canvas.update();
    m_rangeSelection->setEnabled(!m_editor.selection().isEmpty());
    changed();
    return true;
}

QImage PrintDialog::renderSheet(int sheet, int longSidePx)
{
    const QSizeF mm = m_imposition.sizeOf(sheet);
    const double pxPerMm = longSidePx / std::max(1.0, std::max(mm.width(), mm.height()));
    const QString key = m_sheetKey + QLatin1Char('#') + QString::number(sheet) + QLatin1Char('#') + QString::number(longSidePx);
    if (!m_sheetImage.isNull() && m_sheetImage.text(QStringLiteral("key")) == key)
        return m_sheetImage;
    QImage image(std::max(1, int(std::lround(mm.width() * pxPerMm))), std::max(1, int(std::lround(mm.height() * pxPerMm))),
                 QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white);
    {
        QPainter p(&image);
        p.setRenderHint(QPainter::Antialiasing);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        const printdlg::Settings s = fromWidgets();
        m_canvas.setRenderFilter(s.range == printdlg::Range::Selection ? m_editor.selection() : QList<NodeId>());
        output::paintSheet(m_canvas, p, m_imposition, sheet, pxPerMm);
        m_canvas.setRenderFilter({});
    }
    image.setText(QStringLiteral("key"), key);
    m_sheetImage = image;
    return image;
}

void PrintDialog::refreshPreview()
{
    const int count = int(m_imposition.sheets.size());
    m_prev->setEnabled(m_sheet > 0);
    m_next->setEnabled(m_sheet + 1 < count);
    if (count == 0) {
        m_preview->setContent(QImage(), QSizeF(), output::SheetPlan{QSizeF(210, 297), false, 1.0, QPointF(), false, false, false}, 0, false);
        m_previewInfo->setText(tr("Keine Seiten zum Drucken."));
        m_orientation->setItemText(0, tr("Ausrichtung anpassen"));
        return;
    }
    const output::PrintOptions opts = options();
    const QSizeF sheet = m_imposition.sizeOf(m_sheet);
    const QSizeF paper = output::paperForSheet(sheet, paperPortrait(), opts);
    // «Ausrichtung anpassen (Querformat)»: die wirksame Ausrichtung steht in Klammern
    m_orientation->setItemText(0, tr("Ausrichtung anpassen (%1)").arg(output::isLandscape(sheet) ? tr("Querformat") : tr("Hochformat")));
    const output::SheetPlan plan = output::planSheet(sheet, paper, opts);
    double margin = 0.0;
    if (m_outputFile.isEmpty() && !m_info.isNull()) {
        const QMarginsF m = m_printer->pageLayout().minimumMargins();
        margin = std::max({m.left(), m.top(), m.right(), m.bottom()});
    }
    // Auflösung nach der Grösse der Vorschau (scharf auch im grossen Dialog), mindestens 800 Bildpunkte
    const int longSide = std::clamp(int(std::lround(std::max(m_preview->width(), m_preview->height()) * m_preview->devicePixelRatioF())), 800, 2400);
    QImage image = renderSheet(m_sheet, longSide);
    const printdlg::Settings s = fromWidgets();
    if (s.color == 1)
        image = image.convertToFormat(QImage::Format_Grayscale8);
    else if (s.color == 2)
        image = image.convertToFormat(QImage::Format_Mono, Qt::MonoOnly | Qt::ThresholdDither);
    m_preview->setContent(image, sheet, plan, margin, plan.clipped || plan.orientationMismatch || plan.shrunk);
    const QPageSize::PageSizeId id = QPageSize::id(QSizeF(std::min(paper.width(), paper.height()), std::max(paper.width(), paper.height())), QPageSize::Millimeter,
                                                         QPageSize::FuzzyMatch);
    const QString paperName = id != QPageSize::Custom ? QPageSize(id).name()
                                                      : tr("%1 × %2 mm").arg(std::min(paper.width(), paper.height()), 0, 'f', 0).arg(std::max(paper.width(), paper.height()), 0, 'f', 0);
    QString text = tr("%1 %2 · %3 % · Blatt %4 von %5")
                       .arg(paperName, output::isLandscape(paper) ? tr("quer") : tr("hoch"))
                       .arg(int(std::lround(plan.scale * 100.0)))
                       .arg(m_sheet + 1)
                       .arg(count);
    if (plan.clipped)
        text += QLatin1Char('\n') + tr("Die Seite wird abgeschnitten");
    else if (plan.orientationMismatch)
        text += QLatin1Char('\n') + tr("Seite und Papier sind verschieden ausgerichtet");
    else if (plan.shrunk)
        text += QLatin1Char('\n') + tr("Die Seite wird verkleinert");
    m_previewInfo->setText(text);
    const bool bad = plan.clipped || plan.orientationMismatch || plan.shrunk;
    QPalette pal = m_previewInfo->palette();
    pal.setColor(QPalette::WindowText, bad ? (palette().color(QPalette::Window).lightness() < 128 ? QColor(0xff, 0x8a, 0x70) : QColor(0xc0, 0x39, 0x1b))
                                           : palette().color(QPalette::WindowText));
    m_previewInfo->setPalette(pal);
}

void PrintDialog::refreshStyleCombo()
{
    const printdlg::Settings s = fromWidgets();
    m_style->blockSignals(true);
    m_style->clear();
    m_style->addItem(tr("Angepasst (nicht gespeichert)"), QStringLiteral("custom"));
    m_style->addItem(printdlg::standardStyleName(), QStringLiteral("standard"));
    for (const QString& name : printdlg::styleNames())
        m_style->addItem(name, name);
    int at = 0;
    if (printdlg::matchesStyle(s, printdlg::defaults()))
        at = 1;
    else
        for (int i = 2; i < m_style->count(); ++i)
            if (const auto style = printdlg::loadStyle(m_style->itemData(i).toString()); style && printdlg::matchesStyle(s, *style)) {
                at = i;
                break;
            }
    m_style->setCurrentIndex(at);
    m_style->blockSignals(false);
    m_styleDelete->setEnabled(at >= 2);
}

void PrintDialog::saveStyleAs()
{
    bool ok = false;
    const QString name = QInputDialog::getText(this, tr("Druckstil speichern"), tr("Name des Druckstils:"), QLineEdit::Normal, QString(), &ok).trimmed();
    if (!ok || name.isEmpty())
        return;
    if (name == printdlg::standardStyleName() || name == tr("Angepasst (nicht gespeichert)")) {
        QMessageBox::information(this, tr("Druckstil speichern"), tr("Dieser Name ist vergeben. Wählen Sie einen anderen."));
        return;
    }
    printdlg::saveStyle(name, fromWidgets());
    refreshStyleCombo();
}

void PrintDialog::deleteStyle()
{
    const QString key = m_style->currentData().toString();
    if (key == QLatin1String("custom") || key == QLatin1String("standard"))
        return;
    if (QMessageBox::question(this, tr("Druckstil löschen"), tr("Druckstil «%1» löschen?").arg(key)) != QMessageBox::Yes)
        return;
    printdlg::removeStyle(key);
    refreshStyleCombo();
}

void PrintDialog::showPrinterDialog()
{
    syncPrinter();
    QPrintDialog dialog(m_printer.get(), this);
    dialog.setWindowTitle(tr("Druckereinstellungen"));
    if (dialog.exec() != QDialog::Accepted)
        return;
    // Was der Systemdialog zurückgibt, gilt
    m_loading = true;
    const QPageSize size = m_printer->pageLayout().pageSize();
    if (size.isValid() && size.id() != QPageSize::Custom) {
        const int at = m_paper->findData(QString::number(int(size.id())));
        if (at >= 0)
            m_paper->setCurrentIndex(at);
    }
    m_copies->setValue(std::max(1, m_printer->copyCount()));
    m_collate->setChecked(m_printer->collateCopies());
    if (m_duplex->isEnabled())
        m_duplex->setCurrentIndex(m_printer->duplex() == QPrinter::DuplexLongSide ? 1 : m_printer->duplex() == QPrinter::DuplexShortSide ? 2 : 0);
    if (m_printer->colorMode() == QPrinter::GrayScale && m_colorColor->isChecked())
        m_colorGray->setChecked(true);
    m_loading = false;
    changed();
}

void PrintDialog::showFullPreview()
{
    flush();
    syncPrinter();
    const QList<int> list = pages();
    if (list.isEmpty())
        return;
    output::PrintOptions opts = options();
    opts.copies = 1; // die Vorschau zeigt einen Satz
    QPrintPreviewDialog dialog(m_printer.get(), this);
    dialog.setObjectName(QStringLiteral("printPreviewDialog"));
    dialog.setWindowTitle(tr("Druckvorschau"));
    connect(&dialog, &QPrintPreviewDialog::paintRequested, this, [this, list, opts](QPrinter* p) { output::print(m_canvas, *p, list, opts); });
    dialog.exec();
}

bool PrintDialog::printNow(QString* error)
{
    flush();
    const printdlg::Settings s = fromWidgets();
    bool ok = true;
    if (s.range == printdlg::Range::Pages)
        printdlg::parsePages(s.pages, m_editor.document().pageCount(), &ok);
    const QList<int> list = pages();
    if (!ok || list.isEmpty()) {
        if (error)
            *error = tr("Der Druckbereich enthält keine Seite.");
        return false;
    }
    syncPrinter();
    m_printer->setCopyCount(s.copies);
    m_printer->setCollateCopies(s.collate);
    m_printer->setDuplex(s.duplex == 1 ? QPrinter::DuplexLongSide : s.duplex == 2 ? QPrinter::DuplexShortSide : QPrinter::DuplexNone);
    m_printer->setColorMode(s.color == 0 ? QPrinter::Color : QPrinter::GrayScale);
    m_printer->setDocName(m_documentName);
    const output::PrintOptions opts = options();
    QString message;
    bool printed = false;
    {
        busy::Scope busy(tr("Wird gedruckt …"));
        printed = output::print(m_canvas, *m_printer, list, opts, &message);
    }
    if (!printed && error)
        *error = message;
    return printed;
}

void PrintDialog::remember()
{
    printdlg::store(fromWidgets());
    if (m_outputFile.isEmpty() && !m_info.isNull())
        Options::instance().set(QStringLiteral("global/print/printer"), m_info.printerName());
}

} // namespace vek
