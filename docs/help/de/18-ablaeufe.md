# Schritt für Schritt

Manche Aufgaben brauchen mehrere Befehle in der richtigen Reihenfolge: ein Heft drucken, ein PDF für die Druckerei erstellen, ein Dokument in mehreren Sprachen herausgeben. Dieses Kapitel führt Sie durch diese Abläufe von Anfang bis Ende. Jeder Ablauf nennt das Ziel, die Schritte mit den genauen Menübefehlen und typische Fehler; die Einstellungen im Einzelnen erklären die verlinkten Abschnitte.

## Übersicht {#workflows}

| Sie wollen … | Ablauf |
|---|---|
| ein Dokument auf Ihrem Drucker ausgeben | [Auf dem eigenen Drucker drucken](#workflow-print) |
| ein PDF an eine Druckerei schicken | [Druckfertiges PDF für die Druckerei](#workflow-print-pdf) |
| Seiten für den Druck auf grössere Bogen verteilen | [Ausschiessen: welche Anordnung wofür](#workflow-imposition) |
| ein geheftetes Heft oder eine Broschüre drucken | [Heft mit Rückendrahtheftung](#workflow-booklet) |
| acht Seiten auf einen Bogen bringen und falzen | [Falzbogen mit 8 Seiten](#workflow-signature) |
| Visitenkarten oder Etiketten drucken | [Visitenkarten und Etiketten auf einem Bogen](#workflow-step-repeat) |
| Ordner oder Kästchen beschriften, jedes Etikett anders | [Ordnerrücken beschriften](#workflow-label-spines) |
| ein Dokument in mehreren Sprachen herausgeben | [Mehrsprachige Dokumente](#workflow-languages) |
| Briefe, Karten oder Schilder mit wechselnden Namen drucken | [Seriendruck](#workflow-print-merge) |
| eine Vorlage für sich oder die Firma anlegen | [Vorlage erstellen und weitergeben](#workflow-template) |
| ein Buch, einen Bericht oder ein Magazin gestalten | [Buch und lange Dokumente](#workflow-book) |
| den Hintergrund eines Fotos entfernen | [Bild freistellen](#workflow-cutout) |
| aus einem gescannten Logo Vektoren machen | [Logo oder Skizze vektorisieren](#workflow-trace) |
| alle Dateien für Druckerei oder Kollegen zusammenstellen | [Dateien für die Weitergabe sammeln](#workflow-collect) |
| Bilder für eine Webseite oder soziale Medien erzeugen | [Export fürs Web und für soziale Medien](#workflow-web) |
| schnell einen Flyer gestalten, ohne die vielen Werkzeuge | [Einen Flyer in «Einfach» gestalten](#workflow-flyer-simple) |
| zu kleine Fotos für den Druck schärfer machen | [Bilder für den Druck hochrechnen](#workflow-upscale) |
| Zahlen aus Excel oder Calc als Diagramm zeigen | [Diagramm aus einer Excel- oder Calc-Tabelle](#workflow-chart) |

## Auf dem eigenen Drucker drucken {#workflow-print}

Sie wollen ein Dokument auf Ihrem Büro- oder Heimdrucker ausgeben, ganz oder einzelne Seiten, ein- oder beidseitig.

1. Wählen Sie **Datei > Drucken …** (`Strg+P`). Es öffnet sich der Druckdialog; rechts zeigt die Vorschau das Blatt so, wie es aufs Papier kommt.
2. Wählen Sie unter **Allgemein** den **Drucker**. Das **Papier** richtet sich nach der Seite: Mit **Seite: Ausrichtung anpassen** (Vorgabe) kommen Seiten im Querformat auf Papier im Querformat, auch wenn Hoch- und Querformat im selben Auftrag wechseln.
3. Wählen Sie den **Druckbereich**: **Alle Seiten**, die **aktuelle Seite**, die **Auswahl** oder **Seiten:** mit Eingabe wie `1-3, 5`. Mit **Nur ungerade** und **Nur gerade** drucken Sie von Hand beidseitig.
4. Stellen Sie die **Kopien** ein und, wenn der Drucker es kann, **Beidseitig:** im Reiter **Layout** (**Lange Kante** für Seiten im Hochformat, **Kurze Kante** für Querformat).
5. Auf dem Reiter **Farbe** wählen Sie **Farbe**, **Graustufen** oder **Schwarzweiss**. Der Reiter **Probleme** warnt, wenn zum Beispiel eine Seite grösser als das Papier ist und abgeschnitten würde; ein Klick zeigt die Stelle im Dokument.
6. Klicken Sie **Drucken**. **Druckvorschau** zeigt vorher die grosse Vorschau, **Übernehmen** merkt die Einstellungen, ohne zu drucken.

**Papier und Seitengrösse:** Standardmässig druckt TANGENTA in der tatsächlichen Grösse (100 %), mittig auf dem Papier. Ist die Seite grösser als das Papier, wählen Sie **An Papier anpassen** (verkleinert) oder ein grösseres Papier unter **Papier:** (Reiter **Layout**). Wollen Sie meist nur die aktuelle Seite drucken, setzen Sie unter **Extras > Optionen … > Global > Drucken** den Haken **Standardmässig nur aktuelle Seite drucken**. Wiederkehrende Einstellungen speichern Sie unten als **Druckstil**.

**Farben:** TANGENTA gibt die Farben des Dokuments (RGB) an den Druckertreiber; Farbanpassungen wie Sparmodus stellen Sie unter **Druckereinstellungen …** ein. Graustufen und Schwarzweiss rechnet TANGENTA selbst um. Leuchtende Bildschirmfarben wirken auf Papier oft matter.

**Etiketten und Faltkarten:** Ist unter **Extras > Optionen … > Dokument > Etikett** ein Etikettenbogen gewählt, kommt jede Seite auf das nächste Etikett. Ein Layout unter **Dokument > Layout** (**Buch**, **Heft**, **Klappkarte**, **Faltkarte horizontal**, **Faltkarte vertikal**, **Parallelfalz**) verteilt mehrere Seiten auf ein Blatt. Siehe [Etiketten](12-dateien.md#labels).

Mehr dazu: [Drucken](12-dateien.md#dlg-print).

## Druckfertiges PDF für die Druckerei {#workflow-print-pdf}

Sie wollen ein Plakat, einen Flyer oder einen Kalender professionell drucken lassen. Druckereien verlangen meist ein PDF im **Endformat plus Anschnitt**: Was bis an den Rand gehen soll, ist rundum ein paar Millimeter grösser gedruckt und wird danach weggeschnitten. So entsteht kein weisser Blitzer am Rand.

**Vorbereiten im Dokument**

1. Legen Sie das Dokument gleich im **Endformat** an (zum Beispiel A4 oder 85 x 55 mm), mit **Datei > Neu** oder in der Eigenschaftsleiste bei nichts ausgewähltem Objekt.
2. Fragen Sie die Druckerei nach dem **Anschnitt** (oft 2 oder 3 mm). Tragen Sie ihn unter **Extras > Optionen … > Dokument > Seitengrösse** bei **Randanschnitt:** ein und schalten Sie **Randanschnittbereich anzeigen** ein: Eine gestrichelte rote Linie zeigt nun, wie weit Bilder und Flächen über den Seitenrand reichen müssen.
3. Ziehen Sie Hintergrundbilder und Farbflächen, die bis an den Rand gehen sollen, **bis an die gestrichelte Linie**. Wichtige Texte und Logos halten dagegen einige Millimeter Abstand zum Seitenrand.
4. Prüfen Sie Bilder: Im Druck brauchen sie rund 300 dpi in der gedruckten Grösse. Ein Bild, das Sie stark vergrössern, wird unscharf. Zu kleine Bilder rechnen Sie mit [Bilder für den Druck hochrechnen](#workflow-upscale) hoch.

**PDF schreiben**

Es gibt zwei Wege; fragen Sie die Druckerei, was sie verlangt.

- **Endformat + Anschnitt** (Ausschiessen; auf Wunsch auch in CMYK oder als PDF/X):
    1. **Datei > Ausschiessen …** öffnen, bei **Anordnung:** **Für den Druck vorbereiten (Endformat + Anschnitt)** wählen.
    2. **Anschnitt:** einstellen (Vorschlag 2 mm) und **Grösse:** **Originalgrösse (100 %)** lassen, wenn das Dokument im Endformat angelegt ist.
    3. **Fehlenden Anschnitt ergänzen (Seitenrand spiegeln)** eingeschaltet lassen: Wo ein Bild oder eine Fläche genau an der Seitenkante endet, spiegelt TANGENTA den äussersten Rand in den Anschnitt.
    4. **Als PDF speichern …**; der Vorschlag heisst «… – druckfertig.pdf». Jede Seite wird ein eigenes PDF-Blatt mit Endformat (TrimBox) und Anschnitt (BleedBox), ohne Schnittmarken. Verlangt die Druckerei CMYK oder PDF/X, wählen Sie im Speichern-Fenster unter **PDF-Voreinst.:** **Druckvorstufe** oder **PDF/X-3**; **Einstellungen …** öffnet die übrigen PDF-Einstellungen.
- **CMYK oder PDF/X** (wenn die Druckerei es ausdrücklich verlangt):
    1. **Datei > Als PDF freigeben …**, unter **PDF-Voreinst.:** **Druckvorstufe**, **PDF/X-1a** oder **PDF/X-3** wählen und **Einstellungen …** öffnen.
    2. Register **Druckvorstufe**: **Randanschnittgrenze:** einschalten und den Anschnitt eintragen; **Schneidemarken** und die übrigen **Druckermarkierungen** nur, wenn die Druckerei sie will.
    3. Register **Farbe**: **Farben ausgeben als:** **CMYK**.
    4. Register **Objekte**: **Schriften im Dokument einbetten** eingeschaltet lassen (oder **Allen Text als Kurven exportieren**, wenn die Druckerei keine Schriften will).
    5. Letztes Register (**Keine Probleme** bzw. **Problem(e)**): Die Vorabkontrolle meldet zum Beispiel Bilder unter 150 dpi, Haarlinien unter 0,1 mm, die Umrechnung von RGB in CMYK oder ein fehlendes Ghostscript. Beheben Sie, was Sie beheben können, und klicken Sie **OK**.

> **Achtung:** CMYK, PDF/X, Lesezeichen und Kennwörter brauchen Ghostscript. Fehlt es, schreibt TANGENTA das PDF trotzdem, aber ohne diese Teile; die Vorabkontrolle sagt es vorher.

**Vor dem Senden prüfen**

- Öffnen Sie das PDF in einem PDF-Programm und prüfen Sie jede Seite: Reichen Bilder bis in den Anschnitt? Steht nichts Wichtiges zu nah am Rand?
- Stimmen Seitenzahl und Reihenfolge? Druckereien wollen Einzelseiten, kein Heft im Ausschuss, wenn nicht anders vereinbart.
- Brauchen Sie die offene Datei später wieder, oder arbeitet jemand anders weiter, legen Sie mit [Dateien für die Weitergabe sammeln](#workflow-collect) alles in einen Ordner.

Mehr dazu: [Für den Druck vorbereiten](12-dateien.md#print-ready), [PDF](12-dateien.md#dlg-pdf).

## Ausschiessen: welche Anordnung wofür {#workflow-imposition}

Ausschiessen heisst, die Seiten so auf grössere Druckbogen zu verteilen, dass nach Drucken, Falzen und Schneiden das gewünschte Produkt entsteht. Alles geschieht unter **Datei > Ausschiessen …**; das Dokument selbst bleibt unverändert.

| Anordnung | Wofür | Ablauf |
|---|---|---|
| **Für den Druck vorbereiten (Endformat + Anschnitt)** | PDF für die Druckerei, jede Seite einzeln | [Druckfertiges PDF](#workflow-print-pdf) |
| **Heft – Rückendrahtheftung (2 Seiten je Bogenseite)** | Heft, Broschüre, Programmheft: Bogen ineinanderlegen, in der Mitte falzen und heften | [Heft](#workflow-booklet) |
| **Falzbogen 8 Seiten – Kreuzbruch (4 Seiten je Bogenseite)** | kleine Formate (A6 aus A4, A5 aus A3): ein Bogen wird zweimal gefalzt | [Falzbogen](#workflow-signature) |
| **Mehrfachnutzen (Seiten der Reihe nach)** | mehrere verschiedene Seiten auf einem Bogen, z. B. vier A6-Karten auf A4 | Spalten und Zeilen wählen, drucken, schneiden |
| **Nutzen wiederholen (z.B. Visitenkarten)** | dieselbe Seite so oft wie möglich auf einen Bogen | [Visitenkarten](#workflow-step-repeat) |
| **Einzelseiten (mit Anschnitt und Marken)** | jede Seite auf ein grösseres Blatt mit Schnittmarken, zum Selberschneiden | Papier grösser als die Seite wählen |

Für jede Anordnung gilt:

1. **Papier:** das Blattformat im Drucker (zum Beispiel **A4** oder **SRA3**). Hoch oder quer wählt TANGENTA selbst.
2. **Seiten:** von … **bis** … – welche Seiten des Dokuments.
3. **Grösse:** **Originalgrösse (100 %)**, **Auf das Papier einpassen**, ein Zielformat wie **Auf A5 (148 x 210 mm)** oder **Benutzerdefiniert**. Passen die Seiten nicht, bietet TANGENTA einen Knopf zum Verkleinern an.
4. Die Vorschau rechts zeigt jeden Bogen; **Zurück** und **Weiter** (oder `Bild auf`/`Bild ab`) blättern, bei beidseitigen Anordnungen mit Vorder- und Rückseite. Darunter steht, wie viele Bogen entstehen und wie Sie sie weiterverarbeiten.
5. **Drucken …** schickt die Bogen an den Drucker, **Als PDF speichern …** schreibt sie in eine Datei.

> **Tipp:** Drucken Sie einen Bogen zur Probe auf gewöhnliches Papier, falzen Sie ihn und prüfen Sie Reihenfolge und Lage, bevor Sie die ganze Auflage drucken.

Mehr dazu: [Ausschiessen](12-dateien.md#dlg-imposition).

## Heft mit Rückendrahtheftung {#workflow-booklet}

Sie wollen ein geheftetes Heft drucken, zum Beispiel ein A5-Programmheft auf A4-Papier: je vier Seiten auf einem Blatt, die Blätter ineinandergelegt, in der Mitte gefalzt und geheftet.

1. **Seitenzahl:** Ein Heft hat immer ein Vielfaches von 4 Seiten (4, 8, 12 …), weil jedes Blatt vier Seiten trägt. Fehlen Seiten, ergänzt TANGENTA leere Seiten am Ende; planen Sie lieber selbst, wo leere Seiten stehen sollen (zum Beispiel innen auf dem Umschlag).
2. **Format:** Legen Sie die Seiten im Endformat an, hier A5. Ein schon fertiges A4-Dokument lässt sich auch verkleinern (Schritt 5). Mit der [Buchansicht](11-seiten-ebenen.md#book-view) sehen Sie die Doppelseiten wie im fertigen Heft.
3. Öffnen Sie **Datei > Ausschiessen …** und wählen Sie bei **Anordnung:** **Heft – Rückendrahtheftung (2 Seiten je Bogenseite)**.
4. **Papier:** **A4 (210 x 297 mm)**. TANGENTA legt die zwei A5-Seiten nebeneinander auf A4 quer.
5. **Grösse:** **Originalgrösse (100 %)** für A5-Seiten; für A4-Seiten wählen Sie **Auf A5 (148 x 210 mm)**.
6. **Beidseitig wenden:** **an der kurzen Kante** – so wendet ein Drucker A4 quer beim beidseitigen Druck. TANGENTA stellt den Drucker beim Drucken passend ein.
7. **Bundzuwachs:** Bei dicken Heften (viele Blätter oder schweres Papier) schieben sich die inneren Blätter nach dem Falzen nach aussen. Ein Bundzuwachs von einigen Zehntelmillimetern rückt die Seiten der inneren Bogen zum Bund. Bei dünnen Heften bleibt er bei 0.
8. Prüfen Sie in der Vorschau Vorder- und Rückseite jedes Bogens. Unter der Vorschau steht zum Beispiel «2 Bogen beidseitig» und die Anleitung zum Zusammenlegen.
9. **Drucken …** (beidseitig) oder **Als PDF speichern …**.
10. Nach dem Druck die Bogen **in der gedruckten Reihenfolge ineinanderlegen**, in der Mitte falzen und im Falz heften.

> **Achtung:** Kann Ihr Drucker nicht beidseitig drucken, speichern Sie die Bogen als PDF. Im PDF folgen auf jede Vorderseite ihre Rückseite; drucken Sie aus einem PDF-Programm zuerst die ungeraden Seiten, legen Sie den Stapel gewendet wieder ein und drucken Sie die geraden. Probieren Sie das Wenden mit einem Bogen aus.

> **Tipp:** Für eine Druckerei schicken Sie kein ausgeschossenes Heft, sondern ein [druckfertiges PDF](#workflow-print-pdf) mit Einzelseiten; das Ausschiessen macht die Druckerei.

## Falzbogen mit 8 Seiten {#workflow-signature}

Sie wollen kleine Seiten sparsam drucken, etwa ein A6-Heftchen auf A4 oder ein A5-Heft auf A3: Ein Bogen trägt auf jeder Seite vier Seiten und wird zweimal gefalzt (Kreuzbruch).

1. Legen Sie das Dokument im Endformat an; die Seitenzahl ist ein Vielfaches von 8 (fehlende Seiten ergänzt TANGENTA leer).
2. **Datei > Ausschiessen …**, **Anordnung:** **Falzbogen 8 Seiten – Kreuzbruch (4 Seiten je Bogenseite)**, **Papier:** zum Beispiel **A4 (210 x 297 mm)** für A6-Seiten.
3. **Falzbogen:** **ineinander (Rückenheftung)**, wenn mehrere Falzbogen ineinandergesteckt und geheftet werden, oder **hintereinander (Klebebindung)**, wenn sie gestapelt und gebunden werden.
4. **Abstand:** ist beim Falzbogen der Kopfbeschnitt, der nach dem Falzen weggeschnitten wird.
5. **Beidseitig wenden:** so, wie Ihr Drucker das Blatt wendet; **Bundzuwachs** wie beim Heft.
6. **Drucken …** oder **Als PDF speichern …**.
7. Jeden Bogen zuerst quer (Köpfe aufeinander), dann längs falzen. Mehrere Falzbogen je nach Wahl ineinanderstecken und heften oder der Reihe nach stapeln und binden, dann an Kopf und Vorderkante beschneiden.

> **Achtung:** Einige Seiten stehen auf dem Bogen auf dem Kopf; das ist richtig so. Ändern Sie nichts an der Drehung, sondern prüfen Sie die Reihenfolge an einem gefalzten Probebogen.

## Visitenkarten und Etiketten auf einem Bogen {#workflow-step-repeat}

Sie wollen eine Visitenkarte, ein Namensschild oder ein Etikett mehrfach auf ein Blatt drucken.

**Auf normales Papier oder Karton, danach schneiden**

1. Legen Sie das Dokument im Endformat an, zum Beispiel 85 x 55 mm. Für eine Rückseite legen Sie eine zweite Seite an.
2. **Datei > Ausschiessen …**, **Anordnung:** **Nutzen wiederholen (z.B. Visitenkarten)**.
3. **Papier:** zum Beispiel **A4 (210 x 297 mm)** oder **SRA3**. **Spalten / Zeilen:** auf **auto** passt TANGENTA so viele Karten ein wie möglich; sonst tragen Sie die Zahl selbst ein.
4. **Abstand:** zwischen den Karten; **Anschnitt:**, wenn die Karte bis an den Rand farbig ist.
5. **Marken:** **Schnittmarken** zeigen, wo geschnitten wird.
6. Jede Seite füllt einen eigenen Bogen: Bogen 1 ist die Vorderseite, Bogen 2 die Rückseite. Drucken Sie die Rückseite auf die Rückseite desselben Blatts und prüfen Sie die Lage zuerst mit einem Probedruck gegen das Licht.
7. **Drucken …** oder **Als PDF speichern …**, danach an den Schnittmarken schneiden.

**Auf einen Etikettenbogen**

1. Wählen Sie unter **Extras > Optionen … > Dokument > Etikett** **Etiketten** und suchen Sie Ihren Bogen im Baum **Etikettenarten**, zum Beispiel mit der Artikelnummer vom Packungsaufdruck («L7160») oder der Grösse («70 x 37»). Fehlt er, geben Sie die Masse mit **Etikett anpassen …** ein und speichern sie als eigenes Etikett. Mit **OK** werden die Seiten so gross wie ein Etikett.
2. Gestalten Sie für jedes Etikett eine Seite. Sollen alle Etiketten gleich sein, stellen Sie unter **Beim Drucken** **Jede Seite:** auf **füllt den ganzen Bogen**; sonst gibt jede Seite ein Etikett.
3. Ist der Bogen schon angebrochen, tragen Sie unter **Beginnen bei Etikett Nr.:** das erste freie Etikett ein.
4. **Datei > Drucken …**: Jede Seite kommt auf ihr Etikett. Als Datei: **Datei > Exportieren …** als PDF, **Etikettenbögen (zum Drucken)**.
Für Adressen aus einer Tabelle: [Seriendruck](12-dateien.md#dlg-print-merge); jeder Datensatz kommt auf das nächste Etikett. Am einfachsten über **Datei > Neue Etiketten …** (in «Einfach» und «Fortgeschritten»): Zweck **Adressen** wählen, danach **Importieren …** im Register bzw. Andockfenster **Etiketten** oder unter **Extras > Etiketten > Liste importieren …**; im Dialog prüfen Sie die Spaltenüberschriften, die Spalten stehen als Platzhalter im Etikett, siehe [Etiketten](21-einfach.md#simple-labels).

> **Achtung:** Drucken Sie zuerst auf gewöhnliches Papier und legen Sie es gegen das Licht auf einen Etikettenbogen. Druckt der Drucker versetzt, korrigieren Sie **Rand links** und **Rand oben** unter **Etikett anpassen …**. Für den Probedruck schalten Sie **Etikettenränder mitdrucken** ein.

Mehr dazu: [Etiketten](12-dateien.md#labels), [Ausschiessen](12-dateien.md#dlg-imposition).

## Ordnerrücken beschriften {#workflow-label-spines}

Sie wollen zehn Ordnerrücken beschriften: Jeder hat einen anderen Titel, einer eine andere Farbe, alle dasselbe Jahr. Das geht in «Einfach» Etikett für Etikett im Register **Etiketten**; in den anderen Perspektiven gilt dasselbe im Andockfenster **Etiketten**.

1. **Etiketten anlegen:** Wählen Sie **Datei > Neue Etiketten …**, den Zweck **Ordnerrücken**, den Bogen (Nummer von der Packung ins Suchfeld) und **Erstellen**. Unter **3 Gestalten** steht **Gilt für** schon auf **Nur dieses**.
2. **Etikett 1 schreiben:** Tippen Sie auf dem Etikett «Rechnungen» und «2027». Die Liste im Register **Etiketten** füllt sich von selbst.
3. **Etwas für alle ändern:** Wählen Sie für das Jahr bei **Gilt für** die Option **Alle**, dann gilt es für alle Ordner. Wählen Sie danach wieder **Nur dieses**.
4. **Weitere Etiketten:** Drücken Sie `Strg+Enter` (oder das Symbol **Neues Etikett** über der Tabelle) und tippen Sie «Belege» über den markierten Text. So weiter bis Etikett 10. Mehrere Titel auf einmal fügen Sie mit `Strg+V` in die Liste ein.
5. **Ein Etikett anders machen:** Blättern Sie mit **‹ ›** über der Liste (oder einem Klick im Bogen) zu «Steuern», wählen Sie Rot und tippen Sie «2026». Das Etikett hat danach im Bogen einen Punkt; **Wie die anderen** nimmt die eigene Farbe zurück; das getippte Jahr gehört zu den Daten der Liste und bleibt dort stehen (ändern Sie es bei Bedarf in der Liste).
6. **Angebrochenen Bogen:** Klicken Sie unter **4 Drucken** auf den Bleistift neben **Benutzte Plätze**. Der Knopf bleibt blau gedrückt, und eine blaue Infoleiste erscheint: Klicken Sie die schon beklebten Plätze an und schliessen Sie mit **Fertig**. Danach steht dort, wie viele Plätze schon benutzt sind, zum Beispiel «Benutzte Plätze: 2».
7. **Drucken:** Zuerst **Probedruck** auf gewöhnliches Papier, dann **Drucken …**. Bei zehn Etiketten und 7 je Bogen entstehen 2 Bogen (7 und 3 Etiketten); der Rest bleibt frei.

> **Tipp:** Haben andere Etiketten eine eigene Farbe und Sie ändern bei **Alle** die Farbe, behalten sie ihre eigene und TANGENTA nennt sie unter dem Abschnitt **3 Gestalten**; das Etikett, von dem aus Sie ändern, macht die neue Farbe mit. **Auch dort ändern** übernimmt die neue Farbe auch dort.

Mehr dazu: [Etiketten in «Einfach»](21-einfach.md#simple-labels), [Abschnitt 3 «Gestalten»](21-einfach.md#simple-labels-strip), [Etiketten](12-dateien.md#labels).

## Mehrsprachige Dokumente {#workflow-languages}

Sie wollen einen Prospekt, eine Speisekarte oder eine Anleitung in mehreren Sprachen herausgeben, mit gemeinsamem Layout und je einem PDF pro Sprache.

1. **Original fertig gestalten:** Gestalten Sie das Dokument zuerst vollständig in der Originalsprache. Absatzstile und verkettete Textrahmen helfen, weil übersetzte Texte oft länger sind.
2. **Sprache anlegen:** **Layout > Sprachen > Neue Sprache …**. Beim ersten Mal wählen Sie unter **Sprache des Dokuments:** die Sprache des Originals, dann unter **Neue Sprache:** die Zielsprache.
3. **Übersetzen lassen:** Mit **Gleich alle Seiten mit der KI übersetzen** übersetzt TANGENTA sofort alle Seiten; dafür braucht es einen KI-Zugang unter **Extras > Optionen … > Global > KI**. Ohne Haken entstehen Kopien des Originals, die Sie selbst übersetzen oder später mit **Seite übersetzen** bzw. **Alle Seiten übersetzen** (in der Sprachleiste über dem Lineal oder unter **Layout > Sprachen**).
4. **Prüfen:** Wechseln Sie mit den Reitern der Sprachleiste zwischen den Sprachen. Ein grüner Punkt heisst übersetzt, grau noch nicht übersetzt, orange veraltet. **Sprachen nebeneinander** zeigt Original und Übersetzung nebeneinander. Achten Sie auf übervolle Textrahmen, Silbentrennung und Zeilenumbrüche; korrigieren Sie direkt auf der Seite der jeweiligen Sprache.
5. **Später ändern:** Ändern Sie danach das Original, wird die Übersetzung als veraltet markiert und die geänderten Stellen sind umrahmt. **Geändertes übersetzen** übernimmt nur diese Stellen; Ihre Korrekturen in der Übersetzung bleiben.
6. **Ausgeben:** **Datei > Als PDF freigeben …** fragt bei mehrsprachigen Dokumenten: **Alle Sprachen (je ein PDF)** schreibt zum Beispiel `prospekt-de-CH.pdf` und `prospekt-en-US.pdf`, **Nur …** nur die angezeigte Sprache. Drucken und Exportieren nehmen die angezeigte Sprache.

> **Achtung:** Neue, gelöschte und verschobene Seiten gelten in allen Sprachen, ebenso die Masterseite und die Seitengrösse. Legen Sie deshalb die Seitenstruktur fertig an, bevor Sie übersetzen.

> **Tipp:** Lassen Sie die KI-Übersetzung von jemandem gegenlesen, der die Sprache gut kennt, besonders bei Werbetexten und Fachbegriffen.

Mehr dazu: [Mehrsprachige Dokumente](11-seiten-ebenen.md#languages).

## Seriendruck {#workflow-print-merge}

Sie wollen dasselbe Dokument mehrmals mit wechselnden Angaben drucken, etwa Einladungen mit Namen, Namensschilder oder nummerierte Gutscheine.

1. **Daten vorbereiten:** Legen Sie in einer Tabellenkalkulation eine Tabelle an: in der ersten Zeile die Feldnamen (zum Beispiel Vorname, Name, Firma), darunter je Zeile einen Datensatz. Speichern Sie sie als **CSV-Datei**.
2. **Platzhalter setzen:** Schreiben Sie in die Texte des Dokuments die Feldnamen in geschweiften Klammern, zum Beispiel «Liebe {Vorname} {Name}». Die Schreibweise muss genau zur ersten Zeile der Tabelle passen.
3. **Datei > Seriendruck …** öffnen und **Datentabelle öffnen …** wählen.
4. **Prüfen:** Der Dialog listet die Platzhalter im Dokument und meldet die, für die es keine Spalte gibt. Mit **Vorschau Datensatz:** oder einem Klick in die Tabelle sehen Sie einen Datensatz auf der Zeichenfläche; achten Sie auf lange Namen, die nicht in den Rahmen passen. **Platzhalter zeigen** zeigt wieder die Felder.
5. **Auswahl:** Unter **Datensätze:** schränken Sie bei Bedarf ein, zum Beispiel «1-3, 7»; leer heisst alle.
6. **Ausgeben:** **Als PDF speichern …** schreibt alle Datensätze in ein PDF (jeder Datensatz mit allen Seiten), **Drucken …** schickt sie an den Drucker.

> **Achtung:** Der Seriendruck gibt jede Seite auf einem eigenen Blatt aus. Für mehrere Namensschilder oder Adressen auf einem Bogen wählen Sie vorher unter **Dokument > Etikett** den [Etikettenbogen](12-dateien.md#labels): Dann kommt jeder Datensatz auf das nächste Etikett.

Mehr dazu: [Seriendruck](12-dateien.md#dlg-print-merge).

## Vorlage erstellen und weitergeben {#workflow-template}

Sie wollen ein Briefpapier, einen Flyer oder eine Rechnung immer wieder verwenden, für sich selbst oder für alle in der Firma.

1. **Gestalten:** Legen Sie das Dokument so an, wie jedes neue Dokument beginnen soll: Seitengrösse, Masterseite (Logo, Fusszeile), Stile, Platzhaltertexte.
2. **Datumsfelder:** Wo das aktuelle Datum stehen soll, schreiben Sie Felder in eckigen Klammern, zum Beispiel «Bern, [D]. [MMM] [YYYY]». TANGENTA setzt beim Öffnen der Vorlage das heutige Datum ein.
3. **Speichern:** **Datei > Als Vorlage speichern …** schlägt Ihren eigenen Vorlagenordner vor. Legen Sie die Vorlage in einen Unterordner, erscheint sie im Vorlagen-Dialog unter dieser Kategorie (zum Beispiel «Briefe»). TANGENTA speichert ein Vorschaubild der ersten Seite mit; das offene Dokument behält seinen Namen.
4. **Ausprobieren:** **Datei > Neu aus Vorlage …** öffnet den Vorlagen-Dialog. Ein Doppelklick erzeugt ein neues, unbenanntes Dokument; die Vorlage bleibt unverändert.
5. **Für alle in der Firma:** Kopieren Sie die `.vte`-Datei in den **globalen Vorlagenordner** (Ordner unter **Extras > Optionen … > Global > Vorlagen**, unter Windows vorgegeben `C:\ProgramData\Tangenta\Vorlagen`; Schreibrechte haben dort nur Administratoren). Darf Ihr Konto dort schreiben, nennt der Speicherdialog von **Als Vorlage speichern …** den Ordner in seinem Titel, und Sie speichern direkt hinein. Die IT kann stattdessen einen Netzwerkordner für alle Rechner vorgeben, siehe [Vorlagenordner](12-dateien.md#template-folders).
6. **Sprachen:** Im globalen Ordner gibt es für die mitgelieferten Vorlagen Sprachordner (`de`, `en`, `fr`, `it`); ein Unterordner darin erscheint nur bei dieser Sprache der Oberfläche. Ein Kategorienordner direkt im Vorlagenordner erscheint bei allen Sprachen.
7. **Ändern:** Machen Sie aus der Vorlage ein Dokument, passen Sie es an und speichern Sie es mit **Als Vorlage speichern …** unter demselben Namen.

> **Achtung:** Ein Dokument aus einer Vorlage ist ein neues Dokument. **Datei > Speichern** fragt deshalb nach einem Namen und schreibt eine gewöhnliche `.vek`-Datei; die Vorlage selbst ändert sich nur mit **Als Vorlage speichern …**.

Mehr dazu: [Vorlagen](12-dateien.md#templates).

## Buch und lange Dokumente {#workflow-book}

Sie wollen einen Bericht, ein Magazin oder ein Buch mit vielen Seiten gestalten, mit Seitenzahlen, Kopfzeilen und Inhaltsverzeichnis.

1. **Anlegen:** **Datei > Neu** mit dem Dialog «Neues Dokument erstellen» (gegebenenfalls unter **Extras > Optionen … > Arbeitsbereich > Allgemein** «Dialogfeld 'Neue Dokumente' anzeigen» einschalten): Seitenformat, **Seitenanzahl:** und **Seitenansicht:** **Buchansicht (Buch, Broschüre)**. Für ein geheftetes Heft wählen Sie eine durch 4 teilbare Seitenzahl.
2. **Stile:** Legen Sie im Andockfenster **Stile** (**Fenster > Andockfenster > Stile**) Absatzstile an, zum Beispiel «Überschrift 1», «Überschrift 2» und «Fliesstext». Wer Stile nutzt, ändert später die ganze Gestaltung an einer Stelle.
3. **Masterseite:** Was auf jeder Seite stehen soll (Kopfzeile, Logo, Rahmen), setzen Sie auf die Seite und verschieben es mit **Anordnen > Auf Masterseite verschieben** auf die Masterseite.
4. **Seitenzahlen:** **Layout > Seitenzahl einfügen > Auf allen Seiten** setzt eine laufende Seitenzahl. Einen Kolumnentitel (die aktuelle Kapitelüberschrift) setzen Sie mit **Text > Einfügen** als Variable auf die Masterseite.
5. **Fliesstext:** Lange Texte fliessen durch verkettete Mengentextrahmen von Seite zu Seite (siehe [Mengentextrahmen verknüpfen](06-text.md)); ein **Grundlinienraster** hält die Zeilen benachbarter Spalten auf gleicher Höhe.
6. **Inhaltsverzeichnis:** Auf der gewünschten Seite **Layout > Inhaltsverzeichnis …**, die Absatzstile der Überschriften anhaken und Ebenen wählen. Die Seitenzahlen bleiben von selbst aktuell; nach geänderten Überschriften holt **Layout > Inhaltsverzeichnisse aktualisieren** die neuen Texte.
7. **Verweise:** «siehe Seite 12» setzen Sie mit **Text > Einfügen > Querverweis …**; die Seitenzahl folgt dem Ziel.
8. **Kontrollieren:** **Ansicht > Buchansicht** zeigt die Doppelseiten wie im gedruckten Buch, die [Rechtschreibprüfung](06-text.md#dlg-spell) prüft das ganze Dokument.
9. **Ausgeben:** als [druckfertiges PDF](#workflow-print-pdf) für die Druckerei oder selbst als [Heft](#workflow-booklet).

> **Tipp:** Objekte dürfen in der Buchansicht über den Bund (die Mitte) reichen, etwa ein Bild über zwei Seiten. Lassen Sie bei Text über den Bund eine kleine Lücke in der Mitte.

Mehr dazu: [Buchansicht](11-seiten-ebenen.md#book-view), [Textvariablen](11-seiten-ebenen.md#text-variables), [Inhaltsverzeichnis](11-seiten-ebenen.md#toc), [Stile](06-text.md#docker-styles).

## Bild freistellen {#workflow-cutout}

Sie wollen eine Person oder einen Gegenstand aus einem Foto lösen, damit der Hintergrund verschwindet, etwa für einen Flyer.

1. Wählen Sie das Bild aus und öffnen Sie **Bitmaps > Freistellungs-Assistent …**.
2. **Mit KI:** Wählen Sie oben das **Verfahren** (**Lokal, pixelgenau (offline)** auf Ihrem Rechner oder über OpenAI) und klicken Sie **Mit KI freistellen**. Beim ersten lokalen Freistellen lädt TANGENTA das Modell einmalig herunter.
3. **Prüfen:** Schalten Sie unter **Hintergrund** zwischen hellem und dunklem Grund um und zoomen Sie an die Kanten. Haare und feine Kanten zeigen Fehler am besten auf **Schwarz** und **Weiss**.
4. **Nachbessern:** Fehlt etwas oder ist Hintergrund stehen geblieben, malen Sie mit **Rand zeichnen** ein Band über die Kante, entfernen Zuviel mit dem **Radierer** und füllen mit dem **Füller** neu. Ohne KI gehen Sie genauso vor: Band über die ganze Kante, innen füllen, **Vorschau**.
5. **Kanten:** **Farbsaum entfernen** gegen Reste des alten Hintergrunds in Haaren, **Kante verschieben** gegen helle oder dunkle Säume.
6. **Ergebnis:** **Ausschnitt** ersetzt das Bild durch das Motiv, **Ausschnitt und Originalbild** legt das Motiv über das unveränderte Foto. **OK**.

> **Achtung:** Hat der gemalte Rand eine Lücke, füllt der **Füller** fast das ganze Bild. Machen Sie den Schritt rückgängig (`Strg+Z`), schliessen Sie die Lücke und füllen Sie erneut.

Mehr dazu: [Freistellungs-Assistent](08-bitmaps.md#dlg-cutout-assistant).

## Logo oder Skizze vektorisieren {#workflow-trace}

Sie haben ein Logo nur als Bild (Scan, Foto, kleine PNG-Datei) oder eine Handskizze und wollen daraus Vektoren machen, die sich beliebig vergrössern und bearbeiten lassen.

1. **Bild importieren** (**Datei > Importieren …**) und auswählen. Je grösser und sauberer der Scan, desto besser das Ergebnis; ein schief eingescanntes Blatt richten Sie vorher mit **Bitmaps > Bild geraderichten …** gerade.
2. **Flächen (Logo):** **Bitmaps > Umrissvektorisierung > Logo …** (für feine Details **Detailliertes Logo …**). Im Dialog **SuperTrace**:
    - **Hintergrund entfernen** einschalten, damit der weisse Hintergrund keine Fläche wird.
    - Mit **Detail** und **Glättung** zwischen genau und ruhig abwägen; im Register **Farben** die **Anzahl der Farben** auf die Farben des Logos setzen und ähnliche Farben **Zusammenführen**.
    - **Objekte farblich gruppieren** hilft beim späteren Umfärben.
    - **OK** legt die Kurven als Gruppe an.
3. **Linien (Skizze, Plan, Unterschrift):** **Bitmaps > Mittellinienvektorisierung …** macht aus Strichen offene Linien mit der gemessenen Strichbreite; im Dialog **SuperTrace** gibt es dafür auch den **Vektorisierungstyp** **Mittellinie (Striche)**.
4. **Schnell ohne Dialog:** **Bitmaps > Blitzvektorisierung** nimmt die Voreinstellung aus **Extras > Optionen … > Arbeitsbereich > SuperTrace**.
5. **Nacharbeiten:** Schieben Sie das Ergebnis neben das Original und vergleichen Sie. Einzelne Kurven bearbeiten Sie mit dem Werkzeug [Form](04-objekte.md); löschen Sie das Bild, wenn Sie es nicht mehr brauchen (oder schalten Sie im Dialog **Originalbild löschen** ein).

> **Tipp:** Für Schneideplotter und Laser wählen Sie als **Vektorisierungstyp** **Konturlinien (nur Umrisse)**.

Mehr dazu: [SuperTrace](08-bitmaps.md#dlg-trace), [Mittellinienvektorisierung](08-bitmaps.md#trace-centerline).

## Dateien für die Weitergabe sammeln {#workflow-collect}

Sie wollen ein Dokument an eine Druckerei, eine Agentur oder einen anderen Rechner geben, mit allem, was dazugehört.

1. Speichern Sie das Dokument.
2. Wählen Sie **Datei > Für Ausgabe sammeln …** und einen Zielordner. TANGENTA legt darin den Ordner «‹Name› – Ausgabe» an.
3. Darin liegen: eine Kopie des Dokuments (`.vek`), ein PDF aller Seiten, die Ordner «Schriften» (alle benutzten Schriftdateien), «Bilder» (die Bilder in ihrer ursprünglichen Form), bei platzierten Seiten «Verknüpfte Dokumente» und der Bericht «Ausgabe-Info.txt».
4. Lesen Sie die Meldung am Schluss: Sie nennt Schriften ohne auffindbare Datei und Bilder mit geringer Auflösung (unter 200 dpi). Ersetzen Sie solche Bilder, rechnen Sie sie mit [Bilder für den Druck hochrechnen](#workflow-upscale) hoch oder klären Sie es mit dem Empfänger.
5. Packen Sie den Ordner (zum Beispiel als ZIP) und schicken Sie ihn.

> **Achtung:** Prüfen Sie die Lizenz der Schriften, bevor Sie Schriftdateien weitergeben. Ein PDF ohne Schriftdateien genügt oft: Im [druckfertigen PDF](#workflow-print-pdf) sind die Schriften eingebettet.

Mehr dazu: [Für Ausgabe sammeln](12-dateien.md#collect-output).

## Export fürs Web und für soziale Medien {#workflow-web}

Sie wollen eine Grafik, einen Beitrag oder ein Banner als Bild für eine Webseite oder soziale Medien erzeugen.

1. **Format anlegen:** Legen Sie die Seite im Seitenverhältnis an, das die Plattform verlangt, zum Beispiel quadratisch für ein Bild mit 1080 x 1080 Pixeln. In der Eigenschaftsleiste (nichts ausgewählt) lässt sich unter **Einheiten:** auch **Pixel** wählen.
2. **Gestalten:** Bleiben Sie mit wichtigen Texten etwas vom Rand weg; manche Plattformen schneiden Ränder oder legen Schaltflächen darüber.
3. **Exportieren:** **Datei > Exportieren …** (`Strg+E`), Dateityp wählen:
    - **PNG** für Grafiken, Logos und Texte, auch mit **Transparenter Hintergrund**;
    - **JPEG** für Fotos, **Qualität** um 80–90 %;
    - **WebP** für Webseiten (klein, auch mit Transparenz);
    - **SVG** für Logos und Symbole auf Webseiten, die scharf skalieren sollen.
4. Im Dialog **Exportieren – …** tragen Sie unter **Breite** die verlangte Pixelzahl ein; **Höhe** und **Auflösung** passen sich an, das Seitenverhältnis bleibt. **Nur markierte Objekte** gibt nur die Auswahl aus, etwa ein einzelnes Logo.
5. **Farbmodus:** **RGB-Farbe (24 Bit)** für Bildschirme.

> **Tipp:** Mehrere Seiten als kleine Webseite schreibt **Datei > Im Web veröffentlichen: HTML …**.

> **Tipp:** In «Einfach» geht es kürzer: **Grösse ändern …** macht aus einem Plakat zum Beispiel einen Instagram-Beitrag (1080 × 1350 px), **Datei > Herunterladen … > Bild PNG** schreibt jede Seite genau in diesen Pixeln. Siehe [Grösse ändern](21-einfach.md#simple-resize) und [Herunterladen](21-einfach.md#simple-download).

Mehr dazu: [Exportieren](12-dateien.md#dlg-export).

## Einen Flyer in «Einfach» gestalten {#workflow-flyer-simple}

Sie wollen schnell einen Flyer gestalten, zum Beispiel für ein Vereinsfest, und ihn als PDF in die Druckerei geben. Dafür brauchen Sie nur die Perspektive «Einfach».

1. **Anfangen:** Klicken Sie oben rechts neben den Menüs auf den Knopf mit der aktuellen Perspektive und wählen Sie **Einfach**. Ist kein Dokument offen, sehen Sie die Startseite; sonst öffnet **Startseite** in der oberen Leiste sie.
2. **Vorlage oder Format wählen:** Tippen Sie ins Suchfeld der Startseite «Flyer». Klicken Sie eine Vorlage an, die Ihnen gefällt, oder das Format **Flyer A5** für eine leere Seite. Fragt TANGENTA, wie Sie arbeiten möchten, klicken Sie **Einfach**.
3. **Vorlage auf eine leere Seite holen (falls Sie leer begonnen haben):** Öffnen Sie links das Register **Vorlagen**, klicken Sie eine Vorlage an und wählen Sie **Auf diese Seite anwenden**.
4. **Texte ändern:** Doppelklicken Sie auf einen Text der Vorlage und tippen Sie Ihren Text. Schrift, Grösse, Farbe und Ausrichtung ändern Sie oben in der Kontextleiste. Einen weiteren Text fügen Sie im Register **Text** ein oder mit der Taste `T`.
5. **Fotos einsetzen:** Öffnen Sie das Register **Fotos**, suchen Sie ein Motiv und ziehen Sie das Foto auf einen Fotorahmen der Vorlage oder an eine freie Stelle. Eigene Fotos ziehen Sie aus dem Datei-Explorer auf die Seite oder holen sie mit **Bild einfügen …**. Ein Doppelklick auf den Rahmen wählt das Foto darin aus; verschieben oder vergrössern Sie es, bis der Ausschnitt stimmt.
6. **Schmücken (wenn Sie möchten):** Im Register **Elemente** finden Sie Sticker wie «Neu» oder «Eröffnung», Symbole und Hintergründe. Ein Klick fügt ein, die Farbe ändern Sie in der Kontextleiste.
7. **Anschnitt prüfen:** Klicken Sie auf eine leere Stelle neben der Seite, damit nichts ausgewählt ist. Die Kontextleiste zeigt **Anschnitt:**; tragen Sie den Wert der Druckerei ein (meist 3 mm). Hintergründe und Fotos, die bis an den Rand gehen, müssen über den Seitenrand hinaus reichen.
8. **Herunterladen:** Wählen Sie **Datei > Herunterladen …**, dann **PDF für die Druckerei**. Lassen Sie **Alle** Seiten gewählt und klicken Sie **Herunterladen**. Speichern Sie die Datei; TANGENTA schlägt «Name – druckfertig.pdf» vor.
9. **Speichern:** Speichern Sie den Flyer zusätzlich mit **Datei > Speichern** (`Strg+S`) als `.vek`-Datei. Nur so können Sie ihn später ändern.

> **Achtung:** Wichtige Texte und Logos brauchen einige Millimeter Abstand zum Seitenrand, sonst schneidet die Druckerei sie womöglich an.

> **Achtung:** Für den Druck brauchen Fotos rund 300 dpi in der gedruckten Grösse. Zu kleine Fotos rechnen Sie mit [Bilder für den Druck hochrechnen](#workflow-upscale) hoch. Viele freie Fotos verlangen eine Namensnennung: Schreiben Sie den Nachweis klein auf den Flyer.

Mehr dazu: [Einfach arbeiten](21-einfach.md), [Die Startseite](21-einfach.md#simple-start), [Herunterladen](21-einfach.md#simple-download), [Druckfertiges PDF für die Druckerei](#workflow-print-pdf).

## Bilder für den Druck hochrechnen {#workflow-upscale}

Sie wollen ein Dokument drucken lassen, aber einige Fotos haben zu wenig Pixel für ihre Grösse auf der Seite. Im Druck würden sie unscharf. Mit der KI rechnen Sie alle zu kleinen Fotos auf einmal hoch, ohne dass sich das Layout ändert.

1. **Zu kleine Bilder finden:** Wählen Sie **Datei > Als PDF freigeben …**, unter **PDF-Voreinst.:** **Druckvorstufe** und klicken Sie **Einstellungen …**. Das letzte Register (**Keine Probleme** bzw. **Problem(e)**) meldet zum Beispiel «2 Bitmaps mit weniger als 150 dpi» und nennt die niedrigste Auflösung. **Datei > Für Ausgabe sammeln …** nennt im Bericht die Bilder unter 200 dpi. Den genauen Überblick gibt der Dialog im nächsten Schritt.
2. **Dialog öffnen:** Wählen Sie irgendein Foto des Dokuments aus und öffnen Sie **Bitmaps > Auflösung mit KI erhöhen …**. In «Einfach» klicken Sie in der Kontextleiste **Auflösung erhöhen**.
3. **Ziel wählen:** Lassen Sie **Für den Druck: 300 dpi** stehen. Für grosse Drucke, die man aus der Nähe betrachtet, wählen Sie **Für grosse Drucke: 400 dpi**.
4. **Alle zu kleinen Bilder:** Wählen Sie unter **Bilder:** **Alle Bilder unter 300 dpi**. Der Dialog nennt, wie viele Bilder es sind (alle Seiten, Masterseite und Sprachen) und wie gross die Dateien danach etwa werden.
5. **Qualität wählen:** Mit einer eigenständigen Grafikkarte ist **Beste Qualität (Fotos)** vorgewählt, sonst **Schnell**. Die Zeile darunter nennt die ungefähre Dauer. Sehen Sie sich in der Vorschau links an, was die KI aus der Bildmitte macht (links ohne, rechts mit KI).
6. **Starten:** Klicken Sie **Auflösung erhöhen**. Fehlen die Modelle, laden Sie sie vorher mit **Modelle herunterladen** (einmalig). Während TANGENTA rechnet, zeigt ein Fenster den Stand; **Abbrechen** lässt alle Bilder, wie sie waren.
7. **Prüfen und speichern:** Zoomen Sie auf 100 % und prüfen Sie die Fotos, besonders Gesichter und Schrift im Bild. Gefällt Ihnen etwas nicht, nimmt `Strg+Z` alle Bilder in einem Schritt zurück. Speichern Sie das Dokument und schreiben Sie das PDF für die Druckerei (siehe [Druckfertiges PDF für die Druckerei](#workflow-print-pdf)); die Vorabkontrolle meldet die Bilder nun nicht mehr.

> **Achtung:** Haben Sie die Fotos in besserer Auflösung (zum Beispiel das Original aus der Kamera statt eines verkleinerten Bildes aus einer Mail), setzen Sie zuerst diese ein. Die KI ergänzt Einzelheiten, die sie erfindet; ein echtes grösseres Foto ist immer besser.

> **Tipp:** Auf dem Prozessor dauert «Beste Qualität» bei grossen Fotos lange. Rechnen Sie zuerst mit **Schnell** und prüfen Sie das Ergebnis; für die meisten Drucksachen genügt es. Eine Grafikkarte stellen Sie unter [Grafikkarte für KI-Modelle](09-ki.md#ai-gpu) ein.

Mehr dazu: [Auflösung mit KI erhöhen](08-bitmaps.md#dlg-ai-upscale), [PDF](12-dateien.md#dlg-pdf), [Für Ausgabe sammeln](12-dateien.md#collect-output).

## Diagramm aus einer Excel- oder Calc-Tabelle {#workflow-chart}

Sie haben Zahlen in Microsoft Excel oder LibreOffice Calc, zum Beispiel den Umsatz je Quartal, und wollen daraus ein Diagramm für einen Bericht oder ein Plakat machen.

1. **Tabelle vorbereiten:** Schreiben Sie in die erste Zeile die Namen der Reihen (zum Beispiel «2025», «2026») und in die erste Spalte die Kategorien (zum Beispiel «Q1» bis «Q4»). In den Zellen stehen nur Zahlen, ohne Einheit wie «CHF».
2. **Kopieren:** Markieren Sie in Excel oder Calc die ganze Tabelle samt erster Zeile und erster Spalte und kopieren Sie sie (`Strg+C`).
3. **Dialog öffnen:** Wählen Sie in TANGENTA **Einfügen > Diagramm > Diagramm …**. In «Einfach» fügen Sie im Register **Elemente** unter **Diagramme** eine Art ein und klicken dann in der Kontextleiste **Daten bearbeiten …**.
4. **Art wählen:** Klicken Sie oben die Art an, zum Beispiel **Säulendiagramm**.
5. **Einfügen:** Klicken Sie in die Tabelle des Dialogs und drücken Sie `Strg+V` (oder den Knopf **Tabelle aus der Zwischenablage übernehmen (Excel, LibreOffice Calc)**). Die Vorschau zeigt sofort das Diagramm. Unter der Tabelle steht, wie viele Kategorien und Reihen erkannt wurden. Rote Zellen enthalten keine Zahl.
6. **Statt kopieren: Datei lesen:** **Tabelle importieren (CSV, Excel, Calc) …** liest eine `.xlsx`-, `.ods`- oder `.csv`-Datei direkt.
7. **Gestalten:** Im Register **Darstellung** tragen Sie den **Titel:** ein, wählen die **Legende:** und schalten **Werte anzeigen** ein; unter **Einheit:** wählen Sie zum Beispiel CHF oder %. Im Register **Farben und Schrift** wählen Sie die **Farbreihe:**; ist ein CI-Paket verknüpft, stehen dort die Hausfarben.
8. **Einfügen:** Klicken Sie **Einfügen** (bzw. **OK**). Verschieben und skalieren Sie das Diagramm wie jedes Objekt.

> **Achtung:** Das Diagramm übernimmt die Zahlen; mit der Excel- oder Calc-Datei bleibt es nicht verbunden. Ändern sich die Zahlen, doppelklicken Sie auf das Diagramm und fügen Sie die Tabelle neu ein.

> **Achtung:** Kreis- und Ringdiagramm zeigen nur die erste Reihe. Für den Vergleich mehrerer Jahre nehmen Sie Säulen oder Balken.

> **Tipp:** Soll das Dokument auch mit einer älteren Version von TANGENTA (bis 0.95) aufgehen oder wollen Sie einzelne Säulen frei gestalten, wandeln Sie das Diagramm am Schluss mit **Anordnen > In Kurven konvertieren** (`Strg+Q`) in Formen und Texte um.

Mehr dazu: [Diagramme](04-objekte.md#charts), [Diagrammdaten](04-objekte.md#dlg-chart).

## Weitere Abläufe {#workflow-more}

- **QR-Rechnung erstellen:** Wie Sie eine Rechnung mit Schweizer QR-Zahlteil anlegen und mit einer Tabelle verbinden, steht unter [Schweizer QR-Rechnung](07-effekte.md#dlg-qrbill).
- **CI und Projekte:** Wie Sie Farben, Schriften und Logos einer Firma als CI anlegen und in Dokumenten verwenden, beschreibt das Kapitel [CI-Projekte](17-ci-projekte.md).
