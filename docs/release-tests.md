# Release-Prüfung

Reihenfolge vor jedem Release (auch internen Builds), Vorgabe ROKA 26.11.2026:

1. **Version bauen** (Linux oder Windows)
2. **Version starten**
3. **Prüfen wie ein Mensch**: das gebaute Programm über die echte Oberfläche bedienen und schauen, ob sie richtig reagiert
   (Prüfstand, siehe unten), dazu die vier Testprogramme
4. **Fehler beheben** (zuerst eine Prüfung, die den Fehler findet, dann korrigieren)
5. **Release bauen**

Ein Release geht nur raus, wenn der Prüfstand und alle vier Testprogramme ohne Fehler durchlaufen.

## Prüfstand: das gebaute Programm wie ein Mensch bedienen (Linux)

`tests/pruefstand.sh` baut TANGENTA, startet das fertige Programm in einem eigenen virtuellen Bildschirm (:77, mit
Fenstermanager) und bedient es mit `tests/pruefstand.py` von aussen: echte Maus- und Tastatureingaben (xdotool) an die
Stellen, an denen die Bedienelemente auf dem Bildschirm stehen. Wo was steht, liefert die Barrierefreiheit (AT-SPI), wie
ein Bildschirmleser es sieht. Ob das Programm richtig reagiert, zeigen Bildschirmbilder (verändert sich die Zeichnung,
bleibt das Objekt beim Ziehen am Platz, steht der Griff unter der Maus) und die sichtbaren Bedienelemente (öffnet sich
ein Fenster, wo steht die Hauptaktion, schliesst Escape, ist jeder Knopf beschriftet). Kein Zugriff auf das Innere des
Programms: geprüft wird genau das, was ein Benutzer bekommt.

```
tests/pruefstand.sh                         # bauen, starten, alles prüfen
tests/pruefstand.sh --ohne-bau              # vorhandenes Programm prüfen
tests/pruefstand.sh --bereiche Start,Effektgriffe
tests/pruefstand.sh --bereiche Befehle --nur Bitmaps/
```

Bericht: `~/pruef/bericht/bericht.html` (jede Prüfung mit Ergebnis, bei Befunden ein Bildschirmbild mit rot markierter
Stelle), dazu `bericht.json`. Rückgabewert = Anzahl Fehler. Beendet werden nur die eigenen Prozesse (Nummern in
`~/pruef/pids.txt`); andere TANGENTA-Instanzen auf der Box bleiben unberührt.

