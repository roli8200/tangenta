#include "Splash.h"
#include "BuildInfo.h"
#include "DirectMlDownload.h"
#include "StartupTrace.h"

#include "Perspective.h"
#include "Season.h"
#include "SimpleElements.h"
#include "SimpleGraphics.h"
#include "Theme.h"

#include <QApplication>
#include <QFileInfo>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFontMetricsF>
#include <QGridLayout>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QScreen>
#include <QSvgRenderer>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <numbers>
#include <tuple>

namespace vek {

namespace splash {

namespace {

const QColor kBackground(0x0e, 0x11, 0x15);
const QColor kRed(0xd6, 0x26, 0x24);
const QColor kOrange(0xff, 0x8c, 0x42);
const QColor kWhite(0xf2, 0xf4, 0xf6);
const QColor kMuted(0x9a, 0xa4, 0xb2);
// Name der Ausgabe: warmes Gold, oben heller (passt zu Rot und Orange)
const QColor kGoldLight(0xff, 0xe2, 0xa6);
const QColor kGold(0xf3, 0xae, 0x52);

QColor mixColor(const QColor& a, const QColor& b, double t)
{
    return QColor::fromRgbF(float(a.redF() + (b.redF() - a.redF()) * t), float(a.greenF() + (b.greenF() - a.greenF()) * t),
                            float(a.blueF() + (b.blueF() - a.blueF()) * t));
}

QFont font(double pixelSize, int weight, double spacing = 0.0)
{
    QFont f = QApplication::font();
    f.setPixelSize(int(std::lround(pixelSize)));
    f.setWeight(QFont::Weight(weight));
    if (spacing != 0.0)
        f.setLetterSpacing(QFont::AbsoluteSpacing, spacing);
    return f;
}

// Rechts: Fächer aus Geraden, deren Hülle eine Kurve bildet (wie im Zeichen), darüber eine
// Bézierkurve mit Knoten und Anfassern
void drawArt(QPainter& p)
{
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    const int n = 34;
    for (int i = 0; i <= n; ++i) {
        const double t = double(i) / n;
        QColor c = mixColor(kRed, kOrange, t);
        c.setAlphaF(float(0.18 + 0.32 * std::sin(t * std::numbers::pi)));
        p.setPen(QPen(c, 1.1));
        p.drawLine(QPointF(372 + 300 * t, 420), QPointF(680, 410 - 330 * t));
    }
    QPainterPath curve;
    const QPointF a(392, 318), c1(452, 150), c2(560, 330), b(640, 132);
    curve.moveTo(a);
    curve.cubicTo(c1, c2, b);
    QLinearGradient g(a, b);
    g.setColorAt(0, kRed);
    g.setColorAt(1, kOrange);
    p.setPen(QPen(QBrush(g), 3.2, Qt::SolidLine, Qt::RoundCap));
    p.setBrush(Qt::NoBrush);
    p.drawPath(curve);
    QPen handle(QColor(255, 255, 255, 110), 1.0, Qt::DashLine);
    p.setPen(handle);
    p.drawLine(a, c1);
    p.drawLine(b, c2);
    p.setPen(QPen(QColor(255, 255, 255, 200), 1.2));
    p.setBrush(kBackground);
    for (const QPointF& h : {c1, c2})
        p.drawEllipse(h, 4.0, 4.0);
    p.setBrush(kWhite);
    p.setPen(QPen(kBackground, 1.2));
    for (const QPointF& node : {a, b})
        p.drawRect(QRectF(node.x() - 4.5, node.y() - 4.5, 9, 9));
    p.restore();
}

// Name der Ausgabe (ROKA 18.12.2026) unter der Versionszeile, rechtsbündig an deren Ende (right): Kapitälchen in Gold
// mit kleinem Funkeln davor
void drawReleaseName(QPainter& p, qreal right, qreal baseline, const QString& name)
{
    const double spacing = 1.3;
    QFont f = font(14.5, QFont::DemiBold, spacing);
    f.setCapitalization(QFont::SmallCaps);
    const QFontMetricsF fm(f);
    const qreal x = std::max(48.0 + 16.0, right - (fm.horizontalAdvance(name) - spacing));
    QLinearGradient gold(0, baseline - fm.capHeight(), 0, baseline);
    gold.setColorAt(0, kGoldLight);
    gold.setColorAt(1, kGold);
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    p.setFont(f);
    p.setPen(QPen(QBrush(gold), 1));
    p.drawText(QPointF(x, baseline), name);
    // Funkeln: vierzackiger Stern mit eingezogenen Seiten, dazu ein kleiner Punkt
    const QPointF c(x - 10.5, baseline - fm.capHeight() * 0.55);
    const double r = 4.6;
    QPainterPath star;
    star.moveTo(c.x(), c.y() - r);
    star.quadTo(c, QPointF(c.x() + r * 0.8, c.y()));
    star.quadTo(c, QPointF(c.x(), c.y() + r));
    star.quadTo(c, QPointF(c.x() - r * 0.8, c.y()));
    star.quadTo(c, QPointF(c.x(), c.y() - r));
    p.setPen(Qt::NoPen);
    p.setBrush(kGoldLight);
    p.drawPath(star);
    p.setBrush(kGold);
    p.drawEllipse(QPointF(c.x() - 6.2, c.y() - 3.6), 0.9, 0.9);
    p.restore();
}

} // namespace

QSize size()
{
    return {680, 420};
}

QString versionLine()
{
    const QString version = QApplication::applicationVersion();
    if (version.isEmpty())
        return QStringLiteral("TANGENTA");
    // «Build» wie in der Dateiversion, nicht übersetzt
    const QString line = QObject::tr("Version %1").arg(version);
    return buildNumber() > 0 ? line + QStringLiteral(" · Build %1").arg(buildNumber()) : line;
}

QPixmap render(qreal dpr, const QString& status)
{
    startuptrace::Steps steps;
    steps.next("Startbild: Hintergrund");
    const QSize s = size();
    QPixmap pixmap(s * dpr);
    pixmap.setDevicePixelRatio(dpr);
    QPainter p(&pixmap);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::TextAntialiasing);
    p.fillRect(QRect(QPoint(0, 0), s), kBackground);
    for (const auto& [center, radius, color] :
         {std::tuple{QPointF(520, 210), 430.0, QColor(214, 38, 36, 70)}, std::tuple{QPointF(640, 60), 260.0, QColor(255, 140, 66, 45)}}) {
        QRadialGradient glow(center, radius);
        glow.setColorAt(0, color);
        glow.setColorAt(1, QColor(0, 0, 0, 0));
        p.fillRect(QRect(QPoint(0, 0), s), glow);
    }
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(154, 164, 178, 22));
    for (int x = 12; x < s.width(); x += 24)
        for (int y = 12; y < s.height(); y += 24)
            p.drawRect(QRectF(x, y, 1.6, 1.6));
    drawArt(p);

