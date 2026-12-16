#include "FontInstallDialog.h"

#include "FontMatch.h"
#include "Icons.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDialogButtonBox>
#include <QDir>
#include <QFile>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QProgressDialog>
#include <QProcess>
#include <QPushButton>
#include <QRadioButton>
#include <QRawFont>
#include <QScrollArea>
#include <QSpinBox>
#include <QSplitter>
#include <QTreeWidget>
#include <QVBoxLayout>

#include <cmath>

#ifdef Q_OS_WIN
#include <windows.h>
#include <shellapi.h>
#endif

namespace vek {

using namespace bundledfonts;

namespace {

constexpr int kFamilyRole = Qt::UserRole;        // Index in m_families (nur Familienzeilen)
constexpr int kInstalledRole = Qt::UserRole + 1; // jetzt installiert oder vorhanden
constexpr int kPresentRole = Qt::UserRole + 2;   // ganz anderweitig vorhanden: nicht änderbar
enum Column { ColName, ColFaces, ColLicense, ColStatus };

QString categoryName(const QString& category)
{
    if (category == QLatin1String("san"))
        return FontInstallDialog::tr("Serifenlose Schriften");
    if (category == QLatin1String("ser"))
        return FontInstallDialog::tr("Serifenschriften");
    if (category == QLatin1String("dis"))
        return FontInstallDialog::tr("Titel- und Plakatschriften");
    if (category == QLatin1String("hand"))
        return FontInstallDialog::tr("Handschriften und Pinsel");
    if (category == QLatin1String("tech"))
        return FontInstallDialog::tr("Technisch und Schreibmaschine");
    if (category == QLatin1String("dek"))
        return FontInstallDialog::tr("Dekorative Schriften");
    if (category == QLatin1String("hist"))
        return FontInstallDialog::tr("Historische Schriften");
    return category;
}

QString megabytes(qint64 bytes) { return QLocale().toString(double(bytes) / (1024.0 * 1024.0), 'f', 1) + QStringLiteral(" MB"); }

// Auswahl mit erhöhten Rechten ausführen (Windows: UAC-Abfrage), Exitcode des Hilfsprozesses
int runElevated(const QJsonObject& job, QWidget* parent, QString* error)
{
#ifdef Q_OS_WIN
    const QString path = QDir(QDir::tempPath()).filePath(QStringLiteral("tangenta-fonts-%1.json").arg(QCoreApplication::applicationPid()));
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        *error = file.errorString();
        return -1;
    }
    file.write(QJsonDocument(job).toJson());
    file.close();
    const std::wstring exe = QDir::toNativeSeparators(QCoreApplication::applicationFilePath()).toStdWString();
    const std::wstring params = (QStringLiteral("--apply-fonts \"") + QDir::toNativeSeparators(path) + QLatin1Char('"')).toStdWString();
    SHELLEXECUTEINFOW info{};
    info.cbSize = sizeof(info);
    info.fMask = SEE_MASK_NOCLOSEPROCESS;
    info.hwnd = parent ? reinterpret_cast<HWND>(parent->window()->winId()) : nullptr;
    info.lpVerb = L"runas";
    info.lpFile = exe.c_str();
    info.lpParameters = params.c_str();
    info.nShow = SW_HIDE;
    if (!ShellExecuteExW(&info) || !info.hProcess) {
        QFile::remove(path);
        *error = FontInstallDialog::tr("Für alle Benutzer braucht es Administratorrechte; die Abfrage wurde abgebrochen.");
        return -1;
    }
    while (WaitForSingleObject(info.hProcess, 50) == WAIT_TIMEOUT)
        QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
    DWORD code = 1;
    GetExitCodeProcess(info.hProcess, &code);
    CloseHandle(info.hProcess);
    QFile::remove(path);
    if (code != 0)
        *error = FontInstallDialog::tr("Nicht alle Schriften liessen sich installieren (Protokoll: %1).")
                     .arg(QDir::toNativeSeparators(QDir(QDir::tempPath()).filePath(QStringLiteral("tangenta-fonts.log"))));
    return int(code);
#else
    Q_UNUSED(job)
    Q_UNUSED(parent)
    *error = FontInstallDialog::tr("Für alle Benutzer installieren geht hier nicht.");
    return -1;
#endif
}

} // namespace

