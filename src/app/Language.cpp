#include "Language.h"
#include "ResourcePacks.h"
#include "TemplateFields.h"

#include <QApplication>
#include <QMutex>
#include <QFont>
#include <QLibraryInfo>
#include <QLocale>
#include <QRegularExpression>
#include <QSettings>
#include <QTranslator>

namespace vek {

namespace {

const QString kSettingsKey = QStringLiteral("ui/language");

// Qts eigene deutsche Texte (Schliessen-Knopf der Andockfenster, Dateidialog …) in Schweizer Schreibweise: ss statt ß
class SwissQtTranslator : public QTranslator
{
public:
    QString translate(const char* context, const char* sourceText, const char* disambiguation = nullptr, int n = -1) const override
    {
        QString text = QTranslator::translate(context, sourceText, disambiguation, n);
        text.replace(QChar(0x00DF), QStringLiteral("ss"));
        text.replace(QChar(0x1E9E), QStringLiteral("SS"));
        return text;
    }
};

// Deutsch steht im Quelltext; nur die Mehrzahl braucht eine «Übersetzung»: «1 Effekt(e)» -> «1 Effekt»
class GermanPluralTranslator : public QTranslator
{
public:
    bool isEmpty() const override { return false; }
    QString translate(const char* context, const char* sourceText, const char* disambiguation = nullptr, int n = -1) const override
    {
        Q_UNUSED(context);
        Q_UNUSED(disambiguation);
        if (n < 0 || !sourceText)
            return {};
        const QString source = QString::fromUtf8(sourceText);
        if (!source.contains(QLatin1String("%n")) || !source.contains(QLatin1Char('(')))
            return {};
        return germanPlural(source, n);
    }
};

bool supported(const QString& code)
{
    for (const Language& l : languages())
        if (l.code == code)
            return true;
    return false;
}

} // namespace

QList<Language> languages()
{
    return {{QStringLiteral("de"), QStringLiteral("Deutsch")},
            {QStringLiteral("en"), QStringLiteral("English")},
            {QStringLiteral("fr"), QStringLiteral("Français")},
            {QStringLiteral("it"), QStringLiteral("Italiano")},
            {QStringLiteral("es"), QStringLiteral("Español")},
            {QStringLiteral("pt"), QStringLiteral("Português")},
            {QStringLiteral("zh"), QStringLiteral("简体中文")}};
}

QList<Language> installedLanguages()
{
    const QStringList packs = resourcepacks::languages();
    QList<Language> out;
    for (const Language& l : languages())
        if (l.code == QLatin1String("de") || packs.contains(l.code))
            out << l;
    return out;
}

QString resolveLanguage(const QString& chosen, const QStringList& systemLanguages, const QStringList& installed)
{
    const auto have = [&installed](const QString& code) { return code == QLatin1String("de") || installed.contains(code); };
    if (!chosen.isEmpty() && have(chosen))
        return chosen;
    // Erste Systemsprache, die TANGENTA kann ("de-CH" -> "de")
    for (const QString& ui : systemLanguages) {
        // Traditionelles Chinesisch (Taiwan, Hongkong) nicht mit der vereinfachten Fassung bedienen
        if (ui.startsWith(QLatin1String("zh"), Qt::CaseInsensitive)
            && (ui.contains(QLatin1String("Hant"), Qt::CaseInsensitive) || ui.contains(QLatin1String("TW"), Qt::CaseInsensitive)
                || ui.contains(QLatin1String("HK"), Qt::CaseInsensitive) || ui.contains(QLatin1String("MO"), Qt::CaseInsensitive)))
            continue;
        const QString code = ui.left(2).toLower();
        if (supported(code) && have(code))
            return code;
    }
    return have(QStringLiteral("en")) ? QStringLiteral("en") : QStringLiteral("de");
}

QString languageSetting()
{
    const QString code = QSettings().value(kSettingsKey).toString();
    return supported(code) ? code : QString();
}

void setLanguageSetting(const QString& code)
{
    QSettings settings;
    if (supported(code))
        settings.setValue(kSettingsKey, code);
    else
        settings.remove(kSettingsKey);
}

QString activeLanguage()
{
    // Fehlt das Sprachpaket der Wahl (im Setup abgewählt): Systemsprache, Englisch, Deutsch, ohne Meldung. Die Pakete
    // ändern sich nicht während des Laufs: einmal nachsehen (uiLocale() wird oft gerufen)
    static QMutex mutex;
    static QStringList installed;
    static bool known = false;
    QStringList codes;
    {
        QMutexLocker lock(&mutex);
        if (!known) {
            installed.clear();
            for (const Language& l : installedLanguages())
                installed << l.code;
            known = QCoreApplication::instance() != nullptr; // vor der QApplication: noch kein Programmordner
        }
        codes = installed;
    }
    return resolveLanguage(languageSetting(), QLocale::system().uiLanguages(), codes);
}

QLocale uiLocale()
{
    QLocale locale(activeLanguage());
    locale.setNumberOptions(QLocale::OmitGroupSeparator);
    return locale;
}

void applyLanguageFont(const QString& code)
{
    static const QFont original = QApplication::font();
    QFont font = original;
    if (code == QLatin1String("zh"))
        font.setFamilies({original.family(), QStringLiteral("Microsoft YaHei UI"), QStringLiteral("Microsoft YaHei"),
                          QStringLiteral("PingFang SC"), QStringLiteral("Noto Sans CJK SC"), QStringLiteral("Source Han Sans SC"),
                          QStringLiteral("WenQuanYi Micro Hei"), QStringLiteral("SimSun")});
    QApplication::setFont(font);
}

QString germanPlural(const QString& text, int n)
{
    // Endung direkt nach einem Buchstaben: Effekt(e), Stelle(n), Bild(er), Form(en), Bitmap(s)
    static const QRegularExpression ending(QStringLiteral("(\\p{L})\\((e|n|s|er|en)\\)"));
    QString out = text;
    out.replace(ending, n == 1 ? QStringLiteral("\\1") : QStringLiteral("\\1\\2"));
    return out;
}

void installTranslations()
{
    const QString code = activeLanguage();
    applyLanguageFont(code);
    templatefields::setFallbackLanguage(code);
    // Zahlen in Tabellen folgen der Region des Systems, nicht der Oberflächensprache (tablecalc, ROKA 16.12.2026)
    // Deutsch steht im Quelltext, braucht also nur die Mehrzahl und Qts eigene Texte
    if (code != QLatin1String("de")) {
        static QTranslator app;
        // Übersetzung als Sprachpaket neben dem Programm (lang/<sprache>.rcc): beim Start nur die aktive Sprache
        resourcepacks::ensureLanguage(code);
        if (app.load(QStringLiteral(":/i18n/tangenta_") + code))
            QApplication::installTranslator(&app);
    } else {
        static GermanPluralTranslator plural;
        QApplication::installTranslator(&plural);
    }
    // Qt-eigene Texte (Abbrechen, Ja/Nein, Dateidialog): erst neben der Anwendung
    // (Windows-Fassung) bzw. im App-Paket (macOS), sonst aus der Qt-Installation (Linux)
    static SwissQtTranslator qt;
    // Qt führt Chinesisch als zh_CN und Portugiesisch als pt_BR
    const QString qtCode = code == QLatin1String("zh") ? QStringLiteral("zh_CN") : code == QLatin1String("pt") ? QStringLiteral("pt_BR") : code;
    const QString name = QStringLiteral("qt_") + qtCode;
    if (qt.load(name, QApplication::applicationDirPath() + QStringLiteral("/translations"))
        || qt.load(name, QApplication::applicationDirPath() + QStringLiteral("/../Resources/translations"))
        || qt.load(name, QLibraryInfo::path(QLibraryInfo::TranslationsPath)))
        QApplication::installTranslator(&qt);
}

} // namespace vek