| Bereich | Was ein Mensch täte, und was geprüft wird |
|---|---|
| Start | Hauptfenster erscheint, Menüleiste; jeder Knopf in Standard- und Werkzeugleiste hat einen Namen; kein ß in Texten |
| Menüs | jedes Menü per Klick öffnen: Einträge beschriftet, Escape schliesst |
| Zeichnen | jedes Zeichenwerkzeug: auf der Seite ziehen zeichnet etwas, Rückgängig nimmt es weg, Wiederherstellen bringt es zurück; Text mit Umlaut tippen |
| Effektgriffe | Rechteck zeichnen, in der Farbpalette Rot anklicken; interaktive Füllung, Transparenz, Unschärfe, Schatten aus der Ausklappliste wählen (Dreieck, Pfeiltasten), über das Objekt ziehen, Endgriff ziehen: **bei gedrückter Maustaste** bleibt das Objekt am Platz, nach dem Loslassen steht der Griff unter der Maus, Rückgängig in zwei Schritten; Schatten bewusst neben der Mitte angesetzt |
| Werkzeuge | jedes Werkzeug der Werkzeugleiste und aller Ausklapplisten (62) auf rotem Rechteck und blauer Ellipse: wählen, so benutzen, wie es gedacht ist (ziehen, klicken, tippen, halten, von Objekt zu Objekt …), sichtbare Wirkung (Bild oder Objekt-Manager), **erwartetes Ergebnis** je Werkzeug (Kontur/Schatten/Extrusion: neue Fläche rund ums Rechteck; Transparenz: Rechteck heller; Unschärfe: weiche Kante; Füllung: Verlauf; Überblendung: Zwischenstufen zwischen Rechteck und Ellipse; Verzerren: Form anders; Smart-Füllung: neues Objekt), danach den ersten Wert in der Eigenschaftsleiste ändern (das Bild reagiert), jedes Feld der Leiste beschriftet; Rückgängig bringt die gespeicherte Ausgangslage zurück |
| Datei | Speichern unter: Dateidialog bedienen, Datei entsteht, Titel zeigt den Namen, Datei steht oben in «Zuletzt geöffnete» |
| Leiste | Rechteck über die Eigenschaftsleiste auf Lage und Grösse in mm setzen (Werte stimmen, Bild an der richtigen Stelle), drehen, Eingabetaste gibt die Zeichenfläche zurück (Strg+Z wirkt) |
| Anordnen | Objekte mit genauen Massen anlegen, dann jeder Befehl aus Anordnen: Ausrichten (links, rechts, oben, unten, Mitten), Reihenfolge (nach vorn, nach hinten, vor/hinter), Formen (Verschmelzen, Schnittmenge, Vorn minus hinten, Hinten minus vorn, Kombinieren/aufheben, Begrenzung), Zuschneiden, Gruppieren/aufheben, In Kurven, Duplizieren, Spiegeln; geprüft werden Lage in mm, Farbe an Prüfpunkten und Zahl der Objekte im Objekt-Manager |
| Seiten | Seite einfügen, wechseln, Inhalt je Seite, Seite löschen, Seitenzähler und Reiter |
| PDF | Zeichnung mit zwei Seiten, Text mit Umlaut und farbigen Formen über Datei > Ausgeben als PDF (Dateidialog bedienen): Seitenzahl, A4, Lage jeder Form ±1,2 mm (aus dem gerenderten PDF), Text mit Umlaut auslesbar, Schriften eingebettet, Formen als Vektoren (keine Bilder); Varianten «Allen Text als Kurven» und «Aktuelle Seite»; Export PNG und SVG (Grösse genau A4) |
| Bitmaps | Rechteck und Ellipse in eine Bitmap umwandeln; dann ein Prüffoto (Farbverläufe, Graukeil, Rauschen) importieren und jeder Befehl aus Bitmaps, Effekte > Anpassen und Effekte > Korrektur darauf: im Einstellungsfenster den ersten Regler oder das erste Zahlenfeld deutlich verstellen wie ein Mensch (wirkt es nicht, in die andere Richtung), OK; das Bild muss sich ändern (Farbe je Kanal, nicht nur Helligkeit), dauert es über 5 s, ein Hinweis; Invertieren ergibt die Gegenfarbe; Rückgängig bringt das Bild und seine mittlere Farbe genau zurück |
| Befehle | jeder Menübefehl über die Menüs mit markierten Objekten: öffnet sich ein Fenster, steht die Hauptaktion ganz rechts und Escape schliesst es; danach dasselbe noch einmal mit der Hauptaktion (OK); Schalter (Häkchen) wechseln, **der Zustand ist in der Menüzeile zu sehen** (Bild der Zeile vor dem Text an und aus verschieden), und werden zurückgeschaltet; das Programm lebt danach noch; danach Rückgängig bis zur Ausgangszeichnung, sonst neu öffnen |
| Plausibilität (in jedem Dialog) | hat ein Dialog eine grosse Bildfläche: Fenster 300 Punkte breiter ziehen, die Bildfläche muss mitwachsen (nicht die Bedienelemente); bei der Bildvorschau der Bilddialoge («Vorschau») muss das Mausrad hineinzoomen |

Erweitern: eine Funktion `pruef_…` in `tests/pruefstand.py` schreiben und in `PRUEFUNGEN` eintragen; Befunde mit
`fehler()` / `hinweis()` melden. Bausteine: `menue_oeffnen("Effekte/3D")`, `werkzeug("Rechteck")`,
`flyout_waehlen("Transparenz")`, `ziehen(a, b, loslassen=False)`, `grab()`, `unterschied()`, `rote_flaeche()`.

Voraussetzungen auf der Box: Xvfb, kwin_x11, at-spi2-core, gir1.2-atspi-2.0, xdotool, ffmpeg, python3-pil,
poppler-utils (PDF-Prüfung).

Was der Prüfstand fand (26.11.2026), und was die Testprogramme nicht sahen:

- Werkzeugleiste: Knöpfe «Kontur» und «Füllung» ohne Namen, Ausklapplisten der Werkzeuge für Bildschirmleser
  unerreichbar → eigene Barrierefreiheit für `FlyoutButton`
- Schatten: nicht genau in der Mitte angesetzt, lag der Endgriff um diesen Abstand neben der Maus; Weiterziehen traf
  ihn nicht mehr (die Testprogramme setzten immer genau in der Mitte an) → Ende folgt der Maus
