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
