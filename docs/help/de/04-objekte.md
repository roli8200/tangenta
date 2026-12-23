# Objekte bearbeiten

Dieses Kapitel zeigt, wie Sie Objekte auswählen, verschieben, skalieren, drehen und anordnen, wie Sie sie ausrichten, gruppieren und miteinander verrechnen und wie Sie Kurven Knoten für Knoten bearbeiten.

## Auswählen

Die meisten Befehle wirken auf die Auswahl. Ausgewählt wird mit dem Werkzeug [Auswahl](03-werkzeuge.md#tool-pick).

| Aktion | Wirkung |
|---|---|
| Klick auf ein Objekt | wählt es aus |
| `Umschalt`+Klick | fügt ein Objekt hinzu oder nimmt es aus der Auswahl |
| Ziehen im Leeren | Auswahlrahmen: wählt die Objekte, die ganz darin liegen |
| `Umschalt`+Ziehen im Leeren | ergänzt die Auswahl mit dem Rahmen |
| `Strg+A` | **Bearbeiten > Alles auswählen > Alles auswählen** |
| `Esc` oder Klick ins Leere | hebt die Auswahl auf |

Unter **Bearbeiten > Alles auswählen** gibt es ausserdem **Text** (alle Textobjekte) und **Knoten** (alle Knoten der Kurve, die gerade mit Form bearbeitet wird). **Bearbeiten > Suchen und ersetzen > Objekte suchen …** wählt Objekte nach Merkmalen aus.

Die Statusleiste zeigt, was ausgewählt ist. Gesperrte Objekte zeigen statt der Griffe kleine Schlösser.

### Objekte suchen {#dlg-find-objects}

**Bearbeiten > Suchen und ersetzen > Objekte suchen …** wählt alle Objekte der Seite aus, die zu den Angaben passen:

| Feld | Wirkung |
|---|---|
| **Art:** | **Alle Arten**, **Rechtecke**, **Ellipsen**, **Polygone und Sterne**, **Kurven**, **Text**, **Bilder**, **Gruppen**, **Tabellen** oder **Klone und Symbole** |
| **Name enthält:** | nur Objekte, deren Name (Objekt-Manager) diesen Text enthält; Gross- und Kleinschreibung zählt nicht |
| **Gleiche Füllung wie das ausgewählte Objekt** | nur Objekte mit genau derselben Füllung wie das zuerst ausgewählte Objekt |
| **Gleiche Kontur wie das ausgewählte Objekt** | dasselbe für Konturfarbe und -breite |

**Auswählen** ersetzt die Auswahl durch die Treffer; die Statusleiste meldet, wie viele Objekte gefunden wurden. Für die beiden «Gleiche …»-Bedingungen wählen Sie vorher ein Musterobjekt aus.

## Transformieren

<!-- Bild: Auswahl im Skaliermodus und im Dreh-/Neigemodus -->

### Verschieben

- Ziehen Sie das Objekt. `Strg` beschränkt die Bewegung auf waagrecht oder senkrecht.
- Während des Ziehens bleibt das Original stehen, die neue Lage erscheint als blauer Umriss. Erst beim Loslassen entsteht ein Rückgängig-Schritt.
- Beim Verschieben rastet die Auswahl an Knoten, Mittelpunkten, Rändern, Hilfslinien und der Seite ein (siehe [Einrasten](#snapping)).
- Genaue Werte tippen Sie in der Eigenschaftsleiste in **Lage x (Mitte)** und **Lage y (Mitte)** ein.

### Schubsen mit den Pfeiltasten

| Taste | Wirkung |
|---|---|
| Pfeiltaste | Schubsen um den Verschiebungsabstand der Seite (Vorgabe 0,1 mm) |
| `Umschalt`+Pfeiltaste | Super-Schubsen: ein Vielfaches des Abstands |
| `Strg`+Pfeiltaste | Mikro-Schubsen: ein Bruchteil des Abstands |

Den Abstand stellen Sie in der Eigenschaftsleiste ein, wenn nichts ausgewählt ist: **Verschiebungsabstand (Pfeiltasten)**. Die Faktoren für Super- und Mikro-Schubsen (Vorgabe ×2 bzw. ÷2) legen Sie unter **Extras > Optionen …**, Seite **Lineale**, bei **Grössere Schrittweite (Umschalt)** und **Kleinere Schrittweite (Strg)** fest. Die Pfeiltasten wirken nur, wenn die Zeichenfläche den Fokus hat.

### Skalieren und Strecken

- **Eckgriff** ziehen: proportional skalieren.
- **Seitengriff** ziehen: nur breiter/schmaler oder höher/flacher.
- `Umschalt`: vom Mittelpunkt aus. `Strg`: in 100-%-Schritten.
- Genaue Werte: **Breite**, **Höhe**, **Skalierung waagrecht**, **Skalierung senkrecht** in der Eigenschaftsleiste. Mit **Seitenverhältnis beibehalten** ändern sich beide Richtungen gemeinsam. Eine Skalierung in Prozent wirkt relativ zur jetzigen Grösse; danach steht das Feld wieder auf 100 %.

### Drehen und Neigen

1. Klicken Sie ein zweites Mal auf das ausgewählte Objekt. Die Griffe werden zu Doppelpfeilen, in der Mitte erscheint der Drehpunkt ⊙.
2. Ziehen Sie einen **Eckgriff**, um zu drehen (`Strg`: 15°-Schritte), oder einen **Seitengriff**, um zu neigen.
3. Den Drehpunkt ⊙ können Sie vorher an eine andere Stelle ziehen.

Ein weiterer Klick schaltet zurück zum Skalieren. Den Winkel tippen Sie auch direkt in **Drehwinkel (gegen den Uhrzeigersinn)** ein. Freier drehen, spiegeln, skalieren und neigen Sie um einen beliebigen Punkt mit dem Werkzeug [Freie Transformation](03-werkzeuge.md#tool-transform).

### Spiegeln

- Knöpfe **Waagrecht spiegeln** und **Senkrecht spiegeln** in der Eigenschaftsleiste oder im Menü **Anordnen**.
- Oder ziehen Sie mit `Strg` einen Griff über die gegenüberliegende Seite hinaus (−100 %).

**Anordnen > Änderungen zurücknehmen** entfernt Drehung, Neigung und Spiegelung wieder.

### Kopieren beim Ziehen

| Aktion | Wirkung |
|---|---|
| Rechtsklick während des Ziehens (Verschieben, Skalieren, Drehen, Neigen) | das Original bleibt, beim Loslassen entsteht eine Kopie in der neuen Lage (ein Rückgängig-Schritt) |
| `Leertaste` während des Ziehens | stempelt sofort eine Kopie in der aktuellen Lage, Sie ziehen weiter |
| Mit der rechten Maustaste ziehen | beim Loslassen fragt ein Menü: **Hierher verschieben**, **Hierher kopieren**, **Füllung hierher kopieren**, **Kontur hierher kopieren**, **Alle Eigenschaften hierher kopieren**, **SuperClip innen** |

### Duplizieren {#dlg-duplicate}

| Befehl | Taste | Wirkung |
|---|---|---|
| **Bearbeiten > Duplizieren** | `Strg+D` | Kopie mit dem Duplikatabstand versetzt |
| **Bearbeiten > An Ort und Stelle duplizieren** | Ziffernblock `+` | Kopie ohne Versatz |
| **Bearbeiten > Vielfach duplizieren …** | `Strg+Umschalt+D` | Anzahl Kopien mit Versatz waagrecht und senkrecht |
| **Bearbeiten > Wiederholen** | `Strg+R` | wiederholt den letzten Befehl an der aktuellen Auswahl |

Den Duplikatabstand stellen Sie in der Eigenschaftsleiste ein, wenn nichts ausgewählt ist (**Duplikatabstand waagrecht**, **Duplikatabstand senkrecht**).

Im Dialog **Vielfach duplizieren** geben Sie **Anzahl Kopien:** sowie **Versatz waagrecht:** und **Versatz senkrecht:** ein; jede Kopie liegt um diesen Versatz weiter als die vorige. Für Raster aus vielen Kopien (Fliesen, Muster) eignen sich auch [Kachel-Klone](07-effekte.md#dlg-tiled-clones), für Visitenkarten auf einem Druckbogen das [Ausschiessen](12-dateien.md#dlg-imposition).

[Video: Das Auswahlwerkzeug – skalieren, spiegeln, drehen, neigen, duplizieren](https://www.youtube.com/watch?v=NiArYGaMrtI)

## Andockfenster Änderungen {#docker-transform}

Das Andockfenster **Änderungen** transformiert die Auswahl mit genauen Werten. Sie öffnen es über **Anordnen > Änderungen** oder direkt mit einem Kürzel:

| Seite | Taste | Felder |
|---|---|---|
| Position | `Alt+F7` | H, V in mm; **Relative Position** verschiebt um diese Werte statt an diese Stelle |
| Drehen | `Alt+F8` | Winkel in Grad (gegen den Uhrzeigersinn) |
| Skalieren und spiegeln | `Alt+F9` | H, V in %; **Waagrecht spiegeln**, **Senkrecht spiegeln**, **Proportional** |
| Grösse | `Alt+F10` | B, H in mm; **Proportional** |
| Neigung | – | H, V in Grad |

<!-- Bild: Andockfenster Änderungen, Seite Drehen mit Bezugspunkt -->

1. Wählen Sie oben die Seite und tragen Sie die Werte ein.
2. Wählen Sie im 3×3-Raster den **Bezugspunkt** am Begrenzungsrahmen der Auswahl (z. B. die Ecke, um die gedreht wird).
3. Tragen Sie bei **Kopien** eine Zahl ein, wenn Kopien entstehen sollen. Jede Kopie wird relativ zur vorigen transformiert; so entstehen zum Beispiel Reihen oder Rosetten.
4. Klicken Sie auf **Zuweisen**.

## Anordnung

Die Stapelreihenfolge ändern Sie unter **Anordnen > Anordnung** oder im Kontextmenü:

| Befehl | Taste |
|---|---|
| Nach vorn auf der Seite | `Strg+Pos1` |
| Nach hinten auf der Seite | `Strg+Ende` |
| Nach vorn auf der Ebene | `Umschalt+Bild↑` |
| Nach hinten auf der Ebene | `Umschalt+Bild↓` |
| Eins nach vorn | `Strg+Bild↑` |
| Eins nach hinten | `Strg+Bild↓` |
| Vor … / Hinter … | danach das Objekt anklicken, vor oder hinter das die Auswahl kommt (`Esc` bricht ab) |
| Reihenfolge umkehren | – |

**Nach vorn auf der Ebene** und **Nach hinten auf der Ebene** gibt es auch als Knöpfe in der Eigenschaftsleiste. Ebenen und Seiten beschreibt das Kapitel [Seiten und Ebenen](11-seiten-ebenen.md).

## Ausrichten und verteilen {#docker-align}

### Schnell ausrichten

Für die häufigsten Fälle gibt es Befehle unter **Anordnen > Ausrichten und verteilen** mit einer Taste:

| Befehl | Taste |
|---|---|
| Linksbündig ausrichten / Rechtsbündig ausrichten | `L` / `R` |
| Oben ausrichten / Unten ausrichten | `T` / `B` |
| Horizontal zentrieren / Vertikal zentrieren | `E` / `C` |
| Mittelpunkt auf Seite | `P` |
| Mittelpunkt horizontal auf Seite / Mittelpunkt vertikal auf Seite | – |

Bezug ist das **zuletzt ausgewählte Objekt** (nach der Reihenfolge, in der Sie geklickt haben). Haben Sie mit einem Auswahlrahmen gewählt, ist es das Objekt oben links. Ein einzelnes Objekt richtet sich an der Seite aus.

### Dialog Ausrichten und verteilen {#dlg-align}

**Anordnen > Ausrichten und verteilen > Ausrichten und verteilen …** (`Strg+Umschalt+A`, auch als Knopf in der Eigenschaftsleiste, wenn mehrere Objekte ausgewählt sind) öffnet ein Fenster mit zwei Reitern. Es bleibt offen; **Zuweisen** wirkt jeweils auf die aktuelle Auswahl.

![Dialog Ausrichten und verteilen, Reiter Ausrichten](img/dlg-align.png)

- Reiter **Ausrichten:** **Links**, **Zentriert** oder **Rechts** und **Oben**, **Mitte** oder **Unten**. Unter **Objekte ausrichten an:** wählen Sie den Bezug: **Aktive Objekte**, **Seitenrand**, **Seitenmitte**, **Gitter** oder **Angegebener Punkt** (mit x und y in mm). **Für Text:** steht auf **Begrenzungsrahmen**: Text wird an seinem Begrenzungsrahmen ausgerichtet.
- Reiter **Verteilen:** waagrecht **Links**, **Zentriert**, **Abstand**, **Rechts**, senkrecht **Oben**, **Mitte**, **Abstand**, **Unten**. **Abstand** sorgt für gleiche Lücken zwischen den Objekten. Unter **Verteilen auf** wählen Sie **Auswahlumfang** (zwischen den äussersten Objekten) oder **Seitenumfang** (über die ganze Seite).

## Gruppieren und kombinieren

| Befehl (Menü Anordnen) | Taste | Wirkung |
|---|---|---|
| Gruppieren | `Strg+G` | fasst die Auswahl zu einer Gruppe zusammen; die Objekte bleiben eigenständig |
| Gruppierung aufheben | `Strg+U` | löst die ausgewählte Gruppe auf |
| Gruppierung aller Objekte aufheben | – | löst auch verschachtelte Gruppen auf |
| Kombinieren | `Strg+L` | macht aus mehreren Objekten eine Kurve mit mehreren Teilpfaden |
| Kombination aufheben | `Strg+K` | zerlegt eine Kurve in ihre Teilpfade |

`Strg+K` trennt ausserdem Überblendung, Kontur, Extrusion und Blockschatten vom Ausgangsobjekt. Grafiktext zerfällt in Zeilen, eine einzelne Zeile in Wörter, ein einzelnes Wort in Zeichen; der Text bleibt dabei Text und an seiner Stelle.

## Sperren

- **Anordnen > Objekt sperren**: Das Objekt lässt sich auswählen, aber nicht mehr verschieben oder ändern. Statt der Griffe zeigt es kleine Schlösser.
- **Anordnen > Objekt entsperren** hebt die Sperre für die Auswahl auf, **Alle Objekte freigeben** für alle Objekte.

Im Kontextmenü steht jeweils der passende der beiden Einträge.

## Links und Alternativtext {#links}

Ein **Link** macht ein Objekt oder eine Textstelle im PDF anklickbar: eine Webseite, eine Mailadresse, eine Telefonnummer oder eine andere Seite des Dokuments. So führt eine Einladung direkt zur Anmeldung, ein Angebot zum Shop. Ein **Alternativtext** beschreibt ein Bild oder eine Grafik in einem Satz für Menschen, die nicht sehen, was darauf ist; Bildschirmleser lesen ihn vor.

| Wo | Link | Alternativtext |
|---|---|---|
| Menü | **Bearbeiten > Link …** | **Bearbeiten > Alternativtext …** |
| Kontextmenü (Rechtsklick auf das Objekt) | **Link …** | **Alternativtext …** |
| Beim Schreiben (Rechtsklick in den Text) | **Link …** für die markierte Stelle | – |
| Tastatur | `Strg+H` («H» wie Hyperlink), in beiden Perspektiven, beim Schreiben für die markierte Stelle | – |
| Andockfenster [Objekteigenschaften](05-fuellung-kontur.md#docker-properties) | Feld **Link:** | Feld **Alternativtext:** |

Fahren Sie mit der Maus über ein verlinktes Objekt, zeigt die Kurzinfo die Adresse. Verlinkte Textstellen sind beim Schreiben fein blau gepunktet unterstrichen; diese Linie erscheint nur am Bildschirm, nicht im Druck.

### Link einfügen {#dlg-link}

1. Wählen Sie das Objekt oder markieren Sie beim Schreiben den Text. Ohne Markierung nimmt TANGENTA den Link unter der Schreibmarke bzw. das Wort an der Schreibmarke.
2. Wählen Sie **Link …** (oder `Strg+H`).
3. Wählen Sie die Art und tragen Sie die Adresse ein, dann **OK**.

| Art | Eingabe | Gespeichert als |
|---|---|---|
| **Webseite** | `www.beispiel.ch` oder eine ganze Adresse | `https://www.beispiel.ch` (fehlt `https://`, ergänzt TANGENTA es) |
| **E-Mail** | `name@beispiel.ch` | `mailto:name@beispiel.ch` |
| **Telefon** | `+41 71 123 45 67` (Leerzeichen, `-`, `/` und Klammern erlaubt) | `tel:+41711234567` |
| **Seite im Dokument** | die Seite aus der Liste | Sprung auf diese Seite |

Unter dem Feld steht, was gespeichert wird, oder rot, warum die Eingabe nicht gilt; **OK** geht erst mit einer gültigen Adresse. Tippen Sie eine Mailadresse oder Telefonnummer unter **Webseite**, erkennt TANGENTA die richtige Art selbst. Andere Arten von Adressen (etwa `javascript:` oder `file:`) nimmt TANGENTA nie an.

Bei Text ist **Verlinkten Text unterstreichen** vorgewählt, damit man im PDF sieht, wo man klicken kann. Tippen Sie am Ende eines Links weiter, gehört der neue Text nicht mehr dazu.

**Link entfernen** erscheint, wenn schon ein Link besteht; bei Text verschwindet damit auch seine Unterstreichung. Jede Änderung ist ein Schritt für **Rückgängig**.

Mit der [Blitzkorrektur](20-optionen.md#opt-text-quickcorrect) **Automatisch Hyperlink setzen** werden Webadressen (`www.…`, `https://…`) und Mailadressen schon beim Tippen zu Links, sobald ein Leerzeichen oder ein Absatzende folgt.

### Alternativtext {#dlg-alt-text}

1. Wählen Sie das Bild oder die Grafik.
2. Wählen Sie **Alternativtext …**.
3. Beschreiben Sie in einem Satz, was zu sehen ist, und klicken Sie **OK**.

Links im Dialog sehen Sie eine Vorschau der Auswahl. Der Zähler darunter empfiehlt höchstens etwa 150 Zeichen; Zeilenumbrüche werden zu Leerzeichen. Reine Zierde (Linien, Hintergründe) braucht keinen Alternativtext. Ein Alternativtext an einer Gruppe oder einem Bildrahmen gilt auch für das Bild darin.

### Was in der Ausgabe ankommt {#links-output}

| Ausgabe | Links | Alternativtext |
|---|---|---|
| **Als PDF freigeben**, **PDF zum Verschicken** | anklickbare Flächen über dem Objekt bzw. je Zeile über der Textstelle, auch gedreht und auf jeder Seite; abschaltbar mit **Verknüpfungen berücksichtigen** | als Beschreibung des Links, wenn das Objekt einen Link hat |
| **Datei > Exportieren …** als PDF | anklickbar (auch ohne Ghostscript) | wie oben |
| **SVG** und **HTML** | `<a>` über dem Objekt; Seitenlinks springen im HTML auf den Abschnitt der Seite | `<title>` und `aria-label` mit der Rolle «Bild» |
| **PDF/X** und **PDF für die Druckerei** | entfallen (der Standard verbietet anklickbare Flächen im Endformat) | – |

> **Grenze:** Ein vollständig getaggtes, barrierefreies PDF (PDF/UA) mit Lesereihenfolge und Alternativtext an jedem Bild erzeugt TANGENTA noch nicht; Qt und Ghostscript schreiben keine Struktur für den Seiteninhalt. Im PDF steht der Alternativtext darum nur bei verlinkten Objekten. Für Webseiten und SVG ist er vollständig.

Die [Vorabkontrolle](12-dateien.md#dlg-pdf) meldet auf Wunsch Bilder ohne Alternativtext: Register **Dokument**, **Bilder ohne Alternativtext melden**.

## Formen: verschmelzen, zuschneiden, Schnittmenge

Mit den Formbefehlen verrechnen Sie mehrere Objekte zu neuen Umrissen. Sie stehen unter **Anordnen > Formen**, als Knöpfe in der Eigenschaftsleiste (sobald mindestens zwei Objekte ausgewählt sind) und im Andockfenster **Formen**.

<!-- Bild: Ergebnis von Verschmelzen, Zuschneiden und Schnittmenge an zwei Kreisen -->

| Befehl | Ergebnis |
|---|---|
| Verschmelzen | alle Objekte werden zu einem Umriss vereinigt |
| Zuschneiden | das Ziel verliert, was die anderen Objekte überdecken; die anderen bleiben |
| Schnittmenge | neues Objekt aus der gemeinsamen Fläche; die Originale bleiben |
| Vereinfachen | jedes Objekt verliert, was von Objekten darüber verdeckt wird |
| Vorn minus hinten | das vorderste Objekt minus alle anderen; die anderen verschwinden |
| Hinten minus vorn | das hinterste Objekt minus alle anderen; die anderen verschwinden |
| Begrenzung | neuer Umriss um alles, ohne Löcher und ohne Füllung, über den Objekten; die Originale bleiben |

Über Menü und Eigenschaftsleiste ist das **Ziel** von Verschmelzen, Zuschneiden und Schnittmenge das zuletzt ausgewählte Objekt. Das Ergebnis übernimmt den Stil des Ziels. Offene Linien bleiben als Linienstücke erhalten, soweit sie in der Fläche des anderen Objekts liegen.

**Mit Bildern:** Ist ein Bild beteiligt, entsteht keine Kurve, sondern ein SuperClip mit einer Maske; Bild und Form
bleiben erhalten. Ein freigestelltes Bild schneidet dabei mit seinem Motiv, nicht mit dem Bildrechteck: Zuschneiden
stanzt das Motiv aus dem Ziel aus, Schnittmenge lässt vom Ziel nur stehen, was im Motiv liegt. Verschmelzen und
Vereinfachen gehen mit Bildern nicht. Siehe [Bilder als Maske](07-effekte.md).

**Mit Abstand:** Rechts neben den Knöpfen für Zuschneiden und Schnittmenge in der Eigenschaftsleiste schaltet der
Haken **Abstand** einen Abstand ein; Regler (bis 20 mm) und Feld (bis 1000 mm) stellen ihn ein. Beim **Zuschneiden**
wirkt das schneidende Objekt um den Abstand grösser: rings um das Werkzeug bleibt Luft, das Werkzeug selbst bleibt
unverändert (z. B. Text über einer Fläche mit 2 mm Luft um die Buchstaben). Die **Schnittmenge** wird um den Abstand
verkleinert und hält so zu beiden Originalen Abstand. Die Ecken des Abstands sind rund wie beim Hilfsmittel Kontur.
Der Abstand gilt auch über das Menü; mit Bildern wird der Rahmen des SuperClips entsprechend grösser bzw. kleiner
(ist das Werkzeug selbst ein Bild, schneidet es ohne Abstand).

[Video: Speisekarte komplett gestalten – Muster, Verschmelzen, Fotos und Typografie](https://www.youtube.com/watch?v=DI_K6VM9rEI)

### Andockfenster Formen {#docker-shaping}

**Anordnen > Formen > Formen …** öffnet das Andockfenster **Formen**. Es zeigt eine Vorschau der gewählten Operation und lässt Sie bestimmen, was von den Originalen bleibt.

1. Wählen Sie die Quellobjekte aus.
2. Wählen Sie im Andockfenster die Operation.
3. Setzen oder löschen Sie **Originalquellobjekt beibehalten** und **Originalzielobjekt beibehalten**. Vorgabe: Zuschneiden behält die Quelle, die Schnittmenge beide.
4. Klicken Sie auf **Verschmelzen mit**, **Zuschneiden** bzw. **Schneiden mit** und danach auf das Zielobjekt. Bei den übrigen Operationen klicken Sie auf **Anwenden**; sie gelten für die Auswahl.

**Dicke offene Linien als Fläche (ab 0,5 mm Konturbreite)** (eingeschaltet): Offene Linien mit kräftiger Kontur schneiden, verschmelzen und schneiden zu mit ihrer sichtbaren Breite. So zerlegen Sie z. B. einen Schriftzug mit dicken Strichen in Streifen. Dünnere Linien und ausgeschaltete Option: wie bisher nur die Linie selbst.

## In Kurven umwandeln

- **Anordnen > In Kurven konvertieren** (`Strg+Q`) macht aus Rechteck, Ellipse, Polygon, Text und anderen Grundformen eine Kurve, deren Knoten Sie frei bearbeiten können. Striche der künstlerischen Medien werden dabei aufgetrennt. Die Eigenschaften der Grundform (z. B. Eckenradius) lassen sich danach nicht mehr ändern.
- **Anordnen > Umriss in Objekt umwandeln** (`Strg+Umschalt+Q`) macht aus der Kontur eine gefüllte Fläche, zum Beispiel für Schneideplotter.
- **Anordnen > Kurven verbinden** führt nahe beieinanderliegende Endpunkte der ausgewählten offenen Kurven zusammen. Trifft das Ende auf den eigenen Anfang, wird die Kurve geschlossen.

## Knoten bearbeiten mit Form

Kurven bearbeiten Sie mit dem Werkzeug [Form](03-werkzeuge.md#tool-shape) (`F10`). Wählen Sie die Kurve aus und schalten Sie auf Form, oder klicken Sie mit Form auf die Kurve.

<!-- Bild: Kurve mit gewählten Knoten, Steuerpunkten und Knotenmenü -->

### Knoten wählen und verschieben

- Klick auf einen Knoten wählt ihn, `Umschalt`+Klick ergänzt, ein Rahmen im Leeren wählt mehrere. **Bearbeiten > Alles auswählen > Knoten** (`Strg+Umschalt+Alt+A`) wählt alle.
- Ziehen verschiebt die gewählten Knoten; `Strg` beschränkt auf waagrecht oder senkrecht.
- Ein Klick auf ein Segment wählt seinen Endknoten. Ein Kurvensegment ziehen verbiegt es.
- An gewählten Knoten erscheinen die Steuerpunkte der anliegenden Kurvensegmente; ziehen Sie sie, um die Krümmung zu ändern.

### Knoten hinzufügen und löschen

- Doppelklick auf die Linie fügt dort einen Knoten ein.
- Doppelklick auf einen Knoten löscht ihn, `Entf` löscht alle gewählten Knoten.
- **Knoten hinzufügen** in der Eigenschaftsleiste setzt in der Mitte des Segments vor jedem gewählten Knoten einen neuen.

### Knotenbefehle

Die Befehle stehen in der Eigenschaftsleiste und im Knotenmenü (Rechtsklick auf einen Knoten):

| Befehl | Wirkung |
|---|---|
| Knoten hinzufügen / Knoten löschen | siehe oben |
| In Linie umwandeln | das Segment wird gerade |
| In Kurve umwandeln | das Segment bekommt Steuerpunkte und lässt sich biegen |
| Spitzer Knoten | die Steuerpunkte sind unabhängig: es entsteht eine Ecke |
| Glatter Knoten | die Steuerpunkte liegen auf einer Linie, können aber verschieden lang sein |
| Symmetrischer Knoten | die Steuerpunkte liegen auf einer Linie und sind gleich lang |
| Kurve schliessen/öffnen | verbindet Anfang und Ende bzw. öffnet die Kurve |
| Richtung umkehren | kehrt die Laufrichtung um (wichtig z. B. für Pfeilspitzen) |

Knotenarten gibt es nur bei Knoten mit Segmenten auf beiden Seiten. Getrennte Kurven fügen Sie mit **Anordnen > Kurven verbinden** zusammen, Teilpfade trennen Sie mit **Kombination aufheben** (`Strg+K`).

### Mehrere Knoten transformieren

Sind mehrere Knoten gewählt, legen Sie mit **Knoten strecken und skalieren** oder **Knoten drehen oder neigen** einen Rahmen um sie und transformieren sie wie Objekte (`Umschalt`: von der Mitte aus, `Strg`: 15°-Schritte beim Drehen). **Knoten waagrecht spiegeln** und **Knoten senkrecht spiegeln** spiegeln die gewählten Knoten.

[Video: Ornament-Bordüre aus einem Quadrat – Knoten drehen im Form-Werkzeug](https://www.youtube.com/watch?v=pE20JQipODE)

### Grundformen ohne Umwandlung

- **Rechteck:** Eckknoten ziehen rundet die Ecken, auch bei gedrehten oder geneigten Rechtecken. Ist **Alle Ecken gleich** aus, nur die eine Ecke.
- **Ellipse:** Knoten nach innen ziehen ergibt ein Kreissegment, nach aussen einen Bogen (`Strg`: 15°-Schritte).
- **Polygon und Stern:** Ein Knoten zieht alle entsprechenden Knoten mit. Aus den Ecken wird so ein Stern, aus den Seitenmitten ein Polygon mit geschwungenen Seiten. `Strg` beschränkt auf die radiale Richtung.

## Andockfenster Ecken {#docker-corners}

Das Andockfenster **Ecken** (**Fenster > Andockfenster > Ecken**) bearbeitet die spitzen Ecken von Kurven und Grundformen.

1. Wählen Sie die Objekte aus. Sollen nur bestimmte Ecken geändert werden, wählen Sie diese Knoten mit Form.
2. Wählen Sie **Abrunden**, **Ausbuchten** oder **Abschrägen**.
3. Tragen Sie den **Radius** (beim Abschrägen den **Abstand**) in mm ein.
4. Klicken Sie auf **Anwenden**.

Der Hinweis im Andockfenster zeigt, worauf es wirkt: auf alle spitzen Ecken der Auswahl oder nur auf die gewählten Knoten. Grundformen werden dabei in Kurven umgewandelt; Lage, Stil und Effekte bleiben. Der Radius gilt in mm, auch bei skalierten Objekten.

[Video: Würfel-Muster aus Sechsecken – Ecken abrunden und Smart-Füllung](https://www.youtube.com/watch?v=-cqhIu04bSM)

## Einrasten {#snapping}

Beim Zeichnen, Verschieben und Skalieren rasten Punkte an anderen Objekten, Hilfslinien, dem Gitter und der Seite ein. Ein Hinweis neben der Einrast-Stelle zeigt, woran.

- **Proportional skalieren** (an einer Ecke ziehen): Die gezogene Ecke rastet ein, das Seitenverhältnis bleibt. Rastet sie an einer senkrechten oder waagrechten Hilfslinie, bestimmt diese die neue Grösse.
- **Form-Werkzeug:** Knoten und Steuerpunkte rasten beim Ziehen ebenfalls ein, auch beim Ändern der Form eines Bildes.
- Der Fangbereich ist in Bildschirmpixeln angegeben (**Ausrichtungsradius**, siehe unten). Ausgezoomt umfasst er darum mehr Millimeter auf der Seite, eingezoomt weniger.

Ein- und ausschalten unter **Ansicht > Ausrichten an**:

| Eintrag | Taste |
|---|---|
| Hilfslinien | – |
| Objekte | `Alt+Z` |
| Seite | – |
| Gitter | `Strg+Y` |
| Dynamische Hilfslinien | `Alt+Umschalt+D` |
| Ausrichtungshilfslinien | `Alt+Umschalt+A` |
| Grundlinienraster | – |

**Ansicht > Ausrichten an > Einstellungen …** öffnet in den Optionen die Seite **An Objekten ausrichten**. Dort legen Sie fest:

- **Ausrichtungsradius** in Pixel: wie nahe die Maus kommen muss.
- **Ausrichtungs-Positionsmarkierungen anzeigen** und **Bildschirmtipp**.
- Die Einrast-Arten: **Knoten**, **Schnittpunkt**, **Mittelpunkt**, **Quadrant**, **Tangente**, **Senkrecht**, **Rand**, **Mitte**, **Textbasislinie**.

**Dynamische Hilfslinien** zeigen beim Zeichnen vorübergehende Linien durch Einrast-Punkte (mit Winkel- und Abstands-Bildschirmtipp). **Ausrichtungshilfslinien** zeigen, wenn Kanten oder Mitten des gezogenen Objekts mit anderen Objekten fluchten. Ihre Einstellungen stehen auf den gleichnamigen Seiten der Optionen. Hilfslinien, Gitter und Grundlinienraster beschreibt das Kapitel [Seiten und Ebenen](11-seiten-ebenen.md#guides).

### Gleiche Abstände und Seitenmitte {#equal-spacing}

Verschieben Sie ein Objekt neben anderen, rastet es ein, sobald sein Abstand zum Nachbarn gleich gross ist wie der Abstand auf der anderen Seite oder wie der Abstand zwischen den nächsten Nachbarn. Violette Strecken mit dem Mass in mm zeigen die gleichen Abstände, waagrecht in einer Reihe und senkrecht in einer Spalte. Beim Verschieben rastet das Objekt auch auf der waagrechten und der senkrechten Mitte der Seite ein; eine gestrichelte Linie zeigt sie. Beim Ändern der Grösse zeigt und fängt TANGENTA die gleichen Abstände ebenso.

So verteilen Sie drei oder mehr Objekte gleichmässig, ohne zu messen. Das gilt in beiden Perspektiven. Ausschalten lässt es sich unter **Extras > Optionen > Arbeitsbereich > Ausrichtungshilfslinien** mit **Gleiche Abstände anzeigen** (siehe [Ausrichtungshilfslinien](20-optionen.md#opt-ws-alignment-guides)).

## Diagramme {#charts}

Ein Diagramm zeigt Zahlen als Säulen, Balken, Linie, Fläche, Kreis, Ring oder Fortschrittsanzeige. Es ist ein eigenes Objekt: Die Zahlen bleiben im Dokument gespeichert, und das Diagramm zeichnet sich bei jeder Änderung neu. Es ist Vektorgrafik und bleibt in jeder Grösse scharf; der Text verwendet die Standardschrift des Dokuments.

> **Ablauf:** Schritt für Schritt unter [Diagramm aus einer Excel- oder Calc-Tabelle](18-ablaeufe.md#workflow-chart).

| Art | Wofür | Besonderes |
|---|---|---|
| **Säulendiagramm** | Werte vergleichen, zum Beispiel Umsatz je Quartal | auch gestapelt |
| **Balkendiagramm** | wie Säulen, aber waagrecht; gut für lange Namen | auch gestapelt |
| **Liniendiagramm** | Verlauf über die Zeit | geglättet, mit Punkten |
| **Flächendiagramm** | Verlauf mit gefüllter Fläche | auch gestapelt, geglättet |
| **Kreisdiagramm** | Anteile an einem Ganzen | nur die erste Reihe |
| **Ringdiagramm** | wie Kreis, mit Loch in der Mitte | nur die erste Reihe |
| **Fortschrittsanzeige** | ein Wert von einem Maximum, als Ring oder Balken, mit grosser Zahl | nur der erste Wert |

Alle Arten ausser der Fortschrittsanzeige gibt es auch **in 3D**: Säulen und Balken stehen als Quader, Zylinder, Kegel oder Pyramiden vor einem Boden und einer Rückwand mit den Gitternetzlinien, Kreis und Ring sind geneigt und haben eine Seitenwand, Linien und Flächen liegen als Bänder hintereinander. Die Körper sind in abgestuften Tönen der Reihenfarbe schattiert (Licht von links oben); Achsen, Werte und Legende bleiben flach. Auch in 3D bleibt alles Vektorgrafik.

### Einfügen

- **Einfügen > Diagramm > Diagramm …** öffnet den Dialog [Diagrammdaten](#dlg-chart): Art wählen, Zahlen eingeben oder einfügen, **Einfügen**.
- **Einfügen > Diagramm > Säulendiagramm** (und die übrigen Arten) fügt das Diagramm gleich mit Beispieldaten in die Mitte der sichtbaren Seite ein.
- In «Einfach»: Register **Elemente**, Abschnitt **Diagramme** mit Vorlagen wie «Säulen 100 %», «Halbring» und «Tacho» (siehe [Diagramme in «Einfach»](21-einfach.md#simple-elemente-charts)).

Ein neues Diagramm nimmt die Farben des Dokuments: die Hausfarben, wenn ein CI-Paket verknüpft ist, sonst die eigenen Farben der Dokumentpalette, sonst die Standardfarben. Einfügen ist ein Rückgängig-Schritt.

### Ändern

- **Doppelklick** auf das Diagramm oder **Diagrammdaten bearbeiten …** im Kontextmenü (Rechtsklick) öffnet den Dialog [Diagrammdaten](#dlg-chart) mit allen Einstellungen.
- Die **Eigenschaftsleiste** zeigt für ein ausgewähltes Diagramm Lage und Grösse, **Diagrammart**, je nach Art **Gestapelt** (dann auch **100 % (Anteile)**), **Geglättet**, **Punkte zeigen** und **Halbkreis** (Kreis, Ring; beim Fortschritt **Halbkreis (Tacho)**), die **Legende** (keine, oben, rechts, unten), **Werte anzeigen**, **3D** (eingeschaltet dazu **Körperform**, **Tiefe in Prozent** und **Neigung**), bei Kreis und Ring **Stücke herausziehen in Prozent**, **Diagrammdaten bearbeiten …** und die Farben (ein Klick auf das Farbfeld zeigt die Farbe jeder Reihe zum Ändern).
- In «Einfach» zeigt die Kontextleiste **Typ**, **Daten bearbeiten …**, **Farben**, **Legende**, Werte anzeigen, Gestapelt und **3D** (ein Menü: **3D-Darstellung** ein und aus, Körperform, Neigung **Flach von vorne**, **Leicht von oben** oder **Steil von oben**, bei Kreis und Ring **Stücke herausziehen**; siehe [Die Kontextleiste](21-einfach.md#simple-context)).
- Verschieben, skalieren und drehen Sie das Diagramm wie jedes andere Objekt. Die Schriftgrösse der Beschriftungen stellen Sie im Dialog ein.

Jede Änderung der Daten oder Einstellungen ist ein Rückgängig-Schritt.

### In Formen und Texte umwandeln

**Anordnen > In Kurven konvertieren** (`Strg+Q`) macht aus dem Diagramm eine gewöhnliche Gruppe aus Formen und Texten, in «Einfach» **Mehr … > In Formen und Texte umwandeln**. Danach können Sie jede Säule und jede Beschriftung einzeln gestalten, die Zahlen aber nicht mehr ändern. Das ist ein Rückgängig-Schritt.

### Ausgabe und Grenzen

- Am Bildschirm, im Druck, im PDF, in Bildern sowie in SVG und EPS erscheint das Diagramm als Vektorgrafik; Beschriftungen bleiben im PDF echter, durchsuchbarer Text.
- Formate ohne eigenes Diagramm (zum Beispiel CDR, AI und DXF) erhalten es als Gruppe aus Kurven und Texten.
- Ein Diagramm hat höchstens 100 Kategorien und 12 Reihen.
- Ältere Versionen von TANGENTA (bis 0.95) kennen keine Diagramme und können Dokumente mit Diagrammen nicht öffnen. Muss jemand das Dokument mit einer älteren Version öffnen, wandeln Sie die Diagramme vorher in Formen und Texte um.

## Diagrammdaten {#dlg-chart}

Der Dialog heisst beim Einfügen **Diagramm einfügen**, beim Ändern **Diagrammdaten bearbeiten**. Oben wählen Sie die Art, links stehen die Daten, rechts die Vorschau und darunter die Register **Darstellung** sowie **Farben und Schrift**. Die Vorschau zeigt jede Änderung sofort. **Einfügen** bzw. **OK** übernimmt alles in einem Rückgängig-Schritt, **Abbrechen** verwirft es.

### Art

Die Knöpfe oben zeigen die sieben Arten mit einem kleinen Bild in den gewählten Farben: **Säulendiagramm**, **Balkendiagramm**, **Liniendiagramm**, **Flächendiagramm**, **Kreisdiagramm**, **Ringdiagramm** und **Fortschrittsanzeige**. Ein Klick wechselt die Art; die Daten bleiben.

### Daten

Die Tabelle ist aufgebaut wie in einer Tabellenkalkulation:

- Die **erste Zeile** enthält die Namen der Reihen, zum Beispiel «2025» und «2026».
- Die **erste Spalte** enthält die Kategorien, zum Beispiel «Q1» bis «Q4» oder die Monate.
- In den übrigen Zellen stehen die Zahlen. Schreiben Sie sie wie gewohnt, auf Deutsch mit Komma (`12,5`).

Unter der Tabelle steht, wie viele Kategorien und Reihen es sind. Zellen ohne gültige Zahl sind rot und bleiben im Diagramm leer.

| Knopf | Wirkung |
|---|---|
| **Kategorie (Zeile) hinzufügen** | neue Zeile am Ende |
| **Markierte Zeilen entfernen** | löscht die markierten Kategorien |
| **Reihe (Spalte) hinzufügen** | neue Spalte am Ende |
| **Markierte Reihen entfernen** | löscht die markierten Reihen |
| **Tabelle aus der Zwischenablage übernehmen (Excel, LibreOffice Calc)** | ersetzt die Daten durch die kopierte Tabelle |
| **Tabelle importieren (CSV, Excel, Calc) …** | liest eine Datei: `.csv`, `.tsv`, `.txt`, `.xlsx` oder `.ods` |

**Aus Excel oder Calc einfügen:** Markieren Sie in der Tabellenkalkulation die Zellen samt Überschriften, kopieren Sie sie (`Strg+C`), klicken Sie in die Tabelle des Dialogs und drücken Sie `Strg+V`. TANGENTA erkennt selbst, ob die erste Zeile Namen und die erste Spalte Kategorien enthält. Steht beim Import keine Tabelle oder keine Zahl in der Datei, meldet der Dialog das.

Stehen in der ersten Spalte nur Jahreszahlen wie «2020» bis «2026», unter einer Überschrift wie «Jahr» oder einer leeren Ecke, gelten sie ebenfalls als Kategorien. `Strg+V` fügt wie in einer Tabellenkalkulation ab der gewählten Zelle ein; **Tabelle aus der Zwischenablage übernehmen** ersetzt dagegen alle Daten.

### Darstellung

| Feld | Wirkung | Gilt für |
|---|---|---|
| **Titel:** | Überschrift über dem Diagramm; leer = ohne Titel | alle |
| **Legende:** | **Keine**, **Oben**, **Rechts** oder **Unten** | alle ausser Fortschritt |
| **Werte anzeigen** | schreibt die Zahl an jede Säule, jeden Punkt oder jedes Stück | alle ausser Fortschritt |
| **Gitternetzlinien** | Hilfslinien an den Werten der Achse, hinter den Säulen und Linien | Säulen, Balken, Linie, Fläche |
| **Gestapelt** | Reihen übereinander statt nebeneinander | Säulen, Balken, Fläche |
| **Geglättet** | runde Kurven statt Ecken | Linie, Fläche |
| **Punkte zeigen** | Punkte an den Werten | Linie |
| **Einheit:** | Zeichen nach den Zahlen, zum Beispiel %, CHF, € oder kg; leer = keine | alle |
| **Nachkommastellen:** | **Automatisch** oder 0 bis 4 | alle |
| **Startwinkel:** | wo das erste Stück beginnt (0 bis 359 Grad) | Kreis, Ring |
| **Lochgrösse:** | Grösse des Lochs in Prozent | Ring, Fortschritt als Ring |
| **Maximum:** | der Wert, der dem vollen Ring bzw. Balken entspricht (100 = Prozent) | Fortschritt |
| **Darstellung:** | **Ring** oder **Balken** | Fortschritt |
| **3D:** | **3D-Darstellung** ein- oder ausschalten; **Tiefe** in Prozent (50 % = Säulen so tief wie breit, Kreis und Ring ein Viertel des Radius dick) und **Neigung** in Grad (10 bis 80: wie stark man von oben sieht) | alle ausser Fortschritt |
| **Körperform:** | **Quader**, **Zylinder**, **Kegel** oder **Pyramide**; gestapelt bilden Kegel und Pyramiden je Kategorie einen einzigen Körper mit der Spitze bei der Summe | Säulen, Balken in 3D |
| **Herausziehen:** | rückt die Stücke um so viele Prozent des Radius nach aussen, **Alle Stücke** oder nur eines (auch flach) | Kreis, Ring |

### Farben und Schrift

| Feld | Wirkung |
|---|---|
| **Farbreihe:** | **Hausfarben (CI «…»)**, wenn ein CI-Paket verknüpft ist, **Dokumentfarben**, **Standard**, **Blautöne**, **Warm**, **Grüntöne**, **Graustufen** oder **Eigene Farben**. Die Reihe «Standard» ist so gewählt, dass benachbarte Farben auch bei Farbfehlsichtigkeit unterscheidbar bleiben. |
| **Je Reihe:** bzw. **Je Kategorie:** | ein Farbknopf je Reihe, bei Kreis und Ring je Kategorie; eine eigene Farbe stellt die Farbreihe auf **Eigene Farben** |
| **Schrift:** | Farbe der Beschriftungen |
| **Hintergrund:** | **Fläche hinter dem Diagramm** ein- oder ausschalten und ihre Farbe wählen |
| **Schriftgrösse:** | Grösse der Beschriftungen in Punkt |
| **Ecken der Säulen:** | abgerundete Ecken in mm (Säulen, Balken) |
| **Linienstärke:** | Stärke der Linie in mm (Linie, Fläche) |
