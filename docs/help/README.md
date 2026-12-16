# Benutzerhilfe – Aufbau und Schreibregeln

Die Hilfe entsteht aus Markdown-Dateien in `docs/help/<sprache>/`. `tools/build-help.py` macht daraus

- die eingebaute Hilfe (`resources/help/<sprache>/*.html`, Qt-Ressource `:/help/…`, Hilfe > Hilfe-Inhalt, F1)
- die Hilfe-Seiten der Webseite (`website/hilfe/…`)

## Dateien

Ein Kapitel = eine Datei, Name `NN-kurzname.md` (Reihenfolge = Inhaltsverzeichnis). `00-index.md` ist die Startseite.

```
00-index.md            Übersicht, Wegweiser
01-erste-schritte.md   Installation, erstes Dokument, speichern, öffnen
02-oberflaeche.md      Hauptfenster, Leisten, Andockfenster, Palette, Ansicht, Zoom, Dokumentfenster
03-werkzeuge.md        alle Werkzeuge der Hilfsmittel-Leiste
04-objekte.md          auswählen, transformieren, anordnen, ausrichten, gruppieren, formen, Kurven bearbeiten
05-fuellung-kontur.md  Füllungen, Konturen, Farben, Palette
06-text.md             Grafiktext, Mengentext, Grundlinienraster, Rechtschreibung
07-effekte.md          Überblendung, Kontur, Extrusion, Hülle, Schatten, Transparenz, Linse, SuperClip …
08-bitmaps.md          Bilder importieren, anpassen, Effekte, SuperTrace, KI-Bildbearbeitung, Freistellen
09-ki.md               KI-Assistent und KI-Zugänge
10-bildersuche.md      Bildersuche
11-seiten-ebenen.md    Seiten, Masterseite, Ebenen, Objekt-Manager, Hilfslinien, Raster
12-dateien.md          Formate, Import/Export, CDR, PDF, Drucken, Ausschiessen
13-anpassen.md         Optionen, Symbolleisten, Tastenkürzel, Sprache, Oberflächengrösse
14-skripte.md          JavaScript-Skripte
15-tastenkuerzel.md    Tastenkürzel nach Bereichen
16-fragen.md           Häufige Fragen und Probleme
17-ci-projekte.md      CI-Pakete, Kaskade, Sperren, Signieren, Projekte, CI-Prüfung
18-ablaeufe.md         Schritt für Schritt: Abläufe von A bis Z (drucken, druckfertiges PDF, Heft, Sprachen …)
19-bitmap-effekte.md   Bitmap-Effekte im Einzelnen: je Effekt- und Korrekturdialog ein Abschnitt (fx-…)
20-optionen.md         Optionen im Einzelnen: je Seite des Dialogs Optionen ein Abschnitt (opt-…)
21-einfach.md          Einfach arbeiten: Perspektiven Einfach/Fortgeschritten, Startseite, Seitenleiste, Kontextleiste, Herunterladen
```

## Format

- Erste Zeile `# Kapiteltitel`. Darunter ein bis zwei Sätze, worum es geht.
- Abschnitte mit `##`, Unterabschnitte mit `###`. Tiefer nicht.
- Abschnitte, zu denen F1 springen soll, tragen eine Kennung: `## Freistellungs-Assistent {#dlg-cutout-assistant}`.
  Kennungen klein, mit Bindestrich, eindeutig über alle Kapitel. Vergebene Kennungen stehen unten.
- Verweise auf andere Stellen: `[Text](08-bitmaps.md#dlg-cutout-assistant)`.
- Bilder: `![Beschreibung](img/name.png)`, Dateien in `docs/help/img/` (für alle Sprachen gemeinsam).
- Videos: `[Video: Titel](https://www.youtube.com/watch?v=…)`.
- Menüpfade fett mit Pfeil: **Bitmaps > Bild mit KI optimieren**. Tasten als `Strg+Z`, `Umschalt`, `Alt`, `F1`.
- Tabellen für Tastenkürzel und Einstellungen, Aufzählungen für Schritte (nummeriert) und Optionen.
- Hinweise als Zitat: `> **Tipp:** …` oder `> **Achtung:** …`.
- Abläufe (Kapitel 18): je Ablauf ein `##`-Abschnitt mit Kennung `workflow-…`, zuerst das Ziel in einem Satz
  («Sie wollen …»), dann nummerierte Schritte mit genauen Menüpfaden und Feldnamen, «Achtung»-Hinweise zu typischen
  Fehlern und «Mehr dazu» mit Verweisen auf die Referenzabschnitte. Die Referenzabschnitte verweisen am Anfang
  zurück: `> **Ablauf:** Schritt für Schritt unter [Titel](18-ablaeufe.md#workflow-…).`

