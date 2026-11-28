#pragma once

#include "MaterialDownloader.h"

#include <QDialog>
#include <QHash>
#include <QWidget>

class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QListWidgetItem;
class QNetworkAccessManager;
class QProgressBar;
class QPushButton;

namespace vek {

// Auswahl aus der 3D-Materialbibliothek (d3::library): Fotomaterialien und gerechnete Materialien
// bzw. HDRI-Umgebungen, mit Vorschaubildern, Kategorie und Suche. Gerechnete Materialien zeigen
// eine im Hintergrund gerechnete Kugel (zwischengespeichert). Der Quellenhinweis (ambientCG,
// Poly Haven) bleibt immer sichtbar; Poly Haven verlangt ihn.
class MaterialBrowser final : public QWidget {
    Q_OBJECT

public:
    explicit MaterialBrowser(bool environments, QWidget* parent = nullptr);

    void reload();
    QListWidget* list() const { return m_list; }
    QComboBox* category() const { return m_category; }
    QLineEdit* search() const { return m_search; }
    QPushButton* downloadButton() const { return m_download; }
    QString currentId() const;
    bool select(const QString& id);
    // Keinen Eintrag mehr hervorheben (anderes Objekt gewählt)
    void clearChoice();
    // Vorschaubild einer Kennung (Tests: gerechnete Kugel fertig?)
    QIcon iconFor(const QString& id) const;

signals:
    void chosen(const QString& id);

private:
    void filter();
    void requestThumbnail(QListWidgetItem* item);
    static QString thumbnailCache(const QString& id);

    bool m_environments = false;
    QComboBox* m_category = nullptr;
    QLineEdit* m_search = nullptr;
    QListWidget* m_list = nullptr;
    QPushButton* m_download = nullptr;
    QHash<quint64, QString> m_pending; // Platz in der Rechenwarteschlange -> Kennung
};

// Weitere Materialien bzw. HDRIs von ambientCG und Poly Haven herunterladen (CC0)
class MaterialDownloadDialog final : public QDialog {
    Q_OBJECT

public:
    explicit MaterialDownloadDialog(bool environments, QWidget* parent = nullptr, bool fetch = true);

    QComboBox* source() const { return m_source; }
    QListWidget* list() const { return m_list; }
    // Ergebnis eines Katalogs einsetzen (auch für Tests ohne Netz)
    void showCatalog(const QList<MaterialDownloader::Remote>& items, int total, bool append);
    QStringList installedIds() const { return m_installed; }

private:
    void fetch(bool more);
    void startDownload();
    void loadPreview(QListWidgetItem* item, const QUrl& url);

    bool m_environments = false;
    MaterialDownloader* m_downloader = nullptr;
    QNetworkAccessManager* m_net = nullptr;
    QComboBox* m_source = nullptr;
    QLineEdit* m_search = nullptr;
    QComboBox* m_resolution = nullptr;
    QListWidget* m_list = nullptr;
    QPushButton* m_more = nullptr;
    QPushButton* m_get = nullptr;
    QProgressBar* m_progress = nullptr;
    QLabel* m_status = nullptr;
    QLabel* m_credit = nullptr;
    QList<MaterialDownloader::Remote> m_items;
    QList<MaterialDownloader::Remote> m_polyHaven; // ganzer Katalog, gefiltert wird hier
    int m_total = 0;
    int m_running = 0;
    QStringList m_installed;
    QStringList m_errors;
};

} // namespace vek
