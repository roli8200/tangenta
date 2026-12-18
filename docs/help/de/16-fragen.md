# Häufige Fragen

Hier finden Sie Antworten auf häufige Fragen und Hilfe, wenn etwas nicht wie erwartet funktioniert.

## Installation und Start

### Windows meldet «Der Computer wurde durch Windows geschützt»

Die Installationspakete von TANGENTA sind noch nicht signiert. Windows SmartScreen warnt deshalb beim ersten Start des Setups.

1. Klicken Sie in der Meldung auf **Weitere Informationen**.
2. Klicken Sie auf **Trotzdem ausführen**.

Laden Sie TANGENTA nur von https://tangenta.ch oder von der GitHub-Seite des Projekts herunter. Mit der Datei `SHA256SUMS-<Version>.txt` können Sie prüfen, ob die heruntergeladene Datei unverändert ist.

### macOS lässt TANGENTA nicht öffnen

Die Mac-Fassung ist noch nicht von Apple beglaubigt. macOS verweigert deshalb den ersten Start.

1. Öffnen Sie **Systemeinstellungen > Datenschutz & Sicherheit**.
2. Scrollen Sie nach unten und klicken Sie neben dem Hinweis zu TANGENTA auf **Dennoch öffnen**.

Oder entfernen Sie im Terminal die Quarantäne-Markierung:

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

Danach startet TANGENTA normal. Die Installation beschreibt das Kapitel [Erste Schritte](01-erste-schritte.md).

### Die Oberfläche erscheint in der falschen Sprache

TANGENTA folgt der Sprache Ihres Systems; kennt es diese nicht, erscheint es auf Englisch. Wählen Sie die Sprache unter **Ansicht > Sprache** (englisch: View > Language). Sie gilt ab dem nächsten Start. Siehe [Anpassen](13-anpassen.md).

### Symbole und Leisten sind zu klein oder zu gross

Stellen Sie unter **Ansicht > Oberflächengrösse** eine andere Stufe ein (70 % bis 200 %) oder wählen Sie «An Bildschirmgrösse anpassen». Die Änderung gilt nach einem Neustart.

### Wie erfahre ich von neuen Versionen?

