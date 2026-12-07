## TANGENTA 0.94

TANGENTA 0.94 è dedicata ai **documenti di più pagine**: **documenti multilingue** con traduzione tramite IA,
una **vista libro** che mostra l'opuscolo come un libretto appoggiato sul tavolo, tutto il necessario per i
**documenti lunghi** (indice, note a piè di pagina, riferimenti incrociati, testatine, composizione accurata),
**156 modelli** con campi data e una nuova **finestra di dialogo degli stili**. I tratti artistici ora **osservano
prima di disegnare**, l'IA può **estendere le immagini** e **disegnare al posto dell'utente**, i documenti di
**ThurWiki, SharePoint o WebDAV** si aprono e si salvano di nuovo lì, e TANGENTA si installa come lo desiderano i
reparti IT su **Windows, macOS e Linux** – ora anche come **RPM** e con la **guida in sette lingue**.

### Novità: documenti multilingue
- **Versioni linguistiche per pagina**: aggiungere lingue a un documento; ogni pagina esiste una volta per lingua e
  condivide immagini e impaginazione con l'originale.
- **Traduzione con l'IA**: una pagina o l'intero documento, mantenendo font, stili e impaginazione.
- **Cosa è cambiato nell'originale**: il testo modificato viene evidenziato (confronto parola per parola con frecce)
  e vengono tradotte di nuovo solo le parti modificate.
- **Lingue affiancate** sullo schermo e nella vista libro; PDF e stampa di una o di tutte le lingue.
- Selezione della lingua in basso nella finestra: una pillola con codice e nome, l'elenco mostra lo stato di ogni lingua.

### Novità: vista libro
- Il documento come **libretto appoggiato sul tavolo**: copertina a destra, si sfoglia con l'**orecchia**, doppie
  pagine come un tutt'uno, oggetti a cavallo della piega.
- Il **tavolo è un piano di lavoro**: schizzi e note accanto al libretto restano visibili, non vengono mai stampati e
  restano al loro posto quando si gira pagina.
- **Prepara per la stampa**: il libretto come fogli di stampa per la cucitura a punto metallico, con abbondanza e segni
  di taglio.

### Novità: documenti lunghi
- **Variabili di testo**: numero di pagina, numero di pagine («pagina 3 di 12»), **testatine** da uno stile di
  paragrafo, data e nome file – si aggiornano da sole.
- **Indice** dagli stili di paragrafo, con livelli, **puntini di riempimento** e numeri di pagina sempre aggiornati;
  ultima tabulazione allineata a destra al margine con caratteri di riempimento (listini prezzi, menu).
- **Note a piè di pagina** in fondo alla cornice di testo, con numerazione continua, e **riferimenti incrociati**
  («vedere pagina 12»).
- Le **righe vedove e orfane** vengono evitate, così come una singola parola sull'ultima riga di un paragrafo.
- **Griglia delle linee di base per stile di paragrafo** come in InDesign; **Testo > Inserisci** e il menu contestuale
  durante la digitazione offrono campi, note a piè di pagina e riferimenti incrociati.
- Nuova **finestra di dialogo degli stili** per stili di paragrafo e di carattere, con «Stile del paragrafo
  successivo», sul modello di Word: schede per il font e per **Spaziature e rientri**, interlinea 1/1,5/2 con un clic.

### Novità: modelli
- I **modelli (.vte)** funzionano come i modelli di Word: aprendone uno si ottiene un nuovo documento senza titolo; il
  salvataggio non sovrascrive mai il modello.
- **156 modelli** in 15 categorie – volantini, inviti, biglietti da visita, calendari, opuscoli, lettere, menu,
  buoni e attestati, manifesti, etichette, social media e altro – con immagini di anteprima e **226 famiglie di
  font libere**.
- **Scegliere i font** (Windows): il setup copia i font forniti nella cartella del programma e alla fine apre una
  selezione per gruppi con anteprima di tutti gli stili; l'installazione avviene per tutti gli utenti o solo per il
  proprio utente. In seguito da **Strumenti > Installa caratteri**, anche per rimuoverli. In TANGENTA i modelli
  vengono visualizzati correttamente anche senza installarne i font.
- I **campi data** come `[DD]. [MMM] [YYYY]` o `[YYYY+1]` vengono compilati con la data odierna all'apertura di un
  modello, nella lingua della pagina.
