# Redaktionssystem für TANGENTA – Konzept und Architektur

Stand: 07.12.2026 (Gespräch ROKA / Claude). Ziel: **TANGENTA 1.0**. Nicht Teil von 0.95; 0.95 legt mit Projekten
und CI die Grundlage (Abschnitt 2).

## 1. Ziel und Rahmen

Ein Redaktionssystem, in dem eine Redaktion eine Zeitschrift oder Zeitung plant und schreibt, und aus dem der
Schriftsetzer bzw. Designer in TANGENTA die ganze Ausgabe baut.

- **Webfrontend** für Redaktionsleitung, Redakteure, Reporter und Content Producer (Fotografen, Grafiker …):
  Themen der nächsten Ausgabe festlegen, Artikel online mit festen Feldern erstellen und bearbeiten, Bilder
  einpflegen.
- **TANGENTA** ist das Layout-Programm: liest Artikel, Bilder und CI und setzt daraus die Seiten.
- **Eigener Server in Java**. Nicht auf ThurWiki aufgebaut (ROKA 07.12.: würde es überladen), nicht Superdesk.
- **Betrieb bei ThurData.**
- **Lizenz GPL-3.0-or-later**, wie TANGENTA.

Marktumfeld: Die verbreiteten Redaktionssysteme (WoodWing Studio mit InDesign/InCopy, EidosMedia Méthode, Atex,
ppi Media, Naviga) sind kommerziell. Das offene Superdesk (Sourcefabric, AGPL-3.0) ist ein Newsroom-System für
Agenturen und Digitales ohne Seitenumbruch für den Druck. Eine freie Lösung mit echtem Drucklayout gibt es so nicht.

## 2. Grundlage aus 0.95: Projekte und CI

Entscheide ROKA 07.12.2026:

- **CI-Kaskade Kunde → Projekt → Publikation.** Jede Ebene trägt Teile des CI bei; für die Publikation werden die
  Ebenen zusammengeführt und dann verwendet.
  - Jedes CI-Element hat einen Namen oder eine Rolle (Farbe «Hausrot», Absatzstil «Titel», Logo «Hauptlogo
    farbig», Schrift, Satzspiegel, Raster, Masterseite, Textvariable «Impressum», Vorlage).
  - Eine tiefere Ebene ergänzt Elemente oder übersteuert gleichnamige; ein auf höherer Ebene **gesperrtes**
    Element kann darunter niemand übersteuern.
  - Der CI-Editor zeigt bei jedem Element seine Herkunft («Hausrot – Kunde, gesperrt»).
- **CI-Paket, verknüpft** (Variante B): eigene Datei (gleicher Container wie `.vek`), Dokumente verweisen mit
  Kennung und Version darauf und übernehmen Änderungen («CI aktualisiert – übernehmen?» mit Übersicht).
- **Gepflegt von Designern bzw. einer Intake-Abteilung** im Programm (CI-Editor), Dokumente nutzen das CI lesend.
- **Sperren verbieten** (nicht nur warnen). Gegen Absicht schützt erst: Paket schreibgeschützt auf dem Server und
  von Intake **signiert**; TANGENTA lehnt veränderte Pakete ab. Pro CI einstellbar: CI-fremde Farben und Schriften
  erlaubt oder verboten.
- **Projektordner** mit `project.json` (CI des Projekts, Abweichungen, Dokumente, Bilder, später Ausgaben).
- Offen: Co-Branding (zweites, unabhängiges CI für einen Rahmen oder eine Gruppe, «Gast-CI»), erst bei Bedarf.

Das Redaktionssystem nutzt dieselbe Kaskade: Mandant (Kunde) → Projekt → Publikation.

## 3. Rollen

| Rolle | Arbeitet in | Aufgaben |
|---|---|---|
| Redaktionsleitung | Web | Ausgaben anlegen, Themen und Seitenplan, Aufträge verteilen, freigeben |
| Redakteur, Reporter | Web | eigene Artikel schreiben und bearbeiten |
| Content Producer (Fotograf, Grafiker) | Web | Bilder und Grafiken mit Legende, Bildnachweis und Rechten hochladen |
| Korrektorat | Web | Korrektur im Text und auf der Seitenvorschau |
| Schriftsetzer, Designer | TANGENTA | Seiten aus Artikeln und Bildern bauen, Länge abgleichen, Ausgabe erzeugen |
| Intake | TANGENTA | CI pflegen (Kunde, Projekt, Publikation) |
| Administration | Web | Mandanten, Benutzer, Rollen, Publikationen |

