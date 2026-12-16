# Text

TANGENTA kennt zwei Arten von Text: Grafiktext für Titel, Schriftzüge und kurze Beschriftungen und Mengentext für längere Texte in Rahmen. Dieses Kapitel zeigt, wie Sie Text schreiben, formatieren, an einem Pfad entlang führen, auf mehrere Rahmen verteilen, am Grundlinienraster ausrichten und die Rechtschreibung prüfen.

## Text schreiben

Wählen Sie das Werkzeug **Text** (`F8`), siehe auch [Werkzeuge](03-werkzeuge.md#tool-text).

- **Grafiktext**: Klicken Sie auf die Zeichenfläche und tippen Sie los. Die Grundlinie der ersten Zeile liegt am Klickpunkt. Grafiktext hat keinen Rahmen; jede neue Zeile beginnen Sie mit `Enter`.
- **Mengentext**: Ziehen Sie einen Rahmen auf und tippen Sie. Der Text bricht am Rahmenrand automatisch um.

Bestehenden Text bearbeiten Sie, indem Sie ihn mit dem Textwerkzeug anklicken. `Esc` beendet die Bearbeitung. Text, aus dem Sie alle Zeichen gelöscht haben, verschwindet beim Beenden.

Beim Tippen gelten diese Tasten:

| Taste | Wirkung |
|---|---|
| `Enter` | neuer Absatz |
| `Tab` | Tabulator einfügen |
| `Strg+Pfeil links` / `Strg+Pfeil rechts` | ein Wort zurück / vor |
| `Pos1` / `Ende` | Zeilenanfang / Zeilenende |
| `Strg+Pos1` / `Strg+Ende` | Textanfang / Textende |
| `Strg+Rücktaste` / `Strg+Entf` | Wort links / rechts löschen |
| `Umschalt`+Klick oder Ziehen | Text markieren |
| `Strg+B` / `Strg+I` / `Strg+U` | fett / kursiv / unterstrichen |
| `Esc` | Bearbeitung beenden |

> **Tipp:** Solange Sie tippen, gehören alle Tasten dem Text. Buchstaben-Kürzel wie `F` oder `T` wechseln dann nicht das Werkzeug.

### Textfelder mit automatischer Höhe {#text-autoheight}

Texte, die Sie in «Einfach» einfügen, sind **Textfelder**: Mengentextrahmen, deren Höhe dem Text folgt. Der Text bricht an der Rahmenbreite um; schreiben Sie mehr, wird der Rahmen höher, löschen Sie Text, wird er niedriger. So läuft nie Text über, und es bleibt kein leerer Raum unter dem Text.

- Die Griffe links und rechts ändern die Breite; der Rahmen behält seine automatische Höhe.
- Ziehen Sie in «Fortgeschritten» den oberen oder unteren Griff, wird das Textfeld zum gewöhnlichen Mengentextrahmen mit dieser festen Höhe.
- Verknüpfen Sie ein Textfeld mit einem weiteren Rahmen, gelten die festen Höhen der Kette.

Ältere Versionen von TANGENTA lesen ein Textfeld als Mengentextrahmen in der Höhe, die es beim Speichern hatte. Mehr zur Arbeit mit Textfeldern in «Einfach»: [Das Textfeld](21-einfach.md#simple-textfeld).

<!-- Bild: Grafiktext und Mengentext mit gestricheltem Rahmen nebeneinander -->

## Zeichen und Absätze formatieren

Die Eigenschaftsleiste zeigt beim Textwerkzeug und bei ausgewähltem Text:

| Feld | Wirkung |
|---|---|
| **Schriftart** | Schrift wählen oder suchen (siehe unten) |
| **Schriftgrösse** | Grösse in Punkt |
| **Fett**, **Kursiv**, **Unterstrichen** | Schriftschnitt der markierten Zeichen |
| **Linksbündig**, **Zentriert**, **Rechtsbündig**, **Blocksatz** | Ausrichtung der Absätze |
| **Silbentrennung verwenden** | nur Mengentext: trennt Wörter am Zeilenende |
| **Am Grundlinienraster ausrichten** | nur Mengentext, siehe [Grundlinienraster](#baseline-grid) |

Während Sie tippen, wirken Schriftart, Grösse und Schnitt auf die markierten Zeichen bzw. auf das, was Sie als Nächstes tippen. Ist das Textobjekt nur ausgewählt (nicht in Bearbeitung), gelten die Einstellungen für den ganzen Text.

Bei **Grafiktext** bestimmt die Ausrichtung auch, welche Stelle stehen bleibt, wenn der Text länger oder kürzer wird: linksbündig die linke Kante, **zentriert die Mitte**, **rechtsbündig die rechte Kante**. Ein rechtsbündiger Grafiktext wächst beim Tippen also nach links, ein zentrierter nach beiden Seiten. Das gilt auch, wenn Sie Schrift oder Grösse ändern oder ein Datumsfeld einer Vorlage gefüllt wird. Das Umstellen der Ausrichtung allein verschiebt den Text nicht.

Die **Textfarbe** wählen Sie wie bei jedem Objekt: Linksklick auf eine Palettenfarbe füllt die Buchstaben, Rechtsklick gibt ihnen eine Kontur. Mehr dazu in [Füllung und Kontur](05-fuellung-kontur.md).

### Schrift suchen

Tippen Sie im Feld **Schriftart** einen Teil des Namens, z. B. `pop`. Die Liste zeigt alle Schriften, die diesen Text irgendwo im Namen enthalten; Gross- und Kleinschreibung spielen keine Rolle. Passen mehrere Schriften, bleibt die Trefferliste offen und Sie wählen eine aus. Tippen Sie einen vollständigen Namen und drücken `Enter`, wird diese Schrift gewählt. Zuletzt benutzte Schriften stehen zuoberst in der Liste.

Welche Schriften die Liste zeigt, stellen Sie unter **Extras > Optionen … > Arbeitsbereich > Text > Schriften** ein.

### Tabulatoren

Bearbeiten Sie Mengentext, zeigt das obere Lineal den Rahmen hell an.

- Klicken Sie ins Lineal über dem Rahmen, um einen Tabulator zu setzen.
- Ziehen Sie einen Tabulator seitlich, um ihn zu verschieben.
- Ziehen Sie ihn nach unten aus dem Lineal, um ihn zu entfernen.

Mit `Tab` springt der Text zum nächsten Tabulator.

### Aufzählungszeichen und Initiale

Im Menü **Text** schalten Sie zwei Absatzformate ein und aus:

- **Text > Aufzählungszeichen**: setzt ein Aufzählungszeichen vor den Absatz.
- **Text > Initiale**: vergrössert den ersten Buchstaben des Absatzes über drei Zeilen.

Nummerierte Listen (1., 2., 3. …), Durchgestrichen und Gross- und Kleinschreibung setzen Sie in «Einfach» in der Kontextleiste, siehe [Text gestalten](21-einfach.md#simple-context-text). Sie bleiben in «Fortgeschritten» erhalten.

Während Sie tippen, wirken beide Befehle auf den Absatz mit der Schreibmarke bzw. auf alle markierten Absätze; ist ein Textobjekt nur ausgewählt, auf den ganzen Text.

<!-- Bild: Absatz mit Initiale über drei Zeilen und eine Aufzählung -->

### Grafiktext aufteilen und in Kurven umwandeln

- **Anordnen > Kombination aufheben** (`Strg+K`) teilt Grafiktext auf: mehrzeiliger Text in Zeilen, eine Zeile in Wörter, ein Wort in einzelne Zeichen. Die Teile bleiben Text und stehen an derselben Stelle.
- **Anordnen > In Kurven konvertieren** (`Strg+Q`) macht aus Text Kurven. Danach lässt sich der Text nicht mehr bearbeiten, aber jeder Buchstabe mit dem Formwerkzeug verformen.

### Text suchen und ersetzen {#dlg-replace-text}

- **Bearbeiten > Alles auswählen > Text** wählt alle Textobjekte aus.
- **Bearbeiten > Suchen und ersetzen > Text ersetzen …** ersetzt einen Text im ganzen Dokument. Im Dialog geben Sie **Suchen nach:** und **Ersetzen durch:** ein; **Gross-/Kleinschreibung beachten** und **Nur ganze Wörter** grenzen die Suche ein. **Alle ersetzen** ersetzt jede Fundstelle, die Statusleiste meldet die Anzahl. Ein `Strg+Z` nimmt alles zurück.

[Video: Immobilien-Flyer komplett gestalten – Fotofelder, SuperClip und Typografie](https://www.youtube.com/watch?v=2BEWZDCxU9A)

## Andockfenster Texteigenschaften: Abstände, Einzüge und Spalten {#docker-text}

Das Andockfenster **Texteigenschaften** (**Fenster > Andockfenster > Texteigenschaften**) stellt Zeichenabstand, Absatz, Spalten und Textumfluss ein. Beim Bearbeiten im Textwerkzeug wirkt es auf die markierten Zeichen bzw. die Absätze mit der Schreibmarke, sonst auf die ganzen gewählten Texte.

| Einstellung | Wirkung |
|---|---|
| **Zeichen** – **Zeichenabstand:** | Abstand zwischen den Buchstaben in Tausendstel der Schriftgrösse (‰ Geviert); negative Werte rücken zusammen |
| **Absatz** – **Zeilenabstand:** | Abstand der Zeilen in % der normalen Zeilenhöhe |
| **Abstand vor:** / **Abstand nach:** | Leerraum vor bzw. nach dem Absatz in Punkt (vor dem ersten Absatz eines Rahmens gilt kein Abstand) |
| **Einzug links:** / **Einzug rechts:** | Abstand des Absatzes vom Rahmenrand in mm |
| **Erste Zeile:** | zusätzlicher Einzug der ersten Zeile; negative Werte ergeben einen hängenden Einzug |
| **Grundlinienraster:** | wie der Absatz dem [Grundlinienraster](#baseline-grid) des Dokuments folgt: **Alle Zeilen**, **Nur erste Zeile** oder **Nicht ausrichten** |
| **Hurenkinder und Schusterjungen vermeiden** / **Mindestens:** | bricht ein Absatz in die nächste Spalte oder den nächsten verknüpften Rahmen um, bleiben am Anfang und am Ende mindestens so viele Zeilen beisammen (2 bis 5). Ein **Schusterjunge** (erste Zeile allein unten) zieht den ganzen Absatz hinüber, gegen ein **Hurenkind** (letzte Zeile allein oben) wandern weitere Zeilen mit. Ebenso gilt ein **einzelnes Wort allein auf der letzten Zeile** eines Absatzes als Hurenkind: TANGENTA nimmt dann das vorletzte Wort mit auf die letzte Zeile. Neue Mengentexte haben die Einstellung mit 2 Zeilen eingeschaltet; sie gehört auch zu den Absatzstilen. |
| **Letzter Tabulator rechtsbündig am Rand** / **Füllzeichen:** | der letzte Tabulator im Absatz springt rechtsbündig an den Rahmenrand; Punkte, Linie oder Striche füllen die Lücke (Inhaltsverzeichnis, Preisliste: «Kaffee ....... 4.50») |
| **Rahmen** – **Spalten:** / **Spaltenabstand:** | teilt einen Mengentextrahmen in gleich breite Spalten; der Text fliesst von Spalte zu Spalte und danach in verknüpfte Rahmen |

### Textumfluss

Mengentext kann um andere Objekte herumfliessen. Wählen Sie das Objekt (Bild, Form, Kurve) und stellen Sie im Bereich **Textumfluss** des Andockfensters ein:

- **Umfluss:** **Kein**, **Kontur** (der Text folgt der Form des Objekts) oder **Rechteck** (der Text weicht dem umgebenden Rechteck aus).
- **Abstand:** Leerraum zwischen Objekt und Text in mm.

Der Umfluss wirkt auf allen Mengentext derselben Seite; Objekte auf der Masterseite wirken auf allen Seiten. Verschieben Sie das Objekt, fliesst der Text sofort neu. Eine Zeile nimmt den ersten freien Platz neben dem Objekt, der breit genug ist.

## Stile {#docker-styles}

Stile speichern Formatierungen unter einem Namen. Ändern Sie einen Stil, ändern sich alle Objekte, die ihn verwenden. Das Andockfenster **Stile** (**Fenster > Andockfenster > Stile**) verwaltet vier Arten:

- **Absatzstile**: Schrift, Ausrichtung, Abstände und Einzüge eines Absatzes.
- **Zeichenstile**: Schrift, Grösse, Schnitt, Farbe und Zeichenabstand einzelner Zeichen. Ein Zeichenstil gilt vor dem Absatzstil.
- **Objektstile**: Füllung und Kontur einer Form.
- **Farbstile**: eine benannte Farbe für Füllung oder Kontur.

**Absatz- und Zeichenstile** legen Sie mit **Neu …** an und ändern sie mit **Bearbeiten …** im [Stil-Dialog](#dlg-style).

So arbeiten Sie mit Objekt- und Farbstilen:

1. Formatieren Sie ein Objekt so, wie der Stil aussehen soll, und wählen Sie es aus.
2. Wählen Sie oben die Art und klicken Sie auf **Neu …**. Geben Sie einen Namen ein. Der Stil wird angelegt und dem gewählten Objekt gleich zugewiesen.
3. Weitere Objekte bekommen den Stil per Doppelklick in der Liste oder mit **Zuweisen**. Im Textwerkzeug wirkt das nur auf die markierten Zeichen bzw. Absätze.
4. Um einen Stil zu ändern, formatieren Sie ein Objekt mit diesem Stil um, wählen es aus und klicken auf **Neu festlegen**. Alle Objekte mit diesem Stil folgen.

Bei Farbstilen legt **Neu …** die Farbe über den Farbdialog fest; **Als Füllung** und **Als Kontur** weisen sie zu, **Farbe ändern …** ändert sie für alle Objekte. **Umbenennen …** und **Löschen** gibt es für alle Arten; nach dem Löschen behalten die Objekte ihr Aussehen, sie hängen nur nicht mehr am Stil. Stile werden im Dokument gespeichert, und jede Änderung lässt sich rückgängig machen.

### Stil-Dialog {#dlg-style}

**Neu …** bzw. **Bearbeiten …** im Andockfenster **Stile** öffnet den Dialog **Neuer Absatzstil** / **Absatzstil ändern** bzw. **Neuer Zeichenstil** / **Zeichenstil ändern**. Ist beim Anlegen ein Text ausgewählt oder in Bearbeitung, übernimmt der Dialog dessen Format und weist den neuen Stil gleich zu. Ändern Sie einen Stil, folgen alle Texte mit diesem Stil.

**Eigenschaften**

| Feld | Wirkung |
|---|---|
| **Name:** | Name des Stils, z. B. «Überschrift 1» bzw. «Hervorhebung» |
| **Ausgehend von:** | übernimmt die Werte eines bestehenden Stils als Ausgangspunkt; **(keiner – Werte unten)** |
| **Stil für folgenden Absatz:** | nur Absatzstile: nach Enter am Ende eines Absatzes mit diesem Stil geht es in diesem Stil weiter, z. B. nach «Überschrift 1» mit «Fliesstext»; **(derselbe Stil)** |

**Formatierung**

| Feld | Wirkung |
|---|---|
| Schrift und **Schriftgrösse** | Schriftart (Liste mit Suche) und Grösse in Punkt |
| **Fett**, **Kursiv**, **Unterstrichen** | Schnitt und Unterstreichung |
| **Schriftfarbe** | **Farbe wählen …** oder **Farbe des Objekts**: ohne eigene Farbe nimmt der Text die Füllung des Textobjekts |
| Ausrichtung | nur Absatzstile: **Links**, **Zentriert**, **Rechts**, **Blocksatz** |
| Zeilenabstand | nur Absatzstile: **Zeilenabstand einfach**, **Zeilenabstand 1,5**, **Zeilenabstand doppelt** |
| Abstände und Einzüge | nur Absatzstile: Knöpfe **Abstand oben vergrössern (+6 pt)** / **verkleinern (−6 pt)** und **Einzug vergrössern (+5 mm)** / **verkleinern (−5 mm)** |

Darunter die Register (Absatzstile alle, Zeichenstile nur **Zeichen**):

| Register | Felder |
|---|---|
| **Abstände und Einzüge** | **Abstand oben:** und **Abstand unten:** (Leerraum zum vorherigen bzw. nächsten Text oder Objekt, in Punkt), **Zeilenabstand:** (in % der normalen Zeilenhöhe), **Links:**, **Rechts:** und **Erste Zeile:** (Einzüge in mm; ein negativer Wert bei der ersten Zeile ergibt einen hängenden Einzug), **Grundlinienraster:** (**Alle Zeilen** für Fliesstext, **Nur erste Zeile** für Überschriften, **Nicht ausrichten** für Legenden, Fussnoten, Zitate) und **Zeilenabstand = Raster** (jede Zeile genau einen Rasterschritt hoch) |
| **Textfluss** | **Hurenkinder und Schusterjungen vermeiden** mit **Mindestens:** … Zeilen; **Letzter Tabulator rechtsbündig am Rand** mit **Füllzeichen:** **Keine**, **Punkte ……**, **Linie ____** oder **Striche – – –** |
| **Aufzählung und Initiale** | **Aufzählungszeichen**; **Initiale über:** … Zeilen (**keine**) |
| **Zeichen** | **Zeichenabstand:** in Tausendstel der Schriftgrösse |

Eine Vorschau zeigt den Stil zwischen einem vorhergehenden und einem folgenden Absatz, eine Zeile darunter alle Werte in Worten. Ist der Stil durch ein [CI](17-ci-projekte.md#ci-rules) gesperrt, zeigt der Dialog oben einen Hinweis und lässt sich nur ansehen (**Schliessen**).

## Mengentextrahmen verknüpfen

Passt ein Text nicht in seinen Rahmen, lassen Sie ihn in weitere Rahmen fliessen. Verknüpfte Rahmen bilden eine Kette; der Text läuft von einem Rahmen in den nächsten.

**Mit der Lasche am Rahmen:**

1. Bearbeiten Sie den Mengentext mit dem Textwerkzeug.
2. Klicken Sie auf die Lasche am unteren Rand des Rahmens.
3. Ziehen Sie einen neuen Rahmen auf – oder klicken Sie auf einen bestehenden Mengentextrahmen. Ein Klick ins Leere legt einen neuen Rahmen in der Grösse des bisherigen an.

**Mit dem Menü:**

1. Wählen Sie die Rahmen in der gewünschten Reihenfolge aus (der erste zuerst, weitere mit `Umschalt`+Klick).
2. Wählen Sie **Text > Mengentextrahmen > Verknüpfen**.

**Text > Mengentextrahmen > Verknüpfung aufheben** trennt die Kette; jeder Rahmen behält den Text, der gerade darin steht.

Unter **Extras > Optionen … > Arbeitsbereich > Text > Mengentextrahmen** schalten Sie **Textrahmenverknüpfung anzeigen** und **Textrahmen anzeigen** ein oder aus.

<!-- Bild: zwei verknüpfte Mengentextrahmen mit Verbindungspfeil -->

## Text an Pfad

Text kann einer Linie oder dem Umriss eines Objekts folgen, etwa einem Kreis.

1. Wählen Sie den Text und den Pfad aus (`Umschalt`+Klick) und wählen Sie **Text > Text an Pfad anpassen**.
2. Alternativ: Wählen Sie nur den Text aus, wählen Sie **Text > Text an Pfad anpassen** und klicken Sie danach das Objekt an, an dessen Umriss der Text laufen soll.

Ist Text an einem Pfad ausgewählt, zeigt die Eigenschaftsleiste:

| Feld | Wirkung |
|---|---|
| **Abstand vom Pfad** | hebt den Text vom Pfad ab (in mm) |
| **Versatz entlang des Pfads** | verschiebt den Textanfang auf dem Pfad |
| **Seite spiegeln (Text auf die andere Seite)** | setzt den Text auf die andere Seite des Pfads |
| **Text begradigen** | löst den Text wieder vom Pfad |
| **In Kurven konvertieren (Strg+Q)** | macht aus dem Text Kurven |

**Text > Text begradigen** löst ebenfalls den Text vom Pfad.

<!-- Bild: Schriftzug, der oben um einen Kreis läuft -->

## Rechtschreibung prüfen {#dlg-spell}

### Beim Tippen

Ist die automatische Prüfung eingeschaltet, unterstreicht TANGENTA unbekannte Wörter rot. Das Wort direkt vor der Schreibmarke wird erst geprüft, wenn Sie weitertippen.

Klicken Sie mit der rechten Maustaste auf ein rot unterstrichenes Wort:

- Ein Vorschlag (fett) ersetzt das Wort.
- **Alle ignorieren** übergeht das Wort im ganzen Dokument.
- **Zum Wörterbuch hinzufügen** nimmt das Wort in Ihr eigenes Wörterbuch auf.

### Das ganze Dokument prüfen

**Text > Rechtschreibprüfung …** (`Strg+F12`) prüft alle Texte der Reihe nach. Ist ein Text ausgewählt, beginnt die Prüfung dort.

| Feld / Schaltfläche | Wirkung |
|---|---|
| **Nicht im Wörterbuch:** | das gefundene Wort in seinem Zusammenhang |
| **Ersetzen durch:** | der Ersatz; ein Klick auf einen Vorschlag in der Liste setzt ihn hier ein, ein Doppelklick ersetzt sofort |
| **Ersetzen** | ersetzt das Wort und sucht weiter |
| **Ignorieren** | übergeht diese Stelle |
| **Alle ignorieren** | übergeht das Wort überall |
| **Hinzufügen** | nimmt das Wort ins eigene Wörterbuch auf |

Findet die Prüfung nichts mehr, meldet sie «Rechtschreibprüfung abgeschlossen.».

### Einstellungen

Unter **Extras > Optionen … > Arbeitsbereich > Text > Rechtschreibprüfung**:

- **Automatische Rechtschreibprüfung durchführen**
- **Sichtbarkeit von Fehlern:** in allen Textrahmen oder nur im ausgewählten
- **Anzeigen (Vorschläge für Schreibweise):** Anzahl der Vorschläge im Kontextmenü
- **Korrekturen der Blitzkorrektur hinzufügen**: Wählen Sie im Kontextmenü einen Vorschlag, wird die Korrektur als Ersatztext in die Blitzkorrektur übernommen und künftig beim Tippen automatisch angewendet.
- **Ignorierte Fehler anzeigen**

Das Wörterbuch richtet sich nach der Sprache, die Sie unter **Blitzkorrektur** einstellen.

## Blitzkorrektur

Die Blitzkorrektur verbessert Text, während Sie tippen. Sie stellen sie unter **Extras > Optionen … > Arbeitsbereich > Text > Blitzkorrektur** ein:

| Einstellung | Wirkung |
|---|---|
| **Ersten Buchstaben von Sätzen grossschreiben** | macht den ersten Buchstaben nach einem Satzende gross |
| **Zwei aufeinander folgende Anfangsgrossbuchstaben korrigieren** | «TAngenta» wird zu «Tangenta» |
| **Tagesnamen grossschreiben** | Wochentage beginnen gross |
| **Sprache:** | Deutsch (Schweiz), Deutsch (Deutschland), Englisch oder Französisch; bestimmt auch das Wörterbuch der Rechtschreibprüfung |
| **Gerade in typografische Anführungszeichen ändern** | ersetzt `"` und `'` beim Tippen durch die Zeichen unter **Einfache: Öffnen** / **Schliessen** und **Doppelte: Öffnen** / **Schliessen** |
| **Nach Zahlen gerade Anführungszeichen verwenden** | lässt Zoll- und Minutenzeichen nach Zahlen gerade |
| **Text bei der Eingabe ersetzen** | ersetzt Kürzel durch den Ersatztext |
| **Ersatztext:** | Einträge der Form `alt=neu`, getrennt durch Strichpunkt oder neue Zeile, z. B. `zb=z. B.;mfg=Mit freundlichen Grüssen` |

## Mitgelieferte Schriften installieren {#dlg-fonts}

TANGENTA bringt 226 freie Schriftfamilien mit (Lizenzen OFL, Apache und ähnliche). Installierte Schriften stehen in allen Programmen zur Verfügung, zum Beispiel auch in Word.

**Windows:** Die Schriften wählen Sie schon im Setup, und das Setup installiert sie gleich in Windows: bei der typischen Installation alle, bei der angepassten die gewählten (Register **Fonts**, siehe [Installation](01-erste-schritte.md#setup-custom)). Später ändern Sie die Auswahl unter **Einstellungen > Apps > TANGENTA > Ändern**, Register **Fonts**. **Extras > Schriften installieren …** erklärt diesen Weg; hat das Setup eine Kopie von sich aufbewahrt, öffnet **Setup öffnen** es gleich bei **Ändern**.

Der Dialog **Schriften installieren** erscheint nur, wenn die Schriften im Programmordner liegen, zum Beispiel bei einer Installation, die eine ältere Version von TANGENTA angelegt hat:

| Teil | Wozu |
|---|---|
| Liste links | Schriften nach Gruppen (Serifenlose, Serifen, Titel- und Plakatschriften, Handschriften, Technisch, Dekorativ, Historisch); je Familie die Anzahl Schnitte, die Lizenz und der Stand |
| **Suchen** | zeigt nur Familien, deren Name, Gruppe oder Lizenz den Suchtext enthält |
| Vorschau rechts | alle Schnitte der gewählten Familie mit einem eigenen Probetext und in wählbarer Grösse; die Vorschau kommt direkt aus der Schriftdatei, nichts wird dafür installiert |
| **Alle**, **Keine**, **Empfohlen**, **Wie installiert** | setzt alle Haken, entfernt alle, wählt rund 30 beliebte Familien aus allen Kategorien oder stellt den jetzigen Stand wieder her |
| **Für alle Benutzer dieses Computers** | installiert nach `C:\Windows\Fonts`; Windows fragt nach Administratorrechten |
| **Nur für mich** | installiert nur für den angemeldeten Benutzer, ohne Administratorrechte |

Ein Haken heisst: installieren bzw. installiert lassen. Entfernen Sie einen Haken bei einer installierten Familie, entfernt **Übernehmen** sie wieder. Die Spalte **Status** zeigt vorher, was geschieht («wird installiert», «wird entfernt»), die Zeile unten die Summe. Familien, die schon anders auf dem Rechner sind, zeigt die Liste als «bereits im System»; TANGENTA ändert an ihnen nichts.

Liegen die Schriften im Programmordner, sehen Vorlagen und Dokumente mit mitgelieferten Schriften in TANGENTA auch ohne Installation richtig aus: TANGENTA lädt die fehlenden Schriften beim Öffnen für sich selbst. Fehlt eine Schrift ganz (unter Windows: im Setup nicht gewählt), zeigt TANGENTA eine ähnliche. Installieren müssen Sie sie erst, wenn Sie sie auch in anderen Programmen brauchen oder in der Schriftliste immer sehen möchten.

Unter macOS wählen Sie die Schriften im Installationsprogramm (**Anpassen**), unter Linux mit dem Paket `tangenta-fonts`.

<!-- Bild: Dialog Schriften installieren mit Vorschau von Barlow -->

## Schriftersetzung beim Öffnen {#dlg-font-match}

Öffnen oder importieren Sie eine Datei aus einem anderen Programm (z. B. CDR oder PDF), deren Schriften auf Ihrem Rechner nicht installiert sind, erscheint der Dialog **Schriftersetzung**. Er listet je fehlende Schrift:

| Spalte | Inhalt |
|---|---|
| **Schrift in der Datei** | Name und Schnitt (fett, kursiv) und ob die Umrisse in der Datei eingebettet sind |
| **So in der Datei** | Textprobe, wie sie in der Datei aussieht (sofern eingebettet) |
| **Ersetzen durch** | die Ersatzschrift |
| **So nach dem Import** | Textprobe mit der gewählten Ersatzschrift |

Unter **Ersetzen durch** stehen zur Wahl:

- ähnliche installierte Schriften, mit einer Prozentzahl, wie gut sie passen. Der Text bleibt bearbeitbar.
- **Als Kurven – genau wie in der Datei**: nur bei eingebetteten Umrissen. Der Text sieht genau aus wie im Original, ist aber nicht mehr als Text bearbeitbar.
- **Andere Schrift …**: eine beliebige installierte Schrift.

Mit **Schrift beschaffen** öffnen Sie die Schrift bei Google Fonts (wenn es sie dort gibt), freie Gegenstücke oder eine Websuche nach dem Namen. Haben Sie eine Schrift nachträglich installiert, klicken Sie **Schriften neu einlesen**: TANGENTA lädt die neuen Schriften und vergleicht erneut.

Klicken Sie **Importieren**, um die Datei mit diesen Ersetzungen zu öffnen, oder **Abbrechen**.

<!-- Bild: Dialog Schriftersetzung mit zwei fehlenden Schriften -->

## Grundlinienraster {#baseline-grid}

Das Grundlinienraster ist ein Satz waagrechter Linien in gleichem Abstand über die Seite. Mengentext kann seine Zeilen darauf setzen; so stehen die Zeilen in nebeneinanderliegenden Spalten und Rahmen genau auf gleicher Höhe.

### Anzeigen und einrichten

- **Ansicht > Grundlinienraster** blendet das Raster ein und aus.
- **Ansicht > Ausrichten an > Grundlinienraster** lässt Objekte beim Verschieben an den Linien einrasten.
- Die Werte stellen Sie unter **Extras > Optionen … > Dokument > Gitter** im Abschnitt **Grundlinienraster** ein:

| Einstellung | Wirkung |
|---|---|
| **Oberste Linie (von oben):** | Abstand der ersten Linie von der Seitenoberkante |
| **Linienabstand:** | Abstand von Linie zu Linie (in mm) |
| **Unterste Linie (von unten):** | Mindestabstand der letzten Linie von der Seitenunterkante |
| **Farbe:** | Farbe der Linien |
| **An Gitter ausrichten** | Einrasten an den Linien (wie im Menü **Ansicht > Ausrichten an**) |
| **Gitter anzeigen** | Raster sichtbar (wie **Ansicht > Grundlinienraster**) |
| **Mengentext am Gitter ausrichten** | erlaubt Mengentext, seine Zeilen auf das Raster zu setzen |
| **Verschobene Linien zurücksetzen (n)** | setzt alle einzeln verschobenen Linien an ihren Platz zurück |

### Mengentext am Raster ausrichten

1. Schalten Sie unter **Extras > Optionen … > Dokument > Gitter** die Einstellung **Mengentext am Gitter ausrichten** ein.
2. Wählen Sie einen Mengentextrahmen aus oder bearbeiten Sie ihn mit dem Textwerkzeug.
3. Klicken Sie in der Eigenschaftsleiste auf **Am Grundlinienraster ausrichten**.

Die Zeilen des Rahmens stehen jetzt auf den Linien des Rasters. Bei verknüpften Rahmen gilt die Einstellung für die ganze Kette. Die Schaltfläche ist nur bei Mengentext aktiv und nur, wenn das Dokument das Ausrichten am Raster erlaubt.

Das Raster gehört dem **Dokument**: Alle Rahmen auf allen Seiten richten sich an denselben Linien aus, so stehen die Zeilen nebeneinanderliegender Spalten und Rahmen auf gleicher Höhe. Die Schaltfläche am Rahmen nimmt nur einen ganzen Rahmen davon aus.

### Absatzstile und Grundlinienraster {#grid-per-paragraph}

Wie stark ein Absatz dem Raster folgt, legt der **Absatzstil** fest (Stil-Dialog, Register **Abstände und Einzüge**, oder Andockfenster **Texteigenschaften**), Feld **Grundlinienraster:**

| Einstellung | typisch für | Wirkung |
|---|---|---|
| **Alle Zeilen** | Fliesstext (Vorgabe) | jede Zeile steht auf einer Rasterlinie |
| **Nur erste Zeile** | Überschriften | die erste Zeile steht auf dem Raster, weitere Zeilen im eigenen, engeren Zeilenabstand |
| **Nicht ausrichten** | Bildlegenden, Fussnoten, Zitate in kleiner Schrift | eigener Zeilenabstand, unabhängig vom Raster |

Der nächste Absatz mit **Alle Zeilen** rastet in jedem Fall wieder ein, so läuft der Fliesstext nach einer Überschrift oder Legende im Raster weiter.

- **Abstand oben/unten** wird im Raster auf ganze Rasterzeilen aufgerundet. Der Stil-Dialog zeigt darunter, wie viele Rasterzeilen die eingestellten Abstände ergeben.
- **Zeilenabstand = Raster** wählt den Zeilenabstand so, dass jede Zeile genau einen Rasterschritt hoch ist (bei grosser Schrift zwei oder mehr Schritte). Für den Fliesstext empfohlen: Dann entstehen keine Lücken.


### Linien mit der Maus bearbeiten

Bei eingeblendetem Raster stehen neben der Seite Griffe an den Linien. Ziehen Sie sie mit dem Auswahlwerkzeug:

| Handgriff | Wirkung |
|---|---|
| erste oder letzte Linie ziehen | dehnt oder staucht das Raster; die andere Endlinie bleibt stehen |
| eine andere Linie ziehen | verschiebt nur diese Linie, z. B. für Titel und Untertitel |
| `Strg`+Ziehen | verschiebt nur die gezogene Linie (auch die erste oder letzte) |
| `Umschalt`+Ziehen | verschiebt das ganze Raster |
| Doppelklick auf einen Griff | setzt eine verschobene Linie zurück |
| Rechtsklick auf einen Griff | Menü mit **Grundlinie zurücksetzen**, **Alle Grundlinien zurücksetzen** und **Grundlinienraster einrichten …** |

Eine verschobene Linie behält ihren Versatz, auch wenn Sie danach Abstand oder oberste Linie des Rasters ändern.

<!-- Bild: Seite mit Grundlinienraster, Griffe am Seitenrand, zwei Spalten Mengentext auf den Linien -->
