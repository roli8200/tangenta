# Effekte

Effekte verändern das Aussehen von Objekten, ohne die Objekte selbst zu zerstören: Überblendungen, Konturlinien, Schatten, Extrusionen, Hüllen, Transparenz, Linsen und mehr. Die meisten Effekte bleiben einstellbar, bis Sie sie trennen oder umwandeln. Dieses Kapitel beschreibt alle Effekte, den SuperClip, Symbole und Klone sowie QR-Codes.

## Überblick

Die Effekte erreichen Sie über das Menü **Effekte** und über das Ausklappmenü der interaktiven Werkzeuge in der Hilfsmittel-Leiste (siehe [Werkzeuge](03-werkzeuge.md#tool-effects)). Die Einstellungen eines Effekts zeigt jeweils die Eigenschaftsleiste.

| Effekt | Menü / Werkzeug | Tastenkürzel |
|---|---|---|
| Überblendung | **Effekte > Überblendung** | |
| Überblendung an einem Pfad | **Effekte > Überblendung an Pfad …** | |
| Kontur | **Effekte > Kontur** | `Strg+F9` |
| Hülle | **Effekte > Hülle** | `Strg+F7` |
| Extrusion | **Effekte > Extrudieren** | |
| Verzerren | **Effekte > Verzerren** | |
| Abschrägung | **Effekte > Abschrägung …** | |
| Linse | **Effekte > Linse …** | `Alt+F3` |
| Perspektive | **Effekte > Perspektive hinzufügen** | |
| Transparenz | **Effekte > Transparenz …** | |
| Unschärfe | **Effekte > Blur (Unschärfe) …** | |
| Hinterlegter Schatten, Innenschatten | Werkzeug **Hinterlegter Schatten** | |
| Blockschatten | Werkzeug **Blockschatten** | |

Für alle Effekte gilt:

- **Effekte > Effekt löschen** entfernt die Effekte der ausgewählten Objekte.
- **Effekte > Effekt kopieren > Effekte von …** und **Effekte > Effekt klonen > Effekte von …**: Wählen Sie die Zielobjekte aus, wählen Sie den Befehl und klicken Sie das Objekt an, dessen Effekte übernommen werden.
- **Effekte > Effekt klonen > Verknüpft mit …** übernimmt die Effekte ebenso, hält sie aber verknüpft: Ändern Sie später die Effekte der Quelle, ändern sich die Effekte der Ziele mit. **Verknüpfung lösen** beendet das; die Effekte bleiben, wie sie sind.
- **Anordnen > Kombination aufheben** (`Strg+K`) trennt Überblendung, Kontur, Extrusion und Blockschatten in einzelne, normale Objekte.

## Überblendung

Eine Überblendung erzeugt zwischen zwei Objekten eine Reihe von Zwischenstufen, die Form und Farbe schrittweise vom einen ins andere überführen.

1. Zeichnen Sie zwei Objekte, z. B. zwei Sterne in verschiedenen Farben.
2. Wählen Sie **Effekte > Überblendung** (oder das Werkzeug **Überblendung**).
3. Ziehen Sie vom ersten Objekt auf das zweite.

Ist die Überblendung ausgewählt, zeigt die Eigenschaftsleiste:

| Feld | Wirkung |
|---|---|
| **Überblendungsschritte** | Anzahl der Zwischenstufen (1 bis 999, Vorgabe 20) |
| **Überblendungsrichtung (Drehung)** | dreht die Zwischenstufen zusätzlich, in Grad |
| **Neuer Pfad: Überblendung an einen Pfad hängen** | siehe unten |
| **Reihenfolge umkehren (Ende zuunterst)** | legt das Endobjekt nach hinten |

Ändern Sie danach eines der beiden Endobjekte (Form, Farbe, Lage), folgt die Überblendung.

<!-- Bild: Überblendung zwischen zwei Sternen -->

### Überblendung an einem Pfad

1. Wählen Sie die Überblendung und einen Pfad (z. B. eine Kurve oder einen Kreis) aus und wählen Sie **Effekte > Überblendung an Pfad …**.
2. Ist nur die Überblendung ausgewählt, klicken Sie nach dem Befehl den Pfad an.

Hängt die Überblendung an einem Pfad, kommen in der Eigenschaftsleiste dazu:

- **Vom Pfad lösen**
- **Über den ganzen Pfad überblenden**: verteilt die Stufen über die ganze Pfadlänge.
- **Alle Objekte drehen (der Pfadrichtung nach)**: richtet jede Stufe nach der Richtung des Pfads aus.

[Video: Spiralfeder aus zwei Kreisen: Überblendung entlang eines Pfads](https://www.youtube.com/watch?v=AO6bjf3GnCc)

## Kontur

Der Effekt Kontur legt gleichmässig versetzte Kopien des Umrisses nach innen oder aussen – wie Höhenlinien auf einer Karte.

1. Wählen Sie **Effekte > Kontur** (`Strg+F9`).
2. Ziehen Sie am Objekt: von der Mitte weg nach aussen, zur Mitte hin nach innen. Die Länge des Zugs bestimmt den Abstand.

Einstellungen in der Eigenschaftsleiste:

| Feld | Wirkung |
|---|---|
| **Zur Mitte**, **Konturlinie innen**, **Konturlinie aussen** | Richtung; **Zur Mitte** füllt das Objekt bis zur Mitte |
| **Konturschritte** | Anzahl der Linien |
| **Konturabstand** | Abstand zwischen den Linien |
| **Füllfarbe**, **Umrissfarbe** | Farbe der letzten Stufe; die Stufen dazwischen gehen von der Farbe des Objekts dorthin über |
| **Kontur löschen** | entfernt den Effekt |

[Video: Schul-Flyer gestalten – Radialverlauf, Überblendung, Verschmelzen, SuperClip, Kontur](https://www.youtube.com/watch?v=iQoI5JG7NBE)

## Verzerren

Das Werkzeug **Verzerren** (**Effekte > Verzerren**) verformt den Umriss eines Objekts. Ziehen Sie vom Objekt weg; die Länge des Zugs bestimmt die Stärke. Das Objekt wird dabei zur Kurve.

Wählen Sie in der Eigenschaftsleiste die Art:

- **Stossen und Ziehen**: zieht die Kanten nach aussen oder innen (Blüten- oder Sternformen).
- **Zickzack**: legt Zacken auf den Umriss. **Zickzackfrequenz** bestimmt die Anzahl. Dazu: **Zufällig** (die Amplitude schwankt), **Glatt** (Wellen statt Zacken) und **Lokal** (die Amplitude nimmt vom Mittelpunkt nach aussen ab).
- **Wirbel**: dreht den Umriss spiralförmig um die Mitte.

## Hinterlegter Schatten und Innenschatten

Das Werkzeug **Hinterlegter Schatten** (im Ausklappmenü der interaktiven Werkzeuge) legt einen weichen Schatten unter das Objekt oder in das Objekt hinein.

1. Wählen Sie das Werkzeug und ziehen Sie am Objekt.
   - Ziehen Sie aus der Mitte: ein flacher Schatten, versetzt in Zugrichtung.
   - Ziehen Sie von der Unter- oder Oberkante: ein perspektivischer Schatten, der wie auf den Boden geworfen wirkt.
2. Ziehen Sie den Endgriff, um den Schatten zu ändern. Der kleine Regler auf der Linie stellt die Deckung ein.

Einstellungen in der Eigenschaftsleiste:

| Feld | Wirkung |
|---|---|
| **Voreinstellungen** | fertige Schatten, z. B. **Flach unten rechts**, **Leuchten (Mitte)**, **Perspektive oben**; für Innenschatten **Innenkante**, **Inneres Leuchten**, **Innen oben links** usw. |
| **Schattenart** | **Hinterlegter Schatten** (unter dem Objekt) oder **Innenschatten** (im Objekt, an den Innenkanten) |
| **Schattenwinkel**, **Schattenstreckung** | Neigung und Länge eines perspektivischen Schattens |
| **Schattenversatz waagrecht** / **senkrecht** | Versatz eines flachen Schattens |
| **Schattendeckung** | wie deckend der Schatten ist |
| **Schattenfederung** | wie weich der Rand ausläuft |
| **Schattenausblendung** | perspektivischer Schatten wird zum Ende hin heller |
| **Schattenfarbe** | Farbe des Schattens |
| **Mischmodus des Schattens** | neue Schatten multiplizieren mit dem Untergrund |
| **Schatten löschen** | entfernt den Schatten |

<!-- Bild: Schriftzug mit perspektivischem Schatten und Kreis mit Innenschatten -->

[Video: Schriftzug mit Blumenmuster und Innenschatten – SuperClip in Text](https://www.youtube.com/watch?v=WC3aLc3fIvE)

## Blockschatten

Das Werkzeug **Blockschatten** erzeugt einen massiven Vektorschatten ohne weichen Rand, wie ein in die Tiefe geschobener Block.

1. Wählen Sie das Werkzeug und ziehen Sie vom Objekt in die gewünschte Richtung. Mit `Strg` rastet die Richtung in 15°-Schritten ein.
2. Ziehen Sie den Endgriff, um Richtung und Tiefe zu ändern.

In der Eigenschaftsleiste: **Tiefe des Blockschattens**, **Richtung des Blockschattens**, **Farbe des Blockschattens**, **Blockschatten vergrössern**, **Vereinfachen: Teil unter dem Objekt weglassen**, **Löcher entfernen**, **Kontur des Objekts einbeziehen**, **Blockschatten trennen (Strg+K)** und **Blockschatten löschen**.

## Hülle

Eine Hülle legt einen verformbaren Rahmen um das Objekt; das Objekt passt sich der Form des Rahmens an. Text bleibt dabei als Text bearbeitbar.

1. Wählen Sie das Objekt aus und wählen Sie **Effekte > Hülle** (`Strg+F7`). Das Andockfenster **Hülle** öffnet sich.
2. Klicken Sie **Neue Hülle**: Um das Objekt entsteht eine rechteckige Hülle.
3. Ziehen Sie die Griffe der Hülle, um sie zu verformen.

Im Andockfenster und in der Eigenschaftsleiste:

- **Vorlage wählen:** fertige Formen wie **Bogen nach oben**, **Bogen nach unten**, **Wölbung**, **Taille**, **Fahne**, **Perspektive**, **Kreis**, **Raute**, **Kissen**, **Fass**, **Wappen**, **Herz** oder **Welle**.
- **Hülle aus Objekt …**: verwendet die Form eines anderen Objekts als Hülle; klicken Sie danach das Objekt an.
- Modi beim Ziehen der Griffe: **Modus Gerade**, **Modus Einfacher Bogen**, **Modus Doppelter Bogen**, **Modus Ohne Einschränkung**.
- **Zuordnung:** wie das Objekt in die Hülle abgebildet wird: **Frei**, **Horizontal**, **Original**, **Kitt** oder **Vertikal**.
- **Über bestehende Hülle legen**: eine neue Hülle wirkt zusätzlich zur bisherigen.
- **Hülle löschen**, **Anwenden**.

Dieselben Einstellungen gibt es mit dem Werkzeug **Hülle** im Ausklappmenü der interaktiven Werkzeuge.

<!-- Bild: Schriftzug in der Hülle «Bogen nach oben» mit Griffen -->

[Video: Text in Form biegen: Hülle aus Objekt, Goldverlauf und doppelte Kontur](https://www.youtube.com/watch?v=mULVFW4GiXg)

## Extrusion

Eine Extrusion verlängert das Objekt in die Tiefe, sodass es räumlich wirkt.

1. Wählen Sie **Effekte > Extrudieren** (oder das Werkzeug **Extrusion**).
2. Ziehen Sie vom Objekt weg. Die Seitenflächen reichen bis zur Maus.
3. Ziehen Sie danach den Fluchtpunkt-Griff, um Richtung und Tiefe zu ändern.

Einstellungen in der Eigenschaftsleiste:

| Feld | Wirkung |
|---|---|
| **Extrusionstyp** | **Klein hinten (Fluchtpunkt)**: die Rückseite wird kleiner; **Parallel hinten**: die Rückseite bleibt gleich gross |
| **Extrusionstiefe** | Tiefe der Seitenflächen |
| **Extrusionsfarbe** | Farbe der Seitenflächen |
| **Beleuchtung (Schattierung der Seiten)** | schattiert die Seitenflächen je nach Richtung heller oder dunkler |
| **Extrusion löschen** | entfernt den Effekt |

### Extrusion im Raum drehen

Unter **Extrusion drehen** finden Sie eine Kugel: Ziehen Sie sie, um die Extrusion frei im Raum zu drehen; mit `Umschalt` dreht sie um die Blickachse. Genaue Werte geben Sie in den Feldern ein:

- **X:** Drehung um die waagrechte Achse (kippen)
- **Y:** Drehung um die senkrechte Achse (schwenken)
- **Z:** Drehung in der Ebene

**Drehung zurücksetzen** stellt alle Winkel auf 0.

<!-- Bild: extrudierter Buchstabe, im Raum gedreht, mit Drehkugel in der Eigenschaftsleiste -->

## Perspektive

**Effekte > Perspektive hinzufügen** legt ein Viereck mit vier Eckgriffen über das ausgewählte Objekt. Ziehen Sie die Ecken, um das Objekt perspektivisch zu verzerren, z. B. damit es wie auf eine schräge Fläche gelegt wirkt. Das Objekt wird dabei in Kurven umgewandelt. `Esc` beendet das Werkzeug.

[Video: Gerillter 3D-Schriftzug aus Linien – Perspektive, Verzerren, Überblendung](https://www.youtube.com/watch?v=pBJzuD48PWU)

## Transparenz

Mit **Effekte > Transparenz …** wählen Sie das Werkzeug **Transparenz**. Ziehen Sie über das Objekt, um einen Transparenzverlauf anzulegen. Wählen Sie in der Eigenschaftsleiste die Art:

- **Keine**, **Gleichmässig**, **Linear**, **Radial**, **Konisch** oder **Muster**
- **Anfang:** und **Ende:** Transparenz am Anfang bzw. am Ende des Verlaufs (bei **Gleichmässig** nur **Anfang:**)
- **Mischmodus**: siehe unten
- bei **Muster**: **Muster der Transparenz wählen …**

Klicken Sie einen Knoten des Verlaufs an, erscheint daneben ein kleines Fenster mit der Transparenz dieses Knotens.

Eine einfache, gleichmässige Transparenz stellen Sie auch im Andockfenster [Objekteigenschaften](05-fuellung-kontur.md#docker-properties) ein.

## Unschärfe

**Effekte > Blur (Unschärfe) …** wählt das Werkzeug **Blur (Unschärfe)**. Es funktioniert wie das Transparenzwerkzeug: gleichmässig oder als Verlauf über das Objekt gezogen. Die Unschärfe wirkt auf jedes Objekt, auch auf Gruppen, Text und Bilder; die Pfade bleiben dabei scharf und bearbeitbar.

## Mischmodi

Der Mischmodus bestimmt, wie ein Objekt mit allem darunter verrechnet wird. Sie stellen ihn in der Eigenschaftsleiste des Transparenzwerkzeugs oder im Andockfenster **Objekteigenschaften** unter **Mischmodus:** ein.

Zur Wahl stehen unter anderem **Normal**, **Multiplizieren**, **Negativ multiplizieren**, **Überlagern**, **Weiches Licht**, **Hartes Licht**, **Farbig abwedeln**, **Farbig nachbelichten**, **Addieren**, **Subtrahieren**, **Differenz**, **Ausschluss**, **Wenn heller**, **Wenn dunkler**, **Farbton**, **Sättigung**, **Farbe**, **Helligkeit** und **Invertieren**.

> **Tipp:** **Multiplizieren** färbt ein Foto ein, ohne die dunklen Stellen aufzuhellen – etwa mit einem roten Rechteck über einem Schwarzweissbild.

[Video: Foto mit ausgefranstem Rahmen und roter Einfärbung – Rahmen-Effekt und Multiplizieren](https://www.youtube.com/watch?v=ErBpKuSLqDo)

## Linse {#docker-lens}

Eine Linse verändert, wie alles darunter aussieht – das Linsenobjekt wirkt wie ein Filter oder ein Vergrösserungsglas.

1. Zeichnen Sie eine Form über die Objekte, z. B. einen Kreis, und wählen Sie sie aus.
2. Wählen Sie **Effekte > Linse …** (`Alt+F3`). Das Andockfenster **Linse** öffnet sich.
3. Wählen Sie unter **Art:** die Linse, stellen Sie die Werte ein und klicken Sie **Anwenden**.

| Art | Wirkung |
|---|---|
| **Aufhellen** | hellt auf (bzw. dunkelt ab) |
| **Farbe addieren** | addiert eine Farbe |
| **Farbgrenze** | lässt nur eine Farbe durch |
| **Benutzerdefinierte Farbzuordnung** | bildet die Helligkeit auf einen Bereich zwischen zwei Farben ab (**Von:** / **Nach:**) |
| **Fischauge** | wölbt das Bild unter der Linse (**Rate:**) |
| **Wärmebild** | Falschfarben wie bei einer Wärmebildkamera (**Palettendrehung:**) |
| **Invertieren** | kehrt die Farben um |
| **Vergrössern** | Lupe (**Faktor:**) |
| **Getönte Graustufen** | Graustufen in einer Farbe |
| **Transparenz** | macht die Linse durchscheinend |
| **Drahtmodell** | zeigt darunterliegende Objekte nur als Umrisse in eigener Kontur- und Füllfarbe |
| **Bitmap-Effekt** | wendet einen Bitmap-Effekt (**Effekt:**) auf den Bereich unter der Linse an |

Weitere Einstellungen:

- **Fixiert**: Was die Linse gerade zeigt, wird zu eigenen Objekten, die Sie verschieben können.
- **Blickpunkt**: Die Linse zeigt, was um diesen Punkt (**x:**, **y:**) liegt, statt was direkt darunter liegt.

<!-- Bild: Kreis als Lupe über einer Karte, Andockfenster Linse -->

## Abschrägung

**Effekte > Abschrägung …** gibt der ausgewählten Fläche eine plastisch beleuchtete Kante.

| Feld | Wirkung |
|---|---|
| **Stil:** | **Keine**, **Weiche Kante** oder **Relief** |
| **Versatz:** | **Bis Mitte** oder ein fester **Abstand:** in mm vom Rand |
| **Intensität:** | Stärke von Licht und Schatten |
| **Lichtrichtung:** | aus welcher Richtung das Licht fällt (0 bis 360°) |
| **Lichthöhe:** | wie hoch das Licht steht (1 bis 89°) |

## SuperClip

Mit dem SuperClip setzen Sie Fotos, Muster oder Grafiken in einen Rahmen: in eine Form, einen Kreis oder sogar in Text. Sichtbar ist nur, was innerhalb des Rahmens liegt; der Inhalt bleibt verschiebbar und austauschbar.

**Inhalt in einen Rahmen setzen:**

1. Wählen Sie den Inhalt aus, z. B. ein Foto.
2. Wählen Sie **Effekte > SuperClip > In Rahmen platzieren …**.
3. Klicken Sie den Rahmen an.

Schneller per Ziehen: Ziehen Sie den Inhalt mit dem Auswahlwerkzeug über den Rahmen und drücken Sie vor dem Loslassen `W` – der Inhalt kommt in den Rahmen (zu bereits vorhandenem Inhalt dazu). Mit `R` statt `W` ersetzt er den bisherigen Inhalt.

**Weitere Befehle im Menü Effekte > SuperClip:**

| Befehl | Wirkung |
|---|---|
| **Inhalt extrahieren** | holt den Inhalt wieder aus dem Rahmen |
| **SuperClip bearbeiten** | wählt den Inhalt aus, damit Sie ihn verschieben, skalieren oder ändern können |
| **Bearbeitung beenden** | kehrt zum Rahmen zurück |
| **Leeren SuperClip-Rahmen erstellen** | macht aus dem ausgewählten Objekt einen leeren Rahmen, in den Sie später Inhalt setzen |
| **Inhalt in SuperClip sperren** | der Inhalt bewegt sich mit dem Rahmen mit |
| **Aussen zeigen (Form ausstanzen)** | zeigt den Inhalt nur ausserhalb des Rahmens: die Rahmenform wird zum Loch |
| **Rahmen ausblenden (nur als Maske)** | der Rahmen selbst ist nicht zu sehen und wirkt nur als Maske |
| **Inhalt zentrieren**, **Inhalt proportional einpassen**, **Rahmen proportional füllen**, **Inhalt auf Rahmengrösse strecken** | passt den Inhalt an den Rahmen an |

Ist ein SuperClip ausgewählt, erscheint über der Zeichnung eine kleine Leiste mit **SuperClip bearbeiten**, **SuperClip-Inhalt auswählen**, **Inhalt extrahieren**, **Inhalt sperren (bewegt sich mit dem Rahmen)** und **Inhalt einpassen**. Beim Bearbeiten beenden Sie mit **Fertig** oder `Esc`.

<!-- Bild: Foto in einem Schriftzug als SuperClip, mit SuperClip-Leiste -->

### Bilder als Maske

Auch ein Bild kann der Rahmen sein. Ist es freigestellt (siehe [Freistellungs-Assistent](08-bitmaps.md)), schneidet
nicht das Bildrechteck, sondern das Motiv: Wo das Bild deckt, ist der Inhalt zu sehen, wo es durchsichtig ist, nicht.
So füllen Sie zum Beispiel die Silhouette einer Person mit einem Muster oder einem zweiten Foto.

Mit **Aussen zeigen (Form ausstanzen)** kehrt sich das um: Der Inhalt bekommt ein Loch in der Form des Motivs, etwa ein
Schriftzug, aus dem die Silhouette ausgespart ist. **Rahmen ausblenden** zeigt das Bild selbst nicht mehr, es wirkt
dann nur als Maske. Beides schalten Sie auch in der Leiste am SuperClip um. Alles bleibt zerstörungsfrei: **Inhalt
extrahieren** holt die Originale wieder hervor.

Am schnellsten geht es mit den Formbefehlen (Kapitel [Objekte](04-objekte.md)): **Zuschneiden** mit einem
freigestellten Bild als Werkzeug stanzt sein Motiv aus dem Ziel aus, **Schnittmenge** lässt vom Ziel nur stehen, was
im Motiv liegt. Das funktioniert auch umgekehrt: Ein Foto lässt sich mit einer Vektorform zuschneiden, ohne dass es zu
einer Kurve wird.

[Video: Immobilien-Flyer komplett gestalten – Fotofelder, SuperClip und Typografie](https://www.youtube.com/watch?v=2BEWZDCxU9A)

## Anpassungen {#docker-adjustments}

Das Andockfenster **Anpassungen** (**Fenster > Andockfenster > Anpassungen**) korrigiert Bilder direkt mit Reglern, ohne Dialog. Es wirkt auf das ausgewählte Objekt, auf Bilder genauso wie auf Vektorobjekte, Text und Gruppen. Die Anpassungen kommen als Live-Effekte in den Effektstapel: Das Objekt bleibt unverändert und die Werte lassen sich jederzeit wieder ändern.

| Abschnitt | Regler |
|---|---|
| **Weissabgleich** | Temperatur (kälter–wärmer), Tönung (Grün–Magenta) |
| **Licht** | Helligkeit, Kontrast, Glanzlichter, Schatten, Mitteltöne |
| **Farbe** | Farbton, Sättigung, Helligkeit |
| **Farbbalance** | Cyan–Rot, Magenta–Grün, Gelb–Blau |

- Ein Klick auf den Titel klappt einen Abschnitt auf oder zu.
- Das **Häkchen** rechts schaltet einen Abschnitt aus und wieder ein – praktisch zum Vergleichen mit dem Original.
- Der Pfeil **Zurücksetzen** stellt einen Abschnitt auf null, **Alle zurücksetzen** unten alle.
- **Vorgaben** oben setzt mehrere Regler auf einmal (zum Beispiel *Wärmer*, *Schatten aufhellen*, *Lebhafte Farben*, *Schwarzweiss*). Mit **+** speichern Sie die aktuellen Einstellungen als eigene Vorgabe.
- **Anwenden** wandelt das Objekt samt allen Effekten in ein Bild um; danach sind die Anpassungen nicht mehr veränderbar.

Ein Regler erzeugt beim Loslassen einen Rückgängig-Schritt. Die Abschnitte erscheinen auch im Andockfenster **Effekte** und lassen sich dort umordnen.

## Bitmap-Effekte auf Vektorobjekten {#docker-effects}

Die Filter aus dem Menü **Bitmaps** (Weichzeichnen, künstlerische Effekte, Rahmen usw.) wirken auch auf Vektorobjekte und Text. Dort ändern sie nicht die Objekte, sondern werden als **Live-Effekt** angehängt: Das Objekt bleibt bearbeitbar, der Effekt rechnet sich bei jeder Änderung neu. Auf einem Bild dagegen ändern die Filter die Pixel. Die einzelnen Filter beschreibt das Kapitel [Bitmaps](08-bitmaps.md#dlg-bitmap-effects).

Das Andockfenster **Effekte** (**Fenster > Andockfenster > Effekte**) listet die Live-Effekte des ausgewählten Objekts, von oben nach unten in der Reihenfolge, in der sie angewendet werden.

| Bedienelement | Wirkung |
|---|---|
| Häkchen (Auge) | Effekt ein- oder ausschalten |
| Doppelklick auf einen Effekt, **Bearbeiten …** | Einstellungen des Effekts öffnen |
| **Nach oben (früher anwenden)** / **Nach unten (später anwenden)** | Reihenfolge ändern |
| **Effekt löschen** | Effekt entfernen |
| **Effekte anwenden** | wandelt das Objekt samt Effekten in ein Bitmap um |

<!-- Bild: Andockfenster Effekte mit zwei Live-Effekten an einem Text -->

[Video: Bitmap-Effekte im Überblick: 8 Effekte an einem Foto](https://www.youtube.com/watch?v=zhL5F3JGeNI)

## Pfadeffekte {#docker-path-effects}

Pfadeffekte verändern die Form eines Objekts, ohne sie zu zerstören: Sie bearbeiten weiter die ursprüngliche Form (z. B. mit dem Formwerkzeug), gezeichnet und exportiert wird das Ergebnis. Das Andockfenster **Pfadeffekte** (**Fenster > Andockfenster > Pfadeffekte**) listet die Effekte des gewählten Objekts; sie wirken der Reihe nach.

| Effekt | Wirkung |
|---|---|
| **Aufrauen** | versetzt die Linie zufällig quer zu ihrer Richtung: **Abstand:** zwischen den Punkten, **Stärke:** des Versatzes, **Zufall:** für ein anderes Muster, **Weich** für runde statt zackige Übergänge |
| **Ecken abrunden** | rundet alle spitzen Ecken mit dem **Radius:** ab |
| **Biegen** | krümmt die Form entlang eines Bogens; **Biegung:** in % eines Halbkreises, negativ nach unten |
| **Muster entlang Pfad** | wiederholt eine Form entlang der Linie (**Wiederholen**) oder streckt sie einmal über die ganze Länge; **Abstand:** zwischen den Wiederholungen, **Breite:** quer zur Linie |
| **Spiegelsymmetrie** | ergänzt das Spiegelbild an einer Achse durch **Mitte X:** / **Mitte Y:** mit dem Winkel **Achse:** |
| **Rotationssymmetrie** | ergänzt **Anzahl:** gedrehte Kopien um die Mitte |

Wählen Sie den Effekt in der Liste oben und klicken Sie auf **Hinzufügen**. Für **Muster entlang Pfad** wählen Sie die Linie und die Musterform zusammen; das oberste gewählte Objekt wird zum Muster. Das Häkchen vor einem Effekt schaltet ihn aus und ein, **Nach oben** / **Nach unten** ändern die Reihenfolge, **Entfernen** löscht ihn. **Anordnen > In Kurven konvertieren** macht das Ergebnis zu einer festen Kurve.

### Symmetrie-Zeichnen

Mit **Neue Formen symmetrisch zeichnen** bekommen alle neu gezeichneten Kurven, Rechtecke, Ellipsen und Vielecke automatisch einen Symmetrie-Effekt: **Spiegeln** an einer Achse (Winkel **Achse:**) oder **Drehen** mit **Anzahl:** Kopien. Die Mitte setzen Sie mit **Seitenmitte**, **Mitte der Auswahl** oder als Zahl. Solange der Modus eingeschaltet ist, zeigt die Zeichenfläche die Achse bzw. die Speichen orange gestrichelt.

### Perspektivisch zeichnen

Im Bereich **Perspektivisch zeichnen** schalten Sie **Neue Formen auf die Ebene zeichnen** ein und wählen die **Ebene:** **Boden**, **Wand links**, **Wand rechts** oder **Aus Auswahl**. Für die letzte wählen Sie zuerst ein Viereck aus, z. B. eine Kurve mit vier Knoten, und klicken auf **Viereck der Auswahl übernehmen**. Die Ebene erscheint als blaues Raster.

Was Sie nun mit Rechteck, Ellipse, Vieleck oder den Kurvenwerkzeugen zeichnen, liegt auf der Ebene: Ein Rechteck wird zum Trapez im Raster, ein Kreis zur perspektivischen Ellipse. Gezogene Ecken bleiben dort, wo Sie sie gezogen haben. Die Formen behalten den Pfadeffekt **Perspektive** und bleiben flach bearbeitbar; zusammen mit Symmetrie-Zeichnen entstehen die Kopien auf der Ebene.

## Symbole und Klone {#docker-symbols}

Symbole und Klone sind Verweise auf ein Original: Ändern Sie das Original, ändern sich alle Verweise mit. Das spart Arbeit bei Logos, Icons oder Schmuckelementen, die mehrfach vorkommen.

### Klone

1. Wählen Sie ein Objekt aus.
2. Wählen Sie **Bearbeiten > Klonen**.

Der Klon lässt sich verschieben, skalieren und drehen. Form, Farbe und Effekte übernimmt er vom Original.

### Kachel-Klone {#dlg-tiled-clones}

**Bearbeiten > Kachel-Klone …** erzeugt aus einem ausgewählten Objekt ein Muster aus Zeilen und Spalten. Die Vorschau zeigt das Ergebnis sofort.

| Einstellung | Wirkung |
|---|---|
| **Zeilen:** / **Spalten:** | Grösse des Rasters; das Original bildet die Kachel oben links |
| **Symmetrie:** | **Verschieben**, **Spalten spiegeln**, **Spalten und Zeilen spiegeln**, **Abwechselnd um 180° drehen** oder **Um 90° drehen (4er-Rosette)** |
| **Abstand waagrecht:** / **Abstand senkrecht:** | Lücke zwischen den Kacheln in % der Objektgrösse (negativ: überlappend) |
| **Versatz je Zeile:** | verschiebt jede Zeile um % der Breite, z. B. 50 % für einen Ziegelverband |
| **Drehen:** / **Skalieren:** | Drehung in Grad und Grössenänderung in %, die von Spalte zu Spalte (linkes Feld) bzw. Zeile zu Zeile (rechtes Feld) wächst |
| **Verknüpfte Klone (folgen dem Original)** | die Kacheln sind Klone: ändern Sie das Original, ändert sich das ganze Muster. Ohne diese Option entstehen unabhängige Kopien |
| **Farbton (nur Kopien):** | dreht bei Kopien den Farbton von Füllung und Kontur je Spalte bzw. Zeile um den angegebenen Winkel |

Die Kacheln landen in einer Gruppe «Kachel-Klone» neben dem Original.

### Symbole

1. Wählen Sie ein oder mehrere Objekte aus.
2. Wählen Sie **Bearbeiten > Symbol > Neues Symbol …** und geben Sie einen Namen ein.

Die Objekte werden zur Symboldefinition; an ihrer Stelle steht eine Instanz des Symbols.

Das Andockfenster **Symbol-Manager** (**Bearbeiten > Symbol > Symbol-Manager**, `Strg+F3`) listet alle Symbole des Dokuments mit der Anzahl ihrer Instanzen:

- **Einfügen** (oder Doppelklick): setzt eine Instanz in die Mitte der aktuellen Seite.
- **Umbenennen …**: gibt dem Symbol einen neuen Namen.
- **Löschen**: entfernt das Symbol. Das geht erst, wenn keine Instanz mehr verwendet wird.

### Zurück zu normalen Objekten

**Bearbeiten > Symbol > In Objekte zurückwandeln** macht aus ausgewählten Klonen oder Symbolinstanzen eigenständige Objekte, die nicht mehr dem Original folgen.

## QR-Code {#dlg-qrcode}

**Bearbeiten > QR-Code einfügen …** erzeugt einen QR-Code als Vektorobjekt. Er bleibt bearbeitbar: Ist ein QR-Code ausgewählt, öffnet **QR-Code bearbeiten …** in der Eigenschaftsleiste denselben Dialog.

1. Wählen Sie unter **Inhalt:** die Art: **Text**, **Webseite**, **E-Mail**, **Telefon**, **SMS**, **WLAN** oder **Visitenkarte**.
2. Füllen Sie die Felder aus, z. B. die Webadresse oder bei WLAN **Netzwerkname:**, **Passwort:** und **Verschlüsselung:**.
3. Stellen Sie unter **Darstellung** das Aussehen ein und klicken Sie **OK**.

| Einstellung | Wirkung |
|---|---|
| **Fehlerkorrektur:** | **L – 7 %**, **M – 15 %**, **Q – 25 %** oder **H – 30 %**. Höhere Fehlerkorrektur liest sich auch bei Schmutz oder mit einem Logo in der Mitte, braucht aber mehr Module |
| **Module:** | **Quadrate** oder **Punkte** |
| **Ruhezone:** | freier Rand um den Code in Modulen; die Norm verlangt 4 |
| **Farbe:** | Farbe der Module |
| **Hintergrund:** | Häkchen und Farbe für einen Hintergrund |
| **Grösse:** | Kantenlänge in mm (nur beim Einfügen) |

Unter der Vorschau zeigt der Dialog Version, Anzahl Module und Datenmenge. Werden die Module zu klein für den Druck, warnt er.

> **Tipp:** Prüfen Sie einen QR-Code vor dem Druck immer mit einem Mobiltelefon.

[Video: Firmenflyer mit Fotomosaik und QR-Code – gedrehte Rechtecke, SuperClip, Mischmodus](https://www.youtube.com/watch?v=VYYiiuXrGNw)

## Strichcode {#barcode}

**Bearbeiten > Strichcode einfügen** setzt einen Strichcode in die Mitte der Seite. Er bleibt ein bearbeitbares Objekt: In der Eigenschaftsleiste wählen Sie die Art (**EAN-13**, **EAN-8**, **UPC-A**, **Code 128** oder **ITF (2 aus 5 verschachtelt)**), geben den Inhalt ein und schalten die Klarschrift unter den Strichen ein oder aus.

- Bei EAN und UPC genügt die Nummer ohne Prüfziffer; TANGENTA ergänzt sie. Eine falsche Prüfziffer wird gemeldet, der Code dann als leerer Rahmen gezeigt.
- Code 128 nimmt Buchstaben, Ziffern und Satzzeichen (ohne Umlaute); reine Ziffernfolgen gerader Länge werden besonders kompakt kodiert.
- Die Striche haben die Füllfarbe des Objekts. Skalieren ändert Modulbreite und Höhe; für den Druck sollte die Modulbreite bei EAN nicht unter 0,26 mm liegen (Standardgrösse 0,33 mm).

## Fotomosaik und Punktraster

**Effekte > Fotomosaik …** baut ein ausgewähltes Bild aus den Bildern eines Ordners neu auf, **Effekte > Punktraster …** als Vektorraster aus Kreisen, Quadraten oder einer zweiten ausgewählten Form. Die Effekte unter **Effekte > Anpassen** und **Effekte > Korrektur** wirken auf Bilder. Beides beschreibt das Kapitel [Bitmaps](08-bitmaps.md).
