# Effetti bitmap in dettaglio

Questo capitolo descrive ogni finestra di dialogo di effetto dei menu **Bitmap** ed **Effetti** con tutti i campi, i relativi intervalli, i valori predefiniti e gli effetti. Una panoramica dei gruppi si trova in [Effetti bitmap](08-bitmaps.md#dlg-bitmap-effects).

## Come funzionano le finestre di dialogo

Tutte le finestre di dialogo degli effetti hanno la stessa struttura (vedere anche [Finestre di dialogo con anteprima](08-bitmaps.md)):

- A sinistra si trova l'anteprima, a destra i campi e sotto di essi un istogramma del risultato. Sotto l'anteprima si passa da **Solo risultato** a **Prima/dopo** e viceversa. In Prima/dopo il lato sinistro mostra l'originale; la linea di divisione si può trascinare oppure spostare con un clic nell'immagine. **−**, **+** e **Immagine intera** eseguono lo zoom, così come la rotellina del mouse; con l'immagine ingrandita si sposta la porzione visibile trascinando, un doppio clic mostra di nuovo l'intera immagine.
- Cursore e campo numerico vanno insieme: trascinare il cursore oppure digitare il valore. I campi con «(1/0)» nel nome sono interruttori: 1 = attivato, 0 = disattivato. Le finestre di dialogo con molti cursori li mostrano in un'area scorrevole.
- Un clic su un campione di colore apre la [selezione del colore](05-fuellung-kontur.md#dlg-color).
- **Ripristina** ripristina i valori predefiniti indicati nelle tabelle sotto. Solo le finestre di dialogo **Cilindro** e **Arricciatura pagina** non hanno questo pulsante.
- **OK** applica l'effetto, **Annulla** lo scarta.
- **Su un'immagine** l'effetto modifica i pixel a piena risoluzione. Si tratta di un unico passaggio di annullamento (`Ctrl+Z`). Gli effetti più impegnativi vengono calcolati in background; se ci vuole più tempo, compare una finestra di avanzamento con **Annulla**.
- **Su un oggetto vettoriale, un testo o un gruppo** l'effetto viene collegato come effetto live; l'oggetto resta modificabile. Nella finestra mobile **Effetti** lo si riapre con un doppio clic, lo si disattiva, se ne cambia l'ordine o lo si elimina (vedere [Effetti](07-effekte.md#docker-effects)).
- **Valori in pixel** (indicati nelle tabelle con «pixel» nell'intervallo): su un'immagine si riferiscono ai pixel di quell'immagine. Negli effetti live si riferiscono a 300 dpi, cioè circa 12 pixel per millimetro. Se TANGENTA rasterizza in modo più fine o più grossolano a seconda dello zoom o dell'output, ricalcola questi valori di conseguenza, in modo che l'effetto mantenga la stessa dimensione.
- Gli effetti con componente casuale (ad esempio Aggiungi disturbo, Diffondi, Vento, Piastrelle, Cristallizza) producono con gli stessi valori sempre lo stesso motivo.
- Sotto **Strumenti > Opzioni > Globale > Effetti bitmap** si stabilisce con quale anteprima si aprono le finestre di dialogo (**Modalità di anteprima all'apertura**) e se mostrano gli ultimi valori usati.

## Modalità {#fx-group-mode}

Sotto **Bitmap > Modalità** si convertono i colori di un'immagine. **Scala di grigi (8 bit)** e **Scala di grigi (16 bit)** agiscono senza finestra di dialogo: ogni pixel diventa grigio secondo la sua luminosità, a 8 bit arrotondato a 256 livelli.

### Bianco e nero {#fx-mode-bw}

**Bitmap > Modalità > Bianco e nero (1 bit) …**

Trasforma l'immagine in puro bianco e nero. Le aree trasparenti restano trasparenti.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Soglia:** | da 0 a 255 (128) | I pixel la cui luminosità raggiunge questo valore diventano bianchi, tutti gli altri neri. Più alto = più nero. |

Se si perdono sottili linee scure, aumentare la soglia; se l'immagine diventa troppo scura, abbassarla.

### Bicromia {#fx-mode-duotone}

**Bitmap > Modalità > Bicromia (8 bit) …** e **Bitmap > Modalità > Bicromia (16 bit) …**

Riproduce l'immagine, secondo la sua luminosità, con due inchiostri da stampa su carta bianca; i colori si sovrappongono come nella stampa. Il colore 1 copre le ombre, il colore 2 i toni medi. Entrambe le voci di menu aprono la stessa finestra di dialogo: a 8 bit il risultato viene arrotondato a 256 livelli per canale, a 16 bit mantiene la piena profondità.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Colore 1 (ombre):** | campione di colore (#000000, nero) | colore dei toni scuri |
| **Colore 2:** | campione di colore (#965f28, un marrone) | colore dei toni medi |
| **Peso colore 2:** | da 0 a 100 (50) | Più alto = il colore 2 diventa più intenso e si estende più verso i chiari, il colore 1 si ritira nei toni più profondi. Più basso = più colore 1. |

## Regola e Correzione {#fx-group-adjust}

**Effetti > Regola** ed **Effetti > Correzione** contengono correzioni del colore e dei valori tonali. Una breve panoramica si trova in [Altre correzioni del colore](08-bitmaps.md#dlg-color-corrections). Senza finestra di dialogo agiscono:

- **Miglioramento contrasto**: estende le luminosità di tutti i canali insieme all'intera gamma; i colori restano.
- **Desatura**: converte l'immagine in scala di grigi.
- **Inverti** (sotto **Effetti > Correzione**): crea un negativo.

**Curva tonale …** è descritta nella sezione [Curva tonale](08-bitmaps.md#dlg-tone-curve).

### Equalizzazione locale {#fx-adjust-localequalize}

**Effetti > Regola > Equalizzazione locale …**

Equalizza la luminosità per zone: TANGENTA divide l'immagine in finestre della dimensione impostata, ridistribuisce le luminosità in ogni finestra e sfuma morbidamente da una finestra all'altra. Così le parti piatte dell'immagine guadagnano contrasto. L'amplificazione è limitata, affinché il disturbo non emerga. I colori diventano solo più chiari o più scuri; i pixel trasparenti restano invariati.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Larghezza (pixel):** | da 4 a 2000 pixel (100) | larghezza di una finestra |
| **Altezza (pixel):** | da 4 a 2000 pixel (100) | altezza di una finestra |

Le finestre piccole agiscono in modo molto locale; una finestra grande quanto l'immagine equalizza l'intera immagine in modo uniforme.

### Bilanciamento campione/destinazione {#fx-adjust-sampletarget}

**Effetti > Regola > Bilanciamento campione/destinazione …**

Corregge le dominanti di colore e i valori tonali tramite tre coppie di colori: per ombre, toni medi e luci si preleva ogni volta un **Campione** dall'immagine e si stabilisce quale colore deve avere nel risultato (**Destinazione**). TANGENTA traccia per ogni canale di colore una curva attraverso le tre coppie. Per ogni canale vale: ciò che è più scuro del campione delle ombre riceve il valore della destinazione delle ombre, ciò che è più chiaro del campione delle luci il valore della destinazione delle luci.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Ombre:** Campione, Destinazione | campioni di colore (#000000 e #000000) | Campione: colore di un punto scuro dell'immagine; Destinazione: il colore che deve assumere |
| **Toni medi:** Campione, Destinazione | campioni di colore (#808080 e #808080) | lo stesso per un tono medio |
| **Luci:** Campione, Destinazione | campioni di colore (#ffffff e #ffffff) | lo stesso per un punto chiaro |
| **Contagocce** (per ogni riga) | pulsante | Attivare il contagocce e fare clic nell'anteprima: il colore in quel punto diventa il campione. Per i toni medi il contagocce imposta contemporaneamente la destinazione sul grigio neutro della stessa luminosità. |

> **Suggerimento:** Con il contagocce dei toni medi fare clic su un punto che dovrebbe essere grigio, ad esempio un muro o una strada. Così si rimuove una dominante di colore in un solo passaggio.

### Luminosità/Contrasto/Intensità {#fx-adjust-bci}

**Effetti > Regola > Luminosità/Contrasto/Intensità …** (`Ctrl+B`)

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Luminosità:** | da −100 a 100 (0) | sposta tutti i valori tonali in modo uniforme verso il chiaro (+) o verso lo scuro (−) |
| **Contrasto:** | da −100 a 100 (0) | + allarga i toni attorno al grigio medio (lo scuro più scuro, il chiaro più chiaro), − rende l'immagine più piatta |
| **Intensità:** | da −100 a 100 (0) | schiarisce (+) o scurisce (−) i toni medi; le estremità della scala tonale restano |

Durante la modifica di un testo, `Ctrl+B` formatta invece in grassetto.

### Bilanciamento colore {#fx-adjust-colorbalance}

**Effetti > Regola > Bilanciamento colore …** (`Ctrl+Shift+B`)

Sposta i colori tra colori complementari, soprattutto nei toni medi; ombre e luci cambiano meno. Così si compensano le dominanti di colore.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Ciano – Rosso:** | da −100 a 100 (0) | + più rosso, − più ciano |
| **Magenta – Verde:** | da −100 a 100 (0) | + più verde, − più magenta |
| **Giallo – Blu:** | da −100 a 100 (0) | + più blu, − più giallo |

Se una foto ha una dominante gialla, spostare **Giallo – Blu** un po' verso i valori positivi.

### Gamma {#fx-adjust-gamma}

**Effetti > Regola > Gamma …**

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Valore gamma (×100):** | da 10 a 500 (100) | il valore gamma moltiplicato per 100. 100 (= 1,0) lascia l'immagine invariata, valori più alti schiariscono i toni medi, valori più bassi li scuriscono. Nero e bianco restano. |

### Tonalità/Saturazione/Luminosità {#fx-adjust-hsl}

**Effetti > Regola > Tonalità/Saturazione/Luminosità …** (`Ctrl+Shift+U`)

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Tonalità:** | da −180 a 180 (0) | ruota tutti i colori nel cerchio cromatico di altrettanti gradi; il grigio resta grigio. ±180 produce i colori complementari. |
| **Saturazione:** | da −100 a 100 (0) | − più pallido, a −100 completamente grigio; + più intenso |
| **Luminosità:** | da −100 a 100 (0) | + verso il bianco, − verso il nero; ±100 produce rispettivamente bianco pieno o nero pieno |

### Colore selettivo {#fx-adjust-selectivecolor}

**Effetti > Regola > Colore selettivo …**

Modifica solo una gamma di colori, ad esempio i rossi, tramite le proporzioni degli inchiostri da stampa ciano, magenta, giallo e nero. I cursori valgono per ogni gamma di colori: scegliere in alto la gamma, impostare i cursori e poi passare alla successiva. Tutte le gamme agiscono insieme. Un pixel appartiene tanto più a una gamma di colori quanto più chiaramente mostra quella tonalità; i bianchi sono i pixel chiari, i neri quelli scuri e i neutri quelli medi, poco colorati.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Colori:** | Rossi, Gialli, Verdi, Ciano, Blu, Magenta, Bianchi, Neutri, Neri (Rossi) | quale gamma viene modificata; i cursori mostrano i suoi valori |
| **Ciano (%):** | da −100 a 100 (0) | + più ciano (meno rosso), − meno ciano |
| **Magenta (%):** | da −100 a 100 (0) | + più magenta (meno verde), − meno magenta |
| **Giallo (%):** | da −100 a 100 (0) | + più giallo (meno blu), − meno giallo |
| **Nero (%):** | da −100 a 100 (0) | + più scuro, − più chiaro; agisce su tutti e tre i canali di colore |
| **Metodo:** | Relativo, Assoluto (Relativo) | Relativo: la modifica si basa sulla quantità di colore presente. Assoluto: la modifica è una quantità fissa. |

### Sostituisci colori {#fx-adjust-replacecolors}

**Effetti > Regola > Sostituisci colori …**

Sostituisce un colore, insieme ai colori simili, con un altro. Le sfumature si conservano: TANGENTA sposta tonalità, saturazione e luminosità dei pixel interessati della differenza tra il colore precedente e il nuovo colore. Se il colore precedente è un grigio, i pixel ricevono la tonalità del nuovo colore.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Colore precedente:** | campione di colore (#ff0000, rosso) con pulsante **Contagocce** | il colore che viene sostituito; con il contagocce lo si seleziona facendo clic nell'anteprima |
| **Nuovo colore:** | campione di colore (#0000ff, blu) | il colore che prende il suo posto |
| **Intervallo:** | da 0 a 100 (30) | quanto un colore deve essere simile al colore precedente per essere sostituito anch'esso. Nella metà interna dell'intervallo la sostituzione è completa, verso l'esterno sfuma morbidamente; 0 = solo esattamente questo colore. |
| **Tonalità:** | da −180 a 180 (0) | ruota in aggiunta la tonalità dei pixel sostituiti (gradi) |
| **Saturazione:** | da −100 a 100 (0) | rende i pixel sostituiti in aggiunta più pallidi (−) o più intensi (+) |
| **Luminosità:** | da −100 a 100 (0) | rende i pixel sostituiti in aggiunta più scuri (−) o più chiari (+) |

### Miscelatore canale {#fx-adjust-channelmixer}

**Effetti > Regola > Miscelatore canale …**

Ricompone ogni canale di colore del risultato con proporzioni dei tre canali di ingresso. Scegliere in alto il **Canale di output** e impostarne la miscela; ogni canale di output conserva i propri valori. Il canale di output risulta da rosso × proporzione rosso + verde × proporzione verde + blu × proporzione blu + costante, diviso per 100.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Canale di output:** | Rosso, Verde, Blu (Rosso) | quale canale del risultato viene impostato |
| **Rosso (%):** | da −200 a 200 (100 con il canale di output Rosso, altrimenti 0) | proporzione del canale di ingresso rosso |
| **Verde (%):** | da −200 a 200 (100 con il canale di output Verde, altrimenti 0) | proporzione del canale di ingresso verde |
| **Blu (%):** | da −200 a 200 (100 con il canale di output Blu, altrimenti 0) | proporzione del canale di ingresso blu |
| **Costante (%):** | da −100 a 100 (0) | alza (+) o abbassa (−) il canale di output di una quota fissa del valore pieno |

> **Suggerimento:** Per un'immagine in scala di grigi impostare la stessa miscela per tutti e tre i canali di output, ad esempio rosso 30, verde 59, blu 11. Con questa ponderazione lavora anche **Desatura**.

### Posterizza {#fx-correction-posterize}

**Effetti > Correzione > Posterizza …**

Riduce il numero di livelli tonali; le sfumature diventano gradini.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Livelli:** | da 2 a 32 (4) | numero di livelli tonali per canale di colore; meno livelli = superfici più grossolane |

Un effetto simile si ottiene con **Bitmap > Tratti artistici > Posterizza …** (predefinito 6 livelli).

## Effetti 3D {#fx-group-3d}

**Bitmap > Effetti 3D** deforma l'immagine come se si trovasse nello spazio o su una superficie curva. Il risultato mantiene le dimensioni dell'immagine.

### Rotazione 3D {#fx-3d-rotate}

**Bitmap > Effetti 3D > Rotazione 3D …**

Ruota l'immagine come una carta nello spazio, con scorcio prospettico. L'immagine ruotata viene adattata al formato precedente; le altre aree diventano trasparenti.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Verticale (gradi):** | da −75 a 75 (20) | inclina l'immagine attorno all'asse orizzontale |
| **Orizzontale (gradi):** | da −75 a 75 (20) | ruota l'immagine attorno all'asse verticale |

### Prospettiva {#fx-3d-perspective}

**Bitmap > Effetti 3D > Prospettiva …**

Accorcia un bordo dell'immagine, in modo che sembri allontanarsi obliquamente in profondità. L'immagine distorta viene adattata al formato precedente; le altre aree diventano trasparenti.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Orizzontale (%):** | da −100 a 100 (40) | + accorcia il bordo destro, − quello sinistro |
| **Verticale (%):** | da −100 a 100 (0) | + accorcia il bordo superiore, − quello inferiore |

A 100 il bordo accorciato è lungo solo un decimo di quello opposto.

### Sfera {#fx-3d-sphere}

**Bitmap > Effetti 3D > Sfera …**

Fa sporgere il centro dell'immagine come una sfera: in un cerchio attorno al centro dell'immagine, il cui diametro corrisponde al lato più corto dell'immagine, il centro viene ingrandito e il bordo compresso. Al di fuori del cerchio l'immagine resta invariata.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Forza:** | da 0 a 100 (60) | 0 = nessuna curvatura, 100 = sfera piena |

### Cilindro {#fx-3d-cylinder}

**Bitmap > Effetti 3D > Cilindro …**

Curva l'immagine in una direzione, come se fosse avvolta attorno a un cilindro.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Modalità:** | Orizzontale, Verticale (Orizzontale) | Orizzontale: l'immagine si curva lungo la larghezza (asse verticale). Verticale: si curva lungo l'altezza (asse orizzontale). |
| **Percentuale:** | da −100 a 100 (40) | + verso l'esterno: centro ingrandito, bordi compressi; − verso l'interno: centro compresso; 0 = invariato |

### Arricciatura pagina {#fx-3d-pagecurl}

**Bitmap > Effetti 3D > Arricciatura pagina …**

Arrotola un angolo dell'immagine come un foglio di carta. Il rotolo è ombreggiato e proietta un'ombra sull'immagine; sotto l'angolo arrotolato compare lo sfondo.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Angolo:** | quattro pulsanti: in alto a sinistra, in alto a destra, in basso a destra, in basso a sinistra (in basso a destra) | quale angolo si arrotola |
| **Direzione:** | Verticale, Orizzontale (Verticale) | Verticale: l'angolo si arrotola verso l'alto o verso il basso. Orizzontale: si arrotola lateralmente. |
| **Carta:** | Opaca, Trasparente (Opaca) | Opaca: il retro mostra il colore dell'arricciatura. Trasparente: l'immagine traspare specchiata, schiarita con il colore dell'arricciatura. |
| **Colore arricciatura:** | campione di colore (#ffffff, bianco) | colore del retro della carta |
| **Colore di sfondo:** | campione di colore (#ffffff, bianco) e interruttore **Trasparente** (disattivato) | ciò che diventa visibile sotto l'angolo arrotolato; con **Trasparente** l'area resta trasparente |
| **Larghezza (%):** | da 1 a 100 (50) | fin dove l'area arrotolata si estende nella larghezza dell'immagine |
| **Altezza (%):** | da 1 a 100 (50) | fin dove l'area arrotolata si estende nell'altezza dell'immagine |

### Rilievo {#fx-3d-emboss}

**Bitmap > Effetti 3D > Rilievo …**

Fa apparire l'immagine come impressa in rilievo: le differenze di luminosità diventano spigoli con un lato chiaro e uno scuro. Anche i bordi delle superfici coprenti ricevono uno spigolo; le aree trasparenti restano trasparenti.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Altro colore:** | campione di colore (#c8a03c, un tono dorato) | colore di base del rilievo quando **Colore** è impostato su 3 |
| **Profondità:** | da 1 a 100 (20) | quanto risaltano gli spigoli |
| **Direzione (gradi):** | da 0 a 359 (135) | direzione del rilievo: determina quale lato di uno spigolo diventa chiaro e quale scuro |
| **Colore (0 originale, 1 grigio, 2 nero, 3 altro):** | da 0 a 3 (0) | colore di base: 0 = colori dell'immagine, 1 = grigio medio, 2 = nero, 3 = **Altro colore** |

### Pizzica/Gonfia {#fx-3d-pinch}

**Bitmap > Effetti 3D > Pizzica/Gonfia …**

Fa sporgere il centro dell'immagine verso l'esterno oppure lo tira verso l'interno. L'effetto agisce in un cerchio attorno al centro dell'immagine, il cui diametro corrisponde al lato più corto dell'immagine; al di fuori l'immagine resta invariata.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Intensità (− pizzica, + gonfia):** | da −100 a 100 (50) | + fa sporgere il centro verso l'esterno (ingrandisce), − lo tira verso l'interno (rimpicciolisce) |

## Tratti artistici {#fx-group-art}

**Bitmap > Tratti artistici** trasforma l'immagine in un disegno o in un dipinto. Come procedono **Blocco da schizzi**, **Carboncino**, **Acquerello** e **Impressionismo** è descritto nel capitolo [Bitmap](08-bitmaps.md#dlg-bitmap-effects), nella sezione «Disegnare e dipingere come a mano». Il calcolo di questi effetti richiede più tempo; nel frattempo sotto l'anteprima scorre una barra di avanzamento. Alla fine del menu si trova **Disegna con l’IA …**, vedere [Disegna con l’IA](08-bitmaps.md#dlg-ai-art).

**Modelli di disegno:** Con **Blocco da schizzi**, **Carboncino** e **Acquerello** la finestra di dialogo mostra in alto una nota con il pulsante **Scarica i modelli di disegno** se mancano i modelli «Informative Drawings» (linee come a mano) o il modello di profondità «Depth Anything V2» (che cosa sta davanti e che cosa in lontananza). La nota indica dimensione, provenienza e posizione di salvataggio. I modelli vengono scaricati e verificati una sola volta; dopo di che la nota scompare e l'anteprima mostra le linee dei modelli. Senza i modelli TANGENTA calcola le linee da sé. La nota compare solo se è presente ONNX Runtime.

### Posterizza {#fx-art-posterize}

**Bitmap > Tratti artistici > Posterizza …**

Riduce il numero di livelli di colore e rende l'immagine incisiva e piatta come un manifesto. Le aree trasparenti restano trasparenti.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Livelli:** | da 2 a 32 (6) | numero di livelli per canale di colore; meno livelli = superfici di colore più grandi e uniformi |

### Carboncino {#fx-art-charcoal}

**Bitmap > Tratti artistici > Carboncino …**

Disegna l'immagine come un disegno a carboncino su carta chiara: pochi livelli tonali in tratti ampi, contorni marcati, grana della carta. Le aree trasparenti restano trasparenti. Per i modelli di disegno vedere sopra.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Dimensione:** | da 1 a 20 pixel (3) | larghezza del carboncino: contorni, tratti ampi e grana diventano più grossolani |
| **Bordo:** | da 0 a 100 (50) | forza dei contorni |
| **Dettagli (pochi – molti):** | da 0 a 100 (40) | a sinistra solo le forme grandi, a destra ogni dettaglio |
| **Scioltezza (pulito – gestuale):** | da 0 a 100 (65) | a sinistra contorni puliti, a destra tratti sciolti e gestuali |
| **Carboncino sulle superfici:** | da 0 a 100 (60) | quanto carboncino ricevono le superfici (tratti con il lato del carboncino) |
| **Sfumare:** | da 0 a 100 (50) | sfregato con il dito nella direzione del tratto; 0 = non sfumato |
| **Cancellare le luci:** | da 0 a 100 (50) | tratti chiari nelle luci, ricavati con la gomma; 0 = nessuno |
| **Struttura della carta:** | da 0 a 100 (50) | intensità della grana della carta; il carboncino aderisce solo sui rilievi |
| **Angolo della mano (gradi):** | da −90 a 90 (−55) | direzione di base dei tratti, come li guida la mano; sulle forme nette seguono in parte la forma |
| **Bordo aperto:** | da 0 a 100 (0) | il disegno sfuma irregolarmente nella carta verso il bordo dell'immagine; 0 = disegnato fino al bordo |

### Impressionismo {#fx-art-impressionism}

**Bitmap > Tratti artistici > Impressionismo …**

Ridipinge l'immagine con pennellate nella maniera di un pittore. L'elenco **Stile** si trova in alto nella finestra di dialogo. Con **Monet** TANGENTA dipinge inoltre l'immagine preparata con il trasferimento di stile, con la pennellata di «Impression, soleil levant» di Monet; per questo servono i modelli di trasferimento di stile forniti e ONNX Runtime, altrimenti **Pennellata del modello** resta senza effetto. Su una foto il calcolo dell'effetto può richiedere un po' di tempo.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Stile:** | Senza modello; Monet – impressione, luce e foschia; Renoir – morbido e caldo; Pissarro – pennellate fitte e incrociate; Sisley – luminoso e freddo; Van Gogh – pennellate ondeggianti; Seurat – punti di colore puro; Cézanne – piani di colore e contorni (Monet) | maniera di dipingere: lunghezza e direzione dei tratti, armonia cromatica, ombre, contorni e tela secondo il modello |
| **Dimensione tratto (pixel):** | da 3 a 100 pixel (16) | dimensione delle pennellate |
| **Colorazione:** | da 0 a 100 (30) | quanto i tratti diventano colorati e spezzati |
| **Luminosità:** | da −100 a 100 (0) | più chiaro o più scuro |
| **Risoluzione (dettagliato – libero):** | da 0 a 100 (40) | a sinistra le forme restano leggibili con tratti fini, a destra i dettagli si dissolvono in tratti più grandi e foschia |
| **Lunghezza del tratto (corta – lunga):** | da 0 a 100 (50) | 50 = come lo stile scelto, a sinistra più corta, a destra più lunga; con Seurat (punti) senza effetto |
| **Ombre colorate:** | da 0 a 100 (50) | ombre verso il blu-viola; 50 = come lo stile. Senza effetto con «Senza modello» e Monet. |
| **Tela visibile:** | da 0 a 100 (0) | la tela chiara traspare tra i tratti (in aggiunta allo stile) |
| **Contorni:** | da 0 a 100 (0) | contorni scuri in aggiunta allo stile; senza effetto con Monet |
| **Pennellata del modello:** | da 0 a 100 (80) | solo con Monet: quanto agisce il trasferimento di stile; 0 = disattivato |
| **Colori (foto – modello):** | da 0 a 100 (0) | solo con Monet: a sinistra restano i colori della foto, a destra l'immagine assume l'armonia cromatica di Monet |

### Acquerello {#fx-art-watercolor}

**Bitmap > Tratti artistici > Acquerello …**

Dipinge l'immagine come un acquerello: velature dal chiaro allo scuro, bordi sfumati, granulosità nella carta, a richiesta con disegno preparatorio a matita. La carta bianca traspare. Per i modelli di disegno vedere sopra.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Dimensione pennello:** | da 1 a 50 pixel (5) | dimensione delle velature |
| **Granulosità:** | da 0 a 100 (50) | il colore si raccoglie nei pori della carta |
| **Quantità d'acqua:** | da 0 a 100 (50) | quanto si espande il colore e quanto marcatamente si delineano i bordi delle velature |
| **Luminosità:** | da −100 a 100 (0) | più chiaro o più scuro |
| **Risoluzione (dettagliato – libero):** | da 0 a 100 (40) | a sinistra velature più numerose e più fini, a destra superfici più grandi e sciolte |
| **Dettagli (pochi – molti):** | da 0 a 100 (50) | a sinistra superfici di colore calme invece di piccoli dettagli, a destra ogni dettaglio |
| **Disegno preparatorio a matita:** | da 0 a 100 (30) | leggere linee a matita che traspaiono attraverso le velature; 0 = nessuna |
| **Risparmiare le luci:** | da 0 a 100 (30) | le aree molto chiare restano carta bianca |
| **Intensità del colore:** | da 0 a 100 (50) | 50 = colori come nell'immagine, a sinistra più pallidi, a destra più intensi |
| **Bordo aperto:** | da 0 a 100 (0) | l'acquerello sfuma nella carta verso il bordo dell'immagine; 0 = dipinto fino al bordo |

### Carta graffiata {#fx-art-scraperboard}

**Bitmap > Tratti artistici > Carta graffiata …**

Compone l'immagine con linee chiare e oblique su nero, come su un cartoncino da graffiare: più chiaro è un punto, più larghe sono le linee. Le aree trasparenti restano trasparenti.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Densità:** | da 1 a 100 (50) | distanza tra le linee; più alto = linee più fitte |
| **Larghezza tratto:** | da 1 a 100 (50) | quanto diventano larghe le linee nelle aree chiare |
| **A colori (1/0):** | da 0 a 1 (0) | 0 = linee bianche, 1 = linee nei colori dell'immagine |

### Carta ondulata {#fx-art-wavypaper}

**Bitmap > Tratti artistici > Carta ondulata …**

Porta l'immagine su carta ondulata con struttura fibrosa: onde irregolari spostano e ombreggiano leggermente l'immagine, fibre chiare e scure assorbono il colore in modo diverso. La lunghezza d'onda si basa sulle dimensioni dell'immagine.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Pressione pennello:** | da 0 a 100 (50) | intensità delle onde e della struttura della carta |
| **A colori (1/0):** | da 0 a 1 (1) | 1 = colori dell'immagine, 0 = scala di grigi |

### Blocco da schizzi {#fx-art-sketch}

**Bitmap > Tratti artistici > Blocco da schizzi …**

Disegna l'immagine come uno schizzo a matita su carta: contorni con pressione variabile, tratteggio a gruppi di tratti, grafite leggermente sfumata, molta carta bianca nelle luci. Le aree trasparenti restano trasparenti. Per i modelli di disegno vedere sopra.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Larghezza tratto (pixel):** | da 1 a 20 pixel (3) | larghezza della matita; determina anche larghezza e distanza dei tratti del tratteggio |
| **Dettagli (pochi – molti):** | da 0 a 100 (50) | a sinistra uno schizzo veloce delle forme grandi, a destra ogni dettaglio |
| **Linee:** | da 0 a 100 (70) | intensità dei contorni; 0 = nessun contorno |
| **Scioltezza (pulito – abbozzato):** | da 0 a 100 (40) | a sinistra linee pulite e continue, a destra tratti di schizzo sciolti con piccole interruzioni |
| **Tratteggio:** | da 0 a 100 (60) | tono tramite il tratteggio; 0 = solo linee |
| **Spaziatura del tratteggio (fitta – ampia):** | da 0 a 100 (50) | distanza tra i tratti del tratteggio |
| **Direzione (forma – mano):** | da 0 a 100 (25) | a sinistra il tratteggio segue maggiormente la forma, a destra va sempre secondo l'angolo della mano |
| **Angolo della mano (gradi):** | da −90 a 90 (−50) | direzione del tratteggio data dalla mano |
| **Tratteggio incrociato:** | da 0 a 100 (50) | tratteggio aggiuntivo, posato di traverso, nelle ombre; 0 = nessuno |
| **Lasciare le luci:** | da 0 a 100 (50) | quanta parte delle aree chiare resta carta bianca |
| **Matita (H – 6B):** | da 0 a 100 (50) | durezza della matita: a sinistra H (chiara e fine), a destra 6B (morbida e scura) |
| **Struttura della carta:** | da 0 a 100 (50) | intensità della struttura della carta; negli avvallamenti della carta resta il bianco |
| **Bordo aperto:** | da 0 a 100 (0) | il disegno sfuma irregolarmente nella carta verso il bordo dell'immagine; 0 = disegnato fino al bordo |

### Pittura a olio {#fx-art-oilpaint}

**Bitmap > Tratti artistici > Pittura a olio …**

Riunisce i pixel vicini in macchie di colore come pennellate a olio: ogni pixel riceve il colore medio del livello di luminosità più frequente nel suo intorno.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Dimensione pennello:** | da 1 a 8 (3) | raggio dell'intorno in pixel dell'immagine rasterizzata (negli effetti live non viene convertito); più grande = macchie più grossolane |
| **Livelli di colore:** | da 2 a 64 (20) | in quanti livelli di luminosità viene suddiviso l'intorno; meno = superfici più grandi e calme |

## Sfocatura {#fx-group-blur}

### Leviga {#fx-blur-smooth}

**Bitmap > Sfocatura > Leviga …**

Leviga l'immagine con un piccolo filtro di media (3 × 3 pixel), a seconda della forza più volte di seguito.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Forza:** | da 1 a 100 (40) | numero di passaggi: sotto 40 uno, da 40 due, da 60 tre, da 80 quattro, a 100 cinque. I valori all'interno di uno stesso livello hanno lo stesso effetto. |

### Ammorbidisci {#fx-blur-soften}

**Bitmap > Sfocatura > Ammorbidisci …**

Mescola all'immagine una versione leggermente sfocata. L'opacità resta quella dell'originale, solo i colori diventano più morbidi.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Percentuale:** | da 1 a 100 (50) | quanto viene mescolata la versione morbida |

Anche a 100 l'effetto resta delicato. Per una sfocatura marcata usare la **Sfocatura gaussiana**.

### Sfocatura gaussiana {#fx-blur-gaussian}

**Bitmap > Sfocatura > Sfocatura gaussiana …**

Sfoca l'immagine in modo uniforme. Negli effetti live l'area rasterizzata cresce di conseguenza, affinché il bordo sfocato non venga tagliato.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Raggio (pixel):** | da 1 a 200 pixel (10) | intensità della sfocatura; si estende circa 1,5 volte il raggio |

Per una leggera sfocatura bastano da 2 a 5 pixel; valori grandi sfocano fortemente il soggetto.

### Sfocatura di movimento {#fx-blur-motion}

**Bitmap > Sfocatura > Sfocatura di movimento …**

Sfuma l'immagine in una direzione, come se il soggetto o la fotocamera si fossero mossi.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Distanza (pixel):** | da 1 a 200 pixel (20) | lunghezza della scia |
| **Direzione (gradi):** | da 0 a 359 (0) | 0 = orizzontale, 90 = verticale. La scia si estende ugualmente da entrambi i lati; per questo 0 e 180 hanno lo stesso effetto. |

### Sfocatura radiale {#fx-blur-radial}

**Bitmap > Sfocatura > Sfocatura radiale …**

Sfuma l'immagine con una rotazione attorno al centro dell'immagine; più si va verso l'esterno, più è forte.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Forza:** | da 1 a 100 (20) | angolo di rotazione della sfocatura; 100 corrisponde a 30 gradi |

### Sfocatura zoom {#fx-blur-zoom}

**Bitmap > Sfocatura > Sfocatura zoom …**

Sfuma l'immagine a raggiera verso il centro dell'immagine; il centro resta nitido, verso l'esterno la sfocatura aumenta.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Forza:** | da 1 a 100 (30) | lunghezza della sfocatura; a 100 copre un quarto della distanza dal centro dell'immagine |

## Trasformazione colore {#fx-group-color}

### Solarizzazione {#fx-color-solarize}

**Bitmap > Trasformazione colore > Solarizzazione …**

In ogni canale di colore inverte i valori al di sopra del livello (come un negativo); i valori al di sotto restano.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Livello:** | da 0 a 255 (128) | a partire da quale valore si inverte; 255 = nessuna modifica, 0 = negativo quasi completo |

### Psichedelico {#fx-color-psychedelic}

**Bitmap > Trasformazione colore > Psichedelico …**

Triplica i valori di colore e li lascia traboccare oltre il massimo: le sfumature diventano bande di colore sgargianti, ripetute più volte.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Livello:** | da 0 a 255 (60) | sposta le bande di colore; valori diversi producono colori diversi |

### Mezzatinta {#fx-color-halftone}

**Bitmap > Trasformazione colore > Mezzatinta …**

Converte l'immagine in un retino di punti neri su bianco: più scuro è un punto dell'immagine, più grande è il punto del retino. I colori vanno persi. Le zone trasparenti restano trasparenti, quelle semitrasparenti mantengono la loro opacità.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Dimensione cella (pixel):** | da 2 a 100 pixel (8) | distanza tra i punti del retino; più grande = retino più grossolano |

## Contorno {#fx-group-contour}

Gli effetti sotto **Bitmap > Contorno** producono un'immagine coprente in scala di grigi; i colori e la trasparenza dell'originale vanno persi.

### Trova bordi {#fx-contour-findedges}

**Bitmap > Contorno > Trova bordi …**

Disegna i bordi dell'immagine scuri su bianco.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Forza:** | da 1 a 100 (50) | più alto = bordi più scuri, diventano visibili anche i bordi deboli |

### Rileva bordi {#fx-contour-detectedges}

**Bitmap > Contorno > Rileva bordi …**

Disegna i bordi dell'immagine chiari su nero.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Forza:** | da 1 a 100 (50) | più alto = bordi più chiari, diventano visibili anche i bordi deboli |

### Traccia contorno {#fx-contour-trace}

**Bitmap > Contorno > Traccia contorno …**

Traccia sottili linee nere su bianco ovunque la luminosità superi la soglia o scenda al di sotto di essa.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Soglia:** | da 0 a 255 (128) | luminosità al cui limite nascono le linee |

## Creativo {#fx-group-creative}

### Tessuto {#fx-creative-fabric}

**Bitmap > Creativo > Tessuto …**

Tesse l'immagine come un'armatura a tela: i fili passano alternativamente sopra e sotto i fili trasversali e assumono i colori dell'immagine.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Dimensione (pixel):** | da 3 a 200 pixel (16) | larghezza di un filo |
| **Complessità:** | da 0 a 100 (50) | più filati per filo (fino a quattro), più ritorti e più irregolari |
| **Luminosità:** | da −100 a 100 (0) | più chiaro o più scuro |
| **Rotazione (gradi):** | da −90 a 90 (0) | ruota la direzione dei fili |

### Blocco di vetro {#fx-creative-glassblock}

**Bitmap > Creativo > Blocco di vetro …**

Mostra l'immagine attraverso mattoni di vetro: ogni blocco ingrandisce leggermente la propria porzione e la distorce con onde sottili; fughe scure e smussi con un lato chiaro e uno scuro separano i blocchi.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Larghezza blocchi (pixel):** | da 4 a 2000 pixel (60) | larghezza di un blocco |
| **Altezza blocchi (pixel):** | da 4 a 2000 pixel (60) | altezza di un blocco |

### Cornice {#fx-creative-frame}

**Bitmap > Creativo > Cornice …**

Applica un bordo decorativo attorno all'immagine. I modelli vengono calcolati e si adattano in scala all'immagine; il risultato non dipende dalla risoluzione.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Modello cornice:** | Carta strappata, Pennellata, Bordo sfumato, Francobollo, Schizzi, Onda, Ovale, Forbici a zigzag (Carta strappata) | forma del bordo; l'elenco mostra per ogni modello un'immagine di anteprima |
| **Modalità:** | Maschera (bordo trasparente), Bordo colorato (Maschera) | Maschera: il bordo diventa trasparente. Bordo colorato: il bordo viene dipinto sopra l'immagine nel colore della cornice; l'opacità dell'immagine resta. |
| **Colore cornice:** | campione di colore (#ffffff, bianco) | colore del bordo, solo nella modalità **Bordo colorato** |
| **Larghezza bordo (%):** | da 1 a 50 (12) | larghezza del bordo in percentuale del lato più corto dell'immagine |
| **Opacità (%):** | da 0 a 100 (100) | quanto agisce il bordo; sotto 100 l'immagine resta in parte visibile nel bordo |
| **Morbidezza (%):** | da 0 a 100 (10) | morbidezza della transizione tra immagine e bordo |
| **Scala (%):** | da 10 a 300 (100) | dimensione della cornice in rapporto all'immagine; ciò che si trova al di fuori di una cornice rimpicciolita fa parte del bordo |
| **Rotazione (gradi):** | da −180 a 180 (0) | ruota la cornice attorno al centro dell'immagine |
| **Variazione:** | da 1 a 100 (1) | un'altra forma casuale con **Carta strappata**, **Pennellata** e **Schizzi** |

[Video: Foto con cornice sfrangiata e tinta rossa – effetto cornice e moltiplica](https://www.youtube.com/watch?v=ErBpKuSLqDo)

### Vetro fumé {#fx-creative-smokedglass}

**Bitmap > Creativo > Vetro fumé …**

Mostra l'immagine come dietro un vetro colorato e satinato: il colore del vetro filtra e vela, la satinatura diffonde e sfoca; si aggiungono una grana sottile e un debole riflesso di luce in alto a sinistra.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Colore:** | campione di colore (#202020, grigio scuro) | colore del vetro |
| **Tinta (%):** | da 0 a 100 (50) | quanto il vetro colora; 0 = nessuna colorazione |
| **Sfocatura (%):** | da 0 a 100 (20) | intensità della satinatura; si basa sulle dimensioni dell'immagine (a 100 circa il 2 % del lato più lungo). 0 = vetro limpido |

### Cristallizza {#fx-creative-crystallize}

**Bitmap > Creativo > Cristallizza …**

Scompone l'immagine in celle poligonali irregolari; ogni cella riceve il colore presente nel suo nucleo.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Dimensione cella (pixel):** | da 2 a 200 pixel (16) | dimensione approssimativa di una cella |

### Mosaico {#fx-creative-mosaic}

**Bitmap > Creativo > Mosaico …**

Compone l'immagine con tessere quadrate nel loro colore medio, separate da fughe chiare.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Dimensione tessere (pixel):** | da 2 a 200 pixel (12) | lunghezza del lato di una tessera |

### Vignettatura {#fx-creative-vignette}

**Bitmap > Creativo > Vignettatura …**

Fa sfumare il bordo dell'immagine verso il colore scelto; il centro resta invariato. La forma segue le proporzioni dell'immagine.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Colore:** | campione di colore (#000000, nero) | colore verso cui sfuma il bordo |
| **Intensità (%):** | da 0 a 100 (60) | copertura del colore negli angoli; 100 = angoli interamente nel colore |
| **Area interna (%):** | da 5 a 100 (50) | dimensione del centro invariato; più grande = la vignettatura inizia più all'esterno |

## Distorci {#fx-group-distort}

### Pixel {#fx-distort-pixelate}

**Bitmap > Distorci > Pixel …**

Compone l'immagine con blocchi quadrati grossolani; ogni blocco riceve il colore medio dei suoi pixel.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Dimensione pixel:** | da 1 a 200 pixel (10) | lunghezza del lato di un blocco |

### Increspatura {#fx-distort-ripple}

**Bitmap > Distorci > Increspatura …**

Sposta l'immagine a onde, contemporaneamente in orizzontale e in verticale.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Ampiezza (pixel):** | da 0 a 200 pixel (8) | quanto si spostano i pixel |
| **Periodo (pixel):** | da 2 a 1000 pixel (60) | lunghezza d'onda |

### Vortice {#fx-distort-swirl}

**Bitmap > Distorci > Vortice …**

Ruota l'immagine soprattutto al centro; verso gli angoli la rotazione diminuisce fino a zero.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Rotazioni intere:** | da −10 a 10 (0) | rotazioni complete di 360 gradi ciascuna |
| **Gradi aggiuntivi:** | da −359 a 359 (120) | angolo che si aggiunge |

L'angolo di rotazione al centro è rotazioni × 360 + gradi; i valori negativi ruotano nell'altra direzione.

### Vento {#fx-distort-wind}

**Bitmap > Distorci > Vento …**

Allunga i pixel in scie verso destra, come se fossero spazzati dal vento; i pixel chiari formano scie più lunghe di quelli scuri.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Forza:** | da 1 a 200 pixel (30) | lunghezza massima delle scie |

### Piastrelle {#fx-distort-tiles}

**Bitmap > Distorci > Piastrelle …**

Taglia l'immagine in piastrelle di uguali dimensioni e le sposta casualmente l'una rispetto all'altra; ciò che resta libero è bianco.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Piastrelle per riga:** | da 1 a 100 (8) | numero di piastrelle affiancate; in verticale sono altrettante |
| **Spostamento (%):** | da 0 a 100 (20) | quanto vengono spostate casualmente le piastrelle; 0 = non spostate |

### Diffondi {#fx-distort-diffuse}

**Bitmap > Distorci > Diffondi …**

Sostituisce ogni pixel con un pixel casuale del suo intorno; le superfici diventano granulose, i bordi sfrangiati.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Distanza (pixel):** | da 1 a 50 pixel (4) | distanza massima del pixel sostitutivo |

## Disturbo {#fx-group-noise}

### Aggiungi disturbo {#fx-noise-add}

**Bitmap > Disturbo > Aggiungi disturbo …**

Sovrappone all'immagine una grana casuale. Le aree trasparenti restano libere.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Intensità (%):** | da 0 a 100 (25) | quanto si discostano casualmente i valori di colore; 0 = nessun disturbo |
| **Monocromatico (1/0):** | da 0 a 1 (0) | 1 = stesso scostamento in tutti i canali (grana grigia), 0 = ogni canale per sé (disturbo colorato) |

### Rimuovi disturbo {#fx-noise-median}

**Bitmap > Disturbo > Rimuovi disturbo …**

Sostituisce ogni valore di colore con il valore centrale (mediana) del suo intorno. I singoli valori anomali come polvere o pixel di disturbo scompaiono.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Raggio (pixel):** | da 1 a 10 (2) | dimensione dell'intorno: 1 = 3 × 3 pixel, 2 = 5 × 5 pixel e così via. Il valore vale in pixel dell'immagine rasterizzata e negli effetti live non viene convertito. |

Per singoli pixel di disturbo bastano 1 o 2; valori più grandi levigano via anche i dettagli fini.

## Nitidezza {#fx-group-sharpen}

### Nitidezza {#fx-sharpen-sharpen}

**Bitmap > Nitidezza > Nitidezza …**

Rafforza i bordi dell'immagine. L'effetto corrisponde a **Maschera di contrasto** con forza doppia come valore percentuale, raggio 1,5 pixel e soglia 0.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Forza:** | da 1 a 100 (40) | quanto vengono rafforzati i bordi; 40 corrisponde all'80 % in Maschera di contrasto |

### Maschera di contrasto {#fx-sharpen-unsharp}

**Bitmap > Nitidezza > Maschera di contrasto …**

Aumenta la nitidezza amplificando la differenza tra l'immagine e una versione sfocata. Con i tre cursori la nitidezza si controlla con più precisione che con **Nitidezza**.

| Campo | Intervallo (predefinito) | Effetto |
|---|---|---|
| **Percentuale:** | da 1 a 500 (100) | intensità; a 100 la differenza viene aggiunta una volta |
| **Raggio (pixel):** | da 1 a 50 pixel (2) | raggio della sfocatura per il confronto; piccolo = bordi fini, grande = aloni di contrasto più ampi |
| **Soglia:** | da 0 a 255 (0) | le differenze inferiori a questo valore restano invariate; 0 = tutto viene reso più nitido |

Se durante l'aumento della nitidezza emerge disturbo nelle superfici lisce, aumentare la **Soglia**.