bool FontInstallDialog::available() { return !folder().isEmpty(); }

FontInstallDialog::FontInstallDialog(QWidget* parent) : QDialog(parent), m_folder(folder()), m_families(families(m_folder))
{
    setWindowTitle(tr("Schriften installieren"));
    setObjectName(QStringLiteral("fontInstallDialog"));
    setProperty("helpTopic", QStringLiteral("dlg-fonts"));
    resize(1040, 680);
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 16, 16, 12);
    layout->setSpacing(10);

    auto* top = new QHBoxLayout;
    auto* title = new QLabel(tr("Mitgelieferte Schriften"), this);
    QFont tf = title->font();
    tf.setPointSizeF(tf.pointSizeF() * 1.35);
    tf.setBold(true);
    title->setFont(tf);
    top->addWidget(title);
    top->addStretch(1);
    m_search = new QLineEdit(this);
    m_search->setObjectName(QStringLiteral("fontSearch"));
    m_search->setPlaceholderText(tr("Suchen …"));
    m_search->setClearButtonEnabled(true);
    m_search->setMinimumWidth(240);
    m_search->addAction(icon(QStringLiteral("zoom-in")), QLineEdit::LeadingPosition);
    top->addWidget(m_search);
    layout->addLayout(top);

    int faceCount = 0;
    for (const Family& f : std::as_const(m_families))
        faceCount += int(f.faces.size());
    auto* intro = new QLabel(tr("TANGENTA bringt %1 freie Schriftfamilien mit (%2 Schnitte). Installierte Schriften stehen in "
                                "allen Programmen zur Verfügung. Vorlagen, die eine nicht installierte Schrift benutzen, "
                                "zeigt TANGENTA trotzdem richtig an.")
                                 .arg(m_families.size())
                                 .arg(faceCount),
                             this);
    intro->setWordWrap(true);
    QPalette ip = intro->palette();
    ip.setColor(QPalette::WindowText, ip.color(QPalette::PlaceholderText));
    intro->setPalette(ip);
    layout->addWidget(intro);

    auto* split = new QSplitter(Qt::Horizontal, this);
    m_tree = new QTreeWidget(split);
    m_tree->setObjectName(QStringLiteral("fontTree"));
    m_tree->setHeaderLabels({tr("Schrift"), tr("Schnitte"), tr("Lizenz"), tr("Status")});
    m_tree->setRootIsDecorated(true);
    m_tree->setUniformRowHeights(true);
    m_tree->setAlternatingRowColors(true);
    m_tree->header()->setStretchLastSection(true);
    m_tree->header()->setSectionResizeMode(ColName, QHeaderView::Interactive);
    m_tree->setColumnWidth(ColName, 250);
    m_tree->setColumnWidth(ColFaces, 70);
    m_tree->setColumnWidth(ColLicense, 70);

    auto* right = new QWidget(split);
    auto* rl = new QVBoxLayout(right);
    rl->setContentsMargins(12, 0, 0, 0);
    m_previewTitle = new QLabel(right);
    QFont pf = m_previewTitle->font();
    pf.setPointSizeF(pf.pointSizeF() * 1.2);
    pf.setBold(true);
    m_previewTitle->setFont(pf);
    rl->addWidget(m_previewTitle);
    m_previewInfo = new QLabel(right);
    m_previewInfo->setWordWrap(true);
    rl->addWidget(m_previewInfo);
    auto* sampleRow = new QHBoxLayout;
    m_sampleText = new QLineEdit(tr("Zwölf Boxkämpfer jagen Viktor quer über den grossen Sylter Deich"), right);
    m_sampleText->setObjectName(QStringLiteral("fontSampleText"));
    m_sampleText->setToolTip(tr("Probetext der Vorschau"));
    m_sampleText->setCursorPosition(0);
    sampleRow->addWidget(m_sampleText, 1);
    m_sampleSize = new QSpinBox(right);
    m_sampleSize->setRange(8, 120);
    m_sampleSize->setValue(24);
    m_sampleSize->setSuffix(tr(" px"));
    m_sampleSize->setToolTip(tr("Grösse der Vorschau"));
    sampleRow->addWidget(m_sampleSize);
    rl->addLayout(sampleRow);
    auto* scroll = new QScrollArea(right);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::StyledPanel);
    auto* samplesHost = new QWidget(scroll);
    samplesHost->setObjectName(QStringLiteral("fontSamples"));
    samplesHost->setAutoFillBackground(true);
    samplesHost->setBackgroundRole(QPalette::Base);
    m_samples = new QVBoxLayout(samplesHost);
    m_samples->setContentsMargins(12, 10, 12, 10);
    m_samples->setSpacing(4);
    scroll->setWidget(samplesHost);
    rl->addWidget(scroll, 1);
    split->addWidget(m_tree);
    split->addWidget(right);
    split->setStretchFactor(0, 5);
    split->setStretchFactor(1, 4);
    layout->addWidget(split, 1);

    // Schnellwahl, Zielbereich und Zusammenfassung
    auto* quick = new QHBoxLayout;
    auto* all = new QPushButton(tr("Alle"), this);
    all->setObjectName(QStringLiteral("fontsAll"));
    auto* none = new QPushButton(tr("Keine"), this);
    none->setObjectName(QStringLiteral("fontsNone"));
    // Empfohlen: dieselbe Liste wie im Setup (packaging/fonts/fonts-recommended.json)
    auto* recommendedButton = new QPushButton(tr("Empfohlen"), this);
    recommendedButton->setObjectName(QStringLiteral("fontsRecommended"));
    recommendedButton->setToolTip(tr("Rund 30 beliebte Familien aus allen Kategorien"));
    auto* reset = new QPushButton(tr("Wie installiert"), this);
    reset->setToolTip(tr("Haken wieder so setzen, wie die Schriften jetzt installiert sind"));
    quick->addWidget(all);
    quick->addWidget(none);
    quick->addWidget(recommendedButton);
    quick->addWidget(reset);
    quick->addSpacing(24);
    m_allUsers = new QRadioButton(tr("Für alle Benutzer dieses Computers"), this);
    m_allUsers->setObjectName(QStringLiteral("fontsAllUsers"));
    m_onlyMe = new QRadioButton(tr("Nur für mich"), this);
    m_onlyMe->setObjectName(QStringLiteral("fontsOnlyMe"));
