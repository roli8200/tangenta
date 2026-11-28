# JavaScript-Skripte

Mit Skripten in JavaScript automatisieren Sie wiederkehrende Arbeiten: Formen in Rastern anlegen, viele Objekte auf einmal ändern, Werte berechnen. Dieses Kapitel zeigt das Andockfenster Skripte, den Skriptordner und die Skript-Schnittstelle.

## Andockfenster Skripte {#docker-script}

Öffnen Sie das Andockfenster mit **Extras > Skripte > Skript-Editor** oder über **Fenster > Andockfenster > Skripte**.

<!-- Bild: Andockfenster Skripte mit Beispielskript und Ausgabe -->

| Bereich | Funktion |
|---|---|
| Auswahlliste oben | **(Neues Skript)** oder ein Skript aus dem Skriptordner; die Auswahl lädt es in den Editor |
| Knopf **Ausführen** | führt das Skript im Editor aus, ebenso `Strg+Enter` im Editor |
| Knopf **Im Skriptordner speichern** | fragt nach einem Namen und speichert als `.js`-Datei |
| Knopf **Skriptordner öffnen** | öffnet den Ordner im Dateimanager |
| Editor | der Quelltext; beim ersten Öffnen steht ein Beispielskript darin |
| Ausgabe | was das Skript mit `console.log` ausgibt; Fehlermeldungen erscheinen rot |

### Skript schreiben und ausführen

1. Wählen Sie **(Neues Skript)** oder ein gespeichertes Skript.
2. Schreiben oder ändern Sie den Code im Editor.
3. Drücken Sie `Strg+Enter` oder klicken Sie **Ausführen**.
4. Gefällt das Ergebnis nicht, nimmt `Strg+Z` den ganzen Lauf zurück.

Wichtig zu wissen:

- Ein Lauf ist **ein** Rückgängig-Schritt.
- Tritt ein Fehler auf, bleibt das Dokument unverändert; die Fehlermeldung steht in der Ausgabe.
- Läuft ein Skript länger als die Zeitgrenze (Vorgabe 30 Sekunden), wird es abgebrochen.
- Skripte haben keinen Zugriff auf Dateien, das Netz oder andere Programme.

## Skriptordner und Menü Skripte

Gespeicherte Skripte liegen als `.js`-Dateien im Skriptordner. Das Menü **Extras > Skripte** enthält:

- **Skript-Editor**: öffnet das Andockfenster.
- **Skript ausführen …**: wählt eine beliebige `.js`-Datei und führt sie aus.
- alle Skripte aus dem Skriptordner zum direkten Ausführen
- **Skriptordner öffnen**

Schlägt ein Skript aus dem Menü fehl, öffnet sich das Andockfenster mit der Fehlermeldung.

Unter **Extras > Optionen > Arbeitsbereich > Skripte** stellen Sie ein:

| Einstellung | Bedeutung |
|---|---|
| **Skriptordner** | Ordner der Skripte; leer = Ordner `Skripte` im Programmdatenordner (unter Windows `%APPDATA%\Tangenta\Tangenta\Skripte`) |
| **Skript abbrechen nach** | Zeitgrenze in Sekunden (1–3600) |

> **Tipp:** Legen Sie Skripte, die Sie oft brauchen, im Skriptordner ab. Sie erscheinen dann direkt im Menü **Extras > Skripte**.

## Grundregeln der Schnittstelle

Skripte sind JavaScript (ECMAScript 7) und arbeiten über das Objekt `tg` mit dem Dokument.

- Masse in **Millimetern**, Seitenkoordinaten: (0,0) ist links oben, y wächst nach unten.
- Farben als `"#rrggbb"`, `"#rrggbbaa"` oder Namen wie `"orange"` oder `"royalblue"`; `null` bedeutet keine Farbe.
- Neue Objekte erhalten die Standardfüllung und -kontur. Nach dem Lauf ist das zuletzt angelegte Objekt ausgewählt (oder das, was `tg.select` gesetzt hat).

## Das Objekt tg

| Eigenschaft / Funktion | Bedeutung |
|---|---|
| `tg.pageCount` | Zahl der Seiten |
| `tg.currentPage` | aktuelle Seite (ab 1), lässt sich setzen |
| `tg.pageWidth`, `tg.pageHeight` | Grösse der aktuellen Seite in mm |
| `tg.version` | Version der Skript-Schnittstelle |
| `tg.rectangle(x, y, b, h, radius?)` | Rechteck, auf Wunsch mit abgerundeten Ecken |
| `tg.ellipse(x, y, b, h)` | Ellipse |
| `tg.polygon(x, y, b, h, ecken?, stern?)` | Vieleck oder Stern (Vorgabe 5 Ecken) |
| `tg.line(x1, y1, x2, y2)` | Linie |
| `tg.polyline([[x, y], …], geschlossen?)` | Linienzug |
| `tg.text(x, y, text, pt?, schrift?)` | Grafiktext (Vorgabe 24 pt) |
| `tg.selection()` | ausgewählte Objekte |
| `tg.select(obj)` oder `tg.select([obj, …])` | Auswahl setzen |
| `tg.objects()` | alle Objekte der aktuellen Seite |
| `tg.find(id)` | Objekt nach seiner Nummer |
| `console.log(…)`, `tg.print(…)` | Ausgabe im Andockfenster |

## Objekte

Die Funktionen von `tg` liefern Objekte mit diesen Eigenschaften und Funktionen:

| Eigenschaft / Funktion | Bedeutung |
|---|---|
| `id`, `type` | Nummer und Art (`rectangle`, `ellipse`, `polygon`, `curve`, `text`, `table`, `image` …) |
| `x`, `y`, `width`, `height` | umschliessendes Rechteck; Setzen verschiebt oder skaliert |
| `fill`, `stroke`, `strokeWidth` | Füllfarbe, Konturfarbe, Konturbreite in mm |
| `text` | Inhalt eines Textobjekts |
| `name` | Name im Objekt-Manager |
| `move(dx, dy)`, `moveTo(x, y)` | verschieben, relativ oder an eine Position |
| `rotate(grad, cx?, cy?)` | gegen den Uhrzeigersinn drehen, ohne Angabe um die Mitte |
| `scale(sx, sy?)` | um die Mitte skalieren |
| `duplicate(dx?, dy?)` | kopieren; liefert das neue Objekt |
| `remove()` | löschen |
| `properties()`, `get(name)`, `set(name, wert)` | Werte der Eigenschaftsleiste lesen und setzen, z.B. `points` bei einem Vieleck, `rows`/`columns` bei einer Tabelle |

## Beispiele

Raster aus Kreisen, Farbe nach Spalte:

```js
const colors = ["crimson", "orange", "gold", "seagreen", "royalblue"];
for (let r = 0; r < 4; r++)
    for (let c = 0; c < colors.length; c++) {
        const k = tg.ellipse(20 + c * 30, 20 + r * 30, 24, 24);
        k.fill = colors[c];
        k.stroke = null;
    }
```

Alle ausgewählten Objekte 5 mm nach rechts schieben und rot umranden:

```js
for (const o of tg.selection()) {
    o.move(5, 0);
    o.stroke = "red";
}
```

Seiteninformation ausgeben:

```js
console.log(tg.currentPage, "/", tg.pageCount, "–", tg.pageWidth, "x", tg.pageHeight, "mm");
```

> **Tipp:** Der [KI-Assistent](09-ki.md#docker-ai) zeichnet einfache Formen selbst mit solchen Skripten.
