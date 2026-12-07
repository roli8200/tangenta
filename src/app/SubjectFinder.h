#pragma once

#include <QImage>
#include <QObject>
#include <QPointer>

class QNetworkAccessManager;
class QNetworkReply;
class QWidget;

namespace vek {

// Motiv eines Fotos erkennen (Freistellungs-Assistent, «Mit KI freistellen»):
// - Lokal (Vorgabe): ein Freistellmodell (BiRefNet, ONNX) rechnet auf diesem Rechner eine Maske; kein Bild
//   verlässt den Rechner. Fehlt das Modell, wird nach Rückfrage einmalig heruntergeladen und geprüft.
// - OpenAI (gpt-image-1.5): liefert das Motiv auf durchsichtigem Grund; genommen wird nur dessen Umriss
//   (Deckkraft), die Farben bleiben die des Originals.
// Ergebnis: found(Maske) mit Format_Grayscale8 in Bildgrösse, 255 = Motiv, 0 = Hintergrund.
class SubjectFinder : public QObject {
    Q_OBJECT

public:
    enum class Method { Local, Cloud };

    // window: Elternfenster für Rückfragen (Download)
    explicit SubjectFinder(QWidget* window);
    void find(const QImage& image, Method method);
    // Vor find(): fehlt das lokale Modell, jetzt fragen, ob es geladen werden soll (false = abgelehnt)
    bool prepare(Method method);
    bool busy() const { return m_busy; }
    // Anfrage abbrechen (OpenAI) bzw. das Ergebnis verwerfen (lokal)
    void cancel();

signals:
    void status(const QString& text);
    void found(const QImage& mask);
    void failed(const QString& message);
    // OpenAI: Bild hochladen (Bytes) und verbrauchte Tokens
    void upload(qint64 sent, qint64 total);
    void tokens(int in, int out);

private:
    void runLocal();
    void download();
    void runCloud();
    void fail(const QString& message);

    QPointer<QWidget> m_window;
    QImage m_image;
    bool m_busy = false;
    bool m_cancelled = false;
    bool m_downloadConfirmed = false;
    QNetworkAccessManager* m_net = nullptr;
    QPointer<QNetworkReply> m_reply;
};

} // namespace vek