#ifdef Q_OS_WIN
    const bool machinePossible = true;
#else
    const bool machinePossible = !qEnvironmentVariableIsEmpty("TANGENTA_FONTS_TEST_ROOT");
#endif
    m_allUsers->setVisible(machinePossible);
    if (machinePossible && !canInstallForAllUsers())
        m_allUsers->setToolTip(tr("Windows fragt nach Administratorrechten"));
    (machinePossible ? m_allUsers : m_onlyMe)->setChecked(true);
    quick->addWidget(m_allUsers);
    quick->addWidget(m_onlyMe);
    quick->addStretch(1);
    layout->addLayout(quick);

    auto* bottom = new QHBoxLayout;
    m_summary = new QLabel(this);
    m_summary->setObjectName(QStringLiteral("fontsSummary"));
    bottom->addWidget(m_summary, 1);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    m_apply = buttons->button(QDialogButtonBox::Ok);
    m_apply->setText(tr("Übernehmen"));
    bottom->addWidget(buttons);
    layout->addLayout(bottom);

    fill();
    connect(m_tree, &QTreeWidget::itemChanged, this, [this](QTreeWidgetItem*, int column) {
        if (!m_filling && column == ColName)
            updateStatus();
    });
    connect(m_tree, &QTreeWidget::currentItemChanged, this, [this] { showPreview(); });
    connect(m_search, &QLineEdit::textChanged, this, &FontInstallDialog::filter);
    connect(m_sampleText, &QLineEdit::textChanged, this, [this] { showPreview(); });
    connect(m_sampleSize, &QSpinBox::valueChanged, this, [this] { showPreview(); });
    connect(all, &QPushButton::clicked, this, [this] { setAll(true); });
    connect(none, &QPushButton::clicked, this, [this] { setAll(false); });
    connect(recommendedButton, &QPushButton::clicked, this, [this] { setRecommended(); });
    connect(reset, &QPushButton::clicked, this, [this] { fill(); });
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(buttons, &QDialogButtonBox::accepted, this, [this] {
        if (applySelection(true))
            accept();
    });
    if (m_tree->topLevelItemCount() > 0 && m_tree->topLevelItem(0)->childCount() > 0)
        m_tree->setCurrentItem(m_tree->topLevelItem(0)->child(0));
}