    steps.next("Startbild: Zeichen und Name");
    // Zeichen und Name
    QSvgRenderer mark(QStringLiteral(":/brand/tangenta-mark.svg"));
    mark.render(&p, QRectF(48, 52, 88, 88));
    // Saison (Season.h): Mütze auf der Fläche der Linien (22..98 von 120)
    season::overlayMark(p, QRectF(48 + 88.0 * 22 / 120, 52 + 88.0 * 22 / 120, 88.0 * 76 / 120, 88.0 * 76 / 120));
    p.setPen(kWhite);
    p.setFont(font(50, QFont::ExtraBold, 6));
    p.drawText(QPointF(156, 108), QStringLiteral("TANGENTA"));
    p.setPen(kOrange);
    p.setFont(font(13.5, QFont::DemiBold, 4.5));
    p.drawText(QPointF(159, 134), QObject::tr("VEKTORGRAFIK · LAYOUT · BILD").toUpper());

    steps.next("Startbild: Version, Fusszeile");
    QLinearGradient bar(48, 0, 228, 0);
    bar.setColorAt(0, kRed);
    bar.setColorAt(1, kOrange);
    p.fillRect(QRectF(48, 182, 180, 4), bar);
    p.setPen(kWhite);
    const QFont versionFont = font(19, QFont::DemiBold);
    const QString version = versionLine();
    p.setFont(versionFont);
    p.drawText(QPointF(48, 222), version);
    // Name der Ausgabe darunter, die Zeile «Frei und kostenlos …» rückt dafür etwas nach unten
    qreal freeLine = 248;
    if (const QString release = releaseName(); !release.isEmpty()) {
        drawReleaseName(p, 48 + QFontMetricsF(versionFont).horizontalAdvance(version), 245, release);
        freeLine = 280;
    }
    p.setPen(kMuted);
    p.setFont(font(14.5, QFont::Normal));
    p.drawText(QPointF(48, freeLine), QObject::tr("Frei und kostenlos für Windows, Linux und macOS"));

    // Fusszeile
    p.setPen(QColor(255, 255, 255, 28));
    p.drawLine(QPointF(48, 372), QPointF(s.width() - 48, 372));
    p.setFont(font(12.5, QFont::Normal));
    p.setPen(kMuted);
    const QRectF foot(48, 380, s.width() - 96, 24);
    p.drawText(foot, Qt::AlignLeft | Qt::AlignVCenter, status);
    p.drawText(foot, Qt::AlignRight | Qt::AlignVCenter, QObject::tr("© Roland Käser (InterSoft Networks) · GPLv3"));
    p.setPen(QColor(255, 255, 255, 20));
    p.setBrush(Qt::NoBrush);
    p.drawRect(QRectF(0.5, 0.5, s.width() - 1, s.height() - 1));
    return pixmap;
}

} // namespace splash

