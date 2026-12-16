# Riempimento e contorno

Ogni oggetto ha un riempimento (l'area) e un contorno (la linea di bordo). Questo capitolo mostra come scegliere i colori, creare riempimenti sfumati, motivi e riempimenti a maglia e impostare i contorni con larghezza, stile linea, angoli e punte di freccia.

## Panoramica

Al riempimento e al contorno si accede in diversi modi:

- **Tavolozza colori** sul bordo destro della finestra: il clic sinistro riempie, il clic destro colora il contorno.
- **Disponi > Riempimento** e **Disponi > Contorno** con tutti i tipi di riempimento e i comandi del contorno. Gli stessi comandi si trovano nei menu a comparsa **Riempimento** e **Contorno** della casella degli strumenti.
- **Barra delle proprietà**: larghezza del contorno, stile linea e punte di freccia dell'oggetto selezionato.
- **Finestra mobile Proprietà oggetto** (`Alt+Enter`): riempimento, contorno, trasparenza e modalità di fusione a colpo d'occhio.

| Comando | Scorciatoia |
|---|---|
| Riempimento uniforme … | `Shift+F11` |
| Riempimento sfumato … | `F11` |
| Penna contorno … | `F12` |
| Colore contorno … | `Shift+F12` |
| Riempimento interattivo (strumento) | `G` |
| Riempimento a maglia (strumento) | `M` |
| Proprietà oggetto | `Alt+Enter` |

> **Suggerimento:** Se al momento della scelta di un colore nulla è selezionato, il colore diventa il predefinito per gli oggetti disegnati in seguito.

## Tavolozza colori

La tavolozza colori mostra i colori standard come campioni di colore. Il campione **Nessuno** (barrato) rimuove il riempimento o il contorno.

- **Clic sinistro** su un campione di colore: riempimento degli oggetti selezionati.
- **Clic destro** su un campione di colore: colore del contorno degli oggetti selezionati.
- **Trascinare un colore**: se si trascina un campione di colore con il pulsante sinistro del mouse su un oggetto, quell'oggetto riceve il colore come riempimento, anche se non è selezionato. Con lo strumento **Riempimento interattivo**, un colore trascinato colora un nodo del riempimento sfumato o aggiunge un nuovo nodo sulla linea della sfumatura.
- Il pulsante in cima alla tavolozza (**Espandi tavolozza colori**) mostra tutti i colori in colonne affiancate.
- Se non tutti i colori trovano posto nella barra, scorrere con le frecce o con la rotellina del mouse.
- Quando si sposta il mouse su un campione di colore, il suggerimento mostra il nome, i valori RGB e il valore esadecimale del colore.

I colori propri si aggiungono con il **Contagocce colore** (vedere «Prelevare i colori con il contagocce» più avanti).

<!-- Immagine: tavolozza colori, espansa a destra, con un suggerimento su un campione di colore -->

## Tavolozza del documento

La **tavolozza del documento** è la barra dei colori in basso, sopra la barra di stato (**Finestra > Tavolozza del documento**). Appartiene al documento e viene salvata con esso.

- All'inizio si trovano **+** (nuovo colore) e il campo **nessuno**, seguiti dai **colori propri**. Dopo una sottile linea compaiono automaticamente tutti gli altri colori usati nel documento (riempimenti, colori delle sfumature, contorni, colori del testo).
- Il **clic sinistro** colora il riempimento della selezione, il **clic destro** il contorno. Un campione si può trascinare sull'area di disegno proprio come nella tavolozza colori.
- **Nuovo colore**: fare clic su **+** per aprire la finestra di dialogo del colore.
- **Prendere colori dalla tavolozza colori**: trascinare un campione dalla tavolozza colori a destra (o dalla finestra di dialogo del colore) nella tavolozza del documento.
- **Menu**: fare clic con il pulsante destro su un punto vuoto, oppure tenere premuto il pulsante destro su un campione. Offre **Nuovo colore …**, **Aggiungi i colori della selezione**, per i colori propri **Modifica colore …** e **Rimuovi dalla tavolozza** e per i colori usati **Mantieni il colore nella tavolozza**.

Le modifiche alla tavolozza del documento si possono annullare.

## Scegliere un colore {#dlg-color}

La finestra di dialogo del colore compare ovunque si imposti un singolo colore: con **Disponi > Riempimento > Riempimento uniforme …** (`Shift+F11`), **Disponi > Contorno > Colore contorno …** (`Shift+F12`) e con ogni campo colore in altre finestre di dialogo.

La finestra di dialogo ha due schede:

- **Modelli**: in **Modello:** si sceglie tra RGB e HSB. Nel campo grande si impostano saturazione e luminosità; nella striscia verticale accanto, la tonalità.
- **Tavolozze**: la **Tavolozza RGB predefinita** come griglia. Con il cursore **Tinta:** si schiarisce il colore scelto (100 = colore pieno).

Sul lato destro della finestra di dialogo:

- **Contagocce** (icona in alto a sinistra): fare clic su di essa e poi in un punto qualsiasi dello schermo per prelevare un colore, anche al di fuori di TANGENTA.
- **Anteprima**: in alto il colore precedente, in basso il nuovo colore.
- **Hex**: il valore del colore come numero esadecimale, ad esempio `1F5FAE`. Lo si può digitare direttamente.
- Tre campi numerici con i valori del modello scelto (R, G, B oppure H, S, B).
- **Nome:** scegliere un colore con nome dalla tavolozza standard.

Confermare con **OK**.

## Riempimento uniforme

Un riempimento uniforme è un unico colore.

1. Selezionare l'oggetto.
2. Fare clic su un colore nella tavolozza, oppure scegliere **Disponi > Riempimento > Riempimento uniforme …** (`Shift+F11`) e impostare il colore nella [finestra di dialogo del colore](#dlg-color).

**Disponi > Riempimento > Nessun riempimento** rende trasparente l'interno dell'oggetto; resta visibile solo il contorno.

## Riempimento sfumato {#dlg-gradient}

Un riempimento sfumato passa da un colore a un altro, attraverso un numero qualsiasi di colori intermedi. La finestra di dialogo si apre con **Disponi > Riempimento > Riempimento sfumato …** (`F11`). Se l'oggetto non ha ancora un riempimento sfumato, la finestra di dialogo parte con un riempimento lineare dal colore di riempimento precedente al bianco.

Impostazioni nella finestra di dialogo **Riempimento sfumato**:

| Campo | Effetto |
|---|---|
| **Tipo:** | **Lineare** (diritto), **Radiale** (circolare dal centro) o **Conico** (attorno al punto centrale) |
| **Spostamento del centro** – **Orizzontale:** / **Verticale:** | sposta il centro dei riempimenti radiali e conici, in percentuale delle dimensioni dell'oggetto |
| **Angolo:** | direzione del riempimento in gradi |
| **Riempimento bordo:** | porzione all'inizio e alla fine che mostra il colore finale invariato (da 0 a 49 %) |

In **Fusione colori** si sceglie:

- **Due colori**: **Da:** e **A:** impostano il colore iniziale e quello finale; il cursore **Punto medio:** sposta il punto in cui i due colori sono mescolati in parti uguali.
- **Personalizzato**: sulla barra dei colori si aggiungono quanti punti di colore si desidera. Un clic seleziona un punto di colore, il trascinamento lo sposta, un doppio clic ne aggiunge uno nuovo, `Del` elimina quello selezionato. Per il punto selezionato si impostano **Posizione:** (in %) e **Colore:**.

L'anteprima mostra il riempimento nelle proporzioni dell'oggetto.

![Finestra di dialogo Riempimento sfumato con un riempimento personalizzato composto da tre punti di colore](img/dlg-gradient.png)

### Modificare il riempimento direttamente nell'oggetto

Con lo strumento **Riempimento interattivo** (`G`) si creano riempimenti sfumati direttamente sull'area di disegno; vedere anche [Strumenti](03-werkzeuge.md#tool-fill).

1. Selezionare l'oggetto e premere `G`.
2. Trascinare sull'oggetto: lungo la linea trascinata viene creato un riempimento lineare dal colore di riempimento precedente al bianco.
3. Trascinare i punti finali per cambiare direzione e lunghezza.

Altre azioni:

- **Fare clic su un nodo**: accanto al nodo compare una piccola finestra con il colore, il contagocce, la trasparenza del nodo e, per i nodi intermedi, la sua posizione.
- **Doppio clic sulla linea della sfumatura**: aggiunge lì un nodo con il colore in quel punto.
- **Clic destro su un nodo intermedio** o `Del`: lo rimuove.
- **Fare clic su un colore della tavolozza** mentre un nodo è selezionato: colora il nodo.
- **Trascinare un colore della tavolozza su un nodo o sulla linea**: colora il nodo o aggiunge un nuovo nodo in questo colore.
- Con due colori, spostare il punto medio con il cursore al centro della linea.

Nella barra delle proprietà si impostano **Tipo di riempimento** (Nessun riempimento, Uniforme, Lineare, Radiale, Conico), **Colore iniziale**, **Colore finale**, **Angolo sfumatura** e **Riempimento bordi**. **Riempimento sfumato …** apre la finestra di dialogo.

[Video: Lettera T come nastro piegato – Riempimento intelligente e riempimento sfumato](https://www.youtube.com/watch?v=kMmbYMK-XjA)
[Video: Infografica con nastri di carta piegati – riempimenti sfumati, riflessi e tonalità](https://www.youtube.com/watch?v=WIikt-8EeLI)
[Video: Creare un logo: goccia di loto con lo strumento Bézier e riempimenti sfumati](https://www.youtube.com/watch?v=WoF8l2iVe-w)

## Riempimento a motivo e texture {#dlg-pattern}

**Disponi > Riempimento > Riempimento a motivo …** e **Disponi > Riempimento > Riempimento texture …** aprono la finestra di dialogo **Riempimento a motivo e texture**. In alto si sceglie il tipo:

- **Bicolore**: un motivo dall'elenco in due colori. **Primo piano:** e **Sfondo:** impostano i colori.
- **Bitmap**: un'immagine viene affiancata a mosaico. Con **Carica immagine …** si sceglie un proprio file immagine (PNG, JPEG, BMP, GIF, TIFF).
- **Texture**: una struttura generata dall'elenco in due colori (**Colore 1:**, **Colore 2:**). **Casuale** crea una nuova variante della stessa texture.

**Tessera:** imposta le dimensioni di una tessera del motivo in millimetri. L'anteprima a destra mostra il risultato.

<!-- Immagine: finestra di dialogo Riempimento a motivo e texture con una texture selezionata -->

## Riempimento a maglia

Un riempimento a maglia pone sull'oggetto una griglia di nodi; ogni nodo ha un proprio colore e i colori si fondono morbidamente tra loro. In questo modo si creano passaggi di colore in più direzioni, ad esempio per riflessi o tessuti.

1. Scegliere lo strumento **Riempimento a maglia** (`M`); vedere anche [Strumenti](03-werkzeuge.md#tool-mesh).
2. Fare clic all'interno dell'oggetto. La maglia viene creata con il colore di riempimento precedente.
3. Fare clic su un nodo e poi su un colore nella tavolozza.

Altre azioni:

- **Trascinare i nodi**: sposta i nodi selezionati.
- `Shift`+clic: aggiunge nodi alla selezione o li toglie da essa.
- Trascinare all'interno dell'oggetto accanto ai nodi: riquadro di selezione su più nodi.
- Nella barra delle proprietà si impostano il **Numero di colonne della maglia** e il **Numero di righe della maglia**. **Elimina maglia** lo trasforma di nuovo in un riempimento uniforme.

Il valore predefinito per le nuove maglie si trova in **Strumenti > Opzioni … > Area di lavoro > Casella degli strumenti > Riempimento a maglia**.

<!-- Immagine: ellisse con riempimento a maglia, maglia con nodi selezionati -->

## Contorno

Il contorno è la linea che delimita un oggetto o che forma una linea aperta.

Il modo rapido:

- **Clic destro** su un colore della tavolozza: colore del contorno.
- **Disponi > Contorno**: **Linea sottile**, **0,25 mm**, **0,5 mm**, **1 mm**, **2 mm** impostano direttamente la larghezza; **Nessun contorno** lo rimuove.
- **Barra delle proprietà**: il campo **Larghezza contorno** e l'elenco **Stile linea**. Per le linee con estremità aperte si aggiungono **Punta di freccia all'inizio** e **Punta di freccia alla fine**.

Per continuare a modificare il contorno come oggetto separato e riempibile, scegliere **Disponi > Converti contorno in oggetto** (`Ctrl+Shift+Q`).

### Penna contorno {#dlg-outline-pen}

Tutte le impostazioni del contorno si trovano nella finestra di dialogo **Penna contorno**: **Disponi > Contorno > Penna contorno …** (`F12`).

| Impostazione | Effetto |
|---|---|
| **Colore:** | colore del contorno; **Nessun contorno** rimuove il contorno |
| **Spessore:** | larghezza della linea in mm |
| **Stile:** | continuo o tratteggiato/punteggiato |
| **Angoli** | **Vivo**, **Arrotondato** o **Smussato** |
| **Terminali linea** | **Piatto**, **Arrotondato** o **Quadrato** |
| **Posizione contorno** | **Centrato** sul tracciato, completamente **Interno** o completamente **Esterno** |
| **Punte di freccia** – **Inizio:** / **Fine:** | punta di freccia alle estremità della linea, ad esempio Freccia aperta, Triangolo, Uncino, Cerchio, Quadrato, Rombo, Barra, Doppia freccia, Punto |
| **Dietro il riempimento** | il contorno si trova dietro il riempimento; dei contorni larghi resta visibile solo la metà esterna |
| **Scala con l'oggetto** | la larghezza del contorno aumenta e diminuisce quando si ridimensiona l'oggetto |
| **Calligrafia** – **Allungamento:** / **Angolo:** | dà al pennino la forma di un'ellisse: sotto il 100 % il pennino diventa più piatto e l'angolo lo ruota. In questo modo la linea diventa più spessa o più sottile a seconda della sua direzione. **Predefinito** ripristina 100 % e 0° |
| **Larghezza variabile** | la larghezza cambia lungo la linea: predefiniti come **Affusolato alle due estremità**, **Affusolato alla fine**, **Panciuto**, **Strozzato** o **Pennellata**. Nel profilo sottostante, trascinare i punti (larghezza come multiplo della larghezza del contorno); un doppio clic aggiunge un punto, un clic destro lo rimuove |

L'**Anteprima:** a destra mostra un'area e una linea aperta con le impostazioni correnti.

![Finestra di dialogo Penna contorno con punte di freccia e pennino calligrafico](img/dlg-outline-pen.png)

[Video: Piegare il testo in una forma: inviluppo da oggetto, sfumatura oro e doppio contorno](https://www.youtube.com/watch?v=mULVFW4GiXg)

## Proprietà oggetto {#docker-properties}

La finestra mobile **Proprietà oggetto** mostra le proprietà più importanti della selezione e permette di modificarle direttamente. Si apre con **Modifica > Proprietà oggetto** (`Alt+Enter`) o **Finestra > Finestre mobili > Proprietà oggetto**.

In alto è indicato che cosa è selezionato (un oggetto con il suo tipo, oppure il numero di oggetti). Sotto:

| Campo | Effetto |
|---|---|
| **Nome:** | nome personalizzato dell'oggetto; compare in Gestione oggetti e nella barra di stato (solo per un singolo oggetto) |
| **Riempimento:** | mostra il tipo o il colore di riempimento; un clic apre la finestra di dialogo del colore per un riempimento uniforme |
| **Contorno:** | mostra il colore del contorno; un clic apre la finestra di dialogo del colore |
| **Spessore contorno:** | larghezza in mm |
| **Stile linea:** | **Continua** o uno degli stili tratteggiati |
| **Trasparenza:** | trasparenza uniforme in percentuale |
| **Modalità di fusione:** | come l'oggetto viene combinato con ciò che si trova sotto di esso; vedere [Effetti](07-effekte.md) |
| **Sfocatura:** | sfocatura gaussiana in mm |
| **Bloccato** | blocca l'oggetto contro la selezione e le modifiche |
| **Link:** | indirizzo web, indirizzo e-mail, numero di telefono o `#seite-N`; gli indirizzi non validi restano bordati di rosso e non modificano nulla. **…** apre la finestra di dialogo [Inserisci link](04-objekte.md#dlg-link) |
| **Testo alternativo:** | breve descrizione per i lettori di schermo; **…** apre la finestra di dialogo [Testo alternativo](04-objekte.md#dlg-alt-text) |

## Prelevare i colori con il contagocce

I contagocce condividono un menu a comparsa nella casella degli strumenti; vedere anche [Strumenti](03-werkzeuge.md#tool-eyedropper).

### Contagocce colore

1. Scegliere il **Contagocce colore**.
2. Fare clic su un punto del disegno. Il colore viene prelevato e mostrato come campione accanto al puntatore del mouse; il puntatore diventa un secchiello.
3. Fare clic all'interno di un oggetto per riempirlo con il colore. Un clic sul bordo dell'oggetto (o tenendo premuto il tasto `Shift`) imposta invece il colore del contorno.

- `Ctrl`+clic preleva un nuovo colore, `Esc` scarta il colore prelevato.
- **Selezione dal desktop** nella barra delle proprietà: preleva un colore in qualsiasi punto dello schermo, anche in un altro programma.
- **Aggiungi alla tavolozza**: il colore prelevato compare come colore personalizzato nella tavolozza colori.

### Contagocce attributi

Il **Contagocce attributi** trasferisce intere proprietà da un oggetto ad altri.

1. Nella barra delle proprietà, scegliere che cosa viene trasferito: **Proprietà (riempimento, contorno, testo)**, **Trasformazioni (dimensioni, rotazione)** e/o **Effetti (trasparenza, sfocatura)**.
2. Fare clic sull'oggetto di origine.
3. Fare clic uno dopo l'altro sugli oggetti che devono ricevere le proprietà.

`Ctrl`+clic preleva un nuovo oggetto di origine, `Esc` termina.

### Copiare le proprietà {#dlg-copy-properties}

**Modifica > Copia proprietà da …** trasferisce proprietà in modo mirato agli oggetti selezionati: selezionare **Penna contorno (larghezza, stile linea, frecce)**, **Colore contorno**, **Riempimento** e/o **Proprietà testo**, quindi fare clic sull'oggetto da cui provengono le proprietà.
