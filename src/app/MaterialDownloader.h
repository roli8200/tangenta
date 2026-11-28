#pragma once

#include <QList>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QUrl>

class QNetworkAccessManager;
class QNetworkReply;

namespace vek {

// Lädt Fotomaterialien und HDRI-Umgebungen (CC0) von ambientCG und Poly Haven in die
// Benutzerbibliothek (d3::library::userDirectory). Poly Haven verlangt einen eigenen
// User-Agent und einen sichtbaren Quellenhinweis in der Oberfläche ("Poly Haven").
class MaterialDownloader : public QObject {
    Q_OBJECT

public:
    enum class Source { AmbientCg, PolyHaven };

    struct Remote {
        QString id;       // "ambientcg:Wood049", "polyhaven:brown_planks_03"
        QString assetId;  // Kennung bei der Quelle
        QString name;
        QString category; // wie d3::library::Entry::category
        Source source = Source::AmbientCg;
        bool environment = false;
        QUrl preview;
        double size = 0.0; // mm, 0 = unbekannt
        QStringList tags;
    };

    explicit MaterialDownloader(QObject* parent = nullptr);

    // Katalog laden: ambientCG seitenweise (query = Suchwort, leer = alle beliebtesten),
    // Poly Haven auf einmal; Ergebnis über catalogReady
    void fetchCatalog(Source source, bool environments, const QString& query = {}, int offset = 0, int limit = 100);
    // Herunterladen und ablegen; resolution "1K", "2K", "4K" (HDRI: 1K, 2K, 4K)
    void download(const Remote& item, const QString& resolution = QStringLiteral("1K"));
    bool busy() const { return m_running > 0; }

    // Antworten der Schnittstellen auswerten (auch für Tests)
    static QList<Remote> parseAmbientCg(const QByteArray& json, int* total = nullptr);
    static QList<Remote> parsePolyHaven(const QByteArray& json, bool environments);
    static QString categoryForAmbientCg(const QString& assetId);
    static QString categoryForPolyHaven(const QStringList& categories, bool environment);

signals:
    void catalogReady(const QList<vek::MaterialDownloader::Remote>& items, int total);
    void progress(const QString& id, qint64 received, qint64 total);
    void installed(const QString& id);
    void failed(const QString& id, const QString& message);

private:
    QNetworkReply* get(const QUrl& url);
    void finishOne() { --m_running; }

    QNetworkAccessManager* m_net = nullptr;
    int m_running = 0;
};

} // namespace vek
