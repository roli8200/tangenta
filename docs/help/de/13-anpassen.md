# Anpassen

TANGENTA lässt sich an Ihre Arbeitsweise anpassen: Einstellungen im Dialog Optionen, eigene Symbolleisten, eigene Tastenkürzel, die Sprache der Oberfläche, ein helles oder dunkles Farbschema und die Grösse von Symbolen und Leisten.

## Der Dialog Optionen {#dlg-options}

Jede Seite des Dialogs mit allen Feldern beschreibt das Kapitel [Optionen im Einzelnen](20-optionen.md); `F1` und **?** springen dorthin.

Öffnen Sie **Extras > Optionen …** (`Strg+J`). Links steht ein Baum mit den Seiten, rechts die gewählte Seite mit blauem Titel. Unten stehen die Schaltflächen OK, Abbrechen und Hilfe.

- **OK** übernimmt alle Änderungen, **Abbrechen** verwirft sie.
- Ausgegraute Felder gehören zu Funktionen, die TANGENTA noch nicht hat. Ihr Tooltip lautet «Folgt in einer späteren Version von TANGENTA».
- Viele Stellen im Programm öffnen die Optionen direkt auf der passenden Seite, zum Beispiel **Ansicht > Ausrichten an > Einstellungen …**, ein Doppelklick auf die Ecke zwischen den Linealen oder die Schaltfläche ⚙ im KI-Fenster.

<!-- Bild: Dialog Optionen mit aufgeklapptem Baum, Seite Arbeitsbereich > Allgemein -->

Der Baum hat drei Hauptbereiche.

### Arbeitsbereich

Einstellungen, die für Ihre Arbeit mit TANGENTA gelten, unabhängig vom Dokument.