- «Gaußsche Unschärfe» mit ß → «Gausssche Unschärfe»; Qt-eigene Texte («Schließen» an jedem Andockfenster, in
  Seriendruck, Rechtschreibung, Info) → Qts deutsche Übersetzung läuft durch einen Übersetzer, der ß zu ss macht
- «Farben ersetzen»: Knopf für die alte Farbe ohne Namen (nur Farbfläche) → jeder Farbknopf heisst wie sein Farbdialog
- erstes Umschalten aufs Textwerkzeug stand unter Linux 1,6 s still: die Schriftliste rollte im geschlossenen Zustand
  zur aktuellen Schrift und mass dafür jede Zeile davor in ihrer eigenen Schrift → nur bei offener Liste rollen
  (jetzt 14 ms; Test `textToolSwitchIsQuick`)

Mit dem Ausbau am 27.11.2026 (echte Abläufe mit Ergebnisprüfung) kamen dazu:

- Eigenschaftsleiste: Zahlenfelder und Knöpfe ohne Namen (für Bildschirmleser stumm) → Name aus dem Tooltip
- erster Text nach dem Start: 5 s und 7 s Stillstand (die Schriftliste mass beim ersten Aufklappen jede Zeile in ihrer
  eigenen Schrift) → Liste mit gleich hohen Zeilen
- nach Eingabetaste in einem Feld der Eigenschaftsleiste wirkte Strg+Z nicht (Fokus blieb im Feld) → Fokus zurück auf
  die Zeichenfläche
- SVG-Export: Seitengrösse 210,079 × 297,127 mm statt A4 (QSvgGenerator rundet auf ganze Bildpunkte) → genaue Masse

Und nach ROKAs Rückmeldungen vom 27.11. (KI-Dialog, «Ausrichten an», Freistellen) mit den neuen Plausibilitätsprüfungen:

- Bildpool: ein bearbeitetes Foto (6000 × 4000, 16 Bit) zu speichern dauerte 14,6 s, das Programm stand still (PNG mit
  höchster Kompression) → schnelle Kompression, gleiches Format (Test `editedPhotoIsStoredQuickly`)
- SuperTrace: drei Regler ohne Namen (Detail, Glättung, Kantenglättung)
- Menüs mit ankreuzbaren Einträgen, die ein Symbol haben («Ausrichten an», Ansicht, Andockfenster, Text): kein
  sichtbares Häkchen. Die erste Korrektur (Kästchenspalte im Programmstil) wirkte nur in den Testprogrammen: im
  Hauptfenster zeichnet Qt die Menüzeilen wegen des Stylesheets selbst. Erst die Prüfung «Häkchen sichtbar» am echten
  Programm fand das → Kästchen auch unter dem Stylesheet (Eigenschaft `checkColumn`), Test
  `checkableMenuShowsState` mit der Zeile «Hauptfenster»
- Bilddialoge: Vorschau wächst jetzt mit dem Fenster, zoomt mit dem Mausrad, die Teilung Vorher/Nachher ist ziehbar;
  KI-Dialog mit Fortschrittsfenster (Balken, Ausgaben der KI, Tokens); «Mit KI freistellen» im Freistellungs-Assistenten

Fallen beim Prüfen selbst (nicht im Programm): Dialogknöpfe meldet Qt mit der Rolle «button»; der Knopf einer
Ausklappliste heisst wie das zuletzt gewählte Werkzeug; ein neuer Reiter an der Andockleiste (3D) oder «Fenster >
Nebeneinander» verändert die Zeichenfläche, dann zählt der Objekt-Manager und das Vergleichsbild wird neu genommen;
Escape hebt die Auswahl auf (Häkchen im Textmenü hängen an der Auswahl), landet aber in einem Andockfenster, wenn
dieses den Fokus hat: darum vor Strg+A und vor jedem Vergleichsbild in die leere Ecke der Zeichenfläche klicken;
Darstellungsarten sind eine Auswahlgruppe (Klick auf die gewählte lässt das Häkchen stehen, zurück über die vorher
gewählte); «Auf Masterseite verschieben» ändert nur die Seite der Objekte, darum führt die Objektliste die Seite mit;
die Maus steht beim Öffnen einer Ausklappliste auf der leeren Menüleiste (über der Zeichenfläche wandern Lineal und
Statuszeile mit und sähen aus wie die Liste); Funktionstasten nur über XTest.
Weiter: Vergleiche farbig (Rot und entsättigtes Grau sind in Graustufen gleich hell); das Schloss «Seitenverhältnis
beibehalten» ist zu Beginn zu, beim Eintippen von Breite und Höhe erst lösen; nach «Seite einpassen» stehen die Objekte
woanders, darum ihre Lage im Bild suchen (`rote_flaeche`, `blaue_mitte`) statt feste Bruchteile der Zeichenfläche;
vor dem Vergleichsbild die Auswahl aufheben; auf das Laufende warten mit `^== 4` im Protokoll, nicht mit «error:»
(Tracker-Warnungen enthalten es). Bildeffekte auf reinen Testfarben (Rot, Blau) wirken oft nicht sichtbar, darum ein
Prüffoto; ein verrauschtes, verkleinert dargestelltes Foto nie an einem einzelnen Bildpunkt vergleichen (Mittel über
21 × 21); `wie_vorher` duldet kleine Verschiebungen, für Farbvergleiche darum das Bild unmittelbar davor nehmen.
Dialoge findet `xdotool search --name` unter Xvfb nicht; der offene Dialog ist das aktive Fenster (`getactivewindow`).
Ein eingefrorenes Programm sieht für `bereit()` auch «bereit» aus (Bild ändert sich nicht).

