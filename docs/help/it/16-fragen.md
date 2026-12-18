# Domande frequenti

Qui si trovano le risposte alle domande più comuni e un aiuto quando qualcosa non funziona come previsto.

## Installazione e avvio

### Windows segnala "PC protetto da Windows"

I pacchetti di installazione di TANGENTA non sono ancora firmati. Windows SmartScreen mostra quindi un avviso alla prima esecuzione del setup.

1. Nel messaggio, fare clic su **Ulteriori informazioni**.
2. Fare clic su **Esegui comunque**.

Scaricare TANGENTA solo da https://tangenta.ch o dalla pagina GitHub del progetto. Con il file `SHA256SUMS-<version>.txt` si può verificare che il file scaricato non sia stato alterato.

### macOS non apre TANGENTA

La versione per Mac non è ancora stata autenticata (notarizzata) da Apple. macOS rifiuta quindi il primo avvio.

1. Aprire **Impostazioni di Sistema > Privacy e sicurezza**.
2. Scorrere verso il basso e fare clic su **Apri comunque** accanto all'avviso su TANGENTA.

In alternativa, rimuovere l'attributo di quarantena nel Terminale:

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

Dopo di che TANGENTA si avvia normalmente. L'installazione è descritta nel capitolo [Primi passi](01-erste-schritte.md).

### L'interfaccia compare nella lingua sbagliata

TANGENTA segue la lingua del sistema; se non supporta quella lingua, compare in inglese. Scegliere la lingua sotto **Visualizza > Lingua** (in tedesco: Ansicht > Sprache). Ha effetto al successivo avvio del programma. Vedere [Personalizzare](13-anpassen.md).

### Icone e barre sono troppo piccole o troppo grandi

Impostare un altro livello sotto **Visualizza > Dimensioni interfaccia** (da 70% a 200%) oppure scegliere "Adatta alle dimensioni dello schermo". La modifica ha effetto dopo un riavvio.

### Come si viene a sapere delle nuove versioni?

**Aiuto > Cerca nuova versione …** chiede a GitHub (`api.github.com`) l'ultima release. Se l'opzione "Cerca nuove versioni all'avvio" sotto **Strumenti > Opzioni > Area di lavoro > Generale** è attivata, TANGENTA lo verifica a ogni avvio. Viene inviata solo la versione del programma; come per ogni richiesta, GitHub vede l'indirizzo IP. Se TANGENTA debba cercare da sé si sceglie nel setup; senza questa scelta TANGENTA chiede una volta dopo il primo avvio (vedere [Nuove versioni](01-erste-schritte.md#setup-updatecheck)). **Aiuto > Informazioni su TANGENTA …** mostra la versione installata.

### Come si modificano in seguito font, modelli o modelli IA? (Windows)

