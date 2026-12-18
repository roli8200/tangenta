#include "SetupWindow.h"

#include "BundledFontIndex.h"
#include "DirectMlDownload.h"
#include "SetupSystem.h"
#include "SetupTexts.h"

#include <QApplication>
#include <QCheckBox>
#include <QCloseEvent>
#include <QDesktopServices>
#include <QEventLoop>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QGraphicsDropShadowEffect>
#include <QFontDatabase>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QProcess>
#include <QProgressBar>
#include <QPushButton>
#include <QRegularExpression>
#include <QScrollBar>
#include <QStyle>
#include <QStyleFactory>
#include <QStackedWidget>
#include <QTabWidget>
#include <QTextBrowser>
#include <QTimer>
#include <QTreeWidget>
#include <QUrl>
#include <QVBoxLayout>

#include <algorithm>

namespace vek::setup {

namespace {

// Farben der Marke (resources/brand): Tinte, Verlauf Rot → Orange
const QColor kInk(0x15, 0x19, 0x1e);
const QColor kText(0x23, 0x27, 0x2d);
const QColor kMuted(0x5f, 0x67, 0x72);
const QColor kLine(0xe3, 0xe6, 0xea);
const QColor kAccent(0xe0, 0x4a, 0x2c);
const QColor kAccentFrom(0xd6, 0x26, 0x24);
const QColor kAccentTo(0xff, 0x8c, 0x42);
const QColor kTint(0xff, 0xf4, 0xef);

constexpr int kMargin = 32;
constexpr int kFamilyRole = Qt::UserRole + 1;

QString setupStyleSheet()
{
    // Ruhig und weiss (ROKA 15.12.2026): weisser Grund überall, dünne Trennlinien statt Farbflächen; Knöpfe einheitlich
    // 38 px hoch, Hauptknopf im Markenverlauf, Abbrechen zurückhaltend; kleine Knöpfe 30 px im selben Stil
    return QStringLiteral(R"(
QWidget#setupRoot { background: #ffffff; }
QWidget { color: #23272d; }
QLabel#setupTitle { font-size: 17px; font-weight: 600; color: #15191e; }
QLabel#finishTitle { font-size: 22px; font-weight: 600; color: #15191e; }
QLabel[muted="true"] { color: #5f6772; }
QLabel#setupVersion { color: #8a929c; font-size: 12px; }
QLabel#dryRun { color: #b2381f; font-size: 11px; }
QLabel#slideCaption { color: #3b424b; font-size: 13px; }
QLabel#percent { color: #5f6772; font-size: 12px; }
QWidget#bottomBar { background: #ffffff; border-top: 1px solid #eceef1; }
QPushButton { background: #ffffff; color: #23272d; border: 1px solid #d3d8de; border-radius: 8px; padding: 0px 20px; min-height: 36px; font-weight: 500; }
QPushButton:hover { border-color: #9aa3ad; color: #15191e; }
QPushButton:pressed { background: #f1f3f5; border-color: #8a939e; }
QPushButton:focus { border-color: #e8744a; }
QPushButton:disabled { color: #b3b9c0; border-color: #e7e9ec; background: #ffffff; }
QPushButton#primary { color: #ffffff; border: 1px solid #d0402a; font-weight: 600; padding: 0px 26px;
    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #d93a26, stop:1 #f06c36); }
QPushButton#primary:hover { border-color: #e0492f; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #e44a30, stop:1 #f67d45); }
QPushButton#primary:pressed { border-color: #b02c1c; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #be2f1f, stop:1 #da5a2a); }
QPushButton#primary:focus { border: 2px solid #f6b59c; }
QPushButton#primary:disabled { color: #ffffff; border-color: #f0c9bd; background: #f3cfc4; }
QPushButton#cancelButton { background: transparent; border-color: transparent; color: #5f6772; padding: 0px 16px; }
QPushButton#cancelButton:hover { background: #f3f4f6; color: #23272d; }
QPushButton#cancelButton:pressed { background: #e9ebee; }
QPushButton#cancelButton:focus { border-color: #f0b7a1; }
QPushButton#small { min-height: 28px; padding: 0px 14px; font-size: 12px; border-radius: 7px; }
QTextBrowser, QTreeWidget, QLineEdit { border: 1px solid #e1e4e8; border-radius: 8px; background: #ffffff; }
QLineEdit { padding: 0px 10px; min-height: 36px; selection-background-color: #f6b9a3; }
QLineEdit:focus { border-color: #e8744a; }
QLineEdit:read-only { color: #5f6772; background: #fafbfc; }
QTreeWidget { outline: none; }
QTreeWidget::item { padding: 3px 2px; }
QTreeWidget::item:selected { background: #fff3ed; color: #15191e; }
QHeaderView::section { background: #ffffff; color: #8a929c; border: none; border-bottom: 1px solid #eceef1; padding: 5px 6px; font-size: 12px; }
QTabWidget::pane { border: 1px solid #e1e4e8; border-radius: 8px; top: -1px; background: #ffffff; }
QTabBar::tab { background: transparent; color: #5f6772; padding: 7px 18px; border: none; border-bottom: 2px solid transparent; font-weight: 600; }
QTabBar::tab:selected { color: #15191e; border-bottom: 2px solid #e0592f; }
QTabBar::tab:hover { color: #15191e; }
QProgressBar { border: none; border-radius: 3px; background: #eef0f3; max-height: 6px; min-height: 6px; }
QProgressBar::chunk { border-radius: 3px; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #d62624, stop:1 #ff8c42); }
QCheckBox { spacing: 8px; }
QFrame#card { border: 1px solid #e1e4e8; border-radius: 12px; background: #ffffff; }
QFrame#card:hover { border-color: #c5cbd2; }
QFrame#card[selected="true"] { border: 2px solid #e0592f; background: #ffffff; }
QLabel#cardTitle { font-size: 14px; font-weight: 600; color: #15191e; }
)");
}

// Auswahlkarte (typisch/angepasst, Wartung): Punkt, Titel, Text, darunter beliebiger Inhalt
class OptionCardDot : public QWidget {
public:
    explicit OptionCardDot(QWidget* parent) : QWidget(parent) { setFixedSize(20, 20); }
    bool selected = false;

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(selected ? kAccent : QColor(0xb7, 0xbe, 0xc7), 1.6));
        p.setBrush(Qt::white);
        p.drawEllipse(QRectF(2, 2, 16, 16));
        if (selected) {
            QLinearGradient g(4, 4, 16, 16);
            g.setColorAt(0, kAccentFrom);
            g.setColorAt(1, kAccentTo);
            p.setPen(Qt::NoPen);
            p.setBrush(g);
            p.drawEllipse(QRectF(6, 6, 8, 8));
        }
    }
};

} // namespace

// Abzeichen der Abschlussseite: Kreis im Markenverlauf mit Haken, grau mit Strich (abgebrochen), rot mit «!»
class StatusBadge : public QWidget {
public:
    enum Kind { Success, Cancelled, Failed };
    explicit StatusBadge(QWidget* parent) : QWidget(parent) { setFixedSize(64, 64); }
    void setKind(Kind k)
    {
        m_kind = k;
        update();
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF r(2, 2, 60, 60);
        if (m_kind == Success) {
            QLinearGradient g(r.topLeft(), r.bottomRight());
            g.setColorAt(0, kAccentFrom);
            g.setColorAt(1, kAccentTo);
            p.setBrush(g);
        } else {
            p.setBrush(m_kind == Failed ? QColor(0xc6, 0x3a, 0x2a) : QColor(0x9a, 0xa2, 0xac));
        }
        p.setPen(Qt::NoPen);
        p.drawEllipse(r);
        QPen pen(Qt::white, 5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        p.setPen(pen);
        if (m_kind == Success) {
            QPainterPath check;
            check.moveTo(19, 33);
            check.lineTo(28, 42);
            check.lineTo(45, 23);
            p.drawPath(check);
        } else if (m_kind == Cancelled) {
            p.drawLine(QPointF(21, 32), QPointF(43, 32));
        } else {
            p.drawLine(QPointF(32, 17), QPointF(32, 36));
            p.drawPoint(QPointF(32, 46));
        }
    }

private:
    Kind m_kind = Success;
};

class OptionCard : public QFrame {
public:
    OptionCard(const QString& heading, const QString& body, QWidget* parent) : QFrame(parent)
    {
        setObjectName(QStringLiteral("card"));
        setCursor(Qt::PointingHandCursor);
        setFocusPolicy(Qt::StrongFocus);
        auto* row = new QHBoxLayout(this);
        row->setContentsMargins(16, 12, 16, 12);
        row->setSpacing(12);
        m_dot = new OptionCardDot(this);
        row->addWidget(m_dot, 0, Qt::AlignTop);
        auto* col = new QVBoxLayout;
        col->setSpacing(3);
        m_title = new QLabel(heading, this);
        m_title->setObjectName(QStringLiteral("cardTitle"));
        col->addWidget(m_title);
        m_body = new QLabel(body, this);
        m_body->setWordWrap(true);
        m_body->setProperty("muted", true);
        col->addWidget(m_body);
        m_extra = new QVBoxLayout;
        m_extra->setContentsMargins(0, 6, 0, 0);
        col->addLayout(m_extra);
        row->addLayout(col, 1);
    }
    void setSelected(bool on)
    {
        m_dot->selected = on;
        setProperty("selected", on);
        style()->unpolish(this);
        style()->polish(this);
        m_dot->update();
    }
    bool isSelected() const { return m_dot->selected; }
    void setTexts(const QString& heading, const QString& body)
    {
        m_title->setText(heading);
        m_body->setText(body);
    }
    void addExtra(QWidget* w) { m_extra->addWidget(w); }
    std::function<void()> clicked;
    std::function<void()> activated; // Doppelklick

protected:
    void mousePressEvent(QMouseEvent* e) override
    {
        if (clicked)
            clicked();
        QFrame::mousePressEvent(e);
    }
    void mouseDoubleClickEvent(QMouseEvent* e) override
    {
        if (activated)
            activated();
        QFrame::mouseDoubleClickEvent(e);
    }
    void keyPressEvent(QKeyEvent* e) override
    {
        if ((e->key() == Qt::Key_Space || e->key() == Qt::Key_Select) && clicked)
            clicked();
        else
            QFrame::keyPressEvent(e);
    }

private:
    OptionCardDot* m_dot = nullptr;
    QLabel* m_title = nullptr;
    QLabel* m_body = nullptr;
    QVBoxLayout* m_extra = nullptr;
};

// Bilderschau während der Installation: Bild mit runden Ecken, Punkte zum Wechseln, wechselt von selbst
class Slideshow : public QWidget {
public:
    explicit Slideshow(QWidget* parent) : QWidget(parent)
    {
        setMinimumHeight(250);
        m_timer = new QTimer(this);
        m_timer->setInterval(6000);
        connect(m_timer, &QTimer::timeout, this, [this] { show((m_current + 1) % std::max<qsizetype>(1, m_images.size())); });
        m_fade = new QTimer(this);
        m_fade->setInterval(16);
        connect(m_fade, &QTimer::timeout, this, [this] {
            m_blend = std::min(1.0, m_blend + 0.06);
            if (m_blend >= 1.0)
                m_fade->stop();
            update();
        });
        setCursor(Qt::PointingHandCursor);
    }
    void setSlides(const QList<QPixmap>& images, const QStringList& captions)
    {
        m_images = images;
        m_captions = captions;
        m_current = 0;
        m_previous = -1;
        m_blend = 1;
        if (captionChanged)
            captionChanged(m_captions.value(0));
        update();
    }
    void start() { m_timer->start(); }
    void stop() { m_timer->stop(); }
    int current() const { return m_current; }
    int count() const { return int(m_images.size()); }
    void show(int index, bool animate = true)
    {
        if (index < 0 || index >= m_images.size() || index == m_current)
            return;
        m_previous = m_current;
        m_current = index;
        m_blend = animate ? 0.0 : 1.0;
        if (animate)
            m_fade->start();
        if (captionChanged)
            captionChanged(m_captions.value(m_current));
        m_timer->start(); // nach Klick wieder volle Zeit
        update();
    }
    std::function<void(const QString&)> captionChanged;

protected:
    QRectF dot(int i) const
    {
        // kleine helle Striche unten im Bild (wie eine Bildleiste), der aktuelle heller
        const double size = 22, gap = 6;
        const double width = m_images.size() * size + (m_images.size() - 1) * gap;
        return {(this->width() - width) / 2 + i * (size + gap), height() - 16.0, size, 3.0};
    }
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        const QRectF area = rect();
        QPainterPath clip;
        clip.addRoundedRect(area, 10, 10);
        p.setClipPath(clip);
        p.fillRect(area, Qt::white);
        const auto draw = [&](int i, double opacity) {
            if (i < 0 || i >= m_images.size() || opacity <= 0)
                return;
            const QPixmap& pm = m_images.at(i);
            // füllend, mittig beschnitten
            const QSizeF s = QSizeF(pm.size()).scaled(area.size(), Qt::KeepAspectRatioByExpanding);
            const QRectF target((area.width() - s.width()) / 2, (area.height() - s.height()) / 2, s.width(), s.height());
            p.setOpacity(opacity);
            p.drawPixmap(target, pm, pm.rect());
        };
        if (m_blend < 1.0)
            draw(m_previous, 1.0);
        draw(m_current, m_blend);
        p.setOpacity(1.0);
        // Seitenmarken: helle Striche mit einem Hauch Schatten (lesbar auf hellen und dunklen Bildern)
        if (m_images.size() > 1) {
            p.setPen(Qt::NoPen);
            for (int i = 0; i < m_images.size(); ++i) {
                const QRectF d = dot(i);
                p.setBrush(QColor(0, 0, 0, 40));
                p.drawRoundedRect(d.translated(0, 1), 1.5, 1.5);
                p.setBrush(i == m_current ? QColor(255, 255, 255) : QColor(255, 255, 255, 120));
                p.drawRoundedRect(d, 1.5, 1.5);
            }
        }
    }
    void mousePressEvent(QMouseEvent* e) override
    {
        for (int i = 0; i < m_images.size(); ++i)
            if (dot(i).adjusted(-3, -10, 3, 8).contains(e->position())) {
                show(i);
                return;
            }
        show((m_current + 1) % std::max<qsizetype>(1, m_images.size()));
    }

private:
    QList<QPixmap> m_images;
    QStringList m_captions;
    int m_current = 0;
    int m_previous = -1;
    double m_blend = 1;
    QTimer* m_timer = nullptr;
    QTimer* m_fade = nullptr;
};

// --- Fenster --------------------------------------------------------------------------------------------------------

void SetupWindow::applyAppearance(const QString& lang)
{
    QApplication::setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
    if (!QFontDatabase::families().contains(QStringLiteral("Inter"))) {
        QFontDatabase::addApplicationFont(QStringLiteral(":/setup/Inter-400.ttf"));
        QFontDatabase::addApplicationFont(QStringLiteral(":/setup/Inter-600.ttf"));
    }
    QFont font(QStringLiteral("Inter"));
    // Chinesisch: Schriften mit vereinfachten Zeichen zuerst (sonst greift Windows u.U. zu einer japanischen Schrift)
    const QStringList chinese{QStringLiteral("Microsoft YaHei UI"), QStringLiteral("Microsoft YaHei"), QStringLiteral("DengXian"),
                              QStringLiteral("SimHei"), QStringLiteral("SimSun"), QStringLiteral("Noto Sans SC"), QStringLiteral("Noto Sans CJK SC")};
    font.setFamilies(lang == QLatin1String("zh") ? chinese + QStringList{QStringLiteral("Inter")} : QStringList{QStringLiteral("Inter")} + chinese);
    // Ohne Fenstersystem (offscreen, Bildschirmfotos) kennt Qt die Sammeldatei msyh.ttc nicht: selbst laden
    if (lang == QLatin1String("zh") && !QFontDatabase::families().contains(QStringLiteral("Microsoft YaHei UI"))
        && !QFontDatabase::families().contains(QStringLiteral("Microsoft YaHei")))
        QFontDatabase::addApplicationFont(qEnvironmentVariable("SystemRoot", QStringLiteral("C:/Windows")) + QStringLiteral("/Fonts/msyh.ttc"));
    font.setPixelSize(13);
    QApplication::setFont(font);
    QPalette pal = QApplication::palette();
    pal.setColor(QPalette::Window, Qt::white);
    pal.setColor(QPalette::Base, Qt::white);
    pal.setColor(QPalette::Text, kText);
    pal.setColor(QPalette::WindowText, kText);
    pal.setColor(QPalette::ButtonText, kText);
    pal.setColor(QPalette::Highlight, kAccent);
    pal.setColor(QPalette::HighlightedText, Qt::white);
    QApplication::setPalette(pal);
}

SetupWindow::SetupWindow(const SetupPlan& plan, const Options& options, QWidget* parent)
    : QWidget(parent), m_plan(plan), m_options(options)
{
    setObjectName(QStringLiteral("setupRoot"));
    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet(setupStyleSheet());
    setWindowTitle(text("caption").arg(QStringLiteral("TANGENTA ") + m_plan.manifest().version));
    setFixedSize(760, 560);
    loadPreviewFonts();
    m_custom = !m_plan.typical;
    // Grösse der Setup-Kopie: die Paketdatei; im Probelauf geschätzt (Programm, im Offline-Setup mit den Modellen)
    m_plan.setupBytes = QFileInfo(m_options.package).size();
    if (m_plan.setupBytes <= 0) {
        m_plan.setupBytes = m_plan.manifest().programBytes / 2;
        if (m_plan.manifest().offline())
            for (const ModelInfo& model : m_plan.manifest().models)
                m_plan.setupBytes += model.always ? 0 : model.bytes;
    }

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);
    root->addWidget(buildHeader());
    m_stack = new QStackedWidget(this);
    root->addWidget(m_stack, 1);
    m_stack->addWidget(buildMaintenancePage());
    m_stack->addWidget(buildLicensePage());
    m_stack->addWidget(buildTypePage());
    m_stack->addWidget(buildCustomPage());
    m_stack->addWidget(buildFolderPage());
    m_stack->addWidget(buildProgressPage());
    m_stack->addWidget(buildFinishPage());

    auto* bar = new QWidget(this);
    bar->setObjectName(QStringLiteral("bottomBar"));
    bar->setAttribute(Qt::WA_StyledBackground, true);
    bar->setFixedHeight(60);
    auto* bl = new QHBoxLayout(bar);
    bl->setContentsMargins(kMargin - 8, 12, kMargin - 8, 12);
    bl->setSpacing(10);
    m_reset = new QPushButton(text("reset"), bar);
    m_reset->setObjectName(QStringLiteral("resetButton"));
    bl->addWidget(m_reset);
    bl->addStretch(1);
    m_back = new QPushButton(text("back"), bar);
    m_back->setObjectName(QStringLiteral("backButton"));
    m_next = new QPushButton(text("next"), bar);
    m_next->setObjectName(QStringLiteral("primary"));
    m_next->setDefault(true);
    auto* glow = new QGraphicsDropShadowEffect(m_next);
    glow->setBlurRadius(14);
    glow->setOffset(0, 2);
    glow->setColor(QColor(0xe0, 0x4a, 0x2c, 70));
    m_next->setGraphicsEffect(glow);
    m_cancel = new QPushButton(text("cancel"), bar);
    m_cancel->setObjectName(QStringLiteral("cancelButton"));
    bl->addWidget(m_back);
    bl->addWidget(m_next);
    bl->addWidget(m_cancel);
    root->addWidget(bar);
    for (QPushButton* b : {m_next, m_back, m_cancel, m_reset})
        b->setCursor(Qt::PointingHandCursor);

    connect(m_back, &QPushButton::clicked, this, &SetupWindow::back);
    connect(m_next, &QPushButton::clicked, this, &SetupWindow::next);
    connect(m_cancel, &QPushButton::clicked, this, [this] {
        if (m_page == Finish) {
            close();
            return;
        }
        close();
    });
    connect(m_reset, &QPushButton::clicked, this, [this] {
        m_plan.reset();
        fillModels();
        fillFonts();
        fillTemplates();
        refreshSizes();
    });

    // Startseite
    const InstalledState& s = m_plan.installed();
    const bool installed = s.installed || !s.legacyBundleKey.isEmpty();
    if (installed) {
        // Wahl der Befehlszeile (--uninstall, --repair) auch bei /passive (VM-Test 18.12.2026: «--uninstall /passive»
        // startete «Ändern» mit REINSTALL=ALL). Still bleiben Ändern und Aktualisieren ohne reset(): die Eigenschaften
        // der Befehlszeile gelten.
        SetupPlan chosen = m_plan;
        chosen.applyMaintenance(m_options.preselect);
        const Action action = chosen.action != m_plan.action ? chosen.action : s.sameVersion ? Action::Modify : Action::Upgrade;
        if (!m_options.passive || action == Action::Uninstall || action == Action::Repair)
            chooseMaintenance(action);
    }
    if (m_options.passive) {
        QTimer::singleShot(0, this, [this] { startInstallation(); });
        m_page = Progress;
    } else if (installed) {
        m_page = Maintenance;
    } else {
        m_page = License;
    }
    chooseTypical(!m_custom);
    goTo(m_page);
}

QWidget* SetupWindow::buildHeader()
{
    auto* header = new QWidget(this);
    header->setFixedHeight(84);
    auto* hl = new QHBoxLayout(header);
    hl->setContentsMargins(kMargin - 4, 18, kMargin, 8);
    auto* logo = new QLabel(header);
    QPixmap pm(QStringLiteral(":/setup/logo@2x.png"));
    pm.setDevicePixelRatio(2.0);
    logo->setPixmap(pm);
    logo->setObjectName(QStringLiteral("logo"));
    hl->addWidget(logo, 0, Qt::AlignVCenter);
    hl->addStretch(1);
    auto* right = new QVBoxLayout;
    right->setSpacing(2);
    // Mit Baunummer aus dem Paket (ROKA 18.12.2026): «Version 0.95 · Build 673»
    const Manifest& pkg = m_plan.manifest();
    auto* version = new QLabel(text("version").arg(pkg.build > 0 ? QStringLiteral("%1 · Build %2").arg(pkg.version).arg(pkg.build) : pkg.version), header);
    version->setObjectName(QStringLiteral("setupVersion"));
    right->addWidget(version, 0, Qt::AlignRight);
    if (m_options.dryRun) {
        auto* dry = new QLabel(text("dryrun"), header);
        dry->setObjectName(QStringLiteral("dryRun"));
        right->addWidget(dry, 0, Qt::AlignRight);
    }
    hl->addLayout(right);
    return header;
}

QLabel* SetupWindow::title(const QString& t, QWidget* parent)
{
    auto* l = new QLabel(t, parent);
    l->setObjectName(QStringLiteral("setupTitle"));
    l->setWordWrap(true);
    return l;
}

QLabel* SetupWindow::muted(const QString& t, QWidget* parent, bool wrap)
{
    auto* l = new QLabel(t, parent);
    l->setProperty("muted", true);
    l->setWordWrap(wrap);
    return l;
}

QPushButton* SetupWindow::smallButton(const QString& t, QWidget* parent)
{
    auto* b = new QPushButton(t, parent);
    b->setObjectName(QStringLiteral("small"));
    b->setAutoDefault(false);
    return b;
}

namespace {
QVBoxLayout* pageLayout(QWidget* page)
{
    auto* l = new QVBoxLayout(page);
    l->setContentsMargins(kMargin, 6, kMargin, 14);
    l->setSpacing(10);
    return l;
}
} // namespace

QWidget* SetupWindow::buildMaintenancePage()
{
    auto* page = new QWidget(this);
    auto* l = pageLayout(page);
    m_maintTitle = title(QString(), page);
    l->addWidget(m_maintTitle);
    m_maintText = muted(text("maint.question"), page);
    l->addWidget(m_maintText);
    l->addSpacing(4);
    m_cardUpgrade = new OptionCard(text("maint.upgrade").arg(m_plan.manifest().version), text("maint.upgrade.text"), page);
    m_cardModify = new OptionCard(text("maint.modify"), text("maint.modify.text"), page);
    m_cardRepair = new OptionCard(text("maint.repair"), text("maint.repair.text"), page);
    m_cardRemove = new OptionCard(text("maint.remove"), text("maint.remove.text"), page);
    for (auto* card : {m_cardUpgrade, m_cardModify, m_cardRepair, m_cardRemove})
        l->addWidget(card);
    m_cardUpgrade->clicked = [this] { chooseMaintenance(Action::Upgrade); };
    m_cardModify->clicked = [this] { chooseMaintenance(Action::Modify); };
    m_cardRepair->clicked = [this] { chooseMaintenance(Action::Repair); };
    m_cardRemove->clicked = [this] { chooseMaintenance(Action::Uninstall); };
    for (auto* card : {m_cardUpgrade, m_cardModify, m_cardRepair, m_cardRemove})
        card->activated = [this] { next(); };
    l->addStretch(1);
    const InstalledState& s = m_plan.installed();
    m_maintTitle->setText(text("maint.title").arg(s.version));
    const bool upgrade = !s.sameVersion && !s.newerInstalled;
    m_cardUpgrade->setVisible(upgrade);
    // Ändern beim Aktualisieren: neue Version mit geänderter Auswahl
    m_cardRepair->setVisible(s.sameVersion && s.installed);
    m_cardModify->setVisible(!s.newerInstalled);
    m_cardRemove->setVisible(s.installed || !s.legacyBundleKey.isEmpty());
    if (s.newerInstalled) {
        m_maintText->setText(text("maint.newer").arg(s.version));
        m_cardRemove->setVisible(false);
    }
    return page;
}

QString SetupWindow::licenseHtml() const
{
    QFile file(QDir(m_options.uiFolder).filePath(QStringLiteral("LICENSE.txt")));
    QString license = file.open(QIODevice::ReadOnly) ? QString::fromUtf8(file.readAll()) : QStringLiteral("GNU General Public License, version 3");
    license.replace(QStringLiteral("\r\n"), QStringLiteral("\n"));
    // Absätze fliessen lassen, Überschriften fett, eingerückte Blöcke behalten ihre Zeilen (wie die RTF-Fassung im MSI)
    QString html = QStringLiteral("<div style='font-size:12px; line-height:135%;'>");
    static const QRegularExpression heading(QStringLiteral("^(\\d+\\. .{3,70}\\.|Preamble|TERMS AND CONDITIONS|END OF TERMS AND CONDITIONS|How to Apply These Terms to Your New Programs\\.)$"));
    // Nur Leerzeilen am Anfang und Ende entfernen: die Einrückung des Titelblocks zeigt, dass er zentriert ist
    license.remove(QRegularExpression(QStringLiteral("^\\s*\\n")));
    for (const QString& para : license.trimmed().isEmpty() ? QStringList() : license.split(QRegularExpression(QStringLiteral("\\n\\s*\\n")))) {
        if (para.trimmed().isEmpty())
            continue;
        const QStringList lines = para.split(QLatin1Char('\n'));
        bool centered = true, indented = true;
        for (const QString& line : lines) {
            centered = centered && line.startsWith(QStringLiteral("        "));
            indented = indented && line.startsWith(QStringLiteral("    "));
        }
        QStringList trimmed;
        for (const QString& line : lines)
            trimmed << line.trimmed().toHtmlEscaped();
        const QString joined = trimmed.join(QLatin1Char(' '));
        if (centered)
            html += QStringLiteral("<p align='center'><b>%1</b></p>").arg(trimmed.join(QStringLiteral("<br>")));
        else if (lines.size() == 1 && heading.match(lines.first().trimmed()).hasMatch())
            html += QStringLiteral("<p style='margin-top:10px'><b>%1</b></p>").arg(joined);
        else if (indented)
            html += QStringLiteral("<p style='margin-left:16px; font-family:Consolas,monospace; font-size:11px'>%1</p>").arg(trimmed.join(QStringLiteral("<br>")));
        else
            html += QStringLiteral("<p>%1</p>").arg(joined);
    }
    return html + QStringLiteral("</div>");
}

QWidget* SetupWindow::buildLicensePage()
{
    auto* page = new QWidget(this);
    auto* l = pageLayout(page);
    l->addWidget(title(text("license.title"), page));
    l->addWidget(muted(text("license.intro"), page));
    auto* browser = new QTextBrowser(page);
    browser->setObjectName(QStringLiteral("licenseText"));
    browser->setOpenExternalLinks(false);
    browser->document()->setDocumentMargin(12);
    browser->setHtml(licenseHtml());
    l->addWidget(browser, 1);
    m_licenseRead = new QCheckBox(text("license.read"), page);
    m_licenseRead->setObjectName(QStringLiteral("licenseRead"));
    l->addWidget(m_licenseRead);
    auto* note = muted(text("license.note"), page);
    QFont nf = note->font();
    nf.setPixelSize(12);
    note->setFont(nf);
    l->addWidget(note);
    connect(m_licenseRead, &QCheckBox::toggled, this, [this] { updateButtons(); });
    return page;
}

QWidget* SetupWindow::buildTypePage()
{
    auto* page = new QWidget(this);
    auto* l = pageLayout(page);
    l->addWidget(title(text("type.title"), page));
    l->addSpacing(4);
    m_cardTypical = new OptionCard(text("type.typical"), text("type.typical.text"), page);
    m_cardTypical->setObjectName(QStringLiteral("card"));
    m_typicalParts = new QLabel(page);
    m_typicalParts->setObjectName(QStringLiteral("typicalParts"));
    m_typicalParts->setTextFormat(Qt::RichText);
    m_cardTypical->addExtra(m_typicalParts);
    l->addWidget(m_cardTypical);
    m_cardCustom = new OptionCard(text("type.custom"), text("type.custom.text"), page);
    l->addWidget(m_cardCustom);
    m_cardTypical->clicked = [this] { chooseTypical(true); };
    m_cardCustom->clicked = [this] { chooseTypical(false); };
    m_cardTypical->activated = [this] { next(); };
    m_cardCustom->activated = [this] { next(); };
    l->addStretch(1);
    m_typicalTotal = muted(QString(), page);
    m_typicalTotal->setAlignment(Qt::AlignRight);
    l->addWidget(m_typicalTotal);
    return page;
}

QWidget* SetupWindow::buildCustomPage()
{
    auto* page = new QWidget(this);
    auto* l = pageLayout(page);
    l->setSpacing(8);
    l->addWidget(title(text("custom.title"), page));
    m_tabs = new QTabWidget(page);
    m_tabs->setObjectName(QStringLiteral("customTabs"));
    m_tabs->setDocumentMode(false);
    m_tabs->addTab(buildModelsTab(), text("tab.models"));
    m_tabs->addTab(buildFontsTab(), text("tab.fonts"));
    // Mit wählbaren Sprachen des Programms (ROKA 18.12.2026): «Sprachen und Vorlagen»
    m_tabs->addTab(buildTemplatesTab(), text(m_plan.manifest().uiLanguages.isEmpty() ? "tab.templates" : "tab.languages"));
    l->addWidget(m_tabs, 1);
    m_customSpace = muted(QString(), page);
    m_customSpace->setObjectName(QStringLiteral("customSpace"));
    m_customSpace->setAlignment(Qt::AlignRight);
    l->addWidget(m_customSpace);
    return page;
}

namespace {
QTreeWidget* makeTree(QWidget* parent, const QStringList& headers)
{
    auto* tree = new QTreeWidget(parent);
    tree->setHeaderLabels(headers);
    tree->setRootIsDecorated(false);
    tree->setUniformRowHeights(false);
    tree->setSelectionMode(QAbstractItemView::SingleSelection);
    tree->header()->setStretchLastSection(false);
    tree->setFrameShape(QFrame::NoFrame);
    return tree;
}

QHBoxLayout* quickRow(QWidget* tab, QPushButton* all, QPushButton* none, QPushButton* recommended)
{
    auto* row = new QHBoxLayout;
    row->setContentsMargins(10, 4, 10, 8);
    row->setSpacing(6);
    row->addWidget(all);
    row->addWidget(none);
    row->addWidget(recommended);
    row->addStretch(1);
    Q_UNUSED(tab)
    return row;
}
} // namespace

QWidget* SetupWindow::buildModelsTab()
{
    auto* tab = new QWidget(this);
    auto* l = new QVBoxLayout(tab);
    l->setContentsMargins(0, 8, 0, 0);
    l->setSpacing(4);
    auto* intro = muted(text("models.intro") + QLatin1Char(' ') + text(m_plan.manifest().offline() ? "models.offline" : "models.online"), tab);
    intro->setContentsMargins(12, 0, 12, 4);
    l->addWidget(intro);
    m_modelTree = makeTree(tab, {text("col.model"), text("col.description"), text("col.license"), text("col.size")});
    m_modelTree->setObjectName(QStringLiteral("modelTree"));
    m_modelTree->header()->setSectionResizeMode(0, QHeaderView::Interactive);
    m_modelTree->header()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_modelTree->setColumnWidth(0, 250);
    m_modelTree->setColumnWidth(2, 90);
    m_modelTree->setColumnWidth(3, 72);
    l->addWidget(m_modelTree, 1);
    // DirectML für die Grafikkarte (ROKA 16.12.2026): von Microsoft, nicht im Paket; angekündigt mit Herkunft, Grösse und
    // Lizenz. Nur mit Grafikkarte und online (sonst rechnet TANGENTA mit WebGPU bzw. dem Prozessor)
    const directml::Source dml = directml::source();
    const bool dmlEmbedded = m_plan.manifest().offline() && m_plan.manifest().directMlEmbedded; // im Offline-Setup
    m_directMl = new QCheckBox(dmlEmbedded ? text("models.directml.offline").arg(formatBytes(dml.bytes))
                                           : text("models.directml").arg(formatBytes(dml.packed)), tab);
    m_directMl->setObjectName(QStringLiteral("directMl"));
    m_directMl->setChecked(m_plan.directMl);
    m_directMl->setVisible(m_plan.directMlOffered()); // auch ohne erkannte Grafikkarte, wenn schon installiert
    m_directMl->setContentsMargins(12, 0, 12, 0);
    l->addWidget(m_directMl);
    auto* dmlNote = muted(text("models.directml.note"), tab);
    dmlNote->setObjectName(QStringLiteral("directMlNote"));
    dmlNote->setContentsMargins(36, 0, 12, 2);
    dmlNote->setVisible(m_plan.directMlOffered());
    l->addWidget(dmlNote);
    connect(m_directMl, &QCheckBox::toggled, this, [this](bool on) {
        m_plan.directMl = on;
        refreshSizes();
    });
    auto* all = smallButton(text("all"), tab);
    auto* none = smallButton(text("none"), tab);
    auto* rec = smallButton(text("recommended"), tab);
    l->addLayout(quickRow(tab, all, none, rec));
    connect(all, &QPushButton::clicked, this, [this] {
        m_plan.selectAllModels(true);
        fillModels();
        refreshSizes();
    });
    connect(none, &QPushButton::clicked, this, [this] {
        m_plan.selectAllModels(false);
        fillModels();
        refreshSizes();
    });
    connect(rec, &QPushButton::clicked, this, [this] {
        m_plan.selectAllModels(true);
        fillModels();
        refreshSizes();
    });
    connect(m_modelTree, &QTreeWidget::itemChanged, this, [this] {
        if (!m_filling)
            syncFromTrees();
    });
    return tab;
}

QWidget* SetupWindow::buildFontsTab()
{
    auto* tab = new QWidget(this);
    auto* l = new QVBoxLayout(tab);
    l->setContentsMargins(0, 8, 0, 0);
    l->setSpacing(4);
    auto* top = new QHBoxLayout;
    top->setContentsMargins(12, 0, 10, 2);
    top->addWidget(muted(text("fonts.intro"), tab), 1);
    m_fontSearch = new QLineEdit(tab);
    m_fontSearch->setObjectName(QStringLiteral("fontSearch"));
    m_fontSearch->setPlaceholderText(text("search"));
    m_fontSearch->setClearButtonEnabled(true);
    m_fontSearch->setFixedWidth(190);
    top->addWidget(m_fontSearch);
    l->addLayout(top);
    m_fontTree = makeTree(tab, {text("col.family"), text("col.styles"), text("col.license"), text("col.size")});
    m_fontTree->setObjectName(QStringLiteral("fontTree"));
    m_fontTree->setRootIsDecorated(true);
    m_fontTree->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_fontTree->setColumnWidth(1, 70);
    m_fontTree->setColumnWidth(2, 80);
    m_fontTree->setColumnWidth(3, 72);
    l->addWidget(m_fontTree, 1);
    auto* note = muted(text("fonts.note"), tab);
    QFont nf = note->font();
    nf.setPixelSize(12);
    note->setFont(nf);
    note->setContentsMargins(12, 2, 12, 0);
    l->addWidget(note);
    auto* all = smallButton(text("all"), tab);
    auto* none = smallButton(text("none"), tab);
    auto* rec = smallButton(text("recommended"), tab);
    auto* row = quickRow(tab, all, none, rec);
    m_fontCount = muted(QString(), tab, false);
    m_fontCount->setObjectName(QStringLiteral("fontCount"));
    row->addWidget(m_fontCount);
    l->addLayout(row);
    connect(all, &QPushButton::clicked, this, [this] {
        m_plan.selectAllFonts(true);
        fillFonts();
        refreshSizes();
    });
    connect(none, &QPushButton::clicked, this, [this] {
        m_plan.selectAllFonts(false);
        fillFonts();
        refreshSizes();
    });
    connect(rec, &QPushButton::clicked, this, [this] {
        m_plan.selectRecommendedFonts();
        fillFonts();
        refreshSizes();
    });
    connect(m_fontSearch, &QLineEdit::textChanged, this, &SetupWindow::filterFonts);
    connect(m_fontTree, &QTreeWidget::itemChanged, this, [this] {
        if (!m_filling)
            syncFromTrees();
    });
    return tab;
}

QWidget* SetupWindow::buildTemplatesTab()
{
    auto* tab = new QWidget(this);
    auto* l = new QVBoxLayout(tab);
    l->setContentsMargins(0, 8, 0, 0);
    l->setSpacing(4);
    // Zwei getrennte Gruppen (ROKA 18.12.2026): Sprachen des Programms und Sprachen der Vorlagen sind unabhängig
    const auto group = [tab, l](const char* key) {
        auto* label = new QLabel(text(key), tab);
        QFont bold = label->font();
        bold.setWeight(QFont::DemiBold);
        label->setFont(bold);
        label->setContentsMargins(12, 2, 12, 0);
        l->addWidget(label);
        auto* row = new QHBoxLayout;
        row->setContentsMargins(12, 0, 12, 4);
        row->setSpacing(18);
        l->addLayout(row);
        return row;
    };
    if (!m_plan.manifest().uiLanguages.isEmpty()) {
        QHBoxLayout* uiRow = group("languages.program");
        // Deutsch: Ausgangssprache und Rückfall der Hilfe, immer installiert
        auto* german = new QCheckBox(text("lang.de"), tab);
        german->setObjectName(QStringLiteral("uiLang-de"));
        german->setChecked(true);
        german->setEnabled(false);
        german->setToolTip(text("languages.always"));
        uiRow->addWidget(german);
        for (const QString& lang : m_plan.manifest().uiLanguageCodes()) {
            auto* check = new QCheckBox(text(QStringLiteral("lang.") + lang), tab);
            check->setObjectName(QStringLiteral("uiLang-") + lang);
            check->setProperty("lang", lang);
            m_uiLangChecks << check;
            uiRow->addWidget(check);
            connect(check, &QCheckBox::toggled, this, [this] {
                if (!m_filling)
                    syncFromTrees();
            });
        }
        uiRow->addStretch(1);
    }
    QHBoxLayout* langs = group("languages.templates");
    for (const QString& lang : m_plan.manifest().templateLanguages()) {
        auto* check = new QCheckBox(text(QStringLiteral("lang.") + lang), tab);
        check->setObjectName(QStringLiteral("templateLang-") + lang);
        check->setProperty("lang", lang);
        m_langChecks << check;
        langs->addWidget(check);
        connect(check, &QCheckBox::toggled, this, [this] {
            if (!m_filling)
                syncFromTrees();
        });
    }
    langs->addStretch(1);
    if (!m_plan.manifest().uiLanguages.isEmpty()) {
        auto* hint = muted(text("languages.hint"), tab);
        hint->setObjectName(QStringLiteral("languagesHint"));
        hint->setContentsMargins(12, 0, 12, 4);
        l->addWidget(hint);
    }
    auto* intro = muted(text("templates.intro"), tab);
    intro->setContentsMargins(12, 0, 12, 2);
    l->addWidget(intro);
    m_templateTree = makeTree(tab, {text("col.category"), text("col.count"), text("col.size")});
    m_templateTree->setObjectName(QStringLiteral("templateTree"));
    m_templateTree->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_templateTree->setColumnWidth(1, 110);
    m_templateTree->setColumnWidth(2, 80);
    l->addWidget(m_templateTree, 1);
    auto* all = smallButton(text("all"), tab);
    auto* none = smallButton(text("none"), tab);
    auto* rec = smallButton(text("recommended"), tab);
    l->addLayout(quickRow(tab, all, none, rec));
    connect(all, &QPushButton::clicked, this, [this] {
        const QStringList langs = m_plan.manifest().templateLanguages(), cats = m_plan.manifest().templateCategories();
        m_plan.templateLangs = QSet<QString>(langs.cbegin(), langs.cend());
        m_plan.templateCats = QSet<QString>(cats.cbegin(), cats.cend());
        fillTemplates();
        refreshSizes();
    });
    connect(none, &QPushButton::clicked, this, [this] {
        m_plan.templateLangs.clear();
        fillTemplates();
        refreshSizes();
    });
    connect(rec, &QPushButton::clicked, this, [this] {
        SetupPlan typical(m_plan.manifest());
        typical.setUiLanguage(m_plan.uiLanguage());
        m_plan.templateLangs = typical.templateLangs;
        m_plan.templateCats = typical.templateCats;
        fillTemplates();
        refreshSizes();
    });
    connect(m_templateTree, &QTreeWidget::itemChanged, this, [this] {
        if (!m_filling)
            syncFromTrees();
    });
    return tab;
}

QWidget* SetupWindow::buildFolderPage()
{
    auto* page = new QWidget(this);
    auto* l = pageLayout(page);
    l->addWidget(title(text("folder.title"), page));
    l->addSpacing(8);
    auto* label = new QLabel(text("folder.label"), page);
    QFont bold = label->font();
    bold.setWeight(QFont::DemiBold);
    label->setFont(bold);
    l->addWidget(label);
    auto* row = new QHBoxLayout;
    m_folderEdit = new QLineEdit(m_plan.folder, page);
    m_folderEdit->setObjectName(QStringLiteral("folderEdit"));
    row->addWidget(m_folderEdit, 1);
    auto* browse = new QPushButton(text("browse"), page);
    browse->setAutoDefault(false);
    m_browse = browse;
    browse->setObjectName(QStringLiteral("browse"));
    row->addWidget(browse);
    l->addLayout(row);
    m_folderSpace = muted(QString(), page);
    m_folderSpace->setObjectName(QStringLiteral("folderSpace"));
    l->addWidget(m_folderSpace);
    l->addSpacing(14);
    m_desktop = new QCheckBox(text("folder.desktop"), page);
    m_desktop->setObjectName(QStringLiteral("desktopShortcut"));
    m_desktop->setChecked(m_plan.desktopShortcut);
    l->addWidget(m_desktop);
    m_associate = new QCheckBox(text("folder.associate"), page);
    m_associate->setObjectName(QStringLiteral("associate"));
    m_associate->setChecked(m_plan.associate);
    l->addWidget(m_associate);
    // Setup-Kopie für spätere Änderungen (ROKA 15.12.2026): Grösse der Paketdatei, Vorgabe ja
    m_keepSetup = new QCheckBox(text("folder.keepsetup").arg(formatBytes(m_plan.setupBytes)), page);
    m_keepSetup->setObjectName(QStringLiteral("keepSetup"));
    m_keepSetup->setChecked(m_plan.keepSetup);
    l->addWidget(m_keepSetup);
    auto* keepNote = muted(text("folder.keepsetup.note"), page);
    keepNote->setContentsMargins(24, 0, 0, 0);
    QFont kf = keepNote->font();
    kf.setPixelSize(12);
    keepNote->setFont(kf);
    l->addWidget(keepNote);
    // Automatisch nach neuen Versionen suchen (ROKA 16.12.2026): sichtbar, Vorgabe ja; das Programm fragt dann nicht mehr
    m_updateCheck = new QCheckBox(text("folder.updatecheck"), page);
    m_updateCheck->setObjectName(QStringLiteral("updateCheck"));
    m_updateCheck->setChecked(m_plan.updateCheck);
    l->addWidget(m_updateCheck);
    auto* updateNote = muted(text("folder.updatecheck.note"), page);
    updateNote->setObjectName(QStringLiteral("updateCheckNote"));
    updateNote->setContentsMargins(24, 0, 0, 0);
    updateNote->setFont(kf);
    l->addWidget(updateNote);
    l->addSpacing(14);
    // Pfade nicht umbrechen («C:» | «\ProgramData» sah auf der Test-VM schlecht aus): Wortverbinder (U+2060)
    // vor jedem Backslash, der Umbruch fällt dann auf die Leerzeichen davor
    QString whereText = text("folder.note");
    whereText.replace(QLatin1Char('\\'), QStringLiteral("\u2060\\"));
    auto* where = muted(whereText, page);
    QFont wf = where->font();
    wf.setPixelSize(12);
    where->setFont(wf);
    l->addWidget(where);
    l->addStretch(1);
    connect(m_folderEdit, &QLineEdit::textChanged, this, [this](const QString& t) {
        m_plan.folder = QDir::toNativeSeparators(t.trimmed());
        refreshSizes();
        updateButtons();
    });
    connect(browse, &QPushButton::clicked, this, [this] {
        const QString dir = QFileDialog::getExistingDirectory(this, text("folder.choose"), m_folderEdit->text());
        if (dir.isEmpty())
            return;
        QString path = QDir::toNativeSeparators(dir);
        // Eigenen Unterordner vorschlagen, wenn ein übergeordneter Ordner gewählt wurde
        if (!path.endsWith(QLatin1String("TANGENTA"), Qt::CaseInsensitive))
            path = QDir::toNativeSeparators(QDir(dir).filePath(QStringLiteral("TANGENTA")));
        m_folderEdit->setText(path);
    });
    connect(m_desktop, &QCheckBox::toggled, this, [this](bool on) { m_plan.desktopShortcut = on; });
    connect(m_associate, &QCheckBox::toggled, this, [this](bool on) { m_plan.associate = on; });
    connect(m_updateCheck, &QCheckBox::toggled, this, [this](bool on) { m_plan.updateCheck = on; });
    connect(m_keepSetup, &QCheckBox::toggled, this, [this](bool on) {
        m_plan.keepSetup = on;
        refreshSizes();
        updateButtons();
    });
    return page;
}

QWidget* SetupWindow::buildProgressPage()
{
    auto* page = new QWidget(this);
    auto* l = pageLayout(page);
    l->setSpacing(8);
    m_progressTitle = title(text("progress.install"), page);
    l->addWidget(m_progressTitle);
    m_slides = new Slideshow(page);
    m_slides->setObjectName(QStringLiteral("slideshow"));
    l->addWidget(m_slides, 1);
    auto* caption = new QLabel(page);
    caption->setObjectName(QStringLiteral("slideCaption"));
    caption->setAlignment(Qt::AlignCenter);
    QFont cf = caption->font();
    cf.setPixelSize(13);
    cf.setWeight(QFont::Medium);
    caption->setFont(cf);
    l->addWidget(caption);
    m_slides->captionChanged = [caption](const QString& t) { caption->setText(t); };
    QList<QPixmap> images;
    QStringList captions;
    for (const Slide& s : m_plan.manifest().slides) {
        if (!s.lang.isEmpty() && s.lang != language() && !(s.lang == QLatin1String("en") && language() != QLatin1String("de")))
            continue;
        QPixmap pm(QDir(m_options.uiFolder).filePath(s.image));
        if (pm.isNull())
            continue;
        pm.setDevicePixelRatio(2.0);
        images << pm;
        captions << (hasText(QStringLiteral("slide.") + s.caption) ? text(QStringLiteral("slide.") + s.caption) : QString());
    }
    m_slides->setSlides(images, captions);
    l->addSpacing(2);
    l->addSpacing(4);
    m_status = new QLabel(page);
    m_status->setObjectName(QStringLiteral("status"));
    m_status->setProperty("muted", true);
    m_status->setMinimumWidth(10);
    QFont sf = m_status->font();
    sf.setPixelSize(12);
    m_status->setFont(sf);
    l->addWidget(m_status);
    m_bar = new QProgressBar(page);
    m_bar->setRange(0, 1000);
    m_bar->setTextVisible(false);
    l->addWidget(m_bar);
    m_percent = new QLabel(page);
    m_percent->setObjectName(QStringLiteral("percent"));
    m_percent->setAlignment(Qt::AlignCenter);
    l->addWidget(m_percent);
    return page;
}

QWidget* SetupWindow::buildFinishPage()
{
    auto* page = new QWidget(this);
    auto* l = pageLayout(page);
    l->addSpacing(18);
    m_badge = new StatusBadge(page);
    m_badge->setObjectName(QStringLiteral("finishBadge"));
    l->addWidget(m_badge);
    l->addSpacing(6);
    m_finishTitle = title(QString(), page);
    m_finishTitle->setObjectName(QStringLiteral("finishTitle"));
    l->addWidget(m_finishTitle);
    m_finishText = new QLabel(page);
    m_finishText->setWordWrap(true);
    m_finishText->setTextInteractionFlags(Qt::TextSelectableByMouse);
    l->addWidget(m_finishText);
    l->addSpacing(10);
    m_launch = new QCheckBox(text("done.launch"), page);
    m_launch->setObjectName(QStringLiteral("launch"));
    m_launch->setChecked(true);
    l->addWidget(m_launch);
    m_videos = new QLabel(QStringLiteral("<a href='https://tangenta.ch/tutorials.html' style='color:#c8401f; text-decoration:none'>%1 →</a>").arg(text("done.videos")), page);
    m_videos->setObjectName(QStringLiteral("videos"));
    m_videos->setTextInteractionFlags(Qt::TextBrowserInteraction);
    connect(m_videos, &QLabel::linkActivated, this, [this](const QString& url) {
        if (!m_options.dryRun)
            QDesktopServices::openUrl(QUrl(url));
    });
    l->addWidget(m_videos);
    l->addSpacing(8);
    m_finishNote = muted(QString(), page);
    m_finishNote->setObjectName(QStringLiteral("finishNote"));
    m_finishNote->setTextInteractionFlags(Qt::TextSelectableByMouse);
    l->addWidget(m_finishNote);
    l->addStretch(1);
    return page;
}

void SetupWindow::loadPreviewFonts()
{
    for (FontInfo& f : const_cast<Manifest&>(m_plan.manifest()).fonts) {
        if (f.preview.isEmpty())
            continue;
        const int id = QFontDatabase::addApplicationFont(QDir(m_options.uiFolder).filePath(f.preview));
        if (id >= 0)
            f.previewFamily = QFontDatabase::applicationFontFamilies(id).value(0);
    }
}

void SetupWindow::fillModels()
{
    if (m_directMl) {
        const QSignalBlocker block(m_directMl);
        m_directMl->setChecked(m_plan.directMl);
    }
    m_filling = true;
    m_modelTree->clear();
    for (const ModelInfo& m : m_plan.manifest().models) {
        const QString key = QStringLiteral("model.") + m.id;
        auto* item = new QTreeWidgetItem(m_modelTree, {m.name, hasText(key) ? text(key) : m.name, m.license, formatBytes(m.bytes)});
        item->setData(0, Qt::UserRole, m.file);
        item->setTextAlignment(3, Qt::AlignRight | Qt::AlignVCenter);
        item->setToolTip(0, m.name + QStringLiteral(" · ") + m.file);
        item->setToolTip(1, item->text(1));
        if (m.always) {
            item->setFlags(Qt::ItemIsEnabled);
            item->setCheckState(0, Qt::Checked);
            item->setText(1, item->text(1) + QStringLiteral(" (") + text("models.always") + QLatin1Char(')'));
            item->setForeground(0, kMuted);
        } else {
            item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsUserCheckable);
            item->setCheckState(0, m_plan.models.contains(m.file) ? Qt::Checked : Qt::Unchecked);
        }
        item->setForeground(1, kMuted);
        item->setForeground(2, kMuted);
        item->setForeground(3, kMuted);
    }
    m_filling = false;
}

void SetupWindow::fillFonts()
{
    m_filling = true;
    const int scroll = m_fontTree->verticalScrollBar() ? m_fontTree->verticalScrollBar()->value() : 0;
    QSet<QString> expanded;
    for (int i = 0; i < m_fontTree->topLevelItemCount(); ++i)
        if (m_fontTree->topLevelItem(i)->isExpanded())
            expanded.insert(m_fontTree->topLevelItem(i)->data(0, Qt::UserRole).toString());
    m_fontTree->clear();
    QHash<QString, QTreeWidgetItem*> groups;
    for (const QString& c : bundledfonts::categories()) {
        auto* g = new QTreeWidgetItem(m_fontTree, {text(QStringLiteral("cat.") + c)});
        g->setData(0, Qt::UserRole, c);
        g->setFlags(Qt::ItemIsEnabled | Qt::ItemIsUserCheckable | Qt::ItemIsAutoTristate);
        QFont bold = g->font(0);
        bold.setWeight(QFont::DemiBold);
        g->setFont(0, bold);
        groups.insert(c, g);
    }
    for (const FontInfo& f : m_plan.manifest().fonts) {
        QTreeWidgetItem* parent = groups.value(f.category);
        if (!parent) {
            parent = new QTreeWidgetItem(m_fontTree, {f.category});
            parent->setData(0, Qt::UserRole, f.category);
            parent->setFlags(Qt::ItemIsEnabled | Qt::ItemIsUserCheckable | Qt::ItemIsAutoTristate);
            groups.insert(f.category, parent);
        }
        auto* item = new QTreeWidgetItem(parent, {f.name, QString::number(f.faces), f.license, formatBytes(f.bytes)});
        item->setData(0, kFamilyRole, f.name);
        item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsUserCheckable);
        item->setCheckState(0, m_plan.fonts.contains(f.name) ? Qt::Checked : Qt::Unchecked);
        // Name in der eigenen Schrift (Teilschrift aus dem Paket)
        if (!f.previewFamily.isEmpty()) {
            QFont pf(f.previewFamily);
            pf.setPixelSize(17);
            item->setFont(0, pf);
        }
        const QString tip = text("fonts.tooltip").arg(text(QStringLiteral("cat.") + f.category), f.license).arg(f.faces).arg(formatBytes(f.bytes));
        for (int c = 0; c < 4; ++c)
            item->setToolTip(c, tip);
        item->setTextAlignment(1, Qt::AlignCenter);
        item->setTextAlignment(3, Qt::AlignRight | Qt::AlignVCenter);
        for (int c = 1; c < 4; ++c)
            item->setForeground(c, kMuted);
    }
    for (QTreeWidgetItem* g : std::as_const(groups)) {
        if (g->childCount() == 0)
            delete g;
        else
            g->setExpanded(expanded.contains(g->data(0, Qt::UserRole).toString()));
    }
    if (!m_fontSearch->text().isEmpty())
        filterFonts(m_fontSearch->text());
    if (m_fontTree->verticalScrollBar())
        m_fontTree->verticalScrollBar()->setValue(scroll);
    m_filling = false;
}

void SetupWindow::filterFonts(const QString& needleText)
{
    const QString needle = needleText.trimmed();
    for (int i = 0; i < m_fontTree->topLevelItemCount(); ++i) {
        QTreeWidgetItem* g = m_fontTree->topLevelItem(i);
        int visible = 0;
        const bool groupHit = !needle.isEmpty() && g->text(0).contains(needle, Qt::CaseInsensitive);
        for (int j = 0; j < g->childCount(); ++j) {
            QTreeWidgetItem* item = g->child(j);
            const bool hit = needle.isEmpty() || groupHit || item->text(0).contains(needle, Qt::CaseInsensitive)
                             || item->text(2).contains(needle, Qt::CaseInsensitive);
            item->setHidden(!hit);
            visible += hit ? 1 : 0;
        }
        g->setHidden(visible == 0);
        if (!needle.isEmpty())
            g->setExpanded(visible > 0);
    }
}

void SetupWindow::fillTemplates()
{
    m_filling = true;
    for (QCheckBox* check : std::as_const(m_uiLangChecks)) {
        const QString lang = check->property("lang").toString();
        check->setChecked(m_plan.uiLangs.contains(lang));
        for (const UiLanguageInfo& u : m_plan.manifest().uiLanguages)
            if (u.code == lang)
                check->setToolTip(formatBytes(u.bytes));
    }
    for (QCheckBox* check : std::as_const(m_langChecks)) {
        const QString lang = check->property("lang").toString();
        check->setChecked(m_plan.templateLangs.contains(lang));
        check->setToolTip(formatBytes(m_plan.templateBytes(lang, QString())));
    }
    m_templateTree->clear();
    // Namen der Kategorien in der Sprache des Setups
    // Kategorien nach ihrem angezeigten Namen sortiert
    QStringList categories = m_plan.manifest().templateCategories();
    const auto shown = [](const QString& cat) {
        const QString key = QStringLiteral("tcat.") + cat;
        return hasText(key) ? text(key) : QString(cat).replace(QLatin1Char('-'), QLatin1Char(' '));
    };
    std::sort(categories.begin(), categories.end(), [&shown](const QString& a, const QString& b) {
        return QString::localeAwareCompare(shown(a), shown(b)) < 0;
    });
    for (const QString& cat : std::as_const(categories)) {
        int count = 0;
        qint64 bytes = 0;
        for (const TemplateInfo& t : m_plan.manifest().templates)
            if (t.category == cat && (m_plan.templateLangs.isEmpty() ? t.lang == m_plan.uiLanguage() : m_plan.templateLangs.contains(t.lang))) {
                count = std::max(count, t.count);
                bytes += t.bytes;
            }
        const QString key = QStringLiteral("tcat.") + cat;
        auto* item = new QTreeWidgetItem(m_templateTree, {hasText(key) ? text(key) : QString(cat).replace(QLatin1Char('-'), QLatin1Char(' ')),
                                                          text("templates.count").arg(count), formatBytes(bytes)});
        item->setData(0, Qt::UserRole, cat);
        item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsUserCheckable);
        item->setCheckState(0, m_plan.templateCats.contains(cat) ? Qt::Checked : Qt::Unchecked);
        item->setTextAlignment(1, Qt::AlignRight | Qt::AlignVCenter);
        item->setTextAlignment(2, Qt::AlignRight | Qt::AlignVCenter);
        item->setForeground(1, kMuted);
        item->setForeground(2, kMuted);
    }
    m_templateTree->setEnabled(!m_plan.templateLangs.isEmpty());
    m_filling = false;
}

void SetupWindow::syncFromTrees()
{
    m_plan.models.clear();
    for (int i = 0; i < m_modelTree->topLevelItemCount(); ++i) {
        QTreeWidgetItem* item = m_modelTree->topLevelItem(i);
        if ((item->flags() & Qt::ItemIsUserCheckable) && item->checkState(0) == Qt::Checked)
            m_plan.models.insert(item->data(0, Qt::UserRole).toString());
    }
    m_plan.fonts.clear();
    for (int i = 0; i < m_fontTree->topLevelItemCount(); ++i)
        for (int j = 0; j < m_fontTree->topLevelItem(i)->childCount(); ++j) {
            QTreeWidgetItem* item = m_fontTree->topLevelItem(i)->child(j);
            if (item->checkState(0) == Qt::Checked)
                m_plan.fonts.insert(item->data(0, kFamilyRole).toString());
        }
    m_plan.uiLangs.clear();
    for (QCheckBox* check : std::as_const(m_uiLangChecks))
        if (check->isChecked())
            m_plan.uiLangs.insert(check->property("lang").toString());
    m_plan.templateLangs.clear();
    for (QCheckBox* check : std::as_const(m_langChecks))
        if (check->isChecked())
            m_plan.templateLangs.insert(check->property("lang").toString());
    m_plan.templateCats.clear();
    for (int i = 0; i < m_templateTree->topLevelItemCount(); ++i)
        if (m_templateTree->topLevelItem(i)->checkState(0) == Qt::Checked)
            m_plan.templateCats.insert(m_templateTree->topLevelItem(i)->data(0, Qt::UserRole).toString());
    // Grössen der Kategorien hängen an den Sprachen
    if (sender() && qobject_cast<QCheckBox*>(sender()))
        fillTemplates();
    refreshSizes();
}

QString SetupWindow::spaceText(bool* enough) const
{
    QStringList parts;
    bool ok = true;
    for (const auto& need : m_plan.needs(sys::systemRoot())) {
        if (need.second <= 0)
            continue;
        const qint64 free = sys::freeBytes(need.first);
        const QString drive = QDir::toNativeSeparators(need.first).left(2);
        if (free >= 0 && free < need.second + (64 << 20)) {
            ok = false;
            parts << text("space.short").arg(drive, formatBytes(need.second), formatBytes(free));
        } else {
            parts << text("space.needed").arg(formatBytes(need.second), drive, free >= 0 ? formatBytes(free) : QStringLiteral("?"));
        }
    }
    if (enough)
        *enough = ok;
    return parts.join(QStringLiteral("  ·  "));
}

void SetupWindow::refreshSizes()
{
    // Typische Installation: Teile und Grössen
    SetupPlan typical(m_plan.manifest());
    typical.setUiLanguage(m_plan.uiLanguage());
    typical.folder = m_plan.folder;
    int modelCount = 0, downloads = 0;
    for (const ModelInfo& m : typical.manifest().models) {
        ++modelCount;
        downloads += (!m.always && !typical.manifest().offline()) ? 1 : 0;
    }
    QStringList langNames;
    for (const QString& lang : std::as_const(typical.templateLangs))
        langNames << text(QStringLiteral("lang.") + lang);
    const auto row = [](const QString& name, const QString& size, const QString& note = QString()) {
        return QStringLiteral("<tr><td style='padding:1px 24px 1px 0'>%1%3</td><td align='right' style='padding:1px 0'>%2</td></tr>")
            .arg(name.toHtmlEscaped(), size, note.isEmpty() ? QString() : QStringLiteral(" <span style='color:#8a929c'>· %1</span>").arg(note.toHtmlEscaped()));
    };
    QString parts = QStringLiteral("<table cellspacing='0' style='color:#3a4048; font-size:12px'>");
    parts += row(text("part.program"), formatBytes(typical.programBytes()));
    parts += row(text("part.models").arg(modelCount), formatBytes(typical.modelBytes()),
                 downloads > 0 ? text("part.models.download").arg(downloads) : QString());
    if (!typical.manifest().fonts.isEmpty())
        parts += row(text("part.fonts").arg(typical.manifest().fonts.size()), formatBytes(typical.fontBytes()));
    parts += row(text("part.templates").arg(langNames.join(QStringLiteral(", "))), formatBytes(typical.templateBytes()));
    // DirectML (Microsoft) für die Grafikkarte: wird geladen, mit Herkunft und Lizenz angekündigt
    if (m_plan.directMlOffered()) {
        const bool embedded = m_plan.manifest().offline() && m_plan.manifest().directMlEmbedded;
        parts += row(text("part.directml"), formatBytes(embedded ? directml::source().bytes : directml::source().packed),
                     text(embedded ? "part.directml.offline" : "part.directml.note"));
    }
    parts += QStringLiteral("<tr><td style='padding:4px 24px 0 0'><b>%1</b></td><td align='right' style='padding:4px 0 0 0'><b>%2</b></td></tr></table>")
                 .arg(text("part.total"), formatBytes(typical.totalBytes()));
    m_typicalParts->setText(parts);
    QStringList typicalSpace;
    for (const auto& need : typical.needs(sys::systemRoot())) {
        const qint64 free = sys::freeBytes(need.first);
        typicalSpace << text("space.needed").arg(formatBytes(need.second), QDir::toNativeSeparators(need.first).left(2),
                                                 free >= 0 ? formatBytes(free) : QStringLiteral("?"));
    }
    m_typicalTotal->setText(typicalSpace.join(QStringLiteral("  ·  ")));
    m_customSpace->setText(spaceText());
    m_folderSpace->setText(spaceText());
    if (m_fontCount)
        m_fontCount->setText(text("fonts.count").arg(m_plan.fonts.size()).arg(m_plan.manifest().fonts.size()).arg(formatBytes(m_plan.fontBytes())));
    bool enough = true;
    spaceText(&enough);
    m_folderSpace->setStyleSheet(enough ? QString() : QStringLiteral("color:#b2381f"));
    m_customSpace->setStyleSheet(enough ? QString() : QStringLiteral("color:#b2381f"));
}

void SetupWindow::chooseTypical(bool typicalChoice)
{
    m_custom = !typicalChoice;
    m_plan.typical = typicalChoice;
    if (typicalChoice && m_plan.action == Action::Install)
        m_plan.applyTypical();
    m_cardTypical->setSelected(typicalChoice);
    m_cardCustom->setSelected(!typicalChoice);
    fillModels();
    fillFonts();
    fillTemplates();
    refreshSizes();
    updateButtons();
}

void SetupWindow::chooseMaintenance(Action action)
{
    m_plan.action = action;
    if (action == Action::Modify && m_plan.installed().sameVersion)
        m_plan.reset();
    m_cardUpgrade->setSelected(action == Action::Upgrade);
    m_cardModify->setSelected(action == Action::Modify);
    m_cardRepair->setSelected(action == Action::Repair);
    m_cardRemove->setSelected(action == Action::Uninstall);
    // Ändern beim Aktualisieren: neue Version mit den Registern
    m_custom = action == Action::Modify;
    if (action == Action::Modify && !m_plan.installed().sameVersion)
        m_plan.action = Action::Upgrade;
    if (m_cardTypical) {
        fillModels();
        fillFonts();
        fillTemplates();
        refreshSizes();
    }
    updateButtons();
}

QList<SetupWindow::Page> SetupWindow::flow() const
{
    const InstalledState& s = m_plan.installed();
    const bool installed = s.installed || !s.legacyBundleKey.isEmpty();
    if (!installed) {
        QList<Page> pages{License, Type};
        if (m_custom)
            pages << Custom;
        pages << Folder << Progress << Finish;
        return pages;
    }
    QList<Page> pages{Maintenance};
    switch (m_plan.action) {
    case Action::Upgrade:
    case Action::Install:
        pages << License;
        if (m_custom)
            pages << Custom;
        // Noch nie nach der Suche nach neuen Versionen gefragt (bis 0.95): die Seite mit den Optionen einmal zeigen
        if (s.updateCheck < 0)
            pages << Folder;
        break;
    case Action::Modify:
        pages << Custom << Folder; // Optionen (Verknüpfung, Dateitypen, Setup-Kopie); der Ordner bleibt
        break;
    default:
        break;
    }
    pages << Progress << Finish;
    return pages;
}

void SetupWindow::goTo(Page page)
{
    m_page = page;
    m_stack->setCurrentIndex(int(page));
    if (page == Progress)
        m_slides->start();
    else
        m_slides->stop();
    if (page == Folder && m_folderEdit->text() != m_plan.folder)
        m_folderEdit->setText(m_plan.folder);
    if (page == Folder) {
        // Beim Ändern bleibt der Zielordner, wie er ist
        const bool movable = m_plan.action == Action::Install || m_plan.action == Action::Upgrade;
        m_folderEdit->setReadOnly(!movable);
        m_browse->setVisible(movable);
        m_desktop->setChecked(m_plan.desktopShortcut);
        m_associate->setChecked(m_plan.associate);
        m_updateCheck->setChecked(m_plan.updateCheck);
        m_keepSetup->setChecked(m_plan.keepSetup);
    }
    refreshSizes();
    updateButtons();
}

void SetupWindow::updateButtons()
{
    if (!m_next)
        return;
    const QList<Page> pages = flow();
    const qsizetype i = pages.indexOf(m_page);
    m_back->setVisible(m_page != Progress && m_page != Finish && i > 0);
    m_reset->setVisible(m_page == Custom);
    m_cancel->setVisible(m_page != Finish);
    m_cancel->setText(text("cancel"));
    m_next->setVisible(m_page != Progress);
    m_next->setEnabled(true);
    const Page following = pages.value(i + 1, Finish);
    if (m_page == Finish) {
        m_next->setText(m_result.ok() || m_result.cancelled ? text("finish") : text("close"));
    } else if (following == Progress) {
        switch (m_plan.action) {
        case Action::Uninstall: m_next->setText(text("maint.remove")); break;
        case Action::Repair: m_next->setText(text("maint.repair")); break;
        case Action::Modify: m_next->setText(text("apply")); break;
        default: m_next->setText(text("install")); break;
        }
    } else {
        m_next->setText(text("next"));
    }
    if (m_page == License)
        m_next->setEnabled(m_licenseRead->isChecked());
    if (m_page == Maintenance)
        m_next->setEnabled(!m_plan.installed().newerInstalled);
    if (m_page == Folder || (m_page == Custom && following == Progress)) {
        bool enough = true;
        spaceText(&enough);
        static const QRegularExpression local(QStringLiteral("^[A-Za-z]:\\\\[^<>:\"|?*]*$"));
        const bool folderOk = local.match(m_plan.folder).hasMatch();
        m_next->setEnabled(enough && (m_page != Folder || folderOk));
        if (m_page == Folder && !folderOk) {
            m_folderSpace->setText(text("folder.invalid"));
            m_folderSpace->setStyleSheet(QStringLiteral("color:#b2381f"));
        }
    }
}

void SetupWindow::next()
{
    if (m_page == Finish) {
        if (m_launch->isVisible() && m_launch->isChecked() && !m_options.dryRun) {
            // Als angemeldeter Benutzer starten: das Setup selbst läuft ohne erhöhte Rechte
            const QString exe = QDir(m_plan.action == Action::Install || m_plan.action == Action::Upgrade ? m_plan.folder : m_plan.installed().folder)
                                    .filePath(QStringLiteral("tangenta.exe"));
            // Setup «als Administrator» gestartet: über den Explorer, damit TANGENTA ohne erhöhte Rechte läuft.
            // Arbeitsordner = Programmordner: sonst erbte TANGENTA den Temp-Ordner der Oberfläche, und der Stub konnte
            // ihn beim Aufräumen nicht löschen (leere TANGENTA-Setup-…-Ordner auf der Test-VM)
            const QString folder = QFileInfo(exe).absolutePath();
            if (sys::isElevated())
                QProcess::startDetached(QStringLiteral("explorer.exe"), {QDir::toNativeSeparators(exe)}, folder);
            else
                QProcess::startDetached(exe, {}, folder);
        }
        close();
        return;
    }
    const QList<Page> pages = flow();
    const qsizetype i = pages.indexOf(m_page);
    if (i < 0 || i + 1 >= pages.size())
        return;
    const Page following = pages.at(i + 1);
    if (following == Progress) {
        startInstallation();
        return;
    }
    goTo(following);
}

void SetupWindow::back()
{
    const QList<Page> pages = flow();
    const qsizetype i = pages.indexOf(m_page);
    if (i > 0)
        goTo(pages.at(i - 1));
}

void SetupWindow::startInstallation()
{
    // TANGENTA offen? Erst schliessen lassen (sonst bräuchte es einen Neustart)
    while (!m_options.dryRun && m_plan.action != Action::Install && sys::programRunning()) {
        QMessageBox box(QMessageBox::Information, windowTitle(), text("running.text"), QMessageBox::NoButton, this);
        QPushButton* retry = box.addButton(text("retry"), QMessageBox::AcceptRole);
        box.addButton(text("cancel"), QMessageBox::RejectRole);
        box.exec();
        if (box.clickedButton() != retry)
            return;
    }
    switch (m_plan.action) {
    case Action::Uninstall: m_progressTitle->setText(text("progress.uninstall")); break;
    case Action::Repair: m_progressTitle->setText(text("progress.repair")); break;
    case Action::Modify: m_progressTitle->setText(text("progress.modify")); break;
    case Action::Upgrade: m_progressTitle->setText(text("progress.upgrade")); break;
    default: m_progressTitle->setText(text("progress.install")); break;
    }
    m_running = true;
    m_bar->setValue(0);
    m_percent->setText(text("progress.percent").arg(0));
    m_status->setText(text("status.prepare"));
    goTo(Progress);
    if (m_options.dryRun || m_options.package.isEmpty())
        m_engine = new DryRunEngine(m_plan.manifest(), m_options.dryRunMs, this);
    else
        m_engine = new ElevatedEngine(m_options.package, this);
    connect(m_engine, &Engine::progress, this, [this](double f) {
        m_bar->setValue(int(f * 1000));
        m_percent->setText(text("progress.percent").arg(int(f * 100)));
    });
    connect(m_engine, &Engine::status, this, &SetupWindow::showStatus);
    connect(m_engine, &Engine::finished, this, &SetupWindow::onFinished);
    m_engine->start(Job::fromPlan(m_plan));
}

void SetupWindow::showStatus(const QString& kind, const QString& detail, qint64 done, qint64 total)
{
    QString t;
    if (kind == QLatin1String("install"))
        t = text("status.install").arg(detail);
    else if (kind == QLatin1String("font"))
        t = text("status.font").arg(detail);
    else if (kind == QLatin1String("remove"))
        t = text("status.remove").arg(detail);
    else if (kind == QLatin1String("download"))
        t = text("status.download").arg(detail, formatBytes(done), formatBytes(total));
    else if (kind == QLatin1String("model"))
        t = text("status.model").arg(detail);
    else if (kind == QLatin1String("finish"))
        t = text("status.finish");
    else if (kind == QLatin1String("cancelling"))
        t = text("status.cancelling");
    else if (kind == QLatin1String("elevate"))
        t = text("status.elevate");
    else
        t = text("status.prepare");
    m_status->setText(m_status->fontMetrics().elidedText(t, Qt::ElideMiddle, m_status->width() > 50 ? m_status->width() : 690));
    m_status->setToolTip(t);
}

void SetupWindow::onFinished(const Result& r)
{
    m_running = false;
    m_finished = true;
    m_result = r;
    const bool removing = m_plan.action == Action::Uninstall;
    QStringList notes;
    m_launch->setVisible(false);
    m_videos->setVisible(false);
    m_badge->setKind(r.ok() ? StatusBadge::Success : (r.cancelled && r.message != QLatin1String("elevation") ? StatusBadge::Cancelled : StatusBadge::Failed));
    if (r.ok()) {
        const char* key = "done.install";
        switch (m_plan.action) {
        case Action::Upgrade: key = "done.upgrade"; break;
        case Action::Modify: key = "done.modify"; break;
        case Action::Repair: key = "done.repair"; break;
        case Action::Uninstall: key = "done.uninstall"; break;
        default: break;
        }
        m_finishTitle->setText(text(key));
        m_finishText->setText(removing ? text("done.uninstall.text") : text("done.text"));
        m_launch->setVisible(!removing && !r.reboot);
        m_videos->setVisible(!removing);
        if (r.reboot)
            notes << text("done.restart");
        if (!r.missingModels.isEmpty())
            notes << text("done.modelsMissing").arg(r.missingModels.join(QStringLiteral(", ")));
    } else if (r.cancelled && r.message != QLatin1String("elevation")) {
        m_finishTitle->setText(text("cancelled.title"));
        m_finishText->setText(text("cancelled.text"));
    } else {
        m_finishTitle->setText(text("failed.title"));
        if (r.message == QLatin1String("elevation"))
            m_finishText->setText(text("error.elevation"));
        else if (r.code == 1618)
            m_finishText->setText(text("error.busy"));
        else
            m_finishText->setText(text("failed.text") + QLatin1Char(' ') + text("error.msi").arg(r.code));
        if (!r.message.isEmpty() && r.message != QLatin1String("elevation"))
            notes << r.message;
        if (!r.log.isEmpty())
            notes << text("failed.log").arg(QDir::toNativeSeparators(r.log));
    }
    m_finishNote->setText(notes.join(QStringLiteral("\n\n")));
    m_finishNote->setVisible(!notes.isEmpty());
    goTo(Finish);
    emit installationFinished(r.code);
    if (m_options.passive)
        QTimer::singleShot(3000, this, &QWidget::close);
}

void SetupWindow::closeEvent(QCloseEvent* event)
{
    if (m_running) {
        // Während der Installation: nachfragen, dann zurückrollen lassen (Fenster schliesst am Ende)
        event->ignore();
        QMessageBox box(QMessageBox::Question, windowTitle(), text("confirm.cancel"), QMessageBox::NoButton, this);
        QPushButton* yes = box.addButton(text("yes"), QMessageBox::YesRole);
        box.addButton(text("no"), QMessageBox::NoRole);
        box.exec();
        if (box.clickedButton() == yes && m_engine) {
            m_cancel->setEnabled(false);
            m_engine->cancel();
        }
        return;
    }
    if (!m_finished)
        m_result.code = 1602;
    event->accept();
}

QStringList SetupWindow::saveScreenshots(const QString& folder, const QString& prefix)
{
    QDir().mkpath(folder);
    QStringList files;
    const auto shot = [&](const QString& name) {
        QApplication::processEvents();
        const QString path = QDir(folder).filePath(prefix + name + QStringLiteral(".png"));
        if (grab().save(path))
            files << path;
    };
    const InstalledState& s = m_plan.installed();
    if (s.installed || !s.legacyBundleKey.isEmpty()) {
        goTo(Maintenance);
        shot(QStringLiteral("0-wartung"));
        return files;
    }
    goTo(License);
    shot(QStringLiteral("1-lizenz"));
    m_licenseRead->setChecked(true);
    goTo(Type);
    shot(QStringLiteral("2-art"));
    chooseTypical(false);
    goTo(Custom);
    m_tabs->setCurrentIndex(0);
    shot(QStringLiteral("3-modelle"));
    m_tabs->setCurrentIndex(1);
    if (m_fontTree->topLevelItemCount() > 0) {
        m_fontTree->topLevelItem(0)->setExpanded(true);
        if (m_fontTree->topLevelItemCount() > 1)
            m_fontTree->topLevelItem(1)->setExpanded(true);
    }
    shot(QStringLiteral("4-fonts"));
    m_tabs->setCurrentIndex(2);
    shot(QStringLiteral("5-vorlagen"));
    goTo(Folder);
    shot(QStringLiteral("6-zielordner"));
    // Installation im Probelauf: bei gut 40 % anhalten, dann fertig laufen lassen
    startInstallation();
    auto* dry = qobject_cast<DryRunEngine*>(m_engine.data());
    if (!dry)
        return files;
    dry->setPauseAt(0.42);
    QEventLoop loop;
    QTimer poll;
    connect(&poll, &QTimer::timeout, &loop, [&] {
        if (m_bar->value() >= 400 || !m_running)
            loop.quit();
    });
    poll.start(20);
    QTimer::singleShot(20000, &loop, &QEventLoop::quit);
    loop.exec();
    shot(QStringLiteral("7-installation"));
    poll.stop();
    dry->setPauseAt(-1);
    QEventLoop finish;
    connect(this, &SetupWindow::installationFinished, &finish, &QEventLoop::quit);
    QTimer::singleShot(30000, &finish, &QEventLoop::quit);
    if (m_running)
        finish.exec();
    shot(QStringLiteral("8-fertig"));
    return files;
}

} // namespace vek::setup
