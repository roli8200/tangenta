# Modificare gli oggetti

Questo capitolo mostra come selezionare, spostare, ridimensionare, ruotare e ordinare gli oggetti, come allinearli, raggrupparli e combinarli in nuove forme e come modificare le curve nodo per nodo.

## Selezionare

La maggior parte dei comandi agisce sulla selezione. Si seleziona con lo strumento [Puntatore](03-werkzeuge.md#tool-pick).

| Azione | Effetto |
|---|---|
| clic su un oggetto | lo seleziona |
| `Shift`+clic | aggiunge un oggetto alla selezione o lo toglie da essa |
| trascinare in un'area vuota | riquadro di selezione: seleziona gli oggetti che si trovano completamente al suo interno |
| `Shift`+trascinamento in un'area vuota | aggiunge alla selezione con il riquadro |
| `Ctrl+A` | **Modifica > Seleziona tutto > Seleziona tutto** |
| `Esc` o clic in un'area vuota | annulla la selezione |

In **Modifica > Seleziona tutto** ci sono anche **Testo** (tutti gli oggetti di testo) e **Nodi** (tutti i nodi della curva in corso di modifica con Forma). **Modifica > Trova e sostituisci > Trova oggetti …** seleziona gli oggetti in base alle loro proprietà.

La barra di stato mostra che cosa è selezionato. Gli oggetti bloccati mostrano piccoli lucchetti invece delle maniglie.

### Trovare oggetti {#dlg-find-objects}

**Modifica > Trova e sostituisci > Trova oggetti …** seleziona tutti gli oggetti della pagina che corrispondono ai criteri indicati:

| Campo | Effetto |
|---|---|
| **Tipo:** | **Tutti i tipi**, **Rettangoli**, **Ellissi**, **Poligoni e stelle**, **Curve**, **Testo**, **Immagini**, **Gruppi**, **Tabelle** oppure **Cloni e simboli** |
| **Il nome contiene:** | solo oggetti il cui nome (Gestione oggetti) contiene questo testo; maiuscole e minuscole non contano |
| **Stesso riempimento dell'oggetto selezionato** | solo oggetti con esattamente lo stesso riempimento del primo oggetto selezionato |
| **Stesso contorno dell'oggetto selezionato** | lo stesso per colore e spessore del contorno |

**Seleziona** sostituisce la selezione con gli oggetti trovati; la barra di stato indica quanti oggetti sono stati trovati. Per le due condizioni «Stesso …» selezionare prima un oggetto di esempio.

## Trasformare

<!-- Immagine: selezione in modalità ridimensionamento e in modalità rotazione/inclinazione -->

### Spostare

- Trascinare l'oggetto. `Ctrl` vincola il movimento in orizzontale o in verticale.
- Durante il trascinamento l'originale resta al suo posto e la nuova posizione appare come contorno blu. Il passaggio di annullamento viene creato solo al rilascio.
- Durante lo spostamento, la selezione si aggancia a nodi, centri, bordi, linee guida e alla pagina (vedere [Aggancio](#snapping)).
- Digitare valori esatti in **Posizione x (centro)** e **Posizione y (centro)** nella barra delle proprietà.

### Spostare con i tasti freccia

| Tasto | Effetto |
|---|---|
| tasto freccia | spostamento della distanza di spostamento della pagina (predefinito 0,1 mm) |
| `Shift`+tasto freccia | super spostamento: un multiplo della distanza |
| `Ctrl`+tasto freccia | micro spostamento: una frazione della distanza |

La distanza si imposta nella barra delle proprietà quando nulla è selezionato: **Distanza di spostamento (tasti freccia)**. I fattori per il super spostamento e il micro spostamento (predefiniti ×2 e ÷2) si impostano in **Strumenti > Opzioni …**, pagina **Righelli**, in **Super spostamento (Maiusc)** e **Micro spostamento (Ctrl)**. I tasti freccia funzionano solo quando l'area di disegno ha lo stato attivo.

### Ridimensionare e allungare

- Trascinare una **maniglia d'angolo**: ridimensionamento proporzionale.
- Trascinare una **maniglia laterale**: solo più largo/stretto o più alto/basso.
- `Shift`: dal centro. `Ctrl`: a passi del 100 %.
- Valori esatti: **Larghezza**, **Altezza**, **Scala orizzontale**, **Scala verticale** nella barra delle proprietà. Con **Mantieni proporzioni**, le due direzioni cambiano insieme. Una scala in percentuale si riferisce alle dimensioni correnti; in seguito il campo torna al 100 %.

### Ruotare e inclinare

1. Fare clic una seconda volta sull'oggetto selezionato. Le maniglie diventano frecce doppie e al centro compare il centro di rotazione ⊙.
2. Trascinare una **maniglia d'angolo** per ruotare (`Ctrl`: passi di 15°) o una **maniglia laterale** per inclinare.
3. In precedenza si può trascinare il centro di rotazione ⊙ in un'altra posizione.

Un altro clic torna al ridimensionamento. L'angolo si può anche digitare direttamente in **Angolo di rotazione (senso antiorario)**. Per ruotare, specchiare, ridimensionare e inclinare liberamente attorno a un punto qualsiasi, usare lo strumento [Trasformazione libera](03-werkzeuge.md#tool-transform).

### Specchiare

- I pulsanti **Specchia orizzontalmente** e **Specchia verticalmente** nella barra delle proprietà o nel menu **Disponi**.
- Oppure trascinare una maniglia con `Ctrl` oltre il lato opposto (−100 %).

**Disponi > Cancella trasformazioni** rimuove di nuovo rotazione, inclinazione e specchiatura.

### Copiare durante il trascinamento

| Azione | Effetto |
|---|---|
| clic destro durante il trascinamento (spostamento, ridimensionamento, rotazione, inclinazione) | l'originale resta, al rilascio viene creata una copia nella nuova posizione (un passaggio di annullamento) |
| `Space` durante il trascinamento | timbra subito una copia nella posizione corrente e si continua a trascinare |
| trascinare con il pulsante destro del mouse | al rilascio un menu chiede: **Sposta qui**, **Copia qui**, **Copia riempimento qui**, **Copia contorno qui**, **Copia tutte le proprietà qui**, **SuperClip all'interno** |

### Duplicare {#dlg-duplicate}

| Comando | Tasto | Effetto |
|---|---|---|
| **Modifica > Duplica** | `Ctrl+D` | copia spostata della distanza di duplicazione |
| **Modifica > Duplica sul posto** | `+` del tastierino numerico | copia senza spostamento |
| **Modifica > Duplicazione multipla …** | `Ctrl+Shift+D` | numero di copie con spostamento orizzontale e verticale |
| **Modifica > Ripeti** | `Ctrl+R` | ripete l'ultimo comando sulla selezione corrente |

La distanza di duplicazione si imposta nella barra delle proprietà quando nulla è selezionato (**Distanza di duplicazione orizzontale**, **Distanza di duplicazione verticale**).

Nella finestra di dialogo **Duplicazione multipla** si indicano **Numero di copie:** e anche **Offset orizzontale:** e **Offset verticale:**; ogni copia si trova spostata di questo offset rispetto alla precedente. Per griglie di molte copie (piastrelle, motivi) sono adatti anche i [Cloni affiancati](07-effekte.md#dlg-tiled-clones), per biglietti da visita su un foglio di stampa l'[Imposizione](12-dateien.md#dlg-imposition).

[Video: Lo strumento Puntatore – scalare, specchiare, ruotare, inclinare, duplicare](https://www.youtube.com/watch?v=NiArYGaMrtI)

## Finestra mobile Trasformazioni {#docker-transform}

La finestra mobile **Trasformazioni** trasforma la selezione con valori esatti. Si apre con **Disponi > Trasformazioni** o direttamente con una scorciatoia:

| Pagina | Tasto | Campi |
|---|---|---|
| Posizione | `Alt+F7` | O, V in mm; **Posizione relativa** sposta di questi valori invece che in questa posizione |
| Rotazione | `Alt+F8` | angolo in gradi (senso antiorario) |
| Scala e specchio | `Alt+F9` | O, V in %; **Specchia orizzontalmente**, **Specchia verticalmente**, **Proporzionale** |
| Dimensioni | `Alt+F10` | L, A in mm; **Proporzionale** |
| Inclinazione | – | O, V in gradi |

<!-- Immagine: finestra mobile Trasformazioni, pagina Rotazione con punto di riferimento -->

1. Scegliere la pagina in alto e inserire i valori.
2. Nella griglia 3×3, scegliere il **Punto di riferimento** sul riquadro di delimitazione della selezione (ad esempio l'angolo attorno a cui ruotare).
3. Inserire un numero in **Copie** se si desidera creare delle copie. Ogni copia viene trasformata rispetto alla precedente; in questo modo si creano ad esempio file o rosoni.
4. Fare clic su **Applica**.

## Ordine

L'ordine di sovrapposizione si cambia in **Disponi > Ordine** o nel menu contestuale:

| Comando | Tasto |
|---|---|
| In primo piano sulla pagina | `Ctrl+Home` |
| In fondo alla pagina | `Ctrl+End` |
| In primo piano sul livello | `Shift+Page Up` |
| In fondo al livello | `Shift+Page Down` |
| Avanti di uno | `Ctrl+Page Up` |
| Indietro di uno | `Ctrl+Page Down` |
| Davanti a … / Dietro a … | fare poi clic sull'oggetto davanti o dietro al quale va posta la selezione (`Esc` annulla) |
| Inverti ordine | – |

**In primo piano sul livello** e **In fondo al livello** sono disponibili anche come pulsanti nella barra delle proprietà. Il capitolo [Pagine e livelli](11-seiten-ebenen.md) descrive livelli e pagine.

## Allinea e distribuisci {#docker-align}

### Allineamento rapido

Per i casi più comuni, in **Disponi > Allinea e distribuisci** ci sono comandi con un solo tasto:

| Comando | Tasto |
|---|---|
| Allinea a sinistra / Allinea a destra | `L` / `R` |
| Allinea in alto / Allinea in basso | `T` / `B` |
| Centra orizzontalmente / Centra verticalmente | `E` / `C` |
| Centra nella pagina | `P` |
| Centra orizzontalmente nella pagina / Centra verticalmente nella pagina | – |

Il riferimento è l'**ultimo oggetto selezionato** (nell'ordine in cui si è fatto clic). Se si è selezionato con un riquadro, è l'oggetto in alto a sinistra. Un singolo oggetto si allinea alla pagina.

### Finestra di dialogo Allinea e distribuisci {#dlg-align}

**Disponi > Allinea e distribuisci > Allinea e distribuisci …** (`Ctrl+Shift+A`, anche come pulsante nella barra delle proprietà quando sono selezionati più oggetti) apre una finestra con due schede. Resta aperta; **Applica** agisce sempre sulla selezione corrente.

![Finestra di dialogo Allinea e distribuisci, scheda Allinea](img/dlg-align.png)

- Scheda **Allinea**: **Sinistra**, **Centro** o **Destra** e **Alto**, **Metà** o **Basso**. In **Allinea oggetti a:** si sceglie il riferimento: **Oggetti attivi**, **Bordo pagina**, **Centro pagina**, **Griglia** o **Punto specificato** (con x e y in mm). **Per il testo:** è impostato su **Riquadro di delimitazione**: il testo viene allineato in base al suo riquadro di delimitazione.
- Scheda **Distribuisci**: in orizzontale **Sinistra**, **Centro**, **Spaziatura**, **Destra**, in verticale **Alto**, **Metà**, **Spaziatura**, **Basso**. **Spaziatura** crea spazi uguali tra gli oggetti. In **Distribuisci su** si sceglie **Estensione selezione** (tra gli oggetti più esterni) o **Estensione pagina** (sull'intera pagina).

## Raggruppare e combinare

| Comando (menu Disponi) | Tasto | Effetto |
|---|---|---|
| Raggruppa | `Ctrl+G` | riunisce la selezione in un gruppo; gli oggetti restano indipendenti |
| Annulla raggruppamento | `Ctrl+U` | scioglie il gruppo selezionato |
| Annulla tutti i raggruppamenti | – | scioglie anche i gruppi annidati |
| Combina | `Ctrl+L` | trasforma più oggetti in un'unica curva con più sottotracciati |
| Separa | `Ctrl+K` | scompone una curva nei suoi sottotracciati |

`Ctrl+K` separa inoltre fusione, contorno, estrusione e ombra a blocchi dall'oggetto di origine. Il testo artistico si scompone in righe, una singola riga in parole, una singola parola in caratteri; il testo resta testo e rimane al suo posto.

## Bloccare

- **Disponi > Blocca oggetto**: l'oggetto si può selezionare, ma non più spostare né modificare. Mostra piccoli lucchetti invece delle maniglie.
- **Disponi > Sblocca oggetto** rimuove il blocco per la selezione, **Sblocca tutti gli oggetti** per tutti gli oggetti.

Il menu contestuale mostra sempre quella delle due voci che corrisponde.

## Link e testo alternativo {#links}

Un **link** rende cliccabile nel PDF un oggetto o un punto del testo: una pagina web, un indirizzo e-mail, un numero di telefono o un'altra pagina del documento. Così un invito porta direttamente all'iscrizione, un'offerta al negozio online. Un **testo alternativo** descrive in una frase un'immagine o una grafica per le persone che non vedono che cosa vi è raffigurato; i lettori di schermo lo leggono ad alta voce.

| Dove | Link | Testo alternativo |
|---|---|---|
| Menu | **Modifica > Link …** | **Modifica > Testo alternativo …** |
| Menu contestuale (clic destro sull'oggetto) | **Link …** | **Testo alternativo …** |
| Durante la scrittura (clic destro nel testo) | **Link …** per il punto selezionato | – |
| Tastiera | `Ctrl+H` («H» come hyperlink), in entrambe le prospettive, durante la scrittura per il punto selezionato | – |
| Finestra mobile [Proprietà oggetto](05-fuellung-kontur.md#docker-properties) | campo **Link:** | campo **Testo alternativo:** |

Se si passa con il mouse su un oggetto con un link, il tooltip mostra l'indirizzo. Durante la scrittura i punti del testo con un link sono sottolineati da una sottile linea punteggiata blu; questa linea compare solo sullo schermo, non in stampa.

### Inserisci link {#dlg-link}

1. Selezionare l'oggetto oppure, durante la scrittura, evidenziare il testo. Senza evidenziazione TANGENTA prende il link sotto il cursore o la parola in corrispondenza del cursore.
2. Scegliere **Link …** (oppure `Ctrl+H`).
3. Scegliere il tipo e inserire l'indirizzo, poi **OK**.

| Tipo | Inserimento | Salvato come |
|---|---|---|
| **Sito web** | `www.esempio.ch` o un indirizzo completo | `https://www.esempio.ch` (se manca `https://`, TANGENTA lo aggiunge) |
| **E-mail** | `nome@esempio.ch` | `mailto:nome@esempio.ch` |
| **Telefono** | `+41 71 123 45 67` (sono ammessi spazi, `-`, `/` e parentesi) | `tel:+41711234567` |
| **Pagina del documento** | la pagina dall'elenco | salto a questa pagina |

Sotto il campo è indicato che cosa viene salvato oppure, in rosso, perché l'inserimento non è valido; **OK** funziona solo con un indirizzo valido. Se si digita un indirizzo e-mail o un numero di telefono in **Sito web**, TANGENTA riconosce da solo il tipo giusto. Altri tipi di indirizzo (ad esempio `javascript:` o `file:`) TANGENTA non li accetta mai.

Per il testo, **Sottolinea il testo collegato** è preselezionato, così nel PDF si vede dove si può fare clic. Se si continua a digitare alla fine di un link, il nuovo testo non ne fa più parte.

**Rimuovi link** compare quando esiste già un link; per il testo scompare così anche la sua sottolineatura. Ogni modifica si può annullare con **Annulla**.

Con la [correzione rapida](20-optionen.md#opt-text-quickcorrect) **Crea automaticamente i collegamenti ipertestuali**, gli indirizzi web (`www.…`, `https://…`) e gli indirizzi e-mail diventano link già durante la digitazione, non appena segue uno spazio o la fine del paragrafo.

### Testo alternativo {#dlg-alt-text}

1. Selezionare l'immagine o la grafica.
2. Scegliere **Testo alternativo …**.
3. Descrivere in una frase che cosa si vede e fare clic su **OK**.

A sinistra nella finestra di dialogo si vede un'anteprima della selezione. Il contatore sottostante consiglia al massimo circa 150 caratteri; le interruzioni di riga diventano spazi. Gli elementi puramente decorativi (linee, sfondi) non hanno bisogno di un testo alternativo. Un testo alternativo assegnato a un gruppo o a una cornice foto vale anche per l'immagine al suo interno.

### Che cosa arriva nell'output {#links-output}

| Output | Link | Testo alternativo |
|---|---|---|
| **Condividi come PDF**, **PDF da inviare** | aree cliccabili sopra l'oggetto o, riga per riga, sopra il punto del testo, anche ruotate e su ogni pagina; disattivabili con **Includi collegamenti ipertestuali** | come descrizione del link, se l'oggetto ha un link |
| **File > Esporta …** come PDF | cliccabili (anche senza Ghostscript) | come sopra |
| **SVG** e **HTML** | `<a>` sopra l'oggetto; nell'HTML i link a una pagina saltano alla sezione di quella pagina | `<title>` e `aria-label` con il ruolo «immagine» |
| **PDF/X** e **PDF per la tipografia** | omessi (lo standard vieta aree cliccabili nel formato finito) | – |

> **Limite:** TANGENTA non crea ancora un PDF completamente taggato e accessibile (PDF/UA) con ordine di lettura e testo alternativo su ogni immagine; Qt e Ghostscript non scrivono alcuna struttura per il contenuto della pagina. Nel PDF il testo alternativo compare quindi solo per gli oggetti con un link. Per le pagine web e SVG è completo.

La [verifica preliminare](12-dateien.md#dlg-pdf) segnala a richiesta le immagini senza testo alternativo: scheda **Documento**, **Segnala immagini senza testo alternativo**.

## Modellatura: saldatura, ritaglio, intersezione

Con i comandi di modellatura si combinano più oggetti in nuovi contorni. Sono disponibili in **Disponi > Modellatura**, come pulsanti nella barra delle proprietà (non appena sono selezionati almeno due oggetti) e nella finestra mobile **Modellatura**.

<!-- Immagine: risultato di Saldatura, Ritaglio e Intersezione su due cerchi -->

| Comando | Risultato |
|---|---|
| Saldatura | tutti gli oggetti vengono uniti in un unico contorno |
| Ritaglia | la destinazione perde ciò che gli altri oggetti coprono; gli altri restano |
| Intersezione | nuovo oggetto dall'area comune; gli originali restano |
| Semplifica | ogni oggetto perde ciò che è coperto dagli oggetti sovrastanti |
| Fronte meno retro | l'oggetto più in primo piano meno tutti gli altri; gli altri scompaiono |
| Retro meno fronte | l'oggetto più in fondo meno tutti gli altri; gli altri scompaiono |
| Contorno esterno | nuovo contorno attorno a tutto, senza fori e senza riempimento, sopra gli oggetti; gli originali restano |

Tramite il menu e la barra delle proprietà, la **destinazione** di Saldatura, Ritaglia e Intersezione è l'ultimo oggetto selezionato. Il risultato assume lo stile della destinazione. Le linee aperte vengono conservate come tratti di linea nella misura in cui si trovano all'interno dell'area dell'altro oggetto.

**Con immagini:** se è coinvolta un'immagine, il risultato non è una curva ma un SuperClip con una maschera; l'immagine e la
forma vengono conservate. Un'immagine scontornata ritaglia con il suo soggetto, non con il rettangolo dell'immagine: Ritaglia
fustella il soggetto dalla destinazione, Intersezione conserva solo la parte della destinazione che si trova nel soggetto.
Saldatura e Semplifica non funzionano con le immagini. Vedere [Immagini come maschera](07-effekte.md).

**Con spaziatura:** a destra dei pulsanti Ritaglia e Intersezione nella barra delle proprietà, la casella di controllo
**Spaziatura** attiva un margine; il cursore (fino a 20 mm) e il campo (fino a 1000 mm) lo impostano. Nel **ritaglio**,
l'oggetto che taglia agisce come se fosse più grande del margine: tutto attorno allo strumento resta dello spazio, lo
strumento stesso resta invariato (ad esempio un testo su un'area con 2 mm di spazio attorno alle lettere). L'**intersezione**
viene ridotta del margine e mantiene così la distanza da entrambi gli originali. Gli angoli del margine sono arrotondati
come con lo strumento Contorno. Il margine vale anche tramite il menu; con le immagini, la cornice del SuperClip diventa
di conseguenza più grande o più piccola (se lo strumento stesso è un'immagine, taglia senza margine).

[Video: Creare un menu completo – motivi, saldatura, foto e tipografia](https://www.youtube.com/watch?v=DI_K6VM9rEI)

### Finestra mobile Modellatura {#docker-shaping}

**Disponi > Modellatura > Modellatura …** apre la finestra mobile **Modellatura**. Mostra un'anteprima dell'operazione scelta e permette di decidere che cosa resta degli originali.

1. Selezionare gli oggetti di origine.
2. Scegliere l'operazione nella finestra mobile.
3. Attivare o disattivare **Mantieni oggetto di origine** e **Mantieni oggetto di destinazione**. Predefinito: Ritaglia mantiene l'origine, Intersezione mantiene entrambi.
4. Fare clic su **Salda a**, **Ritaglia** o **Interseca con** e poi sull'oggetto di destinazione. Per le altre operazioni, fare clic su **Applica**; valgono per la selezione.

**Linee aperte spesse come aree (da 0,5 mm di contorno)** (attivato): le linee aperte con un contorno marcato vengono saldate, ritagliate e intersecate con la loro larghezza visibile. In questo modo si può, ad esempio, tagliare a strisce una scritta con tratti spessi. Linee più sottili, o con l'opzione disattivata: solo la linea stessa, come prima.

## Convertire in curve

- **Disponi > Converti in curve** (`Ctrl+Q`) trasforma rettangolo, ellisse, poligono, testo e altre forme base in una curva i cui nodi si possono modificare liberamente. I tratti di supporto artistico vengono così scomposti. Le proprietà della forma base (ad esempio il raggio degli angoli) non si possono più modificare in seguito.
- **Disponi > Converti contorno in oggetto** (`Ctrl+Shift+Q`) trasforma il contorno in un'area riempita, ad esempio per i plotter da taglio.
- **Disponi > Unisci curve** unisce i punti finali vicini tra loro delle curve aperte selezionate. Se la fine incontra il proprio inizio, la curva viene chiusa.

## Modificare i nodi con Forma

Le curve si modificano con lo strumento [Forma](03-werkzeuge.md#tool-shape) (`F10`). Selezionare la curva e passare a Forma, oppure fare clic sulla curva con Forma.

<!-- Immagine: curva con nodi selezionati, punti di controllo e menu dei nodi -->

### Selezionare e spostare i nodi

- Un clic su un nodo lo seleziona, `Shift`+clic aggiunge alla selezione, un riquadro in un'area vuota ne seleziona più d'uno. **Modifica > Seleziona tutto > Nodi** (`Ctrl+Shift+Alt+A`) li seleziona tutti.
- Il trascinamento sposta i nodi selezionati; `Ctrl` vincola in orizzontale o in verticale.
- Un clic su un segmento ne seleziona il nodo finale. Trascinare un segmento di curva lo piega.
- I nodi selezionati mostrano i punti di controllo dei segmenti di curva adiacenti; trascinarli per cambiare la curvatura.

### Aggiungere ed eliminare nodi

- Un doppio clic sulla linea aggiunge lì un nodo.
- Un doppio clic su un nodo lo elimina, `Del` elimina tutti i nodi selezionati.
- **Aggiungi nodo** nella barra delle proprietà aggiunge un nuovo nodo al centro del segmento che precede ogni nodo selezionato.

### Comandi dei nodi

I comandi si trovano nella barra delle proprietà e nel menu dei nodi (clic destro su un nodo):

| Comando | Effetto |
|---|---|
| Aggiungi nodo / Elimina nodo | vedere sopra |
| Converti in linea | il segmento diventa diritto |
| Converti in curva | il segmento riceve punti di controllo e si può piegare |
| Nodo cuspide | i punti di controllo sono indipendenti: si crea un angolo |
| Nodo smussato | i punti di controllo si trovano su una linea, ma possono avere lunghezze diverse |
| Nodo simmetrico | i punti di controllo si trovano su una linea e hanno la stessa lunghezza |
| Chiudi/apri curva | collega inizio e fine, oppure apre la curva |
| Inverti direzione | inverte la direzione del tracciato (importante ad esempio per le punte di freccia) |

I tipi di nodo esistono solo per i nodi con segmenti su entrambi i lati. Per unire curve separate, usare **Disponi > Unisci curve**; per separare i sottotracciati, usare **Separa** (`Ctrl+K`).

### Trasformare più nodi

Quando sono selezionati più nodi, **Allunga e ridimensiona nodi** o **Ruota o inclina nodi** li racchiude in una cornice e li si trasforma come oggetti (`Shift`: dal centro, `Ctrl`: passi di 15° durante la rotazione). **Specchia nodi orizzontalmente** e **Specchia nodi verticalmente** specchiano i nodi selezionati.

[Video: Bordo ornamentale da un quadrato – ruotare i nodi con lo strumento Forma](https://www.youtube.com/watch?v=pE20JQipODE)

### Forme base senza conversione

- **Rettangolo:** trascinando un nodo d'angolo si arrotondano gli angoli, anche per rettangoli ruotati o inclinati. Se **Angoli uguali** è disattivato, solo quell'angolo.
- **Ellisse:** trascinando il nodo verso l'interno si ottiene un settore, verso l'esterno un arco (`Ctrl`: passi di 15°).
- **Poligono e stella:** un nodo trascina con sé tutti i nodi corrispondenti. Trascinando gli angoli si crea una stella; trascinando i punti medi dei lati si crea un poligono con lati curvi. `Ctrl` vincola alla direzione radiale.

## Finestra mobile Angoli {#docker-corners}

La finestra mobile **Angoli** (**Finestra > Finestre mobili > Angoli**) modifica gli angoli vivi di curve e forme base.

1. Selezionare gli oggetti. Se devono cambiare solo determinati angoli, selezionare quei nodi con Forma.
2. Scegliere **Raccordo**, **Smerlatura** o **Smusso**.
3. Inserire il **Raggio** (per lo smusso, la **Distanza**) in mm.
4. Fare clic su **Applica**.

La nota nella finestra mobile indica su che cosa agisce: su tutti gli angoli vivi della selezione o solo sui nodi selezionati. Le forme base vengono così convertite in curve; posizione, stile ed effetti restano. Il raggio è in mm, anche per gli oggetti ridimensionati.

[Video: Motivo a cubi da esagoni – arrotondare gli angoli e Riempimento intelligente](https://www.youtube.com/watch?v=-cqhIu04bSM)

## Aggancio {#snapping}

Durante il disegno, lo spostamento e il ridimensionamento, i punti si agganciano ad altri oggetti, alle linee guida, alla griglia e alla pagina. Un'indicazione accanto al punto di aggancio mostra a che cosa si è agganciato.

- **Ridimensionamento proporzionale** (trascinando un angolo): l'angolo trascinato si aggancia e le proporzioni vengono mantenute. Se si aggancia a una linea guida verticale o orizzontale, è quella linea a determinare le nuove dimensioni.
- **Strumento Forma:** anche i nodi e i punti di controllo si agganciano durante il trascinamento, anche quando si cambia la forma di un'immagine.
- Il raggio di aggancio è indicato in pixel dello schermo (**Raggio di aggancio**, vedere sotto). Con lo zoom ridotto copre quindi più millimetri sulla pagina, con lo zoom ingrandito meno.

L'aggancio si attiva e disattiva in **Visualizza > Aggancia a**:

| Voce | Tasto |
|---|---|
| Linee guida | – |
| Oggetti | `Alt+Z` |
| Pagina | – |
| Griglia | `Ctrl+Y` |
| Linee guida dinamiche | `Alt+Shift+D` |
| Linee guida di allineamento | `Alt+Shift+A` |
| Griglia delle linee di base | – |

**Visualizza > Aggancia a > Impostazioni …** apre nelle opzioni la pagina **Aggancia agli oggetti**. Lì si impostano:

- **Raggio di aggancio** in pixel: quanto deve avvicinarsi il mouse.
- **Mostra indicatori di posizione di aggancio** e **Suggerimento a schermo**.
- I tipi di aggancio: **Nodo**, **Intersezione**, **Punto medio**, **Quadrante**, **Tangente**, **Perpendicolare**, **Bordo**, **Centro**, **Linea di base del testo**.

Le **Linee guida dinamiche** mostrano durante il disegno linee temporanee passanti per i punti di aggancio (con un suggerimento a schermo per angolo e distanza). Le **Linee guida di allineamento** mostrano quando i bordi o i centri dell'oggetto trascinato sono allineati con altri oggetti. Le loro impostazioni si trovano nelle pagine delle opzioni con lo stesso nome. Il capitolo [Pagine e livelli](11-seiten-ebenen.md#guides) descrive linee guida, griglia e griglia delle linee di base.

### Distanze uguali e centro della pagina {#equal-spacing}

Quando si sposta un oggetto accanto ad altri, questo si aggancia non appena la sua distanza dall'oggetto vicino è uguale alla distanza sull'altro lato o alla distanza tra i vicini successivi. Segmenti viola con la misura in mm mostrano le distanze uguali, in orizzontale in una riga e in verticale in una colonna. Durante lo spostamento l'oggetto si aggancia anche al centro orizzontale e verticale della pagina, indicato da una linea tratteggiata. Anche quando si cambiano le dimensioni, TANGENTA mostra le distanze uguali e vi aggancia l'oggetto.

Così si distribuiscono tre o più oggetti in modo uniforme senza misurare, in entrambe le prospettive. Si disattiva in **Strumenti > Opzioni > Area di lavoro > Linee guida di allineamento** con **Mostra distanze uguali** (vedere [Linee guida di allineamento](20-optionen.md#opt-ws-alignment-guides)).

## Grafici {#charts}

Un grafico mostra dei numeri come colonne, barre, linea, area, torta, anello o indicatore di avanzamento. È un oggetto a sé: i numeri restano salvati nel documento e il grafico si ridisegna a ogni modifica. È grafica vettoriale e resta nitido a qualsiasi dimensione; il testo usa il carattere predefinito del documento.

> **Procedura:** passo dopo passo in [Grafico da una tabella Excel o Calc](18-ablaeufe.md#workflow-chart).

| Tipo | A cosa serve | Particolarità |
|---|---|---|
| **Grafico a colonne** | confrontare valori, ad esempio il fatturato per trimestre | anche in pila |
| **Grafico a barre** | come le colonne, ma in orizzontale; adatto a nomi lunghi | anche in pila |
| **Grafico a linee** | andamento nel tempo | smussato, con punti |
| **Grafico ad area** | andamento con area riempita | anche in pila, smussato |
| **Grafico a torta** | parti di un intero | solo la prima serie |
| **Grafico ad anello** | come la torta, con un foro al centro | solo la prima serie |
| **Indicatore di avanzamento** | un valore rispetto a un massimo, come anello o barra, con un numero grande | solo il primo valore |

Tutti i tipi tranne l'indicatore di avanzamento esistono anche **in 3D**: colonne e barre stanno come parallelepipedi, cilindri, coni o piramidi davanti a un pavimento e a una parete di fondo con le linee della griglia, torta e anello sono inclinati e hanno una parete laterale, linee e aree sono disposte come nastri una dietro l'altra. I solidi sono ombreggiati in tonalità graduate del colore della serie (luce da in alto a sinistra); assi, valori e legenda restano piatti. Anche in 3D tutto resta grafica vettoriale.

### Inserire

- **Inserisci > Grafico > Grafico …** apre la finestra di dialogo [Dati del grafico](#dlg-chart): scegliere il tipo, digitare o incollare i numeri, **Inserisci**.
- **Inserisci > Grafico > Grafico a colonne** (e gli altri tipi) inserisce subito il grafico con dati di esempio al centro della pagina visibile.
- In «Semplice»: scheda **Elementi**, sezione **Grafici** con modelli come «Colonne in pila 100%», «Semianello» e «Tachimetro» (vedere [Grafici in «Semplice»](21-einfach.md#simple-elemente-charts)).

Un nuovo grafico prende i colori del documento: i colori del marchio se è collegato un pacchetto CI, altrimenti i colori propri della tavolozza del documento, altrimenti i colori predefiniti. L'inserimento è un unico passaggio di annullamento.

### Modificare

- Un **doppio clic** sul grafico oppure **Modifica dati del grafico …** nel menu contestuale (clic destro) apre la finestra di dialogo [Dati del grafico](#dlg-chart) con tutte le impostazioni.
- Per un grafico selezionato, la **barra delle proprietà** mostra posizione e dimensioni, **Tipo di grafico**, a seconda del tipo **In pila** (e allora anche **100% (quote)**), **Smussato**, **Mostra punti** e **Semicerchio** (torta, anello; per l'avanzamento **Semicerchio (tachimetro)**), la **Legenda** (nessuna, in alto, a destra, in basso), **Mostra valori**, **3D** (attivato, con in più **Forma del solido**, **Profondità in percentuale** e **Inclinazione**), per torta e anello **Estrai le fette in percentuale**, **Modifica dati del grafico …** e i colori (un clic sul campo colore mostra il colore di ogni serie per modificarlo).
- In «Semplice» la barra contestuale mostra **Tipo**, **Modifica dati …**, **Colori**, **Legenda**, Mostra valori e In pila e **3D** (un menu: **Vista 3D** attivata e disattivata, forma del solido, inclinazione **Piatta dal davanti**, **Leggermente dall'alto** o **Ripida dall'alto**, per torta e anello **Estrai le fette**; vedere [La barra contestuale](21-einfach.md#simple-context)).
- Spostare, ridimensionare e ruotare il grafico come qualsiasi altro oggetto. La dimensione del testo delle etichette si imposta nella finestra di dialogo.

Ogni modifica dei dati o delle impostazioni è un passaggio di annullamento.

### Convertire in forme e testi

**Disponi > Converti in curve** (`Ctrl+Q`) trasforma il grafico in un normale gruppo di forme e testi; in «Semplice» si usa **Altro … > Converti in forme e testi**. Dopo si può modificare ogni colonna e ogni etichetta singolarmente, ma non più i numeri. È un passaggio di annullamento.

### Output e limiti

- Sullo schermo, in stampa, nel PDF, nelle immagini e in SVG ed EPS il grafico appare come grafica vettoriale; nel PDF le etichette restano testo vero e ricercabile.
- I formati senza un proprio oggetto grafico (ad esempio CDR, AI e DXF) lo ricevono come gruppo di curve e testi.
- Un grafico ha al massimo 100 categorie e 12 serie.
- Le versioni precedenti di TANGENTA (fino alla 0.95) non conoscono i grafici e non possono aprire documenti che ne contengono. Se qualcuno deve aprire il documento con una versione precedente, convertire prima i grafici in forme e testi.

## Dati del grafico {#dlg-chart}

All'inserimento la finestra di dialogo si chiama **Inserisci grafico**, alla modifica **Modifica dati del grafico**. In alto si sceglie il tipo, a sinistra ci sono i dati, a destra l'anteprima e sotto le schede **Aspetto** e **Colori e carattere**. L'anteprima mostra subito ogni modifica. **Inserisci** o **OK** applica tutto in un unico passaggio di annullamento, **Annulla** lo scarta.

### Tipo

I pulsanti in alto mostrano i sette tipi con una piccola immagine nei colori scelti: **Grafico a colonne**, **Grafico a barre**, **Grafico a linee**, **Grafico ad area**, **Grafico a torta**, **Grafico ad anello** e **Indicatore di avanzamento**. Un clic cambia il tipo; i dati restano.

### Dati

La tabella è strutturata come in un foglio di calcolo:

- La **prima riga** contiene i nomi delle serie, ad esempio «2025» e «2026».
- La **prima colonna** contiene le categorie, ad esempio da «Q1» a «Q4» oppure i mesi.
- Nelle altre celle si trovano i numeri. Scriverli come d'abitudine, in italiano con la virgola (`12,5`).

Sotto la tabella è indicato quante categorie e serie ci sono. Le celle senza un numero valido sono rosse e nel grafico restano vuote.

| Pulsante | Effetto |
|---|---|
| **Aggiungi categoria (riga)** | nuova riga alla fine |
| **Rimuovi le righe selezionate** | elimina le categorie selezionate |
| **Aggiungi serie (colonna)** | nuova colonna alla fine |
| **Rimuovi le serie selezionate** | elimina le serie selezionate |
| **Prendi la tabella dagli appunti (Excel, LibreOffice Calc)** | sostituisce i dati con la tabella copiata |
| **Importa tabella (CSV, Excel, Calc) …** | legge un file: `.csv`, `.tsv`, `.txt`, `.xlsx` oppure `.ods` |

**Incollare da Excel o Calc:** nel foglio di calcolo selezionare le celle insieme alle intestazioni, copiarle (`Ctrl+C`), fare clic nella tabella della finestra di dialogo e premere `Ctrl+V`. TANGENTA riconosce da sé se la prima riga contiene nomi e la prima colonna categorie. Se durante l'importazione il file non contiene una tabella o un numero, la finestra di dialogo lo segnala.

Se la prima colonna contiene solo anni come «2020»–«2026», sotto un'intestazione come «Anno» o un angolo vuoto, valgono anch'essi come categorie. `Ctrl+V` incolla a partire dalla cella scelta, come in un foglio di calcolo; **Prendi la tabella dagli appunti** sostituisce invece tutti i dati.

### Aspetto

| Campo | Effetto | Vale per |
|---|---|---|
| **Titolo:** | intestazione sopra il grafico; vuoto = senza titolo | tutti |
| **Legenda:** | **Nessuna**, **In alto**, **A destra** oppure **In basso** | tutti tranne l'avanzamento |
| **Mostra valori** | scrive il numero su ogni colonna, punto o spicchio | tutti tranne l'avanzamento |
| **Griglia** | linee di riferimento ai valori dell'asse, dietro colonne e linee | colonne, barre, linee, aree |
| **In pila** | serie una sopra l'altra invece che affiancate | colonne, barre, aree |
| **Smussato** | curve arrotondate invece di angoli | linee, aree |
| **Mostra punti** | punti in corrispondenza dei valori | linee |
| **Unità:** | simbolo dopo i numeri, ad esempio %, CHF, € o kg; vuoto = nessuno | tutti |
| **Decimali:** | **Automatico** oppure da 0 a 4 | tutti |
| **Angolo iniziale:** | dove inizia il primo spicchio (da 0 a 359 gradi) | torta, anello |
| **Dimensione del foro:** | dimensione del foro in percentuale | anello, avanzamento ad anello |
| **Massimo:** | il valore che corrisponde all'anello o alla barra pieni (100 = percentuale) | avanzamento |
| **Stile:** | **Anello** oppure **Barra** | avanzamento |
| **3D:** | attivare o disattivare la **Vista 3D**; **Profondità** in percentuale (50% = colonne profonde quanto larghe, torta e anello spessi un quarto del raggio) e **Inclinazione** in gradi (da 10 a 80: quanto ripidamente si guarda dall'alto) | tutti tranne l'avanzamento |
| **Forma del solido:** | **Parallelepipedo**, **Cilindro**, **Cono** oppure **Piramide**; in pila, coni e piramidi formano un unico solido per categoria con la punta alla somma | colonne, barre in 3D |
| **Estrazione:** | sposta le fette verso l'esterno di tanta percentuale del raggio, **Tutte le fette** o una sola (anche in 2D) | torta, anello |

### Colori e carattere

| Campo | Effetto |
|---|---|
| **Serie di colori:** | **Colori del marchio (CI «…»)** se è collegato un pacchetto CI, **Colori del documento**, **Predefinito**, **Toni del blu**, **Toni caldi**, **Toni del verde**, **Scala di grigi** oppure **Colori personalizzati**. La serie «Predefinito» è scelta in modo che i colori vicini restino distinguibili anche in caso di daltonismo. |
| **Per serie:** o **Per categoria:** | un pulsante colore per ogni serie, per torta e anello per ogni categoria; un colore proprio imposta la serie di colori su **Colori personalizzati** |
| **Testo:** | colore delle etichette |
| **Sfondo:** | attivare o disattivare **Area dietro il grafico** e sceglierne il colore |
| **Dimensione font:** | dimensione delle etichette in punti |
| **Angoli delle colonne:** | angoli arrotondati in mm (colonne, barre) |
| **Spessore della linea:** | spessore della linea in mm (linee, aree) |
