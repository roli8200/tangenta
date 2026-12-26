# Lavorare in modo semplice

TANGENTA offre due modi di lavorare. In «Semplice» si creano volantini, manifesti, biglietti e post per i social media con pochi clic: modelli, forme, testi e foto si trovano in una barra a sinistra, basta fare clic su di essi o trascinarli sulla pagina. «Avanzato» è l'interfaccia completa con tutti gli strumenti, i menu e le finestre mobili. Questo capitolo spiega «Semplice» passo dopo passo.

> **Procedura:** un volantino dalla pagina iniziale fino al PDF per la tipografia è descritto in [Creare un volantino in «Semplice»](18-ablaeufe.md#workflow-flyer-simple).

## Due modi di lavorare: Semplice e Avanzato {#simple-perspectives}

Una **prospettiva** è un ambiente di lavoro salvato. Stabilisce solo che cosa si vede nella finestra: barre, menu e finestre mobili. Non modifica mai il documento.

| Prospettiva | Per chi | Che cosa si vede |
|---|---|---|
| **Semplice** | principianti, scuole, associazioni, creazioni veloci | barra laterale con modelli, elementi, testo e foto, una barra contestuale essenziale, la striscia delle pagine e **File > Scarica …**; menu brevi |
| **Avanzato** | chi lavora con la grafica vettoriale classica | tutti gli strumenti, i menu, le finestre mobili e la tavolozza colori come prima |

Entrambe le prospettive lavorano sullo stesso documento. Selezione, passaggi di annullamento e opzioni restano invariati al cambio. Si può quindi cambiare nel mezzo del lavoro, ad esempio per un singolo comando, e poi tornare indietro.

Per chi cambia programma ci sono inoltre le prospettive **Adobe® Illustrator®** e **Adobe® InDesign®**: tutti i comandi di «Avanzato», disposti e con le scorciatoie da tastiera come nel programma abituale (vedere [Per chi cambia](#perspective-adobe)).

### Cambiare prospettiva

- **In alto a destra accanto ai menu** un pulsante mostra la prospettiva in cui ci si trova, ad esempio **Avanzato**. Un clic apre l'elenco di tutte le prospettive: **Semplice**, **Avanzato**, in **Per chi cambia** le prospettive [Adobe® Illustrator® e Adobe® InDesign®](#perspective-adobe), le proprie prospettive e i comandi per salvare, ripristinare ed eliminare. Un clic su una prospettiva la attiva.
- **Finestra > Prospettiva** contiene lo stesso elenco.
- In «Semplice» ogni menu termina con **Tutti i comandi: passa ad «Avanzato»**.

Ogni prospettiva ricorda la propria disposizione di barre e finestre mobili. Ciò che si imposta in «Avanzato» resta lì, anche se nel frattempo si lavora in «Semplice».

### La domanda alla creazione e all'apertura

Quando si crea o si apre un documento, TANGENTA chiede nella finestra **Scegli la prospettiva**: «Come vuoi lavorare a «Nome»?». Questo vale per **File > Nuovo**, **Nuovo da modello …**, **Apri …**, i file aperti di recente, la pagina iniziale e i file trascinati nella finestra.

1. Fare clic su **Semplice** o **Avanzato**. La prospettiva in cui ci si trova è preselezionata; `Enter` la conferma.
2. Se non si vuole più vedere la domanda, selezionare prima la casella **Non chiedere più**. TANGENTA apre allora sempre nella prospettiva attuale.

Sotto i due pulsanti si trova il collegamento **Venite da Adobe Illustrator o InDesign? …**, che mostra altri due pulsanti: **Adobe® Illustrator®** e **Adobe® InDesign®**. Se una delle due è la prospettiva attuale, i pulsanti sono già visibili.

La domanda non compare quando si importa in un documento aperto, con la stampa unione e con il ripristino dopo un arresto anomalo.

In **Strumenti > Opzioni > Area di lavoro > Generale**, gruppo **Prospettiva**:

| Campo | Effetto | Predefinito |
|---|---|---|
| **Prospettiva all’avvio:** | **Semplice**, **Avanzato**, **Ultima usata**, **Adobe® Illustrator®** oppure **Adobe® InDesign®** | Ultima usata |
| **Chiedi la prospettiva quando si crea o si apre un documento** | riattiva la domanda dopo che si è scelto «Non chiedere più» | attivato |

Chi avvia TANGENTA per la prima volta o proviene da una versione precedente inizia in «Avanzato», a meno che l'impostazione predefinita del computer non indichi altro (vedere sotto).

### Prospettive personalizzate

La disposizione di barre e finestre mobili si può salvare con un nome proprio, ad esempio «Avanzato» con la Gestione oggetti aperta, con il nome «Foto».

| Comando in **Finestra > Prospettiva** | Effetto |
|---|---|
| **Salva prospettiva con nome …** | salva la disposizione attuale con un nome; si basa sulla prospettiva attuale (Semplice, Avanzato, Adobe® Illustrator® o Adobe® InDesign®) |
| nome di una prospettiva personalizzata | passa a quella prospettiva |
| **Ripristina prospettiva** | riporta barre e finestre mobili della prospettiva attuale alla disposizione di fabbrica |
| **Elimina prospettiva personalizzata …** | elimina una prospettiva personalizzata |

Le prospettive personalizzate compaiono nell'elenco del pulsante in alto a destra e in **Finestra > Prospettiva**. Se è scelta una prospettiva personalizzata, il pulsante ne mostra il nome (abbreviato se è molto lungo); il suo tooltip indica la prospettiva su cui si basa.

### Impostazione predefinita per tutti gli utenti di un computer

Scuole, associazioni e aziende possono stabilire in quale prospettiva TANGENTA si avvia per i nuovi utenti e se pone la domanda alla creazione e all'apertura.

| Valore | Significato |
|---|---|
| `DefaultPerspective` | `Simple` (Semplice), `Advanced` (Avanzato), `Illustrator` (Adobe® Illustrator®) o `InDesign` (Adobe® InDesign®): vale per ogni utente che non ha ancora usato una prospettiva (con «Prospettiva all’avvio: Ultima usata», l'impostazione predefinita) |
| `AskPerspective` | `1` o `0`: impostazione predefinita per «Chiedi la prospettiva quando si crea o si apre un documento»; ogni utente può cambiarla nelle opzioni |

- **Windows:** durante l'installazione con `PERSPECTIVE=Simple` e `ASKPERSPECTIVE=0`, ad esempio `TANGENTA-0.95-x64-setup.exe /quiet PERSPECTIVE=Simple ASKPERSPECTIVE=0`. Il setup scrive i valori in `HKLM\Software\TANGENTA` (vedere [Installazione](01-erste-schritte.md#setup-silent)).
- **Linux:** nel file `/etc/tangenta/tangenta.ini`, nella sezione `[Perspective]`; il Flatpak legge lo stesso file del computer.
- **macOS:** con le stesse chiavi in `/Library/Preferences/ch.tangenta.Tangenta.plist` o in un profilo di configurazione.

```ini
# /etc/tangenta/tangenta.ini
[Perspective]
DefaultPerspective=Simple
AskPerspective=0
```

## Per chi cambia: Adobe® Illustrator® e Adobe® InDesign® {#perspective-adobe}

Chi finora ha lavorato con Adobe Illustrator o Adobe InDesign si orienta subito nelle prospettive **Adobe® Illustrator®** e **Adobe® InDesign®**: barre e finestre mobili si trovano dove si trovano nel programma abituale e valgono le scorciatoie da tastiera abituali. Entrambe le prospettive hanno tutti i comandi e i menu di «Avanzato»; cambiano solo la disposizione e le scorciatoie da tastiera.

| Prospettiva | Per chi | Che cosa cambia rispetto ad «Avanzato» |
|---|---|---|
| **Adobe® Illustrator®** | chi ha creato illustrazioni, loghi e grafiche con Illustrator | strumenti a sinistra in una colonna, la barra delle proprietà in alto come pannello di controllo, pannelli a destra, scorciatoie da tastiera come in Illustrator |
| **Adobe® InDesign®** | chi ha impaginato opuscoli, riviste e documenti di più pagine con InDesign | pagine e livelli in alto a destra, stili e proprietà del testo sotto, scorciatoie da tastiera come in InDesign |

### Cambiare prospettiva {#perspective-adobe-switch}

- **In alto a destra accanto ai menu:** il pulsante con la prospettiva attuale apre l'elenco delle prospettive; in **Per chi cambia** si trovano **Adobe® Illustrator®** e **Adobe® InDesign®**. Se una delle due è scelta, il pulsante ne mostra il nome.
- **Finestra > Prospettiva** contiene lo stesso elenco.
- Nella domanda alla creazione e all'apertura, il collegamento **Venite da Adobe Illustrator o InDesign? …** mostra le due prospettive come due pulsanti aggiuntivi.
- In **Strumenti > Opzioni > Area di lavoro > Generale** si può scegliere in **Prospettiva all’avvio:** anche **Adobe® Illustrator®** o **Adobe® InDesign®**.

Documento, selezione e passaggi di annullamento restano invariati al cambio. Ogni prospettiva ricorda la propria disposizione di barre e finestre mobili; **Finestra > Prospettiva > Ripristina prospettiva** ripristina la disposizione di fabbrica. **Salva prospettiva con nome …** crea una prospettiva personalizzata basata su Illustrator o InDesign; ha le stesse scorciatoie da tastiera.

### Scorciatoie da tastiera {#perspective-adobe-keys}

Valgono le scorciatoie da tastiera predefinite per Windows del programma abituale, nella misura in cui TANGENTA ha un comando che fa la stessa cosa. Le tabelle complete si trovano in [Scorciatoie da tastiera per chi cambia](15-tastenkuerzel.md#keys-switchers).

- Se il programma abituale assegna un tasto che TANGENTA usa altrimenti per qualcos'altro, vale il tasto del programma abituale, ma solo in questa prospettiva. Esempio: in «Avanzato» `F6` sceglie il rettangolo, in «Adobe® Illustrator®» apre il colore del riempimento; lì il rettangolo si ottiene con `M`.
- Tutte le altre scorciatoie da tastiera di TANGENTA restano valide, ad esempio `F10` per lo strumento Forma.
- I menu e i tooltip degli strumenti mostrano le scorciatoie attualmente valide.
- Le singole lettere come `V`, `A`, `P`, `T` o `M` non hanno mai effetto mentre si digita del testo o un campo di inserimento ha il cursore.
- Le scorciatoie seguono la panoramica di Adobe per Windows con tastiera americana. Caratteri come `[`, `]`, `;` o `'` si trovano in altre posizioni sulle tastiere italiane e svizzere; se una scorciatoia non è raggiungibile, scegliere il comando dal menu.

### Adobe® Illustrator® {#perspective-illustrator}

| Area | Posizione | In Illustrator corrisponde a |
|---|---|---|
| Barra dei menu | in alto | tutti i menu di «Avanzato» |
| Barra delle proprietà | sotto i menu, su tutta la larghezza | pannello Controllo |
| Casella degli strumenti | a sinistra, una colonna | barra degli strumenti |
| Finestre mobili in alto a destra | **Proprietà oggetto**, **Gestione oggetti**, **Pagine** | Proprietà, Livelli, Tavole da disegno |
| Finestre mobili in basso a destra | **Trasformazioni**, **Modellatura**, **Gestione simboli** | Trasforma, Elaborazione tracciati, Simboli |
| Tavolozza colori | all'estrema destra | Campioni |
| Pagine e barra di stato | in basso | barra di stato |

La barra standard e la tavolozza del documento sono nascoste, come nel programma abituale. La tavolozza del documento si mostra con **Finestra > Tavolozza del documento**, la barra standard con un clic destro su una barra.

Ecco come si chiamano in TANGENTA i comandi abituali:

| In Illustrator | In TANGENTA |
|---|---|
| Crea maschera di ritaglio (`Ctrl+7`) | **Effetti > SuperClip > Inserisci nella cornice …**: poi fare clic sulla cornice |
| Tracciato composto (`Ctrl+8`) | **Disponi > Combina** |
| Crea profili (`Ctrl+Shift+O`) | **Disponi > Converti in curve** |
| Ripeti trasformazione (`Ctrl+D`) | **Modifica > Ripeti** |
| Vista Contorno (`Ctrl+Y`) | **Visualizza > Wireframe** attivato e poi di nuovo disattivato |
| Tavole da disegno | pagine (finestra mobile **Pagine**) |
| Allinea (`Shift+F7`) | finestra di dialogo **Disponi > Allinea e distribuisci > Allinea e distribuisci …** |
| Inserisci (`Ctrl+Shift+P`) | **File > Importa …** |
| Pacchetto | **File > Raccogli per l’output …** |

### Adobe® InDesign® {#perspective-indesign}

| Area | Posizione | In InDesign corrisponde a |
|---|---|---|
| Barra dei menu | in alto | tutti i menu di «Avanzato» |
| Barra delle proprietà | sotto i menu, su tutta la larghezza | pannello Controllo |
| Casella degli strumenti | a sinistra, una colonna | barra degli strumenti |
| Finestre mobili in alto a destra | **Pagine**, **Gestione oggetti** (con la pagina master in cima) | Pagine con pagine mastro, Livelli |
| Finestre mobili in basso a destra | **Stili**, **Proprietà testo**, **Proprietà oggetto** | Stili di paragrafo e di carattere; Carattere, Paragrafo e Contorna con testo; Traccia e Colore |
| Righelli e linee guida | sul bordo dell'area di disegno | Righelli e guide (`Ctrl+R`, `Ctrl+;`) |
| Tavolozza colori | all'estrema destra | Campioni |
| Pagine e barra di stato | in basso | navigazione delle pagine |

Righelli e linee guida sono attivati di fabbrica; **Visualizza > Righelli** e **Visualizza > Linee guida** valgono allo stesso modo in tutte le prospettive.

| In InDesign | In TANGENTA |
|---|---|
| Inserisci (`Ctrl+D`) | **File > Importa …** |
| Passo e ripeti (`Ctrl+Alt+U`) | **Modifica > Duplicazione multipla …** |
| Stili di paragrafo e di carattere (`F11`, `Shift+F11`) | finestra mobile **Stili** |
| Contorna con testo (`Ctrl+Alt+W`) | finestra mobile **Proprietà testo**, gruppo **Avvolgimento testo** |
| Aggiungi pagina (`Ctrl+Shift+P`) | **Layout > Inserisci pagina** |
| Pagine mastro | la pagina master, in cima alla finestra mobile **Gestione oggetti**; **Disponi > Sposta nella pagina master** |
| Pacchetto (`Ctrl+Shift+Alt+P`) | **File > Raccogli per l’output …** |

### Avviso sui marchi {#perspective-adobe-trademarks}

Adobe, Illustrator e InDesign sono marchi di Adobe Inc. TANGENTA non ha alcun legame con Adobe.

## La finestra in «Semplice» {#simple-window}

| Area | Posizione | A cosa serve |
|---|---|---|
| Barra dei menu | in alto | menu brevi con i comandi principali, a destra il cambio di prospettiva |
| [Barra superiore](#simple-topbar) | sotto | Home, Annulla, nome e formato del documento, **Ridimensiona …**, **Cerca**, **Opzioni** (ingranaggio) |
| [Barra contestuale](#simple-context) | sotto | colore, carattere, dimensione e altro per ciò che è selezionato; inoltre il breve [menu contestuale](#simple-contextmenu) con il tasto destro del mouse |
| [Barra laterale](#simple-sidebar) | a sinistra | modelli, marchio, layout, elementi, testo, foto, ricerca immagini, IA, etichette e livelli |
| Area di disegno | al centro | la pagina |
| [Striscia delle pagine](#simple-pages) | a destra (o in basso) | tutte le pagine come miniature, nuove pagine, zoom |
| Barra di stato | in fondo | posizione del mouse, informazioni sulla selezione, messaggi |

### Menu e scorciatoie da tastiera {#simple-menus}

I menu in «Semplice» mostrano solo i comandi principali:

| Menu | Comandi |
|---|---|
| **File** | Nuovo, Nuovo da modello, Apri, File recenti, Salva, Salva con nome, Salva come modello, **Ridimensiona …**, **Scarica …**, **Controlla prima della stampa …**, Condividi come PDF, Esporta, Stampa, Esci |
| **Modifica** | Annulla, Ripeti, Taglia, Copia, Incolla, Duplica, Elimina, Seleziona tutto, **Link …** (`Ctrl+H`), **Testo alternativo …** |
| **Inserisci** | Immagine da file, Immagine dalla ricerca, Genera immagine con IA, Crea nuova tabella, Grafico, Codice QR, Codice a barre, QR-fattura svizzera, Etichette, Mockup |
| **Visualizza** | Zoom avanti, Zoom indietro, Zoom sulla pagina, Vista libro, **Pagine a destra** o **Pagine in basso**, **Mostra margine di sicurezza**, Linee guida, **Colonne e margini …**, Lingua |
| **Disponi** | spostare avanti e indietro, Raggruppa, Annulla raggruppamento |
| **Finestra** | Prospettiva, **Opzioni …** (`Ctrl+J`) |
| **Aiuto** | come in «Avanzato» (in cima la **Ricerca comandi …**), in più **Mostra di nuovo i suggerimenti** |

Tutte le scorciatoie da tastiera valgono in entrambe le prospettive, anche quelle dei comandi che mancano nei menu brevi: `Ctrl+Z` annulla, `F6` sceglie lo strumento Rettangolo, `Ctrl+Q` converte in curve. In «Semplice» si aggiungono le [lettere T, R, C e L](#simple-letters).

Ciò che i menu brevi non mostrano si trova con la [Ricerca comandi](#simple-command-search): premere `/` o `Ctrl+F` e digitare che cosa si vuole fare.

## La pagina iniziale {#simple-start}

La pagina iniziale aiuta a cominciare: chiede «Che cosa vuoi creare?» e mostra formati e modelli su cui fare clic. Compare in entrambe le prospettive quando non è aperto alcun documento (ad esempio dopo la chiusura dell'ultimo documento o all'avvio con **Schermata di benvenuto**). In «Semplice» il pulsante **Home** nella barra superiore la apre in qualsiasi momento sopra il documento; un secondo clic riporta indietro.

**Cercare:** digitare nel campo di ricerca che cosa si vuole creare, ad esempio «manifesto festa d'estate», «buono» o «biglietto da visita». La ricerca trova formati e modelli per nome, categoria e parola chiave, anche senza accenti («festivita» trova «festività»). I risultati compaiono già durante la digitazione. `Enter` apre il primo risultato, la freccia in giù salta nei risultati.

**Formati:** un clic crea un documento vuoto di queste dimensioni. Con i formati in pixel i righelli mostrano pixel.

| Formato | Dimensioni |
|---|---|
| Manifesto A3 | 297 × 420 mm |
| Volantino A5 | 148 × 210 mm |
| Biglietto da visita | 85 × 55 mm |
| Invito A6 | 105 × 148 mm |
| Calendario A3 orizzontale | 420 × 297 mm |
| Post Instagram | 1080 × 1350 px |
| Presentazione 16:9 | 1920 × 1080 px |
| Etichette | Foglio con etichette, vedere [Etichette](#simple-labels) |

**Pagina vuota:** La riga più discreta sotto crea un documento vuoto in un formato di carta: **A3**, **A4**, **A5** e **A6**; se Windows è impostato su Stati Uniti o Canada, anche **Letter** e **Legal**. Il selettore **Verticale | Orizzontale** ruota l’anteprima delle schede e la nuova pagina (A4 orizzontale = 297 × 210 mm); TANGENTA ricorda la scelta. **Dimensione personalizzata …** alla fine della riga apre la finestra di dialogo [Crea nuovo documento](01-erste-schritte.md#dlg-new-document). La ricerca trova anche questi formati («A4», «vuota»).

**A sinistra** ci sono **Nuovo documento …**, **Nuovo da modello …** e **Apri …**, sotto i file aperti di recente e la guida (**Primi passi**, **Video tutorial**). I file si possono anche semplicemente trascinare sulla pagina iniziale.

**I modelli** si trovano a destra, con il loro numero:

- I pulsanti delle categorie (**Tutti**, Volantini, Biglietti, Calendari … e **Modelli personali**) mostrano solo quella categoria.
- In **Colore:** si sceglie un colore principale (Rosso, Arancione, Giallo, Verde, Blu, Viola, Scuro, Chiaro). Restano i modelli la cui anteprima ha soprattutto quel colore. Un secondo clic rimuove il filtro.
- Un clic su un modello lo apre come nuovo documento senza titolo. Il modello stesso resta invariato.
- I modelli con più pagine ne sfogliano le pagine al passaggio del mouse («2 di 4»).
- La stella in alto a destra su un modello lo aggiunge ai preferiti; il pulsante **Preferiti** accanto a **Tutti** mostra solo questi (gli stessi preferiti della scheda [Modelli](#simple-vorlagen)).
- Se non sono installati modelli, qui è indicato dove TANGENTA li ha cercati, con **Scegli cartella …** e **Installa i modelli con il programma di installazione …**.

> **Suggerimento:** Dove si trovano i modelli e come crearne di propri è spiegato in [Modelli](12-dateien.md#templates).

## La barra superiore {#simple-topbar}

La barra superiore esiste solo in «Semplice». Da sinistra a destra:

| Parte | Effetto |
|---|---|
| **Home** | mostra la [pagina iniziale](#simple-start) sopra il documento; un secondo clic riporta indietro |
| Annulla, Ripeti | come `Ctrl+Z` e `Ctrl+Shift+Z` |
| **Seleziona**, **Modifica tracciato** | i due strumenti: **Seleziona** (freccia) seleziona, sposta, ridimensiona, ruota e allunga; **Modifica tracciato** modifica i punti e le curve di una forma o di una linea (come lo strumento Forma `F10` in «Avanzato»). Dopo aver scritto, un clic accanto al testo o `Esc` riporta a Seleziona |
| Nome e formato | nome del documento e formato della pagina corrente, ad esempio «A3 Verticale · 297 × 420 mm» |
| **Ridimensiona …** | lo stesso documento in un altro formato, vedere [Ridimensiona](#simple-resize) |
| **Ridimensiona …** | in un [documento di etichette](#simple-labels) anche la dimensione di tutte le etichette; il foglio si cambia nella scheda **Etichette** sotto **1 Foglio** (**Cambia foglio …**), **Inserisci campo** è sotto **3 Progettazione** |
| **Cerca** | apre la [Ricerca comandi](#simple-command-search): trovare qualsiasi comando e la guida, anche con `/` |
| **Opzioni** (ingranaggio, all'estrema destra) | apre le [Opzioni](20-optionen.md): impostazioni per programma e documento. Lo stesso fa **Finestra > Opzioni …** (`Ctrl+J`); anche la Ricerca comandi trova «Opzioni» |

## La barra laterale {#simple-sidebar}

La barra laterale a sinistra contiene tutto ciò che si porta sulla pagina. È formata da una stretta fila con dieci schede e dall'area accanto, che mostra la scheda scelta. Se la finestra è bassa, i pulsanti della fila diventano più piccoli e alla fine mostrano solo la loro icona; il nome compare allora nel tooltip.

| Scheda | Contenuto |
|---|---|
| [Modelli](#simple-vorlagen) | composizioni pronte per la pagina, come nuova pagina o come nuovo documento |
| [Marchio](#simple-marke) | colori del marchio, caratteri, loghi e stili di paragrafo del pacchetto CI; [branding, colori e caratteri](#simple-marke-styles) per tutto il documento |
| [Layout](#simple-layouts) | layout di base con aree foto, testi e campiture per la pagina corrente |
| [Elementi](#simple-elemente) | forme, linee, icone, adesivi, cornici foto, griglie, grafici, sfondi, tabella, codice QR |
| [Testo](#simple-text) | titolo, sottotitolo, testo, gli stili di paragrafo del documento e [combinazioni di caratteri](#simple-text-combos) pronte |
| [Foto](#simple-fotos) | immagini proprie e le immagini che sono già nel documento |
| [Ricerca immagini](#simple-bildersuche) | foto e icone libere da Internet, con autore e licenza |
| [IA](#simple-ki) | disegnare, migliorare, estendere e scontornare immagini con l'IA, tradurre testi |
| [Etichette](#simple-labels) | foglio, elenco, progettazione e stampa di un documento di etichette; altrimenti **Crea etichette …** |
| [Livelli](#simple-ebenen) | gli oggetti della pagina come elenco: selezionare, ordinare, nascondere, bloccare |

Come si lavora con la barra laterale:

- **Fare clic** inserisce un elemento al centro della pagina visibile e lo seleziona.
- **Trascinare** lo colloca esattamente nel punto in cui si rilascia il pulsante del mouse.
- Un clic sulla scheda già aperta chiude l'area. La pagina ottiene così più spazio.
- Il pulsante **?** in alto nell'area apre la guida per quella scheda.

Ogni inserimento è un unico passaggio di annullamento. Colore, carattere e dimensione si cambiano poi in alto nella [barra contestuale](#simple-context).

## Modelli {#simple-vorlagen}

La scheda **Modelli** mostra come miniature i modelli delle cartelle dei modelli.

- **Cerca modelli**: il campo di ricerca trova gli stessi modelli della ricerca nella pagina iniziale.
- I pulsanti delle categorie restringono l'elenco; **Tutti** mostra di nuovo tutto.
- In alto, sotto **Adatti a …**, ci sono i modelli nel formato della pagina corrente, sotto, in **Altri modelli**, gli altri.
- **Preferiti:** passare con il mouse su un modello e fare clic sulla stella in alto a destra. Il modello compare allora in cima, in **Preferiti**; un secondo clic sulla stella lo toglie di nuovo.
- **Usati di recente** mostra i modelli applicati, inseriti o aperti di recente.
- Se un modello ha più pagine, ne sfoglia le pagine finché il mouse vi resta sopra; in basso a sinistra compare ad esempio «2 di 4».

Un clic su un modello apre un menu:

| Comando | Effetto |
|---|---|
| **Applica a questa pagina** | sostituisce gli oggetti della pagina corrente con una pagina del modello. Se il modello ha più pagine, si sceglie la pagina (ad esempio il retro di un volantino) nel sottomenu. Se il modello ha dimensioni diverse, viene adattato e centrato |
| **Inserisci come nuova pagina** | inserisce una pagina scelta o **Tutte le … pagine** del modello dopo la pagina corrente, nel formato pagina del documento |
| **Sostituisci tutte le pagine con queste … …** | solo per i modelli con più pagine: il documento riceve tutte le pagine del modello, le pagine esistenti vengono rimosse. TANGENTA chiede prima conferma (con **Non chiedere più**) |
| **Apri come nuovo documento** | apre il modello come nuovo documento senza titolo |
| **Tutte le pagine e modelli simili …** | apre la [vista dettagliata](#simple-vorlagen-details) |
| **Aggiungi ai preferiti** | come la stella sulla miniatura |

Applicare, inserire e sostituire sono ciascuno un passaggio di annullamento.

**Nessun modello trovato:** se non sono ancora installati modelli, la scheda mostra, invece di un elenco vuoto, in quale cartella TANGENTA li ha cercati. **Scegli cartella …** imposta la cartella dei modelli come **Strumenti > Opzioni > Globale > Modelli** (vedere [Cartelle dei modelli](12-dateien.md#template-folders)); in Windows **Installa i modelli con il programma di installazione …** apre il setup installato con **Modifica**, dove si aggiungono i modelli, altrimenti la pagina di download su tangenta.ch. Lo stesso compare nella [pagina iniziale](#simple-start).

### Pagine e modelli simili {#simple-vorlagen-details}

La vista dettagliata mostra un modello in grande, con tutte le sue pagine:

1. In **Pagine** fare clic sulla pagina che serve. L'anteprima grande la mostra.
2. Scegliere il comando: **Applica la pagina … a questa pagina**, **Inserisci la pagina … come nuova pagina**, **Inserisci tutte le … pagine**, **Sostituisci tutte le pagine con queste … …** oppure **Apri come nuovo documento**.
3. La stella in alto a destra aggiunge il modello ai preferiti.

In **Modelli simili** ci sono modelli della stessa categoria, con lo stesso colore principale o nello stesso formato; un clic ne mostra i dettagli. **‹ Modelli** riporta all'elenco.

> **Suggerimento:** Già nell'elenco si vede che cosa contiene un modello con più pagine: se il puntatore del mouse resta sulla miniatura, il modello ne sfoglia le pagine («2 di 8»).

## Layout {#simple-layouts}

La scheda **Layout** imposta la pagina corrente con un layout di base: aree foto, testi e campiture, adatti al formato verticale, orizzontale o quadrato della pagina. Le miniature mostrano ogni layout nel formato della pagina e nei colori e caratteri del documento; le aree grigie con sfumatura rappresentano le foto.

- **Fare clic** imposta la pagina corrente, così come **trascinare** sulla pagina. È un unico passaggio di annullamento.
- Se sulla pagina c'è già qualcosa, TANGENTA chiede: **Aggiungi layout** mantiene gli oggetti esistenti, **Sostituisci pagina** li rimuove (uno [sfondo](#simple-elemente-backgrounds) bloccato resta), **Annulla** non modifica nulla. Con **Non chiedere più** la risposta vale d'ora in poi; **Chiedi di nuovo** in fondo alla scheda riattiva la domanda.
- **Inserire le foto:** trascinare una foto da [Foto](#simple-fotos), dalla [Ricerca immagini](#simple-bildersuche) o da Esplora file su un'area con «Trascina qui una foto». Con un doppio clic si sposta la foto all'interno dell'area.
- **Modificare i testi:** i testi sono testi di esempio nei caratteri del documento (con un pacchetto CI nei suoi stili di paragrafo). Un doppio clic seleziona il testo, poi basta iniziare a scrivere.
- **Cercare:** il campo in alto trova i layout per nome, tipo e occasione, ad esempio «3 foto», «al vivo», «citazione», «biglietto da visita» o «QR-fattura».
- La stella su una miniatura aggiunge un layout ai **Preferiti**; **Usati di recente** mostra i layout applicati di recente.

Ogni gruppo mostra i layout principali; **Mostra tutto ›** apre l'intero gruppo, **‹ Layout** riporta indietro. «Al vivo» significa che la foto arriva fino al bordo del foglio (nell'abbondanza), così dopo il taglio non resta un bordo bianco.

### Layout in «Avanzato» {#dlg-insert-layout}

In «Avanzato» e nelle prospettive per chi cambia programma, **Inserisci > Layout …** apre gli stessi layout nella finestra **Inserisci layout**: ricerca, gruppi, preferiti e «Usati di recente» come nella scheda. Un clic mette il layout sulla pagina corrente e chiude la finestra; se sulla pagina c’è già qualcosa, TANGENTA chiede come descritto sopra. **Chiudi** chiude senza modifiche. Per riempire un campo foto: selezionarlo, poi **Inserisci > Immagine da file …**. Il layout mette anche linee guida verdi sui bordi dei suoi campi: foto, testi e oggetti propri vi si agganciano con **Aggancia a > Linee guida**, anche dopo aver spostato o eliminato un campo. Le linee fanno parte del layout: se un nuovo layout sostituisce la pagina, spariscono con esso, e **Annulla** toglie insieme layout e linee. Le linee guida proprie restano.

### Collage di foto e griglia {#simple-layouts-photos}

Da uno a sedici campi foto: una foto grande, due affiancate o una sopra l’altra, una grande a sinistra o a destra con due accanto, tre colonne, una foto grande con una striscia o con piccole foto intorno, un mosaico, una girandola di cinque campi, una scala di tre foto, due formati verticali sfalsati, tre foto rotonde, griglie da quattro a sedici campi e tre o quattro Polaroid inclinati. Molti esistono anche a pieno formato. La distanza tra i campi è ovunque la stessa.

### Foto e testo {#simple-layouts-phototext}

Una foto con titolo e testo: foto in alto e testo sotto, foto a sinistra e testo a destra, foto a pagina intera con un riquadro del titolo, foto con didascalia, due foto con titolo, tre foto con un testo ciascuna, una foto rotonda con testo, una pagina di rivista con due colonne di testo, una griglia svizzera con colonna laterale, un ritratto con foto rotonda, un Polaroid con testo, una foto da galleria con molto spazio bianco, una striscia di foto, un riquadro del titolo sfalsato sulla foto e testo tra due foto. In più una foto larga con due colonne di testo, due foto affiancate con testo sotto, una foto a vivo sul lato destro, tre foto una sotto l'altra, una foto rotonda con testo centrato, due foto con didascalia, una foto a vivo in basso, una foto con citazione, una foto con elenco puntato e due foto in diagonale con testi.

### Testo {#simple-layouts-text}

Pagine solo con testo: titolo e sottotitolo, titolo e testo, titolo con due o tre colonne, una citazione, un elenco e un programma con orari (tabulazione tra l'orario e il punto del programma). Inoltre pagine asimmetriche con colonna laterale, carattere grande, domande e risposte, tre passaggi numerati, due articoli uno sopra l’altro, due elenchi a confronto e un titolo in basso con molto spazio bianco. Novità sono un titolo con quattro colonne, un avviso con data e luogo, l'inizio di un capitolo con grande iniziale, un foglio informativo con riquadro, domande a sinistra e risposte a destra, una poesia in colonna stretta, un indice, tre sezioni con sottotitoli, un piano settimanale e una scheda contatti con quattro campi.

### Con campitura {#simple-layouts-color}

Layout con una superficie nel colore principale del documento (con un pacchetto CI, il colore del marchio): fascia di colore in alto, foto con fascia di colore in basso, metà foto e metà colore, campo di colore a sinistra, un biglietto d’invito su fondo appena tinto, una foto su un campo di colore, una citazione tra due foto, una foto su un campo di colore sfalsato, una stretta striscia di colore, un riquadro del titolo al centro della foto, una cornice colorata, un angolo colorato, una scacchiera di foto e campi di colore, tre schede colorate, un’etichetta colorata e una fascia di colore sopra la foto. In più una scala di superfici colorate sopra la foto, una griglia di foto e colore, una colonna di colore tra due foto, una cornice di barre colorate, tre fasce colorate in alto, una superficie scura con foto, due foto sopra una superficie colorata, due superfici colorate accanto alla foto, una piccola foto su una grande superficie colorata, un riquadro del titolo in alto a sinistra sulla foto, una foto tra due superfici colorate, tre foto sopra una striscia colorata, una citazione su colore, quattro strisce colorate sul bordo e una superficie scura con due colonne di testo. I testi sul campo di colore sono chiari. Il colore si cambia come per ogni oggetto nella [barra contestuale](#simple-context).

### Layout per occasione {#simple-layouts-occasions}

Altre categorie impostano una pagina per uno scopo preciso: **Volantino**, **Manifesto**, **Invito**, **Biglietto d’auguri**, **Biglietto da visita**, **Lettera**, **Fattura e preventivo**, **Menù**, **Social media** e **Presentazione**. Sono disposizioni di segnaposto, non modelli finiti: riquadri per foto, testi di esempio, linee e campiture nella gabbia tipografica, con una distanza dal bordo. Ogni categoria offre da 18 a 31 disposizioni diverse, ad esempio griglia svizzera, titolo da rivista, pagine divise, cornici colorate, Polaroid e foto rotonde, listini prezzi, programmi con orari, buono, fattura a consuntivo, sollecito di pagamento, bolla di consegna, menù di festa, diapositive del team e del cronoprogramma, biglietti piegati, biglietti con tasca per foto, biglietti da visita con foto o angolo colorato, lettere con campo logo o colonna laterale, diapositive con indicatori, tappe e pacchetti.

- Ogni layout è pensato per determinati formati, ad esempio «Biglietto da visita 85 × 55 mm» o «Diapositiva 16:9 o 4:3»; il tooltip della miniatura li indica. I layout per l'orientamento della pagina (verticale, orizzontale, quadrato) sono in testa a ogni categoria. Su altri formati si adattano comunque.
- **Lettera** e **Fattura e preventivo** collocano l'indirizzo secondo la norma svizzera (SN 010130) a destra nella finestra della busta C5/C6: a 118 mm dal bordo sinistro e a 50 mm dal bordo superiore. **Fattura con QR-fattura** aggiunge in basso la sezione pagamento con la ricevuta (210 × 105 mm), con beneficiario, valuta e lingua da **Strumenti › Opzioni › Globale › QR-fattura**; gli altri campi finiscono sopra. Su una pagina più piccola di un A4 verticale la sezione pagamento manca.
- Colori e caratteri seguono lo stile del documento (ruoli dei colori nella scheda **Marchio**) o il pacchetto CI.
- Tutti i testi sono contrassegnati come testo di esempio: [Controlla prima della stampa](#simple-print-check) li segnala finché non vengono modificati.

## Elementi {#simple-elemente}

La scheda **Elementi** contiene tutto ciò che serve per creare. In alto c'è un campo di ricerca, sotto seguono le sezioni **Forme**, **Linee**, **Tratti e accenti**, **Illustrazioni**, **Immagini IA** (vedere [Genera immagine con IA](#simple-elemente-ai)), **Icone**, **Badge e adesivi**, **Cornici e griglie**, **Tabelle**, **Grafici**, **Sfondi**, **Mockup** e **Altro**. Ogni sezione mostra gli elementi principali; **Mostra tutto ›** apre l'intera sezione, **‹ Elementi** riporta alla panoramica.

Se si fa clic su un elemento, questo va al centro della pagina visibile; se lo si trascina, va nel punto in cui lo si rilascia. I colori seguono il documento: se è collegato un pacchetto CI, TANGENTA ne usa il colore principale. Il colore si cambia poi nella [barra contestuale](#simple-context).

**Preferiti e usati di recente:** la stella che compare al passaggio del mouse in alto a destra su una miniatura aggiunge l'elemento ai **Preferiti**, che si trovano in cima alla scheda. Sotto, **Usati di recente** mostra gli elementi inseriti di recente.

**Cercare:** digitare nel campo **Cerca forme, icone, adesivi …**. I risultati sono ordinati per tipo, i migliori per primi. La ricerca considera i nomi nella lingua dell'interfaccia e in inglese, anche senza accenti: «telefono», «phone», «freccia», «cuore» o «saldi». In una sezione aperta il campo **Cerca in «…»** cerca solo lì. Se la ricerca non trova nulla, la scheda propone **Genera immagine con IA: «…»**: un clic apre la finestra di dialogo con la parola cercata come descrizione (vedere [Genera immagine con IA](#simple-elemente-ai)).

### Forme {#simple-elemente-shapes}

Circa 290 forme in 16 gruppi: **Forme di base**, **Poligoni** (da pentagono a dodecagono, anche arrotondati), **Stelle e sigilli** (da 4 a 24 punte, esplosioni, sigilli ad arco e ondulati, rosette), **Frecce** (frecce a blocco, ad angolo, ad arco, circolari e di inversione), **Diagramma di flusso**, **Fumetti**, **Nuvole**, **Cuori**, **Banner e nastri**, **Gocce**, **Ingranaggi**, **Asterischi**, **Fiori e forme organiche**, **Forme astratte**, **Croci e segni più** e **Forme a contorno**.

**Mostra tutto ›** mostra ogni gruppo in una fila; **Tutti (…) ›** accanto al nome del gruppo apre l'intero gruppo, **‹ Forme** riporta a tutti i gruppi. La ricerca trova le forme nella lingua dell'interfaccia e in inglese, anche tramite il nome del gruppo: «ingranaggio», «gear», «nuvola», «sigillo», «diagramma di flusso».

Le forme restano modificabili. Poligoni e stelle mantengono i loro angoli e le loro punte, i rettangoli i loro angoli (**Angoli** nella barra contestuale), fumetti e frecce delle forme perfette la loro maniglia; tutte le altre sono curve. Ogni forma arriva nel colore principale del documento; il colore si cambia nella barra contestuale in **Riempimento**, tutte le altre proprietà in **Altro …**. Le forme perfette si trovano anche nello strumento [Forme perfette](03-werkzeuge.md#tool-shapes).

### Linee {#simple-elemente-lines}

| Gruppo | Elementi |
|---|---|
| **Linee** | continua, tratteggiata (corta, lunga), punteggiata, tratto-punto, spessa, linea sottile, doppia linea |
| **Linee con freccia** | punte piene e aperte, punta sottile, uncino, doppia punta, mezza punta, frecce tratteggiate e punteggiate |
| **Estremità della linea** | punti, anelli, quadrati e rombi (pieni e aperti), linea di quota, punto e freccia |
| **Curve e ad angolo** | linea curva e freccia curva, arco, freccia ad angolo e a gradini, linea ondulata e a zigzag, freccia con occhiello |
| **Linee disegnate a mano** | sottolineature a pennello, linee sottilissime, tratti a matita e a gesso, linee a riccioli, tratti rialzati, tratti sfalsati, svolazzi, separatori e linee decorative (anche con un ricciolo al centro) |

Le linee disegnate a mano sono le stesse di [Tratti e accenti](#simple-elemente-strokes); la panoramica delle linee ne mostra quattro nella seconda fila.

Se è selezionata una linea, la [barra contestuale](#simple-context) mostra accanto a **Colore** e **Spessore** i pulsanti **Tipo di tratteggio** (continua, tratteggiata, punteggiata) ed **Estremità della linea**. Quest'ultimo offre in alto la scelta rapida (senza freccia, freccia alla fine, all'inizio, a entrambe le estremità) e sotto, separatamente per **Inizio** e **Fine**, tutte le estremità: frecce aperte e piene, cerchio, anello, quadrato, rombo (pieni e aperti), trattino trasversale e punto. Questo vale per ogni linea, anche per una disegnata personalmente.

### Tratti e accenti {#simple-elemente-strokes}

Circa 135 tratti che sembrano tracciati a mano: **Sottolineature** (tra cui linee sottilissime, linee a riccioli, tratti rialzati e tratti sfalsati), **Pennellate e svolazzi**, **Separatori e linee decorative**, **Frecce disegnate a mano**, **Cerchi e segni** (cerchiato, spunta, punto esclamativo, scintillio) e **Parentesi e cornici**. In più le pennellate con tratto artistico: Pennellata, Sottolineatura, Svolazzo, Cerchiato, Evidenziatore e Onda a pennello.

Un tratto è un'area piena: si ricolora nella barra contestuale in **Riempimento** e cresce quando lo si ingrandisce.

> **Suggerimento:** «Cerchiato» ed «Evidenziatore» mettono in risalto una parola su un manifesto: trascinare il tratto sopra la parola e portarlo dietro il testo con **Posizione > Porta indietro** (oppure con il tasto destro del mouse: **Livello > Porta indietro**).

### Illustrazioni {#simple-elemente-graphics}

Oltre 9000 illustrazioni colorate da tre raccolte libere: smiley, cuori, persone e gesti, animali, piante, cibo e bevande, veicoli, musica, ufficio e tecnologia, simboli, bandiere e i loghi di marchi noti. **Mostra tutto ›** le mostra ordinate per temi, ciascuno con una fila di esempi e un proprio **Mostra tutto ›**. Si aggiungono temi per le occasioni: **Feste e ricorrenze**, **Natale e inverno**, **Pasqua e primavera**, **Carnevale e festa**, **Svizzera e 1° agosto** e **Scuola e apprendimento**.

In un tema si sceglie in alto lo stile:

| Stile | Aspetto | Raccolta |
|---|---|---|
| **In rilievo** | sfumature morbide, luci e ombre | Microsoft Fluent Emoji (licenza MIT) |
| **Disegnato** | colori netti con contorno nero, come disegnati | OpenMoji (CC BY-SA 4.0) |
| **Piatto** | colori netti senza contorno | Microsoft Fluent Emoji (licenza MIT) |
| **Logo** | loghi di social media e marchi nel colore del marchio | Simple Icons (CC0) |

Cercare in inglese o in tedesco ciò che l’illustrazione mostra: «heart», «cat», «pizza», «gift», «Christmas tree», «dog» o «Switzerland» per la bandiera svizzera. I loghi si trovano tramite il nome del marchio, ad esempio «Instagram», «WhatsApp» o «YouTube».

Un’illustrazione arriva sulla pagina come oggetti vettoriali con i propri colori: resta nitida quando la si ingrandisce e si stampa in modo pulito. All'inserimento, contorni e luci morbide vengono scalati insieme all’illustrazione. Un logo è un'unica forma nel colore del marchio; lo si cambia come per qualsiasi forma con **Riempimento**.

#### Cambiare i colori {#simple-graphics-colors}

Se si seleziona un’illustrazione multicolore, la barra contestuale mostra al posto di **Riempimento** il pulsante **Cambia colori** con i colori principali dell’illustrazione. Un clic apre i colori uno per uno; fare clic su uno di essi e scegliere il nuovo colore. Le tonalità più chiare e più scure dello stesso colore (ombreggiature e sfumature) cambiano insieme, gli altri colori restano. Ogni modifica si può annullare con **Annulla**. Questo vale anche per altri gruppi composti da più colori.

> **Nota sulle licenze:** Le illustrazioni si possono usare liberamente, anche per stampati destinati alla vendita. Chi distribuisce un’illustrazione di OpenMoji ne cita la fonte, ad esempio «Illustrazione: OpenMoji, CC BY-SA 4.0». I loghi sono marchi dei rispettivi titolari: usarli solo dove si intende il marchio (ad esempio «Seguici su Instagram») e rispettare le linee guida del marchio. I testi delle licenze si trovano accanto al programma (LICENSE-FluentEmoji.txt, LICENSE-OpenMoji.txt, LICENSE-SimpleIcons.txt).

Le illustrazioni si trovano in un file a sé accanto al programma (graphics/graphics.pack, circa 11 MB). Se manca, la sezione mostra un avviso; in tal caso riparare l'installazione.

### Genera immagine con IA {#simple-elemente-ai}

Se non si trova né una foto né un'illustrazione adatta, un'IA dipinge un'immagine secondo la propria descrizione: una foto, un'illustrazione, un acquerello o una grafica piatta.

Come aprire la finestra di dialogo **Genera immagine con IA**:

| Dove | Che cosa |
|---|---|
| Scheda **Elementi**, sezione **Immagini IA** (dopo le illustrazioni) | il pulsante grande **Genera immagine con IA …**; i due esempi sotto aprono la finestra di dialogo con quella frase |
| Ricerca nella scheda **Elementi** o [Ricerca immagini](#simple-bildersuche) senza risultati | **Genera immagine con IA: «…»** con la parola cercata come descrizione |
| Scheda [IA](#simple-ki) | **Genera immagine con IA** |
| [Barra contestuale](#simple-context) di una cornice foto vuota | **Immagine IA …**: l'immagine viene creata subito nelle proporzioni della cornice |

1. Descrivere che cosa deve mostrare l'immagine, ad esempio «Lago di montagna con panorama alpino in autunno». Basta l'italiano.
2. Fare clic su uno **Stile**: **Foto**, **Illustrazione**, **Acquerello**, **Piatto**, **3D**, **Disegno**, **Pittura a olio** o **Fumetto**.
3. Le **Proporzioni** sono già scelte in modo adatto: come la cornice foto selezionata, come l'immagine selezionata, altrimenti come la pagina. In **Varianti** si scelgono 1, 2, 3 o 4 immagini.
4. Fare clic su **Genera immagini** e poi sulla variante migliore.
5. **Inserisci** la mette al centro della pagina (con le proporzioni della pagina a tutta pagina), **Metti nella cornice** nella cornice foto selezionata, **Sostituisci immagine** al posto dell'immagine selezionata. È un passaggio di annullamento.

Sopra il pulsante è indicato a quale fornitore va la descrizione; la fatturazione avviene lì in base al consumo, ogni variante è un'immagine a sé. Serve un accesso IA a OpenAI o Google Gemini con chiave API; se manca, **Configura IA …** porta alle opzioni.

> **Per la stampa:** Un'immagine dell'IA ha da circa 1000 a 1500 pixel, su un volantino A4 circa 125 dpi. Lasciare spuntata la casella **Poi aumenta la risoluzione per la stampa**: dopo l'inserimento si apre [Aumenta risoluzione con IA](08-bitmaps.md#dlg-ai-upscale) con la nuova immagine, che la porta a 300 dpi sul proprio computer e senza costi.

Origine e descrizione compaiono poi nel nome dell'immagine (scheda **Livelli**), la descrizione anche come testo alternativo. Tutte le impostazioni nel dettaglio: [Genera immagine con IA](08-bitmaps.md#dlg-ai-generate).

### Icone {#simple-elemente-icons}

Oltre 5000 icone della raccolta libera **Tabler Icons** (licenza MIT): telefono, e-mail, luogo, orologio, calendario, persona, casa, auto, cuore, frecce e molte altre. In **Mostra tutto ›** si sceglie in alto **Contorno** (linee) o **Pieno** e in **Tutte le categorie** una categoria.

Un'icona arriva sulla pagina come curve vettoriali, nel colore del testo del documento o nel colore del CI. Se si ingrandisce un'icona a contorno, lo spessore del tratto cresce con essa e l'icona mantiene il suo aspetto.

> **Suggerimento:** Cercare ciò che l'icona mostra, non il suo scopo: «telefono» invece di «contatto», «luogo» o «mappa» per un indirizzo.

### Badge e adesivi {#simple-elemente-stickers}

Circa 90 elementi d'effetto già pronti per manifesti e volantini, ordinati in gruppi: **Sigilli e qualità** («Novità», «Garanzia», «Testato», «Premium», «Bio»), **Nastri e angoli** (nastro a coda di rondine, nastro ad arco, bandierina, segnalibro), **Etichette e cartellini** (cartellino del prezzo, cartellino regalo, cartellino col nome, biglietto), **Avvisi e cartelli**, **Timbri** («Pagato», «Fatto», «Originale», «Campione», «Bozza»), **Prezzi e promozioni** («Saldi», «−30%», «2 per 1», «Black Week», «Spedizione gratuita»), **Fumetti e social** («Ciao!», «Mi piace», «Live», «Iscriviti»), **Occasioni e stagioni** (anniversario 10, 25 e 50 anni, Capodanno, Pasqua, autunno, inverno, Natale, «Nuova apertura») e **Valutazioni e riconoscimenti** (5 stelle, medaglie per il 1°–3° posto, coppa, «Vincitore», «Vincitore del test»).

Un adesivo è un gruppo di forme e testo. Il testo si cambia con un doppio clic, il colore nella barra contestuale. I testi compaiono nella lingua dell'interfaccia.

### Cornici e griglie {#simple-elemente-frames}

Le **cornici foto** sono cornici vuote per una foto, circa 340 in undici gruppi:

| Gruppo | Cornici |
|---|---|
| **Forme di base** | cerchio, quadrato, arrotondata, ovale, arco, esagono, stella, cuore, triangolo, rombo, capsula, goccia, nuvola, fumetto, sigillo, stemma, biglietto; inoltre squircle, forme morbide, arco e doppio arco con bordo, bandierina, obliquo, onda in alto, ciottolo e fagiolo … |
| **Pellicola e foto** | Polaroid, foto istantanea orizzontale e in pila, pellicola, negativo, diapositiva, striscia di fototessere, stampa con bordo bianco, angolini portafoto, francobollo, provino a contatto, passepartout, cornice in legno, tessera, foto su una molletta |
| **Dispositivi** | cellulare (anche orizzontale e con tasto), tablet, portatile, schermo, schermo con cornice inferiore, orologio, finestra del browser, televisore: lo schermo è la cornice, console portatile, fotocamera digitale, tablet con tastiera, schermo su cavalletto |
| **Carta** | carta strappata, striscia di carta, foto con nastro adesivo, angolo arricciato, orecchia, foglietto appuntato con uno spillo, pila di fogli, bordo sfrangiato, carta con bordo ondulato e a zigzag, foto con puntina, foto in una busta |
| **Fiori**, **Macchie di colore** | fiori, quadrifoglio, quadrilobo; forme organiche con dietro una macchia di colore nel colore principale o secondario |
| **Rétro** | cornici decorative ovali e ad archi, Art déco, doppia cornice, cartiglio, arco di finestra, corona di punti, etichetta vintage, raggi, bordo ondulato, arcobaleno, strisce, scacchiera, televisore, fotocamera e cassetta |
| **Feste e occasioni** | pallina di Natale, stella a punte, cuore con bordo, doppio cuore, uovo di Pasqua, cartellino regalo, ghirlanda, palloncino, festone di bandierine, albero di Natale, fiocco |
| **Collage** | più cornici foto in una forma: divisione diagonale, cerchi, nido d'ape, fila di archi, forme miste, triangoli, rivista e scala |
| **Lettere**, **Numeri** | dalla A alla Z e da 0 a 9 in un carattere in grassetto: la foto riempie il carattere |

Ornamenti, macchie di colore e colori dei dispositivi fanno parte della cornice: selezionarla e cambiare il colore nella barra contestuale. Una cornice vuota mostra «Trascina qui una foto».

**Griglie e collage** dividono la pagina da 2 a 25 aree, con circa 165 disposizioni ordinate per numero di aree: griglie regolari, un'area grande con altre piccole accanto, mosaici e girandole, ad esempio «Griglia: 2 × 2» o «Griglia: 5 riquadri, variante 3». La griglia riempie la pagina entro i margini, con un piccolo spazio tra le aree. Ogni area è una cornice foto. Pagine intere con testo e immagini si trovano in [Modelli](#simple-vorlagen).

Come mettere una foto nella cornice:

- Trascinare una foto dalla scheda **Foto**, da Esplora file o dal desktop sulla cornice.
- Oppure selezionare la cornice e poi fare clic su una foto nella scheda **Foto**.

La foto riempie la cornice ed è centrata. Un doppio clic sulla cornice seleziona la foto al suo interno: ora la si sposta o la si ingrandisce finché non si vede l'inquadratura giusta. Tecnicamente la cornice è un [SuperClip](07-effekte.md#superclip).

### Tabelle {#simple-elemente-tables}

Quasi 60 tabelle già pronte, ordinate per scopo. Ognuna ha un'intestazione colorata, molte hanno inoltre righe alternate, etichette colorate, celle unite su più righe o colonne, un'intestazione su due livelli o una riga dei totali evidenziata. Sostituite semplicemente i testi di esempio con i vostri.

| Gruppo | Tabelle |
|---|---|
| **Per iniziare** | tabelle vuote in sei stili: Intestazione e linee, Bande, Semplice, Titolo e intestazione, Arrotondato, Con bordo |
| **Monitoraggio** | Inventario (con immagini), Elenco contatti, Contatti potenziali, Ordini, Elenco soci |
| **Calcolo** | Budget, Tabella dei costi, Voci della fattura (con IVA), Piano di risparmio, Nota spese, Offerta con sconto, Rapporto trimestrale, Budget annuale, Cassa dell'associazione, Inventario con valore, Indicatori con anno precedente, Libro di viaggio, Quote associative, Rilevazione del tempo, Foglio ore, Busta paga, Confronto obiettivo-effettivo |
| **Attività** | Monitoraggio attività, Lista di controllo, Piano di progetto, Organizzare un evento |
| **Pianificazione** | Piano settimanale, Programma giornaliero, Orario, Menù settimanale, Turni di lavoro, Calendario mensile, Piano d'impiego con blocchi, Piano delle scadenze con barre, Programma del convegno, Orario con lezioni doppie |
| **Istruzione** | Registro presenze, Elenco voti, Compiti, Pagella con media |
| **Prezzi** | Listino prezzi, Confronta le offerte, Lista delle bevande, Pacchetti, Listino con gruppi, Confronto con spunte |
| **Con stile** | Classifica, Valori nutrizionali, Costi del progetto per fase, Schede indicatori, Utilizzo (scala di colori), Serata giochi |

- **Modificare il testo:** doppio clic in una cella e digitare, come in qualsiasi [tabella](03-werkzeuge.md#tool-table).
- **Celle unite:** Rapporto trimestrale, Foglio ore e Confronto obiettivo-effettivo hanno un'intestazione su due livelli; Budget annuale, Pagella e Costi del progetto raggruppano le righe; Orario, Piano d'impiego e Piano delle scadenze mostrano lezioni doppie, turni e barre come un'unica cella. Unite altre celle come in ogni [tabella](03-werkzeuge.md#tool-table) con **Unisci celle** nel menu **Tabella**.
- **I totali si calcolano da soli:** Budget, Tabella dei costi, Voci di fattura, Offerta (sconto, IVA 8,1% e totale), Rapporto trimestrale, Inventario, Indicatori, Rilevazione del tempo, Busta paga, Classifica, Piano di risparmio, Nota spese e Pagella contengono formule come `=SUMME(B3:B7)` o `=MITTELWERT(B3:D3)` (i nomi tedeschi di SOMMA e MEDIA). Se modificate un numero, il totale è subito corretto. Gli importi compaiono come valuta, per esempio «CHF 2’000.00». Numeri e valuta seguono le impostazioni regionali di Windows, non la lingua dell'interfaccia: con la regione Germania lo stesso importo appare come «2.000,00 €». La valuta è l'euro o il dollaro statunitense dove la regione li usa, altrimenti il franco svizzero.
- **Etichette:** stati come «Fatto», «In corso» o «In sospeso» e le categorie si trovano su un'etichetta colorata. Il testo si digita come di consueto; il colore dell'etichetta è il colore di riempimento della cella.
- **Celle immagine:** nell'Inventario la colonna **Immagine** mostra aree immagine vuote. Trascinarvi sopra una foto, oppure selezionare la tabella e fare clic su una foto nella scheda **Foto**: la foto riempie la successiva area vuota.

**Cambiare lo stile:** se è selezionata una tabella, la [barra contestuale](#simple-context) mostra **Stile**, **Colore** e **Linee**.

| Pulsante | Effetto |
|---|---|
| **Stile** | **Linee**, **Bande**, **Bande e linee**, **Arrotondato**, **Cornice**, **Griglia**, **Solo linea d’intestazione** o **Semplice (senza colore)**; sotto, attivare e disattivare **Riga del titolo**, **Riga di intestazione**, **Righe a bande**, **Riga dei totali**, **Evidenzia la prima colonna** e **Arrotonda angoli**, **Colore d’accento …** |
| **Colore** | il colore d'accento: titolo e intestazione intensi, bande e riga dei totali in una tinta chiara |
| **Linee** | colore delle linee tra le righe |

Un altro stile cambia solo l'aspetto; titolo, intestazione e riga dei totali restano. Le nuove righe assumono subito lo stile. Un colore proprio assegnato a una cella ha la precedenza sullo stile. Se è collegato un pacchetto CI, le nuove tabelle arrivano nel colore principale del CI. In «Avanzato» lo stesso menu si trova in **Stile tabella** nella barra delle proprietà.

### Grafici {#simple-elemente-charts}

Una galleria di modelli in sei gruppi. Ogni modello è un vero grafico con dati di esempio adatti:

| Gruppo | Modelli |
|---|---|
| **Colonne e barre** | Colonne, Barre, Colonne raggruppate, Barre raggruppate, Colonne in pila, Barre in pila, Colonne in pila 100%, Barre in pila 100% |
| **Linee** | Linee, Linea con punti, Più linee, Linee smussate |
| **Torta e anello** | Torta, Anello, Semianello, Semicerchio |
| **Aree** | Aree, Aree in pila, Area smussata |
| **Avanzamento** | Avanzamento, Barra di avanzamento, Tachimetro |
| **3D** | 31 modelli: Colonne 3D (singole, raggruppate, in pila, 100%), Cilindri (singoli, raggruppati, in pila), Coni e piramidi (singoli, in pila), Barre 3D (singole, raggruppate, in pila, 100%), Barre come cilindri, coni o piramidi, Torta 3D (anche estratta ed evidenziata), Anello 3D (anche estratto), Semianello 3D, Semicerchio 3D, Aree 3D (una dietro l'altra, in pila, 100%, smussate), Linee 3D (anche smussate) |

- Un clic inserisce il grafico al centro della pagina visibile; trascinandolo lo si colloca nel punto in cui lo si rilascia.
- **Aggiungi dati** (in alto in **Mostra tutto ›**) apre [Dati del grafico](04-objekte.md#dlg-chart): scegliere il tipo e digitare i propri numeri o incollarli da Excel e Calc.
- I numeri di un grafico inserito si cambiano con **Modifica dati …** nella barra contestuale o con un doppio clic sul grafico.
- I modelli **100%** mostrano le quote di ogni categoria: ogni colonna arriva fino al 100 %. **Semianello**, **Semicerchio** e **Tachimetro** disegnano il cerchio solo a metà, da sinistra passando dall'alto verso destra.
- **3D** mostra colonne e barre come solidi davanti a un pavimento e a una parete di fondo, torta e anello inclinati con una parete laterale, aree e linee come nastri uno dietro l'altro. Le etichette restano piatte e ben leggibili. Ogni grafico (tranne l'avanzamento) si può mostrare in 3D anche in seguito con **3D** nella barra contestuale: lì scegliete anche la forma del solido (parallelepipedo, cilindro, cono, piramide), l'inclinazione e, per torta e anello, **Estrai le fette**.

Tutto il resto è spiegato in [Grafici](04-objekte.md#charts) e [Dati del grafico](04-objekte.md#dlg-chart).

### Sfondi {#simple-elemente-backgrounds}

Un clic mette uno sfondo sulla pagina corrente: **Colori** (prima i colori del documento o del CI, poi 66 toni di base chiari, medi e scuri), **Sfumature** (tra cui «Sfumatura nel colore principale» e «Sfumatura colore principale e secondario», più oltre 70 sfumature e aloni luminosi coordinati) e 36 **Motivi** come punti, strisce, quadretti, rombi e onde: alcuni delicati nel colore principale del documento, altri in mondi di colore fissi come Sabbia, Salvia, Cielo, Rosé, Notte o Gesso.

- Lo sfondo copre l'intera pagina, abbondanza compresa.
- Si trova in fondo sul livello «Sfondo» ed è bloccato. Così non lo si sposta per sbaglio quando si fa clic sulla pagina.
- Un altro sfondo sostituisce quello precedente. La miniatura dello sfondo attuale è evidenziata finché non lo modificate.
- **Rimuovi sfondo** (prima voce) lo toglie di nuovo.

**Adattare lo sfondo:** fate clic su un punto della pagina in cui c'è solo lo sfondo. Esso è allora selezionato: lo mostra una cornice colorata intorno alla pagina. Resta bloccato: i tasti freccia non lo spostano e il trascinamento traccia come di consueto un riquadro di selezione. La [barra contestuale](#simple-context) mostra ora il gruppo **Sfondo**:

| Pulsante | Effetto |
|---|---|
| **Colore** | per un colore: il colore dello sfondo; sotto **Sfumature** anche una sfumatura |
| **Colore 1**, **Colore 2**, **Direzione** | per una sfumatura: i suoi due colori e la direzione (**Dall'alto**, **Diagonale**, **Da sinistra**, **Radiale**); sotto **Sfumature** un'altra sfumatura |
| **Motivo**, **Base**, **Dimensione** | per un motivo: il colore del motivo, il colore di base dietro di esso e la dimensione della tessera |
| **Trasparenza** | come per gli altri oggetti, 0 % = opaco |
| **Cambia …** | apre **Elementi › Sfondi**; un clic su una miniatura lo sostituisce, e resta selezionato |
| **Stacca** | ne fa un oggetto normale nello stesso punto, in fondo alla pagina. Dopo si può spostare, ridimensionare e ruotare |
| **Rimuovi** | lo toglie (anche con `Canc`) |

Ogni modifica è un passo di annullamento. `Esc` o un clic su un altro oggetto annulla la selezione. Anche il [menu contestuale](#simple-contextmenu) di un punto vuoto offre **Modifica sfondo** e **Rimuovi sfondo**. Ricolorare tramite il [Marchio](#simple-marke-styles) funziona ancora.

### Mockup {#simple-elemente-mockups}

Un **mockup** mostra il proprio design su una foto: il volantino tra due mani, il biglietto da visita tra le dita, il manifesto incorniciato alla parete, il sito web sul portatile, l'etichetta sulla tazza. Così si vede, e lo vedono anche i clienti, come appare il risultato stampato prima che vada in tipografia.

Le foto sono ordinate per gruppi:

| Gruppo | Foto |
|---|---|
| **Stampa** (27) | volantino tra le mani, davanti a una parete chiara, sulla scrivania, nel centro storico, in pila e sulla bacheca; foglio A4; cartoline; biglietti da visita tra le dita, in verticale, in pila e fronte e retro; biglietto d'auguri; invito con busta; libro; rivista; opuscolo; taccuino; menu; carta intestata con busta; calendario da parete; adesivi rotondi e rettangolari; biglietto d'ingresso; foto istantanea |
| **Dispositivi** (17) | portatile, smartphone (in mano, con pollice, orizzontale, sulla scrivania, due affiancati), tablet, monitor, televisore, smartwatch, portatile e smartphone insieme |
| **Abbigliamento e borse** (12) | T-shirt (bianca, nera, sulla gruccia, indossata), felpa con cappuccio, felpa, shopper in tela, shopper di carta, grembiule |
| **Confezioni** (15) | tazza, tazza tra le mani, barattolo di miele, bottiglia di vino, flacone cosmetico, lattina, candela in vasetto, bicchiere da caffè (il design segue la curvatura); busta di caffè, scatola di spedizione, scatola del prodotto (lato frontale e laterale), cartone della pizza, scatola regalo, etichetta sul coperchio, tubetto |
| **Pareti e cornici** (16) | poster incorniciato, con nastro adesivo, su un muro di mattoni e con listelli di legno; cornice; tela; tre cornici; cartellone; fermata; vetrina; roll-up; cavalletto pubblicitario; targhetta da porta |

**Inserire:** fare clic su una foto. TANGENTA crea dopo la pagina corrente una nuova pagina «Mockup» nelle dimensioni della foto e vi colloca la foto. Nell'area della foto si trova la propria pagina, deformata in prospettiva e con la luce della foto: ombre e luci restano, dita e strisce di nastro adesivo stanno sopra il design. Se la foto ha più aree (ad esempio fronte e retro di due biglietti da visita), la seconda area mostra la pagina successiva.

- Se al momento del clic sono selezionati degli oggetti, il mockup mostra solo questi oggetti, ad esempio un logo.
- Se si trascina una foto sulla pagina, essa va in quel punto della pagina corrente invece che su una nuova pagina.
- Se è selezionato un mockup, un clic su un'altra foto cambia solo la foto; ciò che mostra resta. Se il mockup è da solo sulla sua pagina, la pagina assume le proporzioni della nuova foto (stesso lato lungo); altrimenti la nuova foto entra nell’area di quella vecchia.

**Si aggiorna da solo:** se si cambia la propria pagina, il mockup cambia subito con essa. Un mockup viene salvato con il documento e viene incluso alla massima risoluzione quando si scarica come PDF o immagine. Il modo più rapido per ottenere un'immagine del mockup è scaricare la pagina «Mockup» come PNG o JPG.

Nella barra contestuale di un mockup:

| Pulsante | Effetto |
|---|---|
| **Mostra: pagina …** | quale pagina si trova nell'area (con più aree la prima, le altre mostrano le pagine successive) |
| **Riempi** / **Mostra intero** | Riempi copre completamente l'area e taglia ciò che sporge; Mostra intero mostra l'intera pagina con un bordo bianco |
| **Cambia foto** | un'altra foto, stessa pagina |
| **Converti in immagine** | il mockup diventa una normale foto e non cambia più con il design |

> **Suggerimento:** Se il formato della pagina corrisponde alla foto (A5 verticale per il volantino, 85 × 55 mm per il biglietto da visita), il design si vede senza bordo e senza abbondanza. Altrimenti scegliere **Mostra intero**.

Le foto sono state generate per TANGENTA con un'IA per immagini; non mostrano persone reali né marchi. Si trovano nel file «mockups.tgm» accanto al programma. Se manca, la sezione mostra un avviso; i mockup già inseriti restano, perché foto e aree sono salvate nel documento.

#### Inserisci mockup (Avanzato) {#dlg-mockup}

In «Avanzato» **Inserisci > Mockup …** apre lo stesso catalogo come finestra di dialogo: in alto il gruppo e un campo di ricerca, sotto le foto. In **Il mockup mostra:** si sceglie una pagina o gli oggetti selezionati; con **Su una nuova pagina dopo quella corrente (nelle dimensioni della foto)** si decide se il mockup riceve una pagina propria o va al centro della pagina corrente. Un doppio clic su una foto la inserisce subito.

Nella barra delle proprietà di un mockup ci sono le stesse impostazioni della barra contestuale di «Semplice»: quale pagina mostra ogni area, **Riempi** o **Mostra intero**, **Cambia foto …** e **Converti in immagine**. Come qualsiasi oggetto, un mockup si può spostare, ridimensionare, ruotare e dotare di trasparenza o di un'ombra.

### Altro {#simple-elemente-more}

I quattro elementi compaiono come miniature con un'anteprima reale e il loro nome sotto. Un clic agisce così:

| Elemento | Effetto |
|---|---|
| **Tabella** | 3 × 3 celle al centro della pagina, vedere [Tabella](03-werkzeuge.md#tool-table) |
| **Codice QR** | indirizzo web, contatto o testo come codice QR, vedere [Codice QR](07-effekte.md#dlg-qrcode) |
| **QR-fattura** | polizza di versamento svizzera con codice QR, vedere [QR-fattura svizzera](07-effekte.md#dlg-qrbill) |
| **Codice a barre** | EAN-13 e altri; il contenuto si cambia nella barra contestuale, vedere [Codice a barre](07-effekte.md#barcode) |

## Testo {#simple-text}

| Pulsante | Effetto |
|---|---|
| **Aggiungi titolo** | titolo grande |
| **Aggiungi sottotitolo** | dimensione media |
| **Aggiungi testo** | testo normale per ulteriori informazioni |

Il nuovo testo va al centro della pagina come **casella di testo** ed è selezionato. Fare doppio clic sul testo per modificarlo. Carattere, dimensione, colore e allineamento si cambiano nella [barra contestuale](#simple-context).

### La casella di testo {#simple-textfeld}

Una casella di testo manda a capo il testo alla sua larghezza, come un paragrafo in una lettera:

- **Digitare:** se una riga diventa troppo lunga, il testo va a capo e la casella diventa più alta. Se si cancella del testo, ridiventa più bassa.
- **Cambiare la larghezza:** trascinare la maniglia a sinistra o a destra. Il testo va a capo di nuovo; le lettere restano come sono.
- **Ingrandire o rimpicciolire:** trascinare una maniglia d'angolo. La casella cresce insieme al carattere, senza essere deformata.
- **Ruotare:** trascinare la [maniglia di rotazione](#simple-handles) rotonda sotto la casella.

Una nuova casella di testo è larga quanto il suo testo di esempio; con la lettera `T` è larga almeno metà della pagina. Se il testo si allunga, allargare la casella con la maniglia laterale.

I testi dei documenti meno recenti e di alcuni modelli non vanno a capo (testo artistico): ogni riga è lunga quanto il suo testo. Se lì si trascina una maniglia laterale, il testo diventa una casella di testo di quella larghezza, con lo stesso carattere e la stessa dimensione. Un doppio clic modifica entrambi i tipi allo stesso modo.

Altri modelli hanno cornici di testo ad altezza fissa. Se se ne modifica il testo in «Semplice», la cornice diventa una casella di testo e cresce con il testo; così nessun testo scompare in fondo alla cornice. Le cornici con più colonne e le cornici collegate mantengono la loro altezza fissa.

> **Suggerimento:** In «Avanzato» una casella di testo è una cornice di testo paragrafo la cui altezza segue il testo, vedere [Caselle di testo ad altezza automatica](06-text.md#text-autoheight).

Se il documento ha un pacchetto CI, i testi ne usano gli stili di paragrafo (titolo, sottotitolo, testo di base). In **Stili di paragrafo del documento** compaiono tutti gli stili di paragrafo come campioni: un clic applica quello stile al testo selezionato; se non è selezionato alcun testo, inserisce un nuovo testo con quello stile.

> **Suggerimento:** Il tasto `T` inserisce subito un testo, vedere [Lettere T, R, C e L](#simple-letters).

### Combinazioni di caratteri {#simple-text-combos}

In **Combinazioni di caratteri** ci sono circa 100 composizioni di testo pronte. Ognuna è un gruppo di testi in due o tre caratteri abbinati, a volte con una linea, una cornice, un'etichetta o una fascia colorata. Sono ordinate per rubriche; ogni rubrica mostra quattro composizioni, **Mostra tutto ›** mostra l'intera rubrica e **‹ Tutte le combinazioni** torna indietro.

| Rubrica | Esempi |
|---|---|
| **Titoli e sottotitoli** | Titolo con sottotitolo, Titolo con barra, etichetta o evidenziato, Capitolo, numero grande |
| **Saldi e sconti** | Saldi tre volte, Percentuale grande, Bottone saldi, Nastro saldi, Black Week, Svendita, Etichetta sconto |
| **Prezzi e offerte** | Prezzo, Cartellino prezzo, Prezzo nel cerchio, 2 per 1, Nuova collezione, Consegna gratuita, Buono |
| **Occasioni ed eventi** | Festa d’estate, Festival, Inaugurazione, Concerto, Mercato settimanale, Pool party, Serata giochi, Letture |
| **Inviti e Save the Date** | Invito, Sei invitato, Save the Date con cornice o con data, cena, compleanno, Matrimonio |
| **Citazioni e avvisi** | Citazione, Citazione in cornice, Frase, Lo sapevi?, Un dato in cifre, Avviso importante, Nota a mano |
| **Menù** | Menù del giorno, Carta dei caffè, Piatti con prezzo, Menù pranzo, Brunch, Happy Hour, Pizza, Dolci |
| **Orari e informazioni** | Orari di apertura (anche come tabella), Aperto, Chiusura per ferie, Contatti, Indirizzo, Prenotazione, Wi-Fi, Cerchiamo personale |
| **Etichette** | Fatto in casa, Etichetta per vasetto, Sigillo naturale, Fatto a mano, Nuovo, Etichetta artigianale, Limitato, Etichetta regalo, Vegano |
| **Auguri e festività** | Benvenuti, Grazie, Buon Natale, Buon anno nuovo |

Tutti i testi sono testi di esempio: finché uno non viene modificato, [Controlla prima della stampa](#simple-print-check) lo segnala.

- **Fare clic** inserisce la composizione al centro della pagina, larga al massimo tre quinti della pagina. **Trascinare** la colloca nel punto in cui si rilascia il pulsante del mouse. Entrambi sono un passaggio di annullamento.
- **Modificare il testo:** fare doppio clic su un testo del gruppo e digitare il proprio.
- **Colori:** le composizioni arrivano nei colori del documento (pacchetto CI o [palette di colori](#simple-marke-styles)); si cambiano poi con **Cambia colori** nella barra contestuale.
- **Caratteri:** di serie ogni composizione usa caratteri liberi forniti con TANGENTA. Se il documento ha un pacchetto CI o un [branding](#simple-marke-brandings), sopra compare l'interruttore **Nei caratteri del CI** o **Nei caratteri del documento**: se è attivato, i titoli arrivano nel carattere dei titoli, gli altri testi nel carattere del testo. Se il CI non consente caratteri estranei, l'interruttore è sempre attivato.

Se sul computer manca uno dei caratteri previsti, TANGENTA ne usa uno simile installato. Con **Strumenti > Installa caratteri …** si installano i caratteri forniti.

## Foto {#simple-fotos}

La scheda **Foto** è dedicata alle proprie immagini:

- **Inserisci immagine …** sceglie un file immagine sul computer. Se è selezionata una cornice foto, l’immagine va in quella cornice; se non è selezionato nulla e la pagina ha esattamente una cornice foto vuota, va lì.
- Trascinare le immagini da Esplora file sul campo **Trascina qui le tue immagini o direttamente sulla pagina**, oppure direttamente sulla pagina o su una cornice foto.
- **Immagini nel documento** mostra le immagini che sono già nel documento (prima quelle della pagina corrente). Un clic inserisce di nuovo un'immagine, trascinandola la si colloca nel punto voluto o in una cornice foto. Se è selezionata una cornice foto, l'immagine va nella cornice.
- **Cerca immagini su Internet ›** apre la scheda [Ricerca immagini](#simple-bildersuche).

## Ricerca immagini {#simple-bildersuche}

La scheda **Ricerca immagini** contiene l'intera [Ricerca immagini](10-bildersuche.md#dlg-image-search): foto e icone libere da Wikimedia Commons, Openverse e altri archivi, con autore e licenza.

1. Digitare nel campo di ricerca che cosa deve esserci nella foto, ad esempio «girasole», e fare clic su **Cerca**.
2. Fare clic su una foto: va al centro della pagina. Oppure trascinarla nel punto desiderato o su una cornice foto.
3. Se è selezionata una cornice foto, la foto su cui si fa clic va nella cornice. Un doppio clic mostra la foto in grande.

Se la ricerca non trova nulla, sotto la nota compare **Genera immagine con IA: «…»**: l'IA dipinge ciò che si cercava (vedere [Genera immagine con IA](#simple-elemente-ai)).

In **Foto e icone** si sceglie che cosa cercare; **Fonti e licenze** mostra gli archivi, l'interruttore **solo di libero utilizzo** e le chiavi. **Mostra:** nasconde i risultati di singoli archivi, **Carica altro** recupera altri risultati, **Risoluzione:** stabilisce quale versione viene inserita. Autore e licenza compaiono poi nel nome dell'immagine (scheda **Livelli** o Gestione oggetti) e brevemente nella barra di stato. Alcuni archivi richiedono una chiave; come inserirla è spiegato in [Ricerca immagini](10-bildersuche.md#dlg-image-search).

> **Attenzione:** Molte licenze libere richiedono l'attribuzione dell'autore. Riportare la fonte sul lavoro finito, come richiesto dalla licenza.

## Marchio {#simple-marke}

La scheda **Marchio** mostra l'identità visiva della propria azienda o associazione dal [pacchetto CI](17-ci-projekte.md#ci-overview) a cui è collegato il documento:

| Parte | Effetto |
|---|---|
| **Colori del marchio** | Un clic colora l'oggetto selezionato. Il colore resta collegato al CI: se il colore del marchio cambia nel CI, si aggiorna anche nel documento. |
| **Caratteri** | i caratteri consentiti; un clic li applica al testo selezionato |
| **Logo** | un clic inserisce il logo |
| **Stili di paragrafo** | gli stili del CI, come nella scheda Testo |

Senza pacchetto CI la scheda inizia con la scheda **Stile attuale** (vedere sotto). Sotto si trovano i colori **usati nel documento**: un clic su un colore apre la scelta del colore, e il colore scelto lo sostituisce in tutto il documento, su tutte le pagine, in un solo passo di annullamento (come [Cambiare il colore ovunque](#simple-color-replace)). Poi seguono i branding, in fondo la riga **Collega pacchetto CI …** (vedere [Collegare un documento a un CI](17-ci-projekte.md#dlg-ci-link)). Con un pacchetto CI la sua scheda sta in alto, la scheda **Stile attuale** sotto.

### Stile del documento {#simple-marke-styles}

La scheda **Stile attuale** mostra a colpo d'occhio che cosa vale nel documento: in alto il nome del branding (oppure **Stile personalizzato**, con **(personalizzato)** se in seguito si è cambiato un colore o un carattere), sotto i cinque ruoli dei colori e il carattere dei titoli e del testo, in fondo una piccola anteprima. Con la scheda si cambiano colori e caratteri per tutto il documento in una volta: tutte le pagine, un clic, un passaggio di annullamento. Così si porta in pochi secondi un modello nei colori della propria associazione o azienda, anche senza pacchetto CI.

Lo stile è uno stato del documento e viene salvato con esso, anche se il documento è ancora vuoto: scegliendo un branding, un colore o un carattere, i nuovi elementi, layout e testi arrivano subito in questo stile. I documenti più vecchi senza stile salvato mostrano i colori e i caratteri che TANGENTA trova nei loro oggetti.

#### Ruoli dei colori {#simple-marke-roles}

Lo stile ha cinque ruoli dei colori, come campi rotondi con il nome sotto (il valore del colore è nella descrizione comando):

| Ruolo | Sotto il campo | Che cosa comprende |
|---|---|---|
| **Colore principale** | Princ. | il colore vivace con la superficie maggiore, ad esempio una fascia colorata o il titolo |
| **Colore secondario** | Second. | il colore vivace successivo |
| **Accento** | Accento | il colore più intenso tra i restanti, spesso piccoli dettagli che attirano lo sguardo |
| **Sfondo** | Sfondo | il colore di sfondo delle pagine o lo [sfondo](#simple-elemente-backgrounds) |
| **Testo** | Testo | il colore della maggior parte del testo |

Un clic su un campo apre la scelta del colore (con **Altri colori …**); il nuovo colore sostituisce il ruolo in tutto il documento. Le tonalità più chiare e più scure dello stesso colore cambiano insieme: una tinta delicata del colore principale diventa una tinta delicata del nuovo. Anche se nel documento non ci sono oggetti in questo ruolo, il colore vale subito: per lo sfondo imposta il colore di sfondo delle pagine, per gli altri ruoli i nuovi elementi, layout e testi arrivano in questo colore. Un documento senza stile mostra per i ruoli mancanti un colore di base tranquillo.

#### Caratteri del documento {#simple-marke-fonts}

Sotto i ruoli dei colori si trovano il **carattere dei titoli** (il carattere più grande del documento) e il **carattere del testo** (quello con più caratteri), ciascuno scritto nel proprio carattere; senza testo nel documento vale il carattere salvato dello stile. Un clic apre un elenco con un campo di ricerca; il carattere scelto vale per tutti i titoli o per tutto il resto del testo, gli stili di paragrafo cambiano insieme, in un solo passo di annullamento. Valgono come titoli i testi nettamente più grandi del testo corrente (almeno un quarto), i paragrafi con uno stile di titolo e i testi «Titolo» e «Sottotitolo» della scheda Testo.

#### Branding {#simple-marke-brandings}

Un **branding** è un insieme di colori e caratteri: una palette di cinque colori, uno per ogni ruolo, e una coppia di caratteri composta da carattere dei titoli e carattere del testo. Ci sono circa 100 branding, ordinati per categorie: **Professionale**, **Moderno**, **Elegante**, **Brochure**, **Caldo**, **Freddo**, **Natura**, **Giocoso**, **Primavera**, **Estate**, **Autunno**, **Inverno**, **Rétro** e **Festoso**. Ogni categoria mostra una fila di tre esempi; **Mostra tutto ›** mostra l'intera categoria, **‹ Tutti i branding** riporta indietro. Le miniature mostrano una piccola pagina nei colori del branding con un titolo nel carattere dei titoli.

Se tenete il mouse per un attimo su un branding, accanto alla striscia delle pagine compare una grande pagina di esempio: titolo e sottotitolo nel carattere dei titoli, un paragrafo nel carattere del testo, le superfici colorate nel colore principale, secondario e di accento, il colore di sfondo come pagina e un campo foto come segnaposto. Così vedete colori e caratteri con precisione, senza modificare nulla. L'anteprima scompare appena il mouse lascia la miniatura.

Un clic applica il branding a tutto il documento, in un solo passo di annullamento. I colori ricolorano il documento: superfici, sfumature, motivi, contorni, testo, ombre a blocco, tabelle e grafici, inoltre gli stili di paragrafo, la [palette del documento](05-fuellung-kontur.md) e il colore di sfondo delle pagine. Se il documento non ha ancora uno sfondo e il fondo della palette non è bianco, le pagine lo ricevono come colore di sfondo, in modo che, per esempio, il testo chiaro di una palette scura resti leggibile. Se invece il fondo è scuro o di un colore intenso (per esempio un manifesto rosso con testo bianco) e la palette è chiara, chiaro e scuro restano come sono: il fondo assume il colore principale della palette (o il suo colore di testo scuro), il testo il suo fondo chiaro. I caratteri: tutti i titoli arrivano nel carattere dei titoli, il resto del testo nel carattere del testo. Che cosa sia un titolo lo decide la dimensione del testo su ogni pagina separatamente: un menu con lunghi listini prezzi in corpo piccolo non trasforma in titolo il testo corrente di un volantino su un’altra pagina.

Il testo resta leggibile: se dopo il cambio di colori un testo si distingue appena dal suo sfondo (per esempio un titolo in un colore secondario chiaro su carta bianca), mantiene la sua tinta e diventa più scuro o più chiaro finché si legge bene; il testo neutro prende il colore del testo o dello sfondo della tavolozza. Su una sfumatura conta il colore nel punto in cui si trova il testo. Il testo chiaro resta chiaro, quello scuro resta scuro; cambia lato solo se dal suo lato non basta nemmeno il bianco o il nero e l’altro lato si legge nettamente meglio. Altrimenti resta com’è, come il testo sulle foto e i colori aziendali di una CI. Per il resto **Controlla prima della stampa …** non segnala alcun contrasto debole dopo un branding.

Il branding scelto vale poi come stile del documento e viene salvato con esso: nuove forme, adesivi, layout, testi e combinazioni di caratteri arrivano nei suoi colori e nei suoi caratteri. Il branding scelto è contornato finché non lo si è modificato. Una miniatura in grigio richiede un carattere che manca sul vostro computer; la sua descrizione e l'avviso sopra portano a **Installa caratteri …**.

#### Che cosa resta {#simple-marke-keep}

Gli oggetti e i livelli bloccati mantengono colori e caratteri (lo sfondo bloccato sul livello «Sfondo» viene ricolorato insieme), così come foto e mockup. I colori collegati a un colore del marchio del CI restano collegati al CI.

Con un pacchetto CI compare per primo il **CI** come branding (colori del marchio e caratteri del CI). Se il CI non consente colori e caratteri estranei, c'è solo questo; se ne consente solo uno dei due, i branding modificano soltanto la parte consentita.

### Colori dalle foto {#simple-photo-colors}

Se il documento contiene foto, la sezione **Colori dalle foto** ne mostra i colori principali (prima le foto della pagina corrente). Un clic su un colore colora l'oggetto selezionato. **Applica come palette di colori** ne fa una palette: i colori più intensi diventano colore principale e secondario, il più chiaro (schiarito) lo sfondo, il più scuro il colore del testo. Gli stessi colori delle foto si trovano nella scelta del colore della barra contestuale, in **Colori foto**. I colori di una singola foto si adottano con il tasto destro del mouse sulla foto: **Usa i colori della foto**.

### Cambia colore ovunque {#simple-color-replace}

Sostituire un colore del documento con un altro su tutte le pagine:

1. Nella scheda **Marchio** fare clic su **Cambia colore ovunque …**.
2. In **Quale colore sostituire?** scegliere un colore del documento.
3. Scegliere il nuovo colore.

Viene sostituito esattamente quel colore, ovunque compaia: riempimenti, punti delle sfumature, motivi, contorni, testo, effetti e stili. L'opacità resta. Gli oggetti bloccati e le foto restano come sono. Il tutto è un passaggio di annullamento.

Si fa più in fretta dalla barra contestuale: con un oggetto selezionato aprire la scelta del colore, attivare in basso **Cambia ovunque** e fare clic sul nuovo colore. Allora non solo l'oggetto riceve il nuovo colore, ma ogni punto del documento che aveva il colore precedente.

Se degli oggetti portano il colore come colore del marchio collegato al CI, TANGENTA chiede nella finestra **Cambia colore ovunque**: questi oggetti restano collegati al CI e mantengono il loro colore; **Cambia gli altri** sostituisce il colore in tutti gli altri punti.

## IA {#simple-ki}

La scheda **IA** riunisce le funzioni IA in grandi pulsanti. Un pulsante è grigio finché non è selezionato nulla di adatto; il suo tooltip ne indica il motivo.

| Pulsante | Effetto | Richiede |
|---|---|---|
| **Genera immagine con IA** | una nuova immagine secondo la propria descrizione, da 1 a 4 varianti (vedere [Genera immagine con IA](#simple-elemente-ai)) | accesso IA con modello di immagini |
| **Disegna con l’IA** | un modello di immagini disegna la foto a matita, a carboncino o ad acquerello | accesso IA con modello di immagini |
| **Migliora immagine** | ottimizzare colori e luce con l'IA | accesso IA con modello di immagini |
| **Estendi immagine** | completa l'immagine mancante fino al bordo pagina con abbondanza | accesso IA con modello di immagini |
| **Aumenta risoluzione** | più pixel per la stampa, la dimensione sulla pagina resta | solo questo computer |
| **Scontorna** | rimuove lo sfondo, su questo computer senza caricamento | solo questo computer |
| **Tratti artistici** | matita, carboncino, acquerello e stili pittorici come Monet o Van Gogh, senza cloud | solo questo computer |
| **Traduci testo** | traduce le pagine di un documento multilingue (vedere [Documenti multilingue](11-seiten-ebenen.md#languages)) | accesso IA |
| **Assistente IA** | lavorare con l'IA nel documento: chiedere, modificare, creare (vedere [Assistente IA](09-ki.md#docker-ai)) | accesso IA |

I pulsanti per le immagini aprono le versioni semplici degli strumenti immagine, vedere [Modificare le immagini](#simple-image). Se non è ancora configurato un accesso IA, **Configura IA …** porta a **Strumenti > Opzioni > Globale > IA** (vedere [Accessi IA](09-ki.md#dlg-ai-accounts)). Per le immagini serve un accesso a OpenAI o Google Gemini con chiave API; il fornitore fattura in base al consumo. Scontorna, Aumenta risoluzione e Tratti artistici calcolano sul proprio computer e non costano nulla.

## Livelli {#simple-ebenen}

La scheda **Livelli** elenca gli oggetti della pagina corrente. Ciò che sta in alto è in primo piano.

- Un **clic** su una voce seleziona l'oggetto.
- **Trascinare** nell'elenco cambia l'ordine: ciò che si trascina verso l'alto finisce davanti agli altri oggetti.
- L'**occhio** nasconde e mostra di nuovo un oggetto. Gli oggetti nascosti non compaiono né sullo schermo né in stampa né in PDF e immagini.
- Il **lucchetto** blocca un oggetto: non lo si può più spostare né modificare. Così si protegge ad esempio uno sfondo.

Se sulla pagina non c'è ancora nulla, la scheda lo indica. Più possibilità offre la [Gestione oggetti](11-seiten-ebenen.md#docker-objects) in «Avanzato».

## Lettere T, R, C e L {#simple-letters}

In «Semplice» una singola lettera inserisce subito un oggetto al centro della pagina visibile e lo seleziona:

| Tasto | Inserisce |
|---|---|
| `T` | una [casella di testo](#simple-textfeld); si può iniziare subito a digitare |
| `R` | un rettangolo |
| `C` | un cerchio |
| `L` | una linea |

Le lettere funzionano solo se non si sta modificando un testo e nessun campo di inserimento ha il cursore. Quando si digita in un testo o in un campo, scrivono normalmente. In «Avanzato» queste lettere non hanno questo effetto.

## Ricerca comandi {#simple-command-search}

La **Ricerca comandi** trova qualsiasi comando di TANGENTA, anche quelli che mancano nei menu brevi di «Semplice», e inoltre i punti adatti della guida. Così si richiamano ad esempio «Adatta testo al tracciato», «Stampa unione» o «Imposizione» senza passare ad «Avanzato».

Come aprirla:

- premere `/` (solo in «Semplice», non mentre si scrive in un testo o in un campo),
- premere `Ctrl+F` (in ogni prospettiva tranne «Adobe® InDesign®»: lì `Ctrl+F` cerca testo come di consueto),
- fare clic su **Cerca** nella [barra superiore](#simple-topbar) oppure
- scegliere **Aiuto > Ricerca comandi …**.

Digitare che cosa si vuole fare, ad esempio «curve», «abbondanza» o «inserisci pagina». I risultati compaiono già durante la digitazione, anche senza accenti («modalita» trova «Modalità») e con parole inglesi («export»).

| Parte dell'elenco | Significato |
|---|---|
| **Comandi** | il nome del comando, sotto il suo menu (ad esempio **Bitmap**), a destra la scorciatoia da tastiera; gli interruttori mostrano **attivo** o **disattivo** |
| comandi grigi | al momento non disponibili; sotto è indicato il motivo, ad esempio «Seleziona prima un’immagine.» |
| **Guida** | sezioni della guida; un clic apre la guida in quel punto |
| **Cerca in tutta la guida: «…»** | apre la guida con tutte le pagine che contengono queste parole |

Senza parola di ricerca l'elenco mostra **Usati di recente** e **Proposte** adatte alla selezione, per un'immagine ad esempio **Aumenta risoluzione con IA …**.

Con `↑` e `↓` si sceglie un risultato, `Enter` lo esegue, `Esc` chiude la ricerca; un clic su un risultato ha lo stesso effetto di `Enter`. Il comando agisce esattamente come dal menu, con il proprio passaggio di annullamento. Anche in «Avanzato» c'è la Ricerca comandi (`Ctrl+F`, **Aiuto > Ricerca comandi …**).

## La barra contestuale {#simple-context}

La barra contestuale in alto mostra solo l'essenziale per ciò che si è selezionato. È la barra delle proprietà di «Avanzato» in forma breve, con pulsanti grandi.

| Selezione | Pulsanti |
|---|---|
| nulla | **Formato pagina** (con **Dimensione personalizzata**), larghezza e altezza, **Verticale** e **Orizzontale**, **Sfondo** (colore delle pagine), **Abbondanza:** |
| testo | **Carattere**, **Più piccolo**, dimensione font, **Più grande**, **Colore**, **Grassetto**, **Corsivo**, **Allineamento** (a sinistra, centrato, a destra, giustificato), **Sottolineato**, **Barrato**, **Maiuscole e minuscole**, **Elenco**, **Spaziature**, **Effetti**, **Trasparenza**, vedere [Formattare il testo](#simple-context-text) e [Effetti di testo](#simple-text-effects) |
| forma, gruppo, cornice foto | **Riempimento**, **Contorno** (spessore e colore, **Nessun contorno**), **Angoli** (per i rettangoli), **Trasparenza**, **Specchia**; per una cornice foto vuota per primo **Immagine IA …** (vedere [Genera immagine con IA](#simple-elemente-ai)) |
| illustrazione (multicolore) | **Cambia colori** al posto di **Riempimento**, vedere [Cambiare i colori](#simple-graphics-colors), inoltre **Contorno**, **Trasparenza** e **Specchia** |
| linea | **Colore**, **Spessore**, **Tipo di tratteggio**, **Estremità della linea** (anche **Inizio** e **Fine** separatamente, vedere [Linee](#simple-elemente-lines)), **Trasparenza**, **Specchia** |
| immagine | gli strumenti immagine, vedere [Modificare le immagini](#simple-image); inoltre **Bordo**, **Trasparenza** e **Specchia** |
| grafico | **Tipo**, **Modifica dati …**, **Colori**, **Legenda**, Mostra valori, In pila, **3D**, **Trasparenza** |
| tabella | **Stile**, **Colore**, **Linee**, **Trasparenza**, vedere [Tabelle](#simple-elemente-tables) |
| sfondo della pagina | **Colore** oppure **Colore 1**, **Colore 2** e **Direzione** oppure **Motivo**, **Base** e **Dimensione**, inoltre **Trasparenza**, **Cambia …**, **Stacca** e **Rimuovi**, vedere [Sfondi](#simple-elemente-backgrounds) |

Per ogni selezione (tranne lo sfondo) si aggiungono: **Posizione** (avanti e indietro, allineare alla pagina, vedere [Posizione](#simple-position)), **Copia formato** (vedere [Copia formato](#simple-format-painter)), **Duplica** (`Ctrl+D`), **Elimina** (`Del`), **Blocca** o **Sblocca** e **Altro …**.

Se la finestra è stretta, i pulsanti mostrano solo la loro icona (il nome compare allora nel tooltip) e il campo del carattere diventa più stretto.

**Altro …** apre le finestre di dialogo complete come in «Avanzato», a seconda della selezione ad esempio **Carattere e paragrafo …**, **Stili …**, **Riempimento …**, **Riempimento sfumato …**, **Penna contorno …**, **Angoli …**, **Trasforma …** e **Proprietà oggetto …**. Se non è selezionato nulla, offre **Imposta pagina …**, **Sfondo …** e **Gestisci pagine …**; per un'immagine tutti i comandi del menu **Bitmap**.

**Scegliere i colori:** un pulsante colore apre una selezione con i **Colori del marchio** del CI, i **Colori del documento**, i **Colori foto** (colori principali delle foto nel documento, vedere [Colori dalle foto](#simple-photo-colors)) e i **Colori di base** (40 colori: toni di grigio, poi una tinta per colonna nelle gradazioni chiara, intensa, profonda e scura); **Nessuno** rimuove il colore, **Altri colori …** apre la finestra di dialogo completa dei colori. Un colore del marchio resta collegato al CI. Per un **riempimento** (non per contorno e testo) seguono le **Sfumature** come sotto [Sfondi](#simple-elemente-backgrounds), le prime due ricavate dai colori del documento; **Mostra tutto** le mostra tutte. Un clic riempie gli oggetti selezionati con la sfumatura; la sua direzione dipende dall'oggetto. La sfumatura attuale è evidenziata. Se il colore precedente compare anche altrove nel documento, in basso c'è l'interruttore **Cambia ovunque**: se è attivato, il colore scelto lo sostituisce su tutte le pagine, vedere [Cambia colore ovunque](#simple-color-replace).

**Abbondanza:** fin dove sfondi e immagini possono sporgere oltre il bordo della pagina. Le tipografie richiedono di solito 3 mm. Il valore vale anche per **PDF per la tipografia**.

### Formattare il testo {#simple-context-text}

Se si sta modificando un testo, i pulsanti agiscono sulla parte evidenziata o sul paragrafo che contiene il cursore; se il testo è soltanto selezionato, sull'intero testo.

| Pulsante | Effetto |
|---|---|
| **Sottolineato**, **Barrato** | linea sotto il testo o attraverso il testo; un secondo clic la rimuove |
| **Maiuscole e minuscole** (aA) | **Come scritto**, **MAIUSCOLE**, **minuscole** o **Maiuscoletto**. Cambia solo la visualizzazione: scegliendo di nuovo **Come scritto**, il testo torna come lo si è digitato |
| **Elenco** | **Nessun elenco**, **Elenco puntato** (•) o **Elenco numerato** (1., 2., 3. …). La numerazione prosegue attraverso i paragrafi numerati consecutivi; ogni paragrafo (`Enter`) è una voce dell'elenco |
| **Spaziature** | **Spaziatura caratteri** (in millesimi della dimensione del carattere, da −200 a 800; 0 = normale) e **Interlinea** (dal 50 al 300 %; 100 % = normale), ciascuna con un cursore. Mentre si trascina si vede l'effetto; il tutto è un unico passaggio di annullamento |
| **Trasparenza** | come per le forme, 0 % = coprente |

### Effetti di testo {#simple-text-effects}

**Effetti** nella barra contestuale apre, per un testo selezionato, una selezione con anteprime: ogni riquadro mostra i primi caratteri del proprio testo nel suo carattere e nel suo colore con l'effetto. Un clic applica l'effetto a tutti i testi selezionati; sotto, con il cursore **Intensità**, si imposta quanto forte agisce.

| Gruppo | Effetto | Risultato |
|---|---|---|
| **Stile** | **Nessuno** | rimuove l'effetto di stile; un testo vuoto viene di nuovo riempito |
| | **Ombra** | ombra obliqua sotto il testo; intensità = distanza e morbidezza |
| | **Sollevamento** | ombra morbida proprio sotto: il testo fluttua sopra la pagina |
| | **Vuoto** | solo il contorno delle lettere nel colore del testo; intensità = spessore del tratto |
| | **Contorno** | bordo colorato attorno alle lettere, il riempimento resta; intensità = larghezza del bordo |
| | **Bagliore** | alone morbido nel colore del testo (con testo nero o grigio nel colore principale del documento) |
| | **Sfalsato** | lettere vuote sopra un'area colorata sfalsata |
| | **Sfondo** | area colorata dietro il testo per evidenziarlo; intensità = quanto sporge oltre il testo |
| | **Blocco** | ombra piena come ritagliata da un blocco |
| **Forma** | **Diritto** | rimuove la deformazione |
| | **Arco** | testo ad arco; cursore verso destra = arco verso l'alto, verso sinistra = arco verso il basso |
| | **Onda** | testo a onda |
| | **Rigonfiamento** | testo più alto al centro |
| | **Prospettiva** | il testo si allontana verso il fondo |

- Uno stile e una forma si possono combinare, ad esempio **Ombra** con **Arco**. Il cursore agisce sull'effetto su cui si è fatto clic per ultimo; la didascalia a sinistra lo indica.
- Ogni clic è un passaggio di annullamento, così come ogni trascinamento del cursore.
- Contorno, Sfondo, Sfalsato e Blocco usano un colore del documento che si distingue nettamente dalla scritta (di solito il colore secondario).
- Il testo resta testo: lo si modifica ancora con un doppio clic. Se poi si cambiano molto il testo o la larghezza, fare di nuovo clic sulla forma perché si adatti.
- Gli effetti sono quelli di «Avanzato»: [Ombra esterna e ombra a blocchi](07-effekte.md), contorno del testo e [Inviluppo](07-effekte.md#docker-envelope). Lì si impostano con precisione colore, direzione e tutto il resto. Nel PDF e in stampa appaiono come sulla pagina.

### Linee, bordo e specchiatura {#simple-context-lines}

| Pulsante | Effetto |
|---|---|
| **Tipo di tratteggio** (per le linee) | continua, tratteggiata, punteggiata e altri stili di linea |
| **Estremità della linea** (per le linee) | **Senza freccia**, **Freccia alla fine**, **Freccia all’inizio**, **Frecce a entrambe le estremità** |
| **Bordo** (per le immagini) | una cornice attorno all'immagine: **Nessun bordo**, uno spessore (un'immagine senza bordo ne riceve così uno grigio scuro) e **Colore bordo …** |
| **Specchia** | **Specchia orizzontalmente** (scambia sinistra e destra) o **Specchia verticalmente** (scambia alto e basso) |

### Posizione {#simple-position}

**Posizione** apre un pannello a comparsa con due parti. Resta aperto finché non si fa clic altrove; così si provano più posizioni una dopo l'altra.

| Parte | Pulsanti |
|---|---|
| **Livello** | **Porta in primo piano**, **Porta avanti**, **Porta indietro**, **Porta in fondo**. Uno sfondo bloccato resta sempre in fondo |
| **Allinea alla pagina** | **Sinistra**, **Centro orizzontale**, **Destra**, **Alto**, **Centro verticale**, **Basso**: sposta la selezione sul bordo della pagina o al centro della pagina |

Se sono selezionati più oggetti, **Allinea alla pagina** li sposta come un tutt'uno; la loro posizione reciproca resta. Ogni clic è un passaggio di annullamento. Per allineare gli oggetti tra loro o posizionarli esattamente in millimetri, passare per questo passaggio ad «Avanzato» (**Disponi > Allinea e distribuisci**) oppure usare **Altro … > Trasforma …**.

### Copia formato {#simple-format-painter}

**Copia formato** (il rullo) dà a un oggetto l'aspetto di un altro:

1. Selezionare l'oggetto che ha già l'aspetto desiderato.
2. Fare clic su **Copia formato** nella barra contestuale (o nel [menu contestuale](#simple-contextmenu)). Il puntatore del mouse diventa un rullo.
3. Fare clic sull'oggetto che deve ricevere questo formato. `Esc` annulla.

| Da → a | Che cosa viene trasferito |
|---|---|
| testo → testo | carattere, dimensione, colore, grassetto, corsivo e gli altri formati carattere, il formato paragrafo (allineamento, spaziature), contorno e trasparenza; il testo stesso resta |
| forma → forma | riempimento, contorno (colore, spessore, tipo di tratteggio, estremità della linea) e trasparenza |
| testo → forma, forma → testo | il colore (il colore del testo diventa riempimento e viceversa), contorno e trasparenza |
| da o verso un'immagine | bordo e trasparenza |

Il trasferimento è un passaggio di annullamento; dopo, l'oggetto di destinazione è selezionato.

## Maniglie: ridimensionare e ruotare {#simple-handles}

Un oggetto selezionato mostra maniglie rotonde agli angoli, barrette sui lati e sotto la **maniglia di rotazione**, un pulsante rotondo con una freccia.

| Maniglia | Effetto |
|---|---|
| angolo | ridimensiona in modo uniforme, nulla viene deformato; un testo cresce insieme al carattere |
| lato | cambia solo la larghezza o l'altezza di una forma o di un'immagine. Un testo ha solo le maniglie a sinistra e a destra: cambiano la larghezza della [casella di testo](#simple-textfeld), le lettere restano. Una cornice di testo ad altezza fissa ha in più le maniglie in alto e in basso per la sua altezza; un testo ruotato ha solo gli angoli |
| maniglia di rotazione | ruota attorno al centro della selezione. A 0°, 45°, 90° … scatta; con `Shift` o `Ctrl` ruota a passi dell'[angolo di vincolo](20-optionen.md#opt-ws-edit) (predefinito 15°). L'angolo compare accanto al puntatore del mouse, contato in senso orario (un quarto di giro verso destra mostra 90°) |

- Se sono selezionati più oggetti o se un gruppo contiene del testo, ci sono solo gli angoli e la maniglia di rotazione; così nessun carattere viene deformato.
- `Shift` durante il trascinamento di una maniglia ridimensiona a partire dal centro.
- Se la maniglia di rotazione dovesse trovarsi sotto, fuori dalla finestra, compare sopra l'oggetto.

In «Avanzato» valgono le maniglie abituali: un secondo clic sulla selezione mostra le maniglie per ruotare e inclinare.

## Il menu contestuale {#simple-contextmenu}

Un clic con il tasto destro del mouse su un oggetto apre in «Semplice» un menu breve:

| Voce | Effetto |
|---|---|
| **Modifica dati del grafico …** | solo per un grafico, in cima: apre la finestra di dialogo [Dati del grafico](04-objekte.md#dlg-chart) |
| **Copia**, **Incolla**, **Duplica**, **Elimina** | come `Ctrl+C`, `Ctrl+V`, `Ctrl+D` e `Del` |
| **Copia formato** | vedere [Copia formato](#simple-format-painter) |
| **Allinea alla pagina ›** | **Sinistra**, **Centro**, **Destra**, **Alto**, **Centro**, **Basso**, come in [Posizione](#simple-position) |
| **Livello ›** | **Porta in primo piano**, **Porta avanti**, **Porta indietro**, **Porta in fondo** |
| **Link …**, **Testo alternativo …** | un collegamento o una descrizione per i lettori di schermo sull'oggetto |
| **Usa i colori della foto** | solo per una foto: i suoi colori principali come palette di colori su tutto il documento, vedere [Colori dalle foto](#simple-photo-colors) |
| **Blocca oggetto** o **Sblocca oggetto** | un oggetto bloccato non si può più spostare né modificare |
| **Raggruppa** o **Annulla raggruppamento** | riunisce più oggetti selezionati in un gruppo o lo scioglie di nuovo |
| **Tutti i comandi …** | apre nello stesso punto il menu contestuale completo come in «Avanzato» |

Un clic destro su un punto vuoto offre **Incolla**, **Seleziona tutto** e **Tutti i comandi …**; se la pagina ha uno [sfondo](#simple-elemente-backgrounds), anche **Modifica sfondo** (lo seleziona, la barra contestuale mostra i suoi pulsanti) e **Rimuovi sfondo**.

## Modificare le immagini {#simple-image}

Se si seleziona un'immagine, la barra contestuale mostra gli strumenti immagine. Offrono le funzioni per le immagini di «Avanzato» in forma semplice: un clic o pochi suggerimenti con anteprima, al massimo un cursore **Intensità**, poi **Applica**. **Altro …** apre di volta in volta la finestra di dialogo completa con tutte le impostazioni. Ogni **Applica** è un passaggio di annullamento.

| Pulsante | Effetto |
|---|---|
| **Migliora** | ottimizzare l'immagine con l'IA: colori, luce e nitidezza |
| **Estendi** | estendere l'immagine con l'IA, ad esempio fino al bordo pagina con abbondanza |
| **Scontorna** | rimuovere lo sfondo con un clic; la freccia accanto apre l'**Assistente di scontorno …** |
| **Effetti** | tratti artistici, filtri foto, creativi e 3D con anteprime |
| **Ritaglia** | tracciare una cornice attorno all'immagine e ritagliare |
| **Raddrizza** | raddrizzare un orizzonte storto con un cursore |
| **Ricalca** | convertire in vettori (SuperTrace) |
| **Aumenta risoluzione** | più pixel con l'IA per la stampa, la dimensione sulla pagina resta |

Se un pulsante è grigio, il suo tooltip ne indica il motivo, ad esempio «L’immagine è bloccata. Sbloccala prima di modificarla.».

### Migliora {#simple-image-improve}

La finestra di dialogo **Migliora immagine** offre i suggerimenti **Naturale**, **Vivace**, **Caldo**, **Freddo** e **Luminoso**.

- **Migliora con IA** invia l'immagine al fornitore IA configurato. L'IA impiega di solito da mezzo minuto a due minuti. Ogni richiesta dà una variante; **Applica** la adotta, **Altra variante** chiede di nuovo.
- **Regola automaticamente senza IA** bilancia toni e colori direttamente in TANGENTA, senza IA e senza costi.

Se manca un accesso IA con modello di immagini, **Configura IA …** porta alle opzioni. Per saperne di più: [Ottimizza immagine con IA](08-bitmaps.md#dlg-ai-image).

### Estendi {#simple-image-expand}

La finestra di dialogo **Estendi immagine** fa dipingere all'IA l'immagine mancante ai bordi. Suggerimenti:

| Suggerimento | Effetto |
|---|---|
| **Fino al bordo pagina con abbondanza** | l'immagine arriva poi oltre il bordo della pagina |
| **Proporzioni …** | completa l'immagine con altre proporzioni |
| **Riempi la cornice** | riempie completamente la cornice foto |
| **Libero (mm per lato) …** | misure proprie per ogni lato |

L'anteprima mostra la nuova dimensione in pixel e il bordo a scacchi che l'IA dipinge. **Estendi con IA** avvia l'operazione. Per saperne di più: [Estendi l’immagine con l’IA](08-bitmaps.md#dlg-ai-expand).

### Scontorna

**Scontorna** rimuove lo sfondo con un clic. Il modello IA calcola su questo computer, nessuna immagine viene caricata. Una finestra mostra i passaggi **Carica modello**, **L’IA cerca il soggetto** e **Calcola bordi**. Per le immagini difficili (capelli, vetro, colori simili) la freccia accanto al pulsante apre l'[Assistente di scontorno](08-bitmaps.md#dlg-cutout-assistant).

### Effetti {#simple-image-effects}

La finestra di dialogo **Effetti** mostra a sinistra anteprime della propria foto, ordinate per gruppi:

| Gruppo | Effetti |
|---|---|
| **Tratti artistici** | Matita, Carboncino, Acquerello, Pittura a olio e gli stili pittorici Monet, Renoir, Van Gogh, Seurat e Cézanne |
| **Filtri foto** | Automatico, Più caldo, Più freddo, Più chiaro, Più vivace, Bianco e nero, Bicromia, Sfocatura, Più nitido |
| **Creativo** | Vignettatura, Cornice, Mosaico, Cristalli, Blocco di vetro, Mezzatinta, Poster, Solarizzazione, Vetro fumé |
| **3D** | Rilievo, Sfera, Gonfia, Pizzica, Ruota, Prospettiva, Cilindro, Arricciatura pagina |

1. Fare clic su un'anteprima. A destra compare l'anteprima grande.
2. Con **Intensità:** impostare quanto forte deve agire l'effetto.
3. **Confronta prima e dopo** mostra l'originale per il confronto.
4. Fare clic su **Applica**.

**Altro …** apre la finestra di dialogo completa di questo effetto, vedere [Effetti bitmap](08-bitmaps.md#dlg-bitmap-effects).

### Ritaglia

**Ritaglia** sovrappone all'immagine una cornice con maniglie. Trascinare le maniglie finché nella cornice resta solo l'inquadratura desiderata, poi fare doppio clic nella cornice o premere `Enter`.

### Raddrizza {#simple-image-straighten}

Trascinare il cursore **Ruota:** finché l'orizzonte o i bordi sono paralleli alle linee guida. Il bordo viene poi ritagliato in modo che non restino angoli vuoti. **0°** riporta il cursore a zero. Per saperne di più: [Raddrizza immagine](08-bitmaps.md#dlg-straighten).

### Ricalca {#simple-image-trace}

Il ricalco trasforma l'immagine in aree vettoriali che si possono ingrandire e ricolorare senza perdita di qualità. Scegliere un suggerimento:

| Suggerimento | Per |
|---|---|
| **Logo** | poche campiture di colore nette con bordi lisci |
| **Foto dettagliata** | molti colori e dettagli fini |
| **Disegno al tratto** | linee scure su fondo chiaro, ad esempio uno schizzo |

Per saperne di più: [SuperTrace](08-bitmaps.md#dlg-trace).

### Aumenta risoluzione

**Aumenta risoluzione** apre la finestra di dialogo [Aumenta risoluzione con IA](08-bitmaps.md#dlg-ai-upscale). Ricalcola per la stampa le foto troppo piccole, a richiesta tutte le immagini del documento in una volta.

### Disegna con l’IA {#simple-image-draw}

Scegliere uno stile (**Matita**, **Carboncino**, **China**, **Acquerello**, **Impressionismo**) e, se si desidera, scrivere che cosa si vuole, ad esempio «tratto morbido» o «più colore». **Disegna** invia l'immagine al modello di immagini. Per saperne di più: [Disegna con l’IA](08-bitmaps.md#dlg-ai-art).

## Pagine: la striscia delle pagine {#simple-pages}

La striscia delle pagine a destra della pagina mostra tutte le pagine come piccole miniature una sotto l’altra. La pagina corrente è evidenziata.

| Parte | Effetto |
|---|---|
| clic su una miniatura | passa a quella pagina |
| Doppio clic su una miniatura | passa a questa pagina e la adatta alla finestra |
| Tasti freccia | alla pagina successiva o precedente |
| trascinare una miniatura | riordina le pagine (un passaggio di annullamento) |
| Clic destro su una miniatura | **Duplica** o **Elimina** la pagina, più **Pagine a destra** e **Pagine in basso** |
| Clic destro accanto | **Pagine a destra** e **Pagine in basso** |
| **+** | inserisce dopo la pagina corrente una pagina delle stesse dimensioni |
| **Vista griglia** | mostra tutte le pagine affiancate (Vista multipagina); lì si possono anche modificare |
| zoom | **Zoom sulla pagina** o un livello fisso dal 25 % al 400 % |

### A destra o in basso {#simple-pages-placement}

Gli schermi panoramici (16:9) hanno poca altezza, e i formati verticali come volantini, manifesti e lettere dipendono dall’altezza. Per questo la striscia si trova fin dall’inizio a destra: la pagina diventa più grande. Chi lavora soprattutto in orizzontale la preferisce forse sotto la pagina.

- **Visualizza › Pagine in basso**: la striscia è orizzontale sotto la pagina, le miniature affiancate.
- **Visualizza › Pagine a destra**: di nuovo verticale a destra.

Gli stessi due comandi si trovano nel menu contestuale della striscia. TANGENTA ricorda la scelta per il prossimo avvio. Se con **Altro …** si apre un pannello ancorabile come **Proprietà oggetto**, questo si trova a sinistra della striscia; la striscia mantiene la sua larghezza.

### Dimensione della striscia {#simple-pages-size}

Trascinate la striscia dal suo bordo verso la pagina per renderla più larga o più stretta (in basso: più alta o più bassa): le miniature crescono e si riducono con essa e restano nitide. Con una striscia molto stretta il numero di pagina compare nella miniatura. TANGENTA ricorda la dimensione separatamente per destra e basso.

In una finestra piccola la striscia diventa più compatta: le miniature si riducono e portano il proprio numero. A destra succede in una finestra stretta (meno di 1400 pixel di larghezza), in basso in una finestra bassa (meno di 900 pixel di altezza). Così resta più spazio per la pagina.

## Ridimensiona {#simple-resize}

**Ridimensiona …** nella barra superiore o nel menu **File** trasforma il documento nello stesso documento in un altro formato, ad esempio un manifesto A4 in un post Instagram.

1. Scegliere un formato dall'elenco:
    - **Carta**: da A0 ad A6, Lettera, Legale, Biglietto da visita
    - **Schermo e social media**: Post Instagram, Instagram quadrato, Storia Instagram, Post Facebook, Miniatura YouTube, Presentazione 16:9 (in pixel)
    - **Dimensione personalizzata …**: larghezza e altezza in mm o px
2. Per i formati carta scegliere l'**Orientamento:** **Verticale** o **Orizzontale**. Sotto l'elenco è indicata la nuova dimensione della pagina. Con **Dimensione personalizzata …** l'orientamento scambia larghezza e altezza (Orizzontale: la larghezza è il lato più lungo).
3. Decidere se creare una copia o modificare questo documento (vedere sotto).
4. Fare clic su **Crea copia** o su **Ridimensiona**.

| Impostazione | Effetto |
|---|---|
| **Modifica questo documento** disattivato (predefinito) | TANGENTA crea una copia nel nuovo formato, ad esempio «Manifesto (A4 Verticale)». Il documento resta com'è. |
| **Modifica questo documento** attivato | cambia il formato di questo documento; un passaggio di annullamento |

Il contenuto viene scalato in modo uniforme e centrato, nulla viene deformato. Se le proporzioni non corrispondono, resta spazio ai bordi. Per una foto, **Estendi** (Estendi l'immagine con l'IA) la completa fino al bordo. Se il formato pagina è bloccato dal CI, TANGENTA lo segnala e non modifica nulla.

> **Suggerimento:** TANGENTA converte i formati in pixel in mm a 96 dpi. Scaricando come immagine, l'immagine viene creata esattamente con questi pixel.

## Etichette {#simple-labels}

Per mittenti, indirizzi, scritte, vasetti, dorsi di raccoglitori, cartellini con il nome ed etichette rotonde nella [pagina iniziale](#simple-start) c'è il riquadro **Etichette**. La ricerca lo trova anche con «adesivo», «etichetta indirizzo» o «label». La stessa procedura si avvia in qualsiasi momento con **File > Nuove etichette …**, in «Semplice» come in «Avanzato»; qui c'è inoltre il menu **Strumenti > Etichette** (vedere [Etichette](12-dateien.md#labels)).

**Due passi:** prima la finestra di dialogo chiede **Per cosa ti servono le etichette?** Ogni riquadro mostra un piccolo esempio: **Mittente**, **Indirizzi**, **Scritte** (scatoline, scomparti, archivio), **Vasetti e regali**, **Dorsi di raccoglitori**, **Cartellini con il nome**, **Inventario** (numeri), **Rotondo e CD/DVD** e **Personalizzate** (vuote). Poi chiede **Quale foglio?** Digitare nel campo di ricerca il numero stampato sulla confezione (ad esempio «3474» o «L7160») oppure scegliere uno dei riquadri. In alto ci sono i fogli usati di recente, sotto quelli adatti allo scopo. **Tutti i produttori** apre l'intero elenco con circa 1500 fogli. **Crea** crea il documento: la pagina è un'etichetta, già impaginata, nei colori e nei caratteri del documento.

In un documento di etichette la barra superiore mostra la dimensione come «Etichetta 70 × 37 mm (Avery Zweckform 3474)» e accanto **Ridimensiona …**. Un altro foglio si sceglie nella scheda **Etichette** sotto **1 Foglio** con il link **Cambia foglio …** (apre solo il secondo passo). Entrambi cambiano la dimensione di tutte le etichette del foglio contemporaneamente.

**La scheda «Etichette»:** aprendo un documento di etichette, a sinistra nella barra laterale si apre la scheda **Etichette** (un secondo clic sulla scheda la chiude, come per le altre). È più larga delle altre e segue il flusso di lavoro dall'alto in basso: **1 Foglio**, **2 Elenco**, **3 Progettazione**, **4 Stampa**. Con un documento normale mostra «Questo documento non ha etichette» e la scheda **Crea etichette …** (lo stesso di **File > Nuove etichette …**).

**Ogni etichetta singolarmente:** con la sezione **3 Progettazione** si modifica ogni etichetta per conto suo, senza perdere la progettazione comune. Compare in ogni documento di etichette con una pagina, anche più vecchio; non c'è nulla da attivare. I vecchi documenti con più pagine non l'hanno. Vedere [Sezione 3 «Progettazione»](#simple-labels-strip).

**2 Elenco:** l'elenco è una tabella con le colonne dello scopo (ad esempio Nome, Cognome, Via, NPA, Località) e la colonna **Quantità** (predefinito 1; **tutto il foglio** riempie tutte le posizioni libere). Le celle si modificano direttamente; sotto l'ultima riga l'elenco cresce da solo. La riga scelta è l'etichetta attuale. Sopra la tabella c'è una riga di strumenti con icone (il nome è nella descrizione comando), a destra lo scorrimento **‹ 4 di 7 ›**:

- **Importa …** (foglio con freccia; finché l'elenco è vuoto, con testo e blu) carica un elenco da Excel, Calc o da un file CSV (con più fogli TANGENTA chiede il foglio). Poi nella finestra di dialogo [Importa elenco](#simple-labels-import) si controlla se la prima riga è un'intestazione di colonna e come si chiamano le colonne. Se l'elenco contiene già righe, chiede: sostituire o aggiungere.
- **Nuova etichetta** (righe con più, `Ctrl+Invio`) crea una nuova etichetta dopo quella scelta. Celle copiate da Excel o un elenco di righe si incollano con `Ctrl+V`; creano righe.
- **Elimina riga** (righe con croce, oppure `Canc`) elimina le righe scelte; con il mouse se ne scelgono più d'una. **Annulla** le ripristina.
- **Colonne** (menu) aggiunge colonne, le rinomina (anche con doppio clic sull'intestazione della colonna) o le elimina; nello stesso menu c'è **Genera numeri …**. Rinominando, i segnaposto nell'etichetta seguono; eliminando una colonna che l'etichetta usa ancora, l'elenco lo segnala sotto la tabella.
- Le righe il cui testo non entra nell'etichetta nemmeno ridotto sono arancioni nell'elenco.

**Segnaposto nell'etichetta:** le colonne compaiono visibili come **{Nome}**, **{Cognome}** e così via nell'etichetta, con uno sfondo discreto (solo sullo schermo, non nella stampa). Il proprio testo si scrive semplicemente accanto, ad esempio «Mittente: {Nome} {Cognome}». Una barra di avviso dopo l'importazione lo spiega una volta. Altri campi si inseriscono così:

- clic sull'**intestazione di una colonna** dell'elenco, oppure
- **Inserisci campo** (sotto **3 Progettazione**): mette il campo nel punto del cursore di testo, senza cursore come nuova riga nell'etichetta.

I campi vuoti non danno una riga vuota: una riga che consiste solo di campi vuoti viene omessa. L'etichetta mostra i valori dell'etichetta scelta; come si chiama un campo lo mostra un suggerimento quando il mouse vi si ferma sopra. Se invece dei valori si vogliono vedere i nomi, per ricostruire il modello, scegliere sotto **3 Progettazione** in **Visualizzazione** l'opzione **Segnaposto**; con **Dati** si vedono di nuovo i valori.

**4 Stampa:** la sezione mostra l'intero foglio attuale con i dati reali come carta (Foglio 1, Foglio 2 …). Un clic su un'etichetta nel foglio porta a quell'etichetta: la grande etichetta salta lì. La cornice nel foglio mostra l'etichetta attuale, un punto arancione un'etichetta con valori propri. Un clic su una posizione libera crea una nuova etichetta; lo dice il suggerimento «Clic: modifica etichetta · posizione libera: nuova etichetta». Sopra c'è una riga di strumenti: a sinistra **Posizioni usate** con il pulsante a matita accanto, a destra «Foglio 1 di 2» con **‹ ›** per scorrere (anche con la rotellina del mouse sopra la carta). Un clic sulla matita (o su **Posizioni usate**) attiva la marcatura: il pulsante resta blu e premuto, una barra info blu stretta mostra «Clicca sulle posizioni già usate.», l'area attorno al foglio riceve un bordo blu, e un clic su una posizione nel primo foglio la marca come **già usata** (un secondo clic la libera di nuovo). **Fatto** nella barra info o un secondo clic sulla matita termina la marcatura; poi compare ad esempio «Posizioni usate: 9». Così si continua a stampare su un foglio già iniziato. In basso a destra **Stampa di prova** stampa su carta normale con i bordi di tutte le etichette e **Stampa …** (blu) stampa i fogli; durante la marcatura entrambi attendono.

### Sezione 3 «Progettazione» {#simple-labels-strip}

La sezione **3 Progettazione** è nella scheda **Etichette**, nelle altre prospettive nella finestra mobile **Etichette** ([Etichette](12-dateien.md#labels-dock)). Contiene solo ciò che riguarda l'aspetto dell'etichetta: in alto una riga di strumenti, sotto tre righe con l'etichetta a sinistra e la scelta a destra:

- **Inserisci campo** (menu): mette un campo dell'elenco nell'etichetta, ad esempio {Nome}.
- **Come le altre:** annulla tutti i valori propri che l'etichetta attuale ha ricevuto con **Solo questa**: colore, carattere, dimensione e posizione propri, oggetti aggiunti o eliminati, una progettazione propria e un testo proprio (in grassetto nell'elenco). L'etichetta appare poi esattamente come le altre. I dati dell'elenco restano sempre come sono (indirizzo, nome, anche un valore corretto lì), così come la quantità e il **Progetto** scelto. Il pulsante è attivo solo se l'etichetta ha valori propri; **Annulla** ripristina tutto in un passaggio.
- **Visualizzazione:** **Dati** mostra sull'etichetta i valori dell'elenco (predefinito), **Segnaposto** i campi come {Nome}, con sfondo discreto (solo sullo schermo). In **Segnaposto** lo strumento Testo modifica direttamente il modello. La scelta vale per il documento e resta salvata.
- **Vale per:** **Tutte** o **Solo questa**, vedere sotto.
- **Progetto:** la selezione per un foglio misto, vedere sotto.

Lo scorrimento appartiene all'elenco: **‹ 4 di 12 ›** è a destra nella riga di strumenti direttamente sopra la tabella. Si può anche digitare il numero per saltare subito lì. Anche `Pag su` e `Pag giù` scorrono; cliccare una riga dell'elenco o un'etichetta nel foglio porta ugualmente lì. Quante volte un'etichetta viene stampata è indicato nella colonna **Quantità** della tabella (**tutto il foglio** riempie tutte le posizioni libere). **Nuova etichetta** sopra la tabella (`Ctrl+Invio`, anche durante la scrittura) crea una nuova etichetta dopo l'attuale e passa a **Solo questa**: i campi dell'elenco (indirizzo, nome) restano vuoti, la prima cella è subito aperta per scrivere; i testi fissi del progetto vengono ripresi. Lo stesso fa un clic su una posizione libera nel foglio. Un documento senza elenco (ad esempio mittente) mostra la riga **Quantità** e con il link **Crea elenco** ottiene l'elenco. Dopo `Ctrl+Invio` il focus resta nell'elenco: si continua a digitare nella riga successiva. Finché il focus è in un campo o in un comando dell'area delle etichette, le singole lettere non attivano scorciatoie degli strumenti.

**L'elenco si riempie da solo:** scrivendo con **Solo questa** un testo proprio su un'etichetta, l'elenco ottiene da sé una colonna, chiamata come il campo di testo (ad esempio «Titolo»), e il testo nella riga di questa etichetta. Viceversa una cella dell'elenco cambia l'etichetta di quella riga. Nell'elenco, in **grassetto** c'è un valore proprio dell'etichetta, in **grigio** un testo che eredita dal progetto («come tutte»). Più righe da Excel, da una e-mail o da appunti si incollano nell'elenco con `Ctrl+V`: ogni riga diventa un'etichetta e, come con **Nuova etichetta**, riprende le altre colonne della riga sopra (ad esempio l'anno dei dorsi di raccoglitori). Un file CSV si carica come prima con **Importa …**.

**Valori dei campi sull'etichetta:** l'etichetta mostra i valori invece dei segnaposto. Scrivendo in un valore, si cambia il valore di questa etichetta, ad esempio un errore di battitura in un indirizzo; il segnaposto resta per tutte le altre. Lettere e cifre alla fine di un valore fanno parte del valore. Il testo inserito all'inizio di un valore o chiuso con uno spazio o un segno di punteggiatura diventa testo fisso e non parte del valore. Se si sostituisce una selezione che comprende due campi, entrambi i campi restano e il nuovo testo è testo fisso. Eliminando un valore per intero (o una selezione che lo comprende tutto), si toglie il campo dall'etichetta: con **Tutte** dal progetto, con **Solo questa** dal modello di questa etichetta. I dati nell'elenco restano, in tutte le righe; lo dice la riga di avviso («Campo {Via} rimosso dall'etichetta (per tutte). I dati nell'elenco restano.»). Lo stesso vale per un {segnaposto} eliminato nella vista **Segnaposto**. Svuotare una cella ed eliminare una colonna si può solo nell'elenco (**Colonne › Elimina colonna**, anche con clic destro sull'intestazione della colonna; se la colonna contiene dati, TANGENTA chiede conferma).

**Digitare nuovi segnaposto:** scrivendo nella vista **Dati** o **Segnaposto** semplicemente {Via} in un testo (testo di campo, testo vincolato o testo fisso), ne nasce un segnaposto; maiuscole e minuscole non contano. Se la colonna esiste, **Dati** mostra subito i valori. Se non esiste, TANGENTA crea la colonna vuota nell'elenco quando l'elenco è vuoto o è stato digitato a mano («Nuova colonna «Via» nell'elenco: inserisci lì i valori.», con il link **Annulla**); se ci si è sbagliati e si corregge il segnaposto, TANGENTA rimuove da sé di nuovo la colonna vuota. Colonne con dati o provenienti da un'importazione TANGENTA non le rimuove mai da sé. Con un elenco importato (CSV o Excel) non nasce alcuna nuova colonna: il segnaposto resta nell'etichetta come campo sconosciuto (colore di avviso sullo schermo) e stampa vuoto; la riga di avviso indica le colonne presenti. Nessun segnaposto va perso in silenzio.

**Vale per:** **Tutte** o **Solo questa** dice per che cosa vale una modifica:

| Si modifica | **Tutte** | **Solo questa** |
|---|---|---|
| Scrivere testo | vale per tutte quelle che in questo punto non hanno un testo proprio | vale solo qui |
| Colore, carattere, dimensione, posizione | tutte quelle senza colore o carattere propri ecc. | solo qui; l'etichetta riceve un punto nel foglio |
| Sostituire immagine o simbolo, aggiungere, spostare, eliminare, mostrare e nascondere un oggetto | tutte | solo qui (ad esempio una stella solo su «Importante») |
| Campo dell'elenco ({Nome}) | il segnaposto vale per tutte | correggere il valore di questa riga |

Se con **Tutte** singole etichette hanno un valore proprio, lo mantengono, e sotto la sezione compare ad esempio «Le etichette 4 e 7 mantengono il proprio colore · **Modifica anche lì**». Il link applica la modifica anche lì (un passaggio di annullamento). L'avviso scompare dopo alcuni secondi o al cambio successivo. Con più di tre etichette l'avviso indica solo il numero («12 etichette mantengono il proprio colore»). L'etichetta da cui si modifica segue sempre la modifica e perde per questo il proprio valore di quella proprietà, lo stesso per carattere, dimensione, posizione e testo. **Come le altre** annulla tutto ciò che un'etichetta ha di proprio; un clic destro su un oggetto con valori propri offre **Come tutte** solo per quell'oggetto.

**Predefinito di «Vale per»:** dipende dallo scopo. Con **Scritte**, **Dorsi di raccoglitori**, **Vasetti e regali**, **Rotondo e CD/DVD** e **Personalizzate** c'è **Solo questa**, perché lì ogni etichetta è diversa. Con **Mittente**, **Indirizzi**, **Cartellini con il nome** e **Inventario** c'è **Tutte**, perché lì la differenza viene dall'elenco. La scelta resta salvata nel documento.

**Annulla:** un cambio di etichetta e la modifica successiva sono insieme un passaggio di annullamento; un cambio da solo è il passaggio **Cambia etichetta**.

**Progetti (foglio misto):** tutte le etichette di un foglio hanno la stessa dimensione, ma non sempre lo stesso progetto: ad esempio un mittente e più scatoline sullo stesso foglio. La selezione **Progetto** apre il menu: si sceglie un progetto (il menu salta alla sua prima etichetta), se ne crea uno nuovo con **+ Nuovo progetto (copia di quello attuale)** o **+ Nuovo progetto (vuoto)** (con una prima etichetta dopo), lo si rinomina con **Rinomina progetto …** o lo si elimina con **Elimina progetto**. L'eliminazione è possibile solo se nessuna etichetta usa più il progetto. **Tutte** vale allora per le etichette del progetto dell'etichetta attuale. Stampa, PDF e anteprima del foglio mescolano i progetti nell'ordine dell'elenco. Se si cambia la dimensione dell'etichetta (**Ridimensiona …** o **Cambia foglio …**), vale per tutti i progetti insieme, in un passaggio di annullamento.

### L'elenco e i fogli {#simple-labels-list}

La scheda **Etichette** segue il flusso di lavoro **1 Foglio, 2 Elenco, 3 Progettazione, 4 Stampa**; le sezioni sono una sotto l'altra, e la scheda scorre se lo spazio non basta. Ogni intestazione indica a destra un riepilogo discreto (dimensione e numero per foglio, righe e file, etichette e fogli). I comandi sono icone piatte in una riga di strumenti ciascuna, le scelte righe con etichetta; pulsanti con cornice ci sono solo per **Stampa di prova** e **Stampa …**. Ogni comando compare esattamente una volta. In «Avanzato» la stessa colonna è nella finestra mobile **Etichette** con barra del titolo (chiudibile, spostabile, anche libera), dove le sezioni si possono aprire e chiudere; vedere [Etichette](12-dateien.md#labels-dock).

### Importa elenco {#simple-labels-import}

Dopo la scelta del file, la finestra di dialogo **Importa elenco** mostra le prime righe della tabella prima che venga importato qualcosa:

- **La prima riga contiene le intestazioni delle colonne:** TANGENTA propone la spunta; si può cambiarla. L'anteprima mostra subito se la prima riga è un'intestazione o già un indirizzo. Ciò che si è scelto per una colonna (anche **(non importare)**) resta quando si cambia la spunta; TANGENTA riassegna solo le colonne non toccate.
- **Campo:** sopra ogni colonna c'è il nome del campo. Viene dall'intestazione; senza intestazione TANGENTA lo indovina dal contenuto (quattro o cinque cifre danno **NPA**, il testo dopo **Località**, testo con numero civico **Via**, con @ **E-mail**), altrimenti la colonna si chiama «Colonna A», «Colonna B» e così via. Si sceglie un nome noto (Nome, Cognome, Azienda, Via, NPA, Località, Paese …) o se ne digita uno proprio. **(non importare)** omette la colonna.
- I nomi diventano le colonne dell'elenco e quindi i segnaposto nell'etichetta, ad esempio {NPA}.
- Se il file ha più colonne di quante ne stiano nella finestra, scorrere l'anteprima in orizzontale. La finestra si apre abbastanza larga per circa otto colonne (mai più larga dello schermo) e la larghezza delle colonne segue il contenuto.
- Sotto l'anteprima ci sono il file, per CSV il delimitatore riconosciuto e il set di caratteri, nonché il numero di indirizzi.

**Importa** accetta l'elenco e adatta l'etichetta alle sue colonne: un blocco di indirizzo non modificato viene ricostruito dalle colonne dell'elenco (una riga per colonna; Nome e Cognome ovvero NPA e Località in una riga), con un testo modificato a mano i segnaposto vengono portati sulle colonne e quelli senza colonna tolti dall'etichetta; un avviso sopra l'etichetta dice che cosa è stato rimosso o manca ancora. Il tutto si annulla con un solo passaggio. **Annulla** lascia tutto com'era. Chi alla creazione delle etichette ha fatto clic su **Più tardi** carica l'elenco con **Importa …** nella scheda **Etichette** (in «Avanzato» nella finestra mobile) o sotto **Strumenti > Etichette > Importa elenco …**.

### Il mio indirizzo per le etichette del mittente {#simple-labels-address}

Alla prima etichetta del mittente TANGENTA chiede una volta nome, via, NPA e località. Con **Ricorda** valgono per tutte le etichette successive; si possono cambiare sotto **Opzioni > Globale > Il mio indirizzo**.

### Genera numeri {#simple-labels-numbers}

**Genera numeri …** crea numeri progressivi nell'elenco: prefisso (ad esempio «INV-»), da, a e cifre.

### I tre casi più frequenti {#simple-labels-cases}

**Un foglio di etichette del mittente:** scopo **Mittente**, scegliere il foglio, **Crea**. Il vostro indirizzo è già sull'etichetta: da **Opzioni > Globale > Il mio indirizzo**, altrimenti dal creditore della QR-fattura; se non c'è nulla, TANGENTA lo chiede una volta. La stessa etichetta è su tutte le posizioni del foglio; la **Quantità** determina quante volte viene stampata. **Stampa** emette il foglio.

**Etichette dei destinatari da un elenco di indirizzi:** scopo **Indirizzi**, scegliere il foglio, **Crea**, poi **Importa …** e scegliere il file CSV o Excel. L'etichetta contiene le colonne come segnaposto e mostra i valori dell'etichetta attuale; se sull'etichetta c'è già un indirizzo di esempio dal vostro elenco, TANGENTA ne fa dei segnaposto. Con **‹ ›** sopra l'elenco si scorrono le etichette. Le righe che non servono si eliminano. Se il foglio è già iniziato, con la matita accanto a **Posizioni usate** si attiva la marcatura e si cliccano le posizioni usate nel foglio. **Stampa …** emette tutti i fogli.

**Nomi per scatoline di archivio da un elenco digitato:** scopo **Scritte**, scegliere il foglio, **Crea**. Digitare i nomi nella colonna **Testo** dell'elenco, uno per riga. Il testo sull'etichetta diventa più piccolo con nomi lunghi, con quelli corti resta grande. Per numeri progressivi (ad esempio da INV-001 a INV-120) con lo scopo **Inventario** c'è il pulsante **Genera numeri …**: prefisso, da, a e cifre.

**Dieci dorsi di raccoglitori, ognuno diverso:** scopo **Dorsi di raccoglitori**, scegliere il foglio, **Crea**. **Vale per** è già su **Solo questa**. Digitare sull'etichetta 1 «Fatture» e «2027»; per l'anno scegliere **Tutte**, così vale per tutti i raccoglitori. Con `Ctrl+Invio` si crea l'etichetta successiva e si digita «Ricevute» sopra. Così via fino all'etichetta 10. Su «Imposte» si sceglie il rosso e si digita «2026» (solo questa etichetta). **Stampa …** emette 2 fogli (7 e 3 etichette); il resto resta libero.

**Vasetti di marmellata:** scopo **Vasetti e regali**, scegliere il foglio. Etichetta 1: «Fragola» e l'immagine di una fragola. `Ctrl+Invio`, «Albicocca», sostituire l'immagine, il colore del nastro arancione (solo questa). Con **Tutte** si mette «Luglio 2027» nella data; vale per tutte le varietà. Impostare la **Quantità** per varietà su 6 e stampare.

**Scatoline di archivio:** scopo **Scritte**, scegliere il foglio. Copiare i nomi dai propri appunti e incollarli nell'elenco: ogni riga diventa un'etichetta. Su «Batterie» aggiungere il simbolo del fulmine (solo questa etichetta). Se il foglio è già iniziato, sotto **4 Stampa** fare clic sulla matita accanto a **Posizioni usate**, cliccare le posizioni usate e chiudere con **Fatto**. Poi stampare.

**Scaricare:** con un documento di etichette, **PDF per la tipografia** e **PDF da inviare** danno i fogli di etichette da stampare, con tutte le righe per quantità e senza le posizioni usate. Immagini (PNG, JPG) e SVG restano un file per etichetta.

> **Suggerimento:** Stampare prima con **Stampa di prova** su carta normale e tenerla in controluce contro il foglio di etichette. Altro in «Avanzato»: [Etichette](12-dateien.md#labels).

## Scarica {#simple-download}

**File > Scarica …** non chiede il formato del file, ma lo scopo:

| Scopo | Risultato |
|---|---|
| **PDF per la tipografia** | formato finito con abbondanza (valore dalla barra contestuale, altrimenti 3 mm), abbondanza mancante riflessa, preimpostazione Prestampa (CMYK); ogni pagina un foglio a sé con formato finito (TrimBox) e abbondanza (BleedBox) |
| **PDF da inviare** | PDF leggero, font incorporati, testo ricercabile, [link](04-objekte.md#links) cliccabili |
| **Immagine PNG** | per schermo e web, un'immagine per pagina |
| **Immagine JPG** | per foto ed e-mail, file leggeri, un'immagine per pagina |
| **SVG** | grafica vettoriale per il web, un file per pagina |

1. Scegliere **File > Scarica …** e poi lo scopo.
2. Sotto **Pagine:** scegliere **Tutte** o **Solo** e inserire le pagine, ad esempio `1-3, 5`.
3. Fare clic su **Scarica** e scegliere cartella e nome del file. Per la tipografia TANGENTA propone «Nome – pronto-per-la-stampa.pdf».

Al termine la barra di stato indica dove si trova il file. Le immagini di più pagine ricevono un numero nel nome, ad esempio `Manifesto-1.png`, `Manifesto-2.png`. I formati carta vengono scritti come immagine a 150 dpi, i formati per lo schermo esattamente nei loro pixel.

Prima di un **PDF per la tipografia** TANGENTA controlla le pagine scelte, vedere [Controlla prima della stampa](#simple-print-check); ne fanno parte le regole di un CI collegato. Prima di un **PDF da inviare** verifica solo le regole del CI, come con **Condividi come PDF**. Il CMYK richiede Ghostscript; se manca, il PDF viene creato comunque e la barra di stato indica che cosa manca.

> **Attenzione:** Per la stampa le foto richiedono circa 300 dpi nella dimensione stampata. Come trovare le foto troppo piccole e aumentarne la risoluzione è spiegato in [Aumentare la risoluzione delle immagini per la stampa](18-ablaeufe.md#workflow-upscale).

Per saperne di più: [Preparare per la stampa](12-dateien.md#print-ready), [PDF](12-dateien.md#dlg-pdf), [Esportare](12-dateien.md#dlg-export).

### Controlla prima della stampa {#simple-print-check}

Prima di scrivere un **PDF per la tipografia**, TANGENTA controlla nelle pagine scelte gli errori di stampa più frequenti. Se non trova nulla, scarica subito. Altrimenti mostra l'elenco **Controlla prima della stampa**:

- Ogni punto indica il problema, la pagina e che cosa fare.
- **Vai a** mostra la pagina e seleziona l'oggetto. Lo scaricamento allora non avviene; correggere l'oggetto e poi fare di nuovo clic su **Scarica**.
- **Correggi** risolve il problema con un clic, dove è possibile; poi TANGENTA controlla di nuovo. Ogni **Correggi** è un passaggio di annullamento.
- **Scarica comunque** scrive il PDF così com'è; **Annulla** non scrive nulla.

L'elenco si apre anche senza scaricare: **Controlla prima della stampa …** nel pannello a comparsa di **File > Scarica …** sotto **PDF per la tipografia** oppure **File > Controlla prima della stampa …**. Lì **Scarica PDF per la tipografia …** scarica poi senza ulteriori controlli.

| Che cosa viene controllato | Perché | **Correggi** |
|---|---|---|
| testo, codice QR, codice a barre, tabella o grafico nel [margine di sicurezza](#simple-guides) (4 mm dal taglio) | la tipografia taglia con una precisione di circa 1 mm; ciò che sta così vicino al bordo sembra storto o viene tagliato | lo sposta nell'area sicura, se ci sta |
| testo che sporge oltre il bordo della pagina | una parte va persa con il taglio | lo sposta nell'area sicura |
| piccole forme e immagini vicinissime al bordo | come per il testo | le sposta verso l'interno |
| campiture, foto e cornici che arrivano al bordo ma non del tutto nell'abbondanza, o che finiscono poco prima | dopo il taglio resta una striscia bianca, oppure l'abbondanza a specchio si nota | le estende fino al bordo dell'abbondanza: campiture allungate, foto, cornici e gruppi ingranditi in modo uniforme |
| immagini sotto i 300 dpi alla dimensione stampata | in stampa appaiono poco nitide | apre [Aumenta risoluzione con IA](08-bitmaps.md#dlg-ai-upscale) per questa immagine (a richiesta per tutte le immagini) |
| cornici foto vuote («Trascina qui una foto») e celle immagine vuote delle tabelle | in stampa restano vuote | rimuove la cornice foto vuota |
| testo di esempio dei layout e della scheda **Testo**, ad esempio «Titolo», «Qui va il tuo testo …» o «Lorem ipsum» | finirebbe così in stampa | elimina il testo di esempio |
| caratteri sotto i 6 pt | in stampa appena leggibili | ingrandisce i punti piccoli a 6 pt |
| contrasto debole tra testo e sfondo (sotto 3 : 1) | in stampa il testo appare ancora più pallido | imposta il testo in nero o in bianco, a seconda di ciò che è più leggibile |
| colori e caratteri che non appartengono al CI collegato | l'identità visiva non è rispettata | – (scegliere un colore del marchio o un carattere nella scheda [Marchio](#simple-marke)) |
| altri punti della verifica preliminare del PDF: caratteri mancanti, QR-fattura non valida, linee sottili, colori RGB … | vedere [PDF](12-dateien.md#dlg-pdf) | – |

I punti rossi sono errori, quelli arancioni avvisi. I punti con una **i** blu sono note e non bloccano lo scaricamento. Ad esempio, per una campitura in tinta unita che arriva esattamente al bordo, TANGENTA completa l'abbondanza a specchio durante lo scaricamento; non si nota.

> **Suggerimento:** Spuntare in alto nell'elenco la casella **Mostra il margine di sicurezza sulla pagina**. Così si vede già durante la composizione la linea entro cui dovrebbero stare il testo e gli elementi importanti.

## Margine di sicurezza, linee guida e colonne {#simple-guides}

Nel menu **Visualizza** di «Semplice» ci sono tre aiuti per allineare con precisione. Compaiono solo sullo schermo, mai in stampa, nel PDF o nelle immagini.

| Comando | Effetto |
|---|---|
| **Mostra margine di sicurezza** | una linea tratteggiata arancione 4 mm all'interno del bordo della pagina. Testo, loghi e tutto ciò che è importante vanno entro questa linea; ciò che va oltre può finire tagliato con il rifilo. Un secondo clic la nasconde |
| **Linee guida** | mostra e nasconde le linee guida |
| **Colonne e margini …** | imposta linee guida per un margine tutt'intorno e colonne di uguale larghezza, vedere [Colonne e margini](#simple-columns) |

La linea tratteggiata rossa all'esterno della pagina è l'abbondanza: fin lì devono arrivare, oltre il bordo, le foto e le campiture al vivo. La si imposta nella [barra contestuale](#simple-context) in **Abbondanza:**.

### Colonne e margini {#simple-columns}

1. Scegliere **Visualizza > Colonne e margini …**.
2. Impostare **Margine:**, **Colonne:** e **Spazio tra le colonne:**. L'anteprima a destra mostra la pagina con le colonne.
3. Con **Su tutte le pagine** le linee vanno su ogni pagina, altrimenti solo su quella corrente.
4. Fare clic su **Imposta linee guida**.

Le linee compaiono nel colore delle impostazioni predefinite (verde). Un nuovo **Imposta linee guida** le sostituisce, **Rimuovi colonne e margini** le toglie di nuovo; le linee guida tracciate a mano restano. Entrambi sono un passaggio di annullamento. Più possibilità (griglia, singole linee, colori) offrono le [Linee guida](11-seiten-ebenen.md#guides) in «Avanzato».

## Suggerimenti alla prima volta {#simple-hinweise}

Quando si lavora per la prima volta in «Semplice», TANGENTA mostra tre brevi suggerimenti con una freccia:

1. **Tutto da inserire** indica la barra laterale.
2. **Modifica** indica la barra contestuale.
3. **Finito?** indica la barra dei menu e nomina **File > Scarica …**.

**Avanti** passa al suggerimento successivo, **Fine** chiude l'ultimo, **Salta** li chiude tutti. I suggerimenti compaiono solo quando è aperto un documento, mai sopra la pagina iniziale e mai insieme alla domanda sulla prospettiva. Non bloccano nulla: si può continuare a lavorare accanto.

TANGENTA mostra i suggerimenti una sola volta. **Aiuto > Mostra di nuovo i suggerimenti** (solo in «Semplice») li mostra di nuovo.
