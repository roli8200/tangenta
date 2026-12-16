# Füllung und Kontur

Jedes Objekt hat eine Füllung (die Fläche) und eine Kontur (die Umrisslinie). Dieses Kapitel zeigt, wie Sie Farben wählen, Farbverläufe, Muster und Maschenfüllungen anlegen und Konturen mit Breite, Linienstil, Ecken und Pfeilspitzen einstellen.

## Überblick

Füllung und Kontur erreichen Sie auf mehreren Wegen:

- **Farbpalette** am rechten Fensterrand: Linksklick füllt, Rechtsklick färbt die Kontur.
- **Anordnen > Füllung** und **Anordnen > Kontur** mit allen Füllarten und Konturbefehlen. Dieselben Befehle liegen in den Ausklappmenüs **Füllung** und **Kontur** der Hilfsmittel-Leiste.
- **Eigenschaftsleiste**: Konturbreite, Linienstil und Pfeilspitzen des ausgewählten Objekts.
- **Andockfenster Objekteigenschaften** (`Alt+Enter`): Füllung, Kontur, Transparenz und Mischmodus auf einen Blick.

| Befehl | Tastenkürzel |
|---|---|
| Gleichmässige Füllung … | `Umschalt+F11` |
| Farbverlauf … | `F11` |
| Konturstift … | `F12` |
| Konturfarbe … | `Umschalt+F12` |
| Interaktive Füllung (Werkzeug) | `G` |
| Maschenfüllung (Werkzeug) | `M` |
| Objekteigenschaften | `Alt+Enter` |

> **Tipp:** Ist nichts ausgewählt, wenn Sie eine Farbe wählen, gilt sie als Vorgabe für die Objekte, die Sie danach zeichnen.

## Farbpalette

Die Farbpalette zeigt die Standardfarben als Farbfelder. Das Feld **Keine** (durchgestrichen) entfernt Füllung oder Kontur.

- **Linksklick** auf ein Farbfeld: Füllung der ausgewählten Objekte.
- **Rechtsklick** auf ein Farbfeld: Konturfarbe der ausgewählten Objekte.
- **Farbe ziehen**: Ziehen Sie ein Farbfeld mit der linken Maustaste auf ein Objekt, erhält dieses Objekt die Farbe als Füllung – auch wenn es nicht ausgewählt ist. Mit dem Werkzeug **Interaktive Füllung** färbt eine gezogene Farbe einen Verlaufsknoten oder fügt auf der Verlaufslinie einen neuen Knoten ein.
- Die Schaltfläche oben an der Palette (**Farbleiste aufklappen**) zeigt alle Farben in Spalten nebeneinander.
- Passen nicht alle Farben in die Leiste, blättern Sie mit den Pfeilen oder dem Mausrad.
- Fahren Sie mit der Maus über ein Farbfeld, zeigt der Tipp Name, RGB-Werte und Hex-Wert der Farbe.

Eigene Farben fügen Sie mit der **Farbpipette** hinzu (siehe «Farben aufnehmen mit der Pipette» weiter unten).

<!-- Bild: Farbpalette, rechts aufgeklappt, mit Tipp über einem Farbfeld -->

## Dokumentpalette

Die **Dokumentpalette** ist die Farbleiste unten über der Statusleiste (**Fenster > Dokumentpalette**). Sie gehört zum Dokument und wird mit ihm gespeichert.

- Vorne stehen **+** (neue Farbe) und das Feld **keine**, danach Ihre **eigenen Farben**. Hinter einem feinen Strich folgen von selbst alle übrigen Farben, die im Dokument vorkommen (Füllungen, Verlaufsfarben, Konturen, Textfarben).
- **Linksklick** färbt die Füllung der Auswahl, **Rechtsklick** die Kontur. Ein Feld lässt sich wie in der Farbleiste auf die Zeichenfläche ziehen.
- **Neue Farbe**: Klick auf **+** öffnet den Farbdialog.
- **Farben aus der Farbleiste übernehmen**: ein Farbfeld der Farbleiste rechts (oder aus dem Farbdialog) mit der Maus in die Dokumentpalette ziehen.
- **Menü**: Rechtsklick auf eine freie Stelle oder Rechtsklick auf einem Feld gedrückt halten. Dort gibt es **Neue Farbe …**, **Farben der Auswahl hinzufügen**, für eigene Farben **Farbe bearbeiten …** und **Aus der Palette entfernen**, für vorkommende Farben **Farbe in der Palette festhalten**.

