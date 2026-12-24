#include "SimpleDownload.h"
#include "TrFallback.h"

#include "SimpleWidgets.h"

#include "Canvas.h"
#include "Editor.h"
#include "Icons.h"
#include "Imposition.h"
#include "Options.h"
#include "Output.h"
#include "PageFormats.h"
#include "PdfExport.h"
#include "Theme.h"

#include <QButtonGroup>
#include <QCoreApplication>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QScreen>
#include <QSettings>
#include <QVBoxLayout>

#include <algorithm>

namespace vek {

namespace download {

namespace {

PathProvider& pathProvider()
{
    static PathProvider provider;
    return provider;
}

QString tr(const char* text)
{
    return translateIn({"vek::DownloadPanel", "vek::download"}, text);
}

} // namespace

QList<Purpose> purposes()
{
    return {Purpose::PrintPdf, Purpose::SendPdf, Purpose::Png, Purpose::Jpg, Purpose::Svg};
}

QString title(Purpose purpose)
{
    switch (purpose) {
    case Purpose::PrintPdf: return tr("PDF für die Druckerei");
    case Purpose::SendPdf: return tr("PDF zum Verschicken");
    case Purpose::Png: return tr("Bild PNG");
    case Purpose::Jpg: return tr("Bild JPG");
    case Purpose::Svg: return tr("SVG");
    }
    return {};
}

QString description(Purpose purpose)
{
    switch (purpose) {
    case Purpose::PrintPdf: return tr("Endformat mit %1 mm Anschnitt, fehlender Anschnitt gespiegelt, Voreinstellung Druckvorstufe (CMYK)")
                                .arg(pageformat::number(printBleed()));
    case Purpose::SendPdf: return tr("Klein, Schriften eingebettet, Text durchsuchbar");
    case Purpose::Png: return tr("Für Bildschirm und Web, je Seite ein Bild");
    case Purpose::Jpg: return tr("Für Fotos und Mail, klein, je Seite ein Bild");
    case Purpose::Svg: return tr("Vektorgrafik fürs Web, je Seite eine Datei");
    }
    return {};
}

QString suffix(Purpose purpose)
{
    switch (purpose) {
    case Purpose::PrintPdf:
    case Purpose::SendPdf: return QStringLiteral("pdf");
    case Purpose::Png: return QStringLiteral("png");
    case Purpose::Jpg: return QStringLiteral("jpg");
    case Purpose::Svg: return QStringLiteral("svg");
    }
    return QStringLiteral("pdf");
}

QString iconName(Purpose purpose)
{
    switch (purpose) {
    case Purpose::PrintPdf: return QStringLiteral("doc-imposition");
    case Purpose::SendPdf: return QStringLiteral("doc-pdf");
    case Purpose::Png:
    case Purpose::Jpg: return QStringLiteral("doc-export");
    case Purpose::Svg: return QStringLiteral("doc-html");
    }
    return {};
}

QString fileFilter(Purpose purpose)
{
    switch (purpose) {
    case Purpose::PrintPdf:
    case Purpose::SendPdf: return tr("PDF (*.pdf)");
    case Purpose::Png: return tr("PNG-Bild (*.png)");
    case Purpose::Jpg: return tr("JPG-Bild (*.jpg *.jpeg)");
    case Purpose::Svg: return tr("SVG (*.svg)");
    }
    return {};
}

double printBleed()
{
    const double bleed = Options::instance().number(QStringLiteral("doc/page/bleed"));
    return bleed > 0.0 ? bleed : 3.0;
}

impose::Settings printImposition(double bleed)
{
    impose::Settings s;
    s.layout = impose::Layout::PrintReady;
    s.bleed = bleed;
    s.mirrorBleed = true; // «Fehlenden Anschnitt ergänzen»
    s.cropMarks = false;  // Online-Druckereien wollen das nackte Blatt
    s.foldMarks = false;
    s.info = false;
    s.margin = 0.0;
    s.scale = 1.0;
    return s;
}

PdfSettings pdfSettings(Purpose purpose, const QList<int>& pages, int pageCount)
{
    PdfSettings s;
    if (purpose == Purpose::PrintPdf) {
        s = PdfSettings::preset(PdfSettings::builtinPresets().value(0)); // Druckvorstufe
    } else {
        // Zum Verschicken: klein, Schriften eingebettet (Teilmenge), Text bleibt Text
        s.colors = PdfSettings::Colors::Rgb;
        s.compression = PdfSettings::Compression::Jpeg;
        s.jpegQuality = 80;
        s.downsampleColor = s.downsampleGray = true;
        s.colorDpi = s.grayDpi = 150;
        s.embedFonts = true;
        s.subsetFonts = true;
        s.textAsCurves = false;
        s.compressText = true;
        s.fastWebView = true;
    }
    // Seiten: alle oder die gewählten
    if (pages.size() < pageCount) {
        QStringList numbers;
        for (int p : pages)
            numbers << QString::number(p + 1);
        s.range = PdfSettings::Range::Pages;
        s.pages = numbers.join(QLatin1Char(','));
    } else {
        s.range = PdfSettings::Range::Document;
    }
    s.preflightIgnore = true;
    return s;
}

double imageDpi(const Canvas& canvas, int page)
{
    // Papier: 150 dpi (Bildschirm, Mail); Bildschirmformate genau in ihren Pixeln
    return pageformat::exportDpi(canvas.editor().document().page(page).size(), 150.0);
}

QStringList pageFiles(const QString& path, const QList<int>& pages)
{
    if (pages.size() <= 1)
        return {path};
    const QFileInfo info(path);
    QStringList out;
    for (int p : pages)
        out << info.absoluteDir().filePath(QStringLiteral("%1-%2.%3").arg(info.completeBaseName()).arg(p + 1).arg(info.suffix()));
    return out;
}

bool write(const Canvas& canvas, Purpose purpose, const QList<int>& pages, const QString& path, const QString& title,
           QStringList* written, QString* error, QStringList* notes)
{
    const Document& doc = canvas.editor().document();
    if (pages.isEmpty() || path.isEmpty()) {
        if (error)
            *error = tr("Keine Seiten gewählt.");
        return false;
    }
    // Etikettendokument: das PDF zum Drucken sind die Bögen (Füllen und Startplatz beachtet)
    if ((purpose == Purpose::PrintPdf || purpose == Purpose::SendPdf) && output::labelModeActive()) {
        if (!output::writeSheetsPdf(canvas, output::impose(canvas, pages), path, error))
            return false;
        if (written)
            *written << path;
        return true;
    }
    switch (purpose) {
    case Purpose::PrintPdf: {
        // Ausschiessen › Für den Druck vorbereiten, je Seite ein Blatt mit TrimBox und BleedBox
        const impose::Result result = impose::arrange(printImposition(printBleed()), int(pages.size()), doc.page(pages.first()).size());
        if (!result.ok()) {
            if (error)
                *error = result.error;
            return false;
        }
        QStringList names;
        for (int p : pages)
            names << canvas.pageTitle(p);
        if (!pdfexport::exportImposedPdf(canvas, path, result, pages, title, names, pdfSettings(purpose, pages, doc.pageCount()), error, notes))
            return false;
        if (written)
            *written << path;
        return true;
    }
    case Purpose::SendPdf:
        if (!pdfexport::exportPdf(canvas, path, pdfSettings(purpose, pages, doc.pageCount()), error, notes))
            return false;
        if (written)
            *written << path;
        return true;
    case Purpose::Png:
    case Purpose::Jpg:
    case Purpose::Svg: {
        const QStringList files = pageFiles(path, pages);
        for (int i = 0; i < pages.size(); ++i) {
            output::ExportOptions o;
            o.page = pages[i];
            o.dpi = imageDpi(canvas, pages[i]);
            o.quality = 90;
            const bool ok = purpose == Purpose::Svg ? output::exportSvg(canvas, files[i], o, error) : output::exportImage(canvas, files[i], o, error);
            if (!ok)
                return false;
            if (written)
                *written << files[i];
        }
        return true;
    }
    }
    return false;
}

void setPathProvider(PathProvider provider)
{
    pathProvider() = std::move(provider);
}

QString askPath(QWidget* parent, Purpose purpose, const QString& suggestion)
{
    if (pathProvider())
        return pathProvider()(parent, purpose, suggestion);
    QString path = QFileDialog::getSaveFileName(parent, title(purpose), suggestion, fileFilter(purpose));
    if (!path.isEmpty() && QFileInfo(path).suffix().isEmpty())
        path += QLatin1Char('.') + suffix(purpose);
    return path;
}

} // namespace download

// --- Aufklapper ---------------------------------------------------------------------------------------------------

DownloadPanel::DownloadPanel(int pageCount, int currentPage, QWidget* parent)
    : QFrame(parent, Qt::Popup), m_pageCount(std::max(1, pageCount))
{
    setObjectName(QStringLiteral("simpleDownloadPanel"));
    setAttribute(Qt::WA_DeleteOnClose);
    setProperty("helpTopic", QStringLiteral("simple-download"));
    static const QString kSheet = QStringLiteral(R"(
        QFrame#simpleDownloadPanel { background: @menu; border: 1px solid @menuBorder; border-radius: 6px; }
        QFrame#simpleDownloadPanel QLabel#downloadHint { color: @mutedText; }
        QFrame#simpleDownloadPanel QLabel#downloadProblem { color: @error; }
        QFrame#simpleDownloadPanel QRadioButton[purpose="true"] { font-weight: 600; padding-top: 4px; }
        QFrame#simpleDownloadPanel QPushButton#downloadGo { background: @accent; color: #ffffff; border: 1px solid @accent;
            border-radius: 5px; padding: 6px 16px; font-weight: 600; }
        QFrame#simpleDownloadPanel QPushButton#downloadGo:disabled { background: @barSeparator; border-color: @barSeparator; color: @disabledText; }
        QFrame#simpleDownloadPanel QPushButton#downloadCheck { color: @blue; background: transparent; border: none; padding: 2px 4px; text-align: left; }
        QFrame#simpleDownloadPanel QPushButton#downloadCheck:hover { text-decoration: underline; }
    )");
    theme::bind(this, [this] { setStyleSheet(theme::css(kSheet) + simplestyle::radioSheet()); });

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(14, 12, 14, 14);
    layout->setSpacing(2);
    auto* heading = new QLabel(tr("Herunterladen"), this);
    QFont big = heading->font();
    big.setPointSizeF(big.pointSizeF() * 1.15);
    big.setWeight(QFont::DemiBold);
    heading->setFont(big);
    layout->addWidget(heading);
    layout->addSpacing(4);