## Testprogramme

Die vier Testprogramme laufen auf Windows und Linux, ohne sichtbares Fenster (offscreen) und mit Zugriff aufs Innere.

| Programm | Was es prüft |
|---|---|
| `tst_core` | Dateiformate, Geometrie, Import/Export, Text |
| `tst_render` | Echtes 3D: Raytracer auf CPU und GPU, Vergleich GPU zu CPU |
| `tst_tools` | Werkzeuge und Dialoge einzeln, mit gezielten Erwartungen |
| `tst_release` | Das ganze Programm wie ein Mensch: jeder Menübefehl, jeder Dialog, jedes Werkzeug, jeder Griff |

## Aufruf (Windows)

```
$env:PATH = "$env:USERPROFILE\Qt\Tools\mingw1310_64\bin;$env:USERPROFILE\Qt\6.10.3\mingw_64\bin;" + $env:PATH
cd $env:USERPROFILE\build\tangenta-release
$env:QT_QPA_PLATFORM = "offscreen"; $env:QT_QPA_FONTDIR = "C:\Windows\Fonts"
.\tst_core.exe; .\tst_render.exe; .\tst_tools.exe; .\tst_release.exe
```

Nützliche Variablen für `tst_release`:

- `VEK_SCREENSHOT_DIR=<Ordner>`: Bildschirmfoto jedes geöffneten Dialogs (zum Durchsehen vor dem Release)
- `VEK_PROGRESS_FILE=<Datei>`: jeder Befehl wird vor dem Auslösen hineingeschrieben; bei einem Hänger steht dort der letzte
- `VEK_ONLY=Bitmaps/;Effekte/Anpassen/`: nur Menübefehle mit diesen Anfängen
- `VEK_LIST_ACTIONS=1` mit dem Testfall `listActions`: alle Menübefehle auflisten

## Was `tst_release` prüft

**Jeder Menübefehl** wird mit einer passenden Auswahl (Rechteck, zwei Objekte, Bild, Text, Tabelle, nichts) ausgelöst;
das Menü wird vorher aufgeklappt wie von Hand. Ausgenommen sind nur Befehle, die das Programm oder Fenster schliessen,
drucken, ins Netz gehen, oder Sprache bzw. Oberflächengrösse umstellen (Liste `excluded`). Links öffnen keinen Browser,
sie werden abgefangen. Danach wird das Dokument auf den Ausgangsstand zurückgesetzt.

**Jeder Dialog**, der dabei aufgeht:

- Die Hauptaktion (OK, Importieren …) steht ganz rechts, Abbrechen direkt davor, Zusatzknöpfe links davon
  (Entscheid: wir lesen von links nach rechts, der abschliessende Befehl kommt zuletzt)
- Kein Knopftext ist abgeschnitten, kein Element ragt aus dem Fenster, der Dialog passt auf 1366 × 768
- Dialoge, die Bilder oder Objekte verändern (Effekte/Anpassen, Effekte/Korrektur, Bitmaps), haben eine Vorschau;
  Ausnahmen stehen mit Begründung in `needsPreview`
- Escape schliesst den Dialog; Titel vorhanden, nirgends «Corel»
- Abdeckung: jeder «…»-Befehl unter Effekte/Anpassen, Effekte/Korrektur und Bitmaps muss einen Dialog öffnen.
  Fällt eine ganze Gruppe aus (z.B. weil die Befehle nicht verfügbar sind), meldet das die Prüfung als Fehler.

**Jedes Werkzeug**:

- Bildzeiger: Pfeil mit Spitze am Klickpunkt, oder ein Symbol mit echter Spitze (Pipette, Lupe; Liste `tipIcons`).
  Ein Symbol ohne Spitze lässt den Benutzer daneben zielen (Fehler Transparenzwerkzeug, 25.11.2026).
- Ziehen auf einer freien Stelle und über einem Objekt, Escape, alles lässt sich rückgängig machen

**Jedes Werkzeug mit Griffen** (Transparenz, Unschärfe, interaktive Füllung, Schatten, Blockschatten): Effekt wie
von Hand anlegen, dann die Griffe *im Bildschirmbild* suchen (Unterschied mit und ohne Werkzeugüberlagerung,
`Canvas::setToolOverlayVisible`) und an jedem ziehen: an beiden Enden und am Regler auf der Linie. Genau dieser Griff
muss der Maus folgen; die nicht gezogenen Enden bleiben stehen. Endgriffe = Quadrate (Ringe gefüllt, 3 px Erosion
entfernt Linien und Schrift), der Regler wird entlang der Linie als breiteste Stelle gesucht (`sliderOn`).

Gegenproben (der Test muss rot werden): alter Transparenz-Zeiger (Klickpunkt 3/20 unter dem Symbol) → `everyTool`
meldet «Bildzeiger ohne Pfeilspitze»; alter Schatten-Code → «Ziehen am Anfang bewegt das Ende».

## Gefunden und behoben (25./26.11.2026)

- Transparenz, Unschärfe, Füllung, Schatten: Klickpunkt des Zeigers lag unter dem Symbol → Pfeil mit Symbol
- Schatten und Blockschatten: Ziehen am Anfang verschob das Ende (Anfang war kein Griff, sondern legte neu an)
- Blockschatten: Endgriff in Schattenfarbe auf dem Schatten unsichtbar; Anfang (fester Mittelpunkt) als Ankerpunkt
- Werkzeugwechsel: Werkzeuge ohne eigenen Zeiger behielten den des vorigen (Perspektive zeigte die Pipette)
- Wertefenster nach dem Ziehen eines Griffs lag beim Weiterziehen im Weg → nur noch nach einem Klick
- Beschriftung des Anfangs (z.B. «0.0 mm») lief bei kurzer Linie in den Endgriff → aussen neben den Griff
- Bitmap-Farbmaske ohne Vorschau → Live-Vorschau wie die übrigen Bildeffekte
- Freistellungs-Assistent grösser als ein 1366 × 768-Bildschirm; Hilfefenster schloss nicht mit Escape
- 26.11. (ROKA, Video): Transparenz und Unschärfe: beim Ziehen eines Griffs schrumpfte das Objekt auf ein Viertel
  in die obere linke Ecke (grobe Vorschau mit Pixelverhältnis 0.25 wurde Pixel für Pixel gemalt). Die Prüfung
  `handlesFollowTheMouse` sah das nicht, weil sie erst nach dem Loslassen hinschaut → neu
  `objectStaysWhileDragging`: vergleicht die bedeckte Fläche bei gedrückter Maustaste mit der nach dem Loslassen
  (Rechteck, kleines Bild, Foto 4000 × 2700) und misst die Zeit je Mausbewegung (höchstens 120 ms)

## Bekannte Lücken (noch nicht geprüft oder noch nicht gebaut)

- Kontur: nach dem Anlegen keine Griffe zum Nachstellen (nur über die Eigenschaftsleiste)
- Extrudieren: Fluchtpunkt als X; die Griff-Erkennung sucht Quadrate und prüft ihn noch nicht
- Andockfenster werden noch nicht systematisch durchgeprüft (die Eigenschaftsleiste seit 27.11. teilweise: Lage,
  Grösse, Drehung, erster Wert je Werkzeug)
- KI-Funktionen (Bild optimieren, Freistellen über OpenAI) nur ohne Netz geprüft (Fortschrittsfenster, Fehlerfall);
  echte Anfragen kosten Geld und brauchen einen Schlüssel

## Erweitern

- Neuer Dialog im Menü: wird automatisch geprüft. Verändert er Bilder oder Objekte und hat keine Vorschau, entweder
  eine Vorschau einbauen oder in `needsPreview` mit Begründung ausnehmen.
- Neues Werkzeug mit Griffen: eine Zeile in `handlesFollowTheMouse_data`.
- Neuer Fehler aus der Praxis: zuerst einen Test schreiben, der ihn findet (er muss vor der Korrektur rot sein),
  dann korrigieren.
