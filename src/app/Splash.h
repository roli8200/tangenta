#pragma once

#include <QPixmap>
#include <QWidget>

class QWidget;

namespace vek {

namespace splash {
// Startbild (680x420 Punkte): Zeichen und Name auf dunklem Grund, rechts Kurven mit Knoten und
// Anfassern, unten Statuszeile, Version und Herausgeber
QSize size();
QPixmap render(qreal devicePixelRatio, const QString& status = {});
// Zeile unter dem Namen: «Version 0.95 · Build 673» (ohne Baunummer «Version 0.95»)
QString versionLine();
} // namespace splash

// Startbild während des Programmstarts; setStatus zeichnet die Statuszeile neu
// Eigenes Fenster statt QSplashScreen: dessen show() wartete in der Startmessung jedes Mal rund 1 s (ROKA 17.12.2026)
class SplashScreen : public QWidget {
public:
    SplashScreen();
    void setStatus(const QString& status);
    // Startbild schliessen, sobald das Hauptfenster steht (wie QSplashScreen::finish, ohne Warten)
    void finish(QWidget* mainWindow);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    void setPixmap(const QPixmap& pixmap);
    QPixmap m_pixmap;
};

// Hilfe > Über TANGENTA: das Startbild mit Version, Qt, Lizenz und Verweisen
void showAbout(QWidget* parent);

} // namespace vek
