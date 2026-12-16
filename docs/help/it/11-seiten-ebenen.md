# Pagine, livelli e linee guida

Un documento può avere molte pagine, più una pagina master per tutto ciò che deve comparire su ogni pagina. Questo capitolo mostra come aggiungere, disporre e ridimensionare le pagine, come lavorare con i livelli e la Gestione oggetti e come linee guida, griglie e righelli aiutano a collocare gli oggetti con precisione.

## Pagine {#pages}

### Cambiare pagina

- Fare clic sulla scheda di una pagina in basso nella finestra del documento.
- Premere `Page Up` / `Page Down`, oppure scegliere **Layout > Pagina precedente** / **Layout > Pagina successiva**.
- Fare doppio clic su una miniatura nella finestra mobile [Pagine](#docker-pages).

### Inserire, eliminare e disporre le pagine

I comandi per le pagine si trovano nel menu **Layout**, nel menu contestuale di una scheda di pagina (clic destro) e nella finestra mobile **Pagine**:

| Comando | Effetto |
|---|---|
| **Inserisci pagina** | apre la finestra di dialogo **Inserisci pagine**: **Numero di pagine:**, **Inserisci:** **Prima** oppure **Dopo**, rispetto a **Pagina:** |
| **Inserisci pagina prima** / **Inserisci pagina dopo** | una pagina vuota direttamente accanto a quella corrente (menu contestuale) |
| **Duplica pagina …** | copia la pagina; si sceglie **Prima della pagina selezionata** oppure **Dopo la pagina selezionata** e **Copia solo i livelli** (pagina vuota con gli stessi livelli) oppure **Copia livelli e contenuto** |
| **Rinomina pagina …** | un **Nome pagina:** personalizzato; se il campo resta su "Pagina n", la pagina mantiene il nome automatico |
| **Sposta pagina …** | sposta la pagina in una **Nuova posizione:** |
| **Elimina pagina** | rimuove la pagina corrente insieme al suo contenuto |
| **Cambia orientamento pagina** | passa da verticale a orizzontale e viceversa |

Il modo più rapido per riordinare le pagine è trascinare una scheda di pagina in una nuova posizione.

### Inserire pagine {#dlg-insert-pages}

**Layout > Inserisci pagina** (anche **Inserisci pagine …** nel menu contestuale di una scheda di pagina o nella finestra mobile Pagine):

| Campo | Effetto | Predefinito |
|---|---|---|
| **Numero di pagine:** | quante pagine vuote (da 1 a 999) | 1 |
| **Inserisci:** | **Prima** oppure **Dopo** | Dopo |
| **Pagina:** | prima o dopo quale pagina | quella corrente |

In un documento multilingue le nuove pagine vengono create in tutte le lingue.

### Duplicare una pagina {#dlg-duplicate-page}

**Layout > Duplica pagina …** copia la pagina corrente:

| Campo | Effetto | Predefinito |
|---|---|---|
| **Inserisci nuova pagina:** | **Prima della pagina selezionata** oppure **Dopo la pagina selezionata** | Dopo |
| **Copia solo i livelli** | una pagina vuota con gli stessi livelli | |
| **Copia livelli e contenuto** | una copia completa con tutti gli oggetti | attivato |

### Spostare una pagina {#dlg-move-page}

**Layout > Sposta pagina …** sposta una pagina in un'altra posizione:

| Campo | Effetto | Predefinito |
|---|---|---|
| **Pagina:** | quale pagina (numero) | quella corrente |
| **Nuova posizione:** | in quale posizione va; le altre scalano di conseguenza | quella corrente |

Si fa prima trascinando la scheda di pagina o la miniatura nella finestra mobile Pagine nella nuova posizione.

> **Suggerimento:** Se si è eliminata una pagina per errore, **Modifica > Annulla** la riporta indietro.

### Dimensioni della pagina

Quando non è selezionato nulla, la barra delle proprietà dello strumento Puntatore mostra le impostazioni della pagina:

| Campo | Effetto |
|---|---|
| **Formato carta** | un formato standard come A4, oppure **Personalizzato** |
| **Larghezza pagina**, **Altezza pagina** | dimensioni personalizzate; la pagina si ingrandisce o si riduce allo stesso modo su tutti i lati, il contenuto resta al centro |
| **Verticale**, **Orizzontale** | orientamento |
| **Tutte le pagine** / **Pagina corrente** | se le dimensioni valgono per tutte le pagine o solo per quella corrente |
| **Unità:** | unità di misura per i righelli e per tutti i campi numerici |
| **Distanza di spostamento (tasti freccia)** | di quanto una pressione di un tasto freccia sposta un oggetto |
| **Distanza di duplicazione orizzontale** / **Verticale** | spostamento durante la duplicazione |

Per altre opzioni, andare in **Strumenti > Opzioni … > Documento > Dimensioni pagina** (`Ctrl+J`), tra cui **Applica le dimensioni solo alla pagina corrente**, **Mostra bordo pagina** e **Abbondanza:**.

Nella vista multipagina si può ridimensionare una pagina anche con il mouse (vedere sotto).

[Video: Gestire più pagine – finestra mobile Pagine e vista multipagina](https://www.youtube.com/watch?v=snarzYb2rqY)

## Finestra mobile Pagine {#docker-pages}

La finestra mobile **Pagine** (**Finestra > Finestre mobili > Pagine**) mostra tutte le pagine come miniature.

- **Cerca**: filtra le pagine per nome.
- **Aggiungi pagina**: inserisce una pagina vuota dopo la pagina corrente.
- **Elimina pagina**: elimina la pagina corrente.
- **Vista multipagina**: attiva e disattiva la vista multipagina.
- **Impostazioni vista multipagina** (icona a ingranaggio): **Disposizione:** **Griglia**, **Orizzontale** oppure **Verticale**, più **Colonne:** e **Spaziatura:**.
- **Opzioni**: tutti i comandi per le pagine come menu.
- In basso scegliere **Vista elenco** oppure **Vista griglia** e con il cursore impostare la **Dimensione miniature**.

Trascinare una miniatura in un'altra posizione per spostare la pagina; una linea blu mostra il punto di inserimento. Fare doppio clic su una miniatura per visualizzare la pagina.

![Finestra mobile Pagine in vista griglia con sei miniature](img/docker-pages.png)

## Vista multipagina

**Visualizza > Vista multipagina** mostra tutte le pagine una accanto all'altra; tutte restano modificabili. **Visualizza > Zoom su tutte le pagine** esegue lo zoom in modo che tutte le pagine siano visibili.

- Fare clic all'interno di una pagina per renderla la pagina corrente.
- Trascinare oggetti da una pagina all'altra.
- Fare clic sul nome di una pagina per selezionare la pagina; fare clic destro per mostrare i comandi per le pagine.
- Quando una pagina è selezionata, trascinarne le maniglie per ingrandirla o rimpicciolirla. Tenere premuto `Shift` per mantenerla centrata.

La disposizione si imposta nella finestra mobile **Pagine** sotto l'icona a ingranaggio.

<!-- Image: Multi-page view with four pages in a grid, one page selected -->

## Vista libro {#book-view}

> **Procedure:** passo dopo passo in [Libri e documenti lunghi](18-ablaeufe.md#workflow-book) e [Opuscolo con punto metallico](18-ablaeufe.md#workflow-booklet).

**Visualizza > Vista libro** mostra il documento come un opuscolo appoggiato davanti a sé sul tavolo. All'inizio si vede solo la copertina; il bordo a destra mostra le pagine che seguono. Dopo di che due pagine sono sempre aperte una accanto all'altra: 2 e 3, 4 e 5 … L'ultima pagina (quarta di copertina) è da sola a sinistra.

- **Sfogliare:** fare clic sull'orecchia in basso a destra; si solleva quando il mouse vi passa sopra. Il foglio gira attorno al dorso, poi davanti a sé si trova la doppia pagina successiva. L'orecchia in basso a sinistra torna indietro. Anche `Page Down` e `Page Up` sfogliano le pagine.
- **Impaginare:** entrambe le pagine della doppia pagina sono modificabili; un clic sull'altra pagina agisce subito lì. Gli oggetti possono estendersi oltre la piega (il centro), ad esempio un'immagine su entrambe le pagine: compare su entrambe le pagine, anche nel PDF e in stampa.
- **Piega:** l'ombra al centro e i bordi delle pagine sono mostrati solo sullo schermo.
- **Altre viste:** un oggetto appartiene alla pagina su cui è stato creato. Se si disattiva la vista libro, il documento resta comunque un libro: ciò che si estende oltre la piega viene mostrato anche sulla pagina vicina, e PDF e stampa lo riproducono su entrambe le pagine, ciascuna pagina singola con la sua parte, tagliata alla piega. L'oggetto si modifica sulla propria pagina. Lo si può disattivare sotto **Strumenti > Opzioni … > Documento > Layout** (con la vista libro disattivata) con **Libro: stampa gli oggetti a cavallo della piega su entrambe le pagine**.
- **Testo oltre la piega:** un titolo può estendersi su entrambe le pagine; lasciare un piccolo spazio al centro, in modo che nessuna lettera scompaia nella piega.
- **Lingue:** le schede delle lingue cambiano la lingua dell'intero libro; **Affiancate** colloca sotto la doppia pagina della seconda lingua (vedere [Documenti multilingue](#languages)).

Per creare un nuovo libro, usare **Nuovo documento …** nella pagina iniziale oppure **File > Nuovo** con la vista **Vista libro (libro, opuscolo)**. Se **File > Nuovo** crea subito un documento senza chiedere, attivare "Mostra la finestra di dialogo 'Nuovo documento'" sotto **Strumenti > Opzioni … > Area di lavoro > Generale**. Per gli opuscoli con punti metallici scegliere un numero di pagine divisibile per 4. La vista libro viene salvata con il documento.

## Pagina master

La pagina master contiene tutto ciò che deve comparire su **ogni** pagina, come un logo, un'intestazione, uno sfondo o un bordo pagina.

- **Disponi > Sposta nella pagina master** sposta gli oggetti selezionati nella pagina master. Compaiono quindi su tutte le pagine.
- **Disponi > Sposta nella pagina corrente** li riporta nella pagina corrente.

Quando è selezionato un oggetto della pagina master, la barra di stato mostra il suffisso "(pagina master)". Nella [Gestione oggetti](#docker-objects) la pagina master si trova in cima.

Una pagina di questo o di un altro documento si può anche collocare come oggetto collegato su un'altra pagina, ad esempio un annuncio in una rivista o un volantino rimpicciolito in una panoramica: vedere [Colloca pagina](12-dateien.md#dlg-place-page).

## Documenti multilingue {#languages}

> **Procedura:** passo dopo passo in [Documenti multilingue](18-ablaeufe.md#workflow-languages).

Un documento può esistere in più lingue, ad esempio un opuscolo in tedesco, inglese e francese. Ogni pagina esiste allora in ogni lingua come pagina a sé: testi, immagini e impaginazione si possono modificare liberamente per ogni lingua, la struttura delle pagine resta comune.

### Aggiungere una lingua {#dlg-new-language}

1. Scegliere **Layout > Lingue > Nuova lingua …** (oppure «+» nella barra delle lingue). In alto la finestra di dialogo **Nuova lingua** spiega: ogni pagina viene creata come copia nella nuova lingua; testi, immagini e impaginazione si possono poi modificare liberamente per ogni lingua, le nuove pagine esistono automaticamente in tutte le lingue.
2. **Lingua del documento:** la prima volta si sceglie la lingua in cui è scritto il documento (ad esempio «Deutsch (Schweiz)»); in seguito viene solo indicata. **Nuova lingua:** scegliere la lingua di destinazione; l'elenco propone una lingua che nel documento non esiste ancora.
3. Con **Traduci subito tutte le pagine con l’IA**, TANGENTA traduce tutte le pagine con l'accesso IA di **Strumenti > Opzioni > Globale > IA** (vedere [IA](09-ki.md)). Senza questa opzione, ogni pagina viene creata come copia; la si traduce in seguito pagina per pagina o a mano.

### Cambiare lingua

- **Barra delle lingue sopra il righello:** una scheda per lingua. Il punto sulla scheda mostra lo stato della pagina corrente: verde tradotta, grigio non ancora tradotta (copia dell'originale), arancione non aggiornata. "+" aggiunge un'altra lingua.
- **Selezione rapida accanto alle schede delle pagine:** il codice della lingua attiva, ad esempio "EN"; un clic mostra tutte le lingue e i comandi.
- Cambiando lingua, la pagina resta la stessa. In una lingua tradotta, le schede delle pagine portano lo stesso punto colorato.

### Tradurre

- **Traduci pagina** (a destra nella barra delle lingue) traduce la pagina corrente a partire dall'originale. La formattazione all'interno di un paragrafo (grassetto, corsivo, colore) viene mantenuta, così come i numeri di pagina; anche le celle di tabella con testo vengono tradotte.
- **Traduci tutte le pagine** (menu "⋯" oppure **Layout > Lingue**) elabora tutte le pagine non tradotte o non aggiornate. Nel frattempo si può continuare a lavorare; **Annulla** interrompe.
- Se in seguito si modifica la pagina originale, la traduzione viene contrassegnata come **non aggiornata**. Nella vista tradotta ogni punto modificato è **incorniciato**: arancione "testo modificato" o "modificato" (posizione, dimensione, formato, immagine), verde tratteggiato "nuovo nell'originale", rosso tratteggiato "eliminato nell'originale". Puntare il mouse su una cornice per vedere il confronto parola per parola: parole rimosse in rosso e barrate, parole nuove in verde.
- **Traduci le modifiche** riprende dall'originale solo questi punti e traduce solo i testi modificati e nuovi. Tutto il resto della pagina, comprese le proprie correzioni, rimane. Un solo Annulla annulla entrambe le cose.
- **Ritraduci l’intera pagina** (menu "⋯") sostituisce la pagina con una nuova traduzione dell'originale. Per i documenti di versioni precedenti che non memorizzavano ancora lo stato al momento della traduzione, il pulsante si chiama **Traduci di nuovo** e fa questo.
- **Copia di nuovo la pagina dall’originale** riporta la pagina all'originale senza tradurre.

Ognuno di questi passaggi si può annullare con `Ctrl+Z`.

### Lingue affiancate {#languages-compare}

**Affiancate** nella barra delle lingue mostra accanto la stessa pagina in una seconda lingua; la freccia sceglie la lingua. Con **Pagine affiancate** la doppia pagina della seconda lingua si trova sotto, riga per riga. Un clic sulla seconda lingua passa a quella lingua.

### Che cosa vale per ogni lingua

- **Pagine:** le pagine nuove, eliminate, spostate e duplicate valgono per tutte le lingue. Le dimensioni della pagina sono le stesse in tutte le lingue.
- **Cornici di testo collegate** scorrono attraverso la stessa catena in ogni lingua per conto proprio; il testo in eccesso compare solo nella lingua interessata.
- La **Sillabazione** segue la lingua della pagina (tedesco, inglese, francese, italiano, spagnolo, portoghese).
- Il **Controllo ortografico** cambia con la lingua mostrata (sono inclusi dizionari per tedesco, inglese, francese, italiano, spagnolo e portoghese).
- **Pagina master:** è comune a tutte le lingue.
- **Condividi come PDF** chiede, nei documenti multilingue: **Tutte le lingue (un PDF ciascuna)** scrive ad esempio `brochure-de-CH.pdf` e `brochure-en-US.pdf`. Stampa ed esportazione usano la lingua mostrata.
- **Rimuovi lingua** (menu "⋯") elimina una lingua con tutte le sue pagine; la lingua originale resta sempre.

## Livelli {#layers}

Ogni pagina contiene oggetti in livelli. In un nuovo documento ogni pagina ha il livello "Livello 1" e la pagina master ha il livello "Livello master 1". I file di altri programmi, come i file CDR, portano i propri livelli.

I livelli si gestiscono nella [Gestione oggetti](#docker-objects):

- **Livello attivo**: fare clic sul nome di un livello per renderlo il livello attivo (in grassetto). I nuovi oggetti finiscono in questo livello.
- **Nuovo livello** crea un livello sopra quello attivo; **Nuovo livello master (su tutte le pagine)** crea un livello della pagina master il cui contenuto compare su ogni pagina.
- **Rinomina**: fare doppio clic sul nome. Funziona anche per gli oggetti.
- Le tre icone a destra commutano il livello tra **visibile/nascosto**, **stampato/non stampato** e **bloccato/modificabile**. Gli oggetti su livelli nascosti o bloccati non si possono selezionare; i livelli non stampabili vengono tralasciati in stampa e in esportazione.
- **Sposta livello in su** / **Sposta livello in giù** modificano l'ordine dei livelli.
- **Sposta la selezione sul livello attivo** mette gli oggetti selezionati nel livello attivo (o in quello su cui si è fatto clic).
- **Elimina livello** rimuove il livello insieme al suo contenuto. L'ultimo livello di una pagina rimane.

Gli stessi comandi sono disponibili nel menu contestuale (clic destro) della Gestione oggetti.

All'interno di un livello, gli oggetti si dispongono con **Disponi > Ordine**:

| Comando | Scorciatoia |
|---|---|
| **In primo piano sulla pagina** | `Ctrl+Home` |
| **In fondo alla pagina** | `Ctrl+End` |
| **In primo piano sul livello** | `Shift+Page Up` |
| **In fondo al livello** | `Shift+Page Down` |
| **Avanti di uno** | `Ctrl+Page Up` |
| **Indietro di uno** | `Ctrl+Page Down` |

## Gestione oggetti {#docker-objects}

La **Gestione oggetti** (**Finestra > Finestre mobili > Gestione oggetti**) mostra la struttura del documento come albero: in cima la **Pagina master**, poi le pagine, i livelli all'interno di ogni pagina e gli oggetti all'interno dei livelli. L'oggetto più in primo piano si trova sempre in cima.

- La pagina corrente è mostrata in grassetto ed espansa.
- I gruppi si possono espandere ("Gruppo di 3 oggetti").
- Gli oggetti con un nome personalizzato compaiono con quel nome. Il nome si assegna nella finestra mobile [Proprietà oggetto](05-fuellung-kontur.md#docker-properties).
- I livelli nascosti compaiono in grigio, il livello attivo in grassetto.
- La barra sopra l'albero contiene i comandi per i [livelli](#layers):

| Pulsante | Effetto |
|---|---|
| **Nuovo livello** | crea un nuovo livello sopra quello attivo |
| **Nuovo livello master (su tutte le pagine)** | crea un livello della pagina master; il suo contenuto compare su tutte le pagine |
| **Elimina livello** | rimuove il livello insieme al suo contenuto (l'ultimo livello di una pagina rimane) |
| **Sposta livello in su**, **Sposta livello in giù** | modificano l'ordine dei livelli |
| **Sposta la selezione sul livello attivo** | mette gli oggetti selezionati nel livello attivo |

A destra di ogni livello tre icone commutano tra **Visibile**/**Nascosto**, **Viene stampato ed esportato**/**Non viene stampato** e **Modificabile**/**Bloccato**. Un clic sul nome rende un livello il livello attivo (i nuovi oggetti finiscono lì), un doppio clic rinomina livelli e oggetti.

Fare clic su una voce per selezionare l'oggetto; usare `Ctrl`+clic o `Shift`+clic per selezionarne più di uno. Se l'oggetto si trova su un'altra pagina, TANGENTA passa a quella pagina. Viceversa, la Gestione oggetti evidenzia sempre ciò che si seleziona nell'area di disegno: utile per trovare un oggetto nascosto.

![Gestione oggetti con pagina master, due pagine e un gruppo espanso](img/docker-objects.png)

## Numeri di pagina {#page-numbers}

**Layout > Inserisci numero di pagina** aggiunge numeri di pagina numerati automaticamente:

- **Su tutte le pagine** colloca il numero di pagina in basso al centro sul livello master "Numeri di pagina". Ogni pagina mostra il proprio numero.
- **Sul livello attivo** lo colloca solo sulla pagina corrente.
- **Numero di pagina come campo di testo** e **Numero totale di pagine come campo di testo** inseriscono un campo nella posizione del cursore mentre si modifica un testo, ad esempio "Pagina # di #".

Durante la modifica un campo appare come "#"; altrimenti mostra il numero di pagina. I campi si possono formattare come qualsiasi altro testo e sono corretti in stampa, in esportazione e nella vista multipagina.

## Variabili di testo {#text-variables}

**Testo > Inserisci** (oppure **clic destro > Inserisci** durante la digitazione) inserisce una variabile il cui valore TANGENTA compila per ogni pagina: nella
posizione del cursore durante la digitazione, altrimenti alla fine del testo selezionato; se non è selezionato nulla, numero di pagina, "Pagina x di y",
data, nome file e testatina creano un nuovo testo in basso al centro della pagina. Qui si trovano anche **Numero di pagina su tutte le pagine** e
**Indice …**:

| Variabile | Valore |
|---|---|
| **«Pagina x di y»** | inserisce "Pagina # di #" con i due campi del numero di pagina |
| **Testatina (paragrafo di uno stile)** | il testo del primo o dell'ultimo paragrafo con lo stile di paragrafo scelto sulla pagina, ad es. il titolo del capitolo. Se la pagina non ne ha, viene usato l'ultimo precedente. |
| **Data (oggi)** | la data odierna durante la visualizzazione, la stampa e l'esportazione |
| **Nome file** | il nome del file senza estensione |
| **Nota a piè di pagina …** | una nota a piè di pagina: un numero in apice nel testo (numerato in tutto il documento) e, in fondo alla cornice di testo paragrafo, una breve linea e il testo della nota in dimensione più piccola; il testo sopra si sposta verso l'alto di conseguenza. Per modificarla, eliminare la nota e inserirla di nuovo. |
| **Riferimento incrociato …** | un riferimento a un paragrafo con uno stile di paragrafo (ad es. un titolo), vedere [Riferimento incrociato](#dlg-cross-reference) |

Durante la modifica una variabile appare come etichetta, ad es. "‹Testatina: Titolo 1›", altrimenti come il suo valore. Una testatina
appartiene di solito alla pagina master (intestazione): ogni pagina mostra allora il capitolo in cui si trova, e si aggiorna subito quando
si modifica un titolo. A differenza dei campi data nei modelli ([DD], [MMM] …), che vengono compilati una sola volta all'apertura del
modello, le variabili di testo restano attive. Vengono mantenute quando una pagina viene tradotta.

### Riferimento incrociato {#dlg-cross-reference}

**Testo > Inserisci > Riferimento incrociato …** (durante la digitazione anche nel menu contestuale) inserisce nella posizione del cursore un riferimento a un altro paragrafo. La finestra di dialogo **Riferimento incrociato** elenca le destinazioni possibili: tutti i paragrafi con uno stile di paragrafo, ad esempio i titoli, ciascuno come «p. 3 · Titolo 1 · Come arrivare» (pagina, stile, testo).

| Campo | Effetto |
|---|---|
| Elenco | la destinazione; un doppio clic la applica subito |
| **Forma:** | **vedi pagina 12**, **Numero di pagina: 12** (solo il numero), **Testo della destinazione** oppure **«Testo», pagina 12** |

Pagina e testo restano aggiornati anche se la destinazione si sposta o viene rinominata; se la destinazione manca, compare «??». Se non c'è nessun paragrafo con uno stile di paragrafo, **OK** è grigio: creare prima i titoli con uno [stile di paragrafo](06-text.md#docker-styles).

## Indice {#toc}

**Layout > Indice …** crea un indice da tutti i paragrafi con determinati stili di paragrafo
(Finestra > Finestre mobili > Stili), ad es. "Titolo 1" e "Titolo 2":

1. Nella finestra di dialogo spuntare gli stili di paragrafo e scegliere per ciascuno un **Livello** (il livello 2 e quelli inferiori sono rientrati, il livello 1 è
   in grassetto). Vengono proposti gli stili con "Heading", "Chapter" o "Title" nel nome.
2. **Titolo:** titolo dell'indice (vuoto = nessuno).
3. **Carattere di riempimento:** punti, linea, trattini o nessuno tra voce e numero di pagina; **Numeri di pagina allineati a destra** mette il numero di
   pagina al bordo destro.

L'indice viene creato come testo paragrafo sulla pagina corrente e si può spostare, ridimensionare, collegare e formattare come qualsiasi
testo. **I numeri di pagina restano aggiornati da soli**, anche quando si aggiungono pagine. Se si modifica il testo di un
titolo, **Layout > Aggiorna indici** recupera le nuove voci. Con un indice selezionato, **Layout > Indice …**
ne apre le impostazioni per modificarle.

## Linee guida {#guides}

Le linee guida sono linee che servono ad allineare gli oggetti. Non vengono né stampate né esportate.

### Creare e modificare linee guida

1. Mostrare i righelli (**Visualizza > Righelli**).
2. Trascinare sulla pagina una linea guida orizzontale dal righello superiore oppure una linea guida verticale dal righello sinistro.

- **Sposta**: fare clic sulla linea guida e trascinarla.
- **Elimina**: trascinarla di nuovo nel righello, oppure selezionarla e premere `Del`.
- **Ruota**: fare clic due volte sulla linea guida. Alle estremità compaiono le maniglie di rotazione; il centro di rotazione ⊙ si può spostare liberamente, anche fuori dalla linea.

Quando è selezionata una linea guida, la barra delle proprietà mostra:

| Campo | Effetto |
|---|---|
| **Punto di ancoraggio x** / **Punto di ancoraggio y** | posizione della linea guida |
| **Angolo della linea guida (senso antiorario)** | linee guida inclinate |
| **Rendi orizzontale** / **Rendi verticale** | imposta l'angolo a 0° o 90° |
| **Linea guida su tutte le pagine** / **Linea guida solo su questa pagina** | se la linea guida vale per tutte le pagine (predefinito) o solo per quella corrente |

### Mostrare e agganciare

- **Visualizza > Linee guida** mostra e nasconde le linee guida.
- **Visualizza > Aggancia a > Linee guida** fa agganciare gli oggetti alle linee guida quando li si sposta.
- **Visualizza > Aggancia a > Linee guida dinamiche** (`Alt+Shift+D`) mostra linee guida temporanee derivate dai punti di altri oggetti mentre si disegna e si sposta.
- **Visualizza > Aggancia a > Linee guida di allineamento** (`Alt+Shift+A`) mostra linee non appena i bordi o i centri di due oggetti sono allineati.

### Inserire linee guida con precisione

Sotto **Strumenti > Opzioni … > Documento > Linee guida** si creano linee guida con valori numerici:

- **Orizzontale** e **Verticale**: inserire una posizione e fare clic su **Aggiungi**; **Sposta** oppure **Elimina** le voci selezionate, oppure **Elimina tutto**. **Solo su questa pagina** limita una nuova linea guida alla pagina corrente.
- **Linee guida**: linee guida inclinate con un punto e un **Angolo:**.
- **Predefiniti**: insiemi già pronti come **Margini di un centimetro**, **Area di abbondanza**, **Bordi pagina**, **Area stampabile**, **Notiziario a tre colonne** oppure **Griglia di base**. Sotto **Predefiniti personalizzati** si impostano da sé **Margini:**, **Colonne:**, **Spaziatura colonne:** e griglia. **Applica predefinito** crea le linee guida.

Nella pagina principale **Linee guida** si impostano **Mostra linee guida**, **Aggancia alle linee guida** e i colori.

<!-- Image: Page with guidelines from the "Three-column newsletter" preset -->

[Video: Creare la copertina di un libro con una forma a goccia – Riempimento intelligente e linee guida](https://www.youtube.com/watch?v=mnA88k2pVYM)

## Griglia {#grid}

La griglia del documento è una griglia regolare sopra la pagina.

- **Visualizza > Griglia** la mostra e la nasconde.
- **Visualizza > Aggancia a > Griglia** (`Ctrl+Y`) fa agganciare gli oggetti alla griglia.

Impostazioni sotto **Strumenti > Opzioni … > Documento > Griglia**:

| Impostazione | Effetto |
|---|---|
| **Specifica:** | **Linee della griglia per millimetro** oppure **Spaziatura in millimetri** |
| **Orizzontale:** / **Verticale:** | densità o spaziatura nelle due direzioni |
| **Aggancia alla griglia**, **Mostra griglia** | come nel menu **Visualizza** |
| **Come linee** / **Come punti** | come viene visualizzata la griglia |

Nella stessa pagina si impostano la [Griglia delle linee di base](06-text.md#baseline-grid) per il testo paragrafo e la **Griglia pixel**. La griglia pixel compare solo con un ingrandimento dell'800% o superiore; **Aggancia ai pixel** fa agganciare gli oggetti a pixel interi.

## Righelli {#rulers}

**Visualizza > Righelli** mostra e nasconde i righelli in alto e a sinistra. Mostrano le misure nell'unità del documento e la posizione del mouse.

- **Spostare l'origine**: trascinare dall'angolo tra i due righelli sull'area di disegno. L'origine viene quindi collocata lì.
- **Opzioni dei righelli**: fare doppio clic sull'angolo tra i righelli.
- **Cambiare l'unità**: senza nulla di selezionato, scegliere l'unità nella barra delle proprietà sotto **Unità:**. Nei campi numerici si può anche digitare un'altra unità, come `10 pt` o `3 cm`; TANGENTA la converte.

Sotto **Strumenti > Opzioni … > Documento > Righelli**:

| Impostazione | Effetto |
|---|---|
| **Distanza di spostamento:** | spostamento per ogni pressione di un tasto freccia |
| **Super spostamento (Maiusc): ×** / **Micro spostamento (Ctrl): ÷** | fattore per i tasti freccia con `Shift` o `Ctrl` |
| **Unità** – **Orizzontale:** / **Verticale:** | unità di misura per i righelli |
| **Origine** – **Orizzontale:** / **Verticale:** | posizione dell'origine |
| **Suddivisioni per unità:** | tacche sui righelli |
| **Mostra righelli** | come **Visualizza > Righelli** |
| **Scala del disegno** – **1 mm sulla pagina corrisponde a (mm):** | per i disegni in scala: con 100, i righelli e la barra di stato mostrano le dimensioni reali per 1:100 |

Quando si modifica il testo paragrafo, si impostano le tabulazioni nel righello superiore; vedere [Testo](06-text.md).

### Calibrare i righelli {#dlg-calibrate-rulers}

Perché lo zoom al 100 % corrisponda alle dimensioni reali, confrontare una volta il righello sullo schermo con un righello reale: **Strumenti > Opzioni … > Area di lavoro > Casella degli strumenti > Zoom/Panoramica**, pulsante **Calibra righelli …**. Tenere un righello contro lo schermo e impostare la dimensione in percentuale in modo che i centimetri del righello disegnato coincidano con quelli del righello reale. **OK** applica il valore; vale per tutti i documenti.
