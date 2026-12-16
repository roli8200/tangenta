# Effekte

Effekte verändern das Aussehen von Objekten, ohne die Objekte selbst zu zerstören: Überblendungen, Konturlinien, Schatten, Extrusionen, Hüllen, Transparenz, Linsen und mehr. Die meisten Effekte bleiben einstellbar, bis Sie sie trennen oder umwandeln. Dieses Kapitel beschreibt alle Effekte, den SuperClip, Symbole und Klone sowie QR-Codes, Strichcodes und die Schweizer QR-Rechnung.

## Überblick

Die Effekte erreichen Sie über das Menü **Effekte** und über das Ausklappmenü der interaktiven Werkzeuge in der Hilfsmittel-Leiste (siehe [Werkzeuge](03-werkzeuge.md#tool-effects)). Die Einstellungen eines Effekts zeigt jeweils die Eigenschaftsleiste.

| Effekt | Menü / Werkzeug | Tastenkürzel |
|---|---|---|
| Überblendung | **Effekte > Überblendung** | |
| Überblendung an einem Pfad | **Effekte > Überblendung an Pfad …** | |
| Kontur | **Effekte > Kontur** | `Strg+F9` |
| Hülle | **Effekte > Hülle** | `Strg+F7` |
| Extrusion | **Effekte > Extrudieren** | |
| Echtes 3D | **Effekte > 3D > In 3D umwandeln** | `Strg+Alt+3` |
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

## Hülle {#docker-envelope}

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

## Echtes 3D {#docker-3d}

Echtes 3D macht aus Vektorobjekten Körper im Raum, die ein Raytracer mit Licht, Material, Schatten und Spiegelungen rechnet (auf der Grafikkarte, sonst auf der CPU).

- **Effekte > 3D > In 3D umwandeln** (`Strg+Alt+3`) macht die Auswahl zu einem 3D-Objekt; jedes Objekt (eine Gruppe als Ganzes) wird ein Körper derselben Szene. **Einzeln in 3D umwandeln** macht je Objekt ein eigenes 3D-Objekt, **3D aufheben** stellt die ursprünglichen Objekte wieder her.
- **Grundkörper einfügen** (Kugel, Würfel, Zylinder, Kegel, Torus, Kapsel), **3D-Modell importieren (OBJ, STL)**, **Flamme einfügen** und **Flammen aus dem Körper** finden Sie im selben Menü.
- Mit dem Hilfsmittel **3D drehen** drehen Sie Szene und Körper mit der Maus und ziehen die Lichter als Sonnen über den Kreis.

Im Andockfenster **3D** stellen Sie alles ein: **Form** (Tiefe, Aufblasen, Drehkörper, Abschrägung, Scheiben, Lage), **Material** (Bibliothek, Oberfläche, Muster), **Licht** und **Szene** (Kamera, Umgebung, Schatten auf der Seite, Qualität, Druck und Export). Jede Änderung ist ein Rückgängig-Schritt. Alle Felder beschreibt der Abschnitt [Andockfenster 3D](#docker-3d-settings).

### Andockfenster 3D {#docker-3d-settings}

Sie öffnen das Andockfenster über **Effekte > 3D > Andockfenster 3D** oder **Fenster > Andockfenster > 3D**; nach **Effekte > 3D > In 3D umwandeln** (`Strg+Alt+3`), **Grundkörper einfügen**, **Flamme einfügen** und **3D-Modell importieren (OBJ, STL) …** erscheint es von selbst. Es zeigt die Einstellungen des gewählten 3D-Objekts. Jede Änderung wirkt sofort und ist ein eigener Rückgängig-Schritt. In die Zahlenfelder können Sie auch rechnen, z. B. `120/4`.

**Oben im Andockfenster**

- Titel: der Name des 3D-Objekts (sonst «3D-Objekt»). Ist kein 3D-Objekt gewählt, steht hier «Kein 3D-Objekt gewählt» mit einem Hinweis, und die Register sind ausgeblendet.
- **In 3D umwandeln**: Die Auswahl wird ein 3D-Objekt; jedes Objekt (eine Gruppe als Ganzes) wird ein Körper derselben Szene. Der Knopf erscheint nur, wenn die Auswahl Objekte enthält, die noch nicht 3D sind.
- **Einzeln**: Jedes ausgewählte Objekt wird ein eigenes 3D-Objekt. Erscheint nur, wenn mehrere Objekte ausgewählt sind.
- **3D aufheben**: zurück zu den Objekten, aus denen das 3D-Objekt entstanden ist. Wurde es seither verschoben, gedreht oder skaliert, gilt das auch für die Ausgangsobjekte. Erscheint nur bei umgewandelten 3D-Objekten; Grundkörper, Flammen und Modelle haben keine Ausgangsobjekte.
- **Körper:** wählt, für welche Körper die Felder gelten, die einen Körper betreffen (Register **Form** ohne die Gruppe **Ganze Szene**, Register **Material**):
    - **Alle Körper** (bei nur einem Körper heisst der Eintrag **Ganzes Objekt**)
    - ein einzelner Körper, z. B. **Körper 2** oder **Körper 2: Flamme**; verknüpfte Körper tragen den Zusatz «(verschmolzen)», «(schneidet aus)» oder «(Schnittmenge)»

    Die Felder zeigen die Werte des gewählten bzw. des ersten Körpers; eine Änderung gilt für alle gewählten Körper. Felder, die nicht zur Art des Körpers passen, sind ausgeblendet, ebenso Gruppen ohne passendes Feld.
- Statuszeile ganz unten: «Wird gerechnet …», dann «Wird gerechnet: … von … Abtastwerten», am Ende «Gerechnet mit …: … Abtastwerte, … s» mit dem Rechenweg (z. B. CPU oder Vulkan) und einer allfälligen Fehlermeldung.

> **Tipp:** Eine Flamme auf einem 3D-Objekt (**Flamme einfügen** bei gewähltem 3D-Objekt, **Flammen aus dem Körper**) ist ein eigener Körper der Szene. Wählen Sie ihn unter **Körper:**, damit die Gruppe **Feuer** erscheint.

**Register Form**

| Feld | Wirkung | Bereich (Vorgabe) |
|---|---|---|
| **Gruppe «Form»** | Gestalt des Körpers | |
| **Art:** | Wie aus dem Umriss ein Körper wird: **Extrudieren** zieht ihn gerade in die Tiefe, **Aufblasen** wölbt die Fläche nach vorn, **Drehkörper** dreht den Umriss um eine senkrechte Achse. Nur bei Körpern aus Vektorobjekten. | Extrudieren, Aufblasen, Drehkörper (Extrudieren) |
| **Grundkörper:** | Form des Grundkörpers. Nur bei Grundkörpern. | Kugel, Würfel, Zylinder, Kegel, Torus, Kapsel (wie eingefügt) |
| **Tiefe:** | Extrudieren: Tiefe des Körpers. Aufblasen: Höhe der Wölbung. Flammen aus einem Körper: Tiefe der Fläche, aus der die Flammen steigen. | 0,1 bis 2000 mm (beim Umwandeln 20 % der kleineren Seite der Auswahl, 1 bis 40 mm) |
| **Wölbung reicht nach innen:** | Nur bei Aufblasen: wie weit die Wölbung vom Rand nach innen reicht, in % der Form. | 1 bis 100 % (100 %) |
| **Vorn und hinten gewölbt** | Nur bei Aufblasen: auch die Rückseite wölbt sich. | ein/aus (aus) |
| **Drehachse:** | Nur bei Drehkörper: Lage der Achse über die Breite des Umrisses, 0 % = linker Rand, 100 % = rechter Rand. | 0 bis 100 % (0 %) |
| **Breite:** | Nur bei Grundkörpern: Breite; bei Kugel, Zylinder, Kegel und Kapsel der Durchmesser, beim Torus der Aussendurchmesser. | 0,1 bis 5000 mm (40 mm) |
| **Höhe:** | Grundkörper ausser Kugel und Torus: Höhe. | 0,1 bis 5000 mm (40 mm) |
| **Tiefe:** | Nur bei Würfel und Torus: beim Würfel die Tiefe, beim Torus die Dicke des Rohrs. | 0,1 bis 5000 mm (Würfel 40 mm, Torus 12 mm) |
| **Kanten runden:** | Nur bei Würfel und Zylinder: Radius der gerundeten Kanten; wirkt höchstens bis zur halben kleinsten Abmessung. | 0 bis 1000 mm (0 mm) |
| **Radius oben:** | Nur beim Kegel: Radius oben in % des Grundradius; 0 % = spitz, 100 % = so breit wie unten. | 0 bis 100 % (0 %) |
| **Massstab:** | Nur bei 3D-Modellen (OBJ, STL): Grösse des Modells. | 1 bis 10000 % (100 %) |
| **Gruppe «Feuer»** | Nur bei Flammen. Partikel steigen von der Quelle auf, wirbeln, kühlen ab und werden zu Rauch. | |
| **Höhe der Flammen:** | So hoch steigen die Flammen. | 0,5 bis 5000 mm (viermal die Breite der Quelle, allein eingefügt 24 mm; Flammen aus dem Körper: 70 % der Höhe des Umrisses) |
| **Breite der Quelle:** | Durchmesser der waagrechten Scheibe, aus der die Flammen steigen (wie ein Docht). Nur bei eingefügten Flammen, nicht bei Flammen aus einem Körper. | 0,1 bis 5000 mm (allein eingefügt 6 mm; auf einem 3D-Objekt 30 % der schmaleren Abmessung (Breite oder Tiefe) des obersten Körpers, 1 bis 60 mm) |
| **Wirbel:** | Wie stark die Flammen wirbeln. | 0 bis 100 % (30 %; Flammen aus dem Körper 45 %) |
| **Temperatur:** | Temperatur im heissesten Teil; daraus kommt die Farbe. Heisser = heller und weisser. Richtwerte: Glut 1000 K, Holzfeuer 1400 K, Kerze 1900 K, Gasflamme 2200 K. | 800 bis 12000 K (1900 K; Flammen aus dem Körper 1500 K) |
| **Helligkeit:** | Leuchtkraft der Flammen. | 0 bis 1000 % (100 %) |
| **Rauch:** | Rauch über den Flammen. | 0 bis 100 % (0 %) |
| **Zufallswert:** | Ein anderer Wert ergibt eine andere Flamme. | 1 bis 99999 (1) |
| **Gruppe «Verknüpfung»** | Nur wenn unter **Körper:** ein einzelner Körper ab dem zweiten gewählt ist, nicht bei Modellen und Flammen. **Anordnen > Formen** (Verschmelzen, Zuschneiden, Schnittmenge) legt solche Verknüpfungen an, wenn Sie es auf 3D-Objekte anwenden. | |
| **Mit den Körpern davor:** | Wie der Körper auf das wirkt, was die Körper davor seit dem letzten eigenständigen Körper ergeben: **Eigenständig** (steht für sich), **Verschmolzen** (wird mit ihnen eins), **Schneidet aus** (schneidet seine Form aus ihnen heraus), **Schnittmenge** (nur das Gemeinsame bleibt). Beim Ausschneiden und bei der Schnittmenge ist der Körper Werkzeug und selbst unsichtbar. | Eigenständig, Verschmolzen, Schneidet aus, Schnittmenge (Eigenständig) |
| **Weicher Übergang:** | Weicher Übergang zwischen den verknüpften Körpern über diese Breite; 0 = scharfe Kante. Nicht bei **Eigenständig**. | 0 bis 1000 mm (0 mm) |
| **Gruppe «In Scheiben schneiden»** | Nicht bei Modellen und Flammen. | |
| **Scheiben:** | Schneidet den Körper in so viele waagrechte Scheiben. | 1 bis 64 (1 = **keine**) |
| **Fuge:** | Abstand zwischen den Scheiben. Ab 2 Scheiben. | 0 bis 1000 mm (2 mm) |
| **Drehung je Scheibe:** | Jede Scheibe ist um so viel weiter um die Senkrechte gedreht. Ab 2 Scheiben. | −180 bis 180° (0°) |
| **Farben:** | **Alle gleich**, **Regenbogen** (ab der Grundfarbe) oder **Nach unten dunkler**. Ab 2 Scheiben. | Alle gleich, Regenbogen, Nach unten dunkler (Alle gleich) |
| **Gruppe «Abschrägung»** | Nur bei der Art **Extrudieren**. | |
| **Abschrägung:** | Form der vorderen Kante. | Keine, Flach, Rund, Hohlkehle (Keine) |
| **Breite:** | Wie weit die Abschrägung in die Fläche hineinreicht. Nicht bei **Keine**. | 0 bis 500 mm (1 mm) |
| **Tiefe:** | Wie weit die Abschrägung in die Tiefe reicht. Nicht bei **Keine**. | 0 bis 500 mm (1 mm) |
| **Hinten gleich abschrägen** | Auch die hintere Kante bekommt dieselbe Abschrägung. Nicht bei **Keine**. | ein/aus (aus) |
| **Gruppe «Lage des Körpers»** | Gilt für die unter **Körper:** gewählten Körper. | |
| **Drehung x:** | Dreht den Körper um seine eigene Mitte; positive Werte kippen die Oberkante nach hinten. | −360 bis 360° (0°) |
| **Drehung y:** | Positive Werte drehen die rechte Seite nach hinten. | −360 bis 360° (0°) |
| **Drehung z:** | Dreht in der Ebene; positive Werte im Uhrzeigersinn. | −360 bis 360° (0°) |
| **Verschiebung x:** | Verschiebt den Körper; positiv = nach rechts. | −10000 bis 10000 mm (0 mm) |
| **Verschiebung y:** | Positiv = nach unten, wie auf der Seite. | −10000 bis 10000 mm (0 mm) |
| **Verschiebung z:** | Positiv = zur Kamera hin. | −10000 bis 10000 mm (0 mm) |
| **Wirft Schatten** | Der Körper wirft Schatten. | ein/aus (ein) |
| **Empfängt Schatten** | Auf dem Körper erscheinen Schatten. | ein/aus (ein) |
| **Gruppe «Ganze Szene»** | Gilt immer für das ganze 3D-Objekt. | |
| **Drehung x:** | Dreht die ganze Szene um ihre Mitte, Richtungen wie oben. | −360 bis 360° (0°; Grundkörper ausser der Kugel −20°) |
| **Drehung y:** | wie oben | −360 bis 360° (0°; Grundkörper ausser der Kugel 30°) |
| **Drehung z:** | wie oben | −360 bis 360° (0°) |
| **Körper werfen Schatten aufeinander** | Die Körper beschatten sich gegenseitig. Nur bei mehreren Körpern. | ein/aus (ein) |

Unter dem Register steht der Hinweis: Mit dem Hilfsmittel **3D drehen** (**Effekte > 3D > 3D drehen**) drehen Sie Szene und Körper direkt mit der Maus.

**Register Material**

Die Felder gelten für die Teile der unter **Körper:** und **Teil:** gewählten Körper. Ein Teil hat eine eigene Form und ein eigenes Material: Bei einer Gruppe wird jedes Objekt ein Teil, bei Text jede Farbe, bei 3D-Modellen jede Materialgruppe.

| Feld | Wirkung | Bereich (Vorgabe) |
|---|---|---|
| **Teil:** | **Alle Teile** oder ein einzelner Teil (**Teil 1**, **Teil 2** … oder sein Name). Nur wählbar, wenn unter **Körper:** ein einzelner Körper mit mehreren Teilen gewählt ist. | (Alle Teile) |
| **Gruppe «Bibliothek»** | Fertige Materialien: gerechnete (in jeder Grösse scharf, Vorschau als gerechnete Kugel) und Fotomaterialien. | |
| Kategorie (Auswahlliste) | Zeigt nur eine Kategorie, z. B. Holz, Stein, Wand, Boden, Metall, Stoff und Leder, Kunststoff und Lack, Natur, Sonstiges. | **Alle** und die vorhandenen Kategorien (Alle) |
| Suchfeld **Suchen** | Filtert nach Name, Kennung und Quelle; mehrere Wörter müssen alle vorkommen. | (leer) |
| Liste | Ein Klick wendet das Material auf die gewählten Teile an und ersetzt deren ganzes Material. Die Grösse des Musters richtet sich nach dem Körper: bei Fotomaterialien 60 % seiner grössten Abmessung (5 bis 2000 mm), gerechnete Muster im Verhältnis dazu. Kontextmenü: **Anwenden**, **Aus der Bibliothek entfernen** (nur heruntergeladene), Quelle. Der Tooltip nennt Quelle und Lizenz. | |
| **Weitere Materialien …** | Öffnet den Dialog **Materialien herunterladen** (ambientCG, Poly Haven). | |
| Quellenhinweis | Fotomaterialien und HDRIs von ambientCG und Poly Haven, frei verwendbar (CC0); die Verweise öffnen die Webseiten. | |
| **Gruppe «Oberfläche»** | | |
| **Farbe:** | Grundfarbe; ein Klick öffnet die Farbauswahl. Geben Sie dem 3D-Objekt eine neue Füllfarbe, bekommen alle Teile diese Farbe. | Farbfeld (beim Umwandeln die Füllfarbe, ohne Füllung die Konturfarbe; Bilder Weiss; Grundkörper #c83c28, ein Rot) |
| **Eigene Farbe für Seiten und Abschrägung** | Seiten und Abschrägung bekommen eine eigene Farbe; beim Einschalten eine etwas dunklere Fassung der Farbe. | ein/aus (aus; umgewandelte Bilder ein) |
| **Seitenfarbe:** | Farbe der Seiten und der Abschrägung. Nur wenn das Feld darüber eingeschaltet ist. | Farbfeld (umgewandelte Bilder #ebebeb, Hellgrau) |
| **Glanzlichter:** | Stärke der Glanzpunkte. | 0 bis 100 % (60 % beim Umwandeln und bei Grundkörpern; Bilder 30 %) |
| **Rauheit:** | 0 % = glatt, höher = matter. In der Bibliothek z. B. Chrom 2 %, Marmor weiss 6 %, Beton 85 %. | 0 bis 100 % (20 %) |
| **Metall:** | 100 % = Metall; die Farbe ist dann die Farbe der Spiegelung (Chrom, Gold, Kupfer). | 0 bis 100 % (0 %) |
| **Spiegelung:** | Klare Spiegelung auf der Oberfläche; in der Bibliothek z. B. Jade 5 %, Marmor weiss 8 %. | 0 bis 100 % (0 %) |
| **Durchsichtigkeit (Glas):** | Macht den Teil durchsichtig wie Glas; Glas klar 95 %, Diamant 100 %. | 0 bis 100 % (0 %) |
| **Brechzahl:** | Wie stark das durchsichtige Material das Licht bricht: Wasser 1,33, Glas 1,5, Kristallglas 1,6, Diamant 2,42. Nur bei **Durchsichtigkeit** über 0. | 1,00 bis 3,00 (1,50) |
| **Durchscheinen:** | Licht dringt ein und streut im Inneren, wie bei Marmor, Wachs, Jade oder Haut; Kerzenwachs 85 %, Jade 80 %. | 0 bis 100 % (0 %) |
| **Licht dringt ein:** | Wie weit das Licht im Inneren im Mittel kommt. Nur bei **Durchscheinen** über 0. | 0,05 bis 500 mm (3 mm) |
| **Leuchten:** | Der Teil leuchtet selbst. | 0 bis 100 % (0 %) |
| **Gebürstet (gerichteter Glanz):** | Glanz in Rillen wie bei gebürstetem Metall; die Rillen laufen entlang der x-Richtung des Körpers. | 0 bis 100 % (0 %) |
| **Farbzerstreuung (Feuer):** | Zerlegt das Licht im durchsichtigen Material in Farben, das «Feuer» eines Diamanten; 100 % entspricht einem Unterschied der Brechzahl blau zu rot von 0,1. Diamant 44 %, Kristallglas 15 %. Nur bei **Durchsichtigkeit** über 0. | 0 bis 100 % (0 %) |
| **Gruppe «Muster»** | | |
| **Muster:** | Bild oder gerechnetes Muster auf der Oberfläche: Keine, Bild, Karo, Streifen, Holz, Marmor, Rauschen, Gebürstet, Granit, Beton, Ziegel, Fliesen, Sechsecke, Terrazzo, Kork, Leder, Gewebe, Carbon, Hammerschlag, Rost, Metallic-Flitter, Dielen, Riffelblech, Putz, Tarnmuster, Punkte, Wellen, Wolken, Lava, Schuppen, Fischgrät, Korbgeflecht, Lochblech, Malachit. | 34 Einträge (Keine; umgewandelte Bilder: Bild) |
| **Projektion:** | Wie das Muster auf den Körper kommt: **Eben** (in der Ebene der Seite, ein umgewandeltes Bild liegt so wie vorher), **Würfel**, **Zylinder**, **Kugel**, **UV (Modell)** (Bildkoordinaten eines 3D-Modells). Wählen Sie ein gerechnetes Muster, wechselt **UV (Modell)** auf **Würfel**. Nicht bei **Keine**. | Eben, Würfel, Zylinder, Kugel, UV (Modell) (Eben; aus der Bibliothek Würfel) |
| **Grösse:** | Grösse einer Wiederholung des Musters. Nicht bei **Keine**. | 0,1 bis 10000 mm (10 mm; aus der Bibliothek nach der Grösse des Körpers) |
| **Farbe 2:** | Zweite Farbe des gerechneten Musters. Nur bei gerechneten Mustern (nicht **Keine** und **Bild**). | Farbfeld (#3c3c3c) |
| **Farbe 3:** | Dritte Farbe des gerechneten Musters; nicht jedes Muster verwendet sie. Nur bei gerechneten Mustern. | Farbfeld (#141414) |
| **Relief:** | Das Muster wirkt plastisch. Nur bei gerechneten Mustern. | 0 bis 100 % (0 %; Eiche aus der Bibliothek 15 %) |
| **Tiefe der Struktur:** | Stärke der Oberflächenstruktur. Nur bei Fotomaterialien mit Normalenkarte. | 0 bis 400 % (100 %) |

**Register Licht**

Ganz oben steht die Liste der Lichter, je Zeile mit Farbfeld und z. B. «Licht 1: Sonne, 135°, Höhe 50°, 90 %» (Art, Richtung, Höhe, Stärke). Die Art ist **Sonne**, **Punktlicht**, **Scheinwerfer**, **Röhre** oder **Fläche**. Ein Klick wählt das Licht für die Felder darunter. Eine neue Szene hat zwei Lichter: ein Hauptlicht (Sonne, Richtung 135°, Höhe 50°, Stärke 90 %, wirft Schatten) und ein Aufhelllicht (Richtung −40°, Höhe 25°, Stärke 35 %, ohne Schatten).

| Feld | Wirkung | Bereich (Vorgabe) |
|---|---|---|
| **Licht hinzufügen** | Fügt ein Licht an und wählt es: Sonne, Richtung 45°, Höhe 35°, Stärke 50 %. | |
| **Entfernen** | Entfernt das gewählte Licht. | |
| **Gruppe «Gewähltes Licht»** | Nur wenn ein Licht gewählt ist. | |
| **Lichtart:** | Vorlage für das gewählte Licht (siehe unten); setzt Typ, Grösse, Abstand, Farbtemperatur und Stärke, die Sonnen-Vorlagen zudem den Himmel. Die Auswahl steht danach wieder auf **Vorlage wählen …**. | Vorlage wählen …, Studio-Scheinwerfer, Softbox, Neonröhre, LED-Licht indirekt, Glühbirne, Sonnenlicht direkt, Sonnenlicht bewölkt, Sonne hinter Nebel, Morgenlicht, Abendlicht |
| **Richtung:** | Woher das Licht kommt: 0° = von rechts, weiter gegen den Uhrzeigersinn. | −360 bis 360° (135°) |
| **Höhe:** | 0° = streifend, 90° = von vorn. | 0 bis 90° (50°) |
| **Typ:** | **Sonne oder Punktlicht**, **Röhre** (Neonröhre) oder **Fläche** (Softbox, indirektes LED-Licht). Röhre und Fläche stehen im Abstand vom Szenenmittelpunkt und sind ihm zugewandt. Beim Wechsel auf Röhre oder Fläche wird aus Abstand 0 ein Abstand von 500 mm; eine Röhre, deren Durchmesser mehr als die halbe Länge wäre, bekommt 600 × 26 mm. | Sonne oder Punktlicht, Röhre, Fläche (Sonne oder Punktlicht) |
| **Abstand:** | Abstand vom Szenenmittelpunkt. 0 = **unendlich (Sonne)**. Ein Punktlicht mit Abstand ist eine leuchtende Kugel (Glühbirne). Die Stärke gilt am Szenenmittelpunkt: weiter weg = dort gleich hell, aber paralleleres Licht und härtere Schatten. Röhre und Fläche mindestens 10 mm. | 0 bis 1000000 mm (0 = unendlich) |
| **Durchmesser:** | Punktlicht mit Abstand: Durchmesser der leuchtenden Kugel. | 1 bis 100000 mm (60 mm) |
| **Länge:** | Nur bei der Röhre: Länge. | 1 bis 100000 mm (siehe **Typ:**, typisch 600 mm) |
| **Durchmesser:** | Nur bei der Röhre: Durchmesser. | 1 bis 10000 mm (siehe **Typ:**, typisch 26 mm) |
| **Breite:** | Nur bei der Fläche: Breite. | 1 bis 100000 mm (60 mm) |
| **Höhe der Fläche:** | Nur bei der Fläche: Höhe. | 1 bis 100000 mm (60 mm) |
| **Lichtkegel:** | Punktlicht mit Abstand: Öffnungswinkel; über 0 wird es ein Scheinwerfer. | 0 bis 179° (0 = **rundum**) |
| **Rand des Kegels weich:** | Über wie viel % des Kegels das Licht ausläuft. Nur mit **Lichtkegel** über 0. | 1 bis 100 % (30 %) |
| **Farbe:** | Farbe des Lichts. | Farbfeld (#ffffff, Weiss) |
| **Farbtemperatur:** | Lichtfarbe in Kelvin, zusätzlich zur Farbe; 0 = **aus (nur Farbe)**, Werte unter 1000 K werden 1000 K. Richtwerte: Kerzenlicht 1900 K, Glühbirne 2700 K, Halogen 3200 K, Neon 4000 K, Mittagssonne 5500 K, bedeckter Himmel 6500 K. | 0 bis 20000 K, Schritt 100 K (aus) |
| **Stärke:** | Helligkeit des Lichts am Szenenmittelpunkt. | 0 bis 400 % (90 %) |
| **Wirft Schatten** | Das Licht wirft Schatten. | ein/aus (ein) |
| **Grösse der Sonne:** | Nur bei der Sonne (Punktlicht ohne Abstand): Grösse der Sonnenscheibe; grösser = weichere Schatten. | 0 bis 100 % (25 %) |
| **Gruppe «Umgebungslicht»** | | |
| **Aufhellung:** | Wie stark das Licht der Umgebung (Fotostudio oder Himmel) die Szene aufhellt. | 0 bis 100 % (18 %) |

Die Vorlagen unter **Lichtart:** setzen die Farbe auf Weiss und **Wirft Schatten** ein, dazu:

- Lampen:
    - **Studio-Scheinwerfer**: Punktlicht, Abstand 700 mm, Durchmesser 80 mm, Lichtkegel 35°, Rand 35 %, 5600 K, Stärke 110 %
    - **Softbox**: Fläche 500 × 500 mm, Abstand 600 mm, 5600 K, Stärke 95 %
    - **Neonröhre**: Röhre 600 mm lang, 26 mm Durchmesser, Abstand 350 mm, 4300 K, Stärke 80 %
    - **LED-Licht indirekt**: Fläche 1000 × 160 mm, Abstand 450 mm, 3200 K, Stärke 70 %
    - **Glühbirne**: Punktlicht, Abstand 400 mm, Durchmesser 60 mm, 2700 K, Stärke 85 %
- Sonnen (stellen zudem die Umgebung auf **Himmel (Stand der Sonne)** und entfernen ein HDRI):
    - **Sonnenlicht direkt**: Grösse der Sonne 2 %, 5500 K, Stärke 120 %; Dunst 2,5, Bewölkung 0 %
    - **Sonnenlicht bewölkt**: Grösse 100 %, 6500 K, Stärke 35 %; Dunst 6, Bewölkung 85 %
    - **Sonne hinter Nebel**: Grösse 40 %, 5000 K, Stärke 60 %; Dunst 9, Bewölkung 45 %
    - **Morgenlicht**: tief von links (Richtung 165°, Höhe 30°), Grösse 4 %, 3600 K, Stärke 100 %; Dunst 3, Bewölkung 0 %
    - **Abendlicht**: tief von rechts (Richtung 15°, Höhe 25°), Grösse 5 %, 2600 K, Stärke 90 %; Dunst 4,5, Bewölkung 5 %

Unter dem Register steht der Hinweis: Mit dem Hilfsmittel **3D drehen** ziehen Sie die Lichter als Sonnen über den Kreis; mit gedrückter `Umschalt`-Taste ändern Sie ihren Abstand (ganz hinaus = unendlich weit, wie die Sonne).

**Register Szene**

| Feld | Wirkung | Bereich (Vorgabe) |
|---|---|---|
| **Gruppe «Kamera»** | | |
| **Abstand:** | Abstand der Kamera vom Ziel; näher = stärker perspektivisch. Nicht bei Parallelprojektion. | 10 bis 100000 mm (800 mm) |
| **Schwenken:** | Kamera seitlich um das Ziel; positiv = Kamera nach rechts. | −180 bis 180° (0°) |
| **Neigen:** | Kamera auf und ab; positiv = Kamera nach oben. | −89 bis 89° (0°) |
| **Parallelprojektion (ohne Fluchtpunkt)** | Bild ohne Fluchtpunkt: parallele Kanten bleiben parallel. | ein/aus (aus) |
| **Blende (Tiefenschärfe):** | Blendendurchmesser; über 0 ist nur die Schärfeebene scharf, davor und dahinter wird es unscharf. Nicht bei Parallelprojektion. | 0 bis 200 mm (0 = keine Tiefenschärfe) |
| **Schärfeebene:** | Lage der scharfen Ebene vor (−) oder hinter (+) dem Ziel. Nur mit **Blende** über 0. | −5000 bis 5000 mm (0 mm) |
| **Überstrahlen:** | Helle Stellen strahlen in ihre Umgebung über. | 0 bis 200 % (20 %) |
| **Sternfilter:** | Sternförmige Strahlen auf Glanzpunkten. | 0 bis 200 % (0 %) |
| **Gruppe «Umgebung»** | Was sich in der Szene spiegelt und sie von rundum beleuchtet. | |
| **Ohne HDRI (Fotostudio oder Himmel)** | Knopf: entfernt das HDRI; statt eines Umgebungsfotos ein gerechnetes Fotostudio mit Softboxen oder ein Himmel zum Stand der Sonne. | |
| Kategorie, Suchfeld **Suchen**, Liste | HDRI-Umgebungen (Rundum-Fotos); Auswahl und Suche wie im Register **Material**, Kategorien z. B. Studio, Draussen, Innenraum. Ein Klick setzt das HDRI; es spiegelt sich und beleuchtet die Szene. | (kein HDRI) |
| **Weitere HDRIs …** | Öffnet den Dialog **HDRI-Umgebungen herunterladen** (Poly Haven). | |
| **Drehung:** | Dreht das HDRI um die Senkrechte zur Seite. Nur mit HDRI. | −360 bis 360° (0°) |
| **Stärke:** | Helligkeit des HDRI. Nur mit HDRI. | 0 bis 1000 % (100 %) |
| **Ohne HDRI:** | **Fotostudio** oder **Himmel (Stand der Sonne)**; den Sonnenstand gibt die erste Sonne unter den Lichtern. Nur ohne HDRI. | Fotostudio, Himmel (Stand der Sonne) (Fotostudio) |
| **Dunst:** | Nur beim Himmel: 2 = klar, 10 = diesig. | 2,0 bis 10,0 (3,0) |
| **Bewölkung:** | Nur beim Himmel. | 0 bis 100 % (0 %) |
| **Wände:** | Nur beim Fotostudio: Farbe der Wände. | Farbfeld (#70747e, Grau) |
| **Boden:** | Nur beim Fotostudio: Farbe des Bodens. | Farbfeld (#e2e5ec, Hellgrau) |
| **Gruppe «Seite»** | Die Seite liegt wie ein Boden unter dem tiefsten Punkt der Körper. | |
| **Schatten auf die Seite werfen** | Die Körper werfen einen Schatten auf die Seite. | ein/aus (ein) |
| **Deckkraft:** | Deckkraft dieses Schattens. Nur wenn das Feld darüber eingeschaltet ist. | 0 bis 100 % (55 %) |
| **Abstand zur Seite:** | Die Seite liegt so viele mm unter dem tiefsten Punkt. Nur wenn **Schatten auf die Seite werfen** eingeschaltet ist. | 0 bis 1000 mm (0 mm) |
| **Gruppe «Rechnen»** | | |
| **Qualität:** | **Entwurf**: 1 Abtastwert je Bildpunkt, 3 Lichtsprünge, ohne Umgebungsverdeckung. **Normal**: 16 Abtastwerte, 6 Lichtsprünge. **Hoch**: 64 Abtastwerte, 10 Lichtsprünge. In der Ansicht rechnet TANGENTA viermal so viele Abtastwerte und macht das Bild schrittweise feiner. | Entwurf, Normal, Hoch (Normal) |
| **Gruppe «Druck und Export»** | Siehe auch [3D in Druck und Export](#print-3d). | |
| **Ausgabe:** | **Raster hochauflösend**: das gerechnete Bild in Ausgabeauflösung. **Vektor vereinfacht**: flache, nach dem Licht schattierte Flächen statt eines Bildes, der Schatten in Stufen; nur für deckende, nicht spiegelnde Szenen ohne Glas, Feuer und Tiefenschärfe, sonst wird das Bild ausgegeben. | Raster hochauflösend, Vektor vereinfacht (Raster hochauflösend) |
| **Auflösung höchstens:** | PDF, SVG und EPS rechnen das 3D-Bild in dieser Auflösung, Drucker und Bilder mit weniger dpi in ihrer eigenen. Bei 600 dpi sind im Druck keine Bildpunkte mehr zu sehen. Nur bei **Raster hochauflösend**. | 72 bis 2400 dpi, Schritt 100 (600 dpi) |
| **Abtastwerte:** | Abtastwerte je Bildpunkt für Druck und Export; mehr = ruhigere weiche Schatten und ruhigeres Glas, aber länger. 0 = **wie Qualität**. Nur bei **Raster hochauflösend**. | 0 bis 4096, Schritt 16 (wie Qualität) |
| **Kanten als Vektorpfad (scharf in jeder Vergrösserung)** | Die Körper werden in PDF, SVG und im Druck mit ihrem Umriss als Vektorpfad beschnitten; Schatten auf der Seite und Schein bleiben weich. Nur bei **Raster hochauflösend**. | ein/aus (ein) |

Unter dem Register steht der Hinweis: Den Rechenweg (Grafikkarte oder CPU) wählen Sie unter **Extras > Optionen > Global > 3D**.

Mehr dazu: [3D in Druck und Export](#print-3d), [Materialien und Umgebungen herunterladen](#dlg-material-download), [Echtes 3D](#docker-3d).

### Materialien und Umgebungen herunterladen {#dlg-material-download}

In der Materialbibliothek des Andockfensters **3D** holen **Weitere Materialien …** bzw. **Weitere HDRIs …** (bei den Umgebungen) zusätzliche Oberflächen aus dem Internet. Der Dialog heisst **Materialien herunterladen** bzw. **HDRI-Umgebungen herunterladen**.

| Feld | Wirkung |
|---|---|
| **Quelle:** | **ambientCG** (nur Materialien) oder **Poly Haven**; alle Inhalte sind frei verwendbar (CC0) |
| Suchfeld und **Suchen** | Suchwort auf Englisch, z. B. wood, marble, metal bzw. studio, sunset, forest |
| Liste | die Treffer mit Vorschaubild; markieren Sie einen oder mehrere |
| **Mehr laden** | holt weitere Treffer |
| **Auflösung:** | **1K**, **2K** oder **4K**: 1K reicht für die meisten Objekte auf der Seite, 4K für grosse Flächen im Druck |
| **Herunterladen** | lädt die markierten Einträge und legt sie in der Bibliothek ab |

Ein Balken zeigt den Fortschritt, darunter steht das Ergebnis. Im Kontextmenü der Bibliothek entfernt **Aus der Bibliothek entfernen** einen heruntergeladenen Eintrag wieder, die Quelle steht im Tooltip.

### 3D in Druck und Export {#print-3d}

Auf dem Bildschirm sehen Sie das 3D-Objekt in Bildschirmauflösung. Beim Drucken und beim Export als PDF, SVG, EPS oder Bild rechnet TANGENTA es neu, so fein wie die Ausgabe es braucht – im Druck sind keine Bildpunkte zu sehen:

- **PDF, SVG und EPS** bekommen das Bild in der **Auflösung höchstens** der Szene (Vorgabe 600 dpi). **Drucker** und **Bilder** (PNG, JPEG, TIFF …) bekommen ihre eigene Auflösung, höchstens die der Szene.
- **Kanten als Vektorpfad**: In PDF, SVG, EPS und im Druck werden die Körper mit ihrem Umriss als Vektorpfad beschnitten. Die Kante gegen die Seite bleibt deshalb in jeder Vergrösserung scharf. Schatten auf der Seite, Schein und Flammen gehören nicht zum Umriss: Sie bleiben weich und werden nicht abgeschnitten. Bei Tiefenschärfe (Blende) sind die Kanten gewollt unscharf; dann gibt es keinen Beschnitt.
- Grosse Bilder werden in Kacheln gerechnet und als mehrere Bilder ins PDF geschrieben; der Arbeitsspeicher bleibt so klein, auch bei 1200 dpi und mehr. Sehr grosse Objekte werden auf höchstens 400 Megapixel begrenzt.
- Während der Rechnung zeigt ein Fenster den Fortschritt; **Abbrechen** beendet den Druck oder Export, ohne eine halbe Datei zu schreiben.
- Das Ergebnis bleibt gemerkt: Ein zweiter Export derselben Szene in derselben Auflösung rechnet nicht noch einmal.

Die Einstellungen finden Sie im Andockfenster **3D**, Register **Szene**, Gruppe **Druck und Export**:

| Feld | Wirkung |
|---|---|
| **Ausgabe** | **Raster hochauflösend**: das gerechnete Bild wie oben. **Vektor vereinfacht**: nur Vektorflächen, siehe unten |
| **Auflösung höchstens** | Auflösung des 3D-Bildes in PDF, SVG und EPS, Obergrenze für Drucker und Bilder (72 bis 2400 dpi) |
| **Abtastwerte** | Abtastwerte je Bildpunkt für Druck und Export; **wie Qualität** nimmt die Qualitätsstufe der Szene. Mehr Abtastwerte machen weiche Schatten und Glas ruhiger, dauern aber länger. |
| **Kanten als Vektorpfad** | Körper mit ihrem Umriss beschneiden (aus: das 3D-Bild wird unverändert ausgegeben) |

Tipp: Für Plakate und grosse Drucke genügen meist 600 dpi; die scharfe Kante kommt vom Vektorpfad, nicht von der Auflösung.

**Vektor vereinfacht** gibt das 3D-Objekt ganz ohne Bild aus: Die Körper zerfallen in Flächen gleicher Ausrichtung, jede Fläche wird nach den Lichtern der Szene in einer Farbe schattiert, benachbarte Flächen gleicher Farbe werden zusammengefasst. Gerade Seiten werden so je eine Fläche, Rundungen werden zu Bändern. Der Schatten auf der Seite wird zu drei halb durchsichtigen Stufen. Das eignet sich für Schneideplotter, Siebdruck, Logos und Dateien, die klein bleiben sollen. Spiegelungen, Glanzlichter, Muster im Detail und Schlagschatten der Körper aufeinander fehlen. Szenen mit Glas, Spiegelung, Feuer oder Tiefenschärfe gehen nicht als Vektor; sie werden weiterhin als Bild ausgegeben. Auf dem Bildschirm bleibt die gerechnete Ansicht.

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

## Abschrägung {#dlg-bevel}

**Effekte > Abschrägung …** gibt der ausgewählten Fläche eine plastisch beleuchtete Kante.

| Feld | Wirkung |
|---|---|
| **Stil:** | **Keine**, **Weiche Kante** oder **Relief** |
| **Versatz:** | **Bis Mitte** oder ein fester **Abstand:** in mm vom Rand |
| **Intensität:** | Stärke von Licht und Schatten |
| **Lichtrichtung:** | aus welcher Richtung das Licht fällt (0 bis 360°) |
| **Lichthöhe:** | wie hoch das Licht steht (1 bis 89°) |

## SuperClip {#superclip}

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

## Schweizer QR-Rechnung {#dlg-qrbill}

**Bearbeiten > Schweizer QR-Rechnung …** setzt den Zahlteil mit Empfangsschein an den unteren Rand der Seite: 210 × 105 mm, Empfangsschein 62 mm, Zahlteil 148 mm, Swiss QR Code 46 × 46 mm mit Schweizerkreuz, Schriftgrössen und Überschriften genau nach den Vorgaben der SIX (Implementation Guidelines 2.4, Style Guide 1.1). Alles ist Vektor: Der QR-Code bleibt beim Drucken scharf, die Beschriftung ist im PDF echte, durchsuchbare Schrift. Ein Doppelklick auf die QR-Rechnung oder **QR-Rechnung bearbeiten …** in der Eigenschaftsleiste öffnet den Dialog wieder.

| Registerkarte | Inhalt |
|---|---|
| **Zahlungsempfänger** | Schalter **Zahlungsempfänger aus den Optionen** mit den Knöpfen **In den Optionen eintragen …**, **Aus den Optionen übernehmen** und **In den Optionen speichern** (siehe unten); Gruppe **Konto und Adresse**: **IBAN:** (IBAN oder QR-IBAN aus der Schweiz oder Liechtenstein), Name, Strasse und Nummer, PLZ und Ort, Land – so, wie das Konto bei der Bank lautet |
| **Zahlungspflichtiger** | Gruppe **Zahlbar durch**: Adresse des Zahlers; leer lassen ergibt ein Feld zum Ausfüllen von Hand |
| **Betrag und Referenz** | Gruppe **Betrag und Währung**: **Währung:** CHF oder EUR, **Betrag:** (leer lassen, wenn der Zahler ihn selbst einträgt); Gruppe **Referenz**: **Referenzart:** und **Referenz:** |
| **Mitteilung** | **Mitteilung:** (z. B. die Rechnungsnummer), **Rechnungsinfo:** (Rechnungsinformationen für die Buchhaltung, beginnen mit `//`); Gruppe **Alternative Verfahren**: bis zu zwei (z. B. eBill) |
| **Darstellung** | **Sprache:**, **Schrift:** (Arial, Helvetica, Frutiger oder Liberation Sans), **Trennlinien:**, weisser Hintergrund |

Rechts zeigt der Dialog die Vorschau des Zahlteils und darunter, was noch fehlt oder nicht stimmt. Jedes Feld wird schon beim Tippen geprüft: Ein falsches oder fehlendes Feld hat einen roten Rahmen und am Ende ein rotes Zeichen, dessen Kurzinfo den Grund nennt; eine gültige IBAN bekommt ein grünes Häkchen. Ist die QR-Rechnung gültig, nennt der Dialog Version und Grösse des QR-Codes.

### Zahlungsempfänger aus den Optionen

Konto und Adresse Ihrer Firma tragen Sie am besten einmal unter **Extras > Optionen > Global > QR-Rechnung** ein (siehe [Optionen](13-anpassen.md#dlg-options-qrbill)). Eine QR-Rechnung mit **Zahlungsempfänger aus den Optionen** zeigt und druckt dann diese Angaben; im Dialog sind die Felder blau und gesperrt. Ändern Sie die Optionen später (neue Adresse, anderes Konto), folgen alle diese QR-Rechnungen sofort.

- Neu eingefügte QR-Rechnungen haben den Schalter eingeschaltet, sobald in den Optionen Konto oder Adresse stehen. Auch die mitgelieferte Rechnungsvorlage verwendet die Angaben aus den Optionen.
- Sind die Optionen leer, zeigt die QR-Rechnung statt des QR-Codes «Zahlungsempfänger fehlt – Extras › Optionen › Global › QR-Rechnung». Dasselbe meldet die Statusleiste nach dem Öffnen des Dokuments und solange die QR-Rechnung ausgewählt ist. Im Dialog öffnet **In den Optionen eintragen …** direkt die richtige Seite; danach zeigt der Dialog die neuen Angaben.
- Die Vorschaubilder der mitgelieferten Vorlagen entstehen ohne Ihre Angaben: Dort steht an der Stelle des QR-Codes ein graues **Muster**.
- **Aus den Optionen übernehmen** setzt die Angaben aus den Optionen als feste Angaben dieser einen QR-Rechnung ein. Der Schalter bleibt aus, spätere Änderungen der Optionen gelten für sie nicht.
- **In den Optionen speichern** legt Konto und Adresse dieser QR-Rechnung in den Optionen ab und schaltet den Schalter ein. Der Knopf ist grau, solange der Schalter an ist, solange die Angaben unvollständig oder ungültig sind («Erst gültige Angaben eintragen») und wenn genau diese Angaben schon in den Optionen stehen («Die Angaben stehen schon so in den Optionen»); die Kurzinfo des Knopfs nennt jeweils den Grund. Ebenso ist **Aus den Optionen übernehmen** grau, solange in den Optionen nichts steht.
- Schalter ausschalten: Die QR-Rechnung verwendet wieder ihre eigenen Angaben; hatte sie keine, bleiben die aus den Optionen als eigene stehen. Den Schalter gibt es auch in der Eigenschaftsleiste.

**Dokumente weitergeben:** Beim Speichern schreibt TANGENTA die verwendeten Angaben als Kopie in die Datei; PDF und Druck enthalten sie ohnehin, im Zahlteil wie im QR-Code. Öffnet jemand die `.vek`-Datei auf einem anderen Rechner, gilt:

| Auf dem anderen Rechner | Die QR-Rechnung zeigt |
|---|---|
| Schalter an, dort stehen Angaben in den Optionen | die Angaben aus den Optionen **dieses** Rechners – sie haben Vorrang |
| Schalter an, dort sind die Optionen leer | die mitgespeicherte Kopie, also dieselbe Rechnung wie beim Absender |
| Schalter aus | immer die eigenen Angaben der QR-Rechnung, die Optionen zählen nicht |

Soll eine Rechnung beim Empfänger genau so bleiben (zum Beispiel für eine Buchhaltung, die selbst auch QR-Rechnungen schreibt), schalten Sie vor dem Weitergeben **Zahlungsempfänger aus den Optionen** aus.

### Betrag aus einer Tabelle {#dlg-qrbill-cell}

Neben jedem Feld steht ein Tabellensymbol (**Aus Tabelle …**). Es öffnet eine Übersicht der Tabellen im Dokument; klicken Sie die Zelle an, deren Wert in die QR-Rechnung kommt. Für den Betrag ist die unterste Zahl der rechten Spalte schon gewählt – meist das Total. Das Feld zeigt dann blau, aus welcher Tabelle und Zelle der Wert stammt.

Der Dialog **Wert aus Tabelle** zeigt oben unter **Tabelle:** die Tabellen des Dokuments, darunter die Zellen der gewählten Tabelle. Klicken Sie die Zelle an; unter der Tabelle stehen ihre Adresse und ihr Wert, zum Beispiel «Zelle D7: …». **OK** oder ein Doppelklick übernimmt sie. Enthält das Dokument keine Tabelle, meldet der Dialog das und **OK** bleibt grau.

Ändern Sie danach eine Menge oder einen Preis in der Tabelle, rechnet die Tabelle das Total neu, und Betrag und QR-Code folgen sofort. Das Symbol neben einem verknüpften Feld löst die Verknüpfung wieder. Wird die Tabelle gelöscht, zeigt die QR-Rechnung eine Warnung statt des QR-Codes.

### Seriendruck und Datumsfelder

Alle Felder dürfen Seriendruckfelder wie `{Name}` oder `{Betrag}` enthalten. **Datei > Seriendruck …** setzt je Datensatz die Werte ein – so entsteht für jede Rechnung ein eigener QR-Code mit dem richtigen Betrag und Zahler. Ohne Datensatz zeigt die QR-Rechnung, welche Felder noch keinen Wert haben. Datumsfelder wie `[YY][MM][DD]` füllt TANGENTA beim Öffnen einer Vorlage aus, auch in der QR-Rechnung.

### Regeln, die TANGENTA prüft

- Die IBAN muss mit CH oder LI beginnen, 21 Zeichen haben und die richtige Prüfziffer.
- Eine **QR-IBAN** (Institut 30000–31999) geht nur mit der **QR-Referenz** (QRR, 27 Ziffern mit Prüfziffer) und nur in CHF. Eine gewöhnliche IBAN geht mit der **Creditor Reference** (SCOR, beginnt mit RF) oder **ohne Referenz** (NON). **Prüfziffer ergänzen** füllt eine Rechnungsnummer zur gültigen Referenz auf.
- Adressen sind strukturiert: Name, PLZ, Ort und Land sind Pflicht (Name höchstens 70, Ort höchstens 35 Zeichen).
- Mitteilung und Rechnungsinformationen zusammen höchstens 140 Zeichen; erlaubt sind lateinische Buchstaben mit Akzenten, Ziffern und die üblichen Satzzeichen, nicht aber typografische Anführungszeichen oder Gedankenstriche.
- Der Betrag liegt zwischen 0.01 und 999 999 999.99; 0.00 nur zusammen mit der Mitteilung «NICHT ZUR ZAHLUNG VERWENDEN».

Eine ungültige QR-Rechnung zeigt statt des QR-Codes einen roten Rahmen mit den Gründen, auf dem Bildschirm wie im Druck. **Als PDF freigeben** meldet sie in der Vorabkontrolle als Problem, ebenso eine skalierte QR-Rechnung: Sie muss in Originalgrösse gedruckt werden.

### Darstellung

| Einstellung | Wirkung |
|---|---|
| **Sprache:** | **Sprache der Seite** übernimmt die Sprache des Dokuments bzw. der Sprachfassung der Seite (sonst die der Oberfläche); oder fest Deutsch, Französisch, Italienisch, Englisch, Rätoromanisch |
| **Trennlinien:** | **Ohne Trennlinien** für vorperforiertes Papier; **mit Schere** oder **mit Hinweis «Vor der Einzahlung abzutrennen»**, wenn die Rechnung als PDF verschickt wird |
| **Weisser Hintergrund** | deckt Farben und Bilder unter dem Zahlteil ab |

Sprache, Währung, Trennlinien, Schrift und Hintergrund lassen sich auch direkt in der Eigenschaftsleiste umstellen, ein fester Betrag ebenso.

> **Tipp:** Die mitgelieferte Vorlage **Rechnung und Offerte (mit QR-Zahlteil)** (Datei > Neu aus Vorlage …, Kategorie Büro) enthält eine QR-Rechnung, deren Betrag mit dem Total der Positionstabelle verknüpft ist. Konto und Adresse kommen aus den Optionen, der Zahler ist ein Beispiel.

### Schritt für Schritt: Rechnung mit QR-Zahlteil {#qrbill-steps}

1. **Optionen ausfüllen:** **Extras > Optionen …**, Seite **Global > QR-Rechnung**. Tragen Sie Konto (IBAN oder QR-IBAN), Name, Strasse, Hausnummer, PLZ, Ort und Land ein – genau so, wie das Konto bei der Bank lautet. TANGENTA prüft jedes Feld sofort; «✔ Vollständig und gültig» heisst, alles passt. Mit **OK** speichern. Das ist nur einmal nötig.
2. **Vorlage wählen:** **Datei > Neu aus Vorlage …**, Kategorie **Büro**, Vorlage **Rechnung und Offerte (mit QR-Zahlteil)**. Der Zahlteil unten auf der Rechnung zeigt schon Ihr Konto und Ihre Adresse. Briefkopf, Absenderzeile und Fusszeile sind gewöhnlicher Text: Ersetzen Sie dort das Beispiel durch Ihre Angaben.
3. **Zahler und Betrag:** Ein Doppelklick auf den Zahlteil öffnet den Dialog. Auf der Registerkarte **Zahlungspflichtiger** die Adresse des Kunden eintragen, unter **Mitteilung** die Rechnungsnummer. Der Betrag ist mit dem Total der Positionstabelle verknüpft: Ändern Sie Mengen oder Preise in der Tabelle, folgen Betrag und QR-Code. Mit einer QR-IBAN wählen Sie unter **Betrag und Referenz** die Referenzart **QR-Referenz** und machen die Rechnungsnummer mit **Prüfziffer ergänzen** zur gültigen Referenz.
4. **Prüfen:** Unter der Vorschau muss «Die QR-Rechnung ist gültig» stehen. Rote Felder und das rote Zeichen am Feldende nennen, was noch fehlt oder nicht stimmt.
5. **PDF oder Druck:** **Datei > Als PDF freigeben …** für den Versand per E-Mail, **Datei > Drucken …** für Papier. Die Vorabkontrolle meldet eine ungültige oder skalierte QR-Rechnung.

> **Achtung:**
>
> - **Perforation:** Für vorperforiertes Papier unter **Darstellung** «Ohne Trennlinien» wählen. Für PDF und Ausdrucke auf gewöhnlichem Papier gehören die Trennlinien dazu («mit Schere» oder «mit Hinweis»), damit der Zahler den Zahlteil sauber abtrennen kann.
> - **Papier und Drucker:** Immer in Originalgrösse drucken (100 %, nicht «An Seite anpassen»), auf weisses A4-Papier; der Zahlteil sitzt am unteren Rand der Seite und darf weder verschoben noch skaliert werden.
> - **QR-IBAN nur mit QR-Referenz:** Eine QR-IBAN (Institut 30000–31999) geht nur mit der QR-Referenz und nur in CHF; eine gewöhnliche IBAN mit der Creditor Reference oder ohne Referenz.

## Fotomosaik und Punktraster {#dlg-mosaic}

**Effekte > Fotomosaik …** baut ein ausgewähltes Bild aus den Bildern eines Ordners neu auf, **Effekte > Punktraster …** als Vektorraster aus Kreisen, Quadraten oder einer zweiten ausgewählten Form. Die Effekte unter **Effekte > Anpassen** und **Effekte > Korrektur** wirken auf Bilder; sie beschreibt das Kapitel [Bitmaps](08-bitmaps.md#dlg-color-corrections).

### Fotomosaik {#dlg-photo-mosaic}

**Effekte > Fotomosaik …** (ein Bild ausgewählt):

| Feld | Wirkung |
|---|---|
| **Bildbibliothek:** | Ordner mit den Bildern für die Kacheln (**Durchsuchen …**); darunter steht, wie viele Bilder gefunden wurden |
| **Spalten:**, **Zeilen:** | Anzahl Kacheln; **Automatisch** bei den Zeilen ergibt quadratische Zellen aus dem Seitenverhältnis |
| **Farbangleichung:** | verschiebt die Kacheln zur Farbe der Vorlage hin |
| **Wiederholungen:** | wie oft dasselbe Bild höchstens vorkommt (**Beliebig** = ohne Grenze) |
| **Gleiche Bilder nicht nebeneinander** | vermeidet gleiche Kacheln als Nachbarn |
| **Ausgabe:** | **Gruppe aus Bildern** (jede Kachel ein eigenes Bild) oder **Ein Bild** |
| **Kachelauflösung:** | Breite einer Kachel in Pixeln |
| **Original ersetzen** | das Ausgangsbild wird durch das Mosaik ersetzt |

Die Vorschau zeigt das Mosaik; sie wächst mit dem Fenster. Je mehr und je verschiedenfarbigere Bilder der Ordner enthält, desto genauer trifft das Mosaik die Vorlage.

### Punktraster {#dlg-pointillize}

**Effekte > Punktraster …** (ein Bild ausgewählt, für **Eigene Form** dazu ein zweites Objekt):

| Feld | Wirkung |
|---|---|
| **Form:** | **Kreis**, **Quadrat** oder **Eigene Form** (zusammen mit dem Bild ein zweites Objekt auswählen; dessen Form wird verwendet) |
| **Verfahren:** | **Farbe**, **Grösse nach Helligkeit** oder **Farbe und Grösse** |
| **Rasterweite:** | Abstand der Rasterpunkte (Dichte) |
| **Skalierung:**, **Kleinste Grösse:** | Grösse der Formen in % der Rasterweite bzw. kleinste Form bei der Grössenmodulation |
| **Rasterwinkel:**, **Drehung der Formen:** | Winkel des Rasters und der einzelnen Formen |
| **Zufallsversatz:** | zufälliger Versatz der Punkte in % der Rasterweite |
| **Farben begrenzen:** | Anzahl Farben (**Alle** = ohne Grenze) |
| **Farbe:** | Farbe der Formen beim Verfahren **Grösse nach Helligkeit** |
| **Helle Stellen gross** | kehrt die Grössenmodulation um (nicht beim Verfahren **Farbe**) |
| **Ergebnis:** | **Einzelne Objekte**, **Je Farbe eine Gruppe** oder **Je Farbe ein Objekt** |
| **Original behalten** | das Bild bleibt unter dem Raster liegen |