void FontInstallDialog::fill()
{
    m_filling = true;
    refresh();
    const QString current = m_tree->currentItem() ? m_tree->currentItem()->text(ColName) : QString();
    m_tree->clear();
    // Noch nie gewählt und nichts installiert (frisch aus dem Setup): alles vorschlagen wie bisher FONTS=All
    bool anyInstalled = false;
    for (const Family& f : std::as_const(m_families))
        for (const Face& face : f.faces)
            anyInstalled = anyInstalled || state(face).state == State::Installed;
    const bool proposeAll = !anyInstalled && !chosen(Scope::Machine) && !chosen(Scope::User);
    QHash<QString, QTreeWidgetItem*> categoryItems;
    for (int i = 0; i < m_families.size(); ++i) {
        const Family& f = m_families.at(i);
        QTreeWidgetItem* parent = categoryItems.value(f.category);
        if (!parent) {
            parent = new QTreeWidgetItem(m_tree, {categoryName(f.category)});
            parent->setFlags(parent->flags() | Qt::ItemIsUserCheckable | Qt::ItemIsAutoTristate);
            parent->setCheckState(ColName, Qt::Unchecked);
            QFont bold = parent->font(ColName);
            bold.setBold(true);
            parent->setFont(ColName, bold);
            categoryItems.insert(f.category, parent);
        }
        int present = 0, installed = 0, machine = 0;
        for (const Face& face : f.faces) {
            const FaceState s = state(face);
            if (s.state == State::Present)
                ++present;
            else if (s.state == State::Installed) {
                ++installed;
                if (s.scope == Scope::Machine)
                    ++machine;
            }
        }
        auto* item = new QTreeWidgetItem(parent, {f.name, QString::number(f.faces.size()), f.license});
        item->setData(ColName, kFamilyRole, i);
        const bool isInstalled = present + installed > 0;
        const bool onlyPresent = present == f.faces.size();
        item->setData(ColName, kInstalledRole, isInstalled);
        item->setData(ColName, kPresentRole, onlyPresent);
        item->setFlags((item->flags() | Qt::ItemIsUserCheckable) & ~Qt::ItemIsAutoTristate);
        if (onlyPresent)
            item->setFlags(item->flags() & ~Qt::ItemIsUserCheckable);
        item->setCheckState(ColName, isInstalled || proposeAll ? Qt::Checked : Qt::Unchecked);
        QString status;
        if (onlyPresent)
            status = tr("bereits im System");
        else if (installed > 0)
            status = machine > 0 ? tr("installiert (alle Benutzer)") : tr("installiert (nur für mich)");
        else if (present > 0)
            status = tr("teilweise im System");
        else
            status = tr("nicht installiert");
        item->setData(ColStatus, Qt::UserRole, status);
        item->setToolTip(ColName, tr("%1 · %2 · %3").arg(categoryName(f.category), f.license, megabytes(f.bytes)));
        if (f.name == current)
            m_tree->setCurrentItem(item);
    }
    m_filling = false;
    updateStatus();
}

QTreeWidgetItem* FontInstallDialog::familyItem(const QString& family) const
{
    for (int c = 0; c < m_tree->topLevelItemCount(); ++c) {
        QTreeWidgetItem* cat = m_tree->topLevelItem(c);
        for (int i = 0; i < cat->childCount(); ++i)
            if (cat->child(i)->text(ColName) == family)
                return cat->child(i);
    }
    return nullptr;
}

