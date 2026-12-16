#include "StartPanel.h"

#include "BusyStripe.h"
#include "Icons.h"
#include "Theme.h"

#include <QAbstractButton>
#include <QApplication>
#include <QDateTime>
#include <QDir>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFileIconProvider>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QIcon>
#include <QKeySequence>
#include <QLabel>
#include <QLocale>
#include <QMimeData>
#include <QPainter>
#include <QPainterPath>
#include <QStackedWidget>
#include <QTimer>
#include <QUrl>
#include <QVBoxLayout>

#include <algorithm>

namespace vek {

namespace {

// Farben der Startseite: folgen dem Farbschema (theme)
QColor textColor()
{
    return theme::color(theme::Ui::Text);
}
QColor mutedColor()
{
    return theme::color(theme::Ui::MutedText);
}
QColor faintColor()
{
    return theme::color(theme::Ui::FaintText);
}
QColor blueColor()
{
    return theme::color(theme::Ui::Blue);
}
// Schwacher Hinweis («Noch keine Dateien geöffnet», «hierher ziehen»), in beiden Schemen mindestens 4.5:1
QString hintHex()
{
    return theme::pick(QColor(0x62, 0x66, 0x6e), QColor(0x9b, 0xa0, 0xa8)).name();
}

QList<QString> localFiles(const QMimeData* mime)
{
    QList<QString> files;
    if (mime && mime->hasUrls())
        for (const QUrl& url : mime->urls())
            if (url.isLocalFile() && QFileInfo(url.toLocalFile()).isFile())
                files << url.toLocalFile();
    return files;
}

QFont scaled(const QFont& base, double factor, QFont::Weight weight = QFont::Normal)
{
    QFont f = base;
    f.setPointSizeF(base.pointSizeF() * factor);
    f.setWeight(weight);
    return f;
}

// Zeile der Startseite: Symbol, Titel, darunter optional ein Hinweis, rechts Kürzel oder Datum; hell hinterlegt unter
// der Maus und mit der Tastatur erreichbar
class StartRow : public QAbstractButton {
public:
    StartRow(const QIcon& icon, const QString& title, const QString& subtitle, const QString& trailing, int iconSize, QWidget* parent)
        : QAbstractButton(parent), m_title(title), m_subtitle(subtitle), m_trailing(trailing), m_iconSize(iconSize)
    {
        setIcon(icon);
        setText(title);
        setCursor(Qt::PointingHandCursor);
        setFocusPolicy(Qt::TabFocus);
        setAttribute(Qt::WA_Hover);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    }
    QSize sizeHint() const override { return {260, m_subtitle.isEmpty() ? 38 : 54}; }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF box = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
        if (isEnabled() && (isDown() || underMouse() || hasFocus())) {
            QPainterPath shape;
            shape.addRoundedRect(box, 5, 5);
            p.fillPath(shape, theme::color(isDown() ? theme::Ui::PanelPressed : theme::Ui::PanelHover));
        }
        const int pad = 10;
        const QRect iconRect(pad, (height() - m_iconSize) / 2, m_iconSize, m_iconSize);
        icon().paint(&p, iconRect, Qt::AlignCenter, isEnabled() ? QIcon::Normal : QIcon::Disabled);
        int right = width() - pad;
        if (!m_trailing.isEmpty()) {
            p.setFont(scaled(font(), 0.92));
            p.setPen(mutedColor());
            const int w = p.fontMetrics().horizontalAdvance(m_trailing);
            p.drawText(QRect(right - w, 0, w, height()), Qt::AlignVCenter | Qt::AlignRight, m_trailing);
            right -= w + 16;
        }
        const int left = iconRect.right() + 12;
        const int textWidth = std::max(10, right - left);
        const QFont titleFont = scaled(font(), 1.0, m_subtitle.isEmpty() ? QFont::Normal : QFont::DemiBold);
        p.setFont(titleFont);
        p.setPen(isEnabled() ? textColor() : faintColor());
        const QFontMetrics tm(titleFont);
        if (m_subtitle.isEmpty()) {
            p.drawText(QRect(left, 0, textWidth, height()), Qt::AlignVCenter | Qt::AlignLeft,
                       tm.elidedText(m_title, Qt::ElideRight, textWidth));
            return;
        }
        const QFont subFont = scaled(font(), 0.92);
        const QFontMetrics sm(subFont);
        const int block = tm.height() + 2 + sm.height();
        const int top = (height() - block) / 2;
        p.drawText(QRect(left, top, textWidth, tm.height()), Qt::AlignVCenter | Qt::AlignLeft,
                   tm.elidedText(m_title, Qt::ElideRight, textWidth));
        p.setFont(subFont);
        p.setPen(isEnabled() ? mutedColor() : faintColor());
        p.drawText(QRect(left, top + tm.height() + 2, textWidth, sm.height()), Qt::AlignVCenter | Qt::AlignLeft,
                   sm.elidedText(m_subtitle, Qt::ElideMiddle, textWidth));
    }

private:
    QString m_title;
    QString m_subtitle;
    QString m_trailing;
    int m_iconSize = 20;
};

// Abschnittsüberschrift: klein, gesperrt, in Grossbuchstaben
QLabel* sectionLabel(const QString& text, QWidget* parent)
{
    auto* label = new QLabel(text.toUpper(), parent);
    QFont f = scaled(parent->font(), 0.85, QFont::DemiBold);
    f.setLetterSpacing(QFont::AbsoluteSpacing, 1.2);
    label->setFont(f);
    theme::bind(label, [label] { label->setStyleSheet(QStringLiteral("color: %1; padding-left: 10px;").arg(mutedColor().name())); });
    return label;
}

// Beim Ziehen von Dateien: gestrichelter Rahmen über der ganzen Fläche
class DropOverlay : public QWidget {
public:
    explicit DropOverlay(QWidget* parent) : QWidget(parent)
    {
        setAttribute(Qt::WA_TransparentForMouseEvents);
        hide();
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF box = QRectF(rect()).adjusted(14, 14, -14, -14);
        QPainterPath shape;
        shape.addRoundedRect(box, 10, 10);
        QColor veil = blueColor();
        veil.setAlpha(theme::isDark() ? 40 : 22);
        p.fillPath(shape, veil);
        p.setPen(QPen(blueColor(), 2.0, Qt::DashLine));
        p.drawPath(shape);
        p.setPen(blueColor());
        p.setFont(scaled(font(), 1.3, QFont::DemiBold));
        p.drawText(box, Qt::AlignCenter, QCoreApplication::translate("vek::StartPanel", "Zum Öffnen loslassen"));
    }
};

QString shortcutText(QKeySequence::StandardKey key)
{
    return QKeySequence(key).toString(QKeySequence::NativeText);
}

} // namespace

