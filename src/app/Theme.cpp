#include "Theme.h"

#include "Options.h"
#include "TangentaStyle.h"

#include <QApplication>
#include <QEvent>
#include <QHash>
#include <QPointer>
#include <QProxyStyle>
#include <QRegularExpression>
#include <QSettings>
#include <QStyleFactory>
#include <QStyleHints>
#include <QTimer>
#include <QToolTip>
#include <QWidget>
#include <QWindow>

#include <algorithm>
#include <cmath>
#include <optional>

#ifdef Q_OS_WIN
#include <windows.h>
#include <dwmapi.h>
#endif

namespace vek::theme {

namespace {

struct Token {
    const char* name;
    QRgb light;
    QRgb dark;
};

// Reihenfolge wie Ui. Hell: die bisherigen Farben der Oberfläche. Dunkel: Schrift mindestens 4.5:1 gegen ihre Fläche.
constexpr Token kTokens[] = {
    {"bar", 0xf2f3f5, 0x303338},
    {"barBorder", 0xd5d8dc, 0x1e1f22},
    {"barSeparator", 0xcdd1d6, 0x4a4e55},
    {"barText", 0x3a3d42, 0xd4d7dc},
    {"hover", 0xe4ecf6, 0x3b4556},
    {"hoverBorder", 0xb8cbe2, 0x56678a},
    {"checked", 0xd3e0f0, 0x2c4466},
    {"checkedBorder", 0x91afd6, 0x4f78b0},
    {"field", 0xffffff, 0x1e2023},
    {"fieldBorder", 0xb3b9c1, 0x5a5f67},
    {"accent", 0x3d7bd6, 0x2f68c4},
    {"disabledText", 0x9aa0a8, 0x7a7f87},
    {"dropBorder", 0xdde0e4, 0x43474e},
    {"spinButton", 0xf7f8f9, 0x2a2c30},
    {"snapBorder", 0xc3c8ce, 0x5a5f67},
    {"menu", 0xffffff, 0x2d3035},
    {"menuBorder", 0xa9b0b9, 0x50545b},
    {"menuText", 0x1d1d1d, 0xe3e5e8},
    {"menuSelected", 0xdfeaf7, 0x2f4a70},
    {"menuSelectedBorder", 0xa9c3e3, 0x4a6fa3},
    {"menuSeparator", 0xe1e4e8, 0x43474d},
    {"panel", 0xf4f5f7, 0x232528},
    {"panelHover", 0xe6eef9, 0x2e3846},
    {"panelPressed", 0xd6e3f5, 0x34445c},
    {"text", 0x1d1f23, 0xe3e5e8},
    {"mutedText", 0x6b7079, 0xbcc0c6}, // dunkel 4.8:1 auch auf Registerseiten (#484b50)
    {"faintText", 0xa5aab2, 0x6f747c},
    {"blue", 0x2f6fcf, 0x7fb0f5},
    {"darkBlue", 0x1d3f73, 0x9cc2f5},
    {"heading", 0x1f4e9a, 0x8fb6f0},
    {"note", 0x444444, 0xb8bcc3},
    {"hint", 0x555555, 0xbcc0c6},
    {"success", 0x1e7b34, 0x6fcf87},
    {"error", 0xb3261e, 0xff8a80},
    {"warning", 0xa05a00, 0xf0b15a},
    {"glyph", 0x1d1d1d, 0xdcdfe4},
    {"desk", 0xffffff, 0x3c3f44},
    {"pageBorder", 0x9a9a9a, 0x1b1c1f},
    {"pageShadow", 0xc8c8c8, 0x26282b},
};
static_assert(std::size(kTokens) == std::size_t(Ui::Count), "kTokens folgt Ui");

// Zustand des Schemas
Scheme s_scheme = Scheme::Light;
bool s_applied = false;
bool s_dark = false;
// Stil vor dem Wechsel zu dunkel, um ihn beim Zurückschalten genau so wieder herzustellen
QString s_lightBase;
bool s_lightTangenta = true;
QPalette s_lightToolTip;

// Klassen, denen die Plattform eine eigene Palette gibt (Windows: Menüs und Menüleiste). Im dunklen Schema
// bekommen sie die dunkle Palette.
constexpr const char* kThemedClasses[] = {"QToolButton", "QAbstractButton", "QCheckBox", "QRadioButton", "QHeaderView",
                                          "QAbstractItemView", "QMessageBoxLabel", "QTabBar", "QLabel", "QGroupBox",
                                          "QMenu", "QMenuBar", "QTextEdit", "QTextControl", "QLineEdit"};

QPalette toolTipPalette()
{
    QPalette p = darkPalette();
    for (QPalette::ColorGroup group : {QPalette::Active, QPalette::Inactive, QPalette::Disabled}) {
        p.setColor(group, QPalette::Window, p.color(group, QPalette::ToolTipBase));
        p.setColor(group, QPalette::WindowText, p.color(group, QPalette::ToolTipText));
    }
    return p;
}

#ifdef Q_OS_WIN
// Titelleiste dunkel (Windows 10 ab 20H1: Attribut 20, ältere 19). Qt macht das ab 6.8 über das angefragte
// Schema selbst; hier zur Sicherheit auch, falls die Plattform den Wunsch nicht umsetzt.
void setDarkTitleBar(QWindow* window, bool dark)
{
    if (!window || !window->handle() || window->type() == Qt::Popup || window->type() == Qt::ToolTip)
        return;
    const auto hwnd = reinterpret_cast<HWND>(window->winId());
    const BOOL value = dark ? TRUE : FALSE;
    if (FAILED(DwmSetWindowAttribute(hwnd, 20, &value, sizeof(value))))
        DwmSetWindowAttribute(hwnd, 19, &value, sizeof(value));
}
#endif

bool nativeWindows()
{
#ifdef Q_OS_WIN
    return QGuiApplication::platformName() == QLatin1String("windows");
#else
    return false;
#endif
}

void updateTitleBars()
{
#ifdef Q_OS_WIN
    if (!nativeWindows())
        return;
    for (QWindow* w : QGuiApplication::topLevelWindows())
        setDarkTitleBar(w, s_dark);
#endif
}

void applyDarkWidgetPalettes()
{
    const QPalette dark = darkPalette();
    for (const char* name : kThemedClasses)
        if (QApplication::palette(name) != QApplication::palette())
            QApplication::setPalette(dark, name);
    QToolTip::setPalette(toolTipPalette());
}

// Hält das Schema, wenn die Plattform ihre Farben neu meldet (Systemschema gewechselt, Kurzinfo-Palette
// zurückgesetzt), und färbt die Titelleisten neu geöffneter Fenster
class Watcher : public QObject {
public:
    Watcher()
    {
        connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged, this, [this] { schedule(); });
    }

