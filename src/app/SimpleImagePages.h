#pragma once

#include "SimpleImageTools.h"

#include <QHash>
#include <QImage>
#include <QWidget>

#include <atomic>
#include <functional>
#include <memory>

class QButtonGroup;
class QCheckBox;
class QFrame;
class QLabel;
class QLineEdit;
class QListWidget;
class QListWidgetItem;
class QPushButton;
class QSlider;
class QTabBar;
class QTimer;

namespace vek {

class PreviewView;

// Inhalte der einfachen Bilddialoge (SimpleImageDialog). Vorschauen rechnen im Hintergrund auf verkleinerten Kopien;
// das Hauptfenster bleibt bedienbar.

// Galerie «Effekte»: Register je Gruppe, Kacheln mit Vorschaubild je Vorgabe, grosse Vorschau, Regler «Stärke»
class SimpleEffectsPage : public QWidget {
    Q_OBJECT

public:
    SimpleEffectsPage(const QImage& image, simpleimage::Group group, QWidget* parent = nullptr);
    ~SimpleEffectsPage() override;

    simpleimage::Group group() const { return m_group; }
    void setGroup(simpleimage::Group group);
    const simpleimage::Preset* currentPreset() const;
    void selectPreset(const QString& key);
    int strength() const;
    void setStrength(int strength);

    // Für Tests
    QTabBar* groupTabs() const { return m_tabs; }
    QListWidget* tiles() const { return m_tiles; }
    QSlider* strengthSlider() const { return m_strength; }
    QImage thumbnail(const QString& key) const { return m_thumbs.value(key); }
    int pendingThumbnails() const { return m_pendingThumbs; }
    // Vorschau der aktuellen Vorgabe mit der aktuellen Stärke (leer, solange sie rechnet)
    QImage previewImage() const { return m_previewPending ? QImage() : m_preview; }
    bool previewPending() const { return m_previewPending; }

signals:
    void presetChanged();

private:
    void fillTiles();
    void startThumbnails();
    void schedulePreview();
    void computePreview();
    void showPreview();

    QImage m_thumbSource;   // ~ 120 Pixel lang
    QImage m_previewSource; // ~ 480 Pixel lang
    QSize m_original;
    simpleimage::Group m_group;
    QString m_current;
    QHash<QString, QImage> m_thumbs;
    QHash<QString, int> m_strengths; // je Vorgabe zuletzt gewählt
    int m_pendingThumbs = 0;
    std::shared_ptr<std::atomic_bool> m_alive;
    // Vorschau: Effekt bei voller Mischung zwischenspeichern (Vorgaben mit mix brauchen beim Regeln keine neue Rechnung)
    QString m_mixKey;
    QImage m_mixEffect;
    QImage m_preview;
    bool m_previewPending = false;
    int m_generation = 0;

    QTabBar* m_tabs = nullptr;
    QListWidget* m_tiles = nullptr;
    PreviewView* m_view = nullptr;
    QCheckBox* m_compare = nullptr;
    QLabel* m_name = nullptr;
    QSlider* m_strength = nullptr;
    QLabel* m_strengthValue = nullptr;
    QLabel* m_hint = nullptr;
    QTimer* m_previewTimer = nullptr;
};

// «Geraderichten»: nur ein Regler (Winkel), Vorschau mit Hilfsgitter; zugeschnitten wird immer
class SimpleStraightenPage : public QWidget {
    Q_OBJECT

public:
    explicit SimpleStraightenPage(const QImage& image, QWidget* parent = nullptr);
    // Winkel in Zehntelgrad (wie der volle Dialog)
    int angle() const;
    void setAngle(int tenths);
    QSlider* slider() const { return m_slider; }
    QImage previewImage() const { return m_shown; }

private:
    void updatePreview();
    QImage m_source;
    QImage m_shown;
    PreviewView* m_view = nullptr;
    QSlider* m_slider = nullptr;
    QLabel* m_value = nullptr;
};

// «Nachzeichnen»: drei SuperTrace-Vorgaben als Kacheln mit Vorschau
class SimpleTracePage : public QWidget {
    Q_OBJECT

public:
    explicit SimpleTracePage(const QImage& image, QWidget* parent = nullptr);
    ~SimpleTracePage() override;
    const simpleimage::TracePreset& currentPreset() const;
    void selectPreset(const QString& key);
    QListWidget* tiles() const { return m_tiles; }
    QImage thumbnail(const QString& key) const { return m_thumbs.value(key); }
    int pendingThumbnails() const { return m_pending; }

private:
    void showCurrent();
    QImage m_source;
    QHash<QString, QImage> m_thumbs;
    int m_pending = 0;
    std::shared_ptr<std::atomic_bool> m_alive;
    QListWidget* m_tiles = nullptr;
    PreviewView* m_view = nullptr;
    QLabel* m_description = nullptr;
};

// Einfache Seite für die KI-Bildfunktionen (Verbessern, Erweitern, Mit KI zeichnen lassen): Auswahl als Chips,
// wahlweise ein Wunsch, ein Knopf, der die vorhandene Anfrage startet (Fortschrittsfenster mit «Abbrechen»), Vorschau
// des Ergebnisses. Ohne passenden KI-Zugang ein Hinweis mit «KI einrichten …».
class SimpleAiPage : public QWidget {
    Q_OBJECT

public:
    struct Engine {
        std::function<void(int choice, const QString& wish)> start; // Anfrage starten
        std::function<bool()> busy;                                  // läuft eine Anfrage?
        std::function<int()> variants;                               // Anzahl Ergebnisse bisher
        std::function<QImage()> result;                              // gewähltes Ergebnis (für die Vorschau)
        std::function<QImage(int choice)> layout = {};               // Vorschau vor der Anfrage (leer = Original)
        std::function<QString(int choice)> summary = {};             // Zeile unter der Vorschau
        std::function<bool(int choice)> canStart = {};               // gibt es etwas zu tun? (leer = immer)
    };
    SimpleAiPage(const QImage& image, const QStringList& choices, const QString& wishHint, const QString& action,
                 Engine engine, QWidget* parent = nullptr);

    int choice() const { return m_choice; }
    void setChoice(int choice);
    QString wish() const;
    void setWish(const QString& wish);
    // Knopf «…» (Anfrage starten)
    QPushButton* actionButton() const { return m_action; }
    void start();
    bool hasResult() const { return m_variants > 0; }
    QImage previewImage() const { return m_shown; }
    QList<QPushButton*> choiceButtons() const { return m_chips; }
    QFrame* accessHint() const { return m_hint; }
    // Zugang neu prüfen (nach «KI einrichten …»)
    void updateAccess();

signals:
    void resultChanged();
    void setupRequested();

private:
    void poll();
    void showImage(const QImage& image);
    QImage m_image;
    QImage m_shown;
    Engine m_engine;
    int m_choice = 0;
    int m_variants = 0;
    bool m_running = false;
    QString m_actionText;
    QList<QPushButton*> m_chips;
    QLineEdit* m_wish = nullptr;
    QPushButton* m_action = nullptr;
    QLabel* m_preview = nullptr;
    QLabel* m_summary = nullptr;
    QLabel* m_status = nullptr;
    QFrame* m_hint = nullptr;
    QTimer* m_poll = nullptr;
};

} // namespace vek