StartPanel::StartPanel(QWidget* parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("startPanel"));
    // Liegt im selben Stapel wie die Dokumentfenster: ihre Mindestgrösse darf das Hauptfenster nicht verbreitern
    // (in einem sehr kleinen Fenster wird die Startseite eben abgeschnitten)
    setMinimumSize(1, 1);
    setAcceptDrops(true);
    setAttribute(Qt::WA_StyledBackground, true);
    theme::bind(this, [this] { setStyleSheet(theme::css(QStringLiteral("QWidget#startPanel { background: @panel; }"))); });

    // Inhalt mittig, höchstens 920 Punkte breit, etwas über der Mitte
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(32, 24, 32, 24);
    outer->addStretch(2);
    auto* row = new QHBoxLayout;
    row->addStretch(1);
    auto* content = new QWidget(this);
    content->setMaximumWidth(920);
    content->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    row->addWidget(content, 8);
    row->addStretch(1);
    outer->addLayout(row);
    outer->addStretch(5);

    auto* column = new QVBoxLayout(content);
    column->setContentsMargins(0, 0, 0, 0);
    column->setSpacing(26);

    // Kopf: Zeichen, Name, Version
    auto* head = new QHBoxLayout;
    head->setSpacing(14);
    auto* mark = new QLabel(content);
    mark->setPixmap(QIcon(QStringLiteral(":/brand/tangenta.svg")).pixmap(QSize(44, 44)));
    head->addWidget(mark);
    auto* names = new QVBoxLayout;
    names->setSpacing(0);
    auto* title = new QLabel(QStringLiteral("TANGENTA"), content);
    title->setObjectName(QStringLiteral("startTitle"));
    QFont titleFont = scaled(font(), 1.75, QFont::DemiBold);
    titleFont.setLetterSpacing(QFont::AbsoluteSpacing, 2.5);
    title->setFont(titleFont);
    names->addWidget(title);
    const QString version = QApplication::applicationVersion();
    auto* versionLabel = new QLabel(version.isEmpty() ? QString() : tr("Version %1").arg(version), content);
    names->addWidget(versionLabel);
    head->addLayout(names, 1);
    column->addLayout(head);

    m_pages = new QStackedWidget(content);
    column->addWidget(m_pages);

    // Startseite: links Start und Hilfe, rechts zuletzt geöffnet
    m_home = new QWidget(m_pages);
    auto* columns = new QHBoxLayout(m_home);
    columns->setContentsMargins(0, 0, 0, 0);
    columns->setSpacing(40);
    auto* left = new QVBoxLayout;
    left->setContentsMargins(0, 0, 0, 0);
    left->setSpacing(2);
    left->addWidget(sectionLabel(tr("Start"), m_home));
    left->addSpacing(4);
    auto* newRow = new StartRow(icon(QStringLiteral("doc-new")), tr("Neues Dokument …"), {}, shortcutText(QKeySequence::New), 20, m_home);
    newRow->setObjectName(QStringLiteral("startNew"));
    auto* openRow = new StartRow(icon(QStringLiteral("doc-open")), tr("Öffnen …"), {}, shortcutText(QKeySequence::Open), 20, m_home);
    openRow->setObjectName(QStringLiteral("startOpen"));
    auto* templateRow = new StartRow(icon(QStringLiteral("doc-template")), tr("Neu aus Vorlage …"), {}, {}, 20, m_home);
    templateRow->setObjectName(QStringLiteral("startTemplate"));
    left->addWidget(newRow);
    left->addWidget(templateRow);
    left->addWidget(openRow);
    left->addSpacing(22);
    left->addWidget(sectionLabel(tr("Hilfe"), m_home));
    left->addSpacing(4);
    auto* helpRow = new StartRow(icon(QStringLiteral("help-contents")), tr("Erste Schritte"), {}, shortcutText(QKeySequence::HelpContents), 20, m_home);
    helpRow->setObjectName(QStringLiteral("startHelp"));
    auto* videoRow = new StartRow(icon(QStringLiteral("help-video")), tr("Tutorial-Videos"), {}, {}, 20, m_home);
    videoRow->setObjectName(QStringLiteral("startVideos"));
    left->addWidget(helpRow);
    left->addWidget(videoRow);
    left->addStretch(1);
    auto* leftBox = new QWidget(m_home);
    leftBox->setLayout(left);
    leftBox->setFixedWidth(280);
    columns->addWidget(leftBox);
    connect(newRow, &QAbstractButton::clicked, this, &StartPanel::newRequested);
    connect(openRow, &QAbstractButton::clicked, this, &StartPanel::openRequested);
    connect(templateRow, &QAbstractButton::clicked, this, &StartPanel::templateRequested);
    connect(helpRow, &QAbstractButton::clicked, this, &StartPanel::helpRequested);
    connect(videoRow, &QAbstractButton::clicked, this, &StartPanel::videosRequested);

    auto* right = new QVBoxLayout;
    right->setSpacing(2);
    right->addWidget(sectionLabel(tr("Zuletzt geöffnet"), m_home));
    right->addSpacing(4);
    m_recentList = new QVBoxLayout;
    m_recentList->setSpacing(2);
    right->addLayout(m_recentList);
    m_recentEmpty = new QLabel(tr("Noch keine Dateien geöffnet."), m_home);
    right->addWidget(m_recentEmpty);
    auto* hint = new QLabel(tr("Dateien lassen sich auch einfach hierher ziehen."), m_home);
    hint->setWordWrap(true);
    right->addWidget(hint);
    right->addStretch(1);
    columns->addLayout(right, 1);
    m_pages->addWidget(m_home);

    // Laden: Datei, Ordner, Balken, Stand
    m_loading = new QWidget(m_pages);
    m_loading->setObjectName(QStringLiteral("startLoading"));
    auto* loading = new QVBoxLayout(m_loading);
    loading->setContentsMargins(10, 18, 10, 18);
    loading->setSpacing(6);
    auto* fileRow = new QHBoxLayout;
    fileRow->setSpacing(14);
    m_loadingIcon = new QLabel(m_loading);
    fileRow->addWidget(m_loadingIcon, 0, Qt::AlignTop);
    auto* fileText = new QVBoxLayout;
    fileText->setSpacing(2);
    m_loadingName = new QLabel(m_loading);
    m_loadingName->setObjectName(QStringLiteral("startLoadingName"));
    m_loadingName->setFont(scaled(font(), 1.3, QFont::DemiBold));
    fileText->addWidget(m_loadingName);
    m_loadingFolder = new QLabel(m_loading);
    // lange Pfade dürfen die Seite nicht verbreitern
    m_loadingFolder->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    m_loadingName->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    fileText->addWidget(m_loadingFolder);
    fileRow->addLayout(fileText, 1);
    loading->addLayout(fileRow);
    loading->addSpacing(14);
    m_stripe = new BusyStripe(m_loading);
    m_stripe->setObjectName(QStringLiteral("startStripe"));
    m_stripe->setFixedHeight(8);
    loading->addWidget(m_stripe);
    m_loadingStatus = new QLabel(m_loading);
    m_loadingStatus->setObjectName(QStringLiteral("startLoadingStatus"));
    loading->addWidget(m_loadingStatus);
    // Schriftfarben nach dem Farbschema, auch nach einem Wechsel
    theme::bind(this, [this, title, versionLabel, hint] {
        const QString text = QStringLiteral("color: %1;").arg(textColor().name());
        const QString muted = QStringLiteral("color: %1;").arg(mutedColor().name());
        title->setStyleSheet(text);
        versionLabel->setStyleSheet(muted);
        m_recentEmpty->setStyleSheet(QStringLiteral("color: %1; padding: 8px 10px;").arg(hintHex()));
        hint->setStyleSheet(QStringLiteral("color: %1; padding: 12px 10px 0px 10px;").arg(hintHex()));
        m_loadingName->setStyleSheet(text);
        m_loadingFolder->setStyleSheet(muted);
        m_loadingStatus->setStyleSheet(QStringLiteral("color: %1;").arg(theme::hex(theme::Ui::BarText)));
    });
    loading->addStretch(1);
    m_pages->addWidget(m_loading);

    m_dropOverlay = new DropOverlay(this);
    m_pages->setCurrentWidget(m_home);
    setRecentFiles({});
}