    m_purposes = new QButtonGroup(this);
    for (download::Purpose p : download::purposes()) {
        auto* b = new QRadioButton(download::title(p), this);
        b->setObjectName(QStringLiteral("purpose%1").arg(int(p)));
        b->setProperty("purpose", true);
        b->setIcon(icon(download::iconName(p)));
        b->setIconSize(QSize(18, 18));
        m_purposes->addButton(b, int(p));
        layout->addWidget(b);
        auto* hint = new QLabel(download::description(p), this);
        hint->setObjectName(QStringLiteral("downloadHint"));
        hint->setWordWrap(true);
        hint->setIndent(26);
        layout->addWidget(hint);
        if (p == download::Purpose::PrintPdf) {
            // Prüfen vor dem Druck (Teil C): «Herunterladen» prüft von selbst, hier geht es auch vorher
            m_check = new QPushButton(icon(QStringLiteral("print-check")), tr("Vor dem Druck prüfen …"), this);
            m_check->setObjectName(QStringLiteral("downloadCheck"));
            m_check->setCursor(Qt::PointingHandCursor);
            m_check->setToolTip(tr("Ränder, Anschnitt, Bilder, Platzhalter und Schrift prüfen, mit «Gehe zu» und «Beheben». "
                                   "«Herunterladen» prüft das auch von selbst."));
            auto* row = new QHBoxLayout;
            row->setContentsMargins(22, 0, 0, 2);
            row->addWidget(m_check);
            row->addStretch(1);
            layout->addLayout(row);
        }
    }
    layout->addSpacing(8);

