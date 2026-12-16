#include "TemplateSearch.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>

#include <algorithm>

namespace vek::templates {

namespace {

// Übersetzung der Stichwörter (QT_TRANSLATE_NOOP unten)
QString translated(const char* text)
{
    return QCoreApplication::translate("vek::TemplateSearch", text);
}

// --- Zwischenspeicher der Hauptfarben

struct ColorCache {
    QHash<QString, int> buckets; // Schlüssel: Pfad|Änderungszeit
    bool loaded = false;
    bool dirty = false;
};

QString cacheFile()
{
    // Nummer = Fassung der Berechnung: ändert sie sich, gilt der alte Speicher nicht mehr
    return QStandardPaths::writableLocation(QStandardPaths::CacheLocation) + QStringLiteral("/template-colors-1.json");
}

ColorCache& cache()
{
    static ColorCache c;
    if (!c.loaded) {
        c.loaded = true;
        QFile f(cacheFile());
        if (f.open(QIODevice::ReadOnly)) {
            const QJsonObject o = QJsonDocument::fromJson(f.readAll()).object();
            for (auto it = o.begin(); it != o.end(); ++it)
                c.buckets.insert(it.key(), it.value().toInt(-1));
        }
    }
    return c;
}

QString cacheKey(const QString& path)
{
    const QFileInfo info(path);
    return info.absoluteFilePath() + QLatin1Char('|') + QString::number(info.lastModified().toMSecsSinceEpoch());
}

} // namespace

ColorBucket colorBucket(const QImage& image)
{
    if (image.isNull())
        return ColorBucket::Unknown;
    // Schwellen an den 156 mitgelieferten Vorlagen abgestimmt (ROKA 14.12.): helle Papierfarben (Creme, Pastell) zählen
    // als unbunt, Dunkelblau als dunkel
    const QImage small = image.scaled(48, 48, Qt::IgnoreAspectRatio, Qt::SmoothTransformation).convertToFormat(QImage::Format_ARGB32);
    double weight[6] = {};
    double dark = 0.0, light = 0.0, total = 0.0;
    for (int y = 0; y < small.height(); ++y) {
        const auto* line = reinterpret_cast<const QRgb*>(small.constScanLine(y));
        for (int x = 0; x < small.width(); ++x) {
            const QRgb c = line[x];
            if (qAlpha(c) < 128)
                continue;
            total += 1.0;
            const int hi = std::max({qRed(c), qGreen(c), qBlue(c)});
            const int lo = std::min({qRed(c), qGreen(c), qBlue(c)});
            const double value = hi / 255.0;
            const double chroma = (hi - lo) / 255.0;
            if (value < 0.28 || chroma < 0.08) {
                (value < 0.5 ? dark : light) += 1.0;
                continue;
            }
            const int hue = QColor::fromRgb(c).hsvHue();
            const int i = hue >= 345 || hue < 15 ? 0 : hue < 42 ? 1 : hue < 70 ? 2 : hue < 165 ? 3 : hue < 255 ? 4 : 5;
            weight[i] += chroma * chroma;
        }
    }
    if (total <= 0.0)
        return ColorBucket::Unknown;
    if (dark >= 0.55 * total)
        return ColorBucket::Dark;
    double chromatic = 0.0;
    int best = 0;
    for (int i = 0; i < 6; ++i) {
        chromatic += weight[i];
        if (weight[i] > weight[best])
            best = i;
    }
    if (chromatic >= 0.01 * total)
        return ColorBucket(best);
    return dark > light ? ColorBucket::Dark : ColorBucket::Light;
}

QString colorBucketName(ColorBucket bucket)
{
    switch (bucket) {
    case ColorBucket::Red: return QCoreApplication::translate("vek::TemplateSearch", "Rot");
    case ColorBucket::Orange: return QCoreApplication::translate("vek::TemplateSearch", "Orange");
    case ColorBucket::Yellow: return QCoreApplication::translate("vek::TemplateSearch", "Gelb");
    case ColorBucket::Green: return QCoreApplication::translate("vek::TemplateSearch", "Grün");
    case ColorBucket::Blue: return QCoreApplication::translate("vek::TemplateSearch", "Blau");
    case ColorBucket::Violet: return QCoreApplication::translate("vek::TemplateSearch", "Violett");
    case ColorBucket::Dark: return QCoreApplication::translate("vek::TemplateSearch", "Dunkel");
    case ColorBucket::Light: return QCoreApplication::translate("vek::TemplateSearch", "Hell");
    default: return {};
    }
}

QColor colorBucketSwatch(ColorBucket bucket)
{
    switch (bucket) {
    case ColorBucket::Red: return QColor(0xdc, 0x3d, 0x35);
    case ColorBucket::Orange: return QColor(0xee, 0x83, 0x22);
    case ColorBucket::Yellow: return QColor(0xf2, 0xc1, 0x2e);
    case ColorBucket::Green: return QColor(0x3a, 0xa3, 0x55);
    case ColorBucket::Blue: return QColor(0x35, 0x76, 0xd2);
    case ColorBucket::Violet: return QColor(0x8c, 0x52, 0xc8);
    case ColorBucket::Dark: return QColor(0x26, 0x2a, 0x31);
    case ColorBucket::Light: return QColor(0xf6, 0xf3, 0xec);
    default: return {};
    }
}

ColorBucket cachedColor(const QString& path)
{
    const int v = cache().buckets.value(cacheKey(path), -1);
    return v >= 0 && v < ColorBucketCount ? ColorBucket(v) : ColorBucket::Unknown;
}

void storeColor(const QString& path, ColorBucket bucket)
{
    if (bucket == ColorBucket::Unknown)
        return;
    ColorCache& c = cache();
    const QString key = cacheKey(path);
    if (c.buckets.value(key, -1) == int(bucket))
        return;
    c.buckets.insert(key, int(bucket));
    c.dirty = true;
}

void saveColorCache()
{
    ColorCache& c = cache();
    if (!c.dirty)
        return;
    QJsonObject o;
    for (auto it = c.buckets.cbegin(); it != c.buckets.cend(); ++it)
        if (QFileInfo::exists(it.key().section(QLatin1Char('|'), 0, 0))) // gelöschte Vorlagen vergessen
            o.insert(it.key(), it.value());
    QDir().mkpath(QFileInfo(cacheFile()).absolutePath());
    QSaveFile f(cacheFile());
    if (f.open(QIODevice::WriteOnly)) {
        f.write(QJsonDocument(o).toJson(QJsonDocument::Compact));
        if (f.commit())
            c.dirty = false;
    }
}

QString foldForSearch(const QString& text)
{
    QString lower = text.toLower();
    lower.replace(QChar(0xdf), QStringLiteral("ss"));
    const QString decomposed = lower.normalized(QString::NormalizationForm_D);
    QString out;
    out.reserve(decomposed.size());
    for (const QChar c : decomposed) {
        if (c.category() == QChar::Mark_NonSpacing)
            continue;
        out += c == QLatin1Char('-') || c == QLatin1Char('_') || c == QLatin1Char('/') ? QLatin1Char(' ') : c;
    }
    out.replace(QStringLiteral("ae"), QStringLiteral("a")).replace(QStringLiteral("oe"), QStringLiteral("o")).replace(QStringLiteral("ue"), QStringLiteral("u"));
    return out.simplified();
}

QStringList searchWords(const QString& query)
{
    static const QRegularExpression separators(QStringLiteral("[\\s,;]+"));
    return foldForSearch(query).split(separators, Qt::SkipEmptyParts);
}

QString categoryKeywords(const QString& category)
{
    // Kategorien = Unterordner der Sprachordner (packaging/templates/<sprache>/…), vereinheitlicht
    struct Entry {
        QStringList folders;
        const char* keywords;
    };
    static const Entry entries[] = {
        {{QStringLiteral("plakate"), QStringLiteral("posters"), QStringLiteral("affiches"), QStringLiteral("manifesti")},
         QT_TRANSLATE_NOOP("vek::TemplateSearch", "Plakat Poster Aushang Anschlag Werbung")},
        {{QStringLiteral("flyer"), QStringLiteral("flyers"), QStringLiteral("volantini")},
         QT_TRANSLATE_NOOP("vek::TemplateSearch", "Flyer Flugblatt Handzettel Prospekt Werbung")},
        {{QStringLiteral("broschuren"), QStringLiteral("brochures"), QStringLiteral("opuscoli")},
         QT_TRANSLATE_NOOP("vek::TemplateSearch", "Broschüre Heft Prospekt Katalog Faltblatt Magazin")},
        {{QStringLiteral("buro"), QStringLiteral("office"), QStringLiteral("bureau"), QStringLiteral("ufficio")},
         QT_TRANSLATE_NOOP("vek::TemplateSearch", "Büro Brief Briefpapier Geschäft Firma Formular Rechnung")},
        {{QStringLiteral("einladungen"), QStringLiteral("invitations"), QStringLiteral("inviti")},
         QT_TRANSLATE_NOOP("vek::TemplateSearch", "Einladung Fest Party Feier Anlass")},
        {{QStringLiteral("etiketten"), QStringLiteral("labels"), QStringLiteral("etiquettes"), QStringLiteral("etichette")},
         QT_TRANSLATE_NOOP("vek::TemplateSearch", "Etikette Etikett Aufkleber Sticker Schild")},
        {{QStringLiteral("gutscheine und urkunden"), QStringLiteral("vouchers and certificates"), QStringLiteral("bons et diplomes"),
          QStringLiteral("buoni e attestati")},
         QT_TRANSLATE_NOOP("vek::TemplateSearch", "Gutschein Urkunde Diplom Zertifikat Geschenk Auszeichnung")},
        {{QStringLiteral("haushalt"), QStringLiteral("household"), QStringLiteral("maison"), QStringLiteral("casa")},
         QT_TRANSLATE_NOOP("vek::TemplateSearch", "Haushalt Liste Plan Checkliste Familie")},
        {{QStringLiteral("kalender"), QStringLiteral("calendars"), QStringLiteral("calendriers"), QStringLiteral("calendari")},
         QT_TRANSLATE_NOOP("vek::TemplateSearch", "Kalender Jahr Monat Planer Termine")},
        {{QStringLiteral("karten"), QStringLiteral("cards"), QStringLiteral("cartes"), QStringLiteral("biglietti")},
         QT_TRANSLATE_NOOP("vek::TemplateSearch", "Karte Grusskarte Postkarte Klappkarte Glückwunschkarte")},
        {{QStringLiteral("schule"), QStringLiteral("school"), QStringLiteral("ecole"), QStringLiteral("scuola")},
         QT_TRANSLATE_NOOP("vek::TemplateSearch", "Schule Arbeitsblatt Unterricht Klasse Kinder Kindergarten")},
        {{QStringLiteral("social media"), QStringLiteral("reseaux sociaux")},
         QT_TRANSLATE_NOOP("vek::TemplateSearch", "Social Media Instagram Facebook Beitrag Post Story")},
        {{QStringLiteral("speisekarten"), QStringLiteral("menus"), QStringLiteral("menu")},
         QT_TRANSLATE_NOOP("vek::TemplateSearch", "Speisekarte Menü Restaurant Essen Getränke")},
        {{QStringLiteral("verein"), QStringLiteral("clubs"), QStringLiteral("associations"), QStringLiteral("associazioni")},
         QT_TRANSLATE_NOOP("vek::TemplateSearch", "Verein Club Mitglieder Sport Musik")},
        {{QStringLiteral("visitenkarten"), QStringLiteral("business cards"), QStringLiteral("cartes de visite"),
          QStringLiteral("biglietti da visita")},
         QT_TRANSLATE_NOOP("vek::TemplateSearch", "Visitenkarte Geschäftskarte Kontakt Karte")},
    };
    const QString folded = foldForSearch(category);
    for (const Entry& e : entries)
        if (e.folders.contains(folded))
            return translated(e.keywords);
    return {};
}

SearchFields searchFields(const QString& title, const QString& category, const QString& keywords)
{
    return {foldForSearch(title), foldForSearch(category), foldForSearch(keywords)};
}

int matchScore(const QStringList& words, const SearchFields& fields)
{
    int score = 0;
    for (const QString& w : words) {
        const qsizetype at = fields.title.indexOf(w);
        if (at == 0 || (at > 0 && fields.title.at(at - 1) == QLatin1Char(' ')))
            score += 30; // Wortanfang im Titel
        else if (at > 0)
            score += 20;
        else if (fields.category.contains(w))
            score += 12;
        else if (fields.keywords.contains(w))
            score += 6;
        else
            return 0;
    }
    return std::max(score, 1);
}

} // namespace vek::templates
