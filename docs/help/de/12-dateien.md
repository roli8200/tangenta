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

Enthält eine TANGENTA-Datei dieselbe Objektnummer mehrmals (etwa aus einem Skript, das Dateien erzeugt), macht TANGENTA die Nummern beim Öffnen eindeutig. Verweise wie Text am Pfad, Klone und Verbinder zeigen danach auf das Objekt derselben Seite. Eine Meldung nennt, wie viele Nummern und Verweise angepasst wurden; prüfen Sie das Dokument und speichern Sie es. Text am Pfad folgt nur einem Pfad auf derselben Seite oder der Masterseite.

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

## Vorlagen {#templates}

Eine Vorlage (Endung **.vte**) ist ein Dokument, aus dem Sie immer wieder neue Dokumente machen: Briefpapier, ein Kalender, ein Flyer mit festem Aufbau. Sie verhält sich wie eine Word-Vorlage:

- **Datei > Als Vorlage speichern …** legt eine Kopie des Dokuments als Vorlage in Ihren **eigenen Vorlagenordner** ab (Vorgabe «TANGENTA-Vorlagen» unter Dokumente), mit einem Vorschaubild der ersten Seite. Ein Unterordner wird im Vorlagen-Dialog zur Kategorie. Das offene Dokument behält seinen Namen.
- **Datei > Neu aus Vorlage …** (auch auf der Startseite) öffnet den **Vorlagen-Dialog**: links die Kategorien (Flyer, Einladungen, Visitenkarten …, dazu «Alle Vorlagen» und «Eigene Vorlagen»), rechts die Vorlagen als Kacheln mit Vorschaubild, oben eine Suche. Ein Doppelklick oder **Neues Dokument** öffnet ein **neues, unbenanntes Dokument** mit dem Inhalt der Vorlage; die Vorlage selbst bleibt unverändert. **Durchsuchen …** wählt eine Vorlage oder Zeichnung aus einem anderen Ordner. Auch ein Doppelklick auf eine .vte-Datei im Explorer gibt ein neues Dokument.

### Vorlagenordner {#template-folders}

TANGENTA liest Vorlagen aus zwei Ordnern, beide unter **Extras > Optionen … > Global > Vorlagen** einstellbar:

| Ordner | Vorgabe | Inhalt |
|---|---|---|
| **Global** (für alle Benutzer) | `C:\ProgramData\Tangenta\Vorlagen` | die mitgelieferten Vorlagen (vom Setup installiert) und Firmenvorlagen der IT; schreiben dürfen nur Administratoren |
| **Eigene** (lokal, je Benutzer) | `Dokumente\TANGENTA-Vorlagen` | Ihre eigenen Vorlagen |

Die IT kann die Ordner auch über die Registry bzw. Gruppenrichtlinien vorgeben, zum Beispiel ein Netzlaufwerk mit den Firmenvorlagen:

| Schlüssel | Wert | Bedeutung |
|---|---|---|
| `HKLM\Software\TANGENTA` | `GlobalTemplateFolder` | globaler Ordner für alle Benutzer (das Setup schreibt die Vorgabe) |
| `HKLM\Software\TANGENTA` | `GlobalTemplateFolderHasPriority` | `1`: dieser Ordner gilt immer, in den Optionen ist das Feld gesperrt; `0` (Vorgabe): die Wahl des Benutzers geht vor |
| `HKCU\Software\TANGENTA` | `GlobalTemplateFolder` | vom Benutzer gewählter globaler Ordner (TANGENTA schreibt ihn mit, wenn man ihn in den Optionen ändert) |
| `HKCU\Software\TANGENTA` | `LocalTemplateFolder` | eigener Vorlagenordner des Benutzers |

Rangfolge für den globalen Ordner: Vorgabe der IT mit Vorrang, sonst die Wahl des Benutzers (Optionen bzw. HKCU), sonst die Vorgabe der IT ohne Vorrang, sonst `C:\ProgramData\Tangenta\Vorlagen`. Ein Update von TANGENTA ersetzt nur die mitgelieferten Vorlagen; dazugelegte bleiben erhalten.

#### Linux und macOS {#template-folders-linux-mac}

