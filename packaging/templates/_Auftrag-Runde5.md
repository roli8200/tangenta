# Vorlagen Runde 5: 150 neue Vorlagen in 12 Teilen (ROKA 15.12.2026)

ROKA: «Starte einen Hintergrund-Agenten, der nochmals 150 Templates macht. Ideen von canva.com/templates,
de.wix.com/studio/templates, create.vista.com/de/templates – bitte in DE, EN, FR, IT.» Heute liefert TANGENTA
156 Vorlagen (Teile A–M) in de, en, fr, it; nach Runde 5 sind es 306.

Grundlage bleiben `_Auftrag.md`, `_Auftrag-Runde2.md` … `_Auftrag-Runde4.md` (Regeln, Qualität, Bilder, Schriften) und
`_Uebersetzung.md` (**verbindlicher** Ablauf für en/fr/it). Diese Datei sagt, was neu ist, wie ein Teil abläuft und was
gebaut wird. Dieselben Angaben maschinenlesbar (mit Kurzkonzept, Bildidee, Anbieter-Art je Vorlage):
`K:\Claude\vek-wt\vorlagen-runde5-liste.json`.

## 1. Neu gegenüber Runde 4

- **Ablage nach Sprachen** (seit 07.12.): `packaging/templates/de/<Kategorie>/<Name>.vte` + `<Name>.png` (Vorschau,
  800 px breit, nur de); Übersetzungen `packaging/templates/<lang>/<Kategorie der Sprache>/<Dateiname der Sprache>.vte`,
  Übersetzungsdateien `packaging/templates/texte/<lang>/<Kategorie>/<Name>.json`. Kategorie-Ordner mit Umlauten
  (`Broschüren`, `Büro`, `Gutscheine-und-Urkunden`), Tabelle in `_Uebersetzung.md`.
- **Jede Vorlage gleich viersprachig:** der Bau-Agent macht nach der deutschen Fassung sofort en, fr, it (Abschnitt 5).
- **Manifest und Vorschaubild:** jede .vte trägt Titel und Sprache in `manifest.json` und ein eingebettetes
  Vorschaubild (`thumbnail.png`, 480 px), beides setzt der Ablauf in Abschnitt 5.
- **Programme:** Box Bau **0096c** (`~/build-vek/tangenta-freigegeben`, «FERTIG 0» in `~/build-vek/bau-0096c.log`,
  08.12. 21:29); Windows-Prüfwerkzeug `C:\Users\isn-roland.INTERSOFT\build\vorlagen-werkzeug2\tangenta.exe`
  (Stand main 07.12., damit lief der Schlussdurchgang aller 468 Übersetzungen). Beide nicht neu bauen, nicht ersetzen.
- **TANGENTA 0.95 muss jede Vorlage öffnen:** nur Objektarten, die der Baukasten `vtk.py` heute schreibt (Formen,
  Pfade, Text, Mengentext, Bilder, Gruppen, SuperClip, Tabellen, QR-Codes, Verläufe, Schatten/Effekte wie bisher).
  **Keine** Diagramm-Objekte und keine Symbole/Sticker aus dem neuen Register Elemente – Balken, Symbole und Häkchen
  selbst als Formen/Pfade zeichnen.
- **Neue Kategorien** `Präsentationen`, `Bewerbung`, `Logos` (Abschnitt 9) – Code-Nachtrag durch den Hauptagenten.
- **Mediävalziffern:** Cormorant, Cormorant Garamond, Playfair Display, Raleway, Alegreya, Vollkorn, Syne,
  IM Fell English, Almendra setzen Ziffern als Mediävalziffern («1» wie «I»). Preise, Daten, Tabellen und Zahlen
  dort in der zweiten Schrift setzen.
- **Glyphen:** Squada One (ohne œ ’ – —), Orbitron (ohne « »), Allerta Stencil/Arvo/Ewert (ohne œ) nicht für Text,
  der übersetzt wird. Fehlt einer Schrift U+00A0/U+202F, nimmt TANGENTA ein Leerzeichen derselben Schrift (in Ordnung).

## 2. Lücken, die Runde 5 schliesst

Abgleich der 156 Vorlagen mit den häufigen Arten bei Canva, VistaCreate und (Branchen/Stile) Wix:

| Lücke (Bestand) | Teil / Vorlagen |
|---|---|
| Lebenslauf und Bewerbung (1 Lebenslauf) | N01–N08 |
| Präsentationen 16:9 (1 Satz Folien) | O01–O12 |
| Logo-Entwürfe, Markenhandbuch (keine) | Q01–Q07 |
| Visitenkarten (4) | Q08–Q11 |
| Social-Formate ohne Vorlage: Reel-Titelbild, Highlight-Cover, Pinterest, Veranstaltungs-Titelbild, YouTube-Kanalbild, Streaming, LinkedIn-Karussell, E-Mail-Newsletter, Marktplatz-Produktbilder, Videokonferenz | P01–P13 |
| Planer, Tracker, Tisch- und Familienkalender (1 Wochenplan) | R01–R13 |
| Mindmap, Zeitstrahl, Organigramm, Storyboard, Canvas, Roadmap, Kanban (keine) | S01–S12 |
| Produktetiketten, Banderolen, Aufkleberbögen, Faltschachtel, Hang-Tags, Versandetiketten | T01–T13 |
| Grossformate und Werbetechnik: Bauzaunbanner, Beachflag, Kundenstopper, Türhänger, Wobbler, Folie, Messewand, Weltformat | U01–U08 |
| Branchen nach Wix: Fahrschule, Fotografie, Hundeschule, Musikschule, Kosmetik, Recht, Coaching, Floristik, Solar | U09–U12, Q08–Q11, X13, U07 |
| Gutscheine, Bons, Urkunden (7) | N11, U12, V06, V07, W05 |
| Familienanlässe ohne Vorlage: Taufe, Konfirmation, Babyparty, Goldene Hochzeit, Diplomfeier, Meilensteinkarten, Stammbaum, Fotobox | V01–V13 |
| Bar-, Glace-, Kinder- und Gourmetkarte, Bewertungs-/Feedbackkarte, Tischaufsteller | W01–W12 |
| Arbeitsblätter, Klassenzimmer-Poster, Spiele, Malvorlagen (wenige) | X01–X12 |
| Magazin- und Buchumschlag, Zine, Scrapbook, Wanddeko/Kunstdrucke (keine) | Y01–Y12 |

Stilmix über alle 150 (Zählung in der JSON-Liste): modern, klassisch, verspielt, minimalistisch, handgemacht, kräftig,
elegant, retro, editorial, illustrativ/natürlich, sachlich/technisch, dazu Trends aus Canvas Trendberichten 2026/2027
(Collage/Scrapbook, Zine/Risograph, Archiv-Look, Retro-Computer, verträumt-ornamental, Papier- und Materialstruktur).
166 Schriftfamilien, keine mehr als viermal; 43 Familien zum ersten Mal in einer Vorlage.

## 3. Teile, Displays, Ordner, Wellen

| Teil | Thema | Vorlagen | Welle | Display | MCP-Port | Box-Ordner | Hinweis |
|---|---|---|---|---|---|---|---|
| N | Bewerbung, Personal & Büroalltag | 13 | 1 | :80 | 47951 | `~/vorlagen-r5/N/` | – |
| O | Präsentationen 16:9 | 12 | 1 | :81 | 47952 | `~/vorlagen-r5/O/` | – |
| P | Social Media & Online | 13 | 1 | :82 | 47953 | `~/vorlagen-r5/P/` | – |
| Q | Marke, Logos & Visitenkarten | 12 | 1 | :83 | 47954 | `~/vorlagen-r5/Q/` | – |
| R | Planer & Organisation | 13 | 1 | :84 | 47955 | `~/vorlagen-r5/R/` | – |
| S | Visualisieren & Wissen | 12 | 1 | :85 | 47956 | `~/vorlagen-r5/S/` | – |
| T | Produkt, Verpackung & Etiketten | 13 | 2 | :86 | 47957 | `~/vorlagen-r5/T/` | – |
| U | Werbetechnik, Grossformate & Dienstleister | 12 | 2 | :87 | 47958 | `~/vorlagen-r5/U/` | – |
| V | Feste, Familie & Anlässe | 13 | 2 | :88 | 47959 | `~/vorlagen-r5/V/` | – |
| W | Gastronomie & Genuss | 12 | 2 | :89 | 47960 | `~/vorlagen-r5/W/` | – |
| X | Schule, Kinder & Lernen | 13 | 2 | :80 | 47961 | `~/vorlagen-r5/X/` | erst starten, wenn Teil N fertig ist (gleiches Display :80) |
| Y | Editorial, Kunstdrucke & Erinnerungen | 12 | 2 | :81 | 47962 | `~/vorlagen-r5/Y/` | erst starten, wenn Teil O fertig ist (gleiches Display :81) |

- **Welle 1:** N, O, P, Q, R, S gleichzeitig. **Welle 2:** T, U, V, W, sobald der Hauptagent startet (eigene Displays);
  **X erst nach FERTIG von N, Y erst nach FERTIG von O** (gleiches Display). Nie zwei Teile auf demselben Display.
