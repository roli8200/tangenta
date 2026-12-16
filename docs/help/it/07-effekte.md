# Effetti

Gli effetti modificano l'aspetto degli oggetti senza distruggere gli oggetti stessi: fusioni, linee di contorno, ombre, estrusioni, inviluppi, trasparenza, lenti e altro ancora. La maggior parte degli effetti resta modificabile finché non li si separa o converte. Questo capitolo descrive tutti gli effetti, SuperClip, simboli e cloni, nonché codici QR, codici a barre e la QR-fattura svizzera.

## Panoramica

Gli effetti si raggiungono dal menu **Effetti** e dal menu a comparsa degli strumenti interattivi nella casella degli strumenti (vedere [Strumenti](03-werkzeuge.md#tool-effects)). La barra delle proprietà mostra le impostazioni di ogni effetto.

| Effetto | Menu / strumento | Scorciatoia |
|---|---|---|
| Fusione | **Effetti > Fusione** | |
| Fusione lungo un tracciato | **Effetti > Fusione lungo il tracciato …** | |
| Contorno | **Effetti > Contorno** | `Ctrl+F9` |
| Inviluppo | **Effetti > Inviluppo** | `Ctrl+F7` |
| Estrusione | **Effetti > Estrusione** | |
| 3D reale | **Effetti > 3D > Converti in 3D** | `Ctrl+Alt+3` |
| Distorsione | **Effetti > Distorsione** | |
| Smussatura | **Effetti > Smussatura …** | |
| Lente | **Effetti > Lente …** | `Alt+F3` |
| Prospettiva | **Effetti > Aggiungi prospettiva** | |
| Trasparenza | **Effetti > Trasparenza …** | |
| Sfocatura | **Effetti > Sfocatura …** | |
| Ombra esterna, ombra interna | Strumento **Ombra esterna** | |
| Ombra a blocchi | Strumento **Ombra a blocchi** | |

Per tutti gli effetti:

- **Effetti > Elimina effetto** rimuove gli effetti degli oggetti selezionati.
- **Effetti > Copia effetto > Effetti da …** e **Effetti > Clona effetto > Effetti da …**: selezionare gli oggetti di destinazione, scegliere il comando e fare clic sull'oggetto di cui si vogliono applicare gli effetti.
- **Effetti > Clona effetto > Collegato a …** applica gli effetti allo stesso modo, ma li mantiene collegati: se in seguito si modificano gli effetti dell'origine, cambiano anche quelli delle destinazioni. **Scollega** termina il collegamento; gli effetti restano come sono.
- **Disponi > Separa** (`Ctrl+K`) scompone fusioni, contorni, estrusioni e ombre a blocchi in singoli oggetti ordinari.

## Fusione

Una fusione crea una serie di passaggi intermedi tra due oggetti, che trasformano gradualmente forma e colore dall'uno all'altro.

1. Disegnare due oggetti, ad es. due stelle di colori diversi.
2. Scegliere **Effetti > Fusione** (oppure lo strumento **Fusione**).
3. Trascinare dal primo oggetto al secondo.

Quando la fusione è selezionata, la barra delle proprietà mostra:

| Campo | Effetto |
|---|---|
| **Passaggi fusione** | numero di passaggi intermedi (da 1 a 999, predefinito 20) |
| **Direzione fusione (rotazione)** | ruota inoltre i passaggi intermedi, in gradi |
| **Nuovo tracciato: collega la fusione a un tracciato** | vedere sotto |
| **Inverti l’ordine (fine sotto)** | sposta l'oggetto finale sul retro |

Se in seguito si modifica uno dei due oggetti finali (forma, colore, posizione), la fusione si adegua.

<!-- Image: blend between two stars -->

### Fusione lungo un tracciato

1. Selezionare la fusione e un tracciato (ad es. una curva o un cerchio) e scegliere **Effetti > Fusione lungo il tracciato …**.
2. Se è selezionata solo la fusione, fare clic sul tracciato dopo aver scelto il comando.

Quando la fusione è collegata a un tracciato, la barra delle proprietà mostra in aggiunta:

- **Stacca dal tracciato**
- **Fusione lungo tutto il tracciato**: distribuisce i passaggi sull'intera lunghezza del tracciato.
- **Ruota tutti gli oggetti (secondo il tracciato)**: orienta ogni passaggio secondo la direzione del tracciato.

[Video: Molla elicoidale da due cerchi: fusione lungo un tracciato](https://www.youtube.com/watch?v=AO6bjf3GnCc)

## Contorno

L'effetto Contorno crea copie del contorno spostate in modo uniforme verso l'interno o verso l'esterno, come le curve di livello su una carta geografica.

1. Scegliere **Effetti > Contorno** (`Ctrl+F9`).
2. Trascinare sull'oggetto: allontanandosi dal centro per l'esterno, verso il centro per l'interno. La lunghezza del trascinamento determina la distanza.

Impostazioni nella barra delle proprietà:

| Campo | Effetto |
|---|---|
| **Verso il centro**, **Contorno interno**, **Contorno esterno** | direzione; **Verso il centro** riempie l'oggetto fino al centro |
| **Passaggi contorno** | numero di linee |
| **Offset contorno** | distanza tra le linee |
| **Colore riempimento**, **Colore contorno** | colore dell'ultimo passaggio; i passaggi intermedi passano dal colore dell'oggetto a questo colore |
| **Elimina contorno** | rimuove l'effetto |

[Video: Creare un volantino scolastico – sfumatura radiale, fusione, unione, SuperClip, contorno](https://www.youtube.com/watch?v=iQoI5JG7NBE)

## Distorsione

Lo strumento **Distorsione** (**Effetti > Distorsione**) deforma il contorno di un oggetto. Trascinare allontanandosi dall'oggetto; la lunghezza del trascinamento determina l'intensità. Nel farlo l'oggetto diventa una curva.

Scegliere il tipo nella barra delle proprietà:

- **Spingi e tira**: tira i bordi verso l'esterno o verso l'interno (forme a fiore o a stella).
- **Zigzag**: aggiunge zigzag al contorno. **Frequenza zigzag** ne imposta il numero. Inoltre: **Casuale** (l'ampiezza varia), **Smussato** (onde invece di zigzag) e **Locale** (l'ampiezza diminuisce dal centro verso l'esterno).
- **Vortice**: avvolge il contorno a spirale attorno al centro.

## Ombra esterna e ombra interna

Lo strumento **Ombra esterna** (nel menu a comparsa degli strumenti interattivi) colloca un'ombra morbida sotto l'oggetto o all'interno dell'oggetto.

1. Scegliere lo strumento e trascinare sull'oggetto.
    - Trascinare dal centro: un'ombra piatta, spostata nella direzione del trascinamento.
    - Trascinare dal bordo inferiore o superiore: un'ombra prospettica che sembra proiettata sul pavimento.
2. Trascinare la maniglia finale per modificare l'ombra. Il piccolo cursore sulla linea imposta l'opacità.

Impostazioni nella barra delle proprietà:

| Campo | Effetto |
|---|---|
| **Predefiniti** | ombre già pronte, ad es. **Piatta in basso a destra**, **Bagliore (centro)**, **Prospettiva in alto**; per le ombre interne **Bordo interno**, **Bagliore interno**, **Interna in alto a sinistra** ecc. |
| **Tipo di ombra** | **Ombra esterna** (sotto l'oggetto) o **Ombra interna** (all'interno dell'oggetto, lungo i bordi interni) |
| **Angolo ombra**, **Allungamento ombra** | inclinazione e lunghezza di un'ombra prospettica |
| **Offset orizzontale ombra** / **Verticale** | spostamento di un'ombra piatta |
| **Opacità ombra** | quanto è coprente l'ombra |
| **Sfumatura bordi ombra** | quanto morbidamente sfuma il bordo |
| **Dissolvenza ombra** | un'ombra prospettica diventa più chiara verso la fine |
| **Colore ombra** | colore dell'ombra |
| **Modalità di fusione dell'ombra** | le nuove ombre si moltiplicano con lo sfondo |
| **Elimina ombra** | rimuove l'ombra |

<!-- Image: lettering with a perspective shadow and a circle with an inner shadow -->

[Video: Scritta con motivo floreale e ombra interna – SuperClip nel testo](https://www.youtube.com/watch?v=WC3aLc3fIvE)

## Ombra a blocchi

Lo strumento **Ombra a blocchi** crea un'ombra vettoriale piena senza bordo morbido, come un blocco spinto in profondità.

1. Scegliere lo strumento e trascinare dall'oggetto nella direzione desiderata. Con `Ctrl` la direzione scatta a passi di 15°.
2. Trascinare la maniglia finale per modificare direzione e profondità.

Nella barra delle proprietà: **Profondità dell'ombra a blocchi**, **Direzione dell'ombra a blocchi**, **Colore dell'ombra a blocchi**, **Espandi ombra a blocchi**, **Semplifica: ometti la parte sotto l'oggetto**, **Rimuovi fori**, **Includi il contorno dell'oggetto**, **Separa ombra a blocchi (Ctrl+K)** e **Elimina ombra a blocchi**.

## Inviluppo {#docker-envelope}

Un inviluppo colloca attorno all'oggetto una cornice deformabile; l'oggetto si adatta alla forma della cornice. Il testo resta modificabile come testo.

1. Selezionare l'oggetto e scegliere **Effetti > Inviluppo** (`Ctrl+F7`). Si apre la finestra mobile **Inviluppo**.
2. Fare clic su **Nuovo inviluppo**: attorno all'oggetto compare un inviluppo rettangolare.
3. Trascinare le maniglie dell'inviluppo per deformarlo.

Nella finestra mobile e nella barra delle proprietà:

- **Scegli un modello:** forme già pronte come **Arco verso l'alto**, **Arco verso il basso**, **Rigonfiamento**, **Vita**, **Bandiera**, **Prospettiva**, **Cerchio**, **Rombo**, **Cuscino**, **Botte**, **Stemma**, **Cuore** oppure **Onda**.
- **Inviluppo da oggetto …**: usa la forma di un altro oggetto come inviluppo; fare poi clic su quell'oggetto.
- Modalità per trascinare le maniglie: **Modalità linea retta**, **Modalità arco singolo**, **Modalità arco doppio**, **Modalità senza vincoli**.
- **Mappatura:** come l'oggetto viene adattato all'inviluppo: **Libera**, **Orizzontale**, **Originale**, **Mastice** oppure **Verticale**.
- **Sovrapponi all'inviluppo esistente**: un nuovo inviluppo agisce in aggiunta a quello esistente.
- **Elimina inviluppo**, **Applica**.

Le stesse impostazioni sono disponibili con lo strumento **Inviluppo** nel menu a comparsa degli strumenti interattivi.

<!-- Image: lettering in the "Arc Up" envelope with handles -->

[Video: Piegare il testo in forma: inviluppo da oggetto, sfumatura oro e doppio contorno](https://www.youtube.com/watch?v=mULVFW4GiXg)

## Estrusione

Un'estrusione prolunga l'oggetto in profondità, in modo che appaia tridimensionale.

1. Scegliere **Effetti > Estrusione** (oppure lo strumento **Estrusione**).
2. Trascinare allontanandosi dall'oggetto. Le facce laterali si estendono fino al puntatore del mouse.
3. Trascinare poi la maniglia del punto di fuga per modificare direzione e profondità.

Impostazioni nella barra delle proprietà:

| Campo | Effetto |
|---|---|
| **Tipo di estrusione** | **Retro piccolo (punto di fuga)**: il retro si rimpicciolisce; **Retro parallelo**: il retro resta della stessa dimensione |
| **Profondità estrusione** | profondità delle facce laterali |
| **Colore estrusione** | colore delle facce laterali |
| **Illuminazione (ombreggiatura dei lati)** | ombreggia le facce laterali più chiare o più scure a seconda del loro orientamento |
| **Elimina estrusione** | rimuove l'effetto |

### Ruotare l'estrusione nello spazio

Sotto **Ruota estrusione** si trova una sfera: trascinarla per ruotare liberamente l'estrusione nello spazio; con `Shift` ruota attorno all'asse di visione. Nei campi si inseriscono valori esatti:

- **X:** rotazione attorno all'asse orizzontale (inclinazione)
- **Y:** rotazione attorno all'asse verticale (panoramica)
- **Z:** rotazione nel piano

**Reimposta rotazione** porta tutti gli angoli a 0.

<!-- Image: extruded letter rotated in space, with the rotation sphere in the property bar -->

## 3D reale {#docker-3d}

Il 3D reale trasforma oggetti vettoriali in corpi nello spazio, calcolati da un raytracer con luce, materiale, ombre e riflessi (sulla scheda grafica, altrimenti sulla CPU).

- **Effetti > 3D > Converti in 3D** (`Ctrl+Alt+3`) trasforma la selezione in un oggetto 3D; ogni oggetto (un gruppo nel suo insieme) diventa un corpo della stessa scena. **Converti in 3D singolarmente** crea un oggetto 3D separato per ogni oggetto, **Annulla 3D** ripristina gli oggetti originali.
- **Inserisci solido di base** (sfera, cubo, cilindro, cono, toro, capsula), **Importa modello 3D (OBJ, STL)**, **Inserisci fiamma** e **Fiamme dal corpo** si trovano nello stesso menu.
- Con lo strumento **Ruota in 3D** si ruotano scena e corpi con il mouse e si trascinano le luci come soli sul cerchio.

Nella finestra mobile **3D** si imposta tutto: **Forma** (profondità, gonfiaggio, solido di rotazione, smussatura, fette, posizione), **Materiale** (libreria, superficie, motivo), **Luce** e **Scena** (fotocamera, ambiente, ombra sulla pagina, qualità, stampa ed esportazione). Ogni modifica è un passaggio di annullamento. Tutti i campi sono descritti nella sezione [Finestra mobile 3D](#docker-3d-settings).

### Finestra mobile 3D {#docker-3d-settings}

La finestra mobile si apre con **Effetti > 3D > Pannello 3D** o **Finestra > Finestre mobili > 3D**; dopo **Effetti > 3D > Converti in 3D** (`Ctrl+Alt+3`), **Inserisci solido di base**, **Inserisci fiamma** e **Importa modello 3D (OBJ, STL) …** compare automaticamente. Mostra le impostazioni dell'oggetto 3D selezionato. Ogni modifica ha effetto immediato ed è un passaggio di annullamento a sé. Nei campi numerici si possono anche inserire calcoli, ad es. `120/4`.

**In alto nella finestra mobile**

- Titolo: il nome dell'oggetto 3D (altrimenti «Oggetto 3D»). Se non è selezionato alcun oggetto 3D, qui compare «Nessun oggetto 3D selezionato» con un'indicazione e le schede sono nascoste.
- **Converti in 3D**: la selezione diventa un oggetto 3D; ogni oggetto (un gruppo nel suo insieme) diventa un corpo della stessa scena. Il pulsante compare solo se la selezione contiene oggetti che non sono ancora 3D.
- **Singolarmente**: ogni oggetto selezionato diventa un oggetto 3D a sé. Compare solo se sono selezionati più oggetti.
- **Annulla 3D**: torna agli oggetti da cui è nato l'oggetto 3D. Se nel frattempo è stato spostato, ruotato o scalato, ciò vale anche per gli oggetti di partenza. Compare solo per gli oggetti 3D convertiti; solidi di base, fiamme e modelli non hanno oggetti di partenza.
- **Corpo:** sceglie a quali corpi si applicano i campi che riguardano un corpo (scheda **Forma** senza il gruppo **Intera scena**, scheda **Materiale**):
    - **Tutti i corpi** (con un solo corpo la voce si chiama **Intero oggetto**)
    - un singolo corpo, ad es. **Corpo 2** o **Corpo 2: Fiamma**; i corpi combinati hanno l'aggiunta «(saldato)», «(sottrae)» o «(intersezione)»

    I campi mostrano i valori del corpo selezionato o del primo; una modifica vale per tutti i corpi selezionati. I campi che non si addicono al tipo di corpo sono nascosti, così come i gruppi senza campi pertinenti.
- Riga di stato in fondo: «Rendering in corso …», poi «Rendering in corso: … di … campioni», alla fine «Renderizzato con …: … campioni, … s» con il metodo di calcolo (ad es. CPU o Vulkan) ed eventualmente un messaggio di errore.

> **Suggerimento:** Una fiamma su un oggetto 3D (**Inserisci fiamma** con un oggetto 3D selezionato, **Fiamme dal corpo**) è un corpo a sé della scena. Selezionarla in **Corpo:** perché compaia il gruppo **Fuoco**.

**Scheda Forma**

| Campo | Effetto | Intervallo (predefinito) |
|---|---|---|
| **Gruppo «Forma»** | Aspetto del corpo | |
| **Tipo:** | Come dal contorno nasce un corpo: **Estrudi** lo estende in linea retta in profondità, **Gonfia** curva la superficie in avanti, **Solido di rotazione** ruota il contorno attorno a un asse verticale. Solo per corpi ricavati da oggetti vettoriali. | Estrudi, Gonfia, Solido di rotazione (Estrudi) |
| **Solido di base:** | Forma del solido di base. Solo per i solidi di base. | Sfera, Cubo, Cilindro, Cono, Toro, Capsula (come inserito) |
| **Profondità:** | Estrudi: profondità del corpo. Gonfia: altezza della curvatura. Fiamme da un corpo: profondità della superficie da cui salgono le fiamme. | da 0,1 a 2000 mm (alla conversione 20 % del lato più corto della selezione, da 1 a 40 mm) |
| **Curvatura verso l'interno:** | Solo con Gonfia: fin dove la curvatura arriva dal bordo verso l'interno, in % della forma. | da 1 a 100 % (100 %) |
| **Curvo davanti e dietro** | Solo con Gonfia: si curva anche il retro. | attivato/disattivato (disattivato) |
| **Asse di rotazione:** | Solo con Solido di rotazione: posizione dell'asse sulla larghezza del contorno, 0 % = bordo sinistro, 100 % = bordo destro. | da 0 a 100 % (0 %) |
| **Larghezza:** | Solo per i solidi di base: larghezza; per sfera, cilindro, cono e capsula il diametro, per il toro il diametro esterno. | da 0,1 a 5000 mm (40 mm) |
| **Altezza:** | Solidi di base tranne sfera e toro: altezza. | da 0,1 a 5000 mm (40 mm) |
| **Profondità:** | Solo per cubo e toro: per il cubo la profondità, per il toro lo spessore del tubo. | da 0,1 a 5000 mm (cubo 40 mm, toro 12 mm) |
| **Arrotonda spigoli:** | Solo per cubo e cilindro: raggio degli spigoli arrotondati; agisce al massimo fino a metà della dimensione più piccola. | da 0 a 1000 mm (0 mm) |
| **Raggio superiore:** | Solo per il cono: raggio superiore in % del raggio di base; 0 % = a punta, 100 % = largo come in basso. | da 0 a 100 % (0 %) |
| **Scala:** | Solo per i modelli 3D (OBJ, STL): dimensione del modello. | da 1 a 10000 % (100 %) |
| **Gruppo «Fuoco»** | Solo per le fiamme. Le particelle salgono dalla sorgente, turbinano, si raffreddano e diventano fumo. | |
| **Altezza delle fiamme:** | Fin dove salgono le fiamme. | da 0,5 a 5000 mm (quattro volte la larghezza della sorgente, inserita da sola 24 mm; fiamme dal corpo: 70 % dell'altezza del contorno) |
| **Larghezza della sorgente:** | Diametro del disco orizzontale da cui salgono le fiamme (come uno stoppino). Solo per le fiamme inserite, non per le fiamme da un corpo. | da 0,1 a 5000 mm (inserita da sola 6 mm; su un oggetto 3D 30 % della dimensione più stretta (larghezza o profondità) del corpo più in alto, da 1 a 60 mm) |
| **Turbolenza:** | Quanto turbinano le fiamme. | da 0 a 100 % (30 %; fiamme dal corpo 45 %) |
| **Temperatura:** | Temperatura nella parte più calda; da essa deriva il colore. Più caldo = più chiaro e più bianco. Valori indicativi: brace 1000 K, fuoco di legna 1400 K, candela 1900 K, fiamma a gas 2200 K. | da 800 a 12000 K (1900 K; fiamme dal corpo 1500 K) |
| **Luminosità:** | Luminosità delle fiamme. | da 0 a 1000 % (100 %) |
| **Fumo:** | Fumo sopra le fiamme. | da 0 a 100 % (0 %) |
| **Valore casuale:** | Un altro valore dà un'altra fiamma. | da 1 a 99999 (1) |
| **Gruppo «Combinazione»** | Solo se in **Corpo:** è selezionato un singolo corpo a partire dal secondo, non per modelli e fiamme. **Disponi > Modellatura** (Saldatura, Ritaglia, Intersezione) crea queste combinazioni quando lo si applica a oggetti 3D. | |
| **Con i corpi precedenti:** | Come il corpo agisce su ciò che risulta dai corpi precedenti a partire dall'ultimo corpo indipendente: **Indipendente** (sta a sé), **Saldato** (si fonde con essi), **Sottrae** (ritaglia la propria forma da essi), **Intersezione** (resta solo la parte comune). Con Sottrae e Intersezione il corpo funge da strumento ed è esso stesso invisibile. | Indipendente, Saldato, Sottrae, Intersezione (Indipendente) |
| **Transizione morbida:** | Transizione morbida tra i corpi combinati su questa larghezza; 0 = spigolo vivo. Non con **Indipendente**. | da 0 a 1000 mm (0 mm) |
| **Gruppo «Taglia a fette»** | Non per modelli e fiamme. | |
| **Fette:** | Taglia il corpo in altrettante fette orizzontali. | da 1 a 64 (1 = **nessuna**) |
| **Fuga:** | Distanza tra le fette. Da 2 fette in su. | da 0 a 1000 mm (2 mm) |
| **Rotazione per fetta:** | Ogni fetta è ruotata di questo valore in più attorno alla verticale. Da 2 fette in su. | da −180 a 180° (0°) |
| **Colori:** | **Tutte uguali**, **Arcobaleno** (a partire dal colore di base) o **Più scure verso il basso**. Da 2 fette in su. | Tutte uguali, Arcobaleno, Più scure verso il basso (Tutte uguali) |
| **Gruppo «Smussatura»** | Solo con il tipo **Estrudi**. | |
| **Smussatura:** | Forma dello spigolo anteriore. | Nessuna, Piatto, Arrotondato, Concavo (Nessuna) |
| **Larghezza:** | Fin dove la smussatura penetra nella superficie. Non con **Nessuna**. | da 0 a 500 mm (1 mm) |
| **Profondità:** | Fin dove la smussatura arriva in profondità. Non con **Nessuna**. | da 0 a 500 mm (1 mm) |
| **Smussa allo stesso modo dietro** | Anche lo spigolo posteriore riceve la stessa smussatura. Non con **Nessuna**. | attivato/disattivato (disattivato) |
| **Gruppo «Posizione del corpo»** | Vale per i corpi selezionati in **Corpo:**. | |
| **Rotazione x:** | Ruota il corpo attorno al proprio centro; i valori positivi inclinano il bordo superiore all'indietro. | da −360 a 360° (0°) |
| **Rotazione y:** | I valori positivi ruotano il lato destro all'indietro. | da −360 a 360° (0°) |
| **Rotazione z:** | Ruota nel piano; i valori positivi in senso orario. | da −360 a 360° (0°) |
| **Spostamento x:** | Sposta il corpo; positivo = verso destra. | da −10000 a 10000 mm (0 mm) |
| **Spostamento y:** | Positivo = verso il basso, come sulla pagina. | da −10000 a 10000 mm (0 mm) |
| **Spostamento z:** | Positivo = verso la fotocamera. | da −10000 a 10000 mm (0 mm) |
| **Proietta ombre** | Il corpo proietta ombre. | attivato/disattivato (attivato) |
| **Riceve ombre** | Sul corpo compaiono ombre. | attivato/disattivato (attivato) |
| **Gruppo «Intera scena»** | Vale sempre per l'intero oggetto 3D. | |
| **Rotazione x:** | Ruota l'intera scena attorno al suo centro, direzioni come sopra. | da −360 a 360° (0°; solidi di base tranne la sfera −20°) |
| **Rotazione y:** | come sopra | da −360 a 360° (0°; solidi di base tranne la sfera 30°) |
| **Rotazione z:** | come sopra | da −360 a 360° (0°) |
| **I corpi proiettano ombre l'uno sull'altro** | I corpi si fanno ombra a vicenda. Solo con più corpi. | attivato/disattivato (attivato) |

Sotto la scheda compare l'indicazione: con lo strumento **Ruota in 3D** (**Effetti > 3D > Ruota in 3D**) si ruotano scena e corpi direttamente con il mouse.

**Scheda Materiale**

I campi valgono per le parti dei corpi selezionati in **Corpo:** e **Parte:**. Una parte ha una forma propria e un materiale proprio: in un gruppo ogni oggetto diventa una parte, nel testo ogni colore, nei modelli 3D ogni gruppo di materiali.

| Campo | Effetto | Intervallo (predefinito) |
|---|---|---|
| **Parte:** | **Tutte le parti** o una singola parte (**Parte 1**, **Parte 2** … o il suo nome). Selezionabile solo se in **Corpo:** è selezionato un singolo corpo con più parti. | (Tutte le parti) |
| **Gruppo «Libreria»** | Materiali pronti: calcolati (nitidi a qualsiasi dimensione, anteprima come sfera calcolata) e materiali fotografici. | |
| Categoria (elenco a discesa) | Mostra una sola categoria, ad es. Legno, Pietra, Parete, Pavimento, Metallo, Tessuto e pelle, Plastica e vernice, Natura, Altro. | **Tutti** e le categorie presenti (Tutti) |
| Campo di ricerca **Cerca** | Filtra per nome, identificativo e fonte; più parole devono comparire tutte. | (vuoto) |
| Elenco | Un clic applica il materiale alle parti selezionate e ne sostituisce l'intero materiale. La dimensione del motivo si basa sul corpo: per i materiali fotografici il 60 % della sua dimensione maggiore (da 5 a 2000 mm), per i motivi calcolati in proporzione. Menu contestuale: **Applica**, **Rimuovi dalla libreria** (solo quelli scaricati), fonte. Il tooltip indica fonte e licenza. | |
| **Altri materiali …** | Apre la finestra di dialogo **Scarica materiali** (ambientCG, Poly Haven). | |
| Indicazione della fonte | Materiali fotografici e HDRI di ambientCG e Poly Haven, liberamente utilizzabili (CC0); i link aprono i siti web. | |
| **Gruppo «Superficie»** | | |
| **Colore:** | Colore di base; un clic apre la scelta del colore. Se si assegna all'oggetto 3D un nuovo colore di riempimento, tutte le parti ricevono questo colore. | campione di colore (alla conversione il colore di riempimento, senza riempimento il colore del contorno; immagini bianco; solidi di base #c83c28, un rosso) |
| **Colore proprio per lati e smussatura** | Lati e smussatura ricevono un colore proprio; all'attivazione una variante un po' più scura del colore. | attivato/disattivato (disattivato; immagini convertite attivato) |
| **Colore lati:** | Colore dei lati e della smussatura. Solo se il campo sopra è attivato. | campione di colore (immagini convertite #ebebeb, grigio chiaro) |
| **Riflessi:** | Intensità dei punti di luce. | da 0 a 100 % (60 % alla conversione e per i solidi di base; immagini 30 %) |
| **Rugosità:** | 0 % = liscio, più alto = più opaco. Nella libreria ad es. Cromo 2 %, Marmo bianco 6 %, Cemento 85 %. | da 0 a 100 % (20 %) |
| **Metallo:** | 100 % = metallo; il colore è allora il colore del riflesso (cromo, oro, rame). | da 0 a 100 % (0 %) |
| **Riflessione:** | Riflessione nitida sulla superficie; nella libreria ad es. Giada 5 %, Marmo bianco 8 %. | da 0 a 100 % (0 %) |
| **Trasparenza (vetro):** | Rende la parte trasparente come il vetro; Vetro trasparente 95 %, Diamante 100 %. | da 0 a 100 % (0 %) |
| **Indice di rifrazione:** | Quanto il materiale trasparente rifrange la luce: acqua 1,33, vetro 1,5, cristallo 1,6, diamante 2,42. Solo con **Trasparenza** superiore a 0. | da 1,00 a 3,00 (1,50) |
| **Traslucenza:** | La luce penetra e si diffonde all'interno, come nel marmo, nella cera, nella giada o nella pelle; Cera di candela 85 %, Giada 80 %. | da 0 a 100 % (0 %) |
| **Penetrazione della luce:** | Fin dove arriva in media la luce all'interno. Solo con **Traslucenza** superiore a 0. | da 0,05 a 500 mm (3 mm) |
| **Emissione:** | La parte emette luce propria. | da 0 a 100 % (0 %) |
| **Spazzolato (lucentezza direzionale):** | Lucentezza a solchi come nel metallo spazzolato; i solchi corrono lungo la direzione x del corpo. | da 0 a 100 % (0 %) |
| **Dispersione cromatica (fuoco):** | Scompone in colori la luce nel materiale trasparente, il «fuoco» di un diamante; 100 % corrisponde a una differenza dell'indice di rifrazione tra blu e rosso di 0,1. Diamante 44 %, Cristallo 15 %. Solo con **Trasparenza** superiore a 0. | da 0 a 100 % (0 %) |
| **Gruppo «Motivo»** | | |
| **Motivo:** | Immagine o motivo calcolato sulla superficie: Nessuno, Immagine, Quadretti, Strisce, Legno, Marmo, Disturbo, Spazzolato, Granito, Cemento, Mattoni, Piastrelle, Esagoni, Graniglia, Sughero, Pelle, Tessuto, Carbonio, Martellato, Ruggine, Glitter metallizzato, Tavole, Lamiera mandorlata, Intonaco, Mimetico, Punti, Onde, Nuvole, Lava, Squame, Spina di pesce, Intreccio di vimini, Lamiera forata, Malachite. | 34 voci (Nessuno; immagini convertite: Immagine) |
| **Proiezione:** | Come il motivo arriva sul corpo: **Piana** (nel piano della pagina, un'immagine convertita resta com'era), **Cubo**, **Cilindro**, **Sfera**, **UV (modello)** (coordinate immagine di un modello 3D). Se si sceglie un motivo calcolato, **UV (modello)** passa a **Cubo**. Non con **Nessuno**. | Piana, Cubo, Cilindro, Sfera, UV (modello) (Piana; dalla libreria Cubo) |
| **Dimensione:** | Dimensione di una ripetizione del motivo. Non con **Nessuno**. | da 0,1 a 10000 mm (10 mm; dalla libreria in base alla dimensione del corpo) |
| **Colore 2:** | Secondo colore del motivo calcolato. Solo per i motivi calcolati (non **Nessuno** e **Immagine**). | campione di colore (#3c3c3c) |
| **Colore 3:** | Terzo colore del motivo calcolato; non tutti i motivi lo usano. Solo per i motivi calcolati. | campione di colore (#141414) |
| **Rilievo:** | Il motivo appare in rilievo. Solo per i motivi calcolati. | da 0 a 100 % (0 %; Rovere dalla libreria 15 %) |
| **Profondità della struttura:** | Intensità della struttura superficiale. Solo per i materiali fotografici con mappa normale. | da 0 a 400 % (100 %) |

**Scheda Luce**

In cima c'è l'elenco delle luci, ogni riga con un campione di colore e ad es. «Luce 1: Sole, 135°, altezza 50°, 90 %» (tipo, direzione, altezza, intensità). Il tipo è **Sole**, **Luce puntiforme**, **Faretto**, **Tubo** o **Superficie**. Un clic seleziona la luce per i campi sottostanti. Una nuova scena ha due luci: una luce principale (sole, direzione 135°, altezza 50°, intensità 90 %, proietta ombre) e una luce di schiarita (direzione −40°, altezza 25°, intensità 35 %, senza ombre).

| Campo | Effetto | Intervallo (predefinito) |
|---|---|---|
| **Aggiungi luce** | Aggiunge una luce e la seleziona: sole, direzione 45°, altezza 35°, intensità 50 %. | |
| **Rimuovi** | Rimuove la luce selezionata. | |
| **Gruppo «Luce selezionata»** | Solo se è selezionata una luce. | |
| **Tipo di luce:** | Modello per la luce selezionata (vedere sotto); imposta tipo, dimensione, distanza, temperatura colore e intensità, i modelli di sole inoltre il cielo. La scelta torna poi su **Scegli un modello …**. | Scegli un modello …, Faro da studio, Softbox, Tubo al neon, Luce LED indiretta, Lampadina, Luce solare diretta, Luce solare nuvolosa, Sole dietro la nebbia, Luce del mattino, Luce della sera |
| **Direzione:** | Da dove proviene la luce: 0° = da destra, poi in senso antiorario. | da −360 a 360° (135°) |
| **Altezza:** | 0° = radente, 90° = frontale. | da 0 a 90° (50°) |
| **Tipo:** | **Sole o luce puntiforme**, **Tubo** (tubo al neon) o **Superficie** (softbox, luce LED indiretta). Tubo e superficie si trovano alla distanza indicata dal centro della scena e sono rivolti verso di esso. Passando a tubo o superficie, una distanza 0 diventa una distanza di 500 mm; un tubo il cui diametro supererebbe metà della lunghezza riceve 600 × 26 mm. | Sole o luce puntiforme, Tubo, Superficie (Sole o luce puntiforme) |
| **Distanza:** | Distanza dal centro della scena. 0 = **infinito (sole)**. Una luce puntiforme con distanza è una sfera luminosa (lampadina). L'intensità vale al centro della scena: più lontano = lì ugualmente chiaro, ma luce più parallela e ombre più dure. Tubo e superficie almeno 10 mm. | da 0 a 1000000 mm (0 = infinito) |
| **Diametro:** | Luce puntiforme con distanza: diametro della sfera luminosa. | da 1 a 100000 mm (60 mm) |
| **Lunghezza:** | Solo per il tubo: lunghezza. | da 1 a 100000 mm (vedere **Tipo:**, tipicamente 600 mm) |
| **Diametro:** | Solo per il tubo: diametro. | da 1 a 10000 mm (vedere **Tipo:**, tipicamente 26 mm) |
| **Larghezza:** | Solo per la superficie: larghezza. | da 1 a 100000 mm (60 mm) |
| **Altezza della superficie:** | Solo per la superficie: altezza. | da 1 a 100000 mm (60 mm) |
| **Cono di luce:** | Luce puntiforme con distanza: angolo di apertura; sopra 0 diventa un faretto. | da 0 a 179° (0 = **omnidirezionale**) |
| **Bordo del cono morbido:** | Su quale % del cono la luce sfuma. Solo con **Cono di luce** superiore a 0. | da 1 a 100 % (30 %) |
| **Colore:** | Colore della luce. | campione di colore (#ffffff, bianco) |
| **Temperatura colore:** | Colore della luce in kelvin, in aggiunta al colore; 0 = **spenta (solo colore)**, i valori sotto 1000 K diventano 1000 K. Valori indicativi: luce di candela 1900 K, lampadina 2700 K, alogena 3200 K, neon 4000 K, sole di mezzogiorno 5500 K, cielo coperto 6500 K. | da 0 a 20000 K, passo 100 K (spenta) |
| **Intensità:** | Luminosità della luce al centro della scena. | da 0 a 400 % (90 %) |
| **Proietta ombre** | La luce proietta ombre. | attivato/disattivato (attivato) |
| **Dimensione del sole:** | Solo per il sole (luce puntiforme senza distanza): dimensione del disco solare; più grande = ombre più morbide. | da 0 a 100 % (25 %) |
| **Gruppo «Luce ambiente»** | | |
| **Schiarimento:** | Quanto la luce dell'ambiente (studio fotografico o cielo) schiarisce la scena. | da 0 a 100 % (18 %) |

I modelli in **Tipo di luce:** impostano il colore su bianco e attivano **Proietta ombre**, inoltre:

- Lampade:
    - **Faro da studio**: luce puntiforme, distanza 700 mm, diametro 80 mm, cono di luce 35°, bordo 35 %, 5600 K, intensità 110 %
    - **Softbox**: superficie 500 × 500 mm, distanza 600 mm, 5600 K, intensità 95 %
    - **Tubo al neon**: tubo lungo 600 mm, diametro 26 mm, distanza 350 mm, 4300 K, intensità 80 %
    - **Luce LED indiretta**: superficie 1000 × 160 mm, distanza 450 mm, 3200 K, intensità 70 %
    - **Lampadina**: luce puntiforme, distanza 400 mm, diametro 60 mm, 2700 K, intensità 85 %
- Soli (impostano inoltre l'ambiente su **Cielo (posizione del sole)** e rimuovono un eventuale HDRI):
    - **Luce solare diretta**: dimensione del sole 2 %, 5500 K, intensità 120 %; foschia 2,5, nuvolosità 0 %
    - **Luce solare nuvolosa**: dimensione 100 %, 6500 K, intensità 35 %; foschia 6, nuvolosità 85 %
    - **Sole dietro la nebbia**: dimensione 40 %, 5000 K, intensità 60 %; foschia 9, nuvolosità 45 %
    - **Luce del mattino**: bassa da sinistra (direzione 165°, altezza 30°), dimensione 4 %, 3600 K, intensità 100 %; foschia 3, nuvolosità 0 %
    - **Luce della sera**: bassa da destra (direzione 15°, altezza 25°), dimensione 5 %, 2600 K, intensità 90 %; foschia 4,5, nuvolosità 5 %

Sotto la scheda compare l'indicazione: con lo strumento **Ruota in 3D** si trascinano le luci come soli sul cerchio; tenendo premuto il tasto `Shift` se ne cambia la distanza (tutto all'esterno = infinitamente lontano, come il sole).

**Scheda Scena**

| Campo | Effetto | Intervallo (predefinito) |
|---|---|---|
| **Gruppo «Fotocamera»** | | |
| **Distanza:** | Distanza della fotocamera dal punto di mira; più vicino = più prospettico. Non con la proiezione parallela. | da 10 a 100000 mm (800 mm) |
| **Panoramica:** | Fotocamera lateralmente attorno al punto di mira; positivo = fotocamera verso destra. | da −180 a 180° (0°) |
| **Inclinazione:** | Fotocamera verso l'alto e verso il basso; positivo = fotocamera verso l'alto. | da −89 a 89° (0°) |
| **Proiezione parallela (senza punto di fuga)** | Immagine senza punto di fuga: gli spigoli paralleli restano paralleli. | attivato/disattivato (disattivato) |
| **Diaframma (profondità di campo):** | Diametro del diaframma; sopra 0 è nitido solo il piano di messa a fuoco, davanti e dietro l'immagine diventa sfocata. Non con la proiezione parallela. | da 0 a 200 mm (0 = nessuna profondità di campo) |
| **Piano di messa a fuoco:** | Posizione del piano nitido davanti (−) o dietro (+) il punto di mira. Solo con **Diaframma** superiore a 0. | da −5000 a 5000 mm (0 mm) |
| **Alone luminoso:** | I punti chiari irradiano luce nei dintorni. | da 0 a 200 % (20 %) |
| **Filtro stella:** | Raggi a stella sui punti di luce. | da 0 a 200 % (0 %) |
| **Gruppo «Ambiente»** | Ciò che si riflette nella scena e la illumina da tutti i lati. | |
| **Senza HDRI (studio fotografico o cielo)** | Pulsante: rimuove l'HDRI; al posto di una foto dell'ambiente uno studio fotografico calcolato con softbox o un cielo secondo la posizione del sole. | |
| Categoria, campo di ricerca **Cerca**, elenco | Ambienti HDRI (foto panoramiche a 360°); scelta e ricerca come nella scheda **Materiale**, categorie ad es. Studio, Esterno, Interno. Un clic imposta l'HDRI, che si riflette e illumina la scena. | (nessun HDRI) |
| **Altri HDRI …** | Apre la finestra di dialogo **Scarica ambienti HDRI** (Poly Haven). | |
| **Rotazione:** | Ruota l'HDRI attorno all'asse perpendicolare alla pagina. Solo con HDRI. | da −360 a 360° (0°) |
| **Intensità:** | Luminosità dell'HDRI. Solo con HDRI. | da 0 a 1000 % (100 %) |
| **Senza HDRI:** | **Studio fotografico** o **Cielo (posizione del sole)**; la posizione del sole è data dal primo sole tra le luci. Solo senza HDRI. | Studio fotografico, Cielo (posizione del sole) (Studio fotografico) |
| **Foschia:** | Solo per il cielo: 2 = limpido, 10 = velato. | da 2,0 a 10,0 (3,0) |
| **Nuvolosità:** | Solo per il cielo. | da 0 a 100 % (0 %) |
| **Pareti:** | Solo per lo studio fotografico: colore delle pareti. | campione di colore (#70747e, grigio) |
| **Pavimento:** | Solo per lo studio fotografico: colore del pavimento. | campione di colore (#e2e5ec, grigio chiaro) |
| **Gruppo «Pagina»** | La pagina giace come un pavimento sotto il punto più basso dei corpi. | |
| **Proietta l'ombra sulla pagina** | I corpi proiettano un'ombra sulla pagina. | attivato/disattivato (attivato) |
| **Opacità:** | Opacità di questa ombra. Solo se il campo sopra è attivato. | da 0 a 100 % (55 %) |
| **Distanza dalla pagina:** | La pagina si trova tanti mm sotto il punto più basso. Solo se **Proietta l'ombra sulla pagina** è attivato. | da 0 a 1000 mm (0 mm) |
| **Gruppo «Rendering»** | | |
| **Qualità:** | **Bozza**: 1 campione per pixel, 3 rimbalzi della luce, senza occlusione ambientale. **Normale**: 16 campioni, 6 rimbalzi della luce. **Alta**: 64 campioni, 10 rimbalzi della luce. Nella vista TANGENTA calcola il quadruplo dei campioni e rende l'immagine progressivamente più fine. | Bozza, Normale, Alta (Normale) |
| **Gruppo «Stampa ed esportazione»** | Vedere anche [3D in stampa ed esportazione](#print-3d). | |
| **Output:** | **Raster ad alta risoluzione**: l'immagine calcolata nella risoluzione di output. **Vettoriale semplificato**: superfici piatte ombreggiate secondo la luce al posto di un'immagine, l'ombra a gradini; solo per scene opache, non riflettenti, senza vetro, fuoco e profondità di campo, altrimenti viene emessa l'immagine. | Raster ad alta risoluzione, Vettoriale semplificato (Raster ad alta risoluzione) |
| **Risoluzione massima:** | PDF, SVG ed EPS calcolano l'immagine 3D a questa risoluzione, stampanti e immagini con meno dpi alla propria. A 600 dpi in stampa non si vedono più i pixel. Solo con **Raster ad alta risoluzione**. | da 72 a 2400 dpi, passo 100 (600 dpi) |
| **Campioni:** | Campioni per pixel per stampa ed esportazione; più = ombre morbide e vetro più uniformi, ma più lento. 0 = **come qualità**. Solo con **Raster ad alta risoluzione**. | da 0 a 4096, passo 16 (come qualità) |
| **Bordi come tracciato vettoriale (nitidi a qualsiasi ingrandimento)** | In PDF, SVG e in stampa i corpi vengono ritagliati con il loro contorno come tracciato vettoriale; ombre sulla pagina e bagliore restano morbidi. Solo con **Raster ad alta risoluzione**. | attivato/disattivato (attivato) |

Sotto la scheda compare l'indicazione: il metodo di calcolo (scheda grafica o CPU) si sceglie in **Strumenti > Opzioni > Globale > 3D**.

Per saperne di più: [3D in stampa ed esportazione](#print-3d), [Scaricare materiali e ambienti](#dlg-material-download), [3D reale](#docker-3d).

### Scaricare materiali e ambienti {#dlg-material-download}

Nella libreria dei materiali della finestra mobile **3D**, **Altri materiali …** o **Altri HDRI …** (per gli ambienti) scaricano altre superfici da Internet. La finestra di dialogo si chiama **Scarica materiali** o **Scarica ambienti HDRI**.

| Campo | Effetto |
|---|---|
| **Fonte:** | **ambientCG** (solo materiali) o **Poly Haven**; tutti i contenuti sono liberamente utilizzabili (CC0) |
| Campo di ricerca e **Cerca** | parola chiave in inglese, ad es. wood, marble, metal o studio, sunset, forest |
| Elenco | i risultati con miniatura; selezionarne uno o più |
| **Carica altro** | carica altri risultati |
| **Risoluzione:** | **1K**, **2K** o **4K**: 1K basta per la maggior parte degli oggetti sulla pagina, 4K per grandi superfici in stampa |
| **Scarica** | scarica le voci selezionate e le salva nella libreria |

Una barra mostra l'avanzamento, sotto compare il risultato. Nel menu contestuale della libreria, **Rimuovi dalla libreria** elimina di nuovo una voce scaricata; la fonte è indicata nel tooltip.

### 3D in stampa ed esportazione {#print-3d}

Sullo schermo l'oggetto 3D appare nella risoluzione dello schermo. Durante la stampa e l'esportazione in PDF, SVG, EPS o come immagine, TANGENTA lo ricalcola con la finezza richiesta dall'output: in stampa non si vedono pixel.

- **PDF, SVG ed EPS** ricevono l'immagine nella **risoluzione massima** della scena (predefinita 600 dpi). **Stampanti** e **immagini** (PNG, JPEG, TIFF …) ricevono la propria risoluzione, al massimo quella della scena.
- **Bordi come tracciato vettoriale**: in PDF, SVG, EPS e in stampa i corpi vengono ritagliati con il loro contorno come tracciato vettoriale. Il bordo verso la pagina resta quindi nitido a qualsiasi ingrandimento. Ombra sulla pagina, bagliore e fiamme non fanno parte del contorno: restano morbidi e non vengono tagliati. Con la profondità di campo (diaframma) i bordi sono volutamente sfocati; in quel caso non c'è ritaglio.
- Le immagini grandi vengono calcolate a riquadri e scritte nel PDF come più immagini; così la memoria di lavoro resta ridotta, anche a 1200 dpi e oltre. Gli oggetti molto grandi vengono limitati a 400 megapixel.
- Durante il calcolo una finestra mostra l'avanzamento; **Annulla** interrompe la stampa o l'esportazione senza scrivere un file a metà.
- Il risultato viene memorizzato: una seconda esportazione della stessa scena con la stessa risoluzione non ricalcola nulla.

Le impostazioni si trovano nella finestra mobile **3D**, scheda **Scena**, gruppo **Stampa ed esportazione**:

| Campo | Effetto |
|---|---|
| **Output** | **Raster ad alta risoluzione**: l'immagine calcolata come sopra. **Vettoriale semplificato**: solo superfici vettoriali, vedere sotto |
| **Risoluzione massima** | risoluzione dell'immagine 3D in PDF, SVG ed EPS, limite superiore per stampanti e immagini (da 72 a 2400 dpi) |
| **Campioni** | campioni per pixel per stampa ed esportazione; **come qualità** usa il livello di qualità della scena. Più campioni rendono più uniformi ombre morbide e vetro, ma richiedono più tempo. |
| **Bordi come tracciato vettoriale** | ritaglia i corpi con il loro contorno (disattivato: l'immagine 3D viene emessa invariata) |

Suggerimento: per manifesti e stampe di grande formato bastano di solito 600 dpi; il bordo nitido deriva dal tracciato vettoriale, non dalla risoluzione.

**Vettoriale semplificato** emette l'oggetto 3D del tutto senza immagine: i corpi si scompongono in superfici con lo stesso orientamento, ogni superficie viene ombreggiata in un unico colore secondo le luci della scena e le superfici adiacenti dello stesso colore vengono unite. I lati piani diventano così una superficie ciascuno, le curvature diventano fasce. L'ombra sulla pagina diventa tre livelli semitrasparenti. È adatto a plotter da taglio, serigrafia, loghi e file che devono restare piccoli. Mancano riflessi, luci speculari, i dettagli dei motivi e le ombre portate dei corpi l'uno sull'altro. Le scene con vetro, riflessi, fuoco o profondità di campo non si possono emettere come vettori; continuano a essere emesse come immagine. Sullo schermo resta la vista calcolata.

## Prospettiva

**Effetti > Aggiungi prospettiva** colloca sopra l'oggetto selezionato un quadrilatero con quattro maniglie d'angolo. Trascinare gli angoli per distorcere l'oggetto in prospettiva, ad es. in modo che sembri appoggiato su una superficie inclinata. Nel farlo l'oggetto viene convertito in curve. `Esc` termina lo strumento.

[Video: Scritta 3D scanalata fatta di linee – prospettiva, distorsione, fusione](https://www.youtube.com/watch?v=pBJzuD48PWU)

## Trasparenza

**Effetti > Trasparenza …** seleziona lo strumento **Trasparenza**. Trascinare sopra l'oggetto per creare una sfumatura di trasparenza. Scegliere il tipo nella barra delle proprietà:

- **Nessuno**, **Uniforme**, **Lineare**, **Radiale**, **Conico** oppure **Motivo**
- **Inizio:** e **Fine:** trasparenza all'inizio e alla fine della sfumatura (con **Uniforme** solo **Inizio:**)
- **Modalità di fusione**: vedere sotto
- con **Motivo**: **Scegli motivo di trasparenza …**

Facendo clic su un nodo della sfumatura, una piccola finestra accanto mostra la trasparenza di quel nodo.

Una trasparenza semplice e uniforme si può impostare anche nella finestra mobile [Proprietà oggetto](05-fuellung-kontur.md#docker-properties).

## Sfocatura

**Effetti > Sfocatura …** seleziona lo strumento **Sfocatura**. Funziona come lo strumento Trasparenza: in modo uniforme oppure come sfumatura trascinata sopra l'oggetto. La sfocatura agisce su qualsiasi oggetto, compresi gruppi, testo e immagini; i tracciati restano nitidi e modificabili.

## Modalità di fusione

La modalità di fusione determina come un oggetto si combina con tutto ciò che si trova sotto di esso. La si imposta nella barra delle proprietà dello strumento Trasparenza oppure nella finestra mobile **Proprietà oggetto** sotto **Modalità di fusione:**.

Le scelte comprendono **Normale**, **Moltiplica**, **Scolora**, **Sovrapponi**, **Luce soffusa**, **Luce intensa**, **Colore scherma**, **Colore brucia**, **Aggiungi**, **Sottrai**, **Differenza**, **Esclusione**, **Se più chiaro**, **Se più scuro**, **Tonalità**, **Saturazione**, **Colore**, **Luminosità** e **Inverti**.

> **Suggerimento:** **Moltiplica** colora una foto senza schiarire le zone scure, ad esempio con un rettangolo rosso sopra un'immagine in bianco e nero.

[Video: Foto con cornice sfrangiata e tinta rossa – effetto cornice e moltiplica](https://www.youtube.com/watch?v=ErBpKuSLqDo)

## Lente {#docker-lens}

Una lente modifica l'aspetto di tutto ciò che si trova sotto di essa: l'oggetto lente agisce come un filtro o una lente d'ingrandimento.

1. Disegnare una forma sopra gli oggetti, ad es. un cerchio, e selezionarla.
2. Scegliere **Effetti > Lente …** (`Alt+F3`). Si apre la finestra mobile **Lente**.
3. Sotto **Tipo:** scegliere la lente, impostare i valori e fare clic su **Applica**.

| Tipo | Effetto |
|---|---|
| **Schiarisci** | schiarisce (o scurisce) |
| **Aggiunta colore** | aggiunge un colore |
| **Limite colore** | lascia passare un solo colore |
| **Mappa colori personalizzata** | mappa la luminosità su un intervallo tra due colori (**Da:** / **A:**) |
| **Fish-eye** | rigonfia l'immagine sotto la lente (**Tasso:**) |
| **Mappa termica** | falsi colori come una termocamera (**Rotazione tavolozza:**) |
| **Inverti** | inverte i colori |
| **Ingrandisci** | lente d'ingrandimento (**Fattore:**) |
| **Scala di grigi colorata** | scala di grigi in un solo colore |
| **Trasparenza** | rende la lente traslucida |
| **Wireframe** | mostra gli oggetti sottostanti solo come contorni, nel proprio colore di contorno e di riempimento |
| **Effetto bitmap** | applica un effetto bitmap (**Effetto:**) all'area sotto la lente |

Altre impostazioni:

- **Congelato**: ciò che la lente mostra in quel momento diventa un insieme di oggetti separati che si possono spostare.
- **Punto di vista**: la lente mostra ciò che si trova attorno a questo punto (**x:**, **y:**) invece di ciò che si trova direttamente sotto di essa.

<!-- Image: circle as a magnifying glass over a map, Lens docker -->

## Smussatura {#dlg-bevel}

**Effetti > Smussatura …** conferisce all'area selezionata un bordo illuminato in modo tridimensionale.

| Campo | Effetto |
|---|---|
| **Stile:** | **Nessuno**, **Bordo morbido** oppure **Rilievo** |
| **Offset:** | **Fino al centro** oppure una **Distanza:** fissa in mm dal bordo |
| **Intensità:** | intensità di luce e ombra |
| **Direzione luce:** | la direzione da cui proviene la luce (da 0 a 360°) |
| **Altezza luce:** | quanto è alta la luce (da 1 a 89°) |

## SuperClip {#superclip}

Con SuperClip si collocano foto, motivi o grafiche all'interno di una cornice: in una forma, in un cerchio o perfino in un testo. È visibile solo ciò che si trova all'interno della cornice; il contenuto resta spostabile e sostituibile.

**Inserire il contenuto in una cornice:**

1. Selezionare il contenuto, ad es. una foto.
2. Scegliere **Effetti > SuperClip > Inserisci nella cornice …**.
3. Fare clic sulla cornice.

Più rapido trascinando: trascinare il contenuto sulla cornice con lo strumento Puntatore e premere `W` prima di rilasciare: il contenuto entra nella cornice (aggiunto al contenuto esistente). Con `R` invece di `W` sostituisce il contenuto esistente.

**Altri comandi nel menu Effetti > SuperClip:**

| Comando | Effetto |
|---|---|
| **Estrai contenuto** | estrae di nuovo il contenuto dalla cornice |
| **Modifica SuperClip** | seleziona il contenuto, in modo da poterlo spostare, ridimensionare o modificare |
| **Termina modifica** | torna alla cornice |
| **Crea cornice SuperClip vuota** | trasforma l'oggetto selezionato in una cornice vuota per un contenuto da aggiungere in seguito |
| **Blocca contenuto nel SuperClip** | il contenuto si sposta insieme alla cornice |
| **Mostra l’esterno (ritaglia la forma)** | mostra il contenuto solo all'esterno della cornice: la forma della cornice diventa un foro |
| **Nascondi cornice (solo maschera)** | la cornice stessa non viene mostrata e agisce solo come maschera |
| **Centra contenuto**, **Adatta contenuto proporzionalmente**, **Riempi cornice proporzionalmente**, **Allunga contenuto alle dimensioni della cornice** | adatta il contenuto alla cornice |

Quando è selezionato un SuperClip, sopra il disegno compare una piccola barra con **Modifica SuperClip**, **Seleziona contenuto SuperClip**, **Estrai contenuto**, **Blocca contenuto (si sposta con la cornice)** e **Adatta contenuto**. Durante la modifica, terminare con **Fine** oppure `Esc`.

### Immagini come maschere

Anche un'immagine può fungere da cornice. Se è scontornata (vedere [Assistente di scontorno](08-bitmaps.md)), a ritagliare non è il
rettangolo dell'immagine ma il soggetto: dove l'immagine è opaca il contenuto è visibile, dove è trasparente non lo
è. In questo modo si può riempire, ad esempio, la sagoma di una persona con un motivo o con una seconda foto.

**Mostra l’esterno (ritaglia la forma)** inverte questo comportamento: il contenuto riceve un foro con la forma del soggetto, come una scritta
da cui è ritagliata la sagoma. **Nascondi cornice** non mostra più l'immagine stessa, che agisce allora solo come maschera. Entrambe le opzioni
si possono attivare anche nella barra del SuperClip. Tutto resta non distruttivo: **Estrai contenuto** riporta indietro gli
originali.

La via più rapida sono i comandi di modellazione (capitolo [Oggetti](04-objekte.md)): **Ritaglio** con un'immagine scontornata come strumento
ritaglia il suo soggetto dalla destinazione, **Intersezione** mantiene solo la parte della destinazione che si trova all'interno del soggetto.
Funziona anche al contrario: una foto si può ritagliare con una forma vettoriale senza trasformarla in curva.

<!-- Image: photo inside lettering as a SuperClip, with the SuperClip bar -->

[Video: Creare un volantino immobiliare completo – cornici per foto, SuperClip e tipografia](https://www.youtube.com/watch?v=2BEWZDCxU9A)

## Regolazioni {#docker-adjustments}

La finestra mobile **Regolazioni** (**Finestra > Finestre mobili > Regolazioni**) corregge le immagini direttamente con i cursori, senza finestra di dialogo. Agisce sull'oggetto selezionato: immagini, ma anche oggetti vettoriali, testo e gruppi. Le regolazioni vengono aggiunte alla pila degli effetti come effetti live: l'oggetto stesso resta invariato e i valori si possono modificare in qualsiasi momento.

| Sezione | Cursori |
|---|---|
| **Bilanciamento del bianco** | Temperatura (più freddo–più caldo), Tinta (verde–magenta) |
| **Luce** | Luminosità, Contrasto, Luci, Ombre, Mezzitoni |
| **Colore** | Tonalità, Saturazione, Chiarezza |
| **Bilanciamento colore** | Ciano–Rosso, Magenta–Verde, Giallo–Blu |

- Fare clic su un titolo per espandere o comprimere una sezione.
- La **casella di spunta** a destra disattiva e riattiva una sezione: comodo per il confronto con l'originale.
- La freccia **Reimposta** riporta una sezione a zero, **Reimposta tutto** in basso reimposta tutto.
- **Predefiniti** in alto imposta più cursori in una volta (ad esempio *Più caldo*, *Schiarire le ombre*, *Colori vivaci*, *Bianco e nero*). Con **+** si salvano le impostazioni attuali come predefinito personale.
- **Applica** converte l'oggetto con tutti i suoi effetti in un'immagine; dopo di che le regolazioni non si possono più modificare.

Il rilascio di un cursore crea un passaggio di annullamento. Le sezioni compaiono anche nella finestra mobile **Effetti**, dove si possono riordinare.

## Effetti bitmap su oggetti vettoriali {#docker-effects}

I filtri del menu **Bitmap** (sfocatura, effetti artistici, cornici ecc.) agiscono anche su oggetti vettoriali e testo. Lì non modificano gli oggetti, ma vengono applicati come **effetto live**: l'oggetto resta modificabile e l'effetto viene ricalcolato a ogni modifica. Su un'immagine, invece, i filtri modificano i pixel. Il capitolo [Bitmap](08-bitmaps.md#dlg-bitmap-effects) descrive i singoli filtri.

La finestra mobile **Effetti** (**Finestra > Finestre mobili > Effetti**) elenca gli effetti live dell'oggetto selezionato, dall'alto verso il basso nell'ordine in cui vengono applicati.

| Elemento | Effetto |
|---|---|
| Segno di spunta (occhio) | attiva o disattiva l'effetto |
| Doppio clic su un effetto, **Modifica …** | apre le impostazioni dell'effetto |
| **Sposta su (applica prima)** / **Sposta giù (applica dopo)** | modifica l'ordine |
| **Elimina effetto** | rimuove l'effetto |
| **Applica effetti** | converte l'oggetto insieme ai suoi effetti in una bitmap |

<!-- Image: Effects docker with two live effects on a text -->

[Video: Effetti bitmap in sintesi: 8 effetti su una foto](https://www.youtube.com/watch?v=zhL5F3JGeNI)

## Effetti tracciato {#docker-path-effects}

Gli effetti tracciato modificano la forma di un oggetto senza distruggerlo: si continua a modificare la forma originale (ad esempio con lo strumento Modella), mentre viene disegnato ed esportato il risultato. La finestra mobile **Effetti tracciato** (**Finestra > Finestre mobili > Effetti tracciato**) elenca gli effetti dell'oggetto selezionato; vengono applicati in ordine.

| Effetto | Effetto sulla forma |
|---|---|
| **Irruvidisci** | sposta la linea in modo casuale trasversalmente alla sua direzione: **Distanza:** tra i punti, **Intensità:** dello spostamento, **Casualità:** per un motivo diverso, **Morbido** per transizioni arrotondate invece che frastagliate |
| **Arrotonda angoli** | arrotonda tutti gli angoli vivi con il **Raggio:** |
| **Piega** | incurva la forma lungo un arco; **Curvatura:** in % di un semicerchio, valori negativi piegano verso il basso |
| **Motivo lungo il tracciato** | ripete una forma lungo la linea (**Ripeti**) oppure la allunga una sola volta su tutta la lunghezza; **Distanza:** tra le ripetizioni, **Larghezza:** trasversale alla linea |
| **Simmetria speculare** | aggiunge l'immagine speculare rispetto a un asse passante per **Centro X:** / **Centro Y:** con l'angolo **Asse:** |
| **Simmetria rotazionale** | aggiunge **Numero:** copie ruotate attorno al centro |

Scegliere l'effetto nell'elenco in alto e fare clic su **Aggiungi**. Per **Motivo lungo il tracciato** selezionare insieme la linea e la forma del motivo; l'oggetto selezionato più in alto diventa il motivo. La casella di spunta davanti a un effetto lo disattiva e lo riattiva, **Su** / **Giù** modificano l'ordine e **Rimuovi** lo elimina. **Disponi > Converti in curve** trasforma il risultato in una curva fissa.

### Disegno simmetrico

Con **Disegna le nuove forme in modo simmetrico** tutte le curve, i rettangoli, le ellissi e i poligoni disegnati di nuovo ricevono automaticamente un effetto di simmetria: **Specchia** rispetto a un asse (angolo **Asse:**) oppure **Ruota** con **Numero:** copie. Impostare il centro con **Centro pagina**, **Centro della selezione** oppure come valori numerici. Mentre la modalità è attiva, l'area di disegno mostra l'asse o i raggi come linea tratteggiata arancione.

### Disegno in prospettiva

Nell'area **Disegno in prospettiva** attivare **Disegna le nuove forme sul piano** e scegliere il **Piano:** **Pavimento**, **Parete sinistra**, **Parete destra** oppure **Dalla selezione**. Per quest'ultimo, selezionare prima un quadrilatero, ad esempio una curva con quattro nodi, e fare clic su **Usa il quadrilatero selezionato**. Il piano compare come griglia blu.

Tutto ciò che ora si disegna con gli strumenti Rettangolo, Ellisse, Poligono o con gli strumenti per le curve giace sul piano: un rettangolo diventa un trapezio nella griglia, un cerchio un'ellisse prospettica. Gli angoli trascinati restano dove li si è trascinati. Le forme mantengono l'effetto tracciato **Prospettiva** e restano modificabili in piano; insieme al disegno simmetrico, le copie vengono create sul piano.

## Simboli e cloni {#docker-symbols}

Simboli e cloni sono riferimenti a un originale: quando si modifica l'originale, tutti i riferimenti cambiano di conseguenza. Questo fa risparmiare lavoro con loghi, icone o elementi decorativi che compaiono più volte.

### Cloni

1. Selezionare un oggetto.
2. Scegliere **Modifica > Clona**.

Il clone si può spostare, ridimensionare e ruotare. Prende forma, colore ed effetti dall'originale.

### Cloni affiancati {#dlg-tiled-clones}

**Modifica > Cloni affiancati …** crea da un oggetto selezionato un motivo di righe e colonne. L'anteprima mostra subito il risultato.

| Impostazione | Effetto |
|---|---|
| **Righe:** / **Colonne:** | dimensione della griglia; l'originale forma la tessera in alto a sinistra |
| **Simmetria:** | **Sposta**, **Specchia colonne**, **Specchia colonne e righe**, **Ruota di 180° alternativamente** oppure **Ruota di 90° (rosetta a 4)** |
| **Distanza orizzontale:** / **Distanza verticale:** | distanza tra le tessere in % della dimensione dell'oggetto (negativa: sovrapposte) |
| **Sfalsamento per riga:** | sposta ogni riga della % indicata della larghezza, ad esempio 50 % per un motivo a mattoni |
| **Ruota:** / **Scala:** | rotazione in gradi e variazione di dimensione in % che cresce da colonna a colonna (campo di sinistra) o da riga a riga (campo di destra) |
| **Cloni collegati (seguono l’originale)** | le tessere sono cloni: se si modifica l'originale, cambia l'intero motivo. Senza questa opzione vengono create copie indipendenti |
| **Tonalità (solo copie):** | per le copie, ruota la tonalità del riempimento e del contorno di colonna in colonna o di riga in riga dell'angolo indicato |

Le tessere vengono collocate in un gruppo "Cloni affiancati" accanto all'originale.

### Simboli

1. Selezionare uno o più oggetti.
2. Scegliere **Modifica > Simbolo > Nuovo simbolo …** e inserire un nome.

Gli oggetti diventano la definizione del simbolo; al loro posto compare un'istanza del simbolo.

La finestra mobile **Gestione simboli** (**Modifica > Simbolo > Gestione simboli**, `Ctrl+F3`) elenca tutti i simboli del documento con il numero delle loro istanze:

- **Inserisci** (oppure doppio clic): colloca un'istanza al centro della pagina corrente.
- **Rinomina …**: assegna al simbolo un nuovo nome.
- **Elimina**: rimuove il simbolo. Ciò è possibile solo quando nessuna istanza è più in uso.

### Tornare a oggetti ordinari

**Modifica > Simbolo > Riconverti in oggetti** trasforma i cloni o le istanze di simbolo selezionati in oggetti indipendenti che non seguono più l'originale.

## Codice QR {#dlg-qrcode}

**Modifica > Inserisci codice QR …** crea un codice QR come oggetto vettoriale. Resta modificabile: quando è selezionato un codice QR, **Modifica codice QR …** nella barra delle proprietà apre la stessa finestra di dialogo.

1. Sotto **Contenuto:** scegliere il tipo: **Testo**, **Sito web**, **E-mail**, **Telefono**, **SMS**, **Wi-Fi** oppure **Biglietto da visita**.
2. Compilare i campi, ad es. l'indirizzo web oppure, per il Wi-Fi, **Nome della rete:**, **Password:** e **Crittografia:**.
3. Impostare l'aspetto sotto **Aspetto** e fare clic su **OK**.

| Impostazione | Effetto |
|---|---|
| **Correzione errori:** | **L – 7 %**, **M – 15 %**, **Q – 25 %** oppure **H – 30 %**. Una correzione degli errori più alta si legge anche se il codice è sporco o ha un logo al centro, ma richiede più moduli |
| **Moduli:** | **Quadrati** oppure **Punti** |
| **Zona di rispetto:** | margine vuoto attorno al codice, in moduli; lo standard ne richiede 4 |
| **Colore:** | colore dei moduli |
| **Sfondo:** | casella di spunta e colore per uno sfondo |
| **Dimensione:** | lunghezza del lato in mm (solo all'inserimento) |

Sotto l'anteprima, la finestra di dialogo mostra la versione, il numero di moduli e la quantità di dati. Se i moduli diventano troppo piccoli per la stampa, viene visualizzato un avviso.

> **Suggerimento:** Prima di stampare, provare sempre un codice QR con un telefono cellulare.

[Video: Volantino aziendale con fotomosaico e codice QR – rettangoli ruotati, SuperClip, modalità di fusione](https://www.youtube.com/watch?v=VYYiiuXrGNw)

## Codice a barre {#barcode}

**Modifica > Inserisci codice a barre** colloca un codice a barre al centro della pagina. Resta un oggetto modificabile: nella barra delle proprietà scegliere il tipo (**EAN-13**, **EAN-8**, **UPC-A**, **Code 128** oppure **ITF (2 di 5 interlacciato)**), inserire il contenuto e attivare o disattivare il testo leggibile sotto le barre.

- Per EAN e UPC basta il numero senza cifra di controllo; TANGENTA la aggiunge. Una cifra di controllo errata viene segnalata e il codice viene allora mostrato come cornice vuota.
- Code 128 accetta lettere, cifre e segni di punteggiatura (senza dieresi); un contenuto di sole cifre con lunghezza pari viene codificato in modo particolarmente compatto.
- Le barre usano il colore di riempimento dell'oggetto. Il ridimensionamento modifica larghezza e altezza dei moduli; per la stampa, la larghezza del modulo EAN non dovrebbe scendere sotto 0.26 mm (dimensione predefinita 0.33 mm).

## QR-fattura svizzera {#dlg-qrbill}

**Modifica > QR-fattura svizzera …** colloca la sezione pagamento con la ricevuta sul bordo inferiore della pagina: 210 × 105 mm, ricevuta 62 mm, sezione pagamento 148 mm, Swiss QR Code 46 × 46 mm con croce svizzera, dimensioni dei caratteri e titoli esattamente secondo le direttive di SIX (Implementation Guidelines 2.4, Style Guide 1.1). Tutto è vettoriale: il codice QR resta nitido in stampa e nel PDF le diciture sono vero testo ricercabile. Un doppio clic sulla QR-fattura oppure **Modifica QR-fattura …** nella barra delle proprietà riapre la finestra di dialogo.

| Scheda | Contenuto |
|---|---|
| **Creditore** | interruttore **Creditore dalle opzioni** con i pulsanti **Inserisci nelle opzioni …**, **Riprendi dalle opzioni** e **Salva nelle opzioni** (vedere sotto); gruppo **Conto e indirizzo**: **IBAN:** (IBAN o QR-IBAN della Svizzera o del Liechtenstein), nome, via e numero, NPA e località, paese – così come il conto è intestato presso la banca |
| **Debitore** | gruppo **Pagabile da**: indirizzo del pagatore; se resta vuoto, si ottiene un campo da compilare a mano |
| **Importo e riferimento** | gruppo **Importo e valuta**: **Valuta:** CHF o EUR, **Importo:** (lasciarlo vuoto se il pagatore lo inserisce da sé); gruppo **Riferimento**: **Tipo di riferimento:** e **Riferimento:** |
| **Comunicazione** | **Comunicazione:** (ad es. il numero della fattura), **Info fattura:** (informazioni di fatturazione per la contabilità, iniziano con `//`); gruppo **Procedure alternative**: fino a due (ad es. eBill) |
| **Aspetto** | **Lingua:**, **Carattere:** (Arial, Helvetica, Frutiger o Liberation Sans), **Linee di separazione:**, sfondo bianco |

A destra la finestra di dialogo mostra l'anteprima della sezione pagamento e, sotto, ciò che manca ancora o non è corretto. Ogni campo viene verificato già durante la digitazione: un campo errato o mancante ha una cornice rossa e alla fine un simbolo rosso, la cui descrizione comando indica il motivo; un IBAN valido riceve un segno di spunta verde. Se la QR-fattura è valida, la finestra di dialogo indica versione e dimensione del codice QR.

### Creditore dalle opzioni

Conviene inserire una sola volta conto e indirizzo della propria ditta in **Strumenti > Opzioni > Globale > QR-fattura** (vedere [Opzioni](13-anpassen.md#dlg-options-qrbill)). Una QR-fattura con **Creditore dalle opzioni** mostra e stampa allora questi dati; nella finestra di dialogo i campi sono blu e bloccati. Se in seguito si modificano le opzioni (nuovo indirizzo, altro conto), tutte queste QR-fatture si adeguano subito.

- Le QR-fatture appena inserite hanno l'interruttore attivato non appena nelle opzioni sono presenti conto o indirizzo. Anche il modello di fattura fornito usa i dati delle opzioni.
- Se le opzioni sono vuote, la QR-fattura mostra al posto del codice QR «Creditore mancante – Strumenti › Opzioni › Globale › QR-fattura». Lo stesso segnala la barra di stato dopo l'apertura del documento e finché la QR-fattura è selezionata. Nella finestra di dialogo, **Inserisci nelle opzioni …** apre direttamente la pagina giusta; in seguito la finestra di dialogo mostra i nuovi dati.
- Le immagini di anteprima dei modelli forniti vengono create senza i propri dati: lì, al posto del codice QR, compare un **Esempio** grigio.
- **Riprendi dalle opzioni** inserisce i dati delle opzioni come dati fissi di questa sola QR-fattura. L'interruttore resta disattivato e le modifiche successive delle opzioni non valgono per essa.
- **Salva nelle opzioni** memorizza nelle opzioni conto e indirizzo di questa QR-fattura e attiva l'interruttore. Il pulsante è grigio finché l'interruttore è attivato, finché i dati sono incompleti o non validi («Inserire prima dati validi») e quando esattamente questi dati si trovano già nelle opzioni («Le opzioni contengono già questi dati»); la descrizione comando del pulsante indica ogni volta il motivo. Allo stesso modo **Riprendi dalle opzioni** è grigio finché nelle opzioni non c'è nulla.
- Disattivare l'interruttore: la QR-fattura usa di nuovo i propri dati; se non ne aveva, restano come propri quelli delle opzioni. L'interruttore si trova anche nella barra delle proprietà.

**Passare i documenti ad altri:** al salvataggio TANGENTA scrive nel file una copia dei dati usati; PDF e stampa li contengono comunque, nella sezione pagamento come nel codice QR. Se qualcuno apre il file `.vek` su un altro computer, vale quanto segue:

| Sull'altro computer | La QR-fattura mostra |
|---|---|
| interruttore attivato, lì le opzioni contengono dati | i dati delle opzioni di **quel** computer – hanno la precedenza |
| interruttore attivato, lì le opzioni sono vuote | la copia salvata con il documento, quindi la stessa fattura del mittente |
| interruttore disattivato | sempre i dati propri della QR-fattura, le opzioni non contano |

Se una fattura deve restare esattamente così presso il destinatario (ad esempio per una contabilità che a sua volta scrive QR-fatture), disattivare **Creditore dalle opzioni** prima di passarla ad altri.

### Importo da una tabella {#dlg-qrbill-cell}

Accanto a ogni campo c'è un simbolo di tabella (**Da tabella …**). Apre una panoramica delle tabelle del documento; fare clic sulla cella il cui valore va nella QR-fattura. Per l'importo è già scelto l'ultimo numero della colonna di destra, di solito il totale. Il campo mostra allora in blu da quale tabella e cella proviene il valore.

La finestra di dialogo **Valore da tabella** mostra in alto, in **Tabella:**, le tabelle del documento e sotto le celle della tabella selezionata. Fare clic sulla cella; sotto la tabella compaiono il suo indirizzo e il suo valore, ad esempio «Cella D7: …». **OK** o un doppio clic la applica. Se il documento non contiene tabelle, la finestra di dialogo lo segnala e **OK** resta grigio.

Se poi si modifica una quantità o un prezzo nella tabella, la tabella ricalcola il totale e importo e codice QR si adeguano subito. Il simbolo accanto a un campo collegato rimuove di nuovo il collegamento. Se la tabella viene eliminata, la QR-fattura mostra un avviso al posto del codice QR.

### Stampa unione e campi data

Tutti i campi possono contenere campi di stampa unione come `{Nome}` o `{Importo}`. **File > Stampa unione …** inserisce i valori di ogni record: così ogni fattura riceve un proprio codice QR con l'importo e il pagatore giusti. Senza record, la QR-fattura mostra quali campi non hanno ancora un valore. I campi data come `[YY][MM][DD]` vengono compilati da TANGENTA all'apertura di un modello, anche nella QR-fattura.

### Regole verificate da TANGENTA

- L'IBAN deve iniziare con CH o LI, avere 21 caratteri e la cifra di controllo corretta.
- Un **QR-IBAN** (istituto 30000–31999) funziona solo con il **riferimento QR** (QRR, 27 cifre con cifra di controllo) e solo in CHF. Un IBAN ordinario funziona con la **Creditor Reference** (SCOR, inizia con RF) oppure **senza riferimento** (NON). **Aggiungi cifra di controllo** completa un numero di fattura fino a ottenere un riferimento valido.
- Gli indirizzi sono strutturati: nome, NPA, località e paese sono obbligatori (nome al massimo 70, località al massimo 35 caratteri).
- Comunicazione e informazioni di fatturazione insieme al massimo 140 caratteri; sono ammesse lettere latine con accenti, cifre e i consueti segni di punteggiatura, ma non virgolette tipografiche né lineette.
- L'importo è compreso tra 0.01 e 999 999 999.99; 0.00 solo insieme alla comunicazione «NON UTILIZZARE PER IL PAGAMENTO».

Una QR-fattura non valida mostra al posto del codice QR una cornice rossa con i motivi, sullo schermo come in stampa. **Condividi come PDF** la segnala come problema nella verifica preliminare, così come una QR-fattura ridimensionata: va stampata in dimensioni originali.

### Aspetto

| Impostazione | Effetto |
|---|---|
| **Lingua:** | **Lingua della pagina** adotta la lingua del documento o della versione linguistica della pagina (altrimenti quella dell'interfaccia); oppure fissa tedesco, francese, italiano, inglese, romancio |
| **Linee di separazione:** | **Senza linee di separazione** per carta preperforata; **con forbici** o **con l'indicazione «Da staccare prima del versamento»** se la fattura viene inviata come PDF |
| **Sfondo bianco** | copre colori e immagini sotto la sezione pagamento |

Lingua, valuta, linee di separazione, carattere e sfondo si possono cambiare anche direttamente nella barra delle proprietà, così come un importo fisso.

> **Suggerimento:** Il modello incluso **Fattura e offerta (con sezione di pagamento QR)** (File > Nuovo da modello …, categoria Ufficio) contiene una QR-fattura il cui importo è collegato al totale della tabella delle posizioni. Conto e indirizzo provengono dalle opzioni, il pagatore è un esempio.

### Passo dopo passo: fattura con sezione pagamento QR {#qrbill-steps}

1. **Compilare le opzioni:** **Strumenti > Opzioni …**, pagina **Globale > QR-fattura**. Inserire conto (IBAN o QR-IBAN), nome, via, numero civico, NPA, località e paese – esattamente come il conto è intestato presso la banca. TANGENTA verifica subito ogni campo; «✔ Completo e valido» significa che tutto è a posto. Salvare con **OK**. Serve una sola volta.
2. **Scegliere il modello:** **File > Nuovo da modello …**, categoria **Ufficio**, modello **Fattura e offerta (con sezione di pagamento QR)**. La sezione pagamento in fondo alla fattura mostra già il proprio conto e il proprio indirizzo. Intestazione, riga del mittente e piè di pagina sono testo normale: sostituire lì l'esempio con i propri dati.
3. **Pagatore e importo:** un doppio clic sulla sezione pagamento apre la finestra di dialogo. Nella scheda **Debitore** inserire l'indirizzo del cliente, sotto **Comunicazione** il numero della fattura. L'importo è collegato al totale della tabella delle posizioni: se si modificano quantità o prezzi nella tabella, importo e codice QR si adeguano. Con un QR-IBAN, sotto **Importo e riferimento** scegliere il tipo di riferimento **Riferimento QR** e trasformare il numero della fattura in un riferimento valido con **Aggiungi cifra di controllo**.
4. **Verificare:** sotto l'anteprima deve comparire «La QR-fattura è valida». I campi rossi e il simbolo rosso alla fine del campo indicano che cosa manca ancora o non è corretto.
5. **PDF o stampa:** **File > Condividi come PDF …** per l'invio per e-mail, **File > Stampa …** per la carta. La verifica preliminare segnala una QR-fattura non valida o ridimensionata.

> **Attenzione:**
>
> - **Perforazione:** per carta preperforata scegliere sotto **Aspetto** «Senza linee di separazione». Per il PDF e le stampe su carta normale servono le linee di separazione («con forbici» o «con indicazione»), così il pagatore può staccare la sezione pagamento in modo pulito.
> - **Carta e stampante:** stampare sempre in dimensioni originali (100 %, non «Adatta alla pagina»), su carta A4 bianca; la sezione pagamento si trova sul bordo inferiore della pagina e non deve essere né spostata né ridimensionata.
> - **QR-IBAN solo con riferimento QR:** un QR-IBAN (istituto 30000–31999) funziona solo con il riferimento QR e solo in CHF; un IBAN ordinario con la Creditor Reference oppure senza riferimento.

## Fotomosaico e puntinismo {#dlg-mosaic}

**Effetti > Fotomosaico …** ricompone un'immagine selezionata con le immagini di una cartella, e **Effetti > Puntinismo …** la ricompone come griglia vettoriale di cerchi, quadrati o di una seconda forma selezionata. Gli effetti sotto **Effetti > Regola** e **Effetti > Correzione** agiscono sulle immagini; li descrive il capitolo [Bitmap](08-bitmaps.md#dlg-color-corrections).

### Fotomosaico {#dlg-photo-mosaic}

**Effetti > Fotomosaico …** (con un'immagine selezionata):

| Campo | Effetto |
|---|---|
| **Libreria immagini:** | cartella con le immagini per le tessere (**Sfoglia …**); sotto è indicato quante immagini sono state trovate |
| **Colonne:**, **Righe:** | numero di tessere; **Auto** per le righe dà celle quadrate in base alle proporzioni |
| **Adattamento colore:** | sposta le tessere verso il colore dell'immagine di partenza |
| **Ripetizioni:** | quante volte al massimo compare la stessa immagine (**Illimitate** = senza limite) |
| **Nessuna immagine uguale affiancata** | evita tessere uguali una accanto all'altra |
| **Output:** | **Gruppo di immagini** (ogni tessera è un'immagine a sé) oppure **Immagine singola** |
| **Risoluzione tessere:** | larghezza di una tessera in pixel |
| **Sostituisci originale** | l'immagine di partenza viene sostituita dal mosaico |

L'anteprima mostra il mosaico e cresce insieme alla finestra. Quante più immagini e quanto più varie nei colori contiene la cartella, tanto più fedelmente il mosaico riproduce l'originale.

### Puntinismo {#dlg-pointillize}

**Effetti > Puntinismo …** (con un'immagine selezionata, per **Forma personalizzata** anche un secondo oggetto):

| Campo | Effetto |
|---|---|
| **Forma:** | **Cerchio**, **Quadrato** oppure **Forma personalizzata** (selezionare insieme all'immagine un secondo oggetto; viene usata la sua forma) |
| **Metodo:** | **Colore**, **Dimensione in base alla luminosità** oppure **Colore e dimensione** |
| **Passo griglia:** | distanza tra i punti della griglia (densità) |
| **Scala:**, **Dimensione minima:** | dimensione delle forme in % del passo griglia oppure forma più piccola nella modulazione della dimensione |
| **Angolo griglia:**, **Rotazione forme:** | angolo della griglia e delle singole forme |
| **Offset casuale:** | spostamento casuale dei punti in % del passo griglia |
| **Limita colori:** | numero di colori (**Tutti** = senza limite) |
| **Colore:** | colore delle forme con il metodo **Dimensione in base alla luminosità** |
| **Forme grandi nelle zone chiare** | inverte la modulazione della dimensione (non con il metodo **Colore**) |
| **Risultato:** | **Oggetti singoli**, **Un gruppo per colore** oppure **Un oggetto per colore** |
| **Mantieni originale** | l'immagine resta sotto la griglia |