Rechte gelten je Mandant und Publikation; eine Person kann mehrere Rollen haben.

## 4. Datenmodell

    Mandant (Kunde)
    └── Projekt
        └── Publikation ──────────── CI (Kaskade Mandant → Projekt → Publikation)
            └── Ausgabe               Erscheinungsdatum, Redaktionsschluss, Seitenzahl, Status
                ├── Seitenplan        Seiten, Ressorts, Anzeigenflächen, Platzierungen
                ├── Thema / Auftrag   Ressort, Seite(n), Soll-Länge, verantwortliche Person, Termin
                │   └── Artikel       Felder, Fassungen, Status, Sperre
                │       └── Medien    Verwendung eines Bildes im Artikel (Ausschnitt, Legende)
                └── Kommentare        Rückfragen, Korrekturen (im Text oder auf der Seite)
    Medienarchiv (je Mandant)         Original, Ausschnitte, Bildnachweis, Rechte, Ablaufdatum

### Artikel

Felder (je Publikation erweiterbar):

| Feld | Inhalt |
|---|---|
| `dachzeile` | Kicker über dem Titel |
| `titel` | Haupttitel |
| `untertitel` | optional |
| `lead` | Vorspann |
| `lauftext` | Absätze, Zwischentitel, Zitate, Aufzählungen, Kästen; Auszeichnungen nur fett, kursiv, Link, Fussnote |
| `bilder` | Verweise auf Medien mit Bildlegende und Ausschnitt |
| `autor` | eine oder mehrere Personen, Kürzel |
| `kasten` | Infobox, optional mehrere |
| `quelle` | Quellenangaben, optional |

Der Lauftext ist strukturiert (keine Gestaltung, keine Schriften, keine Farben); wie er aussieht, bestimmt allein das
CI in TANGENTA. Jeder Artikel hat Fassungen (jede Speicherung bleibt erhalten), einen Status und eine Sperre.

Austauschformat (JSON, offen dokumentiert, Beispiel):

    {
      "id": "a-2027-03-0142",
      "version": 7,
      "status": "freigegeben",
      "sollLaenge": {"zeichen": 3200},
      "felder": {
        "dachzeile": "Seeufer",
        "titel": "Sommernacht am See",
        "lead": "Das Open Air lockte 4000 Gäste …",
        "lauftext": [
          {"typ": "absatz", "text": "Am Samstagabend …"},
          {"typ": "zwischentitel", "text": "Bühne auf dem Wasser"},
          {"typ": "absatz", "text": "Die Bühne …", "marken": [{"von": 4, "bis": 9, "art": "kursiv"}]}
        ],
        "bilder": [{"medium": "m-88123", "legende": "Die Bühne bei Sonnenuntergang.", "ausschnitt": [0.1, 0.0, 0.9, 0.8]}],
        "autor": [{"name": "…", "kuerzel": "…"}]
      },
      "sprache": "de"
    }

### Status

    Idee → Auftrag → in Arbeit → Korrektur → freigegeben → platziert → gedruckt
                         ↑______________|  (zurück zur Bearbeitung)

Ändert sich ein freigegebener oder platzierter Artikel, fällt er auf «Korrektur» zurück und TANGENTA zeigt die
Änderung an.

## 5. Arbeitsweise

**Text zuerst, mit Soll-Länge aus dem Layout** (Mischweg):

- Artikel entstehen strukturiert und kanalneutral; Web und App brauchen den Inhalt unabhängig vom Druck.
- Der Seitenplan gibt jedem Thema eine Soll-Länge (Zeichen oder Zeilen). Die Redaktion sieht beim Schreiben
  laufend «noch 240 Zeichen».
- Sobald der Artikel in TANGENTA platziert ist, misst TANGENTA die echte Länge im Rahmen und meldet sie zurück:
  die Redaktion sieht im Web «3 Zeilen zu lang».
