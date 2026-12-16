# Werkzeuge

Dieses Kapitel beschreibt alle Werkzeuge der Leiste **Hilfsmittel** am linken Fensterrand: was sie tun, wie Sie sie mit Maus und Zusatztasten bedienen und welche Einstellungen die Eigenschaftsleiste dazu anbietet.

[Video: TANGENTA Grundlagen für Einsteiger – alle wichtigen Werkzeuge in einem Kurs](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## Die Hilfsmittel-Leiste

<!-- Bild: Hilfsmittel-Leiste mit aufgeklapptem Ausklappmenü -->

- Ein Knopf mit kleinem Dreieck ist ein **Ausklappmenü**: Klicken Sie auf das Dreieck oder halten Sie die Maustaste gedrückt, um die übrigen Werkzeuge der Gruppe zu sehen. Der Knopf zeigt danach das zuletzt gewählte Werkzeug.
- Die meisten Werkzeuge haben ein Tastenkürzel (siehe Tabelle). Weitere Kürzel vergeben Sie unter **Extras > Optionen …** bei den Befehlen der Gruppe «Hilfsmittel».
- Die `Leertaste` wechselt in der Zeichenfläche zwischen **Auswahl** und dem zuletzt benutzten Zeichenwerkzeug (Rechteck, Ellipse, Polygon, Stern, Komplexer Stern, Spirale, Millimeterpapier, Freihand, 2-Punkt-Linie, Bézier, Künstlerische Medien).
- Die **Eigenschaftsleiste** oben passt sich dem aktiven Werkzeug und der Auswahl an. Die meisten Einstellungen gelten für neue Objekte und, wenn etwas ausgewählt ist, auch für die Auswahl.
- Ganz unten in der Leiste öffnet der Knopf **Bildersuche** die Suche nach freien Fotos und Symbolen (siehe [Bildersuche](10-bildersuche.md)). Er ist kein Werkzeug.

| Werkzeug | Taste |
|---|---|
| Auswahl | `Leertaste` (Wechsel) |
| Form | `F10` |
| Radierer | `X` |
| Zoom / Schwenken | `Z` / `H` |
| Freihand | `F5` |
| Künstlerische Medien | `I` |
| Smart-Zeichnen | `Umschalt+S` |
| Rechteck / Ellipse | `F6` / `F7` |
| Polygon / Millimeterpapier / Spirale | `Y` / `D` / `A` |
| Text | `F8` |
| Interaktive Füllung / Maschenfüllung | `G` / `M` |

## Auswahl {#tool-pick}

Mit dem Werkzeug **Auswahl** wählen, verschieben, skalieren, drehen und neigen Sie Objekte.

- **Klick** auf ein Objekt wählt es aus, `Umschalt`+Klick fügt es hinzu oder nimmt es aus der Auswahl.
- `Strg`+Klick wählt ein einzelnes Objekt innerhalb einer Gruppe, ohne die Gruppe aufzulösen (bei der Belegung «Windows-Standard» nicht, dort dupliziert `Strg` beim Ziehen).
- **Ziehen im Leeren** zieht einen Auswahlrahmen auf. Gewählt werden nur Objekte, die ganz im Rahmen liegen. Mit `Umschalt` kommen sie zur bestehenden Auswahl dazu.
- **Ziehen eines Objekts** verschiebt die Auswahl. Während des Ziehens bleibt das Original stehen, die neue Lage erscheint als blauer Umriss.
- **Eckgriffe** skalieren proportional, **Seitengriffe** nur in eine Richtung.
- Ein **zweiter Klick** auf die Auswahl schaltet in den Dreh- und Neigemodus: Eckgriffe drehen um den Drehpunkt ⊙ (verschiebbar), Seitengriffe neigen.
- `Esc` hebt die Auswahl auf. Ein Doppelklick auf Text öffnet ihn mit dem Textwerkzeug.

| Zusatztaste | Wirkung |
|---|---|
| `Strg` beim Verschieben | nur waagrecht oder senkrecht |
| `Umschalt` beim Skalieren | vom Mittelpunkt aus |
| `Strg` beim Skalieren | in 100-%-Schritten (über die Gegenseite gezogen: spiegeln) |
| `Strg` beim Drehen | in 15°-Schritten |
| Rechtsklick während des Ziehens | Original bleibt, beim Loslassen entsteht eine Kopie |
| `Leertaste` während des Ziehens | stempelt sofort eine Kopie und zieht weiter |

Mit der **rechten Maustaste** auf ein Objekt öffnen Sie das Kontextmenü. Ziehen Sie dagegen mit gedrückter rechter Maustaste, fragt beim Loslassen ein Menü: **Hierher verschieben**, **Hierher kopieren**, **Füllung hierher kopieren**, **Kontur hierher kopieren**, **Alle Eigenschaften hierher kopieren**, **SuperClip innen** oder **Abbrechen**.

Ohne Auswahl zeigt die Eigenschaftsleiste die Seite (Papierformat, Ausrichtung, Einheiten, Verschiebungs- und Duplikatabstand), mit Auswahl Lage, Grösse, Skalierung, Drehwinkel, Spiegeln und die Felder des Objekttyps. Alles Weitere zum Auswählen und Transformieren steht im Kapitel [Objekte](04-objekte.md).

> **Tipp:** Unter **Extras > Optionen …**, Seite **Arbeitsbereich > Hilfsmittelpalette > Hilfsmittel 'Auswahl'**, stellen Sie die Belegung von `Strg` und `Umschalt` um: «Klassisch» (`Strg` = Beschränkung, `Umschalt` = von der Mitte) oder «Windows-Standard» (`Strg` = Original duplizieren, `Umschalt` = Beschränkung, `Alt` = von der Mitte). Dort finden Sie auch das Fadenkreuz und «Alle Objekte als gefüllt betrachten».

[Video: Das Auswahlwerkzeug – skalieren, spiegeln, drehen, neigen, duplizieren](https://www.youtube.com/watch?v=NiArYGaMrtI)

## Form und Formgebungswerkzeuge {#tool-shape}

### Form

Das Werkzeug **Form** (`F10`) bearbeitet die Knoten einer Kurve. Wählen Sie eine Kurve aus und schalten Sie auf Form, oder klicken Sie mit Form direkt auf ein Objekt.

<!-- Bild: Werkzeug Form mit Knoten und Steuerpunkten -->

- Knoten anklicken und ziehen verschiebt ihn; `Umschalt` ergänzt die Auswahl, ein Rahmen im Leeren wählt mehrere Knoten. `Strg` beschränkt auf waagrecht/senkrecht.
- An gewählten Knoten erscheinen die Steuerpunkte; ziehen Sie sie, um die Kurve zu formen.
- Ein Segment ziehen verbiegt es; ein gerades Segment wird dabei zur Kurve. Das gilt auch für den Umriss eines Bildes: Doppelklick auf die Kante fügt einen Knoten ein, Ziehen der Kante beschneidet das Bild entlang einer Welle oder eines Bogens.
- Doppelklick auf die Linie fügt einen Knoten ein, Doppelklick auf einen Knoten löscht ihn. `Entf` löscht die gewählten Knoten.
- Rechtsklick auf einen Knoten öffnet das Knotenmenü.
- **Bearbeiten > Alles auswählen > Knoten** (`Strg+Umschalt+Alt+A`) wählt alle Knoten der Kurve.

Die Eigenschaftsleiste zeigt die Knotenbefehle: **Knoten hinzufügen**, **Knoten löschen**, **In Linie umwandeln**, **In Kurve umwandeln**, **Spitzer Knoten**, **Glatter Knoten**, **Symmetrischer Knoten**, **Kurve schliessen/öffnen**, **Richtung umkehren**, dazu **Knoten strecken und skalieren**, **Knoten drehen oder neigen**, **Knoten waagrecht spiegeln** und **Knoten senkrecht spiegeln** sowie die Anzeige «… von … Knoten gewählt».

Grundformen bearbeitet Form direkt, ohne sie in Kurven umzuwandeln:

- **Rechteck:** Eckknoten ziehen rundet die Ecken (alle oder nur eine, wenn «Alle Ecken gleich» aus ist).
- **Ellipse:** Knoten nach innen ziehen ergibt ein Kreissegment, nach aussen einen Bogen (`Strg`: 15°-Schritte).
- **Polygon und Stern:** einen Knoten ziehen bewegt alle entsprechenden Knoten mit.

Bei einem Bild bearbeitet Form den Rahmen des Bildes; das Bild wird dadurch beschnitten. Ausführlich im Kapitel [Objekte](04-objekte.md), Abschnitt «Knoten bearbeiten mit Form».

[Video: Ornament-Bordüre aus einem Quadrat – Knoten drehen im Form-Werkzeug](https://www.youtube.com/watch?v=pE20JQipODE)

### Verschmieren, Wirbel, Anziehen, Abstossen, Verwischen, Aufrauen

Diese Werkzeuge im Ausklappmenü von Form verformen die ausgewählten Objekte mit einer runden Spitze, solange Sie ziehen oder die Maustaste halten. Ohne Auswahl wirken sie auf das Objekt unter der Maus. Grundformen und Text werden dabei zu Kurven.

| Werkzeug | Wirkung |
|---|---|
| Verschmieren | der Umriss folgt der Mausbewegung, weich auslaufend |
| Verwischen | wie Verschmieren, aber mit harter Spitze: zieht Ausbuchtungen |
| Wirbel | dreht den Umriss unter der Spitze, solange Sie die Taste halten |
| Anziehen | zieht den Umriss zur Mitte der Spitze |
| Abstossen | drückt den Umriss von der Mitte der Spitze weg |
| Aufrauen | macht die Kante unter der Spitze zackig |

In der Eigenschaftsleiste stellen Sie **Grösse der Spitze (Radius)** in mm und **Stärke** in % ein. Jeder Zug ist ein Rückgängig-Schritt.

## Freie Transformation {#tool-transform}

**Freie Transformation** liegt ebenfalls im Ausklappmenü von Form. Wählen Sie zuerst die Objekte aus. Ein Klick setzt den Drehpunkt, Ziehen transformiert die Auswahl um diesen Punkt. Den Modus wählen Sie in der Eigenschaftsleiste:

- **Freies Drehen**
- **Freies Spiegeln** – an der Geraden durch den Drehpunkt in Zugrichtung
- **Freies Skalieren**
- **Freies Neigen**

## Beschneiden, Messer, Radierer {#tool-crop}

### Beschneiden

1. Wählen Sie die Objekte, die beschnitten werden sollen (ohne Auswahl gilt es für alles auf der Seite).
2. Ziehen Sie mit **Beschneiden** einen Rahmen auf. Verschieben Sie ihn oder ändern Sie ihn an den Griffen; ausserhalb wird abgedunkelt.
3. Doppelklicken Sie in den Rahmen oder drücken Sie `Eingabe`. Was ganz ausserhalb liegt, verschwindet.

`Esc` löscht den Rahmen. In der Eigenschaftsleiste stehen Lage und Grösse des Zuschneiderahmens und der Knopf **Zuschneide-Markierungsrahmen löschen**.

### Messer

**Messer** teilt Objekte entlang einer Linie: Klick, Klick schneidet gerade, Ziehen schneidet frei. Jedes Objekt, das die Linie durchquert (bei einer Auswahl nur diese), zerfällt in zwei Teile. Unter **Extras > Optionen …**, Seite **Messer**, legen Sie fest, ob die Teile **Als ein Objekt belassen** werden und ob das Werkzeug das **Objekt automatisch schliessen** soll.

### Radierer

**Radierer** (`X`) entfernt entlang der Mausspur alles unter der Spitze aus den ausgewählten Objekten (ohne Auswahl aus allen getroffenen). Flächen bleiben ein Objekt. In der Eigenschaftsleiste: **Stärke des Radierers**, **Runde Spitze**, **Eckige Spitze**. In den Optionen (Seite **Hilfsmittel 'Radierer'**) gibt es zusätzlich **Knoten der resultierenden Objekte automatisch reduzieren**.

### Virtuelles Segment löschen

Ein Klick auf ein Linienstück löscht es bis zu den nächsten Schnittpunkten mit anderen Objekten oder mit sich selbst. Ein aufgezogener Rahmen löscht alle Stücke, die ganz darin liegen. Das Werkzeug wirkt auf Linien und Flächen aus Knoten, nicht auf Gruppen, Bilder oder Text.

[Video: Windrad-Logo aus Kreis und Pillen – Virtuelles Segment löschen und Smart-Füllung](https://www.youtube.com/watch?v=EVehL4Kwtvc)

## Zoom und Schwenken {#tool-zoom}

- **Zoom** (`Z`): Klick vergrössert, `Umschalt`+Klick oder Rechtsklick verkleinert, ein aufgezogener Rahmen zoomt auf diesen Bereich.
- **Schwenken** (`H`): Ziehen verschiebt die Ansicht.

Unabhängig vom Werkzeug zoomt das Mausrad, die mittlere Maustaste verschiebt die Ansicht. Unter **Extras > Optionen …**, Seite **Zoom/Schwenken**, legen Sie fest, ob die rechte Maustaste verkleinert oder ein Kontextmenü zeigt (**Vergrössern**, **Verkleinern**, **Seite einpassen**, **Zoom 100 %**). Mehr zur Ansicht im Kapitel [Oberfläche](02-oberflaeche.md).

## Kurven zeichnen {#tool-curve}

Das Ausklappmenü mit **Freihand** enthält alle Werkzeuge für Linien und Kurven. Fertige Kurven bearbeiten Sie mit [Form](#tool-shape).

### Freihand

**Freihand** (`F5`):

- Klick, Klick zeichnet eine gerade Linie vom ersten zum zweiten Punkt.
- Ziehen zeichnet eine freie Linie entlang der Maus.
- Ein Doppelklick am Ende einer Linie beginnt sofort das nächste Segment.
- Ein Klick auf ein Ende der ausgewählten Kurve setzt sie fort; endet die Fortsetzung auf dem anderen Ende, schliesst sich die Kurve.
- `Strg` rastet die Richtung in 15°-Schritten ein, `Esc` bricht ab.

Glättung und Grenzwerte stellen Sie unter **Extras > Optionen …**, Seite **Freihand/Bezier**, ein: **Freihandglättung**, **Eckengrenzwert**, **Geradengrenzwert**, **Autom. verbinden**.

[Video: Glatte Freihandlinien mit einer Einstellung – Freihandglättung](https://www.youtube.com/watch?v=Qrj84PMCOR0)

### 2-Punkt-Linie

Ziehen zeichnet eine gerade Strecke. `Strg` rastet in 15°-Schritten ein. Wie bei Freihand setzt ein Klick auf ein Ende der ausgewählten Kurve diese fort.

### LiveSketch {#tool-livesketch}

Zeichnen Sie wie mit dem Bleistift in mehreren Strichen. Ein Strich, den Sie innerhalb von etwa vier Sekunden nahe an der letzten Linie zeichnen, verbessert diese: Überzeichnen mittelt die Linie zwischen altem und neuem Strich, Weiterzeichnen an einem Ende verlängert sie. Nach einer Pause oder weit weg von der letzten Linie beginnt eine neue Kurve. Jede Verbesserung ist ein eigener Rückgängig-Schritt.

### Bézier

**Bézier** setzt Knoten für Knoten:

- Klick setzt einen spitzen Knoten, die Strecke dorthin ist gerade.
- Klicken und Ziehen setzt einen symmetrischen Knoten, die Strecke wird zur Kurve.
- Klick auf den ersten Knoten schliesst die Kurve.
- Doppelklick, `Eingabe` oder Werkzeugwechsel beendet die Kurve, `Esc` verwirft sie. Die `Leertaste` beendet die Kurve und wechselt zur Auswahl.
- Beginnt der erste Klick auf einem Ende der ausgewählten Kurve, wird sie fortgesetzt.

[Video: Logo gestalten: Lotus-Tropfen mit Bézier-Werkzeug und Verläufen](https://www.youtube.com/watch?v=WoF8l2iVe-w)

### Stift

**Stift** arbeitet wie Bézier, zeigt die entstehende Linie aber schon beim Zeichnen in der Farbe und Breite der Vorgabe-Kontur.

### Smart-Zeichnen

**Smart-Zeichnen** (`Umschalt+S`) erkennt Formen: Zeichnen Sie frei. Nach einer kurzen Verzögerung wird der Strich zu einer erkannten Grundform (Linie, Rechteck, Ellipse, Dreieck, Viereck) oder zu einer geglätteten Kurve. Solange die Verzögerung läuft, können Sie weiterzeichnen. Die Verzögerung stellen Sie unter **Extras > Optionen …**, Seite **Formerkennung**, ein.

### B-Spline

Klicks setzen Steuerpunkte, die Kurve läuft glatt an ihnen vorbei. Doppelklick oder `Eingabe` beendet, Klick auf den ersten Punkt schliesst, `Esc` verwirft.

[Video: Reiseflyer gestalten – Band aus B-Splines, Smart-Füllung, Foto im SuperClip](https://www.youtube.com/watch?v=76vrZ5WbWgU)

### Polylinie

Klicks setzen gerade Strecken, Ziehen zeichnet frei dazwischen. Doppelklick oder `Eingabe` beendet, Klick auf den Anfang schliesst, `Esc` verwirft.

### 3-Punkt-Kurve

1. Ziehen Sie eine Linie vom Anfang zum Ende der Kurve (`Strg`: 15°-Schritte).
2. Bewegen Sie die Maus, um die Wölbung zu bestimmen, und klicken Sie.

## Künstlerische Medien {#tool-artistic}

**Künstlerische Medien** (`I`, im Ausklappmenü von Freihand) zeichnet einen geglätteten Strich mit veränderlicher Breite. Die Kurve bleibt mit Form bearbeitbar, der Strich folgt ihr. Die Einstellungen gelten für neue Striche und für ausgewählte Medienstriche.

<!-- Bild: Eigenschaftsleiste Künstlerische Medien mit Pinselauswahl -->

Die Art wählen Sie in der Eigenschaftsleiste:

| Art | Wirkung |
|---|---|
| Voreinstellung | Strich mit Breitenverlauf; Form unter **Strichform** |
| Pinsel | eine Vorlage wird entlang des Pfads gestreckt (**Pinselstrich**, **Vorlage wiederholen statt strecken**) |
| Sprühdose | Objekte werden entlang des Pfads gesprüht (**Sprühliste**, **Grössenvariation**, **Abstand der Tupfer**, **Objekte je Tupfer**, **Zufällig drehen (sonst entlang des Pfads)**, **Versatz quer zum Pfad**, **Reihenfolge der Objekte**) |
| Kalligrafisch | feste Feder mit **Federwinkel** |
| Druck | Breite nach dem Druck des Grafikstifts; mit der Maus ändern Sie die Breite beim Zeichnen mit den Pfeiltasten auf/ab |

Für alle Arten gibt es **Freihandglättung** und **Strichbreite** (bei der Sprühdose **Grösse der Objekte**).

`Strg+K` (**Kombination aufheben**) zerlegt einen Pinsel- oder Sprühstrich in die farbigen Teile und den Pfad.

### Andockfenster Künstlerische Medien {#docker-artistic}

**Fenster > Andockfenster > Künstlerische Medien** zeigt die Strichbibliothek mit Vorschaubildern.

| Teil | Wirkung |
|---|---|
| Auswahl oben | **Zuletzt verwendet**, **Voreinstellungen**, **Pinsel**, **Sprühlisten** oder **Eigene Striche** |
| Liste | ein Klick wendet den Strich auf die ausgewählten Objekte an; die Statusleiste nennt ihn |
| **Anwenden** | wie ein Klick auf den markierten Strich |
| **Löschen** | löscht einen eigenen Strich aus der Bibliothek |
| **Gewählte Objekte speichern als:** | **Pinselstrich** (die Objekte werden entlang des Pfads gestreckt) oder **Sprühliste** (die Objekte werden entlang des Pfads gesprüht), mit **Name** und **Speichern**; dafür brauchen die Objekte eine Füllung oder Kontur |

Eigene Striche erscheinen danach unter **Eigene Striche** und in der Eigenschaftsleiste des Werkzeugs.

## Rechteck {#tool-rectangle}

- **Rechteck** (`F6`): Ziehen Sie das Rechteck auf. `Strg` ergibt ein Quadrat, `Umschalt` zeichnet vom Mittelpunkt aus. Start- und Endpunkt rasten ein. Danach ist wieder das Werkzeug Auswahl aktiv und das neue Rechteck ausgewählt.
- **3-Punkt-Rechteck**: Ziehen Sie zuerst eine Grundseite (`Strg`: 15°-Schritte), bestimmen Sie dann mit der Maus die Höhe und klicken Sie. So entstehen auch gedrehte Rechtecke.

Bei einem ausgewählten Rechteck zeigt die Eigenschaftsleiste **Eckentyp** (Abgerundete, Ausgebuchtete oder Abgeschrägte Ecke), die vier Eckenradien und **Alle Ecken gleich**. Vorgaben für neue Rechtecke setzen Sie unter **Extras > Optionen …**, Seite **Hilfsmittel 'Rechteck'** (Eckentyp, Rechteck-Ecken, Ecken skalieren).

## Ellipse {#tool-ellipse}

- **Ellipse** (`F7`): Ziehen wie beim Rechteck; `Strg` ergibt einen Kreis, `Umschalt` zeichnet vom Mittelpunkt aus.
- **3-Punkt-Ellipse**: Ziehen Sie zuerst eine Achse durch die Mitte, bestimmen Sie dann die halbe andere Achse und klicken Sie.

Ist nichts ausgewählt, legen Sie in der Eigenschaftsleiste die Art neuer Ellipsen fest: **Ellipse**, **Kreissegment** oder **Bogen**, dazu **Anfangswinkel**, **Endwinkel** und **Richtung ändern (im Uhrzeigersinn)**. Dieselben Felder erscheinen bei einer ausgewählten Ellipse.

## Polygon, Stern, Spirale, Millimeterpapier {#tool-polygon}

Alle Werkzeuge dieses Ausklappmenüs ziehen Sie wie ein Rechteck auf (`Strg` = gleiche Breite und Höhe, `Umschalt` = vom Mittelpunkt). Wie bei Rechteck und Ellipse ist danach wieder das Werkzeug Auswahl aktiv; mit der `Leertaste` kommen Sie zum Zeichenwerkzeug zurück. Die Einstellungen in der Eigenschaftsleiste gelten ohne Auswahl für neue Objekte.

| Werkzeug | Was entsteht | Eigenschaftsleiste |
|---|---|---|
| Polygon (`Y`) | regelmässiges Vieleck | Punkte oder Seiten des Polygons |
| Stern | Spitzen und Einbuchtungen im Wechsel | Spitzen des Sterns, Schärfe der Spitzen |
| Komplexer Stern | Sternvieleck: jede Ecke ist mit einer weiter entfernten verbunden | Spitzen des Sterns, Schärfe der Spitzen |
| Millimeterpapier (`D`) | Gruppe aus Zellen (Rechtecken) | Spalten, Zeilen |
| Spirale (`A`) | Spirale, die das aufgezogene Rechteck füllt | Spiralumdrehungen, Symmetrische Spirale, Logarithmische Spirale, Spiralausdehnung (logarithmisch) |

Polygone und Sterne bleiben auch nach dem Skalieren Polygone. Mit [Form](#tool-shape) ziehen Sie aus einem Polygon einen Stern oder ein Polygon mit geschwungenen Seiten.

## Perfekte Formen {#tool-shapes}

Fünf Werkzeuge erzeugen fertige Formen, die sich nachträglich anpassen lassen:

| Werkzeug | Formen |
|---|---|
| Grundformen | Parallelogramm, Trapez, Dreieck, Rechtwinkliges Dreieck, Raute, Sechseck, Achteck, Kreuz, Ring, Zylinder, Würfel, Herz, Blitz, Rahmen |
| Pfeilformen | Pfeile nach rechts, links, oben, unten, Doppelpfeile, Vierfachpfeil |
| Flussdiagrammformen | Prozess, Alternativer Prozess, Entscheidung, Daten, Vordefinierter Prozess, Dokument, Grenzstelle, Vorbereitung, Manuelle Eingabe, Verbindungsstelle, Datenbank, Seitenverbinder |
| Banner- und Sternformen | Band, Wellenband, Sterne mit 5 und 8 Zacken, Explosion, Siegel |
| Legendenformen | Rechteckige, Abgerundete und Ovale Legende, Gedankenblase |

1. Wählen Sie das Werkzeug und in der Eigenschaftsleiste die Form.
2. Ziehen Sie die Form auf.
3. Ziehen Sie den roten Griff, um sie zu verändern (Einzug, Dicke, Spitze der Legende usw.).

Wählen Sie bei einer ausgewählten Form eine andere aus der Liste, wird die Form ersetzt.

## Text {#tool-text}

Das Werkzeug **Text** (`F8`):

- **Klick** setzt Grafiktext; die Grundlinie der ersten Zeile liegt am Klickpunkt.
- **Ziehen** zieht einen Rahmen für Mengentext auf.
- **Klick in vorhandenen Text** bearbeitet ihn an dieser Stelle.

`Esc`, ein Klick daneben oder ein Werkzeugwechsel beendet die Bearbeitung; erst dann entsteht ein Rückgängig-Schritt. Die Eigenschaftsleiste zeigt Schriftart, Schriftgrösse, Fett, Kursiv, Unterstrichen und die Ausrichtung. Alles Weitere, auch das Verketten von Rahmen, steht im Kapitel [Text](06-text.md).

## Tabelle {#tool-table}

- Ziehen Sie mit **Tabelle** eine Tabelle auf. Zeilen und Spalten kommen aus **Extras > Optionen …**, Seite **Hilfsmittel 'Tabelle'**.
- Ein Klick in eine Zelle beginnt die Bearbeitung; tippen Sie den Text. Mit dem Auswahlwerkzeug genügt ein Doppelklick in die Zelle. Die Schreibmarke steht am Ende des Inhalts, Getipptes kommt dazu.
- `Strg+A` markiert den ganzen Inhalt der Zelle; die nächste Eingabe ersetzt ihn, `Rücktaste` oder `Entf` leert die Zelle, eine Pfeiltaste hebt die Markierung auf.
- `Tab` springt je nach Option zur nächsten Zelle oder fügt ein Tabulatorzeichen ein, `Umschalt+Tab` springt zurück. Die Pfeiltasten wechseln die Zelle, wenn sie leer ist.
- `Umschalt`+Klick oder Ziehen über Zellen markiert einen Bereich.
- Eine Palettenfarbe (Linksklick) färbt den Hintergrund der aktuellen Zelle.
- `Esc` oder ein Klick ausserhalb beendet die Bearbeitung.
- **Tabellenstil** in der Eigenschaftsleiste gestaltet die ganze Tabelle aus einer Akzentfarbe: Stil (Linien, Streifen, Abgerundet, Rahmen, Gitter, Nur Kopflinie, Schlicht), Titel-, Kopf- und Summenzeile, erste Spalte und **Akzentfarbe …**. Neue Zeilen nehmen den Stil an, eigene Zellfarben gehen vor (siehe [Tabellen in «Einfach»](21-einfach.md#simple-elemente-tables)).

### Aus Excel oder Calc einfügen {#table-paste}

Kopieren Sie Zellen in Excel oder LibreOffice Calc und fügen Sie sie in TANGENTA mit `Strg+V` ein:

- **Nichts markiert:** TANGENTA erkennt die Zellen als Tabelle (nicht als Bild) und öffnet **Tabelle importieren**; dort wählen Sie den sichtbaren Ausschnitt.
- **Eine Tabelle markiert:** Nur die Werte werden ab der ersten Zelle ersetzt. Schrift, Farben, Rahmen und Spaltenbreiten bleiben; fehlen Zeilen oder Spalten, kommen sie im Format der letzten dazu. So bringen Sie eine schön gestaltete Tabelle mit neuen Zahlen auf den Stand.
- **Tabelle in Bearbeitung:** Die Werte kommen ab der aktuellen Zelle, der eingefügte Bereich ist danach markiert.
- Eine einzelne Zelle ohne markierte Tabelle wird Text. **Bearbeiten > Inhalte einfügen …** bietet auch **Tabelle (Excel, Calc)** oder **Bild** zur Wahl.

### Neue Tabelle erstellen {#dlg-new-table}

**Tabelle > Neue Tabelle erstellen …** legt eine Tabelle in der Mitte der aktuellen Seite an, ohne sie aufzuziehen.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Zeilen:** | Anzahl Zeilen (1 bis 200) | wie unter **Extras > Optionen … > Arbeitsbereich > Hilfsmittelpalette > Hilfsmittel 'Tabelle'** |
| **Spalten:** | Anzahl Spalten (1 bis 200) | ebenso |
| **Höhe:** | Höhe der ganzen Tabelle in mm; die Zeilen teilen sie gleichmässig | 60 mm |
| **Breite:** | Breite der ganzen Tabelle in mm; die Spalten teilen sie gleichmässig | 120 mm |

Die Felder rechnen (`297/2`). **OK** legt die Tabelle an, ein Rückgängig-Schritt.

### Tabelle importieren {#dlg-table-import}

Der Dialog **Tabelle importieren** erscheint, wenn Sie Zellen aus Excel oder Calc einfügen (`Strg+V`, nichts markiert), eine Tabellendatei mit **Tabelle > Tabelle importieren (CSV, Excel, Calc) …** wählen oder sie mit **Datei > Importieren …** öffnen. Oben steht, was eingefügt wird («… als Tabelle einfügen.»).

| Feld | Wirkung |
|---|---|
| **Tabellenblatt:** | nur bei Dateien mit mehreren Blättern: welches Blatt |
| **Importieren: eine Kopie der Daten, unabhängig von der Datei** | (Vorgabe) die Werte kommen einmal ins Dokument |
| **Verknüpfen: ändert sich die Datei, übernimmt TANGENTA die Änderungen automatisch** | die Tabelle bleibt mit der Datei verbunden. Diese Wahl gibt es nur beim Import einer Datei, nicht aus der Zwischenablage |
| **Sichtbarer Ausschnitt** | welcher Teil der Tabelle auf der Seite zu sehen ist, siehe [Ausschnitt festlegen](#dlg-table-window) |

**Einfügen** legt die Tabelle an.

### Ausschnitt festlegen {#dlg-table-window}

Eine grosse Tabelle muss nicht ganz auf der Seite stehen: Der Ausschnitt bestimmt, welche Zeilen und Spalten sichtbar sind. Sie legen ihn beim Import fest (Bereich **Sichtbarer Ausschnitt**) oder später für eine ausgewählte Tabelle mit **Tabelle > Ausschnitt > Ausschnitt festlegen …** (auch im Kontextmenü der Tabelle). Beide zeigen dasselbe:

- **Vorschau** wie in einer Tabellenkalkulation, mit Spaltenbuchstaben und Zeilennummern. Markieren Sie mit der Maus den Bereich, der sichtbar sein soll. Der Bereich ist ein Rahmen mit Griffen: an Ecken und Kanten ziehen ändert ihn, innen ziehen verschiebt ihn, ausserhalb ziehen markiert neu. Ein Klick auf Spaltenbuchstaben oder Zeilennummern wählt ganze Spalten oder Zeilen.
- **Sichtbar von** … **bis** …: derselbe Bereich als Zelladressen, zum Beispiel `A1` bis `P34`.
- **Alles zeigen**: die ganze Tabelle.
- **Feste Kopfzeilen:** und **Feste Spalten links:** bleiben beim Blättern stehen (in der Vorschau blau hinterlegt), zum Beispiel die Überschriftenzeile.
- Darunter eine Zusammenfassung, etwa «Sichtbar: Zeilen 1–20 von 300, dazu Kopfzeile 1; alle 6 Spalten.» Ist nicht alles sichtbar, blättern Sie auf der Seite mit dem Mausrad, `Umschalt`+Mausrad oder den Bildlaufleisten der Tabelle.

**Übernehmen** (bzw. **Einfügen** beim Import) setzt den Ausschnitt.

Im Menü **Tabelle** finden Sie **Neue Tabelle erstellen …**, **Text in Tabelle konvertieren …**, Zeilen und Spalten einfügen, auswählen und löschen, **Zeilen gleichmässig verteilen**, **Spalten gleichmässig verteilen** und **Zellen verbinden** (`Strg+M`).

## Bemassung {#tool-dimension}

Drei Werkzeuge im Ausklappmenü: **Parallelbemassung**, **Horizontal- oder Vertikalbemassung** und **Winkelbemassung**.

1. Klicken Sie auf den ersten und den zweiten Punkt (bei der Winkelbemassung auf Scheitel und die beiden Schenkel). Die Punkte rasten ein.
2. Bestimmen Sie mit der Maus die Lage der Masslinie und klicken Sie. Bei der Horizontal- oder Vertikalbemassung entscheidet die Richtung, in die Sie ziehen, über waagrecht oder senkrecht.

`Esc` bricht ab. Stil, Präzision, Einheiten, Präfix und Suffix der Masszahl stellen Sie unter **Extras > Optionen …**, Seiten **Bemassung** und **Winkelmasse**, ein. Die Schrift entspricht der Vorgabe für Grafiktext.

## Verbindung {#tool-connector}

**Gerade Verbindung**, **Rechtwinklige Verbindung** und **Abgerundete rechtwinklige Verbindung** verbinden zwei Objekte, zum Beispiel in Flussdiagrammen.

- Ziehen Sie vom ersten zum zweiten Objekt. Die Enden rasten an Ecken, Seitenmitten und der Mitte ein. Ausserhalb von Objekten bleibt ein Ende frei.
- Verschieben Sie die Objekte später, folgt die Verbindung.
- **Anordnen > Verbindung trennen** (auch im Kontextmenü) löst die Verbindung von den Objekten.

Unter **Extras > Optionen …**, Seite **Hilfsmittel 'Verbindung'**, schalten Sie **Geometrische Ankerpunkte als Ausrichtungspunkte verwenden** ein (dann rasten die Enden auch an Knoten) und legen den **Abstand der Linien zu Objekten** fest.

## Pipetten {#tool-eyedropper}

### Farbpipette

1. Klicken Sie auf eine Stelle der Zeichnung. Die Farbe wird so aufgenommen, wie sie gezeichnet ist (samt Hintergrund und Transparenz).
2. Klicken Sie danach in ein Objekt, um seine Füllung zu setzen, oder auf seinen Rand (oder mit `Umschalt`), um die Konturfarbe zu setzen.
3. `Strg`+Klick oder `Esc` nimmt eine neue Farbe auf.

In der Eigenschaftsleiste: **Auswahl vom Desktop** (Farbe irgendwo auf dem Bildschirm aufnehmen) und **Zur Palette hinzufügen**.

### Attributpipette

Ein Klick auf ein Objekt nimmt seine Attribute auf, danach überträgt jeder Klick sie auf das angeklickte Objekt (`Strg` = neu aufnehmen, `Esc`). In der Eigenschaftsleiste wählen Sie, was übertragen wird: **Eigenschaften (Füllung, Kontur, Text)**, **Transformationen (Grösse, Drehung)**, **Effekte (Transparenz, Unschärfe)**.

## Kontur und Füllung {#tool-outline}

Die beiden Knöpfe **Kontur** und **Füllung** sind keine Werkzeuge, sondern Ausklappmenüs mit Befehlen für die Auswahl. Dieselben Befehle stehen unter **Anordnen > Kontur** und **Anordnen > Füllung**.

| Kontur | Füllung |
|---|---|
| Konturstift … (`F12`) | Gleichmässige Füllung … (`Umschalt+F11`) |
| Konturfarbe … (`Umschalt+F12`) | Farbverlauf … (`F11`) |
| Keine Kontur | Musterfüllung … |
| Haarlinie, 0,25 mm, 0,5 mm, 1 mm, 2 mm | Texturfüllung … |
| | Keine Füllung |

Einfacher geht es oft mit der Farbpalette: Linksklick setzt die Füllung, Rechtsklick die Kontur. Mehr im Kapitel [Füllung und Kontur](05-fuellung-kontur.md).

## Interaktive Füllung {#tool-fill}

**Interaktive Füllung** (`G`) liegt im letzten Ausklappmenü der Leiste und legt Farbverläufe direkt auf dem Objekt an.

<!-- Bild: Interaktive Füllung mit Verlaufslinie und Knotenfenster -->

- Ziehen Sie über ein Objekt: Es entsteht ein Verlauf von der Start- zur Endstelle. Die Endpunkte lassen sich danach verschieben. `Strg` rastet den Winkel in 15°-Schritten ein.
- Klicken Sie auf einen Knoten: Neben dem Knoten erscheint ein kleines Fenster mit Farbe, Pipette, Transparenz und Lage. Ein Klick auf eine Palettenfarbe färbt den gewählten Knoten.
- Doppelklick auf die Verlaufslinie fügt einen Knoten ein, Rechtsklick auf einen Zwischenknoten entfernt ihn.
- Ziehen Sie eine Palettenfarbe auf einen Knoten oder auf die Linie, um ihn zu färben bzw. einen Knoten einzufügen.

In der Eigenschaftsleiste: **Füllart** (Keine Füllung, Gleichmässig, Linear, Radial, Konisch), **Anfangsfarbe**, **Endfarbe**, **Verlaufswinkel**, **Randauffüllung** und **Farbverlauf bearbeiten … (F11)**.

## Maschenfüllung {#tool-mesh}

**Maschenfüllung** (`M`) färbt ein Objekt über ein Netz aus Knoten.

1. Wählen Sie ein Objekt und klicken Sie mit dem Werkzeug hinein. Es entsteht ein Netz mit den Spalten und Reihen aus den Optionen (Seite **Maschenfüllung**).
2. Klicken Sie Knoten an (`Umschalt` ergänzt, ein Rahmen wählt mehrere) und ziehen Sie sie.
3. Klicken Sie eine Palettenfarbe: sie färbt die gewählten Knoten (ohne Auswahl alle).

`Strg+A` wählt alle Knoten, `Entf` löscht das Netz, `Esc` hebt die Knotenauswahl auf. In der Eigenschaftsleiste: **Spaltenanzahl des Netzes**, **Anzahl Reihen des Netzes** (die Farben werden übernommen) und **Maschenfüllung löschen**.

## Smart-Füllung {#tool-smartfill}

**Smart-Füllung** macht aus einer umschlossenen Fläche ein eigenes Objekt. Klicken Sie in eine Fläche, die von beliebigen Linien umschlossen ist: geschlossene Formen, offene Linien und Kurven, auch in Gruppen. TANGENTA legt genau in dieser Form ein neues geschlossenes Kurvenobjekt an, zuoberst. Die Originale bleiben.

In der Eigenschaftsleiste:

- **Füllung:** Vorgabe, Angeben (mit Füllfarbe) oder Keine.
- **Kontur:** Vorgabe, Angeben (mit Konturbreite und Konturfarbe) oder Keine.
- **Lücke:** Lücken bis zu dieser Breite gelten als geschlossen.
- **Innerhalb der Konturen** (Knopf): Die neue Fläche endet an der sichtbaren Innenkante dicker Linien statt an ihrer Mittellinie – praktisch für Logos aus kräftigen Strichen.

[Video: Buchstabe T als gefaltetes Band – Smart-Füllung und Farbverlauf](https://www.youtube.com/watch?v=kMmbYMK-XjA)
[Video: Vierfarbiges Ring-Monogramm: Smart-Füllung mit offenen Hilfslinien](https://www.youtube.com/watch?v=jchlvRJj8hI)

## Interaktive Effektwerkzeuge {#tool-effects}

Im selben Ausklappmenü wie die Interaktive Füllung liegen die Werkzeuge für Effekte. Sie wirken auf das Objekt, auf dem Sie zu ziehen beginnen. Die Effekte selbst beschreibt das Kapitel [Effekte](07-effekte.md).

### Überblendung

Ziehen Sie von einem Objekt auf ein anderes. Dazwischen entstehen Zwischenstufen, die Form, Füllung und Kontur gleichmässig überblenden. Ändern Sie Start oder Ende, folgen die Stufen. In der Eigenschaftsleiste: **Überblendungsschritte**, **Überblendungsrichtung (Drehung)**, **Neuer Pfad: Überblendung an einen Pfad hängen**, **Reihenfolge umkehren (Ende zuunterst)**; bei einer Überblendung an einem Pfad zusätzlich **Vom Pfad lösen**, **Über den ganzen Pfad überblenden** und **Alle Objekte drehen (der Pfadrichtung nach)**.

[Video: Spiralfeder aus zwei Kreisen: Überblendung entlang eines Pfads](https://www.youtube.com/watch?v=AO6bjf3GnCc)

### Kontur

Ziehen Sie vom Objektrand nach aussen oder nach innen. In der Eigenschaftsleiste: **Zur Mitte**, **Konturlinie innen**, **Konturlinie aussen**, **Konturschritte**, **Konturabstand**, **Füllfarbe der Kontur**, **Umrissfarbe der Kontur** und **Kontur löschen**.

### Verzerren

Ziehen Sie vom Objekt weg; die Länge des Zugs bestimmt die Stärke. Die Art wählen Sie in der Eigenschaftsleiste:

- **Stossen und Ziehen** – nach aussen gezogen wölbt sich der Umriss nach aussen, nach innen gezogen nach innen.
- **Zickzack** – mit **Zickzackfrequenz** und den Optionen **Zufällig**, **Glatt** (Wellen statt Zacken) und **Lokal** (die Amplitude nimmt vom Mittelpunkt nach aussen ab).
- **Wirbel**

[Video: Gerillter 3D-Schriftzug aus Linien – Perspektive, Verzerren, Überblendung](https://www.youtube.com/watch?v=pBJzuD48PWU)

### Hinterlegter Schatten

Ziehen Sie vom Objekt weg: Es entsteht ein flacher Schatten mit diesem Versatz. Setzen Sie an der Unter- oder Oberkante an, entsteht ein perspektivischer Schatten. Bestehende Schatten zeigen Anfangs- und Endgriff; den Endgriff können Sie verschieben. In der Eigenschaftsleiste: **Voreinstellungen** (z. B. Flach unten rechts, Leuchten (Mitte), Perspektive oben, Innenkante, Inneres Leuchten), **Schattenart** (Hinterlegter Schatten oder Innenschatten), Winkel, Streckung, Ausblendung, Versatz, **Schattendeckung**, **Schattenfederung**, **Schattenfarbe**, **Mischmodus des Schattens** und **Schatten löschen**.

### Blockschatten

Ziehen Sie vom Objekt in eine Richtung: Es entsteht ein massiver, flacher Schatten. Den Endgriff können Sie verschieben, um Richtung und Tiefe zu ändern. In der Eigenschaftsleiste: **Tiefe des Blockschattens**, **Richtung des Blockschattens**, **Farbe des Blockschattens**, **Blockschatten vergrössern**, **Vereinfachen: Teil unter dem Objekt weglassen**, **Löcher entfernen**, **Kontur des Objekts einbeziehen**, **Blockschatten trennen (Strg+K)** und **Blockschatten löschen**.

### Hülle

Acht Griffe (Ecken und Seitenmitten) verformen die Hülle des Objekts. Das Objekt selbst bleibt erhalten, Text bleibt Text. In der Eigenschaftsleiste: **Vorlagen** (Bogen nach oben, Wölbung, Fahne, Perspektive, Kreis, Herz, Welle …), die Modi **Modus Gerade**, **Modus Einfacher Bogen**, **Modus Doppelter Bogen**, **Modus Ohne Einschränkung**, der **Zuordnungsmodus** (Frei, Horizontal, Original, Kitt, Vertikal) sowie **Neue Hülle hinzufügen**, **Hülle aus Objekt erstellen** und **Hülle löschen**.

[Video: Text in Form biegen: Hülle aus Objekt, Goldverlauf und doppelte Kontur](https://www.youtube.com/watch?v=mULVFW4GiXg)

### Extrusion

Ziehen Sie vom Objekt in Richtung des Fluchtpunkts. Bei einer bestehenden Extrusion verschieben Sie den Fluchtpunkt (Kreuz). In der Eigenschaftsleiste: **Extrusionstyp** (Klein hinten (Fluchtpunkt) oder Parallel hinten), **Extrusionstiefe**, **Extrusionsfarbe**, **Beleuchtung (Schattierung der Seiten)**, **Extrusion drehen** (Kugel ziehen, mit `Umschalt` um die Blickachse, oder Winkel X, Y, Z eingeben), **Drehung zurücksetzen** und **Extrusion löschen**.

### Transparenz und Blur (Unschärfe)

**Transparenz** und **Blur (Unschärfe)** arbeiten gleich: Ziehen Sie über ein Objekt, entsteht ein linearer Verlauf (deckend nach durchsichtig bzw. scharf nach unscharf). Die Endpunkte lassen sich danach verschieben, `Strg` rastet den Winkel in 15°-Schritten ein. Ein Klick auf einen Endpunkt der Transparenz zeigt ein Fenster mit dessen Wert.

In der Eigenschaftsleiste wählen Sie die Art (Keine, Gleichmässig, Linear, Radial, Konisch, bei der Transparenz auch Muster), die Werte **Anfang** und **Ende** und bei der Transparenz den **Mischmodus**.

> **Tipp:** **Effekte > Perspektive hinzufügen** startet ein weiteres interaktives Werkzeug: Vier Eckgriffe verzerren das Objekt perspektivisch. Das Objekt wird dafür in Kurven umgewandelt; `Esc` beendet.