| System | Globaler Ordner (Vorgabe) | Vorgabe der IT |
|---|---|---|
| Linux (.deb, .rpm) | `/usr/share/tangenta/vorlagen` (Paket **tangenta-templates**) | Datei `/etc/tangenta/tangenta.ini` |
| Linux (Flatpak) | `/app/share/tangenta/vorlagen` (im Paket enthalten) | dieselbe Datei `/etc/tangenta/tangenta.ini` des Rechners |
| macOS | `/Library/Application Support/Tangenta/Vorlagen` (Teil «Vorlagen» im Installationspaket) | Profil bzw. Datei `ch.tangenta.Tangenta.plist` |

Unter Linux legen die Pakete nur den leeren Ordner `/etc/tangenta` an; **ohne** `tangenta.ini` kann jeder Benutzer den globalen Ordner in den Optionen selbst wählen. Will die IT ihn vorgeben, legt sie (als root) diese Datei an:

```ini
# /etc/tangenta/tangenta.ini
[Templates]
GlobalTemplateFolder=/srv/firma/tangenta-vorlagen
# 1 (Vorgabe): dieser Ordner gilt immer, das Feld in den Optionen ist gesperrt
# 0: nur Vorschlag, die Wahl des Benutzers geht vor
GlobalTemplateFolderHasPriority=1
```

- Fehlt `GlobalTemplateFolderHasPriority`, gilt `1`: Wer die Datei anlegt, gibt den Ordner vor. `0` oder `false` macht ihn zum blossen Vorschlag.
- Ist `GlobalTemplateFolder` leer oder fehlt die Datei, gilt die Wahl des Benutzers bzw. die Vorgabe aus der Tabelle.
- Das Flatpak liest die Datei des Rechners schreibgeschützt (in der Sandbox unter `/run/host/etc/tangenta/tangenta.ini`). Der vorgegebene Ordner muss für das Flatpak sichtbar sein, also im Benutzerordner, unter `/media` oder `/run/media` liegen; sonst geben Sie ihn mit `flatpak override --filesystem=<Ordner>:ro ch.tangenta.Tangenta` frei.
- TANGENTA liest die Datei beim Öffnen der Optionen und des Vorlagen-Dialogs; ein Neustart ist nicht nötig.

Unter macOS gelten dieselben Schlüssel `GlobalTemplateFolder` (Text) und `GlobalTemplateFolderHasPriority` (Zahl oder Ja/Nein, Vorgabe 1) auf oberster Ebene der Einstellungen für `ch.tangenta.Tangenta`. TANGENTA liest zuerst ein verteiltes Konfigurationsprofil (`/Library/Managed Preferences/ch.tangenta.Tangenta.plist`, MDM), sonst `/Library/Preferences/ch.tangenta.Tangenta.plist`, zum Beispiel angelegt mit:

```sh
sudo defaults write /Library/Preferences/ch.tangenta.Tangenta GlobalTemplateFolder "/Volumes/Firma/TANGENTA-Vorlagen"
sudo defaults write /Library/Preferences/ch.tangenta.Tangenta GlobalTemplateFolderHasPriority -int 1
```

Unter Linux und macOS merkt sich TANGENTA die Wahl des Benutzers nur in den eigenen Einstellungen (keine Registry).

#### Mit Vorlagen arbeiten

- **Speichern** fragt beim ersten Mal nach einem Namen (Vorschlag: der Name der Vorlage) und schreibt ein gewöhnliches Dokument. Die Vorlage selbst bleibt unverändert.
- **Datumsfelder:** Schreiben Sie in der Vorlage Felder in eckigen Klammern, setzt TANGENTA beim Öffnen das heutige Datum ein: **[YYYY]** Jahr (2027), **[YY]** (27), **[YYYY+1]** nächstes bzw. **[YYYY-1]** letztes Jahr (z. B. für Neujahrskarten im Dezember), **[MM]** Monat (03), **[M]** (3), **[MMM]** Monat ausgeschrieben (März), **[DD]** Tag (06), **[D]** (6), **[DDDD]** Wochentag (Samstag), **[HH]** Stunde (09), **[H]** (9), **[mm]** Minute, **[ss]** Sekunde. Gross- und Kleinschreibung zählt (**[MM]** Monat, **[mm]** Minute). Monats- und Wochentagsnamen stehen in der Sprache der Seite. Beispiel: «Bern, [D]. [MMM] [YYYY]». In der Vorlage selbst bleiben die Felder stehen.
- Eine Vorlage ändern Sie, indem Sie ein Dokument daraus machen, es anpassen und mit **Als Vorlage speichern …** unter demselben Namen ablegen.

Unter **Extras > Optionen … > Arbeitsbereich > Allgemein** startet **Beim Starten von TANGENTA: Neues Dokument aus Vorlage** gleich mit der Wahl einer Vorlage.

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