- Box-Ordner `~/vorlagen-r5/<Teil>/`, Windows-Arbeitsordner `C:\Users\isn-roland.INTERSOFT\Claude\tangenta-vorlagen-<Teil>\`,
  Scratchpad-Unterordner `vorlagen-r5-<Teil>`. Nur in den eigenen Ordnern schreiben.

## 4. Vorbereitung (Hauptagent, einmal vor Welle 1)

1. Box (`ssh sysadmin@192.168.42.106`): `df -h ~` – am 15.12. nur **9,9 GB frei (93 % belegt)**. Darum eine gemeinsame
   Programmkopie statt einer je Teil:
   `mkdir -p ~/vorlagen-r5 ~/.local/share/fonts/tangenta-vorlagen-r5 && cp ~/build-vek/tangenta-freigegeben ~/vorlagen-r5/tangenta-0096c`
   (354 MB). Unter 3 GB frei: nicht starten, ROKA fragen.
2. Neue Kategorien (Abschnitt 9) mit ROKA klären und – wenn ja – im Code nachführen, bevor N, O, Q übersetzen.
3. Prüfen, dass `C:\Users\isn-roland.INTERSOFT\build\vorlagen-werkzeug2\tangenta.exe` vorhanden ist (nicht starten).

## 5. Ablauf je Teil und je Vorlage (Bau-Agent)

**Einrichten (einmal je Teil)**
- Arbeitsordner anlegen. Baukasten: `tangenta-vorlagen-K\vtk.py` als `vt<teil>.py` kopieren (aktuellste Fassung der
  vte-Reihe: QR, Tabellen, Verläufe, Hochrechnen aus Teil E, dazu Schriftschnitte, PNG mit Transparenz, Sterne/Herzen),
  `TEMPLATES = r"K:/Claude/vektoreditor/packaging/templates/de"` setzen, `TEST` bleibt im eigenen Ordner. Hilfen
  (Schnittmarken, Kästchen, Symbole) aus `tangenta-vorlagen-K\kk.py`. Strichlinien: `dash` = Linienstil-Nummer
  (3 gestrichelt, 6 gepunktet). Ebenen: `d.page(objs, layers=[("Name", objs), …])`; für Hilfsebenen («Stanzlinie»,
  «Hilfslinien», «Ösen», «Glas») in der eigenen Kopie `printable: False` ermöglichen.
- Schriftdateien für die Textbreiten aus `K:\Claude\vektoreditor\build\fonts-cache\` nach `.\schriften\` kopieren,
  `FONT_FILES` ergänzen. Auf der Box: `fc-list : family | grep -i "<Familie>"`; fehlt sie, die Dateien aus dem
  fonts-cache nach `~/.local/share/fonts/tangenta-vorlagen-r5/` kopieren und `fc-cache -f ~/.local/share/fonts/tangenta-vorlagen-r5`.
- Bilder: `tangenta-vorlagen-M\gen.py` kopieren (gpt-image-2, Grössen bis 2048 × 3072 bzw. 3072 × 2048 mit
  `big-portrait`/`big-landscape`/`big-square`, schreibt Modell und Prompt nach `bilder/<name>.txt`) und ein
  `bilder.sh` nach dem Muster von Teil M/K (höchstens drei Aufrufe gleichzeitig). Der Schlüssel kommt aus
  `OPENAI_API_KEY` bzw. `~/.credentials/.env`, das Skript liest ihn selbst: **nie ausgeben**, nie in Befehlszeilen,
  Logs, Berichte oder Dateien schreiben, `~/.credentials` nicht mit cat/type/Read öffnen.
- Box-Prüfung: `pruefen.sh` und `pruefe.py` aus `tangenta-vorlagen-K` übernehmen und auf `~/vorlagen-r5/<Teil>/`,
  `cfg/**/mcp.json`, das eigene Display (Fensterbild `ffmpeg -f x11grab -i :<D>` unter `flock ~/rec.lock`) und
  dieses Startskript umstellen (`~/vorlagen-r5/<Teil>/start.sh`, Platzhalter ersetzen):

```bash
#!/bin/bash
# Vorlagen Runde 5, Teil <T>: TANGENTA 0096c in Xvfb :<D> mit KWin, Einstellungen ~/vorlagen-r5/<T>/cfg, MCP-Port <PORT>
TEIL=<T>; D=:<D>; PORT=<PORT>; B=$HOME/vorlagen-r5
for fd in $(ls /proc/$$/fd); do [ "$fd" -gt 2 ] && eval "exec $fd>&-"; done 2>/dev/null
pgrep -f "^Xvfb $D " >/dev/null || (setsid Xvfb $D -screen 0 1920x1080x24 -dpi 96 -nolisten tcp >/dev/null 2>&1 < /dev/null &)
pkill -f "^tangenta$D " ; sleep 1
pgrep -f "^kwin_x11 .*$D" >/dev/null || (DISPLAY=$D setsid dbus-run-session -- kwin_x11 --replace -display $D >/dev/null 2>&1 < /dev/null &) ; sleep 2
mkdir -p $B/$TEIL/cfg $B/$TEIL/pruef
cd $B/$TEIL/pruef
(DISPLAY=$D CUPS_SERVER=/tmp/r5-$TEIL-ohne-cups.sock LANG=de_CH.UTF-8 LC_ALL=de_CH.UTF-8 XDG_CONFIG_HOME=$B/$TEIL/cfg setsid bash -c "exec -a tangenta$D $B/tangenta-0096c --mcp=$PORT -qwindowgeometry 1920x1080+0+0 ${1:-}" > $B/$TEIL/tg.log 2>&1 < /dev/null &)
sleep 8
```

- Windows-Prüfwerkzeug (Git Bash):

```bash
export PATH="$HOME/Qt/6.10.3/mingw_64/bin:$HOME/Qt/Tools/mingw1310_64/bin:$PATH"   # Qt-DLLs
T=$HOME/build/vorlagen-werkzeug2/tangenta.exe        # nur mit --template-refresh aufrufen
P=/c/Users/isn-roland.INTERSOFT/build/vorlagen-pruef
F=/k/Claude/vektoreditor/build/fonts-cache
cd /k/Claude/vektoreditor                            # texts.py: python -I tools/templates/texts.py …
```

**Je Vorlage** (eine nach der anderen; erst wenn alle vier Sprachen geprüft sind, kommt die nächste)
0. Vorher `ls packaging/templates/de/*/`, alle `vorlagen-*.json` und diese Datei ansehen: Name frei, keine Doppelung.
1. **Bilder** erzeugen (Prompt englisch, immer «no text, no letters, no numbers, no logos, no brand names, no
   watermarks»; erfundene Personen, Kinder nur klein oder von hinten; keine realen Orte/Marken erkennbar). Für grosse
   randabfallende Flächen `big-*`-Grössen, sonst mit `up()` aus dem Baukasten (Pillow LANCZOS ×2, UnsharpMask); Ziel ≥ 200 dpi
   in Druckgrösse (Grossformate ab 2 m Kante: ≥ 100 dpi). JPEG-Qualität so, dass eine Vorlage höchstens ~8 MB hat.
2. **Deutsch bauen**: `<teil>NN_<name>.py` schreibt `packaging/templates/de/<Kategorie>/<Name>.vte`. Absatzstile für
   gleichartige Texte, Dokumentpalette mit den 3–6 Farben der Vorlage (`d.save(path, palette=[…])`), Objekt-, Ebenen- und
   Seitennamen deutsch und sachlich. Druckformate mit randabfallenden Flächen: Anschnitt 3 mm (`Doc(W, H, bleed=3)`, `bleed_rect`, `photo` wächst an Seitenkanten von selbst).
   Bildschirmformate (px): kein Anschnitt, sichere Zone beachten.
3. **Auf der Box prüfen**: `./pruefen.sh <pfad>.vte <seiten> 1000` → `ergebnis/<Name>/fenster.png`, `seite-N.png`;
   **jede Seite mit dem Read-Werkzeug ansehen** und nachbessern (Abschnitt 6, Qualität), bis sie «schön und
   professionell» ist. Fehler in TANGENTA nicht umgehen, sondern melden (Schritte, Bild, erwartet/tatsächlich).
4. **Manifest und Vorschaubild** (einmal, wenn die deutsche Fassung steht):
   `python -I tools/templates/texts.py manifest "$DE" --title "<Titel de>" --lang de`, dann
   `"$T" --template-refresh "$DE" --fonts "$F" --pages $P/de/<Kategorie> --report $P/de/<Kategorie>/<Name>.json`
   (**ohne** `--no-save`: bettet `thumbnail.png` ein – bewusste Ausnahme zu «deutsche Vorlagen nur mit `--no-save`» in
   `_Uebersetzung.md`, nur für neue Vorlagen und nur in diesem Schritt; `DE=packaging/templates/de/<Kategorie>/<Name>.vte`).
   Bericht: `missingFonts`, `overflow`, `outside` leer. Danach die
   PNG-Vorschau (800 px breit, `vorschau.py` single/pair/spread) neben die .vte legen und ansehen. Ändert sich die
   deutsche Fassung später: neu bauen, Schritt 3–4 wiederholen, Auszug mit `extract --previous`.
5. **en, fr, it** genau nach `_Uebersetzung.md` (Schritte 1–8: ansehen mit `--no-save`, `extract --lang`, übersetzen,
   `check`, `apply`, `--template-refresh … --compare "$DE"`, Seitenbilder neben die deutschen legen und ansehen,
   nachbessern). Gültige Übersetzungsdatei nach `packaging/templates/texte/<lang>/<Kategorie der Sprache>/<Name>.json`
   kopieren. Kurztexte bis drei Zeichen ohne Buchstaben («1.», «6.», «30%») zieht `texts.py` nicht aus – solche
   Stellen vermeiden oder von Hand prüfen. Keine PNG für en/fr/it ins Repo.
6. **Liste**: `meta/<Name>.json` mit `datei` (`de/<Kategorie>/<Name>.vte`), `titel_de`, `titel_en`, `titel_fr`,
   `titel_it`, `dateien` (`en`/`fr`/`it`: Pfade relativ zu `packaging/templates`), `kategorie`, `format`, `seiten`,
   `schriften`, `bilder` (`datei`, `herkunft`: «OpenAI gpt-image-2, Prompt …»), `quelle` («Vorbild: <Anbieter-Art>,
   eigene Gestaltung»), `plan_id` (z. B. «N01»); `json_<teil>.py` schreibt `packaging/templates/vorlagen-<Teil>.json`.
7. **Fortschritt** nachführen (Abschnitt 7).

**Abbruch und Fortsetzung:** Wird der Kontext knapp, nach der laufenden Vorlage aufhören und im Bericht sagen, wo es
weitergeht. Ein Folge-Agent liest `FORTSCHRITT.md` und macht beim ersten offenen Schritt weiter.

## 6. Regeln und Qualität

- **Inhalt**: Schweizer Hochdeutsch (ss statt ß), keine Gendersprache (keine Sternchen, Doppelpunkte, Binnen-I,
  Doppelformen oder Partizipformen wie «Mitarbeitende»; lieber «Team», «Gäste»). Erfundene, realistische Firmen,
  Orte, Personen, Adressen; Telefon `0XX XXX XX XX` mit erfundenen Nummern; E-Mail/Web erfunden mit `.ch`; keine
  echten Marken, Logos, Wappen, Personen. Kein Blindtext: echte, ersetzbare Beispieltexte.
- **Datum**: `[YYYY]`, `[YYYY+1]`, `[YYYY-1]` wo sinnvoll; Datum mit Wochentag ohne Jahr bzw. mit festem Jahr 2027
  (Wochentag für 2027 richtig). Kalender R04 und R13: Jahr 2027 fest, Wochentage berechnet, keine Feiertage.
- **Druck**: richtige Seitengrösse, 3 mm Anschnitt bei randabfallenden Bildern/Flächen, Text ≥ 5 mm (Karten) bzw.
  ≥ 10 mm (A4 und grösser) vom Rand, Schnitt-/Falz-/Stanzlinien auf eigener, nicht druckender Ebene.
- **Schriften**: nur aus `packaging/fonts/fonts-approved.json` (die Liste je Vorlage ist ein Vorschlag aus dieser
  Liste; gleichwertiger Tausch innerhalb der Liste erlaubt, im Bericht nennen). Keine Windows-/Office-Schriften.
- **Mehrsprachigkeit**: keine Wortspiele, Reime oder Abkürzungen, die nur deutsch gehen; Grafiktext mit etwa 30 %
  Luft für fr/it, Mengentext-Rahmen mit Reserve; Schweizer Begriffe so wählen, dass es sie in fr/it gibt
  (Schnupperlehre → stage d’orientation/stage di orientamento, Ämtli → class jobs/responsabilités/incarichi).
- **Bilder** ohne eingebrannten Text; falls doch, melden.
- **Qualität** («schön und professionell»): klare Hierarchie (Titel, Untertitel, Text), höchstens zwei Familien plus
  Schnitte, Raster und gleichmässige Abstände, Zeilenlänge 45–75 Zeichen, Kontrast genügend (auch für Druck), 3–6
  Farben, Bild und Typo im gleichen Ton, nichts gequetscht, nichts zufällig. Vorschau-PNG ansehen und nachbessern,
  bevor die nächste Vorlage kommt. Die Vorlage muss in jeder Sprache so aussehen, als wäre sie dort entworfen.
- **Recherche-Grenze**: Anbieter-Seiten nur als Anregung für Art, Format und Stil; nie Texte, Bilder, Logos, Namen
  oder Anordnungen übernehmen.
- **Zusammenarbeit**: nur eigene Dateien anlegen/ändern; Dateinamen in der Zielsprache vorher mit `ls` prüfen (andere
  Teile schreiben in dieselben Kategorien); keine Testdateien in `packaging/templates` (Ordner geht 1:1 ins Setup).

## 7. Fortschrittsdatei je Teil

`C:\Users\isn-roland.INTERSOFT\Claude\tangenta-vorlagen-<Teil>\FORTSCHRITT.md`, nach **jedem** Schritt nachführen
(Absturzschutz):

```
| Nr | de-Datei | Bilder | de gebaut | Box geprüft | Vorschau | en | fr | it | Bemerkung |
| N01 | de/Bewerbung/Lebenslauf-Klassisch.vte | ok | ok | ok | ok | ok | offen | offen | fr: Titel scale 0.92 |
```

Letzte Zeile, wenn alles fertig ist: `FERTIG <Teil> <fertig>/<geplant> <Datum Zeit>` (auch bei übersprungenen
Vorlagen; die stehen mit Grund in der Tabelle).

## 8. Pflichtsätze

- `tangenta.exe` unter Windows **nur mit `--template-refresh`** aufrufen – nie `--help`, nie ohne Argumente, nie ein
  Fenster auf dem Desktop dieses Rechners. TANGENTA mit Fenster nur auf der Box im eigenen Xvfb-Display.
- **Nichts committen**, keine Git-Befehle ausser `git status`/`git diff` zum Ansehen; nichts pushen, nichts hochladen.
- README, Gedächtnis (Memory), Videoordner (`D:/TangentaVideos`) und TANGENTA-Quellcode **nicht ändern**; Werkzeuge
  (`texts.py`, `TemplateRefresh`, `_Uebersetzung.md`) nicht ändern.
- **Keine Artifacts**; Ergebnisse nur als lokale Dateien.
- Eigener Scratchpad-Unterordner `vorlagen-r5-<Teil>` (alle Agenten teilen denselben Scratchpad).
- Auf der Box nur im eigenen Ordner, Display und Port arbeiten; keine fremden Prozesse beenden, `~/build-vek` und die
  `~/tg*`-Ordner nur lesen.
- Keine Schlüssel ausgeben (Abschnitt 5, Bilder).

## 9. Neue Kategorien (Entscheid ROKA, Code durch den Hauptagenten)

| de (Ordner) | en | fr | it | es | pt | zh | Schlüssel | Ersatz ohne Entscheid |
|---|---|---|---|---|---|---|---|---|
| Präsentationen | Presentations | Présentations | Presentazioni | Presentaciones | Apresentações | 演示文稿 | Presentations | Büro |
| Bewerbung | Job-Applications | Candidatures | Candidature | Candidaturas | Candidaturas | 求职申请 | Job-Applications | Büro |
| Logos | Logos | Logos | Loghi | Logotipos | Logótipos | 标志 | Logos | Büro |

Nachzuführen bei «ja»: `tools/templates/texts.py` (`CATEGORIES`), `tools/package-windows.ps1` (`$tplCategories`),
`src/setup/SetupTexts.cpp` (`tcat.<Schlüssel>`, sieben Sprachen). Der Vorlagen-Dialog zeigt Ordnernamen direkt.
Vorschlag: die vorhandene `Büro/Praesentation-16zu9-Strategie` (alle Sprachen) nach `Präsentationen` und
`Büro/Lebenslauf-Modern` nach `Bewerbung` verschieben. Bei «nein» baut der Teil in den Ersatz-Ordner.

## 10. Bericht je Teil (Deutsch, Schweizer ss)

Je Vorlage: de-Datei → en/fr/it-Dateien mit Titeln, Format, Seiten, Schriften, Bilder (Herkunft), Auffälligkeiten
(Schrift getauscht, gekürzt, `scale`/`tracking`, Bilder mit Text, ungelöste Passung). Dazu: übersprungene Vorlagen mit
Grund, gefundene TANGENTA-Fehler (Schritte, Bild, erwartet/tatsächlich), Werkzeugprobleme, Stand `FORTSCHRITT.md`.

## 11. Die 12 Teile

Je Vorlage: **Nr Titel** · Datei unter `packaging/templates/` · Format · Seiten · Stil · Schriften (Vorschlag) ·
Anbieter-Art; darunter Zweck/Aufbau, Stil/Farben, Bildidee.

### Teil N – Bewerbung, Personal & Büroalltag (13 Vorlagen)

Display :80, MCP-Port 47951, Welle 1. Box `~/vorlagen-r5/N/`, Windows `C:\Users\isn-roland.INTERSOFT\Claude\tangenta-vorlagen-N\`, Liste `packaging/templates/vorlagen-N.json`.

- **N01 Lebenslauf klassisch** · `de/Bewerbung/Lebenslauf-Klassisch.vte` · A4 hoch · 1 S. · klassisch · Libertinus Serif + Source Sans 3 · Canva: Lebensläufe «einfach»; Vista: Lebenslauf-Generator; Wix: Portfolio & Lebenslauf  
  Zweck/Aufbau: Kaufmännische Bewerbung, seriös. Kopf mit grossem Namen, Kontaktzeile, kleines Porträt rechts (in der Schweiz üblich); Abschnitte Berufserfahrung, Ausbildung, Weiterbildung, Sprachen, IT, Interessen: links Zeitraum, rechts Text. Absatzstile für Abschnittstitel, Station, Beschreibung.  
  Stil/Farben: klassisch-ruhig; Marineblau #1F3550, Sand #D8CBB3, Weiss; feine Linien statt Flächen · Bild: KI-Porträt einer erfundenen Person (Bürokleidung, neutraler heller Hintergrund, Brustbild)
- **N02 Lebenslauf kreativ** · `de/Bewerbung/Lebenslauf-Kreativ.vte` · A4 hoch · 1 S. · verspielt · Le Murmure + Rubik · Canva: Lebensläufe kreativ; Vista: Lebenslauf-Generator  
  Zweck/Aufbau: Für Gestaltungs-, Marketing- und Medienberufe. Farbige Seitenleiste links mit rundem Foto, Kontakt, Kompetenzen als Balken (Rechtecke) und Sprachen als Punkte; rechts Profiltext und Stationen mit kleinen, selbst gezeichneten Symbolen.  
  Stil/Farben: modern-verspielt; Terrakotta #C8553D, Creme #F6EFE6, Petrol #1F5F5B · Bild: KI-Porträt (erfundene Person, lockere Kleidung, farbiger Studiohintergrund)
- **N03 Lebenslauf für die Lehrstellensuche** · `de/Bewerbung/Lebenslauf-Lehrstelle.vte` · A4 hoch · 1 S. · modern · Varela Round + Signika · Canva: Lebensläufe Berufseinsteiger/Praktikum  
  Zweck/Aufbau: Schulabgänger (Schweiz): Personalien, Schulen, Schnupperlehren als Tabelle (Beruf, Betrieb, Datum), Stärken, Hobbys, Referenzen (Lehrperson, Schnupperbetrieb). Freundlich, aber nicht kindlich.  
  Stil/Farben: frisch; Mint #5BC0A8, Dunkelpetrol #12434F, Hellgrau · Bild: KI-Porträt einer erfundenen jugendlichen Person (ca. 15 Jahre, neutral, Brustbild)
- **N04 Lebenslauf Kader (2 Seiten)** · `de/Bewerbung/Lebenslauf-Kader.vte` · A4 hoch · 2 S. · minimalistisch · IBM Plex Serif + IBM Plex Sans · Canva: Lebensläufe professionell  
  Zweck/Aufbau: Führungskraft: S. 1 Kurzprofil, drei Kennzahl-Kacheln (Teamgrösse, Umsatz, Jahre), Kernkompetenzen; S. 2 Stationen mit Erfolgen als Aufzählung, Mandate, Weiterbildungen, Sprachen. Folgeseite mit Name im Kopf.  
  Stil/Farben: elegant-minimal; Anthrazit #2B2D31, Messing #B08D57, viel Weissraum · Bild: KI-Porträt (erfundene Person, Anzug/Blazer, unscharfer Bürohintergrund)
- **N05 Lebenslauf international ohne Foto** · `de/Bewerbung/Lebenslauf-International.vte` · A4 hoch · 1 S. · minimalistisch · TeX Gyre Heros · Canva: Lebensläufe einfach/ATS  
  Zweck/Aufbau: Einspaltig, ohne Foto, gut maschinenlesbar (Bewerbungsportale, englischsprachige Länder): klare Hierarchie, Stationen mit Ort und Zeitraum rechtsbündig, Skills als Zeilen. Ein Akzent nur in Linien und Titeln.  
  Stil/Farben: Swiss Style minimal; Schwarz, Weiss, Smaragd #0F7B5F · Bild: keine Bilder
- **N06 Lebenslauf Pflege und Gesundheit** · `de/Bewerbung/Lebenslauf-Pflege.vte` · A4 hoch · 1 S. · modern · Lora + Mulish · Canva: Lebensläufe Medizin  
  Zweck/Aufbau: Pflegefachmann HF (erfundene Person): Diplome und Zertifikate (z. B. BLS-AED, Wundexperte) als Kärtchen, Einsatzbereiche, Stationen, Sprachen; Foto oben links im Bogen.  
  Stil/Farben: sanft; Salbei #8FB39A, Altrosa #E7C6C0, Tiefgrün #24453A · Bild: KI-Porträt (erfundene Person in heller Berufskleidung, freundlich, Klinikflur unscharf)
- **N07 Bewerbungsset Deckblatt und Motivationsschreiben** · `de/Bewerbung/Bewerbung-Deckblatt-Motivationsschreiben.vte` · A4 hoch · 2 S. · modern · Fraunces + Figtree · Canva: Lebensläufe/Anschreiben; Vista: Briefköpfe  
  Zweck/Aufbau: S. 1 Deckblatt (im deutschen Sprachraum üblich): grosses Foto, «Bewerbung als …», Name, Kontakt, Beilagenliste. S. 2 Motivationsschreiben im Schweizer Briefformat (Anschrift rechts für Fenstercouvert C5/DL rechts), Betreff, drei Absätze, Grussformel, Unterschriftsfeld.  
  Stil/Farben: modern-warm; Dunkelgrün #1E3B34, Creme #F4EEE2, Kupfer #B5703F · Bild: KI-Porträt (erfundene Person, Halbfigur, natürliches Licht)
- **N08 Bewerbungsportfolio Gestaltung (4 Seiten)** · `de/Bewerbung/Portfolio-Gestaltung.vte` · A4 quer · 4 S. · editorial · Big Shoulders + Inter · Vista: Portfolio-Ersteller; Wix: Portfolio & Lebenslauf  
  Zweck/Aufbau: Titelseite mit Name und Fachrichtung, «Über mich» mit Werdegang kurz, zwei Projektseiten mit Bildraster (1 gross + 3 klein), Aufgabe/Lösung/Ergebnis als kurze Spalten, Kontakt mit QR.  
  Stil/Farben: editorial; Off-White #F3F1EC, Schwarz, Signalrot #E03A1E, grosse Seitenzahlen · Bild: KI-Bilder: Plakat an Betonwand, Verpackungsserie, Buchumschläge auf Tisch – alles ohne lesbaren Text
- **N09 Arbeitszeugnis auf Firmenbriefbogen** · `de/Büro/Arbeitszeugnis-Firmenbriefbogen.vte` · A4 hoch · 2 S. · klassisch · Source Serif 4 + Source Sans 3 · Canva: Dokumente/Briefköpfe; Vista: Briefköpfe  
  Zweck/Aufbau: Arbeitszeugnis (Schweiz: Zwischen- und Schlusszeugnis) auf Briefbogen einer erfundenen Logistikfirma: Kopf mit Logo (Vektor), Titel, Personalien mit {Vorname}/{Nachname}-Feldern, Aufgaben als Aufzählung, Beurteilung, Schlussformel, zwei Unterschriftsfelder; Folgeseite mit kleinem Kopf und Seitenzahl ⟦page⟧/⟦pages⟧.  
  Stil/Farben: sachlich-klassisch; Graublau #3C4F63, helles Grau, eine Akzentlinie Orange · Bild: keine Bilder (Logo als Vektor)
- **N10 Willkommensmappe für neue Teammitglieder (4 Seiten)** · `de/Broschüren/Willkommensmappe-Onboarding.vte` · A4 hoch · 4 S. · modern · Barlow + Barlow Semi Condensed · Canva: Dokumente/Broschüren; Wix: Business  
  Zweck/Aufbau: Onboarding: S. 1 Titel mit Teamfoto, Grusswort der Geschäftsleitung; S. 2 erste Woche als Tabelle, Ansprechpersonen mit runden Fotos; S. 3 Checkliste (Kästchen), Arbeitsplatz/IT/WLAN; S. 4 Lageplan schematisch (gezeichnet), Notfallnummern, Kantine.  
  Stil/Farben: freundlich-modern; Kobaltblau #2F5DDE, Sonnengelb #FFC845, Hellblau · Bild: KI: Teambild im hellen Büro (Personen von hinten/seitlich, keine erkennbaren Gesichter), 4 runde Porträts erfundener Personen
- **N11 Urkunde Dienstjubiläum** · `de/Gutscheine-und-Urkunden/Urkunde-Dienstjubilaeum.vte` · A4 quer · 1 S. · elegant · Cinzel + EB Garamond · Canva/Vista: Urkunden  
  Zweck/Aufbau: Dank für 25 Dienstjahre: grosse «25» als Zierzahl (Cinzel), Name, Text, Ort/Datum mit [YYYY], zwei Unterschriften, Prägesiegel-Optik (gezeichneter Rosettenrand).  
  Stil/Farben: klassisch-festlich; Nachtblau #1B2A4A, Gold-Verlauf, Elfenbein · Bild: keine Bilder (Ornamente als Vektor)
- **N12 Sitzungsprotokoll mit Traktandenliste** · `de/Büro/Sitzungsprotokoll-Traktanden.vte` · A4 hoch · 2 S. · sachlich · Hind + Literata · Canva: Dokumente; Vista: Terminplaner  
  Zweck/Aufbau: S. 1 Einladung mit Traktandenliste (Tabelle Nr., Traktandum, zuständig, Zeit); S. 2 Protokoll: anwesend, entschuldigt, Beschlüsse je Traktandum, Pendenzenliste (Tabelle Was/Wer/Bis), Unterschrift Protokoll.  
  Stil/Farben: sachlich-modern; Tannengrün #23493F, Hellgrau, Zebra-Tabelle · Bild: keine Bilder
- **N13 Lieferschein und Quittungsblock** · `de/Büro/Lieferschein-Quittungen.vte` · A4 hoch · 2 S. · technisch · Share Tech Mono + Barlow Semi Condensed · Vista: Rechnungen/Quittungen  
  Zweck/Aufbau: Getränkehandel (erfunden): S. 1 Lieferschein mit Kopf, Lieferadresse, Positionstabelle (Pos., Art.-Nr., Bezeichnung, Menge, Einheit), Leergut, Unterschrift Empfang; S. 2 vier Quittungen 210 × 74 mm mit Schnittmarken (Betrag, «erhalten von», Zweck, Datum, Unterschrift).  
  Stil/Farben: technisch-klar; Petrol #155E75, Signalorange #F97316, Raster · Bild: keine Bilder

### Teil O – Präsentationen 16:9 (12 Vorlagen)

Display :81, MCP-Port 47952, Welle 1. Box `~/vorlagen-r5/O/`, Windows `C:\Users\isn-roland.INTERSOFT\Claude\tangenta-vorlagen-O\`, Liste `packaging/templates/vorlagen-O.json`.

- **O01 Pitch-Deck Start-up (8 Folien)** · `de/Präsentationen/Pitch-Deck-Startup.vte` · 16:9, 338,67 × 190,5 mm (wie Büro/Praesentation-16zu9-Strategie) · 8 S. · modern · Unbounded + Inter · Canva: Präsentationen Pitch Deck  
  Zweck/Aufbau: Titel, Problem, Lösung, Markt (drei Kreise ineinander, gezeichnet), Geschäftsmodell, Team (4 Porträts), Finanzen (Tabelle), Kontakt. Erfundenes Fintech für Haushaltsbudgets.  
  Stil/Farben: dunkel-modern; Nachtblau #0E1630, Neon-Mint #3CF0C5, Violett-Verlauf · Bild: KI: abstrakte 3D-Formen in Glas/Chrom, 4 Porträts erfundener Personen
- **O02 Schulvortrag Wildbienen (6 Folien)** · `de/Präsentationen/Schulvortrag-Wildbienen.vte` · 16:9, 338,67 × 190,5 mm (wie Büro/Praesentation-16zu9-Strategie) · 6 S. · verspielt · Patrick Hand + Atkinson Hyperlegible · Canva: Präsentationen Bildung  
  Zweck/Aufbau: Titel, «Was ist eine Wildbiene?», Lebensraum, Nisthilfe bauen (3 Schritte), Quiz-Frage, Quellen/Danke.  
  Stil/Farben: illustrativ-verspielt; Honiggelb #F6B93B, Blattgrün #4C9A2A, Papierweiss · Bild: KI Kinderbuch-Illustrationen: Wildbiene an Blüte, Insektenhotel, Blumenwiese (ohne Text)
- **O03 Projekt-Statusbericht (6 Folien)** · `de/Präsentationen/Projektstatus-Bericht.vte` · 16:9, 338,67 × 190,5 mm (wie Büro/Praesentation-16zu9-Strategie) · 6 S. · sachlich · DINish + DINish Condensed · Canva: Präsentationen Business/Report  
  Zweck/Aufbau: Titel, Übersicht mit Ampeln (Termine, Kosten, Qualität), Meilensteine als Zeitleiste, Budget-Tabelle, Risiken (3×3-Matrix aus Rechtecken), nächste Schritte.  
  Stil/Farben: corporate-sachlich; Petrol #0F5468, Grau #5F6B73, Ampelfarben gedämpft · Bild: KI: Baustelle/Bürogebäude im Bau
- **O04 Produktpräsentation E-Bike (6 Folien)** · `de/Präsentationen/Produktpraesentation-E-Bike.vte` · 16:9, 338,67 × 190,5 mm (wie Büro/Praesentation-16zu9-Strategie) · 6 S. · kräftig · Anton + Archivo · Canva: Präsentationen Verkauf/Produkt  
  Zweck/Aufbau: Titel mit Vollbild, drei Merkmale mit Kreisausschnitten, technische Daten (Tabelle), Modelle und Preise, Händler mit QR, Kontakt; diagonale Bildschnitte.  
  Stil/Farben: kräftig-sportlich; Schwarz, Signalorange #FF6B1A, Kaltgrau · Bild: KI: E-Bike vor Alpenpass, Detail Akku/Display ohne Schrift, Fahrer von hinten
- **O05 Generalversammlung Verein (7 Folien)** · `de/Präsentationen/GV-Praesentation-Verein.vte` · 16:9, 338,67 × 190,5 mm (wie Büro/Praesentation-16zu9-Strategie) · 7 S. · freundlich · Bitter + Cabin · Canva: Präsentationen; Wix: Gemeinschaft  
  Zweck/Aufbau: Skiclub (erfunden): Begrüssung, Traktanden, Jahresrückblick in Bildern (Raster), Jahresrechnung und Budget (Tabellen mit Formeln), Wahlen, Varia/Apéro.  
  Stil/Farben: vereinsnah-frisch; Waldgrün #1F5E46, Schneeweiss, Rot #C8102E als Akzent · Bild: KI: Skitour-Gruppe von hinten, Clubhütte im Schnee, Rennen mit Torstangen
- **O06 Portfolio Architektur (6 Folien)** · `de/Präsentationen/Portfolio-Architektur.vte` · 16:9, 338,67 × 190,5 mm (wie Büro/Praesentation-16zu9-Strategie) · 6 S. · minimalistisch · Manrope + Noto Serif · Canva: Präsentationen Portfolio; Wix: Design/Portfolio  
  Zweck/Aufbau: Grosse Bilder, viel Weissraum: Titel, Büro, drei Projekte (Bild + Kennzahlen + kurzer Text), Kontakt.  
  Stil/Farben: minimalistisch; Weiss, Betongrau #9A9A94, Schwarz · Bild: KI: Wohnhaus Holz/Beton, Innenraum Treppe, Schulhaus (Architekturfotografie, ohne Menschen)
- **O07 Fotoschau zum 70. Geburtstag (6 Folien)** · `de/Präsentationen/Fotoschau-Geburtstag.vte` · 16:9, 338,67 × 190,5 mm (wie Büro/Praesentation-16zu9-Strategie) · 6 S. · handgemacht · Homemade Apple + Crimson Pro · Canva: Präsentationen Foto/Slideshow  
  Zweck/Aufbau: Für den Bildschirm am Fest: Titel, Kindheit, Jugend, Familie, Reisen, Danke; Fotos als Sofortbilder mit Klebeband, handschriftliche Bildlegenden.  
  Stil/Farben: nostalgisch (Archiv-Look); Papierbeige, Sepia, verblasstes Blau · Bild: KI: Fotos im Stil der 1960er–2000er (erfundene Familie, Szenen, keine Porträts realer Personen)
- **O08 Schulungsunterlagen Workshop (7 Folien)** · `de/Präsentationen/Workshop-Schulung.vte` · 16:9, 338,67 × 190,5 mm (wie Büro/Praesentation-16zu9-Strategie) · 7 S. · freundlich · Poppins + Noticia Text · Canva: Präsentationen Workshop/Training  
  Zweck/Aufbau: Kurs «Sicher im Internet»: Titel, Agenda, Lernziele, drei Inhaltsfolien mit Nummern, Übung mit Kästchen, Zusammenfassung, Feedback-QR.  
  Stil/Farben: freundlich-modern; Koralle #F26B5B, Nachtblau #1D2B53, Creme · Bild: KI: Laptop und Tablet auf Holztisch, Vorhängeschloss-Symbolik (ohne Schrift)
- **O09 Nachhaltigkeitsbericht (6 Folien)** · `de/Präsentationen/Nachhaltigkeitsbericht.vte` · 16:9, 338,67 × 190,5 mm (wie Büro/Praesentation-16zu9-Strategie) · 6 S. · natürlich · Alegreya + Work Sans · Canva: Präsentationen Report; Wix: Nachhaltigkeitsgipfel  
  Zweck/Aufbau: Titel, Kennzahlen-Kacheln, CO₂-Entwicklung als gezeichnete Balken (Rechtecke, keine Diagramm-Objekte), Massnahmen, Ziele 2030, Kontakt. Zahlen in Work Sans (Alegreya hat Mediävalziffern).  
  Stil/Farben: natürlich, Papierstruktur; Moosgrün #4F6B3A, Kalkweiss, Lehm #C9A27E · Bild: KI: Solardach auf Bauernhaus, Blumenwiese, Holzbau
- **O10 Bildschirm-Aushang Café (3 Seiten)** · `de/Präsentationen/Bildschirm-Aushang-Cafe.vte` · 1920 × 1080 px (508 × 285,75 mm) · 3 S. · warm · Dancing Script + Josefin Sans · Vista: Menüersteller; Canva: TV-Menüs  
  Zweck/Aufbau: Digital Signage für den Fernseher im Café: Frühstück, Mittagsmenü, Kaffee & Kuchen; je Seite grosses Bild, Preise in Josefin Sans, Öffnungszeiten-Leiste.  
  Stil/Farben: warm; dunkles Holz #3B2A20, Creme #F3E9DC, Zimt #B4673E · Bild: KI: Gipfeli und Kaffee, Quiche mit Salat, Rüeblitorte
- **O11 Quizabend (8 Folien)** · `de/Präsentationen/Quizabend.vte` · 16:9, 338,67 × 190,5 mm (wie Büro/Praesentation-16zu9-Strategie) · 8 S. · kräftig · Bungee Inline + Rubik · Canva: Präsentationen Spiel/Quiz  
  Zweck/Aufbau: Titel, Regeln, fünf Fragen mit Antworten A–D in Kacheln, Auflösung, Rangliste (Tabelle). Allgemeinwissen ohne Wortspiele, gut übersetzbar.  
  Stil/Farben: Retro-Gameshow; Violett #4B1D8F, Gelb #FFD23F, Pink #FF4F8B, Rasterpunkte · Bild: keine KI-Bilder (Formen, Punkte)
- **O12 Konferenz-Keynote Technologie (6 Folien)** · `de/Präsentationen/Keynote-Technologie.vte` · 16:9, 338,67 × 190,5 mm (wie Büro/Praesentation-16zu9-Strategie) · 6 S. · dunkel · Oxanium + Inter · Canva: Präsentationen Keynote; Wix: Technologie  
  Zweck/Aufbau: Titel dunkel, Zitat gross, eine grosse Zahl, Bild mit Text, Zeitleiste, Danke/Kontakt. Wenig Text, starke Typo.  
  Stil/Farben: theatralisch-dunkel; Schwarz, Elektroblau-Verlauf #2E6BFF→#00D1FF · Bild: KI: Serverraum-Licht, Glasfaser-Lichtbahnen (abstrakt)

### Teil P – Social Media & Online (13 Vorlagen)

Display :82, MCP-Port 47953, Welle 1. Box `~/vorlagen-r5/P/`, Windows `C:\Users\isn-roland.INTERSOFT\Claude\tangenta-vorlagen-P\`, Liste `packaging/templates/vorlagen-P.json`.

- **P01 Instagram-Reel-Titelbilder Rezepte (3 Seiten)** · `de/Social-Media/Reel-Titelbilder-Rezepte.vte` · 1080 × 1920 px (285,75 × 508 mm) · 3 S. · frisch · Lobster + Quicksand · Vista: Instagram Reels / Reel Cover  
  Zweck/Aufbau: Serie von drei Reel-Titelbildern (Rezept 1–3): Vollbild-Food-Foto, Titel im sicheren Bereich (mittlere 1080 × 1350 px, im Raster sichtbar), Zeitangabe, Nummer. Hilfsrahmen der sicheren Zone auf eigener Ebene «Hilfslinien (nicht drucken)».  
  Stil/Farben: frisch; Tomatenrot #E4572E, Basilikumgrün #3F7D20, Creme · Bild: KI: Gemüse-Risotto, Zwetschgenwähe, Bircher-Müesli von oben
- **P02 Instagram-Highlight-Cover Boutique (6 Motive)** · `de/Social-Media/Highlight-Cover-Boutique.vte` · 1080 × 1920 px (285,75 × 508 mm) · 6 S. · minimalistisch · Cormorant Garamond + Jost · Vista: Instagram Highlight Cover  
  Zweck/Aufbau: Sechs Seiten, je ein selbst gezeichnetes Liniensymbol (Bügel, Herz, Paket, Fragezeichen, Stern, Ortsnadel) im Kreis mittig, darunter kurzes Wort (Neu, Lieblinge, Versand, Fragen, Sale, Laden). Symbole als Vektoren, nicht aus dem Register Elemente.  
  Stil/Farben: Boho-minimal; Sand #E8DCCB, Terrakotta #B86B4B, Olive #7A7F4E · Bild: keine Bilder
- **P03 Pinterest-Pin Anleitung (2 Seiten)** · `de/Social-Media/Pinterest-Pin-Anleitung.vte` · 1000 × 1500 px (264,58 × 396,88 mm) · 2 S. · handgemacht · Architects Daughter + Work Sans · Vista: Pinterest-Grafiken  
  Zweck/Aufbau: DIY «Kräutertöpfe bemalen»: Titelpin (Bild oben, grosser Titel, Schrittzahl) und Schritt-Pin mit vier nummerierten Bildern.  
  Stil/Farben: hell-handgemacht; Terrakotta, Salbei #9CAF88, Weiss · Bild: KI: bemalte Terrakottatöpfe mit Kräutern, vier Arbeitsschritte (Hände, Pinsel, ohne Gesichter)
- **P04 Facebook-Titelbild Veranstaltung** · `de/Social-Media/Facebook-Veranstaltung-Turnier.vte` · 1920 × 1005 px (508 × 265,91 mm) · 1 S. · kräftig · Chakra Petch + Barlow Semi Condensed · Vista: Facebook Event Cover  
  Zweck/Aufbau: Unihockey-Turnier (erfunden): Datum, Ort, Kategorien, Anmeldeschluss; Text in der Mitte (Ränder werden je nach Gerät beschnitten), diagonale Farbflächen.  
  Stil/Farben: sportlich-kräftig; Königsblau #1F3FBF, Gelb #FFD400, Weiss · Bild: KI: Unihockeystock und Ball auf Hallenboden, Bewegungsunschärfe
- **P05 YouTube-Kanalbild Musik** · `de/Social-Media/YouTube-Kanalbild-Musik.vte` · 2560 × 1440 px (677,33 × 381 mm) · 1 S. · dunkel · Gravitas One + Figtree · Vista: YouTube-Kanalgrafik  
  Zweck/Aufbau: Singer-Songwriter (erfunden): Kanalname und «Neue Songs jeden Freitag» im sicheren Bereich 1546 × 423 px; sicherer Bereich als Rahmen auf Ebene «Hilfslinien (nicht drucken)».  
  Stil/Farben: atmosphärisch-dunkel; Nachtviolett #2A1B3D, Bernstein #F2A541 · Bild: KI: Klavier auf leerer Bühne mit Lichtkegel
- **P06 YouTube-Vorschaubild Technik-Test (2 Varianten)** · `de/Social-Media/YouTube-Vorschaubild-Technik.vte` · 1280 × 720 px (338,67 × 190,5 mm) · 2 S. · kräftig · Bebas Neue + Archivo Black · Vista/Canva: YouTube Thumbnails  
  Zweck/Aufbau: Grosses Produktbild (Kopfhörer), Bewertung «9/10», kurze Zeile mit 2–3 Wörtern, Pfeil und Kreis; Variante 2 mit Vergleich «A gegen B».  
  Stil/Farben: kräftig; Gelb #FFE600, Schwarz, Rot #FF2E2E · Bild: KI: Kopfhörer und Ohrhörer freigestellt vor Verlauf
- **P07 Streaming-Bildschirme Start, Pause, Ende** · `de/Social-Media/Streaming-Bildschirme-Retro.vte` · 1920 × 1080 px (508 × 285,75 mm) · 3 S. · retro · Press Start 2P + VT323 · Vista: Twitch-Banner  
  Zweck/Aufbau: Drei Bildschirme für einen Spiele-Stream: «Gleich geht's los», «Kurze Pause», «Danke fürs Zuschauen»; Pixelrahmen, Rasterlinien wie alter Bildschirm, Platz für Kamerabild.  
  Stil/Farben: Retro-Computer (Codebreaking); Dunkelblau #0B1033, Neonpink #FF3DB7, Cyan #2DE2E6 · Bild: keine KI-Bilder (Pixelgrafik aus Rechtecken)
- **P08 LinkedIn-Karussell Ratgeber (5 Seiten)** · `de/Social-Media/LinkedIn-Karussell-Tipps.vte` · 1080 × 1350 px (285,75 × 357,19 mm) · 5 S. · editorial · Noto Serif + Manrope · Vista: LinkedIn Post  
  Zweck/Aufbau: «5 Tipps für überzeugende Offerten»: Titel, drei Tipps mit grosser Ziffer, Schluss mit Profil und Aufruf; Fortschrittsbalken unten.  
  Stil/Farben: editorial-minimal; Creme #F5F0E6, Tiefblau #1C2E4A, Koralle #EF6F5E · Bild: KI: Porträt einer erfundenen Beraterin (nur letzte Seite)
- **P09 Gewinnspiel-Beitrag (2 Seiten)** · `de/Social-Media/Gewinnspiel-Beitrag.vte` · 1080 × 1350 px (285,75 × 357,19 mm) · 2 S. · kräftig · Luckiest Guy + Cabin · Vista/Canva: Instagram Posts  
  Zweck/Aufbau: S. 1 Ankündigung mit Preis und drei Teilnahmeschritten, S. 2 «Gewinner»-Beitrag mit Platzhalter; Konfetti als Formen.  
  Stil/Farben: maximalistisch (Rebel by Design); Pink #FF4FA3, Orange #FF8A00, Violett · Bild: KI: Geschenkbox mit Geschenkpapier, freigestellt
- **P10 Stellenangebot-Beitrag Bäckerei (2 Seiten)** · `de/Social-Media/Stellenangebot-Beitrag-Baeckerei.vte` · 1080 × 1350 px (285,75 × 357,19 mm) · 2 S. · warm · Abril Fatface + Hind · Canva: Instagram Posts Stellenanzeige  
  Zweck/Aufbau: «Wir suchen dich»: S. 1 Blickfang mit Bild und Beruf, S. 2 Aufgaben, Angebot, Kontakt/QR.  
  Stil/Farben: warm-modern; Mehlweiss, Kruste #8B4A22, Senf #E1A325 · Bild: KI: Backstube mit Brotlaiben, Hände formen Teig
- **P11 Videokonferenz-Hintergrund (2 Varianten)** · `de/Social-Media/Videokonferenz-Hintergrund.vte` · 1920 × 1080 px (508 × 285,75 mm) · 2 S. · minimalistisch · Sansation · Vista: Zoom-Hintergrund  
  Zweck/Aufbau: Variante 1 Büro mit Pflanzen unscharf und Firmenzeichen oben rechts; Variante 2 ruhige Markenfläche mit Name und Funktion. Mitte frei (Person).  
  Stil/Farben: ruhig; Salbei, Holz, Weiss · Bild: KI: helles Büro mit Pflanzen, Unschärfe
- **P12 E-Mail-Newsletter Onlineshop** · `de/Social-Media/E-Mail-Newsletter-Onlineshop.vte` · 600 × 2400 px (158,75 × 635 mm) · 1 S. · elegant · Libre Caslon Text + Mulish · Vista: Newsletter/E-Mail-Header  
  Zweck/Aufbau: Teehaus (erfunden): Kopf mit Logo, Hero-Bild, Einleitung, vier Produktkacheln mit Preis, Rabattcode-Feld, Fusszeile mit Abmelde-Hinweis; 600 px breit wie übliche E-Mails.  
  Stil/Farben: elegant-hell; Salbei #A7B59E, Schwarz, Porzellanweiss · Bild: KI: Teekanne mit Tassen, vier Teedosen ohne Schrift
- **P13 Produktbilder für den Onlineshop (3 Seiten)** · `de/Social-Media/Produktbilder-Onlineshop.vte` · 2000 × 2000 px (529,17 × 529,17 mm) · 3 S. · clean · Encode Sans · Vista: Product Images/Marketplace  
  Zweck/Aufbau: Edelstahl-Trinkflasche: S. 1 Hauptbild freigestellt auf Weiss, S. 2 vier Vorteile mit gezeichneten Symbolen, S. 3 Masse und Inhalt als Skizze mit Masslinien.  
  Stil/Farben: clean; Weiss, Gletscherblau #6FA8DC, Anthrazit · Bild: KI: Trinkflasche freigestellt, Flasche im Rucksack am See

### Teil Q – Marke, Logos & Visitenkarten (12 Vorlagen)

Display :83, MCP-Port 47954, Welle 1. Box `~/vorlagen-r5/Q/`, Windows `C:\Users\isn-roland.INTERSOFT\Claude\tangenta-vorlagen-Q\`, Liste `packaging/templates/vorlagen-Q.json`.

- **Q01 Logo-Entwurf Bäckerei (Emblem)** · `de/Logos/Logo-Baeckerei-Emblem.vte` · A4 quer · 2 S. · retro · Zilla Slab + Allura · Vista: Logo Maker; Canva: Logos  
  Zweck/Aufbau: S. 1 Hauptlogo gross, darunter Farben (Hex, RGB, CMYK) und Schriften; S. 2 Varianten: negativ, einfarbig, Signet allein, Kleingrösse 16 mm, Schutzzone (Hilfslinien) und zwei Anwendungen als gezeichnete Mockups. Alles Vektor (Formen und Text), keine Pixelbilder. Rundes Emblem mit Ähre und Brezel, Gründungsjahr, Bogenschrift.  
  Stil/Farben: Vintage-Emblem; Mehlweiss, Brotbraun #7A4A2A, Weizengold #D9A441 · Bild: keine Bilder
- **Q02 Logo-Entwurf IT-Start-up (Wortmarke)** · `de/Logos/Logo-IT-Startup-Wortmarke.vte` · A4 quer · 2 S. · modern · Michroma + IBM Plex Mono · Vista: Logo Maker; Wix: Technologie  
  Zweck/Aufbau: S. 1 Hauptlogo gross, darunter Farben (Hex, RGB, CMYK) und Schriften; S. 2 Varianten: negativ, einfarbig, Signet allein, Kleingrösse 16 mm, Schutzzone (Hilfslinien) und zwei Anwendungen als gezeichnete Mockups. Alles Vektor (Formen und Text), keine Pixelbilder. Geometrisches Signet aus Kreis und Quadrat, gesperrte Wortmarke.  
  Stil/Farben: geometrisch-modern; Violett #5B3DF5, Cyan #18C8E8, Schwarz · Bild: keine Bilder
- **Q03 Logo-Entwurf Hofladen (handgemacht)** · `de/Logos/Logo-Hofladen.vte` · A4 quer · 2 S. · handgemacht · Basteleur + Cabin · Canva: Logos  
  Zweck/Aufbau: S. 1 Hauptlogo gross, darunter Farben (Hex, RGB, CMYK) und Schriften; S. 2 Varianten: negativ, einfarbig, Signet allein, Kleingrösse 16 mm, Schutzzone (Hilfslinien) und zwei Anwendungen als gezeichnete Mockups. Alles Vektor (Formen und Text), keine Pixelbilder. Linoldruck-Look: Hügel, Apfel, Kuhglocke, leicht unregelmässige Kanten.  
  Stil/Farben: handgemacht; Tannengrün #2F4F3A, Tomatenrot #C8412E, Kraftpapier #C9A877 · Bild: keine Bilder
- **Q04 Logo-Entwurf Kosmetikstudio (Monogramm)** · `de/Logos/Logo-Kosmetikstudio-Monogramm.vte` · A4 quer · 2 S. · elegant · Old Standard TT + Sacramento · Canva: Logos; Wix: Beauty  
  Zweck/Aufbau: S. 1 Hauptlogo gross, darunter Farben (Hex, RGB, CMYK) und Schriften; S. 2 Varianten: negativ, einfarbig, Signet allein, Kleingrösse 16 mm, Schutzzone (Hilfslinien) und zwei Anwendungen als gezeichnete Mockups. Alles Vektor (Formen und Text), keine Pixelbilder. Monogramm aus zwei Buchstaben im Bogen, feiner Blattzweig in Linienkunst.  
  Stil/Farben: elegant; Puder #EAD7D1, Taupe #8C7B70, Gold #B89B5E · Bild: keine Bilder
- **Q05 Logo-Entwurf Sportverein (Wappen)** · `de/Logos/Logo-Sportverein-Wappen.vte` · A4 quer · 2 S. · kräftig · Saira Stencil + Barlow Condensed · Vista: Logo Maker  
  Zweck/Aufbau: S. 1 Hauptlogo gross, darunter Farben (Hex, RGB, CMYK) und Schriften; S. 2 Varianten: negativ, einfarbig, Signet allein, Kleingrösse 16 mm, Schutzzone (Hilfslinien) und zwei Anwendungen als gezeichnete Mockups. Alles Vektor (Formen und Text), keine Pixelbilder. Schildform mit Diagonale, Initialen, Gründungsjahr; Varianten für Trikot und Stempel.  
  Stil/Farben: sportlich-kräftig; Königsblau #1D3E9E, Gelb #FFC20E, Weiss · Bild: keine Bilder
- **Q06 Logo-Entwurf Spielgruppe (verspielt)** · `de/Logos/Logo-Spielgruppe.vte` · A4 quer · 2 S. · verspielt · Sniglet + Quicksand · Canva: Logos  
  Zweck/Aufbau: S. 1 Hauptlogo gross, darunter Farben (Hex, RGB, CMYK) und Schriften; S. 2 Varianten: negativ, einfarbig, Signet allein, Kleingrösse 16 mm, Schutzzone (Hilfslinien) und zwei Anwendungen als gezeichnete Mockups. Alles Vektor (Formen und Text), keine Pixelbilder. Bausteine und Sonne in weichen Formen, Wortmarke rund.  
  Stil/Farben: verspielt; gedämpfte Primärfarben (Rot #E86A5B, Gelb #F4C04E, Blau #4A90C2) · Bild: keine Bilder
- **Q07 Markenhandbuch Kurzfassung (4 Seiten)** · `de/Logos/Markenhandbuch-Kurzfassung.vte` · A4 quer · 4 S. · modern · Overpass + Literata · Vista: Build a Brand; Canva: Brand Kit  
  Zweck/Aufbau: Segelschule (erfunden): Logo und Schutzzone, Farben mit Werten, Typografie mit Schriftmustern und Hierarchie, Anwendungen (Visitenkarte, Briefkopf, Social-Kachel als gezeichnete Mockups), Bildsprache mit 3 Fotos.  
  Stil/Farben: klar-maritim; Marine #14314F, Sand #E9DFC9, Signalrot #E5403A · Bild: KI: Segelboote auf See, Tauwerk, Steg
- **Q08 Visitenkarte Fotografie** · `de/Visitenkarten/Visitenkarte-Fotografie.vte` · 85×55 mm, Vorder- und Rückseite · 2 S. · editorial · Cardo + Karla · Canva/Vista: Visitenkarten; Wix: Fotografie  
  Zweck/Aufbau: Vorderseite randabfallendes Foto mit Namen klein unten, Rückseite Kontakt, Leistungen in einer Zeile, QR zum Portfolio. 3 mm Anschnitt.  
  Stil/Farben: minimal-editorial; Schwarz, Weiss, Warmgrau · Bild: KI: Landschaftsfoto im Morgennebel (Hochnebel über See)
- **Q09 Visitenkarte Anwaltskanzlei** · `de/Visitenkarten/Visitenkarte-Anwaltskanzlei.vte` · 85×55 mm, Vorder- und Rückseite · 2 S. · klassisch · Libre Caslon Text + Source Sans 3 · Canva/Vista: Visitenkarten; Wix: Unternehmensberatung  
  Zweck/Aufbau: Klassisch: Vorderseite Kanzleiname und Signet (Säule als Vektor), Rückseite Name, Titel, Fachgebiete, Kontakt; feine Goldlinie wie Heissfolienprägung.  
  Stil/Farben: klassisch; Dunkelgrün #183A2E, Gold #B39555, Elfenbein · Bild: keine Bilder
- **Q10 Visitenkarte Blumenladen (Hochformat)** · `de/Visitenkarten/Visitenkarte-Blumenladen-Hochformat.vte` · 55×85 mm hoch, Vorder- und Rückseite · 2 S. · verspielt · Parisienne + Josefin Sans · Canva/Vista: Visitenkarten  
  Zweck/Aufbau: Hochformat: Aquarellstrauss oben, Name in Schreibschrift, Rückseite Öffnungszeiten und Kontakt.  
  Stil/Farben: zart-verspielt; Rosé #EBC4C0, Eukalyptus #8AA79A, Weiss · Bild: KI: Aquarell-Blumenstrauss freigestellt auf Weiss
- **Q11 Visitenkarte Coaching (quadratisch)** · `de/Visitenkarten/Visitenkarte-Coaching-quadratisch.vte` · 65×65 mm, Vorder- und Rückseite · 2 S. · natürlich · Fraunces + Nunito · Canva/Vista: Visitenkarten; Wix: Gesundheit & Wellness  
  Zweck/Aufbau: Quadratisch: organische Kieselformen, Name und Leitsatz; Rückseite Angebote, Kontakt, QR für Terminbuchung.  
  Stil/Farben: ruhig-natürlich; Lehm #C7A486, Salbei #9BAE95, Sand · Bild: keine Bilder (Formen)
- **Q12 Kurzbrief mit Ankreuzfeldern** · `de/Büro/Kurzbrief-Ingenieurbuero.vte` · A5 quer · 1 S. · sachlich · Roboto · Vista: Briefköpfe  
  Zweck/Aufbau: Ingenieurbüro (erfunden): Absender, Empfängerfeld, Ankreuzfelder («zur Kenntnisnahme», «zur Unterschrift», «mit der Bitte um Rücksprache», «mit Dank zurück» …), Bemerkungslinien, Datum/Visum.  
  Stil/Farben: sachlich-modern; Stahlblau #2E5A87, Hellgrau · Bild: keine Bilder

### Teil R – Planer & Organisation (13 Vorlagen)

Display :84, MCP-Port 47955, Welle 1. Box `~/vorlagen-r5/R/`, Windows `C:\Users\isn-roland.INTERSOFT\Claude\tangenta-vorlagen-R\`, Liste `packaging/templates/vorlagen-R.json`.

- **R01 Schreibtischunterlage Wochenplaner** · `de/Kalender/Schreibtischunterlage-Wochenplaner.vte` · A3 quer · 1 S. · minimalistisch · Work Sans + Caveat · Canva: Planer/Wochenplaner; Vista: Terminplaner  
  Zweck/Aufbau: Undatiert: Mo–So als Spalten mit leerem Datumsfeld, Prioritäten (3), To-do mit Kästchen, Notizen im Punktraster, Wasser-Tracker (8 Gläser). Als Block-Blatt gedacht.  
  Stil/Farben: skandinavisch-minimal; Salbei #A3B8A0, Hellgrau, Schwarz · Bild: keine Bilder
- **R02 Tagesplaner A5 (2 Seiten)** · `de/Kalender/Tagesplaner-A5.vte` · A5 hoch · 2 S. · verspielt · Indie Flower + Quicksand · Canva: Planer  
  Zweck/Aufbau: S. 1 Tag: Datum leer, Stundenraster 6–22 Uhr, Top 3, Mahlzeiten, Stimmung (Kreise); S. 2 Abend: Dankbarkeit, Erledigt, Morgen.  
  Stil/Farben: pastell; Aquarellflecken Pfirsich #F6C6A8 und Flieder #CBB7E3 · Bild: KI: Aquarell-Flecken/Blätter freigestellt (ohne Motivtext)
- **R03 Monatsplaner undatiert** · `de/Kalender/Monatsplaner-undatiert.vte` · A4 quer · 1 S. · grafisch · Oswald + Karla · Canva: Planer  
  Zweck/Aufbau: 6 × 7 Raster mit leeren Datumsfeldern, Wochentagskürzel als Kopf, Monatsfeld zum Ausfüllen, Ziele und Notizen rechts.  
  Stil/Farben: grafisch-kräftig; Kopf in Tiefrot #B23A48, Raster Hellgrau · Bild: keine Bilder
- **R04 Tischkalender 2027 (13 Blätter)** · `de/Kalender/Tischkalender-2027.vte` · A5 quer (210 × 148 mm) · 13 S. · illustrativ · Literata + Hind · Vista: Kalender; Canva: Kalender  
  Zweck/Aufbau: Deckblatt + 12 Monate: Illustration oben, Monatsraster unten, oben 10 mm frei für Spiralbindung. Wochentage für 2027 richtig berechnen; Sonntage farbig, keine Feiertage (spart Nachbearbeitung je Sprache).  
  Stil/Farben: illustrativ; je Monat eine Saisonfarbe, Papierweiss · Bild: KI: 13 Aquarell-Illustrationen Jahreszeiten in der Schweiz (Schneeglöckchen, Kirschblüte, Heuernte, Herbstwald …), ohne Text
- **R05 Gewohnheiten-Tracker (Monat)** · `de/Haushalt/Gewohnheiten-Tracker.vte` · A4 hoch · 1 S. · minimalistisch · Martian Mono + Karla · Canva: Planer/Checklisten  
  Zweck/Aufbau: 31 Tage × 10 Gewohnheiten als Kästchenraster, Monatsfeld leer, Ziel des Monats, Rückblick.  
  Stil/Farben: minimal; Schwarz, Terrakotta #C1663F · Bild: keine Bilder
- **R06 Lernplaner für Prüfungen** · `de/Schule/Lernplaner-Pruefungen.vte` · A4 quer · 1 S. · modern · Rubik + Kalam · Canva: Planer/Stundenpläne  
  Zweck/Aufbau: Vier Wochen × Fächer, Prüfungsdaten, Lernzeit-Zähler (Kästchen à 25 Minuten), Notenziel, Belohnung.  
  Stil/Farben: frisch; Blau #3A6EA5, Limette #B7D63E, Weiss · Bild: keine Bilder
- **R07 Hochzeitsplaner Checkliste (2 Seiten)** · `de/Haushalt/Hochzeitsplaner-Checkliste.vte` · A4 hoch · 2 S. · elegant · Pinyon Script + Josefin Sans · Canva: Planer/Hochzeit  
  Zweck/Aufbau: S. 1 Zeitplan «12 Monate vorher» bis «am Tag» mit Kästchen; S. 2 Budget (Tabelle mit Formeln) und Kontakte der Dienstleister.  
  Stil/Farben: romantisch-elegant; Altrosa #D8A7A0, Eukalyptus #8FA89B, Gold · Bild: KI: Aquarell-Eukalyptuszweige freigestellt
- **R08 Leseliste und Lesetagebuch (2 Seiten)** · `de/Haushalt/Leseliste-Lesetagebuch.vte` · A5 hoch · 2 S. · handgemacht · IM Fell English + PT Sans · Canva: Planer/Tagebuch  
  Zweck/Aufbau: S. 1 Leseliste (Titel, Autor, Sterne), S. 2 Buchnotiz (Zitat, Gedanken, Bewertung). Zahlen in PT Sans.  
  Stil/Farben: gemütlich-bibliophil; Dunkelgrün #2D4739, Senf #C9A227, Papier · Bild: KI: Bücherstapel mit Tasse, Kupferstich-Stil
- **R09 Gartenplaner Beete und Aussaat** · `de/Haushalt/Gartenplaner-Aussaat.vte` · A3 quer · 1 S. · illustrativ · Rokkitt + Gochi Hand · Canva: Planer  
  Zweck/Aufbau: Beetplan im Karoraster, Aussaat- und Erntekalender (12 Monate × 12 Gemüse als Balken), Notizen, Fruchtfolge.  
  Stil/Farben: natürlich; Erdbraun #6B4F3A, Blattgrün #6A9A3A, Papier · Bild: KI: 12 kleine Gemüse-Aquarelle freigestellt (Karotte, Salat, Tomate …)
- **R10 Dienstplan Woche** · `de/Büro/Dienstplan-Woche.vte` · A4 quer · 1 S. · technisch · Titillium Web · Vista: Terminplaner  
  Zweck/Aufbau: Personen × Mo–So mit Schichtkürzeln, Farblegende (Früh/Spät/Nacht/Frei), Stunden je Person als Tabelle mit Formeln.  
  Stil/Farben: technisch-klar; Petrol, Orange, Violett als Schichtfarben · Bild: keine Bilder
- **R11 Reiseplaner mit Reiseroute (2 Seiten)** · `de/Haushalt/Reiseplaner-Reiseroute.vte` · A4 hoch · 2 S. · retro · Special Elite + Bitter · Canva: Planer/Reise  
  Zweck/Aufbau: S. 1 Übersicht: Reiseziel, Daten, Buchungen (Tabelle), Budget; S. 2 Tag für Tag (7 Tage), Notizen; gezeichnete Stempel und Briefmarken.  
  Stil/Farben: Retro-Reise; Ocker #D69E4A, Petrol #1E5F74, Papier · Bild: KI: Vintage-Koffer mit Karte und Kamera (ohne Schrift)
- **R12 Jahresziele mit Vision Board** · `de/Haushalt/Jahresziele-Vision-Board.vte` · A3 hoch · 1 S. · collage · Rock Salt + Archivo · Vista: Vision Boards  
  Zweck/Aufbau: Jahresmotto, Collage aus acht Bildfeldern mit Klebeband, Ziele in sechs Bereichen mit Kästchen, «[YYYY]» im Titel.  
  Stil/Farben: Collage (Disorganized Chic); Kraftpapier, Rosa, Senf · Bild: KI: acht Motive (Reise, Sport, Garten, Lernen, Familie, Ruhe …) ohne Personen im Vordergrund
- **R13 Familienplaner 2027 (Wandkalender)** · `de/Kalender/Familienplaner-2027.vte` · A3 hoch (297 × 420 mm) · 13 S. · fröhlich · Fredoka + Open Sans · Canva: Familienkalender  
  Zweck/Aufbau: Deckblatt + 12 Monate: Bild oben, darunter Tage als Zeilen (Wochentagskürzel + Datum) und fünf Personenspalten mit Namensfeld. Wochentage 2027 berechnen, Wochenenden getönt, keine Feiertage.  
  Stil/Farben: fröhlich-modern; je Saison eine Farbe (Frühling Grün, Sommer Gelb, Herbst Orange, Winter Blau) · Bild: KI: 13 Illustrationen Familienalltag (Personen klein, von hinten/seitlich)

### Teil S – Visualisieren & Wissen (12 Vorlagen)

Display :85, MCP-Port 47956, Welle 1. Box `~/vorlagen-r5/S/`, Windows `C:\Users\isn-roland.INTERSOFT\Claude\tangenta-vorlagen-S\`, Liste `packaging/templates/vorlagen-S.json`.

- **S01 Mindmap Quartierfest** · `de/Büro/Mindmap-Quartierfest.vte` · A3 quer · 1 S. · handgemacht · Gloria Hallelujah + Nunito · Vista: Mindmap/Konzept-Karten; Canva: Whiteboards  
  Zweck/Aufbau: Zentrum «Quartierfest», sechs Äste als organische Kurven (Pfade), je 3–4 Unteräste, zwei Haftnotizen; leicht ersetzbare Texte.  
  Stil/Farben: Marker-Look, bunt; sechs Astfarben auf Weiss · Bild: keine Bilder
- **S02 Zeitstrahl Firmengeschichte** · `de/Plakate/Zeitstrahl-Firmengeschichte.vte` · A3 quer · 1 S. · klassisch · Libre Baskerville + Barlow · Vista: Timelines  
  Zweck/Aufbau: 100 Jahre einer erfundenen Schreinerei: horizontale Achse 1927–2027, acht Stationen mit runden Fotos (Sepia → Farbe), Jahreszahlen gross.  
  Stil/Farben: editorial; Sepia, Holzbraun #8A5A3B, Creme · Bild: KI: 8 Bilder Werkstatt von historisch (sepia) bis heute
- **S03 Organigramm** · `de/Büro/Organigramm-Firma.vte` · A4 quer · 1 S. · sachlich · Public Sans · Canva: Whiteboards/Diagramme  
  Zweck/Aufbau: Geschäftsleitung → vier Abteilungen → Teams, Kästen mit Name/Funktion, Verbindungslinien rechtwinklig; Legende.  
  Stil/Farben: sachlich-modern; Blau-Abstufungen #1E3A8A→#BFDBFE · Bild: keine Bilder
- **S04 Storyboard Video (2 Seiten)** · `de/Büro/Storyboard-Video.vte` · A4 quer · 2 S. · skizzenhaft · Handlee + Source Code Pro · Vista: Storyboards  
  Zweck/Aufbau: Sechs 16:9-Felder je Seite mit Szene-Nr., Bildbeschreibung, Ton, Dauer; S. 1 ausgefüllt mit Bleistiftskizzen, S. 2 leer.  
  Stil/Farben: Skizzenbuch; Graphit, Papier, ein Akzent Blau · Bild: KI: sechs Bleistiftskizzen einer Werbefilm-Szene (Velo im Wald)
- **S05 SWOT-Analyse** · `de/Büro/SWOT-Analyse.vte` · A4 quer · 1 S. · kräftig · Exo 2 · Canva: Whiteboards/Dokumente  
  Zweck/Aufbau: Vier farbige Felder (Stärken, Schwächen, Chancen, Gefahren) mit Beispielpunkten für ein Velogeschäft, Fazit-Leiste.  
  Stil/Farben: grafisch-kräftig; Grün, Rot, Blau, Orange gedämpft · Bild: keine Bilder
- **S06 Projekt-Canvas** · `de/Büro/Projekt-Canvas.vte` · A3 quer · 1 S. · whiteboard · Reenie Beanie + Noto Sans · Canva: Whiteboards  
  Zweck/Aufbau: Neun Felder (Ziel, Zielgruppe, Nutzen, Ergebnis, Team, Ressourcen, Meilensteine, Risiken, Kosten) mit Haftnotiz-Platzhaltern; eigene Feldaufteilung.  
  Stil/Farben: Whiteboard; Weiss, Pastell-Haftnotizen · Bild: keine Bilder
- **S07 Ablauf in fünf Schritten (Prozess-Infografik)** · `de/Flyer/Prozess-Infografik-Badumbau.vte` · A4 hoch · 1 S. · illustrativ · Red Hat Display · Vista: Infografiken  
  Zweck/Aufbau: «So läuft Ihr Badumbau ab»: fünf nummerierte Stationen entlang einer geschwungenen Linie, selbst gezeichnete Symbole, Dauer je Schritt, Kontakt.  
  Stil/Farben: modern-illustrativ; Türkis #1AA39A, Koralle #F2705E, Hellgrau · Bild: KI: modernes Bad (Hero oben)
- **S08 Vergleichstabelle Gemüseabo** · `de/Flyer/Vergleichstabelle-Gemueseabo.vte` · A4 hoch · 1 S. · frisch · Lilita One + Mulish · Vista: Preisliste/Infografiken  
  Zweck/Aufbau: Drei Spalten (klein, mittel, gross) mit Preis, Inhalt, Häkchen (Vektor), «beliebt»-Marke, Bestellung/QR.  
  Stil/Farben: frisch; Grün #3E8E41, Gelb #F2C14E, Weiss · Bild: KI: Gemüsekorb von oben
- **S09 Projekt-Roadmap** · `de/Büro/Projekt-Roadmap.vte` · A3 quer · 1 S. · technisch · Rajdhani + Fira Sans · Vista: Timelines; Canva: Whiteboards  
  Zweck/Aufbau: Quartale Q1–Q4 [YYYY] als Spalten, drei Schwimmbahnen (Bau, IT, Kommunikation), Balken und Meilenstein-Rauten, Legende.  
  Stil/Farben: technisch-modern; Nachtblau, Orange, Hellgrau · Bild: keine Bilder
- **S10 Entscheidungsbaum «Welches Velo passt zu dir?»** · `de/Plakate/Entscheidungsbaum-Velo.vte` · A3 hoch · 1 S. · verspielt · Bangers + Rubik · Vista: Konzept-Karten/Infografiken  
  Zweck/Aufbau: Ja/Nein-Pfade mit Kästen und Pfeilen, sechs Ergebnisse mit kleinen Illustrationen.  
  Stil/Farben: Comic-flach; Orange #F47C20, Blau #2364AA, Creme · Bild: KI: sechs flache Velo-Illustrationen freigestellt
- **S11 Regieplan für einen Anlass** · `de/Büro/Regieplan-Anlass.vte` · A4 quer · 2 S. · sachlich · Ubuntu + Ubuntu Mono · Vista: Terminplaner  
  Zweck/Aufbau: S. 1 Tabelle Zeit, Programmpunkt, Ort, verantwortlich, Technik, Bemerkung; S. 2 Kontaktliste, Notfall, Material.  
  Stil/Farben: sachlich; dunkle Kopfzeile #263238, Zebra · Bild: keine Bilder
- **S12 Kanban-Tafel zum Ausdrucken (2 Seiten)** · `de/Büro/Kanban-Tafel.vte` · A3 quer · 2 S. · modern · Space Grotesk · Canva: Whiteboards  
  Zweck/Aufbau: S. 1 Tafel mit Spalten Ideen / Zu tun / In Arbeit / Erledigt; S. 2 24 Aufgabenkärtchen mit Schnittmarken in vier Farben.  
  Stil/Farben: modern-farbig; vier Kartenfarben auf Hellgrau · Bild: keine Bilder

### Teil T – Produkt, Verpackung & Etiketten (13 Vorlagen)

Display :86, MCP-Port 47957, Welle 2. Box `~/vorlagen-r5/T/`, Windows `C:\Users\isn-roland.INTERSOFT\Claude\tangenta-vorlagen-T\`, Liste `packaging/templates/vorlagen-T.json`.

- **T01 Kerzenetiketten rund** · `de/Etiketten/Kerzenetiketten-rund.vte` · A4 hoch (Bogen: 12 Etiketten Ø 63,5 mm) · 1 S. · minimalistisch · Josefin Sans + Sacramento · Canva: Etiketten/Sticker rund  
  Zweck/Aufbau: Zwölf runde Etiketten (vier Düfte × drei), Duftname, Brenndauer, Gewicht, kleines Signet.  
  Stil/Farben: Boho-minimal; Sand #E6D5BE, Schwarz, Rauchrosa · Bild: keine Bilder (Linienkunst)
- **T02 Seifenbanderolen** · `de/Etiketten/Seifenbanderolen.vte` · A4 hoch (Bogen: 5 Banderolen 190 × 50 mm) · 1 S. · handgemacht · Amatic SC + Cardo · Canva: Etiketten; Vista: Label  
  Zweck/Aufbau: Fünf Banderolen für Naturseife: Name, Kräuter, Inhaltsstoffe, Gewicht, Falzmarken.  
  Stil/Farben: botanisch; Olive #7B8B4E, Lavendel #9C8AC0, Papier · Bild: KI: Kräuter-Linienzeichnungen (Lavendel, Rosmarin, Ringelblume) freigestellt
- **T03 Ordnerrücken-Etiketten** · `de/Etiketten/Ordnerruecken-Etiketten.vte` · A4 hoch, 2 Seiten (3 breite Rückenschilder 61 × 285 mm, 5 schmale 38 × 285 mm) · 2 S. · sachlich · DINish Expanded + DINish · Canva: Etiketten Organisation  
  Zweck/Aufbau: Farbcode je Bereich (Finanzen, Personal, Verträge, Projekte), Jahr [YYYY], grosse Kürzel, Grifflochmarke.  
  Stil/Farben: sachlich-farbcodiert; vier gedämpfte Farben · Bild: keine Bilder
- **T04 Kaffeebeutel-Etiketten** · `de/Etiketten/Kaffeeetikett-Beutel.vte` · A4 hoch (Bogen: 2 Front 90 × 130 mm, 2 Rücken 90 × 60 mm) · 1 S. · kräftig · Alfa Slab One + Courier Prime · Canva: Etiketten Produkt  
  Zweck/Aufbau: Front: Herkunft, Röstgrad-Skala, Aromen als Kreisdiagramm aus Formen; Rücken: Zubereitung, Röstdatum-Feld, Gewicht.  
  Stil/Farben: kräftig-modern; Terrakotta #C2502E, Schwarz, Kraft · Bild: KI: Kaffeekirschen-Linienillustration
- **T05 Schokoladen-Banderolen** · `de/Etiketten/Schokoladen-Banderole.vte` · A4 quer (Bogen: 2 Banderolen 210 × 80 mm für Tafel 160 × 80 mm) · 1 S. · verträumt · Cinzel Decorative + Open Sans · Canva: Etiketten/Verpackung  
  Zweck/Aufbau: Zwei Sorten (Alpenkräuter, Haselnuss): Ornamentrahmen, Illustration, Sorte, Kakaoanteil, Zutaten auf der Rückseite der Banderole, Falzlinien.  
  Stil/Farben: verträumt-ornamental (Wonderstruck); Nachtblau #1C2541, Gold, Haselnussbraun · Bild: KI: Alpenkräuter und Haselnüsse im Stil alter Stiche
- **T06 Faltschachtel Geschenkbox** · `de/Etiketten/Faltschachtel-Geschenkbox.vte` · A4 hoch · 2 S. · verspielt · Unbounded · Canva: Verpackung; Vista: Print  
  Zweck/Aufbau: S. 1 Abwicklung Würfelschachtel 70 × 70 × 70 mm: Stanzkontur auf eigener Ebene «Stanzlinie (nicht drucken)» (Magenta), Rilllinien gestrichelt (dash 3), Klebelaschen, aussen Terrazzo-Muster, Anschnitt 3 mm; S. 2 Faltanleitung in vier Bildern.  
  Stil/Farben: verspielt-modern; Terrazzo in Rosé, Ocker, Petrol · Bild: keine Bilder (Muster aus Formen)
- **T07 Hang-Tags für Mode** · `de/Etiketten/Hang-Tags-Mode.vte` · A4 hoch (Bogen: 8 Anhänger 50 × 90 mm), Vorder- und Rückseite · 2 S. · elegant · Bodoni Moda + Manrope · Vista: Tag-Ersteller  
  Zweck/Aufbau: Vorderseite Marke gross, Rückseite Grösse, Material, Pflegesymbole (gezeichnet), Preisfeld; Lochmarke; Rückseite für beidseitigen Druck gespiegelt angeordnet.  
  Stil/Farben: minimal-luxuriös; Schwarz, Creme #F2EDE4 · Bild: keine Bilder
- **T08 Versandetiketten Onlineshop** · `de/Etiketten/Versandetiketten-Onlineshop.vte` · A4 hoch (Bogen: 4 Etiketten 105 × 148 mm) · 1 S. · kräftig · Bungee + Roboto · Canva: Versandetiketten/Rücksende-Adressetiketten  
  Zweck/Aufbau: Absender mit Logo, grosses Empfängerfeld mit Linien, «Vorsicht zerbrechlich»/«Hier oben»-Symbole (Vektor), Bestellnummer-Feld.  
  Stil/Farben: freundlich-kräftig; Kraft-Look, Schwarz, Signalgelb · Bild: keine Bilder
- **T09 Paketbeilage Dankeskarte** · `de/Karten/Paketbeilage-Dankeskarte.vte` · A6 quer, Vorder- und Rückseite · 2 S. · handgemacht · Shadows Into Light + Karla · Canva: Karten; Vista: Postkarten  
  Zweck/Aufbau: Kerzenmanufaktur (erfunden): «Danke für deine Bestellung», Rabattcode-Feld, QR für Bewertung, Pflegetipps.  
  Stil/Farben: warm-handgemacht; Sand, Rauchrosa, Schwarz · Bild: KI: brennende Kerze in Glas, warmes Licht
- **T10 Aufkleberbogen rund** · `de/Etiketten/Aufkleberbogen-rund.vte` · A4 hoch (Bogen: 24 Aufkleber Ø 40 mm) · 1 S. · retro · Righteous · Canva: Sticker rund  
  Zweck/Aufbau: Motive: Logo, «Handgemacht», «Danke», Herz, Stern, «Neu» in vier Farbstellungen; Text mittig mit Platz für längere Übersetzungen.  
  Stil/Farben: Retro-70er; Senf #E0A030, Orange #D9622B, Braun, Creme · Bild: keine Bilder
- **T11 Weinetiketten Weingut** · `de/Etiketten/Weinetikett-Weingut.vte` · A4 hoch (Bogen: 2 Front 90 × 120 mm, 2 Rücken 90 × 100 mm) · 1 S. · klassisch · TeX Gyre Pagella + Italianno · Canva: Etiketten Wein  
  Zweck/Aufbau: Chasselas aus einem erfundenen Weingut: Rebberg-Illustration im Kupferstich-Stil, Jahrgang [YYYY-1], Alkohol, Inhalt; Rückenetikett mit Beschreibung und Speiseempfehlung.  
  Stil/Farben: klassisch-elegant; Elfenbein, Weinrot #6D1A36, Gold · Bild: KI: Rebberg am See im Kupferstich-Stil
- **T12 Naturkosmetik-Etiketten** · `de/Etiketten/Naturkosmetik-Etiketten.vte` · A4 hoch (Bogen: 6 Tiegel Ø 50 mm, 4 Flaschen 40 × 90 mm) · 1 S. · minimalistisch · Comfortaa + Alex Brush · Canva: Etiketten Kosmetik; Vista: Beauty  
  Zweck/Aufbau: Produktname, Inhalt (ml/g), Hauttyp, Botanik-Linie, Charge-Feld.  
  Stil/Farben: pastell-minimal; Puder, Salbei, Grau · Bild: keine Bilder (Linienkunst)
- **T13 Käse-Etiketten Alpkäserei** · `de/Etiketten/Kaeseetikett-rund.vte` · A4 hoch (Bogen: 2 Laibetiketten Ø 100 mm, 6 Stücketiketten Ø 55 mm) · 1 S. · traditionell · Grenze Gotisch + Bitter · Canva: Etiketten Produkt  
  Zweck/Aufbau: Alpkäse: Alpname, Kuh-Illustration im Holzschnitt-Stil, Reifezeit, Milchsorte, Gewicht/Preis-Feld.  
  Stil/Farben: rustikal-traditionell; Rot #B22234, Creme, Schwarz · Bild: KI: Kuh vor Alphütte im Holzschnitt-Stil, schwarz-weiss

### Teil U – Werbetechnik, Grossformate & Dienstleister (12 Vorlagen)

Display :87, MCP-Port 47958, Welle 2. Box `~/vorlagen-r5/U/`, Windows `C:\Users\isn-roland.INTERSOFT\Claude\tangenta-vorlagen-U\`, Liste `packaging/templates/vorlagen-U.json`.

- **U01 Bauzaunbanner Sponsoren** · `de/Verein/Bauzaunbanner-Sponsoren.vte` · 340 × 173 cm quer, 3 mm Anschnitt · 1 S. · traditionell · Ultra + Barlow Condensed · Canva: Banner; Vista: Display Ads/Print  
  Zweck/Aufbau: Regionales Schwingfest (erfunden): Titel, Datum, Ort, zwölf Sponsorenfelder mit erfundenen Firmenlogos (Vektor), Ösenmarken auf Ebene «Ösen (nicht drucken)». Bilder für Grossformat ≥ 100 dpi.  
  Stil/Farben: kräftig-traditionell; Rot, Weiss, Tannengrün, Holz · Bild: KI: Sägemehlring mit Holzbänken vor Bergkulisse (ohne Personen im Vordergrund)
- **U02 Beachflag Velohändler** · `de/Plakate/Beachflag-Velohaendler.vte` · Segelform, Druckfläche 80 × 300 cm hoch · 1 S. · sportlich · Russo One · Vista: Flaggen-Generator; Canva Print: Banner  
  Zweck/Aufbau: «Testtage» mit Datum, Logo; Segelkontur als Pfad, Stangentunnel-Zone auf Ebene «Hilfslinien (nicht drucken)», Text in der sichtbaren Zone.  
  Stil/Farben: dynamisch; Neongelb #E6FF00, Schwarz · Bild: KI: Mountainbike-Rad Nahaufnahme, freigestellt
- **U03 Kundenstopper Blumenladen** · `de/Plakate/Kundenstopper-Blumenladen.vte` · A1 hoch (594 × 841 mm) · 1 S. · elegant · DM Serif Display + Figtree · Canva Print: Yard Signs; Wix: Gewerbe  
  Zweck/Aufbau: Saisonangebot, Öffnungszeiten, grosses Blumenbild, Hinweis «Lieferdienst»; einseitig, für beidseitige Ständer zweimal drucken.  
  Stil/Farben: elegant-natürlich; Rosé, Grün, Weiss · Bild: KI: Pfingstrosen-Strauss im Eimer vor Ladentür
- **U04 Türhänger Umzugsfirma** · `de/Flyer/Tuerhaenger-Umzugsfirma.vte` · 100 × 210 mm, Vorder- und Rückseite · 2 S. · kräftig · Archivo Black + Archivo · Canva Print: Türhänger  
  Zweck/Aufbau: «Umzug geplant? Wir packen mit an.»: Stanzloch Ø 32 mm mit Schlitz auf Ebene «Stanzlinie (nicht drucken)», Leistungen, Gutschein-Abschnitt, QR für Offerte.  
  Stil/Farben: kräftig-freundlich; Blau #1F4FD1, Orange #FF8C1A, Weiss · Bild: KI: Umzugskartons im hellen Treppenhaus
- **U05 Wobbler Bioladen** · `de/Etiketten/Wobbler-Bioladen.vte` · A4 hoch (4 Wobbler Ø 95 mm mit Lasche 20 × 40 mm) · 1 S. · handgemacht · Covered By Your Grace + Cabin · Vista: Promote a Sale  
  Zweck/Aufbau: «Neu», «Aus der Region», «Saison», «Aktion»; Stanzkontur auf eigener Ebene, Kreide-auf-Kraft-Optik.  
  Stil/Farben: handgemacht; Kraftpapier, Weiss, Grün · Bild: keine Bilder
- **U06 Glastürbeschriftung Barbershop** · `de/Plakate/Tuerbeschriftung-Barbershop.vte` · 600 × 900 mm (Folie) · 1 S. · retro · Sancreek + Barlow Semi Condensed · Wix: Stil & Mode/Beauty  
  Zweck/Aufbau: Logo, Öffnungszeiten, Telefon, Web; nur Flächen in einer Farbe (plotterfähig), dunkle Glasfläche auf Ebene «Glas (nicht drucken)».  
  Stil/Farben: Vintage-Schildermalerei; Creme auf Schwarzglas, Rot-Akzent · Bild: keine Bilder
- **U07 Messewand Solarenergie** · `de/Plakate/Messewand-Solarenergie.vte` · 300 × 225 cm (3 Paneele à 100 × 225 cm) · 1 S. · modern · Red Hat Display · Canva: Banner; Wix: Nachhaltigkeit  
  Zweck/Aufbau: Grosses Bild über alle Paneele, Kernbotschaft auf Augenhöhe, drei Vorteile, Kontakt/QR; Panelstösse als Hilfslinien, wichtige Inhalte nicht über Stösse.  
  Stil/Farben: sauber; Himmelblau #4AA3DF, Sonnengelb #FFC83D, Weiss · Bild: KI: Solardach auf Einfamilienhaus mit Alpenblick
- **U08 Weltformatplakat Kampagne** · `de/Plakate/Weltformatplakat-Kampagne.vte` · F4 Weltformat 895 × 1280 mm hoch · 1 S. · Swiss Style · TeX Gyre Heros · Canva/Vista: Posters  
  Zweck/Aufbau: Gemeinde-Kampagne «Sauberes Seeufer»: strenges Raster, grosse Grotesk, Bildausschnitt, Absender klein.  
  Stil/Farben: International Typographic Style; Rot, Schwarz, Weiss · Bild: KI: Seeufer mit Kieseln im Morgenlicht
- **U09 Flyer Fahrschule** · `de/Flyer/Flyer-Fahrschule.vte` · A5 hoch, Vorder- und Rückseite · 2 S. · dynamisch · Poppins · Vista: Flyer; Wix: Bildung  
  Zweck/Aufbau: Fahrstunden, Pakete, Verkehrskunde-Kurs, Preise, Fahrlehrer mit Foto, Anmeldung QR; Strassenlinien als Gestaltung.  
  Stil/Farben: dynamisch; Grün #23A455, Schwarz, Weiss · Bild: KI: Fahrschulauto auf Bergstrasse (ohne Schrift), Porträt erfundener Fahrlehrer
- **U10 Preisliste Fotografie** · `de/Flyer/Preisliste-Fotografie.vte` · A5 hoch, Vorder- und Rückseite · 2 S. · editorial · Gentium Plus + Sansation · Vista: Preisliste; Wix: Fotografie  
  Zweck/Aufbau: Pakete Porträt, Familie, Hochzeit, Business mit Preis und Leistung, Bildstreifen, Buchung/QR.  
  Stil/Farben: minimal-editorial; Schwarz, Weiss, Beige · Bild: KI: vier Beispielbilder (Paar im Gegenlicht von hinten, Familie am See von hinten, Bürohaus, Hände mit Ringen)
- **U11 Flyer Hundeschule** · `de/Flyer/Flyer-Hundeschule.vte` · A5 hoch, Vorder- und Rückseite · 2 S. · verspielt · Patua One + Noto Sans · Vista: Flyer  
  Zweck/Aufbau: Kurse (Welpen, Junghunde, Alltag), Kursplan-Tabelle, Trainerin, Pfotenspuren als Formen.  
  Stil/Farben: verspielt-natürlich; Waldgrün #2F5D50, Orange #F29E4C · Bild: KI: junger Hund auf Wiese apportiert
- **U12 Geschenkgutschein Kosmetikstudio** · `de/Gutscheine-und-Urkunden/Gutschein-Kosmetikstudio.vte` · DL quer (210 × 99 mm), Vorder- und Rückseite · 2 S. · elegant · Marck Script + Lato · Vista: Geschenkgutschein  
  Zweck/Aufbau: Vorderseite Bild + «Gutschein», Rückseite Wert/Behandlung, Nr., gültig bis [YYYY+1], Unterschrift.  
  Stil/Farben: elegant-wellness; Champagner, Taupe, Weiss · Bild: KI: Wellness-Stillleben (Handtuch, Steine, Orchidee)

### Teil V – Feste, Familie & Anlässe (13 Vorlagen)

Display :88, MCP-Port 47959, Welle 2. Box `~/vorlagen-r5/V/`, Windows `C:\Users\isn-roland.INTERSOFT\Claude\tangenta-vorlagen-V\`, Liste `packaging/templates/vorlagen-V.json`.

- **V01 Einladung zur Taufe** · `de/Einladungen/Einladung-Taufe.vte` · A6 hoch, Vorder- und Rückseite · 2 S. · zart · Alex Brush + Montserrat · Canva/Vista: Einladungen  
  Zweck/Aufbau: Vorderseite Name in Schreibschrift, Aquarellzweige; Rückseite Gottesdienst, Apéro, Antwort bis.  
  Stil/Farben: zart; Salbei, Gold, Weiss · Bild: KI: Aquarell-Olivenzweige freigestellt
- **V02 Einladung zur Konfirmation** · `de/Einladungen/Einladung-Konfirmation.vte` · A5 hoch · 1 S. · modern · Lora + Outfit · Canva: Einladungen  
  Zweck/Aufbau: Modern-jugendlich: Bergweg im Licht, Name, Datum, Kirche, Fest danach, Antwort.  
  Stil/Farben: modern; Petrol #1D5C63, Kupfer #B87333 · Bild: KI: Bergweg mit Sonnenstrahlen (ohne Personen)
- **V03 Einladung Junggesellenabschied** · `de/Einladungen/Einladung-Junggesellenabschied.vte` · A6 hoch, Vorder- und Rückseite · 2 S. · frech · Monoton + Outfit · Canva: Einladungen  
  Zweck/Aufbau: Programm, Treffpunkt, Dresscode, Kostenbeitrag, Geheimhaltung; Neonrahmen.  
  Stil/Farben: 80er-Neon; Pink #FF2E88, Türkis #00E0D0, Nachtblau · Bild: KI: Neon-Discokugel (ohne Schrift)
- **V04 Hochzeit: Willkommensschild und Sitzplan** · `de/Plakate/Hochzeit-Willkommen-Sitzplan.vte` · A2 hoch (420 × 594 mm) · 2 S. · elegant · Libre Baskerville + Great Vibes · Vista: Hochzeitseinladungen/Poster  
  Zweck/Aufbau: S. 1 «Willkommen zur Hochzeit von …» mit Datum; S. 2 Sitzplan zehn Tische à acht Namen, Tischnamen statt Zahlen möglich.  
  Stil/Farben: elegant-floral; Eukalyptus, Weiss, Gold · Bild: KI: Aquarell-Eukalyptus-Bogen freigestellt
- **V05 Einladung Babyparty** · `de/Einladungen/Einladung-Babyparty.vte` · A6 hoch, Vorder- und Rückseite · 2 S. · verspielt · Henny Penny + Nunito · Canva: Einladungen  
  Zweck/Aufbau: Mobile aus Wolken und Sternen (Formen), Datum, Ort, Wunschliste/QR.  
  Stil/Farben: pastell; Hellblau, Mint, Vanille · Bild: keine Bilder
- **V06 Festbons und Getränkebons** · `de/Gutscheine-und-Urkunden/Festbons-Getraenkebons.vte` · A4 hoch (Bogen: 40 Bons 52,5 × 29,7 mm) · 1 S. · kräftig · League Gothic + Barlow · Vista: Coupons/Tickets  
  Zweck/Aufbau: Vier Sorten (Getränk, Essen, Kaffee/Kuchen, 5 CHF) in vier Farben, Festname, Nummernfeld, Schnittmarken.  
  Stil/Farben: kräftig; vier Signalfarben auf Weiss · Bild: keine Bilder
- **V07 Gutscheinheft zum Verschenken** · `de/Gutscheine-und-Urkunden/Gutscheinheft-Geschenk.vte` · A4 hoch (Bogen: 8 Gutscheine 99 × 70 mm zum Ausschneiden und Heften) · 2 S. · verspielt · Courgette + Ubuntu · Vista: Coupons; Canva: Gutscheine  
  Zweck/Aufbau: S. 1 Deckblatt und acht Gutscheine (Frühstück ans Bett, Kinoabend, Wanderung …), S. 2 Rückseiten und leere Gutscheine zum Selberschreiben.  
  Stil/Farben: verspielt-warm; Korallenrot, Senf, Türkis · Bild: keine Bilder (Formen)
- **V08 Einladung Klassentreffen** · `de/Einladungen/Einladung-Klassentreffen.vte` · A5 hoch · 1 S. · nostalgisch · Playwrite DE LA + Courier Prime · Canva: Einladungen  
  Zweck/Aufbau: Karopapier, Klebeband, leere Sofortbildrahmen, «20 Jahre danach», Programm, Anmeldetalon.  
  Stil/Farben: Archiv-Look; Schulheftblau, Rotstift, Papier · Bild: KI: altes Schulzimmer mit Holzbänken (ohne Personen)
- **V09 Einladung Goldene Hochzeit** · `de/Einladungen/Einladung-Goldene-Hochzeit.vte` · A6 hoch, Vorder- und Rückseite · 2 S. · klassisch · Cinzel + Crimson Pro · Vista: Einladungen  
  Zweck/Aufbau: Grosse «50» mit Gold-Verlauf, Bildfelder damals/heute, Programm, Antwort.  
  Stil/Farben: klassisch-festlich; Gold, Elfenbein, Dunkelgrün · Bild: KI: Hochzeitsfoto-Stil der 1970er (erfundenes Paar, von hinten), heutiges Bild Hände mit Ringen
- **V10 Einladung Diplomfeier** · `de/Einladungen/Einladung-Diplomfeier.vte` · A6 quer, Vorder- und Rückseite · 2 S. · festlich · Bodoni Moda + Public Sans · Canva: Einladungen  
  Zweck/Aufbau: Abschlussfeier: Doktorhut-Konfetti (Formen), Name, Abschluss, Datum, Ort, Antwort.  
  Stil/Farben: festlich; Navy #13294B, Gold, Weiss · Bild: keine Bilder
- **V11 Meilensteinkarten Baby (12 Karten)** · `de/Karten/Meilensteinkarten-Baby.vte` · A4 hoch, 2 Seiten (12 Karten 100 × 95 mm) · 2 S. · zart · Sacramento + Nunito · Canva: Karten  
  Zweck/Aufbau: «1 Monat» bis «12 Monate» mit Tieraquarell, Schnittmarken; Text kurz, gut übersetzbar.  
  Stil/Farben: pastell; Mint, Pfirsich, Hellblau · Bild: KI: 12 kleine Tieraquarelle (Fuchs, Bär, Hase …) freigestellt
- **V12 Familienstammbaum** · `de/Plakate/Familienstammbaum.vte` · A3 hoch · 1 S. · botanisch · Spectral + Herr Von Muellerhoff · Canva: Poster  
  Zweck/Aufbau: Baum-Illustration, 15 Namensfelder über vier Generationen mit Lebensdaten.  
  Stil/Farben: klassisch-botanisch; Grün, Beige, Braun · Bild: KI: Aquarellbaum mit leeren Ästen, freigestellt
- **V13 Fotostreifen für die Fotobox (2 Varianten)** · `de/Karten/Fotostreifen-Fotobox.vte` · 4 × 6 Zoll (101,6 × 152,4 mm), 2 Streifen je Seite · 2 S. · festlich · Yellowtail + Outfit · Canva: Fotostreifen  
  Zweck/Aufbau: Je drei Fotofelder pro Streifen und Fusszeile mit Namen und Datum; Variante Hochzeit (elegant) und Geburtstag (bunt).  
  Stil/Farben: Hochzeit Weiss/Gold, Geburtstag bunt · Bild: Platzhalterfotos KI (Party-Requisiten, keine Gesichter)

### Teil W – Gastronomie & Genuss (12 Vorlagen)

Display :89, MCP-Port 47960, Welle 2. Box `~/vorlagen-r5/W/`, Windows `C:\Users\isn-roland.INTERSOFT\Claude\tangenta-vorlagen-W\`, Liste `packaging/templates/vorlagen-W.json`.

- **W01 Cocktailkarte Bar** · `de/Speisekarten/Cocktailkarte-Bar.vte` · A5 hoch · 2 S. · Art déco · Fascinate + Jost · Vista: Menüersteller  
  Zweck/Aufbau: Signature-Cocktails, Klassiker, Alkoholfrei, Preise; Fächer-Ornamente als Vektoren.  
  Stil/Farben: Art déco; Schwarz, Messing-Gold, Smaragd · Bild: KI: zwei Cocktails im Gegenlicht
- **W02 Glacekarte Gelateria** · `de/Speisekarten/Glacekarte-Gelateria.vte` · A4 hoch · 1 S. · verspielt · Pacifico + Varela Round · Vista: Menüersteller  
  Zweck/Aufbau: Sorten als gezeichnete Kugeln, Becher und Coupes mit Preis, Waffel-Muster.  
  Stil/Farben: Retro-50er pastell; Pistazie, Erdbeere, Vanille · Bild: KI: Coupe mit Rahm und Waffel
- **W03 Kinderspeisekarte zum Ausmalen** · `de/Speisekarten/Kinderkarte-Ausmalen.vte` · A4 hoch · 2 S. · verspielt · Chewy + Atkinson Hyperlegible · Canva: Menüs  
  Zweck/Aufbau: S. 1 Menü mit Ausmalbildern, S. 2 Rätsel (Labyrinth, Punkte verbinden).  
  Stil/Farben: Linienkunst schwarz, wenige Farbtupfer · Bild: KI: Ausmal-Linienzeichnungen (Pizza-Koch-Bär, Gemüse), dicke Linien
- **W04 Plakat Fondue- und Raclette-Abend** · `de/Plakate/Plakat-Fondue-Raclette.vte` · A3 hoch · 1 S. · rustikal · Fredericka the Great + Zilla Slab · Vista: Restaurants/Poster  
  Zweck/Aufbau: Chalet-Abend: Caquelon-Bild, Daten (Wochentage ohne Jahr), Preis, Reservierung; Karomuster.  
  Stil/Farben: rustikal-gemütlich; Rot-Weiss-Karo, Holz, Käsegelb · Bild: KI: Fondue-Caquelon mit Brotwürfeln auf Holztisch
- **W05 Restaurant-Gutschein** · `de/Gutscheine-und-Urkunden/Gutschein-Restaurant.vte` · DL quer (210 × 99 mm), Vorder- und Rückseite · 2 S. · elegant · Petit Formal Script + Lato · Vista: Geschenkgutschein  
  Zweck/Aufbau: Vorderseite Bild + «Gutschein», Rückseite Wert, für, von, Nr., gültig bis [YYYY+1], Reservierungshinweis.  
  Stil/Farben: elegant; Bordeaux, Creme, Gold · Bild: KI: gedeckter Tisch im Kerzenlicht
- **W06 Apéro- und Catering-Angebot (4 Seiten)** · `de/Broschüren/Catering-Apero-Angebot.vte` · A5 hoch · 4 S. · modern · Newsreader + Encode Sans · Wix: Restaurants  
  Zweck/Aufbau: Apéro-Pakete mit Stückpreis, Platten, Getränke, Bedingungen, Bestellformular.  
  Stil/Farben: hell-modern; Weiss, Olive, Schwarz · Bild: KI: Apéroplatten, Canapés, Weissweinglas
- **W07 Tortenkatalog Konditorei** · `de/Broschüren/Tortenkatalog-Konditorei.vte` · A4 hoch · 2 S. · elegant · Allura + Lato · Vista: Brochure  
  Zweck/Aufbau: Sechs Torten mit Foto, Grössen (Ø 18/22/26 cm, Personen), Preise, Bestellschein auf S. 2.  
  Stil/Farben: Patisserie; Rosé, Schokobraun, Weiss · Bild: KI: sechs Torten (Schwarzwälder, Zuger Kirsch-Art, Erdbeer …) freigestellt
- **W08 Weindegustation: Einladung und Notizblatt** · `de/Einladungen/Weindegustation-Notizblatt.vte` · A5 hoch · 2 S. · klassisch · Noto Serif + Noto Sans · Canva: Einladungen  
  Zweck/Aufbau: S. 1 Einladung zur Degustation, S. 2 Notizblatt (Tabelle Wein, Farbe, Nase, Gaumen, Punkte).  
  Stil/Farben: klassisch; Weinrot, Creme · Bild: KI: Weingläser im Keller
- **W09 Hofladen-Preistafel** · `de/Plakate/Hofladen-Preistafel.vte` · A3 hoch · 1 S. · handgemacht · Kalam + Bebas Neue · Vista: Preisliste  
  Zweck/Aufbau: Selbstbedienung: Produkte mit Preis (Tafel-Look), «bitte Geld in die Kasse», Zahlung per QR, Öffnungszeiten.  
  Stil/Farben: Kreidetafel; Schwarzgrün, Kreideweiss · Bild: KI: Eier, Äpfel, Konfitüre im Holzregal
- **W10 Degustationsmenü Gourmet** · `de/Speisekarten/Degustationsmenue-Gourmet.vte` · DL hoch (99 × 210 mm), Vorder- und Rückseite · 2 S. · minimalistisch · Poiret One + Spectral · Vista: Menüersteller  
  Zweck/Aufbau: Sieben Gänge mit viel Weissraum, Weinbegleitung, Preis; Goldlinie.  
  Stil/Farben: luxuriös-minimal; Off-White, Schwarz, Gold · Bild: keine Bilder
- **W11 Gäste-Feedbackkarte mit QR** · `de/Karten/Gaeste-Feedbackkarte.vte` · A6 quer, Vorder- und Rückseite · 2 S. · freundlich · Domine + Lexend · Canva: Karten  
  Zweck/Aufbau: Sterne zum Ankreuzen (Essen, Service, Ambiente), Kommentar, QR «online bewerten».  
  Stil/Farben: freundlich; Olive, Senf, Weiss · Bild: keine Bilder
- **W12 Tischaufsteller Aktion und WLAN** · `de/Speisekarten/Tischaufsteller-Zeltkarte.vte` · A4 hoch (2 Zeltkarten, offen je 105 × 296 mm, gefalzt 105 × 148 mm) · 1 S. · grafisch · Encode Sans · Canva Print: Tischaufsteller  
  Zweck/Aufbau: Seite 1 Tagesaktion mit Bild, Seite 2 WLAN-Zugang mit QR (WLAN-Code); Falzlinie.  
  Stil/Farben: grafisch-modern; Petrol, Gelb · Bild: KI: Hausburger auf Brett

### Teil X – Schule, Kinder & Lernen (13 Vorlagen)

Display :80, MCP-Port 47961, Welle 2 – erst starten, wenn Teil N fertig ist (gleiches Display :80). Box `~/vorlagen-r5/X/`, Windows `C:\Users\isn-roland.INTERSOFT\Claude\tangenta-vorlagen-X\`, Liste `packaging/templates/vorlagen-X.json`.

- **X01 Klassenregeln-Poster** · `de/Schule/Klassenregeln-Poster.vte` · A3 hoch · 1 S. · illustrativ · Atkinson Hyperlegible + Lilita One · Canva: Arbeitsblätter/Klassenzimmer  
  Zweck/Aufbau: Acht Regeln mit kleinen Illustrationen, Farbbänder, Platz für längere Übersetzungen.  
  Stil/Farben: bunt-ruhig; sechs gedämpfte Farben · Bild: KI Kinderbuch-Illustrationen (Kinder klein, von hinten)
- **X02 Ämtliplan Klasse (2 Seiten)** · `de/Schule/Aemtliplan-Klasse.vte` · A3 quer · 2 S. · geordnet-bunt · Comfortaa + Patrick Hand · Canva: Klassenzimmer  
  Zweck/Aufbau: S. 1 zwölf Ämtli mit gezeichneten Symbolen und Feld für Namenskärtchen, S. 2 Namenskärtchen zum Ausschneiden.  
  Stil/Farben: bunt-geordnet; Pastell · Bild: keine Bilder
- **X03 Rechenblatt Zahlenraum 20 (mit Lösungen)** · `de/Schule/Rechenblatt-Zahlenraum-20.vte` · A4 hoch · 2 S. · freundlich · Lexend + Sniglet · Canva: Arbeitsblätter  
  Zweck/Aufbau: Plus/Minus in Kästchen, Rechenmauer, Zahlenhaus, Eichhörnchen-Illustration; S. 2 Lösungen.  
  Stil/Farben: freundlich-klar; Orange, Blau · Bild: KI: Eichhörnchen mit Nüssen freigestellt
- **X04 Lernposter Planeten** · `de/Schule/Lernposter-Planeten.vte` · A3 quer · 1 S. · verträumt · Audiowide + Ubuntu · Canva: Bildung/Poster  
  Zweck/Aufbau: Acht Planeten mit Grösse/Entfernung, Sonne angeschnitten, Kurzinfos.  
  Stil/Farben: Weltall; Nachtblau, Sterne · Bild: KI: acht Planeten-Illustrationen freigestellt
- **X05 Malvorlagen Bauernhof (4 Seiten)** · `de/Schule/Malvorlagen-Bauernhof.vte` · A4 hoch · 4 S. · Linienkunst · Sniglet · Canva: Arbeitsblätter  
  Zweck/Aufbau: Vier Ausmalbilder mit dicken Linien, kleiner Titel unten.  
  Stil/Farben: schwarz-weiss · Bild: KI: Linienzeichnungen Kuh, Traktor, Hühner, Scheune
- **X06 Rätselblatt Labyrinth und Punkte verbinden** · `de/Schule/Raetselblatt-Labyrinth.vte` · A4 hoch · 2 S. · verspielt · Titan One + Lexend · Canva: Arbeitsblätter  
  Zweck/Aufbau: Labyrinth als Vektor erzeugt, Punkte verbinden 1–30, Schattenbilder zuordnen; S. 2 Lösungen.  
  Stil/Farben: verspielt; Türkis, Gelb · Bild: keine Bilder (Vektor)
- **X07 Namensschilder fürs Schulzimmer** · `de/Schule/Namensschilder-Schulzimmer.vte` · A4 hoch, 2 Seiten (Pult-Zeltkarten, 8 Garderobenschilder 90 × 50 mm) · 2 S. · verspielt · Playwrite DE Grund + Fredoka · Vista: Namensschild  
  Zweck/Aufbau: Pultschilder zum Falten, Garderoben- und Fachschilder mit Tiermotiven.  
  Stil/Farben: pastell · Bild: KI: 8 Tier-Aquarelle
- **X08 Plakat Projektwoche Zirkus** · `de/Plakate/Plakat-Projektwoche-Zirkus.vte` · A3 hoch · 1 S. · retro · Bungee Shade + Barlow · Canva: Poster  
  Zweck/Aufbau: Abschlussvorstellung, Daten, Ort, Kollekte; Zirkuszelt-Streifen, Sterne.  
  Stil/Farben: Zirkus-Retro; Rot, Gelb, Blau · Bild: KI: Zirkuszelt am Abend mit Lichterketten
- **X09 Forscherblatt Naturbeobachtung** · `de/Schule/Forscherblatt-Natur.vte` · A4 hoch · 1 S. · naturkundlich · Patrick Hand + Zilla Slab · Canva: Arbeitsblätter  
  Zweck/Aufbau: Zeichnungsfeld, Datum, Wetter ankreuzen, Messwerte-Tabelle, «Das habe ich herausgefunden».  
  Stil/Farben: Naturkunde-Heft; Kraft, Grün · Bild: KI: Lupe mit Blatt und Käfer
- **X10 Leiterspiel Bergwelt (Spielplan und Regeln)** · `de/Schule/Leiterspiel-Bergwelt.vte` · A3 quer · 2 S. · illustrativ · Lilita One + Signika · Canva: Spiele/Bildung  
  Zweck/Aufbau: Spielplan 10 × 10 Felder, Seilbahnen als Leitern, Rutschbahnen als Schlangen; S. 2 Regeln und Spielfiguren zum Ausschneiden.  
  Stil/Farben: illustrativ-bunt · Bild: KI: Berglandschaft-Hintergrund flach, Seilbahn-Illustrationen
- **X11 Nachhilfe-Aushang mit Abreisszetteln** · `de/Flyer/Nachhilfe-Abreisszettel.vte` · A4 hoch · 1 S. · handschriftlich · Nothing You Could Do + Poppins · Vista: Flyer  
  Zweck/Aufbau: Fächer, Preis pro Lektion, Erfahrung; zehn Abreisszettel (90° gedreht).  
  Stil/Farben: Karo-Notizbuch; Kuliblau · Bild: keine Bilder
- **X12 Steckbrief «Das bin ich»** · `de/Schule/Steckbrief-Das-bin-ich.vte` · A4 hoch · 1 S. · verspielt · Luckiest Guy + Varela Round · Canva: Arbeitsblätter  
  Zweck/Aufbau: Feld für Foto oder Zeichnung, Name, Alter, Lieblings… (Farbe, Essen, Tier, Fach), Hand-Umriss.  
  Stil/Farben: bunt; Kritzel-Rahmen · Bild: keine Bilder
- **X13 Flyer Musikschule** · `de/Flyer/Flyer-Musikschule.vte` · A5 hoch, Vorder- und Rückseite · 2 S. · modern · Fira Sans + Abril Fatface · Wix: Musik/Bildung  
  Zweck/Aufbau: Instrumente (Foto-Kacheln), Kursangebot, Schnupperlektion, Anmeldung QR; Notenlinien-Wellen.  
  Stil/Farben: modern-musikalisch; Tiefblau, Koralle · Bild: KI: Geige, Gitarre, Klavier, Schlagzeug (ohne Personen)

### Teil Y – Editorial, Kunstdrucke & Erinnerungen (12 Vorlagen)

Display :81, MCP-Port 47962, Welle 2 – erst starten, wenn Teil O fertig ist (gleiches Display :81). Box `~/vorlagen-r5/Y/`, Windows `C:\Users\isn-roland.INTERSOFT\Claude\tangenta-vorlagen-Y\`, Liste `packaging/templates/vorlagen-Y.json`.

- **Y01 Magazin-Titelseite** · `de/Broschüren/Magazin-Titelseite.vte` · A4 hoch · 1 S. · editorial · Six Caps + Public Sans · Canva: Magazin-Cover  
  Zweck/Aufbau: Lifestyle-Magazin (erfunden): Kopf gross, Titelbild, fünf Coverzeilen, Ausgabe/Preis, Strichcode-Feld (Muster).  
  Stil/Farben: editorial-modern; Schwarz, Weiss, Saisonfarbe Rostrot · Bild: KI: Herbstwald mit Person von hinten in Mantel
- **Y02 Magazin-Reportage (Doppelseite)** · `de/Broschüren/Magazin-Reportage-Doppelseite.vte` · 2 × A4 hoch als Doppelseite · 2 S. · editorial · Merriweather + Fira Sans · Canva: Magazine  
  Zweck/Aufbau: «Ein Sommer auf der Alp»: grosses Bild über den Bund, Initial, drei Spalten, Zitat, Bildlegenden.  
  Stil/Farben: editorial-klassisch; Weiss, Schwarz, Alpgrün · Bild: KI: Alpkäserei mit Kessel, Kühe auf Weide
- **Y03 Mini-Zine zum Falten (8 Seiten aus A4)** · `de/Broschüren/Mini-Zine-Faltheft.vte` · A4 quer · 2 S. · Zine · Space Mono + Anton · Canva: Booklet/Zine  
  Zweck/Aufbau: S. 1 Druckbogen mit acht Seiten (obere Reihe 180° gedreht), Schnittlinie; S. 2 Faltanleitung. Thema Velotouren.  
  Stil/Farben: Risograph-Look; Rosa #FF5C8A und Blau #2B59C3 überdruckt · Bild: KI: körnige Velo-Illustrationen
- **Y04 Taschenbuch-Umschlag mit Rücken** · `de/Broschüren/Taschenbuch-Umschlag.vte` · 265 × 190 mm (125 + 15 Rücken + 125), 3 mm Anschnitt · 1 S. · illustrativ · Playfair Display + PT Sans · Canva: Buchumschläge  
  Zweck/Aufbau: Roman «Sommer am See» (erfunden): Rückseite Klappentext und ISBN-Feld, Rücken mit Titel quer, Vorderseite Illustration; Zahlen (ISBN, Preis) in PT Sans, Playfair hat Mediävalziffern; Falz-/Rückenlinien auf Ebene «Hilfslinien (nicht drucken)».  
  Stil/Farben: flächig-illustrativ; Seeblau, Sonnengelb, Rosa · Bild: KI: flache Illustration Seeufer mit Boot
- **Y05 Jubiläumszeitung zum Geburtstag** · `de/Karten/Jubilaeumszeitung.vte` · A3 hoch · 2 S. · nostalgisch · UnifrakturMaguntia + PT Serif · Canva: Zeitung  
  Zweck/Aufbau: Zeitungsoptik: Kopf in Fraktur, Schlagzeilen über den Jubilar (erfunden), Spalten, «Damals»-Fotos, Rätselecke, «Ausgabe [YYYY]».  
  Stil/Farben: Zeitungspapier; Schwarz, Grau, Sepia · Bild: KI: Sepia-Fotos 1960er–1980er (erfundene Szenen)
- **Y06 Fotobuch-Umschlag Familienjahr** · `de/Broschüren/Fotobuch-Umschlag-Familienjahr.vte` · 428 × 210 mm (210 + 8 Rücken + 210), 3 mm Anschnitt · 1 S. · modern · Yellowtail + Red Hat Display · Vista: Fotobuch  
  Zweck/Aufbau: Collage-Cover «Unser Jahr [YYYY]» mit fünf Fotos, Rückentitel, Rückseite ein Foto und Zeile.  
  Stil/Farben: hell-modern; Weiss, Sonnengelb · Bild: KI: Familienmomente (Personen von hinten, Hände, Details)
- **Y07 Scrapbook-Seite Ferien (2 Seiten)** · `de/Karten/Scrapbook-Seite-Ferien.vte` · 305 × 305 mm (12 × 12 Zoll) · 2 S. · Collage · Permanent Marker + Special Elite · Vista: Collagen-Ersteller  
  Zweck/Aufbau: Fotos schief mit Klebeband (halbtransparente Formen), Ticket-Schnipsel, Notizen, Stempel.  
  Stil/Farben: Disorganized Chic; Kraft, Pastell · Bild: KI: fünf Ferienfotos (Strand, Markt, Zug, Berg, Eis)
- **Y08 Typografischer Kunstdruck** · `de/Plakate/Kunstdruck-Typografie.vte` · 50 × 70 cm hoch · 1 S. · Swiss Style · Staatliches + Space Mono · Canva: Poster  
  Zweck/Aufbau: Ein grosses Wort («Mut») aus Formen und Schrift, Raster, Untertitel; Platz für längere Wörter (Courage/Coraggio).  
  Stil/Farben: kräftig-typografisch; Rot, Schwarz, Papier · Bild: keine Bilder
- **Y09 Botanische Kunstdrucke (3 Blätter)** · `de/Plakate/Kunstdrucke-Botanik.vte` · A4 hoch · 3 S. · botanisch · EB Garamond · Canva: Poster/Wall art  
  Zweck/Aufbau: Drei Pflanzen im Stil alter Botanikbücher, lateinische Namen (international), feiner Rahmen.  
  Stil/Farben: klassisch; Papier vergilbt, Grün · Bild: KI: Aquarell Enzian, Edelweiss, Alpenrose im Stil historischer Tafeln
- **Y10 Retro-Reiseplakat** · `de/Plakate/Retro-Reiseplakat.vte` · 50 × 70 cm hoch · 1 S. · retro · Limelight + Poiret One · Canva: Poster  
  Zweck/Aufbau: Fiktiver Ort «Alpsee»: Flachfarben-Landschaft, grosser Ortsname, Bahnlinie als Zierlinie.  
  Stil/Farben: 1930er-Reiseplakat; Türkis, Orange, Creme · Bild: KI: Bergsee im Stil alter Lithografie-Plakate, ohne Text
- **Y11 Scherenschnitt-Kunstdruck Alpaufzug** · `de/Plakate/Kunstdruck-Scherenschnitt.vte` · A3 quer · 1 S. · traditionell · Almendra · Canva: Poster  
  Zweck/Aufbau: Schwarze Silhouetten (Kühe, Sennen, Bäume) symmetrisch auf Rot oder Weiss, kleiner Titel.  
  Stil/Farben: Scherenschnitt; Schwarz auf Rot #B5121B · Bild: KI: Scherenschnitt-Motiv schwarz-weiss (danach als Bild, hochgerechnet)
- **Y12 Kinderzimmer-Namensposter** · `de/Plakate/Kinderzimmer-Namensposter.vte` · A3 hoch · 1 S. · skandinavisch · Kaushan Script + Comfortaa · Canva: Poster  
  Zweck/Aufbau: Name gross (Platzhalter), Geburtsdaten (Datum, Zeit, Grösse, Gewicht), Tieraquarell, Sterne.  
  Stil/Farben: zart-skandinavisch; Salbei, Senf, Weiss · Bild: KI: schlafender Fuchs als Aquarell

## 12. Recherche (nur Arten, Formate, Stilrichtungen)

canva.com und create.vista.com/de/templates sperren automatische Abrufe (HTTP 403); Canva über Suchtreffer seiner
Kategorie-Seiten, Vista über die erreichbaren Format-/Themen-Seiten, Wix direkt. Notizen:
`C:\Users\ISN-RO~1.INT\AppData\Local\Temp\claude\b417d9d5225e5048\c83f544a-b7fe-465d-8d40-5e3815e920a0\scratchpad\vorlagen-r5\recherche.md`.

- https://create.vista.com/de/create/ – Formate Social, Web, Druck (u. a. Lebenslauf, Logos, Mindmap, Storyboards,
  Vision Boards, Terminplaner, Timelines, Tickets, Coupons, Preisliste, Namensschild, Flaggen, T-Shirts, Fotobuch)
- https://create.vista.com/tags/formats/ – u. a. Instagram Highlight Cover, Reel Cover, Facebook Event Cover,
  LinkedIn Post, Label, Letterhead A4, Brochure Tri-fold, Gift Certificate
- https://create.vista.com/themes/ – Branchen Beauty, Real Estate, Fitness, Travel, Restaurants; Marktplatz-Grafiken
- https://de.wix.com/studio/templates und https://de.wix.com/website/templates – Branchen (Technologie, Mode &
  Beauty, Bau, Beratung, Fotografie, Musik, Bildung, Gastronomie, Reisen …) und Stile (dunkel, minimalistisch,
  illustrativ, Typografie, Retro)
- https://www.canva.com/de_de/etiketten/vorlagen/ , https://www.canva.com/de_de/lebenslaeufe/vorlagen/einfach/ ,
  https://www.canva.com/de_de/roll-up-banner/vorlagen/ , https://www.canva.com/print/what-we-print/ ,
  https://www.canva.com/help/design-print-products/ – (aus Suchtreffern) Etiketten inkl. Organisation/Versand,
  Lebensläufe nach Zielgruppe, Rollup/Banner, Druckprodukte (Sticker, Türhänger, Rack Cards, Yard Signs, Notizblöcke)
- https://www.blogdumoderateur.com/canva-tendances-design-2026/ und
  https://www.smartcompany.com.au/marketing/perfect-is-out-canva-five-big-design-trends-for-2027/ – Stilrichtungen
- Canva-Startseite (Docs, Whiteboards, Presentations, Social media, Print products; «Logo», «Planner»):
  `K:\Claude\vek-wt\ANALYSE-canva-luecken.md` (Video-Analyse vom 15.12.)
