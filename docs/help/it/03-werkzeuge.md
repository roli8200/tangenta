# Strumenti

Questo capitolo descrive tutti gli strumenti della **Casella degli strumenti** sul bordo sinistro della finestra: che cosa fanno, come si usano con il mouse e con i tasti modificatori e quali impostazioni offre per essi la barra delle proprietà.

[Video: Nozioni di base di TANGENTA per principianti – tutti gli strumenti importanti in un corso](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## La casella degli strumenti

<!-- Immagine: casella degli strumenti con un menu a comparsa aperto -->

- Un pulsante con un piccolo triangolo è un **menu a comparsa**: fare clic sul triangolo o tenere premuto il pulsante del mouse per vedere gli altri strumenti del gruppo. Il pulsante mostra poi l'ultimo strumento scelto.
- La maggior parte degli strumenti ha una scorciatoia da tastiera (vedere la tabella). Altre scorciatoie si assegnano in **Strumenti > Opzioni …** tra i comandi del gruppo «Casella degli strumenti».
- Sull'area di disegno, `Space` alterna tra **Puntatore** e l'ultimo strumento di disegno usato (Rettangolo, Ellisse, Poligono, Stella, Stella complessa, Spirale, Carta millimetrata, Mano libera, Linea a 2 punti, Bézier, Supporto artistico).
- La **barra delle proprietà** in alto si adatta allo strumento attivo e alla selezione. La maggior parte delle impostazioni vale per i nuovi oggetti e, se qualcosa è selezionato, anche per la selezione.
- In fondo alla casella degli strumenti, il pulsante **Ricerca immagini** apre la ricerca di foto e icone gratuite (vedere [Ricerca immagini](10-bildersuche.md)). Non è uno strumento.

| Strumento | Tasto |
|---|---|
| Puntatore | `Space` (alterna) |
| Forma | `F10` |
| Gomma | `X` |
| Zoom / Panoramica | `Z` / `H` |
| Mano libera | `F5` |
| Supporto artistico | `I` |
| Disegno intelligente | `Shift+S` |
| Rettangolo / Ellisse | `F6` / `F7` |
| Poligono / Carta millimetrata / Spirale | `Y` / `D` / `A` |
| Testo | `F8` |
| Riempimento interattivo / Riempimento a maglia | `G` / `M` |

## Puntatore {#tool-pick}

Con lo strumento **Puntatore** si selezionano, spostano, ridimensionano, ruotano e inclinano gli oggetti.

- Un **clic** su un oggetto lo seleziona; `Shift`+clic lo aggiunge alla selezione o lo toglie da essa.
- `Ctrl`+clic seleziona un singolo oggetto all'interno di un gruppo senza separare il gruppo (non con l'assegnazione dei tasti «Standard Windows», dove `Ctrl` duplica durante il trascinamento).
- **Trascinare in un'area vuota** traccia un riquadro di selezione. Vengono selezionati solo gli oggetti che si trovano completamente all'interno del riquadro. Con `Shift` vengono aggiunti alla selezione esistente.
- **Trascinare un oggetto** sposta la selezione. Durante il trascinamento l'originale resta al suo posto e la nuova posizione appare come contorno blu.
- Le **maniglie d'angolo** ridimensionano in proporzione, le **maniglie laterali** solo in una direzione.
- Un **secondo clic** sulla selezione passa alla modalità di rotazione e inclinazione: le maniglie d'angolo ruotano attorno al centro di rotazione ⊙ (spostabile), le maniglie laterali inclinano.
- `Esc` annulla la selezione. Un doppio clic su un testo lo apre con lo strumento Testo.

| Tasto modificatore | Effetto |
|---|---|
| `Ctrl` durante lo spostamento | solo in orizzontale o in verticale |
| `Shift` durante il ridimensionamento | dal centro |
| `Ctrl` durante il ridimensionamento | a passi del 100 % (trascinato oltre il lato opposto: specchia) |
| `Ctrl` durante la rotazione | a passi di 15° |
| clic destro durante il trascinamento | l'originale resta, al rilascio viene creata una copia |
| `Space` durante il trascinamento | timbra subito una copia e continua il trascinamento |

Fare clic su un oggetto con il **pulsante destro del mouse** per aprire il menu contestuale. Se invece si trascina tenendo premuto il pulsante destro, al rilascio compare un menu: **Sposta qui**, **Copia qui**, **Copia riempimento qui**, **Copia contorno qui**, **Copia tutte le proprietà qui**, **SuperClip all'interno** oppure **Annulla**.

Senza selezione, la barra delle proprietà mostra la pagina (formato carta, orientamento, unità, distanza di spostamento e di duplicazione); con una selezione, mostra posizione, dimensioni, scala, angolo di rotazione, specchio e i campi del tipo di oggetto. Tutto il resto sulla selezione e la trasformazione si trova nel capitolo [Oggetti](04-objekte.md).

