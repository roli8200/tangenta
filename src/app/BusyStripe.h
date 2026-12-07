#pragma once

#include <QElapsedTimer>
#include <QTimer>
#include <QWidget>

namespace vek {

// Fortschrittsbalken für lange Arbeiten (Statusleiste, Startbereich), blau wie die Auswahl in TANGENTA
// (ROKA 30.11.: «grösser, damit man gleich darauf aufmerksam wird», blau, nicht hinterlegt). Ohne bekannte Menge
// läuft ein Lichtband; es bewegt sich nach der Uhr, also gleichmässig, auch wenn die Arbeit nur ab und zu
// Ereignisse verarbeiten lässt.
class BusyStripe : public QWidget {
public:
    explicit BusyStripe(QWidget* parent = nullptr);
    // total <= 0: unbestimmt (Lauflicht)
    void setProgress(int done, int total);
    int done() const { return m_done; }
    int total() const { return m_total; }
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;
    void showEvent(QShowEvent* event) override;
    void hideEvent(QHideEvent* event) override;

private:
    void updateTimer();

    int m_done = 0;
    int m_total = 0;
    QElapsedTimer m_clock;
    QTimer m_timer;
};

// Drehender Kreisbogen neben dem Text: das Zeichen «es arbeitet», auch wenn der Balken gerade steht
class BusySpinner : public QWidget {
public:
    explicit BusySpinner(QWidget* parent = nullptr);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;
    void showEvent(QShowEvent* event) override;
    void hideEvent(QHideEvent* event) override;

private:
    QElapsedTimer m_clock;
    QTimer m_timer;
};

} // namespace vek