    void schedule()
    {
        if (m_pending)
            return;
        m_pending = true;
        QTimer::singleShot(0, this, [this] {
            m_pending = false;
            reassert();
        });
    }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        switch (event->type()) {
        case QEvent::ThemeChange:
            schedule();
            break;
#ifdef Q_OS_WIN
        case QEvent::Show:
            if (s_dark && watched->isWidgetType() && nativeWindows()) {
                auto* w = static_cast<QWidget*>(watched);
                if (w->isWindow())
                    setDarkTitleBar(w->windowHandle(), true);
            }
            break;
#endif
        default:
            break;
        }
        return QObject::eventFilter(watched, event);
    }

private:
    void reassert();
    bool m_pending = false;
};

Watcher* watcher()
{
    static QPointer<Watcher> instance;
    if (!instance && qApp) {
        instance = new Watcher;
        instance->setParent(qApp);
        qApp->installEventFilter(instance);
    }
    return instance;
}

void setDark(bool dark)
{
    watcher();
    if (dark == s_dark) {
        updateTitleBars();
        return;
    }
    s_dark = dark;
    if (dark) {
        QStyle* current = QApplication::style();
        s_lightTangenta = dynamic_cast<TangentaStyle*>(current) != nullptr;
        if (auto* proxy = qobject_cast<QProxyStyle*>(current); proxy && proxy->baseStyle())
            s_lightBase = proxy->baseStyle()->name();
        else
            s_lightBase = current ? current->name() : QString();
        s_lightToolTip = QToolTip::palette();
        // Erst die Palette, dann der Stil: das Neusetzen des Stils wendet die Stylesheets mit der neuen Palette an
        QApplication::setPalette(darkPalette());
        QApplication::setStyle(new TangentaStyle(QStyleFactory::create(QStringLiteral("Fusion"))));
        applyDarkWidgetPalettes();
    } else {
        // Palette der Plattform (wie vor dem Wechsel), dann der frühere Stil
        QApplication::setPalette(QPalette());
        QStyle* base = s_lightBase.isEmpty() ? nullptr : QStyleFactory::create(s_lightBase);
        if (s_lightTangenta)
            QApplication::setStyle(new TangentaStyle(base));
        else if (base)
            QApplication::setStyle(base);
        QApplication::setPalette(QPalette());
        QToolTip::setPalette(s_lightToolTip);
    }
    updateTitleBars();
    emit notifier()->changed(dark);
}

void Watcher::reassert()
{
    if (s_scheme == Scheme::System && systemPrefersDark() != s_dark) {
        setDark(!s_dark);
        return;
    }
    if (!s_dark)
        return;
    // Die Plattform hat ihre (hellen) Paletten neu gesetzt: dunkel wiederherstellen
    const QPalette dark = darkPalette();
    if (QApplication::palette().color(QPalette::Window) != dark.color(QPalette::Window))
        QApplication::setPalette(dark);
    applyDarkWidgetPalettes();
    updateTitleBars();
}

