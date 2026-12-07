# Erste Schritte

Dieses Kapitel führt Sie von der Installation bis zur ersten gespeicherten Zeichnung: TANGENTA einrichten, ein Dokument anlegen, eine Form zeichnen, speichern, wieder öffnen und Schritte rückgängig machen.

## Installation

Die Installationspakete finden Sie auf der Download-Seite (https://tangenta.ch/download.html) und auf GitHub (https://github.com/roli8200/tangenta/releases/latest). In den folgenden Beispielen steht `0.94` für die Versionsnummer; setzen Sie die Nummer Ihrer Datei ein.

Zu TANGENTA gehören auf allen Systemen drei Zusätze, die Sie mitinstallieren oder weglassen können:

| Zusatz | Inhalt |
|---|---|
| Vorlagen | 156 Vorlagen für Flyer, Karten, Kalender, Briefe und mehr (siehe [Vorlagen](12-dateien.md#templates)) |
| Schriften | 226 freie Schriftfamilien, die die Vorlagen verwenden; unter Windows wählen Sie nach der Installation, welche installiert werden |
| KI-Modelle | Modelle für «Bild freistellen» und die Zeichenstile; ohne sie lädt TANGENTA sie beim ersten Gebrauch aus dem Internet |

Der Stiltransfer gehört immer zum Programm.

### Windows 10 und 11

| Datei | Wofür |
|---|---|
| `TANGENTA-0.94-x64-setup.exe` | Installation mit Assistent; lädt die KI-Modelle beim Installieren |
| `TANGENTA-0.94-x64-setup-offline.exe` | dasselbe mit eingebauten KI-Modellen, ohne Internet |
| `TANGENTA-0.94-x64.msi` | Verteilung im Netzwerk, zum Beispiel über GPO, Intune oder ein Skript; enthält die KI-Modelle |

1. Laden Sie `TANGENTA-0.94-x64-setup.exe` herunter.
2. Doppelklicken Sie die Datei und folgen Sie dem Assistenten.
3. Am Ende öffnet das Setup die Auswahl der mitgelieferten Schriften. Setzen Sie die Haken bei den Schriften, die Sie installieren möchten, und klicken Sie **Übernehmen** (siehe [Mitgelieferte Schriften installieren](06-text.md#dlg-fonts)). Sie können die Auswahl auch schliessen und später unter **Extras > Schriften installieren** treffen.
4. Starten Sie TANGENTA über das Startmenü.

Die Pakete sind noch nicht signiert. Zeigt Windows die Meldung «Der Computer wurde durch Windows geschützt», klicken Sie auf **Weitere Informationen** und dann auf **Trotzdem ausführen**.

Stille Installation für Administratoren:

| Aufgabe | Befehl |
|---|---|
| Setup, ohne Fragen | `TANGENTA-0.94-x64-setup.exe /quiet` |
| Setup mit Fortschrittsanzeige | `TANGENTA-0.94-x64-setup.exe /passive` |
| Zielordner und Desktopverknüpfung | `TANGENTA-0.94-x64-setup.exe /quiet InstallFolder="D:\Programme\TANGENTA" DesktopShortcut=1` |
| Setup ohne Zeichen- bzw. Freistellmodelle | `TANGENTA-0.94-x64-setup.exe /quiet InstallDrawingModels=0 InstallMattingModel=0` |
| Setup entfernen | `TANGENTA-0.94-x64-setup.exe /uninstall /quiet` |
| MSI, ohne Fragen | `msiexec /i TANGENTA-0.94-x64.msi /qn` |
| MSI mit Zielordner | `msiexec /i TANGENTA-0.94-x64.msi /qn INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| MSI ohne KI-Modelle | `msiexec /i TANGENTA-0.94-x64.msi /qn MODELS=None` |
| MSI nur mit bestimmten Schriften | `msiexec /i TANGENTA-0.94-x64.msi /qn FONTS=Sans,Serif` |
| MSI mit Protokolldatei | `msiexec /i TANGENTA-0.94-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| MSI entfernen | `msiexec /x TANGENTA-0.94-x64.msi /qn` |

Werte für **MODELS**: `All` (Vorgabe), `None`, `Drawing` (Zeichenmodelle), `Matting` (Freistellen) oder `Drawing,Matting`. Werte für **FONTS** (gilt auch für das Setup): `Default` (Vorgabe bei stiller Installation: alle, solange auf dem Rechner noch nie eine Auswahl getroffen wurde; bei einer Aktualisierung bleibt die bisherige Auswahl), `All`, `None`, `Ask` (Schriftenauswahl nach der Installation; Vorgabe, wenn Setup oder MSI mit Oberfläche laufen) oder eine Liste der Gruppen `Sans`, `Serif`, `Display`, `Script`, `Mono`, `Decorative`, `Historic`. Alle Schriftdateien liegen im Programmordner unter `fonts`; installiert werden nur die gewählten, und zwar für alle Benutzer. Schriften, die auf dem Rechner schon vorhanden sind, lässt TANGENTA aus. Beim Entfernen von TANGENTA verschwinden die Schriften wieder, die TANGENTA für alle Benutzer installiert hat.

### macOS 13 oder neuer

Beide Dateien laufen auf Macs mit Apple-Chip und mit Intel-Prozessor:

| Datei | Wofür |
|---|---|
| `TANGENTA-0.94-macos.pkg` | Installationsprogramm; unter **Anpassen** wählen Sie Vorlagen, Schriften und KI-Modelle |
| `TANGENTA-0.94-macos.dmg` | nur das Programm zum Hineinziehen in den Ordner **Programme** |

Mit dem `.pkg` doppelklicken Sie die Datei und folgen dem Installationsprogramm. Mit dem `.dmg` öffnen Sie das Disk-Image, ziehen TANGENTA in den Ordner **Programme** und starten es dort.

Die Mac-Fassung ist noch nicht von Apple beglaubigt. Beim ersten Start verweigert macOS deshalb das Öffnen:

1. Öffnen Sie **Systemeinstellungen > Datenschutz & Sicherheit**.
2. Scrollen Sie nach unten und klicken Sie neben dem Hinweis zu TANGENTA auf **Dennoch öffnen**.

Alternativ entfernen Sie die Quarantäne-Markierung im Terminal:

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

Stille Installation für die IT, mit allen Teilen:

```sh
sudo installer -pkg TANGENTA-0.94-macos.pkg -target /
```

Für eine Auswahl schreiben Sie die Teile mit `installer -showChoiceChangesXML -pkg TANGENTA-0.94-macos.pkg > choices.xml` in eine Datei, passen sie an und installieren mit `-applyChoiceChangesXML choices.xml`. Die Schriften landen unter `/Library/Fonts/TANGENTA`, Vorlagen und Modelle unter `/Library/Application Support/Tangenta`.

### Debian und Ubuntu

Es gibt je ein Programmpaket für Debian 12, Debian 13, Ubuntu 24.04 und Ubuntu 26.04 und drei Zusatzpakete für alle: `tangenta-templates`, `tangenta-fonts` und `tangenta-models`. Qt 6.10 ist im Programmpaket enthalten. Legen Sie die Pakete in einen Ordner und installieren Sie im Terminal:

```sh
sudo apt install ./tangenta_0.94-1.debian13_amd64.deb ./tangenta-templates_0.94-1_all.deb \
     ./tangenta-fonts_0.94-1_all.deb ./tangenta-models_0.94-1_all.deb
```

Ein Zusatz, den Sie nicht wollen, lassen Sie im Befehl weg. Entfernen: `sudo apt remove tangenta tangenta-templates tangenta-fonts tangenta-models`

### Fedora, AlmaLinux, Rocky Linux, RHEL und openSUSE

Es gibt je ein Programmpaket für Fedora 43 (`fc43`), AlmaLinux, Rocky Linux und RHEL 9 und 10 (`el9`, `el10`), openSUSE Tumbleweed (`suse.tw`) und openSUSE Leap 16 (`suse.lp160`) und dieselben drei Zusatzpakete wie bei Debian:

```sh
sudo dnf install ./tangenta-0.94-1.fc43.x86_64.rpm ./tangenta-templates-0.94-1.noarch.rpm \
     ./tangenta-fonts-0.94-1.noarch.rpm ./tangenta-models-0.94-1.noarch.rpm
```

Unter openSUSE nehmen Sie `sudo zypper install` mit denselben Dateien. Entfernen: `sudo dnf remove tangenta` bzw. `sudo zypper remove tangenta` (die Zusatzpakete ebenso).

### Andere Linux-Systeme (Flatpak)

Für Arch, Mint und alle anderen Systeme mit Flatpak. Vorlagen, Schriften und Stiltransfer sind im Paket enthalten; die Schriften sieht nur TANGENTA. Es gibt zwei Pakete, Sie installieren das eine oder das andere:

| Datei | Inhalt |
|---|---|
| `TANGENTA-0.94-x86_64.flatpak` | lädt die übrigen KI-Modelle bei Bedarf aus dem Internet |
| `TANGENTA-0.94-x86_64-models.flatpak` | mit allen KI-Modellen, ohne Internet |

Flatpak holt die KDE-Laufzeit (Qt 6.10) bei der Installation von Flathub.

```sh
flatpak install --user TANGENTA-0.94-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

Wie die IT unter Linux und macOS einen gemeinsamen Vorlagenordner vorgibt, steht unter [Vorlagenordner](12-dateien.md#template-folders-linux-mac).

> **Tipp:** Ob die heruntergeladenen Dateien unverändert sind, prüfen Sie mit der Prüfsummendatei `SHA256SUMS-0.94.txt`: `sha256sum --ignore-missing -c SHA256SUMS-0.94.txt`

## Der erste Start {#first-start}

Beim Start zeigt TANGENTA kurz ein Startbild mit der Versionsnummer. Danach öffnet sich das Hauptfenster mit einem leeren Dokument im Format A4 hoch.

Die Oberfläche folgt der Sprache Ihres Systems. Eine andere Sprache wählen Sie unter **Ansicht > Sprache**; sie gilt ab dem nächsten Start (siehe [Anpassen](13-anpassen.md)).

Was beim Start geschieht, legen Sie unter **Extras > Optionen > Arbeitsbereich > Allgemein** fest, im Feld «Beim Starten von TANGENTA:»:

| Einstellung | Wirkung |
|---|---|
| Neues Dokument | leeres Dokument (Vorgabe) |
| Neues Dokument aus Vorlage | zeigt den Vorlagen-Dialog und öffnet die gewählte Vorlage als neues, unbenanntes Dokument |
| Dokument öffnen | zeigt den Dialog zum Öffnen |
| Letztes bearbeitetes Dokument öffnen | öffnet die zuletzt gespeicherte oder geöffnete Datei |
| Nichts / Begrüssungsbildschirm | Startseite ohne Dokument: **Neues Dokument**, **Öffnen** und die zuletzt geöffneten Dateien |

Öffnen Sie eine Datei per Doppelklick im Explorer, zeigt TANGENTA bis zum fertigen Laden Dateiname und Fortschritt an, keine leere Seite.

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

### Im ThurWiki oder auf dem SharePoint-Server bearbeiten {#remote}

TANGENTA kann eine Zeichnung direkt aus dem **ThurWiki**, von einem **SharePoint-Server im Haus** oder einem anderen WebDAV-Speicher bearbeiten und dorthin zurückspeichern – wie Word und Excel.

- **Aus dem ThurWiki**: In der Bibliothek beim Dokument **In TANGENTA bearbeiten** wählen. Der Browser fragt beim ersten Mal, ob er TANGENTA öffnen darf.
- **Mit der Adresse**: **Datei > Von Adresse öffnen …** und die Adresse des Dokuments einfügen (zum Beispiel aus SharePoint kopiert).

Während Sie arbeiten, ist die Zeichnung für andere **gesperrt**; die Titelleiste nennt den Server. **Speichern** (Strg+S) schreibt sie zurück, im ThurWiki entsteht dabei jedes Mal eine neue Fassung («Gespeichert mit TANGENTA»). Beim Schliessen gibt TANGENTA die Sperre wieder frei.

- **Anmeldung**: Im Firmennetz meldet sich TANGENTA beim SharePoint-Server meist von selbst mit Ihrem Windows-Konto an. Sonst fragt es nach Benutzer und Passwort, beim ThurWiki nach Ihrem Benutzernamen und einem **App-Passwort** aus Ihrem Profil. Mit **Anmeldung auf diesem Computer merken** landet sie in der Windows-Anmeldeinformationsverwaltung.
- **Bearbeitet gerade jemand anderes** die Zeichnung, bietet TANGENTA an, sie nur zum Lesen zu öffnen. Ihre Änderungen sichern Sie dann mit **Speichern unter** als eigene Datei.
- **Speichern unter** macht aus der Zeichnung eine eigene Datei auf Ihrem Computer und gibt die Sperre auf dem Server frei.
- Unter **Zuletzt geöffnete Dateien** steht die Adresse; ein Klick öffnet die Zeichnung wieder vom Server.

## Rückgängig machen

- **Bearbeiten > Rückgängig** (`Strg+Z`) nimmt den letzten Schritt zurück. Der Menüeintrag nennt den Schritt, zum Beispiel «Rückgängig: Füllung».
- `Strg+Umschalt+Z` stellt den zurückgenommenen Schritt wieder her (zweiter Eintrag im Menü **Bearbeiten**).
- **Bearbeiten > Wiederholen** (`Strg+R`) wendet den letzten Befehl noch einmal auf die aktuelle Auswahl an.

Die Schaltflächen für Rückgängig und Wiederherstellen finden Sie auch in der Standardleiste. Wie viele Schritte TANGENTA aufbewahrt, legen Sie unter **Extras > Optionen > Arbeitsbereich > Allgemein** im Feld «Normal:» fest (Vorgabe: 150).

> **Tipp:** Was der KI-Assistent in einer Antwort ändert oder ein Skript in einem Lauf erledigt, nimmt ein einziges `Strg+Z` zurück.

## Dokument schliessen und beenden

- **Datei > Schliessen** (`Strg+F4`) schliesst das aktuelle Dokument, **Datei > Alle schliessen** alle Dokumente.
- Ist das letzte Dokument geschlossen, zeigt TANGENTA die Startseite: **Neues Dokument**, **Öffnen**, **Erste Schritte**, **Tutorial-Videos** und die zuletzt geöffneten Dateien zum Anklicken. Dateien lassen sich auch auf diese Fläche ziehen. Werkzeuge, Leisten und Andockfenster erscheinen wieder, sobald ein Dokument offen ist.
- **Datei > Beenden** (`Alt+F4`) beendet TANGENTA.

Hat ein Dokument ungespeicherte Änderungen, fragt TANGENTA vorher: «Das Dokument wurde geändert. Änderungen speichern?» Wählen Sie Speichern, Verwerfen oder Abbrechen.
