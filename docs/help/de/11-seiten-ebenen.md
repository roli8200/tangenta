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

### Seiten einfügen {#dlg-insert-pages}

**Layout > Seite einfügen** (auch **Seiten einfügen …** im Kontextmenü eines Seitenreiters oder im Andockfenster Seiten):

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Anzahl Seiten:** | wie viele leere Seiten (1 bis 999) | 1 |
| **Einfügen:** | **Davor** oder **Danach** | Danach |
| **Seite:** | vor bzw. nach welcher Seite | die aktuelle |

In einem mehrsprachigen Dokument entstehen die neuen Seiten in allen Sprachen.

### Seite duplizieren {#dlg-duplicate-page}

**Layout > Seite duplizieren …** kopiert die aktuelle Seite:

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Neue Seite einfügen:** | **Vor der ausgewählten Seite** oder **Nach der ausgewählten Seite** | Nach |
| **Nur Ebenen kopieren** | eine leere Seite mit denselben Ebenen | |
| **Ebenen und Inhalt kopieren** | eine vollständige Kopie mit allen Objekten | ein |

### Seite verschieben {#dlg-move-page}

**Layout > Seite verschieben …** setzt eine Seite an eine andere Stelle:

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Seite:** | welche Seite (Nummer) | die aktuelle |
| **Neue Position:** | an welche Stelle sie kommt; die übrigen rücken nach | die aktuelle |

Schneller geht es, wenn Sie den Seitenreiter oder die Miniatur im Andockfenster Seiten an die neue Stelle ziehen.

> **Tipp:** Haben Sie versehentlich eine Seite gelöscht, holt **Bearbeiten > Rückgängig** sie zurück.

### Seitengrösse

Ist nichts ausgewählt, zeigt die Eigenschaftsleiste beim Auswahlwerkzeug die Seiteneinstellungen:

| Feld | Wirkung |
|---|---|
| **Papierformat** | Normformat wie A4 oder **Benutzerdefiniert** |
| **Seitenbreite**, **Seitenhöhe** | eigene Masse; die Seite wächst bzw. schrumpft nach allen Seiten gleich, der Inhalt bleibt in der Mitte |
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

## Buchansicht {#book-view}