bool FontInstallDialog::wanted(const QTreeWidgetItem* item) const { return item->checkState(ColName) == Qt::Checked; }

void FontInstallDialog::setAll(bool checked)
{
    m_filling = true;
    for (int c = 0; c < m_tree->topLevelItemCount(); ++c) {
        QTreeWidgetItem* cat = m_tree->topLevelItem(c);
        for (int i = 0; i < cat->childCount(); ++i)
            if (cat->child(i)->flags() & Qt::ItemIsUserCheckable)
                cat->child(i)->setCheckState(ColName, checked ? Qt::Checked : Qt::Unchecked);
    }
    m_filling = false;
    updateStatus();
}

void FontInstallDialog::setRecommended()
{
    const QStringList names = recommended();
    m_filling = true;
    for (int c = 0; c < m_tree->topLevelItemCount(); ++c) {
        QTreeWidgetItem* cat = m_tree->topLevelItem(c);
        for (int i = 0; i < cat->childCount(); ++i)
            if (cat->child(i)->flags() & Qt::ItemIsUserCheckable)
                cat->child(i)->setCheckState(ColName, names.contains(cat->child(i)->text(ColName), Qt::CaseInsensitive) ? Qt::Checked : Qt::Unchecked);
    }
    m_filling = false;
    updateStatus();
}

void FontInstallDialog::showSetupHint(QWidget* parent)
{
    // Windows-Setup ab 0.95: die Schriften liegen nicht mehr im Programmordner, das Setup installiert und entfernt sie
    QMessageBox box(QMessageBox::Information, tr("Schriften installieren"),
                    tr("Die mitgelieferten Schriften installiert und entfernt das Setup von TANGENTA.\n\n"
                       "Öffnen Sie Einstellungen › Apps › TANGENTA › Ändern und wählen Sie im Register «Fonts», welche Schriften "
                       "Windows für alle Programme bereitstellt."),
                    QMessageBox::Close, parent);
    QPushButton* open = nullptr;
    const QString setup = setupProgram();
    if (!setup.isEmpty())
        open = box.addButton(tr("Setup öffnen"), QMessageBox::AcceptRole);
    box.exec();
    if (open && box.clickedButton() == open)
        QProcess::startDetached(setup, {QStringLiteral("--modify")});
}

QString FontInstallDialog::setupProgram()
{
#ifdef Q_OS_WIN
    // Vom Setup abgelegt (Zwischenspeicher für «Ändern» in «Apps»)
    const QDir cache(qEnvironmentVariable("ProgramData", QStringLiteral("C:/ProgramData")) + QStringLiteral("/TANGENTA-Setup"));
    const QStringList found = cache.entryList({QStringLiteral("TANGENTA-*-setup.exe")}, QDir::Files, QDir::Time);
    if (!found.isEmpty())
        return cache.filePath(found.first());
#endif
    return {};
}

bool FontInstallDialog::forAllUsers() const { return m_allUsers->isVisible() ? m_allUsers->isChecked() : false; }

void FontInstallDialog::setForAllUsers(bool on) { (on ? m_allUsers : m_onlyMe)->setChecked(true); }

QString FontInstallDialog::summaryText() const { return m_summary->text(); }

