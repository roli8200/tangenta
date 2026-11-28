#pragma once

#include "Scene3D.h"

#include <QByteArray>
#include <QList>
#include <QString>
#include <QStringList>

#include <memory>

namespace vek::d3 {

// Dreiecksnetz (OBJ/STL-Import) in mm, Mitte im Ursprung. Ecken mit Normale und UV; die Gruppen
// sind die Materialgruppen der Datei (ein Teil des Körpers je Gruppe).
struct Mesh {
    struct Group {
        QString name;
        QList<quint32> indices; // je drei Ecken ein Dreieck
    };
    QList<float> positions; // x, y, z je Ecke
    QList<float> normals;
    QList<float> uvs;       // u, v je Ecke
    QList<Group> groups;
    Vec3 minimum, maximum;

    qsizetype vertexCount() const { return positions.size() / 3; }
    qsizetype triangleCount() const;
    void updateBounds();
};

// Ergebnis eines Imports: Netz im Pool und je Gruppe ein Teil mit dem Material der Datei
struct ImportedMesh {
    QString key;
    QList<Part> parts;
    Vec3 size; // Abmessungen in mm nach dem Einpassen
};

// OBJ (samt MTL und Bildtexturen in den Bildpool) bzw. STL (binär oder Text) lesen; das Netz wird
// auf die Mitte gesetzt und so skaliert, dass die grösste Ausdehnung fitSize mm misst
std::optional<ImportedMesh> importMeshFile(const QString& path, double fitSize, QString* error);
// OBJ-Text lesen (ohne MTL); für den Pool und Tests
std::optional<Mesh> parseObj(const QByteArray& text, QStringList* materialNames = nullptr, QString* error = nullptr);
std::optional<Mesh> parseStl(const QByteArray& data, QString* error = nullptr);
// Netz als OBJ-Text (so speichert das Dokument es)
QByteArray writeObj(const Mesh& mesh);

namespace meshpool {
// Netz aufnehmen; Schlüssel = SHA-1 des OBJ-Texts
QString add(const Mesh& mesh);
// Gespeichertes Netz (OBJ-Text) wieder aufnehmen
QString addEncoded(const QByteArray& obj);
std::shared_ptr<const Mesh> mesh(const QString& key);
QByteArray encoded(const QString& key);
bool contains(const QString& key);
} // namespace meshpool

} // namespace vek::d3
