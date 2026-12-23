# Ricerca immagini

Con la Ricerca immagini si trovano foto e icone gratuite in diversi archivi online e le si inserisce direttamente nel documento, con autore e licenza nel nome dell'oggetto.

## Ricerca immagini {#dlg-image-search}

Aprire la ricerca con **Inserisci > Immagine dalla ricerca …** oppure **Bitmap > Ricerca immagini …**.

<!-- Image: Image Search with tiles, author and license below the images -->

### Cercare

1. Nel campo di ricerca descrivere il soggetto, non lo scopo. Bastano due o tre parole, ad esempio "armadio rack server". I termini inglesi restituiscono spesso più risultati.
2. Scegliere se si cercano **Foto e icone**, **Solo foto** oppure **Solo icone**.
3. Spuntare gli archivi da interrogare.
4. Fare clic su **Cerca** oppure premere `Enter`. **Carica altro** recupera altri risultati.

Se è spuntato **solo di libero utilizzo**, compaiono solo le immagini che si possono inserire. Senza segno di spunta, la ricerca mostra anche anteprime di Getty, iStock, Adobe Stock e risultati premium: aiutano a trovare un soggetto, ma non si possono inserire.

Dopo una ricerca su più archivi, sotto **Mostra** si può limitare la visualizzazione a singoli archivi; **Tutto** mostra di nuovo tutto. La ricerca stessa non cambia.

### Visualizzare i risultati

- Facendo clic su una tessera, sotto compaiono titolo, archivio, **Autore**, **Licenza**, dimensione e condizioni di licenza, oltre a un collegamento **Pagina presso il fornitore**.
- Un doppio clic apre una vista più grande, vedere sotto.

### Vista grande {#dlg-image-viewer}

Un doppio clic su una tessera apre l'immagine in una finestra propria; l'immagine si adatta alle dimensioni della finestra. Sotto compaiono le stesse indicazioni che sotto le tessere (titolo, archivio, autore, licenza).

| Pulsante | Effetto |
|---|---|
| **◀**, **▶** | risultato precedente o successivo (anche con i tasti freccia sinistra e destra) |
| **Apri nel browser** | mostra la pagina dell'immagine presso il fornitore |
| **Inserisci** | inserisce l'immagine nel documento, come **Inserisci** nella ricerca immagini |
| **Chiudi** | chiude la vista (anche `Esc`) |

### Inserimento e risoluzione

1. Scegliere una tessera.
2. Sotto **Risoluzione** scegliere quale versione viene inserita. L'originale è la migliore, ma anche il file più grande; a seconda dell'archivio sono disponibili livelli più piccoli. Alcune icone sono disponibili come **SVG (vettoriale)**: queste entrano nel documento come curve modificabili.
3. Fare clic su **Inserisci**.

### Crediti nel nome dell'oggetto

TANGENTA scrive i crediti nel nome dell'oggetto inserito, ad esempio "Matterhorn by Max Muster (Wikimedia Commons, CC BY-SA 4.0)". Lo si trova nella Gestione oggetti. Dopo l'inserimento, anche la barra di stato mostra le condizioni di licenza.

> **Attenzione:** Molte licenze libere richiedono l'attribuzione. Riportare i crediti nel lavoro finito come richiesto dalla licenza.

[Video: Ricerca immagini: trovare foto e icone gratuite, configurare le chiavi API](https://www.youtube.com/watch?v=gYRQ35fvKL0)

## Archivi e chiavi

Alcuni archivi funzionano senza chiave; per gli altri si inserisce una chiave API per ciascuno sotto **Strumenti > Opzioni > Globale > Ricerca immagini**. Il pulsante **Chiavi …** nella finestra di ricerca porta direttamente lì. Gli archivi senza chiave sono disattivati nella finestra di ricerca; il suggerimento a comparsa indica dove ottenere la chiave.

| Archivio | Chiave | Nota |
|---|---|---|
| **Wikimedia Commons** | non necessaria | immagini libere, di solito con obbligo di attribuzione |
| **Openverse** | non necessaria | raccoglie immagini libere da molti archivi, tra cui Flickr; senza chiave 20 ricerche al minuto, 200 al giorno |
| **Icons8** | facoltativa | senza chiave solo PNG piccoli (100 pixel) con collegamento obbligatorio a icons8.com; con chiave (developers.icons8.com) come SVG |
| **Flaticon** | chiave Magnific | funziona tramite l'interfaccia di Magnific; icone gratuite come SVG con attribuzione |
| **Magnific (in precedenza Freepik)** | magnific.com/developers/dashboard | il catalogo più grande; l'interfaccia viene fatturata separatamente dall'abbonamento |
| **Pixabay** | nel proprio account Pixabay sotto "Documentation → API" | |
| **Unsplash** | "Access Key" di un'applicazione da unsplash.com/oauth/applications | |
| **Pexels** | pexels.com/api | |
| **Adobe Stock** | Adobe Developer Console | solo anteprime con filigrana |
| **Getty Images** | developers.gettyimages.com | solo anteprime con filigrana |
| **iStock** | chiave separata, stessa interfaccia di Getty | solo anteprime con filigrana |

Accanto a ogni campo chiave, **Prova** verifica la chiave con una piccola ricerca di prova, senza scaricare nulla. Campi vuoti significano: l'archivio non viene interrogato. Le chiavi restano in locale nelle impostazioni e sono nascoste anche durante la digitazione.

> **Suggerimento:** Anche l'[Assistente IA](09-ki.md#docker-ai) usa la Ricerca immagini quando gli si chiede una foto.
