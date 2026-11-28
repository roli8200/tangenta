# Erste Schritte

Dieses Kapitel führt Sie von der Installation bis zur ersten gespeicherten Zeichnung: TANGENTA einrichten, ein Dokument anlegen, eine Form zeichnen, speichern, wieder öffnen und Schritte rückgängig machen.

## Installation

Die Installationspakete finden Sie auf der Download-Seite (https://tangenta.ch/download.html) und auf GitHub (https://github.com/roli8200/tangenta/releases/latest). In den folgenden Beispielen steht `0.92` für die Versionsnummer; setzen Sie die Nummer Ihrer Datei ein.

### Windows 10 und 11

Es gibt zwei Pakete:

| Datei | Wofür |
|---|---|
| `TANGENTA-0.92-x64-setup.exe` | Installation mit Assistent, für den einzelnen Rechner |
| `TANGENTA-0.92-x64.msi` | Verteilung im Netzwerk, zum Beispiel über GPO, Intune oder ein Skript |

1. Laden Sie `TANGENTA-0.92-x64-setup.exe` herunter.
2. Doppelklicken Sie die Datei und folgen Sie dem Assistenten.
3. Starten Sie TANGENTA über das Startmenü.

Die Pakete sind noch nicht signiert. Zeigt Windows die Meldung «Der Computer wurde durch Windows geschützt», klicken Sie auf **Weitere Informationen** und dann auf **Trotzdem ausführen**.

Stille Installation für Administratoren:

| Aufgabe | Befehl |
|---|---|
| Setup, ohne Fragen | `TANGENTA-0.92-x64-setup.exe /quiet` |
| Setup mit Fortschrittsanzeige | `TANGENTA-0.92-x64-setup.exe /passive` |
| Zielordner und Desktopverknüpfung | `TANGENTA-0.92-x64-setup.exe /quiet InstallFolder="D:\Programme\TANGENTA" DesktopShortcut=1` |
| Setup entfernen | `TANGENTA-0.92-x64-setup.exe /uninstall /quiet` |
| MSI, ohne Fragen | `msiexec /i TANGENTA-0.92-x64.msi /qn` |
| MSI mit Zielordner | `msiexec /i TANGENTA-0.92-x64.msi /qn INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| MSI mit Protokolldatei | `msiexec /i TANGENTA-0.92-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| MSI entfernen | `msiexec /x TANGENTA-0.92-x64.msi /qn` |

### macOS 13 oder neuer

`TANGENTA-0.92-macos.dmg` läuft auf Macs mit Apple-Chip und mit Intel-Prozessor.

1. Öffnen Sie das Disk-Image mit einem Doppelklick.
2. Ziehen Sie TANGENTA in den Ordner **Programme**.
3. Starten Sie TANGENTA aus dem Ordner Programme.

Die Mac-Fassung ist noch nicht von Apple beglaubigt. Beim ersten Start verweigert macOS deshalb das Öffnen:

1. Öffnen Sie **Systemeinstellungen > Datenschutz & Sicherheit**.
2. Scrollen Sie nach unten und klicken Sie neben dem Hinweis zu TANGENTA auf **Dennoch öffnen**.

Alternativ entfernen Sie die Quarantäne-Markierung im Terminal:

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

### Debian und Ubuntu

Es gibt je ein Paket für Debian 12, Debian 13, Ubuntu 24.04 und Ubuntu 26.04. Qt 6.10 ist im Paket enthalten. Wählen Sie das Paket für Ihr System und installieren Sie es im Terminal:

```sh
sudo apt install ./tangenta_0.92-1.debian12_amd64.deb
```

Entfernen: `sudo apt remove tangenta`

### Andere Linux-Systeme (Flatpak)

Für Fedora, openSUSE, Arch, Mint und alle anderen Systeme mit Flatpak. Flatpak holt die KDE-Laufzeit (Qt 6.10) bei der Installation von Flathub.

```sh
flatpak install --user TANGENTA-0.92-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

> **Tipp:** Ob die heruntergeladenen Dateien unverändert sind, prüfen Sie mit der Prüfsummendatei `SHA256SUMS-0.92.txt`: `sha256sum --ignore-missing -c SHA256SUMS-0.92.txt`

## Der erste Start

Beim Start zeigt TANGENTA kurz ein Startbild mit der Versionsnummer. Danach öffnet sich das Hauptfenster mit einem leeren Dokument im Format A4 hoch.

Die Oberfläche folgt der Sprache Ihres Systems. Eine andere Sprache wählen Sie unter **Ansicht > Sprache**; sie gilt ab dem nächsten Start (siehe [Anpassen](13-anpassen.md)).

Was beim Start geschieht, legen Sie unter **Extras > Optionen > Arbeitsbereich > Allgemein** fest, im Feld «Beim Starten von TANGENTA:»:

| Einstellung | Wirkung |
|---|---|
| Neues Dokument | leeres Dokument (Vorgabe) |
| Neues Dokument aus Vorlage | fragt nach einer Datei und öffnet sie als neues, unbenanntes Dokument |
| Dokument öffnen | zeigt den Dialog zum Öffnen |
| Letztes bearbeitetes Dokument öffnen | öffnet die zuletzt gespeicherte oder geöffnete Datei |
| Nichts / Begrüssungsbildschirm | leeres Dokument; einen Begrüssungsbildschirm hat TANGENTA nicht |

<!-- Bild: Hauptfenster direkt nach dem ersten Start -->

Einen Überblick über Menüs, Leisten und Andockfenster gibt das Kapitel [Die Oberfläche](02-oberflaeche.md).

## Ein neues Dokument anlegen

Wählen Sie **Datei > Neu** (`Strg+N`). TANGENTA legt ein neues Dokument mit einer A4-Seite in einem eigenen Dokumentfenster an.

Möchten Sie Format und Seitenzahl schon beim Anlegen wählen, schalten Sie unter **Extras > Optionen > Arbeitsbereich > Allgemein** die Option «Dialogfeld 'Neue Dokumente' anzeigen» ein. **Datei > Neu** öffnet dann den Dialog «Neues Dokument erstellen»:

| Feld | Bedeutung |
|---|---|
| Seitenformat | A3, A4, A5, A6, Letter, Legal oder Eigene |
| Breite, Höhe | Seitengrösse in mm; die Felder rechnen (`297/2`) |
| Querformat | vertauscht Breite und Höhe |
| Seitenanzahl | Anzahl Seiten des neuen Dokuments |
| Seitenansicht | Einzelseitenansicht oder Mehrseitenansicht (alle Seiten nebeneinander) |
| Dieses Dialogfeld immer anzeigen | ausgeschaltet erscheint der Dialog beim nächsten Mal nicht mehr |

## Die Seitengrösse ändern

Die Seitengrösse ändern Sie jederzeit in der Eigenschaftsleiste:

1. Wählen Sie das Auswahlwerkzeug und klicken Sie auf eine leere Stelle, damit nichts ausgewählt ist.
2. Die Eigenschaftsleiste zeigt jetzt die Seitenfelder: «Papierformat», «Seitenbreite», «Seitenhöhe», die Schaltflächen «Hochformat» und «Querformat» sowie «Alle Seiten» oder «Aktuelle Seite».
3. Wählen Sie ein Format oder tippen Sie Breite und Höhe ein und bestätigen Sie mit `Eingabe`.

Im selben Zustand stellen Sie unter «Einheiten:» die Masseinheit für Lineale und alle Längenfelder ein. Tippen Sie in ein Längenfeld eine Einheit mit (`10 pt`, `2 in`, `3 cm`), rechnet TANGENTA den Wert um.

Weitere Wege:

- **Layout > Seitenausrichtung wechseln** dreht die aktuelle Seite zwischen Hoch- und Querformat.
- **Extras > Optionen > Dokument > Seitengrösse** enthält Grösse, Ausrichtung, Anschnitt und die Auflösung.

Mehr zu Seiten finden Sie im Kapitel [Seiten und Ebenen](11-seiten-ebenen.md#pages).

## Die erste Form zeichnen

1. Drücken Sie `F6` oder klicken Sie in der Hilfsmittelpalette links auf das Rechteck.
2. Ziehen Sie mit gedrückter Maustaste auf der Seite ein Rechteck auf.
   - Mit `Strg` wird es ein Quadrat.
   - Mit `Umschalt` wächst es von der Mitte aus.
3. Lassen Sie die Maustaste los. Das Rechteck bleibt ausgewählt.
4. Klicken Sie mit der linken Maustaste auf ein Farbfeld der Farbpalette am rechten Rand: Das Rechteck erhält diese Füllung.
5. Klicken Sie mit der rechten Maustaste auf ein Farbfeld: Das ändert die Konturfarbe.
6. Drücken Sie die `Leertaste`, um zum Auswahlwerkzeug zu wechseln. Jetzt können Sie das Rechteck verschieben oder an den Griffen skalieren. Ein zweites `Leertaste` bringt Sie zurück zum Rechteck-Werkzeug.

Mit `F7` zeichnen Sie Ellipsen, mit `Y` Polygone, mit `F5` freihändig. Alle Werkzeuge erklärt das Kapitel [Werkzeuge](03-werkzeuge.md).

<!-- Bild: Rechteck mit Auswahlgriffen, daneben die Farbpalette -->

[Video: TANGENTA Grundlagen für Einsteiger – alle wichtigen Werkzeuge in einem Kurs](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## Speichern

TANGENTA speichert Zeichnungen im eigenen Format «TANGENTA-Dokument» mit der Endung `.vek`.

1. Wählen Sie **Datei > Speichern** (`Strg+S`).
2. Beim ersten Speichern fragt TANGENTA nach Ordner und Dateiname. Die Endung `.vek` wird ergänzt, wenn Sie keine angeben.
3. Danach speichert `Strg+S` ohne Rückfrage in dieselbe Datei. Die Statusleiste meldet «Gespeichert: …».

Mit **Datei > Speichern unter …** (unter Linux und macOS `Strg+Umschalt+S`) speichern Sie unter einem neuen Namen oder an einem anderen Ort.

### Sicherungskopien

TANGENTA schützt Ihre Arbeit auf zwei Arten. Beides stellen Sie unter **Extras > Optionen > Arbeitsbereich > Speichern** ein.

- **Sicherungskopie beim Speichern erstellen** (eingeschaltet): Vor dem Überschreiben legt TANGENTA die bisherige Fassung als `Backup_of_<Dateiname>` in denselben Ordner.
- **Automatische Sicherung** (eingeschaltet, alle 20 Minuten): Geänderte Dokumente werden als `AutoBackup_of_<Name>.vek` gesichert, standardmässig im temporären Ordner des Benutzers. Unter «Standardordner:» wählen Sie stattdessen einen bestimmten Ordner.

> **Tipp:** Andere Formate wie PDF, SVG oder PNG erzeugen Sie mit **Datei > Exportieren …** (`Strg+E`). Siehe [Dateien](12-dateien.md).

## Öffnen

1. Wählen Sie **Datei > Öffnen …** (`Strg+O`).
2. Wählen Sie die Datei. Die Liste «Alle unterstützten Dateien» zeigt TANGENTA-Dokumente, Zeichnungen aus anderen Programmen (CDR, CMX), PDF und Illustrator, SVG, PostScript und DXF sowie Bilder.

Jede geöffnete Datei erscheint in einem eigenen Dokumentfenster. Ist das aktuelle Dokument noch leer und unverändert, ersetzt die geöffnete Datei es. Zwischen offenen Dokumenten wechseln Sie mit `Strg+F6` oder über das Menü **Fenster** (siehe [Mehrere Dokumente](02-oberflaeche.md#windows)).

- Öffnen Sie eine Bilddatei, legt TANGENTA ein neues Dokument an und setzt das Bild hinein.
- Fremde Formate wie CDR, PDF oder SVG werden in bearbeitbare Objekte umgewandelt. Jede Seite der Datei wird eine Seite des Dokuments. Fehlen Schriften, fragt TANGENTA, wie sie ersetzt werden sollen.
- Mit **Datei > Importieren …** (`Strg+I`) holen Sie Bilder und Vektorgrafiken in das aktuelle Dokument, statt ein neues zu öffnen.
- Bilder aus dem Dateimanager oder dem Browser können Sie direkt auf die Zeichenfläche ziehen.

Unter Windows können Sie `.vek`-Dateien mit TANGENTA verknüpfen, damit sie sich per Doppelklick öffnen: **Extras > Optionen > Global > Filter > Verknüpfen**.

Mehr zu Formaten, Import und Export steht im Kapitel [Dateien](12-dateien.md#formats).

## Rückgängig machen

- **Bearbeiten > Rückgängig** (`Strg+Z`) nimmt den letzten Schritt zurück. Der Menüeintrag nennt den Schritt, zum Beispiel «Rückgängig: Füllung».
- `Strg+Umschalt+Z` stellt den zurückgenommenen Schritt wieder her (zweiter Eintrag im Menü **Bearbeiten**).
- **Bearbeiten > Wiederholen** (`Strg+R`) wendet den letzten Befehl noch einmal auf die aktuelle Auswahl an.

Die Schaltflächen für Rückgängig und Wiederherstellen finden Sie auch in der Standardleiste. Wie viele Schritte TANGENTA aufbewahrt, legen Sie unter **Extras > Optionen > Arbeitsbereich > Allgemein** im Feld «Normal:» fest (Vorgabe: 150).

> **Tipp:** Was der KI-Assistent in einer Antwort ändert oder ein Skript in einem Lauf erledigt, nimmt ein einziges `Strg+Z` zurück.

## Dokument schliessen und beenden

- **Datei > Schliessen** (`Strg+F4`) schliesst das aktuelle Dokument, **Datei > Alle schliessen** alle Dokumente.
- **Datei > Beenden** (`Alt+F4`) beendet TANGENTA.

Hat ein Dokument ungespeicherte Änderungen, fragt TANGENTA vorher: «Das Dokument wurde geändert. Änderungen speichern?» Wählen Sie Speichern, Verwerfen oder Abbrechen.
