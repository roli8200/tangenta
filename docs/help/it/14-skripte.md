# Script JavaScript

Con gli script in JavaScript si automatizzano le attività ripetitive: creare forme in griglie, modificare molti oggetti in una volta, calcolare valori. Questo capitolo mostra la finestra mobile Script, la cartella degli script e l'interfaccia di scripting.

## Finestra mobile Script {#docker-script}

Aprire la finestra mobile con **Strumenti > Script > Editor di script** oppure tramite **Finestra > Finestre mobili > Script**.

<!-- Image: Scripts docker with a sample script and output -->

| Area | Funzione |
|---|---|
| Elenco a discesa in alto | **(Nuovo script)** oppure uno script della cartella degli script; selezionandolo lo si carica nell'editor |
| Pulsante **Esegui** | esegue lo script nell'editor; lo stesso fa `Ctrl+Enter` nell'editor |
| Pulsante **Salva nella cartella script** | chiede un nome e salva come file `.js` |
| Pulsante **Apri cartella script** | apre la cartella nel gestore file |
| Editor | il codice sorgente; alla prima apertura contiene uno script di esempio |
| Output | ciò che lo script produce con `console.log`; i messaggi di errore compaiono in rosso |

### Scrivere ed eseguire uno script

1. Scegliere **(Nuovo script)** oppure uno script salvato.
2. Scrivere o modificare il codice nell'editor.
3. Premere `Ctrl+Enter` oppure fare clic su **Esegui**.
4. Se il risultato non piace, `Ctrl+Z` annulla l'intera esecuzione.

Buono a sapersi:

- Un'esecuzione è **un solo** passaggio di annullamento.
- Se si verifica un errore, il documento resta invariato; il messaggio di errore compare nell'output.
- Se uno script dura più del limite di tempo (predefinito 30 secondi), viene interrotto.
- Gli script non hanno accesso a file, rete o altri programmi.

## Cartella degli script e menu Script

Gli script salvati vengono memorizzati come file `.js` nella cartella degli script. Il menu **Strumenti > Script** contiene:

- **Editor di script**: apre la finestra mobile.
- **Esegui script …**: permette di scegliere un file `.js` qualsiasi e lo esegue.
- tutti gli script della cartella degli script, pronti da eseguire direttamente
- **Apri cartella script**

Se uno script eseguito dal menu non riesce, si apre la finestra mobile con il messaggio di errore.

Sotto **Strumenti > Opzioni > Area di lavoro > Script** si imposta:

| Impostazione | Significato |
|---|---|
| **Cartella script:** | cartella per gli script; vuoto = cartella `Skripte` nella cartella dei dati del programma (su Windows `%APPDATA%\Tangenta\Tangenta\Skripte`) |
| **Interrompi lo script dopo:** | limite di tempo in secondi (1–3600) |

> **Suggerimento:** Memorizzare gli script usati spesso nella cartella degli script. Compaiono allora direttamente nel menu **Strumenti > Script**.

## Nozioni di base sull'interfaccia

Gli script sono in JavaScript (ECMAScript 7) e lavorano con il documento tramite l'oggetto `tg`.

- Dimensioni in **millimetri**, coordinate della pagina: (0,0) è in alto a sinistra, y cresce verso il basso.
- Colori come `"#rrggbb"`, `"#rrggbbaa"` o nomi come `"orange"` o `"royalblue"`; `null` significa nessun colore.
- I nuovi oggetti ricevono il riempimento e il contorno predefiniti. Dopo l'esecuzione è selezionato l'ultimo oggetto creato (oppure ciò che ha impostato `tg.select`).

## L'oggetto tg

| Proprietà / funzione | Significato |
|---|---|
| `tg.pageCount` | numero di pagine |
| `tg.currentPage` | pagina corrente (a partire da 1), impostabile |
| `tg.pageWidth`, `tg.pageHeight` | dimensioni della pagina corrente in mm |
| `tg.version` | versione dell'interfaccia di scripting |
| `tg.rectangle(x, y, w, h, radius?)` | rettangolo, facoltativamente con angoli arrotondati |
| `tg.ellipse(x, y, w, h)` | ellisse |
| `tg.polygon(x, y, w, h, corners?, star?)` | poligono o stella (predefinito 5 angoli) |
| `tg.line(x1, y1, x2, y2)` | linea |
| `tg.polyline([[x, y], …], closed?)` | spezzata |
| `tg.text(x, y, text, pt?, font?)` | testo artistico (predefinito 24 pt) |
| `tg.selection()` | oggetti selezionati |
| `tg.select(obj)` oppure `tg.select([obj, …])` | imposta la selezione |
| `tg.objects()` | tutti gli oggetti della pagina corrente |
| `tg.find(id)` | oggetto in base al suo numero |
| `console.log(…)`, `tg.print(…)` | output nella finestra mobile |

## Oggetti

Le funzioni di `tg` restituiscono oggetti con queste proprietà e funzioni:

| Proprietà / funzione | Significato |
|---|---|
| `id`, `type` | numero e tipo (`rectangle`, `ellipse`, `polygon`, `curve`, `text`, `table`, `image` …) |
| `x`, `y`, `width`, `height` | rettangolo di delimitazione; impostandoli si sposta o si ridimensiona l'oggetto |
| `fill`, `stroke`, `strokeWidth` | colore di riempimento, colore del contorno, spessore del contorno in mm |
| `text` | contenuto di un oggetto di testo |
| `name` | nome nella Gestione oggetti |
| `move(dx, dy)`, `moveTo(x, y)` | sposta, in modo relativo o in una posizione |
| `rotate(degrees, cx?, cy?)` | ruota in senso antiorario; senza centro, attorno al punto centrale |
| `scale(sx, sy?)` | ridimensiona attorno al centro |
| `duplicate(dx?, dy?)` | copia; restituisce il nuovo oggetto |
| `remove()` | elimina |
| `properties()`, `get(name)`, `set(name, value)` | leggono e impostano i valori della barra delle proprietà, ad es. `points` per un poligono, `rows`/`columns` per una tabella |

## Esempi

Griglia di cerchi, colore per colonna:

```js
const colors = ["crimson", "orange", "gold", "seagreen", "royalblue"];
for (let r = 0; r < 4; r++)
    for (let c = 0; c < colors.length; c++) {
        const k = tg.ellipse(20 + c * 30, 20 + r * 30, 24, 24);
        k.fill = colors[c];
        k.stroke = null;
    }
```

Spostare tutti gli oggetti selezionati di 5 mm verso destra e dare loro un contorno rosso:

```js
for (const o of tg.selection()) {
    o.move(5, 0);
    o.stroke = "red";
}
```

Mostrare le informazioni sulla pagina:

```js
console.log(tg.currentPage, "/", tg.pageCount, "–", tg.pageWidth, "x", tg.pageHeight, "mm");
```

> **Suggerimento:** L'[Assistente IA](09-ki.md#docker-ai) disegna da sé forme semplici usando script come questi.
