# Download – TANGENTA

> TANGENTA herunterladen: Setup, Offline-Setup und MSI für Windows 10/11, Installationspaket und Disk-Image für macOS 13 und neuer, .deb für Debian und Ubuntu, .rpm für Fedora, RHEL und openSUSE sowie Flatpak. Kostenlos, mit stiller Installation.

URL: https://tangenta.ch/download.html

Download · Version 0.95

# TANGENTA  herunterladen.

Kostenlos für Windows, macOS und Linux. Alle Pakete liegen auf GitHub bei der aktuellen Version.

### Windows 10 / 11

Setup mit Assistent, das die KI-Modelle beim Installieren lädt, Offline-Setup mit eingebauten Modellen oder MSI mit Modellen für die Verteilung im Netzwerk. Alle still installierbar.

[Setup herunterladen](https://github.com/roli8200/tangenta/releases/download/v0.95/TANGENTA-0.95-x64-setup.exe)

- [Offline-Setup mit KI-Modellen](https://github.com/roli8200/tangenta/releases/download/v0.95/TANGENTA-0.95-x64-setup-offline.exe)
- [MSI für die Verteilung](https://github.com/roli8200/tangenta/releases/download/v0.95/TANGENTA-0.95-x64.msi)

```
TANGENTA-0.95-x64-setup.exe /quiet
msiexec /i TANGENTA-0.95-x64.msi /qn
```

### macOS 13 oder neuer

Installationspaket für Macs mit Apple-Chip und mit Intel-Prozessor. Vorlagen, Schriften und KI-Modelle wählen Sie beim Installieren.

[Installationspaket herunterladen](https://github.com/roli8200/tangenta/releases/download/v0.95/TANGENTA-0.95-macos.pkg)

- [Disk-Image, nur das Programm](https://github.com/roli8200/tangenta/releases/download/v0.95/TANGENTA-0.95-macos.dmg)

```
sudo installer -pkg TANGENTA-0.95-macos.pkg -target /
```

### Debian und Ubuntu

Je ein Programmpaket für Debian 12, Debian 13, Ubuntu 24.04 und 26.04, mit eigenem Qt 6.10, dazu Zusatzpakete für alle: Vorlagen je Sprache, Schriften und KI-Modelle.

[.deb herunterladen (Debian 13)](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta_0.95-1.debian13_amd64.deb)

Programm je System:

- [Debian 12](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta_0.95-1.debian12_amd64.deb)
- [Debian 13](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta_0.95-1.debian13_amd64.deb)
- [Ubuntu 24.04](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta_0.95-1.ubuntu24.04_amd64.deb)
- [Ubuntu 26.04](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta_0.95-1.ubuntu26.04_amd64.deb)

Zusatzpakete für alle:

- [Vorlagen Deutsch](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-de_0.95-1_all.deb)
- [Vorlagen Englisch](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-en_0.95-1_all.deb)
- [Vorlagen Französisch](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-fr_0.95-1_all.deb)
- [Vorlagen Italienisch](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-it_0.95-1_all.deb)
- [Schriften](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-fonts_0.95-1_all.deb)
- [KI-Modelle](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-models_0.95-1_all.deb)

```
sudo apt install ./tangenta_0.95-1.debian13_amd64.deb ./tangenta-templates-de_0.95-1_all.deb \
./tangenta-templates-en_0.95-1_all.deb ./tangenta-templates-fr_0.95-1_all.deb \
./tangenta-templates-it_0.95-1_all.deb ./tangenta-fonts_0.95-1_all.deb \
./tangenta-models_0.95-1_all.deb
```

### Fedora, RHEL und openSUSE

Je ein Programmpaket für Fedora 43, AlmaLinux, Rocky Linux und RHEL 9 und 10 sowie openSUSE Tumbleweed und Leap 16, dazu dieselben Zusatzpakete. Unter openSUSE installieren Sie mit `zypper`.

[.rpm herunterladen (Fedora 43)](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-0.95-1.fc43.x86_64.rpm)

Programm je System:

- [Fedora 43](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-0.95-1.fc43.x86_64.rpm)
- [AlmaLinux / Rocky / RHEL 9](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-0.95-1.el9.x86_64.rpm)
- [AlmaLinux / Rocky / RHEL 10](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-0.95-1.el10.x86_64.rpm)
- [openSUSE Tumbleweed](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-0.95-1.suse.tw.x86_64.rpm)
- [openSUSE Leap 16](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-0.95-1.suse.lp160.x86_64.rpm)

Zusatzpakete für alle:

- [Vorlagen Deutsch](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-de-0.95-1.noarch.rpm)
- [Vorlagen Englisch](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-en-0.95-1.noarch.rpm)
- [Vorlagen Französisch](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-fr-0.95-1.noarch.rpm)
- [Vorlagen Italienisch](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-it-0.95-1.noarch.rpm)
- [Schriften](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-fonts-0.95-1.noarch.rpm)
- [KI-Modelle](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-models-0.95-1.noarch.rpm)

```
sudo dnf install ./tangenta-0.95-1.fc43.x86_64.rpm ./tangenta-templates-de-0.95-1.noarch.rpm \
./tangenta-templates-en-0.95-1.noarch.rpm ./tangenta-templates-fr-0.95-1.noarch.rpm \
./tangenta-templates-it-0.95-1.noarch.rpm ./tangenta-fonts-0.95-1.noarch.rpm \
./tangenta-models-0.95-1.noarch.rpm
```

### Andere Linux-Systeme

Flatpak für Arch, Mint und alle anderen Systeme mit Flatpak, mit Vorlagen, Schriften und Stiltransfer. Die Laufzeit kommt von Flathub.

[Flatpak herunterladen](https://github.com/roli8200/tangenta/releases/download/v0.95/TANGENTA-0.95-x86_64.flatpak)

- [Mit allen KI-Modellen, ohne Internet](https://github.com/roli8200/tangenta/releases/download/v0.95/TANGENTA-0.95-x86_64-models.flatpak)

```
flatpak install --user TANGENTA-0.95-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

### GitHub

Alle Pakete liegen auf GitHub. Mit den Prüfsummen kontrollieren Sie die heruntergeladenen Dateien.

[SHA256SUMS-0.95.txt](https://github.com/roli8200/tangenta/releases/download/v0.95/SHA256SUMS-0.95.txt)

- [Alle Dateien und Prüfsummen →](https://github.com/roli8200/tangenta/releases/tag/v0.95)

```
sha256sum --ignore-missing -c SHA256SUMS-0.95.txt
```

**01** / Windows

## Installieren unter Windows

1. **TANGENTA-0.95-x64-setup.exe** herunterladen und starten. Es lädt die KI-Modelle beim Installieren; für Rechner ohne Internet nehmen Sie **TANGENTA-0.95-x64-setup-offline.exe** mit eingebauten Modellen.
2. Lizenz bestätigen und **Installieren** wählen. Das Setup braucht Administratorrechte und installiert für alle Benutzer.
3. Am Ende öffnet sich die Auswahl der mitgelieferten Schriften: Haken setzen, Vorschau ansehen, **Übernehmen**. Später unter **Extras › Schriften installieren**.
4. TANGENTA im Startmenü öffnen. `.vek`-Dateien öffnen sich danach per Doppelklick.

Zeigt Windows „Der Computer wurde durch Windows geschützt“, klicken Sie auf **Weitere Informationen** und dann **Trotzdem ausführen**. Die Pakete sind signiert; ein neues Zertifikat hat bei SmartScreen noch keinen Ruf.

**02** / Linux

## Installieren unter Linux

1. Das Programmpaket für Ihr System und die Zusatzpakete für Vorlagen (in Ihrer Sprache), Schriften und KI-Modelle herunterladen.
2. Im Terminal alle zusammen installieren: mit `apt` unter Debian und Ubuntu, mit `dnf` unter Fedora, AlmaLinux, Rocky Linux und RHEL, mit `zypper` unter openSUSE (Beispiele unten). Einen Zusatz, den Sie nicht wollen, lassen Sie im Befehl weg.
3. TANGENTA im Startmenü öffnen oder `tangenta` eingeben. Entfernen mit `sudo apt remove tangenta`, `sudo dnf remove tangenta` oder `sudo zypper remove tangenta`.
4. Andere Systeme: `flatpak install --user TANGENTA-0.95-x86_64.flatpak`; ohne Internet nehmen Sie **TANGENTA-0.95-x86_64-models.flatpak** mit allen KI-Modellen.

```
# Debian, Ubuntu
sudo apt install ./tangenta_0.95-1.debian13_amd64.deb ./tangenta-templates-de_0.95-1_all.deb \
./tangenta-templates-en_0.95-1_all.deb ./tangenta-templates-fr_0.95-1_all.deb \
./tangenta-templates-it_0.95-1_all.deb ./tangenta-fonts_0.95-1_all.deb \
./tangenta-models_0.95-1_all.deb

# Fedora, AlmaLinux, Rocky Linux, RHEL
sudo dnf install ./tangenta-0.95-1.el10.x86_64.rpm ./tangenta-templates-de-0.95-1.noarch.rpm \
./tangenta-templates-en-0.95-1.noarch.rpm ./tangenta-templates-fr-0.95-1.noarch.rpm \
./tangenta-templates-it-0.95-1.noarch.rpm ./tangenta-fonts-0.95-1.noarch.rpm \
./tangenta-models-0.95-1.noarch.rpm

# openSUSE
sudo zypper install ./tangenta-0.95-1.suse.tw.x86_64.rpm ./tangenta-templates-de-0.95-1.noarch.rpm \
./tangenta-templates-en-0.95-1.noarch.rpm ./tangenta-templates-fr-0.95-1.noarch.rpm \
./tangenta-templates-it-0.95-1.noarch.rpm ./tangenta-fonts-0.95-1.noarch.rpm \
./tangenta-models-0.95-1.noarch.rpm
```

**03** / macOS

## Installieren auf dem Mac

1. **TANGENTA-0.95-macos.pkg** herunterladen und doppelklicken. Unter **Anpassen** wählen Sie Vorlagen, Schriften und KI-Modelle.
2. Nur das Programm: **TANGENTA-0.95-macos.dmg** öffnen und TANGENTA in den Ordner **Programme** ziehen.
3. Meldet macOS beim Öffnen oder beim ersten Start, dass es sich nicht öffnen lässt, dann **Systemeinstellungen › Datenschutz & Sicherheit** öffnen und bei TANGENTA **Dennoch öffnen** wählen.

Die Mac-Fassung ist noch nicht von Apple beglaubigt und weniger erprobt als die Fassungen für Windows und Linux; Rückmeldungen sind willkommen. Freigeben geht auch im Terminal: `xattr -dr com.apple.quarantine /Applications/TANGENTA.app`

**04** / Systemanforderungen

## Was Ihr Rechner braucht.

|  | Mindestens | Empfohlen |
|---|---|---|
| System | Windows 10 (64 Bit), macOS 13, Debian 12, Ubuntu 24.04, Fedora 43, RHEL 9, openSUSE Leap 16 | Windows 11, macOS 15, Debian 13, Ubuntu 26.04, RHEL 10 |
| Prozessor | x86-64 mit 2 Kernen oder Apple-Chip | 4 Kerne oder mehr |
| Arbeitsspeicher | 4 GB | 8 GB |
| Speicher | 500 MB für das Programm | 2 GB mit Vorlagen, Schriften, KI-Modellen und Platz für Bilder |
| Bildschirm | 1366 × 768 | Full HD oder mehr |

**05** / Für die IT

## Still installieren.

Für GPO, Intune, SCCM oder eigene Skripte. Setup und MSI installieren nach `C:\Program Files\TANGENTA`; eine neuere Version ersetzt die ältere. `MODELS` kennt `All`, `None`, `Drawing` und `Matting`, `FONTS` `Default` (still: alle, solange noch nie gewählt wurde), `All`, `None`, `Ask` (Auswahl nach der Installation) oder Gruppen aus `Sans,Serif,Display,Script,Mono,Decorative,Historic`.

| Setup still | `TANGENTA-0.95-x64-setup.exe /quiet` |
|---|---|
| Setup mit Fortschritt | `TANGENTA-0.95-x64-setup.exe /passive` |
| Offline-Setup still | `TANGENTA-0.95-x64-setup-offline.exe /quiet` |
| Zielordner, Desktop-Verknüpfung | `TANGENTA-0.95-x64-setup.exe /quiet InstallFolder="D:\Programme\TANGENTA" DesktopShortcut=1` |
| MSI still | `msiexec /i TANGENTA-0.95-x64.msi /qn` |
| MSI ohne KI-Modelle, nur Grotesk- und Serifenschriften | `msiexec /i TANGENTA-0.95-x64.msi /qn MODELS=None FONTS=Sans,Serif` |
| MSI mit Protokoll | `msiexec /i TANGENTA-0.95-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Entfernen | `msiexec /x TANGENTA-0.95-x64.msi /qn` |
| macOS still, alle Teile | `sudo installer -pkg TANGENTA-0.95-macos.pkg -target /` |

**06** / Neu in 0.95

## Perspektive «Einfach», 245 Layouts, Etiketten, Druckprüfung.

- Perspektive «Einfach»: Vorlagen, 245 Layouts, rund 100 Brandings, Sticker, Diagramme, Tabellen und Mockups in einer Seitenleiste, mit Startseite und Befehlssuche
- Vor dem Druck prüfen findet Text zu nah am Rand, fehlenden Anschnitt, kleine Bilder und Mustertext und behebt das meiste mit einem Klick; Herunterladen nach Zweck
- Etiketten: Katalog mit 1468 Bogen, Datenliste mit Import aus Excel, Calc oder CSV, jedes Etikett lässt sich einzeln ändern
- Diagramme als echte Objekte, Links und Alternativtext in PDF, SVG und HTML, Seite platzieren, Schweizer QR-Rechnung, CI-Pakete
- Auflösung mit KI erhöhen auf dem eigenen Rechner, auf der Grafikkarte, wenn es eine gibt; neuer Druckdialog mit Live-Vorschau
- Dunkles Farbschema, Hilfeknopf in jedem Dialog, Feedback-Dialog und ein viel schnellerer Start
- Die 156 Vorlagen auf Deutsch, Englisch, Französisch und Italienisch
- Neues Windows-Setup mit eigenem Assistenten; Setup, Offline-Setup und MSI sind mit einem Certum-Zertifikat signiert

**07** / Signierung

## Code signing policy

Die Windows-Pakete sind mit einem [Certum](https://www.certum.eu)-Zertifikat «Open Source Code Signing» signiert, ausgestellt auf «Open Source Developer Roland Käser». Windows zeigt diesen Namen als Herausgeber.

Die Windows-Pakete (Setup, Offline-Setup und MSI) entstehen mit GitHub Actions auf Rechnern von GitHub aus dem öffentlichen Quellcode. Signiert werden nur die eigenen Dateien von TANGENTA: das Programm, das Setup, die Hilfsprogramme und die MSI. Der Schlüssel liegt in der Cloud von Certum (SimplySign) und wird nur vom Projektverantwortlichen benutzt, der sich mit Zwei-Faktor-Anmeldung anmeldet. Mitgelieferte quelloffene Bibliotheken bleiben so, wie ihre Projekte sie veröffentlichen. Version 0.94 und älter sind nicht signiert.

Rollen: Committer und Reviewer: [Roland Käser](https://github.com/roli8200). Approver: [Roland Käser](https://github.com/roli8200).

**Datenschutz:** TANGENTA sucht nur nach neuen Versionen, wenn Sie es wollen. Das Windows-Setup fragt danach, auf anderen Systemen fragt TANGENTA einmal nach dem ersten Start. Sind Sie einverstanden, fragt TANGENTA nach jedem Start bei GitHub (api.github.com) nach der neuesten Version. GitHub erhält dabei die Versionsnummer des Programms und, wie bei jeder Verbindung, Ihre IP-Adresse und die Spracheinstellung Ihres Systems. Ändern lässt sich die Wahl unter **Extras › Optionen › Arbeitsbereich › Allgemein** (**Beim Start nach neuen Versionen suchen**). Unter Windows mit Grafikkarte lädt das Setup `DirectML.dll` von nuget.org. Alles andere überträgt TANGENTA nur, wenn Sie es verlangen. Welche Funktionen das sind und welche Dienste beteiligt sind, steht in der [Datenschutzerklärung](https://tangenta.ch/datenschutz.html).

**08** / Quellcode

## Lieber selbst bauen?

Die Bauanleitung führt Schritt für Schritt vom leeren Rechner zum eigenen Build, unter Windows und Linux.

```
git clone https://github.com/roli8200/tangenta.git
cd tangenta
make test && make run
```

[Zur Bauanleitung →](https://github.com/roli8200/tangenta/blob/main/BUILD.md)

## Zeichnen Sie los.

Kostenlos, für Windows, macOS und Linux, mit KI.

[Herunterladen](https://tangenta.ch/download.html) [Auf GitHub ansehen](https://github.com/roli8200/tangenta)
