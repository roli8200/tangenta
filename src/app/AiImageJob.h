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
// Ohne Bild (image leer) erzeugt die Anfrage Bilder aus dem Text («Bild mit KI erzeugen», ROKA 16.12.2026): OpenAI
// images/generations mit n = count, Google Gemini count Anfragen nacheinander; finishedAll liefert alle Bilder.
class AiImageJob : public QObject {
    Q_OBJECT

public:
    struct Request {
        ai::Account account;
        QString model;       // leer = erstes Bildmodell des Zugangs
        QString quality;     // OpenAI: high, medium, low
        QString prompt;
        QImage image;        // OpenAI: schon im Modellformat (aiopt::cloudSize); leer = Bild aus dem Text erzeugen
        QImage mask;         // nur OpenAI; leer = ohne Maske
        QRect partialCrop;   // Ausschnitt der Zwischenbilder für die Vorschau (leer = ganz)
        QString title;       // Titel des Fortschrittsfensters
        bool highFidelity = true; // gpt-image-1: input_fidelity high (nah am Bild) oder low (freier)
        // Nur beim Erzeugen (image leer):
        int count = 1;       // Anzahl Bilder
        QSize size;          // OpenAI: Bildgrösse (eine von aiopt::cloudSize), leer = 1024 × 1024
        QString aspect;      // Gemini: Seitenverhältnis wie «3:2» (leer = Vorgabe des Modells)
    };

    AiImageJob(const Request& request, QWidget* window);
    ~AiImageJob() override;
    void start();
    void abort();
    bool running() const { return m_reply != nullptr; }
    QString model() const { return m_model; }
    int seconds() const { return int(m_clock.elapsed() / 1000); }
    AiProgressWindow* progress() const { return m_progress; }

    // Anfrage beim Erzeugen (für Tests): Inhalt für OpenAI images/generations bzw. Gemini generateContent
    static QByteArray openAiGenerateBody(const Request& request, const QString& model, bool stream);
    static QByteArray geminiGenerateBody(const Request& request);

signals:
    void finished(const QImage& image);
    // Alle Bilder der Anfrage (beim Erzeugen bis count); kommt vor finished (mit dem ersten)
    void finishedAll(const QList<QImage>& images);
    void failed(const QString& message);
    void cancelled();

private:
    void sendOpenAi(bool retry);
    void sendGemini();
    bool generating() const { return m_request.image.isNull(); }
    void deliver(const QList<QImage>& images);

    Request m_request;
    QWidget* m_window = nullptr;
    QString m_model;
    QNetworkAccessManager* m_net = nullptr;
    QPointer<QNetworkReply> m_reply;
    QPointer<AiProgressWindow> m_progress;
    QElapsedTimer m_clock;
    bool m_noStream = false;
    QList<QImage> m_images; // Gemini beim Erzeugen: die schon gelieferten Bilder
};

} // namespace vek
