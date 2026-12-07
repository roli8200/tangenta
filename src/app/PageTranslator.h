#pragma once

#include "Editor.h"

#include <QObject>
#include <QPointer>
#include <QSet>
#include <QString>

#include <memory>

namespace vek {

class ClaudeCode;
namespace ai {
class Provider;
}

// Seite übersetzen (ROKA 30.11., mehrsprachige Dokumente): sammelt die Texte einer Originalseite (Textobjekte, auch
// in Gruppen, und Tabellenzellen), schickt sie in einer Anfrage an die eingestellte KI und baut aus der Antwort die
// Absätze mit ihren Formaten wieder auf. Läufe mit eigenem Format reisen als <1>…</1>, Seitenzahlen als {PAGE}.
class PageTranslator : public QObject {
    Q_OBJECT

public:
    struct Item {
        QString key;  // «t<Id>:<Absatz>» oder «c<Id>:<Zeile>:<Spalte>»
        QString text; // mit Markierungen
    };
    // Texte einer Seite in Lesefolge
    static QList<Item> collect(const Page& page, const QSet<NodeId>& only = {});
    static QString systemPrompt(const QString& fromCode, const QString& toCode);
    static QString request(const QList<Item>& items);
    // Antwort (JSON-Objekt Schlüssel -> Übersetzung, auch in ```json … ```) auf die Seite abbilden
    static Editor::PageTranslation parse(const Page& source, const QString& reply, QString* error = nullptr);

    explicit PageTranslator(QObject* parent = nullptr);
    ~PageTranslator() override;
    // Mit dem Zugang aus Optionen > Global > KI; Ergebnis über finished() oder failed(). Die Seite wird beim Aufruf
    // festgehalten (Kopie), Änderungen während der Anfrage stören nicht.
    // only: nur diese Objekte (leer = alle; «Geändertes übersetzen»)
    void translate(const Page& source, const QString& fromCode, const QString& toCode, const QSet<NodeId>& only = {});
    void abort();
    bool busy() const;

signals:
    void finished(const vek::Editor::PageTranslation& result);
    void failed(const QString& message);

private:
    void done(const QString& answer);

    QPointer<ai::Provider> m_provider;
    QPointer<ClaudeCode> m_claude;
    std::unique_ptr<Page> m_snapshot;
};

} // namespace vek
