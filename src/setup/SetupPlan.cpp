#include "SetupPlan.h"

#include "BundledFontIndex.h"

#include <QDir>
#include <QRegularExpression>

namespace vek::setup {

namespace {

QList<bundledfonts::Family> asFamilies(const Manifest& m)
{
    QList<bundledfonts::Family> out;
    for (const FontInfo& f : m.fonts) {
        bundledfonts::Family family;
        family.name = f.name;
        family.category = f.category;
        family.license = f.license;
        family.bytes = f.bytes;
        out << family;
    }
    return out;
}

bool isTrue(const QString& value)
{
    const QString v = value.trimmed().toLower();
    return v == QLatin1String("1") || v == QLatin1String("yes") || v == QLatin1String("true") || v == QLatin1String("ja");
}

QStringList splitList(const QString& value)
{
    static const QRegularExpression separators(QStringLiteral("[,;]"));
    QStringList out;
    for (const QString& part : value.split(separators, Qt::SkipEmptyParts))
        if (!part.trimmed().isEmpty())
            out << part.trimmed();
    return out;
}

// All/None/Liste gegen die vorhandenen Werte (gross/klein egal); unbekannte in unknown
QSet<QString> pick(const QString& spec, const QStringList& available, QStringList* unknown)
{
    QSet<QString> out;
    for (const QString& part : splitList(spec)) {
        if (part.compare(QLatin1String("All"), Qt::CaseInsensitive) == 0) {
            for (const QString& a : available)
                out.insert(a);
            continue;
        }
        if (part.compare(QLatin1String("None"), Qt::CaseInsensitive) == 0)
            continue;
        bool found = false;
        for (const QString& a : available)
            if (a.compare(part, Qt::CaseInsensitive) == 0) {
                out.insert(a);
                found = true;
            }
        if (!found && unknown)
            *unknown << part;
    }
    return out;
}

QString listSpec(const QSet<QString>& chosen, const QStringList& available)
{
    QStringList parts;
    for (const QString& a : available)
        if (chosen.contains(a))
            parts << a;
    if (parts.isEmpty())
        return QStringLiteral("None");
    if (parts.size() == available.size())
        return QStringLiteral("All");
    return parts.join(QLatin1Char(','));
}

QString driveOf(const QString& path)
{
    const QString p = QDir::fromNativeSeparators(path);
    if (p.size() >= 2 && p.at(1) == QLatin1Char(':'))
        return p.left(2).toUpper() + QLatin1Char('/');
    if (p.startsWith(QLatin1String("//"))) { // \\server\freigabe
        const QStringList parts = p.mid(2).split(QLatin1Char('/'), Qt::SkipEmptyParts);
        if (parts.size() >= 2)
            return QStringLiteral("//%1/%2/").arg(parts.at(0), parts.at(1));
    }
    return p.left(1) == QLatin1String("/") ? QStringLiteral("/") : p;
}

} // namespace

SetupPlan::SetupPlan(Manifest manifest) : m_manifest(std::move(manifest))
{
    folder = defaultFolder();
    applyTypical();
}

QString SetupPlan::defaultFolder()
{
    QString programFiles = qEnvironmentVariable("ProgramW6432");
    if (programFiles.isEmpty())
        programFiles = qEnvironmentVariable("ProgramFiles", QStringLiteral("C:\\Program Files"));
    return QDir::toNativeSeparators(programFiles + QStringLiteral("\\TANGENTA"));
}

void SetupPlan::setUiLanguage(const QString& language)
{
    m_uiLanguage = language;
    if (typical)
        applyTypical();
}

QString SetupPlan::typicalTemplateLanguage(const QStringList& uiLanguages, const QStringList& available)
{
    for (const QString& ui : uiLanguages) {
        const QString code = ui.left(2).toLower();
        if (available.contains(code))
            return code;
    }
    for (const QString& fallback : {QStringLiteral("en"), QStringLiteral("de")})
        if (available.contains(fallback))
            return fallback;
    return available.value(0);
}

QList<QPair<QString, QString>> SetupPlan::familyList() const
{
    QList<QPair<QString, QString>> out;
    for (const FontInfo& f : m_manifest.fonts)
        out.append({f.name, f.category});
    return out;
}

QStringList SetupPlan::fontFamilies() const
{
    QStringList out;
    for (const FontInfo& f : m_manifest.fonts)
        out << f.name;
    return out;
}

void SetupPlan::applyTypical()
{
    models.clear();
    for (const ModelInfo& m : m_manifest.models)
        if (!m.always)
            models.insert(m.file);
    const QStringList families = fontFamilies();
    fonts = QSet<QString>(families.cbegin(), families.cend());
    templateLangs.clear();
    const QString lang = typicalTemplateLanguage({m_uiLanguage}, m_manifest.templateLanguages());
    if (!lang.isEmpty())
        templateLangs.insert(lang);
    const QStringList cats = m_manifest.templateCategories();
    templateCats = QSet<QString>(cats.cbegin(), cats.cend());
    const QStringList uiCodes = m_manifest.uiLanguageCodes();
    uiLangs = QSet<QString>(uiCodes.cbegin(), uiCodes.cend());
    directMl = directMlAvailable() || m_installed.directMlPresent;
}

void SetupPlan::setInstalled(const InstalledState& state)
{
    m_installed = state;
    directMl = directMlAvailable() || state.directMlPresent;
    if (state.updateCheck >= 0)
        updateCheck = state.updateCheck == 1;
    if (!state.installed && state.legacyBundleKey.isEmpty()) {
        action = Action::Install;
        return;
    }
    action = state.sameVersion ? Action::Modify : Action::Upgrade;
    if (!state.folder.isEmpty())
        folder = state.folder;
    desktopShortcut = state.desktopShortcut;
    associate = state.associate;
    keepSetup = state.setupKept;
    reset();
}

bool SetupPlan::directMlAvailable() const
{
    return m_installed.gpu && (!m_manifest.offline() || m_manifest.directMlEmbedded);
}

bool SetupPlan::directMlOffered() const
{
    return directMlAvailable() || m_installed.directMlPresent;
}

void SetupPlan::applyInteractiveDefaults()
{
    if (!m_installed.installed && m_installed.legacyBundleKey.isEmpty())
        desktopShortcut = true;
}

void SetupPlan::reset()
{
    applyTypical();
    if (!m_installed.installed)
        return;
    // Wie installiert: was die letzte Installation festgehalten hat (fehlt es, bleibt die typische Auswahl)
    const QList<bundledfonts::Family> all = asFamilies(m_manifest);
    if (!m_installed.fonts.isEmpty()) {
        const QStringList names = bundledfonts::familiesForSpec(all, m_installed.fonts, true);
        fonts = QSet<QString>(names.cbegin(), names.cend());
    }
    if (!m_installed.templateLangs.isEmpty())
        templateLangs = pick(m_installed.templateLangs, m_manifest.templateLanguages(), nullptr);
    if (!m_installed.templateCats.isEmpty())
        templateCats = pick(m_installed.templateCats, m_manifest.templateCategories(), nullptr);
    if (!m_installed.uiLangs.isEmpty()) {
        uiLangs = pick(m_installed.uiLangs, QStringList{QStringLiteral("de")} + m_manifest.uiLanguageCodes(), nullptr);
        uiLangs.remove(QStringLiteral("de"));
    }
    if (action == Action::Modify) {
        models.clear();
        for (const QString& file : m_installed.models)
            if (const ModelInfo* m = m_manifest.model(file); m && !m->always)
                models.insert(m->file);
    }
}

void SetupPlan::selectFonts(const QStringList& names, bool on)
{
    for (const QString& n : names) {
        if (const FontInfo* f = m_manifest.font(n)) {
            if (on)
                fonts.insert(f->name);
            else
                fonts.remove(f->name);
        }
    }
}

void SetupPlan::selectAllFonts(bool on)
{
    fonts.clear();
    if (on)
        selectFonts(fontFamilies(), true);
}

void SetupPlan::selectRecommendedFonts()
{
    fonts.clear();
    selectFonts(bundledfonts::recommended(), true);
}

void SetupPlan::selectAllModels(bool on)
{
    models.clear();
    if (on)
        for (const ModelInfo& m : m_manifest.models)
            if (!m.always)
                models.insert(m.file);
}

QString SetupPlan::fontsSpec() const
{
    if (m_manifest.fonts.isEmpty())
        return QStringLiteral("None");
    return bundledfonts::specFor(asFamilies(m_manifest), QStringList(fonts.cbegin(), fonts.cend()));
}

QString SetupPlan::templateLangSpec() const { return listSpec(templateLangs, m_manifest.templateLanguages()); }

QString SetupPlan::templateCatSpec() const { return listSpec(templateCats, m_manifest.templateCategories()); }

QString SetupPlan::uiLangSpec() const
{
    // Ohne Zusatzsprache: «de» statt «None» (Deutsch bleibt immer)
    const QString spec = listSpec(uiLangs, m_manifest.uiLanguageCodes());
    return spec == QLatin1String("None") ? QStringLiteral("de") : spec;
}

QStringList SetupPlan::selectedModelFiles() const
{
    QStringList out;
    for (const ModelInfo& m : m_manifest.models)
        if (!m.always && models.contains(m.file))
            out << m.file;
    return out;
}

QStringList SetupPlan::removedModelFiles() const
{
    QStringList out;
    if (action != Action::Modify)
        return out;
    for (const QString& file : m_installed.models)
        if (const ModelInfo* m = m_manifest.model(file); m && !m->always && !models.contains(m->file))
            out << m->file;
    return out;
}

qint64 SetupPlan::programBytes() const { return m_manifest.programBytes + uiLangBytes(); }

qint64 SetupPlan::uiLangBytes() const
{
    qint64 sum = 0;
    for (const UiLanguageInfo& l : m_manifest.uiLanguages)
        if (uiLangs.contains(l.code))
            sum += l.bytes;
    return sum;
}

qint64 SetupPlan::fontBytes() const
{
    qint64 sum = 0;
    for (const FontInfo& f : m_manifest.fonts)
        if (fonts.contains(f.name))
            sum += f.bytes;
    return sum;
}

qint64 SetupPlan::templateBytes(const QString& lang, const QString& category) const
{
    qint64 sum = 0;
    for (const TemplateInfo& t : m_manifest.templates)
        if ((lang.isEmpty() || t.lang == lang) && (category.isEmpty() || t.category == category))
            sum += t.bytes;
    return sum;
}

qint64 SetupPlan::templateBytes() const
{
    qint64 sum = 0;
    for (const TemplateInfo& t : m_manifest.templates)
        if (templateLangs.contains(t.lang) && templateCats.contains(t.category))
            sum += t.bytes;
    return sum;
}

qint64 SetupPlan::modelBytes() const
{
    qint64 sum = 0;
    for (const ModelInfo& m : m_manifest.models)
        if (m.always || models.contains(m.file))
            sum += m.bytes;
    return sum;
}

qint64 SetupPlan::downloadBytes() const
{
    if (m_manifest.offline())
        return 0;
    qint64 sum = 0;
    for (const ModelInfo& m : m_manifest.models)
        if (!m.always && models.contains(m.file) && !m_installed.models.contains(m.file, Qt::CaseInsensitive))
            sum += m.bytes;
    return sum;
}

qint64 SetupPlan::totalBytes() const { return programBytes() + fontBytes() + templateBytes() + modelBytes(); }

qint64 SetupPlan::setupCopyBytes() const
{
    if (!keepSetup || action == Action::Uninstall || action == Action::Repair)
        return 0;
    if (action == Action::Modify && m_installed.setupKept)
        return 0; // liegt schon da
    return setupBytes;
}

QList<QPair<QString, qint64>> SetupPlan::needs(const QString& systemRoot) const
{
    const QString target = driveOf(folder);
    const QString system = driveOf(systemRoot);
    QList<QPair<QString, qint64>> out;
    out.append({target, programBytes() + modelBytes()});
    // Schriften, Vorlagen und die Setup-Kopie (%ProgramData%) auf dem Systemlaufwerk
    const qint64 onSystem = fontBytes() + templateBytes() + setupCopyBytes();
    if (system == target)
        out[0].second += onSystem;
    else
        out.append({system, onSystem});
    return out;
}

QString SetupPlan::quoteProperty(const QString& value)
{
    QString v = value;
    v.replace(QLatin1Char('"'), QStringLiteral("\"\""));
    return QLatin1Char('"') + v + QLatin1Char('"');
}

QList<QPair<QString, QString>> SetupPlan::msiProperties() const
{
    QList<QPair<QString, QString>> out;
    if (action == Action::Uninstall) {
        out.append({QStringLiteral("REMOVE"), QStringLiteral("ALL")});
    } else {
        if (action == Action::Install || action == Action::Upgrade)
            out.append({QStringLiteral("INSTALLFOLDER"), folder});
        if (action == Action::Modify || action == Action::Repair) {
            out.append({QStringLiteral("REINSTALL"), QStringLiteral("ALL")});
            // v: Paket neu ablegen (gleiche Version, neu gebautes Setup); o bzw. e: nur fehlende/ältere bzw. auch gleiche
            out.append({QStringLiteral("REINSTALLMODE"), action == Action::Repair ? QStringLiteral("vemus") : QStringLiteral("vomus")});
        }
        out.append({QStringLiteral("DESKTOPSHORTCUT"), desktopShortcut ? QStringLiteral("1") : QStringLiteral("0")});
        out.append({QStringLiteral("ASSOCIATE"), associate ? QStringLiteral("1") : QStringLiteral("0")});
        out.append({QStringLiteral("UPDATECHECK"), updateCheck ? QStringLiteral("1") : QStringLiteral("0")});
        // DirectML lädt das Setup selbst (SetupWorker), nicht die Custom Action des MSI
        out.append({QStringLiteral("DIRECTML"), QStringLiteral("0")});
        out.append({QStringLiteral("FONTS"), fontsSpec()});
        out.append({QStringLiteral("TEMPLATELANG"), templateLangSpec()});
        out.append({QStringLiteral("TEMPLATECATS"), templateCatSpec()});
        if (!m_manifest.uiLanguages.isEmpty()) // Pakete bis 0.96: Sprachen nicht wählbar
            out.append({QStringLiteral("UILANG"), uiLangSpec()});
        // In «Apps» steht der Eintrag des Setups (Ändern, Entfernen), nicht das MSI
        out.append({QStringLiteral("ARPSYSTEMCOMPONENT"), QStringLiteral("1")});
    }
    out.append({QStringLiteral("REBOOT"), QStringLiteral("ReallySuppress")});
    for (auto it = extraProperties.cbegin(); it != extraProperties.cend(); ++it) {
        bool replaced = false;
        for (auto& p : out)
            if (p.first.compare(it.key(), Qt::CaseInsensitive) == 0) {
                p.second = it.value();
                replaced = true;
            }
        if (!replaced)
            out.append({it.key(), it.value()});
    }
    return out;
}

QString SetupPlan::msiCommandLine() const
{
    QStringList parts;
    for (const auto& p : msiProperties())
        parts << p.first + QLatin1Char('=') + quoteProperty(p.second);
    return parts.join(QLatin1Char(' '));
}

QString SetupPlan::maintenanceSwitch(const QStringList& args)
{
    const auto has = [&args](std::initializer_list<const char*> names) {
        for (const QString& a : args)
            for (const char* n : names)
                if (a.compare(QLatin1String(n), Qt::CaseInsensitive) == 0)
                    return true;
        return false;
    };
    if (has({"--uninstall", "/uninstall", "/x"}))
        return QStringLiteral("uninstall");
    if (has({"--repair", "/repair"}))
        return QStringLiteral("repair");
    if (has({"--modify", "/modify"}))
        return QStringLiteral("modify");
    return {};
}

bool SetupPlan::applyMaintenance(const QString& preselect)
{
    const bool present = m_installed.installed || !m_installed.legacyBundleKey.isEmpty();
    if (preselect == QLatin1String("uninstall")) {
        if (!present)
            return false;
        action = Action::Uninstall;
    } else if (preselect == QLatin1String("repair") && m_installed.installed && m_installed.sameVersion) {
        action = Action::Repair;
    }
    return true;
}

bool SetupPlan::applyCommandLine(const QStringList& args, QStringList* errors)
{
    static const QRegularExpression property(QStringLiteral("^([A-Za-z_][A-Za-z0-9_.]*)=(.*)$"));
    static const QRegularExpression modelSwitch(QStringLiteral("^install(\\w+?)models?$"), QRegularExpression::CaseInsensitiveOption);
    QStringList unknown;
    bool ok = true;
    QString fontSpec;
    bool fontsGiven = false;
    for (const QString& arg : args) {
        const QRegularExpressionMatch m = property.match(arg);
        if (!m.hasMatch())
            continue; // Schalter (/quiet, --dry-run …) wertet main.cpp aus
        const QString key = m.captured(1);
        QString value = m.captured(2);
        if (value.size() >= 2 && value.startsWith(QLatin1Char('"')) && value.endsWith(QLatin1Char('"')))
            value = value.mid(1, value.size() - 2);
        const QString k = key.toUpper();
        if (k == QLatin1String("INSTALLFOLDER")) {
            folder = QDir::toNativeSeparators(value);
        } else if (k == QLatin1String("DESKTOPSHORTCUT")) {
            desktopShortcut = isTrue(value);
        } else if (k == QLatin1String("ASSOCIATE")) {
            associate = isTrue(value);
        } else if (k == QLatin1String("UPDATECHECK")) {
            updateCheck = isTrue(value);
        } else if (k == QLatin1String("DIRECTML")) {
            directMl = isTrue(value);
        } else if (k == QLatin1String("FONTS")) {
            fontSpec = value;
            fontsGiven = true;
        } else if (k == QLatin1String("TEMPLATELANG")) {
            if (!value.trimmed().isEmpty()) // leer = automatisch (wie bisher)
                templateLangs = pick(value, m_manifest.templateLanguages(), &unknown);
        } else if (k == QLatin1String("UILANG")) {
            if (!value.trimmed().isEmpty()) { // leer = bisherige Auswahl bzw. alle
                uiLangs = pick(value, QStringList{QStringLiteral("de")} + m_manifest.uiLanguageCodes(), &unknown);
                uiLangs.remove(QStringLiteral("de"));
            }
        } else if (k == QLatin1String("TEMPLATECATS")) {
            if (!value.trimmed().isEmpty())
                templateCats = pick(value, m_manifest.templateCategories(), &unknown);
        } else if (k == QLatin1String("MODELS")) {
            // All, None, Gruppen (Drawing, Matting, …) oder Dateinamen
            models.clear();
            for (const QString& part : splitList(value)) {
                bool found = part.compare(QLatin1String("None"), Qt::CaseInsensitive) == 0;
                for (const ModelInfo& mi : m_manifest.models) {
                    if (mi.always)
                        continue;
                    if (part.compare(QLatin1String("All"), Qt::CaseInsensitive) == 0 || mi.group.compare(part, Qt::CaseInsensitive) == 0
                        || mi.file.compare(part, Qt::CaseInsensitive) == 0) {
                        models.insert(mi.file);
                        found = true;
                    }
                }
                if (!found)
                    unknown << part;
            }
        } else if (const QRegularExpressionMatch g = modelSwitch.match(key); g.hasMatch()) {
            // InstallDrawingModels=0, InstallMattingModel=0, InstallUpscaleModels=0 (Schalter des alten Setups)
            bool found = false;
            for (const ModelInfo& mi : m_manifest.models)
                if (!mi.always && mi.group.compare(g.captured(1), Qt::CaseInsensitive) == 0) {
                    found = true;
                    if (isTrue(value))
                        models.insert(mi.file);
                    else
                        models.remove(mi.file);
                }
            if (!found)
                unknown << key;
        } else if (k == QLatin1String("KEEPSETUP")) {
            keepSetup = isTrue(value); // Sache des Setups, nicht des MSI
        } else if (k == QLatin1String("SETUPURL")) {
            static const QRegularExpression web(QStringLiteral("^https?://\\S+$"), QRegularExpression::CaseInsensitiveOption);
            if (web.match(value).hasMatch()) {
                setupUrl = value;
            } else {
                if (errors)
                    *errors << QStringLiteral("SETUPURL: keine Web-Adresse: %1").arg(value);
                ok = false;
            }
        } else if (k == QLatin1String("REMOVE") || k == QLatin1String("REINSTALL") || k == QLatin1String("ADDLOCAL")) {
            if (errors)
                *errors << QStringLiteral("%1 wird vom Setup selbst gesetzt").arg(key);
            ok = false;
        } else {
            extraProperties.insert(key, value); // z.B. PERSPECTIVE=Simple aus einem anderen Zweig
        }
    }
    if (fontsGiven) {
        const QString t = fontSpec.trimmed();
        const bool keep = (t.isEmpty() || t.compare(QLatin1String("Default"), Qt::CaseInsensitive) == 0
                           || t.compare(QLatin1String("Ask"), Qt::CaseInsensitive) == 0)
                          && m_installed.installed && !m_installed.fonts.isEmpty();
        // Default beim Aktualisieren: die bisherige Auswahl
        const QStringList names = bundledfonts::familiesForSpec(asFamilies(m_manifest), keep ? m_installed.fonts : fontSpec, true, &unknown);
        fonts = QSet<QString>(names.cbegin(), names.cend());
    }
    if (!unknown.isEmpty()) {
        if (errors)
            *errors << QStringLiteral("unbekannt: %1").arg(unknown.join(QStringLiteral(", ")));
        ok = false;
    }
    typical = false;
    return ok;
}

} // namespace vek::setup