    // Seiten: alle oder eine Auswahl wie «1-3, 5»
    auto* pagesRow = new QHBoxLayout;
    pagesRow->setSpacing(8);
    pagesRow->addWidget(new QLabel(tr("Seiten:"), this));
    m_all = new QRadioButton(tr("Alle (%1)").arg(m_pageCount), this);
    m_all->setObjectName(QStringLiteral("downloadAllPages"));
    m_some = new QRadioButton(tr("Nur"), this);
    m_some->setObjectName(QStringLiteral("downloadSomePages"));
    auto* pageChoice = new QButtonGroup(this);
    pageChoice->addButton(m_all);
    pageChoice->addButton(m_some);
    m_pages = new QLineEdit(QString::number(std::clamp(currentPage, 0, m_pageCount - 1) + 1), this);
    m_pages->setObjectName(QStringLiteral("downloadPages"));
    m_pages->setPlaceholderText(tr("z. B. 1-3, 5"));
    m_pages->setToolTip(tr("Seitennummern, z. B. 1-3, 5"));
    m_pages->setMaximumWidth(110);
    m_all->setChecked(true);
    pagesRow->addWidget(m_all);
    pagesRow->addWidget(m_some);
    pagesRow->addWidget(m_pages);
    pagesRow->addStretch(1);
    layout->addLayout(pagesRow);
    m_problem = new QLabel(this);
    m_problem->setObjectName(QStringLiteral("downloadProblem"));
    m_problem->hide();
    layout->addWidget(m_problem);
    layout->addSpacing(8);