- **Cartella modelli globale e personale**: l'IT può impostare una cartella condivisa (anche un'unità di rete) su
  Windows (registro di sistema/criteri di gruppo), Linux (`/etc/tangenta/tangenta.ini`) e macOS (profilo di
  configurazione) e, se lo desidera, bloccarla.
- **Miniature in Esplora risorse** per i file .vek e .vte su Windows.

### Novità: disegno, immagini e IA
- **I tratti artistici osservano prima di disegnare**: un modello di profondità e il soggetto decidono che cosa viene
  disegnato nei dettagli e che cosa viene solo accennato. **Matita e carboncino** riprendono con il trasferimento di
  stile la texture di disegni reali, l'**Impressionismo** nello stile di **Monet** dipinge alla maniera di «Impression,
  soleil levant» con i colori della foto.
- **Disegna con l’IA** come secondo parere accanto ai tratti artistici, con cursori per ogni stile.
- **Estendi l’immagine con l’IA**: riempire una cornice, estendere fino al bordo della pagina compresa l'abbondanza, a
  proporzioni scelte o liberamente; il risultato viene allineato all'originale e le giunture vengono uniformate.
- **Immagini come maschera**: le immagini scontornate ritagliano o fustellano altri oggetti con il loro soggetto, non
  con il rettangolo dell'immagine; **Ritaglia e Intersezione con spaziatura** (ad es. un testo su un'area con 2 mm di
  spazio attorno alle lettere).
- Finestra mobile **Regolazioni** per colore e tono, che agisce su tutti gli oggetti selezionati in un unico passo di
  annullamento; **tavolozza del documento** in basso con i propri colori.
- **Incollare celle da Excel o Calc**: vengono riconosciute come tabella; nelle tabelle formattate solo i valori.
- Segnaposto per la **stampa unione** tra parentesi graffe: `{Name}`.
- Le ombre prospettiche delle immagini scontornate partono dai piedi.

### Novità: lavorare con i documenti
- **Modificare documenti da ThurWiki, SharePoint o WebDAV** e salvarli di nuovo lì – con blocco, così due persone
  non si sovrascrivono a vicenda.
- **Lavorare senza documento**, un indicatore di caricamento invece di una pagina vuota e l'avanzamento per ogni
  operazione lunga.
- Il **testo artistico** mantiene il suo ancoraggio: il testo centrato cresce verso entrambi i lati durante la
  digitazione, il testo allineato a destra verso sinistra.
- **Aggancio**: nel ridimensionamento proporzionale da un angolo, l'angolo si aggancia alle linee guida; lo strumento
  **Forma** aggancia nodi, punti di controllo e cornici delle immagini; con Ctrl (solo orizzontale/verticale) la
  direzione libera continua ad agganciarsi.
- **Modifica > Deseleziona**; **Dimensioni interfaccia** 70 % e 75 % per schermi 4K con un ridimensionamento di
  sistema elevato.

### Lingue
- La **guida** è ora disponibile in tedesco, inglese, francese, italiano, spagnolo, portoghese (Brasile) e
  cinese (semplificato) – 17 capitoli ciascuna, con gli stessi nomi di menu e finestre di dialogo del programma.
- Tutti i messaggi del programma sono tradotti, comprese le descrizioni che l'assistente IA riceve per i suoi
  strumenti; il portoghese è sempre portoghese brasiliano.

### Installazione e distribuzione
- **Windows**: nuovo setup in sette lingue, come setup online (scarica i modelli IA) e setup offline (modelli
  inclusi). L'**MSI** contiene i modelli IA e accetta `MODELS=All|None|Drawing|Matting` e
  `FONTS=Default|All|None|Ask|Sans,Serif,Display,Script,Mono,Decorative,Historic`.
- **macOS**: oltre all'immagine disco, un **pacchetto di installazione (.pkg)** in cui si scelgono modelli, font e
  modelli IA; installazione silenziosa per l'IT con `installer`.
- **Linux**: pacchetti per Debian e Ubuntu, ora anche **RPM** per Fedora 43, AlmaLinux/Rocky Linux/RHEL 9 e 10 e
  openSUSE Tumbleweed e Leap 16. Modelli, font e modelli IA sono pacchetti separati
  (`tangenta-templates`, `tangenta-fonts`, `tangenta-models`) che vengono installati insieme per impostazione predefinita.
- **Flatpak** in due varianti: con modelli, font e trasferimento di stile, oppure in aggiunta con tutti i modelli IA
  per computer senza accesso a Internet.

