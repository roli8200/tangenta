# Primi passi

Questo capitolo accompagna dall'installazione al primo disegno salvato: configurare TANGENTA, creare un documento, disegnare una forma, salvarla, riaprirla e annullare dei passaggi.

## Installazione

I pacchetti di installazione si trovano nella pagina di download (https://tangenta.ch/download.html) e su GitHub (https://github.com/roli8200/tangenta/releases/latest). Negli esempi seguenti, `0.95` rappresenta il numero di versione; usare il numero del proprio file.

Su ogni sistema, TANGENTA è fornito con tre componenti aggiuntivi che si possono installare oppure tralasciare:

| Componente | Contenuto |
|---|---|
| Modelli | 156 modelli per volantini, biglietti, calendari, lettere e altro, ciascuno in tedesco, inglese, francese e italiano; si installano una o più lingue (vedere [Modelli](12-dateien.md#templates)) |
| Font | 226 famiglie di font gratuite usate dai modelli; in Windows, dopo l'installazione si sceglie quali installare |
| Modelli IA | modelli per «Rimuovi sfondo» e per gli stili di disegno; senza di essi TANGENTA li scarica da Internet al primo utilizzo |

Il trasferimento di stile fa sempre parte del programma.

### Windows 10 e 11

| File | Scopo |
|---|---|
| `TANGENTA-0.95-x64-setup.exe` | Installazione con procedura guidata; scarica i modelli IA durante l'installazione |
| `TANGENTA-0.95-x64-setup-offline.exe` | lo stesso con i modelli IA integrati, senza bisogno di Internet |
| `TANGENTA-0.95-x64.msi` | Distribuzione in rete, ad esempio tramite GPO, Intune o uno script; contiene i modelli IA |

1. Scaricare `TANGENTA-0.95-x64-setup.exe`.
2. Fare doppio clic sul file e seguire la procedura guidata.
3. Al termine il setup apre la selezione dei font forniti. Selezionare i font da installare e fare clic su **Applica** (vedere [Installare i font forniti](06-text.md#dlg-fonts)). È anche possibile chiudere la selezione ed effettuarla in seguito da **Strumenti > Installa caratteri**.
4. Avviare TANGENTA dal menu Start.

Il setup associa a TANGENTA i disegni `.vek` e i modelli `.vte`. Esplora file li mostra entrambi come **miniature** e nel **riquadro di anteprima** (in Esplora file `Alt+P`): così si riconosce un disegno senza aprirlo.

**Lingua dei modelli:** il setup installa i modelli nella lingua di visualizzazione di Windows: tedesco, francese o italiano, con qualsiasi altra lingua inglese. In caso di aggiornamento restano le lingue della versione installata. Altre lingue, o più lingue, si scelgono con `TemplateLang` (setup) o `TEMPLATELANG` (MSI), vedere sotto. I modelli si trovano nella cartella globale dei modelli in `C:\ProgramData\Tangenta\Vorlagen\<lingua>\<categoria>`; TANGENTA mostra i modelli nella lingua dell'interfaccia.

I pacchetti non sono ancora firmati. Se Windows mostra il messaggio «Windows ha protetto il PC», fare clic su **Ulteriori informazioni** e poi su **Esegui comunque**.

Installazione automatica per gli amministratori:

| Operazione | Comando |
|---|---|
| Setup, senza richieste | `TANGENTA-0.95-x64-setup.exe /quiet` |
| Setup con indicazione dell'avanzamento | `TANGENTA-0.95-x64-setup.exe /passive` |
| Cartella di destinazione e collegamento sul desktop | `TANGENTA-0.95-x64-setup.exe /quiet InstallFolder="D:\Programme\TANGENTA" DesktopShortcut=1` |
| Setup senza modelli di disegno né di rimozione dello sfondo | `TANGENTA-0.95-x64-setup.exe /quiet InstallDrawingModels=0 InstallMattingModel=0` |
| Setup solo con determinati font | `TANGENTA-0.95-x64-setup.exe /quiet FONTS=Sans,Serif` |
| Setup con i modelli in tutte le lingue | `TANGENTA-0.95-x64-setup.exe /quiet TemplateLang=All` |
| Rimuovere il setup | `TANGENTA-0.95-x64-setup.exe /uninstall /quiet` |
| MSI, senza richieste | `msiexec /i TANGENTA-0.95-x64.msi /qn` |
| MSI con cartella di destinazione | `msiexec /i TANGENTA-0.95-x64.msi /qn INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| MSI senza modelli IA | `msiexec /i TANGENTA-0.95-x64.msi /qn MODELS=None` |
| MSI solo con determinati font | `msiexec /i TANGENTA-0.95-x64.msi /qn FONTS=Sans,Serif` |
| MSI con modelli francesi e italiani | `msiexec /i TANGENTA-0.95-x64.msi /qn TEMPLATELANG=fr,it` |
| MSI senza modelli | `msiexec /i TANGENTA-0.95-x64.msi /qn TEMPLATELANG=None` |
| MSI con file di log | `msiexec /i TANGENTA-0.95-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Rimuovere l'MSI | `msiexec /x TANGENTA-0.95-x64.msi /qn` |

Valori per **MODELS**: `All` (predefinito), `None`, `Drawing` (modelli di disegno), `Matting` (rimozione dello sfondo) oppure `Drawing,Matting`. Valori per **FONTS** (anche per il setup): `Default` (predefinito per l'installazione silenziosa: tutti, finché sul computer non è mai stata fatta una selezione; in caso di aggiornamento resta la selezione precedente), `All`, `None`, `Ask` (selezione dei font dopo l'installazione; predefinito quando setup o MSI vengono eseguiti con interfaccia) oppure un elenco dei gruppi `Sans`, `Serif`, `Display`, `Script`, `Mono`, `Decorative`, `Historic`. Tutti i file dei font si trovano nella cartella del programma in `fonts`; vengono installati solo quelli scelti, e per tutti gli utenti. TANGENTA salta i font già presenti sul computer. Quando si rimuove TANGENTA, vengono rimossi anche i font che TANGENTA ha installato per tutti gli utenti.

Valori per **TEMPLATELANG** (MSI) o **TemplateLang** (setup):

| Valore | Effetto |
|---|---|
| vuoto (predefinito) | in caso di aggiornamento le lingue della versione installata, altrimenti la lingua di visualizzazione di Windows: `de`, `fr`, `it`, qualsiasi altra lingua `en` |
| `de`, `en`, `fr` o `it` | modelli in questa lingua |
| elenco, ad es. `de,fr` | modelli in queste lingue |
| `All`, `None` | tutte e quattro le lingue oppure nessun modello |

> **Attenzione:** Se l'installazione viene eseguita con l'account di sistema (Intune, Criteri di gruppo), vale la lingua di quest'ultimo, di solito la lingua con cui è stato installato Windows. In questo caso indicare esplicitamente `TEMPLATELANG`. Le lingue scelte sono memorizzate in `HKLM\Software\TANGENTA` sotto `TemplateLanguages`. Un aggiornamento dalla 0.94 (modelli ancora senza cartelle per lingua) sostituisce i vecchi modelli forniti; i file aggiunti dall'IT vengono mantenuti.

### macOS 13 o successivo

Entrambi i file funzionano sui Mac con Apple silicon e con processori Intel:

| File | Scopo |
|---|---|
| `TANGENTA-0.95-macos.pkg` | Programma di installazione; in **Personalizza** si scelgono modelli, font e modelli IA |
| `TANGENTA-0.95-macos.dmg` | solo il programma, da trascinare nella cartella **Applicazioni** |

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
sudo installer -pkg TANGENTA-0.95-macos.pkg -target /
```

Il componente **Modelli** contiene tutte e quattro le lingue; TANGENTA mostra i modelli nella lingua dell'interfaccia. Per una selezione, scrivere i componenti in un file con `installer -showChoiceChangesXML -pkg TANGENTA-0.95-macos.pkg > choices.xml`, modificarlo e installare con `-applyChoiceChangesXML choices.xml`. I font vengono installati in `/Library/Fonts/TANGENTA`, i modelli di documento e i modelli IA in `/Library/Application Support/Tangenta`.

### Debian e Ubuntu

Esiste un pacchetto del programma per ciascuna delle versioni Debian 12, Debian 13, Ubuntu 24.04 e Ubuntu 26.04, più pacchetti aggiuntivi comuni a tutte: i modelli per lingua (`tangenta-templates-de`, `tangenta-templates-en`, `tangenta-templates-fr`, `tangenta-templates-it`), `tangenta-fonts` e `tangenta-models`. Qt 6.10 è incluso nel pacchetto del programma. Mettere i pacchetti in una cartella e installarli in un terminale, ad esempio con i modelli tedeschi:

```sh
sudo apt install ./tangenta_0.95-1~debian13_amd64.deb ./tangenta-templates-de_0.95-1_all.deb \
     ./tangenta-fonts_0.95-1_all.deb ./tangenta-models_0.95-1_all.deb
```

Tralasciare i componenti aggiuntivi non desiderati. Si possono installare più lingue dei modelli una accanto all'altra; TANGENTA mostra i modelli nella lingua dell'interfaccia (altrimenti in inglese). Rimozione: `sudo apt remove tangenta tangenta-templates-de tangenta-fonts tangenta-models`

Fino alla 0.94 esisteva un unico pacchetto `tangenta-templates` con i modelli tedeschi. In caso di aggiornamento (`apt upgrade`), l'omonimo pacchetto di transizione vuoto installa i modelli tedeschi come finora; in seguito lo si può rimuovere.

### Fedora, AlmaLinux, Rocky Linux, RHEL e openSUSE

Esiste un pacchetto del programma per ciascuno dei sistemi Fedora 43 (`fc43`), AlmaLinux, Rocky Linux e RHEL 9 e 10 (`el9`, `el10`), openSUSE Tumbleweed (`suse.tw`) e openSUSE Leap 16 (`suse.lp160`), più gli stessi pacchetti aggiuntivi di Debian (`tangenta-templates-de`, `-en`, `-fr`, `-it`, `tangenta-fonts`, `tangenta-models`):

```sh
sudo dnf install ./tangenta-0.95-1.fc43.x86_64.rpm ./tangenta-templates-de-0.95-1.noarch.rpm \
     ./tangenta-fonts-0.95-1.noarch.rpm ./tangenta-models-0.95-1.noarch.rpm
```

Su openSUSE, usare `sudo zypper install` con gli stessi file. Rimozione: `sudo dnf remove tangenta` oppure `sudo zypper remove tangenta` (e allo stesso modo i pacchetti aggiuntivi).

Da un repository, dnf e zypper scelgono da sé la lingua dei modelli: dnf installa i modelli di ogni lingua il cui pacchetto linguistico (`langpacks-de` ecc.) è presente nel sistema, zypper quelli delle lingue di sistema e in più l'inglese. Un aggiornamento dalla 0.94 mantiene i modelli tedeschi nella loro nuova posizione.

### Altri sistemi Linux (Flatpak)

Per Arch, Mint e tutti gli altri sistemi con Flatpak. Modelli (in tutte e quattro le lingue), font e trasferimento di stile sono inclusi nel pacchetto; i font sono visibili solo a TANGENTA. Esistono due pacchetti; installare l'uno o l'altro:

| File | Contenuto |
|---|---|
| `TANGENTA-0.95-x86_64.flatpak` | scarica gli altri modelli IA da Internet quando servono |
| `TANGENTA-0.95-x86_64-models.flatpak` | con tutti i modelli IA, senza bisogno di Internet |

Durante l'installazione, Flatpak scarica il runtime KDE (Qt 6.10) da Flathub.

```sh
flatpak install --user TANGENTA-0.95-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

Come l'IT imposta una cartella di modelli condivisa su Linux e macOS è descritto in [Cartelle dei modelli](12-dateien.md#template-folders-linux-mac).

> **Suggerimento:** Per verificare che i file scaricati non siano stati alterati, usare il file dei checksum `SHA256SUMS-0.95.txt`: `sha256sum --ignore-missing -c SHA256SUMS-0.95.txt`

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

<!-- Immagine: finestra principale subito dopo il primo avvio -->

Per una panoramica di menu, barre e finestre mobili, vedere il capitolo [L'interfaccia](02-oberflaeche.md).

## Creare un nuovo documento {#dlg-new-document}

Scegliere **File > Nuovo** (`Ctrl+N`). TANGENTA crea un nuovo documento con una pagina A4 in una propria finestra del documento.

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