Aprire **Impostazioni > App > TANGENTA > Modifica** e nel setup scegliere **Modifica**. Le schede **Modelli IA**, **Font** e **Modelli** mostrano ciò che è installato; selezionare o deselezionare le caselle e fare clic su **Applica**. Se il setup non ha conservato una copia di sé, chiede il setup della versione installata oppure lo scarica. Vedere [Modificare, riparare o rimuovere in seguito](01-erste-schritte.md#setup-maintenance).

## IA

### Il campo dell'accesso IA è disattivato

Ciò riguarda la finestra di dialogo **Bitmap > Ottimizza immagine con IA …**. La selezione dell'accesso e il pulsante di richiesta sono in grigio e sotto compare "Nessun accesso IA adatto."

Causa: è stato configurato solo l'accesso "Claude (abbonamento tramite Claude Code)". Questo accesso funziona con l'Assistente IA, ma non può trasmettere immagini. L'elaborazione delle immagini richiede un accesso con una propria chiave API:

- Per "L'IA elabora l'immagine", un accesso a OpenAI o Google Gemini.
- Per "L'IA suggerisce i valori dei cursori", un accesso qualsiasi con chiave API (ad esempio Claude, OpenAI, Gemini od Ollama).

Per configurarne uno:

1. Nella finestra di dialogo, fare clic su **Configura …**. Si apre **Strumenti > Opzioni > Globale > IA**.
2. Fare clic su **Nuovo …**, scegliere il fornitore e inserire la propria chiave API.
3. Verificare l'accesso con **Prova** e chiudere le opzioni con OK.

Il fornitore fattura in base all'uso. I dettagli si trovano nei capitoli [Assistente IA](09-ki.md#dlg-ai-accounts) e [Bitmap](08-bitmaps.md#dlg-ai-image).

> **Suggerimento:** Lo scontorno locale nell'**Assistente di scontorno** (**Scontorna con IA**, "Locale, al pixel (offline)") non richiede un accesso IA.

### L'Assistente IA segnala che Claude Code non è installato o non è stato effettuato l'accesso

L'accesso "Claude (abbonamento tramite Claude Code)" usa il programma Claude Code con il proprio abbonamento Claude (Pro o Max).

1. Installare Claude Code (claude.com/claude-code).
2. Aprire **Strumenti > Opzioni > Globale > IA**, selezionare l'accesso e fare clic su **Accedi**. L'accesso avviene in una finestra separata e nel browser.
3. Fare poi clic su **Prova**.

Se TANGENTA non trova Claude Code, inserire il percorso nel campo "Percorso di Claude Code:". Se il campo è vuoto, TANGENTA cerca da sé (PATH, npm, `~/.local/bin`).

[Video: Configurare e usare l'IA in TANGENTA – logo, testo e foto su richiesta](https://www.youtube.com/watch?v=38FLp_RBsBg)

### Si può annullare ciò che l'IA ha modificato?

Sì. Un solo `Ctrl+Z` annulla tutto ciò che l'Assistente IA modifica in una risposta. Se non si vuole che apporti modifiche, togliere il segno di spunta "può modificare" nella finestra dell'IA. L'impostazione predefinita si trova sotto **Strumenti > Opzioni > Globale > IA**: "L'IA può modificare il documento (predefinito nella finestra IA)".

## Immagini

### Lo scontorno locale segnala "ONNX Runtime non trovato"

Lo scontorno locale richiede la libreria ONNX Runtime (versione 1.16 o successiva). Dalla versione 0.93 è inclusa nei pacchetti per Windows, Linux (.deb e Flatpak) e Mac con Apple silicon. Se manca comunque, TANGENTA segnala: "ONNX Runtime non trovato." Ciò riguarda:

- **Mac con processore Intel**: il pacchetto ufficiale di ONNX Runtime non contiene una build per questi computer. Installare ONNX Runtime da sé, ad esempio tramite Homebrew, in modo che `libonnxruntime.dylib` possa essere trovata.
- **Versioni compilate da sé**: installare ONNX Runtime tramite il gestore di pacchetti, in modo che `libonnxruntime.so.1` possa essere trovata.
- **Un'altra posizione**: impostare la variabile d'ambiente `VEK_ONNXRUNTIME` sul percorso completo della libreria prima di avviare TANGENTA.

L'Assistente di scontorno e l'elaborazione delle immagini con l'IA funzionano anche senza ONNX Runtime.

Al primo uso dello scontorno locale, TANGENTA scarica inoltre una volta il modello di scontorno (circa 224 MB) e lo chiede prima. Vedere [Bitmap](08-bitmaps.md#dlg-cutout).

### I file EPS o PostScript non si aprono

Per i file EPS, PS e i file AI più vecchi, TANGENTA usa il programma Ghostscript. È incluso nei pacchetti per Windows. Su Linux e macOS installare Ghostscript da sé, ad esempio con `sudo apt install ghostscript` o tramite Homebrew. Se TANGENTA segnala "Impossibile avviare Ghostscript.", il programma manca o non si trova nel percorso di ricerca.

### Lo scontorno o l'aumento della risoluzione richiede molto tempo

Questi modelli IA calcolano sul proprio computer. Su una scheda grafica sono molte volte più veloci che sul processore. Controllare in **Strumenti > Opzioni > Globale > IA** il campo **Scheda grafica per i modelli IA:**; **Automatico** usa la scheda dedicata con più memoria (vedere [Scheda grafica per i modelli IA](09-ki.md#ai-gpu)). Se la barra di stato segnala che un modello continua a calcolare sul processore, la memoria della scheda non basta per quel modello. Con **Aumenta risoluzione con IA**, senza scheda grafica scegliere **Veloce**: è circa dieci volte più rapido di **Qualità migliore (foto)**.

### Uno screenshot incollato è più piccolo del previsto

TANGENTA riduce le immagini grandi provenienti dagli appunti alle dimensioni della pagina durante l'incollaggio. Ridimensionare poi l'immagine alla dimensione desiderata. Vedere [Appunti](02-oberflaeche.md#clipboard).

## Uso

### Un tasto come Space o i tasti freccia non funziona

Questi tasti funzionano solo quando l'area di disegno ha lo stato attivo. Se il cursore si trova in un campo della barra delle proprietà o di una finestra mobile, il tasto appartiene a quel campo. Fare clic una volta sull'area di disegno e riprovare.

Mentre si digita un testo, i tasti appartengono inoltre allo strumento Testo. Passare prima allo strumento Puntatore.

### Mancano menu, strumenti e finestre mobili

Probabilmente si sta lavorando nella prospettiva «Semplice», che mostra solo menu brevi, la barra laterale e la barra contestuale. Fare clic in alto a destra accanto ai menu sul pulsante **Semplice** e scegliere **Avanzato**, oppure fare clic, in un menu, su **Tutti i comandi: passa ad «Avanzato»**. Il documento resta invariato. Le scorciatoie da tastiera, del resto, funzionano in entrambe le prospettive. Vedere [Lavorare in modo semplice](21-einfach.md#simple-perspectives).

### Una finestra mobile è scomparsa

Mostrarla di nuovo tramite **Finestra > Finestre mobili**. Se più finestre mobili sono impilate come schede, fare clic sulla scheda verticale sul bordo destro.

### Un campo nelle opzioni è disattivato

I campi in grigio appartengono a funzioni che TANGENTA non ha ancora. La loro descrizione comando dice "In arrivo in una versione successiva di TANGENTA".

### La finestra principale non risponde mentre le opzioni sono aperte

È voluto: mentre **Strumenti > Opzioni** è aperto, restano utilizzabili solo le barre degli strumenti personalizzate, in modo da potervi trascinare i comandi. Chiudere le opzioni con OK o Annulla.

### Quanti passaggi si possono annullare?

150 per impostazione predefinita. Il numero si imposta sotto **Strumenti > Opzioni > Area di lavoro > Generale** nel campo "Normale:".

## File e impostazioni

### Dove si trovano i backup automatici?

TANGENTA esegue il backup dei documenti modificati ogni 20 minuti come `AutoBackup_of_<name>.vek`, per impostazione predefinita nella cartella temporanea dell'utente. Al salvataggio colloca inoltre la versione precedente accanto al file come `Backup_of_<file name>`. Entrambe le cose si impostano sotto **Strumenti > Opzioni > Area di lavoro > Salvataggio**.

### Dove memorizza TANGENTA le sue impostazioni?

Le impostazioni (opzioni, scorciatoie, barre degli strumenti personalizzate, posizioni delle finestre, lingua, dimensioni dell'interfaccia, accessi IA e chiavi API) vengono memorizzate per utente:

| Sistema | Posizione |
|---|---|
| Windows | Registro di sistema sotto `HKEY_CURRENT_USER\Software\Tangenta\Tangenta` |
| macOS | `~/Library/Preferences/com.tangenta.Tangenta.plist` |
| Linux | `~/.config/Tangenta/Tangenta.conf` |
| Linux, Flatpak | `~/.var/app/ch.tangenta.Tangenta/config/Tangenta/Tangenta.conf` |

Altri file si trovano nella cartella dei dati dell'utente: la cartella degli script `Skripte`, il dizionario utente `benutzerwoerterbuch.txt`, i tratti personalizzati per Supporto artistico e la cronologia dell'Assistente IA.

| Sistema | Cartella dei dati |
|---|---|
| Windows | `%APPDATA%\Tangenta\Tangenta` |
| macOS | `~/Library/Application Support/Tangenta/Tangenta` |
| Linux | `~/.local/share/Tangenta/Tangenta` |

Il modello di scontorno viene memorizzato nella cartella dei dati locale, nella sottocartella `models` (su Windows `%LOCALAPPDATA%\Tangenta\Tangenta\models`).

> **Attenzione:** Le chiavi API sono memorizzate in queste impostazioni. Non condividere i file delle impostazioni.

### Come si riporta TANGENTA alle impostazioni predefinite?

Uscire da TANGENTA ed eliminare la voce del registro di sistema o il file delle impostazioni indicati sopra. Al successivo avvio, TANGENTA parte con le impostazioni predefinite. Vengono eliminati anche scorciatoie personalizzate, barre degli strumenti e accessi IA.

Ripristinare solo le scorciatoie è più semplice: **Strumenti > Opzioni > Area di lavoro > Personalizzazione > Comandi**, scheda Scelte rapide da tastiera, **Ripristina tutto**.

### I file .vek non si aprono con un doppio clic?

Su Windows, i tipi di file si associano sotto **Strumenti > Opzioni > Globale > Filtri > Associa**. Un segno di spunta su "VEK (TANGENTA)" rende TANGENTA il programma predefinito per i file `.vek`. SVG, NEF e PNG compaiono in Esplora risorse sotto "Apri con" senza sostituire il programma predefinito esistente. Su macOS e Linux, il pacchetto dell'applicazione o il file desktop assegna i tipi di file.

### Esplora risorse non mostra l'anteprima dei file .vek?

Su Windows il setup configura le miniature e il riquadro di anteprima (in Esplora risorse `Alt+P`) per i disegni `.vek` e i modelli `.vte`. Entrambi mostrano l'immagine di anteprima che TANGENTA scrive nel file al salvataggio. I file senza immagine di anteprima, ad esempio quelli generati da script, mostrano nel riquadro di anteprima «Nessuna anteprima salvata»; aprirli e salvarli una volta con TANGENTA.

### Quali opzioni della riga di comando esistono?

`tangenta --help` mostra le opzioni senza aprire una finestra:

| Comando | Effetto |
|---|---|
| `tangenta file …` | apre i file (anche i link `tangenta:`) |
| `tangenta --mcp` o `--mcp=PORT` | attiva l'[interfaccia MCP](09-ki.md#dlg-mcp) |
| `tangenta --template-refresh …` | strumento per i modelli: ricalcola l'immagine di anteprima, scrive un rapporto; senza finestra |
| `tangenta --install-fonts`, `--remove-fonts`, `--apply-fonts` | installa o rimuove i font (per il setup) |

TANGENTA segnala un'opzione sconosciuta e si chiude, invece di interpretarla come nome di file.

### Si possono aprire file CorelDRAW?

Sì. **File > Apri …** legge i file CDR e CMX come curve e testo modificabili. Vedere [File](12-dateien.md#cdr).

## Altro aiuto

- Video tutorial: https://tangenta.ch/tutorials.html
- Segnalare errori e fare proposte: **Aiuto > Invia feedback …** (vedere [Invia feedback](00-index.md#dlg-feedback)), https://tangenta.ch/feedback.html oppure https://github.com/roli8200/tangenta/issues