| Seite | Inhalt |
|---|---|
| Allgemein | Verhalten beim Start, Dialogfeld 'Neue Dokumente', Anzahl der Rückgängig-Schritte, Sprache (Language), Farbschema (hell oder dunkel), Dialogfelder zentrieren, Suche nach neuen Versionen beim Start |
| Anzeige | Kurzinfos, Ganzseitenvorschau mit Seitenrand, Standardaktion für Mausrädchen (Zoom oder Bildlauf) |
| Bearbeiten | Winkelschrittweite (Vorgabe 15 Grad), Bitmaps per Doppelklick bearbeiten, Verhalten neuer SuperClip-Rahmen |
| An Objekten ausrichten | Einrasten ein und aus (`Alt+Z`), Ausrichtungsradius, Markierungen, Bildschirmtipp, An Seite ausrichten, Einrastmodi Knoten, Rand und Mitte |
| Dynamische Hilfslinien | ein und aus (`Alt+Umschalt+D`), Ausrichtungsmarken, Abstand, Winkelliste |
| Ausrichtungshilfslinien | ein und aus (`Alt+Umschalt+A`), Farbe, Gruppen oder einzelne Objekte, Ränder |
| Warnungen | Liste der Warnmeldungen |
| Skripte | Skriptordner und Zeitgrenze für Skripte (siehe [Skripte](14-skripte.md)) |
| Speichern | automatische Sicherung und Intervall, Ordner für Sicherungen, Sicherungskopie beim Speichern |
| SuperTrace | Bildtyp der Blitzvektorisierung, Leistung oder Qualität, Farben mischen (siehe [Bitmaps](08-bitmaps.md#dlg-trace)) |
| Plugins | vorgesehen für Plugin-Ordner |
| Text | Mengentextrahmen, Schriften, Rechtschreibprüfung, Blitzkorrektur (siehe [Text](06-text.md)) |
| Hilfsmittelpalette | Einstellungen der Werkzeuge: Bemassung, Formerkennung, Freihand/Bezier, Hilfsmittel 'Auswahl', 'Ellipse', 'Radierer', 'Rechteck', 'Tabelle', 'Verbindung', Maschenfüllung, Messer, Millimeterpapier, Spirale, Winkelmasse, Zoom/Schwenken |
| Anpassung | Befehlsleisten, Befehle (Tastenkürzel), Farbpalette, Anwendung |

> **Tipp:** Unter **Hilfsmittelpalette > Hilfsmittel 'Auswahl'** wählen Sie, wie `Strg` und `Umschalt` beim Ziehen wirken: «Klassisch» (Strg = Beschränkung, Umschalt = von der Mitte aus) oder «Windows-Standard» (Strg = Original duplizieren, Umschalt = Beschränkung).

### Dokument

Einstellungen, die zum aktuellen Dokument gehören.

| Seite | Inhalt |
|---|---|
| Allgemein | Offene Kurven füllen, Ansichtsmodus, Duplikatsabstand |
| Seitengrösse | Grösse und Ausrichtung, Seitenrand, Wiedergabeauflösung, Randanschnitt |
| Layout | Ganze Seite, Buch, Heft, Klappkarte, Faltkarte horizontal oder vertikal, Parallelfalz; Doppelseiten anzeigen |
| Etikett | normales Papier oder Etikettenbogen (siehe [Etiketten](12-dateien.md#labels)) |
| Hintergrund | kein Hintergrund, Volltonfarbe oder Bitmap |
| Hilfslinien | Hilfslinien zeigen und einrasten, Farben; Unterseiten Horizontal, Vertikal, Hilfslinien (schräg) und Voreinstellungen |
| Gitter | Dokumentgitter, Grundlinienraster, Pixelgitter |
| Lineale | Schrittweite der Pfeiltasten (mit `Umschalt` grösser, mit `Strg` kleiner), Einheiten, Ursprung, Unterteilungen, Zeichnungsmassstab |
| Speichern | Optimierung der gespeicherten Datei |
| HTML exportieren | Einstellungen für **Datei > Im Web veröffentlichen: HTML …** |

Mehr dazu in den Kapiteln [Seiten und Ebenen](11-seiten-ebenen.md) und [Dateien](12-dateien.md).

### Global

Einstellungen für das ganze Programm.

| Seite | Inhalt |
|---|---|
| Drucken | Standarddruckstil, nur aktuelle Seite drucken; Unterseite Treiberkompatibilität |
| Bitmap Effects | Vorschaumethode der Bitmap-Effekte, zuletzt verwendete Werte |
| QR-Rechnung | Zahlungsempfänger (Konto und Adresse) für die Schweizer QR-Rechnung, Währung und Sprache neuer QR-Rechnungen (siehe [unten](#dlg-options-qrbill)) |
| Filter | unterstützte Bildformate; Unterseite Verknüpfen (Dateitypen mit TANGENTA verknüpfen, unter Windows) |
| Farbe | Schmuckfarben (vorgesehen) |
| Bildersuche | API-Schlüssel für die Bildarchive, mit Test (siehe [Bildersuche](10-bildersuche.md)) |
| KI | KI-Zugänge, Vorgabe für «darf ändern», Pfad zu Claude Code (siehe [KI-Assistent](09-ki.md#dlg-ai-accounts)) |
| Websuche | Suchdienst der KI: SearXNG oder Brave Search |

### Meine Adresse {#opt-global-me}

Die Seite **Global > Meine Adresse** enthält Ihre Absenderadresse (Name oder Firma, Strasse und Nummer, PLZ und Ort). Sie steht auf den Absenderetiketten in «Einfach» (siehe [Etiketten](21-einfach.md#simple-labels)). Ohne Angaben gilt der Zahlungsempfänger der QR-Rechnung.

### QR-Rechnung {#dlg-options-qrbill}

Die Seite **Global > QR-Rechnung** enthält die Angaben, die eine Schweizer QR-Rechnung über Sie als Zahlungsempfänger braucht. Sie gelten für jede QR-Rechnung mit **Zahlungsempfänger aus den Optionen** – neu eingefügte und die aus Vorlagen wie **Rechnung und Offerte (mit QR-Zahlteil)**. Wie die QR-Rechnung selbst funktioniert, steht unter [Schweizer QR-Rechnung](07-effekte.md#dlg-qrbill).

| Feld | Inhalt |
|---|---|
| **Konto (IBAN oder QR-IBAN):** | IBAN aus der Schweiz oder Liechtenstein, 21 Zeichen; mit oder ohne Leerzeichen getippt, beim Verlassen des Felds in Viererblöcken |
| **Name:** | Inhaber des Kontos (Firma oder Name), höchstens 70 Zeichen |
| **Strasse und Hausnummer:** | getrennt, wie seit November 2025 vorgeschrieben (strukturierte Adresse) |
| **PLZ und Ort:** | Postleitzahl ohne Landeskennzeichen (8000, nicht CH-8000), Ort höchstens 35 Zeichen |
| **Land:** | zweistelliger Code, z. B. CH, LI oder DE (Vorgabe CH) |
| **Währung:** | CHF oder EUR für neu eingefügte QR-Rechnungen |
| **Sprache des Zahlteils:** | **Sprache der Seite** oder fest Deutsch, Französisch, Italienisch, Englisch, Rätoromanisch – für neu eingefügte QR-Rechnungen |

TANGENTA prüft beim Tippen mit denselben Regeln wie die QR-Rechnung: Ein falsches oder fehlendes Feld bekommt einen roten Rahmen, die Gründe stehen darunter (zum Beispiel «Die Prüfziffer der IBAN stimmt nicht»). «✔ Vollständig und gültig» heisst, alles passt. Bei einer **QR-IBAN** erscheint ein Hinweis: Rechnungen damit brauchen eine QR-Referenz und die Währung CHF; neue QR-Rechnungen stellen die Referenzart deshalb gleich auf QR-Referenz.

- Die Angaben gelten erst mit **OK**. Danach folgen alle QR-Rechnungen mit **Zahlungsempfänger aus den Optionen** sofort, auch in offenen Dokumenten.
- Sie bleiben lokal bei Ihrem Benutzer. Gespeicherte Dokumente enthalten eine Kopie, damit ein anderer Rechner ohne eigene Angaben dieselbe Rechnung zeigt; hat er eigene, gelten dort diese.
- Bestehende QR-Rechnungen behalten Währung und Sprache; diese beiden Vorgaben gelten nur beim Einfügen.
- Der Knopf **In den Optionen speichern** im Dialog der QR-Rechnung füllt diese Seite ebenfalls aus.

## Eigene Symbolleisten {#dlg-customize-toolbars}

Legen Sie häufig benutzte Befehle auf eigene Symbolleisten. Jeder Befehl aus den Menüs lässt sich dort ablegen, auch Werkzeuge.

[Video: TANGENTA Grundlagen für Einsteiger – alle wichtigen Werkzeuge in einem Kurs](https://www.youtube.com/watch?v=Gho-_xoUqXM)

### Symbolleiste anlegen

1. Öffnen Sie **Extras > Optionen > Arbeitsbereich > Anpassung > Befehlsleisten**.
2. Klicken Sie im Bereich «Eigene Symbolleisten» auf **Neu …**.
3. Geben Sie einen Namen ein und bestätigen Sie mit OK.

Die neue Leiste erscheint oben im Hauptfenster in einer eigenen Zeile. Solange sie leer ist, zeigt sie den Hinweis «Befehle hierher ziehen».

Im Bereich «Eigene Symbolleisten» können Sie ausserdem:

- eine Leiste mit dem Häkchen ein- oder ausblenden
- eine Leiste mit **Umbenennen …** umbenennen
- eine Leiste mit **Löschen** entfernen (mit Rückfrage)

### Befehle hinzufügen

1. Wechseln Sie bei offenen Optionen zur Seite **Arbeitsbereich > Anpassung > Befehle**.
2. Wählen Sie oben links die Gruppe: ein Menü wie «Datei» oder «Anordnen», «Hilfsmittel» für die Werkzeuge oder «Schubsen» für die Pfeiltasten-Befehle.
3. Ziehen Sie einen Befehl aus der Liste auf Ihre Symbolleiste. Ein schwarzer Strich zeigt, wo er eingefügt wird.

Ein Befehl steht höchstens einmal in derselben Leiste. Ziehen Sie ihn ein zweites Mal hinein, verschiebt TANGENTA ihn nur.

![Optionen, Seite Befehle, ein Befehl wird auf eine eigene Symbolleiste gezogen](img/dlg-options-commands.png)

### Anordnen, Trennlinien, Entfernen

Solange der Dialog Optionen offen ist, sind die eigenen Symbolleisten im Bearbeitungsmodus und blau gestrichelt umrandet. Das übrige Hauptfenster ist so lange gesperrt.

- **Verschieben**: Ziehen Sie eine Schaltfläche an eine andere Stelle derselben Leiste oder in eine andere eigene Leiste.
- **Entfernen**: Ziehen Sie die Schaltfläche aus der Leiste heraus und lassen Sie sie irgendwo los.
- **Rechtsklick auf eine Schaltfläche**: «Trennlinie davor einfügen» oder «Aus der Leiste entfernen».
- **Rechtsklick auf eine freie Stelle der Leiste**: «Trennlinie anfügen».

Ohne offene Optionen funktionieren die Schaltflächen normal. Halten Sie dann `Alt` gedrückt, um eine Schaltfläche zu verschieben oder herauszuziehen.

### Leisten verschieben

Jede eigene Symbolleiste hat am Anfang einen Griff. Ziehen Sie am Griff, um die Leiste an einen anderen Rand des Fensters zu legen oder sie frei schweben zu lassen. TANGENTA merkt sich Inhalt und Lage der Leisten.

## Tastenkürzel ändern {#dlg-shortcuts}

Jeder Befehl aus den Menüs, jedes Werkzeug und die Schubsen-Befehle der Pfeiltasten können ein eigenes Tastenkürzel bekommen. Die Vorbelegung steht im Kapitel [Tastenkürzel](15-tastenkuerzel.md).

1. Öffnen Sie **Extras > Optionen > Arbeitsbereich > Anpassung > Befehle**.
2. Wählen Sie oben links die Gruppe und dann den Befehl in der Liste.
3. Wechseln Sie rechts zum Reiter **Tastaturbefehle**.
4. Klicken Sie in das Feld «Neuer Tastaturbefehl:» und drücken Sie die gewünschte Tastenkombination.
5. Unter «Zurzeit zugewiesen zu:» sehen Sie, ob das Kürzel schon einem anderen Befehl gehört.
6. Klicken Sie auf **Zuweisen**.
7. Schliessen Sie die Optionen mit OK.

Ein Kürzel gehört immer nur einem Befehl. Weisen Sie ein belegtes Kürzel zu, verliert der bisherige Befehl es.

Weitere Schaltflächen im Reiter Tastaturbefehle:

- **Löschen** entfernt das Kürzel des gewählten Befehls. Die Liste «Aktuelle Tastaturbefehle:» zeigt das aktuelle Kürzel.
- **Alle zurücksetzen** stellt alle Kürzel auf die Vorbelegung zurück.

Die anderen Reiter:

- **Allgemein** zeigt die Kurzbeschreibung des Befehls («Tooltip-Hilfe:») und wo er zu finden ist («Derzeit verfügbar für:»), einschliesslich Ihrer eigenen Symbolleisten.
- **Erscheinungsbild** zeigt Titel und Symbol des Befehls.

> **Achtung:** Kürzel der Zeichenfläche wie die `Leertaste` und die Pfeiltasten wirken nur, wenn die Zeichenfläche den Fokus hat. In Feldern und Listen der Andockfenster behalten diese Tasten ihre normale Bedeutung.

## Sprache der Oberfläche

TANGENTA spricht Deutsch, English, Français, Italiano, Español, Português und 简体中文 (vereinfachtes Chinesisch). Ohne eigene Wahl folgt es der Sprache Ihres Systems; kann TANGENTA diese nicht, erscheint es auf Englisch.

1. Wählen Sie **Ansicht > Sprache**. Das Menü heisst in jeder Sprache zusätzlich «(Language)», damit Sie es auch in einer fremden Sprache finden.
2. Wählen Sie eine Sprache oder «Wie das System».
3. Die neue Sprache gilt ab dem nächsten Start. TANGENTA fragt, ob es gleich neu starten soll. Vor dem Neustart fragt es bei ungespeicherten Änderungen nach.

Dieselbe Wahl finden Sie unter **Extras > Optionen > Arbeitsbereich > Allgemein** im Feld «Sprache (Language):».

> **Tipp:** Die Sprache der Rechtschreibprüfung ist davon unabhängig. Sie steht unter **Extras > Optionen > Arbeitsbereich > Text > Blitzkorrektur** im Feld «Sprache:».

## Farbschema: hell oder dunkel {#color-scheme}

TANGENTA kann seine Oberfläche hell (wie bisher) oder dunkel zeigen. Dunkel schont bei wenig Licht die Augen und lässt die Zeichnung stärker hervortreten.

1. Öffnen Sie **Extras > Optionen > Arbeitsbereich > Allgemein**.
2. Wählen Sie im Feld «Farbschema:» eine der Möglichkeiten:

| Eintrag | Wirkung |
|---|---|
| Wie System | folgt der Einstellung des Betriebssystems (unter Windows: **Einstellungen > Personalisierung > Farben > Standard-App-Modus**) und wechselt mit, wenn Sie diese ändern |
| Hell | helle Oberfläche (Vorgabe) |
| Dunkel | dunkle Menüs, Leisten, Andockfenster, Dialoge, Hilfe und Titelleisten; die Fläche um die Seite wird dunkelgrau |

3. Klicken Sie auf OK. Das Farbschema wechselt sofort, ohne Neustart.

Die Seite und alles, was Sie zeichnen, behalten im dunklen Schema ihre echten Farben: Eine weisse Seite bleibt weiss, Vorschaubilder in den Dialogen zeigen die Zeichnung wie auf dem Papier. Symbole werden im dunklen Schema hell gezeichnet, damit sie auf den dunklen Leisten gut sichtbar sind. Schrift hat in beiden Schemen genug Kontrast zu ihrem Hintergrund (mindestens 4,5:1).

## Grösse der Oberfläche

Sind Symbole, Leisten und Schrift zu klein oder zu gross, stellen Sie die Grösse unter **Ansicht > Oberflächengrösse** ein:

| Eintrag | Wirkung |
|---|---|
| 70 % bis 200 % | vergrössert oder verkleinert die ganze Oberfläche in Stufen (70, 75, 80, 90, 100, 110, 125, 150, 175, 200 %) |
| An Bildschirmgrösse anpassen (jetzt … %) | Symbole, Leisten und Farbpalette sind auf jedem Bildschirm gleich gross, unabhängig von der Skalierung des Systems |

Vorgabe ist 100 % ohne Anpassung an die Bildschirmgrösse; TANGENTA folgt dann der Skalierung des Systems wie andere Programme. Nimmt die Oberfläche auf einem 4K-Bildschirm mit hoher Systemskalierung zu viel Platz weg, wählen Sie 90 %, 80 % oder 75 %: Seite und Zeichenfläche bekommen mehr Raum, die Schrift bleibt scharf. Die neue Grösse gilt ab dem nächsten Start; TANGENTA bietet an, gleich neu zu starten.

## Weitere Anpassungen

- **Leisten ein- und ausblenden**: **Extras > Optionen > Arbeitsbereich > Anpassung > Befehlsleisten**: Menüleiste, Statusleiste, Standard, Eigenschaftsleiste, Hilfsmittelpalette, Lineale.
- **Andockfenster**: über **Fenster > Andockfenster** ein- und ausblenden, an der Titelleiste verschieben (siehe [Die Oberfläche](02-oberflaeche.md)).
- **Lage der Fenster**: TANGENTA merkt sich beim Beenden Grösse und Lage des Hauptfensters, der Andockfenster und der eigenen Symbolleisten.
- **Kalibrierte Lineale**: Unter **Extras > Optionen > Arbeitsbereich > Hilfsmittelpalette > Zoom/Schwenken** gleicht **Lineale kalibrieren …** das Bildschirmlineal mit einem echten Lineal ab, damit 100 % Zoom der echten Grösse entspricht.
