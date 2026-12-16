#pragma once

#include <QObject>
#include <QPointer>
#include <QStringList>
#include <QWidget>

#include <functional>

class QLabel;
class QPushButton;
class QToolButton;

namespace vek {

// Hinweise beim ersten Arbeiten in «Einfach» (ROKA 15.12.2026): drei Sprechblasen mit Pfeil auf die Seitenleiste, die
// Kontextleiste und «Herunterladen», je mit «1 von 3», «Weiter» bzw. «Fertig» und «Überspringen». Nicht modal: eine
// Blase über dem Fenster, alles andere bleibt bedienbar. Einmal je Benutzer (QSettings simple/hintsShown), nur in
// «Einfach» mit offenem Dokument (nicht über der Startseite, nie zusammen mit der Frage nach der Perspektive).
// Nur im Programm selbst (main.cpp: setEnabled), nie in Tests oder ohne Bildschirm, ausser ein Test erzwingt es.
class SimpleHints : public QObject {
    Q_OBJECT

public:
    struct Step {
        std::function<QWidget*()> target; // worauf der Pfeil zeigt
        QString title;
        QString text;
    };
    explicit SimpleHints(QWidget* window);
    ~SimpleHints() override;

    static void setEnabled(bool on);
    static bool enabled();
    static QString settingsKey() { return QStringLiteral("simple/hintsShown"); }

    void setSteps(const QList<Step>& steps) { m_steps = steps; }
    // Bereit? (Hauptfenster: «Einfach», Dokument offen, keine Startseite, kein Dialog)
    void setReady(std::function<bool()> ready) { m_ready = std::move(ready); }

    // Bei Gelegenheit zeigen (kurz verzögert, mehrere Anlässe zählen einmal): nur wenn eingeschaltet, bereit und noch nie
    // gezeigt
    void maybeShow();
    // Gleich zeigen; force: auch ausgeschaltet bzw. schon gezeigt (Tests, «Hinweise wieder anzeigen»)
    bool start(bool force = false);
    // «Hinweise wieder anzeigen» (Menü Hilfe von «Einfach»): zurücksetzen und, wenn bereit, gleich zeigen
    void reset();
    bool alreadyShown() const;
    bool isShowing() const;
    int step() const { return m_step; }
    int stepCount() const { return int(m_steps.size()); }
    QWidget* bubble() const { return m_bubble; }
    QPushButton* nextButton() const { return m_next; }
    QToolButton* skipButton() const { return m_skip; }
    QWidget* currentTarget() const;
    void next();
    void skip();
    // Ausblenden, ohne als gezeigt zu gelten (Wechsel zu «Fortgeschritten», Startseite)
    void cancel();

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void showStep(int index);
    void finish();
    void place();
    QWidget* m_window;
    QList<Step> m_steps;
    std::function<bool()> m_ready;
    QPointer<QWidget> m_bubble;
    QLabel* m_title = nullptr;
    QLabel* m_text = nullptr;
    QLabel* m_counter = nullptr;
    QPushButton* m_next = nullptr;
    QToolButton* m_skip = nullptr;
    int m_step = -1;
    bool m_pending = false;
};

} // namespace vek