// --- Farbrechnung (sRGB <-> CIE Lab, D65) ---------------------------------------------------------

double toLinear(double c)
{
    return c <= 0.04045 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4);
}

double fromLinear(double c)
{
    c = std::clamp(c, 0.0, 1.0);
    return c <= 0.0031308 ? c * 12.92 : 1.055 * std::pow(c, 1.0 / 2.4) - 0.055;
}

struct Lab {
    double l, a, b;
};

Lab toLab(const QColor& c)
{
    const double r = toLinear(c.redF()), g = toLinear(c.greenF()), b = toLinear(c.blueF());
    const double x = (0.4124 * r + 0.3576 * g + 0.1805 * b) / 0.95047;
    const double y = 0.2126 * r + 0.7152 * g + 0.0722 * b;
    const double z = (0.0193 * r + 0.1192 * g + 0.9505 * b) / 1.08883;
    auto f = [](double t) { return t > 216.0 / 24389.0 ? std::cbrt(t) : (24389.0 / 27.0 * t + 16.0) / 116.0; };
    return {116.0 * f(y) - 16.0, 500.0 * (f(x) - f(y)), 200.0 * (f(y) - f(z))};
}

QColor fromLab(const Lab& lab, double alpha)
{
    const double fy = (lab.l + 16.0) / 116.0, fx = fy + lab.a / 500.0, fz = fy - lab.b / 200.0;
    auto inv = [](double t) { return t * t * t > 216.0 / 24389.0 ? t * t * t : (116.0 * t - 16.0) / (24389.0 / 27.0); };
    const double x = inv(fx) * 0.95047, y = inv(fy), z = inv(fz) * 1.08883;
    const double r = 3.2406 * x - 1.5372 * y - 0.4986 * z;
    const double g = -0.9689 * x + 1.8758 * y + 0.0415 * z;
    const double b = 0.0557 * x - 0.2040 * y + 1.0570 * z;
    QColor out = QColor::fromRgbF(float(fromLinear(r)), float(fromLinear(g)), float(fromLinear(b)), float(alpha));
    return out.toRgb();
}

double luminance(const QColor& c)
{
    return 0.2126 * toLinear(c.redF()) + 0.7152 * toLinear(c.greenF()) + 0.0722 * toLinear(c.blueF());
}

} // namespace

Notifier* notifier()
{
    static Notifier instance;
    return &instance;
}

Scheme setting()
{
    const int v = Options::instance().integer(QString::fromLatin1(SettingKey));
    return v == 0 ? Scheme::System : v == 2 ? Scheme::Dark : Scheme::Light;
}

bool isDark()
{
    return s_dark;
}

bool systemPrefersDark()
{
#ifdef Q_OS_WIN
    // Die Registry gilt auch dann, wenn TANGENTA bei der Plattform selbst ein Schema angefragt hat
    const QSettings personalize(QStringLiteral("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize"),
                                QSettings::NativeFormat);
    return personalize.value(QStringLiteral("AppsUseLightTheme"), 1).toInt() == 0;
#else
    return QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark;
#endif
}

void apply(Scheme scheme)
{
    s_scheme = scheme;
    s_applied = true;
    // Die Plattform färbt Titelleisten und Systemdialoge nach dem angefragten Schema
    QStyleHints* hints = QGuiApplication::styleHints();
    switch (scheme) {
    case Scheme::Light:
        hints->setColorScheme(Qt::ColorScheme::Light);
        break;
    case Scheme::Dark:
        hints->setColorScheme(Qt::ColorScheme::Dark);
        break;
    case Scheme::System:
        hints->unsetColorScheme();
        break;
    }
    setDark(scheme == Scheme::Dark || (scheme == Scheme::System && systemPrefersDark()));
}

void applySetting()
{
    // Läuft nach jeder Änderung der Optionen (auch bei jeder Dokumentänderung): nur bei neuer Wahl etwas tun
    const Scheme wanted = setting();
    if (s_applied && wanted == s_scheme)
        return;
    apply(wanted);
}

