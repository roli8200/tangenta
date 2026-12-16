# CI und Projekte

Ein CI (Corporate Identity, Erscheinungsbild) legt fest, wie die Drucksachen eines Kunden aussehen: Hausfarben, Schriften, Absatzstile, Logos, feste Texte und das Seitenformat. TANGENTA hält das CI in einer eigenen Datei, dem **CI-Paket**, und verknüpft Dokumente damit. Projekte fassen die Dokumente eines Auftrags in einem Ordner mit eigenem CI zusammen.

## Worum es geht {#ci-overview}

Stellen Sie sich das CI als Regelheft vor, das die Grafikabteilung (bei grösseren Firmen die Abteilung «Intake») einmal anlegt und pflegt. Wer danach einen Flyer, eine Visitenkarte oder ein Inserat gestaltet, verknüpft sein Dokument mit diesem Regelheft. TANGENTA übernimmt daraus die Stile und Farben und achtet darauf, dass die Regeln eingehalten werden.

- **CI-Paket** (Endung **.vci**): eine Datei mit Farben, Absatz- und Zeichenstilen, erlaubten Schriften, Logos, Textvariablen (zum Beispiel ein Impressum), Seitenformat mit Satzspiegel und Raster, auf Wunsch einer Masterseite und Verweisen auf Vorlagen. Jedes Element hat einen Namen bzw. eine Rolle, etwa die Farbe «Hausrot», den Absatzstil «Titel» oder das Logo «Hauptlogo farbig».
- **Drei Ebenen**: Kunde → Projekt → Publikation. Das Kunden-CI gilt für alles; ein Projekt-CI ergänzt oder ändert einzelne Elemente für eine Kampagne; eine Publikation (etwa die Visitenkarte) kann noch einmal abweichen.
- **Sperren**: Ein gesperrtes Element lässt sich weder in einer tieferen Ebene noch im Dokument ändern.
- **Verknüpft statt kopiert**: Das Dokument merkt sich, mit welchem Paket in welcher Version es arbeitet. Ändert Intake das CI, fragt TANGENTA beim nächsten Öffnen: «CI aktualisiert – übernehmen?».
- Das Dokument hält den übernommenen Stand selbst: Es bleibt auch ohne Zugriff auf das Paket benutzbar, und die Sperren gelten weiter.

## Ebenen und Kaskade {#ci-cascade}

Jedes CI-Paket gehört zu einer Ebene und verweist auf sein übergeordnetes CI. Für ein Dokument führt TANGENTA die Ebenen von oben nach unten zusammen:

| Fall | Ergebnis |
|---|---|
| Eine tiefere Ebene hat ein Element, das es oben nicht gibt | Das Element kommt dazu (ergänzen). |
| Eine tiefere Ebene hat ein gleichnamiges Element derselben Art | Es ersetzt das obere (übersteuern). |
| Das obere Element ist gesperrt | Es bleibt, wie es ist. Die Abweichung darunter gilt nicht; der CI-Editor zeigt sie rot mit «gesperrt in … – wird nicht übernommen». |
| Eine Ebene verbietet CI-fremde Farben oder Schriften | Das Verbot gilt auch für alle Ebenen darunter. |

Bei jedem Element steht seine **Herkunft**, zum Beispiel «Kunde Rösterei Talwind, gesperrt» oder «Projekt Herbstaktion (übersteuert Kunde)». Das Seitenformat, das ein Dokument bekommt, ist das der tiefsten Ebene.

TANGENTA sucht das übergeordnete CI zuerst am gespeicherten Ort (relativ zum Paket), dann im globalen CI-Ordner nach dem Dateinamen und zuletzt nach der Kennung des Pakets. Fehlt es, oder verweisen zwei Pakete im Kreis aufeinander, meldet TANGENTA das, statt ein halbes CI zu verwenden.

## Sperren und Regeln {#ci-rules}

Gesperrte Elemente sind im Dokument mit einem **Schloss** markiert und lassen sich nicht ändern oder löschen:

