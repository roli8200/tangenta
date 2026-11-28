# Dateien, Import, Export und Druck

Dieses Kapitel beschreibt, welche Dateiformate TANGENTA liest und schreibt, wie Sie Dokumente speichern, exportieren, als PDF ausgeben, drucken und für den Druck ausschiessen.

## Dateiformate {#formats}

| Format | Öffnen / Importieren | Exportieren |
|---|---|---|
| VEK (TANGENTA-Dokument) | ja | Speichern |
| CDR, CMX | ja | CDR (Version 16/X6 und 13/X3) |
| PDF | ja | ja |
| AI (Adobe Illustrator) | ja | ja |
| SVG | ja | ja |
| EPS, PS | ja (über Ghostscript) | EPS |
| DXF | ja | ja |
| PNG, JPEG, TIFF, WebP, BMP, GIF | ja | ja |
| PSD, PCX | ja | ja |
| ICO | ja | ja |
| Kamera-Rohdaten (NEF, CR2, CR3, ARW, DNG, RAF, ORF …) | ja | |
| HTML | | ja |
| TTF (Schriftzeichen) | | ja |

### Öffnen und Importieren

- **Datei > Öffnen …** (`Strg+O`) öffnet eine Datei als eigenes Dokument. Vektordateien (CDR, CMX, PDF, AI, SVG, EPS, PS, DXF) erhalten ein neues Dokument in ihrer Seitengrösse; jede Seite der Datei wird eine Seite des Dokuments. Bilder öffnen sich in einem neuen A4-Dokument.
- **Datei > Importieren …** (`Strg+I`) setzt eine oder mehrere Dateien in das aktuelle Dokument. Eine Vektordatei kommt dabei als Gruppe auf die aktuelle Seite.