### Correzioni
- **Testo su tracciato dopo la copia**: i file con numeri di oggetto duplicati (ad es. creati da script) spostavano il
  testo su tracciato su un altro oggetto, anche su un'altra pagina. TANGENTA ora ripara questi file all'apertura e lo
  segnala; le copie create con **Duplica**, **Incolla** o **Duplica pagina** seguono il proprio tracciato, clone o
  connettore copiato.
- **Schermi 4K**: le foto di grandi dimensioni venivano mostrate in modo incompleto durante lo zoom (mancava una
  striscia in basso o di lato) e venivano caricate con una risoluzione inutilmente alta.
- Esportazione PDF/A su Fedora e RHEL, l'**Assistente di scontorno** con font di sistema larghi, il grassetto con i
  font variabili, i nomi di font con uno spessore («Sniglet ExtraBold»).
- Esportazione PDF nel formato di pagina esatto, SuperTrace mantiene il testo piccolo nel suo colore.
- Molte correzioni emerse durante la registrazione dei video tutorial e dai test di rilascio automatici, che ora
  vengono eseguiti anche su ogni distribuzione Linux supportata e su uno schermo 4K simulato.

### Pacchetti
| File | Sistema |
|---|---|
| `TANGENTA-0.94-x64-setup.exe` | Windows 10/11, setup con procedura guidata, scarica i modelli IA (`/quiet`, `/passive`) |
| `TANGENTA-0.94-x64-setup-offline.exe` | Windows 10/11, setup con procedura guidata e modelli IA inclusi |
| `TANGENTA-0.94-x64.msi` | Windows, distribuzione in rete (`msiexec /i … /qn MODELS=… FONTS=…`) |
| `TANGENTA-0.94-macos.pkg` | macOS 13 o successivo, programma di installazione con modelli, font e modelli IA a scelta |
| `TANGENTA-0.94-macos.dmg` | macOS 13 o successivo, solo il programma |
| `tangenta_0.94-1.debian13_amd64.deb` ecc. | Debian 12/13, Ubuntu 24.04/26.04, più `tangenta-templates`, `tangenta-fonts`, `tangenta-models` |
| `tangenta-0.94-1.fc43.x86_64.rpm` ecc. | Fedora 43, AlmaLinux/Rocky/RHEL 9 e 10, openSUSE Tumbleweed/Leap 16, più i tre pacchetti aggiuntivi |
| `TANGENTA-0.94-x86_64.flatpak` | qualsiasi sistema Linux con Flatpak |
| `TANGENTA-0.94-x86_64-models.flatpak` | lo stesso con tutti i modelli IA |

Le **funzioni IA** richiedono una propria chiave API (OpenAI o Google Gemini per la modifica e l'estensione delle
immagini, un qualsiasi fornitore supportato per la traduzione) oppure un abbonamento Claude per l'assistente; i costi
vengono fatturati dal fornitore.

**macOS:** la versione per Mac non è ancora autenticata (notarizzata) da Apple. Al primo avvio aprire
*Impostazioni di Sistema → Privacy e sicurezza* e fare clic su *Apri comunque*, oppure eseguire
`xattr -dr com.apple.quarantine /Applications/TANGENTA.app`.

**Windows:** i pacchetti non sono ancora firmati. Se Windows mostra «PC protetto da Windows», fare clic su
*Ulteriori informazioni* → *Esegui comunque*.

Somme di controllo: `SHA256SUMS-0.94.txt` (`sha256sum --ignore-missing -c SHA256SUMS-0.94.txt`).

### Un'alternativa gratuita a CorelDRAW
Cercate un'**alternativa gratuita a CorelDRAW** per Windows, macOS o Linux? TANGENTA funziona come sono abituati gli
utenti di CorelDRAW – menu, scorciatoie da tastiera, finestre mobili, SuperClip sul modello di PowerClip, SuperTrace
sul modello di PowerTRACE –, apre i file **CDR e CMX** e va ben oltre: documenti multilingue con traduzione tramite
IA, una vista libro, vero 3D con path tracing, un assistente IA che disegna vettori nel documento, modifica delle
immagini con l'IA e scontorno locale dello sfondo, tabelle con importazione da Excel – il tutto gratuito e open source
con licenza GPL.

*CorelDRAW, PowerClip e PowerTRACE sono marchi di Corel Corporation. TANGENTA è un progetto indipendente e non è
affiliato a Corel Corporation né da essa approvato.*