- Im Andockfenster **Stile** sind **Neu festlegen**, **Umbenennen …** und **Löschen** ausgegraut, der Tooltip nennt den Grund: «Gesperrt durch CI «Name»». **Bearbeiten …** öffnet den Stil nur zum Ansehen.
- In der **Dokumentpalette** tragen gesperrte Farben ein kleines Schloss; **Farbe bearbeiten …** und **Aus der Palette entfernen** sind ausgegraut.
- In der **Eigenschaftsleiste** (ohne Auswahl) sind Papierformat, Breite, Höhe sowie Hoch- und Querformat ausgegraut, wenn das CI das Seitenformat sperrt.

Was dennoch versucht wird (etwa über ein Skript), weist TANGENTA zurück und meldet es in der Statusleiste.

Jedes CI legt im CI-Editor fest, ob **CI-fremde Farben** und **CI-fremde Schriften** erlaubt sind. Sind sie verboten:

- bietet die Farbwahl nur noch die Farben des CI an (ein kleines Fenster mit den Farbfeldern und ihren Namen),
- lehnt TANGENTA fremde Farben aus der Farbpalette ab,
- zeigt die Schriftliste nur die Schriften des CI und die Schriften seiner Stile.

Was auf anderem Weg ins Dokument kommt (eingefügt, importiert), findet die [CI-Prüfung](#dlg-ci-check).

### Neue Texte und Objekte im CI-Dokument {#ci-defaults}

In einem Dokument mit CI beginnt Neues gleich im CI:

- **Neuer Text** (Textwerkzeug, Seitenzahl, eingefügter Text) bekommt den **Grundstil** des CI: Schrift, Grösse und Farbe dieses Absatzstils, und der Absatz ist mit dem Stil verknüpft. Welcher Absatzstil das ist, legt das CI im CI-Editor fest (**Grundstil für neuen Text**); ohne Angabe nimmt TANGENTA «Grundtext», «Standard», «Fliesstext» oder «Text», sonst den ersten Absatzstil des CI.
- Verbietet das CI fremde Farben, haben **neue Formen** keine fremde Füllung und eine Kontur in der dunkelsten CI-Farbe statt Schwarz; neuer Text ohne eigene Stilfarbe nimmt ebenfalls diese Farbe.

### Farben als Verweis {#ci-color-links}

Ein Absatzstil oder ein Logo im CI kann seine Farbe als **Verweis** auf eine CI-Farbe tragen, z. B. «Titel» in «Talwind-Rot». Ändert Intake die Farbe «Talwind-Rot», folgen nach dem Übernehmen der Titelstil, alle Texte mit diesem Stil und jedes Logo im Dokument, auch die schon platzierten. So entstehen Verweise:

- **Aus aktuellem Dokument übernehmen …** verwandelt Farben, die einem Farbstil des Dokuments entsprechen, in Verweise (in Stilen, Logos und der Masterseite).
- Ein Logo **aus der Auswahl im Dokument** verweist auf die CI-Farben, deren Wert es trägt.
- Im Stil-Dialog bietet das Menü am Knopf der Schriftfarbe die Farbstile an («Farbstil «Name»»); auch eine Farbe, die genau einem Farbstil entspricht, wird zum Verweis. Die Beschreibung unten nennt dann «Farbe «Name» (#Wert)».

Dasselbe gilt im Dokument selbst: Ändert sich ein Farbstil, folgen alle Stile und Texte, die auf ihn verweisen. Färben Sie einen solchen Text beim Schreiben von Hand um, gilt an dieser Stelle der neue Wert und kein Verweis mehr.

### Farbwahl mit den CI-Farben {#dlg-ci-colors}

Verbietet das CI fremde Farben, öffnet jede Farbwahl (Füllung, Kontur, Schriftfarbe …) statt des gewohnten Farbdialogs ein kleines Fenster. Oben steht «Das CI «Name» erlaubt nur seine eigenen Farben.», darunter je Farbe des CI ein Knopf mit Farbfeld, Name und Farbwert (z. B. «Hausrot  #c8102e»). Die aktuelle Farbe ist eingedrückt, wenn sie zum CI gehört. Klicken Sie eine Farbe an und bestätigen Sie mit **OK**; ohne gewählte Farbe bleibt das Fenster offen. **Abbrechen** lässt alles, wie es war.

## Der CI-Editor {#dlg-ci-editor}

**Layout > CI > CI-Editor …** (auch **CI-Editor …** im Andockfenster Projekt/CI) öffnet den Editor, mit dem Designer bzw. Intake CI-Pakete anlegen und pflegen. Oben stehen die Befehle:

| Befehl | Wirkung |
|---|---|
| **Neu** | leeres CI der Ebene Kunde |
| **Öffnen …** | ein CI-Paket (.vci) öffnen |
| **Speichern**, **Speichern unter …** | das Paket speichern; jede Speicherung erhöht die **Version** um eins |
| **Aus aktuellem Dokument übernehmen …** | Farben (Farbstile und Dokumentpalette), Absatz- und Zeichenstile, die Schriften der Stile, Seitenformat mit Satzspiegel und Raster, die Masterseite und die Auswahl als Logo ins CI holen; gleichnamige Elemente werden ersetzt |
| **Signiert speichern …** | mit dem privaten Schlüssel signieren und speichern (siehe [Signieren](#ci-signing)) |
| **Schlüsselpaar erzeugen …** | einen neuen Schlüssel für Intake anlegen |

Darunter zeigt ein Kopf den Namen, die Ebene (farbiges Feld), die Version, den Zustand der Signatur und das übergeordnete CI.

**Register Allgemein**: Name, Ebene (Kunde, Projekt, Publikation), Beschreibung und Kennung; **Übergeordnetes CI** mit **Wählen …** und **Kein übergeordnetes CI**; die Regeln **CI-fremde Farben erlaubt** und **CI-fremde Schriften erlaubt** sowie den **Grundstil für neuen Text** (siehe [Neue Texte und Objekte](#ci-defaults)); die Signatur und die **Vertrauenswürdigen Schlüssel für die Ebenen darunter**.

**Register Farben, Stile, Schriften, Logos, Textvariablen und Seite**: links die Liste mit **Name**, **Wert**, **Herkunft** und **Sperre**, rechts eine Vorschau (Farbfeld, Schriftprobe, Logo, Seite mit Satzspiegel). Eigene Elemente stehen schwarz, geerbte grau mit ihrer Herkunft.

- **Neu …** legt ein Element an. Farben bekommen einen Namen und eine Farbe, Stile öffnen den gewohnten Stil-Dialog, Schriften eine Rolle (z. B. «Hausschrift») und eine Familie. Ein Logo entsteht **aus der Auswahl im Dokument** oder **aus einer Bilddatei**; im Register Seite wählen Sie zwischen **Seite und Satzspiegel**, **Masterseite** (aus dem aktuellen Dokument) und **Vorlage** (eine .vte-Datei).
- **Bearbeiten …** (oder Doppelklick) ändert ein eigenes Element.
- **Übersteuern** übernimmt ein geerbtes Element in dieses CI, damit Sie es hier ändern können. Bei einem oben gesperrten Element ist der Knopf ausgegraut.
- **Entfernen** löscht ein eigenes Element; ein geerbtes erscheint danach wieder mit seiner Herkunft.
- Das Häkchen in der Spalte **Sperre** sperrt ein Element für alle Ebenen darunter und für die Dokumente.

Im Register **Seite** gelten alle Masse in Millimetern; 0 heisst «keine Angabe». Die Ränder werden im Dokument zu Hilfslinien (Satzspiegel), Spalten mit Spaltenabstand ebenfalls; das Grundlinienraster und das Dokumentraster stellt TANGENTA in den Dokumentoptionen ein.

### CI-Schrift {#dlg-ci-font}

**Neu …** bzw. **Bearbeiten …** im Register **Schriften** des CI-Editors:

| Feld | Wirkung |
|---|---|
| **Rolle:** | wofür die Schrift steht, z. B. «Hausschrift» oder «Auszeichnung»; leer = der Name der Schrift |
| **Schrift:** | die Schriftfamilie (Liste mit Suche, wie in der Eigenschaftsleiste) |

Ohne gewählte Schrift legt **OK** nichts an.

### Textvariable {#dlg-ci-variable}

**Neu …** bzw. **Bearbeiten …** im Register **Textvariablen**: ein fester Text, den alle Dokumente des CI gleich verwenden.

| Feld | Wirkung |
|---|---|
| **Name:** | Name der Variablen, z. B. «Impressum», «Absender» oder «Slogan»; ohne Namen legt **OK** nichts an |
| **Text:** | der Text, auch über mehrere Zeilen |

### Seite und Satzspiegel {#dlg-ci-page}

**Neu …** im Register **Seite** mit der Wahl **Seite und Satzspiegel** (oder **Bearbeiten …** einer solchen Seite). Alle Masse in mm; 0 heisst «keine Angabe».

| Feld | Wirkung |
|---|---|
| **Name:** | Name des Seitenformats, z. B. «Brief A4» |
| **Breite:**, **Höhe:** | Seitengrösse (mindestens 1 mm) |
| **Rand oben:**, **Rand unten:** | Satzspiegel oben und unten |
| **Rand innen (links):**, **Rand aussen (rechts):** | Satzspiegel links (innen) und rechts (aussen) |
| **Spalten:** | Anzahl Spalten im Satzspiegel (1 bis 12) |
| **Spaltenabstand:** | Lücke zwischen den Spalten |
| **Grundlinienraster:** | Abstand der Grundlinien |
| **Erste Grundlinie:** | wo die erste Grundlinie liegt |
| **Dokumentraster:** | Abstand des Dokumentrasters |

Die Ränder und Spalten werden im Dokument zu Hilfslinien (Satzspiegel).

### Aus aktuellem Dokument übernehmen {#dlg-ci-take-over}

**Aus aktuellem Dokument übernehmen …** in der Leiste des CI-Editors holt Elemente aus dem Dokument, das gerade offen ist, ins CI. Gleichnamige Elemente werden ersetzt. Die Zahlen in Klammern sagen, wie viel das Dokument enthält.

| Feld | Wirkung | Vorgabe |
|---|---|---|
| **Farben (Farbstile und Dokumentpalette, n)** | alle Farbstile und die Farben der Dokumentpalette | ein, wenn es welche gibt |
| **Absatz- und Zeichenstile (n)** | alle Absatz- und Zeichenstile | ein, wenn es welche gibt |
| **Schriften der Stile** | die Schriften, die diese Stile verwenden, als CI-Schriften | wie die Stile |
| **Seitenformat, Satzspiegel und Raster** | Seitenformat, Satzspiegel und Raster des Dokuments | ein |
| **Masterseite** | die Objekte der Masterseite | aus |
| **Auswahl als Logo (n Objekt(e))** und Name (Vorgabe «Hauptlogo») | die ausgewählten Objekte als Logo; nur, wenn etwas ausgewählt ist | aus |

**Übernehmen** holt alles Angehakte auf einmal. Farben in Stilen, Logos und der Masterseite, die einem Farbstil des Dokuments entsprechen, kommen als [Verweis](#ci-color-links) ins CI und folgen damit jeder späteren Änderung der Farbe.

## Signieren {#ci-signing}

Sperren schützen vor Versehen. Gegen Absicht schützt erst die **Signatur**: Intake signiert das Paket mit einem privaten Schlüssel, und TANGENTA lehnt jedes signierte Paket ab, das danach verändert wurde, sei es eine Farbe, ein Stil oder ein Logo.

1. **Schlüsselpaar erzeugen …**: Name für die Signatur eingeben (z. B. «Intake Muster AG») und den **privaten Schlüssel** als Datei (.vcikey) speichern. Diese Datei bleibt bei Intake; sie gehört nie ins CI-Paket und nie auf ein Netzlaufwerk für alle. Der **öffentliche Schlüssel** steht danach in der Zwischenablage, zusammen mit seinem Fingerabdruck.
2. Den öffentlichen Schlüssel gibt Intake der IT. Sie trägt ihn als `TrustedCiKeys` ein (siehe [Globaler CI-Ordner](#ci-global-folder)).
3. **Signiert speichern …** und die Schlüsseldatei wählen. Im Register Allgemein steht danach «Signiert von … am …» mit dem Fingerabdruck und ob der Schlüssel bekannt ist.

Darf eine Agentur das Projekt-CI selbst pflegen, trägt Intake deren öffentlichen Schlüssel im Kunden-CI unter **Vertrauenswürdige Schlüssel für die Ebenen darunter** ein. Pakete darunter mit diesem Schlüssel gelten dann als vertrauenswürdig.

| Paket | ohne Richtlinie | mit `RequireSignedCi = 1` |
|---|---|---|
| nicht signiert | erlaubt | abgelehnt |
| signiert, Schlüssel bekannt | erlaubt | erlaubt |
| signiert, Schlüssel unbekannt | erlaubt («Schlüssel unbekannt») | abgelehnt |
| signiert und danach verändert | **abgelehnt** | **abgelehnt** |

Wer ein signiertes Paket ändert und ohne Schlüssel speichert, entfernt damit die Signatur.

## Globaler CI-Ordner für die IT {#ci-global-folder}

Die Kunden-CIs liegen am besten zentral, zum Beispiel auf einem Netzlaufwerk, auf das nur Intake schreiben darf. TANGENTA sucht dort beim Verknüpfen und beim Anlegen von Projekten und findet dort auch übergeordnete CIs, deren gespeicherter Pfad nicht mehr stimmt. Den Ordner stellen Sie unter **Extras > Optionen … > Global > Vorlagen** im Abschnitt **CI-Pakete für alle Benutzer (global)** ein; leer heisst der Ordner `CI` neben dem globalen Vorlagenordner, unter Windows `C:\ProgramData\Tangenta\CI`.

Die IT kann den Ordner und die Signaturregeln an denselben Stellen vorgeben wie den [Vorlagenordner](12-dateien.md#template-folders):

| Schlüssel | Wert | Bedeutung |
|---|---|---|
| `GlobalCiFolder` | Text | globaler CI-Ordner |
| `GlobalCiFolderHasPriority` | `1` | der Ordner gilt immer, das Feld in den Optionen ist gesperrt |
| `TrustedCiKeys` | Text | öffentliche Schlüssel von Intake, getrennt durch Komma, Strichpunkt oder Leerzeichen |
| `RequireSignedCi` | `1` | nur signierte Pakete mit bekanntem Schlüssel |

- **Windows**: unter `HKLM\Software\TANGENTA` (Gruppenrichtlinie oder .reg-Datei); `GlobalCiFolderHasPriority` und `RequireSignedCi` als DWORD.
- **Linux**: in `/etc/tangenta/tangenta.ini` im Abschnitt `[Ci]`; ist dort ein Ordner eingetragen, gilt er ohne weitere Angabe als verbindlich.
- **macOS**: im Profil bzw. in `ch.tangenta.Tangenta.plist`, Schlüssel auf oberster Ebene.

```ini
# /etc/tangenta/tangenta.ini
[Ci]
GlobalCiFolder=/srv/firma/ci
TrustedCiKeys=Base64-Schlüssel-von-Intake
RequireSignedCi=1
```

## Projekte {#ci-projects}

Ein Projekt ist ein Ordner mit der Datei `project.json`, einem eigenen CI und den Unterordnern **Dokumente**, **Bilder** und **Ausgabe**:

```
Herbstaktion 2027/
  project.json
  CI/Herbstaktion 2027.vci    Projekt-CI (erbt vom Kunden-CI)
  Dokumente/
  Bilder/
  Ausgabe/
```

### Neues Projekt {#dlg-new-project}

**Datei > Neues Projekt …** fragt nach dem **Namen**, dem **Ort** (Vorgabe: «TANGENTA-Projekte» unter Dokumente) und dem **Kunden-CI** (aus dem globalen CI-Ordner, «Andere Datei …» oder «(ohne Kunden-CI)»). **Anlegen** erstellt den Ordner mit allem darin und ein leeres Projekt-CI, das alles vom Kunden-CI erbt. **Datei > Projekt öffnen …** öffnet ein bestehendes Projekt über seine `project.json`.

Solange ein Projekt offen ist:

- bekommt jedes **neue Dokument** das Projekt-CI, auch ein neues Dokument **aus einer Vorlage**;
- schlägt **Speichern unter** den Ordner **Dokumente** des Projekts vor;
- zeigt das Andockfenster Projekt/CI die Dokumente des Projekts.

**Datei > Als PDF freigeben …**, **Datei > Exportieren …** und **Datei > Im Web veröffentlichen: HTML …** schlagen für ein Dokument im Projektordner den Ordner **Ausgabe** des Projekts vor, mit dem Namen des Dokuments (z. B. «Flyer Herbst.pdf»), auch wenn das Projekt gerade nicht offen ist.

### Andockfenster Projekt/CI {#docker-project-ci}

**Fenster > Andockfenster > Projekt/CI** (oder **Layout > CI > Andockfenster Projekt/CI**):

- Oben das offene Projekt mit den Knöpfen **Neues Projekt …**, **Projekt öffnen …** und **Projekt schliessen**, darunter die Dokumente (Doppelklick öffnet), **Neues Dokument** und **Ordner** (öffnet den Projektordner im Dateimanager).
- Darunter das CI des aktiven Dokuments mit Name, Ebene, Version und der Kette («Rösterei Talwind → Herbstaktion 2027»), mit **Verknüpfen …**, **CI-Editor …** und **Prüfen …**. Ist das Dokument noch nicht verknüpft, steht dort das Projekt-CI.
- Die Elemente nach Art geordnet, je mit Vorschau, **Herkunft** und Schloss.

Ein Doppelklick verwendet ein Element: Eine **Farbe** füllt die Auswahl, ein **Stil** wird zugewiesen, eine **Schrift** auf den gewählten Text gesetzt, eine **Textvariable** an der Schreibmarke eingefügt (dazu mit dem Textwerkzeug in den Text klicken), ein **Logo** mitten auf die Seite gesetzt und eine **Vorlage** als neues Dokument geöffnet. Logos und Farben lassen sich auch auf die Zeichenfläche ziehen.

Ein Doppelklick auf einen **Absatz- oder Zeichenstil**, während Sie mit dem Textwerkzeug schreiben, gilt für den Absatz an der Schreibmarke bzw. die markierten Zeichen; sonst für die gewählten Texte. Textvariablen und Felder im Absatz bleiben dabei Variablen. Nach jedem Doppelklick ist die Zeichenfläche wieder bereit: Sie schreiben gleich weiter.

Eine Textvariable aus dem CI bleibt im Text eine Variable: Ändert Intake das Impressum, ändert es sich nach dem Übernehmen in allen Dokumenten. Beim Schreiben steht dort ihr Name in spitzen Klammern, z. B. «‹Impressum›»; diese Platzhalter prüft die Rechtschreibung nicht.

## Dokument mit einem CI verknüpfen {#dlg-ci-link}

Ohne Projekt verknüpfen Sie ein Dokument selbst: **Layout > CI > CI verknüpfen …** zeigt die Pakete im globalen CI-Ordner mit Ebene, Version und Ort; **Andere Datei …** wählt ein Paket anderswo. Unter der Liste steht die Kette des gewählten Pakets mit der Zahl der Elemente und der gesperrten. **Verknüpfen** übernimmt das CI in einem Rückgängig-Schritt:

- Absatz-, Zeichen- und Farbstile des CI ersetzen gleichnamige Stile des Dokuments; Texte mit diesen Stilen folgen.
- Die CI-Farben stehen vorne in der Dokumentpalette.
- Das Seitenformat gilt für alle Seiten; die Ränder und Spalten werden Hilfslinien, das Grundlinienraster wird eingestellt.
- Eine Masterseite aus dem CI kommt als Ebene «CI: …» zuunterst auf die Masterseite (gesperrt, wenn das Element im CI gesperrt ist).

Der Verweis auf das Paket wird relativ zum Dokument gespeichert, so bleibt er gültig, wenn Sie den ganzen Projektordner verschieben. **Layout > CI > CI-Verknüpfung lösen** trennt das Dokument vom CI: Stile und Farben bleiben als eigene, Sperren und Aktualisierungen entfallen.

## CI aktualisieren {#ci-update}

Beim Öffnen eines verknüpften Dokuments liest TANGENTA das Paket (und seine übergeordneten CIs) neu. Gibt es einen neueren Stand, erscheint über der Zeichenfläche die Leiste **CI aktualisiert – übernehmen?**. Sie nennt das CI der Kette, das sich geändert hat, mit seinen Versionen, z. B. «Rösterei Talwind (Kunde), Version 1 → 2», auch wenn das Dokument mit dem Projekt-CI verknüpft ist, und die Zahl der Änderungen:

- **Übernehmen** setzt Stile, Farben und Seitenformat auf den neuen Stand (ein Rückgängig-Schritt). Eine CI-Farbe, die es so nicht mehr gibt (z. B. das alte Talwind-Rot), verschwindet aus den eigenen Farben der Dokumentpalette; verwendet ein Objekt sie noch, steht sie bei den vorkommenden Farben.
- **Änderungen …** zeigt die Übersicht: jede Änderung als **Neu**, **Geändert** oder **Entfernt** mit dem Wert vorher und nachher.
- **Später** blendet die Leiste aus; das Dokument behält seinen Stand. **Layout > CI > CI aktualisieren** fragt jederzeit erneut.

### Übersicht der Änderungen {#dlg-ci-update}

**Änderungen …** in der Leiste öffnet das Fenster **CI aktualisiert**. Oben steht «Geändert:» mit jedem geänderten CI der Kette und seinen Versionen (z. B. «Rösterei Talwind (Kunde), Version 1 → 2»), darunter das CI, mit dem das Dokument verknüpft ist, und die Zahl der Änderungen. Die Liste zeigt je Änderung:

| Spalte | Inhalt |
|---|---|
| **Änderung** | **Neu**, **Geändert** oder **Entfernt** |
| **Element** | welche Farbe, welcher Stil, welche Schrift oder welches Seitenformat |
| **Vorher**, **Nachher** | der bisherige und der neue Wert |

**Übernehmen** setzt Stile, Farben und Seitenformat des Dokuments auf den neuen Stand (ein Rückgängig-Schritt), **Später** schliesst das Fenster, ohne etwas zu ändern.

Fehlt das Paket oder lehnt TANGENTA es ab (verändert, unbekannter Schlüssel), sagt die Leiste das, und das Dokument arbeitet mit dem gespeicherten Stand weiter. Ein Element, das aus dem CI entfernt wurde, bleibt im Dokument als eigener Stil bestehen.

## CI-Prüfung {#dlg-ci-check}

**Layout > CI > CI-Prüfung …** (oder **Prüfen …** im Andockfenster) listet alle Farben und Schriften im Dokument, die das CI verbietet: Füllfarben, Konturfarben, Textfarben und Schriften, je mit Seite und Objekt («Text», «Kurve», «Rechteck» oder der Name des Objekts). Das Fenster bleibt neben dem Dokument offen: **Gehe zu** (oder Doppelklick) wechselt auf die Seite und wählt das Objekt, Sie korrigieren es und klicken **Erneut prüfen**. Bilder prüft TANGENTA nicht; ihre Farben gehören zum Bild.

Gemeldet wird nur, was zu sehen ist. Die Füllung eines Texts, dessen Zeichen alle eine eigene Farbe haben, ein leerer Text oder eine Kontur der Breite 0 erscheinen nicht in der Liste.

Vor **Datei > Als PDF freigeben …** prüft TANGENTA von selbst. Gibt es Verstösse, erscheint dieselbe Liste als Warnung: **Trotzdem exportieren** schreibt das PDF, **Schliessen** bricht ab. **Gehe zu** bricht den Export ebenfalls ab und wählt das Objekt («Export abgebrochen» in der Statusleiste); nach dem Korrigieren exportieren Sie erneut.

## Schritt für Schritt {#ci-howto}

### Wenn ich das Firmen-CI allen Mitarbeitenden bereitstellen will, gehe ich so vor {#ci-howto-company}

1. Ein Musterdokument mit den Hausfarben (als Farbstile), den Absatzstilen, dem Logo und dem Seitenformat öffnen, das Logo auswählen.
2. **Layout > CI > CI-Editor …**, **Aus aktuellem Dokument übernehmen …**, alles ankreuzen, **Auswahl als Logo** mit Namen «Hauptlogo farbig», **Übernehmen**.
3. Im Register **Allgemein** Name und Ebene **Kunde** eintragen; bei Bedarf **CI-fremde Farben erlaubt** und **CI-fremde Schriften erlaubt** ausschalten.
4. In den Registern die verbindlichen Elemente (Logo, Hausfarben, Titelstil, Impressum) mit dem Häkchen **Sperre** sperren.
5. **Schlüsselpaar erzeugen …** (nur einmal), dann **Signiert speichern …** in den globalen CI-Ordner, zum Beispiel `\\server\ci\Muster AG.vci`.
6. Die IT trägt `GlobalCiFolder`, `GlobalCiFolderHasPriority = 1`, `TrustedCiKeys` (den öffentlichen Schlüssel aus Schritt 5) und auf Wunsch `RequireSignedCi = 1` ein (siehe [Globaler CI-Ordner](#ci-global-folder)).

### Wenn ich ein Projekt mit dem Kunden-CI anlegen will, gehe ich so vor {#ci-howto-project}

1. **Datei > Neues Projekt …**, Name (z. B. «Herbstaktion 2027») und Ort eingeben, beim **Kunden-CI** das Paket des Kunden wählen, **Anlegen**.
2. Das Andockfenster **Projekt/CI** öffnet sich mit dem Projekt.
3. **Neues Dokument** im Andockfenster (oder **Datei > Neu**): Das Dokument hat sofort die Stile, Farben und das Seitenformat des Kunden.
4. Speichern: TANGENTA schlägt den Ordner **Dokumente** des Projekts vor.

### Wenn eine Publikation vom CI abweichen soll, gehe ich so vor {#ci-howto-publication}

1. **Layout > CI > CI-Editor …**, **Neu**; im Register **Allgemein** Name (z. B. «Visitenkarte») und **Übergeordnetes CI** > **Wählen …** das Projekt-CI im Ordner `CI` des Projekts. Die Ebene wird **Publikation**.
2. Im Register **Seite** **Neu …** > **Seite und Satzspiegel …** mit 85 × 55 mm; ein geerbtes Element mit **Übersteuern** ändern, ein neues mit **Neu …** ergänzen. Gesperrte Elemente des Kunden lassen sich nicht übersteuern.
3. **Speichern unter …** im Ordner `CI` des Projekts.
4. Im Dokument **Layout > CI > CI verknüpfen …**, **Andere Datei …**, das neue Paket wählen, **Verknüpfen**.

Will das Projekt als Ganzes abweichen (etwa eine Herbstfarbe statt der Akzentfarbe), klicken Sie im Andockfenster auf **CI-Editor …**: Er öffnet das CI, mit dem das Dokument verknüpft ist, bzw. das Projekt-CI. Dort übersteuern Sie die Akzentfarbe und speichern.

### Wenn ich das CI ändern und die Dokumente nachführen will, gehe ich so vor {#ci-howto-update}

1. **Layout > CI > CI-Editor …**, **Öffnen …** das Paket, Elemente ändern, ergänzen oder entfernen.
2. **Speichern** bzw. **Signiert speichern …**: Die Version steigt um eins.
3. Jedes Dokument, das das CI verwendet, zeigt beim nächsten Öffnen **CI aktualisiert – übernehmen?**. Mit **Änderungen …** sehen Sie, was neu, geändert oder entfernt ist; **Übernehmen** führt das Dokument nach.
4. Danach **Layout > CI > CI-Prüfung …**, um zu sehen, ob im Dokument noch Farben oder Schriften stehen, die das CI nicht mehr erlaubt.