    m_go = new QPushButton(icon(QStringLiteral("download")), tr("Herunterladen"), this);
    m_go->setObjectName(QStringLiteral("downloadGo"));
    m_go->setDefault(true);
    layout->addWidget(m_go);

    const int last = QSettings().value(QStringLiteral("simple/downloadPurpose"), int(download::Purpose::PrintPdf)).toInt();
    setPurpose(download::Purpose(std::clamp(last, 0, int(download::Purpose::Svg))));
    connect(m_pages, &QLineEdit::textEdited, this, [this] {
        m_some->setChecked(true);
        updateState();
    });
    connect(pageChoice, &QButtonGroup::buttonClicked, this, [this] { updateState(); });
    connect(m_check, &QPushButton::clicked, this, [this] {
        const QList<int> chosen = pages();
        if (chosen.isEmpty())
            return;
        close();
        emit checkRequested(chosen);
    });
    connect(m_go, &QPushButton::clicked, this, [this] {
        const QList<int> chosen = pages();
        if (chosen.isEmpty())
            return;
        QSettings().setValue(QStringLiteral("simple/downloadPurpose"), int(purpose()));
        const download::Purpose p = purpose();
        close();
        emit downloadRequested(p, chosen);
    });
    updateState();
    setMinimumWidth(360);
}

download::Purpose DownloadPanel::purpose() const
{
    return download::Purpose(std::max(0, m_purposes->checkedId()));
}

void DownloadPanel::setPurpose(download::Purpose purpose)
{
    if (QAbstractButton* b = m_purposes->button(int(purpose)))
        b->setChecked(true);
}

QAbstractButton* DownloadPanel::purposeButton(download::Purpose purpose) const
{
    return m_purposes->button(int(purpose));
}

QList<int> DownloadPanel::pages() const
{
    if (m_all->isChecked()) {
        QList<int> all;
        for (int i = 0; i < m_pageCount; ++i)
            all << i;
        return all;
    }
    QList<int> chosen = parsePageList(m_pages->text(), m_pageCount);
    std::sort(chosen.begin(), chosen.end());
    return chosen;
}

void DownloadPanel::setPagesText(const QString& text)
{
    m_pages->setText(text);
    (text.trimmed().isEmpty() ? m_all : m_some)->setChecked(true);
    updateState();
}

void DownloadPanel::updateState()
{
    const bool ok = !pages().isEmpty();
    m_problem->setText(ok ? QString() : tr("Bitte Seiten angeben, z. B. 1-3"));
    m_problem->setVisible(!ok);
    m_go->setEnabled(ok);
    m_check->setEnabled(ok);
}

void DownloadPanel::popup(QWidget* anchor)
{
    adjustSize();
    QPoint pos = anchor->mapToGlobal(QPoint(anchor->width() - width(), anchor->height() + 4));
    if (const QScreen* screen = anchor->screen()) {
        const QRect avail = screen->availableGeometry();
        pos.setX(std::clamp(pos.x(), avail.left(), std::max(avail.left(), avail.right() - width())));
        pos.setY(std::min(pos.y(), std::max(avail.top(), avail.bottom() - height())));
    }
    move(pos);
    show();
    m_go->setFocus();
}

} // namespace vek
