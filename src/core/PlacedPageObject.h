#pragma once

#include "DrawObject.h"

#include <QJsonObject>
#include <QSizeF>

#include <functional>
#include <memory>

namespace vek {

class Document;
class Layer;
class Page;

// Platzierte Seite (ROKA 02.12., wie eine platzierte InDesign-Datei): zeigt eine Seite dieses oder eines anderen
// .vek-Dokuments als verknüpftes Objekt, das sich selbst nachführt.
//
// Lokale Koordinaten sind die der Quellseite (mm, oben links); die Transformation legt sie auf die Seite, also lässt
// sich das Objekt wie jedes andere skalieren, drehen und neigen. Gezeichnet werden die Objekte der Quellseite (samt
// Masterseite) als Vektoren, beschnitten am Rahmen: der Seite oder dem Begrenzungsrechteck des Inhalts. Hat die Quelle
// Sprachfassungen, zeigt das Objekt die Fassung in der aktiven Sprache des Dokuments.
//
// Fremde Dateien lädt placed::refresh in einen Zwischenspeicher (je Datei, neu bei Änderung). Damit das Dokument auch
// ohne die Datei richtig aussieht, merkt sich das Objekt einen Schnappschuss der Quellseite (Dokumentbaum mit
// Masterseite und Sprachfassungen); er wird mitgespeichert, seine Bilder landen im Container.
class PlacedPageObject final : public DrawObject {
public:
    PlacedPageObject();

    QString typeName() const override { return QStringLiteral("placedpage"); }
    QPainterPath localPath() const override;
    // Wie ein Bild: überall im Rahmen zu treffen
    bool hitTest(const QPointF& point, double tolerance, bool treatAsFilled) const override;

    // Quelle: Datei relativ zum Dokument (wenn möglich) und absolut; beide leer = dieses Dokument
    QString file() const { return m_file; }
    QString absoluteFile() const { return m_absoluteFile; }
    void setFile(const QString& relative, const QString& absolute)
    {
        m_file = relative;
        m_absoluteFile = absolute;
    }
    bool isExternal() const { return !m_file.isEmpty() || !m_absoluteFile.isEmpty(); }
    // Id der Originalseite in der Quelle (Sprachfassungen folgen der aktiven Sprache)
    NodeId sourcePage() const { return m_page; }
    void setSourcePage(NodeId id) { m_page = id; }
    // Rahmen = Seite (sonst Begrenzungsrechteck des Inhalts)
    bool clipToPage() const { return m_clipToPage; }
    void setClipToPage(bool on) { m_clipToPage = on; }
    // Objekte der Masterseite der Quelle mitzeichnen
    bool includeMaster() const { return m_includeMaster; }
    void setIncludeMaster(bool on) { m_includeMaster = on; }
    // Rahmen in lokalen Koordinaten (Seite bzw. Inhalt)
    QRectF frame() const;

    // Zuletzt gesehener Stand der Quelle; placed::resolveAll führt ihn nach jeder Änderung nach (ohne
    // Rückgängig-Schritt, wie der Schnappschuss eines Klons), gespeichert wird er mit.
    QSizeF pageSize() const { return m_pageSize; }
    QRectF contentRect() const { return m_content; }
    int pageNumber() const { return m_pageNumber; } // 1-basiert, 0 = unbekannt
    void setSourceState(const QSizeF& pageSize, const QRectF& content, int pageNumber) const
    {
        m_pageSize = pageSize;
        m_content = content;
        m_pageNumber = pageNumber;
    }
    // Schnappschuss der Quelle (nur fremde Dateien) und Fingerabdruck der Quelle dazu
    const QJsonObject& snapshot() const { return m_snapshot; }
    QString sourceHash() const { return m_sourceHash; }
    void setSnapshot(const QJsonObject& snapshot, const QString& hash) const;
    // Dokument aus dem Schnappschuss (beim ersten Gebrauch gebaut); nullptr = keiner
    std::shared_ptr<const Document> snapshotDocument() const;

    // Ergebnis der letzten Auflösung (nur im Speicher)
    enum class Status {
        Ok,
        Unresolved,  // Datei noch nicht geladen
        Missing,     // Datei fehlt oder ist unlesbar: Schnappschuss mit Warnung
        PageMissing, // Datei da, Seite nicht (gelöscht)
        Cycle,       // zeigt sich selbst (direkt oder über andere Dateien)
    };
    Status status() const { return m_status; }
    void setStatus(Status status) const { m_status = status; }

    QList<PropertyDescriptor> propertyDescriptors() const override;
    QVariant propertyValue(const QString& id) const override;
    bool setPropertyValue(const QString& id, const QVariant& value) override;

