#pragma once

#include "Ai.h"

#include <QElapsedTimer>
#include <QImage>
#include <QObject>
#include <QPointer>
#include <QRect>

class QNetworkAccessManager;
class QNetworkReply;

namespace vek {

class AiProgressWindow;

// Eine Anfrage an ein Bildmodell (gemeinsam für «Bild mit KI erweitern» und «Mit KI zeichnen lassen», ROKA 30.11.):
// OpenAI images/edits – mit Maske, falls angegeben, und mit Zwischenbildern (kann das Modell das nicht, folgt ein
// zweiter Versuch am Stück) – oder Google Gemini generateContent. Das Fortschrittsfenster zeigt Hochladen,
// Zwischenbilder und Tokens; «Abbrechen» darin bricht ab.
class AiImageJob : public QObject {
    Q_OBJECT

public:
    struct Request {
        ai::Account account;
        QString model;       // leer = erstes Bildmodell des Zugangs
        QString quality;     // OpenAI: high, medium, low
        QString prompt;
        QImage image;        // OpenAI: schon im Modellformat (aiopt::cloudSize)
        QImage mask;         // nur OpenAI; leer = ohne Maske
        QRect partialCrop;   // Ausschnitt der Zwischenbilder für die Vorschau (leer = ganz)
        QString title;       // Titel des Fortschrittsfensters
        bool highFidelity = true; // gpt-image-1: input_fidelity high (nah am Bild) oder low (freier)
    };

    AiImageJob(const Request& request, QWidget* window);
    ~AiImageJob() override;
    void start();
    void abort();
    bool running() const { return m_reply != nullptr; }
    QString model() const { return m_model; }
    int seconds() const { return int(m_clock.elapsed() / 1000); }
    AiProgressWindow* progress() const { return m_progress; }

signals:
    void finished(const QImage& image);
    void failed(const QString& message);
    void cancelled();

private:
    void sendOpenAi(bool retry);
    void sendGemini();

    Request m_request;
    QWidget* m_window = nullptr;
    QString m_model;
    QNetworkAccessManager* m_net = nullptr;
    QPointer<QNetworkReply> m_reply;
    QPointer<AiProgressWindow> m_progress;
    QElapsedTimer m_clock;
    bool m_noStream = false;
};

} // namespace vek
