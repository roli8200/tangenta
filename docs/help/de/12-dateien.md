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

### Öffnen und Importieren {#import}

- **Datei > Öffnen …** (`Strg+O`) öffnet eine Datei als eigenes Dokument. Vektordateien (CDR, CMX, PDF, AI, SVG, EPS, PS, DXF) erhalten ein neues Dokument in ihrer Seitengrösse; jede Seite der Datei wird eine Seite des Dokuments. Bilder öffnen sich in einem neuen A4-Dokument.
- **Datei > Importieren …** (`Strg+I`) setzt eine oder mehrere Dateien in das aktuelle Dokument. Eine Vektordatei kommt dabei als Gruppe auf die aktuelle Seite. Hat sie mehrere Seiten (zum Beispiel ein PDF), fragt der Dialog **Seiten importieren**, welche: **Alle Seiten**, **Nur Seite:** oder **Seiten von:** … **bis** …. Eine einzelne Seite kommt auf die aktuelle Seite, mehrere als neue Seiten dahinter; Bestehendes bleibt unverändert (siehe [Seiten importieren](#dlg-import-pages)).

Enthält eine TANGENTA-Datei dieselbe Objektnummer mehrmals (etwa aus einem Skript, das Dateien erzeugt), macht TANGENTA die Nummern beim Öffnen eindeutig. Verweise wie Text am Pfad, Klone und Verbinder zeigen danach auf das Objekt derselben Seite. Eine Meldung nennt, wie viele Nummern und Verweise angepasst wurden; prüfen Sie das Dokument und speichern Sie es. Text am Pfad folgt nur einem Pfad auf derselben Seite oder der Masterseite.

Vektordateien werden als bearbeitbare Kurven und Texte eingelesen. Fehlen Schriften, die in der Datei verwendet werden, fragt TANGENTA, ob sie ersetzt oder als Kurven übernommen werden sollen (siehe [Schriftersetzung beim Öffnen](06-text.md#dlg-font-match)).

| Format | Hinweise |
|---|---|
| PDF, AI | PDF und PDF-kompatible AI-Dateien liest TANGENTA direkt; ältere AI-Dateien über Ghostscript. |
| EPS, PS | werden über Ghostscript in PDF umgewandelt und dann gelesen |
| SVG | auch Dateien aus Inkscape |
| DXF | Zeichnungen aus CAD-Programmen |
| Bilder | siehe [Bitmaps](08-bitmaps.md) |

### Seiten importieren {#dlg-import-pages}

Importieren Sie mit **Datei > Importieren …** eine Datei mit mehreren Seiten (PDF, AI, CDR …), fragt der Dialog **Seiten importieren**: «‹Datei› hat n Seiten. Welche sollen importiert werden?»

| Wahl | Wirkung |
|---|---|
| **Alle Seiten** | jede Seite der Datei wird eine neue Seite hinter der aktuellen |
| **Nur Seite:** | eine Seite; sie kommt als Gruppe auf die aktuelle Seite |
| **Seiten von:** … **bis** … | ein Bereich; mehrere Seiten kommen als neue Seiten dahinter |

Soll die Datei ein eigenes Dokument werden, öffnen Sie sie mit **Datei > Öffnen …** statt zu importieren.

### CDR- und CMX-Dateien {#cdr}

TANGENTA öffnet CDR- und CMX-Dateien direkt, ohne Zusatzprogramm. Übernommen werden Kurven, Füllungen (auch Farbverläufe und Maschenfüllungen), Konturen, Transparenz, Rahmeninhalte (in TANGENTA als SuperClip), Texte, Ebenen und alle Seiten.

Beim Export wählen Sie im Dateityp zwischen **CDR – Vektorzeichnung (Version 16, X6)** und **CDR – Vektorzeichnung (Version 13, X3)**. Geschrieben werden Kurven, Füllungen, Konturen, Ebenen und Seiten.

## Seite platzieren {#dlg-place-page}

Mit **Datei > Seite platzieren …** (auch unter **Bearbeiten**) setzen Sie eine Seite dieses oder eines anderen TANGENTA-Dokuments als **verknüpftes Objekt** auf die aktuelle Seite, ähnlich wie eine platzierte Datei in einem Satzprogramm. Das Objekt zeigt die Seite mit allen Objekten als Vektoren und folgt ihr von selbst: Ändern Sie die Quellseite, ändert sich das Objekt mit.

1. Wählen Sie **Dieses Dokument** oder **Andere Datei:** und mit **Durchsuchen …** ein Dokument (.vek).
2. Wählen Sie die Seite in der Liste mit den Vorschaubildern. Seiten, die sich selbst zeigen würden (zum Beispiel die aktuelle Seite), sind gesperrt.
3. **Platzieren** setzt die Seite in Originalgrösse in die Mitte der aktuellen Seite.

Das Objekt lässt sich wie jedes andere verschieben, skalieren, drehen und neigen; der Inhalt wird dabei mitverzerrt. Im [Objekt-Manager](11-seiten-ebenen.md#docker-objects) heisst es zum Beispiel «Seite 3 aus flyer.vek».

**Eigenschaftsleiste** (Objekt ausgewählt):

| Element | Wirkung |
|---|---|
| Quelle | Dateiname bzw. «Dieses Dokument»; rot, wenn die Quelle fehlt (der Tooltip nennt den vollen Pfad) |
| Seitenliste | zeigt eine andere Seite derselben Quelle (ein Schritt Rückgängig) |
| Auf die Seite beschneiden | ein: der Rahmen ist die Quellseite; aus: der Rahmen ist das Begrenzungsrechteck des Inhalts |
| Masterseite einbeziehen | zeigt auch die Objekte der Masterseite der Quelle (Vorgabe: ein) |
| **Quelle bearbeiten** | dieses Dokument: springt zur Quellseite; andere Datei: öffnet sie in TANGENTA. Ein Doppelklick auf das Objekt wirkt gleich |
| **Aktualisieren** | lädt die Quelldatei neu |
| **Verknüpfung lösen** | ersetzt das Objekt durch eine Gruppe aus bearbeitbaren Kopien der Quellobjekte, an derselben Stelle und in derselben Grösse; ragt der Inhalt über den Rahmen, beschneidet ein SuperClip wie vorher. Ein Schritt Rückgängig |

Füllung und Kontur des Objekts wirken als Hintergrund und Rahmenlinie der platzierten Seite; neu hat es keine.

**Andere Dateien:** Gespeichert wird der Pfad relativ zum Dokument (zusätzlich der absolute als Ersatz); verschieben Sie beide Dateien gemeinsam, bleibt die Verknüpfung erhalten. TANGENTA beobachtet die Datei: Speichern Sie sie (auch aus TANGENTA heraus), lädt TANGENTA die platzierte Seite neu; liegt das Dokument gerade nicht vorne, spätestens wenn Sie wieder zu ihm wechseln. Das Dokument merkt sich den zuletzt gesehenen Stand der Quelle. **Fehlt die Datei**, zeigt das Objekt diesen Stand mit einem orangen Warnzeichen «Datei fehlt»; die Statusleiste meldet es beim Öffnen, die Vorabkontrolle unter **Als PDF freigeben** ebenfalls. Fehlt die Seite in der Quelle, erscheint ein rotes Kreuz.

**Selbstbezug:** Eine Seite kann sich weder direkt noch über andere Seiten oder Dateien selbst zeigen (A zeigt B, B zeigt A). TANGENTA lehnt das beim Platzieren ab; steht so ein Kreis schon in einer Datei, bleibt das Objekt leer und trägt das Warnzeichen «Seite zeigt sich selbst».

**Sprachen:** Hat die Quellseite Sprachfassungen (siehe [Mehrsprachige Dokumente](11-seiten-ebenen.md#languages)), zeigt das Objekt die Fassung in der Sprache, die das Dokument gerade zeigt bzw. ausgibt; fehlt sie, das Original. Seitenzahlen und Textvariablen auf der Quellseite zeigen die Werte ihres eigenen Dokuments.

**Ausgabe:** PDF, SVG, Drucken und die übrigen Exporte geben die platzierte Seite als Vektoren aus, Text bleibt Text (wie beim übrigen Dokument). **Für Ausgabe sammeln** kopiert verknüpfte Dokumente mit.

## Speichern

- **Datei > Speichern** (`Strg+S`) speichert im TANGENTA-Format `.vek`.
- **Datei > Speichern unter …** (`Strg+Umschalt+S`) speichert unter einem neuen Namen.

TANGENTA-Dateien (`.vek`) sind ZIP-Archive; eingefügte Bilder werden darin unverändert abgelegt. Unter **Extras > Optionen > Arbeitsbereich > Speichern** schalten Sie **Sicherungskopie beim Speichern erstellen** ein.

Unter Windows lässt sich unter **Extras > Optionen > Global > Filter > Verknüpfen** festlegen, dass sich `.vek`-Dateien per Doppelklick in TANGENTA öffnen.

## Vorlagen {#templates}

> **Ablauf:** Schritt für Schritt unter [Vorlage erstellen und weitergeben](18-ablaeufe.md#workflow-template).

Eine Vorlage (Endung **.vte**) ist ein Dokument, aus dem Sie immer wieder neue Dokumente machen: Briefpapier, ein Kalender, ein Flyer mit festem Aufbau. Sie verhält sich wie eine Word-Vorlage:

- **Datei > Als Vorlage speichern …** legt eine Kopie des Dokuments als Vorlage in Ihren **eigenen Vorlagenordner** ab (Vorgabe «TANGENTA-Vorlagen» unter Dokumente), mit einem Vorschaubild der ersten Seite. Ein Unterordner wird im Vorlagen-Dialog zur Kategorie. Das offene Dokument behält seinen Namen.
- **Datei > Neu aus Vorlage …** (auch auf der Startseite) öffnet den [Vorlagen-Dialog](#dlg-templates). Er macht aus der gewählten Vorlage ein **neues, unbenanntes Dokument**; die Vorlage selbst bleibt unverändert. Auch ein Doppelklick auf eine .vte-Datei im Explorer gibt ein neues Dokument.

### Der Vorlagen-Dialog {#dlg-templates}

Der Dialog **Neu aus Vorlage** (Überschrift «Vorlage wählen»):

| Teil | Wirkung |
|---|---|
| Kategorien links | **Alle Vorlagen**, die Kategorien (Unterordner der Vorlagenordner, z. B. Flyer, Einladungen, Visitenkarten) und **Eigene Vorlagen** |
| **Suchen …** oben rechts | filtert die Vorlagen nach dem Suchtext |
| Kacheln | die Vorlagen mit Vorschaubild; eigene Vorlagen sind mit «eigene Vorlage» gekennzeichnet. Ein Doppelklick öffnet die Vorlage als neues Dokument |
| Zeile unten | aus welchen Ordnern die Vorlagen kommen (für alle Benutzer und eigene, als Links) und wo man die Ordner einstellt (**Extras > Optionen … > Global > Vorlagen**) |
| **Durchsuchen …** | wählt eine Vorlage (.vte) oder Zeichnung (.vek) aus einem anderen Ordner |
| **Neues Dokument** | öffnet die markierte Vorlage als neues Dokument |

Gibt es noch keine Vorlagen, steht ein Hinweis da, wie Sie mit **Datei > Als Vorlage speichern …** eigene anlegen.

### Vorlagen in mehreren Sprachen

Die mitgelieferten Vorlagen gibt es auf Deutsch, Englisch, Französisch und Italienisch; welche Sprachen installiert sind, wählen Sie bei der Installation (siehe [Installation](01-erste-schritte.md)). Im Vorlagenordner liegt dafür je Sprache ein Unterordner mit dem Sprachkürzel (`de`, `en`, `fr`, `it`, ebenso `es`, `pt`, `zh`), darin die Kategorien. Der Vorlagen-Dialog zeigt nur die Vorlagen in der Sprache der Oberfläche; gibt es sie nicht, die englischen, sonst die deutschen. Unterordner mit anderem Namen sind gewöhnliche Kategorien, Ihre eigenen Vorlagen erscheinen also immer.

Ein Dokument aus einer Vorlage merkt sich deren Sprache: Datumsfelder schreiben Monate und Wochentage in dieser Sprache, die Silbentrennung folgt ihr (in Dokumenten ohne eigene [Sprachfassungen](11-seiten-ebenen.md#languages)), und der Zahlteil der [QR-Rechnung](07-effekte.md#dlg-qrbill) mit Empfangsschein steht in ihr.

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

> **Ablauf:** Schritt für Schritt unter [Export fürs Web und für soziale Medien](18-ablaeufe.md#workflow-web).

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
| **TTF – TrueType-Schrift (Auswahl als Zeichen)** | siehe [Als Schriftzeichen exportieren](#dlg-export-glyph) |

### Als Schriftzeichen exportieren {#dlg-export-glyph}

Mit dem Dateityp **TTF – TrueType-Schrift (Auswahl als Zeichen)** werden die ausgewählten Objekte ein Zeichen einer Schrift, etwa ein Logo oder ein Symbol, das Sie danach in jedem Programm tippen können. Markieren Sie zuerst die Objekte, die das Zeichen bilden. Im Dialog **Als Schriftzeichen exportieren** geben Sie an:

| Feld | Wirkung |
|---|---|
| **Schriftname:** | Name der Schrift; eine bestehende TANGENTA-Schrift (dieselbe Datei) wird um das Zeichen ergänzt |
| **Zeichen:** | die Taste bzw. das Zeichen, unter dem das Objekt liegt |
| **Höhe des Objekts:** | in Schrifteinheiten; ein Geviert hat 1000 Einheiten, Versalien sind etwa 700 hoch |
| **Unterkante (Grundlinie = 0):** | wie weit das Objekt über (positiv) oder unter (negativ) der Grundlinie beginnt |
| **Abstand links und rechts:** | Leerraum neben dem Zeichen |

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

> **Ablauf:** Schritt für Schritt unter [Druckfertiges PDF für die Druckerei](18-ablaeufe.md#workflow-print-pdf).

Ein PDF erzeugen Sie auf zwei Wegen:

- **Datei > Als PDF freigeben …**: Im Speicherdialog wählen Sie unter **PDF-Voreinst.** eine Voreinstellung; **Einstellungen …** öffnet alle Einstellungen.
- **Datei > Exportieren …** mit dem Dateityp PDF öffnet direkt den Dialog **PDF-Einstellungen**. Ist etwas ausgewählt, steht der Exportbereich auf **Auswahl**.

Eingebaute Voreinstellungen sind **Druckvorstufe**, **Web**, **Dokumentverteilung**, **Bearbeitung**, **PDF/X-1a**, **PDF/X-3**, **Archivieren (CMYK)** und **Archivieren (RGB)**. Mit **+** speichern Sie die aktuellen Einstellungen als eigene Voreinstellung, mit **−** löschen Sie eine eigene. TANGENTA merkt sich die zuletzt verwendete Voreinstellung.

![PDF-Einstellungen, Register Allgemein](img/dlg-pdf.png)

| Register | Wichtigste Einstellungen |
|---|---|
| **Allgemein** | **Exportbereich** (**Aktuelles Dokument**, **Auswahl**, **Aktuelle Seite**, **Seiten:** z.B. `1-3, 5`), **Seitengrösse** (**Wie in TANGENTA definiert** oder **Durch die ausgewählten Objekte festgelegt**), **PDF-Voreinst.**, **Kompatibilität** (Acrobat 4.0 bis 9.0, PDF/X-1a, PDF/X-3, PDF/A-1b, PDF/A-2b) |
| **Farbe** | **Farben ausgeben als** **Programmeigen** (wie im Dokument, RGB), **RGB**, **CMYK** oder **Graustufen**; **Farbprofil einbetten: sRGB IEC61966-2.1**; **Dokument-Überdruckung beibehalten** |
| **Dokument** | **Autor**, **Stichwörter**, **Betreff**, **Für schnelle Webanzeige optimieren**, **Verknüpfungen berücksichtigen** ([Links](04-objekte.md#links) anklickbar; bei PDF/X aus), **Lesezeichen erstellen** (eines je Seite mit ihrem Namen), **Skizzen erstellen**, **Beim Start anzeigen**, **Kodierung** ASCII 85 oder Binär, **Barrierefreiheit**: **Bilder ohne Alternativtext melden** (Vorabkontrolle) |
| **Objekte** | **Bitmap-Komprimierung** (Keine, ZIP, JPEG mit JPEG-Qualität), **Bitmap herunterskalieren** für Farbe, Graustufen und Monochrom, **Text und Strichgrafiken komprimieren**, **Allen Text als Kurven exportieren**, **Schriften im Dokument einbetten**, **Base 14-Schriften einbetten**, **Schriftart-Teilmengen**, **Komplexe Füllungen als Bitmaps wiedergeben** (für ältere Belichter) |
| **Druckvorstufe** | **Randanschnittgrenze** in mm, **Druckermarkierungen**: **Schneidemarken**, **Registriermarken**, **Dateiinformationen**, **Densitometerskalen**. Mit Anschnitt oder Marken wird die PDF-Seite grösser; Endformat (TrimBox) und Anschnitt (BleedBox) stehen im PDF. |
| **Sicherheit** | **Kennwort zum Öffnen des Dokuments**, **Berechtigungskennwort**, **Zulässiges Drucken**, **Zulässige Änderungen**, **Kopieren von Text, Bildern und anderem Inhalt zulassen** |
| **Keine Probleme** / **Problem(e)** | Vorabkontrolle: listet mögliche Probleme mit Erklärung. **Nicht mehr überprüfen** schaltet sie ab. Meldet sie Fehler, fragt TANGENTA vor dem Schreiben nach. Bei Bitmaps mit weniger als 150 dpi (CMYK und PDF/X) nennt sie die niedrigste Auflösung und als Abhilfe [Auflösung mit KI erhöhen](08-bitmaps.md#dlg-ai-upscale). |

Einige Einstellungen brauchen Ghostscript: CMYK- und Graustufen-Ausgabe, PDF/X, PDF/A-2b, Kennwortschutz, Autor und Stichwörter, Lesezeichen, Skizzen und schnelle Webanzeige. Fehlt Ghostscript, schreibt TANGENTA das PDF trotzdem und meldet, was fehlt. Die Vorabkontrolle warnt bereits vorher.

## Drucken {#dlg-print}

> **Ablauf:** Schritt für Schritt unter [Auf dem eigenen Drucker drucken](18-ablaeufe.md#workflow-print).

- **Datei > Drucken …** (`Strg+P`) öffnet den Druckdialog des Systems. Sie drucken alle Seiten, die aktuelle Seite oder einen Seitenbereich.
- **Datei > Druckvorschau …** zeigt die Seiten vor dem Druck, siehe unten.

Unter **Extras > Optionen > Global > Drucken** legen Sie fest, ob standardmässig nur die aktuelle Seite gedruckt wird. Unter **Treiberkompatibilität** bestimmt **Drucker kann Dokumentseitengrössen anpassen**, wie die Seite aufs Papier kommt: Ohne diese Option wird der Bogen mittig auf das Papier gesetzt und wenn nötig verkleinert. Text wird immer als Kurven gedruckt.

Etiketten und Layouts wie «Buch» aus den Dokumentoptionen werden beim Drucken auf die Bogen verteilt.

### Druckvorschau {#dlg-print-preview}

**Datei > Druckvorschau …** zeigt die Seiten so, wie sie gedruckt werden (alle Seiten, oder nur die aktuelle, wenn unter **Extras > Optionen … > Global > Drucken** **Standardmässig nur aktuelle Seite drucken** eingeschaltet ist). Die Leiste oben ist die Druckvorschau des Systems: Seite einpassen bzw. Breite einpassen, Zoom, Hoch- und Querformat, Blättern durch die Seiten, Seiteneinrichtung und Drucken. Etiketten und Layouts wie «Buch» erscheinen auf ihren Bogen wie beim Drucken.

3D-Objekte werden für Druck und Export in der Auflösung der Ausgabe gerechnet und mit ihrem Umriss als Vektorpfad scharf beschnitten; siehe [3D in Druck und Export](07-effekte.md#print-3d).

## Etiketten {#labels}

> **Ablauf:** Schritt für Schritt unter [Visitenkarten und Etiketten auf einem Bogen](18-ablaeufe.md#workflow-step-repeat).

Für Etikettenbogen (Adressetiketten, Namensschilder, Aufkleber) stellen Sie unter **Extras > Optionen … > Dokument > Etikett** auf **Etiketten** um und wählen in der Liste **Etikettenarten** den Bogen nach Hersteller und Bezeichnung. Rechts zeigt eine Vorschau den Bogen mit allen Etiketten.

- Mit **OK** wird jede Seite des Dokuments so gross wie ein Etikett. Gestalten Sie je Etikett eine Seite. Der [Seriendruck](#dlg-print-merge) verteilt seine Datensätze nicht auf Etiketten; er gibt jede Seite auf einem eigenen Blatt aus.
- Beim Drucken kommt jede Seite auf das nächste Etikett des Bogens; ist der Bogen voll, beginnt ein neuer.
- **Etikett anpassen …** gibt die Masse selbst ein, siehe unten. Der Bogen heisst dann «Benutzerdefiniert».
- **Normales Papier** schaltet zurück: Jede Seite wird wieder als ganzes Blatt gedruckt.

### Etikett anpassen {#dlg-label-custom}

Fehlt Ihr Bogen in der Liste oder druckt der Drucker versetzt, geben Sie unter **Extras > Optionen … > Dokument > Etikett** mit **Etikett anpassen …** die Masse selbst ein (vorbelegt mit dem gewählten Bogen):

| Feld | Wirkung |
|---|---|
| **Etikettbreite (mm):**, **Etiketthöhe (mm):** | Grösse eines Etiketts; so gross wird jede Seite |
| **Spalten:**, **Zeilen:** | wie viele Etiketten nebeneinander und untereinander auf einem Bogen |
| **Rand links (mm):**, **Rand oben (mm):** | Abstand des ersten Etiketts von der linken bzw. oberen Blattkante; damit gleichen Sie einen versetzt druckenden Drucker aus |
| **Spaltenabstand (mm):**, **Zeilenabstand (mm):** | Lücke zwischen den Etiketten |

Die Vorschau auf der Optionen-Seite zeigt den Bogen mit allen Etiketten.

Soll dasselbe Motiv mehrfach auf normales Papier oder Karton, ohne für jedes Stück eine Seite anzulegen, nehmen Sie beim [Ausschiessen](#dlg-imposition) die Anordnung **Nutzen wiederholen (z.B. Visitenkarten)**.

## Seriendruck {#dlg-print-merge}

> **Ablauf:** Schritt für Schritt unter [Seriendruck](18-ablaeufe.md#workflow-print-merge).

Mit dem Seriendruck drucken Sie ein Dokument mehrmals mit wechselnden Angaben, etwa Namensschilder, Einladungen oder Gutscheine.

1. Schreiben Sie Platzhalter in Ihre Texte, z. B. «Liebe {Vorname} {Name}». Die Feldnamen stehen in geschweiften Klammern { } (Tastatur Schweiz: Alt Gr + à bzw. Alt Gr + $, Deutschland: Alt Gr + 7 bzw. Alt Gr + 0). Platzhalter in Anführungszeichen « » aus älteren Dokumenten gelten weiter.
2. Erstellen Sie eine Datentabelle als CSV-Datei, z. B. in einer Tabellenkalkulation. Die erste Zeile enthält die Feldnamen (Vorname, Name …), jede weitere Zeile einen Datensatz. Trennzeichen (Semikolon, Komma, Tabulator) erkennt TANGENTA selbst.
3. Wählen Sie **Datei > Seriendruck …** und **Datentabelle öffnen …**.
4. Mit **Vorschau Datensatz:** oder einem Klick in die Tabelle sehen Sie auf der Zeichenfläche, wie ein Datensatz aussieht. **Platzhalter zeigen** zeigt wieder die Felder.
5. Unter **Datensätze:** schränken Sie bei Bedarf ein, z. B. «1-3, 7». Leer bedeutet alle.
6. **Als PDF speichern …** schreibt alle Datensätze in ein PDF (jeder Datensatz mit allen Seiten), **Drucken …** schickt sie an den Drucker.

Der Dialog zeigt, welche Platzhalter im Dokument stehen und für welche es keine Spalte in der Tabelle gibt. Platzhalter ohne Spalte bleiben unverändert stehen.

## Für Ausgabe sammeln {#collect-output}

> **Ablauf:** Schritt für Schritt unter [Dateien für die Weitergabe sammeln](18-ablaeufe.md#workflow-collect).

**Datei > Für Ausgabe sammeln …** legt alles, was eine Druckerei oder ein anderer Rechner braucht, in einen neuen Ordner «‹Name› – Ausgabe» im gewählten Zielordner:

- eine Kopie des Dokuments (.vek) und ein PDF aller Seiten,
- im Ordner «Schriften» die Schriftdateien aller im Dokument benutzten Schriften,
- im Ordner «Bilder» die Bilder in ihrer ursprünglichen Form,
- im Ordner «Verknüpfte Dokumente» die Dokumente, aus denen [platzierte Seiten](#dlg-place-page) stammen; die Kopie des Dokuments zeigt auf diese Dateien,
- den Bericht «Ausgabe-Info.txt» mit Seitengrössen, Schriften, Bildern und deren wirksamer Auflösung.

Schriften ohne auffindbare Datei und Bilder unter 200 dpi meldet TANGENTA am Schluss und im Bericht. Für zu kleine Bilder nennt die Meldung **Bitmaps > Auflösung mit KI erhöhen …** als Abhilfe (siehe [Auflösung mit KI erhöhen](08-bitmaps.md#dlg-ai-upscale)).

> **Achtung:** Prüfen Sie die Lizenz einer Schrift, bevor Sie Schriftdateien weitergeben.

## Ausschiessen {#dlg-imposition}

> **Abläufe:** Schritt für Schritt unter [Welche Anordnung wofür](18-ablaeufe.md#workflow-imposition), [Heft mit Rückendrahtheftung](18-ablaeufe.md#workflow-booklet), [Falzbogen](18-ablaeufe.md#workflow-signature) und [Visitenkarten und Etiketten auf einem Bogen](18-ablaeufe.md#workflow-step-repeat).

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

**Drucken …** druckt die ausgeschossenen Bogen, **Als PDF speichern …** schreibt sie in eine PDF-Datei. Im Speichern-Fenster wählen Sie wie bei **Als PDF freigeben** eine **PDF-Voreinst.:**; **Einstellungen …** öffnet die PDF-Einstellungen, etwa für CMYK, PDF/X oder **Allen Text als Kurven exportieren** (Register **Objekte**). Exportbereich, Anschnitt und Marken legt das Ausschiessen fest, darum fehlen dort **Exportbereich**, **Seitengrösse** und das Register **Druckvorstufe**.

### Für den Druck vorbereiten {#print-ready}

> **Ablauf:** Schritt für Schritt unter [Druckfertiges PDF für die Druckerei](18-ablaeufe.md#workflow-print-pdf).

Druckereien verlangen die Daten meist als PDF im **Endformat plus Anschnitt**: Für einen Kalender in A3 mit 2 mm Anschnitt ist jede PDF-Seite 301 x 424 mm gross (297 + 2 x 2 mm, 420 + 2 x 2 mm). Nach dem Druck wird auf das Endformat geschnitten.

1. **Datei > Ausschiessen …** öffnen und bei **Anordnung** **Für den Druck vorbereiten (Endformat + Anschnitt)** wählen.
2. **Anschnitt** einstellen, zum Beispiel **2 mm** (TANGENTA schlägt 2 mm vor). Schnittmarken und Dateiinformation schaltet TANGENTA dabei aus, weil Druckereien sie meist nicht wollen.
3. **Grösse:** **Originalgrösse**, wenn das Dokument schon im Endformat angelegt ist; sonst zum Beispiel **Auf A3**, um A4-Seiten auf A3 zu vergrössern.
4. **Fehlenden Anschnitt ergänzen (Seitenrand spiegeln)** eingeschaltet lassen, wenn Fotos oder Flächen genau an der Seitenkante enden.
5. **Als PDF speichern …** – der Vorschlag heisst «… – druckfertig.pdf».

Im PDF stehen Endformat (TrimBox) und Anschnitt (BleedBox) je Seite, so dass die Druckerei richtig beschneidet. Das Papierformat spielt hier keine Rolle: Jede Seite wird ein eigenes PDF-Blatt.

> **Tipp:** In der Perspektive «Einfach» erledigt **Datei > Herunterladen … > PDF für die Druckerei** dasselbe in einem Schritt: Anschnitt aus der Kontextleiste (sonst 3 mm), fehlender Anschnitt gespiegelt, Voreinstellung Druckvorstufe. Siehe [Herunterladen](21-einfach.md#simple-download).