Änderungen an der Dokumentpalette lassen sich rückgängig machen.

## Farbe wählen {#dlg-color}

Der Farbdialog erscheint überall, wo Sie eine einzelne Farbe festlegen: bei **Anordnen > Füllung > Gleichmässige Füllung …** (`Umschalt+F11`), **Anordnen > Kontur > Konturfarbe …** (`Umschalt+F12`) und bei jedem Farbfeld in anderen Dialogen.

Der Dialog hat zwei Register:

- **Modelle**: Wählen Sie unter **Modell:** zwischen RGB und HSB. Im grossen Feld stellen Sie Sättigung und Helligkeit ein, im senkrechten Streifen daneben den Farbton.
- **Paletten**: die **Standard-RGB-Palette** als Raster. Mit dem Regler **Tönung:** hellen Sie die gewählte Farbe auf (100 = volle Farbe).

Rechts im Dialog:

- **Pipette** (Symbol oben links): Klicken Sie darauf und danach irgendwo auf den Bildschirm, um eine Farbe aufzunehmen – auch ausserhalb von TANGENTA.
- **Vorschau**: oben die bisherige, unten die neue Farbe.
- **Hex**: der Farbwert als Hex-Zahl, z. B. `1F5FAE`. Sie können ihn direkt eintippen.
- Drei Zahlenfelder mit den Werten des gewählten Modells (R, G, B bzw. H, S, B).
- **Name:** Wählen Sie eine benannte Farbe aus der Standardpalette.

Bestätigen Sie mit **OK**.

## Gleichmässige Füllung

Eine gleichmässige Füllung ist eine einzige Farbe.