QPalette darkPalette()
{
    QPalette p;
    auto set = [&p](QPalette::ColorRole role, QRgb normal, QRgb disabled, std::optional<QRgb> inactive = std::nullopt) {
        p.setColor(QPalette::Active, role, QColor::fromRgb(normal));
        p.setColor(QPalette::Inactive, role, QColor::fromRgb(inactive.value_or(normal)));
        p.setColor(QPalette::Disabled, role, QColor::fromRgb(disabled));
    };
    set(QPalette::Window, 0x2b2d31, 0x2b2d31);
    set(QPalette::WindowText, 0xe3e5e8, 0x7c8189);
    set(QPalette::Base, 0x1f2124, 0x26282b);
    set(QPalette::AlternateBase, 0x26282c, 0x2a2c30);
    set(QPalette::ToolTipBase, 0x3b3e44, 0x3b3e44);
    set(QPalette::ToolTipText, 0xeef0f2, 0x9aa0a8);
    set(QPalette::PlaceholderText, 0x989da5, 0x6a6f77);
    set(QPalette::Text, 0xe3e5e8, 0x7c8189);
    set(QPalette::Button, 0x373a40, 0x303337);
    set(QPalette::ButtonText, 0xe3e5e8, 0x7c8189);
    set(QPalette::BrightText, 0xffffff, 0xffffff);
    set(QPalette::Light, 0x4c5056, 0x45484e);
    set(QPalette::Midlight, 0x3f4248, 0x3a3d42);
    // Mid dient auch als Farbe schwacher Hinweistexte: noch 4.5:1 auf Window
    set(QPalette::Mid, 0x989da5, 0x5c6168);
    set(QPalette::Dark, 0x1d1e21, 0x1d1e21);
    set(QPalette::Shadow, 0x101113, 0x101113);
    set(QPalette::Highlight, 0x2f68c4, 0x3a3d42, 0x3a4a62);
    set(QPalette::HighlightedText, 0xffffff, 0x9aa0a8, 0xe3e5e8);
    set(QPalette::Link, 0x7fb0f5, 0x5d7ca8);
    set(QPalette::LinkVisited, 0xb9a3e3, 0x7d6f99);
    set(QPalette::NoRole, 0x000000, 0x000000);
    set(QPalette::Accent, 0x2f68c4, 0x3a3d42, 0x3a4a62);
    return p;
}

void bind(QObject* context, std::function<void()> refresh)
{
    refresh();
    QObject::connect(notifier(), &Notifier::changed, context, [refresh = std::move(refresh)] { refresh(); });
}

QColor color(Ui role)
{
    const Token& t = kTokens[std::size_t(role)];
    return QColor::fromRgb(s_dark ? t.dark : t.light);
}

QString hex(Ui role)
{
    return color(role).name();
}

QColor pick(const QColor& light, const QColor& dark)
{
    return s_dark ? dark : light;
}

QColor adapt(const QColor& light)
{
    if (!s_dark)
        return light;
    Lab lab = toLab(light);
    // Helligkeit spiegeln und zusammendrücken: Weiss wird dunkles Grau, Schwarz helles Grau
    lab.l = 92.0 - 0.8 * lab.l;
    lab.a *= 0.85;
    lab.b *= 0.85;
    return fromLab(lab, light.alphaF());
}

QString css(const QString& sheet)
{
    // @name oder @{#hell|#dunkel}
    static const QRegularExpression token(QStringLiteral("@([A-Za-z]+)|@\\{(#[0-9a-fA-F]{6})\\|(#[0-9a-fA-F]{6})\\}"));
    static const QHash<QString, int> index = [] {
        QHash<QString, int> h;
        for (int i = 0; i < int(std::size(kTokens)); ++i)
            h.insert(QString::fromLatin1(kTokens[i].name), i);
        return h;
    }();
    QString out;
    out.reserve(sheet.size());
    qsizetype last = 0;
    for (auto it = token.globalMatch(sheet); it.hasNext();) {
        const QRegularExpressionMatch m = it.next();
        const QString name = m.captured(1);
        QString value;
        if (name.isEmpty())
            value = s_dark ? m.captured(3) : m.captured(2);
        else if (name == QLatin1String("arrowDown"))
            value = s_dark ? QStringLiteral(":/icons/arrow-down-light.svg") : QStringLiteral(":/icons/arrow-down.svg");
        else if (name == QLatin1String("arrowUp"))
            value = s_dark ? QStringLiteral(":/icons/arrow-up-light.svg") : QStringLiteral(":/icons/arrow-up.svg");
        else if (const auto found = index.constFind(name); found != index.constEnd())
            value = color(Ui(*found)).name();
        else
            continue;
        out += QStringView(sheet).mid(last, m.capturedStart() - last);
        out += value;
        last = m.capturedEnd();
    }
    out += QStringView(sheet).mid(last);
    return out;
}

QString hintStyle()
{
    // hell früher «palette(mid)» (etwa 2.5:1); jetzt in beiden Schemen mindestens 4.5:1 zur Fensterfläche
    return QStringLiteral("color: %1;").arg(s_dark ? hex(Ui::MutedText) : QStringLiteral("#62666e"));
}

double contrast(const QColor& a, const QColor& b)
{
    const double la = luminance(a), lb = luminance(b);
    return (std::max(la, lb) + 0.05) / (std::min(la, lb) + 0.05);
}

} // namespace vek::theme
