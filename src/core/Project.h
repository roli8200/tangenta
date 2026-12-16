#pragma once

#include <QJsonObject>
#include <QString>
#include <QStringList>

#include <optional>

namespace vek::project {

// Projektordner (ROKA 07.12.2026): ein Ordner mit project.json, dem CI des Projekts (Paket der Ebene Projekt mit den
// Abweichungen vom Kunden-CI) und Unterordnern für Dokumente, Bilder und Ausgaben.
//
//   <Projekt>/project.json   {"format": "tangenta-project", "version": 1, "name", "ci": "CI/<Name>.vci",
//                             "documents": "Dokumente", "images": "Bilder", "output": "Ausgabe"}
//   <Projekt>/CI/<Name>.vci  Projekt-CI, Elter = Kunden-CI
//   <Projekt>/Dokumente/     Dokumente (.vek) und Publikations-CIs
//   <Projekt>/Bilder/
//   <Projekt>/Ausgabe/       PDF und Exporte
inline constexpr char FileName[] = "project.json";
inline constexpr int FormatVersion = 1;

struct Project {
    QString name;
    QString folder; // absoluter Ordner (nur im Speicher)
    QString ci;     // CI-Paket, relativ zum Ordner; leer = Projekt ohne CI
    QString documents = QStringLiteral("Dokumente");
    QString images = QStringLiteral("Bilder");
    QString output = QStringLiteral("Ausgabe");

    bool isValid() const { return !folder.isEmpty(); }
    QString file() const;
    QString ciPath() const;
    QString documentsPath() const;
    QString imagesPath() const;
    QString outputPath() const;
    // Dokumente des Projekts (.vek und .vte im Dokumentordner und seinen Unterordnern), nach Namen
    QStringList documentFiles() const;
    // Liegt die Datei im Projektordner?
    bool contains(const QString& path) const;

    QJsonObject toJson() const;
    static Project fromJson(const QJsonObject& json, const QString& folder);
};

bool save(const Project& project, QString* error = nullptr);
// Projekt, zu dem eine Datei gehört: project.json im Ordner der Datei oder bis zu vier Ebenen darüber
std::optional<Project> findForFile(const QString& file);
// path: project.json oder der Projektordner
std::optional<Project> load(const QString& path, QString* error = nullptr);
// Neues Projekt im Ordner parentFolder/<name>: Unterordner, project.json und ein Projekt-CI (Ebene Projekt) mit
// customerCi als Elter (leer = ohne übergeordnetes CI). Ein schon vorhandenes project.json wird nicht überschrieben.
std::optional<Project> create(const QString& parentFolder, const QString& name, const QString& customerCi, QString* error = nullptr);
// Dateiname aus einem Projektnamen (ohne / \ : * ? " < > |)
QString safeFileName(const QString& name);
// Pfad für einen Verweis: relativ zu baseDir, wenn möglich, sonst absolut (anderes Laufwerk)
QString relativePath(const QString& baseDir, const QString& file);

} // namespace vek::project