- Seiten, bei denen die Gestaltung führt (Titelseite, grosse Reportagen), entstehen **Layout zuerst**:
  der Designer legt die Seite mit Platzhaltern an, daraus ergeben sich die Soll-Längen.
- Wiederkehrende Rubriken fliessen **Text zuerst** in Vorlagen der Publikation.

## 6. Ablauf

1. **Planung** (Web): Redaktionsleitung legt die Ausgabe an, plant Seiten, Ressorts und Anzeigenflächen, legt
   Themen mit Soll-Länge, verantwortlicher Person und Termin fest.
2. **Schreiben** (Web): Redaktion schreibt in die Felder; Zähler gegen die Soll-Länge; Sperre während der
   Bearbeitung; Fassungen.
3. **Bilder** (Web): Content Producer laden Bilder hoch (Legende, Bildnachweis, Rechte, Ablaufdatum) und hängen sie
   an Artikel; Ausschnittvorschläge.
4. **Korrektur** (Web): Korrektorat liest im Text; Status «Korrektur» → «freigegeben».
5. **Layout** (TANGENTA): Andockfenster **«Ausgabe»** zeigt Seitenplan und Artikel mit Status. Der Designer zieht
   einen Artikel auf die Seite oder in einen Vorlagenrahmen:
   - Felder werden über die Zuordnung der Publikation den CI-Stilen zugewiesen (`titel` → Absatzstil «Titel»,
     `lead` → «Lead», Zwischentitel → «Zwischentitel» …).
   - Bilder kommen in Bildrahmen, Legende in den Legendenrahmen.
   - Der Rahmen bleibt mit dem Artikel verknüpft; Änderungen aus dem Web kommen nach und werden markiert (wie die
     Änderungsmarkierung der mehrsprachigen Dokumente).
   - TANGENTA misst Über- bzw. Unterlänge je Artikel und meldet sie zurück.
6. **Seitenvorschau** (Web): TANGENTA stellt je Seite eine Vorschau mit den Flächen der Artikel ins Web. Redaktion
   und Korrektorat sehen ihren Artikel im Layout; ein Klick auf eine Fläche öffnet den Artikel.
7. **Korrektur auf der Seite** (Web → TANGENTA): Anmerkungen mit Lage auf der Seite; TANGENTA zeigt sie als Notizen
   am Objekt.
8. **Freigabe und Ausgabe**: Redaktionsleitung gibt Seiten frei; TANGENTA erzeugt PDF/X für die Druckerei; die
   Webfassung kommt aus denselben Artikeln. Status «gedruckt», Ausgabe wird archiviert.

## 7. Architektur

    Browser (Redaktion, Leitung, Fotografen, Korrektorat)
        │ HTTPS: REST + Live-Ereignisse
        ▼
    Redaktions-Server (Java) ─── PostgreSQL (Daten, Fassungen, Volltextsuche)
        │                    └── S3-Speicher (Medien, Seitenvorschauen, PDF)
        │ HTTPS: REST + Live-Ereignisse
        ▼
    TANGENTA (Layout, CI, PDF/X)

### Server
- **Java 25 (LTS)**, ein Dienst; Framework-Entscheid offen (Spring Boot oder Quarkus).
- **PostgreSQL**: Datenmodell aus Abschnitt 4, Fassungen als eigene Tabelle, Volltextsuche über Artikel und
  Medien.
- **Medien in S3** (ThurData S3), Vorschaubilder serverseitig erzeugt; Originale unverändert.
- **Live-Ereignisse** (Server-Sent Events oder WebSocket): Artikel geändert, Sperre, Status, Längenmeldung,
  Kommentar.
- **Anmeldung**: eigene Konten mit Rollen; später OIDC/SSO.
- **Protokoll** aller Änderungen (wer, wann, was).

### Webfrontend
- Browser-Anwendung (TypeScript; Vue liegt nahe, Entscheid offen) mit einem strukturierten Editor, der nur die
  erlaubten Feldtypen und Auszeichnungen zulässt (ProseMirror-Familie).
- Ansichten: Ausgabenplanung (Seitenplan als Raster der Seiten), Themenliste, Artikel-Editor mit Längenzähler,
  Medienarchiv, Seitenvorschau mit Anmerkungen, Freigabe.