> **Abläufe:** Schritt für Schritt unter [Buch und lange Dokumente](18-ablaeufe.md#workflow-book) und [Heft mit Rückendrahtheftung](18-ablaeufe.md#workflow-booklet).

**Ansicht > Buchansicht** zeigt das Dokument wie ein Büchlein, das vor Ihnen auf dem Tisch liegt. Am Anfang sehen Sie nur die Titelseite; die Kante rechts zeigt die Seiten, die noch folgen. Danach liegen jeweils zwei Seiten offen nebeneinander: 2 und 3, 4 und 5 … Die letzte Seite (Rückseite) liegt allein links.

- **Umblättern:** Klicken Sie auf das Eselsohr unten rechts; es hebt sich, wenn die Maus darüber steht. Das Blatt dreht sich um den Rücken, danach liegt die nächste Doppelseite vor Ihnen. Das Eselsohr unten links blättert zurück. `Bild ab` und `Bild auf` blättern ebenso.
- **Gestalten:** Beide Seiten der Doppelseite sind bearbeitbar; ein Klick auf die andere Seite wirkt dort sofort. Objekte dürfen über den Bund (die Mitte) reichen, zum Beispiel ein Bild über beide Seiten: Es erscheint auf beiden Seiten, auch im PDF und im Druck.
- **Bund:** Der Schatten in der Mitte und die Seitenkanten sind nur am Bildschirm zu sehen.
- **Andere Ansicht:** Ein Objekt gehört zu der Seite, auf der Sie es angelegt haben. Schalten Sie die Buchansicht aus, bleibt das Dokument trotzdem ein Buch: Was über den Bund reicht, zeigt auch die Nachbarseite an, und PDF und Druck geben es auf beiden Seiten aus – jede Einzelseite mit ihrem Teil, am Bund abgeschnitten. Bearbeiten können Sie das Objekt auf seiner eigenen Seite. Abschalten lässt sich das unter **Extras > Optionen … > Dokument > Layout** (bei ausgeschalteter Buchansicht) mit **Buch: Objekte über den Bund auf beiden Seiten ausgeben**.
- **Text über den Bund:** Eine Schlagzeile darf über beide Seiten laufen; lassen Sie in der Mitte eine kleine Lücke, damit kein Buchstabe im Falz verschwindet.
- **Sprachen:** Die Sprachreiter wechseln die Sprache des ganzen Buchs; **Nebeneinander** legt die Doppelseite der zweiten Sprache darunter (siehe [Mehrsprachige Dokumente](#languages)).

Ein neues Buch legen Sie mit **Neues Dokument …** auf der Startseite oder mit **Datei > Neu** mit der Ansicht **Buchansicht (Buch, Broschüre)** an. Legt **Datei > Neu** gleich ein Dokument an, ohne zu fragen, schalten Sie unter **Extras > Optionen … > Arbeitsbereich > Allgemein** «Dialogfeld 'Neue Dokumente' anzeigen» ein. Für geheftete Broschüren wählen Sie eine durch 4 teilbare Seitenzahl. Die Buchansicht wird mit dem Dokument gespeichert.

## Masterseite

Die Masterseite enthält alles, was auf **jeder** Seite erscheinen soll, etwa Logo, Kopfzeile, Hintergrund oder Seitenrand.

- **Anordnen > Auf Masterseite verschieben** verschiebt die ausgewählten Objekte auf die Masterseite. Sie erscheinen danach auf allen Seiten.
- **Anordnen > Auf aktuelle Seite verschieben** holt sie zurück auf die aktuelle Seite.

Ist ein Objekt der Masterseite ausgewählt, zeigt die Statusleiste den Zusatz «(Masterseite)». Im [Objekt-Manager](#docker-objects) steht die Masterseite zuoberst.

Eine Seite dieses oder eines anderen Dokuments lässt sich auch als verknüpftes Objekt auf eine andere Seite setzen, etwa eine Anzeige in einer Zeitschrift oder ein Flyer verkleinert in einer Übersicht: siehe [Seite platzieren](12-dateien.md#dlg-place-page).

## Mehrsprachige Dokumente {#languages}

> **Ablauf:** Schritt für Schritt unter [Mehrsprachige Dokumente](18-ablaeufe.md#workflow-languages).

Ein Dokument kann es in mehreren Sprachen geben, zum Beispiel einen Prospekt auf Deutsch, Englisch und Französisch. Jede Seite existiert dann in jeder Sprache als eigene Seite: Texte, Bilder und Lage lassen sich je Sprache frei ändern, das Seitenlayout bleibt gemeinsam.

### Sprache anlegen {#dlg-new-language}

1. Wählen Sie **Layout > Sprachen > Neue Sprache …** (oder «+» in der Sprachleiste). Der Dialog **Neue Sprache** erklärt oben: Jede Seite wird als Kopie in der neuen Sprache angelegt; Texte, Bilder und Lage lassen sich danach je Sprache frei ändern, neue Seiten gibt es automatisch in allen Sprachen.
2. **Sprache des Dokuments:** Beim ersten Mal wählen Sie die Sprache, in der das Dokument geschrieben ist (zum Beispiel «Deutsch (Schweiz)»); danach steht sie nur noch da. **Neue Sprache:** wählen Sie die Zielsprache; die Liste schlägt eine Sprache vor, die es im Dokument noch nicht gibt.
3. Mit **Gleich alle Seiten mit der KI übersetzen** übersetzt TANGENTA alle Seiten mit dem KI-Zugang aus **Extras > Optionen > Global > KI** (siehe [KI](09-ki.md)). Ohne diesen Haken legt es jede Seite als Kopie an; Sie übersetzen später Seite für Seite oder von Hand.

### Sprache wechseln

- **Sprachleiste über dem Lineal:** ein Reiter je Sprache. Der Punkt am Reiter zeigt den Zustand der aktuellen Seite: grün übersetzt, grau noch nicht übersetzt (Kopie des Originals), orange veraltet. «+» legt eine weitere Sprache an.
- **Kurzwahl unten neben den Seitenreitern:** das Kürzel der aktiven Sprache, zum Beispiel «EN»; ein Klick zeigt alle Sprachen und die Befehle.
- Die Seite bleibt beim Wechsel dieselbe. In einer übersetzten Sprache tragen die Seitenreiter denselben farbigen Punkt.

### Übersetzen

- **Seite übersetzen** (rechts in der Sprachleiste) übersetzt die aktuelle Seite aus dem Original. Formatierungen innerhalb eines Absatzes (fett, kursiv, Farbe) bleiben erhalten, Seitenzahlen ebenso; Tabellenzellen mit Text werden mit übersetzt.
- **Alle Seiten übersetzen** (Menü «⋯» bzw. **Layout > Sprachen**) arbeitet alle noch nicht übersetzten und veralteten Seiten der Reihe nach ab. Sie können währenddessen weiterarbeiten; **Abbrechen** hält an.
- Ändern Sie danach die Originalseite, wird die Übersetzung als **veraltet** markiert. In der übersetzten Ansicht ist jede geänderte Stelle **umrahmt**: orange «Text geändert» bzw. «geändert» (Lage, Grösse, Format, Bild), grün gestrichelt «neu im Original», rot gestrichelt «im Original gelöscht». Zeigen Sie mit der Maus auf einen Rahmen, erscheint der Vergleich Wort für Wort: Gestrichenes rot durchgestrichen, Neues grün.
- **Geändertes übersetzen** übernimmt nur diese Stellen aus dem Original und übersetzt nur die geänderten und neuen Texte. Alles andere auf der Seite, auch Ihre eigenen Korrekturen, bleibt. Ein Schritt Rückgängig nimmt beides zurück.
- **Ganze Seite neu übersetzen** (Menü «⋯») ersetzt die Seite durch eine frische Übersetzung des Originals. Bei Dokumenten aus älteren Versionen, die sich den Stand beim Übersetzen noch nicht gemerkt haben, heisst der Knopf **Neu übersetzen** und wirkt so.
- **Seite neu aus dem Original kopieren** setzt die Seite ohne Übersetzung auf das Original zurück.

Jeder dieser Schritte lässt sich mit `Strg+Z` zurücknehmen.

### Sprachen nebeneinander {#languages-compare}

**Nebeneinander** in der Sprachleiste zeigt dieselbe Seite in einer zweiten Sprache daneben; mit dem Pfeil wählen Sie die Sprache. Mit **Doppelseiten anzeigen** liegt die Doppelseite der zweiten Sprache darunter, Zeile für Zeile. Ein Klick auf die zweite Sprache wechselt dorthin.

### Was je Sprache gilt

- **Seiten:** Neue, gelöschte, verschobene und duplizierte Seiten gelten in allen Sprachen. Die Seitengrösse ist in allen Sprachen gleich.
- **Verkettete Textrahmen** laufen in jeder Sprache für sich durch dieselbe Kette; ein Überlauf zeigt sich nur in der betroffenen Sprache.
- **Silbentrennung** folgt der Sprache der Seite (Deutsch, Englisch, Französisch, Italienisch, Spanisch, Portugiesisch).
- **Rechtschreibprüfung** wechselt mit der angezeigten Sprache (Wörterbücher für Deutsch, Englisch, Französisch, Italienisch, Spanisch und Portugiesisch liegen bei).
- **Masterseite:** Sie ist für alle Sprachen gemeinsam.
- **Als PDF freigeben** fragt bei mehrsprachigen Dokumenten: **Alle Sprachen (je ein PDF)** schreibt zum Beispiel `prospekt-de-CH.pdf` und `prospekt-en-US.pdf`. Drucken und Exportieren nehmen die angezeigte Sprache.
- **Sprache entfernen** (Menü «⋯») löscht eine Sprache mit allen ihren Seiten; die Originalsprache bleibt immer.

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
- Die Leiste über dem Baum enthält die Befehle für [Ebenen](#layers):

| Knopf | Wirkung |
|---|---|
| **Neue Ebene** | legt über der aktiven Ebene eine neue an |
| **Neue Masterebene (auf allen Seiten)** | legt eine Ebene der Masterseite an; ihr Inhalt erscheint auf allen Seiten |
| **Ebene löschen** | entfernt die Ebene mit ihrem Inhalt (die letzte Ebene einer Seite bleibt) |
| **Ebene nach oben**, **Ebene nach unten** | ändern die Reihenfolge der Ebenen |
| **Auswahl auf die aktive Ebene verschieben** | legt die gewählten Objekte in die aktive Ebene |

Rechts neben jeder Ebene schalten drei Symbole **Sichtbar**/**Verborgen**, **Wird gedruckt und exportiert**/**Wird nicht gedruckt** und **Bearbeitbar**/**Gesperrt** um. Ein Klick auf den Namen macht eine Ebene zur aktiven Ebene (neue Objekte kommen dorthin), ein Doppelklick benennt Ebenen und Objekte um.

Ein Klick auf einen Eintrag wählt das Objekt aus; mit `Strg`+Klick oder `Umschalt`+Klick wählen Sie mehrere. Liegt das Objekt auf einer anderen Seite, wechselt TANGENTA dorthin. Umgekehrt markiert der Objekt-Manager immer, was Sie auf der Zeichenfläche auswählen – praktisch, um ein verdecktes Objekt zu finden.

![Objekt-Manager mit Masterseite, zwei Seiten und aufgeklappter Gruppe](img/docker-objects.png)

## Seitenzahlen {#page-numbers}

**Layout > Seitenzahl einfügen** setzt automatisch nummerierte Seitenzahlen:

- **Auf allen Seiten** legt die Seitenzahl unten in der Mitte auf die Masterebene «Seitenzahlen». Jede Seite zeigt ihre eigene Nummer.
- **Auf der aktiven Ebene** setzt sie nur auf die aktuelle Seite.
- **Seitenzahl als Feld im Text** und **Seitenanzahl als Feld im Text** fügen beim Bearbeiten eines Textes ein Feld an der Schreibmarke ein, z. B. «Seite # von #».

Beim Bearbeiten steht ein Feld als «#», sonst zeigt es die Nummer der Seite. Felder lassen sich formatieren wie anderer Text, und sie stimmen auch beim Drucken, Exportieren und in der Mehrseitenansicht.

## Textvariablen {#text-variables}

**Text > Einfügen** (oder **Rechtsklick > Einfügen** beim Schreiben) setzt eine Variable ein, deren Wert TANGENTA je Seite
selbst einsetzt: beim Schreiben an der Schreibmarke, sonst am Ende des ausgewählten Textes; ist nichts ausgewählt, entsteht
für Seitenzahl, «Seite x von y», Datum, Dateiname und Kolumnentitel ein neuer Text unten in der Seitenmitte. Hier stehen
auch **Seitenzahl auf allen Seiten** und **Inhaltsverzeichnis …**:

| Variable | Wert |
|---|---|
| **«Seite x von y»** | fügt «Seite # von #» mit den beiden Seitenzahl-Feldern ein |
| **Kolumnentitel (Absatz eines Stils)** | der Text des ersten bzw. letzten Absatzes mit dem gewählten Absatzstil auf der Seite, z. B. die Kapitelüberschrift. Steht auf der Seite keiner, gilt der letzte davor. |
| **Datum (heute)** | das heutige Datum beim Anzeigen, Drucken und Exportieren |
| **Dateiname** | der Name der Datei ohne Endung |
| **Fussnote …** | eine Fussnote: im Text eine hochgestellte Nummer (fortlaufend durch das ganze Dokument), unten im Mengentextrahmen eine kurze Trennlinie und der Fussnotentext in kleinerer Schrift; der Text darüber rückt entsprechend zusammen. Zum Ändern die Fussnote löschen und neu einfügen. |
| **Querverweis …** | Verweis auf einen Absatz mit Absatzstil (z. B. eine Überschrift), siehe [Querverweis](#dlg-cross-reference) |

Beim Bearbeiten steht eine Variable als Schild, z. B. «‹Kolumnentitel: Überschrift 1›», sonst ihr Wert. Ein Kolumnentitel
gehört meist auf die Masterseite (Kopfzeile): dann zeigt jede Seite das Kapitel, in dem sie liegt, und er folgt sofort,
wenn Sie eine Überschrift ändern. Im Gegensatz zu den Datumsfeldern in Vorlagen ([DD], [MMM] …), die beim Öffnen der
Vorlage einmal eingesetzt werden, bleiben Textvariablen lebendig. Beim Übersetzen einer Seite bleiben sie erhalten.

### Querverweis {#dlg-cross-reference}

**Text > Einfügen > Querverweis …** (beim Schreiben auch im Kontextmenü) setzt an der Schreibmarke einen Verweis auf einen anderen Absatz. Der Dialog **Querverweis** listet die möglichen Ziele: alle Absätze mit einem Absatzstil, etwa Überschriften, je als «S. 3 · Überschrift 1 · Anfahrt» (Seite, Stil, Text).

| Feld | Wirkung |
|---|---|
| Liste | das Ziel; ein Doppelklick übernimmt es gleich |
| **Form:** | **siehe Seite 12**, **Seitenzahl: 12** (nur die Zahl), **Text des Ziels** oder **«Text», Seite 12** |

Seite und Text bleiben aktuell, auch wenn sich das Ziel verschiebt oder umbenannt wird; fehlt das Ziel, steht «??». Gibt es keinen Absatz mit Absatzstil, ist **OK** grau: Legen Sie zuerst Überschriften mit einem [Absatzstil](06-text.md#docker-styles) an.

## Inhaltsverzeichnis {#toc}

**Layout > Inhaltsverzeichnis …** erstellt ein Inhaltsverzeichnis aus allen Absätzen mit bestimmten Absatzstilen
(Fenster > Andockfenster > Stile), z. B. «Überschrift 1» und «Überschrift 2»:

1. Haken Sie im Dialog die Absatzstile an und wählen Sie je Stil die **Ebene** (Ebene 2 und tiefer wird eingerückt,
   Ebene 1 fett). Stile mit «Überschrift», «Kapitel» oder «Titel» im Namen sind schon vorgeschlagen.
2. **Titel:** Überschrift des Verzeichnisses (leer = ohne).
3. **Füllzeichen:** Punkte, Linie, Striche oder keine zwischen Eintrag und Seitenzahl; **Seitenzahlen rechtsbündig**
   setzt die Seitenzahl an den rechten Rand.

Das Verzeichnis entsteht als Mengentext auf der aktuellen Seite und lässt sich wie jeder Text verschieben, vergrössern,
verknüpfen und formatieren. Die **Seitenzahlen bleiben von selbst aktuell**, auch wenn Seiten dazukommen. Ändern Sie den
Text einer Überschrift, holt **Layout > Inhaltsverzeichnisse aktualisieren** die neuen Einträge. Ist ein Verzeichnis
ausgewählt, öffnet **Layout > Inhaltsverzeichnis …** seine Einstellungen zum Ändern.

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

## Gitter {#grid}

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

## Lineale {#rulers}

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

### Lineale kalibrieren {#dlg-calibrate-rulers}

Damit 100 % Zoom der echten Grösse entspricht, gleichen Sie das Lineal am Bildschirm einmal mit einem echten Lineal ab: **Extras > Optionen … > Arbeitsbereich > Hilfsmittelpalette > Zoom/Schwenken**, Knopf **Lineale kalibrieren …**. Halten Sie ein Lineal an den Bildschirm und stellen Sie die Grösse in Prozent so ein, dass die Zentimeter des gezeichneten Lineals mit dem echten übereinstimmen. **OK** übernimmt den Wert; er gilt für alle Dokumente.
