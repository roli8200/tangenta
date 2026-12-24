# Opzioni nel dettaglio

Questo capitolo descrive ogni pagina della finestra di dialogo Opzioni: tutti i campi, il loro effetto e i valori predefiniti. Una breve panoramica della finestra di dialogo si trova in [La finestra di dialogo Opzioni](13-anpassen.md#dlg-options).

- Aprire **Strumenti > Opzioni …** (`Ctrl+J`). Alcuni punti del programma aprono le opzioni direttamente sulla pagina corrispondente, ad esempio **Visualizza > Aggancia a > Impostazioni …**.
- In «Semplice» le opzioni si aprono con l'ingranaggio all'estrema destra della barra superiore o con **Finestra > Opzioni …** (vedere [La barra superiore](21-einfach.md#simple-topbar)).
- In alto a sinistra c'è il campo **Cerca nelle opzioni** (`Ctrl+F` vi porta il cursore). Digitare una o più parole, ad esempio «griglia» o «ridimensiona»: l'albero mostra solo le pagine in cui compaiono tutte le parole (in titoli, etichette, elenchi di scelta e descrizioni comando). Maiuscole e minuscole non contano, e nemmeno le vocali con la dieresi («groesse», «grosse» e «Grösse» trovano lo stesso). Sotto il campo compare il numero di pagine oppure «Nessun risultato». I campi corrispondenti nella pagina sono evidenziati a colori. `Invio` salta alla pagina successiva trovata, `Esc` svuota prima il campo e chiude la finestra solo quando il campo è vuoto.
- A sinistra si trova l'albero con le aree **Area di lavoro**, **Documento** e **Globale**, a destra la pagina selezionata. Una voce senza pagina propria (ad esempio **Testo** o **Casella degli strumenti**) mostra la sua prima sottopagina.
- `F1`, il pulsante «?» in alto a destra e **Guida** in basso aprono la guida alla sezione della pagina visualizzata in quel momento.
- Le modifiche hanno effetto solo con **OK**; **Annulla** le scarta. Fanno eccezione i pulsanti che eseguono direttamente un'azione, come **Aggiungi cornice pagina** o i pulsanti per le barre degli strumenti personalizzate.
- I campi in grigio appartengono a funzioni che TANGENTA non ha ancora; la loro descrizione comando dice «In arrivo in una versione successiva di TANGENTA». Nelle tabelle sono indicati con «(ancora senza funzione)», così come i pochi campi utilizzabili che non hanno ancora alcun effetto.
- La colonna «Predefinito» indica il valore dopo una nuova installazione o in un nuovo documento.

## Area di lavoro

Queste impostazioni valgono per il proprio lavoro con TANGENTA, indipendentemente dal documento. Vengono salvate per il proprio utente.

### Generale {#opt-ws-general}

Qui si stabilisce come si avvia TANGENTA, quanti passaggi può annullare e che aspetto ha l'interfaccia.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Avvio** (gruppo) | | |
| **All'avvio di TANGENTA:** | **Schermata di benvenuto** e **Niente**: pagina iniziale senza documento (Nuovo, Apri, file aperti di recente); **Nuovo documento**: un documento vuoto; **Nuovo documento da modello**: la finestra di dialogo dei modelli; **Apri documento**: la finestra di dialogo per aprire un file; **Apri l'ultimo documento modificato**: l'ultimo file usato, se esiste ancora | Nuovo documento |
| **Mostra la finestra di dialogo 'Nuovo documento'** | **File > Nuovo** mostra la finestra di dialogo «Crea nuovo documento» con formato e numero di pagine, e così anche all'avvio con «Nuovo documento»; se disattivato viene creato subito un documento A4 con una pagina | disattivato |
| **Cerca nuove versioni all'avvio** | dopo l'avvio interroga GitHub (`api.github.com`) sull'ultima release e segnala una versione più recente; viene inviata solo la versione del programma | la scelta fatta nel setup; senza di essa disattivato finché non si risponde alla domanda posta una volta dopo il primo avvio |
| **Prospettiva** (gruppo) | | |
| **Prospettiva all’avvio:** | **Semplice**, **Avanzato** oppure **Ultima usata**: in quale prospettiva si avvia TANGENTA. Se un utente non ne ha mai usata una, con «Ultima usata» vale l'impostazione predefinita del computer, altrimenti «Avanzato». | Ultima usata |
| **Chiedi la prospettiva quando si crea o si apre un documento** | con Nuovo, Apri e i modelli chiede se si vuole lavorare in «Semplice» o in «Avanzato»; riattiva la domanda dopo che si è scelto «Non chiedere più» | attivato (l'IT può impostarlo per tutti gli utenti) |
| **Livelli di annullamento** (gruppo) | | |
| **Normale:** | quanti passaggi può annullare **Modifica > Annulla** (1–99999) | 150 |
| **Effetti bitmap:** | (ancora senza funzione) | 2 |
| **Interfaccia utente** (gruppo) | | |
| **Lingua (Language):** | **Come il sistema**, Deutsch, English, Français, Italiano, Español, Português o 简体中文; la stessa scelta di **Visualizza > Lingua**. La lingua ha effetto dal successivo avvio. | Come il sistema |
| **Schema colori:** | **Come il sistema**, **Chiaro** o **Scuro**; cambia subito con **OK**, senza riavvio | Chiaro |
| **Centra le finestre di dialogo alla visualizzazione** | attivato: le finestre di dialogo si aprono centrate sulla finestra principale; disattivato: ogni finestra di dialogo si apre dove l'avete spostata l'ultima volta | attivato |
| **Mostra titoli nelle finestre mobili flottanti** | (ancora senza funzione) | attivato |
| **Esegui automaticamente i menu a comparsa con una sola voce** | (ancora senza funzione) | disattivato |
| **Attiva i suoni** | (ancora senza funzione) | attivato |

Per saperne di più: [Il primo avvio](01-erste-schritte.md#first-start), [Creare un nuovo documento](01-erste-schritte.md#dlg-new-document), [Due modi di lavorare: Semplice e Avanzato](21-einfach.md#simple-perspectives), [Schema colori: chiaro o scuro](13-anpassen.md#color-scheme).

### Visualizzazione {#opt-ws-display}

Impostazioni per la visualizzazione sullo schermo e per la rotellina del mouse.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Prova colori come impostazione predefinita** | (ancora senza funzione) | disattivato |
| **Altri controlli** (gruppo) | | |
| **Aggiornamento interrompibile** | (ancora senza funzione) | attivato |
| **Aggiornamento manuale** | (ancora senza funzione) | disattivato |
| **Usa immagine fuori schermo** | (ancora senza funzione) | attivato |
| **Scorrimento automatico** | (ancora senza funzione) | attivato |
| **Mostra descrizioni comandi** | mostra le descrizioni comandi (tooltip) quando il mouse si trova sopra un pulsante o un campo; se disattivato non ne compare nessuna | attivato |
| **Mostra tracciamento nodi** | (ancora senza funzione) | disattivato |
| **Mostra riempimenti PostScript nella visualizzazione avanzata** | (ancora senza funzione) | attivato |
| **Bitmap con antialias nella visualizzazione Avanzata** | (ancora senza funzione) | attivato |
| **Nascondi riquadro di delimitazione per gli strumenti curva** | (ancora senza funzione) | disattivato |
| **Evidenzia il contorno degli oggetti selezionati** | (ancora senza funzione) | disattivato |
| **Anteprima a schermo intero** (gruppo) | | |
| **Visualizzazione Bozza** / **Visualizzazione Avanzata** | (ancora senza funzione) | Visualizzazione Avanzata |
| **Mostra bordo pagina** | disegna sullo schermo una cornice attorno alla pagina; è la stessa impostazione di **Documento > Dimensioni pagina** e appartiene al documento | attivato |
| **Passaggi sfumatura in anteprima:** | (ancora senza funzione) | 256 |
| **Azione predefinita della rotellina del mouse:** | **Zoom**: la rotellina ingrandisce o riduce attorno alla posizione del mouse; **Scorrimento**: la rotellina scorre la vista in verticale. Con `Ctrl` la rotellina scorre sempre in orizzontale, con `Shift` in verticale. | Zoom |

Per saperne di più: [L'interfaccia](02-oberflaeche.md) e [Zoom/Panoramica](#opt-tool-zoom).

### Modifica {#opt-ws-edit}

Impostazioni generali per la modifica degli oggetti.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Generale** (gruppo) | | |
| **Angolo di vincolo:** | passo con cui l'angolo scatta quando si ruota o si inclina con lo strumento Puntatore tenendo premuto il tasto di vincolo (classico `Ctrl`, vedere [Strumento Puntatore](#opt-tool-pick)); lo stesso vale quando si trascinano riempimenti ed effetti interattivi con `Ctrl` (1–90 gradi) | 15,0 gradi |
| **Precisione di disegno:** | (ancora senza funzione; la barra di stato mostra le coordinate con 3 decimali) | 3 decimali |
| **Dimensione min. facette estrusione:** | (ancora senza funzione) | 1,00 mm |
| **Dimensione nodi:** | **Piccola**, **Media** o **Grande** (ancora senza funzione) | Piccola |
| **Salva la dimensione delle facette con il documento** | (ancora senza funzione) | disattivato |
| **Doppio clic per modificare le bitmap** | attivato: un doppio clic su un'immagine apre l'[Editor regolazione immagine](08-bitmaps.md#dlg-image-adjust); disattivato: il doppio clic seleziona soltanto | attivato |
| **Mostra la direzione della curva durante la modifica** | (ancora senza funzione) | attivato |
| **Cornice SuperClip** (gruppo) | | |
| **Centra automaticamente il nuovo contenuto della cornice SuperClip:** | cosa succede agli oggetti che si inseriscono in una cornice SuperClip: **Quando il contenuto è completamente fuori dalla cornice** – solo allora vengono spostati al centro della cornice; **Sempre** – sempre al centro; **Mai** – il contenuto mantiene la sua posizione | Quando il contenuto è completamente fuori dalla cornice |

Per saperne di più: SuperClip nel capitolo [Effetti](07-effekte.md).

### Aggancia agli oggetti {#opt-ws-snap}

Come i punti si agganciano ad altri oggetti e alla pagina durante il disegno, lo spostamento e il ridimensionamento. **Visualizza > Aggancia a > Impostazioni …** apre direttamente questa pagina.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Attiva aggancio agli oggetti (Alt+Z)** | attiva o disattiva l'aggancio agli oggetti, come **Visualizza > Aggancia a > Oggetti** (`Alt+Z`) | attivato |
| **Raggio di aggancio:** | area di cattura in pixel dello schermo (1–50): un punto deve avvicinarsi fino a questa distanza per agganciarsi | 10 pixel |
| **Mostra indicatori di posizione di aggancio** | mostra un piccolo quadrato nel punto di aggancio | attivato |
| **Suggerimento a schermo** | scrive accanto al punto di aggancio a che cosa si aggancia il punto | attivato |
| **Aggancia alla pagina** | aggancio alla pagina, come **Visualizza > Aggancia a > Pagina** | disattivato |
| Elenco dei tipi di aggancio | le caselle di spunta stabiliscono a che cosa si agganciano i punti. Si possono attivare e disattivare **Nodo**, **Bordo** e **Centro**. **Intersezione**, **Punto medio**, **Quadrante**, **Tangente** e **Perpendicolare** sono in grigio (ancora senza funzione). **Linea di base del testo** è in grigio, ma funziona: quando si sposta un testo, inizio e fine delle sue linee di base si agganciano. | tutti attivati |
| **Seleziona tutto** / **Deseleziona tutto** | attiva o disattiva tutte le caselle di spunta dell'elenco | |

Per saperne di più: [Aggancio](04-objekte.md#snapping).

### Linee guida dinamiche {#opt-ws-dynamic-guides}

Le linee guida dinamiche sono linee guida temporanee che, durante il disegno e lo spostamento, si formano con angoli fissi a partire dai nodi e dai centri di altri oggetti.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Attiva linee guida dinamiche (Alt+Maiusc+D)** | attivate o disattivate, come **Visualizza > Aggancia a > Linee guida dinamiche** | disattivato |
| **Aggancia ai segni di graduazione** | lungo una linea guida dinamica il punto si aggancia a passi di **Spaziatura dei segni:** | attivato |
| **Suggerimento angolo** | l'indicazione nel punto di aggancio riporta l'angolo della linea guida | attivato |
| **Spaziatura dei segni:** | passo lungo la linea guida (0,1–100 mm) | 2,5 mm |
| **Suggerimento distanza** | l'indicazione riporta la distanza dal punto di partenza in mm | attivato |
| Elenco degli angoli | le caselle di spunta stabiliscono con quali angoli si formano le linee guida: 0°, 30°, 45°, 60°, 90°, 120°, 135°, 150° | 0°, 45°, 90°, 135° |
| **Estendi lungo il segmento** | (ancora senza funzione) | attivato |

Per saperne di più: [Aggancio](04-objekte.md#snapping), [Linee guida](11-seiten-ebenen.md#guides).

### Linee guida di allineamento {#opt-ws-alignment-guides}

Le linee guida di allineamento compaiono durante lo spostamento non appena i bordi o i centri dell'oggetto trascinato sono allineati con quelli di altri oggetti.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Linee guida di allineamento attive (Alt+Maiusc+A)** | attivate o disattivate, come **Visualizza > Aggancia a > Linee guida di allineamento** | disattivato |
| **Colore:** | colore delle linee; un clic apre la scelta del colore | Magenta (#ff00ff) |
| **Mostra linee guida di allineamento per:** | **Riquadro di delimitazione di un gruppo**: un gruppo conta come un tutt'uno; **Singoli oggetti di un gruppo**: ogni oggetto di un gruppo fornisce linee proprie | Riquadro di delimitazione di un gruppo |
| **Allineamento bordo-centro** | anche i centri degli oggetti forniscono linee, non solo i loro bordi | attivato |
| **Usa i margini come linee guida di allineamento** | linee aggiuntive alla distanza **Margine:** all'esterno dei bordi degli oggetti | disattivato |
| **Margine:** | distanza di queste linee di margine dai bordi degli oggetti (0–100 mm) | 5,0 mm |
| **Mostra per:** | **Solo margini**: solo le linee di margine; **Margini e oggetto**: linee di margine e bordi degli oggetti | Margini e oggetto |
| **Mostra distanze uguali** | durante lo spostamento e il ridimensionamento mostra le distanze uguali dagli oggetti vicini con la loro misura e vi aggancia l'oggetto; durante lo spostamento anche al centro della pagina. Vale indipendentemente dall'interruttore **Linee guida di allineamento attive**, in entrambe le prospettive. | attivato |

Per saperne di più: [Aggancio](04-objekte.md#snapping).

### Avvisi {#opt-ws-warnings}

Prevista per attivare e disattivare singoli messaggi di avviso. L'elenco è in grigio.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Mostra avvisi per:** (elenco con caselle di spunta) | voci: Applicazione della trasparenza a un colore spot, Riempimento a motivo non in modalità RGB, Bitmap in bicromia, Applicazione di effetti lente, Distorsione troppo complessa, Maschera morbida, Effetti su testo con grafica, Incollare e importare testo, Importazione di pagine affiancate, Il formato di file di destinazione supporta solo pagine singole, Modifica di linee guida esistenti (ancora senza funzione) | tutti attivati |

### Script {#opt-ws-scripts}

La pagina ha il titolo «Script (JavaScript)» e stabilisce dove si trovano i propri script e per quanto tempo uno script può restare in esecuzione.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Cartella script:** | cartella con i propri script. Vuoto = cartella `Skripte` nella cartella dei dati del programma; il percorso esatto è indicato sotto il campo. | vuoto |
| **Interrompi lo script dopo:** | limite di tempo per un'esecuzione di script (1–3600 secondi) | 30 secondi |

Gli script sono in JavaScript (ECMAScript 7) e agiscono sul documento tramite l'oggetto `tg`. Ogni esecuzione è un passaggio di annullamento; in caso di errore il documento resta invariato. Gli script non hanno accesso a file o rete. Per saperne di più: [Finestra mobile Script](14-skripte.md#docker-script).

### Salvataggio {#opt-ws-save}

Backup automatico e copia di backup al salvataggio.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Backup automatico** (gruppo) | | |
| **Esegui backup automatico** | salva regolarmente i documenti modificati come `AutoBackup_of_<Name>.vek` | attivato |
| **ogni (minuti):** | intervallo tra i backup: 1, 2, 5, 10, 15, 20, 30, 45 o 60 minuti | 20 |
| **Cartella predefinita:** | dove finiscono i backup: **Cartella temporanea dell'utente** o **Cartella specifica** (dal campo **Cartella:**); se questa cartella non esiste, TANGENTA usa la cartella temporanea | Cartella temporanea dell'utente |
| **Cartella:** | cartella per **Cartella specifica** | vuoto |
| **Sfoglia …** | sceglie la cartella e imposta **Cartella predefinita:** su **Cartella specifica** | |
| **Salvataggio del testo in una versione precedente** (gruppo) | | |
| **Mantieni l'aspetto del testo** / **Mantieni il testo modificabile** | (ancora senza funzione) | Mantieni l'aspetto del testo |
| **Chiedi prima di salvare** | (ancora senza funzione) | attivato |
| **Crea copia di backup al salvataggio** | prima di sovrascrivere, colloca la versione precedente come `Backup_of_<Dateiname>` nella stessa cartella | attivato |

Per saperne di più: sezione «Copie di backup» nel capitolo [Primi passi](01-erste-schritte.md).

### SuperTrace {#opt-ws-supertrace}

Impostazioni per la vettorizzazione delle immagini.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Ricalco rapido:** | tipo di immagine per **Bitmap > Ricalco rapido** (senza finestra di dialogo): **Ultimo utilizzato** usa il tipo di immagine scelto per ultimo nella finestra di dialogo SuperTrace (inizialmente Logo); in modo fisso si possono scegliere **Disegno al tratto**, **Logo**, **Logo dettagliato**, **Clipart**, **Immagine di bassa qualità** e **Immagine di alta qualità** | Ultimo utilizzato |
| **Prestazioni (prestazioni migliori … qualità superiore):** | cursore 0–100: prima della vettorizzazione TANGENTA riduce l'immagine in modo che il suo lato più lungo misuri al massimo da 400 (cursore tutto a sinistra) a 1600 pixel (tutto a destra). A sinistra è più veloce, a destra più preciso. Vale per il Ricalco rapido e per la finestra di dialogo SuperTrace. | 50 |
| **Unione dei colori:** | quale colore produce **Unisci** nella scheda **Colori** della finestra di dialogo SuperTrace: **Unione dei colori media** (media dei colori, ponderata per numero di pixel) oppure **Unisci con il primo colore selezionato** | Unione dei colori media |

Per saperne di più: [SuperTrace e Ricalco rapido](08-bitmaps.md#dlg-trace), [Vettorizzare un logo o uno schizzo](18-ablaeufe.md#workflow-trace).

### Plug-in {#opt-ws-plugins}

Prevista per le cartelle con le estensioni. L'intera pagina è in grigio.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Cartella plug-in:** (elenco) | (ancora senza funzione) | vuoto |
| **Aggiungi …** / **Rimuovi** | (ancora senza funzione) | |

### Testo > Cornici testo paragrafo {#opt-text-frames}

Come appaiono sullo schermo le cornici di testo paragrafo.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Mostra il collegamento delle cornici di testo** | nelle cornici di testo paragrafo collegate mostra il collegamento da una cornice all'altra | attivato |
| **Mostra le cornici di testo** | mostra tratteggiata la cornice del testo paragrafo, solo sullo schermo; in rosso se il testo non entra nella (ultima) cornice | attivato |
| **Espandi e riduci le cornici di testo paragrafo per adattare il testo** | (ancora senza funzione) | disattivato |
| **Durante la modifica, applica la formattazione delle cornici di testo a:** | **tutte le cornici collegate**, **solo le cornici selezionate** o **cornici selezionate e successive** (ancora senza funzione) | cornici selezionate e successive |
| **Rendi compatibili con il web tutte le nuove cornici di testo paragrafo** | (ancora senza funzione) | disattivato |

Per saperne di più: testo paragrafo nel capitolo [Testo](06-text.md).

### Testo > Caratteri {#opt-text-fonts}

Quali font mostra l'elenco dei font e in che modo.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Contenuto dell'elenco caratteri** (gruppo) | | |
| **Mostra caratteri TrueType** | l'elenco contiene i font vettoriali scalabili (TrueType e OpenType) | attivato |
| **Mostra simboli TrueType** | l'elenco contiene anche i font di simboli | attivato |
| **Mostra caratteri Type 1** | (ancora senza funzione) | attivato |
| **Mostra simboli Type 1** | (ancora senza funzione) | attivato |
| **Mostra solo i caratteri del documento** | l'elenco mostra solo i font già presenti nei testi e nelle tabelle del documento | disattivato |
| **Menu a comparsa con esempio del font accanto all'elenco dei font** | (ancora senza funzione) | disattivato |
| **Menu a comparsa con gli stili di carattere disponibili** | (ancora senza funzione) | attivato |
| **Usa il font per visualizzare il nome del font** | l'elenco mostra ogni nome di font nel font stesso | attivato |
| **Numero di caratteri usati di recente:** | questo numero di font usati di recente compare in cima all'elenco (0–20) | 5 |
| **Corrispondenza caratteri:** | **Non usare il catalogo caratteri** o **Usa il catalogo caratteri all'apertura** (ancora senza funzione) | Usa il catalogo caratteri all'apertura |
| **Corrispondenza caratteri PANOSE …** | (ancora senza funzione) | |

> **Suggerimento:** Se il documento è collegato a un CI che non consente caratteri esterni al CI, l'elenco mostra solo i caratteri del CI, indipendentemente da queste impostazioni (vedere [Blocchi e regole](17-ci-projekte.md#ci-rules)).

### Testo > Controllo ortografico {#opt-text-spelling}

Come TANGENTA mostra gli errori di ortografia e propone le correzioni.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Esegui il controllo ortografico automatico** | durante la modifica sottolinea in rosso le parole sconosciute | attivato |
| **Visibilità degli errori:** | **Mostra gli errori in tutte le cornici di testo**: anche negli altri testi; **Mostra gli errori solo nella cornice di testo selezionata**: solo nel testo che si sta modificando | Mostra gli errori solo nella cornice di testo selezionata |
| **Mostra (suggerimenti ortografici):** | numero massimo di suggerimenti nel menu contestuale e nella finestra di dialogo Controllo ortografico (1–50) | 10 |
| **Aggiungi le correzioni alla Correzione rapida** | se si sceglie un suggerimento nel menu contestuale, la correzione viene aggiunta come voce `sbagliato=corretto` al **Testo sostitutivo:** della Correzione rapida | disattivato |
| **Mostra errori ignorati** | le parole saltate con **Ignora tutto** restano sottolineate in grigio | attivato |

Il dizionario dipende dalla lingua impostata in [Testo > Correzione rapida](#opt-text-quickcorrect). Un clic destro su una parola sottolineata in rosso mostra dei suggerimenti; **Testo > Controllo ortografico …** (`Ctrl+F12`) controlla l'intero documento. Per saperne di più: [Controllare l'ortografia](06-text.md#dlg-spell).

### Testo > Correzione rapida {#opt-text-quickcorrect}

La Correzione rapida corregge il testo durante la digitazione.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Maiuscola all'inizio delle frasi** | rende maiuscola la prima lettera dopo la fine di una frase | disattivato |
| **Correggi due maiuscole consecutive a inizio parola** | «TAngenta» diventa «Tangenta» | attivato |
| **Iniziale maiuscola per i nomi dei giorni** | i nomi dei giorni della settimana iniziano con la maiuscola | attivato |
| **Crea automaticamente i collegamenti ipertestuali** | durante la digitazione trasforma in [link](04-objekte.md#links) gli indirizzi web (`www.…`, `https://…`) e gli indirizzi e-mail, non appena segue uno spazio o la fine del paragrafo | attivato |
| **Lingua:** | **Tedesco (Svizzera)**, **Tedesco (Germania)**, **Inglese** o **Francese**; determina anche il dizionario del controllo ortografico | Tedesco (Svizzera) |
| **Sostituisci le virgolette dritte con virgolette tipografiche** | durante la digitazione sostituisce le virgolette dritte con i caratteri dei quattro campi sottostanti | attivato |
| **Usa virgolette dritte dopo i numeri** | lascia dritte le virgolette subito dopo le cifre (segni di pollice e di minuto) | attivato |
| **Singole: apertura** | carattere per la virgoletta singola di apertura | ‹ |
| **Singole: chiusura** | carattere per la virgoletta singola di chiusura | › |
| **Doppie: apertura** | carattere per la virgoletta doppia di apertura | « |
| **Doppie: chiusura** | carattere per la virgoletta doppia di chiusura | » |
| **Sostituisci il testo durante la digitazione** | durante la digitazione sostituisce le abbreviazioni secondo l'elenco **Testo sostitutivo:** | attivato |
| **Testo sostitutivo:** | voci nella forma `vecchio=nuovo`, separate da punto e virgola o da a capo, ad es. `eg=e.g.;br=Best regards` | vuoto |

Per saperne di più: Correzione rapida nel capitolo [Testo](06-text.md).

### Casella degli strumenti > Quota {#opt-tool-dimension}

Valori predefiniti per il testo di quota delle nuove quote.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Stile:** | **Decimale** o **Frazionario** | Decimale |
| **Precisione:** | decimali del testo di quota: `0`, `0.0`, `0.00` o `0.000` | 0.00 |
| **Unità:** | unità del testo di quota: mm, cm, m, in, pt, px, pc, km o ft | mm |
| **Prefisso:** | testo prima del valore di quota | vuoto |
| **Suffisso:** | testo dopo il valore di quota | vuoto |

Font e contorno della quota derivano dai valori predefiniti per il testo artistico e per i contorni. Anche la scala del disegno in **Documento > Righelli** vale per il testo di quota. Per saperne di più: [Quota](03-werkzeuge.md#tool-dimension), [Righelli](11-seiten-ebenen.md#rulers).

### Casella degli strumenti > Riconoscimento forme {#opt-tool-shape-recognition}

Impostazione per il disegno intelligente (`Shift+S`).

| Campo | Effetto | Predefinito |
|---|---|---|
| **Ritardo:** | cursore 0,10–10,00 secondi: per questo tempo dopo il rilascio si può continuare a disegnare prima che la forma venga riconosciuta | 1,00 secondo |

Per saperne di più: disegno intelligente in [Disegnare curve](03-werkzeuge.md#tool-curve).

### Casella degli strumenti > Mano libera/Bézier {#opt-tool-freehand}

Come un tratto a mano libera diventa una curva. I valori in pixel sono pixel dello schermo.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Smussatura a mano libera:** | cursore 0–100: quanto viene levigato il tratto; una levigatura maggiore produce meno nodi | 50 |
| **Soglia angolo:** | da quale piegatura in poi resta un angolo (1–10 pixel); valori minori producono più angoli | 5 pixel |
| **Soglia linea retta:** | di quanto la curva può scostarsi dal tratto disegnato (1–10 pixel) | 5 pixel |
| **Unione automatica:** | se un tratto termina così vicino al suo inizio o, quando si prosegue una curva, all'altra estremità di questa, la curva viene chiusa (0–20 pixel) | 5 pixel |

Per saperne di più: [Disegnare curve](03-werkzeuge.md#tool-curve).

### Casella degli strumenti > Strumento Puntatore {#opt-tool-pick}

Comportamento dello strumento Puntatore.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Cursore a croce** | mostra nella posizione del mouse un cursore a croce punteggiato su tutta l'area di disegno | disattivato |
| **Considera tutti gli oggetti come riempiti** | un clic all'interno seleziona anche gli oggetti senza riempimento | attivato |
| **Spostamento e trasformazione** (gruppo) | | |
| **Ridisegna oggetti complessi** | durante il trascinamento, trascorso il **Ritardo:**, compare l'oggetto stesso nella nuova posizione; prima e senza questa opzione solo un contorno blu | attivato |
| **Ritardo:** | tempo di attesa a questo scopo (0–10 secondi) | 0,5 secondi |
| **Tasti Ctrl e Maiusc** (gruppo) | | |
| **Classico: Ctrl = vincolo, Maiusc = modifica dal centro** | `Ctrl` vincola (spostamento solo orizzontale o verticale, angoli a passi dell'[Angolo di vincolo](#opt-ws-edit)), `Shift` modifica dal centro; `Ctrl`+clic seleziona un oggetto all'interno di un gruppo | selezionata |
| **Standard Windows: Ctrl = duplica/mantieni originale, Maiusc = vincolo** | `Ctrl` al rilascio deposita una copia e lascia l'originale al suo posto, `Shift` vincola, `Alt` modifica dal centro | |

Per saperne di più: [Puntatore](03-werkzeuge.md#tool-pick).

### Casella degli strumenti > Strumento Ellisse {#opt-tool-ellipse}

Valori predefiniti per le nuove ellissi. La barra delle proprietà imposta gli stessi valori con lo strumento Ellisse.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Ellisse** / **Torta** / **Arco** | tipo della nuova ellisse: ellisse chiusa, settore circolare o arco aperto | Ellisse |
| **Angolo iniziale:** | inizio di settore e arco (da −360 a 360 gradi) | 0,0 gradi |
| **Angolo finale:** | fine di settore e arco (da −360 a 360 gradi) | 270,0 gradi |
| **Senso antiorario** / **Senso orario** | direzione dall'angolo iniziale a quello finale | Senso antiorario |

Per saperne di più: [Ellisse](03-werkzeuge.md#tool-ellipse).

### Casella degli strumenti > Strumento Gomma {#opt-tool-eraser}

Valori predefiniti per lo strumento Gomma.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Spessore:** | larghezza della punta della gomma (0,01–100 mm) | 1,00 mm |
| **Riduci automaticamente i nodi degli oggetti risultanti** | i bordi degli oggetti cancellati ricevono meno nodi; se disattivato seguono più fedelmente la traccia | attivato |

Per saperne di più: [Ritaglia, Coltello, Gomma](03-werkzeuge.md#tool-crop).

### Casella degli strumenti > Strumento Rettangolo {#opt-tool-rectangle}

Valori predefiniti per i nuovi rettangoli.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Tipo di angolo:** | **Arrotondato**, **Smerlato** o **Smussato** | Arrotondato |
| **Angoli del rettangolo:** | raggio per tutti e quattro gli angoli (0–1000 mm) | 0,0 mm |
| **Ridimensiona gli angoli** | se si modificano le dimensioni di un rettangolo, gli angoli crescono o si riducono con esso; se disattivato mantengono il loro raggio. Vale per tutti i rettangoli. | attivato |

Per saperne di più: [Rettangolo](03-werkzeuge.md#tool-rectangle).

### Casella degli strumenti > Strumento Tabella {#opt-tool-table}

Valori predefiniti per le nuove tabelle e per il tasto Tab nelle tabelle.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Righe:** | righe di una nuova tabella (1–99) | 3 |
| **Colonne:** | colonne di una nuova tabella (1–99) | 4 |
| **Durante la modifica di una tabella, il tasto Tab consente di:** | **Inserire un carattere di tabulazione nel testo** o **Passare alla cella successiva** | Passare alla cella successiva |
| **Ordine di tabulazione:** | **Da sinistra a destra, dall'alto in basso** o **Da destra a sinistra, dall'alto in basso** | Da sinistra a destra, dall'alto in basso |

Per saperne di più: [Tabella](03-werkzeuge.md#tool-table).

### Casella degli strumenti > Strumento Connettore {#opt-tool-connector}

Valori predefiniti per i connettori.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Usa i punti di ancoraggio geometrici come punti di aggancio** | le estremità di un connettore si agganciano non solo agli angoli, ai punti medi dei lati e al centro di un oggetto, ma anche ai suoi nodi | attivato |
| **Distanza delle linee dagli oggetti:** | distanza della linea dagli oggetti collegati nei nuovi connettori (0–100 mm); modificabile singolarmente nella barra delle proprietà | 8,0 mm |

Per saperne di più: [Connettore](03-werkzeuge.md#tool-connector).

### Casella degli strumenti > Riempimento a maglia {#opt-tool-mesh}

Valore predefinito per la griglia che si crea quando si fa clic in un oggetto con lo strumento Riempimento a maglia.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Numero di colonne:** | colonne della griglia (1–50) | 2 |
| **Numero di righe:** | righe della griglia (1–50) | 2 |

Per saperne di più: [Riempimento a maglia](03-werkzeuge.md#tool-mesh).

### Casella degli strumenti > Coltello {#opt-tool-knife}

Che cosa succede alle parti tagliate dal coltello.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Mantieni come un unico oggetto** | le due parti restano un unico oggetto (una curva); se disattivato si creano due oggetti | disattivato |
| **Chiudi automaticamente l'oggetto** | le parti diventano superfici chiuse; se disattivato restano curve aperte senza bordo di taglio | attivato |

Per saperne di più: [Ritaglia, Coltello, Gomma](03-werkzeuge.md#tool-crop).

### Casella degli strumenti > Carta millimetrata {#opt-tool-graph-paper}

Valore predefinito per lo strumento Carta millimetrata, che crea un gruppo di rettangoli di uguali dimensioni.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Numero di celle (larghezza):** | celle affiancate (1–99) | 4 |
| **Numero di celle (altezza):** | celle una sotto l'altra (1–99) | 3 |

Per saperne di più: [Poligono, Stella, Spirale, Carta millimetrata](03-werkzeuge.md#tool-polygon).

### Casella degli strumenti > Spirale {#opt-tool-spiral}

Valori predefiniti per le nuove spirali; la barra delle proprietà imposta gli stessi valori.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Simmetrica** / **Logaritmica** | **Simmetrica**: spire di uguale ampiezza; **Logaritmica**: le spire si allargano verso l'esterno | Simmetrica |
| **Numero di giri:** | spire della spirale (1–100) | 4 |
| **Espansione:** | cursore 1–100, solo per le spirali logaritmiche: più il valore è alto, più rapidamente si allargano le spire | 100 |

Per saperne di più: [Poligono, Stella, Spirale, Carta millimetrata](03-werkzeuge.md#tool-polygon).

### Casella degli strumenti > Quota angolare {#opt-tool-angular-dimension}

Valori predefiniti per il testo di quota delle nuove quote angolari.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Precisione:** | decimali: `0`, `0.0`, `0.00` o `0.000` | 0.00 |
| **Unità:** | **°** (gradi), **Radianti** o **Gradi centesimali** | ° |
| **Prefisso:** | testo prima del valore di quota | vuoto |
| **Suffisso:** | testo dopo il valore di quota | vuoto |

Font e contorno derivano, come per la [Quota](#opt-tool-dimension), dai valori predefiniti per il testo artistico e per i contorni. Per saperne di più: [Quota](03-werkzeuge.md#tool-dimension).

### Casella degli strumenti > Zoom/Panoramica {#opt-tool-zoom}

Pulsante destro del mouse, livello di zoom 100 % e rotellina del mouse.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Pulsante destro del mouse per lo strumento Zoom:** | clic destro con lo strumento Zoom: **Riduci** (metà dell'ingrandimento) o **Menu contestuale** | Riduci |
| **Tasto destro del mouse per lo strumento 'Panoramica':** | lo stesso per lo strumento Panoramica: **Riduci** o **Menu contestuale** | Riduci |
| **Zoom relativo a 1:1** | 100 % mostra la pagina a grandezza reale, calcolata in base alla densità di pixel dello schermo; se disattivato 100 % corrisponde a una risoluzione di 96 dpi | attivato |
| **Centra sul mouse durante lo zoom con la rotellina** | dopo ogni passo di zoom con la rotellina, il punto sotto il mouse si sposta al centro della finestra | disattivato |
| **Calibra righelli …** | apre una finestra di dialogo con un righello da 0 a 10 cm. Tenere un righello vero contro lo schermo e impostare la dimensione (10–400 %) in modo che i centimetri coincidano. Dopo **OK** in entrambe le finestre di dialogo il valore vale per tutti i documenti. | 100 % |

Per saperne di più: [Calibrare i righelli](11-seiten-ebenen.md#rulers), [Zoom e Panoramica](03-werkzeuge.md#tool-zoom).

### Personalizzazione > Tavolozza colori {#opt-palette}

Prevista per la visualizzazione della tavolozza colori. L'intera pagina è in grigio.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Aggiorna automaticamente la tavolozza del documento** | (ancora senza funzione) | attivato |
| **Numero massimo di righe della tavolozza quando ancorata:** | (ancora senza funzione) | 1 |
| **Bordi larghi** | (ancora senza funzione) | disattivato |
| **Campioni grandi** | (ancora senza funzione) | disattivato |
| **Mostra il campione 'Nessun colore'** | (ancora senza funzione) | attivato |
| **Pulsante destro del mouse:** | **Menu contestuale** o **Imposta colore contorno** (ancora senza funzione) | Imposta colore contorno |

### Personalizzazione > Applicazione {#opt-application}

Prevista per un'interfaccia trasparente. L'intera pagina è in grigio.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Rendi trasparente l'interfaccia utente** | (ancora senza funzione) | disattivato |
| **Barre dei comandi** | (ancora senza funzione) | disattivato |
| **Finestre mobili** | (ancora senza funzione) | disattivato |
| **Interfaccia utente con informazioni sui colori** | (ancora senza funzione) | disattivato |
| **Livello di trasparenza:** | (ancora senza funzione) | 0 % |

**Altre pagine dell'Area di lavoro** sono descritte in dettaglio in altri capitoli:

- **Personalizzazione > Barre dei comandi**: [Barre degli strumenti personalizzate](13-anpassen.md#dlg-customize-toolbars)
- **Personalizzazione > Comandi**: [Modificare le scorciatoie](13-anpassen.md#dlg-shortcuts)

## Documento

Queste impostazioni appartengono al documento corrente e vengono salvate con esso; un altro documento ha i propri valori.

### Generale {#opt-doc-general}

Impostazioni di base, modalità di visualizzazione e distanza di duplicazione del documento.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Impostazioni di base** (gruppo) | | |
| **Riempi le curve aperte** | anche le curve aperte mostrano il loro riempimento; se disattivato TANGENTA riempie solo le parti chiuse di una curva | disattivato |
| **Converti automaticamente tutte le bitmap per gli effetti bitmap** | (ancora senza funzione) | attivato |
| **Modalità di visualizzazione:** | **Bozza**, **Avanzata**, **Wireframe semplice**, **Wireframe**, **Normale** o **Pixel**, come le modalità di visualizzazione del menu **Visualizza**; stampa ed esportazione avvengono sempre in piena qualità | Avanzata |
| **Distanza duplicato** (gruppo) | | |
| **Orizzontale:** / **Verticale:** | scostamento di duplicati e cloni rispetto all'originale (da −1000 a 1000 mm); lo stesso valore della barra delle proprietà quando non è selezionato nulla | 5,00 mm / 5,00 mm |
| **Colori** (gruppo) | | |
| **Modalità colore predefinita:** | **RGB** o **CMYK** (ancora senza funzione) | RGB |

TANGENTA lavora in RGB; le immagini a colori vengono calcolate internamente con 16 bit per canale. Per saperne di più sulle modalità di visualizzazione, vedere il capitolo [L'interfaccia](02-oberflaeche.md).

### Dimensioni pagina {#opt-doc-page-size}

Dimensioni, orientamento, risoluzione e abbondanza delle pagine.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Dimensioni e orientamento** (gruppo) | | |
| **Dimensioni:** | **Personalizzato**, **A3**, **A4**, **A5**, **A6**, **Letter** o **Legal**; un formato imposta larghezza e altezza mantenendo l'orientamento verticale o orizzontale | formato della pagina corrente |
| **Larghezza:** / **Altezza:** | misure della pagina (1–10000 mm); se non corrispondono a nessun formato, **Dimensioni:** è impostato su **Personalizzato** | misure della pagina corrente |
| **Verticale** / **Orizzontale** | scambia larghezza e altezza, se necessario | |
| **Applica le dimensioni solo alla pagina corrente** | le nuove dimensioni valgono solo per la pagina corrente; senza spunta per tutte le pagine | disattivato |
| **Mostra bordo pagina** | disegna sullo schermo una cornice attorno alla pagina | attivato |
| **Aggiungi cornice pagina** | crea subito (non solo con **OK**) un rettangolo grande esattamente quanto la pagina corrente e posato su di essa | |
| **Risoluzione** (gruppo) | | |
| **Risoluzione di rendering:** | risoluzione per l'esportazione bitmap e per le immagini raw senza risoluzione propria (72–2400 DPI); è anche il valore predefinito per **Converti in bitmap** | 300 DPI |
| **Abbondanza** (gruppo) | | |
| **Abbondanza:** | larghezza dell'abbondanza attorno alla pagina (0–100 mm); vale per la visualizzazione sottostante e per il predefinito delle linee guida **Area di abbondanza** | 0,0 mm |
| **Mostra l'area di abbondanza** | mostra l'abbondanza sullo schermo come linea rossa tratteggiata attorno alla pagina | disattivato |

Per saperne di più: [Pagine](11-seiten-ebenen.md#pages), [PDF pronto per la stampa per la tipografia](18-ablaeufe.md#workflow-print-pdf).

### Layout {#opt-doc-layout}

Come le pagine vengono disposte sui fogli, come appaiono le pagine affiancate e come la vista multipagina dispone le pagine.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Layout:** | **Pagina intera** (una pagina per foglio), **Libro** e **Opuscolo** (2 pagine affiancate), **Biglietto a tenda** (2 una sotto l'altra), **Piega laterale** e **Piega superiore** (4 ciascuno), **Piega parallela** (3 affiancate). Sotto sono indicate larghezza e altezza di una pagina e quante pagine vanno su un foglio, accanto un'anteprima del foglio. Con **OK** ogni pagina diventa grande quanto un campo del foglio; in stampa TANGENTA distribuisce le pagine sui fogli. | Pagina intera |
| **Pagine affiancate** | mostra accanto alla pagina corrente la pagina che le sta di fronte, solo sullo schermo; un clic sulla seconda pagina la rende la pagina corrente | disattivato |
| **Libro: stampa gli oggetti a cavallo della piega su entrambe le pagine** | gli oggetti che oltrepassano la piega compaiono anche sulla pagina vicina, nel PDF e in stampa | disattivato |
| **Inizia da:** | suddivisione delle pagine affiancate: **Pagina destra** – la pagina 1 sta da sola a destra, seguono 2 e 3, 4 e 5 …; **Pagina sinistra** – 1 e 2, 3 e 4 … | Pagina destra |
| **Vista multipagina** (gruppo) | | |
| **Mostra tutte le pagine contemporaneamente** | attiva la vista multipagina, come **Visualizza > Vista multipagina** | disattivato |
| **Disposizione:** | **Griglia**, **Orizzontale** o **Verticale** | Griglia |
| **Colonne:** | pagine per riga con la disposizione a griglia (1–50) | 4 |
| **Spaziatura tra le pagine:** | spazio tra le pagine (0–1000 mm) | 40,0 mm |

Per saperne di più: vista multipagina nel capitolo [Pagine, livelli e linee guida](11-seiten-ebenen.md), [Vista libro](11-seiten-ebenen.md#book-view), [Stampa](12-dateien.md#dlg-print), [Opuscolo con punto metallico](18-ablaeufe.md#workflow-booklet).

### Sfondo {#opt-doc-background}

Un colore o un'immagine come sfondo di tutte le pagine.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Nessuno sfondo** / **Tinta unita** / **Bitmap** | tipo di sfondo: nessuno (la pagina resta bianca), un colore o un'immagine | Nessuno sfondo |
| **Colore:** | colore con **Tinta unita**; un clic apre la scelta del colore | Bianco (#ffffff) |
| **Bitmap:** | mostra il file immagine scelto, «(incorporata)» se l'immagine è contenuta nel documento | vuoto |
| **Sfoglia …** | sceglie un'immagine (PNG, JPEG, TIFF, BMP, WebP) e passa a **Bitmap** | |
| **Origine:** | **Collegata**: il documento memorizza il percorso del file immagine; **Incorporata**: con **OK** l'immagine entra nel documento e viene salvata con esso | Incorporata |
| **Dimensioni personalizzate (altrimenti dimensioni predefinite, affiancate)** | l'immagine viene affiancata nelle dimensioni **O:** × **V:**; senza spunta nelle sue dimensioni predefinite (secondo la risoluzione del file immagine, in mancanza di indicazioni 96 dpi) | disattivato |
| **O:** / **V:** | larghezza e altezza di una tessera (0–10000 mm) | 0,0 mm |
| **Mantieni le proporzioni** | con **Dimensioni personalizzate**: **V:** segue **O:** nelle proporzioni del file immagine (V è allora solo un'indicazione), l'immagine non viene deformata | attivato |
| **Stampa ed esporta lo sfondo** | lo sfondo compare anche in stampa e nell'esportazione; se disattivato solo sullo schermo | attivato |

### Linee guida {#opt-doc-guides}

La pagina **Linee guida** attiva e disattiva le linee guida e ne stabilisce i colori. Le sottopagine contengono gli elenchi delle singole linee guida.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Mostra linee guida** | come **Visualizza > Linee guida** | attivato |
| **Aggancia alle linee guida** | come **Visualizza > Aggancia a > Linee guida** | disattivato |
| **Colore predefinito delle linee guida:** | colore delle linee guida | Blu (#0000ff) |
| **Colore predefinito per le linee guida preimpostate:** | colore delle linee guida provenienti dai [Predefiniti](#opt-doc-guides-presets) | Verde (#008000) |

Per saperne di più: [Linee guida](11-seiten-ebenen.md#guides).

### Linee guida > Orizzontale {#opt-doc-guides-horizontal}

Creare, spostare ed eliminare linee guida orizzontali inserendo valori numerici. Le modifiche all'elenco hanno effetto con **OK**.

| Campo | Effetto | Predefinito |
|---|---|---|
| Campo della posizione | posizione della linea guida in mm, misurata dal bordo superiore della pagina | |
| **Solo su questa pagina** | la linea guida vale solo sulla pagina corrente, altrimenti su tutte le pagine; nell'elenco compare allora «(solo questa pagina)» | disattivato |
| Elenco | tutte le linee guida orizzontali; un clic su una voce ne riporta i valori nei campi | |
| **Aggiungi** | crea una linea guida con i valori inseriti | |
| **Sposta** | assegna alla linea guida selezionata i valori inseriti | |
| **Elimina** | rimuove la linea guida selezionata | |
| **Elimina tutto** | rimuove tutte le linee guida orizzontali | |
| **Mostra linee guida** / **Aggancia alle linee guida** | come nella pagina [Linee guida](#opt-doc-guides) | attivato / disattivato |

### Linee guida > Verticale {#opt-doc-guides-vertical}

Creare, spostare ed eliminare linee guida verticali inserendo valori numerici. Le modifiche all'elenco hanno effetto con **OK**.

| Campo | Effetto | Predefinito |
|---|---|---|
| Campo della posizione | posizione della linea guida in mm, misurata dal bordo sinistro della pagina | |
| **Solo su questa pagina** | la linea guida vale solo sulla pagina corrente, altrimenti su tutte le pagine; nell'elenco compare allora «(solo questa pagina)» | disattivato |
| Elenco | tutte le linee guida verticali; un clic su una voce ne riporta i valori nei campi | |
| **Aggiungi** | crea una linea guida con i valori inseriti | |
| **Sposta** | assegna alla linea guida selezionata i valori inseriti | |
| **Elimina** | rimuove la linea guida selezionata | |
| **Elimina tutto** | rimuove tutte le linee guida verticali | |
| **Mostra linee guida** / **Aggancia alle linee guida** | come nella pagina [Linee guida](#opt-doc-guides) | attivato / disattivato |

### Linee guida > Linee guida (inclinate) {#opt-doc-guides-slanted}

La sottopagina **Linee guida** contiene le linee guida inclinate. Le modifiche all'elenco hanno effetto con **OK**.

| Campo | Effetto | Predefinito |
|---|---|---|
| **X:** / **Y:** | un punto per cui passa la linea guida, in mm dal bordo sinistro o superiore della pagina | |
| **Angolo:** | angolo della linea guida (da −360 a 360 gradi, in senso antiorario) | |
| **Solo su questa pagina** | la linea guida vale solo sulla pagina corrente, altrimenti su tutte le pagine | disattivato |
| Elenco | tutte le linee guida inclinate nella forma «(x, y) angolo°»; un clic su una voce ne riporta i valori nei campi | |
| **Aggiungi**, **Sposta**, **Elimina**, **Elimina tutto** | come per [Orizzontale](#opt-doc-guides-horizontal); **Elimina tutto** rimuove tutte le linee guida inclinate | |

Una linea guida orizzontale o verticale compare nell'elenco **Orizzontale** o **Verticale**.

### Linee guida > Predefiniti {#opt-doc-guides-presets}

Serie pronte di linee guida per margini, colonne e griglie.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Predefiniti standard** / **Predefiniti personalizzati** | se valgono le serie dell'elenco oppure i valori del gruppo **Personalizzato** | Predefiniti standard |
| Elenco con caselle di spunta | **Margini di un centimetro**: 10 mm all'interno di ciascun bordo della pagina; **Area di abbondanza**: alla distanza dell'abbondanza all'esterno della pagina (senza abbondanza 3,175 mm); **Bordi pagina**: sui bordi della pagina; **Area stampabile**: 4,233 mm all'interno dei bordi della pagina; **Notiziario a tre colonne**: margine di 12,7 mm e tre colonne con una spaziatura di 6,35 mm; **Griglia di base**: ogni 25,4 mm in entrambe le direzioni; **Origine della griglia (angolo superiore sinistro)**: una linea guida verticale e una orizzontale che passano per l'angolo superiore sinistro della pagina. Con **Predefiniti personalizzati** conta solo la spunta **Griglia di base**. | tutti disattivati |
| **Personalizzato** (gruppo) | vale con **Predefiniti personalizzati** | |
| **Margini:** | linee guida a questa distanza all'interno dei bordi della pagina (0 = nessuna) | 12,70 mm |
| **Colonne:** | divide l'area tra i margini in questo numero di colonne (1–50) | 3 |
| **Spaziatura colonne:** | distanza tra le colonne | 5,00 mm |
| **Griglia orizzontale (con 'Griglia di base'):** | solo se **Griglia di base** è spuntato: distanza tra le linee verticali della griglia | 25,40 mm |
| **Griglia verticale:** | anch'esso solo con **Griglia di base**: distanza tra le linee orizzontali della griglia | 25,40 mm |
| **Applica predefinito** | inserisce negli elenchi le linee guida del predefinito scelto con i valori di questa pagina; vengono create con **OK**, **Annulla** le scarta | |

### Salvataggio {#opt-doc-save}

Prevista per l'ottimizzazione del file salvato. Tutti i campi sono in grigio.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Salva scambio di presentazione (CMX)** | (ancora senza funzione) | disattivato |
| **Ottimizzazione dei file:** | | |
| **Usa la compressione bitmap** | (ancora senza funzione) | attivato |
| **Usa la compressione degli oggetti grafici** | (ancora senza funzione) | attivato |
| **Motivi di riempimento:** | **Salva i motivi di riempimento con il file** o **Ricostruisci i motivi di riempimento all'apertura del file** (ancora senza funzione) | Salva i motivi di riempimento con il file |
| **Fusioni ed estrusioni:** | **Salva con il file** o **Ricrea all'apertura del file** (ancora senza funzione) | Ricrea all'apertura del file |

I file TANGENTA (`.vek`) sono archivi ZIP; le immagini vi vengono archiviate senza modifiche.

### Esportazione HTML {#opt-doc-html}

Prevista per **File > Pubblica sul Web: HTML …**. Tutti i campi sono in grigio.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Tolleranza di posizione:** | (ancora senza funzione) | 0 |
| **Spazio bianco nell'immagine:** | (ancora senza funzione) | 100 |
| **Posiziona lo spazio bianco:** | (ancora senza funzione) | 4 |
| **Mappa immagine: client** | (ancora senza funzione) | attivato |
| **Mappa immagine: server** | (ancora senza funzione) | disattivato |
| **NCSA** / **CERN** | (ancora senza funzione) | NCSA |

**Altre pagine dell'area Documento** sono descritte in dettaglio in altri capitoli:

- **Etichetta**: [Etichette](12-dateien.md#labels)
- **Griglia**: [Griglia](11-seiten-ebenen.md#grid)
- **Righelli**: [Righelli](11-seiten-ebenen.md#rulers)

## Globale

Impostazioni per l'intero programma. Vengono salvate per il proprio utente.

### Stampa {#opt-print}

Valori predefiniti per **File > Stampa …** e **File > Anteprima di stampa …**.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Stile di stampa predefinito:** | attualmente una sola voce: **Predefinito TANGENTA** | Predefinito TANGENTA |
| **Stampa per impostazione predefinita solo la pagina corrente** | la finestra di dialogo di stampa seleziona fin dall'inizio la pagina corrente, l'anteprima di stampa mostra solo la pagina corrente | disattivato |

Le etichette (**Documento > Etichetta**) e i layout come **Libro** vengono distribuiti sui fogli in fase di stampa. Per saperne di più: [Stampa](12-dateien.md#dlg-print), [Stampare con la propria stampante](18-ablaeufe.md#workflow-print).

### Stampa > Compatibilità driver {#opt-print-driver}

Come il foglio arriva sulla carta della stampante.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Tutto il testo come grafica** | (ancora senza funzione) | disattivato |
| **Usa il ritaglio software per i riempimenti** | (ancora senza funzione) | disattivato |
| **Invia le bitmap in blocchi da 64 KB** | (ancora senza funzione) | disattivato |
| **Invia curve di Bézier e segmenti al driver** | (ancora senza funzione) | disattivato |
| **Invia bande al driver** | (ancora senza funzione) | disattivato |
| **La stampante può adattare le dimensioni delle pagine del documento** | TANGENTA imposta la carta della stampante sulle dimensioni del foglio; se disattivato colloca il foglio al centro della carta impostata e lo riduce, se necessario | disattivato |

Il testo viene sempre stampato come curve; gli altri interruttori riguardano vecchi driver di stampa di Windows e in TANGENTA non hanno alcun effetto.

### Effetti bitmap {#opt-bitmap-effects}

Valori predefiniti per le finestre di dialogo con anteprima in **Effetti > Regola** ed **Effetti > Correzione**.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Modalità di anteprima all'apertura:** | con che cosa inizia l'anteprima: **Schermo intero** e **Solo risultato** mostrano il risultato, **Prima/dopo** a sinistra l'originale e a destra il risultato, **Ultimo utilizzato** la vista scelta per ultima in una di queste finestre di dialogo | Ultimo utilizzato |
| **Mostra gli ultimi valori usati nei campi di immissione** | i cursori di una finestra di dialogo iniziano con i valori applicati per ultimi lì con **OK** | disattivato |

In ogni finestra di dialogo l'anteprima si può cambiare sotto l'immagine. Per saperne di più: sezione «Finestre di dialogo con anteprima» nel capitolo [Bitmap](08-bitmaps.md).

### Filtri {#opt-filters}

Panoramica dei formati che TANGENTA può importare.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Ripristina** | (ancora senza funzione) | |

TANGENTA può importare tutti i formati immagine di Qt (PNG, JPEG, TIFF 16 bit, WebP, GIF, BMP …) e i dati raw delle fotocamere (NEF, CR2, CR3, ARW, DNG, RAF, ORF …). Per saperne di più: [Formati di file](12-dateien.md#formats).

### Filtri > Associa {#opt-associate}

Quali tipi di file sono associati a TANGENTA in Windows.

| Campo | Effetto | Predefinito |
|---|---|---|
| Elenco con caselle di spunta: **VEK (TANGENTA)**, **SVG (Scalable Vector Graphics)**, **NEF (dati raw Nikon)**, **PNG** | Se si modificano le spunte, con **OK** TANGENTA registra di nuovo i tipi di file. In seguito i file VEK si aprono in TANGENTA con un doppio clic; gli altri tipi compaiono in Esplora file sotto «Apri con», senza sostituire il programma predefinito attuale. | solo VEK |

Su macOS e Linux l'elenco è in grigio: lì è il pacchetto del programma o il file desktop (`tangenta.desktop`) ad associare i tipi di file; su macOS il Finder sceglie altri programmi in **Ottieni informazioni > Apri con**.

### Colore {#opt-color}

Prevista per i colori spot. Tutti i campi sono in grigio.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Tavolozza tinte piatte predefinita:** | (ancora senza funzione) | Nessuna (solo RGB) |
| **Colori PANTONE:** | (ancora senza funzione) | Nessuna |
| **Mostra la finestra di dialogo 'Seleziona tavolozza colori'** | (ancora senza funzione) | attivato |

### Ricerca immagini {#opt-image-search}

Chiavi API per gli archivi della ricerca immagini. Wikimedia Commons, Openverse e Icons8 (PNG piccoli) funzionano senza chiave. Un campo vuoto significa che l'archivio non viene interrogato. Le chiavi restano locali nelle impostazioni del proprio utente e sono nascoste anche durante la digitazione; la descrizione comando di un campo indica da dove proviene la chiave.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Icons8:** | chiave da developers.icons8.com; con essa si ottengono icone in SVG invece che solo PNG piccoli | vuoto |
| **Magnific / Flaticon:** | chiave da magnific.com/developers/dashboard; Flaticon usa la stessa chiave. Magnific fattura l'API separatamente dall'abbonamento. | vuoto |
| **Pixabay:** | chiave dall'account Pixabay in «Documentazione → API» | vuoto |
| **Unsplash:** | l'«Access Key» di un'applicazione da unsplash.com/oauth/applications | vuoto |
| **Pexels:** | chiave da pexels.com/api | vuoto |
| **Adobe Stock:** | chiave dalla Adobe Developer Console; solo anteprime con filigrana | vuoto |
| **Getty Images:** | chiave da developers.gettyimages.com; solo anteprime con filigrana | vuoto |
| **iStock:** | chiave propria, stessa interfaccia di Getty; solo anteprime con filigrana | vuoto |
| **Prova** (accanto a ogni campo) | verifica la chiave nel campo, anche se non è ancora salvata, con una piccola ricerca di prova, senza scaricare nulla; il risultato compare sotto con ✔ o ✘ | |

Per saperne di più: [Ricerca immagini](10-bildersuche.md#dlg-image-search).

### 3D {#opt-3d}

Con che cosa il raytracer calcola gli oggetti 3D.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Calcolo con:** | **Automatico** usa il metodo più veloce che funziona su questo computer; in modo fisso si possono scegliere **CUDA** (NVIDIA), **Vulkan**, **Direct3D 11**, **OpenGL**, **Metal** e **CPU**. La CPU funziona sempre e calcola la stessa immagine, solo più lentamente. | Automatico |
| **Verifica schede grafiche** | mostra sotto quali metodi di calcolo TANGENTA trova su questo computer | |

Per saperne di più: [3D reale](07-effekte.md#docker-3d).

### Ricerca web {#opt-web-search}

Con che cosa l'Assistente IA cerca sul web.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Servizio di ricerca:** | **SearXNG (server proprio)**, un metamotore di ricerca libero su un proprio server, oppure **Brave Search API**, un servizio con chiave propria | SearXNG (server proprio) |
| **Indirizzo SearXNG:** | indirizzo del proprio server SearXNG; nel suo `settings.yml` sotto `search > formats` deve esserci la voce `json` | `http://127.0.0.1:8888` |
| **Chiave SearXNG (se richiesta):** | necessaria solo se il proprio server ne richiede una; nascosta | vuoto |
| **Chiave Brave:** | chiave da api-dashboard.search.brave.com (con contingente gratuito); nascosta | vuoto |
| **Prova** | verifica il servizio di ricerca scelto con i valori della finestra di dialogo, anche se non sono ancora salvati; il risultato compare sotto con ✔ o ✘ | |

Per saperne di più: [Assistente IA](09-ki.md#docker-ai).

**Altre pagine dell'area Globale** sono descritte in dettaglio in altri capitoli:

- **Modelli**: [Cartelle dei modelli](12-dateien.md#template-folders)
- **QR-fattura**: [QR-fattura](13-anpassen.md#dlg-options-qrbill)
- **IA**: [Accessi IA](09-ki.md#dlg-ai-accounts)
- **MCP**: [Interfaccia MCP per programmi esterni](09-ki.md#dlg-mcp)