> **Suggerimento:** In **Strumenti > Opzioni …**, pagina **Area di lavoro > Casella degli strumenti > Strumento Puntatore**, si può cambiare il comportamento di `Ctrl` e `Shift`: «Classico» (`Ctrl` = vincolo, `Shift` = dal centro) oppure «Standard Windows» (`Ctrl` = duplica l'originale, `Shift` = vincolo, `Alt` = dal centro). Lì si trovano anche il cursore a croce e «Considera tutti gli oggetti come riempiti».

[Video: Lo strumento Puntatore – scalare, specchiare, ruotare, inclinare, duplicare](https://www.youtube.com/watch?v=NiArYGaMrtI)

## Forma e strumenti di modellatura {#tool-shape}

### Forma

Lo strumento **Forma** (`F10`) modifica i nodi di una curva. Selezionare una curva e passare a Forma, oppure fare clic direttamente su un oggetto con Forma.

<!-- Immagine: strumento Forma con nodi e punti di controllo -->

- Fare clic su un nodo e trascinarlo per spostarlo; `Shift` aggiunge alla selezione, un riquadro in un'area vuota seleziona più nodi. `Ctrl` vincola in orizzontale/verticale.
- I nodi selezionati mostrano i loro punti di controllo; trascinarli per modellare la curva.
- Trascinare un segmento lo piega; un segmento diritto diventa così una curva. Questo vale anche per il contorno di un'immagine: un doppio clic sul bordo aggiunge un nodo, trascinando il bordo si ritaglia l'immagine lungo un'onda o un arco.
- Un doppio clic sulla linea aggiunge un nodo, un doppio clic su un nodo lo elimina. `Del` elimina i nodi selezionati.
- Un clic destro su un nodo apre il menu dei nodi.
- **Modifica > Seleziona tutto > Nodi** (`Ctrl+Shift+Alt+A`) seleziona tutti i nodi della curva.

La barra delle proprietà mostra i comandi dei nodi: **Aggiungi nodo**, **Elimina nodo**, **Converti in linea**, **Converti in curva**, **Nodo cuspide**, **Nodo smussato**, **Nodo simmetrico**, **Chiudi/apri curva**, **Inverti direzione**, inoltre **Allunga e ridimensiona nodi**, **Ruota o inclina nodi**, **Specchia nodi orizzontalmente** e **Specchia nodi verticalmente**, nonché l'indicazione «… di … nodi selezionati».

Forma modifica direttamente le forme base, senza convertirle in curve:

- **Rettangolo:** trascinando un nodo d'angolo si arrotondano gli angoli (tutti, oppure solo uno se «Angoli uguali» è disattivato).
- **Ellisse:** trascinando il nodo verso l'interno si ottiene un settore, verso l'esterno un arco (`Ctrl`: passi di 15°).
- **Poligono e stella:** trascinando un nodo si spostano con esso tutti i nodi corrispondenti.

Per un'immagine, Forma modifica la cornice dell'immagine; in questo modo l'immagine viene ritagliata. I dettagli si trovano nel capitolo [Oggetti](04-objekte.md), sezione «Modificare i nodi con Forma».

[Video: Bordo ornamentale da un quadrato – ruotare i nodi con lo strumento Forma](https://www.youtube.com/watch?v=pE20JQipODE)

### Sbavatura, Vortice, Attrazione, Repulsione, Sfumino, Irruvidisci

Questi strumenti nel menu a comparsa di Forma deformano gli oggetti selezionati con una punta rotonda finché si trascina o si tiene premuto il pulsante del mouse. Senza selezione agiscono sull'oggetto sotto il mouse. Le forme base e il testo diventano così curve.

| Strumento | Effetto |
|---|---|
| Sbavatura | il contorno segue il movimento del mouse, sfumando dolcemente |
| Sfumino | come Sbavatura, ma con una punta dura: tira fuori delle sporgenze |
| Vortice | fa ruotare il contorno sotto la punta finché si tiene premuto il pulsante |
| Attrazione | attira il contorno verso il centro della punta |
| Repulsione | spinge il contorno lontano dal centro della punta |
| Irruvidisci | rende frastagliato il bordo sotto la punta |

Nella barra delle proprietà si impostano **Dimensione punta (raggio)** in mm e **Forza** in %. Ogni tratto è un passaggio di annullamento.

## Trasformazione libera {#tool-transform}

Anche **Trasformazione libera** si trova nel menu a comparsa di Forma. Selezionare prima gli oggetti. Un clic imposta il centro di rotazione, il trascinamento trasforma la selezione attorno a questo punto. La modalità si sceglie nella barra delle proprietà:

- **Rotazione libera**
- **Specchio libero** – rispetto alla retta passante per il centro di rotazione nella direzione di trascinamento
- **Scala libera**
- **Inclinazione libera**

## Ritaglia, Coltello, Gomma {#tool-crop}

### Ritaglia

1. Selezionare gli oggetti da ritagliare (senza selezione vale per tutto ciò che si trova sulla pagina).
2. Con **Ritaglia** trascinare un rettangolo. Spostarlo o modificarlo con le maniglie; l'area esterna viene scurita.
3. Fare doppio clic all'interno del rettangolo o premere `Enter`. Tutto ciò che si trova completamente all'esterno scompare.

`Esc` rimuove il rettangolo. La barra delle proprietà mostra la posizione e le dimensioni della cornice di ritaglio e il pulsante **Elimina cornice di ritaglio**.

### Coltello

**Coltello** divide gli oggetti lungo una linea: clic, clic taglia in linea retta, il trascinamento taglia a mano libera. Ogni oggetto attraversato dalla linea (con una selezione, solo quelli selezionati) si divide in due parti. In **Strumenti > Opzioni …**, pagina **Coltello**, si stabilisce con **Mantieni come un unico oggetto** se le parti restano un solo oggetto e se lo strumento deve eseguire **Chiudi automaticamente l'oggetto**.

### Gomma

**Gomma** (`X`) rimuove dagli oggetti selezionati tutto ciò che si trova sotto la punta lungo il percorso del mouse (senza selezione, da tutti gli oggetti toccati). Le aree restano un unico oggetto. Nella barra delle proprietà: **Spessore della gomma**, **Punta rotonda**, **Punta quadrata**. Le opzioni (pagina **Strumento Gomma**) offrono anche **Riduci automaticamente i nodi degli oggetti risultanti**.

### Elimina segmento virtuale

Un clic su un tratto di linea lo elimina fino alle intersezioni più vicine con altri oggetti o con sé stesso. Un riquadro trascinato elimina tutti i tratti che si trovano completamente al suo interno. Lo strumento agisce su linee e aree composte da nodi, non su gruppi, immagini o testo.

[Video: Logo a girandola da un cerchio e pillole – Elimina segmento virtuale e Riempimento intelligente](https://www.youtube.com/watch?v=EVehL4Kwtvc)

## Zoom e Panoramica {#tool-zoom}

- **Zoom** (`Z`): un clic ingrandisce, `Shift`+clic o un clic destro riduce, un rettangolo trascinato esegue lo zoom su quell'area.
- **Panoramica** (`H`): il trascinamento sposta la vista.

Indipendentemente dallo strumento, la rotellina del mouse esegue lo zoom e il pulsante centrale del mouse sposta la vista. In **Strumenti > Opzioni …**, pagina **Zoom/Panoramica**, si stabilisce se il pulsante destro del mouse riduce o mostra un menu contestuale (**Zoom avanti**, **Zoom indietro**, **Zoom sulla pagina**, **Zoom 100%**). Per maggiori informazioni sulla visualizzazione, vedere il capitolo [Interfaccia](02-oberflaeche.md).

## Disegnare curve {#tool-curve}

Il menu a comparsa con **Mano libera** contiene tutti gli strumenti per linee e curve. Le curve finite si modificano con [Forma](#tool-shape).

### Mano libera

**Mano libera** (`F5`):

- Clic, clic disegna una linea retta dal primo al secondo punto.
- Il trascinamento disegna una linea libera che segue il mouse.
- Un doppio clic alla fine di una linea inizia subito il segmento successivo.
- Un clic su un'estremità della curva selezionata la prolunga; se il prolungamento termina sull'altra estremità, la curva si chiude.
- `Ctrl` aggancia la direzione a passi di 15°, `Esc` annulla.

Smussatura e soglie si impostano in **Strumenti > Opzioni …**, pagina **Mano libera/Bézier**: **Smussatura a mano libera**, **Soglia angolo**, **Soglia linea retta**, **Unione automatica**.

[Video: Linee a mano libera morbide con una sola impostazione – Smussatura a mano libera](https://www.youtube.com/watch?v=Qrj84PMCOR0)

### Linea a 2 punti

Il trascinamento disegna un segmento di retta. `Ctrl` aggancia a passi di 15°. Come con Mano libera, un clic su un'estremità della curva selezionata la prolunga.

### LiveSketch {#tool-livesketch}

Disegnare come con una matita, in più tratti. Un tratto disegnato entro circa quattro secondi vicino all'ultima linea la migliora: ripassandola si ottiene la media tra il tratto vecchio e quello nuovo, proseguendo da un'estremità la si allunga. Dopo una pausa, o lontano dall'ultima linea, inizia una nuova curva. Ogni miglioramento è un passaggio di annullamento a sé.

### Bézier

**Bézier** posiziona i nodi uno alla volta:

- Un clic posiziona un nodo cuspide; il segmento che vi conduce è diritto.
- Clic e trascinamento posizionano un nodo simmetrico; il segmento diventa una curva.
- Un clic sul primo nodo chiude la curva.
- Doppio clic, `Enter` o il cambio di strumento completano la curva, `Esc` la scarta. `Space` completa la curva e passa al Puntatore.
- Se il primo clic parte da un'estremità della curva selezionata, la curva viene prolungata.

[Video: Creare un logo: goccia di loto con lo strumento Bézier e riempimenti sfumati](https://www.youtube.com/watch?v=WoF8l2iVe-w)

### Penna

**Penna** funziona come Bézier, ma durante il disegno mostra la linea che si sta creando, con il colore e lo spessore del contorno predefinito.

### Disegno intelligente

**Disegno intelligente** (`Shift+S`) riconosce le forme: disegnare liberamente. Dopo un breve ritardo, il tratto diventa una forma base riconosciuta (linea, rettangolo, ellisse, triangolo, quadrilatero) o una curva smussata. Finché il ritardo è in corso si può continuare a disegnare. Il ritardo si imposta in **Strumenti > Opzioni …**, pagina **Riconoscimento forme**.

### B-Spline

I clic posizionano i punti di controllo; la curva passa morbidamente accanto ad essi. Doppio clic o `Enter` completa, un clic sul primo punto chiude, `Esc` scarta.

[Video: Creare un volantino di viaggio – nastro da B-spline, Riempimento intelligente, foto in SuperClip](https://www.youtube.com/watch?v=76vrZ5WbWgU)

### Polilinea

I clic posizionano segmenti diritti, il trascinamento disegna liberamente nel mezzo. Doppio clic o `Enter` completa, un clic sul punto iniziale chiude, `Esc` scarta.

### Curva a 3 punti

1. Trascinare una linea dall'inizio alla fine della curva (`Ctrl`: passi di 15°).
2. Muovere il mouse per impostare la curvatura e fare clic.

## Supporto artistico {#tool-artistic}

**Supporto artistico** (`I`, nel menu a comparsa di Mano libera) disegna un tratto smussato con larghezza variabile. La curva resta modificabile con Forma e il tratto la segue. Le impostazioni valgono per i nuovi tratti e per i tratti di supporto artistico selezionati.

<!-- Immagine: barra delle proprietà di Supporto artistico con la scelta del pennello -->

Il tipo si sceglie nella barra delle proprietà:

| Tipo | Effetto |
|---|---|
| Predefinito | tratto con un profilo di larghezza; forma in **Forma del tratto** |
| Pennello | un motivo viene allungato lungo il tracciato (**Pennellata**, **Ripeti il motivo invece di allungarlo**) |
| Spruzzatore | gli oggetti vengono spruzzati lungo il tracciato (**Elenco spruzzi**, **Variazione dimensione**, **Spaziatura dei tocchi**, **Oggetti per tocco**, **Rotazione casuale (altrimenti lungo il tracciato)**, **Offset trasversale al tracciato**, **Ordine degli oggetti**) |
| Calligrafico | pennino fisso con **Angolo pennino** |
| Pressione | larghezza secondo la pressione della penna grafica; con il mouse si cambia la larghezza durante il disegno con i tasti freccia su/giù |

Tutti i tipi hanno **Smussatura a mano libera** e **Larghezza tratto** (per lo spruzzatore, **Dimensione oggetti**).

`Ctrl+K` (**Separa**) scompone un tratto di pennello o di spruzzo nelle parti colorate e nel tracciato.

### Finestra mobile Supporto artistico {#docker-artistic}

**Finestra > Finestre mobili > Supporto artistico** mostra la libreria dei tratti con le miniature.

| Elemento | Effetto |
|---|---|
| Scelta in alto | **Usati di recente**, **Predefiniti**, **Pennelli**, **Elenchi spruzzi** o **Tratti personalizzati** |
| Elenco | un clic applica il tratto agli oggetti selezionati; la barra di stato lo indica |
| **Applica** | come un clic sul tratto evidenziato |
| **Elimina** | elimina un tratto personalizzato dalla libreria |
| **Salva gli oggetti selezionati come:** | **Pennellata** (gli oggetti vengono allungati lungo il tracciato) o **Elenco spruzzi** (gli oggetti vengono spruzzati lungo il tracciato), con **Nome** e **Salva**; a questo scopo gli oggetti devono avere un riempimento o un contorno |

I tratti personalizzati compaiono poi sotto **Tratti personalizzati** e nella barra delle proprietà dello strumento.

## Rettangolo {#tool-rectangle}

- **Rettangolo** (`F6`): trascinare il rettangolo. `Ctrl` crea un quadrato, `Shift` disegna dal centro. Il punto iniziale e quello finale si agganciano. In seguito torna attivo lo strumento Puntatore e il nuovo rettangolo è selezionato.
- **Rettangolo a 3 punti**: trascinare prima un lato di base (`Ctrl`: passi di 15°), poi impostare l'altezza con il mouse e fare clic. In questo modo si creano anche rettangoli ruotati.

Per un rettangolo selezionato, la barra delle proprietà mostra **Tipo di angolo** (Angolo arrotondato, Angolo smerlato o Angolo smussato), i quattro raggi degli angoli e **Angoli uguali**. I valori predefiniti per i nuovi rettangoli si impostano in **Strumenti > Opzioni …**, pagina **Strumento Rettangolo** (tipo di angolo, angoli del rettangolo, ridimensiona gli angoli).

## Ellisse {#tool-ellipse}

- **Ellisse** (`F7`): trascinare come per il rettangolo; `Ctrl` crea un cerchio, `Shift` disegna dal centro.
- **Ellisse a 3 punti**: trascinare prima un asse passante per il centro, poi impostare metà dell'altro asse e fare clic.

Senza selezione, nella barra delle proprietà si imposta il tipo delle nuove ellissi: **Ellisse**, **Settore** o **Arco**, inoltre **Angolo iniziale**, **Angolo finale** e **Cambia direzione (senso orario)**. Gli stessi campi compaiono per un'ellisse selezionata.

## Poligono, Stella, Spirale, Carta millimetrata {#tool-polygon}

Tutti gli strumenti di questo menu a comparsa si trascinano come un rettangolo (`Ctrl` = larghezza e altezza uguali, `Shift` = dal centro). Come per Rettangolo ed Ellisse, in seguito torna attivo lo strumento Puntatore; `Space` riporta allo strumento di disegno. Senza selezione, le impostazioni nella barra delle proprietà valgono per i nuovi oggetti.

| Strumento | Che cosa si crea | Barra delle proprietà |
|---|---|---|
| Poligono (`Y`) | poligono regolare | Punte o lati del poligono |
| Stella | punte e rientranze alternate | Punte della stella, Nitidezza delle punte |
| Stella complessa | poligono stellato: ogni angolo è collegato a uno più distante | Punte della stella, Nitidezza delle punte |
| Carta millimetrata (`D`) | gruppo di celle (rettangoli) | Colonne, Righe |
| Spirale (`A`) | spirale che riempie il rettangolo trascinato | Giri della spirale, Spirale simmetrica, Spirale logaritmica, Espansione spirale (logaritmica) |

Poligoni e stelle restano poligoni anche dopo il ridimensionamento. Con [Forma](#tool-shape) si può ricavare da un poligono una stella o un poligono con lati curvi.

## Forme perfette {#tool-shapes}

Cinque strumenti creano forme pronte che si possono adattare in seguito:

| Strumento | Forme |
|---|---|
| Forme base | Parallelogramma, Trapezio, Triangolo, Triangolo rettangolo, Rombo, Esagono, Ottagono, Croce, Anello, Cilindro, Cubo, Cuore, Fulmine, Cornice |
| Forme freccia | frecce verso destra, sinistra, l'alto, il basso, frecce doppie, freccia quadrupla |
| Forme diagramma di flusso | Processo, Processo alternativo, Decisione, Dati, Processo predefinito, Documento, Terminatore, Preparazione, Input manuale, Connettore, Database, Connettore fuori pagina |
| Forme banner e stelle | Nastro, Nastro ondulato, stelle a 5 e 8 punte, Esplosione, Sigillo |
| Forme didascalia | Didascalia rettangolare, arrotondata e ovale, Nuvoletta di pensiero |

1. Scegliere lo strumento e la forma nella barra delle proprietà.
2. Trascinare la forma.
3. Trascinare la maniglia rossa per modificarla (rientro, spessore, punta della didascalia ecc.).

Se si sceglie un'altra forma dall'elenco mentre una forma è selezionata, la forma viene sostituita.

## Testo {#tool-text}

Lo strumento **Testo** (`F8`):

- Un **clic** inserisce testo artistico; la linea di base della prima riga si trova nel punto del clic.
- Il **trascinamento** disegna una cornice per il testo paragrafo.
- Un **clic in un testo esistente** lo modifica in quella posizione.

`Esc`, un clic all'esterno o il cambio di strumento terminano la modifica; solo allora viene creato un passaggio di annullamento. La barra delle proprietà mostra font, dimensione carattere, grassetto, corsivo, sottolineato e allineamento. Tutto il resto, compreso il collegamento delle cornici, si trova nel capitolo [Testo](06-text.md).

## Tabella {#tool-table}

- Con **Tabella** trascinare una tabella. Righe e colonne provengono da **Strumenti > Opzioni …**, pagina **Strumento Tabella**.
- Un clic in una cella avvia la modifica; digitare il testo. Con lo strumento Puntatore basta un doppio clic nella cella. Il cursore si trova alla fine del contenuto e il testo digitato si aggiunge.
- `Ctrl+A` seleziona l'intero contenuto della cella; il testo digitato dopo lo sostituisce, `Backspace` o `Del` svuota la cella, un tasto freccia annulla la selezione.
- A seconda dell'opzione, `Tab` passa alla cella successiva o inserisce un carattere di tabulazione; `Shift+Tab` torna indietro. I tasti freccia cambiano cella se la cella è vuota.
- `Shift`+clic o il trascinamento sulle celle seleziona un intervallo.
- Un colore della tavolozza (clic sinistro) colora lo sfondo della cella corrente.
- `Esc` o un clic all'esterno termina la modifica.
- **Stile tabella** nella barra delle proprietà configura l'intera tabella a partire da un colore d'accento: stile (Linee, Bande, Arrotondato, Cornice, Griglia, Solo linea d’intestazione, Semplice), riga del titolo, di intestazione e dei totali, prima colonna e **Colore d’accento …**. Le nuove righe assumono lo stile, i colori propri delle celle hanno la precedenza (vedere [Tabelle in «Semplice»](21-einfach.md#simple-elemente-tables)).

### Incollare da Excel o Calc {#table-paste}

Copiare celle in Excel o LibreOffice Calc e incollarle in TANGENTA con `Ctrl+V`:

- **Nessuna selezione:** TANGENTA riconosce le celle come tabella (non come immagine) e apre **Importa tabella**; lì si sceglie l'area visibile.
- **Una tabella selezionata:** vengono sostituiti solo i valori, a partire dalla prima cella. Font, colori, bordi e larghezze delle colonne restano; le righe o colonne mancanti vengono aggiunte nel formato dell'ultima. In questo modo si aggiorna con nuovi numeri una tabella ben impaginata.
- **Tabella in modifica:** i valori iniziano dalla cella corrente; al termine, l'intervallo incollato è selezionato.
- Una singola cella senza una tabella selezionata diventa testo. **Modifica > Incolla speciale …** offre inoltre la scelta tra **Tabella (Excel, Calc)** e **Immagine**.

### Crea nuova tabella {#dlg-new-table}

**Tabella > Crea nuova tabella …** crea una tabella al centro della pagina corrente, senza doverla trascinare.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Righe:** | numero di righe (da 1 a 200) | come in **Strumenti > Opzioni … > Area di lavoro > Casella degli strumenti > Strumento Tabella** |
| **Colonne:** | numero di colonne (da 1 a 200) | idem |
| **Altezza:** | altezza dell'intera tabella in mm; le righe la suddividono in parti uguali | 60 mm |
| **Larghezza:** | larghezza dell'intera tabella in mm; le colonne la suddividono in parti uguali | 120 mm |

I campi accettano calcoli (`297/2`). **OK** crea la tabella, con un solo passaggio di annullamento.

### Importa tabella {#dlg-table-import}

La finestra di dialogo **Importa tabella** compare quando si incollano celle da Excel o Calc (`Ctrl+V`, nulla selezionato), quando si sceglie un file di tabella con **Tabella > Importa tabella (CSV, Excel, Calc) …** o quando lo si apre con **File > Importa …**. In alto è indicato che cosa viene inserito («Inserisci … come tabella.»).

| Campo | Effetto |
|---|---|
| **Foglio:** | solo per file con più fogli: quale foglio |
| **Importa: una copia dei dati, indipendente dal file** | (predefinito) i valori entrano una sola volta nel documento |
| **Collega: se il file cambia, TANGENTA applica le modifiche automaticamente** | la tabella resta collegata al file. Questa scelta esiste solo per l'importazione di un file, non dagli Appunti |
| **Area visibile** | quale parte della tabella è visibile sulla pagina, vedere [Impostare la sezione visibile](#dlg-table-window) |

**Inserisci** crea la tabella.

### Impostare la sezione visibile {#dlg-table-window}

Una tabella grande non deve stare tutta sulla pagina: la sezione determina quali righe e colonne sono visibili. La si imposta durante l'importazione (area **Area visibile**) oppure in seguito, per una tabella selezionata, con **Tabella > Sezione > Imposta la sezione visibile …** (anche nel menu contestuale della tabella). Entrambe mostrano la stessa cosa:

- **Anteprima** come in un foglio di calcolo, con le lettere delle colonne e i numeri delle righe. Selezionare con il mouse l'area che deve essere visibile. L'area è una cornice con maniglie: trascinando gli angoli e i bordi la si modifica, trascinando all'interno la si sposta, trascinando all'esterno si seleziona di nuovo. Un clic sulle lettere delle colonne o sui numeri delle righe seleziona colonne o righe intere.
- **Visibile da** … **a** …: la stessa area come indirizzi di cella, ad esempio `A1` a `P34`.
- **Mostra tutto**: l'intera tabella.
- **Righe di intestazione fisse:** e **Colonne fisse a sinistra:** restano ferme durante lo scorrimento (nell'anteprima con sfondo blu), ad esempio la riga dei titoli.
- Sotto, un riepilogo, ad esempio «Visibile: Righe 1–20 di 300, più la riga di intestazione 1; tutte le 6 colonne.» Se non è visibile tutto, scorrere sulla pagina con la rotellina del mouse, `Shift`+rotellina o le barre di scorrimento della tabella.

**Applica** (o **Inserisci** durante l'importazione) imposta la sezione.

Nel menu **Tabella** si trovano **Crea nuova tabella …**, **Converti testo in tabella …**, l'inserimento, la selezione e l'eliminazione di righe e colonne, **Distribuisci righe uniformemente**, **Distribuisci colonne uniformemente** e **Unisci celle** (`Ctrl+M`).

## Quota {#tool-dimension}

Tre strumenti nel menu a comparsa: **Quota parallela**, **Quota orizzontale o verticale** e **Quota angolare**.

1. Fare clic sul primo e sul secondo punto (per la quota angolare, sul vertice e sui due lati). I punti si agganciano.
2. Impostare la posizione della linea di quota con il mouse e fare clic. Per la quota orizzontale o verticale, la direzione del trascinamento determina se è orizzontale o verticale.

`Esc` annulla. Stile, precisione, unità, prefisso e suffisso del testo di quota si impostano in **Strumenti > Opzioni …**, pagine **Quota** e **Quota angolare**. Il font corrisponde a quello predefinito per il testo artistico.

## Connettore {#tool-connector}

**Connettore diritto**, **Connettore ad angolo retto** e **Connettore ad angolo retto arrotondato** collegano due oggetti, ad esempio nei diagrammi di flusso.

- Trascinare dal primo al secondo oggetto. Le estremità si agganciano agli angoli, ai punti medi dei lati e al centro. Al di fuori degli oggetti, un'estremità resta libera.
- Se in seguito si spostano gli oggetti, il connettore li segue.
- **Disponi > Scollega connettore** (anche nel menu contestuale) stacca il connettore dagli oggetti.

In **Strumenti > Opzioni …**, pagina **Strumento Connettore**, attivare **Usa i punti di ancoraggio geometrici come punti di aggancio** (allora le estremità si agganciano anche ai nodi) e impostare la **Distanza delle linee dagli oggetti**.

## Contagocce {#tool-eyedropper}

### Contagocce colore

1. Fare clic su un punto del disegno. Il colore viene prelevato così come è disegnato (inclusi sfondo e trasparenza).
2. Fare poi clic all'interno di un oggetto per impostarne il riempimento, oppure sul suo bordo (o con `Shift`) per impostare il colore del contorno.
3. `Ctrl`+clic o `Esc` preleva un nuovo colore.

Nella barra delle proprietà: **Selezione dal desktop** (preleva un colore in qualsiasi punto dello schermo) e **Aggiungi alla tavolozza**.

### Contagocce attributi

Un clic su un oggetto ne preleva gli attributi; in seguito ogni clic li applica all'oggetto cliccato (`Ctrl` = preleva di nuovo, `Esc`). Nella barra delle proprietà si sceglie che cosa viene applicato: **Proprietà (riempimento, contorno, testo)**, **Trasformazioni (dimensioni, rotazione)**, **Effetti (trasparenza, sfocatura)**.

## Contorno e Riempimento {#tool-outline}

I due pulsanti **Contorno** e **Riempimento** non sono strumenti, ma menu a comparsa con comandi per la selezione. Gli stessi comandi si trovano in **Disponi > Contorno** e **Disponi > Riempimento**.

| Contorno | Riempimento |
|---|---|
| Penna contorno … (`F12`) | Riempimento uniforme … (`Shift+F11`) |
| Colore contorno … (`Shift+F12`) | Riempimento sfumato … (`F11`) |
| Nessun contorno | Riempimento a motivo … |
| Linea sottile, 0,25 mm, 0,5 mm, 1 mm, 2 mm | Riempimento texture … |
| | Nessun riempimento |

Spesso è più semplice usare la tavolozza colori: il clic sinistro imposta il riempimento, il clic destro il contorno. Maggiori informazioni nel capitolo [Riempimento e contorno](05-fuellung-kontur.md).

## Riempimento interattivo {#tool-fill}

**Riempimento interattivo** (`G`) si trova nell'ultimo menu a comparsa della casella degli strumenti e crea riempimenti sfumati direttamente sull'oggetto.

<!-- Immagine: Riempimento interattivo con linea della sfumatura e finestra del nodo -->

- Trascinare su un oggetto: viene creato un riempimento sfumato dal punto iniziale al punto finale. I punti finali si possono spostare in seguito. `Ctrl` aggancia l'angolo a passi di 15°.
- Fare clic su un nodo: accanto al nodo compare una piccola finestra con colore, contagocce, trasparenza e posizione. Un clic su un colore della tavolozza colora il nodo selezionato.
- Un doppio clic sulla linea della sfumatura aggiunge un nodo, un clic destro su un nodo intermedio lo rimuove.
- Trascinare un colore della tavolozza su un nodo o sulla linea per colorarlo o per aggiungere un nodo.

Nella barra delle proprietà: **Tipo di riempimento** (Nessun riempimento, Uniforme, Lineare, Radiale, Conico), **Colore iniziale**, **Colore finale**, **Angolo sfumatura**, **Riempimento bordi** e **Modifica riempimento sfumato … (F11)**.

## Riempimento a maglia {#tool-mesh}

**Riempimento a maglia** (`M`) colora un oggetto mediante una griglia di nodi.

1. Selezionare un oggetto e fare clic al suo interno con lo strumento. Viene creata una maglia con le colonne e le righe indicate nelle opzioni (pagina **Riempimento a maglia**).
2. Fare clic sui nodi (`Shift` aggiunge, un riquadro ne seleziona più d'uno) e trascinarli.
3. Fare clic su un colore della tavolozza: colora i nodi selezionati (senza selezione, tutti).

`Ctrl+A` seleziona tutti i nodi, `Del` elimina la maglia, `Esc` annulla la selezione dei nodi. Nella barra delle proprietà: **Numero di colonne della maglia**, **Numero di righe della maglia** (i colori vengono mantenuti) e **Elimina riempimento a maglia**.

## Riempimento intelligente {#tool-smartfill}

**Riempimento intelligente** trasforma un'area racchiusa in un oggetto separato. Fare clic all'interno di un'area racchiusa da linee qualsiasi: forme chiuse, linee e curve aperte, anche in gruppi. TANGENTA crea un nuovo oggetto curva chiuso esattamente con questa forma, in primo piano. Gli originali restano.

Nella barra delle proprietà:

- **Riempimento:** Predefinito, Specifica (con colore di riempimento) o Nessuno.
- **Contorno:** Predefinito, Specifica (con larghezza e colore del contorno) o Nessuno.
- **Spazio:** gli spazi fino a questa larghezza vengono considerati chiusi.
- **All'interno dei contorni** (pulsante): la nuova area termina sul bordo interno visibile delle linee spesse invece che sulla loro linea centrale – utile per loghi composti da tratti marcati.

[Video: Lettera T come nastro piegato – Riempimento intelligente e riempimento sfumato](https://www.youtube.com/watch?v=kMmbYMK-XjA)
[Video: Monogramma ad anello in quattro colori: Riempimento intelligente con linee guida aperte](https://www.youtube.com/watch?v=jchlvRJj8hI)

## Strumenti per effetti interattivi {#tool-effects}

Gli strumenti per effetti si trovano nello stesso menu a comparsa di Riempimento interattivo. Agiscono sull'oggetto da cui si inizia il trascinamento. Il capitolo [Effetti](07-effekte.md) descrive gli effetti stessi.

### Fusione

Trascinare da un oggetto a un altro. Nel mezzo vengono creati passaggi intermedi che fondono uniformemente forma, riempimento e contorno. Se si modifica l'inizio o la fine, i passaggi si adeguano. Nella barra delle proprietà: **Passaggi fusione**, **Direzione fusione (rotazione)**, **Nuovo tracciato: collega la fusione a un tracciato**, **Inverti l’ordine (fine sotto)**; per una fusione lungo un tracciato anche **Stacca dal tracciato**, **Fusione lungo tutto il tracciato** e **Ruota tutti gli oggetti (secondo il tracciato)**.

[Video: Molla a spirale da due cerchi: fusione lungo un tracciato](https://www.youtube.com/watch?v=AO6bjf3GnCc)

### Contorno

Trascinare dal bordo dell'oggetto verso l'esterno o verso l'interno. Nella barra delle proprietà: **Verso il centro**, **Contorno interno**, **Contorno esterno**, **Passaggi contorno**, **Offset contorno**, **Colore riempimento contorno**, **Colore contorno dell'effetto Contorno** e **Elimina contorno**.

### Distorsione

Trascinare allontanandosi dall'oggetto; la lunghezza del trascinamento determina l'intensità. Il tipo si sceglie nella barra delle proprietà:

- **Spingi e tira** – trascinato verso l'esterno, il contorno si gonfia verso l'esterno; trascinato verso l'interno, si incurva verso l'interno.
- **Zigzag** – con **Frequenza zigzag** e le opzioni **Casuale**, **Smussato** (onde invece di zigzag) e **Locale** (l'ampiezza diminuisce dal centro verso l'esterno).
- **Vortice**

[Video: Scritta 3D scanalata da linee – Prospettiva, Distorsione, Fusione](https://www.youtube.com/watch?v=pBJzuD48PWU)

### Ombra esterna

Trascinare allontanandosi dall'oggetto: viene creata un'ombra piatta con questo offset. Se si parte dal bordo inferiore o superiore, viene creata un'ombra prospettica. Le ombre esistenti mostrano una maniglia iniziale e una finale; la maniglia finale si può spostare. Nella barra delle proprietà: **Predefiniti** (ad esempio Piatta in basso a destra, Bagliore (centro), Prospettiva in alto, Bordo interno, Bagliore interno), **Tipo di ombra** (Ombra esterna o Ombra interna), angolo, allungamento, dissolvenza, offset, **Opacità ombra**, **Sfumatura bordi ombra**, **Colore ombra**, **Modalità di fusione dell'ombra** e **Elimina ombra**.

### Ombra a blocchi

Trascinare dall'oggetto in una direzione: viene creata un'ombra piena e piatta. La maniglia finale si può spostare per cambiare direzione e profondità. Nella barra delle proprietà: **Profondità dell'ombra a blocchi**, **Direzione dell'ombra a blocchi**, **Colore dell'ombra a blocchi**, **Espandi ombra a blocchi**, **Semplifica: ometti la parte sotto l'oggetto**, **Rimuovi fori**, **Includi il contorno dell'oggetto**, **Separa ombra a blocchi (Ctrl+K)** e **Elimina ombra a blocchi**.

### Inviluppo

Otto maniglie (angoli e punti medi dei lati) deformano l'inviluppo dell'oggetto. L'oggetto stesso viene conservato; il testo resta testo. Nella barra delle proprietà: **Modelli** (Arco verso l'alto, Rigonfiamento, Bandiera, Prospettiva, Cerchio, Cuore, Onda …), le modalità **Modalità linea retta**, **Modalità arco singolo**, **Modalità arco doppio**, **Modalità senza vincoli**, la **Modalità di mappatura** (Libera, Orizzontale, Originale, Mastice, Verticale), nonché **Aggiungi nuovo inviluppo**, **Crea inviluppo da oggetto** e **Elimina inviluppo**.

[Video: Piegare il testo in una forma: inviluppo da oggetto, sfumatura oro e doppio contorno](https://www.youtube.com/watch?v=mULVFW4GiXg)

### Estrusione

Trascinare dall'oggetto verso il punto di fuga. Per un'estrusione esistente, spostare il punto di fuga (croce). Nella barra delle proprietà: **Tipo di estrusione** (Retro piccolo (punto di fuga) o Retro parallelo), **Profondità estrusione**, **Colore estrusione**, **Illuminazione (ombreggiatura dei lati)**, **Ruota estrusione** (trascinare la sfera, con `Shift` attorno all'asse visivo, oppure inserire gli angoli X, Y, Z), **Reimposta rotazione** e **Elimina estrusione**.

### Trasparenza e Sfocatura

**Trasparenza** e **Sfocatura** funzionano allo stesso modo: trascinando su un oggetto si crea una sfumatura lineare (da opaco a trasparente o da nitido a sfocato). I punti finali si possono spostare in seguito; `Ctrl` aggancia l'angolo a passi di 15°. Un clic su un punto finale della trasparenza mostra una finestra con il suo valore.

Nella barra delle proprietà si sceglie il tipo (Nessuno, Uniforme, Lineare, Radiale, Conico e, per la trasparenza, anche Motivo), i valori **Inizio** e **Fine** e, per la trasparenza, la **Modalità di fusione**.

> **Suggerimento:** **Effetti > Aggiungi prospettiva** avvia un altro strumento interattivo: quattro maniglie d'angolo distorcono l'oggetto in prospettiva. A questo scopo l'oggetto viene convertito in curve; `Esc` termina.
