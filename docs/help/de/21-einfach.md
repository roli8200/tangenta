# Einfach arbeiten

TANGENTA kennt zwei Arbeitsweisen. In «Einfach» gestalten Sie Flyer, Plakate, Karten und Beiträge für soziale Medien mit wenigen Klicks: Vorlagen, Formen, Texte und Fotos liegen in einer Leiste links, Sie klicken sie an oder ziehen sie auf die Seite. «Fortgeschritten» ist die volle Oberfläche mit allen Werkzeugen, Menüs und Andockfenstern. Dieses Kapitel erklärt «Einfach» Schritt für Schritt.

> **Ablauf:** Einen Flyer von der Startseite bis zum PDF für die Druckerei zeigt [Einen Flyer in «Einfach» gestalten](18-ablaeufe.md#workflow-flyer-simple).

## Zwei Arbeitsweisen: Einfach und Fortgeschritten {#simple-perspectives}

Eine **Perspektive** ist eine gespeicherte Arbeitsumgebung. Sie bestimmt nur, was Sie im Fenster sehen: Leisten, Menüs und Andockfenster. Das Dokument ändert sie nie.

| Perspektive | Für wen | Was Sie sehen |
|---|---|---|
| **Einfach** | Einsteiger, Schulen, Vereine, schnelle Gestaltungen | Seitenleiste mit Vorlagen, Elementen, Text und Fotos, eine schlanke Kontextleiste, den Seitenstreifen und **Datei > Herunterladen …**; kurze Menüs |
| **Fortgeschritten** | alle, die mit klassischer Vektorgrafik arbeiten | alle Werkzeuge, Menüs, Andockfenster und die Farbpalette wie bisher |

Beide Perspektiven arbeiten am selben Dokument. Auswahl, Rückgängig-Schritte und Optionen bleiben beim Wechsel erhalten. Sie können also mitten in der Arbeit wechseln, etwa für einen einzelnen Befehl, und danach zurück.

Dazu kommen für Umsteiger die Perspektiven **Adobe® Illustrator®** und **Adobe® InDesign®**: alle Befehle von «Fortgeschritten», angeordnet und mit Tastenkürzeln wie im gewohnten Programm (siehe [Für Umsteiger](#perspective-adobe)).

### Wechseln

- **Oben rechts neben den Menüs** zeigt ein Knopf die Perspektive, in der Sie gerade sind, zum Beispiel **Fortgeschritten**. Ein Klick öffnet die Liste aller Perspektiven: **Einfach**, **Fortgeschritten**, unter **Für Umsteiger** die Perspektiven [Adobe® Illustrator® und Adobe® InDesign®](#perspective-adobe), Ihre eigenen Perspektiven und die Befehle zum Speichern, Zurücksetzen und Löschen. Ein Klick auf eine Perspektive wechselt.
- **Fenster > Perspektive** enthält dieselbe Liste.
- In «Einfach» endet jedes Menü mit **Alle Befehle: zu «Fortgeschritten» wechseln**.

Jede Perspektive merkt sich ihre eigene Lage der Leisten und Andockfenster. Was Sie in «Fortgeschritten» einrichten, bleibt dort, auch wenn Sie zwischendurch in «Einfach» arbeiten.

### Die Frage beim Anlegen und Öffnen

Legen Sie ein Dokument an oder öffnen Sie eines, fragt TANGENTA im Fenster **Perspektive wählen**: «Wie möchten Sie an «Name» arbeiten?». Das gilt für **Datei > Neu**, **Neu aus Vorlage …**, **Öffnen …**, die zuletzt geöffneten Dateien, die Startseite und für Dateien, die Sie ins Fenster ziehen.

1. Klicken Sie **Einfach** oder **Fortgeschritten**. Die Perspektive, in der Sie gerade sind, ist vorgewählt; `Eingabe` bestätigt sie.
2. Wollen Sie die Frage nicht mehr sehen, setzen Sie vorher den Haken **Nicht mehr fragen**. TANGENTA öffnet dann immer in der aktuellen Perspektive.

Unter den beiden Knöpfen steht der Verweis **Sie kommen von Adobe Illustrator oder InDesign? …**. Er klappt zwei weitere Knöpfe auf: **Adobe® Illustrator®** und **Adobe® InDesign®**. Ist eine davon die aktuelle Perspektive, sind sie schon aufgeklappt.

Keine Frage kommt beim Importieren in ein offenes Dokument, beim Seriendruck und beim Wiederherstellen nach einem Absturz.

Unter **Extras > Optionen > Arbeitsbereich > Allgemein**, Gruppe **Perspektive**:

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Perspektive beim Start:** | **Einfach**, **Fortgeschritten**, **Zuletzt verwendet**, **Adobe® Illustrator®** oder **Adobe® InDesign®** | Zuletzt verwendet |
| **Beim Anlegen und Öffnen nach der Perspektive fragen** | schaltet die Frage wieder ein, nachdem Sie «Nicht mehr fragen» gewählt haben | ein |

Wer TANGENTA zum ersten Mal startet oder von einer älteren Version kommt, beginnt in «Fortgeschritten», ausser die Vorgabe des Rechners sagt etwas anderes (siehe unten).

### Eigene Perspektiven

Sie können die Lage von Leisten und Andockfenstern unter einem eigenen Namen speichern, zum Beispiel «Fortgeschritten» mit offenem Objekt-Manager unter dem Namen «Fotos».

| Befehl unter **Fenster > Perspektive** | Wirkung |
|---|---|
| **Perspektive speichern unter …** | speichert die jetzige Lage unter einem Namen; sie baut auf der aktuellen Perspektive auf (Einfach, Fortgeschritten, Adobe® Illustrator® oder Adobe® InDesign®) |
| Name einer eigenen Perspektive | wechselt zu ihr |
| **Perspektive zurücksetzen** | stellt Leisten und Andockfenster der aktuellen Perspektive so her, wie sie ab Werk sind |
| **Eigene Perspektive löschen …** | löscht eine eigene Perspektive |

Eigene Perspektiven stehen in der Liste des Knopfs oben rechts und unter **Fenster > Perspektive**. Ist eine eigene Perspektive gewählt, zeigt der Knopf ihren Namen (sehr lange Namen gekürzt); seine Kurzinfo nennt die Perspektive, auf der sie aufbaut.

### Vorgabe für alle Benutzer eines Rechners

Schulen, Vereine und Firmen können festlegen, in welcher Perspektive TANGENTA für neue Benutzer startet und ob es beim Anlegen und Öffnen fragt.

| Wert | Bedeutung |
|---|---|
| `DefaultPerspective` | `Simple` (Einfach), `Advanced` (Fortgeschritten), `Illustrator` (Adobe® Illustrator®) oder `InDesign` (Adobe® InDesign®): gilt für jeden Benutzer, der noch keine Perspektive verwendet hat (bei «Perspektive beim Start: Zuletzt verwendet», der Vorgabe) |
| `AskPerspective` | `1` oder `0`: Vorgabe für «Beim Anlegen und Öffnen nach der Perspektive fragen»; jeder Benutzer kann es in den Optionen ändern |

- **Windows:** Bei der Installation mit `PERSPECTIVE=Simple` und `ASKPERSPECTIVE=0`, zum Beispiel `TANGENTA-0.95-x64-setup.exe /quiet PERSPECTIVE=Simple ASKPERSPECTIVE=0`. Das Setup schreibt die Werte nach `HKLM\Software\TANGENTA` (siehe [Installation](01-erste-schritte.md#setup-silent)).
- **Linux:** In der Datei `/etc/tangenta/tangenta.ini` im Abschnitt `[Perspective]`, das Flatpak liest dieselbe Datei des Rechners.
- **macOS:** Mit denselben Schlüsseln in `/Library/Preferences/ch.tangenta.Tangenta.plist` oder in einem Konfigurationsprofil.

```ini
# /etc/tangenta/tangenta.ini
[Perspective]
DefaultPerspective=Simple
AskPerspective=0
```

## Für Umsteiger: Adobe® Illustrator® und Adobe® InDesign® {#perspective-adobe}

Wer bisher mit Adobe Illustrator oder Adobe InDesign gearbeitet hat, findet sich in den Perspektiven **Adobe® Illustrator®** und **Adobe® InDesign®** sofort zurecht: Leisten und Andockfenster liegen dort, wo sie im gewohnten Programm liegen, und die gewohnten Tastenkürzel gelten. Beide Perspektiven haben alle Befehle und Menüs von «Fortgeschritten»; anders sind nur die Anordnung und die Tastenkürzel.

| Perspektive | Für wen | Was anders ist als in «Fortgeschritten» |
|---|---|---|
| **Adobe® Illustrator®** | wer Illustrationen, Logos und Grafiken mit Illustrator gestaltet hat | Werkzeuge links in einer Spalte, die Eigenschaftsleiste oben als Steuerung, Bedienfelder rechts, Tastenkürzel wie in Illustrator |
| **Adobe® InDesign®** | wer Broschüren, Zeitschriften und mehrseitige Dokumente mit InDesign gesetzt hat | Seiten und Ebenen oben rechts, Stile und Texteigenschaften darunter, Tastenkürzel wie in InDesign |

### Wechseln {#perspective-adobe-switch}

- **Oben rechts neben den Menüs:** Der Knopf mit der aktuellen Perspektive öffnet die Liste der Perspektiven; unter **Für Umsteiger** stehen **Adobe® Illustrator®** und **Adobe® InDesign®**. Ist eine davon gewählt, zeigt der Knopf ihren Namen.
- **Fenster > Perspektive** enthält dieselbe Liste.
- In der Frage beim Anlegen und Öffnen klappt der Verweis **Sie kommen von Adobe Illustrator oder InDesign? …** die beiden Perspektiven als zwei weitere Knöpfe auf.
- Unter **Extras > Optionen > Arbeitsbereich > Allgemein** können Sie bei **Perspektive beim Start:** auch **Adobe® Illustrator®** oder **Adobe® InDesign®** wählen.

Dokument, Auswahl und Rückgängig-Schritte bleiben beim Wechsel erhalten. Jede Perspektive merkt sich ihre eigene Lage der Leisten und Andockfenster; **Fenster > Perspektive > Perspektive zurücksetzen** stellt die Anordnung ab Werk wieder her. **Perspektive speichern unter …** legt eine eigene Perspektive auf Grundlage von Illustrator oder InDesign an; sie hat dieselben Tastenkürzel.

### Tastenkürzel {#perspective-adobe-keys}

Es gelten die vorbelegten Windows-Tastenkürzel des gewohnten Programms, soweit TANGENTA einen Befehl hat, der dasselbe tut. Die vollständigen Tabellen stehen unter [Tastenkürzel für Umsteiger](15-tastenkuerzel.md#keys-switchers).

- Belegt das gewohnte Programm eine Taste, die TANGENTA sonst für etwas anderes braucht, gilt die Taste des gewohnten Programms, aber nur in dieser Perspektive. Beispiel: `F6` wählt in «Fortgeschritten» das Rechteck, in «Adobe® Illustrator®» öffnet es die Farbe der Füllung; das Rechteck holen Sie dort mit `M`.
- Alle übrigen Tastenkürzel von TANGENTA gelten weiter, zum Beispiel `F10` für das Form-Werkzeug.
- Die Menüs und die Kurzinfos der Werkzeuge zeigen die Kürzel, die gerade gelten.
- Einzelne Buchstaben wie `V`, `A`, `P`, `T` oder `M` wirken nie, solange Sie Text eingeben oder ein Eingabefeld den Cursor hat.
- Die Kürzel folgen der Übersicht von Adobe für Windows mit amerikanischer Tastatur. Zeichen wie `[`, `]`, `;` oder `'` liegen auf deutschen und Schweizer Tastaturen anders; ist ein Kürzel nicht erreichbar, wählen Sie den Befehl im Menü.

### Adobe® Illustrator® {#perspective-illustrator}

| Bereich | Lage | Entspricht in Illustrator |
|---|---|---|
| Menüleiste | oben | alle Menüs von «Fortgeschritten» |
| Eigenschaftsleiste | unter den Menüs, über die ganze Breite | Steuerungsbedienfeld |
| Hilfsmittel | links, eine Spalte | Werkzeugleiste |
| Andockfenster oben rechts | **Objekteigenschaften**, **Objekt-Manager**, **Seiten** | Eigenschaften, Ebenen, Zeichenflächen |
| Andockfenster unten rechts | **Änderungen**, **Formen**, **Symbol-Manager** | Transformieren, Pathfinder, Symbole |
| Farbpalette | ganz rechts | Farbfelder |
| Seiten und Statusleiste | unten | Statusleiste |

Standardleiste und Dokumentpalette sind ausgeblendet, wie im gewohnten Programm. Die Dokumentpalette blendet **Fenster > Dokumentpalette** ein, die Standardleiste ein Rechtsklick auf eine Leiste.

So heissen die gewohnten Befehle in TANGENTA:

| In Illustrator | In TANGENTA |
|---|---|
| Schnittmaske erstellen (`Strg+7`) | **Effekte > SuperClip > In Rahmen platzieren …**: danach den Rahmen anklicken |
| Zusammengesetzter Pfad (`Strg+8`) | **Anordnen > Kombinieren** |
| In Pfade umwandeln (`Strg+Umschalt+O`) | **Anordnen > In Kurven konvertieren** |
| Erneut transformieren (`Strg+D`) | **Bearbeiten > Wiederholen** |
| Pfadansicht (`Strg+Y`) | **Ansicht > Umriss** ein und wieder aus |
| Zeichenflächen | Seiten (Andockfenster **Seiten**) |
| Ausrichten (`Umschalt+F7`) | Dialog **Anordnen > Ausrichten und verteilen > Ausrichten und verteilen …** |
| Platzieren (`Strg+Umschalt+P`) | **Datei > Importieren …** |
| Verpacken | **Datei > Für Ausgabe sammeln …** |

### Adobe® InDesign® {#perspective-indesign}

| Bereich | Lage | Entspricht in InDesign |
|---|---|---|
| Menüleiste | oben | alle Menüs von «Fortgeschritten» |
| Eigenschaftsleiste | unter den Menüs, über die ganze Breite | Steuerungsbedienfeld |
| Hilfsmittel | links, eine Spalte | Werkzeugleiste |
| Andockfenster oben rechts | **Seiten**, **Objekt-Manager** (mit der Masterseite zuoberst) | Seiten mit Musterseiten, Ebenen |
| Andockfenster unten rechts | **Stile**, **Texteigenschaften**, **Objekteigenschaften** | Absatz- und Zeichenformate; Zeichen, Absatz und Textumfluss; Kontur und Farbe |
| Lineale und Hilfslinien | am Rand der Zeichenfläche | Lineale und Hilfslinien (`Strg+R`, `Strg+;`) |
| Farbpalette | ganz rechts | Farbfelder |
| Seiten und Statusleiste | unten | Seitennavigation |

Lineale und Hilfslinien sind ab Werk eingeschaltet; **Ansicht > Lineale** und **Ansicht > Hilfslinien** gelten in allen Perspektiven gleich.

| In InDesign | In TANGENTA |
|---|---|
| Platzieren (`Strg+D`) | **Datei > Importieren …** |
| Duplizieren und versetzt einfügen (`Strg+Alt+U`) | **Bearbeiten > Vielfach duplizieren …** |
| Absatz- und Zeichenformate (`F11`, `Umschalt+F11`) | Andockfenster **Stile** |
| Textumfluss (`Strg+Alt+W`) | Andockfenster **Texteigenschaften**, Gruppe **Textumfluss** |
| Seite hinzufügen (`Strg+Umschalt+P`) | **Layout > Seite einfügen** |
| Musterseiten | die Masterseite, zuoberst im Andockfenster **Objekt-Manager**; **Anordnen > Auf Masterseite verschieben** |
| Verpacken (`Strg+Umschalt+Alt+P`) | **Datei > Für Ausgabe sammeln …** |

### Markenhinweis {#perspective-adobe-trademarks}

Adobe, Illustrator und InDesign sind Marken von Adobe Inc. TANGENTA steht in keiner Verbindung zu Adobe.

## Das Fenster in «Einfach» {#simple-window}

| Bereich | Lage | Wozu |
|---|---|---|
| Menüleiste | oben | kurze Menüs mit den wichtigsten Befehlen, rechts der Wechsel der Perspektive |
| [Obere Leiste](#simple-topbar) | darunter | Startseite, Rückgängig, Name und Format des Dokuments, **Grösse ändern …**, **Suchen**, **Optionen** (Zahnrad) |
| [Kontextleiste](#simple-context) | darunter | Farbe, Schrift, Grösse und mehr für das, was ausgewählt ist; dazu das kurze [Kontextmenü](#simple-contextmenu) mit der rechten Maustaste |
| [Seitenleiste](#simple-sidebar) | links | Vorlagen, Marke, Layouts, Elemente, Text, Fotos, Bildersuche, KI, Etiketten und Ebenen |
| Zeichenfläche | Mitte | die Seite |
| [Seitenstreifen](#simple-pages) | rechts (wahlweise unten) | alle Seiten als kleine Bilder, neue Seiten, Zoom |
| Statusleiste | ganz unten | Mausposition, Angaben zur Auswahl, Meldungen |

### Menüs und Tastenkürzel {#simple-menus}

Die Menüs in «Einfach» zeigen nur die wichtigsten Befehle:

| Menü | Befehle |
|---|---|
| **Datei** | Neu, Neu aus Vorlage, Öffnen, Zuletzt geöffnete, Speichern, Speichern unter, Als Vorlage speichern, **Grösse ändern …**, **Herunterladen …**, **Vor dem Druck prüfen …**, Als PDF freigeben, Exportieren, Drucken, Beenden |
| **Bearbeiten** | Rückgängig, Wiederholen, Ausschneiden, Kopieren, Einfügen, Duplizieren, Löschen, Alles auswählen, **Link …** (`Strg+H`), **Alternativtext …** |
| **Einfügen** | Bild aus Datei, Bild aus Suche, Bild mit KI erzeugen, Neue Tabelle erstellen, Diagramm, QR-Code, Strichcode, Schweizer QR-Rechnung, Etiketten, Mockup |
| **Ansicht** | Vergrössern, Verkleinern, Seite einpassen, Buchansicht, **Seiten rechts** oder **Seiten unten**, **Sicherheitsabstand anzeigen**, Hilfslinien, **Spalten und Ränder …**, Sprache |
| **Anordnen** | nach vorn und nach hinten, Gruppieren, Gruppierung aufheben |
| **Fenster** | Perspektive, **Optionen …** (`Strg+J`) |
| **Hilfe** | wie in «Fortgeschritten» (zuoberst die **Befehlssuche …**), dazu **Hinweise wieder anzeigen** |

Alle Tastenkürzel gelten in beiden Perspektiven, auch die der Befehle, die in den kurzen Menüs fehlen: `Strg+Z` macht rückgängig, `F6` wählt das Rechteck-Werkzeug, `Strg+Q` wandelt in Kurven um. Dazu kommen in «Einfach» die [Buchstaben T, R, C und L](#simple-letters).

Was die kurzen Menüs nicht zeigen, finden Sie mit der [Befehlssuche](#simple-command-search): `/` oder `Strg+F` drücken und tippen, was Sie tun möchten.

## Die Startseite {#simple-start}

Die Startseite hilft beim Anfangen: Sie fragt «Was möchten Sie gestalten?» und zeigt Formate und Vorlagen zum Anklicken. Sie erscheint in beiden Perspektiven, wenn kein Dokument offen ist (zum Beispiel nach dem Schliessen des letzten Dokuments oder beim Start mit **Begrüssungsbildschirm**). In «Einfach» öffnet der Knopf **Startseite** in der oberen Leiste sie jederzeit über dem Dokument; ein zweiter Klick führt zurück.

**Suchen:** Tippen Sie ins Suchfeld, was Sie gestalten möchten, zum Beispiel «Plakat Sommerfest», «Gutschein» oder «Visitenkarte». Die Suche findet Formate und Vorlagen nach Name, Kategorie und Stichwort, auch ohne Umlaute und Akzente («Gruesse» und «Grusse» finden «Grüsse»). Die Treffer erscheinen schon beim Tippen. `Eingabe` öffnet den ersten Treffer, die Pfeiltaste nach unten springt in die Treffer.

**Formate:** Ein Klick legt ein leeres Dokument in dieser Grösse an. Bei den Formaten in Pixeln zeigen die Lineale Pixel.

| Format | Grösse |
|---|---|
| Plakat A3 | 297 × 420 mm |
| Flyer A5 | 148 × 210 mm |
| Visitenkarte | 85 × 55 mm |
| Einladung A6 | 105 × 148 mm |
| Kalender A3 quer | 420 × 297 mm |
| Instagram-Beitrag | 1080 × 1350 px |
| Präsentation 16:9 | 1920 × 1080 px |
| Etiketten | Bogen mit Etiketten, siehe [Etiketten](#simple-labels) |

**Leere Seite:** Die ruhigere Reihe darunter legt ein leeres Dokument in einem Papierformat an: **A3**, **A4**, **A5** und **A6**; ist Windows auf die USA oder Kanada eingestellt, auch **Letter** und **Legal**. Der Schalter **Hochformat | Querformat** dreht die Vorschau der Kacheln und die neue Seite (A4 quer = 297 × 210 mm); TANGENTA merkt sich die Wahl. **Eigene Grösse …** am Ende der Reihe öffnet den Dialog [Neues Dokument erstellen](01-erste-schritte.md#dlg-new-document). Die Suche findet auch diese Formate («A4», «leer»).

**Links** stehen **Neues Dokument …**, **Neu aus Vorlage …** und **Öffnen …**, darunter die zuletzt geöffneten Dateien und die Hilfe (**Erste Schritte**, **Tutorial-Videos**). Dateien können Sie auch einfach auf die Startseite ziehen.

**Vorlagen** stehen rechts, mit ihrer Anzahl:

- Die Knöpfe der Kategorien (**Alle**, Flyer, Karten, Kalender … und **Eigene Vorlagen**) zeigen nur diese Kategorie.
- Unter **Farbe:** wählen Sie eine Hauptfarbe (Rot, Orange, Gelb, Grün, Blau, Violett, Dunkel, Hell). Es bleiben die Vorlagen, deren Vorschaubild vor allem diese Farbe hat. Ein zweiter Klick hebt den Filter auf.
- Ein Klick auf eine Vorlage öffnet sie als neues, unbenanntes Dokument. Die Vorlage selbst bleibt unverändert.
- Mehrseitige Vorlagen blättern beim Überfahren ihre Seiten durch («2 von 4»).
- Der Stern oben rechts auf einer Vorlage nimmt sie in die Favoriten auf; der Knopf **Favoriten** neben **Alle** zeigt nur diese (dieselben Favoriten wie im Register [Vorlagen](#simple-vorlagen)).
- Sind keine Vorlagen installiert, steht hier, wo TANGENTA gesucht hat, mit **Ordner wählen …** und **Vorlagen mit dem Setup installieren …**.

> **Tipp:** Wo Ihre Vorlagen liegen und wie Sie eigene anlegen, steht unter [Vorlagen](12-dateien.md#templates).

## Die obere Leiste {#simple-topbar}

Die obere Leiste gibt es nur in «Einfach». Von links nach rechts:

| Teil | Wirkung |
|---|---|
| **Startseite** | zeigt die [Startseite](#simple-start) über dem Dokument; ein zweiter Klick führt zurück |
| Rückgängig, Wiederholen | wie `Strg+Z` und `Strg+Umschalt+Z` |
| **Auswählen**, **Pfad bearbeiten** | die zwei Werkzeuge: **Auswählen** (Pfeil) markiert, verschiebt, ändert die Grösse, dreht und dehnt; **Pfad bearbeiten** ändert Punkte und Kurven einer Form oder Linie (wie das Formwerkzeug `F10` in «Fortgeschritten»). Nach dem Schreiben führt ein Klick neben den Text oder `Esc` von selbst zurück zum Auswählen |
| Name und Format | Name des Dokuments und Format der aktuellen Seite, zum Beispiel «A3 Hochformat · 297 × 420 mm» |
| **Grösse ändern …** | dasselbe Dokument in einem anderen Format, siehe [Grösse ändern](#simple-resize) |
| **Grösse ändern …** | in einem [Etikettendokument](#simple-labels) zugleich die Grösse aller Etiketten; den Bogen wechseln Sie im Register **Etiketten** unter **1 Bogen** (**Bogen wechseln …**), **Feld einfügen** steht unter **3 Gestalten** |
| **Suchen** | öffnet die [Befehlssuche](#simple-command-search): jeden Befehl und die Hilfe finden, auch mit `/` |
| **Optionen** (Zahnrad, ganz rechts) | öffnet die [Optionen](20-optionen.md): Einstellungen für Programm und Dokument. Dasselbe tut **Fenster > Optionen …** (`Strg+J`); auch die Befehlssuche findet «Optionen» |

## Die Seitenleiste {#simple-sidebar}

Die Seitenleiste links enthält alles, was Sie auf die Seite bringen. Sie besteht aus einer schmalen Reihe mit zehn Registern und dem Bereich daneben, der das gewählte Register zeigt. Ist das Fenster niedrig, werden die Knöpfe der Reihe kleiner und zeigen zuletzt nur noch ihr Symbol; der Name steht dann im Tooltip.

| Register | Inhalt |
|---|---|
| [Vorlagen](#simple-vorlagen) | fertige Gestaltungen für die Seite, als neue Seite oder als neues Dokument |
| [Marke](#simple-marke) | Hausfarben, Schriften, Logos und Absatzstile aus dem CI-Paket; [Brandings, Farben und Schriften](#simple-marke-styles) fürs ganze Dokument |
| [Layouts](#simple-layouts) | Grundlayouts mit Fotofeldern, Texten und Farbflächen für die aktuelle Seite |
| [Elemente](#simple-elemente) | Formen, Linien, Symbole, Sticker, Fotorahmen, Raster, Diagramme, Hintergründe, Tabelle, QR-Code |
| [Text](#simple-text) | Überschrift, Untertitel, Fliesstext, die Absatzstile des Dokuments und fertige [Schriftkombinationen](#simple-text-combos) |
| [Fotos](#simple-fotos) | eigene Bilder und die Bilder, die schon im Dokument sind |
| [Bildersuche](#simple-bildersuche) | freie Fotos und Symbole aus dem Internet, mit Urheber und Lizenz |
| [KI](#simple-ki) | Bilder mit KI zeichnen, verbessern, erweitern, freistellen, Texte übersetzen |
| [Etiketten](#simple-labels) | Bogen, Liste, Gestalten und Drucken eines Etikettendokuments; sonst **Etiketten anlegen …** |
| [Ebenen](#simple-ebenen) | die Objekte der Seite als Liste: auswählen, ordnen, ausblenden, sperren |

So arbeiten Sie mit der Seitenleiste:

- **Anklicken** fügt ein Element in die Mitte der sichtbaren Seite ein und wählt es aus.
- **Ziehen** legt es genau an die Stelle, an der Sie die Maustaste loslassen.
- Ein Klick auf das Register, das schon offen ist, klappt den Bereich zu. Die Seite bekommt dann mehr Platz.
- Der Knopf **?** oben im Bereich öffnet die Hilfe zu diesem Register.

Jedes Einfügen ist ein einziger Rückgängig-Schritt. Farbe, Schrift und Grösse ändern Sie danach oben in der [Kontextleiste](#simple-context).

## Vorlagen {#simple-vorlagen}

Das Register **Vorlagen** zeigt die Vorlagen der Vorlagenordner als kleine Bilder.

- **Vorlagen durchsuchen**: Das Suchfeld findet dieselben Vorlagen wie die Suche der Startseite.
- Die Knöpfe der Kategorien grenzen die Liste ein; **Alle** zeigt wieder alles.
- Oben stehen unter **Passend für …** die Vorlagen im Format der aktuellen Seite, darunter unter **Weitere Vorlagen** die übrigen.
- **Favoriten:** Fahren Sie mit der Maus über eine Vorlage und klicken Sie auf den Stern oben rechts. Die Vorlage steht dann zuoberst unter **Favoriten**; ein zweiter Klick auf den Stern nimmt sie wieder heraus.
- **Zuletzt verwendet** zeigt die Vorlagen, die Sie zuletzt angewendet, eingefügt oder geöffnet haben.
- Hat eine Vorlage mehrere Seiten, blättert sie ihre Seiten durch, solange die Maus darauf steht; unten links steht zum Beispiel «2 von 4».

Ein Klick auf eine Vorlage öffnet ein Menü:

| Befehl | Wirkung |
|---|---|
| **Auf diese Seite anwenden** | ersetzt die Objekte der aktuellen Seite durch eine Seite der Vorlage. Bei mehreren Seiten wählen Sie die Seite (zum Beispiel die Rückseite eines Flyers) im Untermenü. Hat die Vorlage eine andere Grösse, wird sie eingepasst und mittig gesetzt |
| **Als neue Seite einfügen** | fügt eine gewählte Seite oder **Alle … Seiten** der Vorlage nach der aktuellen Seite ein, in der Seitengrösse Ihres Dokuments |
| **Alle Seiten durch diese … ersetzen …** | nur bei mehrseitigen Vorlagen: Das Dokument bekommt alle Seiten der Vorlage, die bisherigen Seiten fallen weg. TANGENTA fragt vorher nach (mit **Nicht mehr fragen**) |
| **Als neues Dokument öffnen** | öffnet die Vorlage als neues, unbenanntes Dokument |
| **Alle Seiten und ähnliche Vorlagen …** | öffnet die [Detailansicht](#simple-vorlagen-details) |
| **Zu den Favoriten** | wie der Stern auf der Kachel |

Anwenden, Einfügen und Ersetzen sind je ein Rückgängig-Schritt.

**Keine Vorlagen gefunden:** Sind noch keine Vorlagen installiert, zeigt das Register statt einer leeren Liste, in welchem Ordner TANGENTA gesucht hat. **Ordner wählen …** stellt den Vorlagenordner ein wie **Extras > Optionen > Global > Vorlagen** (siehe [Vorlagenordner](12-dateien.md#template-folders)); unter Windows öffnet **Vorlagen mit dem Setup installieren …** das installierte Setup mit **Ändern**, wo Sie die Vorlagen dazunehmen, sonst die Download-Seite auf tangenta.ch. Dasselbe steht auf der [Startseite](#simple-start).

### Seiten und ähnliche Vorlagen {#simple-vorlagen-details}

Die Detailansicht zeigt eine Vorlage gross, mit allen ihren Seiten:

1. Klicken Sie unter **Seiten** auf die Seite, die Sie brauchen. Die grosse Vorschau zeigt sie.
2. Wählen Sie den Befehl: **Seite … auf diese Seite anwenden**, **Seite … als neue Seite einfügen**, **Alle … Seiten einfügen**, **Alle Seiten durch diese … ersetzen …** oder **Als neues Dokument öffnen**.
3. Der Stern oben rechts nimmt die Vorlage in die Favoriten auf.

Unter **Ähnliche Vorlagen** stehen Vorlagen derselben Kategorie, mit derselben Hauptfarbe oder im selben Format; ein Klick zeigt deren Details. **‹ Vorlagen** führt zurück zur Liste.

> **Tipp:** Schon in der Liste sehen Sie, was eine mehrseitige Vorlage enthält: Lassen Sie den Mauszeiger auf der Kachel ruhen, dann blättert sie ihre Seiten durch («2 von 8»).

## Layouts {#simple-layouts}

Das Register **Layouts** richtet die aktuelle Seite mit einem Grundlayout ein: Fotofelder, Texte und Farbflächen, passend zum Hoch-, Quer- oder Quadratformat der Seite. Die kleinen Bilder zeigen jedes Layout im Format Ihrer Seite und in den Farben und Schriften des Dokuments; die grauen Felder mit Verlauf stehen für Fotos.

- **Anklicken** richtet die aktuelle Seite ein, **Ziehen** auf die Seite ebenso. Das ist ein einziger Rückgängig-Schritt.
- Liegt auf der Seite schon etwas, fragt TANGENTA: **Layout hinzufügen** behält die bisherigen Objekte, **Seite ersetzen** entfernt sie (ein gesperrter [Hintergrund](#simple-elemente-backgrounds) bleibt), **Abbrechen** ändert nichts. Mit **Nicht mehr fragen** gilt die Antwort künftig; **Wieder fragen** unten im Register schaltet die Frage wieder ein.
- **Fotos einsetzen:** Ziehen Sie ein Foto aus [Fotos](#simple-fotos), der [Bildersuche](#simple-bildersuche) oder dem Datei-Explorer auf ein Feld mit «Foto hierher ziehen». Ein Doppelklick verschiebt das Foto im Feld.
- **Texte ändern:** Die Texte sind Mustertexte in den Schriften des Dokuments (mit CI-Paket in dessen Absatzstilen). Ein Doppelklick wählt den Text, dann einfach lostippen.
- **Suchen:** Das Feld oben findet Layouts nach Name, Art und Anlass, zum Beispiel «3 Fotos», «randlos», «Zitat», «Visitenkarte» oder «QR-Rechnung».
- Der Stern auf einer Kachel nimmt ein Layout in die **Favoriten** auf; **Zuletzt verwendet** zeigt die zuletzt angewendeten Layouts.

Jede Gruppe zeigt die wichtigsten Layouts; **Alle anzeigen ›** öffnet die ganze Gruppe, **‹ Layouts** führt zurück. «Randlos» heisst: das Foto reicht bis an den Rand des Blatts (in den Anschnitt), so entsteht nach dem Zuschneiden kein weisser Rand.

### Layouts in «Fortgeschritten» {#dlg-insert-layout}

In «Fortgeschritten» und in den Perspektiven für Umsteiger öffnet **Einfügen > Layout …** dieselben Layouts im Dialog **Layout einfügen**: Suche, Gruppen, Favoriten und «Zuletzt verwendet» wie im Register. Ein Klick legt das Layout auf die aktuelle Seite und schliesst den Dialog; liegt auf der Seite schon etwas, fragt TANGENTA wie oben. **Schliessen** beendet den Dialog ohne Änderung. Ein Fotofeld füllen Sie so: Feld wählen, dann **Einfügen > Bild aus Datei …**. Dazu setzt das Layout grüne Hilfslinien an die Kanten seiner Felder: Fotos, Texte und eigene Objekte rasten mit **Ausrichten an > Hilfslinien** daran ein, auch wenn Sie ein Feld verschoben oder gelöscht haben. Die Linien gehören zum Layout: Ersetzt ein neues Layout die Seite, verschwinden sie mit, und **Rückgängig** nimmt Layout und Linien zusammen zurück. Eigene Hilfslinien bleiben.

### Fotocollage und Raster {#simple-layouts-photos}

Ein bis sechzehn Fotofelder: ein grosses Foto, zwei nebeneinander oder übereinander, ein grosses links oder rechts mit zwei daneben, drei Spalten, ein grosses Foto mit einem Streifen oder kleinen Fotos ringsum, ein Mosaik, ein Windrad aus fünf Feldern, eine Treppe aus drei Fotos, zwei versetzte Hochformate, drei runde Fotos, Raster mit vier bis sechzehn Feldern sowie drei oder vier schräge Polaroids. Viele gibt es auch randlos. Zwischen den Feldern bleibt überall derselbe Abstand.

### Foto und Text {#simple-layouts-phototext}

Ein Foto mit Titel und Text: Foto oben und Text darunter, Foto links und Text rechts, ganzseitiges Foto mit einem Titelfeld, Foto mit Bildunterschrift, zwei Fotos mit Titel, drei Fotos mit je einem Text, ein rundes Foto mit Text, eine Magazinseite mit zwei Textspalten, ein Schweizer Raster mit Randspalte, ein Porträt mit rundem Foto, ein Polaroid mit Text, ein Galeriefoto mit viel Weissraum, ein Fotostreifen, ein versetzter Titelkasten auf dem Foto und Text zwischen zwei Fotos. Dazu ein breites Foto mit zwei Textspalten, zwei Fotos nebeneinander mit Text darunter, ein Foto randlos rechts, drei Fotos untereinander, ein rundes Foto mit zentriertem Text, zwei Fotos mit Bildunterschrift, ein Foto randlos unten, ein Foto mit Zitat, ein Foto mit Aufzählung und zwei Fotos diagonal mit Texten.

### Text {#simple-layouts-text}

Seiten nur mit Text: Titel und Untertitel, Titel und Text, Titel mit zwei oder drei Spalten, ein Zitat, eine Liste und ein Programm mit Zeiten (Tabulator zwischen Zeit und Programmpunkt). Dazu asymmetrische Seiten mit Randspalte, grosse Schrift, Fragen und Antworten, drei nummerierte Schritte, zwei Artikel übereinander, zwei Listen im Vergleich und ein Titel unten mit viel Weissraum. Neu sind Titel mit vier Spalten, ein Aushang mit Datum und Ort, ein Kapitelanfang mit grosser Initiale, ein Hinweisblatt mit Kasten, Fragen links und Antworten rechts, ein Gedicht in schmaler Spalte, ein Inhaltsverzeichnis, drei Abschnitte mit Zwischentiteln, ein Wochenplan und ein Kontaktblatt mit vier Feldern.

### Mit Farbfläche {#simple-layouts-color}

Layouts mit einer Fläche in der Hauptfarbe des Dokuments (mit CI-Paket dessen Hausfarbe): Farbband oben, Foto mit Farbband unten, halb Foto und halb Farbe, Farbfläche links, eine Einladungskarte auf zart getöntem Grund, ein Foto auf einer Farbfläche, ein Zitat zwischen zwei Fotos, ein Foto auf einer versetzten Farbfläche, ein schmaler Farbstreifen, ein Titelkasten mitten auf dem Foto, ein farbiger Rahmen, eine Farbecke, ein Schachbrett aus Fotos und Farbflächen, drei Farbkarten, ein Farbetikett und ein Farbband quer über dem Foto. Dazu eine Treppe aus Farbflächen über dem Foto, ein Raster aus Fotos und Farbe, eine Farbsäule zwischen zwei Fotos, ein Rahmen aus Farbleisten, drei Farbbänder oben, eine dunkle Fläche mit Foto, zwei Fotos über einer Farbfläche, zwei Farbflächen neben dem Foto, ein kleines Foto auf grosser Farbfläche, ein Titelkasten oben links auf dem Foto, ein Foto zwischen zwei Farbflächen, drei Fotos über einem Farbstreifen, ein Zitat auf Farbe, vier Farbstreifen am Rand und eine dunkle Fläche mit zwei Textspalten. Die Texte auf der Farbfläche sind hell. Die Farbe ändern Sie wie bei jedem Objekt in der [Kontextleiste](#simple-context).

### Layouts nach Anlass {#simple-layouts-occasions}

Weitere Kategorien richten eine Seite für einen bestimmten Zweck ein: **Flyer**, **Plakat**, **Einladung**, **Glückwunschkarte**, **Visitenkarte**, **Brief**, **Rechnung und Offerte**, **Menükarte**, **Social Media** und **Präsentation**. Es sind Anordnungen aus Platzhaltern, keine fertigen Vorlagen: Fotofelder, Mustertexte, Linien und Farbflächen im Satzspiegel, mit Abstand zum Rand. Jede Kategorie bietet 18 bis 31 verschiedene Anordnungen, zum Beispiel Schweizer Raster, Magazintitel, geteilte Seiten, Farbrahmen, Polaroids und runde Fotos, Preislisten, Programme mit Zeiten, Gutschein, Rechnung nach Aufwand, Zahlungserinnerung, Lieferschein, Festmenü, Team- und Zeitplanfolien, Faltkarten, Karten mit Fotofächer, Visitenkarten mit Foto oder Farbecke, Briefe mit Logo-Feld oder Randspalte, Kennzahl-, Meilenstein- und Paketfolien.

- Jedes Layout ist für bestimmte Formate gedacht, etwa «Visitenkarte 85 × 55 mm» oder «Folie 16:9 oder 4:3»; der Tooltip der Kachel nennt sie. Die Layouts für die Ausrichtung Ihrer Seite (hoch, quer, quadratisch) stehen in jeder Kategorie vorne. Auf anderen Formaten passen sie sich trotzdem an.
- **Brief** und **Rechnung und Offerte** setzen die Adresse nach Schweizer Norm (SN 010130) rechts ins Fenster des Couverts C5/C6: 118 mm vom linken und 50 mm vom oberen Rand. **Rechnung mit QR-Rechnung** bringt unten den Zahlteil mit Empfangsschein (210 × 105 mm), mit Zahlungsempfänger, Währung und Sprache aus **Extras › Optionen › Global › QR-Rechnung**; die übrigen Felder enden darüber. Auf einer Seite, die kleiner als A4 hoch ist, fehlt der Zahlteil.
- Farben und Schriften folgen dem Stil des Dokuments (Farbrollen im Register **Marke**) bzw. dem CI-Paket.
- Alle Texte sind als Mustertext markiert: [Vor dem Druck prüfen](#simple-print-check) meldet sie, bis Sie sie ändern.

## Elemente {#simple-elemente}

Das Register **Elemente** enthält alles, was Sie zum Gestalten brauchen. Oben steht ein Suchfeld, darunter folgen die Abschnitte **Formen**, **Linien**, **Striche und Akzente**, **Grafiken**, **KI-Bilder** (siehe [Bild mit KI erzeugen](#simple-elemente-ai)), **Symbole**, **Abzeichen und Sticker**, **Rahmen und Raster**, **Tabellen**, **Diagramme**, **Hintergründe**, **Mockups** und **Mehr**. Jeder Abschnitt zeigt die wichtigsten Elemente; **Alle anzeigen ›** öffnet den ganzen Abschnitt, **‹ Elemente** führt zurück zur Übersicht.

Klicken Sie ein Element an, kommt es in die Mitte der sichtbaren Seite; ziehen Sie es, kommt es an die Stelle, an der Sie loslassen. Die Farben richten sich nach dem Dokument: Ist ein CI-Paket verknüpft, nimmt TANGENTA dessen Hauptfarbe. Ändern Sie die Farbe danach in der [Kontextleiste](#simple-context).

**Favoriten und zuletzt verwendet:** Der Stern, der beim Überfahren oben rechts auf einer Kachel erscheint, nimmt das Element in die **Favoriten** auf; sie stehen zuoberst im Register. Darunter zeigt **Zuletzt verwendet** die Elemente, die Sie zuletzt eingefügt haben.

**Suchen:** Tippen Sie ins Feld **Formen, Symbole, Sticker … suchen**. Die Treffer kommen nach Art geordnet, die besten zuerst. Gesucht wird in den Namen auf Deutsch und auf Englisch, auch ohne Umlaute: «Telefon», «phone», «Pfeil», «Herz» oder «Sale». In einem geöffneten Abschnitt sucht das Feld **In «…» suchen** nur dort. Findet die Suche nichts, schlägt das Register **Bild mit KI erzeugen: «…»** vor: Ein Klick öffnet den Dialog mit dem Suchwort als Beschreibung (siehe [Bild mit KI erzeugen](#simple-elemente-ai)).

### Formen {#simple-elemente-shapes}

Rund 290 Formen in 16 Gruppen: **Einfache Formen**, **Polygone** (Fünf- bis Zwölfeck, auch abgerundet), **Sterne und Siegel** (4 bis 24 Zacken, Explosionen, Bogen- und Wellensiegel, Rosetten), **Pfeile** (Block-, Winkel-, Bogen-, Kreis- und Wendepfeile), **Flussdiagramm**, **Sprechblasen**, **Wolken**, **Herzen**, **Banner und Bänder**, **Tropfen**, **Zahnräder**, **Sternkreuze**, **Blumen und organische Formen**, **Abstrakte Formen**, **Kreuze und Plus** und **Rahmenformen**.

**Alle anzeigen ›** zeigt jede Gruppe in einer Reihe; **Alle … ›** neben dem Gruppennamen öffnet die ganze Gruppe, **‹ Formen** führt zurück zu allen Gruppen. Die Suche findet Formen auf Deutsch und auf Englisch, auch über den Namen der Gruppe: «Zahnrad», «gear», «Wolke», «Siegel», «Flussdiagramm».

Formen bleiben bearbeitbar. Polygone und Sterne behalten ihre Ecken und Zacken, Rechtecke ihre Ecken (**Ecken** in der Kontextleiste), Sprechblasen und Pfeile aus den perfekten Formen ihren Griff; alle anderen sind Kurven. Jede Form kommt in der Hauptfarbe des Dokuments; die Farbe ändern Sie in der Kontextleiste unter **Füllung**, alle übrigen Eigenschaften unter **Mehr …**. Die perfekten Formen finden Sie auch im [Werkzeug](03-werkzeuge.md#tool-shapes).

### Linien {#simple-elemente-lines}

| Gruppe | Elemente |
|---|---|
| **Linien** | durchgezogen, gestrichelt (kurz, lang), gepunktet, Strichpunkt, dick, Haarlinie, Doppellinie |
| **Linien mit Pfeil** | gefüllte und offene Spitzen, schlanke Spitze, Widerhaken, Doppelspitze, halbe Spitze, gestrichelte und gepunktete Pfeile |
| **Linienenden** | Punkte, Ringe, Quadrate und Rauten (gefüllt und offen), Masslinie, Punkt und Pfeil |
| **Geschwungen und gewinkelt** | geschwungene Linie und geschwungener Pfeil, Bogen, Winkel- und Stufenpfeil, Wellen- und Zickzacklinie, Schleifenpfeil |
| **Handgezeichnete Linien** | Pinsel-Unterstriche, feine Haarlinien, Bleistift- und Kreidestriche, Kringellinien, Striche mit Aufschwung, gestaffelte Striche, Swooshes, Trenn- und Zierlinien (auch mit Kringel in der Mitte) |

Die handgezeichneten Linien sind dieselben wie unter [Striche und Akzente](#simple-elemente-strokes); die Übersicht der Linien zeigt in der zweiten Reihe vier davon.

Ist eine Linie ausgewählt, zeigt die [Kontextleiste](#simple-context) neben **Farbe** und **Stärke** die Knöpfe **Strichart** (durchgezogen, gestrichelt, gepunktet) und **Linienenden**. Diese bieten oben die schnelle Wahl (ohne Pfeil, Pfeil am Ende, am Anfang, an beiden Enden), darunter für **Anfang** und **Ende** einzeln alle Linienenden: Pfeile offen und gefüllt, Kreis, Ring, Quadrat, Raute (gefüllt und offen), Querstrich und Punkt. Das gilt für jede Linie, auch für eine selbst gezeichnete.

### Striche und Akzente {#simple-elemente-strokes}

Rund 135 Striche, die aussehen wie von Hand gezogen: **Unterstreichungen** (darunter feine Haarlinien, Kringellinien, Striche mit Aufschwung und gestaffelte Striche), **Pinselstriche und Swooshes**, **Trennlinien und Zierlinien**, **Handgezeichnete Pfeile**, **Kreise und Markierungen** (eingekreist, abgehakt, Ausrufezeichen, Funken) sowie **Klammern und Rahmen**. Dazu die Pinselstriche mit künstlerischem Strich: Pinselstrich, Unterstreichung, Schwung, Eingekreist, Textmarker und Pinselwelle.

Ein Strich ist eine gefüllte Fläche: Er färbt sich in der Kontextleiste unter **Füllung** um und wächst beim Vergrössern mit.

> **Tipp:** «Eingekreist» und «Textmarker» heben ein Wort auf einem Plakat hervor: Ziehen Sie den Strich über das Wort und legen Sie ihn mit **Position > Nach hinten** (oder mit der rechten Maustaste: **Ebene > Nach hinten**) hinter den Text.

### Grafiken {#simple-elemente-graphics}

Über 9000 farbige Grafiken aus drei freien Sammlungen: Smileys, Herzen, Menschen und Gesten, Tiere, Pflanzen, Essen und Getränke, Fahrzeuge, Musik, Büro und Technik, Symbole, Flaggen und die Logos bekannter Marken. **Alle anzeigen ›** zeigt sie nach Themen geordnet, je mit einer Reihe Beispiele und eigenem **Alle anzeigen ›**. Dazu kommen Themen für Anlässe: **Feste und Feiern**, **Weihnachten und Winter**, **Ostern und Frühling**, **Fasnacht und Party**, **Schweiz und 1. August** und **Schule und Lernen**.

In einem Thema wählen Sie oben den Stil:

| Stil | Aussehen | Sammlung |
|---|---|---|
| **Plastisch** | weiche Verläufe, Licht und Schatten | Microsoft Fluent Emoji (MIT-Lizenz) |
| **Gezeichnet** | klare Farben mit schwarzer Kontur, wie gezeichnet | OpenMoji (CC BY-SA 4.0) |
| **Flach** | klare Farben ohne Kontur | Microsoft Fluent Emoji (MIT-Lizenz) |
| **Logos** | Logos von Social Media und Marken in der Markenfarbe | Simple Icons (CC0) |

Suchen Sie auf Deutsch oder Englisch nach dem, was die Grafik zeigt: «Herz», «Katze», «Pizza», «Geschenk», «Weihnachtsbaum», «dog» oder «Schweiz» für die Schweizer Flagge. Logos finden Sie über den Namen der Marke, etwa «Instagram», «WhatsApp» oder «YouTube».

Eine Grafik kommt als Vektorobjekte mit ihren eigenen Farben auf die Seite: Sie bleibt beim Vergrössern scharf und druckt sauber. Konturen und weiche Lichter wachsen beim Einfügen mit. Ein Logo ist eine einzige Form in der Farbe der Marke; ändern Sie sie wie bei jeder Form mit **Füllung**.

#### Farben ändern {#simple-graphics-colors}

Wählen Sie eine mehrfarbige Grafik aus, zeigt die Kontextleiste statt **Füllung** den Knopf **Farben ändern** mit den Hauptfarben der Grafik. Ein Klick öffnet die Farben einzeln; klicken Sie eine an und wählen Sie die neue Farbe. Hellere und dunklere Töne derselben Farbe (Schattierungen und Verläufe) ändern sich mit, die übrigen Farben bleiben. Jede Änderung lässt sich mit **Rückgängig** zurücknehmen. Das gilt auch für andere Gruppen aus mehreren Farben.

> **Hinweis zu den Lizenzen:** Die Grafiken dürfen Sie frei verwenden, auch für Verkaufsdrucksachen. Wer eine Grafik von OpenMoji weitergibt, nennt die Quelle, zum Beispiel «Grafik: OpenMoji, CC BY-SA 4.0». Logos sind Marken ihrer Inhaber: Verwenden Sie sie nur, wo die Marke gemeint ist (etwa «Folgen Sie uns auf Instagram»), und beachten Sie die Richtlinien der Marke. Die Lizenztexte liegen beim Programm (LICENSE-FluentEmoji.txt, LICENSE-OpenMoji.txt, LICENSE-SimpleIcons.txt).

Die Grafiken stehen in einer eigenen Datei neben dem Programm (graphics/graphics.pack, rund 11 MB). Fehlt sie, zeigt der Abschnitt einen Hinweis; reparieren Sie dann die Installation.

### Bild mit KI erzeugen {#simple-elemente-ai}

Findet sich kein passendes Foto und keine Grafik, malt eine KI ein Bild nach Ihrer Beschreibung: ein Foto, eine Illustration, ein Aquarell oder eine flache Grafik.

So öffnen Sie den Dialog **Bild mit KI erzeugen**:

| Wo | Was |
|---|---|
| Register **Elemente**, Abschnitt **KI-Bilder** (nach den Grafiken) | der grosse Knopf **Bild mit KI erzeugen …**; die beiden Beispiele darunter öffnen den Dialog mit diesem Satz |
| Suche im Register **Elemente** oder [Bildersuche](#simple-bildersuche) ohne Treffer | **Bild mit KI erzeugen: «…»** mit dem Suchwort als Beschreibung |
| Register [KI](#simple-ki) | **Bild mit KI erzeugen** |
| [Kontextleiste](#simple-context) eines leeren Fotorahmens | **KI-Bild …**: das Bild entsteht gleich im Seitenverhältnis des Rahmens |

1. Beschreiben Sie, was das Bild zeigen soll, zum Beispiel «Bergsee mit Alpenpanorama im Herbst». Deutsch genügt.
2. Klicken Sie einen **Stil** an: **Foto**, **Illustration**, **Aquarell**, **Flach**, **3D**, **Zeichnung**, **Ölgemälde** oder **Comic**.
3. Das **Seitenverhältnis** ist schon passend gewählt: wie der ausgewählte Fotorahmen, wie das ausgewählte Bild, sonst wie die Seite. Unter **Varianten** wählen Sie 1, 2, 3 oder 4 Bilder.
4. Klicken Sie **Bilder erzeugen** und dann die beste Variante.
5. **Einfügen** setzt sie mitten auf die Seite (im Seitenverhältnis der Seite seitenfüllend), **In den Rahmen setzen** in den ausgewählten Fotorahmen, **Bild ersetzen** anstelle des ausgewählten Bildes. Das ist ein Rückgängig-Schritt.

Über dem Knopf steht, an welchen Anbieter Ihre Beschreibung geht; abgerechnet wird dort nach Verbrauch, jede Variante ist ein eigenes Bild. Dafür braucht es einen KI-Zugang zu OpenAI oder Google Gemini mit API-Schlüssel; fehlt er, führt **KI einrichten …** zu den Optionen.

> **Für den Druck:** Ein Bild der KI hat rund 1000 bis 1500 Pixel, auf einem A4-Flyer etwa 125 dpi. Lassen Sie den Haken **Danach die Auflösung für den Druck erhöhen** gesetzt: Nach dem Einsetzen öffnet sich [Auflösung mit KI erhöhen](08-bitmaps.md#dlg-ai-upscale) mit dem neuen Bild, das auf Ihrem Rechner und ohne Kosten auf 300 dpi hochrechnet.

Herkunft und Beschreibung stehen danach im Namen des Bildes (Register **Ebenen**), die Beschreibung auch als Alternativtext. Alle Einstellungen im Einzelnen: [Bild mit KI erzeugen](08-bitmaps.md#dlg-ai-generate).

### Symbole {#simple-elemente-icons}

Über 5000 Symbole aus der freien Sammlung **Tabler Icons** (MIT-Lizenz): Telefon, Mail, Ort, Uhr, Kalender, Person, Haus, Auto, Herz, Pfeile und viele mehr. In **Alle anzeigen ›** wählen Sie oben **Umriss** (Linien) oder **Gefüllt** und unter **Alle Kategorien** eine Kategorie.

Ein Symbol kommt als Vektorkurven auf die Seite, in der Textfarbe des Dokuments oder der CI-Farbe. Vergrössern Sie ein Umriss-Symbol, wächst die Strichstärke mit, das Symbol behält sein Aussehen.

> **Tipp:** Suchen Sie nach dem, was das Symbol zeigt, nicht nach dem Zweck: «Telefon» statt «Kontakt», «Ort» oder «Karte» für eine Adresse.

### Abzeichen und Sticker {#simple-elemente-stickers}

Rund 90 fertige Hingucker für Plakate und Flyer, nach Gruppen geordnet: **Siegel und Qualität** («Neu», «Garantie», «Geprüft», «Premium», «Bio»), **Bänder und Ecken** (Schwalbenband, Bogenband, Fahne, Lesezeichen), **Etiketten und Anhänger** (Preisschild, Geschenkanhänger, Namensschild, Ticket), **Hinweise und Schilder**, **Stempel** («Bezahlt», «Erledigt», «Original», «Muster», «Entwurf»), **Preise und Aktionen** («Sale», «−30 %», «2 für 1», «Black Week», «Gratis Versand»), **Sprechblasen und Social** («Hallo!», «Gefällt mir», «Live», «Abonnieren»), **Anlässe und Saison** (Jubiläum 10, 25 und 50 Jahre, Neujahr, Ostern, Herbst, Winter, Weihnachten, «Neu eröffnet») und **Bewertung und Auszeichnung** (5 Sterne, Medaillen für Platz 1 bis 3, Pokal, «Gewinner», «Testsieger»).

Ein Sticker ist eine Gruppe aus Formen und Text. Den Text ändern Sie mit einem Doppelklick, die Farbe in der Kontextleiste. Die Texte erscheinen in der Sprache der Oberfläche.

### Rahmen und Raster {#simple-elemente-frames}

**Fotorahmen** sind leere Rahmen für ein Foto, rund 340 in elf Gruppen:

| Gruppe | Rahmen |
|---|---|
| **Einfache Formen** | Kreis, Quadrat, abgerundet, Oval, Bogen, Sechseck, Stern, Herz, Dreieck, Raute, Kapsel, Tropfen, Wolke, Sprechblase, Siegel, Wappen, Ticket; dazu Squircle, weiche Formen, Torbogen und Doppelbogen mit Rand, Fahne, Schräg, Welle oben, Kiesel und Bohne … |
| **Film und Foto** | Polaroid, Sofortbild quer und gestapelt, Filmstreifen, Negativ, Dia, Fotostreifen, Abzug mit weissem Rand, Fotoecken, Briefmarke, Kontaktabzug, Passepartout, Bilderrahmen aus Holz, Ausweiskarte, Foto an Klammer |
| **Geräte** | Handy (auch quer und mit Taste), Tablet, Laptop, Bildschirm, Bildschirm mit Kinn, Uhr, Browserfenster, Fernseher, Handheld-Konsole, Digitalkamera, Tablet mit Tastatur, Leinwand auf Stativ: der Bildschirm ist der Rahmen |
| **Papier** | gerissenes Papier, Papierstreifen, Foto mit Klebeband, gewellte Ecke, Eselsohr, Notizzettel mit Nadel, Papierstapel, Büttenrand, Papier mit Wellen- und Zackenrand, Foto mit Pinnadel, Foto im Umschlag |
| **Blumen**, **Farbkleckse** | Blüten, Kleeblatt, Vierpass; organische Formen mit einem Farbklecks in der Haupt- oder Zweitfarbe dahinter |
| **Retro** | Zierrahmen oval und mit Bögen, Art déco, Doppelrahmen, Kartusche, Fensterbogen, Punktekranz, Vintage-Etikett, Strahlen, Wellenrand, Regenbogen, Streifen, Schachbrett, Fernseher, Kamera und Kassette |
| **Feste und Anlässe** | Christbaumkugel, Zackenstern, Herz mit Rand, Doppelherz, Osterei, Geschenkanhänger, Kranz, Luftballon, Wimpelkette, Weihnachtsbaum, Schleife |
| **Collagen** | mehrere Fotorahmen in einer Form: schräg geteilt, Kreise, Waben, Bogenreihe, Formenmix, Dreiecke, Magazin und Treppe |
| **Buchstaben**, **Zahlen** | A bis Z und 0 bis 9 in einer fetten Schrift: das Foto füllt das Zeichen |

Ornamente, Farbkleckse und Gerätefarben gehören zum Rahmen: Wählen Sie ihn aus und ändern Sie die Farbe in der Kontextleiste. Ein leerer Rahmen zeigt «Foto hierher ziehen».

**Raster und Collagen** teilen die Seite in 2 bis 25 Felder, rund 165 Anordnungen nach Feldzahl geordnet: gleichmässige Raster, ein grosses Feld mit kleinen daneben, Mosaike und Windräder, zum Beispiel «Raster: 2 × 2» oder «Raster: 5 Felder, Variante 3». Das Raster füllt die Seite innerhalb der Ränder, mit einem kleinen Abstand zwischen den Feldern. Jedes Feld ist ein Fotorahmen. Ganze Seiten mit Text und Bild finden Sie unter [Vorlagen](#simple-vorlagen).

So kommt ein Foto in den Rahmen:

- Ziehen Sie ein Foto aus dem Register **Fotos**, aus dem Datei-Explorer oder vom Desktop auf den Rahmen.
- Oder wählen Sie den Rahmen aus und klicken Sie dann im Register **Fotos** auf ein Foto.

Das Foto füllt den Rahmen und ist mittig gesetzt. Ein Doppelklick auf den Rahmen wählt das Foto darin aus: Jetzt verschieben oder vergrössern Sie es, bis der richtige Ausschnitt zu sehen ist. Technisch ist der Rahmen ein [SuperClip](07-effekte.md#superclip).

### Tabellen {#simple-elemente-tables}

Knapp 60 fertig gestaltete Tabellen, nach Zweck geordnet. Jede hat einen farbigen Kopf, viele dazu Streifen, farbige Etiketten, verbundene Felder über mehrere Zeilen oder Spalten, einen Kopf in zwei Ebenen oder eine hervorgehobene Summenzeile. Ersetzen Sie die Beispieltexte einfach durch Ihre eigenen.

| Gruppe | Tabellen |
|---|---|
| **Start** | leere Tabellen in sechs Stilen: Kopfzeile und Linien, Streifen, Schlicht, Titel und Kopfzeile, Abgerundet, Mit Rahmen |
| **Nachverfolgen** | Bestandsliste (mit Bildern), Kontaktliste, Interessenten, Bestellungen, Mitgliederliste |
| **Berechnung** | Budget, Kostentabelle, Rechnungspositionen (mit MWST), Sparplan, Spesenabrechnung, Offerte mit Rabatt, Quartalsbericht, Jahresbudget, Vereinskasse, Inventar mit Wert, Kennzahlen mit Vorjahr, Fahrtenbuch, Mitgliederbeiträge, Zeiterfassung, Stundenzettel, Lohnabrechnung, Soll-Ist-Vergleich |
| **Aufgaben** | Aufgaben-Tracker, Checkliste, Projektplan, Anlass planen |
| **Planen** | Wochenplan, Tagesplan, Stundenplan, Menüplan, Dienstplan, Monatskalender, Einsatzplan mit Blöcken, Terminplan mit Balken, Tagungsprogramm, Stundenplan mit Doppellektionen |
| **Bildung** | Anwesenheitsliste, Notenliste, Hausaufgaben, Zeugnis mit Durchschnitt |
| **Preise** | Preisliste, Angebote vergleichen, Getränkekarte, Pakete, Preisliste mit Gruppen, Vergleich mit Häkchen |
| **Gestaltet** | Rangliste, Nährwerte, Projektkosten nach Phasen, Kennzahl-Karten, Auslastung (Farbskala), Spielabend |

- **Text ändern:** Doppelklick in eine Zelle und tippen, wie bei jeder [Tabelle](03-werkzeuge.md#tool-table).
- **Verbundene Felder:** Quartalsbericht, Stundenzettel und Soll-Ist-Vergleich haben einen Kopf in zwei Ebenen, Jahresbudget, Zeugnis und Projektkosten fassen Zeilen zu einer Gruppe zusammen, Stundenplan, Einsatzplan und Terminplan zeigen Doppellektionen, Schichten und Balken als ein Feld. Weitere Zellen verbinden Sie wie in jeder [Tabelle](03-werkzeuge.md#tool-table) mit **Zellen verbinden** im Menü **Tabelle**.
- **Summen rechnen selbst:** In Budget, Kostentabelle, Rechnung, Offerte (Rabatt, MWST 8,1 % und Total), Quartalsbericht, Inventar, Kennzahlen, Zeiterfassung, Lohnabrechnung, Rangliste, Sparplan, Spesen und Noten stehen Formeln wie `=SUMME(B3:B7)` oder `=MITTELWERT(B3:D3)`. Ändern Sie eine Zahl, stimmt die Summe sofort. Beträge erscheinen als Währung, zum Beispiel «CHF 2’000.00». Zahlen und Währung richten sich nach den Regionseinstellungen von Windows, nicht nach der Sprache der Oberfläche: Ist die Region Deutschland eingestellt, steht derselbe Betrag als «2.000,00 €». Die Währung ist Euro oder US-Dollar, wo die Region sie verwendet, sonst Franken.
- **Etiketten:** Status wie «Erledigt», «In Arbeit» oder «Offen» und Kategorien stehen auf einer farbigen Marke. Den Text tippen Sie wie sonst; die Farbe der Marke ist die Füllfarbe der Zelle.
- **Bildzellen:** In der Bestandsliste zeigt die Spalte **Bild** leere Bildfelder. Ziehen Sie ein Foto darauf, oder wählen Sie die Tabelle aus und klicken Sie im Register **Fotos** auf ein Foto: Es füllt das nächste leere Feld.

**Stil ändern:** Ist eine Tabelle ausgewählt, zeigt die [Kontextleiste](#simple-context) **Stil**, **Farbe** und **Linien**.

| Knopf | Wirkung |
|---|---|
| **Stil** | **Linien**, **Streifen**, **Streifen und Linien**, **Abgerundet**, **Rahmen**, **Gitter**, **Nur Kopflinie** oder **Schlicht (ohne Farbe)**; darunter **Titelzeile**, **Kopfzeile**, **Streifen**, **Summenzeile**, **Erste Spalte hervorheben** und **Ecken abrunden** ein- und ausschalten, **Akzentfarbe …** |
| **Farbe** | die Akzentfarbe: Titel und Kopf kräftig, Streifen und Summenzeile hell getönt |
| **Linien** | Farbe der Linien zwischen den Zeilen |

Ein anderer Stil ändert nur das Aussehen; Titel, Kopf und Summenzeile bleiben. Neue Zeilen nehmen den Stil gleich an. Eine eigene Farbe, die Sie einer Zelle geben, geht dem Stil vor. Ist ein CI-Paket verknüpft, kommen neue Tabellen in der Hauptfarbe des CI. In «Fortgeschritten» finden Sie dasselbe Menü unter **Tabellenstil** in der Eigenschaftsleiste.

### Diagramme {#simple-elemente-charts}

Eine Galerie mit Vorlagen in sechs Gruppen. Jede Vorlage ist ein echtes Diagramm mit passenden Beispieldaten:

| Gruppe | Vorlagen |
|---|---|
| **Säulen und Balken** | Säulen, Balken, Säulen gruppiert, Balken gruppiert, Säulen gestapelt, Balken gestapelt, Säulen 100 %, Balken 100 % |
| **Linien** | Linie, Linie mit Punkten, Mehrere Linien, Geglättete Linien |
| **Kreis und Ring** | Kreis, Ring, Halbring, Halbkreis |
| **Flächen** | Fläche, Flächen gestapelt, Fläche geglättet |
| **Fortschritt** | Fortschritt, Fortschrittsbalken, Tacho |
| **3D** | 31 Vorlagen: Säulen 3D (einfach, gruppiert, gestapelt, 100 %), Zylinder (einfach, gruppiert, gestapelt), Kegel und Pyramiden (einfach, gestapelt), Balken 3D (einfach, gruppiert, gestapelt, 100 %), Balken als Zylinder, Kegel oder Pyramiden, Kreis 3D (auch herausgezogen und hervorgehoben), Ring 3D (auch herausgezogen), Halbring 3D, Halbkreis 3D, Flächen 3D (hintereinander, gestapelt, 100 %, geglättet), Linien 3D (auch geglättet) |

- Ein Klick fügt das Diagramm in die Mitte der sichtbaren Seite ein, Ziehen legt es an die Stelle, an der Sie loslassen.
- **Daten hinzufügen** (oben in **Alle anzeigen ›**) öffnet [Diagrammdaten](04-objekte.md#dlg-chart): Art wählen und eigene Zahlen eintippen oder aus Excel und Calc einfügen.
- Die Zahlen eines eingefügten Diagramms ändern Sie mit **Daten bearbeiten …** in der Kontextleiste oder mit einem Doppelklick auf das Diagramm.
- **100 %** zeigt je Kategorie die Anteile: jede Säule reicht bis 100 %. **Halbring**, **Halbkreis** und **Tacho** zeichnen den Kreis nur zur Hälfte, von links über oben nach rechts.
- **3D** zeigt Säulen und Balken als Körper vor Boden und Rückwand, Kreis und Ring geneigt mit Seitenwand, Flächen und Linien als Bänder hintereinander. Die Beschriftungen bleiben flach und gut lesbar. Jedes Diagramm (ausser Fortschritt) lässt sich auch nachträglich über **3D** in der Kontextleiste räumlich zeigen: dort wählen Sie auch die Körperform (Quader, Zylinder, Kegel, Pyramide), die Neigung und bei Kreis und Ring **Stücke herausziehen**.

Alles Weitere steht unter [Diagramme](04-objekte.md#charts) und [Diagrammdaten](04-objekte.md#dlg-chart).

### Hintergründe {#simple-elemente-backgrounds}

Ein Klick legt einen Hintergrund auf die aktuelle Seite: **Farben** (zuerst die Farben des Dokuments bzw. des CI, dann 66 helle, mittlere und dunkle Grundtöne), **Farbverläufe** (darunter «Verlauf in der Hauptfarbe» und «Verlauf Haupt- und Zweitfarbe», dazu über 70 abgestimmte Verläufe und Lichtkreise) und 36 **Muster** wie Punkte, Streifen, Karos, Rauten und Wellen: die einen zart in der Hauptfarbe des Dokuments, die anderen in festen Farbwelten wie Sand, Salbei, Himmel, Rosé, Nacht oder Kreide.

- Der Hintergrund bedeckt die ganze Seite samt Anschnitt.
- Er liegt zuunterst auf der Ebene «Hintergrund» und ist gesperrt. So verschieben Sie ihn nicht aus Versehen, wenn Sie auf der Seite klicken.
- Ein anderer Hintergrund ersetzt den bisherigen. Die Kachel des aktuellen Hintergrunds ist markiert, solange Sie ihn nicht verändert haben.
- **Hintergrund entfernen** (erster Eintrag) nimmt ihn wieder weg.

**Hintergrund anpassen:** Klicken Sie auf eine Stelle der Seite, an der nur der Hintergrund liegt. Er ist dann gewählt: Ein farbiger Rahmen um die Seite zeigt es. Er bleibt gesperrt: Die Pfeiltasten verschieben ihn nicht, und Ziehen zieht wie gewohnt einen Auswahlrahmen auf. Die [Kontextleiste](#simple-context) zeigt nun die Gruppe **Hintergrund**:

| Knopf | Wirkung |
|---|---|
| **Farbe** | bei einer Farbe: die Farbe des Hintergrunds; unter **Farbverläufe** auch ein Verlauf |
| **Farbe 1**, **Farbe 2**, **Richtung** | bei einem Verlauf: seine beiden Farben und die Richtung (**Von oben**, **Diagonal**, **Von links**, **Kreisförmig**); unter **Farbverläufe** ein anderer Verlauf |
| **Muster**, **Grund**, **Grösse** | bei einem Muster: die Farbe des Musters, die Grundfarbe dahinter und die Grösse der Kachel |
| **Transparenz** | wie bei anderen Objekten, 0 % = deckend |
| **Ändern …** | öffnet **Elemente › Hintergründe**; ein Klick auf eine Kachel ersetzt ihn, er bleibt gewählt |
| **Lösen** | macht ihn zu einem gewöhnlichen Objekt an derselben Stelle, zuunterst auf der Seite. Danach lässt er sich verschieben, skalieren und drehen |
| **Entfernen** | nimmt ihn weg (auch mit `Entf`) |

Jede Änderung ist ein Rückgängig-Schritt. `Esc` oder ein Klick auf ein anderes Objekt hebt die Wahl auf. Auch das [Kontextmenü](#simple-contextmenu) einer leeren Stelle bietet **Hintergrund bearbeiten** und **Hintergrund entfernen**. Die Farben über die [Marke](#simple-marke-styles) umzufärben geht weiterhin.

### Mockups {#simple-elemente-mockups}

Ein **Mockup** zeigt Ihr Design auf einem Foto: den Flyer in zwei Händen, die Visitenkarte zwischen den Fingern, das Plakat im Rahmen an der Wand, die Website auf dem Laptop, das Etikett auf der Tasse. So sehen Sie und Ihre Kunden, wie das Ergebnis gedruckt wirkt, bevor es in die Druckerei geht.

Die Fotos sind nach Gruppen geordnet:

| Gruppe | Fotos |
|---|---|
| **Print** (27) | Flyer in Händen, vor heller Wand, auf dem Schreibtisch, in der Altstadt, als Stapel und an der Pinnwand; A4-Blatt; Postkarten; Visitenkarten zwischen den Fingern, hochkant, als Stapel sowie vorne und hinten; Grusskarte; Einladung mit Umschlag; Buch; Magazin; Broschüre; Notizbuch; Speisekarte; Briefpapier mit Umschlag; Wandkalender; runde und eckige Aufkleber; Eintrittskarte; Sofortbild |
| **Geräte** (17) | Laptop, Smartphone (in der Hand, mit Daumen, quer, auf dem Schreibtisch, zwei nebeneinander), Tablet, Monitor, Fernseher, Smartwatch, Laptop und Smartphone zusammen |
| **Kleidung und Taschen** (12) | T-Shirt (weiss, schwarz, am Bügel, getragen), Kapuzenpullover, Sweatshirt, Stofftasche, Papiertasche, Schürze |
| **Verpackung** (15) | Tasse, Tasse in Händen, Honigglas, Weinflasche, Kosmetikflasche, Dose, Kerzenglas, Kaffeebecher (das Design folgt der Rundung); Kaffeebeutel, Versandkarton, Produktschachtel (Vorder- und Seitenfläche), Pizzaschachtel, Geschenkschachtel, Etikett auf dem Deckel, Tube |
| **Wand und Rahmen** (16) | Plakat im Rahmen, mit Klebeband, an der Backsteinmauer und mit Holzleisten; Bilderrahmen; Leinwand; drei Rahmen; Plakatwand; Haltestelle; Schaufenster; Roll-up; Kundenstopper; Türschild |

**Einfügen:** Klicken Sie ein Foto an. TANGENTA legt nach der aktuellen Seite eine neue Seite «Mockup» in der Grösse des Fotos an und setzt das Foto darauf. In der Fläche des Fotos liegt Ihre Seite, perspektivisch verzerrt und mit dem Licht des Fotos: Schatten und Lichter bleiben, Finger und Klebestreifen liegen über dem Design. Hat das Foto mehrere Flächen (zum Beispiel Vorder- und Rückseite zweier Visitenkarten), zeigt die zweite Fläche die nächste Seite.

- Sind beim Klicken Objekte ausgewählt, zeigt das Mockup nur diese Objekte, zum Beispiel ein Logo.
- Ziehen Sie ein Foto auf die Seite, kommt es an diese Stelle der aktuellen Seite statt auf eine neue.
- Ist ein Mockup ausgewählt, wechselt ein Klick auf ein anderes Foto nur das Foto; was es zeigt, bleibt. Liegt das Mockup allein auf seiner Seite, nimmt die Seite die Proportionen des neuen Fotos an (gleich lange Seite); sonst passt das neue Foto in die Fläche des alten.

**Es lebt mit:** Ändern Sie Ihre Seite, ändert sich das Mockup sofort mit. Ein Mockup wird mit dem Dokument gespeichert und kommt beim Herunterladen als PDF oder Bild in voller Auflösung mit. Am schnellsten erhalten Sie ein Bild des Mockups, wenn Sie die Seite «Mockup» als PNG oder JPG herunterladen.

In der Kontextleiste eines Mockups:

| Knopf | Wirkung |
|---|---|
| **Zeigt: Seite …** | Welche Seite in der Fläche liegt (bei mehreren Flächen die erste, die übrigen die folgenden Seiten) |
| **Füllen** / **Ganz zeigen** | Füllen bedeckt die Fläche ganz und schneidet ab, was übersteht; Ganz zeigen zeigt die ganze Seite mit weissem Rand |
| **Foto wechseln** | Anderes Foto, gleiche Seite |
| **In Bild umwandeln** | Das Mockup wird ein gewöhnliches Foto und ändert sich nicht mehr mit dem Design |

> **Tipp:** Passt das Seitenformat zum Foto (A5 hoch für den Flyer, 85 × 55 mm für die Visitenkarte), ist das Design ohne Rand und ohne Anschnitt zu sehen. Wählen Sie sonst **Ganz zeigen**.

Die Fotos wurden für TANGENTA mit einer Bild-KI erzeugt; sie zeigen keine echten Personen und keine Marken. Sie liegen in der Datei «mockups.tgm» neben dem Programm. Fehlt sie, zeigt der Abschnitt einen Hinweis; schon eingefügte Mockups bleiben erhalten, weil Foto und Flächen im Dokument stehen.

#### Mockup einfügen (Fortgeschritten) {#dlg-mockup}

In «Fortgeschritten» öffnet **Einfügen > Mockup …** denselben Katalog als Dialog: oben die Gruppe und ein Suchfeld, darunter die Fotos. Unter **Das Mockup zeigt:** wählen Sie eine Seite oder die gewählten Objekte, mit **Auf eine neue Seite nach der aktuellen (in der Grösse des Fotos)** entscheiden Sie, ob das Mockup eine eigene Seite erhält oder in die Mitte der aktuellen Seite kommt. Ein Doppelklick auf ein Foto fügt es sofort ein.

In der Eigenschaftsleiste eines Mockups stehen dieselben Einstellungen wie in der Kontextleiste von «Einfach»: welche Seite jede Fläche zeigt, **Füllen** oder **Ganz zeigen**, **Foto wechseln …** und **In Bild umwandeln**. Wie jedes Objekt lässt sich ein Mockup verschieben, skalieren, drehen und mit Transparenz oder Schatten versehen.

### Mehr {#simple-elemente-more}

Die vier Elemente stehen als Kacheln mit einer echten Vorschau und ihrem Namen darunter. Ein Klick wirkt wie folgt:

| Element | Wirkung |
|---|---|
| **Tabelle** | 3 × 3 Zellen in der Mitte der Seite, siehe [Tabelle](03-werkzeuge.md#tool-table) |
| **QR-Code** | Webadresse, Kontakt oder Text als QR-Code, siehe [QR-Code](07-effekte.md#dlg-qrcode) |
| **QR-Rechnung** | Schweizer Einzahlungsschein mit QR-Code, siehe [Schweizer QR-Rechnung](07-effekte.md#dlg-qrbill) |
| **Strichcode** | EAN-13 und andere; den Inhalt ändern Sie in der Kontextleiste, siehe [Strichcode](07-effekte.md#barcode) |

## Text {#simple-text}

| Knopf | Wirkung |
|---|---|
| **Überschrift hinzufügen** | grosser Titel |
| **Untertitel hinzufügen** | mittlere Grösse |
| **Fliesstext hinzufügen** | normaler Text für weitere Angaben |

Der neue Text kommt als **Textfeld** in die Mitte der Seite und ist ausgewählt. Doppelklicken Sie auf den Text, um ihn zu ändern. Schrift, Grösse, Farbe und Ausrichtung ändern Sie in der [Kontextleiste](#simple-context).

### Das Textfeld {#simple-textfeld}

Ein Textfeld bricht den Text an seiner Breite um, wie ein Absatz in einem Brief:

- **Tippen:** Wird eine Zeile zu lang, bricht der Text um, und das Feld wird höher. Löschen Sie Text, wird es wieder niedriger.
- **Breite ändern:** Ziehen Sie den Griff links oder rechts. Der Text bricht neu um; die Buchstaben bleiben, wie sie sind.
- **Grösser oder kleiner:** Ziehen Sie einen Eckgriff. Das Feld wächst samt Schrift, ohne verzerrt zu werden.
- **Drehen:** Ziehen Sie den runden [Drehgriff](#simple-handles) unter dem Feld.

Ein neues Textfeld ist so breit wie sein Mustertext, beim Buchstaben `T` mindestens halb so breit wie die Seite. Wird Ihr Text länger, ziehen Sie das Feld am Seitengriff breiter.

Texte aus älteren Dokumenten und aus manchen Vorlagen haben keinen Umbruch (Grafiktext): Jede Zeile ist so lang wie ihr Text. Ziehen Sie dort einen Seitengriff, wird der Text zum Textfeld in dieser Breite, mit derselben Schrift und Grösse. Ein Doppelklick bearbeitet beide Arten gleich.

Andere Vorlagen haben Textrahmen mit fester Höhe. Ändern Sie deren Text in «Einfach», wird der Rahmen zum Textfeld und wächst mit; so verschwindet kein Text unten im Rahmen. Rahmen mit mehreren Spalten und verknüpfte Rahmen behalten ihre feste Höhe.

> **Tipp:** In «Fortgeschritten» ist ein Textfeld ein Mengentextrahmen, dessen Höhe dem Text folgt, siehe [Textfelder mit automatischer Höhe](06-text.md#text-autoheight).

Hat das Dokument ein CI-Paket, nehmen die Texte dessen Absatzstile (Titel, Untertitel, Grundtext). Unter **Absatzstile des Dokuments** stehen alle Absatzstile als Muster: Ein Klick gibt dem ausgewählten Text diesen Stil; ist kein Text ausgewählt, fügt er einen neuen Text in diesem Stil ein.

> **Tipp:** Die Taste `T` fügt sofort einen Text ein, siehe [Buchstaben T, R, C und L](#simple-letters).

### Schriftkombinationen {#simple-text-combos}

Unter **Schriftkombinationen** stehen rund 100 fertige Textgestaltungen. Jede ist eine Gruppe aus Texten in zwei oder drei abgestimmten Schriften, manchmal mit einer Linie, einem Rahmen, einem Etikett oder einem Farbband. Sie sind nach Rubriken geordnet; jede Rubrik zeigt vier Gestaltungen, **Alle anzeigen ›** zeigt die ganze Rubrik, **‹ Alle Kombinationen** führt zurück.

| Rubrik | Beispiele |
|---|---|
| **Titel und Unterzeilen** | Schlagzeile mit Unterzeile, Titel mit Balken, Etikett oder Leuchtmarker, Kapitel, grosse Zahl |
| **Sale und Rabatte** | Sale dreifach, Prozent gross, Sale-Button, Sale-Band, Black Week, Ausverkauf, Rabatt-Etikett |
| **Preise und Angebote** | Preis, Preisschild, Preis im Kreis, 2 für 1, Neue Kollektion, Gratis-Lieferung, Gutschein |
| **Anlässe und Events** | Sommerfest, Festival, Eröffnung, Konzert, Wochenmarkt, Poolparty, Spieleabend, Lesung |
| **Einladungen und Save the Date** | Einladung, Du bist eingeladen, Save the Date mit Rahmen oder Datum, Abendessen, Geburtstag, Hochzeit |
| **Zitate und Hinweise** | Zitat, Zitat im Rahmen, Spruch, Wussten Sie?, Fakt in Zahlen, Wichtiger Hinweis, Notiz von Hand |
| **Speisekarten** | Tagesmenü, Kaffeekarte, Gerichte mit Preis, Mittagsmenü, Brunch, Happy Hour, Pizza, Desserts |
| **Öffnungszeiten und Infos** | Öffnungszeiten (auch als Tabelle), Geöffnet, Betriebsferien, Kontakt, Adresse, Reservation, WLAN, Wir stellen ein |
| **Etiketten** | Hausgemacht, Glasetikett, Natürlich-Siegel, Handgemacht, Neu, Manufaktur, Limitiert, Geschenkanhänger, Vegan |
| **Grüsse und Feiertage** | Willkommen, Danke, Frohe Weihnachten, Gutes neues Jahr |

Alle Texte sind Mustertexte: Solange Sie einen nicht ändern, meldet ihn [Vor dem Druck prüfen](#simple-print-check).

- **Anklicken** fügt die Gestaltung in die Mitte der Seite ein, höchstens drei Fünftel so breit wie die Seite. **Ziehen** legt sie an die Stelle, an der Sie loslassen. Beides ist ein Rückgängig-Schritt.
- **Text ändern:** Doppelklicken Sie auf einen Text in der Gruppe und tippen Sie Ihren eigenen.
- **Farben:** Die Gestaltungen kommen in den Farben des Dokuments (CI-Paket oder [Farbpalette](#simple-marke-styles)); ändern Sie sie danach mit **Farben ändern** in der Kontextleiste.
- **Schriften:** Ab Werk nimmt jede Gestaltung freie Schriften, die mit TANGENTA kommen. Hat das Dokument ein CI-Paket oder ein [Branding](#simple-marke-brandings), erscheint darüber der Schalter **In den Schriften des CI** bzw. **In den Schriften des Dokuments**: Eingeschaltet kommen die Titel in der Titelschrift, die übrigen Texte in der Textschrift. Erlaubt das CI keine fremden Schriften, ist der Schalter immer an.

Fehlt eine der vorgesehenen Schriften auf Ihrem Rechner, nimmt TANGENTA eine ähnliche, die installiert ist. Unter **Extras > Schriften installieren …** holen Sie die mitgelieferten Schriften nach.

## Fotos {#simple-fotos}

Das Register **Fotos** ist für Ihre eigenen Bilder:

- **Bild einfügen …** wählt eine Bilddatei auf Ihrem Computer. Ist ein Fotorahmen ausgewählt, kommt das Bild in diesen Rahmen; ist nichts ausgewählt und hat die Seite genau einen leeren Fotorahmen, kommt es dorthin.
- Ziehen Sie Bilder aus dem Datei-Explorer auf das Feld **Eigene Bilder hierher ziehen oder direkt auf die Seite**, oder gleich auf die Seite oder auf einen Fotorahmen.
- **Bilder im Dokument** zeigt die Bilder, die schon im Dokument sind (die der aktuellen Seite zuerst). Ein Klick fügt ein Bild noch einmal ein, Ziehen legt es an die Stelle oder in einen Fotorahmen. Ist ein Fotorahmen ausgewählt, kommt das Bild in den Rahmen.
- **Bilder im Internet suchen ›** öffnet das Register [Bildersuche](#simple-bildersuche).

## Bildersuche {#simple-bildersuche}

Das Register **Bildersuche** enthält die ganze [Bildersuche](10-bildersuche.md#dlg-image-search): freie Fotos und Symbole aus Wikimedia Commons, Openverse und weiteren Archiven, mit Urheber und Lizenz.

1. Tippen Sie ins Suchfeld, was auf dem Foto sein soll, zum Beispiel «Sonnenblume», und klicken Sie **Suchen**.
2. Klicken Sie ein Foto an: Es kommt in die Mitte der Seite. Oder ziehen Sie es an die gewünschte Stelle oder auf einen Fotorahmen.
3. Ist ein Fotorahmen ausgewählt, kommt das angeklickte Foto in den Rahmen. Ein Doppelklick zeigt das Foto gross.

Findet die Suche nichts, steht unter dem Hinweis **Bild mit KI erzeugen: «…»**: Die KI malt das Gesuchte (siehe [Bild mit KI erzeugen](#simple-elemente-ai)).

Unter **Fotos und Symbole** wählen Sie, was gesucht wird; **Quellen und Lizenzen** zeigt die Archive, den Schalter **nur frei verwendbare** und die Schlüssel. **Anzeigen:** blendet Treffer einzelner Archive aus, **Mehr laden** holt weitere Treffer, **Auflösung:** bestimmt, welche Fassung eingefügt wird. Urheber und Lizenz stehen danach im Namen des Bildes (Register **Ebenen** oder Objekt-Manager) und kurz in der Statusleiste. Einige Archive brauchen einen Schlüssel; wie Sie ihn eintragen, steht unter [Bildersuche](10-bildersuche.md#dlg-image-search).

> **Achtung:** Viele freie Lizenzen verlangen eine Namensnennung. Schreiben Sie den Nachweis auf Ihr fertiges Werk, wie es die Lizenz verlangt.

## Marke {#simple-marke}

Das Register **Marke** zeigt das Erscheinungsbild Ihrer Firma oder Ihres Vereins aus dem [CI-Paket](17-ci-projekte.md#ci-overview), mit dem das Dokument verknüpft ist:

| Teil | Wirkung |
|---|---|
| **Hausfarben** | Ein Klick färbt das ausgewählte Objekt. Die Farbe bleibt mit dem CI verbunden: Ändert sich die Hausfarbe im CI, zieht sie im Dokument nach. |
| **Schriften** | die erlaubten Schriften; ein Klick gibt sie dem ausgewählten Text |
| **Logos** | ein Klick fügt das Logo ein |
| **Absatzstile** | die Stile des CI, wie im Register Text |

Ohne CI-Paket beginnt das Register mit der Karte **Aktueller Stil** (siehe unten). Darunter stehen die Farben, die **im Dokument verwendet** werden: Ein Klick auf eine Farbe öffnet die Farbwahl, die gewählte Farbe ersetzt sie im ganzen Dokument, auf allen Seiten, in einem Rückgängig-Schritt (wie [Farbe überall ändern](#simple-color-replace)). Dann folgen die Brandings, ganz unten die Zeile **CI-Paket verknüpfen …** (siehe [Dokument mit einem CI verknüpfen](17-ci-projekte.md#dlg-ci-link)). Mit CI-Paket steht dessen Karte oben, die Karte **Aktueller Stil** darunter.

### Stil des Dokuments {#simple-marke-styles}

Die Karte **Aktueller Stil** zeigt auf einen Blick, was im Dokument gilt: oben der Name des Brandings (oder **Eigener Stil**, mit **(angepasst)**, wenn Sie danach eine Farbe oder Schrift geändert haben), darunter die fünf Farbrollen und die Titel- und Textschrift, zuunterst eine kleine Vorschau. Mit der Karte ändern Sie Farben und Schriften für das ganze Dokument auf einmal: alle Seiten, ein Klick, ein Rückgängig-Schritt. So bringen Sie eine Vorlage in Sekunden in die Farben Ihres Vereins oder Ihrer Firma, auch ohne CI-Paket.

Der Stil ist ein Zustand des Dokuments und wird mit ihm gespeichert, auch wenn das Dokument noch leer ist: Wählen Sie ein Branding, eine Farbe oder eine Schrift, kommen neue Elemente, Layouts und Texte gleich in diesem Stil. Ältere Dokumente ohne gespeicherten Stil zeigen die Farben und Schriften, die TANGENTA in ihren Objekten findet.

#### Farbrollen {#simple-marke-roles}

Der Stil hat fünf Farbrollen, als runde Felder mit dem Namen darunter (der Farbwert steht in der Kurzinfo):

| Rolle | Unter dem Feld | Was dazu gehört |
|---|---|---|
| **Hauptfarbe** | Haupt | die bunte Farbe mit der meisten Fläche, zum Beispiel ein Farbband oder der Titel |
| **Zweitfarbe** | Zweit | die nächste bunte Farbe |
| **Akzent** | Akzent | die kräftigste übrige Farbe, oft kleine Hingucker |
| **Hintergrund** | Grund | die Hintergrundfarbe der Seiten bzw. der [Hintergrund](#simple-elemente-backgrounds) |
| **Text** | Text | die Farbe des meisten Textes |

Ein Klick auf ein Feld öffnet die Farbwahl (mit **Weitere Farben …**); die neue Farbe ersetzt die Rolle im ganzen Dokument. Hellere und dunklere Töne derselben Farbe gehen mit: Eine zarte Tönung der Hauptfarbe wird eine zarte Tönung der neuen. Auch wenn keine Objekte in dieser Rolle im Dokument sind, gilt die Farbe sofort: Beim Hintergrund setzt sie die Hintergrundfarbe der Seiten, bei den anderen Rollen kommen neue Elemente, Layouts und Texte in dieser Farbe. Ein Dokument ohne Stil zeigt für fehlende Rollen eine ruhige Grundfarbe.

#### Schriften des Dokuments {#simple-marke-fonts}

Unter den Farbrollen stehen die **Titelschrift** (die grösste Schrift im Dokument) und die **Textschrift** (die Schrift mit den meisten Zeichen), jede in ihrer eigenen Schrift geschrieben; ohne Text im Dokument gilt die gespeicherte Schrift des Stils. Ein Klick öffnet eine Liste mit Suchfeld; die gewählte Schrift gilt für alle Titel bzw. den ganzen übrigen Text, die Absatzstile ändern sich mit, ein Rückgängig-Schritt. Als Titel gilt, was deutlich grösser ist als der Fliesstext (mindestens ein Viertel), Absätze mit einem Titelstil und die Texte «Überschrift» und «Untertitel» aus dem Register Text.

#### Brandings {#simple-marke-brandings}

Ein **Branding** ist ein Satz aus Farben und Schriften: eine Farbpalette aus fünf Farben, eine für jede Rolle, und ein Schriftpaar aus Titel- und Textschrift. Es gibt rund 100 Brandings, nach Kategorien geordnet: **Professionell**, **Modern**, **Elegant**, **Broschüre**, **Warm**, **Kühl**, **Natur**, **Verspielt**, **Frühling**, **Sommer**, **Herbst**, **Winter**, **Retro** und **Festlich**. Jede Kategorie zeigt eine Reihe mit drei Beispielen; **Alle anzeigen ›** zeigt die ganze Kategorie, **‹ Alle Brandings** führt zurück. Die Kacheln zeigen eine kleine Seite in den Farben des Brandings mit Titel in der Titelschrift.

Fahren Sie mit der Maus kurz über ein Branding, erscheint neben dem Seitenstreifen eine grosse Beispielseite: Titel und Untertitel in der Titelschrift, ein Absatz in der Textschrift, die Farbflächen in Haupt-, Zweit- und Akzentfarbe, die Hintergrundfarbe als Seite und ein Fotofeld als Platzhalter. So sehen Sie Farben und Schriften genau, ohne etwas zu ändern. Die Vorschau verschwindet, sobald die Maus die Kachel verlässt.

Ein Klick wendet das Branding aufs ganze Dokument an, in einem Rückgängig-Schritt. Die Farben färben das Dokument um: Flächen, Verläufe, Muster, Konturen, Text, Blockschatten, Tabellen und Diagramme, dazu die Absatzstile, die [Dokumentpalette](05-fuellung-kontur.md) und die Hintergrundfarbe der Seiten. Hat das Dokument noch keinen Hintergrund und ist der Grund der Palette nicht weiss, bekommen die Seiten ihn als Hintergrundfarbe, damit zum Beispiel helle Schrift einer dunklen Palette lesbar bleibt. Ist der Grund dagegen dunkel oder kräftig farbig (etwa ein rotes Plakat mit weisser Schrift) und die Palette hell, bleiben hell und dunkel, wie sie sind: Der Grund nimmt die Hauptfarbe der Palette (bzw. ihre dunkle Textfarbe), die Schrift ihren hellen Grund. Die Schriften: Alle Titel kommen in die Titelschrift, der übrige Text in die Textschrift. Was ein Titel ist, entscheidet die Schriftgrösse auf jeder Seite für sich: Eine Karte mit langen, klein gesetzten Preislisten macht den Fliesstext eines Flyers auf einer anderen Seite nicht zum Titel.

Die Schrift bleibt dabei lesbar: Hebt sich ein Text nach dem Umfärben kaum noch von seinem Grund ab (etwa ein Titel in einer hellen Zweitfarbe auf weissem Papier), behält er seinen Farbton und wird so weit dunkler oder heller, bis er gut lesbar ist; neutrale Schrift nimmt die Text- bzw. Grundfarbe der Palette. Bei einem Verlauf zählt die Farbe an der Stelle der Schrift. Helle Schrift bleibt hell, dunkle dunkel; sie wechselt nur, wenn es auf ihrer Seite nicht einmal mit Weiss bzw. Schwarz reicht und die andere Seite deutlich besser lesbar ist. Sonst bleibt sie, wie sie ist, ebenso Schrift auf Fotos und Hausfarben eines CI. Im Übrigen meldet **Vor dem Druck prüfen …** nach einem Branding keinen schwachen Kontrast.

Das gewählte Branding gilt danach als Stil des Dokuments und wird mit ihm gespeichert: Neue Formen, Sticker, Layouts, Texte und Schriftkombinationen kommen in seinen Farben und Schriften. Das gewählte Branding ist umrandet, solange Sie es nicht angepasst haben. Eine grau dargestellte Kachel braucht eine Schrift, die auf Ihrem Rechner fehlt; ihre Kurzinfo und der Hinweis darüber führen zu **Schriften installieren …**.

#### Was bleibt {#simple-marke-keep}

Gesperrte Objekte und Ebenen behalten Farben und Schriften (der gesperrte Hintergrund auf der Ebene «Hintergrund» färbt sich mit), ebenso Fotos und Mockups. Farben, die mit einer Hausfarbe des CI verknüpft sind, bleiben mit dem CI verbunden.

Mit CI-Paket steht zuerst das **CI** als Branding (Hausfarben und Schriften des CI). Erlaubt das CI keine fremden Farben und Schriften, gibt es nur dieses; erlaubt es nur eines von beiden, ändern die Brandings nur den erlaubten Teil.

### Farben aus Fotos {#simple-photo-colors}

Hat das Dokument Fotos, zeigt der Abschnitt **Farben aus Fotos** ihre Hauptfarben (die Fotos der aktuellen Seite zuerst). Ein Klick auf eine Farbe färbt das markierte Objekt. **Als Farbpalette anwenden** macht daraus eine Palette: die kräftigsten Farben werden Haupt- und Zweitfarbe, die hellste (aufgehellt) der Hintergrund, die dunkelste die Textfarbe. Dieselben Fotofarben stehen in der Farbwahl der Kontextleiste unter **Fotofarben**. Die Farben eines einzelnen Fotos übernehmen Sie mit der rechten Maustaste auf das Foto: **Farben des Fotos übernehmen**.

### Farbe überall ändern {#simple-color-replace}

Eine Farbe des Dokuments auf allen Seiten durch eine andere ersetzen:

1. Klicken Sie im Register **Marke** auf **Farbe überall ändern …**.
2. Wählen Sie unter **Welche Farbe ersetzen?** eine Farbe des Dokuments.
3. Wählen Sie die neue Farbe.

Ersetzt wird genau diese Farbe, überall, wo sie vorkommt: Füllungen, Verlaufsstufen, Muster, Konturen, Text, Effekte und Stile. Die Deckkraft bleibt. Gesperrte Objekte und Fotos bleiben, wie sie sind. Das Ganze ist ein Rückgängig-Schritt.

Schneller geht es aus der Kontextleiste: Öffnen Sie bei einem markierten Objekt die Farbwahl, schalten Sie unten **Überall ändern** ein und klicken Sie die neue Farbe. Dann bekommt nicht nur das Objekt die neue Farbe, sondern jede Stelle im Dokument, die die bisherige Farbe hatte.

Tragen Objekte die Farbe als verknüpfte Hausfarbe des CI, fragt TANGENTA im Fenster **Farbe überall ändern**: Diese Objekte bleiben mit dem CI verbunden und behalten ihre Farbe; **Übrige ändern** ersetzt die Farbe an allen anderen Stellen.

## KI {#simple-ki}

Das Register **KI** fasst die KI-Funktionen in grossen Knöpfen zusammen. Ein Knopf ist grau, solange nichts Passendes ausgewählt ist; seine Kurzinfo nennt den Grund.

| Knopf | Wirkung | Braucht |
|---|---|---|
| **Bild mit KI erzeugen** | ein neues Bild nach Ihrer Beschreibung, 1 bis 4 Varianten (siehe [Bild mit KI erzeugen](#simple-elemente-ai)) | KI-Zugang mit Bildmodell |
| **Mit KI zeichnen lassen** | ein Bildmodell zeichnet das Foto als Bleistift-, Kohle- oder Aquarellbild | KI-Zugang mit Bildmodell |
| **Bild verbessern** | Farben und Licht mit KI optimieren | KI-Zugang mit Bildmodell |
| **Bild erweitern** | ergänzt fehlendes Bild bis an den Seitenrand mit Anschnitt | KI-Zugang mit Bildmodell |
| **Auflösung erhöhen** | mehr Pixel für den Druck, die Grösse auf der Seite bleibt | nur diesen Rechner |
| **Freistellen** | entfernt den Hintergrund, auf diesem Rechner ohne Upload | nur diesen Rechner |
| **Künstlerische Striche** | Bleistift, Kohle, Aquarell und Malstile wie Monet oder Van Gogh, ohne Cloud | nur diesen Rechner |
| **Text übersetzen** | übersetzt die Seiten eines mehrsprachigen Dokuments (siehe [Mehrsprachige Dokumente](11-seiten-ebenen.md#languages)) | KI-Zugang |
| **KI-Assistent** | mit der KI im Dokument arbeiten: fragen, ändern, gestalten (siehe [KI-Assistent](09-ki.md#docker-ai)) | KI-Zugang |

Die Bildknöpfe öffnen die einfachen Fassungen der Bildwerkzeuge, siehe [Bilder bearbeiten](#simple-image). Ist noch kein KI-Zugang eingerichtet, führt **KI einrichten …** zu **Extras > Optionen > Global > KI** (siehe [KI-Zugänge](09-ki.md#dlg-ai-accounts)). Für Bilder braucht es einen Zugang zu OpenAI oder Google Gemini mit API-Schlüssel; der Anbieter rechnet nach Verbrauch ab. Freistellen, Auflösung erhöhen und Künstlerische Striche rechnen auf Ihrem Rechner und kosten nichts.

## Ebenen {#simple-ebenen}

Das Register **Ebenen** listet die Objekte der aktuellen Seite. Oben liegt vorne.

- **Klick** auf einen Eintrag wählt das Objekt aus.
- **Ziehen** in der Liste ändert die Reihenfolge: Was Sie nach oben ziehen, liegt danach vor den anderen Objekten.
- Das **Auge** blendet ein Objekt aus und wieder ein. Ausgeblendete Objekte erscheinen weder am Bildschirm noch im Druck noch in PDF und Bildern.
- Das **Schloss** sperrt ein Objekt: Es lässt sich nicht mehr verschieben oder ändern. So schützen Sie zum Beispiel einen Hintergrund.

Liegt noch nichts auf der Seite, sagt das Register es. Mehr Möglichkeiten bietet der [Objekt-Manager](11-seiten-ebenen.md#docker-objects) in «Fortgeschritten».

## Buchstaben T, R, C und L {#simple-letters}

In «Einfach» fügt ein einzelner Buchstabe sofort ein Objekt in die Mitte der sichtbaren Seite ein und wählt es aus:

| Taste | Fügt ein |
|---|---|
| `T` | ein [Textfeld](#simple-textfeld); Sie können gleich lostippen |
| `R` | ein Rechteck |
| `C` | einen Kreis |
| `L` | eine Linie |

Die Buchstaben wirken nur, wenn Sie gerade keinen Text bearbeiten und kein Eingabefeld den Cursor hat. Beim Tippen in einen Text oder in ein Feld schreiben sie wie gewohnt. In «Fortgeschritten» haben diese Buchstaben keine solche Wirkung.

## Befehlssuche {#simple-command-search}

Die **Befehlssuche** findet jeden Befehl von TANGENTA, auch die, die in den kurzen Menüs von «Einfach» fehlen, und dazu die passenden Stellen der Hilfe. So holen Sie zum Beispiel «Text an Pfad», «Seriendruck» oder «Ausschiessen», ohne nach «Fortgeschritten» zu wechseln.

So öffnen Sie sie:

- `/` drücken (nur in «Einfach», nicht beim Schreiben in einen Text oder in ein Feld),
- `Strg+F` drücken (in jeder Perspektive ausser «Adobe® InDesign®»: dort sucht `Strg+F` wie gewohnt Text),
- **Suchen** in der [oberen Leiste](#simple-topbar) anklicken oder
- **Hilfe > Befehlssuche …** wählen.

Tippen Sie, was Sie tun möchten, zum Beispiel «Kurven», «Anschnitt» oder «Seite einfügen». Die Treffer erscheinen schon beim Tippen, auch ohne Umlaute («groesse» findet «Grösse») und mit englischen Wörtern («export»).

| Teil der Liste | Bedeutung |
|---|---|
| **Befehle** | der Name des Befehls, darunter sein Menü (zum Beispiel **Bitmaps**), rechts das Tastenkürzel; Schalter zeigen **ein** oder **aus** |
| graue Befehle | gehen gerade nicht; darunter steht der Grund, zum Beispiel «Erst ein Bild auswählen.» |
| **Hilfe** | Abschnitte der Hilfe; ein Klick öffnet die Hilfe an dieser Stelle |
| **In der ganzen Hilfe suchen: «…»** | öffnet die Hilfe mit allen Seiten, die diese Wörter enthalten |

Ohne Suchwort zeigt die Liste **Zuletzt verwendet** und **Vorschläge** passend zur Auswahl, bei einem Bild zum Beispiel **Auflösung mit KI erhöhen …**.

Mit `↑` und `↓` wählen Sie einen Treffer, `Eingabe` führt ihn aus, `Esc` schliesst die Suche; ein Klick auf einen Treffer wirkt wie `Eingabe`. Der Befehl wirkt genau so wie aus dem Menü, mit seinem eigenen Rückgängig-Schritt. In «Fortgeschritten» gibt es die Befehlssuche ebenso (`Strg+F`, **Hilfe > Befehlssuche …**).

## Die Kontextleiste {#simple-context}

Die Kontextleiste oben zeigt nur das Nötigste für das, was Sie ausgewählt haben. Es ist die Eigenschaftsleiste von «Fortgeschritten» in einer kurzen Form mit grossen Knöpfen.

| Ausgewählt | Knöpfe |
|---|---|
| nichts | **Seitenformat** (mit **Eigene Grösse**), Breite und Höhe, **Hochformat** und **Querformat**, **Hintergrund** (Farbe der Seiten), **Anschnitt:** |
| Text | **Schrift**, **Kleiner**, Schriftgrösse, **Grösser**, **Farbe**, **Fett**, **Kursiv**, **Ausrichtung** (linksbündig, zentriert, rechtsbündig, Blocksatz), **Unterstrichen**, **Durchgestrichen**, **Gross- und Kleinschreibung**, **Liste**, **Abstände**, **Effekte**, **Transparenz**, siehe [Text gestalten](#simple-context-text) und [Texteffekte](#simple-text-effects) |
| Form, Gruppe, Fotorahmen | **Füllung**, **Kontur** (Stärke und Farbe, **Keine Kontur**), **Ecken** (bei Rechtecken), **Transparenz**, **Spiegeln**; bei einem leeren Fotorahmen zuerst **KI-Bild …** (siehe [Bild mit KI erzeugen](#simple-elemente-ai)) |
| Grafik (mehrfarbig) | **Farben ändern** statt **Füllung**, siehe [Farben ändern](#simple-graphics-colors), dazu **Kontur**, **Transparenz** und **Spiegeln** |
| Linie | **Farbe**, **Stärke**, **Strichart**, **Linienenden** (auch **Anfang** und **Ende** einzeln, siehe [Linien](#simple-elemente-lines)), **Transparenz**, **Spiegeln** |
| Bild | die Bildwerkzeuge, siehe [Bilder bearbeiten](#simple-image); dazu **Rand**, **Transparenz** und **Spiegeln** |
| Diagramm | **Typ**, **Daten bearbeiten …**, **Farben**, **Legende**, Werte anzeigen, Gestapelt, **3D**, **Transparenz** |
| Tabelle | **Stil**, **Farbe**, **Linien**, **Transparenz**, siehe [Tabellen](#simple-elemente-tables) |
| Hintergrund der Seite | **Farbe** bzw. **Farbe 1**, **Farbe 2** und **Richtung** bzw. **Muster**, **Grund** und **Grösse**, dazu **Transparenz**, **Ändern …**, **Lösen** und **Entfernen**, siehe [Hintergründe](#simple-elemente-backgrounds) |

Bei jeder Auswahl (ausser dem Hintergrund) kommen dazu: **Position** (nach vorne und nach hinten, an der Seite ausrichten, siehe [Position](#simple-position)), **Format übertragen** (siehe [Format übertragen](#simple-format-painter)), **Duplizieren** (`Strg+D`), **Löschen** (`Entf`), **Sperren** bzw. **Entsperren** und **Mehr …**.

Ist das Fenster schmal, zeigen die Knöpfe nur ihr Symbol (der Name steht dann in der Kurzinfo), und das Feld für die Schrift wird schmaler.

**Mehr …** öffnet die vollen Dialoge wie in «Fortgeschritten», je nach Auswahl zum Beispiel **Zeichen und Absatz …**, **Stile …**, **Füllung …**, **Farbverlauf …**, **Konturstift …**, **Ecken …**, **Transformieren …** und **Objekteigenschaften …**. Ist nichts ausgewählt, bietet es **Seite einrichten …**, **Hintergrund …** und **Seiten verwalten …**; bei einem Bild alle Befehle des Menüs **Bitmaps**.

**Farben wählen:** Ein Farbknopf öffnet eine Auswahl mit den **Hausfarben** des CI, den **Dokumentfarben**, den **Fotofarben** (Hauptfarben der Fotos im Dokument, siehe [Farben aus Fotos](#simple-photo-colors)) und den **Grundfarben** (40 Farben: Grautöne, dann je Spalte ein Farbton in den Stufen hell, kräftig, tief und dunkel); **Keine** entfernt die Farbe, **Weitere Farben …** öffnet den vollen Farbdialog. Eine Hausfarbe bleibt mit dem CI verbunden. Bei einer **Füllung** (nicht bei Kontur und Text) folgen die **Farbverläufe** wie unter [Hintergründe](#simple-elemente-backgrounds), die ersten beiden aus den Farben des Dokuments; **Alle anzeigen** zeigt alle. Ein Klick füllt die ausgewählten Objekte mit dem Verlauf, seine Richtung richtet sich nach dem Objekt. Der jetzige Verlauf ist markiert. Kommt die bisherige Farbe auch anderswo im Dokument vor, steht unten der Schalter **Überall ändern**: Eingeschaltet ersetzt die gewählte Farbe sie auf allen Seiten, siehe [Farbe überall ändern](#simple-color-replace).

**Anschnitt:** So weit dürfen Hintergründe und Bilder über den Seitenrand ragen. Druckereien verlangen meist 3 mm. Der Wert gilt auch für **PDF für die Druckerei**.

### Text gestalten {#simple-context-text}

Bearbeiten Sie gerade einen Text, wirken die Knöpfe auf die Markierung bzw. auf den Absatz mit der Schreibmarke; ist der Text nur ausgewählt, auf den ganzen Text.

| Knopf | Wirkung |
|---|---|
| **Unterstrichen**, **Durchgestrichen** | Strich unter bzw. durch den Text, ein zweiter Klick nimmt ihn weg |
| **Gross- und Kleinschreibung** (aA) | **Wie geschrieben**, **GROSSBUCHSTABEN**, **kleinbuchstaben** oder **Kapitälchen**. Nur die Darstellung ändert sich: Wählen Sie wieder **Wie geschrieben**, steht der Text da, wie Sie ihn getippt haben |
| **Liste** | **Keine Liste**, **Aufzählung** (•) oder **Nummerierung** (1., 2., 3. …). Die Nummern zählen über die aufeinander folgenden nummerierten Absätze; jeder Absatz (`Enter`) ist ein Punkt der Liste |
| **Abstände** | **Zeichenabstand** (in Tausendstel der Schriftgrösse, −200 bis 800; 0 = normal) und **Zeilenabstand** (50 bis 300 %; 100 % = normal), je mit einem Regler. Während Sie ziehen, sehen Sie die Wirkung; das Ganze ist ein Rückgängig-Schritt |
| **Transparenz** | wie bei Formen, 0 % = deckend |

### Texteffekte {#simple-text-effects}

**Effekte** in der Kontextleiste öffnet bei einem markierten Text eine Auswahl mit Vorschaubildern: Jede Kachel zeigt die ersten Zeichen Ihres Textes in seiner Schrift und Farbe mit dem Effekt. Ein Klick legt den Effekt auf alle markierten Texte; darunter stellen Sie mit dem Regler **Stärke** ein, wie kräftig er wirkt.

| Gruppe | Effekt | Wirkung |
|---|---|---|
| **Stil** | **Keiner** | nimmt den Stil-Effekt weg; hohler Text wird wieder gefüllt |
| | **Schatten** | Schatten schräg unter dem Text; Stärke = Abstand und Weichheit |
| | **Anheben** | weicher Schatten direkt darunter: der Text schwebt über der Seite |
| | **Hohl** | nur der Umriss der Buchstaben in der Textfarbe; Stärke = Strichstärke |
| | **Kontur** | farbiger Rand um die Buchstaben, die Füllung bleibt; Stärke = Randbreite |
| | **Leuchten** | weicher Schein in der Farbe des Textes (bei schwarzer oder grauer Schrift in der Hauptfarbe des Dokuments) |
| | **Versetzt** | hohle Buchstaben über einer versetzten Farbfläche |
| | **Hintergrund** | Farbfläche hinter dem Text zum Hervorheben; Stärke = wie weit sie über den Text reicht |
| | **Block** | massiver Schatten wie aus einem Block geschnitten |
| **Form** | **Gerade** | nimmt die Verformung weg |
| | **Bogen** | Text im Bogen; Regler nach rechts = oben herum, nach links = unten herum |
| | **Welle** | Text in einer Welle |
| | **Wölbung** | Text in der Mitte höher |
| | **Perspektive** | Text läuft nach hinten weg |

- Ein Stil und eine Form lassen sich kombinieren, zum Beispiel **Schatten** mit **Bogen**. Der Regler wirkt auf den Effekt, den Sie zuletzt angeklickt haben; die Beschriftung links davon nennt ihn.
- Jeder Klick ist ein Rückgängig-Schritt, ebenso jedes Ziehen am Regler.
- Kontur, Hintergrund, Versetzt und Block nehmen eine Farbe des Dokuments, die sich deutlich von der Schrift abhebt (meist die Zweitfarbe).
- Der Text bleibt Text: Sie ändern ihn weiter mit einem Doppelklick. Ändern Sie danach Text oder Breite stark, klicken Sie die Form noch einmal an, damit sie wieder passt.
- Die Effekte sind die von «Fortgeschritten»: [Hinterlegter Schatten und Blockschatten](07-effekte.md), Kontur des Textes und [Hülle](07-effekte.md#docker-envelope). Dort stellen Sie Farbe, Richtung und alles Weitere genau ein. Im PDF und beim Drucken sehen sie aus wie auf der Seite.

### Linien, Rand und Spiegeln {#simple-context-lines}

| Knopf | Wirkung |
|---|---|
| **Strichart** (bei Linien) | durchgehend, gestrichelt, gepunktet und weitere Linienstile |
| **Linienenden** (bei Linien) | **Ohne Pfeil**, **Pfeil am Ende**, **Pfeil am Anfang**, **Pfeile an beiden Enden** |
| **Rand** (bei Bildern) | ein Rahmen um das Bild: **Kein Rand**, eine Stärke (ein Bild ohne Rand bekommt dabei einen dunkelgrauen) und **Randfarbe …** |
| **Spiegeln** | **Waagrecht spiegeln** (links und rechts tauschen) oder **Senkrecht spiegeln** (oben und unten tauschen) |

### Position {#simple-position}

**Position** öffnet einen Aufklapper mit zwei Teilen. Er bleibt offen, bis Sie daneben klicken; so probieren Sie mehrere Stellungen nacheinander aus.

| Teil | Knöpfe |
|---|---|
| **Ebene** | **Ganz nach vorne**, **Nach vorne**, **Nach hinten**, **Ganz nach hinten**. Ein gesperrter Hintergrund bleibt dabei immer zuunterst |
| **An Seite ausrichten** | **Links**, **Zentriert**, **Rechts**, **Oben**, **Mitte**, **Unten**: schiebt die Auswahl an den Seitenrand bzw. in die Mitte der Seite |

Sind mehrere Objekte ausgewählt, rückt **An Seite ausrichten** sie als Ganzes; ihre Lage zueinander bleibt. Jeder Klick ist ein Rückgängig-Schritt. Wollen Sie Objekte aneinander ausrichten oder genau in Millimetern setzen, wechseln Sie für diesen Schritt nach «Fortgeschritten» (**Anordnen > Ausrichten und verteilen**) oder nehmen **Mehr … > Transformieren …**.

### Format übertragen {#simple-format-painter}

**Format übertragen** (der Farbroller) gibt einem Objekt das Aussehen eines anderen:

1. Wählen Sie das Objekt aus, das schon so aussieht, wie Sie es möchten.
2. Klicken Sie in der Kontextleiste **Format übertragen** (oder im [Kontextmenü](#simple-contextmenu)). Der Mauszeiger wird zum Farbroller.
3. Klicken Sie auf das Objekt, das dieses Format bekommen soll. `Esc` bricht ab.

| Von → auf | Was übertragen wird |
|---|---|
| Text → Text | Schrift, Grösse, Farbe, Fett, Kursiv und die übrigen Zeichenformate, das Absatzformat (Ausrichtung, Abstände), Kontur und Transparenz; der Text selbst bleibt |
| Form → Form | Füllung, Kontur (Farbe, Stärke, Strichart, Linienenden) und Transparenz |
| Text → Form, Form → Text | die Farbe (Textfarbe wird Füllung und umgekehrt), Kontur und Transparenz |
| von einem oder auf ein Bild | Rand und Transparenz |

Das Übertragen ist ein Rückgängig-Schritt; danach ist das Ziel ausgewählt.

## Griffe: Grösse ändern und drehen {#simple-handles}

Ein ausgewähltes Objekt zeigt runde Griffe an den Ecken, Balken an den Seiten und darunter den **Drehgriff**, einen runden Knopf mit Pfeil.

| Griff | Wirkung |
|---|---|
| Ecke | ändert die Grösse gleichmässig, nichts wird verzerrt; ein Text wächst samt Schrift |
| Seite | ändert nur die Breite bzw. Höhe einer Form oder eines Bilds. Bei einem Text gibt es nur die Griffe links und rechts: Sie ändern die Breite des [Textfelds](#simple-textfeld), die Buchstaben bleiben. Ein Textrahmen mit fester Höhe hat dazu die Griffe oben und unten für seine Höhe; ein gedrehter Text hat nur die Ecken |
| Drehgriff | dreht um die Mitte der Auswahl. Bei 0°, 45°, 90° … rastet er ein; mit `Umschalt` oder `Strg` dreht er in Schritten der [Winkelschrittweite](20-optionen.md#opt-ws-edit) (Vorgabe 15°). Der Winkel steht neben dem Mauszeiger, im Uhrzeigersinn gezählt (eine Vierteldrehung nach rechts zeigt 90°) |

- Sind mehrere Objekte ausgewählt oder enthält eine Gruppe Text, gibt es nur die Ecken und den Drehgriff; so wird keine Schrift verzerrt.
- `Umschalt` beim Ziehen eines Griffs ändert die Grösse von der Mitte aus.
- Liegt der Drehgriff unten ausserhalb des Fensters, steht er über dem Objekt.

In «Fortgeschritten» gelten die gewohnten Griffe: Ein zweiter Klick auf die Auswahl zeigt die Griffe zum Drehen und Neigen.

## Das Kontextmenü {#simple-contextmenu}

Ein Klick mit der rechten Maustaste auf ein Objekt öffnet in «Einfach» ein kurzes Menü:

| Eintrag | Wirkung |
|---|---|
| **Diagrammdaten bearbeiten …** | nur bei einem Diagramm, zuoberst: öffnet den Dialog [Diagrammdaten](04-objekte.md#dlg-chart) |
| **Kopieren**, **Einfügen**, **Duplizieren**, **Löschen** | wie `Strg+C`, `Strg+V`, `Strg+D` und `Entf` |
| **Format übertragen** | siehe [Format übertragen](#simple-format-painter) |
| **An Seite ausrichten ›** | **Links**, **Zentriert**, **Rechts**, **Oben**, **Mitte**, **Unten**, wie unter [Position](#simple-position) |
| **Ebene ›** | **Ganz nach vorne**, **Nach vorne**, **Nach hinten**, **Ganz nach hinten** |
| **Link …**, **Alternativtext …** | eine Verknüpfung bzw. eine Beschreibung für Bildschirmleser am Objekt |
| **Farben des Fotos übernehmen** | nur bei einem Foto: seine Hauptfarben als Farbpalette auf das ganze Dokument, siehe [Farben aus Fotos](#simple-photo-colors) |
| **Objekt sperren** bzw. **Objekt entsperren** | ein gesperrtes Objekt lässt sich nicht mehr verschieben oder ändern |
| **Gruppieren** bzw. **Gruppierung aufheben** | fasst mehrere ausgewählte Objekte zu einer Gruppe zusammen bzw. löst sie wieder |
| **Alle Befehle …** | öffnet an derselben Stelle das volle Kontextmenü wie in «Fortgeschritten» |

Ein Rechtsklick auf eine leere Stelle bietet **Einfügen**, **Alles auswählen** und **Alle Befehle …**; hat die Seite einen [Hintergrund](#simple-elemente-backgrounds), dazu **Hintergrund bearbeiten** (wählt ihn, die Kontextleiste zeigt seine Knöpfe) und **Hintergrund entfernen**.

## Bilder bearbeiten {#simple-image}

Wählen Sie ein Bild aus, zeigt die Kontextleiste die Bildwerkzeuge. Sie bieten die Bildfunktionen von «Fortgeschritten» in einfacher Form: ein Klick oder wenige Vorschläge mit Vorschau, höchstens ein Regler **Stärke**, dann **Anwenden**. **Mehr …** öffnet jeweils den vollen Dialog mit allen Einstellungen. Jedes **Anwenden** ist ein Rückgängig-Schritt.

| Knopf | Wirkung |
|---|---|
| **Verbessern** | Bild mit KI optimieren: Farben, Licht und Schärfe |
| **Erweitern** | Bild mit KI erweitern, zum Beispiel bis zum Seitenrand mit Anschnitt |
| **Freistellen** | Hintergrund mit einem Klick entfernen; der Pfeil daneben öffnet den **Freistellungs-Assistenten …** |
| **Effekte** | künstlerische Striche, Fotofilter, Kreativ und 3D mit Vorschaubildern |
| **Zuschneiden** | Rahmen ums Bild ziehen und zuschneiden |
| **Geraderichten** | schiefen Horizont mit einem Regler geraderichten |
| **Nachzeichnen** | in Vektoren umwandeln (SuperTrace) |
| **Auflösung erhöhen** | mehr Pixel mit KI für den Druck, die Grösse auf der Seite bleibt |

Ist ein Knopf grau, nennt seine Kurzinfo den Grund, zum Beispiel «Das Bild ist gesperrt. Zum Bearbeiten erst entsperren.».

### Verbessern {#simple-image-improve}

Der Dialog **Bild verbessern** bietet die Vorschläge **Natürlich**, **Kräftig**, **Warm**, **Kühl** und **Hell**.

- **Mit KI verbessern** schickt das Bild an den eingerichteten KI-Anbieter. Die KI braucht meist eine halbe bis zwei Minuten. Jede Anfrage gibt eine Variante; **Anwenden** übernimmt sie, **Weitere Variante** fragt noch einmal.
- **Ohne KI automatisch anpassen** gleicht Tonwerte und Farben gleich in TANGENTA aus, ohne KI und ohne Kosten.

Fehlt ein KI-Zugang mit Bildmodell, führt **KI einrichten …** zu den Optionen. Mehr dazu: [Bild mit KI optimieren](08-bitmaps.md#dlg-ai-image).

### Erweitern {#simple-image-expand}

Der Dialog **Bild erweitern** lässt die KI fehlendes Bild an den Rändern dazumalen. Vorschläge:

| Vorschlag | Wirkung |
|---|---|
| **Bis zum Seitenrand mit Anschnitt** | das Bild reicht danach bis über den Seitenrand |
| **Seitenverhältnis …** | ergänzt das Bild auf ein anderes Seitenverhältnis |
| **Rahmen füllen** | füllt den Fotorahmen ganz |
| **Frei (mm je Seite) …** | eigene Masse je Seite |

Die Vorschau zeigt die neue Grösse in Pixeln und den karierten Rand, den die KI malt. **Mit KI erweitern** startet. Mehr dazu: [Bild mit KI erweitern](08-bitmaps.md#dlg-ai-expand).

### Freistellen

**Freistellen** entfernt den Hintergrund mit einem Klick. Das KI-Modell rechnet auf diesem Rechner, kein Bild wird hochgeladen. Ein Fenster zeigt die Schritte **Modell laden**, **KI sucht das Motiv** und **Kanten berechnen**. Für schwierige Bilder (Haare, Glas, ähnliche Farben) öffnet der Pfeil neben dem Knopf den [Freistellungs-Assistenten](08-bitmaps.md#dlg-cutout-assistant).

### Effekte {#simple-image-effects}

Der Dialog **Effekte** zeigt links Vorschaubilder Ihres Fotos, nach Gruppen geordnet:

| Gruppe | Effekte |
|---|---|
| **Künstlerische Striche** | Bleistift, Kohle, Aquarell, Ölfarbe und die Malstile Monet, Renoir, Van Gogh, Seurat und Cézanne |
| **Fotofilter** | Automatisch, Wärmer, Kühler, Heller, Kräftiger, Schwarzweiss, Duoton, Unschärfe, Schärfer |
| **Kreativ** | Vignette, Rahmen, Mosaik, Kristalle, Glasblock, Farbraster, Plakat, Solarisation, Rauchglas |
| **3D** | Relief, Kugel, Ausbuchten, Einbuchten, Drehen, Perspektive, Zylinder, Seite aufrollen |

1. Klicken Sie ein Vorschaubild an. Rechts erscheint die grosse Vorschau.
2. Stellen Sie mit **Stärke:** ein, wie stark der Effekt wirkt.
3. **Vorher und nachher vergleichen** zeigt das Original zum Vergleich.
4. Klicken Sie **Anwenden**.

**Mehr …** öffnet den vollen Dialog dieses Effekts, siehe [Bitmap-Effekte](08-bitmaps.md#dlg-bitmap-effects).

### Zuschneiden

**Zuschneiden** legt einen Rahmen mit Griffen über das Bild. Ziehen Sie die Griffe, bis nur noch der gewünschte Ausschnitt im Rahmen liegt, und doppelklicken Sie in den Rahmen oder drücken Sie `Eingabe`.

### Geraderichten {#simple-image-straighten}

Ziehen Sie den Regler **Drehen:**, bis Horizont oder Kanten parallel zu den Hilfslinien liegen. Der Rand wird danach so zugeschnitten, dass keine leeren Ecken bleiben. **0°** setzt den Regler zurück. Mehr dazu: [Bild geraderichten](08-bitmaps.md#dlg-straighten).

### Nachzeichnen {#simple-image-trace}

Nachzeichnen macht aus dem Bild Vektorflächen, die sich ohne Qualitätsverlust vergrössern und umfärben lassen. Wählen Sie einen Vorschlag:

| Vorschlag | Für |
|---|---|
| **Logo** | wenige klare Farbflächen mit glatten Kanten |
| **Foto detailliert** | viele Farben und feine Einzelheiten |
| **Strichzeichnung** | dunkle Linien auf hellem Grund, zum Beispiel eine Skizze |

Mehr dazu: [SuperTrace](08-bitmaps.md#dlg-trace).

### Auflösung erhöhen

**Auflösung erhöhen** öffnet den Dialog [Auflösung mit KI erhöhen](08-bitmaps.md#dlg-ai-upscale). Er rechnet zu kleine Fotos für den Druck hoch, auf Wunsch alle Bilder des Dokuments auf einmal.

### Mit KI zeichnen lassen {#simple-image-draw}

Wählen Sie einen Stil (**Bleistift**, **Kohle**, **Tusche**, **Aquarell**, **Impressionismus**) und schreiben Sie auf Wunsch dazu, was Sie möchten, zum Beispiel «weicher Strich» oder «mehr Farbe». **Zeichnen lassen** schickt das Bild an das Bildmodell. Mehr dazu: [Mit KI zeichnen lassen](08-bitmaps.md#dlg-ai-art).

## Seiten: der Seitenstreifen {#simple-pages}

Der Seitenstreifen rechts neben der Seite zeigt alle Seiten als kleine Bilder untereinander. Die aktuelle Seite ist hervorgehoben.

| Teil | Wirkung |
|---|---|
| Klick auf ein Seitenbild | wechselt zu dieser Seite |
| Doppelklick auf ein Seitenbild | wechselt zu dieser Seite und passt sie ins Fenster ein |
| Pfeiltasten | zur nächsten oder vorherigen Seite |
| Ziehen eines Seitenbilds | ordnet die Seiten neu (ein Rückgängig-Schritt) |
| Rechtsklick auf ein Seitenbild | **Duplizieren** oder **Löschen** der Seite, dazu **Seiten rechts** und **Seiten unten** |
| Rechtsklick daneben | **Seiten rechts** und **Seiten unten** |
| **+** | fügt nach der aktuellen Seite eine Seite in derselben Grösse ein |
| **Rasteransicht** | zeigt alle Seiten nebeneinander (Mehrseitenansicht); dort bearbeiten Sie sie auch |
| Zoom | **Seite einpassen** oder eine feste Stufe von 25 % bis 400 % |

### Rechts oder unten {#simple-pages-placement}

Breitbildschirme (16:9) haben wenig Höhe, und Hochformate wie Flyer, Plakate und Briefe richten sich nach der Höhe. Deshalb steht der Streifen von Anfang an rechts: Die Seite wird so grösser. Wer meist im Querformat arbeitet, legt ihn lieber unter die Seite.

- **Ansicht › Seiten unten**: der Streifen liegt waagrecht unter der Seite, die Seitenbilder nebeneinander.
- **Ansicht › Seiten rechts**: wieder senkrecht rechts.

Dieselben zwei Befehle stehen im Kontextmenü des Streifens. TANGENTA merkt sich die Wahl für den nächsten Start. Öffnen Sie über **Mehr …** ein Andockfenster wie **Objekteigenschaften**, steht es links neben dem Streifen; der Streifen behält seine Breite.

### Grösse des Streifens {#simple-pages-size}

Ziehen Sie den Streifen an seinem Rand zur Seite hin breiter oder schmaler (unten höher oder niedriger): Die Seitenbilder wachsen und schrumpfen mit und bleiben scharf. Bei sehr schmalem Streifen steht die Seitennummer im Bild. TANGENTA merkt sich die Grösse für rechts und unten getrennt.

In einem kleinen Fenster wird der Streifen kompakter: Die Seitenbilder werden kleiner und tragen ihre Nummer selbst. Rechts geschieht das in einem schmalen Fenster (weniger als 1400 Pixel breit), unten in einem niedrigen (weniger als 900 Pixel hoch). So bleibt mehr Platz für die Seite.

## Grösse ändern {#simple-resize}

**Grösse ändern …** in der oberen Leiste oder im Menü **Datei** macht aus Ihrem Dokument dasselbe in einem anderen Format, zum Beispiel aus einem A4-Plakat einen Instagram-Beitrag.

1. Wählen Sie ein Format aus der Liste:
    - **Papier**: A0 bis A6, Letter, Legal, Visitenkarte
    - **Bildschirm und soziale Medien**: Instagram-Beitrag, Instagram quadratisch, Instagram-Story, Facebook-Beitrag, YouTube-Vorschaubild, Präsentation 16:9 (in Pixeln)
    - **Eigene Grösse …**: Breite und Höhe in mm oder px
2. Wählen Sie bei Papierformaten die **Ausrichtung:** **Hochformat** oder **Querformat**. Unter der Liste steht, wie gross die Seite neu wird. Bei **Eigene Grösse …** tauscht die Ausrichtung Breite und Höhe (Querformat: die Breite ist die längere Seite).
3. Entscheiden Sie, ob eine Kopie entsteht oder dieses Dokument geändert wird (siehe unten).
4. Klicken Sie **Kopie anlegen** bzw. **Grösse ändern**.

| Einstellung | Wirkung |
|---|---|
| **Dieses Dokument ändern** ausgeschaltet (Vorgabe) | TANGENTA legt eine Kopie im neuen Format an, zum Beispiel «Plakat (A4 Hochformat)». Ihr Dokument bleibt, wie es ist. |
| **Dieses Dokument ändern** eingeschaltet | ändert das Format dieses Dokuments; ein Rückgängig-Schritt |

Der Inhalt wird gleichmässig skaliert und mittig gesetzt, nichts wird verzerrt. Passt das Seitenverhältnis nicht, bleibt am Rand Platz. Ein Foto ergänzt dort **Erweitern** (Bild mit KI erweitern) bis zum Rand. Ist das Seitenformat durch das CI gesperrt, meldet TANGENTA das und ändert nichts.

> **Tipp:** Pixelformate rechnet TANGENTA mit 96 dpi in mm um. Beim Herunterladen als Bild entsteht das Bild genau in diesen Pixeln.

## Etiketten {#simple-labels}

Für Absender, Adressen, Beschriftungen, Gläser, Ordnerrücken, Namensschilder und runde Etiketten gibt es auf der [Startseite](#simple-start) die Kachel **Etiketten**. Die Suche findet sie auch mit «Aufkleber», «Adressetikett» oder «label». Dasselbe starten Sie jederzeit über **Datei > Neue Etiketten …**, in «Einfach» wie in «Fortgeschritten»; dort gibt es zusätzlich das Menü **Extras > Etiketten** (siehe [Etiketten](12-dateien.md#labels)).

**Zwei Schritte:** Zuerst fragt der Dialog **Wofür brauchen Sie Etiketten?** Jede Kachel zeigt ein kleines Beispiel: **Absender**, **Adressen**, **Beschriftungen** (Kästchen, Fächer, Ablage), **Gläser und Geschenke**, **Ordnerrücken**, **Namensschilder**, **Inventar** (Nummern), **Rund und CD/DVD** und **Eigene** (leer). Danach fragt er **Welcher Bogen?** Tippen Sie die Nummer von der Packung ins Suchfeld (zum Beispiel «3474» oder «L7160»), oder wählen Sie eine der Kacheln. Oben stehen die zuletzt benutzten Bogen, darunter die passenden für Ihren Zweck. **Alle Hersteller** klappt die ganze Liste mit rund 1500 Bogen auf. **Erstellen** legt das Dokument an: Die Seite ist ein Etikett, schon gestaltet, in den Farben und Schriften des Dokuments.

In einem Etikettendokument zeigt die obere Leiste die Grösse als «Etikett 70 × 37 mm (Avery Zweckform 3474)» und daneben **Grösse ändern …**. Einen anderen Bogen wählen Sie im Register **Etiketten** unter **1 Bogen** mit dem Link **Bogen wechseln …** (es öffnet nur den zweiten Schritt). Beides ändert die Grösse aller Etiketten des Bogens zugleich.

**Das Register «Etiketten»:** Öffnen Sie ein Etikettendokument, geht links in der Seitenleiste das Register **Etiketten** auf (ein zweiter Klick auf das Register schliesst es, wie bei den anderen). Es ist breiter als die anderen und folgt dem Arbeitsablauf von oben nach unten: **1 Bogen**, **2 Liste**, **3 Gestalten**, **4 Drucken**. Bei einem gewöhnlichen Dokument zeigt es «Dieses Dokument hat keine Etiketten» und die Karte **Etiketten anlegen …** (dasselbe wie **Datei > Neue Etiketten …**).

**Jedes Etikett einzeln:** Mit dem Abschnitt **3 Gestalten** bearbeiten Sie jedes Etikett für sich, ohne die gemeinsame Gestaltung zu verlieren. Er erscheint bei jedem Etikettendokument mit einer Seite, auch bei älteren; einschalten müssen Sie nichts. Mehrseitige alte Dokumente haben ihn nicht. Siehe [Abschnitt 3 «Gestalten»](#simple-labels-strip).

**2 Liste:** Die Liste ist eine Tabelle mit den Spalten des Zwecks (zum Beispiel Vorname, Nachname, Strasse, PLZ, Ort) und der Spalte **Anzahl** (Vorgabe 1; **ganzer Bogen** füllt alle freien Plätze). Zellen bearbeiten Sie direkt; unter der letzten Zeile wächst die Liste von selbst. Die gewählte Zeile ist das jetzige Etikett. Über der Tabelle steht eine Werkzeugzeile mit Symbolen (der Name steht in der Kurzinfo), rechts darin das Blättern **‹ 4 von 7 ›**:

- **Importieren …** (Blatt mit Pfeil; solange die Liste leer ist, mit Text und blau) holt eine Liste aus Excel, Calc oder einer CSV-Datei (bei mehreren Blättern fragt TANGENTA nach dem Blatt). Danach prüfen Sie im Dialog [Liste importieren](#simple-labels-import), ob die erste Zeile Spaltenüberschriften sind und wie die Spalten heissen. Enthält die Liste schon Zeilen, fragt es: ersetzen oder anhängen.
- **Neues Etikett** (Zeilen mit Plus, `Strg+Enter`) legt hinter dem gewählten ein neues Etikett an. Aus Excel kopierte Zellen oder eine Liste von Zeilen fügen Sie mit `Strg+V` ein; sie legen Zeilen an.
- **Zeile löschen** (Zeilen mit Kreuz, oder `Entf`) löscht die gewählten Zeilen; mit der Maus wählen Sie mehrere. **Rückgängig** bringt sie zurück.
- **Spalten** (Menü) fügt Spalten hinzu, benennt sie um (auch Doppelklick auf den Spaltenkopf) oder löscht sie; im selben Menü steht **Nummern erzeugen …**. Beim Umbenennen ziehen die Platzhalter im Etikett mit; löschen Sie eine Spalte, die das Etikett noch braucht, meldet die Liste es unter der Tabelle.
- Zeilen, deren Text auch verkleinert nicht auf das Etikett passt, stehen orange in der Liste.

**Platzhalter im Etikett:** Die Spalten stehen sichtbar als **{Vorname}**, **{Nachname}** und so weiter im Etikett, dezent hinterlegt (nur am Bildschirm, nicht im Ausdruck). Eigenen Text schreiben Sie einfach dazu, zum Beispiel «Absender: {Vorname} {Nachname}». Ein Hinweisband nach dem Importieren erklärt das einmal. Weitere Felder setzen Sie so:

- Klick auf einen **Spaltenkopf** der Liste, oder
- **Feld einfügen** (unter **3 Gestalten**): setzt das Feld an die Schreibmarke, ohne Schreibmarke als neue Zeile ins Etikett.

Leere Felder ergeben keine Leerzeile: Eine Zeile, die nur aus leeren Feldern besteht, entfällt. Das Etikett zeigt die Werte des gewählten Etiketts; wie ein Feld heisst, zeigt ein Hinweis, wenn Sie mit der Maus darauf stehen. Wollen Sie statt der Werte die Namen sehen, um die Vorlage umzubauen, wählen Sie unter **3 Gestalten** bei **Anzeige** die Option **Platzhalter**; mit **Daten** sehen Sie wieder die Werte.

**4 Drucken:** Der Abschnitt zeigt den ganzen jetzigen Bogen mit den echten Daten als Papier (Bogen 1, Bogen 2 …). Ein Klick auf ein Etikett im Bogen führt zu diesem Etikett: Das grosse Etikett springt dorthin. Der Rahmen im Bogen zeigt das jetzige Etikett, ein oranger Punkt ein Etikett mit eigenen Werten. Ein Klick auf einen freien Platz legt ein neues Etikett an; der Hinweis «Klick: Etikett bearbeiten · freier Platz: neues Etikett» sagt es. Darüber steht eine Werkzeugzeile: links **Benutzte Plätze** mit dem Bleistift-Knopf dahinter, rechts «Bogen 1 von 2» mit **‹ ›** zum Blättern (auch mit dem Mausrad über dem Papier). Ein Klick auf den Bleistift (oder auf **Benutzte Plätze**) schaltet das Markieren ein: Der Knopf bleibt blau gedrückt, eine schmale blaue Infoleiste zeigt «Klicken Sie auf die schon beklebten Plätze.», die Fläche um den Bogen bekommt einen blauen Rand, und ein Klick auf einen Platz im ersten Bogen markiert ihn als **schon benutzt** (ein zweiter Klick macht ihn wieder frei). **Fertig** in der Infoleiste oder ein zweiter Klick auf den Bleistift beendet es; danach steht dort zum Beispiel «Benutzte Plätze: 9». So drucken Sie einen angebrochenen Bogen weiter. Unten rechts druckt **Probedruck** auf gewöhnliches Papier mit den Rändern aller Etiketten und **Drucken …** (blau) die Bogen; während des Markierens warten beide.

### Abschnitt 3 «Gestalten» {#simple-labels-strip}

Der Abschnitt **3 Gestalten** steht im Register **Etiketten**, in den anderen Perspektiven im Andockfenster **Etiketten** ([Etiketten](12-dateien.md#labels-dock)). Er enthält nur, was das Aussehen des Etiketts betrifft: oben eine Werkzeugzeile, darunter drei Zeilen mit der Bezeichnung links und der Wahl rechts:

- **Feld einfügen** (Menü): setzt ein Feld der Liste ins Etikett, zum Beispiel {Vorname}.
- **Wie die anderen:** nimmt alle eigenen Werte des jetzigen Etiketts zurück, die es mit **Nur dieses** bekommen hat: eigene Farbe, Schrift, Grösse und Lage, hinzugefügte oder gelöschte Objekte, eine eigene Gestaltung und eigenen Text (in der Liste fett). Das Etikett sieht danach genau aus wie die anderen. Die Daten der Liste bleiben immer, wie sie sind (Adresse, Name, auch ein dort berichtigter Wert), ebenso die Anzahl und die gewählte **Gestaltung**. Der Knopf ist nur aktiv, wenn das Etikett eigene Werte hat; mit **Rückgängig** kommt alles in einem Schritt zurück.
- **Anzeige:** **Daten** zeigt auf dem Etikett die Werte der Liste (Vorgabe), **Platzhalter** die Felder als {Name}, dezent hinterlegt (nur am Bildschirm). In **Platzhalter** bearbeitet das Textwerkzeug die Vorlage direkt. Die Wahl gilt für das Dokument und bleibt beim Speichern erhalten.
- **Gilt für:** **Alle** oder **Nur dieses**, siehe unten.
- **Gestaltung:** die Auswahl für einen gemischten Bogen, siehe unten.

Das Blättern gehört zur Liste: **‹ 4 von 12 ›** steht rechts in der Werkzeugzeile direkt über der Tabelle. Die Nummer können Sie auch eintippen, um gleich dorthin zu springen. `Bild↑` und `Bild↓` blättern ebenfalls; auch eine Zeile in der Liste oder ein Etikett im Bogen anzuklicken führt dorthin. Wie oft ein Etikett gedruckt wird, steht in der Spalte **Anzahl** der Tabelle (**ganzer Bogen** füllt alle freien Plätze). **Neues Etikett** über der Tabelle (`Strg+Enter`, auch beim Schreiben) legt hinter dem jetzigen ein neues Etikett an und schaltet auf **Nur dieses**: Die Felder der Liste (Adresse, Name) bleiben leer, die erste Zelle ist gleich zum Schreiben offen; feste Texte der Gestaltung werden übernommen. Dasselbe tut ein Klick auf einen freien Platz im Bogen. Ein Dokument ohne Liste (zum Beispiel Absender) zeigt die Zeile **Anzahl** und bekommt mit dem Link **Liste anlegen** die Liste. Nach `Strg+Enter` bleibt der Fokus in der Liste: Sie tippen in der nächsten Zeile gleich weiter. Solange der Fokus in einem Eingabe- oder Bedienelement des Etiketten-Bereichs liegt, lösen einzelne Buchstaben keine Werkzeugkürzel aus.

**Die Liste füllt sich selbst:** Schreiben Sie bei **Nur dieses** einen eigenen Text auf ein Etikett, bekommt die Liste dafür von selbst eine Spalte, benannt wie das Textfeld (zum Beispiel «Titel»), und den Text in der Zeile dieses Etiketts. Umgekehrt ändert eine Zelle der Liste das Etikett dieser Zeile. In der Liste steht **fett** ein eigener Wert des Etiketts, **grau** ein Text, den es von der Gestaltung erbt («wie alle»). Mehrere Zeilen aus Excel, einer Mail oder Notizen fügen Sie mit `Strg+V` in die Liste ein: Jede Zeile wird ein Etikett und übernimmt wie bei **Neues Etikett** die übrigen Spalten der Zeile darüber (zum Beispiel das Jahr der Ordnerrücken). Eine CSV-Datei holen Sie wie bisher mit **Importieren …**.

**Feldwerte auf dem Etikett:** Das Etikett zeigt die Werte statt der Platzhalter. Schreiben Sie in einen Wert, ändern Sie den Wert dieses Etiketts, zum Beispiel einen Tippfehler in einer Adresse; der Platzhalter bleibt für alle anderen erhalten. Buchstaben und Ziffern am Ende eines Werts gehören zum Wert. Text, den Sie am Anfang eines Werts einfügen oder mit Leerzeichen oder Satzzeichen abschliessen, wird fester Text und kein Teil des Werts. Wird eine Auswahl über zwei Felder ersetzt, bleiben beide Felder erhalten, und der neue Text ist fester Text. Löschen Sie einen Wert ganz (oder eine Auswahl, die ihn ganz umfasst), nehmen Sie damit das Feld vom Etikett weg: bei **Alle** aus der Gestaltung, bei **Nur dieses** aus der Vorlage dieses Etiketts. Die Daten in der Liste bleiben, in allen Zeilen; die Hinweiszeile sagt es («Feld {Strasse} vom Etikett entfernt (für alle). Die Daten in der Liste bleiben.»). Dasselbe gilt für einen gelöschten {Platzhalter} in der Ansicht **Platzhalter**. Eine Zelle leeren und eine Spalte löschen Sie nur in der Liste (**Spalten › Spalte löschen**, auch Rechtsklick auf den Spaltenkopf; hat die Spalte Daten, fragt TANGENTA nach).

**Neue Platzhalter tippen:** Schreiben Sie in der Ansicht **Daten** oder **Platzhalter** einfach {Strasse} in einen Text (Feld-Text, gebundener Text oder fester Text), wird daraus ein Platzhalter; Gross- und Kleinschreibung spielen keine Rolle. Gibt es die Spalte, zeigt **Daten** sofort die Werte. Gibt es sie nicht, legt TANGENTA die leere Spalte in der Liste an, wenn die Liste leer ist oder von Hand getippt wurde («Neue Spalte «Strasse» in der Liste: tragen Sie dort die Werte ein.», mit dem Link **Rückgängig**); haben Sie sich vertippt und korrigieren den Platzhalter, entfernt TANGENTA die leere Spalte wieder von selbst. Spalten mit Daten oder aus einem Import entfernt TANGENTA nie von selbst. Bei einer importierten Liste (CSV oder Excel) kommt keine neue Spalte: Der Platzhalter bleibt als unbekanntes Feld (Warnfarbe am Bildschirm) im Etikett und druckt leer; die Hinweiszeile nennt die vorhandenen Spalten. Kein Platzhalter geht still verloren.

**Gilt für:** **Alle** oder **Nur dieses** sagt, wofür eine Änderung gilt:

| Sie ändern | **Alle** | **Nur dieses** |
|---|---|---|
| Text schreiben | gilt für alle, die an dieser Stelle keinen eigenen Text haben | gilt nur hier |
| Farbe, Schrift, Grösse, Lage | alle ohne eigene Farbe bzw. Schrift usw. | nur hier; das Etikett bekommt im Bogen einen Punkt |
| Bild oder Symbol tauschen, Objekt hinzufügen, verschieben, löschen, ein- und ausblenden | alle | nur hier (zum Beispiel ein Stern nur auf «Wichtig») |
| Feld aus der Liste ({Vorname}) | der Platzhalter gilt für alle | den Wert dieser Zeile korrigieren |

Haben bei **Alle** einzelne Etiketten einen eigenen Wert, behalten sie ihn, und unter dem Abschnitt steht zum Beispiel «Etikett 4 und 7 behalten ihre eigene Farbe · **Auch dort ändern**». Der Link übernimmt die Änderung auch dort (ein Rückgängig-Schritt). Der Hinweis verschwindet nach einigen Sekunden oder beim nächsten Wechsel. Bei mehr als drei Etiketten nennt der Hinweis nur die Zahl («12 Etiketten behalten ihre eigene Farbe»). Das Etikett, von dem aus Sie ändern, macht die Änderung immer mit und verliert dafür seinen eigenen Wert dieser Eigenschaft, ebenso bei Schrift, Grösse, Lage und Text. **Wie die anderen** nimmt alles Eigene eines Etiketts zurück; ein Rechtsklick auf ein Objekt mit eigenen Werten bietet **Wie bei allen** nur für dieses Objekt.

**Vorgabe von «Gilt für»:** Sie hängt vom Zweck ab. Bei **Beschriftungen**, **Ordnerrücken**, **Gläser und Geschenke**, **Rund und CD/DVD** und **Eigene** steht **Nur dieses**, denn dort ist jedes Etikett anders. Bei **Absender**, **Adressen**, **Namensschilder** und **Inventar** steht **Alle**, denn dort kommt der Unterschied aus der Liste. Ihre Wahl bleibt im Dokument gespeichert.

**Rückgängig:** Ein Wechsel des Etiketts und die Änderung danach sind zusammen ein Rückgängig-Schritt; ein Wechsel allein ist der Schritt **Etikett wechseln**.

**Gestaltungen (gemischter Bogen):** Alle Etiketten eines Bogens haben dieselbe Grösse, aber nicht immer dieselbe Gestaltung: etwa ein Absender und mehrere Kästchen auf demselben Bogen. Die Auswahl **Gestaltung** öffnet das Menü: Sie wählen eine Gestaltung (das Menü springt zu ihrem ersten Etikett), legen mit **+ Neue Gestaltung (Kopie der aktuellen)** oder **+ Neue Gestaltung (leer)** eine neue an (mit einem ersten Etikett dahinter), benennen sie mit **Gestaltung umbenennen …** oder löschen sie mit **Gestaltung löschen**. Löschen geht nur, wenn kein Etikett die Gestaltung mehr braucht. **Alle** gilt dann für die Etiketten der Gestaltung des jetzigen Etiketts. Drucken, PDF und Bogenvorschau mischen die Gestaltungen in der Reihenfolge der Liste. Ändern Sie die Grösse des Etiketts (**Grösse ändern …** oder **Bogen wechseln …**), gilt sie für alle Gestaltungen zugleich, in einem Rückgängig-Schritt.

### Die Liste und die Bogen {#simple-labels-list}

Das Register **Etiketten** folgt dem Arbeitsablauf **1 Bogen, 2 Liste, 3 Gestalten, 4 Drucken**; die Abschnitte stehen untereinander, und das Register rollt, wenn der Platz nicht reicht. Jede Kopfzeile nennt rechts leise eine Zusammenfassung (Grösse und Zahl je Bogen, Zeilen und Datei, Etiketten und Bogen). Befehle stehen als flache Symbole in je einer Werkzeugzeile, Wahlen als Zeilen mit Bezeichnung; gerahmte Knöpfe gibt es nur für **Probedruck** und **Drucken …**. Jeder Befehl steht genau einmal da. In «Fortgeschritten» steht dieselbe Spalte im Andockfenster **Etiketten** mit Titelleiste (schliessbar, verschiebbar, auch schwebend), dort lassen sich die Abschnitte auf- und zuklappen; siehe [Etiketten](12-dateien.md#labels-dock).

### Liste importieren {#simple-labels-import}

Nach der Dateiwahl zeigt der Dialog **Liste importieren** die ersten Zeilen der Tabelle, bevor etwas übernommen wird:

- **Erste Zeile enthält die Spaltenüberschriften:** TANGENTA schlägt das Häkchen vor; Sie können es umschalten. Die Vorschau zeigt sofort, ob die erste Zeile Überschrift oder schon eine Adresse ist. Was Sie für eine Spalte gewählt haben (auch **(nicht übernehmen)**), bleibt beim Umschalten erhalten; nur Spalten, die Sie nicht angefasst haben, ordnet TANGENTA neu zu.
- **Feld:** Über jeder Spalte steht der Name des Felds. Er stammt aus der Überschrift, ohne Überschrift rät TANGENTA ihn aus dem Inhalt (vier oder fünf Ziffern ergeben **PLZ**, der Text danach **Ort**, Text mit Hausnummer **Strasse**, mit @ **E-Mail**), sonst heisst die Spalte «Spalte A», «Spalte B» und so weiter. Sie wählen einen bekannten Namen (Vorname, Nachname, Firma, Strasse, PLZ, Ort, Land …) oder tippen einen eigenen. **(nicht übernehmen)** lässt die Spalte weg.
- Die Namen werden die Spalten der Liste und damit die Platzhalter im Etikett, zum Beispiel {PLZ}.
- Hat die Datei mehr Spalten, als in den Dialog passen, rollen Sie die Vorschau waagrecht. Der Dialog öffnet sich breit genug für etwa acht Spalten (nie breiter als der Bildschirm), die Spaltenbreite folgt dem Inhalt.
- Unter der Vorschau stehen die Datei, bei CSV das erkannte Trennzeichen und der Zeichensatz sowie die Zahl der Adressen.

**Importieren** übernimmt die Liste und passt das Etikett an ihre Spalten an: Ein unveränderter Adressblock wird aus den Spalten der Liste neu gebaut (eine Zeile je Spalte; Vorname und Nachname bzw. PLZ und Ort in einer Zeile), bei einem selbst bearbeiteten Text werden die Platzhalter auf die Spalten umgestellt und Platzhalter ohne Spalte vom Etikett genommen; ein Hinweis über dem Etikett nennt, was entfernt wurde oder noch fehlt. Das Ganze lässt sich mit einem Schritt rückgängig machen. **Abbrechen** lässt alles, wie es war. Wer beim Anlegen der Etiketten auf **Später** geklickt hat, holt die Liste mit **Importieren …** im Register **Etiketten** (in «Fortgeschritten» im Andockfenster) oder unter **Extras > Etiketten > Liste importieren …**.

### Meine Adresse für Absenderetiketten {#simple-labels-address}

Beim ersten Absenderetikett fragt TANGENTA einmal nach Name, Strasse, PLZ und Ort. Mit **Merken** gelten sie für alle weiteren Etiketten; ändern können Sie sie unter **Optionen > Global > Meine Adresse**.

### Nummern erzeugen {#simple-labels-numbers}

**Nummern erzeugen …** legt fortlaufende Nummern in der Liste an: Vorsatz (zum Beispiel «INV-»), von, bis und Stellen.

### Die drei häufigen Fälle {#simple-labels-cases}

**Ein Bogen Absenderetiketten:** Zweck **Absender**, Bogen wählen, **Erstellen**. Ihre Adresse steht schon auf dem Etikett: aus **Optionen > Global > Meine Adresse**, sonst aus dem Zahlungsempfänger der QR-Rechnung; ist nichts hinterlegt, fragt TANGENTA einmal danach. Dasselbe Etikett steht auf allen Plätzen des Bogens; die **Anzahl** bestimmt, wie oft es gedruckt wird. **Drucken** gibt den Bogen aus.

**Empfängeretiketten aus einer Adressliste:** Zweck **Adressen**, Bogen wählen, **Erstellen**, dann **Importieren …** und die CSV- oder Excel-Datei wählen. Das Etikett enthält die Spalten als Platzhalter und zeigt die Werte des jetzigen Etiketts; stehen auf dem Etikett schon eine Beispieladresse aus Ihrer Liste, macht TANGENTA Platzhalter daraus. Mit **‹ ›** über der Liste blättern Sie durch die Etiketten. Zeilen, die Sie nicht brauchen, löschen Sie. Ist der Bogen angebrochen, schalten Sie mit dem Bleistift neben **Benutzte Plätze** das Markieren ein und klicken die benutzten Plätze im Bogen an. **Drucken …** gibt alle Bogen aus.

**Namen für Ablagekästchen aus einer getippten Liste:** Zweck **Beschriftungen**, Bogen wählen, **Erstellen**. Tippen Sie die Namen in die Spalte **Text** der Liste, einen pro Zeile. Der Text auf dem Etikett wird bei langen Namen kleiner, bei kurzen bleibt er gross. Für fortlaufende Nummern (zum Beispiel INV-001 bis INV-120) gibt es bei Zweck **Inventar** den Knopf **Nummern erzeugen …**: Vorsatz, von, bis und Stellen.

**Zehn Ordnerrücken, jeder anders:** Zweck **Ordnerrücken**, Bogen wählen, **Erstellen**. **Gilt für** steht schon auf **Nur dieses**. Tippen Sie auf Etikett 1 «Rechnungen» und «2027»; wählen Sie für das Jahr **Alle**, dann gilt es für alle Ordner. Mit `Strg+Enter` legen Sie das nächste Etikett an und tippen «Belege» drüber. So weiter bis Etikett 10. Auf «Steuern» wählen Sie Rot und tippen «2026» (nur dieses Etikett). **Drucken …** gibt 2 Bogen aus (7 und 3 Etiketten); der Rest bleibt frei.

**Konfitürengläser:** Zweck **Gläser und Geschenke**, Bogen wählen. Etikett 1: «Erdbeere» und das Bild einer Erdbeere. `Strg+Enter`, «Aprikose», das Bild tauschen, die Bandfarbe Orange (nur dieses). Mit **Alle** setzen Sie «Juli 2027» ins Datum; es gilt für alle Sorten. Stellen Sie die **Anzahl** je Sorte auf 6 und drucken Sie.

**Ablagekästchen:** Zweck **Beschriftungen**, Bogen wählen. Kopieren Sie die Namen aus Ihren Notizen und fügen Sie sie in die Liste ein: Jede Zeile wird ein Etikett. Setzen Sie auf «Batterien» das Symbol Blitz dazu (nur dieses Etikett). Ist der Bogen angebrochen, klicken Sie unter **4 Drucken** auf den Bleistift neben **Benutzte Plätze**, klicken die benutzten Plätze an und schliessen mit **Fertig**. Dann drucken Sie.

**Herunterladen:** Bei einem Etikettendokument ergeben **PDF für die Druckerei** und **PDF zum Verschicken** die Etikettenbogen zum Drucken, mit allen Zeilen mal Anzahl und ohne die benutzten Plätze. Bilder (PNG, JPG) und SVG bleiben je Etikett eine Datei.

> **Tipp:** Drucken Sie zuerst mit **Probedruck** auf gewöhnliches Papier und halten Sie es gegen das Licht an den Etikettenbogen. Mehr dazu in «Fortgeschritten»: [Etiketten](12-dateien.md#labels).

## Herunterladen {#simple-download}

**Datei > Herunterladen …** fragt nicht nach Dateiformaten, sondern nach dem Zweck:

| Zweck | Ergebnis |
|---|---|
| **PDF für die Druckerei** | Endformat mit Anschnitt (Wert aus der Kontextleiste, sonst 3 mm), fehlender Anschnitt gespiegelt, Voreinstellung Druckvorstufe (CMYK); jede Seite ein eigenes Blatt mit Endformat (TrimBox) und Anschnitt (BleedBox) |
| **PDF zum Verschicken** | kleines PDF, Schriften eingebettet, Text durchsuchbar, [Links](04-objekte.md#links) anklickbar |
| **Bild PNG** | für Bildschirm und Web, je Seite ein Bild |
| **Bild JPG** | für Fotos und Mail, kleine Dateien, je Seite ein Bild |
| **SVG** | Vektorgrafik fürs Web, je Seite eine Datei |

1. Wählen Sie **Datei > Herunterladen …** und dann den Zweck.
2. Wählen Sie unter **Seiten:** **Alle** oder **Nur** und tragen Sie die Seiten ein, zum Beispiel `1-3, 5`.
3. Klicken Sie **Herunterladen** und wählen Sie Ordner und Dateinamen. Für die Druckerei schlägt TANGENTA «Name – druckfertig.pdf» vor.

Die Statusleiste meldet danach, wo die Datei liegt. Bilder von mehreren Seiten bekommen eine Nummer im Namen, zum Beispiel `Plakat-1.png`, `Plakat-2.png`. Papierformate werden als Bild mit 150 dpi geschrieben, Bildschirmformate genau in ihren Pixeln.

Vor einem **PDF für die Druckerei** prüft TANGENTA die gewählten Seiten, siehe [Vor dem Druck prüfen](#simple-print-check); dazu gehören die Regeln eines verknüpften CI. Vor einem **PDF zum Verschicken** prüft es nur die Regeln des CI, wie bei **Als PDF freigeben**. CMYK braucht Ghostscript; fehlt es, entsteht das PDF trotzdem, und die Statusleiste nennt, was fehlt.

> **Achtung:** Für den Druck brauchen Fotos rund 300 dpi in der gedruckten Grösse. Wie Sie zu kleine Fotos finden und hochrechnen, zeigt [Bilder für den Druck hochrechnen](18-ablaeufe.md#workflow-upscale).

Mehr dazu: [Für den Druck vorbereiten](12-dateien.md#print-ready), [PDF](12-dateien.md#dlg-pdf), [Exportieren](12-dateien.md#dlg-export).

### Vor dem Druck prüfen {#simple-print-check}

Bevor TANGENTA ein **PDF für die Druckerei** schreibt, prüft es die gewählten Seiten auf die häufigsten Fehler im Druck. Findet es nichts, lädt es gleich herunter. Sonst zeigt es die Liste **Vor dem Druck prüfen**:

- Jeder Punkt nennt das Problem, die Seite und was zu tun ist.
- **Gehe zu** zeigt die Seite und wählt das Objekt aus. Das Herunterladen unterbleibt dann; korrigieren Sie das Objekt und klicken Sie danach wieder **Herunterladen**.
- **Beheben** korrigiert das Problem mit einem Klick, wo das geht; danach prüft TANGENTA neu. Jedes **Beheben** ist ein Rückgängig-Schritt.
- **Trotzdem herunterladen** schreibt das PDF, wie es ist; **Abbrechen** schreibt nichts.

Die Liste öffnen Sie auch ohne herunterzuladen: **Vor dem Druck prüfen …** im Aufklapper von **Datei > Herunterladen …** unter **PDF für die Druckerei** oder **Datei > Vor dem Druck prüfen …**. Dort lädt **PDF für die Druckerei herunterladen …** danach ohne weitere Prüfung herunter.

| Geprüft wird | Warum | **Beheben** |
|---|---|---|
| Text, QR-Code, Strichcode, Tabelle oder Diagramm im [Sicherheitsabstand](#simple-guides) (4 mm vom Schnitt) | die Druckerei schneidet auf etwa 1 mm genau; was so nah am Rand liegt, wirkt schief oder wird angeschnitten | rückt es in den sicheren Bereich, wenn es hineinpasst |
| Text, der über den Seitenrand ragt | ein Teil fällt beim Schneiden weg | rückt ihn in den sicheren Bereich |
| kleine Formen und Bilder knapp am Rand | wie beim Text | rückt sie nach innen |
| Flächen, Fotos und Rahmen, die an den Rand reichen, aber nicht ganz in den Anschnitt, oder die knapp davor enden | nach dem Schneiden bleibt ein weisser Streifen, oder der gespiegelte Anschnitt fällt auf | zieht sie bis an den Rand des Anschnitts: Flächen gestreckt, Fotos, Rahmen und Gruppen gleichmässig vergrössert |
| Bilder unter 300 dpi in der gedruckten Grösse | sie wirken im Druck unscharf | öffnet [Auflösung mit KI erhöhen](08-bitmaps.md#dlg-ai-upscale) für dieses Bild (auf Wunsch für alle Bilder) |
| leere Fotorahmen («Foto hierher ziehen») und leere Bildzellen von Tabellen | sie bleiben im Druck leer | entfernt den leeren Fotorahmen |
| Mustertext aus den Layouts und dem Register **Text**, zum Beispiel «Titel», «Hier steht Ihr Text …» oder «Lorem ipsum» | er käme so in den Druck | löscht den Mustertext |
| Schrift unter 6 pt | gedruckt kaum lesbar | vergrössert die kleinen Stellen auf 6 pt |
| schwacher Kontrast zwischen Schrift und Hintergrund (unter 3 : 1) | gedruckt wirkt die Schrift noch blasser | setzt die Schrift auf Schwarz oder Weiss, je nachdem, was besser lesbar ist |
| Farben und Schriften, die nicht zum verknüpften CI gehören | das Erscheinungsbild stimmt nicht | – (Hausfarbe oder Schrift im Register [Marke](#simple-marke) wählen) |
| weitere Punkte der PDF-Vorabkontrolle: fehlende Schriften, ungültige QR-Rechnung, Haarlinien, RGB-Farben … | siehe [PDF](12-dateien.md#dlg-pdf) | – |

Rote Punkte sind Fehler, orange Warnungen. Punkte mit einem blauen **i** sind Hinweise und halten das Herunterladen nicht auf. Zum Beispiel ergänzt TANGENTA bei einer einfarbigen Fläche, die genau bis an den Rand reicht, den Anschnitt beim Herunterladen gespiegelt; das sieht man nicht.

> **Tipp:** Setzen Sie oben in der Liste den Haken **Sicherheitsabstand auf der Seite anzeigen**. Dann sehen Sie die Linie, innerhalb der Text und Wichtiges stehen sollten, schon beim Gestalten.

## Sicherheitsabstand, Hilfslinien und Spalten {#simple-guides}

Im Menü **Ansicht** von «Einfach» stehen drei Hilfen fürs saubere Ausrichten. Sie erscheinen nur am Bildschirm, nie im Druck, im PDF oder in Bildern.

| Befehl | Wirkung |
|---|---|
| **Sicherheitsabstand anzeigen** | eine orange gestrichelte Linie 4 mm innerhalb des Seitenrands. Text, Logos und alles Wichtige gehören innerhalb dieser Linie; was darüber hinausgeht, kann beim Schneiden angeschnitten werden. Ein zweiter Klick blendet sie aus |
| **Hilfslinien** | blendet die Hilfslinien ein und aus |
| **Spalten und Ränder …** | setzt Hilfslinien für einen Rand rundum und gleich breite Spalten, siehe [Spalten und Ränder](#simple-columns) |

Die rot gestrichelte Linie ausserhalb der Seite ist der Anschnitt: So weit sollen randabfallende Fotos und Flächen über den Rand reichen. Sie stellen ihn in der [Kontextleiste](#simple-context) bei **Anschnitt:** ein.

### Spalten und Ränder {#simple-columns}

1. Wählen Sie **Ansicht > Spalten und Ränder …**.
2. Stellen Sie **Rand:**, **Spalten:** und **Abstand zwischen den Spalten:** ein. Die Vorschau rechts zeigt die Seite mit den Spalten.
3. Mit **Auf allen Seiten** kommen die Linien auf jede Seite, sonst nur auf die aktuelle.
4. Klicken Sie **Hilfslinien setzen**.

Die Linien erscheinen in der Farbe der Voreinstellungen (grün). Ein erneutes **Hilfslinien setzen** ersetzt sie, **Spalten und Ränder entfernen** nimmt sie wieder weg; Hilfslinien, die Sie selbst gezogen haben, bleiben dabei. Beides ist ein Rückgängig-Schritt. Mehr Möglichkeiten (Raster, einzelne Linien, Farben) bieten die [Hilfslinien](11-seiten-ebenen.md#guides) in «Fortgeschritten».

## Hinweise beim ersten Mal {#simple-hinweise}

Arbeiten Sie zum ersten Mal in «Einfach», zeigt TANGENTA drei kurze Hinweise mit einem Pfeil:

1. **Alles zum Einfügen** zeigt auf die Seitenleiste.
2. **Ändern** zeigt auf die Kontextleiste.
3. **Fertig?** zeigt auf die Menüleiste und nennt **Datei > Herunterladen …**.

**Weiter** führt zum nächsten Hinweis, **Fertig** schliesst den letzten, **Überspringen** schliesst alle. Die Hinweise erscheinen erst, wenn ein Dokument offen ist, nie über der Startseite und nie zusammen mit der Frage nach der Perspektive. Sie sperren nichts: Sie können daneben weiterarbeiten.

TANGENTA zeigt die Hinweise nur einmal. **Hilfe > Hinweise wieder anzeigen** (nur in «Einfach») zeigt sie noch einmal.
