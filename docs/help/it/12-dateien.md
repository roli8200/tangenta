# File, importazione, esportazione e stampa

Questo capitolo descrive quali formati di file TANGENTA legge e scrive e come salvare, esportare, produrre PDF, stampare e imporre i documenti per la stampa.

## Formati di file {#formats}

| Formato | Apri / Importa | Esporta |
|---|---|---|
| VEK (documento TANGENTA) | sì | Salva |
| CDR, CMX | sì | CDR (versione 16/X6 e 13/X3) |
| PDF | sì | sì |
| AI (Adobe Illustrator) | sì | sì |
| SVG | sì | sì |
| EPS, PS | sì (tramite Ghostscript) | EPS |
| DXF | sì | sì |
| PNG, JPEG, TIFF, WebP, BMP, GIF | sì | sì |
| PSD, PCX | sì | sì |
| ICO | sì | sì |
| Dati raw delle fotocamere (NEF, CR2, CR3, ARW, DNG, RAF, ORF …) | sì | |
| HTML | | sì |
| TTF (glifi di font) | | sì |

### Aprire e importare {#import}

- **File > Apri …** (`Ctrl+O`) apre un file come documento separato. I file vettoriali (CDR, CMX, PDF, AI, SVG, EPS, PS, DXF) ricevono un nuovo documento nel loro formato di pagina; ogni pagina del file diventa una pagina del documento. Le immagini si aprono in un nuovo documento A4.
- Se TANGENTA è già in esecuzione, un doppio clic su un file in Esplora risorse lo apre nel programma in esecuzione e porta in primo piano la sua finestra; non ne parte una seconda. Se è aperta una finestra di dialogo, il file viene aperto appena questa è chiusa. Con `tangenta --new-instance` si avvia di proposito un secondo programma.
- **File > Importa …** (`Ctrl+I`) colloca uno o più file nel documento corrente. Un file vettoriale arriva come gruppo sulla pagina corrente. Se ha più pagine (ad esempio un PDF), la finestra di dialogo **Importa pagine** chiede quali: **Tutte le pagine**, **Solo pagina:** oppure **Pagine da:** … **a** …. Una singola pagina arriva sulla pagina corrente, più pagine come nuove pagine dopo di essa; ciò che esiste già resta invariato (vedere [Importa pagine](#dlg-import-pages)).

Se un file TANGENTA contiene lo stesso numero di oggetto più di una volta (ad esempio da uno script che genera file), TANGENTA rende univoci i numeri all'apertura. Riferimenti come testo su tracciato, cloni e connettori puntano allora all'oggetto sulla stessa pagina. Un messaggio indica quanti numeri e riferimenti sono stati corretti; controllare il documento e salvarlo. Il testo su tracciato segue solo un tracciato sulla stessa pagina o sulla pagina master.

I file vettoriali vengono letti come curve e testo modificabili. Se mancano font usati nel file, TANGENTA chiede se sostituirli o convertirli in curve (vedere [Sostituzione dei font all'apertura](06-text.md#dlg-font-match)).

| Formato | Note |
|---|---|
| PDF, AI | TANGENTA legge direttamente i file PDF e i file AI compatibili con PDF; i file AI più vecchi tramite Ghostscript. |
| EPS, PS | vengono convertiti in PDF tramite Ghostscript e poi letti |
| SVG | anche i file di Inkscape |
| DXF | disegni di programmi CAD |
| Immagini | vedere [Bitmap](08-bitmaps.md) |

### Importa pagine {#dlg-import-pages}

Se con **File > Importa …** si importa un file con più pagine (PDF, AI, CDR …), la finestra di dialogo **Importa pagine** chiede: «‹File› ha n pagine. Quali importare?»

| Scelta | Effetto |
|---|---|
| **Tutte le pagine** | ogni pagina del file diventa una nuova pagina dopo quella corrente |
| **Solo pagina:** | una pagina; arriva come gruppo sulla pagina corrente |
| **Pagine da:** … **a** … | un intervallo; più pagine arrivano come nuove pagine dopo quella corrente |

Se il file deve diventare un documento a sé, aprirlo con **File > Apri …** invece di importarlo.

### File CDR e CMX {#cdr}

TANGENTA apre direttamente i file CDR e CMX, senza alcun programma aggiuntivo. Importa curve, riempimenti (compresi riempimenti sfumati e riempimenti a maglia), contorni, trasparenza, contenuti delle cornici (come SuperClip in TANGENTA), testo, livelli e tutte le pagine.

Durante l'esportazione, scegliere come tipo di file tra **CDR – disegno vettoriale (versione 16, X6)** e **CDR – disegno vettoriale (versione 13, X3)**. Vengono scritti curve, riempimenti, contorni, livelli e pagine.

## Colloca pagina {#dlg-place-page}

Con **Inserisci > Colloca pagina …** (anche sotto **Modifica**) si colloca una pagina di questo o di un altro documento TANGENTA come **oggetto collegato** sulla pagina corrente, in modo simile a un file collocato in un programma di impaginazione. L'oggetto mostra la pagina con tutti gli oggetti come vettori e la segue da sé: se si modifica la pagina della fonte, l'oggetto cambia con essa.

1. Scegliere **Questo documento** oppure **Altro file:** e, con **Sfoglia …**, un documento (.vek).
2. Scegliere la pagina nell'elenco con le miniature. Le pagine che mostrerebbero sé stesse (ad esempio la pagina corrente) sono bloccate.
3. **Colloca** posiziona la pagina in dimensioni originali al centro della pagina corrente.

L'oggetto si può spostare, ridimensionare, ruotare e inclinare come qualsiasi altro; il contenuto viene deformato di conseguenza. Nella [Gestione oggetti](11-seiten-ebenen.md#docker-objects) si chiama ad esempio «Pagina 3 da flyer.vek».

**Barra delle proprietà** (oggetto selezionato):

| Elemento | Effetto |
|---|---|
| Fonte | nome del file oppure «Questo documento»; in rosso se la fonte manca (la descrizione comando indica il percorso completo) |
| Elenco delle pagine | mostra un'altra pagina della stessa fonte (un passaggio di annullamento) |
| Ritaglia alla pagina | attivato: la cornice è la pagina della fonte; disattivato: la cornice è il riquadro di delimitazione del contenuto |
| Includi gli oggetti della pagina master | mostra anche gli oggetti della pagina master della fonte (predefinito: attivato) |
| **Modifica fonte** | questo documento: salta alla pagina della fonte; altro file: lo apre in TANGENTA. Un doppio clic sull'oggetto ha lo stesso effetto |
| **Aggiorna** | ricarica il file della fonte |
| **Scollega** | sostituisce l'oggetto con un gruppo di copie modificabili degli oggetti della fonte, nella stessa posizione e con le stesse dimensioni; se il contenuto sporge dalla cornice, un SuperClip lo ritaglia come prima. Un passaggio di annullamento |

Riempimento e contorno dell'oggetto fungono da sfondo e da linea di cornice della pagina collocata; un oggetto nuovo non ne ha.

**Altri file:** viene salvato il percorso relativo al documento (in più quello assoluto come riserva); se si spostano entrambi i file insieme, il collegamento resta valido. TANGENTA sorveglia il file: quando lo si salva (anche da TANGENTA), TANGENTA ricarica la pagina collocata; se il documento non è in primo piano, al più tardi quando si torna ad esso. Il documento memorizza l'ultimo stato visto della fonte. **Se il file manca**, l'oggetto mostra questo stato con un segnale di avviso arancione «File mancante»; la barra di stato lo segnala all'apertura, e così anche la verifica preliminare di **Condividi come PDF**. Se nella fonte manca la pagina, compare una croce rossa.

**Autoriferimento:** una pagina non può mostrare sé stessa, né direttamente né tramite altre pagine o file (A mostra B, B mostra A). TANGENTA lo rifiuta al momento del collocamento; se un tale circolo esiste già in un file, l'oggetto resta vuoto e porta il segnale di avviso «La pagina mostra sé stessa».

**Lingue:** se la pagina della fonte ha versioni linguistiche (vedere [Documenti multilingue](11-seiten-ebenen.md#languages)), l'oggetto mostra la versione nella lingua che il documento sta mostrando o emettendo; se manca, l'originale. Numeri di pagina e variabili di testo sulla pagina della fonte mostrano i valori del proprio documento.

**Output:** PDF, SVG, la stampa e le altre esportazioni emettono la pagina collocata come vettori, il testo resta testo (come nel resto del documento). **Raccogli per l'output** copia anche i documenti collegati.

## Salvare

- **File > Salva** (`Ctrl+S`) salva nel formato TANGENTA `.vek`.
- **File > Salva con nome …** (`Ctrl+Shift+S`) salva con un nuovo nome.

I file TANGENTA (`.vek`) sono archivi ZIP; le immagini inserite vi vengono memorizzate senza modifiche. Sotto **Strumenti > Opzioni > Area di lavoro > Salvataggio** attivare **Crea copia di backup al salvataggio**.

Su Windows si può fare in modo che i file `.vek` si aprano in TANGENTA con un doppio clic sotto **Strumenti > Opzioni > Globale > Filtri > Associa**.

## Modelli {#templates}

> **Procedura:** passo dopo passo in [Creare e condividere un modello](18-ablaeufe.md#workflow-template).

Un modello (estensione **.vte**) è un documento da cui si creano sempre nuovi documenti: carta intestata, un calendario, un volantino con impaginazione fissa. Si comporta come un modello di Word:

- **File > Salva come modello …** memorizza una copia del documento come modello nella **propria cartella dei modelli** (predefinita "TANGENTA-Vorlagen" sotto Documenti), con un'immagine di anteprima della prima pagina. Una sottocartella diventa una categoria nella finestra di dialogo dei modelli. Il documento aperto mantiene il suo nome.
- **File > Nuovo da modello …** (anche nella pagina iniziale) apre la [finestra di dialogo dei modelli](#dlg-templates). Dal modello scelto crea un **nuovo documento senza titolo**; il modello stesso resta invariato. Anche un doppio clic su un file .vte in Esplora risorse produce un nuovo documento.

### La finestra di dialogo dei modelli {#dlg-templates}

La finestra di dialogo **Nuovo da modello** (titolo «Scegli un modello»):

| Elemento | Effetto |
|---|---|
| Categorie a sinistra | **Tutti i modelli**, le categorie (sottocartelle delle cartelle dei modelli, ad es. Volantini, Inviti, Biglietti da visita) e **Modelli personali** |
| **Cerca …** in alto a destra | filtra i modelli in base al testo cercato |
| Tessere | i modelli con immagine di anteprima; i modelli personali sono contrassegnati con «modello personale». Un doppio clic apre il modello come nuovo documento |
| Riga in basso | da quali cartelle provengono i modelli (per tutti gli utenti e personali, come link) e dove si impostano le cartelle (**Strumenti > Opzioni … > Globale > Modelli**) |
| **Sfoglia …** | sceglie un modello (.vte) o un disegno (.vek) da un'altra cartella |
| **Nuovo documento** | apre il modello evidenziato come nuovo documento |

Se non ci sono ancora modelli, un'indicazione spiega come crearne di propri con **File > Salva come modello …**.

### Modelli in più lingue

I modelli forniti sono disponibili in tedesco, inglese, francese e italiano; quali lingue sono installate si sceglie durante l'installazione (vedere [Installazione](01-erste-schritte.md)). Nella cartella dei modelli c'è per questo una sottocartella per lingua con il codice della lingua (`de`, `en`, `fr`, `it`, e allo stesso modo `es`, `pt`, `zh`), che contiene le categorie. La finestra di dialogo dei modelli mostra solo i modelli nella lingua dell'interfaccia; se non esistono, quelli inglesi, altrimenti quelli tedeschi. Le sottocartelle con un altro nome sono normali categorie, quindi i propri modelli compaiono sempre.

Un documento creato da un modello ricorda la lingua del modello: i campi data scrivono mesi e giorni della settimana in questa lingua, la sillabazione la segue (nei documenti senza [versioni linguistiche](11-seiten-ebenen.md#languages) proprie) e la sezione pagamento con ricevuta della [QR-fattura](07-effekte.md#dlg-qrbill) è in questa lingua.

### Cartelle dei modelli {#template-folders}

TANGENTA legge i modelli da due cartelle, entrambe impostate sotto **Strumenti > Opzioni … > Globale > Modelli**:

| Cartella | Predefinita | Contenuto |
|---|---|---|
| **Globale** (per tutti gli utenti) | `C:\ProgramData\Tangenta\Vorlagen` | i modelli forniti (installati dal Setup) e i modelli aziendali dell'IT; solo gli amministratori possono scrivere |
| **Personale** (locale, per utente) | `Documents\TANGENTA-Vorlagen` | i propri modelli |

L'IT può impostare le cartelle anche tramite il registro di sistema o i criteri di gruppo, ad esempio un'unità di rete con i modelli aziendali:

| Chiave | Valore | Significato |
|---|---|---|
| `HKLM\Software\TANGENTA` | `GlobalTemplateFolder` | cartella globale per tutti gli utenti (il Setup scrive il valore predefinito) |
| `HKLM\Software\TANGENTA` | `GlobalTemplateFolderHasPriority` | `1`: questa cartella vale sempre, il campo nelle opzioni è bloccato; `0` (predefinito): la scelta dell'utente ha la precedenza |
| `HKCU\Software\TANGENTA` | `GlobalTemplateFolder` | cartella globale scelta dall'utente (TANGENTA la scrive quando viene modificata nelle opzioni) |
| `HKCU\Software\TANGENTA` | `LocalTemplateFolder` | la cartella dei modelli personale dell'utente |

Ordine per la cartella globale: impostazione dell'IT con priorità, altrimenti la scelta dell'utente (opzioni o HKCU), altrimenti l'impostazione dell'IT senza priorità, altrimenti `C:\ProgramData\Tangenta\Vorlagen`. Un aggiornamento di TANGENTA sostituisce solo i modelli forniti; quelli aggiunti vengono mantenuti.

#### Linux e macOS {#template-folders-linux-mac}

| Sistema | Cartella globale (predefinita) | Impostazione dell'IT |
|---|---|---|
| Linux (.deb, .rpm) | `/usr/share/tangenta/vorlagen` (pacchetto **tangenta-templates**) | file `/etc/tangenta/tangenta.ini` |
| Linux (Flatpak) | `/app/share/tangenta/vorlagen` (incluso nel pacchetto) | lo stesso file `/etc/tangenta/tangenta.ini` del computer |
| macOS | `/Library/Application Support/Tangenta/Vorlagen` (parte "Templates" del pacchetto di installazione) | profilo o file `ch.tangenta.Tangenta.plist` |

Su Linux i pacchetti creano solo la cartella vuota `/etc/tangenta`; **senza** `tangenta.ini` ogni utente può scegliere la cartella globale nelle opzioni. Se l'IT vuole impostarla, crea (come root) questo file:

```ini
# /etc/tangenta/tangenta.ini
[Templates]
GlobalTemplateFolder=/srv/company/tangenta-templates
# 1 (default): this folder always applies, the field in the options is locked
# 0: only a suggestion, the user's choice comes first
GlobalTemplateFolderHasPriority=1
```

- Se `GlobalTemplateFolderHasPriority` manca, vale `1`: chi crea il file stabilisce la cartella. `0` o `false` la trasforma in un semplice suggerimento.
- Se `GlobalTemplateFolder` è vuoto o il file manca, vale la scelta dell'utente o il valore predefinito della tabella.
- Il Flatpak legge il file del computer in sola lettura (all'interno della sandbox in `/run/host/etc/tangenta/tangenta.ini`). La cartella deve essere visibile al Flatpak, cioè trovarsi nella cartella home, sotto `/media` o `/run/media`; altrimenti concedere l'accesso con `flatpak override --filesystem=<folder>:ro ch.tangenta.Tangenta`.
- TANGENTA legge il file quando si aprono le opzioni o la finestra di dialogo dei modelli; non serve riavviare.

Su macOS valgono le stesse chiavi `GlobalTemplateFolder` (testo) e `GlobalTemplateFolderHasPriority` (numero o yes/no, predefinito 1) al livello superiore delle impostazioni per `ch.tangenta.Tangenta`. TANGENTA legge prima un profilo di configurazione distribuito (`/Library/Managed Preferences/ch.tangenta.Tangenta.plist`, MDM), altrimenti `/Library/Preferences/ch.tangenta.Tangenta.plist`, creato ad esempio con:

```sh
sudo defaults write /Library/Preferences/ch.tangenta.Tangenta GlobalTemplateFolder "/Volumes/Company/TANGENTA-Templates"
sudo defaults write /Library/Preferences/ch.tangenta.Tangenta GlobalTemplateFolderHasPriority -int 1
```

Su Linux e macOS TANGENTA memorizza la scelta dell'utente solo nelle proprie impostazioni (nessun registro di sistema).

#### Lavorare con i modelli

- **Salva** chiede un nome la prima volta (suggerimento: il nome del modello) e scrive un documento normale. Il modello stesso resta invariato.
- **Campi data:** scrivere nel modello campi tra parentesi quadre e TANGENTA inserisce la data odierna all'apertura: **[YYYY]** anno (2027), **[YY]** (27), **[YYYY+1]** anno successivo o **[YYYY-1]** anno precedente (ad es. per i biglietti di Capodanno a dicembre), **[MM]** mese (03), **[M]** (3), **[MMM]** nome del mese (marzo), **[DD]** giorno (06), **[D]** (6), **[DDDD]** giorno della settimana (sabato), **[HH]** ora (09), **[H]** (9), **[mm]** minuto, **[ss]** secondo. Maiuscole e minuscole contano (**[MM]** mese, **[mm]** minuto). I nomi dei mesi e dei giorni della settimana sono nella lingua della pagina. Esempio: "Lugano, [D] [MMM] [YYYY]". Nel modello stesso i campi restano come sono.
- Per modificare un modello, crearne un documento, adattarlo e memorizzarlo con **Salva come modello …** con lo stesso nome.

Sotto **Strumenti > Opzioni … > Area di lavoro > Generale**, **All'avvio di TANGENTA: Nuovo documento da modello** avvia subito con la scelta di un modello.

## Esportare {#dlg-export}

> **Procedura:** passo dopo passo in [Esportare per il web e i social media](18-ablaeufe.md#workflow-web).

**File > Esporta …** (`Ctrl+E`) scrive il documento o la selezione in un altro formato.

1. Nella finestra di dialogo dei file scegliere il **tipo di file** e il nome. Se non si digita un'estensione, TANGENTA aggiunge quella del tipo selezionato. TANGENTA memorizza cartella e formato.
2. A seconda del formato segue una finestra di dialogo **Esporta – …** con le impostazioni.
3. Fare clic su **Esporta**.

![Finestra di dialogo Esporta – PNG con risoluzione, larghezza e altezza](img/dlg-export.png)

**Solo oggetti selezionati** esporta solo la selezione (un rettangolo attorno agli oggetti selezionati). Se è selezionato qualcosa, la casella di spunta è già attivata. Sotto viene mostrata la dimensione dell'area in mm.

### Formati vettoriali

| Formato | Note |
|---|---|
| **SVG – Scalable Vector Graphics** | per siti web e altri programmi vettoriali |
| **AI – Adobe Illustrator** | |
| **EPS – Encapsulated PostScript** | Il formato non può rappresentare trasparenza, ombre, sfocatura o lenti. Queste aree vengono inserite insieme a ciò che si trova sotto di esse come immagine esattamente nella loro forma; tutto ciò che è opaco resta vettoriale. La risoluzione si sceglie sotto **Rasterizza le trasparenze a:**. |
| **DXF – AutoCAD** | per CAD, laser e plotter; trasparenza come per EPS |
| **CDR – disegno vettoriale** | versione 16 (X6) o 13 (X3), vedere [CDR](#cdr) |
| **TTF – Font TrueType (selezione come glifo)** | vedere [Esportare come glifo di font](#dlg-export-glyph) |

### Esportare come glifo di font {#dlg-export-glyph}

Con il tipo di file **TTF – Font TrueType (selezione come glifo)** gli oggetti selezionati diventano un glifo di un font, ad esempio un logo o un simbolo che si può poi digitare in qualsiasi programma. Selezionare prima gli oggetti che formano il glifo. Nella finestra di dialogo **Esporta come glifo di font** si indicano:

| Campo | Effetto |
|---|---|
| **Nome font:** | nome del font; un font TANGENTA esistente (lo stesso file) viene ampliato con il glifo |
| **Carattere:** | il tasto o il carattere a cui viene assegnato l'oggetto |
| **Altezza oggetto:** | in unità del font; un em ha 1000 unità, le maiuscole sono alte circa 700 |
| **Bordo inferiore (linea di base = 0):** | quanto sopra (positivo) o sotto (negativo) la linea di base inizia l'oggetto |
| **Spaziatura a sinistra e a destra:** | spazio vuoto accanto al glifo |

### Formati immagine

PNG, JPEG, TIFF, WebP, BMP, GIF, ICO, PSD e PCX:

| Impostazione | Effetto |
|---|---|
| **Risoluzione** | in dpi; la dimensione in pixel risulta dall'area e dalla risoluzione |
| **Larghezza**, **Altezza** | in pixel; modificandole cambia la risoluzione, le proporzioni vengono mantenute |
| **Modalità colore:** | **Colore RGB (24 bit)**, **Scala di grigi (8 bit)** oppure **Bianco e nero (1 bit)** |
| **Sfondo trasparente** | solo per i formati con trasparenza (PNG, TIFF, WebP, GIF, ICO, PSD) |
| **Qualità:** | per JPEG e WebP, 1–100% (predefinito 90%) |

### HTML

**HTML – tutte le pagine** come tipo di file, oppure **File > Pubblica sul Web: HTML …**, scrive tutte le pagine del documento come pagina web.

## PDF {#dlg-pdf}

> **Procedura:** passo dopo passo in [PDF pronto per la stampa per la tipografia](18-ablaeufe.md#workflow-print-pdf).

Un PDF si può creare in due modi:

- **File > Condividi come PDF …**: nella finestra di dialogo di salvataggio scegliere un predefinito sotto **Predef. PDF:**; **Impostazioni …** apre tutte le impostazioni.
- **File > Esporta …** con il tipo di file PDF apre direttamente la finestra di dialogo **Impostazioni PDF**. Se è selezionato qualcosa, l'intervallo di esportazione è impostato su **Selezione**.

I predefiniti integrati sono **Prestampa**, **Web**, **Distribuzione documenti**, **Modifica**, **PDF/X-1a**, **PDF/X-3**, **Archiviazione (CMYK)** e **Archiviazione (RGB)**. Con **+** si salvano le impostazioni attuali come predefinito personalizzato e con **−** si elimina un predefinito personalizzato. TANGENTA memorizza l'ultimo predefinito usato.

![Impostazioni PDF, scheda Generale](img/dlg-pdf.png)

| Scheda | Impostazioni principali |
|---|---|
| **Generale** | **Intervallo di esportazione** (**Documento corrente**, **Selezione**, **Pagina corrente**, **Pagine:** ad es. `1-3, 5`), **Dimensioni pagina** (**Come definito in TANGENTA** oppure **Determinata dagli oggetti selezionati**), **Predef. PDF:**, **Compatibilità:** (da Acrobat 4.0 a 9.0, PDF/X-1a, PDF/X-3, PDF/A-1b, PDF/A-2b) |
| **Colore** | **Esporta colori come:** **Nativo** (come nel documento, RGB), **RGB**, **CMYK** oppure **Scala di grigi**; **Incorpora profilo colore: sRGB IEC61966-2.1**; **Mantieni sovrastampa del documento** |
| **Documento** | **Autore:**, **Parole chiave:**, **Oggetto:**, **Ottimizza per visualizzazione web veloce**, **Includi collegamenti ipertestuali** ([link](04-objekte.md#links) cliccabili; disattivato con PDF/X), **Genera segnalibri** (uno per pagina con il suo nome), **Genera miniature**, **All'avvio, mostra:**, **Codifica** ASCII 85 o Binario, **Accessibilità**: **Segnala immagini senza testo alternativo** (verifica preliminare) |
| **Oggetti** | **Compressione bitmap** (Nessuna, ZIP, JPEG con qualità JPEG), **Sottocampionamento bitmap** per colore, scala di grigi e monocromatico, **Comprimi testo e grafica al tratto**, **Esporta tutto il testo come curve**, **Incorpora font nel documento**, **Incorpora font Base 14**, **Sottoinsiemi di font**, **Rendi i riempimenti complessi come bitmap** (per fotounità più vecchie) |
| **Prestampa** | **Limite abbondanza:** in mm, **Segni di stampa**: **Segni di taglio**, **Crocini di registro**, **Informazioni file**, **Scale densitometriche**. Con abbondanza o segni, la pagina PDF diventa più grande; il formato finito (TrimBox) e l'abbondanza (BleedBox) vengono memorizzati nel PDF. |
| **Sicurezza** | **Password per aprire il documento**, **Password delle autorizzazioni**, **Stampa consentita:**, **Modifiche consentite:**, **Consenti la copia di testo, immagini e altri contenuti** |
| **Nessun problema** / **Problemi** | Verifica preliminare: elenca i possibili problemi con una spiegazione. **Non controllare più** la disattiva. Se segnala errori, TANGENTA chiede conferma prima di scrivere il file. Per le bitmap con meno di 150 dpi (CMYK e PDF/X) indica la risoluzione più bassa e, come rimedio, [Aumenta risoluzione con IA](08-bitmaps.md#dlg-ai-upscale). |

Alcune impostazioni richiedono Ghostscript: output CMYK e in scala di grigi, PDF/X, PDF/A-2b, protezione con password, autore e parole chiave, segnalibri, miniature e visualizzazione web veloce. Se Ghostscript manca, TANGENTA scrive comunque il PDF e segnala ciò che manca. La verifica preliminare avvisa in anticipo.

## Stampa {#dlg-print}

> **Procedura:** passo dopo passo in [Stampare con la propria stampante](18-ablaeufe.md#workflow-print).

**File > Stampa …** (`Ctrl+P`) apre la finestra di dialogo di stampa. A sinistra, in quattro schede, si imposta che cosa e come stampare; a destra un'**anteprima** mostra il foglio: la carta nelle proporzioni e nell'orientamento giusti, sopra la pagina, con il margine non stampabile della stampante tratteggiato. La riga sotto indica carta, orientamento, scala e foglio, ad esempio «A4 orizzontale · 100 % · Foglio 1 di 8». Con ◀ e ▶ si scorrono i fogli. Se la pagina viene ridotta o tagliata, cornice e riga diventano rosse. L'anteprima segue ogni modifica.

**La carta si orienta secondo la pagina.** Con **Pagina: Adatta orientamento** (predefinito) la carta ruota foglio per foglio: le pagine orizzontali vanno su carta orizzontale, quelle verticali su carta verticale, anche se si alternano nello stesso lavoro. Se un driver della stampante non accetta il cambio a metà lavoro, TANGENTA ruota il contenuto di 90° invece di ridurlo. Lo stesso vale per l'anteprima di stampa e la stampa unione.

### Generale

| Area | Impostazione |
|---|---|
| **Destinazione** | **Stampante:** (è preselezionata la stampante predefinita, quella usata per ultima viene ricordata) con **Impostazioni stampante …** (apre la finestra di dialogo del sistema con le impostazioni del driver; vale ciò che restituisce). **Pagina:** **Adatta orientamento** (l'orientamento effettivo è tra parentesi), **Verticale** oppure **Orizzontale**. Inoltre **Stato**, **Posizione** e **Commento** della stampante. **Stampa su file (PDF)** chiede un nome file al momento della stampa. |
| **Intervallo di stampa** | **Tutte le pagine**, **Pagina corrente**, **Selezione** (solo gli oggetti scelti) oppure **Pagine:** con una voce come `1-3, 5`. Inoltre **Pari e dispari**, **Solo dispari** o **Solo pari** (per Tutte le pagine e Pagine, ad esempio per la stampa fronte/retro a mano). Una voce non valida diventa rossa. |
| **Copie** | **Numero di copie:** e **Fascicola** (1-2-3, 1-2-3 invece di 1-1, 2-2, 3-3); lo schizzo mostra le pile. |
| **Stampa come immagine** | Invia alla stampante ogni pagina come immagine con la risoluzione scelta (**dpi**); aiuta con le stampanti che rendono male linee, sfumature o caratteri. |

Sotto le schede si imposta lo **Stile di stampa**: impostazioni salvate per carta, orientamento, dimensione, fronte/retro e colore. **Standard TANGENTA** è quello predefinito. Se le impostazioni si discostano da tutti gli stili, compare **Modificato (non salvato)**; **Salva con nome …** crea uno stile proprio, **Elimina** lo rimuove. Gli stili valgono per tutti i documenti.

### Colore

**Colore**, **Scala di grigi** o **Bianco e nero**. Scala di grigi e bianco e nero li converte TANGENTA stesso (a tale scopo la pagina viene stampata come immagine, l'anteprima lo mostra già così; la risoluzione si imposta sotto **Stampa come immagine** nella scheda Generale).

### Layout

| Area | Impostazione |
|---|---|
| **Carta e dimensione** | **Carta:** **Come il documento** o uno dei formati noti alla stampante. Se la stampante non ha la carta della pagina, nella scheda Problemi compare un avviso e la pagina va sulla carta predefinita. **Dimensione:** **Dimensione reale (100 %)** (predefinito), **Adatta alla carta** o **Dimensione personalizzata** in percentuale. La pagina è centrata sulla carta. |
| **Fronte/retro** | **Disattivato**, **Lato lungo** o **Lato corto**, solo se la stampante lo supporta. |
| **Imposizione** | Mostra come le pagine finiscono sul foglio: il layout (**Pagina intera**, **Libro**, **Opuscolo** …) o il foglio di etichette, la dimensione del foglio e il numero di fogli. **Imposizione …** apre l'[Imposizione](#dlg-imposition); lì si impostano anche segni di taglio, abbondanza e segni di piega. |

### Problemi

La scheda si chiama **Nessun problema** oppure **n problemi** con un segnale di avvertimento. Controlla l'intervallo di stampa scelto come il [controllo prima della stampa](21-einfach.md#simple-print-check) (testo al bordo, caratteri piccoli, contrasto debole, immagini a bassa risoluzione, segnaposto rimasti, CI) e inoltre le impostazioni: pagina e carta con orientamento diverso in caso di orientamento fisso, pagina più grande della carta al 100 % (viene tagliata) e riduzione. Un clic su un riscontro mostra il punto nel documento.

### Pulsanti

**Anteprima di stampa** apre l'anteprima grande con le stesse impostazioni, il pulsante **»** accanto mostra o nasconde l'anteprima a destra (TANGENTA lo ricorda), **Stampa** stampa, **Annulla** chiude, **Applica** ricorda le impostazioni senza stampare, **Guida** (`F1`) apre questa sezione. Intervallo, copie, orientamento e dimensione TANGENTA li ricorda nel documento (**Documento** sotto **Strumenti > Opzioni**), l'ultima stampante usata per tutti i documenti.

Sotto **Strumenti > Opzioni > Globale > Stampa** si stabilisce se per impostazione predefinita viene stampata solo la pagina corrente, quale stile di stampa vale e come si orienta di norma la carta (**Orientamento della carta durante la stampa**, vale per la stampa unione e la stampa senza finestra di dialogo). Sotto **Compatibilità driver**, **La stampante può adattare le dimensioni delle pagine del documento** determina se la carta riceve le dimensioni del foglio; senza questa opzione resta la carta della stampante, il foglio viene centrato sopra e ridotto se necessario. Il testo viene sempre stampato come curve.

Etichette e layout come «Libro» delle opzioni del documento vengono distribuiti sui fogli durante la stampa (per le etichette con posizione iniziale, riempimento e margini, vedere [Etichette](#label-printing)).

### Anteprima di stampa {#dlg-print-preview}

**File > Anteprima di stampa …** mostra le pagine come verranno stampate (tutte le pagine, o solo quella corrente se in **Strumenti > Opzioni … > Globale > Stampa** è attivato **Stampa per impostazione predefinita solo la pagina corrente**). La barra in alto è l'anteprima di stampa del sistema: adatta alla pagina o adatta alla larghezza, zoom, verticale e orizzontale, scorrimento tra le pagine, imposta pagina e stampa. Etichette e layout come «Libro» compaiono sui loro fogli come in stampa.

Per la stampa e l'esportazione gli oggetti 3D vengono calcolati nella risoluzione dell'output e ritagliati con precisione con il loro contorno come tracciato vettoriale; vedere [3D in stampa ed esportazione](07-effekte.md#print-3d).

## Imposta foglio di etichette {#dlg-label-stock}

La finestra di dialogo per etichette personalizzate e misure del foglio: vedere [Etichette](#labels).

## Etichette {#labels}

> **Procedura:** passo dopo passo in [Biglietti da visita ed etichette su un foglio](18-ablaeufe.md#workflow-step-repeat).

Per i fogli di etichette (etichette per indirizzi, cartellini con il nome, adesivi, etichette per CD) passare a **Etichette** in **Strumenti > Opzioni … > Documento > Etichetta** e scegliere il foglio nell'albero **Tipi di etichette**. Il catalogo comprende circa 1500 fogli di oltre 30 produttori (Avery, Avery Zweckform, Herma, Endisch, Rayfilm, Online Labels, Dymo, Brother e altri) con etichette rettangolari, rotonde e ovali e dischi CD/DVD in A4, Letter e altri formati di foglio. I dati dei modelli provengono dal database di modelli gLabels (licenza MIT).

- **Campo di ricerca** sopra l'albero: digitare produttore, numero di articolo o dimensione, ad esempio «L7160», «Zweckform», «70 x 37», «rotondo» o «CD». Devono corrispondere tutte le parole. L'albero mostra solo i risultati; sotto **Etichette personalizzate** ci sono i fogli salvati.
- Ogni voce si chiama «Numero – larghezza × altezza mm, n per foglio». A destra l'anteprima mostra il foglio con tutte le etichette nella loro forma (angoli arrotondati, cerchi, foro del CD); sotto compare una riga come «63,5 × 38,1 mm · 3 × 7 = 21 per foglio · A4».
- Con **OK** ogni pagina del documento diventa grande come un'etichetta. Impaginare una pagina per ogni etichetta.
- **Personalizza etichetta …** permette di inserire le misure, vedere sotto.
- **Carta normale** torna indietro: ogni pagina viene di nuovo stampata come foglio intero; albero e pulsanti sono allora in grigio.
- Con etichette rotonde, ovali e con angoli arrotondati l'area di disegno mostra la forma come linea guida tratteggiata (solo con **Mostra margine pagina**). Ciò che sta fuori è oscurato e in stampa viene omesso.

### Durante la stampa {#label-printing}

Sotto **Durante la stampa** nella pagina **Etichetta** si imposta come le pagine finiscono sul foglio:

| Impostazione | Effetto |
|---|---|
| **Inizia dall'etichetta n.:** | per i fogli già iniziati: la prima etichetta che viene stampata; le posizioni precedenti restano vuote. L'anteprima le mostra in grigio. |
| **Ogni pagina:** **occupa un'etichetta** | ogni pagina va sulla successiva etichetta libera; quando il foglio è pieno, ne inizia uno nuovo |
| **Ogni pagina:** **riempie tutto il foglio** | la stessa etichetta su tutte le posizioni; ogni pagina dà un foglio a sé (il primo a partire dalla posizione iniziale) |
| **Ogni pagina:** **viene stampata più volte** | ogni pagina va n volte di seguito sul foglio |
| **Stampa anche i bordi delle etichette** | disegna i bordi di tutte le etichette; per una stampa di prova su carta normale |

**File > Stampa …** e l'anteprima di stampa distribuiscono così le pagine sui fogli. Lo stesso vale per l'**esportazione** come PDF (**File > Esporta …**, formato PDF): sotto **Etichette** si sceglie **Fogli di etichette (per la stampa)** (predefinito, una pagina PDF per foglio) oppure **Etichette singole** (una pagina PDF per etichetta). In un documento di etichette anche **File > Condividi come PDF …** scrive i fogli, una pagina PDF per foglio.

In «Semplice» si usa la scheda **Etichette** nella barra laterale: **Importa …** (l'importazione adatta l'etichetta alle colonne dell'elenco), le colonne compaiono come {segnaposto} nell'etichetta e ogni etichetta si può modificare singolarmente (vedere [Etichette](21-einfach.md#simple-labels)); l'assegnazione è poi una normale stampa unione con i nomi delle colonne come {segnaposto}.

### Etichette dai menu e la finestra mobile {#labels-dock}

La procedura guidata **Per cosa ti servono le etichette?** (scopo, poi foglio) si avvia in entrambe le prospettive con **File > Nuove etichette …** (sotto **Nuovo da modello …**), anche senza documento aperto, e con il riquadro **Etichette** nella pagina iniziale. Il menu **Strumenti > Etichette** contiene:

- **Nuove etichette …**: come nel menu File.
- **Importa elenco …**: carica l'elenco di indirizzi (CSV, Excel, Calc). Prima di importare si controllano, nella finestra di dialogo [Importa elenco](21-einfach.md#simple-labels-import), le intestazioni delle colonne e i nomi dei campi.
- **Nuova etichetta** (`Ctrl+Invio`): crea un'altra etichetta.
- **Cambia foglio di etichette …**: scegliere un altro foglio; anche la dimensione di tutti i progetti sul foglio cambia di conseguenza.
- **Finestra mobile Etichette**: mostra o nasconde la finestra mobile.
- **Stampa di prova** e **Stampa etichette …**.

Ciò che richiede un documento di etichette è in grigio senza di esso; la barra di stato ne indica il motivo.

In tutte le prospettive tranne «Semplice» (anche Illustrator e InDesign) a destra si apre la finestra mobile **Etichette** non appena diventa attivo un documento di etichette (anche dopo l'apertura di un file); con altri documenti è nascosta. In «Semplice» le stesse sezioni sono nella scheda **Etichette** della barra laterale (vedere [Etichette](21-einfach.md#simple-labels)). Segue il flusso di lavoro dall'alto in basso: **scegliere il foglio, caricare l'elenco, progettare l'etichetta, stampare**. Quattro sezioni numerate sono una sotto l'altra; la loro intestazione (freccia, numero, titolo, a destra un riepilogo discreto) apre e chiude la sezione, TANGENTA lo ricorda, e l'intera finestra mobile scorre se lo spazio non basta. I comandi sono icone piatte in una riga di strumenti ciascuna (il nome è nella descrizione comando), le scelte sono righe con l'etichetta a sinistra; pulsanti con cornice ci sono solo per **Stampa di prova** e **Stampa …**. Ogni comando compare esattamente una volta:

1. **Foglio:** il nome del foglio («Avery 7160») e a destra il link **Cambia foglio …**; dimensione e numero per foglio («64 × 38,1 mm · 21 per foglio») sono nell'intestazione.
2. **Elenco:** una riga di strumenti con le icone **Importa …** (con elenco vuoto con testo e blu), **Nuova etichetta**, **Elimina riga** e **Colonne** (menu, con anche **Genera numeri …**), a destra lo scorrimento **‹ 4 di 7 ›**. Sotto la tabella; la riga scelta è l'etichetta attuale nell'area di disegno. Quante volte un'etichetta viene stampata è indicato nella colonna **Quantità** della tabella. **Nuova etichetta** (anche `Ctrl+Invio`) crea una nuova etichetta dopo quella scelta; i campi dell'elenco (indirizzi) restano vuoti, i testi fissi del progetto vengono ripresi.
3. **Progettazione:** in alto **Inserisci campo** (menu) e **Come le altre**; sotto le righe **Visualizzazione** (**Dati** o **Segnaposto**: i valori dell'elenco o i campi come {Nome}; i nuovi {campi} si digitano in entrambe le viste), **Vale per** (**Tutte** o **Solo questa**) e **Progetto** (selezione). Se c'è qualcosa da dire («L'etichetta 4 mantiene il proprio colore · **Modifica anche lì**»), la riga di avviso compare sotto.
4. **Stampa:** in alto una riga di strumenti con **Posizioni usate** e il pulsante a matita accanto, a destra «Foglio 1 di 2» con **‹ ›** per scorrere (anche con la rotellina del mouse sopra la carta); sotto l'intero foglio come anteprima (un clic su un'etichetta porta a essa), in basso a destra **Stampa di prova** e **Stampa …** (blu). La matita (o un clic su **Posizioni usate**) attiva la marcatura: il pulsante resta blu e premuto, una barra info blu stretta mostra le istruzioni e **Fatto**, l'area attorno al foglio ha un bordo blu, e **Stampa di prova** e **Stampa …** attendono finché non si fa clic su **Fatto**. Se ci sono già posizioni marcate, compare ad esempio «Posizioni usate: 9».

Nell'area di disegno si modifica l'etichetta attuale con tutti gli strumenti; `Pag su` e `Pag giù` scorrono. Che cosa fanno **Visualizzazione** e **Vale per** è spiegato in [Sezione 3 «Progettazione»](21-einfach.md#simple-labels-strip). Se si chiude la finestra mobile, resta chiusa per questo documento; con **Strumenti > Etichette > Finestra mobile Etichette** o **Finestra > Finestre mobili** la si riporta. Come ogni finestra mobile si può spostare e sganciare, anche come finestra libera resta utilizzabile.

La [Stampa unione](#dlg-print-merge) mette ogni record sull'etichetta successiva: record per pagine del documento danno le etichette, con posizione iniziale e margini come sopra. **Riempie tutto il foglio** e **più volte** qui non valgono.

### Personalizza etichetta {#dlg-label-custom}

Se il proprio foglio manca nel catalogo o la stampante stampa in posizione spostata, inserire le misure con **Personalizza etichetta …** in **Strumenti > Opzioni … > Documento > Etichetta** (precompilate con il foglio scelto). L'anteprima nella finestra di dialogo segue ogni voce.

| Campo | Effetto |
|---|---|
| **Foglio:** | A4, Letter, Legal, A5, A6, A3 oppure **Dimensione personalizzata …** con **Larghezza del foglio** e **Altezza del foglio** |
| **Forma:** | **Rettangolo** (con **Raggio degli angoli**), **Rotondo** (un **Diametro**), **Ovale** o **CD/DVD** (diametro e **Diametro del foro**) |
| **Larghezza etichetta**, **Altezza etichetta** | dimensioni di un'etichetta; ogni pagina diventa così grande |
| **Colonne**, **Righe** | quante etichette affiancate e sovrapposte su un foglio |
| **Margine sinistro**, **Margine destro**, **Margine superiore**, **Margine inferiore** | distanza della griglia dai bordi del foglio; così si compensa una stampante che stampa in posizione spostata |
| **Distanza orizzontale**, **Distanza verticale** | spazio tra le etichette |

Tre modalità vanno insieme: senza spunta si inseriscono **Margine sinistro**, **Margine superiore** e le distanze; i margini destro e inferiore li calcola TANGENTA. **Margini automatici (griglia centrata)** calcola tutti i margini dalle distanze. **Distanza automatica** calcola le distanze dai margini; con **Margini uguali** a destra vale lo stesso margine che a sinistra e in basso lo stesso che in alto.

Se le etichette non entrano nel foglio, nella finestra di dialogo compare un avviso rosso e **OK** è bloccato.

**Salva come etichetta personalizzata …** salva il foglio con un nome; poi è disponibile per tutti i documenti sotto **Etichette personalizzate**. **Elimina** rimuove di nuovo un foglio salvato.

Se lo stesso soggetto deve finire più volte su carta normale o cartoncino, senza creare una pagina per ogni pezzo, usare nell'[Imposizione](#dlg-imposition) la disposizione **Ripeti la posa (ad es. biglietti da visita)**.

## Stampa unione {#dlg-print-merge}

> **Procedura:** passo dopo passo in [Stampa unione](18-ablaeufe.md#workflow-print-merge).

La stampa unione stampa un documento più volte con dati variabili, ad esempio cartellini con il nome, inviti o buoni.

1. Scrivere segnaposto nei testi, ad esempio "Gentile {Nome} {Cognome}". I nomi dei campi sono racchiusi tra parentesi graffe { }. I segnaposto tra le virgolette « » dei documenti più vecchi funzionano ancora.
2. Creare una tabella dati come file CSV, ad esempio in un foglio di calcolo. La prima riga contiene i nomi dei campi (Nome, Cognome …), ogni riga successiva un record. TANGENTA riconosce da sé il separatore (punto e virgola, virgola, tabulazione).
3. Scegliere **File > Stampa unione …** e **Apri tabella dati …**.
4. Con **Anteprima record:** o con un clic nella tabella, l'area di disegno mostra l'aspetto di un record. **Mostra segnaposto** mostra di nuovo i campi.
5. Se necessario, limitare l'output sotto **Record:**, ad esempio "1-3, 7". Vuoto significa tutti.
6. **Salva come PDF …** scrive tutti i record in un unico PDF (ogni record con tutte le pagine), **Stampa …** li invia alla stampante.

Se sotto **Documento > Etichetta** è scelto un [foglio di etichette](#labels), ogni record va sull'etichetta successiva; i fogli vengono riempiti, con la posizione iniziale **Inizia dall'etichetta n.** per i fogli già iniziati.

La finestra di dialogo mostra quali segnaposto contiene il documento e quali di essi non hanno una colonna nella tabella. I segnaposto senza colonna restano invariati.

## Raccogli per l'output {#collect-output}

> **Procedura:** passo dopo passo in [Raccogliere i file da consegnare](18-ablaeufe.md#workflow-collect).

**File > Raccogli per l’output …** mette tutto ciò che serve a una tipografia o a un altro computer in una nuova cartella "‹Nome› – Output" nella cartella di destinazione scelta:

- una copia del documento (.vek) e un PDF di tutte le pagine,
- nella cartella "Caratteri", i file dei font di tutti i font usati nel documento,
- nella cartella "Immagini", le immagini nella loro forma originale,
- nella cartella "Documenti collegati", i documenti da cui provengono le [pagine collocate](#dlg-place-page); la copia del documento rimanda a questi file,
- il rapporto "Info-output.txt" con dimensioni delle pagine, font, immagini e la loro risoluzione effettiva.

I font senza file di font e le immagini sotto i 200 dpi vengono segnalati alla fine e nel rapporto. Per le immagini troppo piccole il messaggio indica come rimedio **Bitmap > Aumenta risoluzione con IA …** (vedere [Aumenta risoluzione con IA](08-bitmaps.md#dlg-ai-upscale)).

> **Attenzione:** Prima di passare ad altri i file dei font, verificare la licenza del font.

## Imposizione {#dlg-imposition}

> **Procedure:** passo dopo passo in [Quale disposizione per quale scopo](18-ablaeufe.md#workflow-imposition), [Opuscolo con punto metallico](18-ablaeufe.md#workflow-booklet), [Segnatura](18-ablaeufe.md#workflow-signature) e [Biglietti da visita ed etichette su un foglio](18-ablaeufe.md#workflow-step-repeat).

**File > Imposizione …** dispone le pagine su fogli più grandi per la stampa, ad esempio per un opuscolo o per più biglietti da visita su un foglio. A destra si vede un'anteprima di ogni foglio con fronte e retro.

<!-- Image: Imposition with a booklet on landscape A4 and crop marks -->

| Impostazione | Significato |
|---|---|
| **Disposizione:** | **Prepara per la stampa (formato finito + abbondanza)**, **Opuscolo – punto metallico (2 pagine per facciata del foglio)**, **Segnatura da 8 pagine – piega a croce (4 pagine per facciata del foglio)**, **Più pose (pagine in sequenza)**, **Ripeti la posa (ad es. biglietti da visita)**, **Pagine singole (con abbondanza e segni)** |
| **Carta:** | A4, A3, SRA3, A5, SRA4, A2, Letter, Tabloid oppure **Personalizzato** con larghezza e altezza proprie |
| **Pagine:** | quali pagine del documento (da … **a** …) |
| **Capovolgimento fronte/retro:** | **sul lato corto** oppure **sul lato lungo**, secondo come la stampante gira il foglio nella stampa fronte/retro (solo opuscolo e segnatura). Per un opuscolo su A4 orizzontale: lato corto. |
| **Segnature:** | **inserite (punto metallico)** oppure **in sequenza (brossura fresata)** (solo segnatura da 8 pagine) |
| **Colonne / righe:** | numero di copie per foglio; **auto** ne fa entrare il maggior numero possibile (più pose, ripeti la posa) |
| **Spaziatura:** | tra le copie; per le segnature, la rifilatura di testa |
| **Abbondanza:** | margine stampato oltre il formato finito |
| **Completa l’abbondanza mancante (rifletti il bordo pagina)** | Dove nulla sporge oltre il bordo della pagina, il bordo più esterno della pagina viene riflesso nell'abbondanza. Così dopo la rifilatura non resta alcun bordo bianco, anche se immagini e aree terminano esattamente al bordo della pagina. Ciò che sporge davvero oltre il bordo ha la precedenza. |
| **Scorrimento:** | Le pagine dei fogli interni si spostano verso il dorso, in modo che dopo la piegatura non risultino spostate verso l'esterno (solo opuscolo e segnatura). |
| **Segni:** | **Segni di taglio**, **Segni di piega**, **Informazioni file** |

Sotto l'anteprima, TANGENTA descrive il risultato e, per opuscoli e segnature, come raccogliere, piegare e cucire i fogli dopo la stampa.

**Stampa …** stampa i fogli imposti; **Salva come PDF …** li scrive in un file PDF. Come per **Condividi come PDF**, la finestra di salvataggio offre una **Predef. PDF:**; **Impostazioni …** apre le impostazioni PDF, ad esempio per CMYK, PDF/X o **Esporta tutto il testo come curve** (scheda **Oggetti**). L'imposizione stabilisce intervallo di esportazione, abbondanza e segni; per questo **Intervallo di esportazione**, **Dimensioni pagina** e la scheda **Prestampa** non compaiono.

### Preparare per la stampa {#print-ready}

> **Procedura:** passo dopo passo in [PDF pronto per la stampa per la tipografia](18-ablaeufe.md#workflow-print-pdf).

Le tipografie vogliono di solito i dati come PDF nel **formato finito più abbondanza**: per un calendario A3 con 2 mm di abbondanza, ogni pagina PDF misura 301 x 424 mm (297 + 2 x 2 mm, 420 + 2 x 2 mm). Dopo la stampa viene rifilato al formato finito.

1. Aprire **File > Imposizione …** e sotto **Disposizione** scegliere **Prepara per la stampa (formato finito + abbondanza)**.
2. Impostare l'**Abbondanza**, ad esempio **2 mm** (TANGENTA suggerisce 2 mm). TANGENTA disattiva segni di taglio e informazioni file, perché di solito le tipografie non li vogliono.
3. **Dimensione:** **Dimensione originale** se il documento ha già il formato finito; altrimenti, ad esempio, **A A3** per ingrandire pagine A4 ad A3.
4. Lasciare attivo **Completa l’abbondanza mancante (rifletti il bordo pagina)** se foto o aree terminano esattamente al bordo della pagina.
5. **Salva come PDF …**: il nome suggerito è "… – pronto-per-la-stampa.pdf".

Il PDF contiene per ogni pagina il formato finito (TrimBox) e l'abbondanza (BleedBox), in modo che la tipografia rifili correttamente. Il formato della carta qui non ha importanza: ogni pagina diventa un foglio PDF a sé.

> **Suggerimento:** Nella prospettiva «Semplice», **File > Scarica … > PDF per la tipografia** fa la stessa cosa in un solo passaggio: abbondanza dalla barra contestuale (altrimenti 3 mm), abbondanza mancante riflessa, preimpostazione Prestampa. Vedere [Scarica](21-einfach.md#simple-download).