1. Wählen Sie das Objekt aus.
2. Klicken Sie eine Farbe in der Palette an – oder wählen Sie **Anordnen > Füllung > Gleichmässige Füllung …** (`Umschalt+F11`) und stellen Sie die Farbe im [Farbdialog](#dlg-color) ein.

**Anordnen > Füllung > Keine Füllung** macht das Objekt innen durchsichtig; es bleibt nur die Kontur sichtbar.

## Farbverlauf {#dlg-gradient}

Ein Farbverlauf geht von einer Farbe in eine andere über, über beliebig viele Zwischenfarben. Öffnen Sie den Dialog mit **Anordnen > Füllung > Farbverlauf …** (`F11`). Hat das Objekt noch keinen Verlauf, beginnt der Dialog mit einem linearen Verlauf von der bisherigen Füllfarbe nach Weiss.

Einstellungen im Dialog **Farbverlauf**:

| Feld | Wirkung |
|---|---|
| **Typ:** | **Linear** (geradlinig), **Radial** (kreisförmig von der Mitte aus) oder **Konisch** (rund um den Mittelpunkt) |
| **Mittelpunktverschiebung** – **Horizontal:** / **Vertikal:** | verschiebt den Mittelpunkt von radialen und konischen Verläufen, in Prozent der Objektgrösse |
| **Winkel:** | Richtung des Verlaufs in Grad |
| **Randauffüllung:** | Anteil am Anfang und Ende, der die Endfarbe unverändert zeigt (0 bis 49 %) |

Unter **Farbübergang** wählen Sie:

- **Zwei Farben**: **Von:** und **Bis:** legen Anfangs- und Endfarbe fest, der Regler **Mittelpunkt:** verschiebt die Stelle, an der beide Farben halb gemischt sind.
- **Benutzerdefiniert**: Auf der Farbleiste legen Sie beliebig viele Farbstopps an. Ein Klick wählt einen Farbstopp, Ziehen verschiebt ihn, ein Doppelklick fügt einen neuen hinzu, `Entf` löscht den gewählten. Für den gewählten Stopp stellen Sie **Position:** (in %) und **Farbe:** ein.

Die Vorschau zeigt den Verlauf in den Proportionen des Objekts.

![Dialog Farbverlauf mit benutzerdefiniertem Verlauf aus drei Farbstopps](img/dlg-gradient.png)

### Verlauf direkt im Objekt bearbeiten

Mit dem Werkzeug **Interaktive Füllung** (`G`) legen Sie Verläufe direkt auf der Zeichenfläche an, siehe auch [Werkzeuge](03-werkzeuge.md#tool-fill).

1. Wählen Sie das Objekt aus und drücken Sie `G`.
2. Ziehen Sie über das Objekt: Es entsteht ein linearer Verlauf von der bisherigen Füllfarbe nach Weiss, entlang der gezogenen Linie.
3. Ziehen Sie die Endpunkte, um Richtung und Länge zu ändern.

Weitere Handgriffe:

- **Knoten anklicken**: Neben dem Knoten erscheint ein kleines Fenster mit Farbe, Pipette, Transparenz des Knotens und – bei Zwischenknoten – seiner Position.
- **Doppelklick auf die Verlaufslinie**: fügt dort einen Knoten mit der Farbe an dieser Stelle ein.
- **Rechtsklick auf einen Zwischenknoten** oder `Entf`: entfernt ihn.
- **Palettenfarbe anklicken**, während ein Knoten gewählt ist: färbt den Knoten.
- **Palettenfarbe auf einen Knoten oder die Linie ziehen**: färbt den Knoten bzw. fügt einen neuen Knoten in dieser Farbe ein.
- Bei zwei Farben verschieben Sie mit dem Regler in der Mitte der Linie den Mittelpunkt.

In der Eigenschaftsleiste stellen Sie dabei **Füllart** (Keine Füllung, Gleichmässig, Linear, Radial, Konisch), **Anfangsfarbe**, **Endfarbe**, **Verlaufswinkel** und **Randauffüllung** ein. **Farbverlauf …** öffnet den Dialog.

[Video: Buchstabe T als gefaltetes Band – Smart-Füllung und Farbverlauf](https://www.youtube.com/watch?v=kMmbYMK-XjA)
[Video: Infografik mit gefalteten Papierbändern – Verläufe, Glanzlicht und Farbton](https://www.youtube.com/watch?v=WIikt-8EeLI)
[Video: Logo gestalten: Lotus-Tropfen mit Bézier-Werkzeug und Verläufen](https://www.youtube.com/watch?v=WoF8l2iVe-w)

## Muster- und Texturfüllung {#dlg-pattern}

**Anordnen > Füllung > Musterfüllung …** und **Anordnen > Füllung > Texturfüllung …** öffnen den Dialog **Muster- und Texturfüllung**. Oben wählen Sie die Art:

- **Zweifarbig**: ein Muster aus der Liste in zwei Farben. **Vordergrund:** und **Hintergrund:** legen die Farben fest.
- **Bitmap**: ein Bild wird gekachelt. Mit **Bild laden …** wählen Sie eine eigene Bilddatei (PNG, JPEG, BMP, GIF, TIFF).
- **Textur**: eine erzeugte Struktur aus der Liste in zwei Farben (**Farbe 1:**, **Farbe 2:**). **Neu würfeln** erzeugt eine neue Variante derselben Textur.

**Kachel:** bestimmt die Grösse einer Musterkachel in Millimetern. Die Vorschau rechts zeigt das Ergebnis.

<!-- Bild: Dialog Muster- und Texturfüllung mit gewählter Textur -->

## Maschenfüllung

Eine Maschenfüllung legt ein Netz aus Knoten über das Objekt; jeder Knoten hat eine eigene Farbe, dazwischen gehen die Farben weich ineinander über. So entstehen Farbverläufe in mehrere Richtungen, etwa für Glanzlichter oder Stoff.

1. Wählen Sie das Werkzeug **Maschenfüllung** (`M`), siehe auch [Werkzeuge](03-werkzeuge.md#tool-mesh).
2. Klicken Sie in das Objekt. Das Netz wird mit der bisherigen Füllfarbe angelegt.
3. Klicken Sie einen Knoten an und dann eine Farbe in der Palette.

Weitere Handgriffe:

- **Knoten ziehen**: verschiebt die gewählten Knoten.
- `Umschalt`+Klick: Knoten zur Auswahl hinzufügen oder entfernen.
- Ziehen im Objekt neben den Knoten: Auswahlrahmen über mehrere Knoten.
- In der Eigenschaftsleiste stellen Sie die **Spaltenanzahl des Netzes** und die **Anzahl Reihen des Netzes** ein. **Netz löschen** macht wieder eine gleichmässige Füllung daraus.

Die Vorgabe für neue Netze steht unter **Extras > Optionen … > Arbeitsbereich > Hilfsmittelpalette > Maschenfüllung**.

<!-- Bild: Ellipse mit Maschenfüllung, Netz mit ausgewählten Knoten -->

## Kontur

Die Kontur ist die Linie, die ein Objekt umrandet bzw. die eine offene Linie bildet.

Schnell geht es so:

- **Rechtsklick** auf eine Palettenfarbe: Konturfarbe.
- **Anordnen > Kontur**: **Haarlinie**, **0,25 mm**, **0,5 mm**, **1 mm**, **2 mm** setzen die Breite direkt, **Keine Kontur** entfernt sie.
- **Eigenschaftsleiste**: Feld **Konturbreite** und Liste **Linienstil**. Bei Linien mit offenen Enden kommen **Pfeilspitze am Anfang** und **Pfeilspitze am Ende** dazu.

Möchten Sie die Kontur als eigenes, füllbares Objekt weiterbearbeiten, wählen Sie **Anordnen > Umriss in Objekt umwandeln** (`Strg+Umschalt+Q`).

### Konturstift {#dlg-outline-pen}

Alle Einstellungen der Kontur finden Sie im Dialog **Konturstift**: **Anordnen > Kontur > Konturstift …** (`F12`).

| Einstellung | Wirkung |
|---|---|
| **Farbe:** | Konturfarbe; **Keine Kontur** entfernt die Kontur |
| **Breite:** | Linienbreite in mm |
| **Stil:** | durchgehend oder gestrichelt/gepunktet |
| **Ecken** | **Spitz**, **Rund** oder **Abgeschrägt** |
| **Linienenden** | **Flach**, **Rund** oder **Eckig** |
| **Konturposition** | **Mittig** auf dem Pfad, ganz **Innen** oder ganz **Aussen** |
| **Pfeilspitzen** – **Anfang:** / **Ende:** | Pfeilspitze an den Linienenden, z. B. Pfeil offen, Dreieck, Widerhaken, Kreis, Quadrat, Raute, Querstrich, Doppelpfeil, Punkt |
| **Hinter Füllung** | die Kontur liegt hinter der Füllung; von breiten Konturen bleibt so nur die äussere Hälfte sichtbar |
| **Mit Objekt skalieren** | die Konturbreite wächst und schrumpft mit, wenn Sie das Objekt skalieren |
| **Kalligrafie** – **Strecken:** / **Winkel:** | formt die Feder zur Ellipse: unter 100 % wird die Feder flacher, der Winkel dreht sie. Die Linie wird dadurch je nach Richtung dicker oder dünner. **Standard** setzt auf 100 % und 0° zurück |
| **Variable Breite** | die Breite ändert sich entlang der Linie: Vorlagen wie **Spitz an beiden Enden**, **Spitz am Ende**, **Bauchig**, **Eingeschnürt** oder **Pinselstrich**. Im Profil darunter ziehen Sie die Punkte (Breite als Vielfaches der Konturbreite), ein Doppelklick fügt einen Punkt hinzu, ein Rechtsklick entfernt ihn |

Die **Vorschau:** rechts zeigt eine Fläche und eine offene Linie mit den aktuellen Einstellungen.

![Dialog Konturstift mit Pfeilspitzen und Kalligrafie-Feder](img/dlg-outline-pen.png)

[Video: Text in Form biegen: Hülle aus Objekt, Goldverlauf und doppelte Kontur](https://www.youtube.com/watch?v=mULVFW4GiXg)

## Objekteigenschaften {#docker-properties}

Das Andockfenster **Objekteigenschaften** zeigt die wichtigsten Eigenschaften der Auswahl und lässt sie direkt ändern. Öffnen Sie es mit **Bearbeiten > Objekteigenschaften** (`Alt+Enter`) oder **Fenster > Andockfenster > Objekteigenschaften**.

Oben steht, was ausgewählt ist (ein Objekt mit seiner Art oder die Anzahl der Objekte). Darunter:

| Feld | Wirkung |
|---|---|
| **Name:** | eigener Name des Objekts; er erscheint im Objekt-Manager und in der Statusleiste (nur bei einem einzelnen Objekt) |
| **Füllung:** | zeigt die Füllart bzw. Farbe; ein Klick öffnet den Farbdialog für eine gleichmässige Füllung |
| **Kontur:** | zeigt die Konturfarbe; ein Klick öffnet den Farbdialog |
| **Konturbreite:** | Breite in mm |
| **Linienstil:** | **Durchgehend** oder einer der Strichstile |
| **Transparenz:** | gleichmässige Transparenz in Prozent |
| **Mischmodus:** | wie das Objekt mit dem Untergrund verrechnet wird, siehe [Effekte](07-effekte.md) |
| **Unschärfe:** | Gausssche Unschärfe in mm |
| **Gesperrt** | sperrt das Objekt gegen Auswählen und Verändern |
| **Link:** | Webadresse, Mailadresse, Telefonnummer oder `#seite-N`; ungültige Adressen bleiben rot umrandet und ändern nichts. **…** öffnet den Dialog [Link](04-objekte.md#dlg-link) |
| **Alternativtext:** | kurze Beschreibung für Bildschirmleser; **…** öffnet den Dialog [Alternativtext](04-objekte.md#dlg-alt-text) |

## Farben aufnehmen mit der Pipette

Die Pipetten liegen im gemeinsamen Ausklappmenü der Hilfsmittel-Leiste, siehe auch [Werkzeuge](03-werkzeuge.md#tool-eyedropper).

### Farbpipette

1. Wählen Sie die **Farbpipette**.
2. Klicken Sie auf eine Stelle der Zeichnung. Die Farbe wird aufgenommen und als Farbfeld neben dem Mauszeiger angezeigt; der Zeiger wird zum Farbeimer.
3. Klicken Sie in ein Objekt, um es damit zu füllen. Ein Klick auf den Rand des Objekts (oder mit gedrückter `Umschalt`-Taste) setzt stattdessen die Konturfarbe.

- `Strg`+Klick nimmt eine neue Farbe auf, `Esc` verwirft die aufgenommene Farbe.
- **Auswahl vom Desktop** in der Eigenschaftsleiste: Nehmen Sie eine Farbe irgendwo auf dem Bildschirm auf, auch in einem anderen Programm.
- **Zur Palette hinzufügen**: Die aufgenommene Farbe erscheint als eigene Farbe in der Farbpalette.

### Attributpipette

Die **Attributpipette** überträgt ganze Eigenschaften von einem Objekt auf andere.

1. Wählen Sie in der Eigenschaftsleiste, was übertragen wird: **Eigenschaften (Füllung, Kontur, Text)**, **Transformationen (Grösse, Drehung)** und/oder **Effekte (Transparenz, Unschärfe)**.
2. Klicken Sie das Vorlageobjekt an.
3. Klicken Sie nacheinander die Objekte an, die die Eigenschaften erhalten sollen.

`Strg`+Klick nimmt ein neues Vorlageobjekt auf, `Esc` beendet.

### Eigenschaften kopieren {#dlg-copy-properties}

**Bearbeiten > Eigenschaften kopieren von …** überträgt gezielt auf die ausgewählten Objekte: Kreuzen Sie **Umrissstift (Breite, Linienstil, Pfeile)**, **Umrissfarbe**, **Füllung** und/oder **Texteigenschaften** an und klicken Sie danach das Objekt an, von dem die Eigenschaften stammen.