**Hilfe > Nach neuer Version suchen …** fragt bei GitHub (`api.github.com`) nach der neuesten Veröffentlichung. Ist die Option «Beim Start nach neuen Versionen suchen» unter **Extras > Optionen > Arbeitsbereich > Allgemein** eingeschaltet, prüft TANGENTA das bei jedem Start. Gesendet wird dabei nur die Programmversion; GitHub sieht wie bei jedem Abruf Ihre IP-Adresse. Ob TANGENTA von selbst sucht, wählen Sie im Setup; ohne diese Wahl fragt TANGENTA einmal nach dem ersten Start (siehe [Neue Versionen](01-erste-schritte.md#setup-updatecheck)). Ihre installierte Version zeigt **Hilfe > Über TANGENTA …**.

### Wie ändere ich später Schriften, Vorlagen oder KI-Modelle? (Windows)

Öffnen Sie **Einstellungen > Apps > TANGENTA > Ändern** und wählen Sie im Setup **Ändern**. Die Register **Modelle**, **Fonts** und **Vorlagen** zeigen, was installiert ist; setzen oder entfernen Sie die Haken und klicken Sie **Übernehmen**. Hat das Setup keine Kopie von sich aufbewahrt, fragt es nach dem Setup der installierten Version oder lädt es herunter. Siehe [Später ändern, reparieren oder entfernen](01-erste-schritte.md#setup-maintenance).

## KI

### Das Feld für den KI-Zugang ist grau

Das betrifft den Dialog **Bitmaps > Bild mit KI optimieren …**. Die Auswahl des Zugangs und die Schaltfläche zum Anfragen sind grau, darunter steht «Noch kein passender KI-Zugang.»

Ursache: Sie haben nur den Zugang «Claude (Abo über Claude Code)» eingerichtet. Dieser Zugang arbeitet mit dem KI-Assistenten, kann aber keine Bilder übergeben. Für die Bildbearbeitung braucht es einen Zugang mit eigenem API-Schlüssel:

- Für «KI bearbeitet das Bild» einen Zugang zu OpenAI oder Google Gemini.
- Für «KI schlägt Reglerwerte vor» einen beliebigen Zugang mit API-Schlüssel (zum Beispiel Claude, OpenAI, Gemini oder Ollama).

So richten Sie ihn ein:

1. Klicken Sie im Dialog auf **Einrichten …**. Das öffnet **Extras > Optionen > Global > KI**.
2. Klicken Sie auf **Neu …**, wählen Sie den Anbieter und tragen Sie Ihren API-Schlüssel ein.
3. Prüfen Sie den Zugang mit **Test** und schliessen Sie die Optionen mit OK.

Die Kosten rechnet der Anbieter nach Verbrauch ab. Details stehen in den Kapiteln [KI-Assistent](09-ki.md#dlg-ai-accounts) und [Bitmaps](08-bitmaps.md#dlg-ai-image).

> **Tipp:** Das lokale Freistellen im **Freistellungs-Assistenten** (**Mit KI freistellen**, «Lokal, pixelgenau (offline)») braucht keinen KI-Zugang.

### Der KI-Assistent meldet, Claude Code sei nicht installiert oder nicht angemeldet

Der Zugang «Claude (Abo über Claude Code)» nutzt das Programm Claude Code mit Ihrem Claude-Abo (Pro oder Max).

1. Installieren Sie Claude Code (claude.com/claude-code).
2. Öffnen Sie **Extras > Optionen > Global > KI**, wählen Sie den Zugang und klicken Sie auf **Anmelden**. Die Anmeldung läuft in einem eigenen Fenster und im Browser.
3. Klicken Sie danach auf **Test**.

Findet TANGENTA Claude Code nicht, tragen Sie den Pfad im Feld «Pfad zu Claude Code:» ein. Leer sucht TANGENTA selbst (PATH, npm, `~/.local/bin`).

[Video: KI in TANGENTA einrichten und nutzen – Logo, Text und Foto per Auftrag](https://www.youtube.com/watch?v=38FLp_RBsBg)

### Kann ich rückgängig machen, was die KI geändert hat?

Ja. Was der KI-Assistent in einer Antwort ändert, nimmt ein einziges `Strg+Z` zurück. Soll er nichts ändern dürfen, schalten Sie im KI-Fenster das Häkchen «darf ändern» aus. Die Vorgabe dafür steht unter **Extras > Optionen > Global > KI**: «KI darf das Dokument ändern (Vorgabe im KI-Fenster)».

## Bilder

### Lokales Freistellen meldet «ONNX Runtime wurde nicht gefunden»

Das lokale Freistellen braucht die Bibliothek ONNX Runtime (Version 1.16 oder neuer). Ab Version 0.93 liegt sie den Paketen für Windows, Linux (.deb und Flatpak) und Macs mit Apple-Chip bei. Fehlt sie trotzdem, meldet TANGENTA: «ONNX Runtime wurde nicht gefunden.» Das betrifft:

- **Macs mit Intel-Prozessor**: Das offizielle Paket von ONNX Runtime enthält dafür keine Fassung. Installieren Sie ONNX Runtime selbst, zum Beispiel über Homebrew, sodass `libonnxruntime.dylib` gefunden wird.
- **Selbst gebaute Fassungen**: Installieren Sie ONNX Runtime über die Paketverwaltung, sodass `libonnxruntime.so.1` gefunden wird.
- **Andere Stelle**: Setzen Sie die Umgebungsvariable `VEK_ONNXRUNTIME` auf den vollen Pfad der Bibliothek, bevor Sie TANGENTA starten.

Der Freistellungs-Assistent und die KI-Bildbearbeitung funktionieren auch ohne ONNX Runtime.

Beim ersten lokalen Freistellen lädt TANGENTA zudem einmalig das Freistellmodell (rund 224 MB) herunter und fragt vorher nach. Siehe [Bitmaps](08-bitmaps.md#dlg-cutout).

### EPS- oder PostScript-Dateien lassen sich nicht öffnen

Für EPS, PS und ältere AI-Dateien nutzt TANGENTA das Programm Ghostscript. In den Windows-Paketen ist es enthalten. Unter Linux und macOS installieren Sie Ghostscript selbst, zum Beispiel mit `sudo apt install ghostscript` oder über Homebrew. Meldet TANGENTA «Ghostscript liess sich nicht starten.», fehlt es oder ist nicht im Suchpfad.

### Freistellen oder Auflösung erhöhen dauert sehr lange

Diese KI-Modelle rechnen auf Ihrem Rechner. Auf einer Grafikkarte sind sie um ein Vielfaches schneller als auf dem Prozessor. Prüfen Sie unter **Extras > Optionen > Global > KI** das Feld **Grafikkarte für KI-Modelle:**; **Automatisch** nimmt die eigenständige Karte mit dem meisten Speicher (siehe [Grafikkarte für KI-Modelle](09-ki.md#ai-gpu)). Meldet die Statusleiste, dass ein Modell auf dem Prozessor weiterrechnet, reicht der Speicher der Karte für dieses Modell nicht. Bei **Auflösung mit KI erhöhen** wählen Sie ohne Grafikkarte **Schnell**: Das ist etwa zehnmal schneller als **Beste Qualität (Fotos)**.

### Ein eingefügtes Bildschirmfoto ist kleiner als erwartet

Grosse Bilder aus der Zwischenablage verkleinert TANGENTA beim Einfügen auf die Seitengrösse. Skalieren Sie das Bild danach auf die gewünschte Grösse. Siehe [Zwischenablage](02-oberflaeche.md#clipboard).

## Bedienung

### Eine Taste wie die Leertaste oder die Pfeiltasten wirkt nicht

Diese Tasten wirken nur, wenn die Zeichenfläche den Fokus hat. Steht der Cursor in einem Feld der Eigenschaftsleiste oder eines Andockfensters, gehört die Taste diesem Feld. Klicken Sie einmal auf die Zeichenfläche und versuchen Sie es erneut.

Auch beim Eingeben von Text gehören die Tasten dem Textwerkzeug. Wechseln Sie zuerst zum Auswahlwerkzeug.

### Menüs, Werkzeuge und Andockfenster fehlen

Sie arbeiten wahrscheinlich in der Perspektive «Einfach». Sie zeigt nur kurze Menüs, die Seitenleiste und die Kontextleiste. Klicken Sie oben rechts neben den Menüs auf den Knopf **Einfach** und wählen Sie **Fortgeschritten**, oder klicken Sie in einem Menü auf **Alle Befehle: zu «Fortgeschritten» wechseln**. Ihr Dokument bleibt dabei, wie es ist. Die Tastenkürzel wirken übrigens in beiden Perspektiven. Siehe [Einfach arbeiten](21-einfach.md#simple-perspectives).

### Ein Andockfenster ist verschwunden

Blenden Sie es über **Fenster > Andockfenster** wieder ein. Liegen mehrere Andockfenster als Reiter übereinander, klicken Sie auf den senkrechten Reiter am rechten Rand.

### Ein Feld in den Optionen ist grau

Ausgegraute Felder gehören zu Funktionen, die TANGENTA noch nicht hat. Ihr Tooltip lautet «Folgt in einer späteren Version von TANGENTA».

### Das Hauptfenster reagiert nicht, solange die Optionen offen sind

Das ist gewollt: Solange **Extras > Optionen** offen ist, bleiben nur die eigenen Symbolleisten bedienbar, damit Sie Befehle hineinziehen können. Schliessen Sie die Optionen mit OK oder Abbrechen.

### Wie viele Schritte kann ich rückgängig machen?

Standardmässig 150. Die Zahl stellen Sie unter **Extras > Optionen > Arbeitsbereich > Allgemein** im Feld «Normal:» ein.

## Dateien und Einstellungen

### Wo finde ich meine automatischen Sicherungen?

TANGENTA sichert geänderte Dokumente alle 20 Minuten als `AutoBackup_of_<Name>.vek`, standardmässig im temporären Ordner Ihres Benutzers. Beim Speichern legt es ausserdem die bisherige Fassung als `Backup_of_<Dateiname>` neben die Datei. Beides stellen Sie unter **Extras > Optionen > Arbeitsbereich > Speichern** ein.

### Wo speichert TANGENTA seine Einstellungen?

Die Einstellungen (Optionen, Tastenkürzel, eigene Symbolleisten, Fensterlage, Sprache, Oberflächengrösse, KI-Zugänge und API-Schlüssel) liegen je Benutzer:

| System | Ort |
|---|---|
| Windows | Registrierung unter `HKEY_CURRENT_USER\Software\Tangenta\Tangenta` |
| macOS | `~/Library/Preferences/com.tangenta.Tangenta.plist` |
| Linux | `~/.config/Tangenta/Tangenta.conf` |
| Linux, Flatpak | `~/.var/app/ch.tangenta.Tangenta/config/Tangenta/Tangenta.conf` |

Weitere Dateien liegen im Datenordner des Benutzers: der Skriptordner `Skripte`, das Benutzerwörterbuch `benutzerwoerterbuch.txt`, die eigenen Striche der künstlerischen Medien und der Verlauf des KI-Assistenten.

| System | Datenordner |
|---|---|
| Windows | `%APPDATA%\Tangenta\Tangenta` |
| macOS | `~/Library/Application Support/Tangenta/Tangenta` |
| Linux | `~/.local/share/Tangenta/Tangenta` |

Das Freistellmodell liegt im lokalen Datenordner im Unterordner `models` (unter Windows `%LOCALAPPDATA%\Tangenta\Tangenta\models`).

> **Achtung:** API-Schlüssel stehen in diesen Einstellungen. Geben Sie die Einstellungsdateien nicht weiter.

### Wie setze ich TANGENTA auf die Vorgaben zurück?

Beenden Sie TANGENTA und löschen Sie den oben genannten Eintrag in der Registrierung beziehungsweise die Einstellungsdatei. Beim nächsten Start beginnt TANGENTA mit den Vorgaben. Damit gehen auch eigene Tastenkürzel, Symbolleisten und KI-Zugänge verloren.

Nur die Tastenkürzel setzen Sie einfacher zurück: **Extras > Optionen > Arbeitsbereich > Anpassung > Befehle**, Reiter Tastaturbefehle, **Alle zurücksetzen**.

### Öffnen sich .vek-Dateien nicht per Doppelklick?

Unter Windows verknüpfen Sie die Dateitypen unter **Extras > Optionen > Global > Filter > Verknüpfen**. Ein Häkchen bei «VEK (TANGENTA)» macht TANGENTA zum Standardprogramm für `.vek`-Dateien. SVG, NEF und PNG erscheinen im Explorer unter «Öffnen mit», ohne das bisherige Standardprogramm zu ersetzen. Unter macOS und Linux ordnen das Programmpaket beziehungsweise die Desktop-Datei die Dateitypen zu.

### Zeigt der Explorer keine Vorschau von .vek-Dateien?

Das Setup richtet unter Windows Miniaturen und das Vorschaufenster (im Explorer `Alt+P`) für `.vek`-Zeichnungen und `.vte`-Vorlagen ein. Beide zeigen das Vorschaubild, das TANGENTA beim Speichern in die Datei schreibt. Dateien ohne Vorschaubild, etwa von Skripten erzeugte, zeigen im Vorschaufenster «Keine Vorschau gespeichert»; öffnen und speichern Sie sie einmal mit TANGENTA.

### Welche Befehlszeilen-Optionen gibt es?

`tangenta --help` gibt die Optionen aus, ohne ein Fenster zu öffnen:

| Aufruf | Wirkung |
|---|---|
| `tangenta Datei …` | öffnet die Dateien (auch `tangenta:`-Links) |
| `tangenta --mcp` bzw. `--mcp=PORT` | schaltet die [MCP-Schnittstelle](09-ki.md#dlg-mcp) ein |
| `tangenta --template-refresh …` | Werkzeug für Vorlagen: Vorschaubild neu rechnen, Bericht schreiben; ohne Fenster |
| `tangenta --install-fonts`, `--remove-fonts`, `--apply-fonts` | Schriften installieren bzw. entfernen (für das Setup) |

Eine unbekannte Option meldet TANGENTA und beendet sich, statt sie als Dateinamen zu nehmen.

### Kann ich CorelDRAW-Dateien öffnen?

Ja. **Datei > Öffnen …** liest CDR- und CMX-Dateien als bearbeitbare Kurven und Texte. Siehe [Dateien](12-dateien.md#cdr).

## Weitere Hilfe

- Tutorial-Videos: https://tangenta.ch/tutorials.html
- Fehler melden und Vorschläge: **Hilfe > Feedback senden …** (siehe [Feedback senden](00-index.md#dlg-feedback)), https://tangenta.ch/feedback.html oder https://github.com/roli8200/tangenta/issues
