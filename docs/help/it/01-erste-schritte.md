# Primi passi

Questo capitolo accompagna dall'installazione al primo disegno salvato: configurare TANGENTA, creare un documento, disegnare una forma, salvarla, riaprirla e annullare dei passaggi.

## Installazione

I pacchetti di installazione si trovano nella pagina di download (https://tangenta.ch/download.html) e su GitHub (https://github.com/roli8200/tangenta/releases/latest). Negli esempi seguenti, `0.96` rappresenta il numero di versione; usare il numero del proprio file.

Su ogni sistema, TANGENTA è fornito con tre componenti aggiuntivi che si possono installare oppure tralasciare:

| Componente | Contenuto |
|---|---|
| Modelli | 156 modelli per volantini, biglietti, calendari, lettere e altro, ciascuno in tedesco, inglese, francese e italiano; si installano una o più lingue (vedere [Modelli](12-dateien.md#templates)) |
| Font | 226 famiglie di font gratuite usate dai modelli; in Windows si scelgono già nel setup, che le installa subito in Windows |
| Modelli IA | modelli per «Rimuovi sfondo», per gli stili di disegno e per «Aumenta risoluzione con IA»; senza di essi TANGENTA li scarica da Internet al primo utilizzo |

Il trasferimento di stile fa sempre parte del programma.

### Windows 10 e 11 {#setup-windows}

| File | Scopo |
|---|---|
| `TANGENTA-0.96-x64-setup.exe` | Setup con procedura guidata; scarica i modelli IA durante l'installazione |
| `TANGENTA-0.96-x64-setup-offline.exe` | lo stesso con i modelli IA integrati, senza bisogno di Internet |
| `TANGENTA-0.96-x64.msi` | Distribuzione in rete, ad esempio tramite GPO, Intune o uno script; contiene i modelli IA |

1. Scaricare `TANGENTA-0.96-x64-setup.exe` e fare doppio clic sul file.
2. Seguire le pagine del setup (vedere sotto). Windows chiede una volta i diritti di amministratore quando inizia l'installazione.
3. Alla fine lasciare attivato **Avvia TANGENTA**, oppure avviare TANGENTA in seguito dal menu Start.

I pacchetti non sono ancora firmati. Se Windows mostra il messaggio «Windows ha protetto il PC», fare clic su **Ulteriori informazioni** e poi su **Esegui comunque**.

Il setup associa a TANGENTA i disegni `.vek` e i modelli `.vte`. Esplora file li mostra entrambi come **miniature** e nel **riquadro di anteprima** (in Esplora file `Alt+P`): così si riconosce un disegno senza aprirlo.

#### Le pagine del setup

1. **Licenza:** TANGENTA è software libero distribuito con la GNU General Public License, versione 3. Il programma si può usare per qualsiasi scopo, distribuire e modificare. Selezionare la casella **Ho letto le condizioni di licenza** e fare clic su **Avanti**. Non c'è nulla da accettare: la GPL stabilisce solo a quali condizioni si può distribuire e modificare TANGENTA.
2. **Come volete installare TANGENTA?** Scegliere **Installazione tipica** (consigliata) oppure **Installazione personalizzata …**. Sotto è indicato quanto spazio occupano programma, modelli IA, font e modelli e quanto spazio è libero sull'unità.
3. **Installazione personalizzata** (solo se scelta): le schede **Modelli IA**, **Font** e **Lingue e modelli**, vedere sotto.
4. **Cartella di destinazione e opzioni:** **Installa in:** (predefinito `C:\Program Files\TANGENTA`, **Sfoglia …** sceglie un'altra cartella), **Collegamento sul desktop**, **Aprire disegni (.vek) e modelli (.vte) con TANGENTA**, **Conserva i file di setup per modifiche successive** (con la dimensione in MB, vedere sotto) e **Cercare automaticamente nuove versioni** (attivo per impostazione predefinita, vedere [Nuove versioni](#setup-updatecheck)).
5. **Installazione:** una serie di immagini mostra che cosa sa fare TANGENTA; con i punti sotto si sfogliano a mano. Sotto compaiono il file in corso di installazione («Installazione: …», «Installazione del font: …», «Download: …») e una barra con la percentuale. **Annulla** annulla tutte le modifiche.
6. **Fine:** **Avvia TANGENTA** avvia il programma con i normali diritti dell'utente, **Guarda i video tutorial** apre i tutorial.

**Installazione tipica** significa:

| Parte | Che cosa viene installato |
|---|---|
| Programma | in `C:\Program Files\TANGENTA` |
| Modelli IA | tutti; il setup li scarica durante l'installazione (il setup «offline» li contiene già) e verifica ogni file tramite il suo checksum |
| Font | tutte le 226 famiglie, in Windows (`C:\Windows\Fonts`) per tutti i programmi, ad esempio anche per Word |
| Modelli | nella lingua di visualizzazione di Windows: tedesco, francese o italiano, con qualsiasi altra lingua inglese; per tutti gli utenti in `C:\ProgramData\Tangenta\Vorlagen` |
| DirectML per la scheda grafica | solo con una scheda grafica: il setup scarica `DirectML.dll` di Microsoft (circa 9 MB) da nuget.org, vedere [DirectML](#setup-directml) |

#### Installazione personalizzata: modelli IA, font, modelli {#setup-custom}

Ogni scheda ha in basso i pulsanti **Tutti**, **Nessuno** e **Consigliati**. In basso a destra è indicato quanto spazio richiede la selezione sull'unità di destinazione e quanto spazio è libero. **Ripristina** (in basso a sinistra) ripristina la selezione dell'installazione tipica, con **Modifica** la selezione installata in quel momento.

| Scheda | Contenuto | Consigliati |
|---|---|---|
| **Modelli IA** | ogni modello IA con **Modello**, **Uso**, **Licenza** e **Dimensione**. I modelli funzionano sul computer senza inviare dati. Il trasferimento di stile è «sempre incluso». Con una scheda grafica, sotto compare **Usare la scheda grafica: scaricare DirectML di Microsoft** (vedere [DirectML](#setup-directml)). | tutti i modelli |
| **Font** | le famiglie di font per gruppi (Senza grazie, Con grazie, Titoli e manifesti, Calligrafiche e pennello, Tecnici e macchina da scrivere, Decorativi, Storici). Ogni nome è scritto nel proprio font; la descrizione comandi indica licenza e stili. **Cerca …** trova una famiglia. | circa 30 famiglie popolari di tutti i gruppi |
| **Lingue e modelli** | in alto le **Lingue del programma** (Deutsch è sempre inclusa, più English, Français, Italiano, Español, Português, 简体中文; circa 6 MB in tutto), sotto, separate da queste, le **Lingue dei modelli** (Deutsch, English, Français, Italiano) e le **Categorie** con numero e dimensione. Le due scelte di lingua sono indipendenti, ad esempio il programma in francese con modelli tedeschi e francesi. | tutte le lingue del programma; modelli nella lingua di Windows, tutte le categorie |

Il setup installa in Windows i font scelti, che sono disponibili per tutti i programmi. I font non scelti non vengono installati, nemmeno nella cartella del programma. Se si apre un modello che usa uno di questi font, TANGENTA mostra al suo posto un font simile. I font già presenti sul computer da un'altra fonte non vengono toccati dal setup. Quando si rimuove TANGENTA, vengono rimossi esattamente i font che il setup ha installato.

#### Modificare, riparare o rimuovere in seguito {#setup-maintenance}

Avviare di nuovo il setup oppure scegliere in Windows **Impostazioni > App > TANGENTA > Modifica**. Il setup riconosce l'installazione e chiede «Cosa volete fare?»:

| Scelta | Effetto |
|---|---|
| **Aggiorna alla versione …** | solo con il setup di una versione più recente: la installa con la selezione attuale |
| **Modifica** | aggiungere o rimuovere modelli IA, font e modelli, con le stesse schede dell'installazione personalizzata; qui si può cambiare anche l'opzione «Conserva i file di setup» |
| **Ripara** | ripristina i file mancanti o danneggiati, anche i font. Se Windows tiene aperto un font in quel momento, alla fine il setup chiede: «Riavviate il computer prima di usare TANGENTA.» |
| **Rimuovi** | rimuove TANGENTA dal computer. I disegni e le impostazioni vengono conservati. |

Se è già installata una versione più recente, il setup lo segnala e non modifica nulla.

**Conserva i file di setup per modifiche successive:** se attivata (predefinito), il setup conserva una copia di sé in `C:\ProgramData\TANGENTA-Setup`. Se disattivata, si risparmia questo spazio. In tal caso vale:

- **Rimuovi** funziona sempre, anche da **Impostazioni > App**; Windows non ha bisogno del setup.
- **Modifica** e **Ripara** richiedono il setup della versione installata. TANGENTA lo chiede: scegliere **Seleziona file di setup …** (ad esempio dalla cartella «Download») oppure lasciarlo scaricare. Il file viene verificato tramite il suo checksum (SHA-256); TANGENTA rifiuta un file diverso.

> **Suggerimento:** Anche quali font Windows mette a disposizione si modifica in seguito con **Modifica**, scheda **Font**. Nel programma, **Strumenti > Installa caratteri …** porta direttamente lì con **Apri il programma di installazione**.

#### Nuove versioni {#setup-updatecheck}

TANGENTA cerca da sé nuove versioni soltanto se lo si desidera. Il setup lo chiede nella pagina **Cartella di destinazione e opzioni**: **Cercare automaticamente nuove versioni** (attivo per impostazione predefinita). Se l'opzione è attiva, TANGENTA chiede a GitHub (`api.github.com`) dopo ogni avvio se esiste una versione più recente; viene inviata solo la versione del programma. La scelta si può cambiare in seguito in **Strumenti > Opzioni > Area di lavoro > Generale** («Cerca nuove versioni all'avvio»). Con l'MSI si sceglie con `UPDATECHECK=0` o `1`.

Senza questa scelta (versione portatile, macOS, Linux o un'installazione precedente alla 0.96), TANGENTA chiede una volta dopo il primo avvio: «Cercare automaticamente nuove versioni?» con **Sì** e **No**. Finché non si risponde, TANGENTA non cerca. **Aiuto > Cerca nuova versione …** funziona sempre.

#### DirectML per la scheda grafica {#setup-directml}

In Windows i modelli IA calcolano più velocemente con **DirectML** di Microsoft. `DirectML.dll` è soggetto a una licenza di Microsoft e non è open source; per questo non è incluso nel pacchetto. Con una scheda grafica il setup lo scarica durante l'installazione da nuget.org, dal pacchetto «Microsoft.AI.DirectML» 1.15.4: solo il file stesso (circa 9 MB), verificato tramite il suo checksum (SHA-256), e lo colloca accanto al programma insieme al testo della licenza di Microsoft (`DirectML-LICENSE.txt`). Se non riesce, l'installazione prosegue comunque.

Senza DirectML i modelli calcolano con **WebGPU** sulla scheda grafica o sul processore. Se DirectML manca (setup «offline», MSI senza Internet), al primo calcolo sulla scheda grafica TANGENTA propone una volta di scaricarlo e indica prima che cosa scarica e da dove. L'MSI scarica DirectML da sé con `DIRECTML=1` (predefinito); `DIRECTML=0` lo omette. Quando si rimuove TANGENTA, anche il file scaricato viene eliminato.

#### Installazione automatica per gli amministratori {#setup-silent}

| Operazione | Comando |
|---|---|
| Setup, senza richieste | `TANGENTA-0.96-x64-setup.exe /quiet` |
| Setup solo con indicazione dell'avanzamento | `TANGENTA-0.96-x64-setup.exe /passive` |
| Cartella di destinazione e collegamento sul desktop | `TANGENTA-0.96-x64-setup.exe /quiet INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| senza modelli di disegno né di scontorno | `TANGENTA-0.96-x64-setup.exe /quiet InstallDrawingModels=0 InstallMattingModel=0` |
| solo i font consigliati | `TANGENTA-0.96-x64-setup.exe /quiet FONTS=Recommended` |
| modelli in tutte le lingue | `TANGENTA-0.96-x64-setup.exe /quiet TEMPLATELANG=All` |
| programma solo in tedesco e francese, modelli in tedesco e francese | `TANGENTA-0.96-x64-setup.exe /quiet UILANG=fr TEMPLATELANG=de,fr` |
| per una scuola: «Semplice», senza domanda | `TANGENTA-0.96-x64-setup.exe /quiet PERSPECTIVE=Simple ASKPERSPECTIVE=0` |
| Rimuovere il setup | `TANGENTA-0.96-x64-setup.exe /uninstall /quiet` |
| MSI, senza richieste | `msiexec /i TANGENTA-0.96-x64.msi /qn` |
| MSI con cartella di destinazione | `msiexec /i TANGENTA-0.96-x64.msi /qn INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| MSI senza modelli IA | `msiexec /i TANGENTA-0.96-x64.msi /qn MODELS=None` |
| MSI senza ricerca di nuove versioni e senza DirectML | `msiexec /i TANGENTA-0.96-x64.msi /qn UPDATECHECK=0 DIRECTML=0` |
| MSI con modelli francesi e italiani | `msiexec /i TANGENTA-0.96-x64.msi /qn TEMPLATELANG=fr,it` |
| MSI con il programma solo in tedesco e inglese | `msiexec /i TANGENTA-0.96-x64.msi /qn UILANG=en` |
| MSI con file di log | `msiexec /i TANGENTA-0.96-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Rimuovere l'MSI | `msiexec /x TANGENTA-0.96-x64.msi /qn` |

Altre opzioni del setup: `/lang 1033` sceglie la lingua del setup (1031 tedesco, 1033 inglese, 1036 francese, 1040 italiano, 3082 spagnolo, 2070 portoghese, 2052 cinese); `--modify`, `--repair` e `--uninstall` partono direttamente con questa scelta. Il setup accetta tutte le proprietà della tabella sottostante e passa invariata all'MSI ogni ulteriore `PROPRIETÀ=valore`. Il setup riconosce le proprietà della tabella anche scritte in minuscolo (`InstallFolder` = `INSTALLFOLDER`); le proprietà note solo all'MSI vanno scritte in maiuscolo.

| Proprietà | Valori | Predefinito |
|---|---|---|
| `INSTALLFOLDER` | cartella di destinazione | `C:\Program Files\TANGENTA` |
| `DESKTOPSHORTCUT` | `1` crea un collegamento sul desktop | `0` |
| `ASSOCIATE` | `0`: non associare `.vek` e `.vte` a TANGENTA | `1` |
| `FONTS` | `All`, `None`, `Recommended` (circa 30 famiglie popolari), i gruppi `Sans`, `Serif`, `Display`, `Script`, `Mono`, `Decorative`, `Historic`, nomi di famiglie (`Open Sans,Lora`, anche insieme ai gruppi, separati da `,` o `;`) oppure `@C:\Percorso\font.txt` (una voce per riga) | vuoto o `Default`: in caso di aggiornamento la selezione precedente, altrimenti tutti |
| `MODELS` | `All`, `None` oppure i gruppi: `Drawing` (disegno, schizzo e profondità), `Matting` (scontorno delle immagini), `Upscale` (Aumenta risoluzione con IA), anche combinati come `Drawing,Matting`. Il trasferimento di stile è sempre incluso. Con il setup funzionano anche `InstallDrawingModels=0`, `InstallMattingModel=0` e `InstallUpscaleModels=0`. | `All` |
| `TEMPLATELANG` | `de`, `en`, `fr`, `it`, un elenco come `de,fr`, `All` oppure `None` | vuoto: in caso di aggiornamento le lingue della versione installata, altrimenti la lingua di visualizzazione di Windows (`de`, `fr`, `it`, qualsiasi altra lingua `en`) |
| `UILANG` | lingue del programma: `en`, `fr`, `it`, `es`, `pt`, `zh`, un elenco come `fr,it`, `All` oppure `None` (solo tedesco). Il tedesco è sempre incluso: lingua di origine e riserva per la guida. Indipendente da `TEMPLATELANG`. Se manca la lingua impostata da un utente, TANGENTA si avvia nella lingua di Windows, altrimenti in inglese, altrimenti in tedesco; il menu **Lingua** mostra solo le lingue installate. | vuoto: in caso di aggiornamento e con **Modifica** la selezione precedente, altrimenti `All` |
| `TEMPLATECATS` | categorie con i loro nomi di cartella inglesi, ad esempio `Flyers,Business-Cards,Calendars`; ne fanno parte anche Brochures, Cards, Clubs, Household, Invitations, Labels, Menus, Office, Posters, School, Social-Media e Vouchers-and-Certificates | vuoto o `All`: tutte (in caso di aggiornamento quelle precedenti) |
| `PERSPECTIVE` | `Simple`, `Advanced`, `Illustrator` o `InDesign`: la prospettiva con cui TANGENTA si avvia per ogni utente che non ne ha ancora usata una (vedere [Due modi di lavorare](21-einfach.md#simple-perspectives) e [Per chi cambia](21-einfach.md#perspective-adobe)) | vuoto: nessuna impostazione |
| `ASKPERSPECTIVE` | `0` o `1`: impostazione predefinita per «Chiedi la prospettiva quando si crea o si apre un documento» | vuoto: chiedere |
| `UPDATECHECK` | `1` o `0`: TANGENTA cerca o non cerca automaticamente nuove versioni dopo l'avvio (solo la versione del programma va a `api.github.com`); TANGENTA poi non chiede più (vedere [Nuove versioni](#setup-updatecheck)) | `1`, in caso di aggiornamento la scelta precedente |
| `DIRECTML` | `1` o `0`: scaricare o meno `DirectML.dll` per la scheda grafica da nuget.org (vedere [DirectML](#setup-directml)); solo con una scheda grafica, un errore non interrompe l'installazione | `1` |
| `KEEPSETUP` | solo setup: `0` non conserva alcuna copia del setup; **Modifica** chiede allora il setup o lo scarica | `1` |
| `SETUPURL` | solo setup: indirizzo web (`https://…`) da cui **Modifica**, senza copia conservata, scarica il setup, ad esempio un server proprio nella rete aziendale | la pubblicazione di questa versione su GitHub |

I valori scelti sono memorizzati in `HKLM\Software\TANGENTA` (ad esempio `TemplateLanguages`, `UiLanguages`, `TemplateCategories`, `DefaultPerspective`, `AskPerspective`, `UpdateCheck`). Il log del setup si trova in `C:\Windows\Logs\TANGENTA`.

> **Attenzione:** Se l'installazione viene eseguita con l'account di sistema (Intune, Criteri di gruppo), vale la lingua di quest'ultimo, di solito la lingua con cui è stato installato Windows. In questo caso indicare esplicitamente `TEMPLATELANG`. Un aggiornamento dalla 0.94 (modelli ancora senza cartelle per lingua) sostituisce i vecchi modelli forniti; i file aggiunti dall'IT vengono mantenuti.

### macOS 13 o successivo

Entrambi i file funzionano sui Mac con Apple silicon e con processori Intel:

| File | Scopo |
|---|---|
| `TANGENTA-0.96-macos.pkg` | Programma di installazione; in **Personalizza** si scelgono modelli, font e modelli IA |
| `TANGENTA-0.96-macos.dmg` | solo il programma, da trascinare nella cartella **Applicazioni** |

Con il `.pkg`, fare doppio clic sul file e seguire il programma di installazione. Con il `.dmg`, aprire l'immagine disco, trascinare TANGENTA nella cartella **Applicazioni** e avviarlo da lì.

La versione per Mac non è ancora autenticata da Apple. Per questo macOS ne rifiuta l'apertura la prima volta:

1. Aprire **Impostazioni di Sistema > Privacy e sicurezza**.
2. Scorrere verso il basso e fare clic su **Apri comunque** accanto all'avviso relativo a TANGENTA.

In alternativa, rimuovere l'attributo di quarantena nel Terminale:

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

Installazione automatica per l'IT, con tutti i componenti:

```sh
sudo installer -pkg TANGENTA-0.96-macos.pkg -target /
```

Il componente **Modelli** contiene tutte e quattro le lingue; TANGENTA mostra i modelli nella lingua dell'interfaccia. Per una selezione, scrivere i componenti in un file con `installer -showChoiceChangesXML -pkg TANGENTA-0.96-macos.pkg > choices.xml`, modificarlo e installare con `-applyChoiceChangesXML choices.xml`. I font vengono installati in `/Library/Fonts/TANGENTA`, i modelli di documento e i modelli IA in `/Library/Application Support/Tangenta`.

### Debian e Ubuntu

Esiste un pacchetto del programma per ciascuna delle versioni Debian 12, Debian 13, Ubuntu 24.04 e Ubuntu 26.04, più pacchetti aggiuntivi comuni a tutte: i modelli per lingua (`tangenta-templates-de`, `tangenta-templates-en`, `tangenta-templates-fr`, `tangenta-templates-it`), `tangenta-fonts` e `tangenta-models`. Qt 6.10 è incluso nel pacchetto del programma. Mettere i pacchetti in una cartella e installarli in un terminale, ad esempio con i modelli tedeschi:

```sh
sudo apt install ./tangenta_0.96-1~debian13_amd64.deb ./tangenta-templates-de_0.96-1_all.deb \
     ./tangenta-fonts_0.96-1_all.deb ./tangenta-models_0.96-1_all.deb
```

Tralasciare i componenti aggiuntivi non desiderati. Si possono installare più lingue dei modelli una accanto all'altra; TANGENTA mostra i modelli nella lingua dell'interfaccia (altrimenti in inglese). Rimozione: `sudo apt remove tangenta tangenta-templates-de tangenta-fonts tangenta-models`

Fino alla 0.94 esisteva un unico pacchetto `tangenta-templates` con i modelli tedeschi. In caso di aggiornamento (`apt upgrade`), l'omonimo pacchetto di transizione vuoto installa i modelli tedeschi come finora; in seguito lo si può rimuovere.

### Fedora, AlmaLinux, Rocky Linux, RHEL e openSUSE

Esiste un pacchetto del programma per ciascuno dei sistemi Fedora 43 (`fc43`), AlmaLinux, Rocky Linux e RHEL 9 e 10 (`el9`, `el10`), openSUSE Tumbleweed (`suse.tw`) e openSUSE Leap 16 (`suse.lp160`), più gli stessi pacchetti aggiuntivi di Debian (`tangenta-templates-de`, `-en`, `-fr`, `-it`, `tangenta-fonts`, `tangenta-models`):

```sh
sudo dnf install ./tangenta-0.96-1.fc43.x86_64.rpm ./tangenta-templates-de-0.96-1.noarch.rpm \
     ./tangenta-fonts-0.96-1.noarch.rpm ./tangenta-models-0.96-1.noarch.rpm
```

Su openSUSE, usare `sudo zypper install` con gli stessi file. Rimozione: `sudo dnf remove tangenta` oppure `sudo zypper remove tangenta` (e allo stesso modo i pacchetti aggiuntivi).

Da un repository, dnf e zypper scelgono da sé la lingua dei modelli: dnf installa i modelli di ogni lingua il cui pacchetto linguistico (`langpacks-de` ecc.) è presente nel sistema, zypper quelli delle lingue di sistema e in più l'inglese. Un aggiornamento dalla 0.94 mantiene i modelli tedeschi nella loro nuova posizione.

### Altri sistemi Linux (Flatpak)

Per Arch, Mint e tutti gli altri sistemi con Flatpak. Modelli (in tutte e quattro le lingue), font e trasferimento di stile sono inclusi nel pacchetto; i font sono visibili solo a TANGENTA. Esistono due pacchetti; installare l'uno o l'altro:

| File | Contenuto |
|---|---|
| `TANGENTA-0.96-x86_64.flatpak` | scarica gli altri modelli IA da Internet quando servono |
| `TANGENTA-0.96-x86_64-models.flatpak` | con tutti i modelli IA, senza bisogno di Internet |

Durante l'installazione, Flatpak scarica il runtime KDE (Qt 6.10) da Flathub.

```sh
flatpak install --user TANGENTA-0.96-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

Come l'IT imposta una cartella di modelli condivisa su Linux e macOS è descritto in [Cartelle dei modelli](12-dateien.md#template-folders-linux-mac).

> **Suggerimento:** Per verificare che i file scaricati non siano stati alterati, usare il file dei checksum `SHA256SUMS-0.96.txt`: `sha256sum --ignore-missing -c SHA256SUMS-0.96.txt`

## Il primo avvio {#first-start}

All'avvio, TANGENTA mostra brevemente una schermata iniziale con il numero di versione. Poi si apre la finestra principale con un documento vuoto in formato A4 verticale.

L'interfaccia segue la lingua del sistema. Per scegliere un'altra lingua, usare **Visualizza > Lingua**; la modifica ha effetto al successivo avvio (vedere [Personalizzare](13-anpassen.md)).

Che cosa accade all'avvio si imposta in **Strumenti > Opzioni > Area di lavoro > Generale**, nel campo «All'avvio di TANGENTA:»:

| Impostazione | Effetto |
|---|---|
| Nuovo documento | documento vuoto (predefinito) |
| Nuovo documento da modello | mostra la finestra di dialogo dei modelli e apre il modello scelto come nuovo documento senza titolo |
| Apri documento | mostra la finestra di dialogo Apri |
| Apri l'ultimo documento modificato | apre il file salvato o aperto più di recente |
| Niente / Schermata di benvenuto | pagina iniziale senza documento: **Nuovo documento**, **Apri** e i file aperti di recente |

Se si apre un file con un doppio clic in Esplora file, TANGENTA mostra il nome del file e l'avanzamento finché il caricamento non è terminato, mai una pagina vuota.

**Semplice o Avanzato:** TANGENTA offre due modi di lavorare. «Semplice» mostra a sinistra una barra con modelli, forme, testo e foto e in alto solo l'essenziale; «Avanzato» mostra tutti gli strumenti, i menu e le finestre mobili. Si cambia in qualsiasi momento in alto a destra accanto ai menu. Quando si crea o si apre un documento, TANGENTA chiede come si desidera lavorarci. Nuovi in TANGENTA? Iniziare con «Semplice» e leggere il capitolo [Lavorare in modo semplice](21-einfach.md).

<!-- Immagine: finestra principale subito dopo il primo avvio -->

Per una panoramica di menu, barre e finestre mobili, vedere il capitolo [L'interfaccia](02-oberflaeche.md).

## Creare un nuovo documento {#dlg-new-document}

Scegliere **File > Nuovo** (`Ctrl+N`). TANGENTA crea un nuovo documento con una pagina A4 in una propria finestra del documento. TANGENTA chiede inoltre se si vuole lavorare in «Semplice» o in «Avanzato» (vedere [La domanda alla creazione e all'apertura](21-einfach.md#simple-perspectives)).

Per un manifesto, un volantino, un biglietto da visita o un post per i social media si può passare anche dalla [pagina iniziale](21-einfach.md#simple-start): un clic su un formato o su un modello crea subito il documento nelle dimensioni giuste.

Per scegliere le dimensioni e il numero di pagine già alla creazione del documento, attivare l'opzione «Mostra la finestra di dialogo 'Nuovo documento'» in **Strumenti > Opzioni > Area di lavoro > Generale**. **File > Nuovo** apre allora la finestra di dialogo «Crea nuovo documento»:

| Campo | Significato |
|---|---|
| Formato pagina | A3, A4, A5, A6, Letter, Legal o Personalizzato |
| Larghezza, Altezza | dimensioni della pagina in mm; i campi eseguono calcoli (`297/2`) |
| Orizzontale | scambia larghezza e altezza |
| Numero di pagine | numero di pagine del nuovo documento |
| Visualizzazione pagine | **Vista pagina singola**, **Vista multipagina** (tutte le pagine affiancate) oppure **Vista libro (libro, opuscolo)** (doppie pagine come in un opuscolo aperto, vedere [Vista libro](11-seiten-ebenen.md#book-view)) |
| Mostra sempre questa finestra di dialogo | se disattivata, la finestra di dialogo non compare più la volta successiva |

## Modificare le dimensioni della pagina

Le dimensioni della pagina si possono modificare in qualsiasi momento nella barra delle proprietà:

1. Scegliere lo strumento Puntatore e fare clic su un'area vuota, in modo che nulla sia selezionato.
2. La barra delle proprietà mostra ora i campi della pagina: «Formato carta», «Larghezza pagina», «Altezza pagina», i pulsanti «Verticale» e «Orizzontale» e «Tutte le pagine» o «Pagina corrente».
3. Scegliere un formato oppure digitare larghezza e altezza e confermare con `Enter`. La pagina si ingrandisce o si riduce allo stesso modo su tutti i lati; il contenuto resta al centro.

Nello stesso stato, in «Unità:» si imposta l'unità di misura per i righelli e per tutti i campi di lunghezza. Se in un campo di lunghezza si digita anche un'unità (`10 pt`, `2 in`, `3 cm`), TANGENTA converte il valore.

Altri modi:

- **Layout > Cambia orientamento pagina** alterna la pagina corrente tra verticale e orizzontale.
- **Strumenti > Opzioni > Documento > Dimensioni pagina** contiene dimensioni, orientamento, abbondanza e risoluzione.

Per maggiori informazioni sulle pagine, vedere il capitolo [Pagine e livelli](11-seiten-ebenen.md#pages).

## Disegnare la prima forma

1. Premere `F6` o fare clic sul rettangolo nella casella degli strumenti a sinistra.
2. Tenendo premuto il pulsante del mouse, trascinare un rettangolo sulla pagina.
    - Con `Ctrl` diventa un quadrato.
    - Con `Shift` si espande dal centro.
3. Rilasciare il pulsante del mouse. Il rettangolo resta selezionato.
4. Fare clic con il pulsante sinistro su un campione di colore della tavolozza colori sul bordo destro: il rettangolo riceve questo riempimento.
5. Fare clic con il pulsante destro su un campione di colore: questo cambia il colore del contorno.
6. Premere `Space` per passare allo strumento Puntatore. Ora è possibile spostare il rettangolo o ridimensionarlo con le maniglie. Premendo di nuovo `Space` si torna allo strumento Rettangolo.

Con `F7` si disegnano ellissi, con `Y` poligoni e con `F5` a mano libera. Il capitolo [Strumenti](03-werkzeuge.md) spiega tutti gli strumenti.

<!-- Immagine: rettangolo con le maniglie di selezione, accanto la tavolozza colori -->

[Video: Nozioni di base di TANGENTA per principianti – tutti gli strumenti importanti in un corso](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## Salvare

TANGENTA salva i disegni nel proprio formato «Documento TANGENTA» con l'estensione `.vek`.

1. Scegliere **File > Salva** (`Ctrl+S`).
2. Al primo salvataggio, TANGENTA chiede la cartella e il nome del file. L'estensione `.vek` viene aggiunta se non la si indica.
3. In seguito, `Ctrl+S` salva nello stesso file senza chiedere. La barra di stato segnala «Salvato: …».

Con **File > Salva con nome …** (su Linux e macOS `Ctrl+Shift+S`) si salva con un nuovo nome o in un'altra posizione.

### Copie di backup

TANGENTA protegge il lavoro in due modi. Entrambi si impostano in **Strumenti > Opzioni > Area di lavoro > Salvataggio**.

- **Crea copia di backup al salvataggio** (attivato): prima di sovrascrivere, TANGENTA mette la versione precedente come `Backup_of_<nome file>` nella stessa cartella.
- **Esegui backup automatico** (attivato, ogni 20 minuti): i documenti modificati vengono salvati come `AutoBackup_of_<nome>.vek`, per impostazione predefinita nella cartella temporanea dell'utente. In «Cartella predefinita:» si può scegliere invece una cartella specifica.

> **Suggerimento:** Per creare altri formati come PDF, SVG o PNG, usare **File > Esporta …** (`Ctrl+E`). Vedere [File](12-dateien.md).

## Aprire

1. Scegliere **File > Apri …** (`Ctrl+O`).
2. Scegliere il file. L'elenco «Tutti i file supportati» mostra i documenti TANGENTA, i disegni di altri programmi (CDR, CMX), PDF e Illustrator, SVG, PostScript e DXF, nonché le immagini.

Ogni file aperto compare in una propria finestra del documento. Se il documento corrente è ancora vuoto e non modificato, il file aperto lo sostituisce. Per passare da un documento aperto all'altro, usare `Ctrl+F6` o il menu **Finestra** (vedere [Più documenti](02-oberflaeche.md#windows)).

- Se si apre un file immagine, TANGENTA crea un nuovo documento e vi inserisce l'immagine.
- I formati esterni come CDR, PDF o SVG vengono convertiti in oggetti modificabili. Ogni pagina del file diventa una pagina del documento. Se mancano dei font, TANGENTA chiede come sostituirli.
- Con **File > Importa …** (`Ctrl+I`) si portano immagini e grafica vettoriale nel documento corrente, invece di aprirne uno nuovo.
- Le immagini si possono trascinare direttamente dal gestore file o dal browser sull'area di disegno.

Su Windows, i file `.vek` si possono associare a TANGENTA in modo che si aprano con un doppio clic: **Strumenti > Opzioni > Globale > Filtri > Associa**.

Per maggiori informazioni su formati, importazione ed esportazione, vedere il capitolo [File](12-dateien.md#formats).

## Modificare in ThurWiki o su un server SharePoint {#remote}

TANGENTA può modificare un disegno direttamente da **ThurWiki**, da un **server SharePoint interno** o da un altro archivio WebDAV e salvarlo di nuovo lì, proprio come Word ed Excel.

- **Da ThurWiki**: nella biblioteca, scegliere **Modifica in TANGENTA** sul documento. La prima volta il browser chiede se può aprire TANGENTA.
- **Con l'indirizzo**: **File > Apri da indirizzo …** e incollare l'indirizzo del documento (ad esempio copiato da SharePoint).

Durante il lavoro il disegno è **bloccato** per gli altri; la barra del titolo indica il server. **Salva** (Ctrl+S) lo riscrive sul server; in ThurWiki ogni salvataggio crea una nuova versione («Salvato con TANGENTA»). Alla chiusura, TANGENTA rilascia il blocco.

- **Accesso**: nella rete aziendale, TANGENTA di solito accede automaticamente al server SharePoint con l'account Windows. Altrimenti chiede nome utente e password (vedere sotto).
- **Se qualcun altro sta modificando** il disegno, TANGENTA propone di aprirlo in sola lettura. Conservare le proprie modifiche con **Salva con nome** come file separato.
- **Salva con nome** trasforma il disegno in un file separato sul computer e rilascia il blocco sul server.
- **File recenti** elenca l'indirizzo; un clic riapre il disegno dal server.

### Accedere {#dlg-remote-login}

Se il server richiede l'accesso, TANGENTA apre la finestra di dialogo **Accedi**. In alto è indicato quale server lo richiede e per quale disegno.

| Campo | Effetto |
|---|---|
| **Utente:** | il proprio nome utente sul server |
| **Password:** | la password. Per ThurWiki: il proprio nome utente e una **password per app** dal profilo, non la password dell'account |
| **Ricorda l’accesso su questo computer** | salva utente e password in Gestione credenziali di Windows; la volta successiva TANGENTA non li chiede più |

**Accedi** invia i dati. Se erano errati, la finestra di dialogo si riapre con l'avviso «Utente o password errati.».

## Annullare

- **Modifica > Annulla** (`Ctrl+Z`) annulla l'ultimo passaggio. La voce di menu indica il passaggio, ad esempio «Annulla: Riempimento».
- `Ctrl+Shift+Z` ripristina il passaggio annullato (seconda voce del menu **Modifica**).
- **Modifica > Ripeti** (`Ctrl+R`) applica di nuovo l'ultimo comando alla selezione corrente.

I pulsanti Annulla e Ripristina si trovano anche nella barra standard. Il numero di passaggi conservati da TANGENTA si imposta nel campo «Normale:» in **Strumenti > Opzioni > Area di lavoro > Generale** (predefinito: 150).

> **Suggerimento:** Ciò che l'Assistente IA modifica in una risposta o che uno script esegue in un'esecuzione viene annullato con un solo `Ctrl+Z`.

## Chiudere un documento e uscire

- **File > Chiudi** (`Ctrl+F4`) chiude il documento corrente, **File > Chiudi tutto** chiude tutti i documenti.
- Una volta chiuso l'ultimo documento, TANGENTA mostra la pagina iniziale: **Nuovo documento**, **Apri**, **Primi passi**, **Video tutorial** e i file aperti di recente su cui fare clic. Su quest'area si possono anche trascinare dei file. Strumenti, barre e finestre mobili ricompaiono non appena un documento è aperto.
- **File > Esci** (`Alt+F4`) chiude TANGENTA.

Se un documento contiene modifiche non salvate, TANGENTA chiede prima: «Il documento è stato modificato. Salvare le modifiche?» Scegliere Salva, Scarta o Annulla.