1. Schreiben Sie Platzhalter in Ihre Texte, z. B. «Liebe {Vorname} {Name}». Die Feldnamen stehen in geschweiften Klammern { } (Tastatur Schweiz: Alt Gr + à bzw. Alt Gr + $, Deutschland: Alt Gr + 7 bzw. Alt Gr + 0). Platzhalter in Anführungszeichen « » aus älteren Dokumenten gelten weiter.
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
| **Anordnung** | **Für den Druck vorbereiten (Endformat + Anschnitt)**, **Heft – Rückendrahtheftung (2 Seiten je Bogenseite)**, **Falzbogen 8 Seiten – Kreuzbruch (4 Seiten je Bogenseite)**, **Mehrfachnutzen (Seiten der Reihe nach)**, **Nutzen wiederholen (z.B. Visitenkarten)**, **Einzelseiten (mit Anschnitt und Marken)** |
| **Papier** | A4, A3, SRA3, A5, SRA4, A2, Letter, Tabloid oder **Benutzerdefiniert** mit eigener Breite und Höhe |
| **Seiten** | welche Seiten des Dokuments (von … **bis** …) |
| **Beidseitig wenden** | **an der kurzen Kante** oder **an der langen Kante**, so wie der Drucker das Blatt beim beidseitigen Druck wendet (nur Heft und Falzbogen). Beim Heft auf A4 quer: kurze Kante. |
| **Falzbogen** | **ineinander (Rückenheftung)** oder **hintereinander (Klebebindung)** (nur Falzbogen 8 Seiten) |
| **Spalten / Zeilen** | Zahl der Nutzen je Bogen, **auto** passt so viele ein wie möglich (Mehrfachnutzen, Nutzen wiederholen) |
| **Abstand** | zwischen den Nutzen; beim Falzbogen der Kopfbeschnitt |
| **Anschnitt** | Rand, der über das Endformat hinausgedruckt wird |
| **Fehlenden Anschnitt ergänzen (Seitenrand spiegeln)** | Wo nichts über den Seitenrand hinausreicht, wird der äusserste Rand der Seite in den Anschnitt gespiegelt. So entsteht nach dem Schneiden kein weisser Rand, auch wenn Bilder und Flächen genau an der Seitenkante enden. Was wirklich über den Rand reicht, hat Vorrang. |
| **Bundzuwachs** | Die Seiten der inneren Bogen rücken zum Bund, damit sie nach dem Falzen nicht nach aussen wandern (nur Heft und Falzbogen). |
| **Marken** | **Schnittmarken**, **Falzmarken**, **Dateiinformation** |

Unter der Vorschau beschreibt TANGENTA das Ergebnis und, beim Heft und Falzbogen, wie Sie die Bogen nach dem Druck zusammenlegen, falzen und heften.

**Drucken …** druckt die ausgeschossenen Bogen, **Als PDF speichern …** schreibt sie in eine PDF-Datei.

### Für den Druck vorbereiten {#print-ready}

Druckereien verlangen die Daten meist als PDF im **Endformat plus Anschnitt**: Für einen Kalender in A3 mit 2 mm Anschnitt ist jede PDF-Seite 301 x 424 mm gross (297 + 2 x 2 mm, 420 + 2 x 2 mm). Nach dem Druck wird auf das Endformat geschnitten.

1. **Datei > Ausschiessen …** öffnen und bei **Anordnung** **Für den Druck vorbereiten (Endformat + Anschnitt)** wählen.
2. **Anschnitt** einstellen, zum Beispiel **2 mm** (TANGENTA schlägt 2 mm vor). Schnittmarken und Dateiinformation schaltet TANGENTA dabei aus, weil Druckereien sie meist nicht wollen.
3. **Grösse:** **Originalgrösse**, wenn das Dokument schon im Endformat angelegt ist; sonst zum Beispiel **Auf A3**, um A4-Seiten auf A3 zu vergrössern.
4. **Fehlenden Anschnitt ergänzen (Seitenrand spiegeln)** eingeschaltet lassen, wenn Fotos oder Flächen genau an der Seitenkante enden.
5. **Als PDF speichern …** – der Vorschlag heisst «… – druckfertig.pdf».

Im PDF stehen Endformat (TrimBox) und Anschnitt (BleedBox) je Seite, so dass die Druckerei richtig beschneidet. Das Papierformat spielt hier keine Rolle: Jede Seite wird ein eigenes PDF-Blatt.