## Kontexthilfe: F1 und «?»-Knopf

`F1` und der «?»-Knopf (oben rechts in Dialogen, in der Titelleiste der Andockfenster) öffnen die Hilfe an der Kennung
des Fensters. Die Zuordnung steht an einer Stelle in `src/app/MainWindow.cpp`: `MainWindow::dialogHelpTopics()`
(Dialogklasse mit `vek::`, ad-hoc-Dialoge `QDialog d(…)` nach ihrem `objectName`) und `MainWindow::dockerHelpTopics()`
(Andockfenster nach `objectName`). Einzelne Fenster können mit `setProperty("helpTopic", …)` eine eigene Kennung
tragen, `setProperty("helpButton", false)` schaltet den Knopf ab (F1 gilt weiter). Neue Dialoge brauchen einen Eintrag
und einen Abschnitt mit der Kennung in `docs/help/de`; die Tests `helpTopicTablesComplete` und
`helpTopicsExistInGermanHelp` (tst_tools) prüfen beides.

## Sprache (Deutsch)

- Leser mit «Sie» anreden, aktiv und direkt: «Wählen Sie …», «Ziehen Sie …».
- Schweizer Schreibung: «ss» statt «ß». Keine Gendersprache.
- Menü- und Feldnamen genau so, wie sie im Programm stehen (aus `src/app/*.cpp`, `tr("…")`; das `&` weglassen).
- Kurz und konkret: was die Funktion tut, wie man sie benutzt, was die Einstellungen bewirken. Keine Werbesprache.
- Nichts erfinden: nur beschreiben, was im Quellcode nachweisbar ist.

## Vergebene Kennungen (F1)

Werkzeuge: `tool-pick`, `tool-shape`, `tool-transform`, `tool-crop`, `tool-zoom`, `tool-curve`, `tool-artistic`,
`tool-rectangle`, `tool-ellipse`, `tool-polygon`, `tool-shapes`, `tool-text`, `tool-table`, `table-paste`, `tool-dimension`,
`tool-connector`, `tool-livesketch`, `tool-effects`, `tool-fill`, `tool-mesh`, `tool-smartfill`, `tool-eyedropper`, `tool-outline`

Andockfenster: `docker-objects`, `docker-properties`, `docker-transform`, `docker-shaping`, `docker-align`,
`docker-pages`, `docker-symbols`, `docker-effects`, `docker-lens`, `docker-corners`, `docker-script`,
`docker-ai`, `docker-artistic`, `docker-changes`, `docker-text`, `docker-styles`, `docker-path-effects`,
`docker-3d`, `print-3d`, `docker-envelope`, `docker-adjustments`, `docker-project-ci`

Dialoge: `dlg-options`, `dlg-customize-toolbars`, `dlg-shortcuts`, `dlg-ai-image`, `dlg-ai-expand`, `dlg-ai-art`, `dlg-cutout`,
`dlg-cutout-assistant`, `dlg-trace`, `dlg-image-adjust`, `dlg-tone-curve`, `dlg-bitmap-effects`,
`dlg-image-search`, `dlg-export`, `dlg-pdf`, `dlg-print`, `dlg-imposition`, `print-ready`, `dlg-color`, `dlg-gradient`,
`dlg-pattern`, `dlg-outline-pen`, `dlg-spell`, `dlg-qrcode`, `dlg-font-match`, `dlg-ai-accounts`, `dlg-print-merge`, `dlg-tiled-clones`, `dlg-mcp`,
`dlg-qrbill`, `dlg-place-page`, `dlg-fonts`, `dlg-new-document`, `dlg-find-objects`, `dlg-duplicate`, `dlg-copy-properties`,
`dlg-replace-text`, `dlg-bevel`, `dlg-mosaic`, `dlg-convert-bitmap`, `dlg-color-corrections`, `dlg-export-glyph`, `ai-progress`, `dlg-options-qrbill`, `qrbill-steps`,
`dlg-ci-editor`, `dlg-ci-link`, `dlg-ci-check`, `dlg-new-project`, `dlg-ai-upscale`, `dlg-chart`

