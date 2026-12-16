# Testo

TANGENTA dispone di due tipi di testo: il testo artistico per titoli, scritte ed etichette brevi e il testo paragrafo per testi più lunghi in cornici. Questo capitolo mostra come digitare il testo, formattarlo, adattarlo a un tracciato, farlo scorrere in più cornici, allinearlo alla griglia delle linee di base e controllarne l'ortografia.

## Digitare il testo

Scegliere lo strumento **Testo** (`F8`), vedere anche [Strumenti](03-werkzeuge.md#tool-text).

- **Testo artistico**: fare clic sull'area di disegno e iniziare a digitare. La linea di base della prima riga si trova nel punto del clic. Il testo artistico non ha una cornice; ogni nuova riga si inizia con `Enter`.
- **Testo paragrafo**: trascinare una cornice e digitare. Il testo va a capo automaticamente sul bordo della cornice.

Per modificare un testo esistente, farvi clic con lo strumento Testo. `Esc` termina la modifica. Un testo da cui sono stati eliminati tutti i caratteri scompare al termine della modifica.

Durante la digitazione valgono questi tasti:

| Tasto | Effetto |
|---|---|
| `Enter` | nuovo paragrafo |
| `Tab` | inserisce una tabulazione |
| `Ctrl+Left arrow` / `Ctrl+Right arrow` | una parola indietro / avanti |
| `Home` / `End` | inizio riga / fine riga |
| `Ctrl+Home` / `Ctrl+End` | inizio del testo / fine del testo |
| `Ctrl+Backspace` / `Ctrl+Del` | elimina la parola a sinistra / a destra |
| `Shift`+clic o trascinamento | seleziona il testo |
| `Ctrl+B` / `Ctrl+I` / `Ctrl+U` | grassetto / corsivo / sottolineato |
| `Esc` | termina la modifica |

> **Suggerimento:** Durante la digitazione tutti i tasti appartengono al testo. Le scorciatoie con lettere come `F` o `T` non cambiano quindi strumento.

### Caselle di testo ad altezza automatica {#text-autoheight}

I testi che si inseriscono in «Semplice» sono **caselle di testo**: cornici di testo paragrafo la cui altezza segue il testo. Il testo va a capo alla larghezza della cornice; se si scrive di più, la cornice diventa più alta, se si cancella del testo, diventa più bassa. Così il testo non trabocca mai e sotto il testo non resta spazio vuoto.

- Le maniglie a sinistra e a destra cambiano la larghezza; la cornice mantiene la sua altezza automatica.
- Se in «Avanzato» si trascina la maniglia superiore o inferiore, la casella di testo diventa una normale cornice di testo paragrafo con questa altezza fissa.
- Se si collega una casella di testo a un'altra cornice, valgono le altezze fisse della catena.

Le versioni precedenti di TANGENTA leggono una casella di testo come cornice di testo paragrafo con l'altezza che aveva al momento del salvataggio. Per saperne di più sulle caselle di testo in «Semplice»: [La casella di testo](21-einfach.md#simple-textfeld).

<!-- Immagine: testo artistico e testo paragrafo con cornice tratteggiata affiancati -->

## Formattare caratteri e paragrafi

Con lo strumento Testo e con un testo selezionato, la barra delle proprietà mostra:

| Campo | Effetto |
|---|---|
| **Font** | scegliere o cercare un font (vedere sotto) |
| **Dimensione font** | dimensione in punti |
| **Grassetto**, **Corsivo**, **Sottolineato** | stile dei caratteri selezionati |
| **Allineato a sinistra**, **Centrato**, **Allineato a destra**, **Giustificato** | allineamento dei paragrafi |
| **Usa sillabazione** | solo testo paragrafo: sillaba le parole a fine riga |
| **Allinea alla griglia delle linee di base** | solo testo paragrafo, vedere [Griglia delle linee di base](#baseline-grid) |

Durante la digitazione, font, dimensione e stile valgono per i caratteri selezionati o per ciò che si digita in seguito. Se l'oggetto di testo è soltanto selezionato (non in modifica), le impostazioni valgono per l'intero testo.

Per il **testo artistico**, l'allineamento stabilisce anche quale punto resta fermo quando il testo diventa più lungo o più corto: con l'allineamento a sinistra il bordo sinistro, **con il centrato il centro**, **con l'allineamento a destra il bordo destro**. Un testo artistico allineato a destra cresce quindi verso sinistra durante la digitazione, uno centrato verso entrambi i lati. Questo vale anche quando si cambia il font o la dimensione o quando viene compilato un campo data di un modello. La sola modifica dell'allineamento non sposta il testo.

Il **colore del testo** si sceglie come per qualsiasi oggetto: clic sinistro su un colore della tavolozza per riempire le lettere, clic destro per dar loro un contorno. Per maggiori informazioni, vedere [Riempimento e contorno](05-fuellung-kontur.md).

### Cercare un font

Nel campo **Font** digitare una parte del nome, ad es. `pop`. L'elenco mostra tutti i font che contengono questo testo in un punto qualsiasi del nome; maiuscole e minuscole non contano. Se corrispondono più font, l'elenco dei risultati resta aperto e se ne sceglie uno. Se si digita un nome completo e si preme `Enter`, viene selezionato quel font. I font usati di recente compaiono in cima all'elenco.

Quali font mostra l'elenco si imposta in **Strumenti > Opzioni … > Area di lavoro > Testo > Caratteri**.

### Tabulazioni

Quando si modifica un testo paragrafo, il righello superiore evidenzia la cornice.

- Fare clic nel righello sopra la cornice per impostare una tabulazione.
- Trascinare una tabulazione lateralmente per spostarla.
- Trascinarla verso il basso fuori dal righello per rimuoverla.

`Tab` sposta il testo alla tabulazione successiva.

### Elenchi puntati e capolettera

Nel menu **Testo** si attivano e disattivano due formati di paragrafo:

- **Testo > Elenchi puntati**: mette un punto elenco davanti al paragrafo.
- **Testo > Capolettera**: ingrandisce la prima lettera del paragrafo su tre righe.

Gli elenchi numerati (1., 2., 3. …), il barrato e le maiuscole e minuscole si impostano in «Semplice» nella barra contestuale, vedere [Formattare il testo](21-einfach.md#simple-context-text). Restano invariati in «Avanzato».

Durante la digitazione, entrambi i comandi valgono per il paragrafo che contiene il cursore o per tutti i paragrafi selezionati; se un oggetto di testo è soltanto selezionato, valgono per l'intero testo.

<!-- Immagine: paragrafo con capolettera su tre righe ed elenco puntato -->

### Separare il testo artistico e convertirlo in curve

- **Disponi > Separa** (`Ctrl+K`) scompone il testo artistico: un testo su più righe in righe, una riga in parole, una parola in singoli caratteri. Le parti restano testo e rimangono nella stessa posizione.
- **Disponi > Converti in curve** (`Ctrl+Q`) trasforma il testo in curve. In seguito non è più possibile modificare il testo, ma si può rimodellare ogni lettera con lo strumento Forma.

### Trovare e sostituire testo {#dlg-replace-text}

- **Modifica > Seleziona tutto > Testo** seleziona tutti gli oggetti di testo.
- **Modifica > Trova e sostituisci > Sostituisci testo …** sostituisce un testo nell'intero documento. Nella finestra di dialogo si indicano **Trova:** e **Sostituisci con:**; **Maiuscole/minuscole** e **Solo parole intere** restringono la ricerca. **Sostituisci tutto** sostituisce ogni occorrenza e la barra di stato ne indica il numero. Un solo `Ctrl+Z` annulla tutto.

[Video: Creare un volantino immobiliare completo – cornici per foto, SuperClip e tipografia](https://www.youtube.com/watch?v=2BEWZDCxU9A)

## Finestra mobile Proprietà testo: spaziature, rientri e colonne {#docker-text}

La finestra mobile **Proprietà testo** (**Finestra > Finestre mobili > Proprietà testo**) imposta spaziatura dei caratteri, paragrafo, colonne e avvolgimento testo. Durante la modifica con lo strumento Testo agisce sui caratteri selezionati o sui paragrafi che contengono il cursore; altrimenti agisce sugli interi testi selezionati.

| Impostazione | Effetto |
|---|---|
| **Carattere** – **Spaziatura caratteri:** | spazio tra le lettere in millesimi della dimensione del carattere (‰ em); i valori negativi avvicinano le lettere |
| **Paragrafo** – **Interlinea:** | distanza tra le righe in % dell'altezza normale della riga |
| **Spazio prima:** / **Spazio dopo:** | spazio prima o dopo il paragrafo in punti (prima del primo paragrafo di una cornice non viene aggiunto spazio) |
| **Rientro sinistro:** / **Rientro destro:** | distanza del paragrafo dal bordo della cornice in mm |
| **Prima riga:** | rientro aggiuntivo della prima riga; i valori negativi danno un rientro sporgente |
| **Griglia linea di base:** | come il paragrafo segue la [griglia delle linee di base](#baseline-grid) del documento: **Tutte le righe**, **Solo la prima riga** o **Non allineare** |
| **Evita righe vedove e orfane** / **Almeno:** | quando un paragrafo prosegue nella colonna successiva o nella cornice collegata successiva, all'inizio e alla fine restano unite almeno queste righe (da 2 a 5). Una riga **orfana** (prima riga da sola in basso) porta con sé l'intero paragrafo; contro una riga **vedova** (ultima riga da sola in alto) si spostano altre righe. Si evita anche una **singola parola da sola sull'ultima riga** di un paragrafo: TANGENTA porta allora sull'ultima riga anche la parola precedente. Nei nuovi testi paragrafo l'impostazione è attivata con 2 righe; fa parte anche degli stili di paragrafo. |
| **Ultima tabulazione allineata a destra sul bordo** / **Carattere di riempimento:** | l'ultima tabulazione del paragrafo salta, allineata a destra, sul bordo della cornice; punti, una linea o trattini riempiono lo spazio (indice, listino prezzi: «Caffè ....... 4.50») |
| **Cornice** – **Colonne:** / **Spaziatura colonne:** | divide una cornice di testo paragrafo in colonne di uguale larghezza; il testo scorre da colonna a colonna e poi nelle cornici collegate |

### Avvolgimento testo

Il testo paragrafo può scorrere attorno ad altri oggetti. Selezionare l'oggetto (immagine, forma, curva) e impostare l'area **Avvolgimento testo** della finestra mobile:

- **Avvolgimento:** **Nessuno**, **Contorno** (il testo segue la forma dell'oggetto) o **Rettangolo** (il testo evita il rettangolo circostante).
- **Distanza:** spazio tra l'oggetto e il testo in mm.

Il contorno testo agisce su tutto il testo paragrafo della stessa pagina; gli oggetti sulla pagina master agiscono su tutte le pagine. Quando si sposta l'oggetto, il testo si ridispone immediatamente. Una riga occupa il primo spazio libero accanto all'oggetto abbastanza largo.

## Stili {#docker-styles}

Gli stili memorizzano formattazioni con un nome. Quando si modifica uno stile, cambiano anche tutti gli oggetti che lo usano. La finestra mobile **Stili** (**Finestra > Finestre mobili > Stili**) gestisce quattro tipi:

- **Stili di paragrafo**: font, allineamento, spaziature e rientri di un paragrafo.
- **Stili di carattere**: font, dimensione, stile, colore e spaziatura di singoli caratteri. Uno stile di carattere ha la precedenza sullo stile di paragrafo.
- **Stili oggetto**: riempimento e contorno di una forma.
- **Stili colore**: un colore con nome per il riempimento o il contorno.

Gli **stili di paragrafo e di carattere** si creano con **Nuovo …** e si modificano con **Modifica …** nella [finestra di dialogo Stile](#dlg-style).

Per gli stili oggetto e colore:

1. Formattare un oggetto o un testo come deve apparire lo stile e selezionarlo.
2. Scegliere il tipo in alto e fare clic su **Nuovo …**. Inserire un nome. Lo stile viene creato e applicato subito all'oggetto selezionato.
3. Applicare lo stile ad altri oggetti con un doppio clic nell'elenco o con **Applica**. Nello strumento Testo, questo agisce solo sui caratteri o sui paragrafi selezionati.
4. Per modificare uno stile, riformattare un oggetto che lo usa, selezionarlo e fare clic su **Ridefinisci**. Tutti gli oggetti con questo stile si adeguano.

Per gli stili colore, **Nuovo …** imposta il colore nella finestra di dialogo del colore; **Come riempimento** e **Come contorno** lo applicano e **Modifica colore …** lo cambia per tutti gli oggetti. **Rinomina …** ed **Elimina** esistono per tutti i tipi; dopo l'eliminazione, gli oggetti mantengono il loro aspetto ma non sono più collegati allo stile. Gli stili vengono salvati nel documento e ogni modifica si può annullare.

### Finestra di dialogo Stile {#dlg-style}

**Nuovo …** o **Modifica …** nella finestra mobile **Stili** apre la finestra di dialogo **Nuovo stile di paragrafo** / **Modifica stile di paragrafo** oppure **Nuovo stile di carattere** / **Modifica stile di carattere**. Se al momento della creazione un testo è selezionato o in modifica, la finestra di dialogo ne riprende il formato e assegna subito il nuovo stile. Se si modifica uno stile, tutti i testi con quello stile si adeguano.

**Proprietà**

| Campo | Effetto |
|---|---|
| **Nome:** | nome dello stile, ad es. «Titolo 1» o «Enfasi» |
| **Basato su:** | prende come punto di partenza i valori di uno stile esistente; **(nessuno – valori sotto)** |
| **Stile del paragrafo successivo:** | solo stili di paragrafo: dopo Invio alla fine di un paragrafo con questo stile si continua in questo stile, ad es. «Corpo del testo» dopo «Titolo 1»; **(stesso stile)** |

**Formattazione**

| Campo | Effetto |
|---|---|
| Carattere e **Dimensione carattere** | tipo di carattere (elenco con ricerca) e dimensione in punti |
| **Grassetto**, **Corsivo**, **Sottolineato** | stile e sottolineatura |
| **Colore del testo** | **Scegli colore …** o **Colore dell’oggetto**: senza colore proprio il testo usa il riempimento dell'oggetto di testo |
| Allineamento | solo stili di paragrafo: **Sinistra**, **Centrato**, **Destra**, **Giustificato** |
| Interlinea | solo stili di paragrafo: **Interlinea singola**, **Interlinea 1,5**, **Interlinea doppia** |
| Spaziature e rientri | solo stili di paragrafo: pulsanti **Aumenta spazio sopra (+6 pt)** / **Riduci spazio sopra (−6 pt)** e **Aumenta rientro (+5 mm)** / **Riduci rientro (−5 mm)** |

Sotto si trovano le schede (gli stili di paragrafo le hanno tutte, gli stili di carattere solo **Caratteri**):

| Scheda | Campi |
|---|---|
| **Spaziature e rientri** | **Spazio sopra:** e **Spazio sotto:** (spazio dal testo o oggetto precedente o fino a quello successivo, in punti), **Interlinea:** (in % dell'altezza normale della riga), **Sinistra:**, **Destra:** e **Prima riga:** (rientri in mm; un valore negativo per la prima riga dà un rientro sporgente), **Griglia linea di base:** (**Tutte le righe** per il testo corrente, **Solo la prima riga** per i titoli, **Non allineare** per didascalie, note, citazioni) e **Interlinea = griglia** (ogni riga alta esattamente un passo di griglia) |
| **Flusso del testo** | **Evita righe vedove e orfane** con **Almeno:** … righe; **Ultima tabulazione allineata a destra sul bordo** con **Carattere di riempimento:** **Nessuno**, **Punti ……**, **Linea ____** o **Trattini – – –** |
| **Elenco e capolettera** | **Punto elenco**; **Capolettera su:** … righe (**nessuna**) |
| **Caratteri** | **Spaziatura:** in millesimi della dimensione del carattere |

Un'anteprima mostra lo stile tra un paragrafo precedente e uno successivo, una riga sotto di essa tutti i valori a parole. Se lo stile è bloccato da un [CI](17-ci-projekte.md#ci-rules), la finestra di dialogo mostra un avviso in alto e permette solo la visualizzazione (**Chiudi**).

## Collegare cornici di testo paragrafo

Se un testo non entra nella sua cornice, lo si fa scorrere in altre cornici. Le cornici collegate formano una catena; il testo scorre da una cornice alla successiva.

**Con la linguetta sulla cornice:**

1. Modificare il testo paragrafo con lo strumento Testo.
2. Fare clic sulla linguetta sul bordo inferiore della cornice.
3. Trascinare una nuova cornice, oppure fare clic su una cornice di testo paragrafo esistente. Un clic in un'area vuota crea una nuova cornice delle dimensioni di quella corrente.

**Con il menu:**

1. Selezionare le cornici nell'ordine desiderato (prima la prima, le altre con `Shift`+clic).
2. Scegliere **Testo > Cornici testo paragrafo > Collega**.

**Testo > Cornici testo paragrafo > Scollega** interrompe la catena; ogni cornice mantiene il testo che contiene in quel momento.

In **Strumenti > Opzioni … > Area di lavoro > Testo > Cornici testo paragrafo** si attivano o disattivano **Mostra il collegamento delle cornici di testo** e **Mostra le cornici di testo**.

<!-- Immagine: due cornici di testo paragrafo collegate con una freccia di collegamento -->

## Testo lungo un tracciato

Il testo può seguire una linea o il contorno di un oggetto, ad esempio un cerchio.

1. Selezionare il testo e il tracciato (`Shift`+clic) e scegliere **Testo > Adatta testo al tracciato**.
2. In alternativa: selezionare solo il testo, scegliere **Testo > Adatta testo al tracciato** e poi fare clic sull'oggetto il cui contorno il testo deve seguire.

Quando è selezionato un testo lungo un tracciato, la barra delle proprietà mostra:

| Campo | Effetto |
|---|---|
| **Distanza dal tracciato** | solleva il testo dal tracciato (in mm) |
| **Offset lungo il tracciato** | sposta l'inizio del testo lungo il tracciato |
| **Inverti lato (testo sull'altro lato)** | mette il testo sull'altro lato del tracciato |
| **Raddrizza testo** | stacca di nuovo il testo dal tracciato |
| **Converti in curve (Ctrl+Q)** | trasforma il testo in curve |

Anche **Testo > Raddrizza testo** stacca il testo dal tracciato.

<!-- Immagine: scritta che corre lungo la parte superiore di un cerchio -->

## Controllare l'ortografia {#dlg-spell}

### Durante la digitazione

Se il controllo automatico è attivo, TANGENTA sottolinea in rosso le parole sconosciute. La parola subito prima del cursore viene controllata solo quando si continua a digitare.

Fare clic con il pulsante destro su una parola sottolineata in rosso:

- Un suggerimento (in grassetto) sostituisce la parola.
- **Ignora tutto** salta la parola nell'intero documento.
- **Aggiungi al dizionario** aggiunge la parola al proprio dizionario.

### Controllare l'intero documento

**Testo > Controllo ortografico …** (`Ctrl+F12`) controlla tutti i testi uno dopo l'altro. Se un testo è selezionato, il controllo inizia da lì.

| Campo / pulsante | Effetto |
|---|---|
| **Non nel dizionario:** | la parola trovata, nel suo contesto |
| **Sostituisci con:** | la sostituzione; un clic su un suggerimento nell'elenco lo inserisce qui, un doppio clic sostituisce subito |
| **Sostituisci** | sostituisce la parola e continua la ricerca |
| **Ignora** | salta questa occorrenza |
| **Ignora tutto** | salta la parola ovunque |
| **Aggiungi** | aggiunge la parola al proprio dizionario |

Quando il controllo non trova più nulla, segnala «Controllo ortografico completato.».

### Impostazioni

In **Strumenti > Opzioni … > Area di lavoro > Testo > Controllo ortografico**:

- **Esegui il controllo ortografico automatico**
- **Visibilità degli errori:** in tutte le cornici di testo o solo in quella selezionata
- **Mostra (suggerimenti ortografici):** numero di suggerimenti nel menu contestuale
- **Aggiungi le correzioni alla Correzione rapida**: quando si sceglie un suggerimento nel menu contestuale, la correzione viene aggiunta alla Correzione rapida come testo sostitutivo e da quel momento viene applicata automaticamente durante la digitazione.
- **Mostra errori ignorati**

Il dizionario segue la lingua impostata in **Correzione rapida**.

## Correzione rapida

La Correzione rapida migliora il testo durante la digitazione. La si configura in **Strumenti > Opzioni … > Area di lavoro > Testo > Correzione rapida**:

| Impostazione | Effetto |
|---|---|
| **Maiuscola all'inizio delle frasi** | mette in maiuscolo la prima lettera dopo la fine di una frase |
| **Correggi due maiuscole consecutive a inizio parola** | «TAngenta» diventa «Tangenta» |
| **Iniziale maiuscola per i nomi dei giorni** | i giorni della settimana iniziano con la lettera maiuscola |
| **Lingua:** | Tedesco (Svizzera), Tedesco (Germania), Inglese o Francese; determina anche il dizionario del controllo ortografico |
| **Sostituisci le virgolette dritte con virgolette tipografiche** | sostituisce `"` e `'` durante la digitazione con i caratteri indicati in **Singole: apertura** / **chiusura** e **Doppie: apertura** / **chiusura** |
| **Usa virgolette dritte dopo i numeri** | mantiene dritti i segni di pollice e di minuto dopo i numeri |
| **Sostituisci il testo durante la digitazione** | sostituisce le abbreviazioni con il testo sostitutivo |
| **Testo sostitutivo:** | voci nella forma `vecchio=nuovo`, separate da punto e virgola o da a capo, ad es. `eg=e.g.;br=Best regards` |

## Installare i font forniti {#dlg-fonts}

TANGENTA include 226 famiglie di font libere (licenze OFL, Apache e simili). I font installati sono disponibili in tutti i programmi, ad esempio anche in Word.

**Windows:** i font si scelgono già nel setup, che li installa subito in Windows: tutti con l'installazione tipica, quelli scelti con l'installazione personalizzata (scheda **Font**, vedere [Installazione](01-erste-schritte.md#setup-custom)). In seguito si modifica la selezione da **Impostazioni > App > TANGENTA > Modifica**, scheda **Font**. **Strumenti > Installa caratteri …** spiega questa procedura; se il setup ha conservato una copia di sé, **Apri il programma di installazione** lo apre direttamente su **Modifica**.

La finestra di dialogo **Installa caratteri** compare solo se i font si trovano nella cartella del programma, ad esempio in un'installazione creata da una versione precedente di TANGENTA:

| Parte | Funzione |
|---|---|
| Elenco a sinistra | font per gruppi (senza grazie, con grazie, per titoli, scrittura a mano, tecnici, decorativi, storici); per ogni famiglia il numero di stili, la licenza e lo stato |
| **Cerca** | mostra solo le famiglie il cui nome, gruppo o licenza contiene il testo cercato |
| Anteprima a destra | tutti gli stili della famiglia selezionata con un testo di prova personalizzato e in una dimensione a scelta; l'anteprima proviene direttamente dal file del font, non viene installato nulla |
| **Tutti**, **Nessuno**, **Consigliati**, **Come installato** | seleziona tutte le caselle, le deseleziona tutte, sceglie circa 30 famiglie popolari di tutte le categorie o ripristina lo stato attuale |
| **Per tutti gli utenti di questo computer** | installa in `C:\Windows\Fonts`; Windows chiede i diritti di amministratore |
| **Solo per me** | installa solo per l'utente connesso, senza diritti di amministratore |

Una casella selezionata significa: installare o lasciare installato. Se si deseleziona una famiglia installata, **Applica** la rimuove. La colonna **Stato** mostra in anticipo che cosa succederà («verrà installato», «verrà rimosso»), la riga in basso mostra il totale. Le famiglie già presenti sul computer per altra via compaiono nell'elenco come «già presente nel sistema»; TANGENTA non le modifica.

Se i font si trovano nella cartella del programma, i modelli e i documenti con i font forniti vengono visualizzati correttamente in TANGENTA anche senza installazione: all'apertura TANGENTA carica i font mancanti per uso proprio. Se un font manca del tutto (in Windows: non scelto nel setup), TANGENTA ne mostra uno simile. È necessario installarli solo se servono anche in altri programmi o se si desidera vederli sempre nell'elenco dei font.

In macOS i font si scelgono nel programma di installazione (**Personalizza**), in Linux con il pacchetto `tangenta-fonts`.

<!-- Immagine: finestra di dialogo Installa caratteri con anteprima di Barlow -->

## Sostituzione dei font all'apertura {#dlg-font-match}

Quando si apre o si importa un file di un altro programma (ad es. CDR o PDF) i cui font non sono installati sul computer, compare la finestra di dialogo **Sostituzione font**. Per ogni font mancante elenca:

| Colonna | Contenuto |
|---|---|
| **Font nel file** | nome e stile (grassetto, corsivo) e se i contorni sono incorporati nel file |
| **Come nel file** | campione di testo come appare nel file (se incorporato) |
| **Sostituisci con** | il font sostitutivo |
| **Dopo l'importazione** | campione di testo con il font sostitutivo scelto |

In **Sostituisci con** si può scegliere:

- font installati simili, con una percentuale che indica quanto corrispondono. Il testo resta modificabile.
- **Come curve – esattamente come nel file**: solo con contorni incorporati. Il testo appare esattamente come l'originale, ma non si può più modificare come testo.
- **Altro font …**: un qualsiasi font installato.

**Procura font** apre il font su Google Fonts (se vi è disponibile), alternative gratuite o una ricerca sul web del nome. Se nel frattempo si è installato un font, fare clic su **Ricarica font**: TANGENTA carica i nuovi font ed esegue di nuovo il confronto.

Fare clic su **Importa** per aprire il file con queste sostituzioni, oppure su **Annulla**.

<!-- Immagine: finestra di dialogo Sostituzione font con due font mancanti -->

## Griglia delle linee di base {#baseline-grid}

La griglia delle linee di base è un insieme di linee orizzontali equidistanti che attraversano la pagina. Il testo paragrafo può posizionarvi le sue righe, così che le righe in colonne e cornici adiacenti si trovino esattamente alla stessa altezza.

### Mostrare e configurare

- **Visualizza > Griglia delle linee di base** mostra e nasconde la griglia.
- **Visualizza > Aggancia a > Griglia delle linee di base** fa sì che gli oggetti si aggancino alle linee quando li si sposta.
- I valori si impostano in **Strumenti > Opzioni … > Documento > Griglia** nella sezione **Griglia delle linee di base**:

| Impostazione | Effetto |
|---|---|
| **Linea superiore (dall'alto):** | distanza della prima linea dal bordo superiore della pagina |
| **Spaziatura linee:** | distanza da linea a linea (in mm) |
| **Linea inferiore (dal basso):** | distanza minima dell'ultima linea dal bordo inferiore della pagina |
| **Colore:** | colore delle linee |
| **Aggancia alla griglia** | aggancio alle linee (come nel menu **Visualizza > Aggancia a**) |
| **Mostra griglia** | griglia visibile (come con **Visualizza > Griglia delle linee di base**) |
| **Allinea testo paragrafo alla griglia** | consente al testo paragrafo di posizionare le sue righe sulla griglia |
| **Ripristina linee spostate (n)** | riporta al loro posto tutte le linee spostate singolarmente |

### Allineare il testo paragrafo alla griglia

1. In **Strumenti > Opzioni … > Documento > Griglia**, attivare **Allinea testo paragrafo alla griglia**.
2. Selezionare una cornice di testo paragrafo o modificarla con lo strumento Testo.
3. Nella barra delle proprietà, fare clic su **Allinea alla griglia delle linee di base**.

Le righe della cornice si trovano ora sulle linee della griglia. Per le cornici collegate, l'impostazione vale per l'intera catena. Il pulsante è attivo solo per il testo paragrafo e solo se il documento consente l'aggancio alla griglia.

La griglia appartiene al **documento**: tutte le cornici di tutte le pagine si allineano alle stesse linee, così che le righe in colonne e cornici vicine si trovino alla stessa altezza. Il pulsante sulla cornice esclude soltanto un'intera cornice.

### Stili di paragrafo e griglia delle linee di base {#grid-per-paragraph}

Quanto strettamente un paragrafo segue la griglia si imposta nello **stile di paragrafo** (finestra di dialogo dello stile, scheda **Spaziature e rientri**, oppure finestra mobile **Proprietà testo**), campo **Griglia linea di base:**

| Impostazione | tipica per | Effetto |
|---|---|---|
| **Tutte le righe** | corpo del testo (predefinito) | ogni riga si trova su una linea della griglia |
| **Solo la prima riga** | titoli | la prima riga si trova sulla griglia, le righe successive usano la propria interlinea, più stretta |
| **Non allineare** | didascalie, note a piè di pagina, citazioni in corpo piccolo | interlinea propria, indipendente dalla griglia |

Il paragrafo successivo con **Tutte le righe** si riaggancia sempre, così il corpo del testo continua sulla griglia dopo un titolo o una didascalia.

- **Spazio sopra/sotto** viene arrotondato per eccesso a linee intere della griglia. La finestra di dialogo dello stile mostra sotto quante linee della griglia risultano dalla spaziatura.
- **Interlinea = griglia** sceglie l'interlinea in modo che ogni riga sia alta esattamente un passo della griglia (due o più passi per i caratteri grandi). Consigliato per il corpo del testo: così non ci sono spazi vuoti.


### Modificare le linee con il mouse

Quando la griglia è visibile, accanto alla pagina compaiono delle maniglie sulle linee. Trascinarle con lo strumento Puntatore:

| Maniglia | Effetto |
|---|---|
| trascinare la prima o l'ultima linea | allunga o comprime la griglia; l'altra linea finale resta ferma |
| trascinare un'altra linea qualsiasi | sposta solo questa linea, ad es. per titoli e sottotitoli |
| `Ctrl`+trascinamento | sposta solo la linea trascinata (anche la prima o l'ultima) |
| `Shift`+trascinamento | sposta l'intera griglia |
| doppio clic su una maniglia | ripristina una linea spostata |
| clic destro su una maniglia | menu con **Ripristina linea di base**, **Ripristina tutte le linee di base** e **Imposta griglia delle linee di base …** |

Una linea spostata mantiene il suo scostamento anche se in seguito si cambia la spaziatura o la linea superiore della griglia.

<!-- Immagine: pagina con griglia delle linee di base, maniglie sul bordo della pagina, due colonne di testo paragrafo sulle linee -->
