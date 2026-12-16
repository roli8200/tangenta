# CI e progetti

Un CI (Corporate Identity, identità visiva) stabilisce l'aspetto degli stampati di un cliente: colori aziendali, caratteri, stili di paragrafo, loghi, testi fissi e formato pagina. TANGENTA conserva il CI in un file proprio, il **pacchetto CI**, e vi collega i documenti. I progetti riuniscono i documenti di un incarico in una cartella con un CI proprio.

## Di che cosa si tratta {#ci-overview}

Si può immaginare il CI come un regolamento che il reparto grafico (nelle aziende più grandi il reparto «Intake») crea una volta e poi cura. Chi in seguito impagina un volantino, un biglietto da visita o un'inserzione collega il proprio documento a questo regolamento. TANGENTA ne riprende stili e colori e fa in modo che le regole vengano rispettate.

- **Pacchetto CI** (estensione **.vci**): un file con colori, stili di paragrafo e di carattere, caratteri consentiti, loghi, variabili di testo (ad esempio le note legali), formato pagina con gabbia tipografica e griglia, eventualmente una pagina master e riferimenti a modelli. Ogni elemento ha un nome o un ruolo, ad esempio il colore «Rosso aziendale», lo stile di paragrafo «Titolo» o il logo «Logo principale a colori».
- **Tre livelli**: Cliente → Progetto → Pubblicazione. Il CI cliente vale per tutto; un CI del progetto integra o modifica singoli elementi per una campagna; una pubblicazione (ad esempio il biglietto da visita) può discostarsene ancora una volta.
- **Blocchi**: un elemento bloccato non si può modificare né in un livello inferiore né nel documento.
- **Collegato invece che copiato**: il documento memorizza con quale pacchetto e in quale versione lavora. Se Intake modifica il CI, alla successiva apertura TANGENTA chiede: «CI aggiornato – applicare?».
- Il documento conserva in sé lo stato ripreso: resta utilizzabile anche senza accesso al pacchetto e i blocchi continuano a valere.

## Livelli e cascata {#ci-cascade}

Ogni pacchetto CI appartiene a un livello e rimanda al proprio CI superiore. Per un documento, TANGENTA unisce i livelli dall'alto verso il basso:

| Caso | Risultato |
|---|---|
| Un livello inferiore ha un elemento che sopra non esiste | L'elemento si aggiunge (integrazione). |
| Un livello inferiore ha un elemento con lo stesso nome e dello stesso tipo | Sostituisce quello superiore (ridefinizione). |
| L'elemento superiore è bloccato | Resta com'è. La variazione nel livello inferiore non vale; l'Editor CI la mostra in rosso con «bloccato in … – non viene applicato». |
| Un livello vieta colori o caratteri esterni al CI | Il divieto vale anche per tutti i livelli inferiori. |

Per ogni elemento è indicata la sua **Origine**, ad esempio «Cliente Rösterei Talwind, bloccato» o «Progetto Herbstaktion (ridefinisce Cliente)». Il formato pagina che riceve un documento è quello del livello più basso.

TANGENTA cerca il CI superiore prima nella posizione memorizzata (relativa al pacchetto), poi nella cartella CI globale in base al nome del file e infine in base all'identificativo del pacchetto. Se manca, o se due pacchetti rimandano l'uno all'altro in un ciclo, TANGENTA lo segnala invece di usare un CI incompleto.

## Blocchi e regole {#ci-rules}

Gli elementi bloccati sono contrassegnati nel documento con un **lucchetto** e non si possono modificare né eliminare:

- Nella finestra mobile **Stili**, **Ridefinisci**, **Rinomina …** ed **Elimina** sono disattivati e il tooltip indica il motivo: «Bloccato dal CI «Nome»». **Modifica …** apre lo stile in sola visualizzazione.
- Nella **Tavolozza del documento** i colori bloccati portano un piccolo lucchetto; **Modifica colore …** e **Rimuovi dalla tavolozza** sono disattivati.
- Nella **Barra delle proprietà** (senza selezione) formato carta, larghezza, altezza e i pulsanti verticale e orizzontale sono disattivati se il CI blocca il formato pagina.

Ciò che si tenta comunque (ad esempio tramite uno script) viene respinto da TANGENTA e segnalato nella barra di stato.

