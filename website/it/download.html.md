# Download – TANGENTA

> Scarica TANGENTA: setup, setup offline e MSI per Windows 10/11, pacchetto di installazione e immagine disco per macOS 13 e successivi, .deb per Debian e Ubuntu, .rpm per Fedora, RHEL e openSUSE e Flatpak. Gratuito, con installazione silenziosa.

URL: https://tangenta.ch/it/download.html

Download · versione 0.95

# Scaricare  TANGENTA.

Gratuito per Windows, macOS e Linux. Tutti i pacchetti si trovano su GitHub con la versione attuale.

### Windows 10 / 11

Setup con procedura guidata che scarica i modelli IA durante l’installazione, setup offline con i modelli inclusi o MSI con i modelli per la distribuzione in rete. Tutti installabili in modo silenzioso.

[Scarica il setup](https://github.com/roli8200/tangenta/releases/download/v0.95/TANGENTA-0.95-x64-setup.exe)

- [Setup offline con modelli IA](https://github.com/roli8200/tangenta/releases/download/v0.95/TANGENTA-0.95-x64-setup-offline.exe)
- [MSI per la distribuzione](https://github.com/roli8200/tangenta/releases/download/v0.95/TANGENTA-0.95-x64.msi)

```
TANGENTA-0.95-x64-setup.exe /quiet
msiexec /i TANGENTA-0.95-x64.msi /qn
```

### macOS 13 o successivo

Pacchetto di installazione per Mac con chip Apple e con processore Intel. Modelli, font e modelli IA si scelgono durante l’installazione.

[Scarica il pacchetto di installazione](https://github.com/roli8200/tangenta/releases/download/v0.95/TANGENTA-0.95-macos.pkg)

- [Immagine disco, solo il programma](https://github.com/roli8200/tangenta/releases/download/v0.95/TANGENTA-0.95-macos.dmg)

```
sudo installer -pkg TANGENTA-0.95-macos.pkg -target /
```

### Debian e Ubuntu

Un pacchetto del programma ciascuno per Debian 12, Debian 13, Ubuntu 24.04 e 26.04, con il proprio Qt 6.10, più pacchetti aggiuntivi comuni: modelli per lingua, font e modelli IA.

[Scarica il .deb (Debian 13)](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta_0.95-1.debian13_amd64.deb)

Programma per sistema:

- [Debian 12](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta_0.95-1.debian12_amd64.deb)
- [Debian 13](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta_0.95-1.debian13_amd64.deb)
- [Ubuntu 24.04](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta_0.95-1.ubuntu24.04_amd64.deb)
- [Ubuntu 26.04](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta_0.95-1.ubuntu26.04_amd64.deb)

Pacchetti aggiuntivi per tutti:

- [Modelli (tedesco)](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-de_0.95-1_all.deb)
- [Modelli (inglese)](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-en_0.95-1_all.deb)
- [Modelli (francese)](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-fr_0.95-1_all.deb)
- [Modelli (italiano)](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-it_0.95-1_all.deb)
- [Font](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-fonts_0.95-1_all.deb)
- [Modelli IA](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-models_0.95-1_all.deb)

```
sudo apt install ./tangenta_0.95-1.debian13_amd64.deb ./tangenta-templates-de_0.95-1_all.deb \
./tangenta-templates-en_0.95-1_all.deb ./tangenta-templates-fr_0.95-1_all.deb \
./tangenta-templates-it_0.95-1_all.deb ./tangenta-fonts_0.95-1_all.deb \
./tangenta-models_0.95-1_all.deb
```

### Fedora, RHEL e openSUSE

Un pacchetto del programma ciascuno per Fedora 43, AlmaLinux, Rocky Linux e RHEL 9 e 10, openSUSE Tumbleweed e Leap 16, più gli stessi pacchetti aggiuntivi. Su openSUSE si installa con `zypper`.

[Scarica il .rpm (Fedora 43)](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-0.95-1.fc43.x86_64.rpm)

Programma per sistema:

- [Fedora 43](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-0.95-1.fc43.x86_64.rpm)
- [AlmaLinux / Rocky / RHEL 9](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-0.95-1.el9.x86_64.rpm)
- [AlmaLinux / Rocky / RHEL 10](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-0.95-1.el10.x86_64.rpm)
- [openSUSE Tumbleweed](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-0.95-1.suse.tw.x86_64.rpm)
- [openSUSE Leap 16](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-0.95-1.suse.lp160.x86_64.rpm)

Pacchetti aggiuntivi per tutti:

- [Modelli (tedesco)](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-de-0.95-1.noarch.rpm)
- [Modelli (inglese)](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-en-0.95-1.noarch.rpm)
- [Modelli (francese)](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-fr-0.95-1.noarch.rpm)
- [Modelli (italiano)](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-templates-it-0.95-1.noarch.rpm)
- [Font](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-fonts-0.95-1.noarch.rpm)
- [Modelli IA](https://github.com/roli8200/tangenta/releases/download/v0.95/tangenta-models-0.95-1.noarch.rpm)

```
sudo dnf install ./tangenta-0.95-1.fc43.x86_64.rpm ./tangenta-templates-de-0.95-1.noarch.rpm \
./tangenta-templates-en-0.95-1.noarch.rpm ./tangenta-templates-fr-0.95-1.noarch.rpm \
./tangenta-templates-it-0.95-1.noarch.rpm ./tangenta-fonts-0.95-1.noarch.rpm \
./tangenta-models-0.95-1.noarch.rpm
```

### Altri sistemi Linux

Flatpak per Arch, Mint e tutti gli altri sistemi con Flatpak, con modelli, font e trasferimento di stile. Il runtime arriva da Flathub.

[Scarica il Flatpak](https://github.com/roli8200/tangenta/releases/download/v0.95/TANGENTA-0.95-x86_64.flatpak)

- [Con tutti i modelli IA, senza Internet](https://github.com/roli8200/tangenta/releases/download/v0.95/TANGENTA-0.95-x86_64-models.flatpak)

```
flatpak install --user TANGENTA-0.95-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

### GitHub

Tutti i pacchetti si trovano su GitHub. Con i checksum può verificare i file scaricati.

[SHA256SUMS-0.95.txt](https://github.com/roli8200/tangenta/releases/download/v0.95/SHA256SUMS-0.95.txt)

- [Tutti i file e i checksum →](https://github.com/roli8200/tangenta/releases/tag/v0.95)

```
sha256sum --ignore-missing -c SHA256SUMS-0.95.txt
```

**01** / Windows

## Installare su Windows

1. Scaricare **TANGENTA-0.95-x64-setup.exe** e avviarlo. Scarica i modelli IA durante l’installazione; per computer senza Internet c’è **TANGENTA-0.95-x64-setup-offline.exe** con i modelli inclusi.
2. Accettare la licenza e scegliere **Installa**. Il setup richiede i diritti di amministratore e installa per tutti gli utenti.
3. Alla fine si apre la selezione dei font forniti: selezionare le caselle, guardare l’anteprima, **Applica**. In seguito da **Strumenti › Installa caratteri**.
4. Aprire TANGENTA dal menu Start. I file `.vek` si aprono poi con un doppio clic.

Se Windows mostra «PC protetto da Windows», faccia clic su **Ulteriori informazioni** e poi su **Esegui comunque**. I pacchetti sono firmati; un certificato nuovo non ha ancora reputazione presso SmartScreen.

**02** / Linux

## Installare su Linux

1. Scaricare il pacchetto del programma per il proprio sistema e i pacchetti aggiuntivi per modelli (nella sua lingua), font e modelli IA.
2. Installarli tutti insieme in un terminale: con `apt` su Debian e Ubuntu, con `dnf` su Fedora, AlmaLinux, Rocky Linux e RHEL, con `zypper` su openSUSE (esempi sotto). Un componente che non desidera lo tralasci nel comando.
3. Aprire TANGENTA dal menu delle applicazioni o digitare `tangenta`. Rimuoverlo con `sudo apt remove tangenta`, `sudo dnf remove tangenta` o `sudo zypper remove tangenta`.
4. Altri sistemi: `flatpak install --user TANGENTA-0.95-x86_64.flatpak`; senza Internet c’è **TANGENTA-0.95-x86_64-models.flatpak** con tutti i modelli IA.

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

## Installare su Mac

1. Scaricare **TANGENTA-0.95-macos.pkg** e fare doppio clic. In **Personalizza** si scelgono modelli, font e modelli IA.
2. Solo il programma: aprire **TANGENTA-0.95-macos.dmg** e trascinare TANGENTA nella cartella **Applicazioni**.
3. Se all’apertura o al primo avvio macOS segnala che l’elemento non può essere aperto, aprire **Impostazioni di Sistema › Privacy e sicurezza** e scegliere **Apri comunque** accanto a TANGENTA.

La versione per Mac non è ancora autenticata da Apple ed è stata provata meno delle versioni per Windows e Linux; i riscontri sono benvenuti. L’autorizzazione funziona anche in un terminale: `xattr -dr com.apple.quarantine /Applications/TANGENTA.app`

**04** / Requisiti di sistema

## Cosa serve al suo computer.

|  | Minimo | Consigliato |
|---|---|---|
| Sistema | Windows 10 (64 bit), macOS 13, Debian 12, Ubuntu 24.04, Fedora 43, RHEL 9, openSUSE Leap 16 | Windows 11, macOS 15, Debian 13, Ubuntu 26.04, RHEL 10 |
| Processore | x86-64 con 2 core o chip Apple | 4 core o più |
| Memoria | 4 GB | 8 GB |
| Spazio su disco | 500 MB per il programma | 2 GB con modelli, font, modelli IA e spazio per le immagini |
| Schermo | 1366 × 768 | Full HD o superiore |

**05** / Per l’informatica

## Installazione silenziosa.

Per GPO, Intune, SCCM o script propri. Setup e MSI si installano in `C:\Program Files\TANGENTA`; una versione più recente sostituisce quella precedente. `MODELS` accetta `All`, `None`, `Drawing` e `Matting`, `FONTS` accetta `Default` (in modalità silenziosa: tutti, finché non è mai stata fatta una selezione), `All`, `None`, `Ask` (selezione dopo l’installazione) o gruppi tra `Sans,Serif,Display,Script,Mono,Decorative,Historic`.

| Setup silenzioso | `TANGENTA-0.95-x64-setup.exe /quiet` |
|---|---|
| Setup con avanzamento | `TANGENTA-0.95-x64-setup.exe /passive` |
| Setup offline silenzioso | `TANGENTA-0.95-x64-setup-offline.exe /quiet` |
| Cartella e collegamento sul desktop | `TANGENTA-0.95-x64-setup.exe /quiet InstallFolder="D:\Programmi\TANGENTA" DesktopShortcut=1` |
| MSI silenzioso | `msiexec /i TANGENTA-0.95-x64.msi /qn` |
| MSI senza modelli IA, solo font senza grazie e con grazie | `msiexec /i TANGENTA-0.95-x64.msi /qn MODELS=None FONTS=Sans,Serif` |
| MSI con registro | `msiexec /i TANGENTA-0.95-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Disinstallare | `msiexec /x TANGENTA-0.95-x64.msi /qn` |
| macOS silenzioso, tutte le parti | `sudo installer -pkg TANGENTA-0.95-macos.pkg -target /` |

**06** / Novità 0.95

## Prospettiva Semplice, 325 layout, etichette, controllo prima della stampa.

- Prospettiva Semplice: modelli, 325 layout, circa 100 branding, adesivi, grafici, tabelle e mockup in un’unica barra laterale, con pagina iniziale e ricerca comandi
- Controlla prima della stampa trova testo troppo vicino al bordo, abbondanza mancante, immagini piccole e testo di esempio e corregge quasi tutto con un clic; scarica secondo lo scopo
- Etichette: catalogo di 1468 fogli, elenco dati con importazione da Excel, Calc o CSV, ogni etichetta si può modificare da sola
- Grafici come veri oggetti, link e testo alternativo in PDF, SVG e HTML, colloca pagina, QR-fattura svizzera, pacchetti CI
- Aumenta risoluzione con IA sul proprio computer, sulla scheda grafica se c’è; nuova finestra di stampa con anteprima dal vivo
- Combinazione di colori scura, pulsante della guida in ogni finestra, finestra per il feedback e un avvio molto più rapido
- I 306 modelli in tedesco, inglese, francese e italiano
- Nuovo programma di installazione per Windows con procedura guidata propria; setup, setup offline e MSI sono firmati con un certificato Certum

**07** / Firma

## Code signing policy

I pacchetti Windows sono firmati con un certificato «Open Source Code Signing» di [Certum](https://www.certum.eu), emesso a «Open Source Developer Roland Käser». Windows mostra questo nome come editore.

I pacchetti Windows (setup, setup offline e MSI) vengono compilati dal codice sorgente pubblico con GitHub Actions su macchine di GitHub. Vengono firmati solo i file propri di TANGENTA: il programma, il setup, i programmi di supporto e l’MSI. La chiave privata si trova nel cloud di Certum (SimplySign) ed è usata solo dal responsabile del progetto, che accede con autenticazione a due fattori. Le librerie open source incluse restano come i loro progetti le pubblicano. La versione 0.94 e quelle precedenti non sono firmate.

Ruoli: committer e reviewer: [Roland Käser](https://github.com/roli8200). Approver: [Roland Käser](https://github.com/roli8200).

**Protezione dei dati:** TANGENTA cerca nuove versioni solo se lei è d’accordo. Il setup di Windows lo chiede; sugli altri sistemi TANGENTA lo chiede una volta dopo il primo avvio. Se accetta, dopo ogni avvio TANGENTA chiede a GitHub (api.github.com) l’ultima versione. GitHub riceve il numero di versione del programma e, come per ogni connessione, il suo indirizzo IP e la lingua del sistema. Può cambiare la scelta in **Strumenti › Opzioni › Area di lavoro › Generale** (**Cerca nuove versioni all’avvio**). In Windows con una scheda grafica il setup scarica `DirectML.dll` da nuget.org. Tutto il resto TANGENTA lo trasmette solo su sua richiesta; l’[informativa sulla protezione dei dati](https://tangenta.ch/it/privacy.html) elenca queste funzioni e i servizi coinvolti.

**08** / Codice sorgente

## Preferisce compilare da sé?

La guida alla compilazione porta passo dopo passo da un computer vuoto alla propria build, su Windows e Linux. È scritta in tedesco.

```
git clone https://github.com/roli8200/tangenta.git
cd tangenta
make test && make run
```

[Alla guida alla compilazione →](https://github.com/roli8200/tangenta/blob/main/BUILD.md)

## Inizi a disegnare.

Gratuito, per Windows, macOS e Linux, con IA.

[Scarica](https://tangenta.ch/it/download.html) [Vedere su GitHub](https://github.com/roli8200/tangenta)