void StartPanel::setRecentFiles(const QStringList& files)
{
    while (QLayoutItem* item = m_recentList->takeAt(0)) {
        delete item->widget();
        delete item;
    }
    QFileIconProvider icons;
    int shown = 0;
    for (const QString& path : files) {
        if (shown == 8)
            break;
        const QFileInfo info(path);
        const bool exists = info.exists();
        const QString folder = QDir::toNativeSeparators(info.absolutePath());
        const QString when = exists ? QLocale().toString(info.lastModified(), QLocale::ShortFormat) : tr("nicht mehr vorhanden");
        auto* entry = new StartRow(exists ? icons.icon(info) : icon(QStringLiteral("doc-new")), info.fileName(), folder, when, 32, m_home);
        entry->setObjectName(QStringLiteral("startRecentEntry"));
        entry->setToolTip(QDir::toNativeSeparators(path));
        entry->setEnabled(exists);
        connect(entry, &QAbstractButton::clicked, this, [this, path] { emit fileRequested(path); });
        m_recentList->addWidget(entry);
        ++shown;
    }
    m_recentEmpty->setVisible(shown == 0);
}

void StartPanel::showLoading(const QString& what, const QString& detail)
{
    m_loadingWhat = what;
    const QFileInfo info(detail);
    if (!detail.isEmpty() && info.isAbsolute()) {
        m_loadingIcon->setPixmap(QFileIconProvider().icon(info).pixmap(QSize(48, 48)));
        m_loadingIcon->show();
        m_loadingName->setText(info.fileName());
        m_loadingFolder->setText(QDir::toNativeSeparators(info.absolutePath()));
        m_loadingFolder->show();
    } else {
        m_loadingIcon->hide();
        m_loadingName->setText(detail.isEmpty() ? what : detail);
        m_loadingFolder->hide();
    }
    setProgress(0, 0);
    m_pages->setCurrentWidget(m_loading);
}