void FontInstallDialog::updateStatus()
{
    int add = 0, drop = 0;
    qint64 bytes = 0;
    const QColor addColor(30, 120, 50), dropColor(180, 60, 40);
    m_filling = true;
    for (int c = 0; c < m_tree->topLevelItemCount(); ++c) {
        QTreeWidgetItem* cat = m_tree->topLevelItem(c);
        for (int i = 0; i < cat->childCount(); ++i) {
            QTreeWidgetItem* item = cat->child(i);
            const bool installed = item->data(ColName, kInstalledRole).toBool();
            const bool want = wanted(item);
            QString status = item->data(ColStatus, Qt::UserRole).toString();
            QColor color = palette().color(QPalette::Text);
            if (want && !installed) {
                ++add;
                bytes += m_families.at(item->data(ColName, kFamilyRole).toInt()).bytes;
                status = tr("wird installiert");
                color = addColor;
            } else if (!want && installed && !item->data(ColName, kPresentRole).toBool()) {
                ++drop;
                status = tr("wird entfernt");
                color = dropColor;
            }
            item->setText(ColStatus, status);
            item->setForeground(ColStatus, color);
        }
        // Kategorie: Anzahl gewählter Familien
        int on = 0;
        for (int i = 0; i < cat->childCount(); ++i)
            on += wanted(cat->child(i)) ? 1 : 0;
        cat->setText(ColStatus, tr("%1 von %2 gewählt").arg(on).arg(cat->childCount()));
    }
    m_filling = false;
    QStringList parts;
    if (add > 0)
        parts << tr("%n Familie(n) installieren (%1)", nullptr, add).arg(megabytes(bytes));
    if (drop > 0)
        parts << tr("%n Familie(n) entfernen", nullptr, drop);
    m_summary->setText(parts.isEmpty() ? tr("Keine Änderungen") : parts.join(QStringLiteral(" · ")));
}

void FontInstallDialog::filter(const QString& text)
{
    const QString needle = text.trimmed();
    for (int c = 0; c < m_tree->topLevelItemCount(); ++c) {
        QTreeWidgetItem* cat = m_tree->topLevelItem(c);
        const bool categoryHit = cat->text(ColName).contains(needle, Qt::CaseInsensitive);
        int visible = 0;
        for (int i = 0; i < cat->childCount(); ++i) {
            QTreeWidgetItem* item = cat->child(i);
            const bool hit = needle.isEmpty() || categoryHit || item->text(ColName).contains(needle, Qt::CaseInsensitive)
                             || item->text(ColLicense).contains(needle, Qt::CaseInsensitive);
            item->setHidden(!hit);
            visible += hit ? 1 : 0;
        }
        cat->setHidden(visible == 0);
        cat->setExpanded(!needle.isEmpty() && visible > 0);
    }
}

QPixmap FontInstallDialog::sample(const QString& path, const QString& text, int pixelSize, const QColor& color, qreal dpr)
{
    QRawFont raw(path, pixelSize * dpr);
    if (!raw.isValid() || text.isEmpty())
        return {};
    const QList<quint32> glyphs = raw.glyphIndexesForString(text);
    const QList<QPointF> advances = raw.advancesForGlyphIndexes(glyphs, QRawFont::KernedAdvances);
    QPainterPath outline;
    qreal x = 2 * dpr;
    for (qsizetype i = 0; i < glyphs.size(); ++i) {
        outline.addPath(raw.pathForGlyph(glyphs.at(i)).translated(x, raw.ascent() + 2 * dpr));
        x += advances.value(i).x();
    }
    const int width = std::max(1, int(std::ceil(x + 2 * dpr)));
    const int height = std::max(1, int(std::ceil(raw.ascent() + raw.descent() + 4 * dpr)));
    QPixmap pm(width, height);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillPath(outline, color);
    p.end();
    pm.setDevicePixelRatio(dpr);
    return pm;
}

void FontInstallDialog::showPreview()
{
    while (QLayoutItem* old = m_samples->takeAt(0)) {
        delete old->widget();
        delete old;
    }
    QTreeWidgetItem* item = m_tree->currentItem();
    if (!item || !item->data(ColName, kFamilyRole).isValid()) {
        m_previewTitle->setText(item ? item->text(ColName) : QString());
        m_previewInfo->setText(item ? tr("%n Familie(n)", nullptr, item->childCount()) : QString());
        m_samples->addStretch(1);
        return;
    }
    const Family& f = m_families.at(item->data(ColName, kFamilyRole).toInt());
    m_previewTitle->setText(f.name);
    m_previewInfo->setText(tr("%1 · Lizenz %2 · %n Schnitt(e) · %3", nullptr, int(f.faces.size()))
                               .arg(categoryName(f.category), f.license, megabytes(f.bytes)));
    const QString text = m_sampleText->text().isEmpty() ? f.name : m_sampleText->text();
    const qreal dpr = devicePixelRatioF();
    const QColor ink = palette().color(QPalette::Text);
    for (const Face& face : f.faces) {
        auto* name = new QLabel(face.label.isEmpty() ? face.style : face.label, m_samples->parentWidget());
        QPalette np = name->palette();
        np.setColor(QPalette::WindowText, np.color(QPalette::PlaceholderText));
        name->setPalette(np);
        m_samples->addWidget(name);
        auto* probe = new QLabel(m_samples->parentWidget());
        probe->setObjectName(QStringLiteral("fontSample"));
        probe->setPixmap(sample(QDir(m_folder).filePath(face.file), text, m_sampleSize->value(), ink, dpr));
        probe->setToolTip(face.fullName);
        m_samples->addWidget(probe);
    }
    m_samples->addStretch(1);
}

