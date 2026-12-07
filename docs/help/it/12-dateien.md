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

### Aprire e importare

- **File > Apri …** (`Ctrl+O`) apre un file come documento separato. I file vettoriali (CDR, CMX, PDF, AI, SVG, EPS, PS, DXF) ricevono un nuovo documento nel loro formato di pagina; ogni pagina del file diventa una pagina del documento. Le immagini si aprono in un nuovo documento A4.
- **File > Importa …** (`Ctrl+I`) colloca uno o più file nel documento corrente. Un file vettoriale arriva come gruppo sulla pagina corrente.

Se un file TANGENTA contiene lo stesso numero di oggetto più di una volta (ad esempio da uno script che genera file), TANGENTA rende univoci i numeri all'apertura. Riferimenti come testo su tracciato, cloni e connettori puntano allora all'oggetto sulla stessa pagina. Un messaggio indica quanti numeri e riferimenti sono stati corretti; controllare il documento e salvarlo. Il testo su tracciato segue solo un tracciato sulla stessa pagina o sulla pagina master.

I file vettoriali vengono letti come curve e testo modificabili. Se mancano font usati nel file, TANGENTA chiede se sostituirli o convertirli in curve (vedere [Sostituzione dei font all'apertura](06-text.md#dlg-font-match)).

| Formato | Note |
|---|---|
| PDF, AI | TANGENTA legge direttamente i file PDF e i file AI compatibili con PDF; i file AI più vecchi tramite Ghostscript. |
| EPS, PS | vengono convertiti in PDF tramite Ghostscript e poi letti |
| SVG | anche i file di Inkscape |
| DXF | disegni di programmi CAD |
| Immagini | vedere [Bitmap](08-bitmaps.md) |

### File CorelDRAW (CDR, CMX) {#cdr}

TANGENTA apre direttamente i file CDR e CMX, senza alcun programma aggiuntivo. Importa curve, riempimenti (compresi riempimenti sfumati e riempimenti a maglia), contorni, trasparenza, contenuti PowerClip (come SuperClip in TANGENTA), testo, livelli e tutte le pagine.

Durante l'esportazione, scegliere come tipo di file tra **CDR – disegno vettoriale (versione 16, X6)** e **CDR – disegno vettoriale (versione 13, X3)**. Vengono scritti curve, riempimenti, contorni, livelli e pagine.

## Salvare

- **File > Salva** (`Ctrl+S`) salva nel formato TANGENTA `.vek`.
- **File > Salva con nome …** (`Ctrl+Shift+S`) salva con un nuovo nome.

I file TANGENTA (`.vek`) sono archivi ZIP; le immagini inserite vi vengono memorizzate senza modifiche. Sotto **Strumenti > Opzioni > Area di lavoro > Salvataggio** attivare **Crea copia di backup al salvataggio**.

Su Windows si può fare in modo che i file `.vek` si aprano in TANGENTA con un doppio clic sotto **Strumenti > Opzioni > Globale > Filtri > Associa**.

## Modelli {#templates}

Un modello (estensione **.vte**) è un documento da cui si creano sempre nuovi documenti: carta intestata, un calendario, un volantino con impaginazione fissa. Si comporta come un modello di Word:

- **File > Salva come modello …** memorizza una copia del documento come modello nella **propria cartella dei modelli** (predefinita "TANGENTA-Vorlagen" sotto Documenti), con un'immagine di anteprima della prima pagina. Una sottocartella diventa una categoria nella finestra di dialogo dei modelli. Il documento aperto mantiene il suo nome.
- **File > Nuovo da modello …** (anche nella pagina iniziale) apre la **finestra di dialogo dei modelli**: a sinistra le categorie (Volantini, Inviti, Biglietti da visita …, più "Tutti i modelli" e "I miei modelli"), a destra i modelli come tessere con immagini di anteprima, in alto una casella di ricerca. Un doppio clic oppure **Nuovo documento** apre un **nuovo documento senza titolo** con il contenuto del modello; il modello stesso resta invariato. **Sfoglia …** sceglie un modello o un disegno da un'altra cartella. Anche un doppio clic su un file .vte in Esplora risorse produce un nuovo documento.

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
| **TTF – Font TrueType (selezione come glifo)** | Gli oggetti selezionati diventano un glifo di un font. Si indicano **Nome font:**, **Carattere:**, **Altezza oggetto:**, **Bordo inferiore (linea di base = 0):** e **Spaziatura a sinistra e a destra:** in unità del font (un em = 1000 unità). Un font TANGENTA esistente viene ampliato. |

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

Un PDF si può creare in due modi:

- **File > Condividi come PDF …**: nella finestra di dialogo di salvataggio scegliere un predefinito sotto **Predef. PDF:**; **Impostazioni …** apre tutte le impostazioni.
- **File > Esporta …** con il tipo di file PDF apre direttamente la finestra di dialogo **Impostazioni PDF**. Se è selezionato qualcosa, l'intervallo di esportazione è impostato su **Selezione**.

I predefiniti integrati sono **Prestampa**, **Web**, **Distribuzione documenti**, **Modifica**, **PDF/X-1a**, **PDF/X-3**, **Archiviazione (CMYK)** e **Archiviazione (RGB)**. Con **+** si salvano le impostazioni attuali come predefinito personalizzato e con **−** si elimina un predefinito personalizzato. TANGENTA memorizza l'ultimo predefinito usato.

![Impostazioni PDF, scheda Generale](img/dlg-pdf.png)

| Scheda | Impostazioni principali |
|---|---|
| **Generale** | **Intervallo di esportazione** (**Documento corrente**, **Selezione**, **Pagina corrente**, **Pagine:** ad es. `1-3, 5`), **Dimensioni pagina** (**Come definito in TANGENTA** oppure **Determinata dagli oggetti selezionati**), **Predef. PDF:**, **Compatibilità:** (da Acrobat 4.0 a 9.0, PDF/X-1a, PDF/X-3, PDF/A-1b, PDF/A-2b) |
| **Colore** | **Esporta colori come:** **Nativo** (come nel documento, RGB), **RGB**, **CMYK** oppure **Scala di grigi**; **Incorpora profilo colore: sRGB IEC61966-2.1**; **Mantieni sovrastampa del documento** |
| **Documento** | **Autore:**, **Parole chiave:**, **Oggetto:**, **Ottimizza per visualizzazione web veloce**, **Genera segnalibri** (uno per pagina con il suo nome), **Genera miniature**, **All'avvio, mostra:**, **Codifica** ASCII 85 o Binario |
| **Oggetti** | **Compressione bitmap** (Nessuna, ZIP, JPEG con qualità JPEG), **Sottocampionamento bitmap** per colore, scala di grigi e monocromatico, **Comprimi testo e grafica al tratto**, **Esporta tutto il testo come curve**, **Incorpora font nel documento**, **Incorpora font Base 14**, **Sottoinsiemi di font**, **Rendi i riempimenti complessi come bitmap** (per fotounità più vecchie) |
| **Prestampa** | **Limite abbondanza:** in mm, **Segni di stampa**: **Segni di taglio**, **Crocini di registro**, **Informazioni file**, **Scale densitometriche**. Con abbondanza o segni, la pagina PDF diventa più grande; il formato finito (TrimBox) e l'abbondanza (BleedBox) vengono memorizzati nel PDF. |
| **Sicurezza** | **Password per aprire il documento**, **Password delle autorizzazioni**, **Stampa consentita:**, **Modifiche consentite:**, **Consenti la copia di testo, immagini e altri contenuti** |
| **Nessun problema** / **Problemi** | Verifica preliminare: elenca i possibili problemi con una spiegazione. **Non controllare più** la disattiva. Se segnala errori, TANGENTA chiede conferma prima di scrivere il file. |

Alcune impostazioni richiedono Ghostscript: output CMYK e in scala di grigi, PDF/X, PDF/A-2b, protezione con password, autore e parole chiave, segnalibri, miniature e visualizzazione web veloce. Se Ghostscript manca, TANGENTA scrive comunque il PDF e segnala ciò che manca. La verifica preliminare avvisa in anticipo.

## Stampa {#dlg-print}

- **File > Stampa …** (`Ctrl+P`) apre la finestra di dialogo di stampa del sistema. Si possono stampare tutte le pagine, la pagina corrente o un intervallo di pagine.
- **File > Anteprima di stampa …** mostra le pagine prima della stampa.

Sotto **Strumenti > Opzioni > Globale > Stampa** si stabilisce se per impostazione predefinita viene stampata solo la pagina corrente. Sotto **Compatibilità driver**, **La stampante può adattare le dimensioni delle pagine del documento** determina come la pagina viene collocata sulla carta: senza questa opzione il foglio viene centrato sulla carta e ridotto se necessario. Il testo viene sempre stampato come curve.

Etichette e layout come "Libro" delle opzioni del documento vengono distribuiti sui fogli durante la stampa.

## Stampa unione {#dlg-print-merge}

La stampa unione stampa un documento più volte con dati variabili, ad esempio cartellini con il nome, inviti o buoni.

1. Scrivere segnaposto nei testi, ad esempio "Gentile {Nome} {Cognome}". I nomi dei campi sono racchiusi tra parentesi graffe { }. I segnaposto tra le virgolette « » dei documenti più vecchi funzionano ancora.
2. Creare una tabella dati come file CSV, ad esempio in un foglio di calcolo. La prima riga contiene i nomi dei campi (Nome, Cognome …), ogni riga successiva un record. TANGENTA riconosce da sé il separatore (punto e virgola, virgola, tabulazione).
3. Scegliere **File > Stampa unione …** e **Apri tabella dati …**.
4. Con **Anteprima record:** o con un clic nella tabella, l'area di disegno mostra l'aspetto di un record. **Mostra segnaposto** mostra di nuovo i campi.
5. Se necessario, limitare l'output sotto **Record:**, ad esempio "1-3, 7". Vuoto significa tutti.
6. **Salva come PDF …** scrive tutti i record in un unico PDF (ogni record con tutte le pagine), **Stampa …** li invia alla stampante.

La finestra di dialogo mostra quali segnaposto contiene il documento e quali di essi non hanno una colonna nella tabella. I segnaposto senza colonna restano invariati.

## Raccogli per l'output {#collect-output}

**File > Raccogli per l’output …** mette tutto ciò che serve a una tipografia o a un altro computer in una nuova cartella "‹Nome› – Output" nella cartella di destinazione scelta:

- una copia del documento (.tng) e un PDF di tutte le pagine,
- nella cartella "Caratteri", i file dei font di tutti i font usati nel documento,
- nella cartella "Immagini", le immagini nella loro forma originale,
- il rapporto "Info-output.txt" con dimensioni delle pagine, font, immagini e la loro risoluzione effettiva.

I font senza file di font e le immagini sotto i 200 dpi vengono segnalati alla fine e nel rapporto.

> **Attenzione:** Prima di passare ad altri i file dei font, verificare la licenza del font.

## Imposizione {#dlg-imposition}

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

**Stampa …** stampa i fogli imposti; **Salva come PDF …** li scrive in un file PDF.

### Preparare per la stampa {#print-ready}

Le tipografie vogliono di solito i dati come PDF nel **formato finito più abbondanza**: per un calendario A3 con 2 mm di abbondanza, ogni pagina PDF misura 301 x 424 mm (297 + 2 x 2 mm, 420 + 2 x 2 mm). Dopo la stampa viene rifilato al formato finito.

1. Aprire **File > Imposizione …** e sotto **Disposizione** scegliere **Prepara per la stampa (formato finito + abbondanza)**.
2. Impostare l'**Abbondanza**, ad esempio **2 mm** (TANGENTA suggerisce 2 mm). TANGENTA disattiva segni di taglio e informazioni file, perché di solito le tipografie non li vogliono.
3. **Dimensione:** **Dimensione originale** se il documento ha già il formato finito; altrimenti, ad esempio, **A A3** per ingrandire pagine A4 ad A3.
4. Lasciare attivo **Completa l’abbondanza mancante (rifletti il bordo pagina)** se foto o aree terminano esattamente al bordo della pagina.
5. **Salva come PDF …**: il nome suggerito è "… – pronto-per-la-stampa.pdf".

Il PDF contiene per ogni pagina il formato finito (TrimBox) e l'abbondanza (BleedBox), in modo che la tipografia rifili correttamente. Il formato della carta qui non ha importanza: ogni pagina diventa un foglio PDF a sé.