Jeder Dialog und jedes Andockfenster springt auf einen Abschnitt, der genau ihn beschreibt (alle Felder, Wirkung,
Vorgaben). Eine Kennung darf nur dann für mehrere Fenster gelten, wenn es derselbe Dialog in zwei Formen ist (Test
`helpTopicsAreSpecific`). Effekt-Dialoge: `fx-<gruppe>-<name>` aus der Kennung des Effekts (`effectHelpTopic` in
`src/app/ImageDialogs.cpp`); Optionen-Seiten: `MainWindow::optionPageHelpTopics()` mit `opt-…`.

Dialoge (eigene Abschnitte, 08.12.): `dlg-about`, `dlg-remote-login`, `dlg-new-table`, `dlg-table-import`, `dlg-table-window`,
`docker-artistic`, `dlg-align`, `dlg-style`, `dlg-material-download`, `dlg-qrbill-cell`, `dlg-photo-mosaic`, `dlg-pointillize`,
`dlg-color-mask`, `dlg-resample`, `dlg-straighten`, `dlg-ai-account`, `dlg-image-viewer`, `dlg-insert-pages`,
`dlg-duplicate-page`, `dlg-move-page`, `dlg-new-language`, `dlg-cross-reference`, `dlg-calibrate-rulers`, `grid`,
`dlg-import-pages`, `dlg-templates`, `dlg-print-preview`, `dlg-label-custom`, `dlg-ci-colors`, `dlg-ci-font`,
`dlg-ci-variable`, `dlg-ci-page`, `dlg-ci-take-over`, `dlg-ci-update`, `docker-3d-settings`

Abläufe (18-ablaeufe.md): `workflows`, `workflow-print`, `workflow-print-pdf`, `workflow-imposition`, `workflow-booklet`,
`workflow-signature`, `workflow-step-repeat`, `workflow-languages`, `workflow-print-merge`, `workflow-template`,
`workflow-book`, `workflow-cutout`, `workflow-trace`, `workflow-collect`, `workflow-web`, `workflow-flyer-simple`,
`workflow-upscale`, `workflow-chart`, `workflow-more`

Einfach arbeiten (21-einfach.md; das Programm öffnet sie: Perspektiven-Frage, Seitenleiste und ihr «?» je Register und
Abschnitt von Elemente, Seitenstreifen, Grösse ändern, Herunterladen, einfache Bilddialoge): `simple-perspectives`,
`simple-window`, `simple-menus`, `simple-start`, `simple-topbar`, `simple-sidebar`, `simple-vorlagen`, `simple-elemente`,
`simple-elemente-shapes`, `simple-elemente-lines`, `simple-elemente-icons`, `simple-elemente-stickers`,
`simple-elemente-frames`, `simple-elemente-charts`, `simple-elemente-backgrounds`, `simple-elemente-more`, `simple-text`,
`simple-fotos`, `simple-marke`, `simple-ki`, `simple-ebenen`, `simple-letters`, `simple-context`, `simple-image`,
`simple-image-improve`, `simple-image-expand`, `simple-image-effects`, `simple-image-straighten`, `simple-image-trace`,
`simple-image-draw`, `simple-pages`, `simple-resize`, `simple-download`, `simple-hinweise`

Themen: `baseline-grid`, `pages`, `layers`, `guides`, `snapping`, `cdr`, `formats`, `templates`, `clipboard`, `windows`, `page-numbers`, `barcode`, `trace-centerline`, `collect-output`, `first-start`, `languages`, `languages-compare`, `book-view`,
`about`, `import`, `bitmap-commands`, `rulers`, `labels`, `remote`, `color-scheme`, `text-variables`, `toc`,
`template-folders`, `template-folders-linux-mac`, `grid-per-paragraph`,
`ci-overview`, `ci-cascade`, `ci-rules`, `ci-signing`, `ci-global-folder`, `ci-projects`, `ci-update`, `ci-howto`, `ci-defaults`, `ci-color-links`,
`charts`, `equal-spacing`, `superclip`, `ai-gpu`, `setup-windows`, `setup-custom`, `setup-maintenance`, `setup-silent`
