# Seiten, Ebenen und Hilfsmittel

Ein Dokument kann viele Seiten haben, dazu eine Masterseite für alles, was auf jeder Seite erscheinen soll. Dieses Kapitel zeigt, wie Sie Seiten anlegen, ordnen und in der Grösse ändern, wie Sie mit Ebenen und dem Objekt-Manager arbeiten und wie Hilfslinien, Gitter und Lineale beim genauen Platzieren helfen.

## Seiten {#pages}

### Seiten wechseln

- Klicken Sie unten im Dokumentfenster auf den Reiter einer Seite.
- `Bild↑` / `Bild↓` oder **Layout > Vorige Seite** / **Layout > Nächste Seite**.
- Doppelklick auf eine Miniatur im Andockfenster [Seiten](#docker-pages).

### Seiten einfügen, löschen und ordnen

Die Seitenbefehle finden Sie im Menü **Layout**, im Kontextmenü eines Seitenreiters (Rechtsklick) und im Andockfenster **Seiten**:

| Befehl | Wirkung |
|---|---|
| **Seite einfügen** | öffnet den Dialog **Seiten einfügen**: **Anzahl Seiten:**, **Einfügen:** **Davor** oder **Danach**, bezogen auf **Seite:** |
| **Seite davor einfügen** / **Seite danach einfügen** | eine leere Seite direkt neben der aktuellen (Kontextmenü) |
| **Seite duplizieren …** | kopiert die Seite; Sie wählen **Vor der ausgewählten Seite** oder **Nach der ausgewählten Seite** und **Nur Ebenen kopieren** (leere Seite mit gleichen Ebenen) oder **Ebenen und Inhalt kopieren** |
| **Seite umbenennen …** | eigener **Seitenname:**; bleibt das Feld bei «Seite n», behält die Seite ihren automatischen Namen |
| **Seite verschieben …** | setzt die Seite an eine **Neue Position:** |
| **Seite löschen** | entfernt die aktuelle Seite samt Inhalt |
| **Seitenausrichtung wechseln** | wechselt zwischen Hoch- und Querformat |

Am schnellsten ordnen Sie Seiten um, indem Sie einen Seitenreiter an eine neue Stelle ziehen.

> **Tipp:** Haben Sie versehentlich eine Seite gelöscht, holt **Bearbeiten > Rückgängig** sie zurück.

### Seitengrösse

Ist nichts ausgewählt, zeigt die Eigenschaftsleiste beim Auswahlwerkzeug die Seiteneinstellungen:

| Feld | Wirkung |
|---|---|
| **Papierformat** | Normformat wie A4 oder **Benutzerdefiniert** |
| **Seitenbreite**, **Seitenhöhe** | eigene Masse |
| **Hochformat**, **Querformat** | Ausrichtung |
| **Alle Seiten** / **Aktuelle Seite** | ob die Grösse für alle Seiten oder nur für die aktuelle gilt |
| **Einheiten:** | Masseinheit für Lineale und alle Zahlenfelder |
| **Verschiebungsabstand (Pfeiltasten)** | wie weit ein Druck auf eine Pfeiltaste ein Objekt verschiebt |
| **Duplikatabstand waagrecht** / **senkrecht** | Versatz beim Duplizieren |

Ausführlicher geht es unter **Extras > Optionen … > Dokument > Seitengrösse** (`Strg+J`), u. a. mit **Grösse nur auf aktuelle Seite anwenden**, **Seitenrand anzeigen** und **Randanschnitt:**.

In der Mehrseitenansicht ändern Sie die Grösse einer Seite auch mit der Maus (siehe unten).

[Video: Mehrere Seiten verwalten – Seiten-Andockfenster und Mehrseitenansicht](https://www.youtube.com/watch?v=snarzYb2rqY)

## Andockfenster Seiten {#docker-pages}

Das Andockfenster **Seiten** (**Fenster > Andockfenster > Seiten**) zeigt alle Seiten als Miniaturen.

- **Suchen**: filtert die Seiten nach ihrem Namen.
- **Seite hinzufügen**: fügt hinter der aktuellen Seite eine leere Seite ein.
- **Seite löschen**: löscht die aktuelle Seite.
- **Mehrseitenansicht**: schaltet die Mehrseitenansicht ein und aus.
- **Einstellungen der Mehrseitenansicht** (Zahnrad): **Layout:** **Raster**, **Waagrecht** oder **Senkrecht**, dazu **Spalten:** und **Abstand:**.
- **Optionen**: alle Seitenbefehle als Menü.
- Unten wählen Sie **Listenansicht** oder **Rasteransicht** und mit dem Regler die **Miniaturgrösse**.

Ziehen Sie eine Miniatur an eine andere Stelle, um die Seite zu verschieben; eine blaue Linie zeigt die Einfügestelle. Ein Doppelklick zeigt die Seite.

![Andockfenster Seiten in der Rasteransicht mit sechs Miniaturen](img/docker-pages.png)

## Mehrseitenansicht

**Ansicht > Mehrseitenansicht** zeigt alle Seiten nebeneinander; alle bleiben bearbeitbar. **Ansicht > Alle Seiten einpassen** zoomt so, dass alle Seiten sichtbar sind.

- Klicken Sie in eine Seite, um sie zur aktuellen Seite zu machen.
- Ziehen Sie Objekte von einer Seite auf eine andere.
- Klicken Sie auf den Namen einer Seite, um die Seite auszuwählen; ein Rechtsklick darauf zeigt die Seitenbefehle.
- Ist eine Seite ausgewählt, ziehen Sie an ihren Griffen, um sie grösser oder kleiner zu machen. Mit `Umschalt` bleibt sie dabei zentriert.

Die Anordnung stellen Sie im Andockfenster **Seiten** unter dem Zahnrad ein.

<!-- Bild: Mehrseitenansicht mit vier Seiten im Raster, eine Seite ausgewählt -->

## Masterseite

Die Masterseite enthält alles, was auf **jeder** Seite erscheinen soll, etwa Logo, Kopfzeile, Hintergrund oder Seitenrand.

- **Anordnen > Auf Masterseite verschieben** verschiebt die ausgewählten Objekte auf die Masterseite. Sie erscheinen danach auf allen Seiten.
- **Anordnen > Auf aktuelle Seite verschieben** holt sie zurück auf die aktuelle Seite.

Ist ein Objekt der Masterseite ausgewählt, zeigt die Statusleiste den Zusatz «(Masterseite)». Im [Objekt-Manager](#docker-objects) steht die Masterseite zuoberst.

## Ebenen {#layers}

Jede Seite enthält Objekte in Ebenen. Ein neues Dokument hat auf jeder Seite die Ebene «Ebene 1», die Masterseite die Ebene «Master-Ebene 1». Dateien aus anderen Programmen, etwa CDR-Dateien, bringen ihre eigenen Ebenen mit.

Ebenen verwalten Sie im [Objekt-Manager](#docker-objects):

- **Aktive Ebene**: Ein Klick auf den Namen einer Ebene macht sie zur aktiven Ebene (fett). Neue Objekte kommen in diese Ebene.
- **Neue Ebene** legt eine Ebene über der aktiven an, **Neue Masterebene (auf allen Seiten)** eine Ebene der Masterseite, deren Inhalt auf allen Seiten erscheint.
- **Umbenennen**: Doppelklick auf den Namen. Das geht auch für Objekte.
- Die drei Symbole rechts schalten die Ebene **sichtbar/verborgen**, **drucken/nicht drucken** und **gesperrt/bearbeitbar**. Objekte verborgener oder gesperrter Ebenen lassen sich nicht auswählen; nicht druckbare Ebenen fehlen beim Drucken und Exportieren.
- **Ebene nach oben** / **Ebene nach unten** ändern die Reihenfolge der Ebenen.
- **Auswahl auf die aktive Ebene verschieben** legt die gewählten Objekte in die aktive (bzw. die angeklickte) Ebene.
- **Ebene löschen** entfernt die Ebene mit ihrem Inhalt. Die letzte Ebene einer Seite bleibt.

Dieselben Befehle stehen im Kontextmenü (Rechtsklick) des Objekt-Managers.

Innerhalb einer Ebene ordnen Sie Objekte mit **Anordnen > Anordnung**:

| Befehl | Tastenkürzel |
|---|---|
| **Nach vorn auf der Seite** | `Strg+Pos1` |
| **Nach hinten auf der Seite** | `Strg+Ende` |
| **Nach vorn auf der Ebene** | `Umschalt+Bild↑` |
| **Nach hinten auf der Ebene** | `Umschalt+Bild↓` |
| **Eins nach vorn** | `Strg+Bild↑` |
| **Eins nach hinten** | `Strg+Bild↓` |

## Objekt-Manager {#docker-objects}

Der **Objekt-Manager** (**Fenster > Andockfenster > Objekt-Manager**) zeigt den Aufbau des Dokuments als Baum: zuoberst die **Masterseite**, darunter die Seiten, in jeder Seite die Ebenen und darin die Objekte. Das vorderste Objekt steht jeweils oben.

- Die aktuelle Seite ist fett und aufgeklappt.
- Gruppen lassen sich aufklappen («Gruppe aus 3 Objekten»).
- Objekte mit eigenem Namen erscheinen unter diesem Namen. Den Namen vergeben Sie im Andockfenster [Objekteigenschaften](05-fuellung-kontur.md#docker-properties).
- Ausgeblendete Ebenen erscheinen grau, die aktive Ebene fett.
- Die Leiste über dem Baum enthält die Befehle für [Ebenen](#layers).

Ein Klick auf einen Eintrag wählt das Objekt aus; mit `Strg`+Klick oder `Umschalt`+Klick wählen Sie mehrere. Liegt das Objekt auf einer anderen Seite, wechselt TANGENTA dorthin. Umgekehrt markiert der Objekt-Manager immer, was Sie auf der Zeichenfläche auswählen – praktisch, um ein verdecktes Objekt zu finden.

![Objekt-Manager mit Masterseite, zwei Seiten und aufgeklappter Gruppe](img/docker-objects.png)

## Seitenzahlen {#page-numbers}

**Layout > Seitenzahl einfügen** setzt automatisch nummerierte Seitenzahlen:

- **Auf allen Seiten** legt die Seitenzahl unten in der Mitte auf die Masterebene «Seitenzahlen». Jede Seite zeigt ihre eigene Nummer.
- **Auf der aktiven Ebene** setzt sie nur auf die aktuelle Seite.
- **Seitenzahl als Feld im Text** und **Seitenanzahl als Feld im Text** fügen beim Bearbeiten eines Textes ein Feld an der Schreibmarke ein, z. B. «Seite # von #».

Beim Bearbeiten steht ein Feld als «#», sonst zeigt es die Nummer der Seite. Felder lassen sich formatieren wie anderer Text, und sie stimmen auch beim Drucken, Exportieren und in der Mehrseitenansicht.

## Hilfslinien {#guides}

Hilfslinien sind Linien, an denen Sie Objekte ausrichten. Sie werden weder gedruckt noch exportiert.

### Hilfslinien setzen und ändern

1. Blenden Sie die Lineale ein (**Ansicht > Lineale**).
2. Ziehen Sie aus dem oberen Lineal eine waagrechte, aus dem linken Lineal eine senkrechte Hilfslinie auf die Seite.

- **Verschieben**: Klicken Sie die Hilfslinie an und ziehen Sie sie.
- **Löschen**: Ziehen Sie sie zurück ins Lineal, oder wählen Sie sie aus und drücken `Entf`.
- **Drehen**: Klicken Sie die Hilfslinie zweimal an. An den Enden erscheinen Drehgriffe; den Drehpunkt ⊙ können Sie frei verschieben, auch neben die Linie.

Ist eine Hilfslinie ausgewählt, zeigt die Eigenschaftsleiste:

| Feld | Wirkung |
|---|---|
| **Ankerpunkt x** / **Ankerpunkt y** | Lage der Hilfslinie |
| **Winkel der Hilfslinie (gegen den Uhrzeigersinn)** | schräge Hilfslinien |
| **Waagrecht stellen** / **Senkrecht stellen** | setzt den Winkel auf 0° bzw. 90° |
| **Hilfslinie auf allen Seiten** / **Hilfslinie nur auf dieser Seite** | ob die Hilfslinie auf allen Seiten gilt (Vorgabe) oder nur auf der aktuellen |

### Anzeigen und einrasten

- **Ansicht > Hilfslinien** blendet die Hilfslinien ein und aus.
- **Ansicht > Ausrichten an > Hilfslinien** lässt Objekte beim Verschieben an den Hilfslinien einrasten.
- **Ansicht > Ausrichten an > Dynamische Hilfslinien** (`Alt+Umschalt+D`) zeigt beim Zeichnen und Verschieben vorübergehende Hilfslinien aus den Punkten anderer Objekte.
- **Ansicht > Ausrichten an > Ausrichtungshilfslinien** (`Alt+Umschalt+A`) zeigt Linien, sobald Kanten oder Mitten zweier Objekte auf gleicher Höhe liegen.

### Hilfslinien genau eingeben

Unter **Extras > Optionen … > Dokument > Hilfslinien** legen Sie Hilfslinien mit Zahlen an:

- **Horizontal** und **Vertikal**: Position eingeben, **Hinzufügen**; ausgewählte Einträge **Verschieben** oder **Löschen**, **Alle löschen**. **Nur auf dieser Seite** beschränkt eine neue Hilfslinie auf die aktuelle Seite.
- **Hilfslinien**: schräge Hilfslinien mit Punkt und **Winkel:**.
- **Voreinstellungen**: fertige Sätze wie **Ein-Zentimeter-Ränder**, **Randanschnittbereich**, **Seitenränder**, **Druckbarer Bereich**, **Dreispaltiges Rundschreiben** oder **Grundgitter**. Unter **Benutzerdefinierte Voreinstellungen** bestimmen Sie **Ränder:**, **Spalten:**, **Spaltenabstand:** und Raster selbst. **Voreinstellung zuweisen** legt die Hilfslinien an.

Auf der obersten Seite **Hilfslinien** stellen Sie **Hilfslinien anzeigen**, **An Hilfslinien ausrichten** und die Farben ein.

<!-- Bild: Seite mit Hilfslinien aus der Voreinstellung «Dreispaltiges Rundschreiben» -->

[Video: Buchumschlag mit Tropfenform gestalten – Smart-Füllung und Hilfslinien](https://www.youtube.com/watch?v=mnA88k2pVYM)

## Gitter

Das Dokumentgitter ist ein regelmässiges Raster über der Seite.

- **Ansicht > Gitter** blendet es ein und aus.
- **Ansicht > Ausrichten an > Gitter** (`Strg+Y`) lässt Objekte am Gitter einrasten.

Einstellungen unter **Extras > Optionen … > Dokument > Gitter**:

| Einstellung | Wirkung |
|---|---|
| **Angabe:** | **Gitterlinien pro Millimeter** oder **Abstand in Millimetern** |
| **Horizontal:** / **Vertikal:** | Dichte bzw. Abstand in beiden Richtungen |
| **An Gitter ausrichten**, **Gitter anzeigen** | wie im Menü **Ansicht** |
| **Als Linien** / **Als Punkte** | Darstellung des Gitters |

Auf derselben Seite stellen Sie das [Grundlinienraster](06-text.md#baseline-grid) für Mengentext und das **Pixelgitter** ein. Das Pixelgitter erscheint erst ab 800 % Vergrösserung; **An Pixel ausrichten** lässt Objekte an ganzen Pixeln einrasten.

## Lineale

**Ansicht > Lineale** blendet die Lineale oben und links ein und aus. Sie zeigen die Masse in der Einheit des Dokuments und die Mausposition.

- **Nullpunkt verschieben**: Ziehen Sie aus der Ecke zwischen den beiden Linealen auf die Zeichenfläche. Dort liegt danach der Nullpunkt.
- **Lineal-Optionen**: Doppelklicken Sie auf die Ecke zwischen den Linealen.
- **Einheit wechseln**: Ist nichts ausgewählt, wählen Sie die Einheit in der Eigenschaftsleiste unter **Einheiten:**. In Zahlenfelder können Sie auch eine andere Einheit tippen, etwa `10 pt` oder `3 cm`; TANGENTA rechnet um.

Unter **Extras > Optionen … > Dokument > Lineale**:

| Einstellung | Wirkung |
|---|---|
| **Schrittweite:** | Verschiebung pro Druck auf eine Pfeiltaste |
| **Grössere Schrittweite (Umschalt): ×** / **Kleinere Schrittweite (Strg): ÷** | Faktor für Pfeiltaste mit `Umschalt` bzw. `Strg` |
| **Einheiten** – **Horizontal:** / **Vertikal:** | Masseinheiten der Lineale |
| **Ursprung** – **Horizontal:** / **Vertikal:** | Lage des Nullpunkts |
| **Unterteilungen pro Einheit:** | Teilstriche der Lineale |
| **Lineale anzeigen** | wie **Ansicht > Lineale** |
| **Zeichnungsmassstab** – **1 mm auf der Seite entspricht (mm):** | für Pläne im Massstab: bei 100 zeigen Lineale und Statusleiste die wirklichen Masse für 1:100 |

Bearbeiten Sie Mengentext, setzen Sie im oberen Lineal Tabulatoren, siehe [Text](06-text.md).
