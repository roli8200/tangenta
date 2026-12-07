# Effetti

Gli effetti modificano l'aspetto degli oggetti senza distruggere gli oggetti stessi: fusioni, linee di contorno, ombre, estrusioni, inviluppi, trasparenza, lenti e altro ancora. La maggior parte degli effetti resta modificabile finché non li si separa o converte. Questo capitolo descrive tutti gli effetti, SuperClip, simboli e cloni e i codici QR.

## Panoramica

Gli effetti si raggiungono dal menu **Effetti** e dal menu a comparsa degli strumenti interattivi nella casella degli strumenti (vedere [Strumenti](03-werkzeuge.md#tool-effects)). La barra delle proprietà mostra le impostazioni di ogni effetto.

| Effetto | Menu / strumento | Scorciatoia |
|---|---|---|
| Fusione | **Effetti > Fusione** | |
| Fusione lungo un tracciato | **Effetti > Fusione lungo il tracciato …** | |
| Contorno | **Effetti > Contorno** | `Ctrl+F9` |
| Inviluppo | **Effetti > Inviluppo** | `Ctrl+F7` |
| Estrusione | **Effetti > Estrusione** | |
| Distorsione | **Effetti > Distorsione** | |
| Smussatura | **Effetti > Smussatura …** | |
| Lente | **Effetti > Lente …** | `Alt+F3` |
| Prospettiva | **Effetti > Aggiungi prospettiva** | |
| Trasparenza | **Effetti > Trasparenza …** | |
| Sfocatura | **Effetti > Sfocatura …** | |
| Ombra esterna, ombra interna | Strumento **Ombra esterna** | |
| Ombra a blocchi | Strumento **Ombra a blocchi** | |

Per tutti gli effetti:

- **Effetti > Elimina effetto** rimuove gli effetti degli oggetti selezionati.
- **Effetti > Copia effetto > Effetti da …** e **Effetti > Clona effetto > Effetti da …**: selezionare gli oggetti di destinazione, scegliere il comando e fare clic sull'oggetto di cui si vogliono applicare gli effetti.
- **Effetti > Clona effetto > Collegato a …** applica gli effetti allo stesso modo, ma li mantiene collegati: se in seguito si modificano gli effetti dell'origine, cambiano anche quelli delle destinazioni. **Scollega** termina il collegamento; gli effetti restano come sono.
- **Disponi > Separa** (`Ctrl+K`) scompone fusioni, contorni, estrusioni e ombre a blocchi in singoli oggetti ordinari.

## Fusione

Una fusione crea una serie di passaggi intermedi tra due oggetti, che trasformano gradualmente forma e colore dall'uno all'altro.

1. Disegnare due oggetti, ad es. due stelle di colori diversi.
2. Scegliere **Effetti > Fusione** (oppure lo strumento **Fusione**).
3. Trascinare dal primo oggetto al secondo.

Quando la fusione è selezionata, la barra delle proprietà mostra:

| Campo | Effetto |
|---|---|
| **Passaggi fusione** | numero di passaggi intermedi (da 1 a 999, predefinito 20) |
| **Direzione fusione (rotazione)** | ruota inoltre i passaggi intermedi, in gradi |
| **Nuovo tracciato: collega la fusione a un tracciato** | vedere sotto |
| **Inverti l’ordine (fine sotto)** | sposta l'oggetto finale sul retro |

Se in seguito si modifica uno dei due oggetti finali (forma, colore, posizione), la fusione si adegua.

<!-- Image: blend between two stars -->

### Fusione lungo un tracciato

1. Selezionare la fusione e un tracciato (ad es. una curva o un cerchio) e scegliere **Effetti > Fusione lungo il tracciato …**.
2. Se è selezionata solo la fusione, fare clic sul tracciato dopo aver scelto il comando.

Quando la fusione è collegata a un tracciato, la barra delle proprietà mostra in aggiunta:

- **Stacca dal tracciato**
- **Fusione lungo tutto il tracciato**: distribuisce i passaggi sull'intera lunghezza del tracciato.
- **Ruota tutti gli oggetti (secondo il tracciato)**: orienta ogni passaggio secondo la direzione del tracciato.

[Video: Molla elicoidale da due cerchi: fusione lungo un tracciato](https://www.youtube.com/watch?v=AO6bjf3GnCc)

## Contorno

L'effetto Contorno crea copie del contorno spostate in modo uniforme verso l'interno o verso l'esterno, come le curve di livello su una carta geografica.

1. Scegliere **Effetti > Contorno** (`Ctrl+F9`).
2. Trascinare sull'oggetto: allontanandosi dal centro per l'esterno, verso il centro per l'interno. La lunghezza del trascinamento determina la distanza.

Impostazioni nella barra delle proprietà:

| Campo | Effetto |
|---|---|
| **Verso il centro**, **Contorno interno**, **Contorno esterno** | direzione; **Verso il centro** riempie l'oggetto fino al centro |
| **Passaggi contorno** | numero di linee |
| **Offset contorno** | distanza tra le linee |
| **Colore riempimento**, **Colore contorno** | colore dell'ultimo passaggio; i passaggi intermedi passano dal colore dell'oggetto a questo colore |
| **Elimina contorno** | rimuove l'effetto |

[Video: Creare un volantino scolastico – sfumatura radiale, fusione, unione, SuperClip, contorno](https://www.youtube.com/watch?v=iQoI5JG7NBE)

## Distorsione

Lo strumento **Distorsione** (**Effetti > Distorsione**) deforma il contorno di un oggetto. Trascinare allontanandosi dall'oggetto; la lunghezza del trascinamento determina l'intensità. Nel farlo l'oggetto diventa una curva.

Scegliere il tipo nella barra delle proprietà:

- **Spingi e tira**: tira i bordi verso l'esterno o verso l'interno (forme a fiore o a stella).
- **Zigzag**: aggiunge zigzag al contorno. **Frequenza zigzag** ne imposta il numero. Inoltre: **Casuale** (l'ampiezza varia), **Smussato** (onde invece di zigzag) e **Locale** (l'ampiezza diminuisce dal centro verso l'esterno).
- **Vortice**: avvolge il contorno a spirale attorno al centro.

## Ombra esterna e ombra interna

Lo strumento **Ombra esterna** (nel menu a comparsa degli strumenti interattivi) colloca un'ombra morbida sotto l'oggetto o all'interno dell'oggetto.

1. Scegliere lo strumento e trascinare sull'oggetto.
   - Trascinare dal centro: un'ombra piatta, spostata nella direzione del trascinamento.
   - Trascinare dal bordo inferiore o superiore: un'ombra prospettica che sembra proiettata sul pavimento.
2. Trascinare la maniglia finale per modificare l'ombra. Il piccolo cursore sulla linea imposta l'opacità.

Impostazioni nella barra delle proprietà:

| Campo | Effetto |
|---|---|
| **Predefiniti** | ombre già pronte, ad es. **Piatta in basso a destra**, **Bagliore (centro)**, **Prospettiva in alto**; per le ombre interne **Bordo interno**, **Bagliore interno**, **Interna in alto a sinistra** ecc. |
| **Tipo di ombra** | **Ombra esterna** (sotto l'oggetto) o **Ombra interna** (all'interno dell'oggetto, lungo i bordi interni) |
| **Angolo ombra**, **Allungamento ombra** | inclinazione e lunghezza di un'ombra prospettica |
| **Offset orizzontale ombra** / **Verticale** | spostamento di un'ombra piatta |
| **Opacità ombra** | quanto è coprente l'ombra |
| **Sfumatura bordi ombra** | quanto morbidamente sfuma il bordo |
| **Dissolvenza ombra** | un'ombra prospettica diventa più chiara verso la fine |
| **Colore ombra** | colore dell'ombra |
| **Modalità di fusione dell'ombra** | le nuove ombre si moltiplicano con lo sfondo |
| **Elimina ombra** | rimuove l'ombra |

<!-- Image: lettering with a perspective shadow and a circle with an inner shadow -->

[Video: Scritta con motivo floreale e ombra interna – SuperClip nel testo](https://www.youtube.com/watch?v=WC3aLc3fIvE)

## Ombra a blocchi

Lo strumento **Ombra a blocchi** crea un'ombra vettoriale piena senza bordo morbido, come un blocco spinto in profondità.

1. Scegliere lo strumento e trascinare dall'oggetto nella direzione desiderata. Con `Ctrl` la direzione scatta a passi di 15°.
2. Trascinare la maniglia finale per modificare direzione e profondità.

Nella barra delle proprietà: **Profondità dell'ombra a blocchi**, **Direzione dell'ombra a blocchi**, **Colore dell'ombra a blocchi**, **Espandi ombra a blocchi**, **Semplifica: ometti la parte sotto l'oggetto**, **Rimuovi fori**, **Includi il contorno dell'oggetto**, **Separa ombra a blocchi (Ctrl+K)** e **Elimina ombra a blocchi**.

## Inviluppo

Un inviluppo colloca attorno all'oggetto una cornice deformabile; l'oggetto si adatta alla forma della cornice. Il testo resta modificabile come testo.

1. Selezionare l'oggetto e scegliere **Effetti > Inviluppo** (`Ctrl+F7`). Si apre la finestra mobile **Inviluppo**.
2. Fare clic su **Nuovo inviluppo**: attorno all'oggetto compare un inviluppo rettangolare.
3. Trascinare le maniglie dell'inviluppo per deformarlo.

Nella finestra mobile e nella barra delle proprietà:

- **Scegli un modello:** forme già pronte come **Arco verso l'alto**, **Arco verso il basso**, **Rigonfiamento**, **Vita**, **Bandiera**, **Prospettiva**, **Cerchio**, **Rombo**, **Cuscino**, **Botte**, **Stemma**, **Cuore** oppure **Onda**.
- **Inviluppo da oggetto …**: usa la forma di un altro oggetto come inviluppo; fare poi clic su quell'oggetto.
- Modalità per trascinare le maniglie: **Modalità linea retta**, **Modalità arco singolo**, **Modalità arco doppio**, **Modalità senza vincoli**.
- **Mappatura:** come l'oggetto viene adattato all'inviluppo: **Libera**, **Orizzontale**, **Originale**, **Mastice** oppure **Verticale**.
- **Sovrapponi all'inviluppo esistente**: un nuovo inviluppo agisce in aggiunta a quello esistente.
- **Elimina inviluppo**, **Applica**.

Le stesse impostazioni sono disponibili con lo strumento **Inviluppo** nel menu a comparsa degli strumenti interattivi.

<!-- Image: lettering in the "Arc Up" envelope with handles -->

[Video: Piegare il testo in forma: inviluppo da oggetto, sfumatura oro e doppio contorno](https://www.youtube.com/watch?v=mULVFW4GiXg)

## Estrusione

Un'estrusione prolunga l'oggetto in profondità, in modo che appaia tridimensionale.

1. Scegliere **Effetti > Estrusione** (oppure lo strumento **Estrusione**).
2. Trascinare allontanandosi dall'oggetto. Le facce laterali si estendono fino al puntatore del mouse.
3. Trascinare poi la maniglia del punto di fuga per modificare direzione e profondità.

Impostazioni nella barra delle proprietà:

| Campo | Effetto |
|---|---|
| **Tipo di estrusione** | **Retro piccolo (punto di fuga)**: il retro si rimpicciolisce; **Retro parallelo**: il retro resta della stessa dimensione |
| **Profondità estrusione** | profondità delle facce laterali |
| **Colore estrusione** | colore delle facce laterali |
| **Illuminazione (ombreggiatura dei lati)** | ombreggia le facce laterali più chiare o più scure a seconda del loro orientamento |
| **Elimina estrusione** | rimuove l'effetto |

### Ruotare l'estrusione nello spazio

Sotto **Ruota estrusione** si trova una sfera: trascinarla per ruotare liberamente l'estrusione nello spazio; con `Shift` ruota attorno all'asse di visione. Nei campi si inseriscono valori esatti:

- **X:** rotazione attorno all'asse orizzontale (inclinazione)
- **Y:** rotazione attorno all'asse verticale (panoramica)
- **Z:** rotazione nel piano

**Reimposta rotazione** porta tutti gli angoli a 0.

<!-- Image: extruded letter rotated in space, with the rotation sphere in the property bar -->

## Prospettiva

**Effetti > Aggiungi prospettiva** colloca sopra l'oggetto selezionato un quadrilatero con quattro maniglie d'angolo. Trascinare gli angoli per distorcere l'oggetto in prospettiva, ad es. in modo che sembri appoggiato su una superficie inclinata. Nel farlo l'oggetto viene convertito in curve. `Esc` termina lo strumento.

[Video: Scritta 3D scanalata fatta di linee – prospettiva, distorsione, fusione](https://www.youtube.com/watch?v=pBJzuD48PWU)

## Trasparenza

**Effetti > Trasparenza …** seleziona lo strumento **Trasparenza**. Trascinare sopra l'oggetto per creare una sfumatura di trasparenza. Scegliere il tipo nella barra delle proprietà:

- **Nessuno**, **Uniforme**, **Lineare**, **Radiale**, **Conico** oppure **Motivo**
- **Inizio:** e **Fine:** trasparenza all'inizio e alla fine della sfumatura (con **Uniforme** solo **Inizio:**)
- **Modalità di fusione**: vedere sotto
- con **Motivo**: **Scegli motivo di trasparenza …**

Facendo clic su un nodo della sfumatura, una piccola finestra accanto mostra la trasparenza di quel nodo.

Una trasparenza semplice e uniforme si può impostare anche nella finestra mobile [Proprietà oggetto](05-fuellung-kontur.md#docker-properties).

## Sfocatura

**Effetti > Sfocatura …** seleziona lo strumento **Sfocatura**. Funziona come lo strumento Trasparenza: in modo uniforme oppure come sfumatura trascinata sopra l'oggetto. La sfocatura agisce su qualsiasi oggetto, compresi gruppi, testo e immagini; i tracciati restano nitidi e modificabili.

## Modalità di fusione

La modalità di fusione determina come un oggetto si combina con tutto ciò che si trova sotto di esso. La si imposta nella barra delle proprietà dello strumento Trasparenza oppure nella finestra mobile **Proprietà oggetto** sotto **Modalità di fusione:**.

Le scelte comprendono **Normale**, **Moltiplica**, **Scolora**, **Sovrapponi**, **Luce soffusa**, **Luce intensa**, **Colore scherma**, **Colore brucia**, **Aggiungi**, **Sottrai**, **Differenza**, **Esclusione**, **Se più chiaro**, **Se più scuro**, **Tonalità**, **Saturazione**, **Colore**, **Luminosità** e **Inverti**.

> **Suggerimento:** **Moltiplica** colora una foto senza schiarire le zone scure, ad esempio con un rettangolo rosso sopra un'immagine in bianco e nero.

[Video: Foto con cornice sfrangiata e tinta rossa – effetto cornice e moltiplica](https://www.youtube.com/watch?v=ErBpKuSLqDo)

## Lente {#docker-lens}

Una lente modifica l'aspetto di tutto ciò che si trova sotto di essa: l'oggetto lente agisce come un filtro o una lente d'ingrandimento.

1. Disegnare una forma sopra gli oggetti, ad es. un cerchio, e selezionarla.
2. Scegliere **Effetti > Lente …** (`Alt+F3`). Si apre la finestra mobile **Lente**.
3. Sotto **Tipo:** scegliere la lente, impostare i valori e fare clic su **Applica**.

| Tipo | Effetto |
|---|---|
| **Schiarisci** | schiarisce (o scurisce) |
| **Aggiunta colore** | aggiunge un colore |
| **Limite colore** | lascia passare un solo colore |
| **Mappa colori personalizzata** | mappa la luminosità su un intervallo tra due colori (**Da:** / **A:**) |
| **Fish-eye** | rigonfia l'immagine sotto la lente (**Tasso:**) |
| **Mappa termica** | falsi colori come una termocamera (**Rotazione tavolozza:**) |
| **Inverti** | inverte i colori |
| **Ingrandisci** | lente d'ingrandimento (**Fattore:**) |
| **Scala di grigi colorata** | scala di grigi in un solo colore |
| **Trasparenza** | rende la lente traslucida |
| **Wireframe** | mostra gli oggetti sottostanti solo come contorni, nel proprio colore di contorno e di riempimento |
| **Effetto bitmap** | applica un effetto bitmap (**Effetto:**) all'area sotto la lente |

Altre impostazioni:

- **Congelato**: ciò che la lente mostra in quel momento diventa un insieme di oggetti separati che si possono spostare.
- **Punto di vista**: la lente mostra ciò che si trova attorno a questo punto (**x:**, **y:**) invece di ciò che si trova direttamente sotto di essa.

<!-- Image: circle as a magnifying glass over a map, Lens docker -->

## Smussatura

**Effetti > Smussatura …** conferisce all'area selezionata un bordo illuminato in modo tridimensionale.

| Campo | Effetto |
|---|---|
| **Stile:** | **Nessuno**, **Bordo morbido** oppure **Rilievo** |
| **Offset:** | **Fino al centro** oppure una **Distanza:** fissa in mm dal bordo |
| **Intensità:** | intensità di luce e ombra |
| **Direzione luce:** | la direzione da cui proviene la luce (da 0 a 360°) |
| **Altezza luce:** | quanto è alta la luce (da 1 a 89°) |

## SuperClip

Con SuperClip si collocano foto, motivi o grafiche all'interno di una cornice: in una forma, in un cerchio o perfino in un testo. È visibile solo ciò che si trova all'interno della cornice; il contenuto resta spostabile e sostituibile.

**Inserire il contenuto in una cornice:**

1. Selezionare il contenuto, ad es. una foto.
2. Scegliere **Effetti > SuperClip > Inserisci nella cornice …**.
3. Fare clic sulla cornice.

Più rapido trascinando: trascinare il contenuto sulla cornice con lo strumento Puntatore e premere `W` prima di rilasciare: il contenuto entra nella cornice (aggiunto al contenuto esistente). Con `R` invece di `W` sostituisce il contenuto esistente.

**Altri comandi nel menu Effetti > SuperClip:**

| Comando | Effetto |
|---|---|
| **Estrai contenuto** | estrae di nuovo il contenuto dalla cornice |
| **Modifica SuperClip** | seleziona il contenuto, in modo da poterlo spostare, ridimensionare o modificare |
| **Termina modifica** | torna alla cornice |
| **Crea cornice SuperClip vuota** | trasforma l'oggetto selezionato in una cornice vuota per un contenuto da aggiungere in seguito |
| **Blocca contenuto nel SuperClip** | il contenuto si sposta insieme alla cornice |
| **Mostra l’esterno (ritaglia la forma)** | mostra il contenuto solo all'esterno della cornice: la forma della cornice diventa un foro |
| **Nascondi cornice (solo maschera)** | la cornice stessa non viene mostrata e agisce solo come maschera |
| **Centra contenuto**, **Adatta contenuto proporzionalmente**, **Riempi cornice proporzionalmente**, **Allunga contenuto alle dimensioni della cornice** | adatta il contenuto alla cornice |

Quando è selezionato un SuperClip, sopra il disegno compare una piccola barra con **Modifica SuperClip**, **Seleziona contenuto SuperClip**, **Estrai contenuto**, **Blocca contenuto (si sposta con la cornice)** e **Adatta contenuto**. Durante la modifica, terminare con **Fine** oppure `Esc`.

### Immagini come maschere

Anche un'immagine può fungere da cornice. Se è scontornata (vedere [Assistente di scontorno](08-bitmaps.md)), a ritagliare non è il
rettangolo dell'immagine ma il soggetto: dove l'immagine è opaca il contenuto è visibile, dove è trasparente non lo
è. In questo modo si può riempire, ad esempio, la sagoma di una persona con un motivo o con una seconda foto.

**Mostra l’esterno (ritaglia la forma)** inverte questo comportamento: il contenuto riceve un foro con la forma del soggetto, come una scritta
da cui è ritagliata la sagoma. **Nascondi cornice** non mostra più l'immagine stessa, che agisce allora solo come maschera. Entrambe le opzioni
si possono attivare anche nella barra del SuperClip. Tutto resta non distruttivo: **Estrai contenuto** riporta indietro gli
originali.

La via più rapida sono i comandi di modellazione (capitolo [Oggetti](04-objekte.md)): **Ritaglio** con un'immagine scontornata come strumento
ritaglia il suo soggetto dalla destinazione, **Intersezione** mantiene solo la parte della destinazione che si trova all'interno del soggetto.
Funziona anche al contrario: una foto si può ritagliare con una forma vettoriale senza trasformarla in curva.

<!-- Image: photo inside lettering as a SuperClip, with the SuperClip bar -->

[Video: Creare un volantino immobiliare completo – cornici per foto, SuperClip e tipografia](https://www.youtube.com/watch?v=2BEWZDCxU9A)

## Regolazioni {#docker-adjustments}

La finestra mobile **Regolazioni** (**Finestra > Finestre mobili > Regolazioni**) corregge le immagini direttamente con i cursori, senza finestra di dialogo. Agisce sull'oggetto selezionato: immagini, ma anche oggetti vettoriali, testo e gruppi. Le regolazioni vengono aggiunte alla pila degli effetti come effetti live: l'oggetto stesso resta invariato e i valori si possono modificare in qualsiasi momento.

| Sezione | Cursori |
|---|---|
| **Bilanciamento del bianco** | Temperatura (più freddo–più caldo), Tinta (verde–magenta) |
| **Luce** | Luminosità, Contrasto, Luci, Ombre, Mezzitoni |
| **Colore** | Tonalità, Saturazione, Chiarezza |
| **Bilanciamento colore** | Ciano–Rosso, Magenta–Verde, Giallo–Blu |

- Fare clic su un titolo per espandere o comprimere una sezione.
- La **casella di spunta** a destra disattiva e riattiva una sezione: comodo per il confronto con l'originale.
- La freccia **Reimposta** riporta una sezione a zero, **Reimposta tutto** in basso reimposta tutto.
- **Predefiniti** in alto imposta più cursori in una volta (ad esempio *Più caldo*, *Schiarire le ombre*, *Colori vivaci*, *Bianco e nero*). Con **+** si salvano le impostazioni attuali come predefinito personale.
- **Applica** converte l'oggetto con tutti i suoi effetti in un'immagine; dopo di che le regolazioni non si possono più modificare.

Il rilascio di un cursore crea un passaggio di annullamento. Le sezioni compaiono anche nella finestra mobile **Effetti**, dove si possono riordinare.

## Effetti bitmap su oggetti vettoriali {#docker-effects}

I filtri del menu **Bitmap** (sfocatura, effetti artistici, cornici ecc.) agiscono anche su oggetti vettoriali e testo. Lì non modificano gli oggetti, ma vengono applicati come **effetto live**: l'oggetto resta modificabile e l'effetto viene ricalcolato a ogni modifica. Su un'immagine, invece, i filtri modificano i pixel. Il capitolo [Bitmap](08-bitmaps.md#dlg-bitmap-effects) descrive i singoli filtri.

La finestra mobile **Effetti** (**Finestra > Finestre mobili > Effetti**) elenca gli effetti live dell'oggetto selezionato, dall'alto verso il basso nell'ordine in cui vengono applicati.

| Elemento | Effetto |
|---|---|
| Segno di spunta (occhio) | attiva o disattiva l'effetto |
| Doppio clic su un effetto, **Modifica …** | apre le impostazioni dell'effetto |
| **Sposta su (applica prima)** / **Sposta giù (applica dopo)** | modifica l'ordine |
| **Elimina effetto** | rimuove l'effetto |
| **Applica effetti** | converte l'oggetto insieme ai suoi effetti in una bitmap |

<!-- Image: Effects docker with two live effects on a text -->

[Video: Effetti bitmap in sintesi: 8 effetti su una foto](https://www.youtube.com/watch?v=zhL5F3JGeNI)

## Effetti tracciato {#docker-path-effects}

Gli effetti tracciato modificano la forma di un oggetto senza distruggerlo: si continua a modificare la forma originale (ad esempio con lo strumento Modella), mentre viene disegnato ed esportato il risultato. La finestra mobile **Effetti tracciato** (**Finestra > Finestre mobili > Effetti tracciato**) elenca gli effetti dell'oggetto selezionato; vengono applicati in ordine.

| Effetto | Effetto sulla forma |
|---|---|
| **Irruvidisci** | sposta la linea in modo casuale trasversalmente alla sua direzione: **Distanza:** tra i punti, **Intensità:** dello spostamento, **Casualità:** per un motivo diverso, **Morbido** per transizioni arrotondate invece che frastagliate |
| **Arrotonda angoli** | arrotonda tutti gli angoli vivi con il **Raggio:** |
| **Piega** | incurva la forma lungo un arco; **Curvatura:** in % di un semicerchio, valori negativi piegano verso il basso |
| **Motivo lungo il tracciato** | ripete una forma lungo la linea (**Ripeti**) oppure la allunga una sola volta su tutta la lunghezza; **Distanza:** tra le ripetizioni, **Larghezza:** trasversale alla linea |
| **Simmetria speculare** | aggiunge l'immagine speculare rispetto a un asse passante per **Centro X:** / **Centro Y:** con l'angolo **Asse:** |
| **Simmetria rotazionale** | aggiunge **Numero:** copie ruotate attorno al centro |

Scegliere l'effetto nell'elenco in alto e fare clic su **Aggiungi**. Per **Motivo lungo il tracciato** selezionare insieme la linea e la forma del motivo; l'oggetto selezionato più in alto diventa il motivo. La casella di spunta davanti a un effetto lo disattiva e lo riattiva, **Su** / **Giù** modificano l'ordine e **Rimuovi** lo elimina. **Disponi > Converti in curve** trasforma il risultato in una curva fissa.

### Disegno simmetrico

Con **Disegna le nuove forme in modo simmetrico** tutte le curve, i rettangoli, le ellissi e i poligoni disegnati di nuovo ricevono automaticamente un effetto di simmetria: **Specchia** rispetto a un asse (angolo **Asse:**) oppure **Ruota** con **Numero:** copie. Impostare il centro con **Centro pagina**, **Centro della selezione** oppure come valori numerici. Mentre la modalità è attiva, l'area di disegno mostra l'asse o i raggi come linea tratteggiata arancione.

### Disegno in prospettiva

Nell'area **Disegno in prospettiva** attivare **Disegna le nuove forme sul piano** e scegliere il **Piano:** **Pavimento**, **Parete sinistra**, **Parete destra** oppure **Dalla selezione**. Per quest'ultimo, selezionare prima un quadrilatero, ad esempio una curva con quattro nodi, e fare clic su **Usa il quadrilatero selezionato**. Il piano compare come griglia blu.

Tutto ciò che ora si disegna con gli strumenti Rettangolo, Ellisse, Poligono o con gli strumenti per le curve giace sul piano: un rettangolo diventa un trapezio nella griglia, un cerchio un'ellisse prospettica. Gli angoli trascinati restano dove li si è trascinati. Le forme mantengono l'effetto tracciato **Prospettiva** e restano modificabili in piano; insieme al disegno simmetrico, le copie vengono create sul piano.

## Simboli e cloni {#docker-symbols}

Simboli e cloni sono riferimenti a un originale: quando si modifica l'originale, tutti i riferimenti cambiano di conseguenza. Questo fa risparmiare lavoro con loghi, icone o elementi decorativi che compaiono più volte.

### Cloni

1. Selezionare un oggetto.
2. Scegliere **Modifica > Clona**.

Il clone si può spostare, ridimensionare e ruotare. Prende forma, colore ed effetti dall'originale.

### Cloni affiancati {#dlg-tiled-clones}

**Modifica > Cloni affiancati …** crea da un oggetto selezionato un motivo di righe e colonne. L'anteprima mostra subito il risultato.

| Impostazione | Effetto |
|---|---|
| **Righe:** / **Colonne:** | dimensione della griglia; l'originale forma la tessera in alto a sinistra |
| **Simmetria:** | **Sposta**, **Specchia colonne**, **Specchia colonne e righe**, **Ruota di 180° alternativamente** oppure **Ruota di 90° (rosetta a 4)** |
| **Distanza orizzontale:** / **Distanza verticale:** | distanza tra le tessere in % della dimensione dell'oggetto (negativa: sovrapposte) |
| **Sfalsamento per riga:** | sposta ogni riga della % indicata della larghezza, ad esempio 50 % per un motivo a mattoni |
| **Ruota:** / **Scala:** | rotazione in gradi e variazione di dimensione in % che cresce da colonna a colonna (campo di sinistra) o da riga a riga (campo di destra) |
| **Cloni collegati (seguono l’originale)** | le tessere sono cloni: se si modifica l'originale, cambia l'intero motivo. Senza questa opzione vengono create copie indipendenti |
| **Tonalità (solo copie):** | per le copie, ruota la tonalità del riempimento e del contorno di colonna in colonna o di riga in riga dell'angolo indicato |

Le tessere vengono collocate in un gruppo "Cloni affiancati" accanto all'originale.

### Simboli

1. Selezionare uno o più oggetti.
2. Scegliere **Modifica > Simbolo > Nuovo simbolo …** e inserire un nome.

Gli oggetti diventano la definizione del simbolo; al loro posto compare un'istanza del simbolo.

La finestra mobile **Gestione simboli** (**Modifica > Simbolo > Gestione simboli**, `Ctrl+F3`) elenca tutti i simboli del documento con il numero delle loro istanze:

- **Inserisci** (oppure doppio clic): colloca un'istanza al centro della pagina corrente.
- **Rinomina …**: assegna al simbolo un nuovo nome.
- **Elimina**: rimuove il simbolo. Ciò è possibile solo quando nessuna istanza è più in uso.

### Tornare a oggetti ordinari

**Modifica > Simbolo > Riconverti in oggetti** trasforma i cloni o le istanze di simbolo selezionati in oggetti indipendenti che non seguono più l'originale.

## Codice QR {#dlg-qrcode}

**Modifica > Inserisci codice QR …** crea un codice QR come oggetto vettoriale. Resta modificabile: quando è selezionato un codice QR, **Modifica codice QR …** nella barra delle proprietà apre la stessa finestra di dialogo.

1. Sotto **Contenuto:** scegliere il tipo: **Testo**, **Sito web**, **E-mail**, **Telefono**, **SMS**, **Wi-Fi** oppure **Biglietto da visita**.
2. Compilare i campi, ad es. l'indirizzo web oppure, per il Wi-Fi, **Nome della rete:**, **Password:** e **Crittografia:**.
3. Impostare l'aspetto sotto **Aspetto** e fare clic su **OK**.

| Impostazione | Effetto |
|---|---|
| **Correzione errori:** | **L – 7 %**, **M – 15 %**, **Q – 25 %** oppure **H – 30 %**. Una correzione degli errori più alta si legge anche se il codice è sporco o ha un logo al centro, ma richiede più moduli |
| **Moduli:** | **Quadrati** oppure **Punti** |
| **Zona di rispetto:** | margine vuoto attorno al codice, in moduli; lo standard ne richiede 4 |
| **Colore:** | colore dei moduli |
| **Sfondo:** | casella di spunta e colore per uno sfondo |
| **Dimensione:** | lunghezza del lato in mm (solo all'inserimento) |

Sotto l'anteprima, la finestra di dialogo mostra la versione, il numero di moduli e la quantità di dati. Se i moduli diventano troppo piccoli per la stampa, viene visualizzato un avviso.

> **Suggerimento:** Prima di stampare, provare sempre un codice QR con un telefono cellulare.

[Video: Volantino aziendale con fotomosaico e codice QR – rettangoli ruotati, SuperClip, modalità di fusione](https://www.youtube.com/watch?v=VYYiiuXrGNw)

## Codice a barre {#barcode}

**Modifica > Inserisci codice a barre** colloca un codice a barre al centro della pagina. Resta un oggetto modificabile: nella barra delle proprietà scegliere il tipo (**EAN-13**, **EAN-8**, **UPC-A**, **Code 128** oppure **ITF (2 di 5 interlacciato)**), inserire il contenuto e attivare o disattivare il testo leggibile sotto le barre.

- Per EAN e UPC basta il numero senza cifra di controllo; TANGENTA la aggiunge. Una cifra di controllo errata viene segnalata e il codice viene allora mostrato come cornice vuota.
- Code 128 accetta lettere, cifre e segni di punteggiatura (senza dieresi); un contenuto di sole cifre con lunghezza pari viene codificato in modo particolarmente compatto.
- Le barre usano il colore di riempimento dell'oggetto. Il ridimensionamento modifica larghezza e altezza dei moduli; per la stampa, la larghezza del modulo EAN non dovrebbe scendere sotto 0.26 mm (dimensione predefinita 0.33 mm).

## Fotomosaico e puntinismo

**Effetti > Fotomosaico …** ricompone un'immagine selezionata con le immagini di una cartella, e **Effetti > Puntinismo …** la ricompone come griglia vettoriale di cerchi, quadrati o di una seconda forma selezionata. Gli effetti sotto **Effetti > Regola** e **Effetti > Correzione** agiscono sulle immagini. Il capitolo [Bitmap](08-bitmaps.md) descrive entrambi.