void StartPanel::setProgress(int done, int total)
{
    m_stripe->setProgress(done, total);
    updateLoadingStatus();
}

void StartPanel::updateLoadingStatus()
{
    const int total = m_stripe->total();
    m_loadingStatus->setText(total > 0 ? QStringLiteral("%1  %2 %").arg(m_loadingWhat).arg(qRound(100.0 * m_stripe->done() / total))
                                       : m_loadingWhat);
}

void StartPanel::hideLoading()
{
    m_pages->setCurrentWidget(m_home);
}

bool StartPanel::isLoading() const
{
    return m_pages->currentWidget() == m_loading;
}

void StartPanel::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    m_dropOverlay->setGeometry(rect());
}

void StartPanel::dragEnterEvent(QDragEnterEvent* event)
{
    if (isLoading() || localFiles(event->mimeData()).isEmpty())
        return;
    event->acceptProposedAction();
    m_dropOverlay->setGeometry(rect());
    m_dropOverlay->raise();
    m_dropOverlay->show();
}

void StartPanel::dragLeaveEvent(QDragLeaveEvent* event)
{
    QWidget::dragLeaveEvent(event);
    m_dropOverlay->hide();
}

void StartPanel::dropEvent(QDropEvent* event)
{
    m_dropOverlay->hide();
    const QList<QString> files = localFiles(event->mimeData());
    if (files.isEmpty() || isLoading())
        return;
    event->acceptProposedAction();
    // Erst nach dem Ablegen öffnen: Rückfragen und Fehlermeldungen nicht mitten im Ziehen des Systems
    QTimer::singleShot(0, this, [this, files] {
        for (const QString& path : files)
            emit fileRequested(path);
    });
}

} // namespace vek