    void writeProperties(QJsonObject& out) const override;
    void readProperties(const QJsonObject& in) override;

private:
    QString m_file;
    QString m_absoluteFile;
    NodeId m_page = InvalidNodeId;
    bool m_clipToPage = true;
    bool m_includeMaster = true;
    mutable QSizeF m_pageSize = QSizeF(210.0, 297.0);
    mutable QRectF m_content;
    mutable int m_pageNumber = 0;
    mutable QJsonObject m_snapshot;
    mutable QString m_sourceHash;
    mutable std::shared_ptr<const Document> m_snapshotDoc;
    mutable Status m_status = Status::Unresolved;
};

// Auflösen, Laden und Prüfen platzierter Seiten
namespace placed {

// Dokument, in dem ein platziertes Objekt liegt, mit seiner Datei (absolut, leer = ungespeichert). root ist das
// geöffnete Dokument: verweist eine Quelle (auch verschachtelt) auf dessen Datei, gilt das geöffnete Dokument,
// nicht der Stand auf der Platte (sonst bliebe A→B→A unentdeckt, solange A nicht gespeichert ist).
struct Context {
    const Document* doc = nullptr;
    QString file;
    const Document* root = nullptr;
    QString rootFile;
};

// Wie im Dateisystem (Windows: ohne Gross/Klein, Schrägstriche gleich)
bool sameFile(const QString& a, const QString& b);
// Pfad relativ zum Ordner von hostFile; leer, wenn keiner geht (ungespeichert, anderes Laufwerk)
QString relativePath(const QString& absolute, const QString& hostFile);
// Absolute Pfade, unter denen die Quelle gesucht wird: zuerst relativ zum Dokument, dann der absolute
QStringList candidatePaths(const PlacedPageObject& o, const QString& hostFile);

// Zwischenspeicher der fremden Dokumente (gilt für die ganze Sitzung, alle offenen Dokumente teilen ihn)
// Geladenes Dokument ohne Dateizugriff; nullptr = nicht geladen (oder fehlt)
std::shared_ptr<const Document> cached(const QString& absolutePath);
// Laden, wenn noch nicht geladen oder die Datei sich geändert hat (force: immer); false = fehlt oder unlesbar
bool load(const QString& absolutePath, bool force = false, QString* error = nullptr);
// Fehlte die Datei beim letzten Versuch?
bool missing(const QString& absolutePath);
// Für Tests: alles vergessen
void clearCache();

struct Source {
    std::shared_ptr<const Document> holder; // hält ein fremdes Dokument bzw. den Schnappschuss am Leben
    const Document* doc = nullptr;
    QString file;              // Datei des Quelldokuments (für verschachtelte Verweise), leer = ungespeichert
    const Page* page = nullptr; // Seite in der gezeigten Sprache
    int pageIndex = -1;        // Position der Originalseite (0-basiert)
    PlacedPageObject::Status status = PlacedPageObject::Status::Unresolved;
    bool fromSnapshot = false;
    // Kontext für Objekte dieser Quelle
    Context context(const Context& outer) const { return {doc, file, outer.root, outer.rootFile}; }
};
// Quelle eines platzierten Objekts im Dokument ctx.doc, Sprachfassung language (leer = Original). Ohne Dateizugriff:
// nicht geladene Dateien kommen aus dem Schnappschuss.
Source resolve(const PlacedPageObject& o, const Context& ctx, const QString& language);

// Zeichenreihenfolge einer Quelle: sichtbare Ebenen der Masterseite (wenn eingeschlossen, ohne Arbeitsfläche), dann
// die der Seite
QList<const Layer*> layers(const Source& source, bool includeMaster);
// Begrenzungsrechteck der Objekte dieser Ebenen (lokale Koordinaten der Quelle)
QRectF contentBounds(const QList<const Layer*>& layers);

// Würde candidate auf der Seite hostPage (im Dokument ctx.doc, auch die Masterseite) sich selbst zeigen – direkt oder
// über andere Seiten und Dateien (A→B→A)?
bool createsCycle(const PlacedPageObject& candidate, const Page* hostPage, const Context& ctx, const QString& language);

// Fremde Quellen des Dokuments laden bzw. neu laden, auch verschachtelte; liefert die Dateien, die neu geladen wurden.
// Fehlende Dateien merkt sich der Zwischenspeicher (missing()).
QStringList refresh(const Context& ctx, bool force = false);
// Absolute Pfade aller fremden Quellen (auch verschachtelter), die zuletzt gefunden wurden
QStringList linkedFiles(const Context& ctx);

// Nach jeder Änderung des Dokuments (Document::updateTextFlow): Rahmen, Seitennummer, Schnappschuss und Status der
// platzierten Seiten nachführen. Ohne Dateizugriff.
void resolveAll(const Document& doc);

// Schnappschuss: Dokumentbaum mit der Masterseite (ohne Arbeitsfläche; ohne Ebenen, wenn nicht eingeschlossen) und
// der Originalseite samt ihren Sprachfassungen. Ids bleiben, damit Verweise innerhalb gelten.
QJsonObject snapshotOf(const Document& doc, NodeId originalPage, bool includeMaster);
// Fingerabdruck dessen, was der Schnappschuss enthielte
QString hashOf(const Document& doc, NodeId originalPage, bool includeMaster);

} // namespace placed

} // namespace vek
