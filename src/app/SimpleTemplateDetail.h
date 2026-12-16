#pragma once

#include "TemplateLibrary.h"

#include <QList>
#include <QSizeF>
#include <QWidget>

class QLabel;
class QListWidget;
class QPushButton;
class QTimer;
class QToolButton;
class QVBoxLayout;

namespace vek::simple {

// Detailansicht einer Vorlage im Register «Vorlagen» (ROKA 15.12.2026, wie «Customize this template» mit «More like this»):
// grosse Vorschau der gewählten Seite, alle Seiten zum Wählen, die Befehle für genau diese Seite oder alle Seiten, ein Stern
// für die Favoriten und «Ähnliche Vorlagen» (gleiche Kategorie, Farbe, Format).
class TemplateDetail : public QWidget {
    Q_OBJECT

public:
    // Befehle (wie TemplatesRegister::Use)
    enum class Action { ThisPage, NewPage, NewPagesAll, ReplaceAll, NewDocument };

    explicit TemplateDetail(QWidget* parent = nullptr);
    // Vorlage zeigen; all = alle Vorlagen (für «Ähnliche Vorlagen»)
    void showTemplate(const TemplateInfo& t, int page, const QList<TemplateInfo>& all);
    void selectPage(int page);
    QString path() const { return m_info.path; }
    int page() const { return m_page; }
    int pageCount() const { return m_pages; }
    QListWidget* pageList() const { return m_pageList; }
    QListWidget* similarList() const { return m_similar; }
    QToolButton* backButton() const { return m_back; }
    QToolButton* starButton() const { return m_star; }
    QPushButton* actionButton(Action action) const;
    // Alle Vorschaubilder sofort rechnen (Tests, Bildschirmfotos)
    void flushPreviews();

signals:
    void backRequested();
    void actionRequested(const QString& path, vek::simple::TemplateDetail::Action action, int page);
    void templateRequested(const QString& path);

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    void updateTexts();
    void fitPageStrip();
    void updateStar();
    void loadNextPreview();
    TemplateInfo m_info;
    int m_page = 0;
    int m_pages = 1;
    QList<TemplateInfo> m_similarInfos;
    QToolButton* m_back = nullptr;
    QToolButton* m_star = nullptr;
    QLabel* m_title = nullptr;
    QLabel* m_meta = nullptr;
    QLabel* m_preview = nullptr;
    QLabel* m_pagesLabel = nullptr;
    QListWidget* m_pageList = nullptr;
    QList<QPushButton*> m_buttons; // in der Reihenfolge von Action
    QLabel* m_similarLabel = nullptr;
    QListWidget* m_similar = nullptr;
    QList<int> m_pendingPages;
    QList<int> m_pendingSimilar;
    QTimer* m_previewTimer = nullptr;
};

} // namespace vek::simple
