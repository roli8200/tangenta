# Personalizzare

TANGENTA si può adattare al proprio modo di lavorare: impostazioni nella finestra di dialogo Opzioni, barre degli strumenti personalizzate, scorciatoie personalizzate, la lingua dell'interfaccia e la dimensione di icone e barre.

## La finestra di dialogo Opzioni {#dlg-options}

Aprire **Strumenti > Opzioni …** (`Ctrl+J`). A sinistra si trova un albero di pagine, a destra la pagina selezionata con un titolo blu. In basso ci sono i pulsanti OK, Annulla e Guida.

- **OK** applica tutte le modifiche; **Annulla** le scarta.
- I campi in grigio appartengono a funzioni che TANGENTA non ha ancora. La loro descrizione comando dice "In arrivo in una versione successiva di TANGENTA".
- Molti punti del programma aprono le opzioni direttamente sulla pagina corrispondente, ad esempio **Visualizza > Aggancia a > Impostazioni …**, un doppio clic sull'angolo tra i righelli oppure il pulsante ⚙ nella finestra dell'IA.

<!-- Image: Options dialog with the tree expanded, Workspace > General page -->

L'albero ha tre aree principali.

### Area di lavoro

Impostazioni che valgono per il proprio lavoro con TANGENTA, indipendentemente dal documento.

