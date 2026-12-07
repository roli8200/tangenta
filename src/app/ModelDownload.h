#pragma once

#include <QList>
#include <QObject>
#include <QPointer>

class QFile;
class QNetworkAccessManager;
class QNetworkReply;

namespace vek {

namespace matting {
struct Model;
}

// KI-Modelle (ONNX) einmalig herunterladen: nacheinander, jedes mit Prüfsumme; erst geprüft wird die Datei unter ihren
// Namen gelegt (vorher «.part»). Für die Zeichenmodelle der Künstlerischen Striche.
class ModelDownload : public QObject {
    Q_OBJECT

public:
    explicit ModelDownload(QObject* parent = nullptr);
    void start(const QList<const matting::Model*>& models);
    void cancel();
    bool running() const { return m_reply != nullptr; }

signals:
    void progress(qint64 done, qint64 total); // Bytes über alle Modelle
    void finished();
    void failed(const QString& message);

private:
    void next();

    QList<const matting::Model*> m_queue;
    qint64 m_total = 0;
    qint64 m_before = 0; // Bytes der schon geladenen Modelle
    QNetworkAccessManager* m_net = nullptr;
    QPointer<QNetworkReply> m_reply;
    QFile* m_file = nullptr;
};

} // namespace vek