SplashScreen::SplashScreen() : QWidget(nullptr, Qt::SplashScreen | Qt::FramelessWindowHint)
{
    const QScreen* screen = QGuiApplication::primaryScreen();
    setPixmap(splash::render(screen ? screen->devicePixelRatio() : 1.0));
    // mittig auf dem Hauptbildschirm (wie QSplashScreen)
    if (screen)
        move(screen->geometry().center() - rect().center());
}

void SplashScreen::setPixmap(const QPixmap& pixmap)
{
    m_pixmap = pixmap;
    setFixedSize((QSizeF(pixmap.size()) / pixmap.devicePixelRatio()).toSize());
    if (isVisible())
        repaint();
}

void SplashScreen::setStatus(const QString& status)
{
    setPixmap(splash::render(devicePixelRatioF(), status));
    QApplication::processEvents();
}

void SplashScreen::finish(QWidget* mainWindow)
{
    Q_UNUSED(mainWindow);
    close();
}

void SplashScreen::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.drawPixmap(0, 0, m_pixmap);
}

void SplashScreen::mousePressEvent(QMouseEvent*)
{
    hide(); // Klick schliesst das Startbild (wie QSplashScreen)
}

void showAbout(QWidget* parent)
{
    QDialog dialog(parent);
    dialog.setObjectName(QStringLiteral("aboutDialog"));
    dialog.setProperty("helpButton", false); // Startbild bis an den Rand: kein «?»-Streifen darüber (F1 gilt)
    dialog.setWindowTitle(QObject::tr("Über TANGENTA"));
    auto* layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(0, 0, 0, 10);
    layout->setSpacing(6);
    auto* image = new QLabel(&dialog);
    image->setObjectName(QStringLiteral("splash"));
    {
        // Ohne die Fusszeile des Startbilds (tangenta.ch und © stehen gleich darunter): so passt das Fenster auf 1366 x 768
        const qreal dpr = dialog.devicePixelRatioF();
        QPixmap cropped = splash::render(dpr, QStringLiteral("tangenta.ch")).copy(QRect(0, 0, qRound(680 * dpr), qRound(366 * dpr)));
        cropped.setDevicePixelRatio(dpr);
        image->setPixmap(cropped);
    }
    layout->addWidget(image);
    auto* text = new QLabel(&dialog);
    text->setObjectName(QStringLiteral("aboutText"));
    text->setTextFormat(Qt::RichText);
    text->setOpenExternalLinks(true);
    text->setWordWrap(true);
    text->setContentsMargins(20, 8, 20, 0);
    text->setText(QObject::tr("<p><b>TANGENTA %1</b> – Vektorgrafik, Layout und Bildbearbeitung.<br>"
                              "Qt %2 · %3</p>"
                              "<p>Freie Software unter der GNU General Public License, Version 3.<br>"
                              "© Roland Käser (InterSoft Networks), Frauenfeld</p>"
                              "<p><a href=\"https://tangenta.ch\">tangenta.ch</a> · "
                              "<a href=\"https://github.com/roli8200/tangenta\">Quellcode auf GitHub</a></p>")
                      .arg(versionWithRelease(QApplication::applicationVersion()).toHtmlEscaped(), QString::fromLatin1(qVersion()),
                           QSysInfo::prettyProductName()));
    layout->addWidget(text);
    // Links sichtbar halten: Stylesheet und Schema überschreiben die Link-Farbe der Palette (die verlinkten Namen standen
    // weiss auf weiss). Darum die Farbe direkt an jedes <a> schreiben; die übersetzten Texte bleiben gleich.
    const QString linkColor = theme::hex(theme::Ui::Blue);
    text->setText(text->text().replace(QStringLiteral("</p><p><a href="), QStringLiteral("<br><a href=")));
    text->setText(text->text().replace(QStringLiteral("<a href="), QStringLiteral("<a style=\"color:%1\" href=").arg(linkColor)));
    // Verwendete Bestandteile mit eigener Lizenz als saubere Liste (ROKA 17.12.2026): Name (Link), Version, Lizenz, wofür
    QString simpleIcons;
    for (const simple::graphics::Source& source : simple::graphics::sources())
        if (source.key == QLatin1String("si"))
            simpleIcons = source.version;
    auto* credits = new QWidget(&dialog);
    credits->setObjectName(QStringLiteral("aboutCredits"));
    auto* grid = new QGridLayout(credits);
    grid->setContentsMargins(20, 6, 20, 0);
    grid->setHorizontalSpacing(16);
    grid->setVerticalSpacing(1);
    auto cell = [&](const QString& t, int row, int col) {
        auto* l = new QLabel(t, credits);
        l->setTextFormat(Qt::RichText);
        l->setOpenExternalLinks(true);
        grid->addWidget(l, row, col, Qt::AlignLeft | Qt::AlignTop);
        return l;
    };
    int r = 0;
    {
        const QStringList heads = {QObject::tr("Bestandteil"), QObject::tr("Version"), QObject::tr("Lizenz"), QObject::tr("Verwendet für")};
        for (int c = 0; c < heads.size(); ++c)
            cell(QStringLiteral("<b>%1</b>").arg(heads.at(c).toHtmlEscaped()), r, c);
        ++r;
    }
    struct Row {
        QString name, url, version, license, use;
    };
    QList<Row> rows = {
        {QStringLiteral("Qt"), QStringLiteral("https://www.qt.io"), QString::fromLatin1(qVersion()), QStringLiteral("LGPL-3.0"),
         QObject::tr("Programmoberfläche")},
        {QStringLiteral("Tabler Icons"), QStringLiteral("https://tabler.io/icons"), simple::icons::version(), QStringLiteral("MIT"),
         QObject::tr("Symbole, © Paweł Kuna")},
        {QStringLiteral("Microsoft Fluent Emoji"), QStringLiteral("https://github.com/microsoft/fluentui-emoji"), QString(),
         QStringLiteral("MIT"), QObject::tr("Grafiken, © Microsoft Corporation")},
        // OpenMoji verlangt diese Nennung samt Lizenz
        {QStringLiteral("OpenMoji"), QStringLiteral("https://openmoji.org"), QString(), QStringLiteral("CC BY-SA 4.0"),
         QStringLiteral("the open-source emoji and icon project")},
        {QStringLiteral("Simple Icons"), QStringLiteral("https://simpleicons.org"), simpleIcons, QStringLiteral("CC0"),
         QObject::tr("Markenlogos; die Logos sind Marken ihrer Inhaber")},
        {QStringLiteral("ONNX Runtime"), QStringLiteral("https://onnxruntime.ai"), QString(), QStringLiteral("MIT"),
         QObject::tr("KI-Modelle")},
        {QStringLiteral("Open Image Denoise"), QStringLiteral("https://www.openimagedenoise.org"), QString(), QStringLiteral("Apache-2.0"),
         QObject::tr("Rauschminderung")},
    };
#ifdef Q_OS_WIN
    rows.append({QStringLiteral("Ghostscript"), QStringLiteral("https://www.ghostscript.com"), QString(), QStringLiteral("AGPL-3.0"),
                 QObject::tr("EPS- und PostScript-Import")});
    // DirectML (Microsoft, nicht quelloffen): nur wenn installiert (Offline-Setup, Setup oder Programm); die Lizenz liegt
    // als DirectML-LICENSE.txt daneben
    if (QFileInfo::exists(QCoreApplication::applicationDirPath() + QLatin1Char('/') + directml::dllName()))
        rows.append({QStringLiteral("DirectML"), QStringLiteral("https://github.com/microsoft/DirectML"), directml::source().version,
                     QStringLiteral("Microsoft DirectML License"), QObject::tr("KI auf der Grafikkarte")});
#endif
    for (const Row& row : rows) {
        cell(QStringLiteral("<a style=\"color:%1\" href=\"%2\">%3</a>").arg(linkColor, row.url, row.name.toHtmlEscaped()), r, 0);
        cell(row.version.isEmpty() ? QStringLiteral("–") : row.version.toHtmlEscaped(), r, 1);
        cell(row.license.toHtmlEscaped(), r, 2);
        cell(row.use.toHtmlEscaped(), r, 3);
        ++r;
    }
    grid->setColumnStretch(3, 1);
    auto* note = new QLabel(QObject::tr("Die Lizenztexte liegen als LICENSE-*.txt im Programmordner."), credits);
    grid->addWidget(note, r, 0, 1, 4);
    layout->addWidget(credits);
    // Perspektiven für Umsteiger: Markenhinweis
    auto* trademarks = new QLabel(perspective::trademarkNote(), &dialog);
    trademarks->setObjectName(QStringLiteral("aboutTrademarks"));
    trademarks->setWordWrap(true);
    trademarks->setContentsMargins(20, 0, 20, 0);
    layout->addWidget(trademarks);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, &dialog);
    buttons->setContentsMargins(20, 0, 20, 0);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    layout->addWidget(buttons);
    layout->setSizeConstraint(QLayout::SetFixedSize);
    dialog.exec();
}

} // namespace vek