### TANGENTA
- Verbindung zum Server in den Optionen (Adresse, Anmeldung im Anmeldespeicher des Systems wie bei
  RemoteDocument/WebDAV).
- Andockfenster «Ausgabe»: Seitenplan, Artikel mit Status und Länge, Ziehen auf die Seite.
- Verknüpfter Artikelrahmen (Artikel-Kennung, Feld, Fassung); Zuordnung Feld → CI-Stil kommt aus dem CI der
  Publikation.
- Nachführen bei Änderungen mit Markierung; Konflikt, wenn im Layout lokal am Text geändert wurde (lokale
  Satzkorrekturen wie Trennungen bleiben, Textänderungen gehen zurück ins System).
- Längenmessung je Artikel, Seitenvorschauen und Flächen hochladen, Anmerkungen als Notizen.
- Arbeiten ohne Verbindung mit zwischengespeicherten Artikeln; Abgleich beim Wiederverbinden.
- Zuerst (Phase P1) gegen einen Projektordner mit Artikel-JSON-Dateien, damit TANGENTA ohne Server testbar ist.

### Schnittstelle (Skizze)

    GET  /api/publikationen                       Publikationen des Benutzers
    GET  /api/ausgaben/{id}                       Ausgabe mit Seitenplan und Themen
    GET  /api/artikel/{id}[?version=n]            Artikel (JSON aus Abschnitt 4)
    PUT  /api/artikel/{id}                        speichern (mit erwarteter Fassung, sonst Konflikt)
    POST /api/artikel/{id}/sperre                 sperren / DELETE entsperren
    POST /api/artikel/{id}/laenge                 Längenmeldung aus TANGENTA
    GET  /api/medien/{id}[/original|/vorschau]    Bild
    PUT  /api/ausgaben/{id}/seiten/{n}/vorschau   Seitenvorschau + Flächen aus TANGENTA
    GET  /api/ausgaben/{id}/kommentare            Anmerkungen
    GET  /api/ci/{publikation}                    zusammengeführtes, signiertes CI-Paket
    GET  /api/ereignisse                          Live-Ereignisse

## 8. Betrieb bei ThurData

- Gehostet bei ThurData in der Schweiz; Daten verlassen die Schweiz nicht.
- Mandantenmodell offen: eine Instanz für mehrere Kunden mit strikter Trennung oder eine Instanz je Kunde (wie die
  ThurCloud-Flotte).
- Sicherung über die bestehende Backup-Infrastruktur (PBS), Medien im S3 mit Versionierung.
- TLS, Rechte je Rolle, Protokoll; Warnung, bevor Bildrechte ablaufen.

## 9. Später

- Mehrsprachige Artikel mit KI-Übersetzung (TANGENTA kann mehrsprachige Dokumente schon).
- KI-Hilfen: Text auf die Soll-Länge kürzen, Lead oder Titel vorschlagen, Bildlegende aus dem Bild.
- Anzeigensystem anbinden (Anzeigenflächen im Seitenplan).
- Webausgabe direkt aus den Artikeln.

## 10. Phasen

| Phase | Inhalt |
|---|---|
| **0.95** | Projekte und Projektordner, CI-Kaskade, CI-Editor, Sperren, signierte CI-Pakete |
| **P1** | Artikelformat (JSON), Andockfenster «Ausgabe» mit Projektordner, Zuordnung Feld → Stil, Nachführen, Längenmessung |
| **P2** | Server-MVP: Mandanten, Benutzer, Rollen, Publikationen, Ausgaben, Themen, Artikel-Editor, Medien, Status, Sperren; TANGENTA verbindet sich |
| **P3** | Rückkanal: Seitenvorschau im Web, Längenmeldung live, Korrektur auf der Seite, Freigabe, PDF/X |
| **1.0** | Pilot mit einer echten Publikation, Betrieb bei ThurData |

## 11. Offene Entscheide

- Pilot-Publikation
- Server-Framework (Spring Boot oder Quarkus), Webfrontend-Framework
- Mandantenmodell (eine Instanz für alle oder je Kunde)
- Name des Redaktionssystems
- Co-Branding (Gast-CI) ja oder nein
