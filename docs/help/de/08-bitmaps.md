# Bitmaps

Dieses Kapitel beschreibt, wie Sie Fotos und andere Pixelbilder in TANGENTA holen, anpassen, mit Effekten versehen, in Vektoren umwandeln, mit KI verbessern und freistellen. Die meisten Befehle stehen im Menü **Bitmaps**; einige Farbkorrekturen finden Sie unter **Effekte > Anpassen**.

## Bilder importieren

- **Datei > Importieren …** (`Strg+I`) setzt ein oder mehrere Bilder in das aktuelle Dokument.
- **Datei > Öffnen …** (`Strg+O`) öffnet ein Bild als neues Dokument (Seitengrösse A4).
- **Datei > Bildersuche …** oder **Bitmaps > Bildersuche …** sucht freie Fotos und Symbole im Internet, siehe [Bildersuche](10-bildersuche.md#dlg-image-search).

TANGENTA liest alle Bildformate, die Qt kennt (PNG, JPEG, TIFF auch mit 16 Bit, WebP, GIF, BMP …), dazu PSD und PCX.

### Kamera-Rohdaten

Rohdaten von Digitalkameras öffnen und importieren Sie wie jedes andere Bild, zum Beispiel NEF, NRW, CR2, CR3, CRW, ARW, SRF, SR2, DNG, RAF, ORF, RW2, PEF, SRW, RWL, 3FR, IIQ, X3F, ERF, KDC, MRW und RAW. TANGENTA entwickelt sie beim Einlesen mit 16 Bit je Kanal, dem Weissabgleich der Kamera und im Farbraum sRGB. Danach bearbeiten Sie das Bild wie jedes andere, etwa mit dem [Bildanpassungseditor](#dlg-image-adjust).

> **Tipp:** Unter **Extras > Optionen > Global > Filter > Verknüpfen** lässt sich festlegen, dass sich NEF-Dateien per Doppelklick in TANGENTA öffnen (unter Windows).

## In Bitmap konvertieren

**Bitmaps > In Bitmap konvertieren …** wandelt die ausgewählten Vektorobjekte in ein Pixelbild um. Im Dialog wählen Sie die **Auflösung** in dpi und, ob der Hintergrund transparent bleibt (**Transparenter Hintergrund**).

## Bitmap zuschneiden, Farbmaske, Modus

| Befehl | Wirkung |
|---|---|
| **Bitmaps > Bitmap zuschneiden** | Bei einem beschnittenen Bild (Rahmen kleiner als das Bild) werden die Pixel ausserhalb des Rahmens endgültig entfernt. Die Datei wird kleiner. |
| **Bitmaps > Bitmap-Farbmaske …** | Blendet eine Farbe aus: unter **Farbe ausblenden** die Farbe wählen, unter **Toleranz** (0–100 %) festlegen, wie ähnliche Farben mitgenommen werden. |
| **Bitmaps > Modus** | Wandelt das Bild in **Schwarzweiss (1 Bit) …** (mit **Schwelle**), **Graustufen (8 Bit)**, **Graustufen (16 Bit)**, **Duoton (8 Bit) …** oder **Duoton (16 Bit) …** (zwei Farben, Gewichtung der zweiten Farbe). |
| **Bitmaps > Bitmap neu aufbauen …** | Rechnet das Bild auf eine neue **Auflösung** (dpi) um; **Neue Grösse** zeigt die Pixelzahl. Die Grösse auf der Seite bleibt gleich. |
| **Bitmaps > Bild geraderichten …** | Dreht das Bild um einen kleinen Winkel (in 0,1°-Schritten) und schneidet auf Wunsch die schiefen Ränder weg. |

## Vorschaudialoge

Fast alle Bildbefehle öffnen einen Dialog mit Vorschau:

- Unter der Vorschau schalten Sie zwischen **Nur Ergebnis** und **Vorher/Nachher** um. Bei Vorher/Nachher zeigt die linke Hälfte das Original, die rechte das Ergebnis.
- Rechts neben den Reglern steht ein Histogramm des Ergebnisses.
- Durchsichtige Bereiche erscheinen auf einem Schachbrett.
- **OK** wendet das Ergebnis auf das ganze Bild in voller Auflösung an. Jede Anwendung ist ein Rückgängig-Schritt (`Strg+Z`).

Unter **Extras > Optionen > Global > Bitmap Effects** legen Sie fest, mit welcher Vorschaumethode die Dialoge öffnen und ob sie die zuletzt verwendeten Werte zeigen.

## Bildanpassungseditor {#dlg-image-adjust}

**Bitmaps > Bildanpassungseditor …** fasst die wichtigsten Fotokorrekturen in einem Dialog zusammen.

![Bildanpassungseditor mit Vorher/Nachher-Vorschau und Reglern](img/dlg-image-adjust.jpg)

| Einstellung | Wirkung |
|---|---|
| **Automatische Anpassung** | Schalter: streckt die Tonwerte automatisch, bevor die Regler wirken. |
| **Temperatur** | wärmer (gelblicher) oder kühler (bläulicher) |
| **Tönung** | Verschiebung zwischen Grün und Magenta, gegen Farbstiche |
| **Sättigung** | Farben kräftiger oder blasser |
| **Helligkeit** | ganzes Bild heller oder dunkler |
| **Kontrast** | Unterschied zwischen hell und dunkel |
| **Glanzlichter** | nur die hellen Bereiche |
| **Schatten** | nur die dunklen Bereiche |
| **Mitteltöne** | die mittleren Helligkeiten |

**Auf Original zurücksetzen** stellt alle Regler auf null und schaltet die automatische Anpassung aus.

**Bitmaps > Automatische Anpassung** wendet nur die automatische Tonwertkorrektur an, ohne Dialog.

### Weitere Farbkorrekturen

Unter **Effekte > Anpassen** und **Effekte > Korrektur** stehen weitere Korrekturen mit Vorschau:

| Befehl | Kurzbeschreibung |
|---|---|
| **Kontrastverbesserung**, **Lokaler Ausgleich …** | Kontrast global oder bereichsweise verbessern |
| **Proben-/Zielabgleich …** | für Schatten, Mitteltöne und Glanzlichter je eine **Probe** mit der Pipette in der Vorschau aufnehmen und eine **Zielfarbe** zuweisen |
| **Tonkurve …** | siehe [Tonkurve](#dlg-tone-curve) |
| **Helligkeit/Kontrast/Intensität …** (`Strg+B`), **Farbbalance …** (`Strg+Umschalt+B`), **Gamma …** | klassische Regler |
| **Farbton/Sättigung/Helligkeit …** (`Strg+Umschalt+U`) | Farben verschieben, Sättigung und Helligkeit |
| **Selektive Farbe …** | einen **Farbbereich** (Rottöne, Gelbtöne … Schwarztöne) in Cyan, Magenta, Gelb und Schwarz verändern, **Relativ** oder **Absolut** |
| **Farben ersetzen …** | eine **Alte Farbe** (auch per Pipette) durch eine **Neue Farbe** ersetzen; **Bereich**, Farbton, Sättigung, Helligkeit |
| **Sättigung reduzieren** | in Graustufen umwandeln |
| **Kanalmixer …** | je **Ausgabekanal** die Anteile von Rot, Grün, Blau und eine Konstante mischen |
| **Invertieren**, **Abstufen …** | Negativ; Anzahl der Tonstufen verringern |

## Tonkurve {#dlg-tone-curve}

**Effekte > Anpassen > Tonkurve …** verändert die Helligkeitsverteilung über eine Kurve. Waagrecht liegt der Eingangswert, senkrecht der Ausgangswert; die Diagonale bedeutet «keine Änderung».

1. Wählen Sie unter **Aktiver Kanal** RGB (alle Kanäle) oder einen einzelnen Kanal (**Rot**, **Grün**, **Blau**).
2. Klicken Sie auf die Kurve, um einen Punkt zu setzen, und ziehen Sie ihn. Nach oben wird heller, nach unten dunkler. Eine leichte S-Form erhöht den Kontrast.
3. Um einen Punkt zu entfernen, ziehen Sie ihn weit aus dem Feld hinaus. Zwei Punkte bleiben immer.
4. **Aktiven Kanal zurücksetzen** setzt nur die Kurve des gewählten Kanals zurück.

![Tonkurve mit S-Kurve im RGB-Kanal](img/dlg-tone-curve.jpg)

## Bitmap-Effekte {#dlg-bitmap-effects}

Im Menü **Bitmaps** stehen die Effekte nach Gruppen geordnet:

| Gruppe | Effekte |
|---|---|
| **3D-Effekte** | 3D-Drehung, Perspektive, Sphäre, Zylinder, Seite aufrollen, Relief, Ein-/Ausbuchten |
| **Künstlerische Striche** | Posterisieren, Kohle, Impressionismus, Wasserfarben, Papierschnitzel, Wellenpapier, Skizzenblock, Ölfarbe |
| **Unschärfe** | Glätten, Weichzeichnen, Gausssche Unschärfe, Bewegungsunschärfe, Kreisförmige Unschärfe, Zoom-Unschärfe |
| **Farbtransformation** | Solarisation, Psychedelisch, Farbraster |
| **Kontur** | Kanten suchen, Kanten erkennen, Kontur verfolgen |
| **Kreativ** | Gewebe, Glasblock, Rahmen, Rauchglas, Kristallisieren, Mosaik, Vignette |
| **Verzerren** | Verpixeln, Welle, Strudel, Wind, Kacheln, Streuen |
| **Rauschen** | Rauschen hinzufügen, Rauschen entfernen |
| **Schärfe** | Schärfen, Unscharf maskieren |

Jeder Effekt mit Einstellungen öffnet einen Vorschaudialog mit Reglern. **Zurücksetzen** stellt die Vorgaben wieder her.

**Auf ein Bild angewendet**, ändert der Effekt die Pixel direkt.

**Auf ein Vektorobjekt, einen Text oder eine Gruppe angewendet**, wird der Effekt als Live-Effekt angehängt: Das Objekt bleibt bearbeitbar. Das Andockfenster **Effekte** listet die Effekte des Objekts; dort lassen sie sich ein- und ausblenden, bearbeiten, umordnen, löschen oder mit **Effekte anwenden** endgültig in ein Bitmap umwandeln (siehe [Effekte](07-effekte.md#docker-effects)).

### Besondere Dialoge

- **Zylinder**: **Modus** Waagrecht oder Senkrecht, Stärke in **Prozent**.
- **Seite aufrollen**: **Ecke** wählen, **Richtung** senkrecht oder waagrecht, **Papier** undurchsichtig oder durchsichtig, **Rollenfarbe**, **Hintergrundfarbe** (oder durchsichtig), Breite und Höhe der Rolle.
- **Rahmen** (Kreativ): Wählen Sie unter **Rahmenvorlage** eine Randform (zum Beispiel ausgefranstes Papier, Pinselstrich, weiche Kante, Stempel). **Modus** **Maske (Rand durchsichtig)** macht den Rand transparent, **Farbrand** malt ihn in der **Rahmenfarbe**. Dazu kommen Randbreite, Deckkraft, Weichheit, Skalierung, Drehung und Variation. Auf einem SuperClip-Rahmen wird der Inhalt an der gerechneten Kante beschnitten.

[Video: Bitmap-Effekte im Überblick: 8 Effekte an einem Foto](https://www.youtube.com/watch?v=zhL5F3JGeNI)

[Video: Foto mit ausgefranstem Rahmen und roter Einfärbung – Rahmen-Effekt und Multiplizieren](https://www.youtube.com/watch?v=ErBpKuSLqDo)

## SuperTrace und Blitzvektorisierung {#dlg-trace}

SuperTrace wandelt ein Pixelbild in Vektorkurven um, zum Beispiel ein eingescanntes Logo.

- **Bitmaps > Blitzvektorisierung** vektorisiert ohne Dialog. Welche Voreinstellung dabei gilt, wählen Sie unter **Extras > Optionen > Arbeitsbereich > SuperTrace** (**Blitzvektorisierung:** «Zuletzt benutzt» oder ein fester Bildtyp). Dort regelt **Leistung** auch, wie stark das Bild vorher verkleinert wird (schneller gegenüber genauer).
- **Bitmaps > Umrissvektorisierung** öffnet den Dialog **SuperTrace** mit einer Voreinstellung: **Strichgrafik**, **Logo**, **Detailliertes Logo**, **Clipart**, **Bild niedriger Qualität** oder **Bild hoher Qualität**.

![SuperTrace-Dialog mit Vorher-und-Nachher-Vorschau](img/dlg-trace.jpg)

### Vorschau

Oben wählen Sie die **Vorschau**: **Vorher und Nachher**, **Grosse Vorschau** oder **Drahtmodell-Überlagerung** (mit einstellbarer **Transparenz**). Das Mausrad zoomt, mit der Maus verschieben Sie den Ausschnitt; dazu gibt es Knöpfe für Vergrössern, Verkleinern und Ganzes Bild einpassen.

### Register Einstellungen

| Einstellung | Wirkung |
|---|---|
| **Bildtyp** | Voreinstellung wie oben; setzt alle Regler passend |
| **Detail** | Wenig Detail fasst kleine Flecken mit ihrer Umgebung zusammen. |
| **Glättung** | Glättet die Umrisse und spart Knoten. |
| **Kantenglättung** | Höhere Werte runden Ecken ab. |
| **Originalbild löschen** | Das Bild wird nach dem Vektorisieren entfernt. |
| **Hintergrund entfernen** | Lässt die Hintergrundfarbe weg: **Farbe automatisch wählen** (häufigste Randfarbe) oder **Farbe angeben:** (Farbfeld oder Pipette, dann in die Vorschau klicken) |
| **Farbe aus ganzem Bild entfernen** | Ohne Häkchen verschwinden nur die Flächen dieser Farbe, die den Bildrand berühren. |
| **Benachbarte gleichfarbige Objekte verbinden** | weniger, grössere Kurven |
| **Überstand des Objekts entfernen** | Jede Farbfläche liegt nur in ihrem eigenen Bereich statt übereinander gestapelt. |
| **Objekte farblich gruppieren** | Kurven gleicher Farbe kommen in eine Gruppe. |

Als **Vektorisierungstyp** gibt es derzeit nur **Umriss**.

### Register Farben

Unter **Anzahl der Farben** legen Sie fest, mit wie vielen Farben vektorisiert wird; **Sortieren nach** ordnet die Liste nach **Häufigkeit** oder **Ähnlichkeit**. Markieren Sie mehrere Farben und klicken Sie **Zusammenführen**, um sie zu einer Farbe zu vereinen; **Bearbeiten …** ändert die gewählte Farbe.

### Ergebnis

**Details der Vektorisierungsergebnisse** zeigt die Zahl der Kurven, Knoten und Farben. Mit den Knöpfen **Rückgängig** und **Wiederholen** gehen Sie im Dialog Schritte zurück und vor, **Zurücksetzen** stellt die Voreinstellung wieder her, **Optionen …** öffnet die SuperTrace-Optionen, **Hilfe** zeigt eine Kurzanleitung. **OK** legt die Kurven als Gruppe an.

[Video: Bild-Umriss für Laser und Folienplotter: Schneidelinie um eine Figur](https://www.youtube.com/watch?v=NNYndGIMJc4)

## Mittellinienvektorisierung {#trace-centerline}

**Bitmaps > Mittellinienvektorisierung …** macht aus Strichzeichnungen, Plänen, Handschrift oder Unterschriften offene Linien in der Mitte der Striche – anders als SuperTrace, das Umrisse als Flächen nachzeichnet. Die Linien bekommen die gemessene Strichbreite als Kontur und runde Enden.

| Einstellung | Wirkung |
|---|---|
| **Schwelle (0 = automatisch):** | ab welcher Helligkeit ein Pixel als Strich gilt; 0 bestimmt die Schwelle selbst |
| **Kürzeste Linie (Pixel):** | kürzere Stücke fallen weg (Flecken, Fransen) |
| **Glätten:** | höher = weniger Knoten, ruhigere Linien |
| **Gleiche Breite (1/0):** | 1: eine gemeinsame Konturbreite in einer Kurve; 0: jede Linie mit eigener Breite als eigene Kurve |

Die Vorschau zeigt das Bild blass mit den gefundenen Linien in Rot. Das Ergebnis liegt über dem Bild; Kreuzungen teilen die Linien in einzelne Teilpfade.

## Bild mit KI optimieren {#dlg-ai-image}

**Bitmaps > Bild mit KI optimieren …** verbessert ein ausgewähltes Foto mit einem KI-Dienst. Unter **Verfahren** wählen Sie zwischen zwei Arten:

- **KI bearbeitet das Bild**: Ein Bildmodell (OpenAI oder Google Gemini) bearbeitet eine Kopie des Bildes. TANGENTA überträgt das Ergebnis auf das Original.
- **KI schlägt Reglerwerte vor**: Die KI sieht eine verkleinerte Kopie und schlägt nur Werte für die Regler vor; gerechnet wird in TANGENTA auf dem Original. Schnell und günstig, aber auf diese Regler beschränkt.

Beide Verfahren brauchen einen [KI-Zugang](09-ki.md#dlg-ai-accounts) mit eigenem API-Schlüssel. **Einrichten …** neben dem Feld **KI-Zugang** öffnet direkt **Extras > Optionen > Global > KI**.

![Dialog Bild mit KI optimieren, Verfahren "KI bearbeitet das Bild"](img/dlg-ai-image.jpg)

### Warum das Feld KI-Zugang grau ist

Das Feld ist gesperrt, wenn kein passender Zugang eingerichtet ist. Der Dialog zeigt dann einen Hinweis.

- Der Zugang **Claude (Abo über Claude Code)** kann keine Bilder übergeben und erscheint hier nie.
- Für **KI bearbeitet das Bild** erscheinen nur Zugänge zu **OpenAI** und **Google Gemini**, weil nur diese ein Bildmodell anbieten.
- Für **KI schlägt Reglerwerte vor** eignen sich auch Claude mit API-Schlüssel, DeepSeek, Ollama und LiteLLM, sofern das gewählte Modell Bilder sieht.

### KI bearbeitet das Bild

1. Wählen Sie den **KI-Zugang** und unter **Bildmodell** das Modell des Anbieters (bei OpenAI zum Beispiel gpt-image-2, gpt-image-1.5, gpt-image-1-mini; bei Gemini gemini-2.5-flash-image oder gemini-3-pro-image-preview). Eigene Modellnamen lassen sich eintippen. Bei OpenAI wählen Sie daneben die Qualität **Hoch**, **Mittel** oder **Niedrig**: höher ist genauer, dauert länger und kostet mehr.
2. Wählen Sie unter **Ziel** den gewünschten Look: **Natürlich und ausgewogen**, **Lebendig, kräftige Farben**, **Warm**, **Kühl**, **Hell und freundlich**, **Stimmungsvoll, dunkler** oder **Für den Druck**.
3. Kreuzen Sie unter **Verbessern** die Aufgaben an:
   - **Farbstich entfernen, Weissabgleich**
   - **Belichtung und Kontrast**
   - **Natürliche, kräftige Farben**
   - **Himmel betonen**
   - **Schärfen, Details herausarbeiten**
   - **Rauschen entfernen**
   - **Haut glätten (Porträt)**
   - **Altes Foto restaurieren**
   - **Schwarzweissfoto kolorieren**
4. Unter **Wunsch** können Sie zusätzlich in eigenen Worten beschreiben, was sich ändern soll, zum Beispiel «Himmel etwas blauer, Gesichter heller».
5. Wählen Sie unter **Übernehmen**, wie das Ergebnis ins Bild kommt (siehe unten).
6. Klicken Sie **KI bearbeiten lassen** (Enter im Feld **Wunsch** wirkt gleich). Die Antwort dauert meist eine halbe bis zwei Minuten.

#### Übernehmen: Farbe und Licht oder KI-Bild

- **Farbe und Licht aufs Original übertragen**: Das Original bleibt in voller Auflösung, Farbtiefe und Schärfe. Übernommen werden Farben, Weissabgleich, Belichtung und grossflächige Korrekturen der KI. Diese Art ist die Vorgabe.
- **KI-Bild übernehmen**: Das Bild der KI ersetzt das Original. Es hat höchstens 1536 Pixel und wird auf die Originalgrösse hochgerechnet; Details können sich ändern.

Die Aufgaben Schärfen, Rauschen entfernen, Haut glätten, Restaurieren und Kolorieren verändern Bildinhalte. Sie lassen sich nicht als Farbe und Licht übertragen: Kreuzen Sie eine davon an, stellt TANGENTA **Übernehmen** automatisch auf **KI-Bild übernehmen**.

> **Tipp:** Hat die KI das Bild verschoben oder neu gezeichnet, meldet der Dialog das. Bei «Farbe und Licht» wird dann vor allem die Farbe und Helligkeit insgesamt übernommen.

#### Varianten, Stärke und Feinabstimmung

Jeder weitere Klick auf **Weitere Variante** schickt eine neue Anfrage und legt eine weitere Variante an. Unter **Variante** vergleichen Sie alle Ergebnisse.

| Regler | Wirkung |
|---|---|
| **Stärke (%)** | 0 % = Original, 100 % = Ergebnis der KI, bis 150 % verstärkt |
| **Lokal (%)** | nur bei «Farbe und Licht»: wie fein grossflächige Korrekturen der KI (Himmel, aufgehellte Bereiche) übernommen werden; 0 = eine einzige Farbabbildung für das ganze Bild |
| Temperatur, Tönung, Sättigung, Helligkeit, Kontrast, Glanzlichter, Schatten, Mitteltöne | Feinabstimmung wie im [Bildanpassungseditor](#dlg-image-adjust) |
| **Tonwerte vorher strecken (wie Automatische Anpassung)** | automatische Tonwertkorrektur vor den Reglern |

**OK** übernimmt die gewählte Variante mit allen Reglern in das Bild.

### KI schlägt Reglerwerte vor

1. Wählen Sie **KI-Zugang**, **Ziel** und unter **Die KI darf ändern** die erlaubten Bereiche: **Farbstich (Temperatur, Tönung)**, **Belichtung und Kontrast**, **Sättigung**.
2. Geben Sie bei Bedarf einen **Wunsch** ein.
3. Klicken Sie **KI fragen**. Die KI setzt die Regler; ein Kommentar der KI erscheint unter dem Knopf.
4. Passen Sie die Regler bei Bedarf an oder klicken Sie **KI erneut fragen**. **OK** wendet die Werte an.

### Kosten

Abgerechnet wird beim Anbieter nach Verbrauch, nicht von TANGENTA. Für die Bildbearbeitung schickt TANGENTA das Bild mit höchstens 1536 Pixeln, für Reglervorschläge eine verkleinerte Kopie.

## Freistellungs-Assistent {#dlg-cutout-assistant}

**Bitmaps > Freistellungs-Assistent …** entfernt den Hintergrund eines Fotos. Versuchen Sie es zuerst mit KI: **Mit KI freistellen** sucht das Motiv und markiert es. Klappt das nicht ganz, bessern Sie von Hand nach oder markieren ganz von Hand: Sie malen ein Band über die Kante, füllen das Innere, und TANGENTA berechnet für jedes Pixel im Band die Deckkraft. Feine Haare bleiben erhalten, Farbsäume des alten Hintergrunds lassen sich entfernen.

![Freistellungs-Assistent mit grünem Band um eine Person mit Haaren](img/dlg-cutout-assistant.jpg)

### Mit KI freistellen {#dlg-cutout}

Oben im Assistenten wählen Sie das **Verfahren** und klicken auf **Mit KI freistellen**:

- **Lokal, pixelgenau (offline)**: Ein Freistellmodell sucht das Motiv auf Ihrem Rechner. Kein Bild verlässt den Rechner.
- **OpenAI (Umriss aus der Cloud)**: Schickt das Bild an OpenAI (gpt-image-1.5). Übernommen wird nur der Umriss; die Farben bleiben die des Originals. Dafür braucht es einen OpenAI-Zugang mit API-Schlüssel; die Kosten rechnet OpenAI ab.

Die KI legt das grüne Band über die Kante und füllt das Motiv; die Vorschau erscheint gleich. Prüfen Sie die Kanten mit verschiedenen Hintergründen und hineingezoomt. Wo etwas fehlt oder zu viel stehen blieb, bessern Sie mit den Werkzeugen darunter nach (siehe Vorgehen). `Strg+Z` nimmt die Markierung der KI wieder weg.

Beim ersten lokalen Freistellen fragt TANGENTA, ob es das Modell **BiRefNet** (rund 224 MB, Lizenz MIT) einmalig herunterladen soll. Die Datei wird geprüft und im Programmdatenordner unter `models` gespeichert. Danach funktioniert das Freistellen ohne Internet.

> **Hinweis:** Das lokale Freistellen braucht ONNX Runtime. Sie liegt den Paketen für Windows, Linux und Macs mit Apple-Chip bei; auf Macs mit Intel-Prozessor installieren Sie sie selbst (siehe [Häufige Fragen](16-fragen.md)). Von Hand freistellen geht auch ohne.

### Vorgehen von Hand

1. **Marker**: Ziehen Sie eine geschlossene Linie über die Kante des Objekts, halb auf dem Objekt, halb auf dem Hintergrund. Bei Haaren und Fell malen Sie breiter, sodass alle feinen Strähnen im grünen Band liegen. Der Bildrand schliesst die Linie ab.
2. **Füllen**: Klicken Sie innerhalb der Markierung (nicht auf das Band), um das Objekt zu füllen. Ist danach fast das ganze Bild gefüllt, hat die Markierung eine Lücke: Machen Sie den Schritt rückgängig, schliessen Sie die Lücke mit dem Marker und füllen Sie erneut.
3. Klicken Sie **Vorschau**. TANGENTA berechnet die Kanten; ein Fortschrittsbalken zeigt den Stand. Ist die Vorschau einmal berechnet, wird nach jeder Änderung automatisch nachgerechnet.
4. Prüfen Sie das Ergebnis auf verschiedenen Hintergründen und bessern Sie mit den Detailpinseln nach.
5. Wählen Sie das **Ergebnis** und klicken Sie **OK**.

### Werkzeuge

| Werkzeug | Wirkung |
|---|---|
| **Marker** | malt das grüne Band über die Kante |
| **Radierer** | entfernt Markierung, Füllung und Detailpinsel |
| **Füllen** | füllt das Innere der Markierung |
| **Detail behalten** | Malen Sie über Teile des Objekts, die in der Vorschau fehlen. |
| **Detail entfernen** | Malen Sie über Reste des Hintergrunds, die in der Vorschau stehen geblieben sind. |
| **Hand** | verschiebt das Bild; ebenso mit gedrückter `Leertaste` oder mittlerer Maustaste |

Unter **Hilfsmitteloptionen** stellen Sie die **Spitzengrösse** in Pixeln ein; die Tasten `[` und `]` verkleinern und vergrössern sie. Das Mausrad zoomt; die Knöpfe über dem Bild vergrössern, verkleinern, zeigen das Bild in **Originalgrösse (1:1)** oder als **Ganzes Bild**. Der Bereich **Hinweise** erklärt jeweils das gewählte Werkzeug.

### Vorschau

- **Markierung anzeigen**, **Füllung anzeigen**: Band und Füllung ein- oder ausblenden.
- **Originalbild anzeigen**: das unveränderte Bild zeigen.
- **Hintergrund**: **Schachbrett**, **Weiss**, **Schwarz**, **Grau** oder **Grün**. Prüfen Sie die Kanten auf hellem und dunklem Grund: So sehen Sie Säume und Reste.

### Kanten

| Einstellung | Wirkung |
|---|---|
| **Farbsaum entfernen** | Halbdurchsichtige Kanten (Haare) bekommen die Farbe des Objekts statt der des alten Hintergrunds. |
| **Kante verschieben** | Kante nach innen (−) oder aussen (+) verschieben, in Pixeln; gegen helle oder dunkle Säume |
| **Weiche Kante** | macht den Rand weicher |
| **Kantenhärte** | macht halbdurchsichtige Übergänge härter |

### Ergebnis

- **Ausschnitt**: Das Bild wird durch das freigestellte Motiv ersetzt.
- **Ausschnitt und Originalbild**: Das Motiv kommt als Kopie an Ort und Stelle über das unveränderte Original.

### Rückgängig

Im Assistenten nimmt `Strg+Z` den letzten Schritt zurück, `Strg+Y` stellt ihn wieder her (auch über die Knöpfe unter dem Bild). **Zurücksetzen** löscht alle Markierungen. Nach **OK** ist das ganze Freistellen im Dokument ein einziger Rückgängig-Schritt.
