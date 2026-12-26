# Passo dopo passo

Alcuni compiti richiedono più comandi nell'ordine giusto: stampare un opuscolo, creare un PDF per la tipografia, pubblicare un documento in più lingue. Questo capitolo accompagna attraverso queste procedure dall'inizio alla fine. Ogni procedura indica l'obiettivo, i passaggi con i comandi di menu esatti e gli errori tipici; le singole impostazioni sono spiegate nelle sezioni collegate.

## Panoramica {#workflows}

| Si vuole … | Procedura |
|---|---|
| stampare un documento con la propria stampante | [Stampare con la propria stampante](#workflow-print) |
| inviare un PDF a una tipografia | [PDF pronto per la stampa per la tipografia](#workflow-print-pdf) |
| distribuire le pagine su fogli più grandi per la stampa | [Imposizione: quale disposizione per quale scopo](#workflow-imposition) |
| stampare un fascicolo cucito o un opuscolo | [Opuscolo con punto metallico](#workflow-booklet) |
| portare otto pagine su un foglio e piegarlo | [Segnatura da 8 pagine](#workflow-signature) |
| stampare biglietti da visita o etichette | [Biglietti da visita ed etichette su un foglio](#workflow-step-repeat) |
| etichettare cartelle o scatoline, ogni etichetta diversa | [Etichettare i dorsi dei raccoglitori](#workflow-label-spines) |
| pubblicare un documento in più lingue | [Documenti multilingue](#workflow-languages) |
| stampare lettere, biglietti o cartellini con nomi diversi | [Stampa unione](#workflow-print-merge) |
| creare un modello per sé o per la ditta | [Creare e condividere un modello](#workflow-template) |
| impaginare un libro, un rapporto o una rivista | [Libri e documenti lunghi](#workflow-book) |
| rimuovere lo sfondo di una foto | [Scontornare un'immagine](#workflow-cutout) |
| trasformare un logo scansionato in vettori | [Vettorizzare un logo o uno schizzo](#workflow-trace) |
| riunire tutti i file per la tipografia o per i colleghi | [Raccogliere i file da consegnare](#workflow-collect) |
| creare immagini per un sito web o per i social media | [Esportare per il web e i social media](#workflow-web) |
| creare in fretta un volantino, senza i tanti strumenti | [Creare un volantino in «Semplice»](#workflow-flyer-simple) |
| rendere più nitide per la stampa le foto troppo piccole | [Aumentare la risoluzione delle immagini per la stampa](#workflow-upscale) |
| mostrare come grafico i numeri di Excel o Calc | [Grafico da una tabella Excel o Calc](#workflow-chart) |

## Stampare con la propria stampante {#workflow-print}

Si vuole stampare un documento con la stampante dell'ufficio o di casa, per intero o solo alcune pagine, su un lato o fronte/retro.

1. Scegliere **File > Stampa …** (`Ctrl+P`). Si apre la finestra di dialogo di stampa; a destra l'anteprima mostra il foglio così come finirà sulla carta.
2. Sotto **Generale** scegliere la **Stampante**. La **Carta** si orienta secondo la pagina: con **Pagina: Adatta orientamento** (predefinito) le pagine orizzontali vanno su carta orizzontale, anche se nello stesso lavoro si alternano formato verticale e orizzontale.
3. Scegliere l'**Intervallo di stampa**: **Tutte le pagine**, la **Pagina corrente**, la **Selezione** oppure **Pagine:** con una voce come `1-3, 5`. Con **Solo dispari** e **Solo pari** si stampa fronte/retro a mano.
4. Impostare le **Copie** e, se la stampante lo permette, **Fronte/retro:** nella scheda **Layout** (**Lato lungo** per le pagine verticali, **Lato corto** per quelle orizzontali).
5. Nella scheda **Colore** scegliere **Colore**, **Scala di grigi** o **Bianco e nero**. La scheda **Problemi** avvisa quando, ad esempio, una pagina è più grande della carta e verrebbe tagliata; un clic mostra il punto nel documento.
6. Fare clic su **Stampa**. **Anteprima di stampa** mostra prima l'anteprima grande, **Applica** ricorda le impostazioni senza stampare.

**Carta e dimensioni della pagina:** per impostazione predefinita TANGENTA stampa nella dimensione reale (100 %), al centro della carta. Se la pagina è più grande della carta, scegliere **Adatta alla carta** (riduce) o una carta più grande sotto **Carta:** (scheda **Layout**). Se di solito si stampa solo la pagina corrente, attivare sotto **Strumenti > Opzioni … > Globale > Stampa** l'opzione **Stampa per impostazione predefinita solo la pagina corrente**. Le impostazioni ricorrenti si salvano in basso come **Stile di stampa**.

**Colori:** TANGENTA passa al driver della stampante i colori del documento (RGB); le regolazioni del colore come la modalità risparmio si impostano sotto **Impostazioni stampante …**. Scala di grigi e bianco e nero li converte TANGENTA stesso. I colori brillanti dello schermo appaiono spesso più opachi sulla carta.

**Etichette e biglietti piegati:** se sotto **Strumenti > Opzioni … > Documento > Etichetta** è scelto un foglio di etichette, ogni pagina va sull'etichetta successiva. Un layout sotto **Documento > Layout** (**Libro**, **Opuscolo**, **Biglietto a tenda**, **Piega laterale**, **Piega superiore**, **Piega parallela**) distribuisce più pagine su un foglio. Vedere [Etichette](12-dateien.md#labels).

Per saperne di più: [Stampa](12-dateien.md#dlg-print).

## PDF pronto per la stampa per la tipografia {#workflow-print-pdf}

Si vuole far stampare professionalmente un manifesto, un volantino o un calendario. Le tipografie chiedono di solito un PDF nel **formato finito più abbondanza**: ciò che deve arrivare fino al bordo viene stampato qualche millimetro più grande tutt'intorno e poi rifilato. Così sul bordo non resta alcun filo bianco.

**Preparare il documento**

1. Creare il documento direttamente nel **formato finito** (ad esempio A4 o 85 x 55 mm), con **File > Nuovo** oppure nella barra delle proprietà quando nessun oggetto è selezionato.
2. Chiedere alla tipografia l'**abbondanza** (spesso 2 o 3 mm). Inserirla sotto **Strumenti > Opzioni … > Documento > Dimensioni pagina** in **Abbondanza:** e attivare **Mostra l'area di abbondanza**: una linea rossa tratteggiata mostra ora fin dove immagini e aree devono sporgere oltre il bordo della pagina.
3. Trascinare le immagini di sfondo e le aree colorate che devono arrivare fino al bordo **fino alla linea tratteggiata**. I testi e i loghi importanti, invece, restano a qualche millimetro dal bordo della pagina.
4. Controllare le immagini: in stampa richiedono circa 300 dpi nella dimensione stampata. Un'immagine ingrandita molto diventa sfocata. Per le immagini troppo piccole aumentare la risoluzione con [Aumentare la risoluzione delle immagini per la stampa](#workflow-upscale).

**Scrivere il PDF**

Ci sono due modi; chiedere alla tipografia che cosa richiede.

- **Formato finito + abbondanza** (imposizione; in CMYK o come PDF/X se richiesto):
    1. Aprire **File > Imposizione …** e sotto **Disposizione:** scegliere **Prepara per la stampa (formato finito + abbondanza)**.
    2. Impostare **Abbondanza:** (proposta 2 mm) e lasciare **Dimensione:** su **Dimensione originale (100 %)** se il documento è stato creato nel formato finito.
    3. Lasciare attivo **Completa l’abbondanza mancante (rifletti il bordo pagina)**: dove un'immagine o un'area termina esattamente al bordo della pagina, TANGENTA riflette il margine più esterno nell'abbondanza.
    4. **Salva come PDF …**; il nome proposto è «… – pronto-per-la-stampa.pdf». Ogni pagina diventa un foglio PDF a sé con formato finito (TrimBox) e abbondanza (BleedBox), senza segni di taglio. Se la tipografia richiede CMYK o PDF/X, nella finestra di salvataggio scegliere **Prestampa** o **PDF/X-3** sotto **Predef. PDF:**; **Impostazioni …** apre le altre impostazioni PDF.
- **CMYK o PDF/X** (se la tipografia lo richiede espressamente):
    1. **File > Condividi come PDF …**, sotto **Predef. PDF:** scegliere **Prestampa**, **PDF/X-1a** o **PDF/X-3** e aprire **Impostazioni …**.
    2. Scheda **Prestampa**: attivare **Limite abbondanza:** e inserire l'abbondanza; **Segni di taglio** e gli altri **Segni di stampa** solo se la tipografia li vuole.
    3. Scheda **Colore**: **Esporta colori come:** **CMYK**.
    4. Scheda **Oggetti**: lasciare attivo **Incorpora font nel documento** (oppure **Esporta tutto il testo come curve**, se la tipografia non vuole font).
    5. Ultima scheda (**Nessun problema** o **Problemi**): la verifica preliminare segnala ad esempio immagini sotto i 150 dpi, linee sottilissime sotto 0,1 mm, la conversione da RGB a CMYK o la mancanza di Ghostscript. Correggere ciò che si può correggere e fare clic su **OK**.

> **Attenzione:** CMYK, PDF/X, segnalibri e password richiedono Ghostscript. Se manca, TANGENTA scrive comunque il PDF, ma senza queste parti; la verifica preliminare lo segnala in anticipo.

**Controllare prima dell'invio**

- Aprire il PDF in un programma PDF e controllare ogni pagina: le immagini arrivano fino all'abbondanza? Nulla di importante è troppo vicino al bordo?
- Numero e ordine delle pagine sono corretti? Le tipografie vogliono pagine singole, non un opuscolo già imposto, salvo accordi diversi.
- Se in seguito servirà di nuovo il file aperto o se qualcun altro ci lavorerà, riunire tutto in una cartella con [Raccogliere i file da consegnare](#workflow-collect).

Per saperne di più: [Preparare per la stampa](12-dateien.md#print-ready), [PDF](12-dateien.md#dlg-pdf).

## Imposizione: quale disposizione per quale scopo {#workflow-imposition}

Imporre significa distribuire le pagine su fogli di stampa più grandi in modo che dopo stampa, piegatura e taglio si ottenga il prodotto desiderato. Tutto avviene in **File > Imposizione …**; il documento stesso resta invariato.

| Disposizione | Scopo | Procedura |
|---|---|---|
| **Prepara per la stampa (formato finito + abbondanza)** | PDF per la tipografia, ogni pagina singolarmente | [PDF pronto per la stampa](#workflow-print-pdf) |
| **Opuscolo – punto metallico (2 pagine per facciata del foglio)** | opuscolo, brochure, programma: inserire i fogli uno nell'altro, piegarli a metà e cucirli | [Opuscolo](#workflow-booklet) |
| **Segnatura da 8 pagine – piega a croce (4 pagine per facciata del foglio)** | piccoli formati (A6 da A4, A5 da A3): un foglio viene piegato due volte | [Segnatura](#workflow-signature) |
| **Più pose (pagine in sequenza)** | più pagine diverse su un foglio, ad es. quattro biglietti A6 su A4 | scegliere colonne e righe, stampare, tagliare |
| **Ripeti la posa (ad es. biglietti da visita)** | la stessa pagina tante volte quante ne stanno su un foglio | [Biglietti da visita](#workflow-step-repeat) |
| **Pagine singole (con abbondanza e segni)** | ogni pagina su un foglio più grande con segni di taglio, da tagliare da sé | scegliere una carta più grande della pagina |

Per ogni disposizione vale:

1. **Carta:** il formato del foglio nella stampante (ad esempio **A4** o **SRA3**). Verticale o orizzontale lo sceglie TANGENTA.
2. **Pagine:** da … **a** … – quali pagine del documento.
3. **Dimensione:** **Dimensione originale (100 %)**, **Adatta alla carta**, un formato di destinazione come **A A5 (148 x 210 mm)** oppure **Personalizzato**. Se le pagine non ci stanno, TANGENTA offre un pulsante per ridurle.
4. L'anteprima a destra mostra ogni foglio; **Indietro** e **Avanti** (oppure `Page Up`/`Page Down`) sfogliano i fogli, nelle disposizioni fronte/retro con fronte e retro. Sotto è indicato quanti fogli risultano e come lavorarli in seguito.
5. **Stampa …** invia i fogli alla stampante, **Salva come PDF …** li scrive in un file.

> **Suggerimento:** Stampare un foglio di prova su carta normale, piegarlo e controllare ordine e posizione prima di stampare l'intera tiratura.

Per saperne di più: [Imposizione](12-dateien.md#dlg-imposition).

## Opuscolo con punto metallico {#workflow-booklet}

Si vuole stampare un opuscolo cucito, ad esempio un programma A5 su carta A4: quattro pagine su ogni foglio, i fogli inseriti uno nell'altro, piegati a metà e cuciti.

1. **Numero di pagine:** un opuscolo ha sempre un multiplo di 4 pagine (4, 8, 12 …), perché ogni foglio porta quattro pagine. Se mancano pagine, TANGENTA aggiunge pagine vuote alla fine; meglio decidere da sé dove devono trovarsi le pagine vuote (ad esempio all'interno della copertina).
2. **Formato:** creare le pagine nel formato finito, qui A5. Anche un documento A4 già pronto si può ridurre (passaggio 5). Con la [Vista libro](11-seiten-ebenen.md#book-view) si vedono le doppie pagine come nell'opuscolo finito.
3. Aprire **File > Imposizione …** e sotto **Disposizione:** scegliere **Opuscolo – punto metallico (2 pagine per facciata del foglio)**.
4. **Carta:** **A4 (210 x 297 mm)**. TANGENTA colloca le due pagine A5 una accanto all'altra su A4 orizzontale.
5. **Dimensione:** **Dimensione originale (100 %)** per pagine A5; per pagine A4 scegliere **A A5 (148 x 210 mm)**.
6. **Capovolgimento fronte/retro:** **sul lato corto** – così una stampante capovolge un A4 orizzontale nella stampa fronte/retro. In stampa, TANGENTA imposta la stampante di conseguenza.
7. **Scorrimento:** negli opuscoli spessi (molti fogli o carta pesante) i fogli interni sporgono verso l'esterno dopo la piegatura. Uno scorrimento di qualche decimo di millimetro sposta le pagine dei fogli interni verso il dorso. Negli opuscoli sottili resta a 0.
8. Nell'anteprima controllare fronte e retro di ogni foglio. Sotto l'anteprima compare ad esempio «2 fogli fronte/retro» con le istruzioni per raccogliere i fogli.
9. **Stampa …** (fronte/retro) oppure **Salva come PDF …**.
10. Dopo la stampa **inserire i fogli uno nell'altro nell'ordine di stampa**, piegarli a metà e cucirli nella piega.

> **Attenzione:** Se la stampante non stampa fronte/retro, salvare i fogli come PDF. Nel PDF ogni fronte è seguito dal suo retro; da un programma PDF stampare prima le pagine dispari, reinserire la pila capovolta e stampare le pagine pari. Provare il capovolgimento con un foglio.

> **Suggerimento:** A una tipografia non si invia un opuscolo già imposto, ma un [PDF pronto per la stampa](#workflow-print-pdf) con pagine singole; l'imposizione la fa la tipografia.

## Segnatura da 8 pagine {#workflow-signature}

Si vogliono stampare pagine piccole in modo economico, ad esempio un libretto A6 su A4 o un opuscolo A5 su A3: un foglio porta quattro pagine su ogni lato e viene piegato due volte (piega a croce).

1. Creare il documento nel formato finito; il numero di pagine è un multiplo di 8 (TANGENTA aggiunge le pagine mancanti vuote).
2. **File > Imposizione …**, **Disposizione:** **Segnatura da 8 pagine – piega a croce (4 pagine per facciata del foglio)**, **Carta:** ad esempio **A4 (210 x 297 mm)** per pagine A6.
3. **Segnature:** **inserite (punto metallico)** se più segnature vengono inserite una nell'altra e cucite, oppure **in sequenza (brossura fresata)** se vengono impilate e rilegate.
4. **Spaziatura:** nella segnatura è la rifilatura di testa, che viene tagliata via dopo la piegatura.
5. **Capovolgimento fronte/retro:** come la stampante gira il foglio; **Scorrimento** come per l'opuscolo.
6. **Stampa …** oppure **Salva come PDF …**.
7. Piegare ogni foglio prima trasversalmente (teste una sull'altra), poi longitudinalmente. A seconda della scelta, inserire più segnature una nell'altra e cucirle oppure impilarle in ordine e rilegarle, quindi rifilarle in testa e sul davanti.

> **Attenzione:** Alcune pagine sono capovolte sul foglio; è giusto così. Non modificare la rotazione, ma controllare l'ordine su un foglio di prova piegato.

## Biglietti da visita ed etichette su un foglio {#workflow-step-repeat}

Si vuole stampare più volte su un foglio un biglietto da visita, un cartellino con il nome o un'etichetta.

**Su carta normale o cartoncino, poi tagliare**

1. Creare il documento nel formato finito, ad esempio 85 x 55 mm. Per il retro creare una seconda pagina.
2. **File > Imposizione …**, **Disposizione:** **Ripeti la posa (ad es. biglietti da visita)**.
3. **Carta:** ad esempio **A4 (210 x 297 mm)** o **SRA3**. **Colonne / righe:** su **auto** TANGENTA fa entrare il maggior numero possibile di biglietti; altrimenti inserire il numero da sé.
4. **Spaziatura:** tra i biglietti; **Abbondanza:** se il biglietto è colorato fino al bordo.
5. **Segni:** i **Segni di taglio** mostrano dove tagliare.
6. Ogni pagina riempie un foglio a sé: il foglio 1 è il fronte, il foglio 2 il retro. Stampare il retro sul retro dello stesso foglio e controllare prima la posizione con una stampa di prova in controluce.
7. **Stampa …** oppure **Salva come PDF …**, poi tagliare lungo i segni di taglio.

**Su un foglio di etichette**

1. Sotto **Strumenti > Opzioni … > Documento > Etichetta** scegliere **Etichette** e cercare il proprio foglio nell'albero **Tipi di etichette**, ad esempio con il numero stampato sulla confezione («L7160») o con la dimensione («70 x 37»). Se manca, inserire le misure con **Personalizza etichetta …** e salvarle come etichetta personalizzata. Con **OK** le pagine diventano grandi come un'etichetta.
2. Impaginare una pagina per ogni etichetta. Se tutte le etichette devono essere uguali, impostare sotto **Durante la stampa** **Ogni pagina:** su **riempie tutto il foglio**; altrimenti ogni pagina dà un'etichetta.
3. Se il foglio è già iniziato, indicare sotto **Inizia dall'etichetta n.:** la prima etichetta libera.
4. **File > Stampa …**: ogni pagina va sulla propria etichetta. Come file: **File > Esporta …** come PDF, **Fogli di etichette (per la stampa)**.
Per gli indirizzi di una tabella: [Stampa unione](12-dateien.md#dlg-print-merge); ogni record va sull'etichetta successiva. Il modo più semplice è **File > Nuove etichette …** (in «Semplice» e «Avanzato»): scegliere lo scopo **Indirizzi**, poi **Importa …** nella scheda o nella finestra mobile **Etichette** oppure sotto **Strumenti > Etichette > Importa elenco …**; nella finestra di dialogo si controllano le intestazioni delle colonne, le colonne compaiono come segnaposto nell'etichetta, vedere [Etichette](21-einfach.md#simple-labels).

> **Attenzione:** Stampare prima su carta normale e appoggiarla in controluce su un foglio di etichette. Se la stampante stampa spostato, correggere **Margine sinistro** e **Margine superiore** sotto **Personalizza etichetta …**. Per la stampa di prova attivare **Stampa anche i bordi delle etichette**.

Per saperne di più: [Etichette](12-dateien.md#labels), [Imposizione](12-dateien.md#dlg-imposition).

## Etichettare i dorsi dei raccoglitori {#workflow-label-spines}

Si vogliono etichettare dieci dorsi di raccoglitori: ognuno ha un titolo diverso, uno un colore diverso, tutti lo stesso anno. In «Semplice» si procede etichetta per etichetta nella scheda **Etichette**; nelle altre prospettive vale lo stesso nella finestra mobile **Etichette**.

1. **Creare le etichette:** scegliere **File > Nuove etichette …**, lo scopo **Dorsi di raccoglitori**, il foglio (numero della confezione nel campo di ricerca) e **Crea**. Sotto **3 Progettazione** **Vale per** è già su **Solo questa**.
2. **Scrivere l'etichetta 1:** digitare sull'etichetta «Fatture» e «2027». L'elenco nella scheda **Etichette** si riempie da solo.
3. **Cambiare qualcosa per tutte:** per l'anno scegliere in **Vale per** l'opzione **Tutte**, così vale per tutti i raccoglitori. Poi scegliere di nuovo **Solo questa**.
4. **Altre etichette:** premere `Ctrl+Invio` (o l'icona **Nuova etichetta** sopra la tabella) e digitare «Ricevute» sopra il testo evidenziato. Così via fino all'etichetta 10. Più titoli in una volta si incollano nell'elenco con `Ctrl+V`.
5. **Rendere diversa un'etichetta:** scorrere con **‹ ›** sopra l'elenco (o con un clic nel foglio) fino a «Imposte», scegliere il rosso e digitare «2026». L'etichetta ha poi un punto nel foglio; **Come le altre** annulla il colore proprio; l'anno digitato fa parte dei dati dell'elenco e vi resta (se serve, modificarlo nell'elenco).
6. **Foglio già iniziato:** sotto **4 Stampa** fare clic sulla matita accanto a **Posizioni usate**. Il pulsante resta blu e premuto, e compare una barra info blu: cliccare le posizioni già occupate da etichette e chiudere con **Fatto**. Poi compare quante posizioni sono già usate, ad esempio «Posizioni usate: 2».
7. **Stampare:** prima **Stampa di prova** su carta normale, poi **Stampa …**. Con dieci etichette e 7 per foglio si ottengono 2 fogli (7 e 3 etichette); il resto resta libero.

> **Suggerimento:** Se altre etichette hanno un colore proprio e con **Tutte** si cambia il colore, mantengono il proprio e TANGENTA le indica sotto la sezione **3 Progettazione**; l'etichetta da cui si modifica segue il nuovo colore. **Modifica anche lì** applica il nuovo colore anche a quella.

Per saperne di più: [Etichette in «Semplice»](21-einfach.md#simple-labels), [Sezione 3 «Progettazione»](21-einfach.md#simple-labels-strip), [Etichette](12-dateien.md#labels).

## Documenti multilingue {#workflow-languages}

Si vuole pubblicare un opuscolo, un menu o un manuale in più lingue, con un layout comune e un PDF per ogni lingua.

1. **Completare l'originale:** impaginare prima completamente il documento nella lingua originale. Gli stili di paragrafo e le cornici di testo collegate aiutano, perché i testi tradotti sono spesso più lunghi.
2. **Aggiungere una lingua:** **Layout > Lingue > Nuova lingua …**. La prima volta scegliere sotto **Lingua del documento:** la lingua dell'originale, poi sotto **Nuova lingua:** la lingua di destinazione.
3. **Far tradurre:** con **Traduci subito tutte le pagine con l’IA** TANGENTA traduce subito tutte le pagine; serve un accesso IA sotto **Strumenti > Opzioni … > Globale > IA**. Senza segno di spunta vengono create copie dell'originale, che si traducono da sé oppure in seguito con **Traduci pagina** o **Traduci tutte le pagine** (nella barra delle lingue sopra il righello oppure sotto **Layout > Lingue**).
4. **Controllare:** passare da una lingua all'altra con le schede della barra delle lingue. Un punto verde significa tradotta, grigio non ancora tradotta, arancione non aggiornata. **Lingue affiancate** mostra originale e traduzione uno accanto all'altra. Fare attenzione a cornici di testo traboccanti, sillabazione e a capo; correggere direttamente sulla pagina della rispettiva lingua.
5. **Modifiche successive:** se in seguito si modifica l'originale, la traduzione viene contrassegnata come non aggiornata e i punti modificati sono incorniciati. **Traduci le modifiche** riprende solo questi punti; le proprie correzioni nella traduzione restano.
6. **Output:** nei documenti multilingue **File > Condividi come PDF …** chiede: **Tutte le lingue (un PDF ciascuna)** scrive ad esempio `brochure-de-CH.pdf` e `brochure-en-US.pdf`, **Solo …** solo la lingua mostrata. Stampa ed esportazione usano la lingua mostrata.

> **Attenzione:** Le pagine nuove, eliminate e spostate valgono per tutte le lingue, così come la pagina master e le dimensioni della pagina. Per questo creare la struttura definitiva delle pagine prima di tradurre.

> **Suggerimento:** Far rileggere la traduzione dell'IA da qualcuno che conosce bene la lingua, soprattutto per testi pubblicitari e termini tecnici.

Per saperne di più: [Documenti multilingue](11-seiten-ebenen.md#languages).

## Stampa unione {#workflow-print-merge}

Si vuole stampare più volte lo stesso documento con dati variabili, ad esempio inviti con il nome, cartellini con il nome o buoni numerati.

1. **Preparare i dati:** creare una tabella in un foglio di calcolo: nella prima riga i nomi dei campi (ad esempio Nome, Cognome, Ditta), sotto un record per riga. Salvarla come **file CSV**.
2. **Inserire i segnaposto:** scrivere nei testi del documento i nomi dei campi tra parentesi graffe, ad esempio «Gentile {Nome} {Cognome}». La grafia deve corrispondere esattamente alla prima riga della tabella.
3. Aprire **File > Stampa unione …** e scegliere **Apri tabella dati …**.
4. **Controllare:** la finestra di dialogo elenca i segnaposto del documento e segnala quelli per cui non esiste una colonna. Con **Anteprima record:** o con un clic nella tabella si vede un record sull'area di disegno; fare attenzione ai nomi lunghi che non stanno nella cornice. **Mostra segnaposto** mostra di nuovo i campi.
5. **Selezione:** sotto **Record:** si può limitare l'output, ad esempio «1-3, 7»; vuoto significa tutti.
6. **Output:** **Salva come PDF …** scrive tutti i record in un PDF (ogni record con tutte le pagine), **Stampa …** li invia alla stampante.

> **Attenzione:** La stampa unione emette ogni pagina su un foglio a sé. Per più cartellini con il nome o indirizzi su un foglio scegliere prima sotto **Documento > Etichetta** il [foglio di etichette](12-dateien.md#labels): allora ogni record va sull'etichetta successiva.

Per saperne di più: [Stampa unione](12-dateien.md#dlg-print-merge).

## Creare e condividere un modello {#workflow-template}

Si vuole riutilizzare sempre di nuovo una carta intestata, un volantino o una fattura, per sé o per tutti nella ditta.

1. **Impaginare:** creare il documento così come deve iniziare ogni nuovo documento: dimensioni della pagina, pagina master (logo, piè di pagina), stili, testi segnaposto.
2. **Campi data:** dove deve comparire la data attuale, scrivere campi tra parentesi quadre, ad esempio «Berna, [D] [MMM] [YYYY]». All'apertura del modello TANGENTA inserisce la data odierna.
3. **Salvare:** **File > Salva come modello …** propone la propria cartella dei modelli. Se si mette il modello in una sottocartella, compare nella finestra di dialogo dei modelli sotto questa categoria (ad esempio «Lettere»). TANGENTA salva insieme un'immagine di anteprima della prima pagina; il documento aperto mantiene il suo nome.
4. **Provare:** **File > Nuovo da modello …** apre la finestra di dialogo dei modelli. Un doppio clic crea un nuovo documento senza titolo; il modello resta invariato.
5. **Per tutti nella ditta:** copiare il file `.vte` nella **cartella globale dei modelli** (cartella sotto **Strumenti > Opzioni … > Globale > Modelli**, su Windows predefinita `C:\ProgramData\Tangenta\Vorlagen`; lì possono scrivere solo gli amministratori). Se il proprio account può scrivere lì, la finestra di dialogo di salvataggio di **Salva come modello …** indica la cartella nel suo titolo e si salva direttamente al suo interno. L'IT può invece impostare una cartella di rete per tutti i computer, vedere [Cartelle dei modelli](12-dateien.md#template-folders).
6. **Lingue:** nella cartella globale ci sono cartelle per lingua per i modelli forniti (`de`, `en`, `fr`, `it`); una sottocartella al loro interno compare solo con questa lingua dell'interfaccia. Una cartella di categoria direttamente nella cartella dei modelli compare con tutte le lingue.
7. **Modificare:** creare un documento dal modello, adattarlo e salvarlo con **Salva come modello …** con lo stesso nome.

> **Attenzione:** Un documento creato da un modello è un nuovo documento. **File > Salva** chiede quindi un nome e scrive un normale file `.vek`; il modello stesso cambia solo con **Salva come modello …**.

Per saperne di più: [Modelli](12-dateien.md#templates).

## Libri e documenti lunghi {#workflow-book}

Si vuole impaginare un rapporto, una rivista o un libro con molte pagine, con numeri di pagina, intestazioni e indice.

1. **Creare:** **File > Nuovo** con la finestra di dialogo «Crea nuovo documento» (se necessario attivare sotto **Strumenti > Opzioni … > Area di lavoro > Generale** «Mostra la finestra di dialogo 'Nuovo documento'»): formato pagina, **Numero di pagine:** e **Visualizzazione pagine:** **Vista libro (libro, opuscolo)**. Per un opuscolo cucito scegliere un numero di pagine divisibile per 4.
2. **Stili:** nella finestra mobile **Stili** (**Finestra > Finestre mobili > Stili**) creare stili di paragrafo, ad esempio «Titolo 1», «Titolo 2» e «Testo corrente». Chi usa gli stili modifica in seguito l'intera impaginazione in un solo punto.
3. **Pagina master:** ciò che deve comparire su ogni pagina (intestazione, logo, cornice) va collocato sulla pagina e spostato sulla pagina master con **Disponi > Sposta nella pagina master**.
4. **Numeri di pagina:** **Layout > Inserisci numero di pagina > Su tutte le pagine** inserisce un numero di pagina progressivo. Una testatina (il titolo del capitolo corrente) si inserisce con **Testo > Inserisci** come variabile sulla pagina master.
5. **Testo corrente:** i testi lunghi scorrono di pagina in pagina attraverso cornici di testo paragrafo collegate (vedere [Collegare cornici di testo paragrafo](06-text.md)); una **griglia delle linee di base** mantiene alla stessa altezza le righe di colonne vicine.
6. **Indice:** sulla pagina desiderata **Layout > Indice …**, spuntare gli stili di paragrafo dei titoli e scegliere i livelli. I numeri di pagina restano aggiornati da soli; dopo aver modificato i titoli, **Layout > Aggiorna indici** recupera i nuovi testi.
7. **Riferimenti:** «vedere pagina 12» si inserisce con **Testo > Inserisci > Riferimento incrociato …**; il numero di pagina segue la destinazione.
8. **Controllare:** **Visualizza > Vista libro** mostra le doppie pagine come nel libro stampato, il [controllo ortografico](06-text.md#dlg-spell) verifica l'intero documento.
9. **Output:** come [PDF pronto per la stampa](#workflow-print-pdf) per la tipografia oppure in proprio come [opuscolo](#workflow-booklet).

> **Suggerimento:** Nella vista libro gli oggetti possono estendersi oltre la piega (il centro), ad esempio un'immagine su due pagine. Per il testo che attraversa la piega, lasciare un piccolo spazio al centro.

Per saperne di più: [Vista libro](11-seiten-ebenen.md#book-view), [Variabili di testo](11-seiten-ebenen.md#text-variables), [Indice](11-seiten-ebenen.md#toc), [Stili](06-text.md#docker-styles).

## Scontornare un'immagine {#workflow-cutout}

Si vuole staccare una persona o un oggetto da una foto in modo che lo sfondo scompaia, ad esempio per un volantino.

1. Selezionare l'immagine e aprire **Bitmap > Assistente di scontorno …**.
2. **Con l'IA:** in alto scegliere il **Metodo** (**Locale, al pixel (offline)** sul proprio computer oppure tramite OpenAI) e fare clic su **Scontorna con IA**. Al primo scontorno locale TANGENTA scarica il modello una sola volta.
3. **Controllare:** sotto **Sfondo** passare da uno sfondo chiaro a uno scuro e ingrandire i bordi. Capelli e bordi sottili mostrano meglio gli errori su **Nero** e **Bianco**.
4. **Ritoccare:** se manca qualcosa o è rimasto dello sfondo, dipingere con **Disegna bordo** una fascia sopra il bordo, togliere il superfluo con la **Gomma** e riempire di nuovo con **Riempimento**. Senza IA si procede allo stesso modo: fascia sopra tutto il bordo, riempire l'interno, **Anteprima**.
5. **Bordi:** **Rimuovi alone di colore** contro i resti del vecchio sfondo nei capelli, **Sposta bordo** contro gli aloni chiari o scuri.
6. **Risultato:** **Ritaglio** sostituisce l'immagine con il soggetto, **Ritaglio e immagine originale** colloca il soggetto sopra la foto invariata. **OK**.

> **Attenzione:** Se il bordo disegnato ha un'apertura, **Riempimento** riempie quasi tutta l'immagine. Annullare il passaggio (`Ctrl+Z`), chiudere l'apertura e riempire di nuovo.

Per saperne di più: [Assistente di scontorno](08-bitmaps.md#dlg-cutout-assistant).

## Vettorizzare un logo o uno schizzo {#workflow-trace}

Si ha un logo solo come immagine (scansione, foto, piccolo file PNG) o uno schizzo a mano e se ne vogliono ricavare vettori, che si possono ingrandire e modificare a piacere.

1. **Importare l'immagine** (**File > Importa …**) e selezionarla. Più la scansione è grande e pulita, migliore è il risultato; un foglio scansionato storto si raddrizza prima con **Bitmap > Raddrizza immagine …**.
2. **Aree (logo):** **Bitmap > Ricalco contorno > Logo …** (per i dettagli fini **Logo dettagliato …**). Nella finestra di dialogo **SuperTrace**:
    - Attivare **Rimuovi sfondo**, in modo che lo sfondo bianco non diventi un'area.
    - Con **Dettaglio** e **Levigatura** trovare l'equilibrio tra preciso e calmo; nella scheda **Colori** impostare il **Numero di colori** sui colori del logo e **Unisci** i colori simili.
    - **Raggruppa oggetti per colore** aiuta a ricolorare in seguito.
    - **OK** crea le curve come gruppo.
3. **Linee (schizzo, piano, firma):** **Bitmap > Vettorizzazione linea centrale …** trasforma i tratti in linee aperte con lo spessore del tratto misurato; nella finestra di dialogo **SuperTrace** c'è per questo anche il **Tipo di ricalco** **Linea centrale (tratti)**.
4. **Rapido, senza finestra di dialogo:** **Bitmap > Ricalco rapido** usa la preimpostazione di **Strumenti > Opzioni … > Area di lavoro > SuperTrace**.
5. **Rifinire:** spostare il risultato accanto all'originale e confrontare. Le singole curve si modificano con lo strumento [Forma](04-objekte.md); eliminare l'immagine se non serve più (oppure attivare nella finestra di dialogo **Elimina immagine originale**).

> **Suggerimento:** Per plotter da taglio e laser scegliere come **Tipo di ricalco** **Linee di contorno (solo contorni)**.

Per saperne di più: [SuperTrace](08-bitmaps.md#dlg-trace), [Vettorizzazione linea centrale](08-bitmaps.md#trace-centerline).

## Raccogliere i file da consegnare {#workflow-collect}

Si vuole passare un documento a una tipografia, a un'agenzia o a un altro computer, con tutto ciò che ne fa parte.

1. Salvare il documento.
2. Scegliere **File > Raccogli per l’output …** e una cartella di destinazione. TANGENTA vi crea la cartella «‹Nome› – Output».
3. Al suo interno si trovano: una copia del documento (`.vek`), un PDF di tutte le pagine, le cartelle «Caratteri» (tutti i file dei font usati), «Immagini» (le immagini nella loro forma originale), in presenza di pagine collocate «Documenti collegati» e il rapporto «Info-output.txt».
4. Leggere il messaggio finale: indica i font senza file di font e le immagini con risoluzione bassa (sotto i 200 dpi). Sostituire tali immagini, aumentarne la risoluzione con [Aumentare la risoluzione delle immagini per la stampa](#workflow-upscale) o chiarire la cosa con il destinatario.
5. Comprimere la cartella (ad esempio come ZIP) e inviarla.

> **Attenzione:** Verificare la licenza dei font prima di passare ad altri i file dei font. Spesso basta un PDF senza file di font: nel [PDF pronto per la stampa](#workflow-print-pdf) i font sono incorporati.

Per saperne di più: [Raccogli per l'output](12-dateien.md#collect-output).

## Esportare per il web e i social media {#workflow-web}

Si vuole creare una grafica, un post o un banner come immagine per un sito web o per i social media.

1. **Creare il formato:** creare la pagina con le proporzioni richieste dalla piattaforma, ad esempio quadrata per un'immagine di 1080 x 1080 pixel. Nella barra delle proprietà (nulla selezionato) si può scegliere anche **Pixel** sotto **Unità:**.
2. **Impaginare:** tenere i testi importanti un po' lontani dal bordo; alcune piattaforme tagliano i bordi o vi sovrappongono pulsanti.
3. **Esportare:** **File > Esporta …** (`Ctrl+E`), scegliere il tipo di file:
    - **PNG** per grafiche, loghi e testi, anche con **Sfondo trasparente**;
    - **JPEG** per le foto, **Qualità** intorno all'80–90 %;
    - **WebP** per i siti web (piccolo, anche con trasparenza);
    - **SVG** per loghi e icone sui siti web, che devono scalare in modo nitido.
4. Nella finestra di dialogo **Esporta – …** inserire sotto **Larghezza** il numero di pixel richiesto; **Altezza** e **Risoluzione** si adeguano, le proporzioni restano. **Solo oggetti selezionati** esporta solo la selezione, ad esempio un singolo logo.
5. **Modalità colore:** **Colore RGB (24 bit)** per gli schermi.

> **Suggerimento:** Più pagine come piccolo sito web si scrivono con **File > Pubblica sul Web: HTML …**.

> **Suggerimento:** In «Semplice» si fa prima: **Ridimensiona …** trasforma ad esempio un manifesto in un post Instagram (1080 × 1350 px), **File > Scarica … > Immagine PNG** scrive ogni pagina esattamente in questi pixel. Vedere [Ridimensiona](21-einfach.md#simple-resize) e [Scarica](21-einfach.md#simple-download).

Per saperne di più: [Esportare](12-dateien.md#dlg-export).

## Creare un volantino in «Semplice» {#workflow-flyer-simple}

Si vuole creare in fretta un volantino, ad esempio per la festa di un'associazione, e consegnarlo come PDF alla tipografia. Basta la prospettiva «Semplice».

1. **Iniziare:** in alto a destra accanto ai menu fare clic sul pulsante con la prospettiva attuale e scegliere **Semplice**. Se non è aperto alcun documento compare la pagina iniziale; altrimenti la apre il pulsante **Home** nella barra superiore.
2. **Scegliere un modello o un formato:** digitare «volantino» nel campo di ricerca della pagina iniziale. Fare clic su un modello che piace oppure sul formato **Volantino A5** per una pagina vuota. Se TANGENTA chiede come si vuole lavorare, fare clic su **Semplice**.
3. **Portare un modello su una pagina vuota (se si è partiti da una pagina vuota):** aprire a sinistra la scheda **Modelli**, fare clic su un modello e scegliere **Applica a questa pagina**.
4. **Modificare i testi:** fare doppio clic su un testo del modello e digitare il proprio testo. Carattere, dimensione, colore e allineamento si cambiano in alto nella barra contestuale. Un altro testo si inserisce dalla scheda **Testo** oppure con il tasto `T`.
5. **Inserire le foto:** aprire la scheda **Foto**, cercare un soggetto e trascinare la foto su una cornice foto del modello o in un punto libero. Le proprie foto si trascinano da Esplora file sulla pagina oppure si inseriscono con **Inserisci immagine …**. Un doppio clic sulla cornice seleziona la foto al suo interno; spostarla o ingrandirla finché l'inquadratura è giusta.
6. **Decorare (se si vuole):** nella scheda **Elementi** si trovano adesivi come «Nuovo» o «Inaugurazione», icone e sfondi. Un clic li inserisce, il colore si cambia nella barra contestuale.
7. **Controllare l'abbondanza:** fare clic in un punto vuoto accanto alla pagina, in modo che non sia selezionato nulla. La barra contestuale mostra **Abbondanza:**; inserire il valore indicato dalla tipografia (di solito 3 mm). Sfondi e foto che arrivano fino al bordo devono sporgere oltre il bordo della pagina.
8. **Scaricare:** scegliere **File > Scarica …**, poi su **PDF per la tipografia**. Lasciare selezionate **Tutte** le pagine e fare clic su **Scarica**. Salvare il file; TANGENTA propone «Nome – pronto-per-la-stampa.pdf».
9. **Salvare:** salvare il volantino anche con **File > Salva** (`Ctrl+S`) come file `.vek`. Solo così lo si potrà modificare in seguito.

> **Attenzione:** Testi e loghi importanti devono stare a qualche millimetro dal bordo della pagina, altrimenti la tipografia potrebbe tagliarli.

> **Attenzione:** Per la stampa le foto richiedono circa 300 dpi nella dimensione stampata. Le foto troppo piccole si ingrandiscono con [Aumentare la risoluzione delle immagini per la stampa](#workflow-upscale). Molte foto libere richiedono l'attribuzione dell'autore: scrivere la fonte in piccolo sul volantino.

Per saperne di più: [Lavorare in modo semplice](21-einfach.md), [La pagina iniziale](21-einfach.md#simple-start), [Scarica](21-einfach.md#simple-download), [PDF pronto per la stampa per la tipografia](#workflow-print-pdf).

## Aumentare la risoluzione delle immagini per la stampa {#workflow-upscale}

Si vuole far stampare un documento, ma alcune foto hanno troppo pochi pixel per la loro dimensione sulla pagina. In stampa risulterebbero sfocate. Con l'IA si aumenta la risoluzione di tutte le foto troppo piccole in una volta, senza che l'impaginazione cambi.

1. **Trovare le immagini troppo piccole:** scegliere **File > Condividi come PDF …**, sotto **Predef. PDF:** **Prestampa** e fare clic su **Impostazioni …**. L'ultima scheda (**Nessun problema** o **Problemi**) segnala ad esempio «2 bitmap con meno di 150 dpi» e indica la risoluzione più bassa. **File > Raccogli per l’output …** elenca nel rapporto le immagini sotto i 200 dpi. Il quadro preciso lo dà la finestra di dialogo del passaggio successivo.
2. **Aprire la finestra di dialogo:** selezionare una foto qualsiasi del documento e aprire **Bitmap > Aumenta risoluzione con IA …**. In «Semplice» fare clic su **Aumenta risoluzione** nella barra contestuale.
3. **Scegliere l'obiettivo:** lasciare **Per la stampa: 300 dpi**. Per stampe grandi che si guardano da vicino, scegliere **Per stampe grandi: 400 dpi**.
4. **Tutte le immagini troppo piccole:** sotto **Immagini:** scegliere **Tutte le immagini sotto 300 dpi**. La finestra di dialogo indica quante immagini sono (tutte le pagine, pagina master e lingue) e quanto saranno grandi all'incirca i file.
5. **Scegliere la qualità:** con una scheda grafica dedicata è preselezionata **Qualità migliore (foto)**, altrimenti **Veloce**. La riga sotto indica la durata approssimativa. Nell'anteprima a sinistra si vede che cosa fa l'IA con il centro dell'immagine (a sinistra senza, a destra con l'IA).
6. **Avviare:** fare clic su **Aumenta risoluzione**. Se mancano i modelli, scaricarli prima con **Scarica i modelli** (una sola volta). Mentre TANGENTA calcola, una finestra mostra lo stato; **Annulla** lascia tutte le immagini come erano.
7. **Controllare e salvare:** impostare lo zoom al 100 % e controllare le foto, in particolare volti e scritte nell'immagine. Se qualcosa non piace, `Ctrl+Z` annulla tutte le immagini in un solo passaggio. Salvare il documento e scrivere il PDF per la tipografia (vedere [PDF pronto per la stampa per la tipografia](#workflow-print-pdf)); la verifica preliminare non segnala più le immagini.

> **Attenzione:** Se si hanno le foto in una risoluzione migliore (ad esempio l'originale della fotocamera invece di un'immagine ridotta ricevuta per e-mail), inserire prima quelle. L'IA aggiunge dettagli che inventa; una vera foto più grande è sempre migliore.

> **Suggerimento:** Sul processore «Qualità migliore» richiede molto tempo con foto grandi. Calcolare prima con **Veloce** e controllare il risultato; per la maggior parte degli stampati è sufficiente. La scheda grafica si imposta in [Scheda grafica per i modelli IA](09-ki.md#ai-gpu).

Per saperne di più: [Aumenta risoluzione con IA](08-bitmaps.md#dlg-ai-upscale), [PDF](12-dateien.md#dlg-pdf), [Raccogli per l'output](12-dateien.md#collect-output).

## Grafico da una tabella Excel o Calc {#workflow-chart}

Si hanno dei numeri in Microsoft Excel o LibreOffice Calc, ad esempio il fatturato per trimestre, e se ne vuole fare un grafico per un rapporto o un manifesto.

1. **Preparare la tabella:** nella prima riga scrivere i nomi delle serie (ad esempio «2025», «2026») e nella prima colonna le categorie (ad esempio da «Q1» a «Q4»). Nelle celle ci sono solo numeri, senza unità come «CHF».
2. **Copiare:** in Excel o Calc selezionare l'intera tabella insieme alla prima riga e alla prima colonna e copiarla (`Ctrl+C`).
3. **Aprire la finestra di dialogo:** in TANGENTA scegliere **Inserisci > Grafico > Grafico …**. In «Semplice» inserire un tipo dalla scheda **Elementi**, sezione **Grafici**, e poi fare clic su **Modifica dati …** nella barra contestuale.
4. **Scegliere il tipo:** fare clic in alto sul tipo, ad esempio **Grafico a colonne**.
5. **Incollare:** fare clic nella tabella della finestra di dialogo e premere `Ctrl+V` (oppure il pulsante **Prendi la tabella dagli appunti (Excel, LibreOffice Calc)**). L'anteprima mostra subito il grafico. Sotto la tabella è indicato quante categorie e serie sono state riconosciute. Le celle rosse non contengono un numero.
6. **Invece di copiare, leggere un file:** **Importa tabella (CSV, Excel, Calc) …** legge direttamente un file `.xlsx`, `.ods` o `.csv`.
7. **Impostare l'aspetto:** nella scheda **Aspetto** inserire il **Titolo:**, scegliere la **Legenda:** e attivare **Mostra valori**; sotto **Unità:** scegliere ad esempio CHF o %. Nella scheda **Colori e carattere** scegliere la **Serie di colori:**; se è collegato un pacchetto CI, lì si trovano i colori del marchio.
8. **Inserire:** fare clic su **Inserisci** (o **OK**). Spostare e ridimensionare il grafico come qualsiasi oggetto.

> **Attenzione:** Il grafico riprende i numeri, ma non resta collegato al file Excel o Calc. Se i numeri cambiano, fare doppio clic sul grafico e incollare di nuovo la tabella.

> **Attenzione:** I grafici a torta e ad anello mostrano solo la prima serie. Per confrontare più anni usare colonne o barre.

> **Suggerimento:** Se il documento deve aprirsi anche con una versione precedente di TANGENTA (fino alla 0.95) o se si vogliono modellare liberamente singole colonne, alla fine convertire il grafico in forme e testi con **Disponi > Converti in curve** (`Ctrl+Q`).

Per saperne di più: [Grafici](04-objekte.md#charts), [Dati del grafico](04-objekte.md#dlg-chart).

## Altre procedure {#workflow-more}

- **Creare una QR-fattura:** come creare una fattura con sezione pagamento QR svizzera e collegarla a una tabella è descritto in [QR-fattura svizzera](07-effekte.md#dlg-qrbill).
- **CI e progetti:** come creare colori, font e loghi di una ditta come CI e usarli nei documenti è descritto nel capitolo [Progetti CI](17-ci-projekte.md).