| Pagina | Contenuto |
|---|---|
| Generale | comportamento all'avvio, finestra di dialogo 'Nuovo documento', numero di livelli di annullamento, Lingua, centratura delle finestre di dialogo, ricerca di nuove versioni all'avvio |
| Visualizzazione | descrizioni comandi, anteprima a schermo intero con bordo pagina, azione predefinita della rotellina del mouse (zoom o scorrimento) |
| Modifica | vincolo dell'angolo (predefinito 15 gradi), modifica delle bitmap con doppio clic, comportamento delle nuove cornici SuperClip |
| Aggancia agli oggetti | aggancio attivato e disattivato (`Alt+Z`), raggio di aggancio, indicatori, suggerimento a schermo, aggancio alla pagina, modalità di aggancio nodo, bordo e centro |
| Linee guida dinamiche | attivate e disattivate (`Alt+Shift+D`), tacche, spaziatura, elenco degli angoli |
| Linee guida di allineamento | attivate e disattivate (`Alt+Shift+A`), colore, gruppi o singoli oggetti, margini |
| Avvisi | elenco dei messaggi di avviso |
| Script | cartella degli script e limite di tempo per gli script (vedere [Script](14-skripte.md)) |
| Salvataggio | backup automatico e intervallo, cartella per i backup, copia di backup al salvataggio |
| SuperTrace | tipo di immagine per il ricalco rapido, prestazioni o qualità, unione dei colori (vedere [Bitmap](08-bitmaps.md#dlg-trace)) |
| Plug-in | riservata alle cartelle dei plug-in |
| Testo | cornici di testo paragrafo, font, controllo ortografico, Correzione rapida (vedere [Testo](06-text.md)) |
| Casella degli strumenti | impostazioni degli strumenti: Quota, Riconoscimento forme, Mano libera/Bézier, Strumento Puntatore, Strumento Ellisse, Strumento Gomma, Strumento Rettangolo, Strumento Tabella, Strumento Connettore, Riempimento a maglia, Coltello, Carta millimetrata, Spirale, Quota angolare, Zoom/Panoramica |
| Personalizzazione | Barre dei comandi, Comandi (scorciatoie), Tavolozza colori, Applicazione |

> **Suggerimento:** Sotto **Casella degli strumenti > Strumento Puntatore** si sceglie come si comportano `Ctrl` e `Shift` durante il trascinamento: "Classico" (Ctrl = vincolo, Shift = dal centro) oppure "Standard Windows" (Ctrl = duplica l'originale, Shift = vincolo).

### Documento

Impostazioni che appartengono al documento corrente.

| Pagina | Contenuto |
|---|---|
| Generale | riempimento delle curve aperte, modalità di visualizzazione, distanza di duplicazione |
| Dimensioni pagina | dimensioni e orientamento, bordo pagina, risoluzione di rendering, abbondanza |
| Layout | Pagina intera, Libro, Opuscolo, Biglietto a tenda, Piega laterale o Piega superiore, Piega parallela; pagine affiancate |
| Etichetta | carta normale o foglio di etichette |
| Sfondo | nessuno sfondo, colore pieno o bitmap |
| Linee guida | mostrare e agganciare le linee guida, colori; sottopagine Orizzontale, Verticale, Linee guida (inclinate) e Predefiniti |
| Griglia | griglia del documento, griglia delle linee di base, griglia pixel |
| Righelli | distanza di spostamento con i tasti freccia (maggiore con `Shift`, minore con `Ctrl`), unità, origine, suddivisioni, scala del disegno |
| Salvataggio | ottimizzazione del file salvato |
| Esportazione HTML | impostazioni per **File > Pubblica sul Web: HTML …** |

Per maggiori informazioni, vedere i capitoli [Pagine e livelli](11-seiten-ebenen.md) e [File](12-dateien.md).

### Globale

Impostazioni per l'intero programma.

| Pagina | Contenuto |
|---|---|
| Stampa | stile di stampa predefinito, stampa solo della pagina corrente; sottopagina Compatibilità driver |
| Effetti bitmap | metodo di anteprima per gli effetti bitmap, ultimi valori usati |
| Filtri | formati di immagine supportati; sottopagina Associa (associare tipi di file a TANGENTA, su Windows) |
| Colore | colori spot (previsti) |
| Ricerca immagini | chiavi API per gli archivi di immagini, con prova (vedere [Ricerca immagini](10-bildersuche.md)) |
| IA | accessi IA, impostazione predefinita per "può modificare", percorso di Claude Code (vedere [Assistente IA](09-ki.md#dlg-ai-accounts)) |
| Ricerca web | il servizio di ricerca dell'IA: SearXNG o Brave Search |

## Barre degli strumenti personalizzate {#dlg-customize-toolbars}

Mettere i comandi usati spesso su barre degli strumenti proprie. Ogni comando di menu può esservi collocato, compresi gli strumenti.

[Video: Nozioni di base di TANGENTA per principianti – tutti gli strumenti importanti in un corso](https://www.youtube.com/watch?v=Gho-_xoUqXM)

### Creare una barra degli strumenti

1. Aprire **Strumenti > Opzioni > Area di lavoro > Personalizzazione > Barre dei comandi**.
2. Nell'area "Barre degli strumenti personalizzate" fare clic su **Nuovo …**.
3. Inserire un nome e confermare con OK.

La nuova barra compare in alto nella finestra principale, in una riga propria. Finché è vuota, mostra l'indicazione "Trascina qui i comandi".

Nell'area "Barre degli strumenti personalizzate" si può inoltre:

- mostrare o nascondere una barra con la sua casella di spunta
- rinominare una barra con **Rinomina …**
- rimuovere una barra con **Elimina** (con conferma)

### Aggiungere comandi

1. Con le opzioni aperte, passare alla pagina **Area di lavoro > Personalizzazione > Comandi**.
2. In alto a sinistra scegliere il gruppo: un menu come "File" o "Disponi", "Casella degli strumenti" per gli strumenti oppure "Spostamento" per i comandi dei tasti freccia.
3. Trascinare un comando dall'elenco sulla propria barra degli strumenti. Una linea nera mostra dove verrà inserito.

Un comando compare al massimo una volta sulla stessa barra. Se lo si trascina una seconda volta, TANGENTA si limita a spostarlo.

![Opzioni, pagina Comandi, un comando trascinato su una barra degli strumenti personalizzata](img/dlg-options-commands.png)

### Disporre, separatori, rimuovere

Mentre la finestra di dialogo Opzioni è aperta, le barre degli strumenti personalizzate sono in modalità di modifica e contornate da un bordo blu tratteggiato. Il resto della finestra principale è bloccato durante questo tempo.

- **Sposta**: trascinare un pulsante in un'altra posizione sulla stessa barra o su un'altra barra personalizzata.
- **Rimuovi**: trascinare il pulsante fuori dalla barra e rilasciarlo in un punto qualsiasi.
- **Clic destro su un pulsante**: "Inserisci separatore prima" oppure "Rimuovi dalla barra".
- **Clic destro su un'area vuota della barra**: "Aggiungi separatore".

Quando le opzioni non sono aperte, i pulsanti funzionano normalmente. Tenere premuto `Alt` per spostare un pulsante o trascinarlo fuori.

### Spostare le barre

Ogni barra degli strumenti personalizzata ha una maniglia all'inizio. Trascinare la maniglia per agganciare la barra a un altro bordo della finestra o per lasciarla fluttuare liberamente. TANGENTA memorizza contenuto e posizione delle barre.

## Modificare le scorciatoie {#dlg-shortcuts}

Ogni comando di menu, ogni strumento e i comandi di spostamento con i tasti freccia possono avere una propria scorciatoia. Le assegnazioni predefinite sono elencate nel capitolo [Scorciatoie da tastiera](15-tastenkuerzel.md).

1. Aprire **Strumenti > Opzioni > Area di lavoro > Personalizzazione > Comandi**.
2. In alto a sinistra scegliere il gruppo, poi il comando nell'elenco.
3. A destra passare alla scheda **Scelte rapide da tastiera**.
4. Fare clic nel campo "Nuova scelta rapida:" e premere la combinazione di tasti desiderata.
5. Sotto "Attualmente assegnata a:" si vede se la scorciatoia appartiene già a un altro comando.
6. Fare clic su **Assegna**.
7. Chiudere le opzioni con OK.

Una scorciatoia appartiene sempre a un solo comando. Se si assegna una scorciatoia già in uso, il comando precedente la perde.

Altri pulsanti nella scheda Scelte rapide da tastiera:

- **Elimina** rimuove la scorciatoia del comando selezionato. L'elenco "Scelte rapide attuali:" mostra la scorciatoia attuale.
- **Ripristina tutto** riporta tutte le scorciatoie ai valori predefiniti.

Le altre schede:

- **Generale** mostra la breve descrizione del comando ("Guida della descrizione comando:") e dove si trova ("Attualmente disponibile in:"), comprese le proprie barre degli strumenti personalizzate.
- **Aspetto** mostra il titolo e l'icona del comando.

> **Attenzione:** Le scorciatoie dell'area di disegno come `Space` e i tasti freccia funzionano solo quando l'area di disegno ha lo stato attivo. Nei campi e negli elenchi delle finestre mobili questi tasti mantengono il loro significato normale.

## Lingua dell'interfaccia

TANGENTA parla Deutsch, English, Français, Italiano, Español, Português e 简体中文 (cinese semplificato). Se non si sceglie diversamente, segue la lingua del sistema; se TANGENTA non supporta quella lingua, compare in inglese.

1. Scegliere **Visualizza > Lingua**. In ogni lingua il nome del menu contiene anche "(Language)", in modo da poterlo trovare anche in una lingua sconosciuta.
2. Scegliere una lingua oppure "Come il sistema".
3. La nuova lingua ha effetto al successivo avvio del programma. TANGENTA chiede se riavviare subito. Se ci sono modifiche non salvate, chiede prima di riavviare.

La stessa scelta si trova sotto **Strumenti > Opzioni > Area di lavoro > Generale** nel campo "Lingua (Language):".

> **Suggerimento:** La lingua del controllo ortografico ne è indipendente. Si imposta sotto **Strumenti > Opzioni > Area di lavoro > Testo > Correzione rapida** nel campo "Lingua:".

## Dimensioni dell'interfaccia

Se icone, barre e testo sono troppo piccoli o troppo grandi, impostare la dimensione sotto **Visualizza > Dimensioni interfaccia**:

| Voce | Effetto |
|---|---|
| Da 70% a 200% | ingrandisce o riduce l'intera interfaccia a passi (70, 75, 80, 90, 100, 110, 125, 150, 175, 200%) |
| Adatta alle dimensioni dello schermo (ora …%) | icone, barre e tavolozza colori hanno la stessa dimensione su ogni schermo, indipendentemente dal ridimensionamento del sistema |

L'impostazione predefinita è 100% senza adattamento alle dimensioni dello schermo; TANGENTA segue allora il ridimensionamento del sistema come gli altri programmi. Se l'interfaccia occupa troppo spazio su uno schermo 4K con un ridimensionamento di sistema elevato, scegliere 90%, 80% o 75%: la pagina e l'area di disegno ottengono più spazio e il testo resta nitido. La nuova dimensione ha effetto al successivo avvio del programma; TANGENTA propone di riavviare subito.

## Altre personalizzazioni

- **Mostrare e nascondere le barre**: **Strumenti > Opzioni > Area di lavoro > Personalizzazione > Barre dei comandi**: Barra dei menu, Barra di stato, Standard, Barra delle proprietà, Casella degli strumenti, Righelli.
- **Finestre mobili**: mostrarle e nasconderle tramite **Finestra > Finestre mobili**, spostarle tramite la loro barra del titolo (vedere [L'interfaccia](02-oberflaeche.md)).
- **Posizioni delle finestre**: all'uscita, TANGENTA memorizza dimensione e posizione della finestra principale, delle finestre mobili e delle barre degli strumenti personalizzate.
- **Righelli calibrati**: sotto **Strumenti > Opzioni > Area di lavoro > Casella degli strumenti > Zoom/Panoramica**, **Calibra righelli …** fa corrispondere il righello sullo schermo a un righello reale, in modo che lo zoom al 100% corrisponda alle dimensioni reali.