bool FontInstallDialog::applySelection(bool showMessages)
{
    const Scope target = forAllUsers() ? Scope::Machine : Scope::User;
    QList<Face> install;
    QList<Face> remove[2];
    for (int c = 0; c < m_tree->topLevelItemCount(); ++c) {
        QTreeWidgetItem* cat = m_tree->topLevelItem(c);
        for (int i = 0; i < cat->childCount(); ++i) {
            QTreeWidgetItem* item = cat->child(i);
            const Family& f = m_families.at(item->data(ColName, kFamilyRole).toInt());
            const bool want = wanted(item);
            for (const Face& face : f.faces) {
                const FaceState s = state(face);
                if (want && s.state == State::Missing)
                    install << face;
                else if (!want && s.state == State::Installed)
                    remove[s.scope == Scope::Machine ? 0 : 1] << face;
            }
        }
    }
    QStringList errors;
    QApplication::setOverrideCursor(Qt::WaitCursor);
    for (Scope scope : {Scope::Machine, Scope::User}) {
        const QList<Face> add = scope == target ? install : QList<Face>();
        const QList<Face>& drop = remove[scope == Scope::Machine ? 0 : 1];
        // Auch ohne Änderung die Wahl festhalten (FONTS=Default installiert danach nichts mehr)
        if (add.isEmpty() && drop.isEmpty() && scope != target)
            continue;
        if (scope == Scope::Machine && !canInstallForAllUsers()) {
            if (add.isEmpty() && drop.isEmpty())
                continue;
            QJsonObject job{{QStringLiteral("scope"), QStringLiteral("machine")}};
            QJsonArray a, d;
            for (const Face& face : add)
                a << face.fullName;
            for (const Face& face : drop)
                d << face.fullName;
            job.insert(QStringLiteral("install"), a);
            job.insert(QStringLiteral("remove"), d);
            QString error;
            QApplication::restoreOverrideCursor();
            {
                // Windows installiert im erhöhten Hilfsprozess; hier nur «läuft»
                QProgressDialog busy(tr("Windows installiert die Schriften …"), QString(), 0, 0, this);
                busy.setWindowModality(Qt::WindowModal);
                busy.setMinimumDuration(0);
                busy.show();
                runElevated(job, this, &error);
            }
            QApplication::setOverrideCursor(Qt::WaitCursor);
            if (!error.isEmpty())
                errors << error;
            continue;
        }
        QProgressDialog progress(tr("Windows installiert die Schriften …"), QString(), 0, int(add.size()), this);
        progress.setWindowModality(Qt::WindowModal);
        progress.setMinimumDuration(500);
        errors += bundledfonts::apply(add, drop, scope, m_folder, [&progress](int done, int total) {
                      progress.setMaximum(total);
                      progress.setValue(done);
                      QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
                  }).errors;
    }
    refresh();
    // Das laufende TANGENTA sieht neu installierte Schriften sofort
    fontmatch::reloadInstalledFonts();
    QApplication::restoreOverrideCursor();
    fill();
    if (!errors.isEmpty()) {
        if (showMessages) {
            QStringList shown = errors.mid(0, 12);
            if (errors.size() > shown.size())
                shown << tr("… und %n weitere", nullptr, int(errors.size() - shown.size()));
            QMessageBox::warning(this, tr("Schriften installieren"), shown.join(QLatin1Char('\n')));
        }
        return false;
    }
    return true;
}

} // namespace vek
