# Bitmap

Questo capitolo descrive come portare foto e altre immagini a pixel in TANGENTA, regolarle, applicare effetti, convertirle in vettori, migliorarle con l'IA e scontornarle. La maggior parte dei comandi si trova nel menu **Bitmap**; alcune correzioni del colore si trovano sotto **Effetti > Regola**.

## Importare immagini

- **File > Importa …** (`Ctrl+I`) colloca una o più immagini nel documento corrente.
- **File > Apri …** (`Ctrl+O`) apre un'immagine come nuovo documento (formato pagina A4).
- **Inserisci > Immagine dalla ricerca …** oppure **Bitmap > Ricerca immagini …** cerca in Internet foto e icone gratuite, vedere [Ricerca immagini](10-bildersuche.md#dlg-image-search).
- **Bitmap > Genera immagine con IA …** fa dipingere a un'IA un'immagine secondo la propria descrizione, vedere [Genera immagine con IA](#dlg-ai-generate).

TANGENTA legge tutti i formati di immagine supportati da Qt (PNG, JPEG, TIFF anche a 16 bit, WebP, GIF, BMP …), oltre a PSD e PCX.

### File raw delle fotocamere

I file raw delle fotocamere digitali si aprono e si importano come qualsiasi altra immagine, ad esempio NEF, NRW, CR2, CR3, CRW, ARW, SRF, SR2, DNG, RAF, ORF, RW2, PEF, SRW, RWL, 3FR, IIQ, X3F, ERF, KDC, MRW e RAW. TANGENTA li sviluppa all'importazione con 16 bit per canale, il bilanciamento del bianco della fotocamera e lo spazio colore sRGB. Dopo di che l'immagine si modifica come qualsiasi altra, ad esempio con l'[Editor regolazione immagine](#dlg-image-adjust).

> **Suggerimento:** Sotto **Strumenti > Opzioni > Globale > Filtri > Associa** si può stabilire che i file NEF si aprano in TANGENTA con un doppio clic (su Windows).

## Convertire in bitmap {#dlg-convert-bitmap}

**Bitmap > Converti in bitmap …** converte gli oggetti vettoriali selezionati in un'immagine a pixel.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Risoluzione:** | da 36 a 2400 dpi; più dpi danno un'immagine più nitida ma più grande | la risoluzione di rendering in **Strumenti > Opzioni … > Documento > Dimensioni pagina** |
| **Sfondo trasparente** | attorno agli oggetti l'immagine resta trasparente; senza segno di spunta viene riempita di bianco | attivato |

## Ritaglia bitmap, maschera colore, modalità {#bitmap-commands}

| Comando | Effetto |
|---|---|
| **Bitmap > Ritaglia bitmap** | Per un'immagine ritagliata (cornice più piccola dell'immagine), i pixel all'esterno della cornice vengono rimossi definitivamente. Il file diventa più piccolo. |
| **Bitmap > Maschera colore bitmap …** | Nasconde un colore: scegliere il colore sotto **Nascondi colore** e sotto **Tolleranza** (0–100 %) impostare fino a che punto vengono inclusi i colori simili. |
| **Bitmap > Modalità** | Converte l'immagine in **Bianco e nero (1 bit) …** (con **Soglia**), **Scala di grigi (8 bit)**, **Scala di grigi (16 bit)**, **Bicromia (8 bit) …** oppure **Bicromia (16 bit) …** (due colori, ponderazione del secondo colore). |
| **Bitmap > Ricampiona …** | Ricalcola l'immagine con una nuova risoluzione, vedere sotto. |
| **Bitmap > Raddrizza immagine …** | Raddrizza un'immagine storta, vedere sotto. |

Le finestre di dialogo di **Bianco e nero (1 bit) …** e **Bicromia …** sono descritte in [Effetti bitmap in dettaglio](19-bitmap-effekte.md#fx-mode-bw).

### Maschera colore bitmap {#dlg-color-mask}

**Bitmap > Maschera colore bitmap …** rende trasparente un colore dell'immagine, ad esempio uno sfondo bianco. L'anteprima mostra il risultato su una scacchiera.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Nascondi colore:** | il colore che deve scomparire (campione di colore) | bianco |
| **Tolleranza (%):** | da 0 a 100: quanto può discostarsi un colore per essere comunque nascosto; un valore più alto include anche toni simili (ombre, antialiasing) | 10 |

### Ricampiona {#dlg-resample}

**Bitmap > Ricampiona …** ricalcola l'immagine con un nuovo numero di pixel. La dimensione sulla pagina resta invariata.

| Campo | Effetto |
|---|---|
| **Risoluzione:** | da 10 a 4800 dpi, riferiti alla dimensione sulla pagina; è proposta la risoluzione attuale. Un valore più basso rende il file più piccolo (ad es. 150 dpi per lo schermo, 300 dpi per la stampa), un valore più alto non rende un'immagine più nitida |
| **Nuova dimensione:** | mostra il numero di pixel che ne risulta |

### Raddrizza immagine {#dlg-straighten}

**Bitmap > Raddrizza immagine …** raddrizza un'immagine fotografata o scansionata storta, con anteprima.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Angolo di rotazione (0,1°):** | da −450 a 450 in decimi di grado, cioè da −45° a +45°; 15 significa 1,5° | 0 |
| **Ritaglia (1/0):** | 1: l'immagine viene ingrandita quanto basta perché non restino bordi storti (i bordi vengono tagliati); 0: l'immagine viene solo ruotata, negli angoli restano cunei trasparenti | 1 |

## Finestre di dialogo con anteprima

Quasi tutti i comandi per le immagini aprono una finestra di dialogo con anteprima:

- Sotto l'anteprima si passa da **Solo risultato** a **Prima/dopo** e viceversa. In Prima/dopo la metà sinistra mostra l'originale e la metà destra il risultato.
- A destra dei cursori si trova un istogramma del risultato.
- Le aree trasparenti compaiono su una scacchiera.
- **OK** applica il risultato all'intera immagine a piena risoluzione. Ogni applicazione è un passaggio di annullamento (`Ctrl+Z`).

Sotto **Strumenti > Opzioni > Globale > Effetti bitmap** si stabilisce con quale metodo di anteprima si aprono le finestre di dialogo e se mostrano gli ultimi valori usati.

## Editor regolazione immagine {#dlg-image-adjust}

**Bitmap > Editor regolazione immagine …** riunisce in una finestra di dialogo le correzioni fotografiche più importanti.

![Editor regolazione immagine con anteprima prima/dopo e cursori](img/dlg-image-adjust.jpg)

| Impostazione | Effetto |
|---|---|
| **Regolazione automatica** | Interruttore: estende automaticamente la gamma tonale prima che agiscano i cursori. |
| **Temperatura** | più caldo (più giallo) o più freddo (più blu) |
| **Tinta** | spostamento tra verde e magenta, contro le dominanti di colore |
| **Saturazione** | colori più intensi o più pallidi |
| **Luminosità** | intera immagine più chiara o più scura |
| **Contrasto** | differenza tra chiaro e scuro |
| **Luci** | solo le aree chiare |
| **Ombre** | solo le aree scure |
| **Toni medi** | i livelli di luminosità intermedi |

**Ripristina originale** porta tutti i cursori a zero e disattiva la regolazione automatica.

**Bitmap > Regolazione automatica** applica solo la correzione tonale automatica, senza finestra di dialogo.

### Altre correzioni del colore {#dlg-color-corrections}

Sotto **Effetti > Regola** e **Effetti > Correzione** sono disponibili altre correzioni con anteprima. Ogni finestra di dialogo con tutti i campi è descritta nel capitolo [Effetti bitmap in dettaglio](19-bitmap-effekte.md#fx-adjust-bci):

| Comando | Breve descrizione |
|---|---|
| **Miglioramento contrasto**, **Equalizzazione locale …** | migliorano il contrasto in modo globale o per zone |
| **Bilanciamento campione/destinazione …** | per ombre, toni medi e luci, prelevare un **Campione** con il contagocce nell'anteprima e assegnare a ciascuno un **Colore di destinazione** |
| **Curva tonale …** | vedere [Curva tonale](#dlg-tone-curve) |
| **Luminosità/Contrasto/Intensità …** (`Ctrl+B`), **Bilanciamento colore …** (`Ctrl+Shift+B`), **Gamma …** | cursori classici |
| **Tonalità/Saturazione/Luminosità …** (`Ctrl+Shift+U`) | spostano colori, saturazione e luminosità |
| **Colore selettivo …** | modifica una gamma di **Colori** (rossi, gialli … neri) in ciano, magenta, giallo e nero, **Relativo** oppure **Assoluto** |
| **Sostituisci colori …** | sostituisce un **Colore precedente** (anche con il contagocce) con un **Nuovo colore**; **Intervallo**, tonalità, saturazione, luminosità |
| **Desatura** | converte in scala di grigi |
| **Miscelatore canale …** | per ogni **Canale di output**, mescola le proporzioni di rosso, verde, blu e una costante |
| **Inverti**, **Posterizza …** | negativo; riduce il numero di livelli tonali |

## Curva tonale {#dlg-tone-curve}

**Effetti > Regola > Curva tonale …** modifica la distribuzione della luminosità con una curva. Il valore di ingresso scorre in orizzontale, il valore di uscita in verticale; la diagonale significa "nessuna modifica".

1. Sotto **Canale attivo** scegliere RGB (tutti i canali) o un singolo canale (**Rosso**, **Verde**, **Blu**).
2. Fare clic sulla curva per impostare un punto e trascinarlo. Verso l'alto l'immagine diventa più chiara, verso il basso più scura. Una leggera forma a S aumenta il contrasto.
3. Per rimuovere un punto, trascinarlo lontano fuori dal campo. Restano sempre due punti.
4. **Ripristina canale attivo** reimposta solo la curva del canale selezionato.

![curva tonale con una curva a S nel canale RGB](img/dlg-tone-curve.jpg)

## Effetti bitmap {#dlg-bitmap-effects}

Nel menu **Bitmap** gli effetti sono ordinati per gruppi:

| Gruppo | Effetti |
|---|---|
| **Effetti 3D** | Rotazione 3D, Prospettiva, Sfera, Cilindro, Arricciatura pagina, Rilievo, Pizzica/Gonfia |
| **Tratti artistici** | Posterizza, Carboncino, Impressionismo, Acquerello, Carta graffiata, Carta ondulata, Blocco da schizzi, Pittura a olio |
| **Sfocatura** | Leviga, Ammorbidisci, Sfocatura gaussiana, Sfocatura di movimento, Sfocatura radiale, Sfocatura zoom |
| **Trasformazione colore** | Solarizzazione, Psichedelico, Mezzatinta |
| **Contorno** | Trova bordi, Rileva bordi, Traccia contorno |
| **Creativo** | Tessuto, Blocco di vetro, Cornice, Vetro fumé, Cristallizza, Mosaico, Vignettatura |
| **Distorci** | Pixel, Increspatura, Vortice, Vento, Piastrelle, Diffondi |
| **Disturbo** | Aggiungi disturbo, Rimuovi disturbo |
| **Nitidezza** | Nitidezza, Maschera di contrasto |

Ogni effetto con impostazioni apre una finestra di dialogo di anteprima con cursori. **Ripristina** ripristina i valori predefiniti. Ognuna di queste finestre di dialogo con tutti i campi, gli intervalli e i valori predefiniti è descritta nel capitolo [Effetti bitmap in dettaglio](19-bitmap-effekte.md); `F1` o **?** nella finestra di dialogo portano direttamente alla sezione corrispondente.

**Applicato a un'immagine**, l'effetto modifica direttamente i pixel.

**Applicato a un oggetto vettoriale, a un testo o a un gruppo**, l'effetto viene collegato come effetto live: l'oggetto resta modificabile. La finestra mobile **Effetti** elenca gli effetti dell'oggetto; lì li si può mostrare e nascondere, modificare, riordinare o eliminare, oppure convertirli definitivamente in una bitmap con **Applica effetti** (vedere [Effetti](07-effekte.md#docker-effects)).

### Finestre di dialogo speciali

**Cilindro**, **Arricciatura pagina** e **Cornice** (Creativo) hanno finestre di dialogo proprie: vedere [Cilindro](19-bitmap-effekte.md#fx-3d-cylinder), [Arricciatura pagina](19-bitmap-effekte.md#fx-3d-pagecurl) e [Cornice](19-bitmap-effekte.md#fx-creative-frame). Su una cornice SuperClip, l'effetto **Cornice** ritaglia il contenuto lungo il bordo calcolato.

### Disegnare e dipingere come a mano

**Blocco da schizzi**, **Carboncino**, **Acquerello** e **Impressionismo** lavorano come un artista: prima semplificano l'immagine (fogliame, reti e piccoli dettagli disordinati diventano superfici calme), poi disegnano i contorni e infine aggiungono tono, tratteggio o colore. Un controllo con lo stesso nome funziona allo stesso modo in tutti:

- **Dettagli (pochi – molti)**: a sinistra uno schizzo veloce delle forme grandi, a destra ogni dettaglio.
- **Scioltezza**: a sinistra linee pulite e continue, a destra tratti di schizzo sciolti con linee di ricerca.
- **Lasciare le luci / Cancellare le luci / Risparmiare le luci**: quanta parte delle aree chiare resta carta bianca.
- **Bordo aperto**: il disegno sfuma irregolarmente nella carta verso il bordo dell'immagine.

Nel **Blocco da schizzi** si controllano inoltre il tratteggio, la distanza del tratteggio, la direzione (seguendo la forma o sempre secondo l'**Angolo della mano**), il tratteggio incrociato nelle ombre, la **durezza della matita** da H (chiara e fine) a 6B (morbida e scura) e la struttura della carta. Il **Carboncino** aggiunge **Carboncino sulle superfici** e **Sfumare**; l'**Acquerello** aggiunge un **Disegno preparatorio a matita** che traspare attraverso le velature, e l'**Intensità del colore**.

L'**Impressionismo** ha in alto l'elenco **Stile**: Monet (da "Impressione, levar del sole": TANGENTA osserva prima l'immagine – ciò che è vicino ed essenziale viene elaborato, la lontananza solo accennata nella foschia –, stende un sottile fondo con pochi segni mirati e poi dipinge il tutto con il trasferimento di stile, con la pennellata del dipinto di Monet; **Pennellata del modello** imposta con quale intensità, **Colori (foto – modello)** se restano i colori della foto o si usa l'armonia cromatica di Monet), Renoir (morbido e caldo), Pissarro (tratti fitti e incrociati), Sisley (chiaro e freddo), Van Gogh (pennellate lunghe e ampie con contorni), Seurat (punti di colore puro) e Cézanne (piani di colore obliqui con contorni blu). **Lunghezza del tratto** e **Ombre colorate** partono dallo stile scelto (al centro = come il pittore); **Tela visibile** e **Contorni** si aggiungono.

**Modelli di disegno:** Blocco da schizzi, Carboncino e il disegno preparatorio dell'Acquerello tracciano i contorni come a mano con i modelli “Informative Drawings” (licenza MIT); con il modello di profondità “Depth Anything V2” (Apache-2.0) TANGENTA riconosce che cosa sta in primo piano e che cosa in lontananza va solo accennato. Se mancano, la finestra di dialogo mostra in alto **Scarica i modelli di disegno**: due modelli di disegno di circa 17 MB ciascuno e il modello di profondità di circa 27 MB, in tutto circa 61 MB, scaricati una sola volta e verificati con una somma di controllo. Senza i modelli TANGENTA calcola le linee da sé; tutti i controlli funzionano comunque. Gli effetti vengono calcolati in background: il puntatore del mouse mostra la clessidra e sotto l'anteprima scorre una barra di avanzamento.

[Video: Effetti bitmap in sintesi: 8 effetti su una foto](https://www.youtube.com/watch?v=zhL5F3JGeNI)

[Video: Foto con cornice sfrangiata e tinta rossa – effetto cornice e moltiplica](https://www.youtube.com/watch?v=ErBpKuSLqDo)

### Disegna con l’IA {#dlg-ai-art}

**Bitmap > Tratti artistici > Disegna con l’IA …** è il secondo parere rispetto ai tratti calcolati: un modello di immagini (OpenAI o Google Gemini, accesso come in [Ottimizza immagine con IA](#dlg-ai-image)) ridisegna l'immagine.

- **Stile**: **Schizzo a matita**, **Disegno a carboncino**, **Disegno a china**, **Acquerello** oppure **Impressionismo** con **Nello stile di** Monet, Renoir, Pissarro, Sisley, van Gogh, Seurat o Cézanne.
- **Impostazioni**: cursori come per i tratti calcolati, a seconda dello stile, ad es. **Dettagli**, **Contorni**/**Bordo**, **Scioltezza**, **Tratteggio**, **Durezza**, **Sfumino**, **Acqua**, **Intensità del colore**, **Dimensione del tratto**, **Lunghezza del tratto** e **Luci**. I modelli di immagini non hanno cursori di stile propri; TANGENTA scrive l'impostazione come istruzione nella richiesta. Al centro (predefinito) non viene aggiunto nulla, verso le estremità in modo sempre più marcato. L'effetto è quindi meno preciso che con gli effetti calcolati. **Vicinanza alla foto** vale per tutti gli stili: basso = interpretazione libera del soggetto, alto = forme e dettagli come nella foto (con gpt-image-1 anche l'impostazione "input_fidelity"). I cursori vengono memorizzati per ogni stile.
- **Richiesta**: in aggiunta, ad es. "sfondo solo accennato".
- **Disegna** invia l'immagine all'IA; ogni ulteriore richiesta produce una nuova **variante**, con l'originale a sinistra per il confronto.
- **Applica** sostituisce i pixel dell'immagine (si può annullare). Le immagini scontornate restano scontornate.

L'IA mantiene composizione e proporzioni, ma inventa di nuovo i dettagli. Gli effetti calcolati invece funzionano senza Internet, esattamente sull'originale e come effetti live.

## SuperTrace e Ricalco rapido {#dlg-trace}

> **Procedura:** passo dopo passo in [Vettorizzare un logo o uno schizzo](18-ablaeufe.md#workflow-trace).

SuperTrace converte un'immagine a pixel in curve vettoriali, ad esempio un logo scansionato.

- **Bitmap > Ricalco rapido** ricalca senza finestra di dialogo. Quale preimpostazione usa si sceglie sotto **Strumenti > Opzioni > Area di lavoro > SuperTrace** (**Ricalco rapido:** "Ultimo usato" o un tipo di immagine fisso). Lì **Prestazioni** controlla anche quanto viene ridotta prima l'immagine (più veloce oppure più preciso).
- **Bitmap > Ricalco contorno** apre la finestra di dialogo **SuperTrace** con una preimpostazione: **Disegno al tratto**, **Logo**, **Logo dettagliato**, **Clipart**, **Immagine di bassa qualità** oppure **Immagine di alta qualità**.

![Finestra di dialogo SuperTrace con anteprima prima e dopo](img/dlg-trace.jpg)

### Anteprima

In alto si sceglie l'**Anteprima**: **Prima e dopo**, **Anteprima grande** oppure **Sovrapposizione wireframe** (con **Trasparenza** regolabile). La rotellina del mouse esegue lo zoom e si sposta la vista con il mouse; ci sono inoltre pulsanti per Zoom avanti, Zoom indietro e Adatta intera immagine.

### Scheda Impostazioni

| Impostazione | Effetto |
|---|---|
| **Tipo di immagine** | preimpostazione come sopra; imposta di conseguenza tutti i cursori |
| **Dettaglio** | Un dettaglio basso fonde le piccole macchie con l'ambiente circostante. |
| **Levigatura** | Leviga i contorni e risparmia nodi. |
| **Arrotondamento angoli** | Valori più alti arrotondano gli angoli. |
| **Elimina immagine originale** | L'immagine viene rimossa dopo il ricalco. |
| **Rimuovi sfondo** | Tralascia il colore di sfondo: **Scegli colore automaticamente** (il colore più frequente sul bordo) oppure **Specifica colore:** (campione di colore o contagocce, poi fare clic nell'anteprima) |
| **Rimuovi colore dall'intera immagine** | Senza segno di spunta scompaiono solo le aree di questo colore che toccano il bordo dell'immagine. |
| **Unisci gli oggetti adiacenti dello stesso colore** | meno curve, più grandi |
| **Rimuovi sovrapposizione oggetti** | Ogni area di colore si trova solo nella propria zona invece di essere sovrapposta alle altre. |
| **Raggruppa oggetti per colore** | Le curve dello stesso colore finiscono in un gruppo. |
| **Riconosci sfumature** | Le sfumature di colore diventano veri riempimenti sfumati invece di molti livelli di colore. Per i loghi con sfondo, attivare prima **Rimuovi sfondo**. Con **Linee di contorno** si evitano così linee in corrispondenza dei livelli di colore di una sfumatura. |

In alto a destra si sceglie il **Tipo di ricalco**:

- **Contorno (aree)**: aree colorate, come descritto sopra.
- **Linea centrale (tratti)**: le linee scure diventano tratti lungo il loro centro, con uno spessore del contorno regolabile. Adatto a disegni al tratto, piani e scrittura a mano.
- **Linee di contorno (solo contorni)**: solo i contorni delle aree come linee, ad esempio per plotter da taglio o laser.

Mentre TANGENTA ricalcola dopo una modifica, l'anteprima mostra **Ricalcolo in corso …**; in seguito mostra lo stato attuale.

### Scheda Colori

Sotto **Numero di colori** si imposta quanti colori vengono usati per il ricalco; **Ordina per** ordina l'elenco per **Frequenza** oppure **Somiglianza**. Selezionare più colori e fare clic su **Unisci** per riunirli in un unico colore; **Modifica …** modifica il colore selezionato.

### Risultato

**Dettagli risultato ricalco** mostra il numero di curve, nodi e colori. Con i pulsanti **Annulla** e **Ripristina** si torna indietro e avanti all'interno della finestra di dialogo, **Reimposta** ripristina la preimpostazione, **Opzioni …** apre le opzioni di SuperTrace e **Guida** mostra brevi istruzioni. **OK** crea le curve come gruppo.

[Video: Contorno dell'immagine per laser e plotter da taglio: linea di taglio attorno a una figura](https://www.youtube.com/watch?v=NNYndGIMJc4)

## Vettorizzazione linea centrale {#trace-centerline}

**Bitmap > Vettorizzazione linea centrale …** trasforma disegni al tratto, piani, scrittura a mano o firme in linee aperte lungo il centro dei tratti, a differenza di SuperTrace, che ricalca i contorni come aree. Le linee ricevono come contorno lo spessore del tratto misurato e terminazioni arrotondate.

| Impostazione | Effetto |
|---|---|
| **Soglia (0 = automatica):** | da quale luminosità un pixel conta come tratto; 0 determina la soglia automaticamente |
| **Linea più corta (pixel):** | i pezzi più corti vengono scartati (puntini, sfilacciature) |
| **Levigatura:** | più alto = meno nodi, linee più calme |
| **Stessa larghezza (1/0):** | 1: un unico spessore del contorno comune in una curva; 0: ogni linea con il proprio spessore come curva separata |

L'anteprima mostra l'immagine attenuata con le linee trovate in rosso. Il risultato viene collocato sopra l'immagine; gli incroci dividono le linee in sottotracciati separati.

## Genera immagine con IA {#dlg-ai-generate}

**Bitmap > Genera immagine con IA …** fa dipingere a un modello di immagini un'immagine secondo la propria descrizione: una foto, un'illustrazione, un acquerello. È utile quando la [Ricerca immagini](10-bildersuche.md#dlg-image-search) non trova una foto libera adatta. In «Semplice» la stessa finestra di dialogo si apre dalla scheda **Elementi**, dalla scheda **IA** e con **Immagine IA …** nella barra contestuale di una cornice foto vuota, vedere [Genera immagine con IA in «Semplice»](21-einfach.md#simple-elemente-ai).

1. Sotto **Cosa deve mostrare l’immagine?** descrivere il soggetto con parole proprie, ad esempio «Campo di girasoli nella luce della sera, sullo sfondo le montagne». Basta l'italiano. `Enter` genera le immagini, `Shift+Enter` inizia una nuova riga.
2. Scegliere lo **Stile**: **Foto**, **Illustrazione**, **Acquerello**, **Piatto** (forme semplici in colori netti, senza sfumature), **3D**, **Disegno**, **Pittura a olio** o **Fumetto**.
3. Controllare le **Proporzioni:** (vedere sotto) e scegliere in **Varianti:** quante immagini dipinge l'IA: 1, 2, 3 o 4.
4. Fare clic su **Genera immagini**. La [finestra di avanzamento](09-ki.md#ai-progress) mostra che cosa succede; lì si può annullare la richiesta. L'IA impiega di solito da mezzo minuto a due minuti.
5. In **Varianti** fare clic sull'immagine migliore. **Genera altre varianti** interroga di nuovo l'IA; le varianti precedenti restano.
6. Inserire la variante con uno dei pulsanti in basso. Un doppio clic su una variante ha lo stesso effetto del pulsante in grassetto.

| Proporzioni | Preselezionate se … |
|---|---|
| **Come la cornice** | è selezionata una cornice foto |
| **Come l’immagine** | è selezionata un'immagine |
| **Come la pagina**, ad esempio «(A4 Verticale)» | non è selezionato nulla di tutto ciò |
| **Quadrato (1:1)**, **Orizzontale (3:2)**, **Verticale (2:3)**, **Panoramico (16:9)** | a libera scelta |

OpenAI dipinge immagini di 1024 × 1024, 1536 × 1024 o 1024 × 1536 pixel; TANGENTA ordina il formato più vicino e lo ritaglia al centro sulle proporzioni scelte. A Google Gemini vengono trasmesse le proporzioni.

| Pulsante | Effetto |
|---|---|
| **Inserisci** o **Inserisci come nuova immagine** | La variante va al centro della pagina come nuova immagine: con le proporzioni della pagina grande quanto la pagina, altrimenti al massimo il 60 % della pagina. |
| **Metti nella cornice** (è selezionata una cornice foto) | La variante riempie la cornice. Un doppio clic sulla cornice seleziona l'immagine al suo interno, per spostarla. |
| **Sostituisci immagine** (è selezionata un'immagine) | La variante sostituisce i pixel dell'immagine. Posizione, dimensione, cornice ed effetti restano; se le proporzioni sono diverse, TANGENTA ritaglia al centro. |

L'inserimento è un passaggio di annullamento. Il nome dell'immagine (scheda **Livelli** o Gestione oggetti) ne indica l'origine, ad esempio «Immagine IA (OpenAI, gpt-image-2): Campo di girasoli nella luce della sera». La descrizione diventa il [testo alternativo](04-objekte.md#dlg-alt-text) dell'immagine.

### Per la stampa: aumentare la risoluzione

Un'immagine dell'IA ha al massimo circa 1500 pixel. Su un foglio A4 sono circa 125 dpi; per la stampa servono circa 300 dpi. Per i formati carta la finestra di dialogo indica quindi sotto il pulsante quanti dpi ha l'immagine alla dimensione scelta e offre **Poi aumenta la risoluzione per la stampa** (attivato; TANGENTA ricorda la scelta). Se la casella è spuntata e l'immagine è sotto i 300 dpi, dopo l'inserimento si apre [Aumenta risoluzione con IA](#dlg-ai-upscale) con la nuova immagine. L'aumento della risoluzione avviene sul proprio computer e non costa nulla. Con i formati per lo schermo in pixel (Instagram, presentazione) l'opzione manca: lì l'immagine dell'IA basta.

### Accesso IA, dati e costi

- La finestra di dialogo richiede un [accesso IA](09-ki.md#dlg-ai-accounts) a **OpenAI** o **Google Gemini** con chiave API, come [Ottimizza immagine con IA](#dlg-ai-image). Sotto **Accesso IA:** si scelgono accesso, modello di immagini e, per OpenAI, la qualità (**Alta**, **Media** come predefinita, **Bassa**). Senza un accesso adatto la finestra di dialogo mostra una nota con **Configura IA …**.
- Sopra il pulsante **Genera immagini** è indicato dove va la descrizione: la descrizione (con lo stile, integrata in inglese) viene inviata al fornitore scelto ed elaborata lì. TANGENTA non invia alcuna immagine del documento.
- La fatturazione avviene in base al consumo presso il fornitore, non tramite TANGENTA. Ogni variante è un'immagine a sé: 4 varianti costano circa il doppio di 2. OpenAI dipinge tutte le varianti in un'unica richiesta, Gemini una dopo l'altra.
- L'IA non inserisce scritte nell'immagine, a meno che la descrizione non lo chieda. Titoli e testi è meglio sovrapporli come testo in TANGENTA: restano nitidi e modificabili.

> **Attenzione:** Controllare con cura le immagini dell'IA prima della stampa, soprattutto mani, volti e scritte. Per le immagini dell'IA valgono le condizioni d'uso del fornitore.

## Ottimizza immagine con IA {#dlg-ai-image}

**Bitmap > Ottimizza immagine con IA …** migliora una foto selezionata con un servizio di IA. Sotto **Metodo** si sceglie tra due approcci:

- **L'IA elabora l'immagine**: un modello di immagini (OpenAI o Google Gemini) elabora una copia dell'immagine. TANGENTA trasferisce il risultato sull'originale.
- **L'IA suggerisce i valori dei cursori**: l'IA vede una copia ridotta e suggerisce solo i valori dei cursori; il calcolo avviene in TANGENTA sull'originale. Veloce ed economico, ma limitato a questi cursori.

Entrambi i metodi richiedono un [accesso IA](09-ki.md#dlg-ai-accounts) con una propria chiave API. **Configura …** accanto al campo **Accesso IA** apre direttamente **Strumenti > Opzioni > Globale > IA**.

![Finestra di dialogo Ottimizza immagine con IA, metodo "L'IA elabora l'immagine"](img/dlg-ai-image.jpg)

### Perché il campo Accesso IA è disattivato

Il campo è bloccato se non è configurato un accesso adatto. La finestra di dialogo mostra allora una nota.

- L'accesso **Claude (abbonamento tramite Claude Code)** non può trasmettere immagini e non compare mai qui.
- Per **L'IA elabora l'immagine** compaiono solo gli accessi **OpenAI** e **Google Gemini**, perché solo questi offrono un modello di immagini.
- Per **L'IA suggerisce i valori dei cursori** sono adatti anche Claude con chiave API, DeepSeek, Ollama e LiteLLM, a condizione che il modello selezionato possa vedere le immagini.

### L'IA elabora l'immagine

1. Scegliere l'**Accesso IA** e, sotto **Modello di immagini**, il modello del fornitore (per OpenAI ad esempio gpt-image-2, gpt-image-1.5, gpt-image-1-mini; per Gemini gemini-2.5-flash-image o gemini-3-pro-image-preview). Si possono digitare nomi di modello propri. Per OpenAI si sceglie inoltre la qualità **Alta**, **Media** o **Bassa**: più alta è più precisa, richiede più tempo e costa di più.
2. Sotto **Obiettivo** scegliere l'aspetto desiderato: **Naturale ed equilibrato**, **Vivace, colori intensi**, **Caldo**, **Freddo**, **Luminoso e allegro**, **Suggestivo, più scuro** oppure **Per la stampa**.
3. Sotto **Migliora** spuntare i compiti:
    - **Rimuovi dominante di colore, bilanciamento del bianco**
    - **Esposizione e contrasto**
    - **Colori naturali e vivaci**
    - **Esalta il cielo**
    - **Nitidezza, evidenzia i dettagli**
    - **Rimuovi disturbo**
    - **Leviga la pelle (ritratto)**
    - **Restaura foto vecchia**
    - **Colora foto in bianco e nero**
4. Sotto **Richiesta** si può inoltre descrivere con parole proprie che cosa deve cambiare, ad esempio "cielo un po' più blu, volti più chiari".
5. Sotto **Applica** scegliere come il risultato entra nell'immagine (vedere sotto).
6. Fare clic su **Fai elaborare all'IA** (Invio nel campo **Richiesta** ha lo stesso effetto). La risposta richiede di solito da mezzo minuto a due minuti.

#### Applica: colore e luce o immagine IA

- **Trasferisci colore e luce sull'originale**: l'originale mantiene piena risoluzione, profondità di colore e nitidezza. Vengono trasferiti i colori, il bilanciamento del bianco, l'esposizione e le correzioni su ampie aree dell'IA. È l'impostazione predefinita.
- **Applica immagine IA**: l'immagine dell'IA sostituisce l'originale. Ha al massimo 1536 pixel e viene ingrandita alle dimensioni originali; i dettagli possono cambiare.

I compiti nitidezza, rimozione del disturbo, levigatura della pelle, restauro e colorazione modificano il contenuto dell'immagine. Non si possono trasferire come colore e luce: se se ne spunta uno, TANGENTA imposta automaticamente **Applica** su **Applica immagine IA**.

> **Suggerimento:** Se l'IA ha spostato o ridisegnato l'immagine, la finestra di dialogo lo segnala. Con "colore e luce" vengono allora trasferiti soprattutto il colore e la luminosità complessivi.

#### Varianti, intensità e regolazione fine

Ogni ulteriore clic su **Altra variante** invia una nuova richiesta e crea un'altra variante. Sotto **Variante** si confrontano tutti i risultati.

| Cursore | Effetto |
|---|---|
| **Intensità (%)** | 0 % = originale, 100 % = il risultato dell'IA, fino a 150 % amplificato |
| **Locale (%)** | solo con "colore e luce": con quale finezza vengono trasferite le correzioni su ampie aree dell'IA (cielo, zone schiarite); 0 = un'unica mappatura dei colori per l'intera immagine |
| Temperatura, Tinta, Saturazione, Luminosità, Contrasto, Luci, Ombre, Toni medi | regolazione fine come nell'[Editor regolazione immagine](#dlg-image-adjust) |
| **Estendi prima i livelli tonali (come Regolazione automatica)** | correzione tonale automatica prima dei cursori |

**OK** applica all'immagine la variante selezionata con tutti i cursori.

### L'IA suggerisce i valori dei cursori

1. Scegliere l'**Accesso IA**, l'**Obiettivo** e, sotto **L'IA può modificare**, le aree consentite: **Dominante di colore (temperatura, tinta)**, **Esposizione e contrasto**, **Saturazione**.
2. Se necessario, inserire una **Richiesta**.
3. Fare clic su **Chiedi all'IA**. L'IA imposta i cursori; sotto il pulsante compare un commento dell'IA.
4. Se necessario, regolare i cursori oppure fare clic su **Chiedi di nuovo all'IA**. **OK** applica i valori.

### Costi

La fatturazione avviene in base all'uso presso il fornitore, non tramite TANGENTA. Per l'elaborazione delle immagini TANGENTA invia l'immagine con al massimo 1536 pixel; per i suggerimenti dei cursori, una copia ridotta.

## Aumenta risoluzione con IA {#dlg-ai-upscale}

> **Procedura:** passo dopo passo in [Aumentare la risoluzione delle immagini per la stampa](18-ablaeufe.md#workflow-upscale).

Una foto che in stampa appare grande ha bisogno di molti pixel: circa 300 dpi alla dimensione stampata. Se ne ha troppo pochi, appare sfocata o sgranata. **Bitmap > Aumenta risoluzione con IA …** ricalcola l'immagine con più pixel. Un'IA aggiunge dettagli fini che mancano nell'originale; il risultato è più nitido di un normale ingrandimento.

- La dimensione sulla pagina resta esattamente la stessa. Vengono sostituiti solo i pixel; cornice, ritaglio, rotazione ed effetti restano come sono.
- Tutto viene calcolato sul proprio computer. Nessuna immagine lascia il computer e non ci sono costi.
- Un JPEG resta un JPEG (alta qualità), un'immagine con trasparenza viene salvata come PNG. Così i file mantengono dimensioni ragionevoli.

Selezionare un'immagine e aprire la finestra di dialogo. In «Semplice» si può usare anche **Aumenta risoluzione** nella barra contestuale o nella scheda **IA**.

| Campo | Significato |
|---|---|
| **Immagine:** | pixel dell'immagine e sua dimensione sulla pagina in mm |
| **Risoluzione:** | la risoluzione effettiva in dpi a questa dimensione |
| **Obiettivo:** | **Per la stampa: 300 dpi** (predefinito), **Per stampe grandi: 400 dpi**, **Dimensione doppia (2 ×)** oppure **Dimensione quadrupla (4 ×)**. Sotto sono indicati i nuovi pixel, il fattore, la nuova risoluzione e la dimensione approssimativa del file. Se l'immagine raggiunge già l'obiettivo, la finestra di dialogo segnala «non c’è nulla da fare». TANGENTA non ingrandisce più di otto volte. |
| **Qualità:** | **Qualità migliore (foto)**: modello Real-ESRGAN x4plus, per le foto. **Veloce**: modello Real-ESRGAN General x4v3, circa dieci volte più veloce, un po' più morbido. Sotto è indicato quanto tempo serve all'incirca e se calcola il processore o la scheda grafica. |
| **Immagini:** | **Solo l’immagine selezionata** oppure **Tutte le immagini sotto … dpi** nel documento. La soglia è 300 dpi; la finestra di dialogo indica quante immagini sono al di sotto. Vengono contate tutte le pagine, la pagina master e tutte le lingue di un documento multilingue, ciascuna con la sua dimensione sulla pagina. |

**Anteprima:** a sinistra la finestra di dialogo mostra il centro dell'immagine alla risoluzione di destinazione, pixel per pixel: a sinistra senza IA (solo ingrandito), a destra con IA. Così si vede prima del calcolo che cosa apporta l'IA.

**Aumenta risoluzione** avvia il calcolo. Una finestra di avanzamento mostra lo stato, con più immagini ad esempio «Aumento della risoluzione con IA: immagine 2 di 5 …». Dopo **Annulla** tutte le immagini restano come erano. Tutte le immagini elaborate formano insieme un unico passaggio di annullamento. Al termine la barra di stato indica quante immagini sono state elaborate.

**Quale qualità?** Se calcola una scheda grafica dedicata (vedere [Scheda grafica per i modelli IA](09-ki.md#ai-gpu)), è preselezionata **Qualità migliore (foto)**, altrimenti **Veloce**. Sul processore «Qualità migliore» può richiedere facilmente mezz'ora per una foto grande; «Veloce» basta per la maggior parte degli stampati. L'indicazione del tempo si basa su misurazioni fatte sul proprio computer e diventa più precisa a ogni esecuzione.

**Modelli:** l'installazione tipica include i due modelli Real-ESRGAN (licenza BSD-3-Clause). Se mancano, la finestra di dialogo mostra **Scarica i modelli**: TANGENTA li scarica una volta da Internet, li verifica e li salva nella cartella dei modelli. Le immagini non vengono trasmesse.

> **Suggerimento:** Quali immagini sono troppo piccole lo rivelano anche la verifica preliminare di **Condividi come PDF** (con CMYK e PDF/X: bitmap sotto i 150 dpi) e il rapporto di [Raccogli per l'output](12-dateien.md#collect-output) (immagini sotto i 200 dpi). Entrambi indicano **Bitmap > Aumenta risoluzione con IA …** come rimedio.

> **Attenzione:** L'IA inventa i dettagli. Con scritte nell'immagine, volti e motivi fini può sbagliare. Controllare il risultato nell'anteprima e con lo zoom al 100 %.

## Estendi l’immagine con l’IA {#dlg-ai-expand}

**Bitmap > Estendi l’immagine con l’IA …** dipinge su una foto un bordo mancante, in armonia con l'immagine: più cielo, più prato, la continuazione di un muro. Nell'impaginazione serve spesso: una foto verticale deve riempire una cornice orizzontale, oppure al bordo della pagina mancano per la stampa alcuni millimetri di abbondanza.

L'originale viene mantenuto pixel per pixel. Solo ai bordi estesi si fonde morbidamente con il nuovo bordo in una stretta fascia. L'immagine cresce del nuovo bordo e resta al suo posto.

| Impostazione | Significato |
|---|---|
| **Estendi** | **Riempi la cornice**: fino alla cornice, se l'immagine si trova in una cornice SuperClip o se la sua cornice è stata ingrandita con lo strumento Modella. **Fino al bordo pagina con abbondanza**: sui lati vicini al bordo della pagina, oltre il bordo. **Proporzioni**: in modo uniforme su entrambi i lati, ad es. a 16:9 o al formato A. **Libero**: valori propri per ogni lato. |
| **Abbondanza** | di quanto l'immagine sporge oltre il bordo della pagina (le tipografie vogliono di solito 2 o 3 mm) |
| **Nuovo bordo** | Sinistra, Alto, Destra, Basso in mm, come appaiono nel documento. Modificando qui un valore si passa a **Libero**. Sotto si vedono la nuova dimensione in mm e pixel e la quota del nuovo bordo sulla superficie. |
| **Nel nuovo bordo** | vuoto = continua l'immagine in modo coerente; altrimenti una richiesta, ad es. "più cielo con nuvole" |
| **Accesso IA**, **Modello di immagini** | accesso a OpenAI o Google Gemini con chiave API, come in [Ottimizza immagine con IA](#dlg-ai-image) |

**Estendi** invia l'immagine all'IA; la finestra di avanzamento mostra che cosa sta succedendo. Ogni ulteriore richiesta (**Altra variante**) produce una nuova variante; si sfogliano con le frecce. **Applica** inserisce la variante mostrata; **Modifica > Annulla** ripristina l'immagine originale.

Buono a sapersi:

- L'IA lavora con al massimo circa 1500 pixel. Con foto grandi il nuovo bordo è quindi meno nitido dell'originale; per pochi millimetri di abbondanza non si nota.
- Più il nuovo bordo è grande rispetto all'immagine, più l'IA deve inventare. Se è più grande dell'immagine stessa, la finestra di dialogo avvisa.
- Per l'abbondanza senza IA, l'imposizione offre **Completa l’abbondanza mancante (rifletti il bordo pagina)**, vedere [Preparare per la stampa](12-dateien.md#print-ready).

## Assistente di scontorno {#dlg-cutout-assistant}

> **Procedura:** passo dopo passo in [Scontornare un'immagine](18-ablaeufe.md#workflow-cutout).

**Bitmap > Assistente di scontorno …** rimuove lo sfondo di una foto. Provare prima l'IA: **Scontorna con IA** trova il soggetto e lo marca. Se non è del tutto corretto, ritoccare a mano oppure marcare tutto a mano: si dipinge una fascia sopra il bordo, si riempie l'interno e TANGENTA calcola l'opacità di ogni pixel nella fascia. I capelli sottili vengono preservati e gli aloni di colore del vecchio sfondo si possono rimuovere.

![Assistente di scontorno con una fascia verde attorno a una persona con capelli](img/dlg-cutout-assistant.jpg)

### Scontorna con IA {#dlg-cutout}

In alto nell'assistente scegliere il **Metodo** e fare clic su **Scontorna con IA**:

- **Locale, al pixel (offline)**: un modello di scontorno trova il soggetto sul proprio computer. Nessuna immagine lascia il computer.
- **OpenAI (contorno dal cloud)**: invia l'immagine a OpenAI (gpt-image-1.5). Viene usato solo il contorno; i colori restano quelli dell'originale. Ciò richiede un accesso OpenAI con chiave API; OpenAI fattura i costi.

L'IA posa la fascia verde sopra il bordo e riempie il soggetto; l'anteprima compare subito. Controllare i bordi su sfondi diversi e ingranditi. Dove manca qualcosa o è rimasto troppo, ritoccare con gli strumenti sotto (vedere i passaggi). `Ctrl+Z` rimuove di nuovo la marcatura dell'IA.

La prima volta che si scontorna in locale, TANGENTA chiede se deve scaricare una volta il modello **BiRefNet** (circa 224 MB, licenza MIT). Il file viene verificato e salvato nella cartella dei dati del programma sotto `models`. Dopo di che lo scontorno funziona senza Internet.

> **Nota:** Lo scontorno locale richiede ONNX Runtime. È incluso nei pacchetti per Windows, Linux e Mac con Apple silicon; sui Mac con processore Intel lo si installa da sé (vedere [Domande frequenti](16-fragen.md)). Lo scontorno a mano funziona anche senza.

### Procedura a mano

1. **Disegna bordo**: trascinare una fascia sul bordo dell'oggetto, metà sull'oggetto e metà sullo sfondo. Per capelli e pelliccia dipingere più largo, in modo che tutte le ciocche sottili si trovino nella fascia verde. Il bordo dell'immagine chiude la fascia.
2. **Riempimento**: fare clic all'interno del bordo (non sulla fascia) per riempire l'oggetto. Se poi è riempita quasi tutta l'immagine, il bordo ha un'apertura: annullare il passaggio, chiudere l'apertura con **Disegna bordo** e riempire di nuovo.
3. Fare clic su **Anteprima**. TANGENTA calcola i bordi; una barra di avanzamento mostra lo stato. Una volta calcolata, l'anteprima viene ricalcolata automaticamente dopo ogni modifica.
4. Controllare il risultato su sfondi diversi. Se manca qualcosa o è rimasto dello sfondo, correggere lì il bordo con **Disegna bordo** e la **Gomma** e riempire di nuovo con **Riempimento**.
5. Scegliere il **Risultato** e fare clic su **OK**.

### Strumenti

| Strumento | Effetto |
|---|---|
| **Disegna bordo** | dipinge la fascia verde sul bordo |
| **Gomma** | cancella il bordo disegnato e il riempimento |
| **Riempimento** | riempie l'interno del bordo |
| **Mano** | sposta l'immagine; anche tenendo premuta la `barra spaziatrice` o con il tasto centrale del mouse |

Sotto **Opzioni strumento** si imposta la **Dimensione punta** in pixel; i tasti `[` e `]` la riducono e la aumentano. La rotellina del mouse esegue lo zoom; i pulsanti sopra l'immagine ingrandiscono, riducono e mostrano l'immagine in **Dimensioni originali (1:1)** oppure come **Immagine intera**. L'area **Suggerimenti** spiega lo strumento selezionato.

### Anteprima

- **Mostra marcatura**, **Mostra riempimento**: mostrano o nascondono la fascia e il riempimento.
- **Mostra immagine originale**: mostra l'immagine invariata.
- **Sfondo**: **Scacchiera**, **Bianco**, **Nero**, **Grigio** oppure **Verde**. Controllare i bordi su sfondi chiari e scuri: così emergono aloni e resti.

### Bordi

| Impostazione | Effetto |
|---|---|
| **Rimuovi alone di colore** | I bordi semitrasparenti (capelli) assumono il colore dell'oggetto invece di quello del vecchio sfondo. |
| **Sposta bordo** | sposta il bordo verso l'interno (−) o verso l'esterno (+), in pixel; contro gli aloni chiari o scuri |
| **Bordo morbido** | rende il bordo più morbido |
| **Durezza bordo** | rende più nette le transizioni semitrasparenti |

### Risultato

- **Ritaglio**: l'immagine viene sostituita dal soggetto scontornato.
- **Ritaglio e immagine originale**: il soggetto viene collocato come copia nella stessa posizione sopra l'originale invariato.

### Annullare

Nell'assistente `Ctrl+Z` annulla l'ultimo passaggio e `Ctrl+Y` lo ripete (anche tramite i pulsanti sotto l'immagine). **Ripristina** elimina tutte le marcature. Dopo **OK**, l'intero scontorno è un unico passaggio di annullamento nel documento.
