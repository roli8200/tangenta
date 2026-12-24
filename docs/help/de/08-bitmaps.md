# Bitmaps

Dieses Kapitel beschreibt, wie Sie Fotos und andere Pixelbilder in TANGENTA holen, anpassen, mit Effekten versehen, in Vektoren umwandeln, mit KI verbessern und freistellen. Die meisten Befehle stehen im Menü **Bitmaps**; einige Farbkorrekturen finden Sie unter **Effekte > Anpassen**.

## Bilder importieren

- **Datei > Importieren …** (`Strg+I`) setzt ein oder mehrere Bilder in das aktuelle Dokument.
- **Datei > Öffnen …** (`Strg+O`) öffnet ein Bild als neues Dokument (Seitengrösse A4).
- **Einfügen > Bild aus Suche …** oder **Bitmaps > Bildersuche …** sucht freie Fotos und Symbole im Internet, siehe [Bildersuche](10-bildersuche.md#dlg-image-search).
- **Bitmaps > Bild mit KI erzeugen …** lässt ein Bild nach Ihrer Beschreibung von einer KI malen, siehe [Bild mit KI erzeugen](#dlg-ai-generate).

TANGENTA liest alle Bildformate, die Qt kennt (PNG, JPEG, TIFF auch mit 16 Bit, WebP, GIF, BMP …), dazu PSD und PCX.

### Kamera-Rohdaten

Rohdaten von Digitalkameras öffnen und importieren Sie wie jedes andere Bild, zum Beispiel NEF, NRW, CR2, CR3, CRW, ARW, SRF, SR2, DNG, RAF, ORF, RW2, PEF, SRW, RWL, 3FR, IIQ, X3F, ERF, KDC, MRW und RAW. TANGENTA entwickelt sie beim Einlesen mit 16 Bit je Kanal, dem Weissabgleich der Kamera und im Farbraum sRGB. Danach bearbeiten Sie das Bild wie jedes andere, etwa mit dem [Bildanpassungseditor](#dlg-image-adjust).

> **Tipp:** Unter **Extras > Optionen > Global > Filter > Verknüpfen** lässt sich festlegen, dass sich NEF-Dateien per Doppelklick in TANGENTA öffnen (unter Windows).

## In Bitmap konvertieren {#dlg-convert-bitmap}

**Bitmaps > In Bitmap konvertieren …** wandelt die ausgewählten Vektorobjekte in ein Pixelbild um.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Auflösung:** | 36 bis 2400 dpi; mehr dpi ergibt ein schärferes, aber grösseres Bild | die Wiedergabeauflösung unter **Extras > Optionen … > Dokument > Seitengrösse** |
| **Transparenter Hintergrund** | um die Objekte bleibt das Bild durchsichtig; ohne Haken wird es weiss gefüllt | ein |

## Bitmap zuschneiden, Farbmaske, Modus {#bitmap-commands}

| Befehl | Wirkung |
|---|---|
| **Bitmaps > Bitmap zuschneiden** | Bei einem beschnittenen Bild (Rahmen kleiner als das Bild) werden die Pixel ausserhalb des Rahmens endgültig entfernt. Die Datei wird kleiner. |
| **Bitmaps > Bitmap-Farbmaske …** | Blendet eine Farbe aus: unter **Farbe ausblenden** die Farbe wählen, unter **Toleranz** (0–100 %) festlegen, wie ähnliche Farben mitgenommen werden. |
| **Bitmaps > Modus** | Wandelt das Bild in **Schwarzweiss (1 Bit) …** (mit **Schwelle**), **Graustufen (8 Bit)**, **Graustufen (16 Bit)**, **Duoton (8 Bit) …** oder **Duoton (16 Bit) …** (zwei Farben, Gewichtung der zweiten Farbe). |
| **Bitmaps > Bitmap neu aufbauen …** | Rechnet das Bild auf eine neue Auflösung um, siehe unten. |
| **Bitmaps > Bild geraderichten …** | Dreht ein schiefes Bild gerade, siehe unten. |

Die Dialoge von **Schwarzweiss (1 Bit) …** und **Duoton …** beschreibt [Bitmap-Effekte im Einzelnen](19-bitmap-effekte.md#fx-mode-bw).

### Bitmap-Farbmaske {#dlg-color-mask}

**Bitmaps > Bitmap-Farbmaske …** macht eine Farbe des Bildes durchsichtig, etwa einen weissen Hintergrund. Die Vorschau zeigt das Ergebnis auf einem Schachbrett.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Farbe ausblenden:** | die Farbe, die verschwinden soll (Farbfeld) | Weiss |
| **Toleranz (%):** | 0 bis 100: wie stark eine Farbe abweichen darf und trotzdem ausgeblendet wird; höher nimmt auch ähnliche Töne (Schatten, Kantenglättung) mit | 10 |

### Bitmap neu aufbauen {#dlg-resample}

**Bitmaps > Bitmap neu aufbauen …** rechnet das Bild auf eine neue Pixelzahl um. Die Grösse auf der Seite bleibt gleich.

| Feld | Wirkung |
|---|---|
| **Auflösung:** | 10 bis 4800 dpi, bezogen auf die Grösse auf der Seite; vorgeschlagen ist die jetzige Auflösung. Kleiner macht die Datei kleiner (z. B. 150 dpi für den Bildschirm, 300 dpi für den Druck), grösser macht ein Bild nicht schärfer |
| **Neue Grösse:** | zeigt die Pixelzahl, die sich daraus ergibt |

### Bild geraderichten {#dlg-straighten}

**Bitmaps > Bild geraderichten …** dreht ein schief fotografiertes oder eingescanntes Bild gerade, mit Vorschau.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Drehwinkel (0,1°):** | −450 bis 450 in Zehntelgrad, also −45° bis +45°; 15 bedeutet 1,5° | 0 |
| **Zuschneiden (1/0):** | 1: das Bild wird so weit vergrössert, dass keine schiefen Ränder bleiben (die Ränder fallen weg); 0: das Bild wird nur gedreht, in den Ecken entstehen durchsichtige Keile | 1 |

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

### Weitere Farbkorrekturen {#dlg-color-corrections}

Unter **Effekte > Anpassen** und **Effekte > Korrektur** stehen weitere Korrekturen mit Vorschau. Jeden Dialog mit allen Feldern beschreibt das Kapitel [Bitmap-Effekte im Einzelnen](19-bitmap-effekte.md#fx-adjust-bci):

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

Jeder Effekt mit Einstellungen öffnet einen Vorschaudialog mit Reglern. **Zurücksetzen** stellt die Vorgaben wieder her. Jeden dieser Dialoge mit allen Feldern, Bereichen und Vorgaben beschreibt das Kapitel [Bitmap-Effekte im Einzelnen](19-bitmap-effekte.md); `F1` oder **?** im Dialog springen direkt zum passenden Abschnitt.

**Auf ein Bild angewendet**, ändert der Effekt die Pixel direkt.

**Auf ein Vektorobjekt, einen Text oder eine Gruppe angewendet**, wird der Effekt als Live-Effekt angehängt: Das Objekt bleibt bearbeitbar. Das Andockfenster **Effekte** listet die Effekte des Objekts; dort lassen sie sich ein- und ausblenden, bearbeiten, umordnen, löschen oder mit **Effekte anwenden** endgültig in ein Bitmap umwandeln (siehe [Effekte](07-effekte.md#docker-effects)).

### Besondere Dialoge

**Zylinder**, **Seite aufrollen** und **Rahmen** (Kreativ) haben eigene Dialoge: siehe [Zylinder](19-bitmap-effekte.md#fx-3d-cylinder), [Seite aufrollen](19-bitmap-effekte.md#fx-3d-pagecurl) und [Rahmen](19-bitmap-effekte.md#fx-creative-frame). Auf einem SuperClip-Rahmen beschneidet der Effekt **Rahmen** den Inhalt an der gerechneten Kante.

### Zeichnen und Malen wie von Hand

**Skizzenblock**, **Kohle**, **Wasserfarben** und **Impressionismus** gehen vor wie ein Künstler: Sie fassen das Bild zuerst zusammen (Laub, Netze und Kleinkram werden ruhige Flächen), ziehen dann die Umrisse und legen zuletzt Ton, Schraffur oder Farbe an. Ist ein Regler bei allen gleich benannt, wirkt er auch gleich:

- **Details (sparsam – viel)**: links eine schnelle Skizze mit den grossen Formen, rechts jede Einzelheit.
- **Lockerheit**: links saubere, durchgezogene Linien, rechts lockere Skizzenstriche mit Suchlinien.
- **Lichter freilassen / herausradieren / aussparen**: wie viel Helles weisses Papier bleibt.
- **Offener Rand**: die Zeichnung läuft zum Bildrand hin unregelmässig ins Papier aus.

Beim **Skizzenblock** steuern Sie zusätzlich Schraffur, Schraffurabstand, Richtung (der Form folgend oder immer im **Handwinkel**), Kreuzschraffur in den Schatten, die **Bleistifthärte** von H (hell und fein) bis 6B (weich und dunkel) und die Papierstruktur. Bei **Kohle** kommen **Kohle auf Flächen** und **Verwischen** dazu, bei **Wasserfarben** eine **Bleistift-Vorzeichnung**, die durch die Lasuren scheint, und die **Farbkraft**.

**Impressionismus** hat oben die Auswahl **Stil**: Monet (nach «Impression, soleil levant»: TANGENTA sieht zuerst hin – was nah und wesentlich ist, wird ausgeführt, die Ferne nur im Dunst angedeutet –, legt einen dünnen Grund mit wenigen bewussten Zeichen an und malt das Ganze dann per Stiltransfer mit der Malstruktur von Monets Bild; **Malstruktur des Vorbilds** regelt, wie stark, **Farben (Foto – Vorbild)** ob die Farben des Fotos bleiben oder Monets Farbklang übernommen wird), Renoir (weich und warm), Pissarro (dichte, gekreuzte Striche), Sisley (licht und kühl), Van Gogh (lange, geschwungene Pinselzüge mit Konturen), Seurat (Punkte reiner Farbe) und Cézanne (schräge Farbflächen mit blauen Konturen). **Strichlänge** und **Farbige Schatten** gehen vom gewählten Stil aus (Mitte = wie der Maler), **Leinwand sichtbar** und **Konturen** kommen dazu.

**Zeichenmodelle:** Skizzenblock, Kohle und die Vorzeichnung der Wasserfarben zeichnen die Umrisse mit den Modellen «Informative Drawings» (MIT-Lizenz) wie von Hand; mit dem Tiefenmodell «Depth Anything V2» (Apache-2.0) sieht TANGENTA, was vorne liegt und was in der Ferne nur angedeutet wird. Fehlen sie, zeigt der Dialog oben **Zeichenmodelle herunterladen**: zwei Zeichenmodelle mit je rund 17 MB und das Tiefenmodell mit rund 27 MB, zusammen rund 61 MB, einmalig geladen und mit Prüfsumme geprüft. Ohne Modelle rechnet TANGENTA die Linien selbst; alle Regler wirken trotzdem. Die Effekte rechnen im Hintergrund: Der Mauszeiger zeigt die Sanduhr, unter der Vorschau läuft ein Fortschrittsbalken.

[Video: Bitmap-Effekte im Überblick: 8 Effekte an einem Foto](https://www.youtube.com/watch?v=zhL5F3JGeNI)

[Video: Foto mit ausgefranstem Rahmen und roter Einfärbung – Rahmen-Effekt und Multiplizieren](https://www.youtube.com/watch?v=ErBpKuSLqDo)

### Mit KI zeichnen lassen {#dlg-ai-art}

**Bitmaps > Künstlerische Striche > Mit KI zeichnen lassen …** ist die Zweitmeinung zu den gerechneten Strichen: Ein Bildmodell (OpenAI oder Google Gemini, Zugang wie bei [Bild mit KI optimieren](#dlg-ai-image)) zeichnet das Bild neu.

- **Stil**: **Bleistiftskizze**, **Kohlezeichnung**, **Tuschezeichnung**, **Wasserfarben** oder **Impressionismus** mit **Im Stil von** Monet, Renoir, Pissarro, Sisley, van Gogh, Seurat oder Cézanne.
- **Einstellungen**: Regler wie bei den gerechneten Strichen, je nach Stil, z.B. **Details**, **Umrisse**/**Kante**, **Lockerheit**, **Schraffur**, **Härte**, **Verwischen**, **Wasser**, **Farbkraft**, **Strichgrösse**, **Strichlänge** und **Lichter**. Die Bildmodelle kennen keine eigenen Stilregler; TANGENTA schreibt die Stellung als Anweisung in den Auftrag. In der Mitte (Vorgabe) steht nichts Zusätzliches, nach aussen hin immer deutlicher. Die Wirkung ist darum weniger genau als bei den gerechneten Effekten. **Nähe zum Foto** gilt für alle Stile: wenig = freie Deutung des Motivs, viel = Formen und Einzelheiten wie im Foto (bei gpt-image-1 zusätzlich die Einstellung «input_fidelity»). Die Regler werden je Stil gemerkt.
- **Wunsch**: zusätzlich, z.B. «Hintergrund nur angedeutet».
- **Zeichnen** schickt das Bild an die KI; jede weitere Anfrage gibt eine neue **Variante**, links steht zum Vergleich das Original.
- **Übernehmen** ersetzt die Pixel des Bildes (rückgängig machbar). Freigestellte Bilder bleiben freigestellt.

Die KI hält sich an Bildaufbau und Proportionen, erfindet aber Einzelheiten neu. Die gerechneten Effekte arbeiten dagegen ohne Internet, genau auf dem Original und als Live-Effekt.

## SuperTrace und Blitzvektorisierung {#dlg-trace}

> **Ablauf:** Schritt für Schritt unter [Logo oder Skizze vektorisieren](18-ablaeufe.md#workflow-trace).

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
| **Verläufe erkennen** | Farbverläufe werden zu echten Verlaufsfüllungen statt zu vielen Farbstufen. Bei Logos mit Hintergrund zuerst **Hintergrund entfernen** einschalten. Bei **Konturlinien** entstehen so keine Linien an den Farbstufen eines Verlaufs. |

Oben rechts wählen Sie den **Vektorisierungstyp**:

- **Umriss (Flächen)**: farbige Flächen, wie oben beschrieben.
- **Mittellinie (Striche)**: Dunkle Linien werden zu Strichen in ihrer Mitte, mit einstellbarer Konturbreite. Geeignet für Strichzeichnungen, Pläne und Handschrift.
- **Konturlinien (nur Umrisse)**: nur die Umrisse der Flächen als Linien, zum Beispiel für Schneideplotter oder Laser.

Während TANGENTA nach einer Änderung neu rechnet, steht in der Vorschau **Wird neu berechnet …**; danach zeigt sie den aktuellen Stand.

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

## Bild mit KI erzeugen {#dlg-ai-generate}

**Bitmaps > Bild mit KI erzeugen …** lässt ein Bild nach Ihrer Beschreibung von einem Bildmodell malen: ein Foto, eine Illustration, ein Aquarell. Das hilft dort, wo die [Bildersuche](10-bildersuche.md#dlg-image-search) kein passendes freies Foto findet. In «Einfach» öffnen denselben Dialog das Register **Elemente**, das Register **KI** und **KI-Bild …** in der Kontextleiste eines leeren Fotorahmens, siehe [Bild mit KI erzeugen in «Einfach»](21-einfach.md#simple-elemente-ai).

1. Beschreiben Sie unter **Was soll das Bild zeigen?** das Motiv in eigenen Worten, zum Beispiel «Sonnenblumenfeld im Abendlicht, im Hintergrund Berge». Deutsch genügt. `Eingabe` erzeugt die Bilder, `Umschalt+Eingabe` beginnt eine neue Zeile.
2. Wählen Sie den **Stil**: **Foto**, **Illustration**, **Aquarell**, **Flach** (einfache Formen in klaren Farben, ohne Verläufe), **3D**, **Zeichnung**, **Ölgemälde** oder **Comic**.
3. Prüfen Sie das **Seitenverhältnis:** (siehe unten) und wählen Sie unter **Varianten:**, wie viele Bilder die KI malt: 1, 2, 3 oder 4.
4. Klicken Sie **Bilder erzeugen**. Das [Fortschrittsfenster](09-ki.md#ai-progress) zeigt, was geschieht; dort lässt sich die Anfrage abbrechen. Die KI braucht meist eine halbe bis zwei Minuten.
5. Klicken Sie unter **Varianten** das beste Bild an. **Weitere Varianten erzeugen** fragt die KI noch einmal; die bisherigen Varianten bleiben stehen.
6. Setzen Sie die Variante mit einem der Knöpfe unten ein. Ein Doppelklick auf eine Variante wirkt wie der fett gedruckte Knopf.

| Seitenverhältnis | Vorgewählt, wenn … |
|---|---|
| **Wie der Rahmen** | ein Fotorahmen ausgewählt ist |
| **Wie das Bild** | ein Bild ausgewählt ist |
| **Wie die Seite**, zum Beispiel «(A4 Hochformat)» | nichts davon ausgewählt ist |
| **Quadratisch (1:1)**, **Querformat (3:2)**, **Hochformat (2:3)**, **Breitbild (16:9)** | zur freien Wahl |

OpenAI malt Bilder mit 1024 × 1024, 1536 × 1024 oder 1024 × 1536 Pixeln; TANGENTA bestellt das nächstliegende Format und schneidet es mittig auf das gewählte Seitenverhältnis zu. Google Gemini bekommt das Seitenverhältnis mit.

| Knopf | Wirkung |
|---|---|
| **Einfügen** bzw. **Als neues Bild einfügen** | Die Variante kommt als neues Bild mitten auf die Seite: im Seitenverhältnis der Seite so gross wie die Seite, sonst höchstens 60 % der Seite. |
| **In den Rahmen setzen** (ein Fotorahmen ist ausgewählt) | Die Variante füllt den Rahmen. Ein Doppelklick auf den Rahmen wählt das Bild darin, zum Verschieben. |
| **Bild ersetzen** (ein Bild ist ausgewählt) | Die Variante ersetzt die Pixel des Bildes. Lage, Grösse, Rahmen und Effekte bleiben; ein anderes Seitenverhältnis schneidet TANGENTA mittig zu. |

Das Einsetzen ist ein Rückgängig-Schritt. Der Name des Bildes (Register **Ebenen** oder Objekt-Manager) nennt die Herkunft, zum Beispiel «KI-Bild (OpenAI, gpt-image-2): Sonnenblumenfeld im Abendlicht». Ihre Beschreibung wird zum [Alternativtext](04-objekte.md#dlg-alt-text) des Bildes.

### Für den Druck: Auflösung erhöhen

Ein Bild der KI hat höchstens rund 1500 Pixel. Auf einem A4-Blatt sind das etwa 125 dpi; für den Druck braucht es rund 300 dpi. Auf Papierformaten zeigt der Dialog darum unter dem Knopf, wie viele dpi das Bild in der gewählten Grösse hat, und bietet **Danach die Auflösung für den Druck erhöhen** an (eingeschaltet, TANGENTA merkt sich die Wahl). Ist der Haken gesetzt und das Bild unter 300 dpi, öffnet sich nach dem Einsetzen [Auflösung mit KI erhöhen](#dlg-ai-upscale) mit dem neuen Bild. Das Hochrechnen läuft auf Ihrem Rechner und kostet nichts. Bei Bildschirmformaten in Pixeln (Instagram, Präsentation) fehlt das Angebot, dort genügt das Bild der KI.

### KI-Zugang, Daten und Kosten

- Der Dialog braucht einen [KI-Zugang](09-ki.md#dlg-ai-accounts) zu **OpenAI** oder **Google Gemini** mit API-Schlüssel, wie [Bild mit KI optimieren](#dlg-ai-image). Unter **KI-Zugang:** wählen Sie Zugang, Bildmodell und bei OpenAI die Qualität (**Hoch**, **Mittel** als Vorgabe, **Niedrig**). Ohne passenden Zugang zeigt der Dialog einen Hinweis mit **KI einrichten …**.
- Über dem Knopf **Bilder erzeugen** steht, wohin die Beschreibung geht: Ihre Beschreibung (mit dem Stil, englisch ergänzt) wird an den gewählten Anbieter geschickt und dort verarbeitet. Bilder aus Ihrem Dokument schickt TANGENTA dabei keine.
- Abgerechnet wird beim Anbieter nach Verbrauch, nicht von TANGENTA. Jede Variante ist ein eigenes Bild: 4 Varianten kosten etwa doppelt so viel wie 2. OpenAI malt alle Varianten in einer Anfrage, Gemini nacheinander.
- Die KI setzt keine Schrift ins Bild, ausser die Beschreibung verlangt es. Titel und Texte setzen Sie besser als Text in TANGENTA darüber: Sie bleiben scharf und änderbar.

> **Achtung:** Prüfen Sie Bilder der KI vor dem Druck genau, besonders Hände, Gesichter und Schrift. Für Bilder der KI gelten die Nutzungsbedingungen des Anbieters.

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

## Auflösung mit KI erhöhen {#dlg-ai-upscale}

> **Ablauf:** Schritt für Schritt unter [Bilder für den Druck hochrechnen](18-ablaeufe.md#workflow-upscale).

Ein Foto, das im Druck gross erscheint, braucht viele Pixel: rund 300 dpi in der gedruckten Grösse. Hat es zu wenige, wirkt es unscharf oder pixelig. **Bitmaps > Auflösung mit KI erhöhen …** rechnet das Bild auf mehr Pixel hoch. Eine KI ergänzt dabei feine Einzelheiten, die im Original fehlen; das wirkt schärfer als ein gewöhnliches Vergrössern.

- Die Grösse auf der Seite bleibt genau gleich. Nur die Pixel werden ersetzt; Rahmen, Zuschnitt, Drehung und Effekte bleiben, wie sie sind.
- Alles wird auf Ihrem Rechner gerechnet. Kein Bild verlässt den Rechner, es entstehen keine Kosten.
- Ein JPEG bleibt ein JPEG (hohe Qualität), ein Bild mit Transparenz wird als PNG gespeichert. So bleiben die Dateien vernünftig gross.

Wählen Sie ein Bild aus und öffnen Sie den Dialog. In «Einfach» geht es auch mit **Auflösung erhöhen** in der Kontextleiste oder im Register **KI**.

| Feld | Bedeutung |
|---|---|
| **Bild:** | Pixel des Bildes und seine Grösse auf der Seite in mm |
| **Auflösung:** | die wirksame Auflösung in dpi bei dieser Grösse |
| **Ziel:** | **Für den Druck: 300 dpi** (Vorgabe), **Für grosse Drucke: 400 dpi**, **Doppelte Grösse (2 ×)** oder **Vierfache Grösse (4 ×)**. Darunter stehen die neuen Pixel, der Faktor, die neue Auflösung und die ungefähre Dateigrösse. Hat das Bild das Ziel schon, meldet der Dialog «hier gibt es nichts zu tun». Mehr als achtfach rechnet TANGENTA nicht hoch. |
| **Qualität:** | **Beste Qualität (Fotos)**: Modell Real-ESRGAN x4plus, für Fotos. **Schnell**: Modell Real-ESRGAN General x4v3, etwa zehnmal schneller, etwas weicher. Darunter steht, wie lange es etwa dauert und ob der Prozessor oder die Grafikkarte rechnet. |
| **Bilder:** | **Nur das ausgewählte Bild** oder **Alle Bilder unter … dpi** im Dokument. Die Schwelle ist 300 dpi; der Dialog nennt, wie viele Bilder darunter liegen. Gezählt werden alle Seiten, die Masterseite und alle Sprachen eines mehrsprachigen Dokuments, je mit ihrer Grösse auf der Seite. |

**Vorschau:** Links zeigt der Dialog die Mitte des Bildes in der Zielauflösung, Pixel für Pixel: links ohne KI (nur vergrössert), rechts mit KI. So sehen Sie vor dem Rechnen, was die KI bringt.

**Auflösung erhöhen** startet. Ein Fortschrittsfenster zeigt den Stand, bei mehreren Bildern zum Beispiel «Auflösung wird mit KI erhöht: Bild 2 von 5 …». Nach **Abbrechen** bleiben alle Bilder, wie sie waren. Alle hochgerechneten Bilder zusammen sind ein einziger Rückgängig-Schritt. Die Statusleiste meldet danach, wie viele Bilder hochgerechnet sind.

**Welche Qualität?** Rechnet eine eigenständige Grafikkarte (siehe [Grafikkarte für KI-Modelle](09-ki.md#ai-gpu)), ist **Beste Qualität (Fotos)** vorgewählt, sonst **Schnell**. Auf dem Prozessor dauert «Beste Qualität» bei einem grossen Foto leicht eine halbe Stunde; «Schnell» reicht für die meisten Drucksachen. Die Zeitangabe stützt sich auf Messungen auf Ihrem Rechner und wird mit jedem Lauf genauer.

**Modelle:** Die typische Installation bringt die beiden Modelle Real-ESRGAN (Lizenz BSD-3-Clause) mit. Fehlen sie, zeigt der Dialog **Modelle herunterladen**: TANGENTA lädt sie einmal aus dem Internet, prüft sie und legt sie im Modellordner ab. Ihre Bilder werden dabei nicht übertragen.

> **Tipp:** Welche Bilder zu klein sind, verraten auch die Vorabkontrolle von **Als PDF freigeben** (bei CMYK und PDF/X: Bitmaps unter 150 dpi) und der Bericht von [Für Ausgabe sammeln](12-dateien.md#collect-output) (Bilder unter 200 dpi). Beide nennen **Bitmaps > Auflösung mit KI erhöhen …** als Abhilfe.

> **Achtung:** Die KI erfindet Einzelheiten. Bei Schrift im Bild, Gesichtern und feinen Mustern kann sie danebenliegen. Prüfen Sie das Ergebnis in der Vorschau und bei 100 % Zoom.

## Bild mit KI erweitern {#dlg-ai-expand}

**Bitmaps > Bild mit KI erweitern …** malt einen fehlenden Rand an ein Foto, passend zum Bild: mehr Himmel, mehr Wiese, die Fortsetzung einer Wand. Das braucht man im Layout oft: Ein Hochformat-Foto soll in einen Querformat-Rahmen, oder für den Druck fehlen ein paar Millimeter Anschnitt am Seitenrand.

Das Original bleibt Pixel für Pixel erhalten. Nur an den erweiterten Kanten geht es in einem schmalen Band weich in den neuen Rand über. Das Bild wird um den neuen Rand grösser und bleibt dabei an seinem Platz.

| Einstellung | Bedeutung |
|---|---|
| **Erweitern** | **Rahmen füllen**: bis an den Rahmen, wenn das Bild in einem SuperClip-Rahmen steckt oder sein Rahmen mit dem Formwerkzeug grösser gezogen wurde. **Bis zum Seitenrand mit Anschnitt**: an den Seiten, die nahe am Seitenrand liegen, bis über den Rand hinaus. **Seitenverhältnis**: gleichmässig auf beiden Seiten, z.B. auf 16:9 oder das A-Format. **Frei**: eigene Werte je Seite. |
| **Anschnitt** | wie weit das Bild über den Seitenrand reicht (Druckereien verlangen meist 2 oder 3 mm) |
| **Neuer Rand** | Links, Oben, Rechts, Unten in mm, wie sie im Dokument erscheinen. Wer hier einen Wert ändert, wechselt auf **Frei**. Darunter stehen die neue Grösse in mm und Pixeln und der Anteil des neuen Rands an der Fläche. |
| **Im neuen Rand** | leer = das Bild passend fortsetzen; sonst ein Wunsch, z.B. «mehr Himmel mit Wolken» |
| **KI-Zugang**, **Bildmodell** | Zugang zu OpenAI oder Google Gemini mit API-Schlüssel, wie bei [Bild mit KI optimieren](#dlg-ai-image) |

**Erweitern** schickt das Bild an die KI; das Fortschrittsfenster zeigt, was geschieht. Jede weitere Anfrage (**Weitere Variante**) gibt eine neue Variante, mit den Pfeilen blättern Sie durch. **Übernehmen** setzt die gezeigte Variante ein; **Bearbeiten > Rückgängig** stellt das ursprüngliche Bild wieder her.

Gut zu wissen:

- Die KI rechnet mit höchstens rund 1500 Pixeln. Bei grossen Fotos ist der neue Rand darum weniger scharf als das Original; für ein paar Millimeter Anschnitt fällt das nicht auf.
- Je grösser der neue Rand im Verhältnis zum Bild, desto mehr muss die KI erfinden. Ist er grösser als das Bild selbst, warnt der Dialog.
- Für Anschnitt ohne KI gibt es beim Ausschiessen **Fehlenden Anschnitt ergänzen (Seitenrand spiegeln)**, siehe [Für den Druck vorbereiten](12-dateien.md#print-ready).

## Freistellungs-Assistent {#dlg-cutout-assistant}

> **Ablauf:** Schritt für Schritt unter [Bild freistellen](18-ablaeufe.md#workflow-cutout).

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

1. **Rand zeichnen**: Ziehen Sie ein Band über die Kante des Objekts, halb auf dem Objekt, halb auf dem Hintergrund. Bei Haaren und Fell malen Sie breiter, sodass alle feinen Strähnen im grünen Band liegen. Der Bildrand schliesst das Band ab.
2. **Füller**: Klicken Sie innerhalb des Rands (nicht auf das Band), um das Objekt zu füllen. Ist danach fast das ganze Bild gefüllt, hat der Rand eine Lücke: Machen Sie den Schritt rückgängig, schliessen Sie die Lücke mit **Rand zeichnen** und füllen Sie erneut.
3. Klicken Sie **Vorschau**. TANGENTA berechnet die Kanten; ein Fortschrittsbalken zeigt den Stand. Ist die Vorschau einmal berechnet, wird nach jeder Änderung automatisch nachgerechnet.
4. Prüfen Sie das Ergebnis auf verschiedenen Hintergründen. Fehlt etwas oder ist Hintergrund stehen geblieben, korrigieren Sie den Rand dort mit **Rand zeichnen** und dem **Radierer** und füllen Sie mit dem **Füller** neu.
5. Wählen Sie das **Ergebnis** und klicken Sie **OK**.

### Werkzeuge

| Werkzeug | Wirkung |
|---|---|
| **Rand zeichnen** | malt das grüne Band über die Kante |
| **Radierer** | entfernt gezeichneten Rand und Füllung wieder |
| **Füller** | füllt das Innere des Rands |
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