Vektordateien werden als bearbeitbare Kurven und Texte eingelesen. Fehlen Schriften, die in der Datei verwendet werden, fragt TANGENTA, ob sie ersetzt oder als Kurven übernommen werden sollen (siehe [Schriftersetzung beim Öffnen](06-text.md#dlg-font-match)).

| Format | Hinweise |
|---|---|
| PDF, AI | PDF und PDF-kompatible AI-Dateien liest TANGENTA direkt; ältere AI-Dateien über Ghostscript. |
| EPS, PS | werden über Ghostscript in PDF umgewandelt und dann gelesen |
| SVG | auch Dateien aus Inkscape |
| DXF | Zeichnungen aus CAD-Programmen |
| Bilder | siehe [Bitmaps](08-bitmaps.md) |

### CorelDRAW-Dateien (CDR, CMX) {#cdr}

TANGENTA öffnet CDR- und CMX-Dateien direkt, ohne Zusatzprogramm. Übernommen werden Kurven, Füllungen (auch Farbverläufe und Maschenfüllungen), Konturen, Transparenz, PowerClip-Inhalte (in TANGENTA als SuperClip), Texte, Ebenen und alle Seiten.

Beim Export wählen Sie im Dateityp zwischen **CDR – Vektorzeichnung (Version 16, X6)** und **CDR – Vektorzeichnung (Version 13, X3)**. Geschrieben werden Kurven, Füllungen, Konturen, Ebenen und Seiten.

## Speichern

- **Datei > Speichern** (`Strg+S`) speichert im TANGENTA-Format `.vek`.
- **Datei > Speichern unter …** (`Strg+Umschalt+S`) speichert unter einem neuen Namen.

TANGENTA-Dateien (`.vek`) sind ZIP-Archive; eingefügte Bilder werden darin unverändert abgelegt. Unter **Extras > Optionen > Arbeitsbereich > Speichern** schalten Sie **Sicherungskopie beim Speichern erstellen** ein.

Unter Windows lässt sich unter **Extras > Optionen > Global > Filter > Verknüpfen** festlegen, dass sich `.vek`-Dateien per Doppelklick in TANGENTA öffnen.

## Exportieren {#dlg-export}

**Datei > Exportieren …** (`Strg+E`) schreibt das Dokument oder die Auswahl in ein anderes Format.

1. Wählen Sie im Dateidialog den **Dateityp** und den Namen. Tippen Sie keine Endung ein, setzt TANGENTA die des gewählten Typs. TANGENTA merkt sich Ordner und Format.
2. Je nach Format folgt ein Dialog **Exportieren – …** mit den Einstellungen.
3. Klicken Sie **Exportieren**.

![Dialog Exportieren – PNG mit Auflösung, Breite und Höhe](img/dlg-export.png)

**Nur markierte Objekte** gibt nur die Auswahl aus (ein Rechteck um die markierten Objekte). Ist etwas ausgewählt, ist das Häkchen bereits gesetzt. Darunter steht die Grösse des Bereichs in mm.

### Vektorformate

| Format | Hinweise |
|---|---|
| **SVG – Scalable Vector Graphics** | für Webseiten und andere Vektorprogramme |
| **AI – Adobe Illustrator** | |
| **EPS – Encapsulated PostScript** | Transparenzen, Schatten, Unschärfe und Linsen kann das Format nicht darstellen. Diese Stellen werden mit dem Untergrund als Bild in genau ihrer Form eingesetzt; alles Deckende bleibt Vektor. Die Auflösung dafür wählen Sie unter **Transparenzen rastern mit**. |
| **DXF – AutoCAD** | für CAD, Laser und Plotter; Transparenzen wie bei EPS |
| **CDR – Vektorzeichnung** | Version 16 (X6) oder 13 (X3), siehe [CDR](#cdr) |
| **TTF – TrueType-Schrift (Auswahl als Zeichen)** | Die ausgewählten Objekte werden ein Zeichen einer Schrift. Sie geben **Schriftname**, **Zeichen**, **Höhe des Objekts**, **Unterkante (Grundlinie = 0)** und **Abstand links und rechts** in Schrifteinheiten an (ein Geviert = 1000 Einheiten). Eine bestehende TANGENTA-Schrift wird ergänzt. |

### Bildformate

PNG, JPEG, TIFF, WebP, BMP, GIF, ICO, PSD und PCX:

| Einstellung | Wirkung |
|---|---|
| **Auflösung** | in dpi; die Pixelgrösse ergibt sich aus Bereich und Auflösung |
| **Breite**, **Höhe** | in Pixeln; ändern die Auflösung, das Seitenverhältnis bleibt |
| **Farbmodus** | **RGB-Farbe (24 Bit)**, **Graustufen (8 Bit)** oder **Schwarzweiss (1 Bit)** |
| **Transparenter Hintergrund** | nur bei Formaten mit Transparenz (PNG, TIFF, WebP, GIF, ICO, PSD) |
| **Qualität** | bei JPEG und WebP, 1–100 % (Vorgabe 90 %) |

### HTML

**HTML – alle Seiten** als Dateityp oder **Datei > Im Web veröffentlichen: HTML …** schreibt alle Seiten des Dokuments als Webseite.

## PDF {#dlg-pdf}

Ein PDF erzeugen Sie auf zwei Wegen:

- **Datei > Als PDF freigeben …**: Im Speicherdialog wählen Sie unter **PDF-Voreinst.** eine Voreinstellung; **Einstellungen …** öffnet alle Einstellungen.
- **Datei > Exportieren …** mit dem Dateityp PDF öffnet direkt den Dialog **PDF-Einstellungen**. Ist etwas ausgewählt, steht der Exportbereich auf **Auswahl**.

Eingebaute Voreinstellungen sind **Druckvorstufe**, **Web**, **Dokumentverteilung**, **Bearbeitung**, **PDF/X-1a**, **PDF/X-3**, **Archivieren (CMYK)** und **Archivieren (RGB)**. Mit **+** speichern Sie die aktuellen Einstellungen als eigene Voreinstellung, mit **−** löschen Sie eine eigene. TANGENTA merkt sich die zuletzt verwendete Voreinstellung.

![PDF-Einstellungen, Register Allgemein](img/dlg-pdf.png)

| Register | Wichtigste Einstellungen |
|---|---|
| **Allgemein** | **Exportbereich** (**Aktuelles Dokument**, **Auswahl**, **Aktuelle Seite**, **Seiten:** z.B. `1-3, 5`), **Seitengrösse** (**Wie in TANGENTA definiert** oder **Durch die ausgewählten Objekte festgelegt**), **PDF-Voreinst.**, **Kompatibilität** (Acrobat 4.0 bis 9.0, PDF/X-1a, PDF/X-3, PDF/A-1b, PDF/A-2b) |
| **Farbe** | **Farben ausgeben als** **Programmeigen** (wie im Dokument, RGB), **RGB**, **CMYK** oder **Graustufen**; **Farbprofil einbetten: sRGB IEC61966-2.1**; **Dokument-Überdruckung beibehalten** |
| **Dokument** | **Autor**, **Stichwörter**, **Betreff**, **Für schnelle Webanzeige optimieren**, **Lesezeichen erstellen** (eines je Seite mit ihrem Namen), **Skizzen erstellen**, **Beim Start anzeigen**, **Kodierung** ASCII 85 oder Binär |
| **Objekte** | **Bitmap-Komprimierung** (Keine, ZIP, JPEG mit JPEG-Qualität), **Bitmap herunterskalieren** für Farbe, Graustufen und Monochrom, **Text und Strichgrafiken komprimieren**, **Allen Text als Kurven exportieren**, **Schriften im Dokument einbetten**, **Base 14-Schriften einbetten**, **Schriftart-Teilmengen**, **Komplexe Füllungen als Bitmaps wiedergeben** (für ältere Belichter) |
| **Druckvorstufe** | **Randanschnittgrenze** in mm, **Druckermarkierungen**: **Schneidemarken**, **Registriermarken**, **Dateiinformationen**, **Densitometerskalen**. Mit Anschnitt oder Marken wird die PDF-Seite grösser; Endformat (TrimBox) und Anschnitt (BleedBox) stehen im PDF. |
| **Sicherheit** | **Kennwort zum Öffnen des Dokuments**, **Berechtigungskennwort**, **Zulässiges Drucken**, **Zulässige Änderungen**, **Kopieren von Text, Bildern und anderem Inhalt zulassen** |
| **Keine Probleme** / **Problem(e)** | Vorabkontrolle: listet mögliche Probleme mit Erklärung. **Nicht mehr überprüfen** schaltet sie ab. Meldet sie Fehler, fragt TANGENTA vor dem Schreiben nach. |

Einige Einstellungen brauchen Ghostscript: CMYK- und Graustufen-Ausgabe, PDF/X, PDF/A-2b, Kennwortschutz, Autor und Stichwörter, Lesezeichen, Skizzen und schnelle Webanzeige. Fehlt Ghostscript, schreibt TANGENTA das PDF trotzdem und meldet, was fehlt. Die Vorabkontrolle warnt bereits vorher.

## Drucken {#dlg-print}

- **Datei > Drucken …** (`Strg+P`) öffnet den Druckdialog des Systems. Sie drucken alle Seiten, die aktuelle Seite oder einen Seitenbereich.
- **Datei > Druckvorschau …** zeigt die Seiten vor dem Druck.

Unter **Extras > Optionen > Global > Drucken** legen Sie fest, ob standardmässig nur die aktuelle Seite gedruckt wird. Unter **Treiberkompatibilität** bestimmt **Drucker kann Dokumentseitengrössen anpassen**, wie die Seite aufs Papier kommt: Ohne diese Option wird der Bogen mittig auf das Papier gesetzt und wenn nötig verkleinert. Text wird immer als Kurven gedruckt.

Etiketten und Layouts wie «Buch» aus den Dokumentoptionen werden beim Drucken auf die Bogen verteilt.

## Seriendruck {#dlg-print-merge}

Mit dem Seriendruck drucken Sie ein Dokument mehrmals mit wechselnden Angaben, etwa Namensschilder, Einladungen oder Gutscheine.

1. Schreiben Sie Platzhalter in Ihre Texte, z. B. «Liebe «Vorname» «Name»». Die Platzhalter stehen in Anführungszeichen « ».
2. Erstellen Sie eine Datentabelle als CSV-Datei, z. B. in einer Tabellenkalkulation. Die erste Zeile enthält die Feldnamen (Vorname, Name …), jede weitere Zeile einen Datensatz. Trennzeichen (Semikolon, Komma, Tabulator) erkennt TANGENTA selbst.
3. Wählen Sie **Datei > Seriendruck …** und **Datentabelle öffnen …**.
4. Mit **Vorschau Datensatz:** oder einem Klick in die Tabelle sehen Sie auf der Zeichenfläche, wie ein Datensatz aussieht. **Platzhalter zeigen** zeigt wieder die Felder.
5. Unter **Datensätze:** schränken Sie bei Bedarf ein, z. B. «1-3, 7». Leer bedeutet alle.
6. **Als PDF speichern …** schreibt alle Datensätze in ein PDF (jeder Datensatz mit allen Seiten), **Drucken …** schickt sie an den Drucker.

Der Dialog zeigt, welche Platzhalter im Dokument stehen und für welche es keine Spalte in der Tabelle gibt. Platzhalter ohne Spalte bleiben unverändert stehen.

## Für Ausgabe sammeln {#collect-output}

**Datei > Für Ausgabe sammeln …** legt alles, was eine Druckerei oder ein anderer Rechner braucht, in einen neuen Ordner «‹Name› – Ausgabe» im gewählten Zielordner:

- eine Kopie des Dokuments (.tng) und ein PDF aller Seiten,
- im Ordner «Schriften» die Schriftdateien aller im Dokument benutzten Schriften,
- im Ordner «Bilder» die Bilder in ihrer ursprünglichen Form,
- den Bericht «Ausgabe-Info.txt» mit Seitengrössen, Schriften, Bildern und deren wirksamer Auflösung.

Schriften ohne auffindbare Datei und Bilder unter 200 dpi meldet TANGENTA am Schluss und im Bericht.

> **Achtung:** Prüfen Sie die Lizenz einer Schrift, bevor Sie Schriftdateien weitergeben.

## Ausschiessen {#dlg-imposition}

**Datei > Ausschiessen …** ordnet die Seiten für den Druck auf grössere Bogen an, etwa für ein Heft oder für mehrere Visitenkarten auf einem Blatt. Rechts sehen Sie eine Vorschau jedes Bogens mit Vorder- und Rückseite.

<!-- Bild: Ausschiessen mit Heft auf A4 quer und Schnittmarken -->

| Einstellung | Bedeutung |
|---|---|
| **Anordnung** | **Heft – Rückendrahtheftung (2 Seiten je Bogenseite)**, **Falzbogen 8 Seiten – Kreuzbruch (4 Seiten je Bogenseite)**, **Mehrfachnutzen (Seiten der Reihe nach)**, **Nutzen wiederholen (z.B. Visitenkarten)**, **Einzelseiten (mit Anschnitt und Marken)** |
| **Papier** | A4, A3, SRA3, A5, SRA4, A2, Letter, Tabloid oder **Benutzerdefiniert** mit eigener Breite und Höhe |
| **Seiten** | welche Seiten des Dokuments (von … **bis** …) |
| **Beidseitig wenden** | **an der kurzen Kante** oder **an der langen Kante**, so wie der Drucker das Blatt beim beidseitigen Druck wendet (nur Heft und Falzbogen). Beim Heft auf A4 quer: kurze Kante. |
| **Falzbogen** | **ineinander (Rückenheftung)** oder **hintereinander (Klebebindung)** (nur Falzbogen 8 Seiten) |
| **Spalten / Zeilen** | Zahl der Nutzen je Bogen, **auto** passt so viele ein wie möglich (Mehrfachnutzen, Nutzen wiederholen) |
| **Abstand** | zwischen den Nutzen; beim Falzbogen der Kopfbeschnitt |
| **Anschnitt** | Rand, der über das Endformat hinausgedruckt wird |
| **Bundzuwachs** | Die Seiten der inneren Bogen rücken zum Bund, damit sie nach dem Falzen nicht nach aussen wandern (nur Heft und Falzbogen). |
| **Marken** | **Schnittmarken**, **Falzmarken**, **Dateiinformation** |

Unter der Vorschau beschreibt TANGENTA das Ergebnis und, beim Heft und Falzbogen, wie Sie die Bogen nach dem Druck zusammenlegen, falzen und heften.

**Drucken …** druckt die ausgeschossenen Bogen, **Als PDF speichern …** schreibt sie in eine PDF-Datei.