Ogni CI stabilisce nell'Editor CI se sono consentiti **colori esterni al CI** e **caratteri esterni al CI**. Se sono vietati:

- la scelta del colore offre solo i colori del CI (una piccola finestra con i campioni di colore e i loro nomi),
- TANGENTA rifiuta i colori esterni dalla tavolozza colori,
- l'elenco dei caratteri mostra solo i caratteri del CI e i caratteri dei suoi stili.

Ciò che entra nel documento per altre vie (incollato, importato) viene trovato dalla [Verifica CI](#dlg-ci-check).

### Nuovi testi e oggetti nel documento con CI {#ci-defaults}

In un documento con CI, ciò che si crea di nuovo rispetta subito il CI:

- Il **nuovo testo** (strumento Testo, numero di pagina, testo incollato) riceve lo **stile di base** del CI: carattere, dimensione e colore di questo stile di paragrafo, e il paragrafo è collegato allo stile. Quale stile di paragrafo sia lo stabilisce il CI nell'Editor CI (**Stile di base per il nuovo testo**); senza indicazione TANGENTA prende «Grundtext», «Standard», «Fliesstext» o «Text» (nomi di stile tedeschi che TANGENTA cerca in quest'ordine), altrimenti il primo stile di paragrafo del CI.
- Se il CI vieta i colori esterni, le **nuove forme** non hanno un riempimento esterno al CI e hanno un contorno nel colore più scuro del CI invece che in nero; anche un nuovo testo senza un colore proprio dello stile prende questo colore.

### Colori come riferimento {#ci-color-links}

Uno stile di paragrafo o un logo nel CI può portare il proprio colore come **riferimento** a un colore del CI, ad es. «Titolo» in «Rosso Talwind». Se Intake modifica il colore «Rosso Talwind», dopo l'applicazione si adeguano lo stile del titolo, tutti i testi con questo stile e ogni logo nel documento, anche quelli già collocati. I riferimenti nascono così:

- **Riprendi dal documento attuale …** trasforma in riferimenti i colori che corrispondono a uno stile colore del documento (negli stili, nei loghi e nella pagina master).
- Un logo **dalla selezione nel documento** fa riferimento ai colori del CI di cui porta il valore.
- Nella finestra di dialogo Stile il menu del pulsante del colore del testo offre gli stili colore («Stile colore «Nome»»); anche un colore che corrisponde esattamente a uno stile colore diventa un riferimento. La descrizione in basso indica allora «Colore «Nome» (#valore)».

Lo stesso vale nel documento stesso: se uno stile colore cambia, si adeguano tutti gli stili e i testi che vi fanno riferimento. Se durante la scrittura si ricolora a mano un tale testo, in quel punto vale il nuovo valore e non più un riferimento.

### Scelta del colore con i colori del CI {#dlg-ci-colors}

Se il CI vieta i colori esterni, ogni scelta del colore (riempimento, contorno, colore del testo …) apre, invece della consueta finestra di dialogo del colore, una piccola finestra. In alto compare «Il CI «Nome» consente solo i propri colori.», sotto c'è per ogni colore del CI un pulsante con campione di colore, nome e valore del colore (ad es. «Rosso aziendale  #c8102e»). Il pulsante del colore attuale è premuto, se questo appartiene al CI. Fare clic su un colore e confermare con **OK**; senza un colore scelto la finestra resta aperta. **Annulla** lascia tutto com'era.

## L'Editor CI {#dlg-ci-editor}

**Layout > CI > Editor CI …** (anche **Editor CI …** nella finestra mobile Progetto/CI) apre l'editor con cui i grafici o Intake creano e curano i pacchetti CI. In alto si trovano i comandi:

| Comando | Effetto |
|---|---|
| **Nuovo** | CI vuoto del livello Cliente |
| **Apri …** | apre un pacchetto CI (.vci) |
| **Salva**, **Salva con nome …** | salva il pacchetto; ogni salvataggio aumenta la **Versione** di uno |
| **Riprendi dal documento attuale …** | porta nel CI colori (stili colore e tavolozza del documento), stili di paragrafo e di carattere, i caratteri degli stili, formato pagina con gabbia tipografica e griglia, la pagina master e la selezione come logo; gli elementi con lo stesso nome vengono sostituiti |
| **Salva firmato …** | firma con la chiave privata e salva (vedere [Firma](#ci-signing)) |
| **Genera coppia di chiavi …** | crea una nuova chiave per Intake |

Sotto, un'intestazione mostra il nome, il livello (campo colorato), la versione, lo stato della firma e il CI superiore.

**Scheda Generale**: nome, livello (Cliente, Progetto, Pubblicazione), descrizione e identificativo; **CI superiore** con **Scegli …** e **Nessun CI superiore**; le regole **Colori esterni al CI consentiti** e **Caratteri esterni al CI consentiti** e lo **Stile di base per il nuovo testo** (vedere [Nuovi testi e oggetti](#ci-defaults)); la firma e le **Chiavi attendibili per i livelli inferiori**.

**Schede Colori, Stili, Caratteri, Logo, Variabili di testo e Pagina**: a sinistra l'elenco con **Nome**, **Valore**, **Origine** e **Blocco**, a destra un'anteprima (campione di colore, campione del carattere, logo, pagina con gabbia tipografica). Gli elementi propri sono in nero, quelli ereditati in grigio con la loro origine.

- **Nuovo …** crea un elemento. I colori ricevono un nome e un colore, gli stili aprono la consueta finestra di dialogo Stile, i caratteri un ruolo (ad es. «carattere aziendale») e una famiglia. Un logo nasce **dalla selezione nel documento** o **da un file immagine**; nella scheda Pagina si sceglie tra **Pagina e gabbia tipografica**, **Pagina master** (dal documento attuale) e **Modello** (un file .vte).
- **Modifica …** (o doppio clic) modifica un elemento proprio.
- **Ridefinisci** riprende in questo CI un elemento ereditato, per poterlo modificare qui. Per un elemento bloccato in un livello superiore il pulsante è disattivato.
- **Rimuovi** elimina un elemento proprio; un elemento ereditato ricompare poi con la sua origine.
- Il segno di spunta nella colonna **Blocco** blocca un elemento per tutti i livelli inferiori e per i documenti.

Nella scheda **Pagina** tutte le misure sono in millimetri; 0 significa «nessuna indicazione». Nel documento i margini diventano linee guida (gabbia tipografica), così come le colonne con la spaziatura colonne; la griglia delle linee di base e la griglia del documento vengono impostate da TANGENTA nelle opzioni del documento.

### Carattere CI {#dlg-ci-font}

**Nuovo …** o **Modifica …** nella scheda **Caratteri** dell'Editor CI:

| Campo | Effetto |
|---|---|
| **Ruolo:** | che cosa rappresenta il carattere, ad es. «carattere aziendale» o «evidenziazione»; vuoto = il nome del carattere |
| **Carattere:** | la famiglia di caratteri (elenco con ricerca, come nella barra delle proprietà) |

Senza un carattere scelto, **OK** non crea nulla.

### Variabile di testo {#dlg-ci-variable}

**Nuovo …** o **Modifica …** nella scheda **Variabili di testo**: un testo fisso che tutti i documenti del CI usano allo stesso modo.

| Campo | Effetto |
|---|---|
| **Nome:** | nome della variabile, ad es. «note legali», «mittente» o «slogan»; senza nome **OK** non crea nulla |
| **Testo:** | il testo, anche su più righe |

### Pagina e gabbia tipografica {#dlg-ci-page}

**Nuovo …** nella scheda **Pagina** con la scelta **Pagina e gabbia tipografica** (oppure **Modifica …** di una tale pagina). Tutte le misure in mm; 0 significa «nessuna indicazione».

| Campo | Effetto |
|---|---|
| **Nome:** | nome del formato pagina, ad es. «Lettera A4» |
| **Larghezza:**, **Altezza:** | dimensioni della pagina (almeno 1 mm) |
| **Margine superiore:**, **Margine inferiore:** | gabbia tipografica in alto e in basso |
| **Margine interno (sinistro):**, **Margine esterno (destro):** | gabbia tipografica a sinistra (interno) e a destra (esterno) |
| **Colonne:** | numero di colonne nella gabbia tipografica (da 1 a 12) |
| **Spaziatura colonne:** | spazio tra le colonne |
| **Griglia linea di base:** | distanza tra le linee di base |
| **Prima linea di base:** | dove si trova la prima linea di base |
| **Griglia del documento:** | passo della griglia del documento |

Nel documento i margini e le colonne diventano linee guida (gabbia tipografica).

### Riprendi dal documento attuale {#dlg-ci-take-over}

**Riprendi dal documento attuale …** nella barra dell'Editor CI porta nel CI elementi del documento attualmente aperto. Gli elementi con lo stesso nome vengono sostituiti. I numeri tra parentesi indicano quanto contiene il documento.

| Campo | Effetto | Predefinito |
|---|---|---|
| **Colori (stili colore e tavolozza del documento, n)** | tutti gli stili colore e i colori della tavolozza del documento | attivato, se ce ne sono |
| **Stili di paragrafo e di carattere (n)** | tutti gli stili di paragrafo e di carattere | attivato, se ce ne sono |
| **Caratteri degli stili** | i caratteri usati da questi stili, come caratteri CI | come gli stili |
| **Formato pagina, gabbia tipografica e griglia** | formato pagina, gabbia tipografica e griglia del documento | attivato |
| **Pagina master** | gli oggetti della pagina master | disattivato |
| **Selezione come logo (n oggetti)** e nome (predefinito «Logo principale») | gli oggetti selezionati come logo; solo se è selezionato qualcosa | disattivato |

**Applica** riprende in una volta sola tutto ciò che è spuntato. I colori negli stili, nei loghi e nella pagina master che corrispondono a uno stile colore del documento entrano nel CI come [riferimento](#ci-color-links) e seguono così ogni successiva modifica del colore.

## Firma {#ci-signing}

I blocchi proteggono dalle sviste. Dalle modifiche intenzionali protegge solo la **firma**: Intake firma il pacchetto con una chiave privata e TANGENTA rifiuta ogni pacchetto firmato che sia stato modificato in seguito, che si tratti di un colore, di uno stile o di un logo.

1. **Genera coppia di chiavi …**: inserire un nome per la firma (ad es. «Intake Esempio SA») e salvare la **chiave privata** come file (.vcikey). Questo file resta presso Intake; non va mai nel pacchetto CI né su un'unità di rete accessibile a tutti. La **chiave pubblica** si trova poi negli Appunti, insieme alla sua impronta digitale.
2. Intake consegna la chiave pubblica all'IT, che la inserisce come `TrustedCiKeys` (vedere [Cartella CI globale](#ci-global-folder)).
3. **Salva firmato …** e scegliere il file della chiave. Nella scheda Generale compare poi «Firmato da … il …» con l'impronta digitale e l'indicazione se la chiave è nota.

Se un'agenzia può curare da sé il CI del progetto, Intake inserisce la sua chiave pubblica nel CI cliente sotto **Chiavi attendibili per i livelli inferiori**. I pacchetti inferiori firmati con questa chiave sono allora considerati attendibili.

| Pacchetto | senza criterio | con `RequireSignedCi = 1` |
|---|---|---|
| non firmato | consentito | rifiutato |
| firmato, chiave nota | consentito | consentito |
| firmato, chiave sconosciuta | consentito («chiave sconosciuta») | rifiutato |
| firmato e poi modificato | **rifiutato** | **rifiutato** |

Chi modifica un pacchetto firmato e lo salva senza chiave ne rimuove la firma.

## Cartella CI globale per l'IT {#ci-global-folder}

È meglio che i CI cliente si trovino in una posizione centrale, ad esempio su un'unità di rete su cui solo Intake può scrivere. TANGENTA li cerca lì durante il collegamento e la creazione di progetti e vi trova anche i CI superiori il cui percorso memorizzato non è più corretto. La cartella si imposta in **Strumenti > Opzioni … > Globale > Modelli** nella sezione **Pacchetti CI per tutti gli utenti (globali)**; se il campo è vuoto vale la cartella `CI` accanto alla cartella globale dei modelli, in Windows `C:\ProgramData\Tangenta\CI`.

L'IT può impostare la cartella e le regole di firma negli stessi punti della [cartella dei modelli](12-dateien.md#template-folders):

| Chiave | Valore | Significato |
|---|---|---|
| `GlobalCiFolder` | testo | cartella CI globale |
| `GlobalCiFolderHasPriority` | `1` | la cartella vale sempre, il campo nelle opzioni è bloccato |
| `TrustedCiKeys` | testo | chiavi pubbliche di Intake, separate da virgola, punto e virgola o spazio |
| `RequireSignedCi` | `1` | solo pacchetti firmati con una chiave nota |

- **Windows**: in `HKLM\Software\TANGENTA` (criterio di gruppo o file .reg); `GlobalCiFolderHasPriority` e `RequireSignedCi` come DWORD.
- **Linux**: in `/etc/tangenta/tangenta.ini` nella sezione `[Ci]`; se lì è indicata una cartella, essa è vincolante senza ulteriori indicazioni.
- **macOS**: nel profilo o in `ch.tangenta.Tangenta.plist`, chiavi al livello più alto.

```ini
# /etc/tangenta/tangenta.ini
[Ci]
GlobalCiFolder=/srv/firma/ci
TrustedCiKeys=Base64-Schlüssel-von-Intake
RequireSignedCi=1
```

## Progetti {#ci-projects}

Un progetto è una cartella con il file `project.json`, un CI proprio e le sottocartelle **Dokumente**, **Bilder** e **Ausgabe** (documenti, immagini, output):

```
Herbstaktion 2027/
  project.json
  CI/Herbstaktion 2027.vci    CI del progetto (eredita dal CI cliente)
  Dokumente/
  Bilder/
  Ausgabe/
```

### Nuovo progetto {#dlg-new-project}

**File > Nuovo progetto …** chiede il **Nome**, la **Posizione** (predefinita: «TANGENTA-Projekte» sotto Documenti) e il **CI cliente** (dalla cartella CI globale, «Altro file …» o «(senza CI cliente)»). **Crea** genera la cartella con tutto il contenuto e un CI del progetto vuoto, che eredita tutto dal CI cliente. **File > Apri progetto …** apre un progetto esistente tramite il suo `project.json`.

Finché un progetto è aperto:

- ogni **nuovo documento** riceve il CI del progetto, anche un nuovo documento **da un modello**;
- **Salva con nome** propone la cartella **Dokumente** del progetto;
- la finestra mobile Progetto/CI mostra i documenti del progetto.

**File > Condividi come PDF …**, **File > Esporta …** e **File > Pubblica sul Web: HTML …** propongono, per un documento nella cartella del progetto, la cartella **Ausgabe** (output) del progetto con il nome del documento (p. es. «Volantino autunno.pdf»), anche se il progetto non è aperto in quel momento.

### Finestra mobile Progetto/CI {#docker-project-ci}

**Finestra > Finestre mobili > Progetto/CI** (oppure **Layout > CI > Finestra mobile Progetto/CI**):

- In alto il progetto aperto con i pulsanti **Nuovo progetto …**, **Apri progetto …** e **Chiudi progetto**, sotto i documenti (il doppio clic li apre), **Nuovo documento** e **Cartella** (apre la cartella del progetto nel gestore file).
- Sotto il CI del documento attivo con nome, livello, versione e la catena («Rösterei Talwind → Herbstaktion 2027»), con **Collega …**, **Editor CI …** e **Verifica …**. Se il documento non è ancora collegato, lì compare il CI del progetto.
- Gli elementi ordinati per tipo, ciascuno con anteprima, **Origine** e lucchetto.

Un doppio clic usa un elemento: un **colore** riempie la selezione, uno **stile** viene assegnato, un **carattere** viene applicato al testo selezionato, una **variabile di testo** viene inserita nella posizione del cursore (a tale scopo fare clic nel testo con lo strumento Testo), un **logo** viene collocato al centro della pagina e un **modello** viene aperto come nuovo documento. Loghi e colori si possono anche trascinare nell'area di disegno.

Un doppio clic su uno **stile di paragrafo o di carattere** mentre si scrive con lo strumento Testo vale per il paragrafo che contiene il cursore o per i caratteri selezionati; altrimenti per i testi selezionati. Le variabili di testo e i campi nel paragrafo restano variabili. Dopo ogni doppio clic l'area di disegno è di nuovo pronta: si continua subito a scrivere.

Una variabile di testo del CI resta nel testo una variabile: se Intake modifica le note legali, dopo l'applicazione esse cambiano in tutti i documenti. Durante la scrittura vi compare il suo nome tra parentesi angolari, ad es. «‹note legali›»; il controllo ortografico non verifica questi segnaposto.

## Collegare un documento a un CI {#dlg-ci-link}

Senza progetto si collega un documento da sé: **Layout > CI > Collega CI …** mostra i pacchetti nella cartella CI globale con livello, versione e posizione; **Altro file …** sceglie un pacchetto altrove. Sotto l'elenco compare la catena del pacchetto scelto con il numero di elementi e di quelli bloccati. **Collega** applica il CI in un solo passaggio di annullamento:

- Gli stili di paragrafo, di carattere e colore del CI sostituiscono gli stili con lo stesso nome del documento; i testi con questi stili si adeguano.
- I colori del CI si trovano all'inizio della tavolozza del documento.
- Il formato pagina vale per tutte le pagine; i margini e le colonne diventano linee guida, la griglia delle linee di base viene impostata.
- Una pagina master del CI arriva come livello «CI: …» nella posizione più bassa della pagina master (bloccato, se l'elemento è bloccato nel CI).

Il riferimento al pacchetto viene salvato in modo relativo al documento, così resta valido se si sposta l'intera cartella del progetto. **Layout > CI > Scollega CI** separa il documento dal CI: stili e colori restano come propri, blocchi e aggiornamenti decadono.

## Aggiornare il CI {#ci-update}

All'apertura di un documento collegato, TANGENTA rilegge il pacchetto (e i suoi CI superiori). Se esiste uno stato più recente, sopra l'area di disegno compare la barra **CI aggiornato – applicare?**. Essa indica il CI della catena che è cambiato, con le sue versioni, ad es. «Rösterei Talwind (Cliente), versione 1 → 2», anche se il documento è collegato al CI del progetto, e il numero di modifiche:

- **Applica** porta stili, colori e formato pagina al nuovo stato (un solo passaggio di annullamento). Un colore CI che non esiste più in questa forma (p. es. il vecchio Rosso Talwind) scompare dai colori propri della tavolozza del documento; se un oggetto lo usa ancora, compare tra i colori usati.
- **Modifiche …** mostra la panoramica: ogni modifica come **Nuovo**, **Modificato** o **Rimosso** con il valore prima e dopo.
- **Più tardi** nasconde la barra; il documento mantiene il suo stato. **Layout > CI > Aggiorna CI** lo richiede in qualsiasi momento.

### Panoramica delle modifiche {#dlg-ci-update}

**Modifiche …** nella barra apre la finestra **CI aggiornato**. In alto compare «Modificato:» con ogni CI modificato della catena e le sue versioni (ad es. «Rösterei Talwind (Cliente), versione 1 → 2»), sotto il CI a cui è collegato il documento e il numero di modifiche. L'elenco mostra per ogni modifica:

| Colonna | Contenuto |
|---|---|
| **Modifica** | **Nuovo**, **Modificato** o **Rimosso** |
| **Elemento** | quale colore, quale stile, quale carattere o quale formato pagina |
| **Prima**, **Dopo** | il valore precedente e quello nuovo |

**Applica** porta stili, colori e formato pagina del documento al nuovo stato (un solo passaggio di annullamento), **Più tardi** chiude la finestra senza modificare nulla.

Se il pacchetto manca o TANGENTA lo rifiuta (modificato, chiave sconosciuta), la barra lo segnala e il documento continua a lavorare con lo stato salvato. Un elemento rimosso dal CI resta nel documento come stile proprio.

## Verifica CI {#dlg-ci-check}

**Layout > CI > Verifica CI …** (oppure **Verifica …** nella finestra mobile) elenca tutti i colori e i caratteri del documento che il CI vieta: colori di riempimento, colori del contorno, colori del testo e caratteri, ciascuno con pagina e oggetto («Testo», «Curva», «Rettangolo» o il nome dell'oggetto). La finestra resta aperta accanto al documento: **Vai a** (o doppio clic) passa alla pagina e seleziona l'oggetto, lo si corregge e si fa clic su **Verifica di nuovo**. TANGENTA non verifica le immagini; i loro colori fanno parte dell'immagine.

Viene segnalato solo ciò che si vede. Il riempimento di un testo i cui caratteri hanno tutti un colore proprio, un testo vuoto o un contorno di larghezza 0 non compaiono nell'elenco.

Prima di **File > Condividi come PDF …** TANGENTA esegue la verifica automaticamente. Se ci sono violazioni, lo stesso elenco compare come avviso: **Esporta comunque** scrive il PDF, **Chiudi** interrompe. Anche **Vai a** interrompe l'esportazione e seleziona l'oggetto («Esportazione annullata» nella barra di stato); dopo la correzione si esporta di nuovo.

## Passo dopo passo {#ci-howto}

### Se voglio mettere il CI aziendale a disposizione di tutti i collaboratori, procedo così {#ci-howto-company}

1. Aprire un documento di esempio con i colori aziendali (come stili colore), gli stili di paragrafo, il logo e il formato pagina e selezionare il logo.
2. **Layout > CI > Editor CI …**, **Riprendi dal documento attuale …**, spuntare tutto, **Selezione come logo** con il nome «Logo principale a colori», **Applica**.
3. Nella scheda **Generale** inserire il nome e il livello **Cliente**; se necessario disattivare **Colori esterni al CI consentiti** e **Caratteri esterni al CI consentiti**.
4. Nelle schede bloccare gli elementi vincolanti (logo, colori aziendali, stile del titolo, note legali) con il segno di spunta **Blocco**.
5. **Genera coppia di chiavi …** (una sola volta), poi **Salva firmato …** nella cartella CI globale, ad esempio `\\server\ci\Muster AG.vci`.
6. L'IT inserisce `GlobalCiFolder`, `GlobalCiFolderHasPriority = 1`, `TrustedCiKeys` (la chiave pubblica del passo 5) e, se si desidera, `RequireSignedCi = 1` (vedere [Cartella CI globale](#ci-global-folder)).

### Se voglio creare un progetto con il CI cliente, procedo così {#ci-howto-project}

1. **File > Nuovo progetto …**, inserire nome (ad es. «Herbstaktion 2027») e posizione, in **CI cliente** scegliere il pacchetto del cliente, **Crea**.
2. La finestra mobile **Progetto/CI** si apre con il progetto.
3. **Nuovo documento** nella finestra mobile (oppure **File > Nuovo**): il documento ha subito gli stili, i colori e il formato pagina del cliente.
4. Salvare: TANGENTA propone la cartella **Dokumente** del progetto.

### Se una pubblicazione deve discostarsi dal CI, procedo così {#ci-howto-publication}

1. **Layout > CI > Editor CI …**, **Nuovo**; nella scheda **Generale** il nome (ad es. «Biglietto da visita») e **CI superiore** > **Scegli …** il CI del progetto nella cartella `CI` del progetto. Il livello diventa **Pubblicazione**.
2. Nella scheda **Pagina** **Nuovo …** > **Pagina e gabbia tipografica** con 85 × 55 mm; modificare un elemento ereditato con **Ridefinisci**, aggiungerne uno nuovo con **Nuovo …**. Gli elementi bloccati del cliente non si possono ridefinire.
3. **Salva con nome …** nella cartella `CI` del progetto.
4. Nel documento **Layout > CI > Collega CI …**, **Altro file …**, scegliere il nuovo pacchetto, **Collega**.

Se l'intero progetto deve discostarsi (ad esempio un colore autunnale invece del colore d'accento), fare clic su **Editor CI …** nella finestra mobile: apre il CI a cui è collegato il documento oppure il CI del progetto. Lì si ridefinisce il colore d'accento e si salva.

### Se voglio modificare il CI e aggiornare i documenti, procedo così {#ci-howto-update}

1. **Layout > CI > Editor CI …**, **Apri …** il pacchetto, modificare, aggiungere o rimuovere elementi.
2. **Salva** o **Salva firmato …**: la versione aumenta di uno.
3. Ogni documento che usa il CI mostra alla successiva apertura **CI aggiornato – applicare?**. Con **Modifiche …** si vede che cosa è nuovo, modificato o rimosso; **Applica** aggiorna il documento.
4. Infine **Layout > CI > Verifica CI …** per vedere se nel documento ci sono ancora colori o caratteri che il CI non consente più.
