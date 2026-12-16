# Bitmap-Effekte im Einzelnen

Dieses Kapitel beschreibt jeden Effekt-Dialog aus den Menüs **Bitmaps** und **Effekte** mit allen Feldern, ihren Bereichen, Vorgaben und Wirkungen. Eine Übersicht der Gruppen finden Sie unter [Bitmap-Effekte](08-bitmaps.md#dlg-bitmap-effects).

## So arbeiten die Dialoge

Alle Effekt-Dialoge sind gleich aufgebaut (siehe auch [Vorschaudialoge](08-bitmaps.md)):

- Links steht die Vorschau, rechts stehen die Felder und darunter ein Histogramm des Ergebnisses. Unter der Vorschau schalten Sie zwischen **Nur Ergebnis** und **Vorher/Nachher** um. Bei Vorher/Nachher zeigt die linke Seite das Original; die Teilungslinie lässt sich ziehen oder mit einem Klick ins Bild versetzen. **−**, **+** und **Ganzes Bild** zoomen, ebenso das Mausrad; vergrössert verschieben Sie den Ausschnitt durch Ziehen, ein Doppelklick zeigt wieder das ganze Bild.
- Regler und Zahlenfeld gehören zusammen: Ziehen Sie den Regler oder tippen Sie den Wert ein. Felder mit «(1/0)» im Namen sind Schalter: 1 = ein, 0 = aus. Dialoge mit vielen Reglern zeigen sie in einem Rollbereich.
- Ein Klick auf ein Farbfeld öffnet die [Farbauswahl](05-fuellung-kontur.md#dlg-color).
- **Zurücksetzen** stellt die Vorgaben aus den Tabellen unten wieder her. Nur die Dialoge **Zylinder** und **Seite aufrollen** haben diesen Knopf nicht.
- **OK** wendet den Effekt an, **Abbrechen** verwirft ihn.
- **Auf einem Bild** ändert der Effekt die Pixel in voller Auflösung. Das ist ein einziger Rückgängig-Schritt (`Strg+Z`). Aufwendige Effekte rechnen im Hintergrund; dauert es länger, erscheint ein Fortschrittsfenster mit **Abbrechen**.
- **Auf einem Vektorobjekt, einem Text oder einer Gruppe** wird der Effekt als Live-Effekt angehängt; das Objekt bleibt bearbeitbar. Im Andockfenster **Effekte** öffnen Sie ihn mit einem Doppelklick wieder, schalten ihn aus, ändern die Reihenfolge oder löschen ihn (siehe [Effekte](07-effekte.md#docker-effects)).
- **Werte in Pixeln** (in den Tabellen mit «Pixel» beim Bereich angegeben): Auf einem Bild meinen sie Pixel dieses Bildes. Bei Live-Effekten beziehen sie sich auf 300 dpi, also rund 12 Pixel je Millimeter. Rastert TANGENTA je nach Zoom oder Ausgabe feiner oder gröber, rechnet es diese Werte mit um, damit der Effekt gleich gross bleibt.
- Effekte mit Zufall (zum Beispiel Rauschen hinzufügen, Streuen, Wind, Kacheln, Kristallisieren) erzeugen bei gleichen Werten immer dasselbe Muster.
- Unter **Extras > Optionen > Global > Bitmap Effects** legen Sie fest, mit welcher Vorschau die Dialoge öffnen (**Vorschaumethode beim Öffnen**) und ob sie die zuletzt verwendeten Werte zeigen.

## Modus {#fx-group-mode}

Unter **Bitmaps > Modus** wandeln Sie die Farben eines Bildes um. **Graustufen (8 Bit)** und **Graustufen (16 Bit)** wirken ohne Dialog: Jedes Pixel wird grau nach seiner Helligkeit, bei 8 Bit auf 256 Stufen gerundet.

### Schwarzweiss {#fx-mode-bw}

**Bitmaps > Modus > Schwarzweiss (1 Bit) …**

Macht aus dem Bild reines Schwarz und Weiss. Durchsichtige Stellen bleiben durchsichtig.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Schwelle:** | 0 bis 255 (128) | Pixel, deren Helligkeit diesen Wert erreicht, werden weiss, alle anderen schwarz. Höher = mehr Schwarz. |

Gehen feine dunkle Linien verloren, erhöhen Sie die Schwelle; wird das Bild zu dunkel, senken Sie sie.

### Duoton {#fx-mode-duotone}

**Bitmaps > Modus > Duoton (8 Bit) …** und **Bitmaps > Modus > Duoton (16 Bit) …**

Setzt das Bild nach seiner Helligkeit in zwei Druckfarben auf weissem Papier um; die Farben überlagern sich wie im Druck. Farbe 1 trägt die Tiefen, Farbe 2 die Mitteltöne. Beide Menüeinträge öffnen denselben Dialog: Bei 8 Bit wird das Ergebnis auf 256 Stufen je Kanal gerundet, bei 16 Bit behält es die volle Tiefe.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Farbe 1 (Tiefen):** | Farbfeld (#000000, Schwarz) | Farbe der dunklen Töne |
| **Farbe 2:** | Farbfeld (#965f28, ein Braun) | Farbe der Mitteltöne |
| **Gewichtung Farbe 2:** | 0 bis 100 (50) | Höher = Farbe 2 wird kräftiger und reicht weiter ins Helle, Farbe 1 zieht sich in die tiefsten Töne zurück. Tiefer = mehr Farbe 1. |

## Anpassen und Korrektur {#fx-group-adjust}

**Effekte > Anpassen** und **Effekte > Korrektur** enthalten Farb- und Tonwertkorrekturen. Eine Kurzübersicht steht unter [Weitere Farbkorrekturen](08-bitmaps.md#dlg-color-corrections). Ohne Dialog wirken:

- **Kontrastverbesserung**: streckt die Helligkeiten für alle Kanäle gemeinsam auf den vollen Umfang; die Farben bleiben.
- **Sättigung reduzieren**: wandelt das Bild in Graustufen um.
- **Invertieren** (unter **Effekte > Korrektur**): macht ein Negativ.

**Tonkurve …** beschreibt der Abschnitt [Tonkurve](08-bitmaps.md#dlg-tone-curve).

### Lokaler Ausgleich {#fx-adjust-localequalize}

**Effekte > Anpassen > Lokaler Ausgleich …**

Gleicht die Helligkeit bereichsweise aus: TANGENTA teilt das Bild in Fenster der eingestellten Grösse, verteilt die Helligkeiten in jedem Fenster neu und blendet zwischen den Fenstern weich über. So gewinnen flaue Bildteile an Kontrast. Die Verstärkung ist begrenzt, damit Rauschen nicht hervortritt. Die Farben werden nur heller oder dunkler; durchsichtige Pixel bleiben unberührt.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Breite (Pixel):** | 4 bis 2000 Pixel (100) | Breite eines Fensters |
| **Höhe (Pixel):** | 4 bis 2000 Pixel (100) | Höhe eines Fensters |

Kleine Fenster wirken sehr örtlich; ein Fenster so gross wie das Bild gleicht das ganze Bild gemeinsam aus.

### Proben-/Zielabgleich {#fx-adjust-sampletarget}

**Effekte > Anpassen > Proben-/Zielabgleich …**

Korrigiert Farbstiche und Tonwerte über drei Farbpaare: Für Schatten, Mitteltöne und Glanzlichter nehmen Sie je eine **Probe** aus dem Bild und legen fest, welche Farbe sie im Ergebnis haben soll (**Ziel**). TANGENTA legt je Farbkanal eine Kurve durch die drei Paare. Dabei gilt je Kanal: Was dunkler als die Schattenprobe ist, bekommt den Wert des Schattenziels, was heller als die Glanzlichtprobe ist, den Wert des Glanzlichtziels.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Schatten:** Probe, Ziel | Farbfelder (#000000 und #000000) | Probe: Farbe einer dunklen Stelle im Bild; Ziel: die Farbe, die sie bekommen soll |
| **Mitteltöne:** Probe, Ziel | Farbfelder (#808080 und #808080) | dasselbe für einen mittleren Ton |
| **Glanzlichter:** Probe, Ziel | Farbfelder (#ffffff und #ffffff) | dasselbe für eine helle Stelle |
| **Pipette** (je Zeile) | Knopf | Pipette einschalten und in die Vorschau klicken: Die Farbe dort wird zur Probe. Bei den Mitteltönen setzt die Pipette das Ziel zugleich auf das neutrale Grau gleicher Helligkeit. |

> **Tipp:** Klicken Sie mit der Pipette der Mitteltöne auf eine Stelle, die grau sein sollte, etwa eine Mauer oder eine Strasse. Damit entfernen Sie einen Farbstich in einem Schritt.

### Helligkeit/Kontrast/Intensität {#fx-adjust-bci}

**Effekte > Anpassen > Helligkeit/Kontrast/Intensität …** (`Strg+B`)

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Helligkeit:** | −100 bis 100 (0) | verschiebt alle Tonwerte gleichmässig heller (+) oder dunkler (−) |
| **Kontrast:** | −100 bis 100 (0) | + spreizt die Töne um das mittlere Grau (Dunkles dunkler, Helles heller), − macht das Bild flauer |
| **Intensität:** | −100 bis 100 (0) | hellt die Mitteltöne auf (+) oder dunkelt sie ab (−); die Enden der Tonskala bleiben |

Beim Bearbeiten von Text formatiert `Strg+B` stattdessen fett.

### Farbbalance {#fx-adjust-colorbalance}

**Effekte > Anpassen > Farbbalance …** (`Strg+Umschalt+B`)

Verschiebt die Farben zwischen Gegenfarben, vor allem in den Mitteltönen; Schatten und Lichter ändern sich weniger. Damit gleichen Sie Farbstiche aus.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Cyan – Rot:** | −100 bis 100 (0) | + mehr Rot, − mehr Cyan |
| **Magenta – Grün:** | −100 bis 100 (0) | + mehr Grün, − mehr Magenta |
| **Gelb – Blau:** | −100 bis 100 (0) | + mehr Blau, − mehr Gelb |

Hat ein Foto einen Gelbstich, ziehen Sie **Gelb – Blau** etwas ins Plus.

### Gamma {#fx-adjust-gamma}

**Effekte > Anpassen > Gamma …**

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Gamma-Wert (×100):** | 10 bis 500 (100) | der Gammawert mal 100. 100 (= 1,0) lässt das Bild unverändert, höhere Werte hellen die Mitteltöne auf, tiefere dunkeln sie ab. Schwarz und Weiss bleiben. |

### Farbton/Sättigung/Helligkeit {#fx-adjust-hsl}

**Effekte > Anpassen > Farbton/Sättigung/Helligkeit …** (`Strg+Umschalt+U`)

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Farbton:** | −180 bis 180 (0) | dreht alle Farben im Farbkreis um so viele Grad; Grau bleibt grau. ±180 ergibt die Gegenfarben. |
| **Sättigung:** | −100 bis 100 (0) | − blasser, bei −100 ganz grau; + kräftiger |
| **Helligkeit:** | −100 bis 100 (0) | + Richtung Weiss, − Richtung Schwarz; ±100 ergibt ganz Weiss bzw. ganz Schwarz |

### Selektive Farbe {#fx-adjust-selectivecolor}

**Effekte > Anpassen > Selektive Farbe …**

Verändert nur einen Farbbereich, etwa die Rottöne, über die Anteile der Druckfarben Cyan, Magenta, Gelb und Schwarz. Die Regler gelten je Farbbereich: Wählen Sie oben den Bereich, stellen Sie die Regler ein und wechseln Sie dann zum nächsten. Alle Bereiche wirken zusammen. Ein Pixel zählt umso stärker zu einem Farbbereich, je deutlicher es diesen Farbton zeigt; Weisstöne sind die hellen, Schwarztöne die dunklen und Neutraltöne die mittleren, wenig farbigen Pixel.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Farbbereich:** | Rottöne, Gelbtöne, Grüntöne, Cyantöne, Blautöne, Magentatöne, Weisstöne, Neutraltöne, Schwarztöne (Rottöne) | welcher Bereich bearbeitet wird; die Regler zeigen seine Werte |
| **Cyan (%):** | −100 bis 100 (0) | + mehr Cyan (weniger Rot), − weniger Cyan |
| **Magenta (%):** | −100 bis 100 (0) | + mehr Magenta (weniger Grün), − weniger Magenta |
| **Gelb (%):** | −100 bis 100 (0) | + mehr Gelb (weniger Blau), − weniger Gelb |
| **Schwarz (%):** | −100 bis 100 (0) | + dunkler, − heller; wirkt auf alle drei Farbkanäle |
| **Methode:** | Relativ, Absolut (Relativ) | Relativ: Die Änderung richtet sich nach der vorhandenen Farbmenge. Absolut: Die Änderung ist eine feste Menge. |

### Farben ersetzen {#fx-adjust-replacecolors}

**Effekte > Anpassen > Farben ersetzen …**

Ersetzt eine Farbe samt ähnlichen Farben durch eine andere. Schattierungen bleiben erhalten: TANGENTA verschiebt Farbton, Sättigung und Helligkeit der getroffenen Pixel um den Unterschied zwischen alter und neuer Farbe. Ist die alte Farbe ein Grau, bekommen die Pixel den Farbton der neuen Farbe.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Alte Farbe:** | Farbfeld (#ff0000, Rot) mit Knopf **Pipette** | die Farbe, die ersetzt wird; mit der Pipette klicken Sie sie in der Vorschau an |
| **Neue Farbe:** | Farbfeld (#0000ff, Blau) | die Farbe, die an ihre Stelle tritt |
| **Bereich:** | 0 bis 100 (30) | wie ähnlich eine Farbe der alten sein muss, um mitersetzt zu werden. In der inneren Hälfte des Bereichs wird voll ersetzt, nach aussen läuft es weich aus; 0 = nur genau diese Farbe. |
| **Farbton:** | −180 bis 180 (0) | dreht den Farbton der ersetzten Pixel zusätzlich (Grad) |
| **Sättigung:** | −100 bis 100 (0) | macht die ersetzten Pixel zusätzlich blasser (−) oder kräftiger (+) |
| **Helligkeit:** | −100 bis 100 (0) | macht die ersetzten Pixel zusätzlich dunkler (−) oder heller (+) |

### Kanalmixer {#fx-adjust-channelmixer}

**Effekte > Anpassen > Kanalmixer …**

Setzt jeden Farbkanal des Ergebnisses neu aus Anteilen der drei Eingangskanäle zusammen. Wählen Sie oben den **Ausgabekanal** und stellen Sie seine Mischung ein; jeder Ausgabekanal behält seine eigenen Werte. Der Ausgabekanal ergibt sich aus Rot × Anteil Rot + Grün × Anteil Grün + Blau × Anteil Blau + Konstante, geteilt durch 100.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Ausgabekanal:** | Rot, Grün, Blau (Rot) | welcher Kanal des Ergebnisses eingestellt wird |
| **Rot (%):** | −200 bis 200 (100 beim Ausgabekanal Rot, sonst 0) | Anteil des roten Eingangskanals |
| **Grün (%):** | −200 bis 200 (100 beim Ausgabekanal Grün, sonst 0) | Anteil des grünen Eingangskanals |
| **Blau (%):** | −200 bis 200 (100 beim Ausgabekanal Blau, sonst 0) | Anteil des blauen Eingangskanals |
| **Konstante (%):** | −100 bis 100 (0) | hebt (+) oder senkt (−) den Ausgabekanal um einen festen Anteil des vollen Werts |

> **Tipp:** Für ein Graustufenbild stellen Sie bei allen drei Ausgabekanälen dieselbe Mischung ein, zum Beispiel Rot 30, Grün 59, Blau 11. So gewichtet auch **Sättigung reduzieren**.

### Abstufen {#fx-correction-posterize}

**Effekte > Korrektur > Abstufen …**

Verringert die Zahl der Tonstufen; Verläufe werden zu Stufen.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Stufen:** | 2 bis 32 (4) | Anzahl der Tonstufen je Farbkanal; weniger Stufen = gröbere Flächen |

Ähnlich wirkt **Bitmaps > Künstlerische Striche > Posterisieren …** (Vorgabe 6 Stufen).

## 3D-Effekte {#fx-group-3d}

**Bitmaps > 3D-Effekte** verformt das Bild, als läge es im Raum oder auf einer gewölbten Fläche. Das Ergebnis behält die Grösse des Bildes.

### 3D-Drehung {#fx-3d-rotate}

**Bitmaps > 3D-Effekte > 3D-Drehung …**

Dreht das Bild wie eine Karte im Raum, mit perspektivischer Verkürzung. Das gedrehte Bild wird in das bisherige Format eingepasst; die übrigen Stellen werden durchsichtig.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Senkrecht (Grad):** | −75 bis 75 (20) | kippt das Bild um die waagrechte Achse |
| **Waagrecht (Grad):** | −75 bis 75 (20) | dreht das Bild um die senkrechte Achse |

### Perspektive {#fx-3d-perspective}

**Bitmaps > 3D-Effekte > Perspektive …**

Verkürzt eine Kante des Bildes, sodass es schräg in die Tiefe zu laufen scheint. Das verzerrte Bild wird in das bisherige Format eingepasst; die übrigen Stellen werden durchsichtig.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Waagrecht (%):** | −100 bis 100 (40) | + verkürzt die rechte Kante, − die linke |
| **Senkrecht (%):** | −100 bis 100 (0) | + verkürzt die obere Kante, − die untere |

Bei 100 ist die verkürzte Kante nur noch ein Zehntel so lang wie die gegenüberliegende.

### Sphäre {#fx-3d-sphere}

**Bitmaps > 3D-Effekte > Sphäre …**

Wölbt die Bildmitte wie eine Kugel nach vorn: In einem Kreis um die Bildmitte, dessen Durchmesser der kürzeren Bildseite entspricht, wird die Mitte vergrössert und der Rand gestaucht. Ausserhalb des Kreises bleibt das Bild unverändert.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Stärke:** | 0 bis 100 (60) | 0 = keine Wölbung, 100 = volle Kugel |

### Zylinder {#fx-3d-cylinder}

**Bitmaps > 3D-Effekte > Zylinder …**

Wölbt das Bild in einer Richtung, als wäre es um einen Zylinder gelegt.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Modus:** | Waagrecht, Senkrecht (Waagrecht) | Waagrecht: Das Bild wölbt sich über die Breite (Achse senkrecht). Senkrecht: Es wölbt sich über die Höhe (Achse waagrecht). |
| **Prozent:** | −100 bis 100 (40) | + nach aussen: Mitte vergrössert, Ränder gestaucht; − nach innen: Mitte gestaucht; 0 = unverändert |

### Seite aufrollen {#fx-3d-pagecurl}

**Bitmaps > 3D-Effekte > Seite aufrollen …**

Rollt eine Ecke des Bildes ein wie ein Blatt Papier. Die Rolle ist schattiert und wirft einen Schatten auf das Bild; unter der eingerollten Ecke erscheint der Hintergrund.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Ecke:** | vier Knöpfe: oben links, oben rechts, unten rechts, unten links (unten rechts) | welche Ecke sich einrollt |
| **Richtung:** | Senkrecht, Waagrecht (Senkrecht) | Senkrecht: Die Ecke rollt nach oben bzw. unten. Waagrecht: Sie rollt seitwärts. |
| **Papier:** | Undurchsichtig, Durchsichtig (Undurchsichtig) | Undurchsichtig: Die Rückseite zeigt die Rollenfarbe. Durchsichtig: Das Bild scheint spiegelverkehrt durch, aufgehellt mit der Rollenfarbe. |
| **Rollenfarbe:** | Farbfeld (#ffffff, Weiss) | Farbe der Papierrückseite |
| **Hintergrundfarbe:** | Farbfeld (#ffffff, Weiss) und Schalter **Durchsichtig** (aus) | was unter der eingerollten Ecke sichtbar wird; mit **Durchsichtig** bleibt die Stelle durchsichtig |
| **Breite (%):** | 1 bis 100 (50) | wie weit der eingerollte Bereich in die Bildbreite reicht |
| **Höhe (%):** | 1 bis 100 (50) | wie weit der eingerollte Bereich in die Bildhöhe reicht |

### Relief {#fx-3d-emboss}

**Bitmaps > 3D-Effekte > Relief …**

Lässt das Bild wie geprägt erscheinen: Helligkeitsunterschiede werden zu Kanten mit einer hellen und einer dunklen Seite. Auch die Ränder deckender Flächen bekommen eine Kante; durchsichtige Stellen bleiben durchsichtig.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Andere Farbe:** | Farbfeld (#c8a03c, ein Goldton) | Grundfarbe des Reliefs, wenn **Farbe** auf 3 steht |
| **Tiefe:** | 1 bis 100 (20) | wie stark die Kanten hervortreten |
| **Richtung (Grad):** | 0 bis 359 (135) | Richtung des Reliefs: bestimmt, welche Seite einer Kante hell und welche dunkel wird |
| **Farbe (0 Original, 1 Grau, 2 Schwarz, 3 andere):** | 0 bis 3 (0) | Grundfarbe: 0 = Farben des Bildes, 1 = Mittelgrau, 2 = Schwarz, 3 = **Andere Farbe** |

### Ein-/Ausbuchten {#fx-3d-pinch}

**Bitmaps > 3D-Effekte > Ein-/Ausbuchten …**

Wölbt die Bildmitte nach aussen oder zieht sie nach innen. Der Effekt wirkt in einem Kreis um die Bildmitte, dessen Durchmesser der kürzeren Bildseite entspricht; ausserhalb bleibt das Bild unverändert.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Stärke (− ein, + aus):** | −100 bis 100 (50) | + wölbt die Mitte nach aussen (vergrössert), − zieht sie nach innen (verkleinert) |

## Künstlerische Striche {#fx-group-art}

**Bitmaps > Künstlerische Striche** setzt das Bild in eine Zeichnung oder Malerei um. Wie **Skizzenblock**, **Kohle**, **Wasserfarben** und **Impressionismus** vorgehen, beschreibt das Kapitel [Bitmaps](08-bitmaps.md#dlg-bitmap-effects) im Abschnitt «Zeichnen und Malen wie von Hand». Diese Effekte rechnen länger; unter der Vorschau läuft dabei ein Fortschrittsbalken. Am Ende des Menüs steht **Mit KI zeichnen lassen …**, siehe [Mit KI zeichnen lassen](08-bitmaps.md#dlg-ai-art).

**Zeichenmodelle:** Bei **Skizzenblock**, **Kohle** und **Wasserfarben** zeigt der Dialog oben einen Hinweis mit dem Knopf **Zeichenmodelle herunterladen**, wenn die Modelle «Informative Drawings» (Linien wie von Hand) oder das Tiefenmodell «Depth Anything V2» (was vorne liegt und was in der Ferne) fehlen. Der Hinweis nennt Grösse, Herkunft und Speicherort. Die Modelle werden einmalig geladen und geprüft; danach verschwindet der Hinweis, und die Vorschau zeigt die Linien der Modelle. Ohne Modelle rechnet TANGENTA die Linien selbst. Der Hinweis erscheint nur, wenn ONNX Runtime vorhanden ist.

### Posterisieren {#fx-art-posterize}

**Bitmaps > Künstlerische Striche > Posterisieren …**

Verringert die Zahl der Farbstufen und macht das Bild plakativ und flächig. Durchsichtige Stellen bleiben durchsichtig.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Stufen:** | 2 bis 32 (6) | Anzahl der Stufen je Farbkanal; weniger Stufen = grössere, einheitliche Farbflächen |

### Kohle {#fx-art-charcoal}

**Bitmaps > Künstlerische Striche > Kohle …**

Zeichnet das Bild als Kohlezeichnung auf hellem Papier: wenige Tonstufen in breiten Zügen, kräftige Umrisse, Papierkorn. Durchsichtige Stellen bleiben durchsichtig. Zu den Zeichenmodellen siehe oben.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Grösse:** | 1 bis 20 Pixel (3) | Breite der Kohle: Umrisse, breite Züge und Korn werden gröber |
| **Kante:** | 0 bis 100 (50) | Kraft der Umrisse |
| **Details (sparsam – viel):** | 0 bis 100 (40) | links nur die grossen Formen, rechts jede Einzelheit |
| **Lockerheit (sauber – gestisch):** | 0 bis 100 (65) | links saubere Umrisse, rechts lockere, gestische Züge |
| **Kohle auf Flächen:** | 0 bis 100 (60) | wie viel Kohle die Flächen bekommen (Züge mit der Seite der Kohle) |
| **Verwischen:** | 0 bis 100 (50) | mit dem Finger in Zugrichtung verrieben; 0 = nicht verwischt |
| **Lichter herausradieren:** | 0 bis 100 (50) | helle, mit dem Radierer herausgehobene Züge in den Lichtern; 0 = keine |
| **Papierstruktur:** | 0 bis 100 (50) | Stärke des Papierkorns; die Kohle haftet nur auf den Erhebungen |
| **Handwinkel (Grad):** | −90 bis 90 (−55) | Grundrichtung der Züge, wie die Hand sie führt; an klaren Formen folgen sie teilweise der Form |
| **Offener Rand:** | 0 bis 100 (0) | die Zeichnung läuft zum Bildrand hin unregelmässig ins Papier aus; 0 = bis zum Rand gezeichnet |

### Impressionismus {#fx-art-impressionism}

**Bitmaps > Künstlerische Striche > Impressionismus …**

Malt das Bild mit Pinselstrichen in der Handschrift eines Malers neu. Die Auswahl **Stil** steht oben im Dialog. Bei **Monet** malt TANGENTA das vorbereitete Bild zusätzlich per Stiltransfer mit der Malstruktur von Monets «Impression, soleil levant»; dafür braucht es die mitgelieferten Stiltransfer-Modelle und ONNX Runtime, sonst bleibt **Malstruktur des Vorbilds** ohne Wirkung. Der Effekt kann an einem Foto eine Weile rechnen.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Stil:** | Ohne Vorbild; Monet – Impression, Licht und Dunst; Renoir – weich und warm; Pissarro – dichte, gekreuzte Striche; Sisley – licht und kühl; Van Gogh – geschwungene Pinselzüge; Seurat – Punkte reiner Farbe; Cézanne – Farbflächen und Konturen (Monet) | Malweise: Strichlänge, Strichrichtung, Farbklang, Schatten, Konturen und Leinwand nach dem Vorbild |
| **Strichgrösse (Pixel):** | 3 bis 100 Pixel (16) | Grösse der Pinselstriche |
| **Färbung:** | 0 bis 100 (30) | wie farbig und gebrochen die Striche werden |
| **Helligkeit:** | −100 bis 100 (0) | heller oder dunkler |
| **Auflösung (detailliert – locker):** | 0 bis 100 (40) | links bleiben die Formen lesbar mit feinen Strichen, rechts lösen sich die Einzelheiten in grösseren Zügen und Dunst auf |
| **Strichlänge (kurz – lang):** | 0 bis 100 (50) | 50 = wie der gewählte Stil, links kürzer, rechts länger; bei Seurat (Punkte) ohne Wirkung |
| **Farbige Schatten:** | 0 bis 100 (50) | Schatten in Richtung Blau-Violett; 50 = wie der Stil. Ohne Wirkung bei «Ohne Vorbild» und Monet. |
| **Leinwand sichtbar:** | 0 bis 100 (0) | helle Leinwand scheint zwischen den Strichen durch (zusätzlich zum Stil) |
| **Konturen:** | 0 bis 100 (0) | dunkle Konturen zusätzlich zum Stil; ohne Wirkung bei Monet |
| **Malstruktur des Vorbilds:** | 0 bis 100 (80) | nur bei Monet: wie stark der Stiltransfer wirkt; 0 = aus |
| **Farben (Foto – Vorbild):** | 0 bis 100 (0) | nur bei Monet: links bleiben die Farben des Fotos, rechts übernimmt das Bild Monets Farbklang |

### Wasserfarben {#fx-art-watercolor}

**Bitmaps > Künstlerische Striche > Wasserfarben …**

Malt das Bild als Aquarell: Lasuren von hell nach dunkel, verlaufene Ränder, Körnung im Papier, auf Wunsch mit Bleistift-Vorzeichnung. Weisses Papier scheint durch. Zu den Zeichenmodellen siehe oben.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Pinselgrösse:** | 1 bis 50 Pixel (5) | Grösse der Lasuren |
| **Körnung:** | 0 bis 100 (50) | Farbe sammelt sich in den Poren des Papiers |
| **Wassermenge:** | 0 bis 100 (50) | wie weit die Farbe verläuft und wie kräftig sich die Ränder der Lasuren abzeichnen |
| **Helligkeit:** | −100 bis 100 (0) | heller oder dunkler |
| **Auflösung (detailliert – locker):** | 0 bis 100 (40) | links mehr und feinere Lasuren, rechts grössere, lockere Flächen |
| **Details (sparsam – viel):** | 0 bis 100 (50) | links ruhige Farbflächen statt Kleinkram, rechts jede Einzelheit |
| **Bleistift-Vorzeichnung:** | 0 bis 100 (30) | leichte Bleistiftlinien, die durch die Lasuren scheinen; 0 = keine |
| **Lichter aussparen:** | 0 bis 100 (30) | sehr helle Stellen bleiben weisses Papier |
| **Farbkraft:** | 0 bis 100 (50) | 50 = Farben wie im Bild, links blasser, rechts kräftiger |
| **Offener Rand:** | 0 bis 100 (0) | das Aquarell läuft zum Bildrand hin ins Papier aus; 0 = bis zum Rand gemalt |

### Papierschnitzel {#fx-art-scraperboard}

**Bitmaps > Künstlerische Striche > Papierschnitzel …**

Setzt das Bild aus hellen, schräg verlaufenden Linien auf Schwarz zusammen, wie bei einem Schabkarton: Je heller eine Stelle, desto breiter die Linien. Durchsichtige Stellen bleiben durchsichtig.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Dichte:** | 1 bis 100 (50) | Abstand der Linien; höher = engere Linien |
| **Strichbreite:** | 1 bis 100 (50) | wie breit die Linien in hellen Bereichen werden |
| **Farbig (1/0):** | 0 bis 1 (0) | 0 = weisse Linien, 1 = Linien in den Farben des Bildes |

### Wellenpapier {#fx-art-wavypaper}

**Bitmaps > Künstlerische Striche > Wellenpapier …**

Bringt das Bild auf gewelltes Papier mit Faserstruktur: Unregelmässige Wellen verschieben und schattieren das Bild leicht, helle und dunkle Fasern nehmen die Farbe unterschiedlich an. Die Wellenlänge richtet sich nach der Bildgrösse.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Pinseldruck:** | 0 bis 100 (50) | Stärke der Wellen und der Papierstruktur |
| **Farbig (1/0):** | 0 bis 1 (1) | 1 = Farben des Bildes, 0 = Graustufen |

### Skizzenblock {#fx-art-sketch}

**Bitmaps > Künstlerische Striche > Skizzenblock …**

Zeichnet das Bild als Bleistiftskizze auf Papier: Umrisse mit wechselndem Druck, Schraffur in Strichgruppen, leicht verriebener Graphit, viel weisses Papier im Licht. Durchsichtige Stellen bleiben durchsichtig. Zu den Zeichenmodellen siehe oben.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Strichbreite (Pixel):** | 1 bis 20 Pixel (3) | Breite des Stifts; bestimmt auch Breite und Abstand der Schraffurstriche |
| **Details (sparsam – viel):** | 0 bis 100 (50) | links eine schnelle Skizze der grossen Formen, rechts jede Einzelheit |
| **Linien:** | 0 bis 100 (70) | Stärke der Umrisse; 0 = keine Umrisse |
| **Lockerheit (sauber – skizziert):** | 0 bis 100 (40) | links saubere, durchgezogene Linien, rechts lockere Skizzenstriche mit kleinen Lücken |
| **Schraffur:** | 0 bis 100 (60) | Ton durch Schraffur; 0 = nur Linien |
| **Schraffurabstand (eng – weit):** | 0 bis 100 (50) | Abstand der Schraffurstriche |
| **Richtung (Form – Hand):** | 0 bis 100 (25) | links folgt die Schraffur stärker der Form, rechts verläuft sie immer im Handwinkel |
| **Handwinkel (Grad):** | −90 bis 90 (−50) | Richtung der Schraffur aus der Hand |
| **Kreuzschraffur:** | 0 bis 100 (50) | zusätzliche, quer gelegte Schraffur in den Schatten; 0 = keine |
| **Lichter freilassen:** | 0 bis 100 (50) | wie viel Helles weisses Papier bleibt |
| **Bleistift (H – 6B):** | 0 bis 100 (50) | Härte des Bleistifts: links H (hell und fein), rechts 6B (weich und dunkel) |
| **Papierstruktur:** | 0 bis 100 (50) | Stärke der Papierstruktur; in den Tälern des Papiers bleibt Weiss |
| **Offener Rand:** | 0 bis 100 (0) | die Zeichnung läuft zum Bildrand hin unregelmässig ins Papier aus; 0 = bis zum Rand gezeichnet |

### Ölfarbe {#fx-art-oilpaint}

**Bitmaps > Künstlerische Striche > Ölfarbe …**

Fasst benachbarte Pixel zu Farbflecken zusammen wie Pinselstriche in Öl: Jedes Pixel bekommt die mittlere Farbe der häufigsten Helligkeitsstufe in seiner Umgebung.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Pinselgrösse:** | 1 bis 8 (3) | Radius der Umgebung in Pixeln des gerasterten Bildes (wird bei Live-Effekten nicht umgerechnet); grösser = gröbere Flecken |
| **Farbstufen:** | 2 bis 64 (20) | in wie viele Helligkeitsstufen die Umgebung eingeteilt wird; weniger = grössere, ruhigere Flächen |

## Unschärfe {#fx-group-blur}

### Glätten {#fx-blur-smooth}

**Bitmaps > Unschärfe > Glätten …**

Glättet das Bild mit einem kleinen Mittelwertfilter (3 × 3 Pixel), je nach Stärke mehrmals hintereinander.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Stärke:** | 1 bis 100 (40) | Anzahl der Durchgänge: unter 40 einer, ab 40 zwei, ab 60 drei, ab 80 vier, bei 100 fünf. Werte innerhalb einer Stufe wirken gleich. |

### Weichzeichnen {#fx-blur-soften}

**Bitmaps > Unschärfe > Weichzeichnen …**

Mischt dem Bild eine leicht weichgezeichnete Fassung bei. Die Deckkraft bleibt die des Originals, nur die Farben werden weicher.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Prozent:** | 1 bis 100 (50) | wie stark die weiche Fassung beigemischt wird |

Auch bei 100 bleibt die Wirkung sanft. Für eine deutliche Unschärfe nehmen Sie die **Gausssche Unschärfe**.

### Gausssche Unschärfe {#fx-blur-gaussian}

**Bitmaps > Unschärfe > Gausssche Unschärfe …**

Zeichnet das Bild gleichmässig weich. Bei Live-Effekten wächst der gerasterte Bereich mit, damit der weiche Rand nicht abgeschnitten wird.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Radius (Pixel):** | 1 bis 200 Pixel (10) | Stärke der Unschärfe; sie läuft etwa 1,5-mal so weit aus wie der Radius |

Für leichtes Weichzeichnen genügen 2 bis 5 Pixel; grosse Werte verwischen das Motiv stark.

### Bewegungsunschärfe {#fx-blur-motion}

**Bitmaps > Unschärfe > Bewegungsunschärfe …**

Verwischt das Bild in einer Richtung, als hätte sich Motiv oder Kamera bewegt.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Abstand (Pixel):** | 1 bis 200 Pixel (20) | Länge der Verwischung |
| **Richtung (Grad):** | 0 bis 359 (0) | 0 = waagrecht, 90 = senkrecht. Die Verwischung reicht nach beiden Seiten gleich weit; 0 und 180 wirken darum gleich. |

### Kreisförmige Unschärfe {#fx-blur-radial}

**Bitmaps > Unschärfe > Kreisförmige Unschärfe …**

Verwischt das Bild in einer Drehung um die Bildmitte; je weiter aussen, desto stärker.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Stärke:** | 1 bis 100 (20) | Drehwinkel der Verwischung; 100 entspricht 30 Grad |

### Zoom-Unschärfe {#fx-blur-zoom}

**Bitmaps > Unschärfe > Zoom-Unschärfe …**

Verwischt das Bild strahlenförmig zur Bildmitte hin; die Mitte bleibt scharf, nach aussen nimmt die Unschärfe zu.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Stärke:** | 1 bis 100 (30) | Länge der Verwischung; bei 100 reicht sie ein Viertel des Wegs zur Bildmitte |

## Farbtransformation {#fx-group-color}

### Solarisation {#fx-color-solarize}

**Bitmaps > Farbtransformation > Solarisation …**

Kehrt in jedem Farbkanal die Werte oberhalb der Stufe um (wie ein Negativ); die Werte darunter bleiben.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Stufe:** | 0 bis 255 (128) | ab welchem Wert umgekehrt wird; 255 = keine Änderung, 0 = fast vollständiges Negativ |

### Psychedelisch {#fx-color-psychedelic}

**Bitmaps > Farbtransformation > Psychedelisch …**

Verdreifacht die Farbwerte und lässt sie überlaufen: Verläufe werden zu grellen, mehrfach wiederholten Farbbändern.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Stufe:** | 0 bis 255 (60) | verschiebt die Farbbänder; andere Werte ergeben andere Farben |

### Farbraster {#fx-color-halftone}

**Bitmaps > Farbtransformation > Farbraster …**

Setzt das Bild in ein Raster aus schwarzen Punkten auf Weiss um: Je dunkler eine Stelle, desto grösser der Punkt. Die Farben gehen dabei verloren. Durchsichtige Stellen bleiben durchsichtig, halbdurchsichtige behalten ihre Deckkraft.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Rasterweite (Pixel):** | 2 bis 100 Pixel (8) | Abstand der Rasterpunkte; grösser = gröberes Raster |

## Kontur {#fx-group-contour}

Die Effekte unter **Bitmaps > Kontur** liefern ein deckendes Graustufenbild; Farben und Durchsichtigkeit des Originals gehen verloren.

### Kanten suchen {#fx-contour-findedges}

**Bitmaps > Kontur > Kanten suchen …**

Zeichnet die Kanten des Bildes dunkel auf Weiss.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Stärke:** | 1 bis 100 (50) | höher = dunklere Kanten, auch schwache Kanten werden sichtbar |

### Kanten erkennen {#fx-contour-detectedges}

**Bitmaps > Kontur > Kanten erkennen …**

Zeichnet die Kanten des Bildes hell auf Schwarz.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Stärke:** | 1 bis 100 (50) | höher = hellere Kanten, auch schwache Kanten werden sichtbar |

### Kontur verfolgen {#fx-contour-trace}

**Bitmaps > Kontur > Kontur verfolgen …**

Zieht dünne schwarze Linien auf Weiss überall dort, wo die Helligkeit die Schwelle über- oder unterschreitet.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Schwelle:** | 0 bis 255 (128) | Helligkeit, an deren Grenze die Linien entstehen |

## Kreativ {#fx-group-creative}

### Gewebe {#fx-creative-fabric}

**Bitmaps > Kreativ > Gewebe …**

Webt das Bild als Leinwandbindung: Die Fäden laufen abwechselnd über und unter den Querfäden und nehmen die Farben des Bildes an.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Grösse (Pixel):** | 3 bis 200 Pixel (16) | Breite eines Fadens |
| **Komplexität:** | 0 bis 100 (50) | mehr Garne je Faden (bis vier), stärker verdrillt und unregelmässiger |
| **Helligkeit:** | −100 bis 100 (0) | heller oder dunkler |
| **Drehung (Grad):** | −90 bis 90 (0) | dreht die Fadenrichtung |

### Glasblock {#fx-creative-glassblock}

**Bitmaps > Kreativ > Glasblock …**

Zeigt das Bild durch Glasbausteine: Jeder Block vergrössert seinen Ausschnitt leicht und verzerrt ihn mit feinen Wellen; dunkle Fugen und Fasen mit heller und dunkler Seite trennen die Blöcke.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Blockbreite (Pixel):** | 4 bis 2000 Pixel (60) | Breite eines Blocks |
| **Blockhöhe (Pixel):** | 4 bis 2000 Pixel (60) | Höhe eines Blocks |

### Rahmen {#fx-creative-frame}

**Bitmaps > Kreativ > Rahmen …**

Legt einen Zierrand um das Bild. Die Vorlagen werden berechnet und skalieren mit dem Bild; das Ergebnis hängt nicht von der Auflösung ab.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Rahmenvorlage:** | Gerissenes Papier, Pinselstrich, Weicher Rand, Briefmarke, Spritzer, Welle, Oval, Zackenschere (Gerissenes Papier) | Form des Randes; die Liste zeigt zu jeder Vorlage ein Vorschaubild |
| **Modus:** | Maske (Rand durchsichtig), Farbrand (Maske) | Maske: Der Rand wird durchsichtig. Farbrand: Der Rand wird in der Rahmenfarbe über das Bild gemalt; die Deckkraft des Bildes bleibt. |
| **Rahmenfarbe:** | Farbfeld (#ffffff, Weiss) | Farbe des Randes, nur im Modus **Farbrand** |
| **Randbreite (%):** | 1 bis 50 (12) | Breite des Randes in Prozent der kürzeren Bildseite |
| **Deckkraft (%):** | 0 bis 100 (100) | wie stark der Rand wirkt; unter 100 bleibt das Bild im Rand teilweise sichtbar |
| **Weichheit (%):** | 0 bis 100 (10) | Weichheit des Übergangs zwischen Bild und Rand |
| **Skalierung (%):** | 10 bis 300 (100) | Grösse des Rahmens im Verhältnis zum Bild; was ausserhalb eines verkleinerten Rahmens liegt, gehört zum Rand |
| **Drehung (Grad):** | −180 bis 180 (0) | dreht den Rahmen um die Bildmitte |
| **Variation:** | 1 bis 100 (1) | andere Zufallsform bei **Gerissenes Papier**, **Pinselstrich** und **Spritzer** |

[Video: Foto mit ausgefranstem Rahmen und roter Einfärbung – Rahmen-Effekt und Multiplizieren](https://www.youtube.com/watch?v=ErBpKuSLqDo)

### Rauchglas {#fx-creative-smokedglass}

**Bitmaps > Kreativ > Rauchglas …**

Zeigt das Bild wie hinter getöntem, mattiertem Glas: Die Glasfarbe filtert und verschleiert, die Mattierung streut und verwischt; dazu kommen eine feine Körnung und ein schwacher Lichtschimmer oben links.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Farbe:** | Farbfeld (#202020, dunkles Grau) | Farbe des Glases |
| **Färbung (%):** | 0 bis 100 (50) | wie stark das Glas tönt; 0 = keine Tönung |
| **Unschärfe (%):** | 0 bis 100 (20) | Stärke der Mattierung; sie richtet sich nach der Bildgrösse (bei 100 rund 2 % der längeren Seite). 0 = klares Glas |

### Kristallisieren {#fx-creative-crystallize}

**Bitmaps > Kreativ > Kristallisieren …**

Zerlegt das Bild in unregelmässige, vieleckige Zellen; jede Zelle bekommt die Farbe an ihrem Zellkern.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Zellgrösse (Pixel):** | 2 bis 200 Pixel (16) | ungefähre Grösse einer Zelle |

### Mosaik {#fx-creative-mosaic}

**Bitmaps > Kreativ > Mosaik …**

Setzt das Bild aus quadratischen Steinen in ihrer Durchschnittsfarbe zusammen, getrennt durch helle Fugen.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Steingrösse (Pixel):** | 2 bis 200 Pixel (12) | Kantenlänge eines Steins |

### Vignette {#fx-creative-vignette}

**Bitmaps > Kreativ > Vignette …**

Lässt den Rand des Bildes zur gewählten Farbe hin verlaufen; die Mitte bleibt unberührt. Die Form folgt dem Seitenverhältnis des Bildes.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Farbe:** | Farbfeld (#000000, Schwarz) | Farbe, zu der der Rand hin verläuft |
| **Stärke (%):** | 0 bis 100 (60) | Deckung der Farbe in den Ecken; 100 = Ecken ganz in der Farbe |
| **Innenbereich (%):** | 5 bis 100 (50) | Grösse der unberührten Mitte; grösser = die Vignette beginnt weiter aussen |

## Verzerren {#fx-group-distort}

### Verpixeln {#fx-distort-pixelate}

**Bitmaps > Verzerren > Verpixeln …**

Setzt das Bild aus groben, quadratischen Blöcken zusammen; jeder Block bekommt die Durchschnittsfarbe seiner Pixel.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Pixelgrösse:** | 1 bis 200 Pixel (10) | Kantenlänge eines Blocks |

### Welle {#fx-distort-ripple}

**Bitmaps > Verzerren > Welle …**

Verschiebt das Bild in Wellen, waagrecht und senkrecht zugleich.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Amplitude (Pixel):** | 0 bis 200 Pixel (8) | wie weit die Pixel ausschlagen |
| **Periode (Pixel):** | 2 bis 1000 Pixel (60) | Wellenlänge |

### Strudel {#fx-distort-swirl}

**Bitmaps > Verzerren > Strudel …**

Dreht das Bild in der Mitte am stärksten; zu den Ecken hin nimmt die Drehung bis auf null ab.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Ganze Umdrehungen:** | −10 bis 10 (0) | volle Drehungen zu je 360 Grad |
| **Zusätzliche Grad:** | −359 bis 359 (120) | Winkel, der dazukommt |

Der Drehwinkel in der Mitte ist Umdrehungen × 360 + Grad; negative Werte drehen in die andere Richtung.

### Wind {#fx-distort-wind}

**Bitmaps > Verzerren > Wind …**

Zieht von den Pixeln Schlieren nach rechts, wie vom Wind verweht; helle Pixel ziehen längere Schlieren als dunkle.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Stärke:** | 1 bis 200 Pixel (30) | grösste Länge der Schlieren |

### Kacheln {#fx-distort-tiles}

**Bitmaps > Verzerren > Kacheln …**

Zerschneidet das Bild in gleich grosse Kacheln und verschiebt sie zufällig gegeneinander; was dabei frei wird, ist weiss.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Kacheln je Zeile:** | 1 bis 100 (8) | Anzahl der Kacheln nebeneinander; übereinander sind es gleich viele |
| **Versatz (%):** | 0 bis 100 (20) | wie weit die Kacheln zufällig verschoben werden; 0 = nicht verschoben |

### Streuen {#fx-distort-diffuse}

**Bitmaps > Verzerren > Streuen …**

Ersetzt jedes Pixel durch ein zufälliges Pixel aus seiner Umgebung; Flächen werden körnig, Kanten ausgefranst.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Abstand (Pixel):** | 1 bis 50 Pixel (4) | wie weit das Ersatzpixel höchstens entfernt liegt |

## Rauschen {#fx-group-noise}

### Rauschen hinzufügen {#fx-noise-add}

**Bitmaps > Rauschen > Rauschen hinzufügen …**

Legt zufälliges Korn über das Bild. Durchsichtige Stellen bleiben frei.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Stärke (%):** | 0 bis 100 (25) | wie weit die Farbwerte zufällig abweichen; 0 = kein Rauschen |
| **Einfarbig (1/0):** | 0 bis 1 (0) | 1 = gleiche Abweichung in allen Kanälen (graues Korn), 0 = jeder Kanal für sich (farbiges Rauschen) |

### Rauschen entfernen {#fx-noise-median}

**Bitmaps > Rauschen > Rauschen entfernen …**

Ersetzt jeden Farbwert durch den mittleren Wert (Median) seiner Umgebung. Einzelne Ausreisser wie Staub oder Störpixel verschwinden.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Radius (Pixel):** | 1 bis 10 (2) | Grösse der Umgebung: 1 = 3 × 3 Pixel, 2 = 5 × 5 Pixel usw. Der Wert gilt in Pixeln des gerasterten Bildes und wird bei Live-Effekten nicht umgerechnet. |

Für einzelne Störpixel genügen 1 oder 2; grössere Werte glätten auch feine Einzelheiten weg.

## Schärfe {#fx-group-sharpen}

### Schärfen {#fx-sharpen-sharpen}

**Bitmaps > Schärfe > Schärfen …**

Verstärkt die Kanten des Bildes. Der Effekt entspricht **Unscharf maskieren** mit doppelter Stärke als Prozentwert, Radius 1,5 Pixel und Schwelle 0.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Stärke:** | 1 bis 100 (40) | wie stark die Kanten verstärkt werden; 40 entspricht 80 % beim Unscharf maskieren |

### Unscharf maskieren {#fx-sharpen-unsharp}

**Bitmaps > Schärfe > Unscharf maskieren …**

Schärft, indem der Unterschied zwischen dem Bild und einer weichgezeichneten Fassung verstärkt wird. Mit den drei Reglern lässt sich das Schärfen genauer steuern als mit **Schärfen**.

| Feld | Bereich (Vorgabe) | Wirkung |
|---|---|---|
| **Prozent:** | 1 bis 500 (100) | Stärke; bei 100 wird der Unterschied einmal dazugerechnet |
| **Radius (Pixel):** | 1 bis 50 Pixel (2) | Radius der Weichzeichnung für den Vergleich; klein = feine Kanten, gross = breitere Kontrastsäume |
| **Schwelle:** | 0 bis 255 (0) | Unterschiede unter diesem Wert bleiben unberührt; 0 = alles wird geschärft |

Tritt beim Schärfen Rauschen in glatten Flächen hervor, erhöhen Sie die **Schwelle**.
