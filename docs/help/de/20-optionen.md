# Optionen im Einzelnen

Dieses Kapitel beschreibt jede Seite des Dialogs Optionen: alle Felder, was sie bewirken und welche Werte vorgegeben sind. Einen kurzen Überblick über den Dialog gibt [Der Dialog Optionen](13-anpassen.md#dlg-options).

- Öffnen Sie **Extras > Optionen …** (`Strg+J`). Einige Stellen öffnen die Optionen gleich auf der passenden Seite, zum Beispiel **Ansicht > Ausrichten an > Einstellungen …**.
- In «Einfach» öffnen Sie die Optionen mit dem Zahnrad ganz rechts in der oberen Leiste oder mit **Fenster > Optionen …** (siehe [Die obere Leiste](21-einfach.md#simple-topbar)).
- Oben links steht das Feld **Optionen suchen** (`Strg+F` setzt den Cursor hinein). Tippen Sie ein oder mehrere Wörter, zum Beispiel «Raster» oder «Grösse ändern»: Der Baum zeigt nur noch die Seiten, auf denen alle Wörter vorkommen (in Titeln, Beschriftungen, Auswahllisten und Kurzinfos). Gross- und Kleinschreibung spielt keine Rolle, Umlaute auch nicht («groesse», «grosse» und «Grösse» finden dasselbe). Unter dem Feld steht die Zahl der Seiten oder «Keine Treffer». Die passenden Felder auf der Seite sind farbig hinterlegt. `Eingabe` springt zur nächsten Trefferseite, `Esc` leert zuerst das Feld und schliesst erst bei leerem Feld das Fenster.
- Links steht der Baum mit den Bereichen **Arbeitsbereich**, **Dokument** und **Global**, rechts die gewählte Seite. Ein Eintrag ohne eigene Seite (zum Beispiel **Text** oder **Hilfsmittelpalette**) zeigt seine erste Unterseite.
- `F1`, der «?»-Knopf oben rechts und **Hilfe** unten öffnen die Hilfe beim Abschnitt der Seite, die gerade zu sehen ist.
- Änderungen gelten erst mit **OK**; **Abbrechen** verwirft sie. Ausnahmen sind Knöpfe, die selbst etwas ausführen, etwa **Seitenrahmen hinzufügen** oder die Knöpfe für eigene Symbolleisten.
- Ausgegraute Felder gehören zu Funktionen, die TANGENTA noch nicht hat; ihre Kurzinfo lautet «Folgt in einer späteren Version von TANGENTA». In den Tabellen steht bei ihnen «(noch ohne Funktion)», ebenso bei den wenigen bedienbaren Feldern, die noch nichts bewirken.
- Die Spalte «Vorgabe» nennt den Wert nach einer neuen Installation bzw. in einem neuen Dokument.

## Arbeitsbereich

Diese Einstellungen gelten für Ihre Arbeit mit TANGENTA, unabhängig vom Dokument. Sie werden für Ihren Benutzer gespeichert.

### Allgemein {#opt-ws-general}

Hier legen Sie fest, wie TANGENTA startet, wie viele Schritte es rückgängig machen kann und wie die Oberfläche aussieht.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Erste Schritte** (Gruppe) | | |
| **Beim Starten von TANGENTA:** | **Begrüssungsbildschirm** und **Nichts**: Startseite ohne Dokument (Neu, Öffnen, zuletzt geöffnete Dateien); **Neues Dokument**: ein leeres Dokument; **Neues Dokument aus Vorlage**: der Vorlagen-Dialog; **Dokument öffnen**: der Dialog zum Öffnen; **Letztes bearbeitetes Dokument öffnen**: die zuletzt benutzte Datei, sofern es sie noch gibt | Neues Dokument |
| **Dialogfeld 'Neue Dokumente' anzeigen** | **Datei > Neu** zeigt den Dialog «Neues Dokument erstellen» mit Format und Seitenzahl, beim Start mit «Neues Dokument» ebenso; ausgeschaltet entsteht sofort ein Dokument A4 mit einer Seite | aus |
| **Beim Start nach neuen Versionen suchen** | fragt nach dem Start bei GitHub (`api.github.com`) die neueste Veröffentlichung ab und meldet eine neuere Version; gesendet wird nur die Programmversion | die Wahl im Setup; ohne sie aus, bis Sie die einmalige Frage nach dem ersten Start beantworten |
| **Perspektive** (Gruppe) | | |
| **Perspektive beim Start:** | **Einfach**, **Fortgeschritten** oder **Zuletzt verwendet**: in welcher Perspektive TANGENTA startet. Hat ein Benutzer noch nie eine verwendet, gilt bei «Zuletzt verwendet» die Vorgabe des Rechners, sonst «Fortgeschritten». | Zuletzt verwendet |
| **Beim Anlegen und Öffnen nach der Perspektive fragen** | fragt bei Neu, Öffnen und Vorlagen, ob Sie in «Einfach» oder «Fortgeschritten» arbeiten möchten; schaltet die Frage wieder ein, nachdem Sie «Nicht mehr fragen» gewählt haben | ein (die IT kann es für alle Benutzer vorgeben) |
| **Anzahl der Rückgängig-Schritte** (Gruppe) | | |
| **Normal:** | wie viele Schritte **Bearbeiten > Rückgängig** zurückgehen kann (1–99999) | 150 |
| **Bitmapeffekte:** | (noch ohne Funktion) | 2 |
| **Benutzeroberfläche** (Gruppe) | | |
| **Sprache (Language):** | **Wie das System**, Deutsch, English, Français, Italiano, Español, Português oder 简体中文; dieselbe Wahl wie unter **Ansicht > Sprache**. Die Sprache gilt ab dem nächsten Start. | Wie das System |
| **Farbschema:** | **Wie System**, **Hell** oder **Dunkel**; wechselt mit **OK** sofort, ohne Neustart | Hell |
| **Dialogfelder beim Anzeigen zentrieren** | ein: Dialoge öffnen mittig über dem Hauptfenster; aus: jeder Dialog öffnet dort, wo Sie ihn zuletzt hingeschoben haben | ein |
| **Titel in verschiebbaren Andockfenstern anzeigen** | (noch ohne Funktion) | ein |
| **Popup-Menüs mit einem Eintrag automatisch ausführen** | (noch ohne Funktion) | aus |
| **Klänge aktivieren** | (noch ohne Funktion) | ein |

Mehr dazu: [Der erste Start](01-erste-schritte.md#first-start), [Ein neues Dokument anlegen](01-erste-schritte.md#dlg-new-document), [Zwei Arbeitsweisen: Einfach und Fortgeschritten](21-einfach.md#simple-perspectives), [Farbschema: hell oder dunkel](13-anpassen.md#color-scheme).

### Anzeige {#opt-ws-display}

Einstellungen zur Darstellung am Bildschirm und zum Mausrad.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Farben standardmässig überprüfen** | (noch ohne Funktion) | aus |
| **Sonstige Steuerelemente** (Gruppe) | | |
| **Neuaufbau unterbrechen** | (noch ohne Funktion) | ein |
| **Manuell aktualisieren** | (noch ohne Funktion) | aus |
| **Offscreen-Bild verwenden** | (noch ohne Funktion) | ein |
| **Ausschnitt automatisch verschieben** | (noch ohne Funktion) | ein |
| **Kurzinfos anzeigen** | zeigt die Kurzinfos (Tooltips), wenn die Maus über einem Knopf oder Feld steht; ausgeschaltet erscheinen keine | ein |
| **Knotenverfolgung anzeigen** | (noch ohne Funktion) | aus |
| **PostScript-Füllungen in erweiterter Ansicht anzeigen** | (noch ohne Funktion) | ein |
| **Antialias-Bitmaps in erweiterter Ansicht** | (noch ohne Funktion) | ein |
| **Begrenzungsrahmen für Kurven-Hilfsmittel ausblenden** | (noch ohne Funktion) | aus |
| **Umriss für ausgewählte Objekte markieren** | (noch ohne Funktion) | aus |
| **Ganzseitenvorschau** (Gruppe) | | |
| **Entwurfsansicht** / **Erweiterte Ansicht** | (noch ohne Funktion) | Erweiterte Ansicht |
| **Seitenrand anzeigen** | zeichnet am Bildschirm einen Rahmen um die Seite; dieselbe Einstellung wie unter **Dokument > Seitengrösse**, sie gehört zum Dokument | ein |
| **Farbverlaufsstreifen in Vorschau:** | (noch ohne Funktion) | 256 |
| **Standardaktion für Mausrädchen:** | **Zoom**: das Mausrad vergrössert oder verkleinert um die Mausposition; **Bildlauf**: das Mausrad rollt die Ansicht senkrecht. Mit `Strg` rollt das Rad immer waagrecht, mit `Umschalt` senkrecht. | Zoom |

Mehr dazu: [Die Oberfläche](02-oberflaeche.md) und [Zoom/Schwenken](#opt-tool-zoom).

### Bearbeiten {#opt-ws-edit}

Allgemeine Einstellungen zum Bearbeiten von Objekten.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Allgemein** (Gruppe) | | |
| **Winkelschrittweite:** | Schritt, in dem der Winkel einrastet, wenn Sie mit dem Auswahlwerkzeug mit gedrückter Beschränkungstaste drehen oder neigen (klassisch `Strg`, siehe [Hilfsmittel 'Auswahl'](#opt-tool-pick)); ebenso beim Ziehen interaktiver Füllungen und Effekte mit `Strg` (1–90 Grad) | 15,0 Grad |
| **Zeichenpräzision:** | (noch ohne Funktion; die Statusleiste zeigt Koordinaten mit 3 Dezimalstellen) | 3 Dezimalstellen |
| **Min. Extrusionsfacettengrösse:** | (noch ohne Funktion) | 1,00 mm |
| **Knotengrösse:** | **Klein**, **Mittel** oder **Gross** (noch ohne Funktion) | Klein |
| **Facettengrösse mit Dokument speichern** | (noch ohne Funktion) | aus |
| **Doppelklicken, um Bitmaps zu bearbeiten** | ein: ein Doppelklick auf ein Bild öffnet den [Bildanpassungseditor](08-bitmaps.md#dlg-image-adjust); aus: der Doppelklick wählt nur aus | ein |
| **Kurvenrichtung beim Bearbeiten anzeigen** | (noch ohne Funktion) | ein |
| **SuperClip-Rahmen** (Gruppe) | | |
| **Neuen SuperClip-Rahmeninhalt automatisch zentrieren:** | was mit Objekten geschieht, die Sie in einen SuperClip-Rahmen legen: **Wenn Inhalt ganz ausserhalb des Rahmens liegt** – nur dann wird er in die Mitte des Rahmens geschoben; **Immer** – immer in die Mitte; **Nie** – der Inhalt behält seine Lage | Wenn Inhalt ganz ausserhalb des Rahmens liegt |

Mehr dazu: SuperClip im Kapitel [Effekte](07-effekte.md).

### An Objekten ausrichten {#opt-ws-snap}

Wie Punkte beim Zeichnen, Verschieben und Skalieren an anderen Objekten und an der Seite einrasten. **Ansicht > Ausrichten an > Einstellungen …** öffnet diese Seite direkt.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **An Objekten ausrichten aktivieren (Alt+Z)** | Einrasten an Objekten ein oder aus, wie **Ansicht > Ausrichten an > Objekte** (`Alt+Z`) | ein |
| **Ausrichtungsradius:** | Fangbereich in Bildschirmpixeln (1–50): so nahe muss ein Punkt kommen, damit er einrastet | 10 Pixel |
| **Ausrichtungs-Positionsmarkierungen anzeigen** | zeigt an der Einrast-Stelle ein kleines Quadrat | ein |
| **Bildschirmtipp** | schreibt neben die Einrast-Stelle, woran der Punkt einrastet | ein |
| **An Seite ausrichten** | Einrasten an der Seite, wie **Ansicht > Ausrichten an > Seite** | aus |
| Liste der Einrast-Arten | Häkchen bestimmen, woran Punkte einrasten. Ein- und ausschalten lassen sich **Knoten**, **Rand** und **Mitte**. **Schnittpunkt**, **Mittelpunkt**, **Quadrant**, **Tangente** und **Senkrecht** sind ausgegraut (noch ohne Funktion). **Textbasislinie** ist ausgegraut, wirkt aber: Verschieben Sie Text, rasten Anfang und Ende seiner Grundlinien ein. | alle ein |
| **Alle auswählen** / **Auswahl aufheben** | setzt bzw. entfernt alle Häkchen der Liste | |

Mehr dazu: [Einrasten](04-objekte.md#snapping).

### Dynamische Hilfslinien {#opt-ws-dynamic-guides}

Dynamische Hilfslinien sind vorübergehende Hilfslinien, die beim Zeichnen und Verschieben unter festen Winkeln aus den Knoten und Mitten anderer Objekte entstehen.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Dynamische Hilfslinien aktivieren (Alt+Umschalt+D)** | ein oder aus, wie **Ansicht > Ausrichten an > Dynamische Hilfslinien** | aus |
| **An Ausrichtungsmarken ausrichten** | entlang einer dynamischen Hilfslinie rastet der Punkt in Schritten von **Abstand zwischen Ausrichtungsmarken:** ein | ein |
| **Winkel-Bildschirmtipp** | der Hinweis an der Einrast-Stelle nennt den Winkel der Hilfslinie | ein |
| **Abstand zwischen Ausrichtungsmarken:** | Schrittweite entlang der Hilfslinie (0,1–100 mm) | 2,5 mm |
| **Abstand-Bildschirmtipp** | der Hinweis nennt den Abstand zum Ausgangspunkt in mm | ein |
| Winkelliste | Häkchen bestimmen, unter welchen Winkeln Hilfslinien entstehen: 0°, 30°, 45°, 60°, 90°, 120°, 135°, 150° | 0°, 45°, 90°, 135° |
| **An Segment verlängern** | (noch ohne Funktion) | ein |

Mehr dazu: [Einrasten](04-objekte.md#snapping), [Hilfslinien](11-seiten-ebenen.md#guides).

### Ausrichtungshilfslinien {#opt-ws-alignment-guides}

Ausrichtungshilfslinien erscheinen beim Verschieben, sobald Kanten oder Mitten des gezogenen Objekts mit denen anderer Objekte fluchten.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Ausrichtungshilfslinien auf (Alt+Umschalt+A)** | ein oder aus, wie **Ansicht > Ausrichten an > Ausrichtungshilfslinien** | aus |
| **Farbe:** | Farbe der Linien; ein Klick öffnet die Farbwahl | Magenta (#ff00ff) |
| **Ausrichtungshilfslinien anzeigen für:** | **Begrenzungsrahmen einer Gruppe**: eine Gruppe zählt als Ganzes; **Einzelne Objekte einer Gruppe**: jedes Objekt in einer Gruppe liefert eigene Linien | Begrenzungsrahmen einer Gruppe |
| **Kanten am Mittelpunkt ausrichten** | auch die Mitten der Objekte liefern Linien, nicht nur ihre Kanten | ein |
| **Ränder als Ausrichtungshilfslinien verwenden** | zusätzliche Linien im Abstand **Rand:** ausserhalb der Objektkanten | aus |
| **Rand:** | Abstand dieser Randlinien von den Objektkanten (0–100 mm) | 5,0 mm |
| **Anzeigen für:** | **Nur Ränder**: nur die Randlinien; **Ränder und Objekt**: Randlinien und Objektkanten | Ränder und Objekt |
| **Gleiche Abstände anzeigen** | beim Verschieben und beim Ändern der Grösse gleiche Abstände zu den Nachbarn mit ihrem Mass zeigen und daran einrasten; beim Verschieben auch an der Seitenmitte. Gilt unabhängig vom Schalter **Ausrichtungshilfslinien auf**, in beiden Perspektiven. | ein |

Mehr dazu: [Einrasten](04-objekte.md#snapping).

### Warnungen {#opt-ws-warnings}

Vorgesehen, um einzelne Warnmeldungen ein- und auszuschalten. Die Liste ist ausgegraut.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Warnungen anzeigen bei:** (Liste mit Häkchen) | Einträge: Anwenden von Transparenz auf Schmuckfarbe, Füllmuster nicht im RGB-Modus, Duoton-Bitmaps, Anwenden von Linseneffekten, Zu komplexe Verzerrung, Weiche Maske, Effekte auf Text mit Grafiken, Text einfügen und importieren, Doppelseiten importieren, Zieldateiformat unterstützt nur einfache Seiten, Ändern vorhandener Hilfslinien (noch ohne Funktion) | alle ein |

### Skripte {#opt-ws-scripts}

Die Seite trägt den Titel «Skripte (JavaScript)» und legt fest, wo Ihre Skripte liegen und wie lange ein Skript laufen darf.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Skriptordner:** | Ordner mit Ihren Skripten. Leer = Ordner `Skripte` im Programmdatenordner; der genaue Pfad steht unter dem Feld. | leer |
| **Skript abbrechen nach:** | Zeitgrenze für einen Skriptlauf (1–3600 Sekunden) | 30 Sekunden |

Skripte sind JavaScript (ECMAScript 7) und arbeiten über das Objekt `tg` mit dem Dokument. Jeder Lauf ist ein Rückgängig-Schritt; bei einem Fehler bleibt das Dokument unverändert. Skripte haben keinen Zugriff auf Dateien oder Netz. Mehr dazu: [Andockfenster Skripte](14-skripte.md#docker-script).

### Speichern {#opt-ws-save}

Automatische Sicherung und Sicherungskopie beim Speichern.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Automatische Sicherungskopie** (Gruppe) | | |
| **Automatische Sicherung** | sichert geänderte Dokumente regelmässig als `AutoBackup_of_<Name>.vek` | ein |
| **alle (Minuten):** | Abstand der Sicherungen: 1, 2, 5, 10, 15, 20, 30, 45 oder 60 Minuten | 20 |
| **Standardordner:** | wohin die Sicherungen kommen: **Temporärer Benutzerordner** oder **Bestimmter Ordner** (aus dem Feld **Ordner:**); gibt es diesen Ordner nicht, nimmt TANGENTA den temporären Ordner | Temporärer Benutzerordner |
| **Ordner:** | Ordner für **Bestimmter Ordner** | leer |
| **Durchsuchen …** | wählt den Ordner und stellt **Standardordner:** auf **Bestimmter Ordner** | |
| **Text in vorheriger Version speichern** (Gruppe) | | |
| **Textdarstellung beibehalten** / **Text bearbeitbar lassen** | (noch ohne Funktion) | Textdarstellung beibehalten |
| **Vor dem Speichern fragen** | (noch ohne Funktion) | ein |
| **Sicherungskopie beim Speichern erstellen** | legt vor dem Überschreiben die bisherige Fassung als `Backup_of_<Dateiname>` in denselben Ordner | ein |

Mehr dazu: Abschnitt «Sicherungskopien» im Kapitel [Erste Schritte](01-erste-schritte.md).

### SuperTrace {#opt-ws-supertrace}

Einstellungen für die Vektorisierung von Bildern.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Blitzvektorisierung:** | Bildtyp für **Bitmaps > Blitzvektorisierung** (ohne Dialog): **Zuletzt benutzt** nimmt den Bildtyp, der zuletzt im Dialog SuperTrace gewählt war (anfangs Logo); fest wählbar sind **Strichgrafik**, **Logo**, **Detailliertes Logo**, **ClipArt**, **Bild niedriger Qualität** und **Bild hoher Qualität** | Zuletzt benutzt |
| **Leistung (bessere Leistung … höhere Qualität):** | Regler 0–100: TANGENTA verkleinert das Bild vor dem Vektorisieren, sodass seine längere Seite höchstens 400 (Regler ganz links) bis 1600 Pixel (ganz rechts) misst. Links geht es schneller, rechts genauer. Gilt für die Blitzvektorisierung und den Dialog SuperTrace. | 50 |
| **Farben mischen:** | welche Farbe **Zusammenführen** im Register **Farben** des Dialogs SuperTrace ergibt: **Durchschnittliche Farbmischung** (Mittel der Farben, nach Anzahl Pixel gewichtet) oder **Mit zuerst ausgewählter Farbe mischen** | Durchschnittliche Farbmischung |

Mehr dazu: [SuperTrace und Blitzvektorisierung](08-bitmaps.md#dlg-trace), [Logo oder Skizze vektorisieren](18-ablaeufe.md#workflow-trace).

### Plugins {#opt-ws-plugins}

Vorgesehen für Ordner mit Erweiterungen. Die ganze Seite ist ausgegraut.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Plugin-Ordner:** (Liste) | (noch ohne Funktion) | leer |
| **Hinzufügen …** / **Entfernen** | (noch ohne Funktion) | |

### Text > Mengentextrahmen {#opt-text-frames}

Wie Mengentextrahmen am Bildschirm erscheinen.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Textrahmenverknüpfung anzeigen** | zeigt bei verknüpften Mengentextrahmen die Verbindung von Rahmen zu Rahmen | ein |
| **Textrahmen anzeigen** | zeigt den Rahmen von Mengentext gestrichelt, nur am Bildschirm; rot, wenn der Text nicht in den (letzten) Rahmen passt | ein |
| **Mengentextrahmen erweitern und reduzieren, um Text einzupassen** | (noch ohne Funktion) | aus |
| **Textrahmenformatierung bei der Bearbeitung anwenden auf:** | **alle verknüpften Rahmen**, **nur ausgewählte Rahmen** oder **ausgewählte und folgende Rahmen** (noch ohne Funktion) | ausgewählte und folgende Rahmen |
| **Alle neuen Mengentextrahmen Web-kompatibel machen** | (noch ohne Funktion) | aus |

Mehr dazu: Mengentext im Kapitel [Text](06-text.md).

### Text > Schriften {#opt-text-fonts}

Welche Schriften die Schriftliste zeigt und wie.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Schriftlisteninhalt** (Gruppe) | | |
| **TrueType-Schriften anzeigen** | die Liste enthält die skalierbaren Umrissschriften (TrueType und OpenType) | ein |
| **TrueType-Symbole anzeigen** | die Liste enthält auch Symbolschriften | ein |
| **Type 1-Schriften anzeigen** | (noch ohne Funktion) | ein |
| **Type 1-Symbole anzeigen** | (noch ohne Funktion) | ein |
| **Nur Dokumentschriften anzeigen** | die Liste zeigt nur die Schriften, die in den Texten und Tabellen des Dokuments schon vorkommen | aus |
| **Flyout mit Schriftbeispiel neben der Schriftliste** | (noch ohne Funktion) | aus |
| **Flyout mit verfügbaren Schriftstilen** | (noch ohne Funktion) | ein |
| **Schrift für die Anzeige des Schriftnamens verwenden** | die Liste zeigt jeden Schriftnamen in seiner eigenen Schrift | ein |
| **Anzahl kürzlich verwendeter Schriften:** | so viele zuletzt benutzte Schriften stehen zuoberst in der Liste (0–20) | 5 |
| **Schriftvergleich:** | **Schriftkatalog nicht verwenden** oder **Schriftkatalog beim Öffnen verwenden** (noch ohne Funktion) | Schriftkatalog beim Öffnen verwenden |
| **Panose-Schriftabgleichung …** | (noch ohne Funktion) | |

> **Tipp:** Ist das Dokument mit einem CI verknüpft, das keine fremden Schriften erlaubt, zeigt die Liste unabhängig von diesen Einstellungen nur die Schriften des CI (siehe [Sperren und Regeln](17-ci-projekte.md#ci-rules)).

### Text > Rechtschreibprüfung {#opt-text-spelling}

Wie TANGENTA Rechtschreibfehler anzeigt und vorschlägt.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Automatische Rechtschreibprüfung durchführen** | unterstreicht beim Bearbeiten unbekannte Wörter rot | ein |
| **Sichtbarkeit von Fehlern:** | **Fehler in allen Textrahmen anzeigen**: auch in den übrigen Texten; **Fehler nur im ausgewählten Textrahmen anzeigen**: nur im Text, den Sie gerade bearbeiten | Fehler nur im ausgewählten Textrahmen anzeigen |
| **Anzeigen (Vorschläge für Schreibweise):** | Höchstzahl der Vorschläge im Kontextmenü und im Dialog Rechtschreibprüfung (1–50) | 10 |
| **Korrekturen der Blitzkorrektur hinzufügen** | wählen Sie im Kontextmenü einen Vorschlag, kommt die Korrektur als Eintrag `falsch=richtig` in den **Ersatztext:** der Blitzkorrektur | aus |
| **Ignorierte Fehler anzeigen** | Wörter, die Sie mit **Alle ignorieren** übergangen haben, bleiben grau unterstrichen | ein |

Das Wörterbuch richtet sich nach der Sprache unter [Text > Blitzkorrektur](#opt-text-quickcorrect). Ein Rechtsklick auf ein rot unterstrichenes Wort zeigt Vorschläge; **Text > Rechtschreibprüfung …** (`Strg+F12`) prüft das ganze Dokument. Mehr dazu: [Rechtschreibung prüfen](06-text.md#dlg-spell).

### Text > Blitzkorrektur {#opt-text-quickcorrect}

Die Blitzkorrektur verbessert Text, während Sie tippen.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Ersten Buchstaben von Sätzen grossschreiben** | macht den ersten Buchstaben nach einem Satzende gross | aus |
| **Zwei aufeinander folgende Anfangsgrossbuchstaben korrigieren** | «TAngenta» wird zu «Tangenta» | ein |
| **Tagesnamen grossschreiben** | Wochentage beginnen gross | ein |
| **Automatisch Hyperlink setzen** | macht Webadressen (`www.…`, `https://…`) und Mailadressen beim Tippen zu [Links](04-objekte.md#links), sobald ein Leerzeichen oder Absatzende folgt | ein |
| **Sprache:** | **Deutsch (Schweiz)**, **Deutsch (Deutschland)**, **Englisch** oder **Französisch**; bestimmt auch das Wörterbuch der Rechtschreibprüfung | Deutsch (Schweiz) |
| **Gerade in typografische Anführungszeichen ändern** | ersetzt beim Tippen gerade Anführungszeichen durch die Zeichen aus den vier Feldern darunter | ein |
| **Nach Zahlen gerade Anführungszeichen verwenden** | lässt Anführungszeichen direkt nach Ziffern gerade (Zoll- und Minutenzeichen) | ein |
| **Einfache: Öffnen** | Zeichen für das öffnende einfache Anführungszeichen | ‹ |
| **Einfache: Schliessen** | Zeichen für das schliessende einfache Anführungszeichen | › |
| **Doppelte: Öffnen** | Zeichen für das öffnende doppelte Anführungszeichen | « |
| **Doppelte: Schliessen** | Zeichen für das schliessende doppelte Anführungszeichen | » |
| **Text bei der Eingabe ersetzen** | ersetzt beim Tippen Kürzel nach der Liste **Ersatztext:** | ein |
| **Ersatztext:** | Einträge der Form `alt=neu`, getrennt durch Strichpunkt oder neue Zeile, z. B. `zb=z. B.;mfg=Mit freundlichen Grüssen` | leer |

Mehr dazu: Blitzkorrektur im Kapitel [Text](06-text.md).

### Hilfsmittelpalette > Bemassung {#opt-tool-dimension}

Vorgaben für die Masszahl neuer Bemassungen.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Stil:** | **Dezimal** oder **Bruch** | Dezimal |
| **Präzision:** | Nachkommastellen der Masszahl: `0`, `0.0`, `0.00` oder `0.000` | 0.00 |
| **Einheiten:** | Einheit der Masszahl: mm, cm, m, in, pt, px, pc, km oder ft | mm |
| **Präfix:** | Text vor der Masszahl | leer |
| **Suffix:** | Text nach der Masszahl | leer |

Schrift und Kontur der Bemassung kommen aus den Vorgaben für Grafiktext und für Umrisse. Der Zeichnungsmassstab unter **Dokument > Lineale** gilt auch für die Masszahl. Mehr dazu: [Bemassung](03-werkzeuge.md#tool-dimension), [Lineale](11-seiten-ebenen.md#rulers).

### Hilfsmittelpalette > Formerkennung {#opt-tool-shape-recognition}

Einstellung für das Smart-Zeichnen (`Umschalt+S`).

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Verzögerung:** | Regler 0,10–10,00 Sekunden: so lange können Sie nach dem Loslassen weiterzeichnen, bevor die Form erkannt wird | 1,00 Sekunde |

Mehr dazu: Smart-Zeichnen unter [Kurven zeichnen](03-werkzeuge.md#tool-curve).

### Hilfsmittelpalette > Freihand/Bezier {#opt-tool-freehand}

Wie aus einem Freihandstrich eine Kurve wird. Die Pixelwerte sind Bildschirmpixel.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Freihandglättung:** | Regler 0–100: wie stark der Strich geglättet wird; mehr Glättung ergibt weniger Knoten | 50 |
| **Eckengrenzwert:** | ab welchem Knick eine Ecke bleibt (1–10 Pixel); kleinere Werte ergeben mehr Ecken | 5 Pixel |
| **Geradengrenzwert:** | wie weit die Kurve vom gezeichneten Strich abweichen darf (1–10 Pixel) | 5 Pixel |
| **Autom. verbinden:** | endet ein Strich so nahe an seinem Anfang oder, beim Fortsetzen einer Kurve, an deren anderem Ende, wird die Kurve geschlossen (0–20 Pixel) | 5 Pixel |

Mehr dazu: [Kurven zeichnen](03-werkzeuge.md#tool-curve).

### Hilfsmittelpalette > Hilfsmittel 'Auswahl' {#opt-tool-pick}

Verhalten des Auswahlwerkzeugs.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Fadenkreuz** | zeigt an der Mausposition ein gepunktetes Fadenkreuz über die ganze Zeichenfläche | aus |
| **Alle Objekte als gefüllt betrachten** | ein Klick ins Innere wählt auch Objekte ohne Füllung aus | ein |
| **Verschieben und ändern** (Gruppe) | | |
| **Komplexe Objekte neu zeichnen** | beim Ziehen erscheint nach der **Verzögerung:** das Objekt selbst an der neuen Stelle; vorher und ohne diese Option nur ein blauer Umriss | ein |
| **Verzögerung:** | Wartezeit dafür (0–10 Sekunden) | 0,5 Sekunden |
| **Strg- und Umschalttaste** (Gruppe) | | |
| **Klassisch: Strg = Beschränkung, Umschalt = von der Mitte aus ändern** | `Strg` beschränkt (nur waagrecht oder senkrecht verschieben, Winkel in Schritten der [Winkelschrittweite](#opt-ws-edit)), `Umschalt` ändert von der Mitte aus; `Strg`+Klick wählt ein Objekt innerhalb einer Gruppe | gewählt |
| **Windows-Standard: Strg = Original duplizieren/beibehalten, Umschalt = Beschränkung** | `Strg` beim Loslassen legt eine Kopie ab und lässt das Original stehen, `Umschalt` beschränkt, `Alt` ändert von der Mitte aus | |

Mehr dazu: [Auswahl](03-werkzeuge.md#tool-pick).

### Hilfsmittelpalette > Hilfsmittel 'Ellipse' {#opt-tool-ellipse}

Vorgaben für neue Ellipsen. Dieselben Werte stellt die Eigenschaftsleiste beim Werkzeug Ellipse ein.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Ellipse** / **Kreissektor** / **Bogen** | Art der neuen Ellipse: geschlossene Ellipse, Kreissektor oder offener Bogen | Ellipse |
| **Startwinkel:** | Anfang von Kreissektor und Bogen (−360 bis 360 Grad) | 0,0 Grad |
| **Endwinkel:** | Ende von Kreissektor und Bogen (−360 bis 360 Grad) | 270,0 Grad |
| **Linksläufig** / **Rechtsläufig** | Richtung vom Start- zum Endwinkel | Linksläufig |

Mehr dazu: [Ellipse](03-werkzeuge.md#tool-ellipse).

### Hilfsmittelpalette > Hilfsmittel 'Radierer' {#opt-tool-eraser}

Vorgaben für das Werkzeug Radierer.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Dicke:** | Breite der Radiererspitze (0,01–100 mm) | 1,00 mm |
| **Knoten der resultierenden Objekte automatisch reduzieren** | die Ränder der radierten Objekte bekommen weniger Knoten; ausgeschaltet folgen sie der Spur genauer | ein |

Mehr dazu: [Beschneiden, Messer, Radierer](03-werkzeuge.md#tool-crop).

### Hilfsmittelpalette > Hilfsmittel 'Rechteck' {#opt-tool-rectangle}

Vorgaben für neue Rechtecke.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Eckentyp:** | **Abgerundet**, **Gewellt** oder **Abgeschrägt** | Abgerundet |
| **Rechteck-Ecken:** | Eckenradius für alle vier Ecken (0–1000 mm) | 0,0 mm |
| **Ecken skalieren** | ändern Sie die Grösse eines Rechtecks, wachsen oder schrumpfen die Ecken mit; ausgeschaltet behalten sie ihren Radius. Gilt für alle Rechtecke. | ein |

Mehr dazu: [Rechteck](03-werkzeuge.md#tool-rectangle).

### Hilfsmittelpalette > Hilfsmittel 'Tabelle' {#opt-tool-table}

Vorgaben für neue Tabellen und die Tabulatortaste in Tabellen.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Zeilen:** | Zeilen einer neuen Tabelle (1–99) | 3 |
| **Spalten:** | Spalten einer neuen Tabelle (1–99) | 4 |
| **Beim Bearbeiten einer Tabelle kann man mithilfe der Tabulatortaste:** | **Tabulatorzeichen in den Text einfügen** oder **Zur nächsten Zelle springen** | Zur nächsten Zelle springen |
| **Tabulatorreihenfolge:** | **Von links nach rechts, von oben nach unten** oder **Von rechts nach links, von oben nach unten** | Von links nach rechts, von oben nach unten |

Mehr dazu: [Tabelle](03-werkzeuge.md#tool-table).

### Hilfsmittelpalette > Hilfsmittel 'Verbindung' {#opt-tool-connector}

Vorgaben für Verbindungslinien.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Geometrische Ankerpunkte als Ausrichtungspunkte verwenden** | die Enden einer Verbindungslinie rasten nicht nur an Ecken, Seitenmitten und Mitte eines Objekts ein, sondern auch an seinen Knoten | ein |
| **Abstand der Linien zu Objekten:** | Abstand der Linie zu den verbundenen Objekten bei neuen Verbindungen (0–100 mm); einzeln änderbar in der Eigenschaftsleiste | 8,0 mm |

Mehr dazu: [Verbindung](03-werkzeuge.md#tool-connector).

### Hilfsmittelpalette > Maschenfüllung {#opt-tool-mesh}

Vorgabe für das Netz, das entsteht, wenn Sie mit dem Werkzeug Maschenfüllung in ein Objekt klicken.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Spaltenanzahl:** | Spalten des Netzes (1–50) | 2 |
| **Anzahl Reihen:** | Reihen des Netzes (1–50) | 2 |

Mehr dazu: [Maschenfüllung](03-werkzeuge.md#tool-mesh).

### Hilfsmittelpalette > Messer {#opt-tool-knife}

Was mit den Teilen geschieht, die das Messer abschneidet.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Als ein Objekt belassen** | die beiden Teile bleiben ein Objekt (eine Kurve); ausgeschaltet entstehen zwei Objekte | aus |
| **Objekt automatisch schliessen** | die Teile werden geschlossene Flächen; ausgeschaltet bleiben sie offene Kurven ohne Schnittkante | ein |

Mehr dazu: [Beschneiden, Messer, Radierer](03-werkzeuge.md#tool-crop).

### Hilfsmittelpalette > Millimeterpapier {#opt-tool-graph-paper}

Vorgabe für das Werkzeug Millimeterpapier; es legt eine Gruppe aus gleich grossen Rechtecken an.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Zellenanzahl (Breite):** | Zellen nebeneinander (1–99) | 4 |
| **Zellenanzahl (Höhe):** | Zellen untereinander (1–99) | 3 |

Mehr dazu: [Polygon, Stern, Spirale, Millimeterpapier](03-werkzeuge.md#tool-polygon).

### Hilfsmittelpalette > Spirale {#opt-tool-spiral}

Vorgaben für neue Spiralen; die Eigenschaftsleiste stellt dieselben Werte ein.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Symmetrisch** / **Logarithmisch** | **Symmetrisch**: gleich weite Windungen; **Logarithmisch**: die Windungen werden nach aussen weiter | Symmetrisch |
| **Anzahl der Umdrehungen:** | Windungen der Spirale (1–100) | 4 |
| **Ausdehnung:** | Regler 1–100, nur für logarithmische Spiralen: je höher, desto schneller werden die Windungen weiter | 100 |

Mehr dazu: [Polygon, Stern, Spirale, Millimeterpapier](03-werkzeuge.md#tool-polygon).

### Hilfsmittelpalette > Winkelmasse {#opt-tool-angular-dimension}

Vorgaben für die Masszahl neuer Winkelbemassungen.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Präzision:** | Nachkommastellen: `0`, `0.0`, `0.00` oder `0.000` | 0.00 |
| **Einheiten:** | **°** (Grad), **Radiant** oder **Gon** | ° |
| **Präfix:** | Text vor der Masszahl | leer |
| **Suffix:** | Text nach der Masszahl | leer |

Schrift und Kontur kommen wie bei der [Bemassung](#opt-tool-dimension) aus den Vorgaben für Grafiktext und Umrisse. Mehr dazu: [Bemassung](03-werkzeuge.md#tool-dimension).

### Hilfsmittelpalette > Zoom/Schwenken {#opt-tool-zoom}

Rechte Maustaste, Zoomstufe 100 % und Mausrad.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Rechte Maustaste für Zoom:** | Rechtsklick mit dem Werkzeug Zoom: **Verkleinern** (halbe Vergrösserung) oder **Kontextmenü** | Verkleinern |
| **Rechte Maustaste für das Hilfsmittel 'Schwenken':** | dasselbe für das Werkzeug Schwenken: **Verkleinern** oder **Kontextmenü** | Verkleinern |
| **Zoom relativ zu 1:1** | 100 % zeigt die Seite in wirklicher Grösse, berechnet aus der Pixeldichte des Bildschirms; ausgeschaltet entsprechen 100 % einer Auflösung von 96 dpi | ein |
| **Beim Zoomen mit dem Mausrad Maus zentrieren** | nach jedem Zoomschritt mit dem Mausrad rückt die Stelle unter der Maus in die Fenstermitte | aus |
| **Lineale kalibrieren …** | öffnet einen Dialog mit einem Lineal von 0 bis 10 cm. Halten Sie ein echtes Lineal an den Bildschirm und stellen Sie die Grösse (10–400 %) so ein, dass die Zentimeter übereinstimmen. Der Wert gilt nach **OK** in beiden Dialogen für alle Dokumente. | 100 % |

Mehr dazu: [Lineale kalibrieren](11-seiten-ebenen.md#rulers), [Zoom und Schwenken](03-werkzeuge.md#tool-zoom).

### Anpassung > Farbpalette {#opt-palette}

Vorgesehen für die Darstellung der Farbpalette. Die ganze Seite ist ausgegraut.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Dokumentpalette automatisch aktualisieren** | (noch ohne Funktion) | ein |
| **Höchstzahl der Palettenzeilen im angedockten Zustand:** | (noch ohne Funktion) | 1 |
| **Breite Ränder** | (noch ohne Funktion) | aus |
| **Grosse Muster** | (noch ohne Funktion) | aus |
| **Farbkästchen für 'Keine Farbe' anzeigen** | (noch ohne Funktion) | ein |
| **Rechte Maustaste:** | **Kontextmenü** oder **Umrissfarbe einstellen** (noch ohne Funktion) | Umrissfarbe einstellen |

### Anpassung > Anwendung {#opt-application}

Vorgesehen für eine transparente Oberfläche. Die ganze Seite ist ausgegraut.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Benutzeroberfläche transparent machen** | (noch ohne Funktion) | aus |
| **Befehlsleisten** | (noch ohne Funktion) | aus |
| **Andockfenster** | (noch ohne Funktion) | aus |
| **Benutzeroberfläche mit Farbinformationen** | (noch ohne Funktion) | aus |
| **Grad der Transparenz:** | (noch ohne Funktion) | 0 % |

**Weitere Seiten des Arbeitsbereichs** sind in anderen Kapiteln ausführlich beschrieben:

- **Anpassung > Befehlsleisten**: [Eigene Symbolleisten](13-anpassen.md#dlg-customize-toolbars)
- **Anpassung > Befehle**: [Tastenkürzel ändern](13-anpassen.md#dlg-shortcuts)

## Dokument

Diese Einstellungen gehören zum aktuellen Dokument und werden mit ihm gespeichert; ein anderes Dokument hat seine eigenen Werte.

### Allgemein {#opt-doc-general}

Grundeinstellungen, Ansichtsmodus und Duplikatsabstand des Dokuments.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Grundeinstellungen** (Gruppe) | | |
| **Offene Kurven füllen** | auch offene Kurven zeigen ihre Füllung; ausgeschaltet füllt TANGENTA nur die geschlossenen Teile einer Kurve | aus |
| **Automatisch alle Bitmaps für Bitmap-Effekte umwandeln** | (noch ohne Funktion) | ein |
| **Ansichtsmodus:** | **Entwurf**, **Erweitert**, **Einfacher Umriss**, **Umriss**, **Normal** oder **Pixel**, wie die Ansichtsarten im Menü **Ansicht**; Drucken und Exportieren geschehen immer in voller Qualität | Erweitert |
| **Duplikatsabstand** (Gruppe) | | |
| **Horizontal:** / **Vertikal:** | Versatz von Duplikaten und Klonen gegenüber dem Original (−1000 bis 1000 mm); derselbe Wert wie in der Eigenschaftsleiste, wenn nichts ausgewählt ist | 5,00 mm / 5,00 mm |
| **Farben** (Gruppe) | | |
| **Standard-Farbmodus:** | **RGB** oder **CMYK** (noch ohne Funktion) | RGB |

TANGENTA arbeitet in RGB; Farbbilder werden intern mit 16 Bit je Kanal gerechnet. Mehr zu den Ansichtsarten im Kapitel [Die Oberfläche](02-oberflaeche.md).

### Seitengrösse {#opt-doc-page-size}

Grösse, Ausrichtung, Auflösung und Randanschnitt der Seiten.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Grösse und Ausrichtung** (Gruppe) | | |
| **Grösse:** | **Benutzerdefiniert**, **A3**, **A4**, **A5**, **A6**, **Letter** oder **Legal**; ein Format setzt Breite und Höhe und behält dabei Hoch- oder Querformat bei | Format der aktuellen Seite |
| **Breite:** / **Höhe:** | Masse der Seite (1–10000 mm); passen sie zu keinem Format, steht **Grösse:** auf **Benutzerdefiniert** | Masse der aktuellen Seite |
| **Hochformat** / **Querformat** | tauscht Breite und Höhe, wenn nötig | |
| **Grösse nur auf aktuelle Seite anwenden** | die neue Grösse gilt nur für die aktuelle Seite; ohne Häkchen für alle Seiten | aus |
| **Seitenrand anzeigen** | zeichnet am Bildschirm einen Rahmen um die Seite | ein |
| **Seitenrahmen hinzufügen** | legt sofort (nicht erst mit **OK**) ein Rechteck an, das genau so gross ist wie die aktuelle Seite und auf ihr liegt | |
| **Auflösung** (Gruppe) | | |
| **Wiedergabeauflösung:** | Auflösung für Bitmap-Export und Rohbilder ohne eigene Auflösung (72–2400 DPI); auch die Vorgabe für **In Bitmap konvertieren** | 300 DPI |
| **Randanschnitt** (Gruppe) | | |
| **Randanschnitt:** | Breite des Anschnitts rund um die Seite (0–100 mm); gilt für die Anzeige darunter und für die Hilfslinien-Voreinstellung **Randanschnittbereich** | 0,0 mm |
| **Randanschnittbereich anzeigen** | zeigt den Anschnitt am Bildschirm als gestrichelte rote Linie um die Seite | aus |

Mehr dazu: [Seiten](11-seiten-ebenen.md#pages), [Druckfertiges PDF für die Druckerei](18-ablaeufe.md#workflow-print-pdf).

### Layout {#opt-doc-layout}

Wie die Seiten auf die Bogen kommen, wie Doppelseiten erscheinen und wie die Mehrseitenansicht die Seiten anordnet.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Layout:** | **Ganze Seite** (eine Seite pro Blatt), **Buch** und **Heft** (2 Seiten nebeneinander), **Klappkarte** (2 untereinander), **Faltkarte horizontal** und **Faltkarte vertikal** (je 4), **Parallelfalz** (3 nebeneinander). Darunter stehen Breite und Höhe einer Seite und wie viele Seiten auf ein Blatt kommen, daneben eine Vorschau des Bogens. Mit **OK** wird jede Seite so gross wie ein Feld des Bogens; beim Drucken verteilt TANGENTA die Seiten auf die Bogen. | Ganze Seite |
| **Doppelseiten anzeigen** | zeigt neben der aktuellen Seite ihre Partnerseite, nur am Bildschirm; ein Klick auf die zweite Seite macht sie zur aktuellen | aus |
| **Buch: Objekte über den Bund auf beiden Seiten ausgeben** | Objekte, die über den Bund reichen, erscheinen auch auf der Nachbarseite, im PDF und im Druck | aus |
| **Beginnen bei:** | Aufteilung der Doppelseiten: **Rechte Seite** – Seite 1 steht allein rechts, danach folgen 2 und 3, 4 und 5 …; **Linke Seite** – 1 und 2, 3 und 4 … | Rechte Seite |
| **Mehrseitenansicht** (Gruppe) | | |
| **Alle Seiten gleichzeitig anzeigen** | schaltet die Mehrseitenansicht ein, wie **Ansicht > Mehrseitenansicht** | aus |
| **Anordnung:** | **Raster**, **Waagrecht** oder **Senkrecht** | Raster |
| **Spalten:** | Seiten je Zeile beim Raster (1–50) | 4 |
| **Abstand zwischen Seiten:** | Zwischenraum zwischen den Seiten (0–1000 mm) | 40,0 mm |

Mehr dazu: Mehrseitenansicht im Kapitel [Seiten, Ebenen und Hilfsmittel](11-seiten-ebenen.md), [Buchansicht](11-seiten-ebenen.md#book-view), [Drucken](12-dateien.md#dlg-print), [Heft mit Rückendrahtheftung](18-ablaeufe.md#workflow-booklet).

### Hintergrund {#opt-doc-background}

Eine Farbe oder ein Bild als Hintergrund aller Seiten.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Kein Hintergrund** / **Durchgezogen** / **Bitmaps** | Art des Hintergrunds: keiner (die Seite bleibt weiss), eine Farbe oder ein Bild | Kein Hintergrund |
| **Farbe:** | Farbe bei **Durchgezogen**; ein Klick öffnet die Farbwahl | Weiss (#ffffff) |
| **Bitmap:** | zeigt die gewählte Bilddatei, «(eingebettet)», wenn das Bild im Dokument steckt | leer |
| **Durchsuchen …** | wählt ein Bild (PNG, JPEG, TIFF, BMP, WebP) und stellt auf **Bitmaps** um | |
| **Quelle:** | **Verknüpft**: das Dokument merkt sich den Pfad der Bilddatei; **Eingebettet**: das Bild kommt mit **OK** ins Dokument und wird mit ihm gespeichert | Eingebettet |
| **Angepasste Grösse (sonst Standardgrösse, gekachelt)** | das Bild wird in der Grösse **H:** × **V:** gekachelt; ohne Häkchen in seiner Standardgrösse (nach der Auflösung der Bilddatei, ohne Angabe 96 dpi) | aus |
| **H:** / **V:** | Breite und Höhe einer Kachel (0–10000 mm) | 0,0 mm |
| **Seitenverhältnis beibehalten** | mit **Angepasste Grösse**: **V:** folgt **H:** im Seitenverhältnis der Bilddatei (V ist dann nur Anzeige), das Bild wird nicht verzerrt | ein |
| **Hintergrund drucken und exportieren** | der Hintergrund erscheint auch im Druck und beim Export; ausgeschaltet nur am Bildschirm | ein |

### Hilfslinien {#opt-doc-guides}

Die Seite **Hilfslinien** schaltet die Hilfslinien ein und aus und legt ihre Farben fest. Die Unterseiten enthalten die Listen der einzelnen Hilfslinien.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Hilfslinien anzeigen** | wie **Ansicht > Hilfslinien** | ein |
| **An Hilfslinien ausrichten** | wie **Ansicht > Ausrichten an > Hilfslinien** | aus |
| **Standardfarbe für Hilfslinien:** | Farbe der Hilfslinien | Blau (#0000ff) |
| **Standardfarbe für voreingestellte Hilfslinien:** | Farbe der Hilfslinien aus [Voreinstellungen](#opt-doc-guides-presets) | Grün (#008000) |

Mehr dazu: [Hilfslinien](11-seiten-ebenen.md#guides).

### Hilfslinien > Horizontal {#opt-doc-guides-horizontal}

Waagrechte Hilfslinien mit Zahlen anlegen, verschieben und löschen. Änderungen an der Liste gelten mit **OK**.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| Positionsfeld | Lage der Hilfslinie in mm, gemessen von der oberen Seitenkante | |
| **Nur auf dieser Seite** | die Hilfslinie gilt nur auf der aktuellen Seite, sonst auf allen Seiten; in der Liste steht dann «(nur diese Seite)» | aus |
| Liste | alle waagrechten Hilfslinien; ein Klick auf einen Eintrag übernimmt seine Werte in die Felder | |
| **Hinzufügen** | legt eine Hilfslinie mit den eingegebenen Werten an | |
| **Verschieben** | gibt der ausgewählten Hilfslinie die eingegebenen Werte | |
| **Löschen** | entfernt die ausgewählte Hilfslinie | |
| **Alle löschen** | entfernt alle waagrechten Hilfslinien | |
| **Hilfslinien anzeigen** / **An Hilfslinien ausrichten** | wie auf der Seite [Hilfslinien](#opt-doc-guides) | ein / aus |

### Hilfslinien > Vertikal {#opt-doc-guides-vertical}

Senkrechte Hilfslinien mit Zahlen anlegen, verschieben und löschen. Änderungen an der Liste gelten mit **OK**.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| Positionsfeld | Lage der Hilfslinie in mm, gemessen von der linken Seitenkante | |
| **Nur auf dieser Seite** | die Hilfslinie gilt nur auf der aktuellen Seite, sonst auf allen Seiten; in der Liste steht dann «(nur diese Seite)» | aus |
| Liste | alle senkrechten Hilfslinien; ein Klick auf einen Eintrag übernimmt seine Werte in die Felder | |
| **Hinzufügen** | legt eine Hilfslinie mit den eingegebenen Werten an | |
| **Verschieben** | gibt der ausgewählten Hilfslinie die eingegebenen Werte | |
| **Löschen** | entfernt die ausgewählte Hilfslinie | |
| **Alle löschen** | entfernt alle senkrechten Hilfslinien | |
| **Hilfslinien anzeigen** / **An Hilfslinien ausrichten** | wie auf der Seite [Hilfslinien](#opt-doc-guides) | ein / aus |

### Hilfslinien > Hilfslinien (schräg) {#opt-doc-guides-slanted}

Die Unterseite **Hilfslinien** enthält die schrägen Hilfslinien. Änderungen an der Liste gelten mit **OK**.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **X:** / **Y:** | ein Punkt, durch den die Hilfslinie läuft, in mm von der linken bzw. oberen Seitenkante | |
| **Winkel:** | Winkel der Hilfslinie (−360 bis 360 Grad, gegen den Uhrzeigersinn) | |
| **Nur auf dieser Seite** | die Hilfslinie gilt nur auf der aktuellen Seite, sonst auf allen Seiten | aus |
| Liste | alle schrägen Hilfslinien als «(x, y) Winkel°»; ein Klick auf einen Eintrag übernimmt seine Werte in die Felder | |
| **Hinzufügen**, **Verschieben**, **Löschen**, **Alle löschen** | wie bei [Horizontal](#opt-doc-guides-horizontal); **Alle löschen** entfernt alle schrägen Hilfslinien | |

Eine Hilfslinie, die waagrecht oder senkrecht liegt, erscheint in der Liste **Horizontal** bzw. **Vertikal**.

### Hilfslinien > Voreinstellungen {#opt-doc-guides-presets}

Fertige Sätze von Hilfslinien für Ränder, Spalten und Raster.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Standard-Voreinstellungen** / **Benutzerdefinierte Voreinstellungen** | ob die Sätze aus der Liste gelten oder die Werte der Gruppe **Benutzerdefiniert** | Standard-Voreinstellungen |
| Liste mit Häkchen | **Ein-Zentimeter-Ränder**: je 10 mm innerhalb der Seitenkanten; **Randanschnittbereich**: im Abstand des Randanschnitts ausserhalb der Seite (ohne Randanschnitt 3,175 mm); **Seitenränder**: auf den Seitenkanten; **Druckbarer Bereich**: 4,233 mm innerhalb der Seitenkanten; **Dreispaltiges Rundschreiben**: 12,7 mm Rand und drei Spalten mit 6,35 mm Abstand; **Grundgitter**: alle 25,4 mm in beide Richtungen; **Ausgangspunkt für Gitter (obere linke Ecke)**: eine senkrechte und eine waagrechte Hilfslinie durch die obere linke Ecke der Seite. Bei **Benutzerdefinierte Voreinstellungen** zählt nur das Häkchen **Grundgitter**. | alle aus |
| **Benutzerdefiniert** (Gruppe) | gilt bei **Benutzerdefinierte Voreinstellungen** | |
| **Ränder:** | Hilfslinien in diesem Abstand innerhalb der Seitenkanten (0 = keine) | 12,70 mm |
| **Spalten:** | teilt den Bereich zwischen den Rändern in so viele Spalten (1–50) | 3 |
| **Spaltenabstand:** | Abstand zwischen den Spalten | 5,00 mm |
| **Raster waagrecht (mit 'Grundgitter'):** | nur wenn **Grundgitter** angekreuzt ist: Abstand der senkrechten Rasterlinien | 25,40 mm |
| **Raster senkrecht:** | ebenfalls nur mit **Grundgitter**: Abstand der waagrechten Rasterlinien | 25,40 mm |
| **Voreinstellung zuweisen** | fügt die Hilfslinien der gewählten Voreinstellung mit den Werten dieser Seite in die Listen ein; angelegt werden sie mit **OK**, **Abbrechen** verwirft sie | |

### Speichern {#opt-doc-save}

Vorgesehen für die Optimierung der gespeicherten Datei. Alle Felder sind ausgegraut.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Präsentationsaustausch speichern (CMX)** | (noch ohne Funktion) | aus |
| **Dateioptimierung:** | | |
| **Bitmap-Komprimierung verwenden** | (noch ohne Funktion) | ein |
| **Grafikobjekt-Komprimierung verwenden** | (noch ohne Funktion) | ein |
| **Füllmuster:** | **Füllmuster mit Datei speichern** oder **Füllmuster beim Öffnen der Datei neu aufbauen** (noch ohne Funktion) | Füllmuster mit Datei speichern |
| **Überblendungen und Extrusionen:** | **Mit der Datei speichern** oder **Beim Öffnen der Datei neu aufbauen** (noch ohne Funktion) | Beim Öffnen der Datei neu aufbauen |

TANGENTA-Dateien (`.vek`) sind ZIP-Archive; Bilder werden darin unverändert abgelegt.

### HTML exportieren {#opt-doc-html}

Vorgesehen für **Datei > Im Web veröffentlichen: HTML …**. Alle Felder sind ausgegraut.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Positionstoleranz:** | (noch ohne Funktion) | 0 |
| **Weisser Leerraum im Bild:** | (noch ohne Funktion) | 100 |
| **Weissen Leerraum positionieren:** | (noch ohne Funktion) | 4 |
| **Imagemap: Client** | (noch ohne Funktion) | ein |
| **Imagemap: Server** | (noch ohne Funktion) | aus |
| **NCSA** / **CERN** | (noch ohne Funktion) | NCSA |

**Weitere Seiten des Bereichs Dokument** sind in anderen Kapiteln ausführlich beschrieben:

- **Etikett**: [Etiketten](12-dateien.md#labels)
- **Gitter**: [Gitter](11-seiten-ebenen.md#grid)
- **Lineale**: [Lineale](11-seiten-ebenen.md#rulers)

## Global

Einstellungen für das ganze Programm. Sie werden für Ihren Benutzer gespeichert.

### Drucken {#opt-print}

Vorgaben für **Datei > Drucken …** und **Datei > Druckvorschau …**.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Standarddruckstil:** | zurzeit nur ein Eintrag: **TANGENTA-Standard** | TANGENTA-Standard |
| **Standardmässig nur aktuelle Seite drucken** | der Druckdialog wählt von Anfang an die aktuelle Seite, die Druckvorschau zeigt nur die aktuelle Seite | aus |

Etiketten (**Dokument > Etikett**) und Layouts wie **Buch** werden beim Drucken auf die Bogen verteilt. Mehr dazu: [Drucken](12-dateien.md#dlg-print), [Auf dem eigenen Drucker drucken](18-ablaeufe.md#workflow-print).

### Drucken > Treiberkompatibilität {#opt-print-driver}

Wie der Bogen auf das Papier des Druckers kommt.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Gesamten Text als Grafik** | (noch ohne Funktion) | aus |
| **Software-Schneidung für Füllungen verwenden** | (noch ohne Funktion) | aus |
| **Bitmaps in 64-KB-Stücken ausgeben** | (noch ohne Funktion) | aus |
| **Bézier-Kurven und Strecken an Treiber senden** | (noch ohne Funktion) | aus |
| **Streifen an Treiber senden** | (noch ohne Funktion) | aus |
| **Drucker kann Dokumentseitengrössen anpassen** | TANGENTA stellt das Papier des Druckers auf die Grösse des Bogens ein; ausgeschaltet setzt es den Bogen mittig auf das eingestellte Papier und verkleinert ihn, wenn nötig | aus |

Text wird immer als Kurven gedruckt; die übrigen Schalter betreffen alte Windows-Druckertreiber und haben in TANGENTA keine Wirkung.

### Bitmap Effects {#opt-bitmap-effects}

Vorgaben für die Vorschaudialoge unter **Effekte > Anpassen** und **Effekte > Korrektur**.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Vorschaumethode beim Öffnen:** | womit die Vorschau beginnt: **Vollbild** und **Nur Ergebnis** zeigen das Ergebnis, **Vorher/Nachher** links das Original und rechts das Ergebnis, **Zuletzt benutzt** die Ansicht, die Sie zuletzt in einem dieser Dialoge gewählt haben | Zuletzt benutzt |
| **In den Eingabefeldern zuletzt verwendete Werte anzeigen** | die Regler eines Dialogs beginnen mit den Werten, die Sie dort zuletzt mit **OK** angewendet haben | aus |

In jedem Dialog lässt sich die Vorschau unter dem Bild umschalten. Mehr dazu: Abschnitt «Vorschaudialoge» im Kapitel [Bitmaps](08-bitmaps.md).

### Filter {#opt-filters}

Übersicht der Formate, die TANGENTA importieren kann.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Zurücksetzen** | (noch ohne Funktion) | |

Importieren kann TANGENTA alle Bildformate von Qt (PNG, JPEG, TIFF 16 Bit, WebP, GIF, BMP …) und Kamera-Rohdaten (NEF, CR2, CR3, ARW, DNG, RAF, ORF …). Mehr dazu: [Dateiformate](12-dateien.md#formats).

### Filter > Verknüpfen {#opt-associate}

Welche Dateitypen unter Windows mit TANGENTA verknüpft sind.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| Liste mit Häkchen: **VEK (TANGENTA)**, **SVG (Scalable Vector Graphics)**, **NEF (Nikon-Rohdaten)**, **PNG** | Ändern Sie die Häkchen, trägt TANGENTA die Dateitypen mit **OK** neu ein. VEK-Dateien öffnen sich danach per Doppelklick in TANGENTA; die übrigen Typen erscheinen im Explorer unter «Öffnen mit», ohne das bisherige Standardprogramm zu ersetzen. | nur VEK |

Unter macOS und Linux ist die Liste ausgegraut: Dort ordnet das Programmpaket bzw. die Desktop-Datei (`tangenta.desktop`) die Dateitypen zu; unter macOS wählt der Finder andere Programme unter **Informationen > Öffnen mit**.

### Farbe {#opt-color}

Vorgesehen für Schmuckfarben. Alle Felder sind ausgegraut.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Standard-Schmuckfarbenpalette:** | (noch ohne Funktion) | Keine (nur RGB) |
| **PANTONE-Farben:** | (noch ohne Funktion) | Keine |
| **Dialogfeld 'Farbpalette auswählen' anzeigen** | (noch ohne Funktion) | ein |

### Bildersuche {#opt-image-search}

API-Schlüssel für die Archive der Bildersuche. Wikimedia Commons, Openverse und Icons8 (kleine PNG) funktionieren ohne Schlüssel. Ein leeres Feld bedeutet: Das Archiv wird nicht gefragt. Die Schlüssel bleiben lokal in den Einstellungen Ihres Benutzers und sind auch beim Tippen verdeckt; die Kurzinfo eines Felds sagt, woher der Schlüssel kommt.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Icons8:** | Schlüssel von developers.icons8.com; damit gibt es Symbole als SVG statt nur kleiner PNG | leer |
| **Magnific / Flaticon:** | Schlüssel von magnific.com/developers/dashboard; Flaticon nimmt denselben Schlüssel. Magnific rechnet die Schnittstelle getrennt vom Abonnement ab. | leer |
| **Pixabay:** | Schlüssel aus dem Pixabay-Konto unter «Dokumentation → API» | leer |
| **Unsplash:** | «Access Key» einer Anwendung aus unsplash.com/oauth/applications | leer |
| **Pexels:** | Schlüssel von pexels.com/api | leer |
| **Adobe Stock:** | Schlüssel aus der Adobe Developer Console; nur Vorschauen mit Wasserzeichen | leer |
| **Getty Images:** | Schlüssel von developers.gettyimages.com; nur Vorschauen mit Wasserzeichen | leer |
| **iStock:** | eigener Schlüssel, Schnittstelle wie Getty; nur Vorschauen mit Wasserzeichen | leer |
| **Test** (neben jedem Feld) | prüft den Schlüssel im Feld, auch wenn er noch nicht gespeichert ist, mit einer kleinen Probesuche, ohne etwas herunterzuladen; das Ergebnis steht darunter mit ✔ oder ✘ | |

Mehr dazu: [Bildersuche](10-bildersuche.md#dlg-image-search).

### 3D {#opt-3d}

Womit der Raytracer 3D-Objekte rechnet.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Rechenweg:** | **Automatisch** nimmt den schnellsten Weg, der auf diesem Rechner läuft; fest wählbar sind **CUDA** (NVIDIA), **Vulkan**, **Direct3D 11**, **OpenGL**, **Metal** und **CPU**. Die CPU geht immer und rechnet dasselbe Bild, nur langsamer. | Automatisch |
| **Grafikkarten prüfen** | zeigt darunter, welche Rechenwege TANGENTA auf diesem Rechner findet | |

Mehr dazu: [Echtes 3D](07-effekte.md#docker-3d).

### Websuche {#opt-web-search}

Womit der KI-Assistent im Web sucht.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Suchdienst:** | **SearXNG (eigener Server)**, eine freie Metasuchmaschine auf einem eigenen Server, oder **Brave Search API**, ein Dienst mit eigenem Schlüssel | SearXNG (eigener Server) |
| **SearXNG-Adresse:** | Adresse Ihres SearXNG-Servers; in dessen `settings.yml` muss unter `search > formats` der Eintrag `json` stehen | `http://127.0.0.1:8888` |
| **SearXNG-Schlüssel (falls verlangt):** | nur nötig, wenn Ihr Server einen verlangt; verdeckt | leer |
| **Brave-Schlüssel:** | Schlüssel von api-dashboard.search.brave.com (mit kostenlosem Kontingent); verdeckt | leer |
| **Test** | prüft den gewählten Suchdienst mit den Werten im Dialog, auch wenn sie noch nicht gespeichert sind; das Ergebnis steht darunter mit ✔ oder ✘ | |

Mehr dazu: [KI-Assistent](09-ki.md#docker-ai).

**Weitere Seiten des Bereichs Global** sind in anderen Kapiteln ausführlich beschrieben:

- **Vorlagen**: [Vorlagenordner](12-dateien.md#template-folders)
- **QR-Rechnung**: [QR-Rechnung](13-anpassen.md#dlg-options-qrbill)
- **KI**: [KI-Zugänge](09-ki.md#dlg-ai-accounts)
- **MCP**: [MCP-Schnittstelle für externe Programme](09-ki.md#dlg-mcp)
