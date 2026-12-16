# Vorlagen übersetzen (en, fr, it)

Anleitung für die Übersetzung der mitgelieferten Vorlagen (ROKA 07.12.2026). Original ist immer die deutsche Vorlage
unter `de/`; jede Übersetzung entsteht aus ihr mit `tools/templates/texts.py` und wird mit
`tangenta --template-refresh` geprüft. Gestaltung, Bilder, Farben und Masse bleiben gleich, nur Texte, Namen und
wenige Schriftgrade ändern sich.

## Ablage

| Was | Wo |
|---|---|
| Vorlagen | `packaging/templates/<lang>/<Kategorie>/<Name>.vte` (lang = de, en, fr, it) |
| Vorschaubilder (PNG neben der .vte) | nur für `de/`; für en/fr/it **keine** PNG ins Repo |
| Übersetzungsdatei (gültiger Stand) | `packaging/templates/texte/<lang>/<Kategorie>/<Name>.json` (im Repo, Grundlage für `extract --previous`) |
| Nachbearbeitung nach `apply` | `packaging/templates/texte/<lang>/<Kategorie>/<Name>.feiertage.py` bzw. `.nachbearbeitung.py` (Kalender mit regionalen Feiertagen: Zellfarben, Jahreszahl-Lage; Gutschein Velowerkstatt: Velo-Skizze mit dem Gruss der Sprache, Bild `<Name>.velo-skizze.jpg` daneben; nach `apply` und vor `--template-refresh` ausführen) |
| Arbeitskopie, Bericht, Prüfbilder | `C:\Users\isn-roland.INTERSOFT\build\vorlagen-pruef\<lang>\<Kategorie>\` (nicht ins Repo) |
| Prüfbilder der deutschen Vorlage | `C:\Users\isn-roland.INTERSOFT\build\vorlagen-pruef\de\<Kategorie>\` |

**Stand 08.12.2026:** Alle 156 Vorlagen sind in en, fr und it übersetzt. Danach behoben bzw. zu wissen:
- TANGENTA trennt einsprachige Dokumente jetzt in der Sprache der Vorlage (vorher deutsche Muster: «pie-ce»).
- Fehlt einer Schrift das schmale geschützte Leerzeichen U+202F, setzt TANGENTA ein gewöhnliches geschütztes
  Leerzeichen derselben Schrift (vorher Ersatzschrift mit höherer Zeile oder Ersatzkästchen). U+202F ist also überall
  in Ordnung, auch in Mengentext und Tabellenzellen.
- `texts.py` zieht Texte bis drei Zeichen nicht aus (Daten wie «6.», Ränge «1.», «30%»). Solche Stellen von Hand prüfen.
- `tangenta.exe` nur mit `--template-refresh` aufrufen (`--help` gibt nur die Optionen aus).
- Wochentag-Datum-Paare stimmen für 2027 (Wochentag behalten, Datum auf den nächsten passenden Tag; Gemeindebrief:
  Ostern 2027 = 28. März, Gottesdienstplan umgestellt; Turnpost «Herbst [YYYY]»: Termine Herbst 2027 bis März 2028).
  Deutsche Vorlage, Übersetzung und Übersetzungsdatei (`source`, `translation`, `sourceHash`) sind gleich geändert:
  ein neues `apply` ergibt dieselben Texte. Kulturkalender: März 2027 (1. März = Montag; Matinée auf So 14. März,
  die Kacheln der linken Spalte rücken nach). Rechnungs-/Offertnummern 2027-…; Gültigkeitsdaten stehen als `[YYYY]`.

- **Dateiname**: ASCII in der Zielsprache, Wörter mit Bindestrich, ohne Akzente und Satzzeichen, höchstens etwa
  50 Zeichen, innerhalb der Sprache eindeutig: `fr/Cartes-de-visite/Carte-de-visite-Artisanat.vte`.
- **Titel** (Anzeige im Vorlagen-Dialog, steht in `manifest.json`): kurz, Akzente und Satzzeichen erlaubt, gleich
  aufgebaut wie der deutsche Titel (Gattung, dann Thema): «Carte de visite – Artisanat», «Biglietto da visita –
  Artigianato». Für en ist `titel_en` in `vorlagen-*.json` der Ausgangspunkt («Business card for a craft business»).
  Englisch in Satzschreibung (nur das erste Wort gross, Eigennamen ausgenommen).
- **Kategorie-Ordner** (fest, Bindestriche erscheinen als Leerzeichen; `python -I tools/templates/texts.py categories`):

| de | en | fr | it |
|---|---|---|---|
| Broschüren | Brochures | Brochures | Opuscoli |
| Büro | Office | Bureau | Ufficio |
| Einladungen | Invitations | Invitations | Inviti |
| Etiketten | Labels | Étiquettes | Etichette |
| Flyer | Flyers | Flyers | Volantini |
| Gutscheine-und-Urkunden | Vouchers-and-Certificates | Bons-et-diplômes | Buoni-e-attestati |
| Haushalt | Household | Maison | Casa |
| Kalender | Calendars | Calendriers | Calendari |
| Karten | Cards | Cartes | Biglietti |
| Plakate | Posters | Affiches | Manifesti |
| Schule | School | École | Scuola |
| Social-Media | Social-Media | Réseaux-sociaux | Social-media |
| Speisekarten | Menus | Menus | Menu |
| Verein | Clubs | Associations | Associazioni |
| Visitenkarten | Business-Cards | Cartes-de-visite | Biglietti-da-visita |

## Ablauf je Vorlage

In Git Bash im Quellordner. `T` ist ein TANGENTA-Build, der alle Objektarten der Vorlagen kennt (Stand main), `P` der
Prüfordner, `F` die mitgelieferten Schriften:

    export PATH="$HOME/Qt/6.10.3/mingw_64/bin:$HOME/Qt/Tools/mingw1310_64/bin:$PATH"   # Qt-DLLs für den Build
    T=$HOME/build/<build>/tangenta.exe
    P=/c/Users/isn-roland.INTERSOFT/build/vorlagen-pruef
    F=/k/Claude/vektoreditor/build/fonts-cache
    DE=packaging/templates/de/Visitenkarten/Visitenkarte-Handwerk.vte
    OUT=packaging/templates/fr/Cartes-de-visite/Carte-de-visite-Artisanat.vte
    J=$P/fr/Cartes-de-visite/Carte-de-visite-Artisanat

1. **Deutsche Vorlage ansehen** (einmal je Vorlage, ohne zu speichern):

       "$T" --template-refresh "$DE" --no-save --fonts "$F" --pages $P/de/Visitenkarten --report $P/de/Visitenkarten/Visitenkarte-Handwerk.json

   Die Seitenbilder `<Name>-s1.png`, `-s2.png` … mit dem Read-Werkzeug ansehen: Wo steht welcher Text, wie viel Platz
   ist da?
2. **Auszug**: `python -I tools/templates/texts.py extract "$DE" $J.json --lang fr`
   (`--lang` füllt Standardnamen wie «Ebene 1» → «Calque 1» vor).
3. **Übersetzen**: in `$J.json` bei jedem Eintrag `translation` setzen und `title.translation` eintragen (siehe
   Dateiformat und Regeln unten). Nichts anderes in der Datei ändern.
4. **Prüfen**: `python -I tools/templates/texts.py check "$DE" $J.json` – null Fehler, Warnungen lesen.
5. **Schreiben**: `python -I tools/templates/texts.py apply "$DE" $J.json "$OUT" --lang fr`
6. **Vorschaubild, Seitenbilder, Bericht**:

       "$T" --template-refresh "$OUT" --fonts "$F" --pages $P/fr/Cartes-de-visite --compare "$DE" --report $J.report.json

   Mit `--compare` stellt das Werkzeug zentrierten bzw. rechtsbündigen Grafiktext wieder auf Mitte bzw. rechte Kante
   der deutschen Vorlage (wie TANGENTA beim Tippen; `apply` ersetzt nur den Text, der sonst nach rechts wächst).
   Darum `--compare` nie weglassen.

7. **Ansehen**: jede Seite der Übersetzung neben der deutschen (Read-Werkzeug) und den Bericht `$J.report.json`:
   - `overflow` muss leer sein (Mengentext oder Tabellenzelle, deren Text nicht ganz zu sehen ist);
   - `outside`: Texte, die über die Seite hinausragen (`beyondBleed`: auch über den Anschnitt) und es im Deutschen
     nicht taten – muss leer sein;
   - `compare`: Verhältnis Breite/Höhe jedes Textes zur deutschen Vorlage; `notable: true` heisst Grafiktext mehr als
     10 % breiter bzw. Mengentext mehr als 10 % höher, `fill` wie voll ein Rahmen ist. Jede auffällige Stelle im Bild
     prüfen;
   - `missingFonts` muss leer sein (sonst rechnet TANGENTA mit einer Ersatzschrift: `--fonts` vergessen?).
8. **Nachbessern**: Übersetzung kürzen bzw. `scale`/`tracking` setzen, dann Schritte 4–7 wiederholen, bis Bericht und
   Bilder stimmen.

`--template-refresh` öffnet nie ein Fenster. TANGENTA sonst nie starten. Deutsche Vorlagen nur mit `--no-save` prüfen,
sie werden nie mit dem Werkzeug neu gespeichert.

## Dateiformat der Übersetzung

Jeder Eintrag hat `key` (nicht ändern), `source` (deutsch), `translation` (anfangs `null` = fehlt) und Hinweise:
`page`, `pageName`, `object` (Objektname), `info` (Grafiktext/Mengentext mit Rahmengrösse, Tabellenzelle, QR-Code …),
`runs` (Schrift, Grad, fett … je Lauf), `style` (Absatzstil), `placeholders`, `note`.

| kind | Was | translation |
|---|---|---|
| `text` | ein Absatz eines Textes | Liste mit **gleich vielen Läufen** wie `source` |
| `cell` | Tabellenzelle (Formeln und Zahlen fehlen bewusst) | Zeichenkette |
| `code` | Inhalt eines QR-Codes (URL, Kontakt …), Strichcode mit Text, Felder einer QR-Rechnung | Zeichenkette |
| `toc` | Titel eines Inhaltsverzeichnisses | Zeichenkette |
| `name` | Seiten-, Ebenen- oder Objektname (alle gleichnamigen Objekte zusammen, `info` zählt sie) | Zeichenkette |
| `names` | Muster nummerierter Namen, z. B. `Tag {}` für «Tag 2027-01-05» | Zeichenkette mit genau einem `{}` |
| `style` | Name eines Absatz-, Zeichen-, Objekt- oder Farbstils | Zeichenkette, je Art eindeutig |

- **Läufe** sind Textstücke mit eigenem Format (z. B. `["linden", "holz"]`: erstes Wort fett, zweites grau). Die
  Übersetzung verteilt sich sinngemäss auf gleich viele Läufe; ein Lauf darf leer sein (`""`), aber die Anzahl bleibt.
- `"\n"` in einem Lauf teilt den Absatz in zwei (gleiche Absatzeigenschaften); `[]` entfernt den Absatz ganz. Beides
  nur, wenn die Zeilen in der Zielsprache sonst nicht gut aufgehen; in Grafiktext verschiebt es die Zeilen darunter.
- Auch unveränderte Einträge eintragen (Telefonnummer, Marke, URL): `null` gilt als vergessen.
- **Passung** im Texteintrag, nur wenn Kürzen nicht geht: `"scale": 0.92` (Faktor für den Schriftgrad des Absatzes,
  0.5–1.2; unter 0.85 warnt `check`), `"tracking": 60` (Sperrung in 1/1000 Geviert für alle Läufe, 0 = keine; hilft
  bei gesperrten Versalzeilen wie «ZIMMEREI · HOLZBAU»).
- **Ausrichtung** (nur Grafiktext): Viele Vorlagen setzen Grafiktext linksbündig und stellen ihn von Hand so hin,
  dass er im Bild mittig (Beschriftung in einem Kreis oder Etikett) oder rechtsbündig (Adresszeile am rechten Rand)
  steht. Ein längerer oder kürzerer Text wächst dann nach rechts aus der Mitte. `"align": "center"` bzw.
  `"align": "right"` setzt die Ausrichtung des Absatzes, und `--template-refresh --compare` stellt den Text auf Mitte
  bzw. rechte Kante der deutschen Vorlage. Texte, die schon zentriert oder rechtsbündig sind, hält das Werkzeug ohne
  Angabe. In den Seitenbildern auf solche Stellen achten (Kreise, Etiketten, Spalten mit gemeinsamer rechter Kante).
- Inhaltsverzeichnis: die Einträge folgen automatisch den übersetzten Überschriften (Absätze mit Anker); Stilnamen in
  Verweisen und Kolumnentiteln zieht `apply` mit.

### Platzhalter (prüft `check`)

| Platzhalter | Regel |
|---|---|
| `[YYYY]`, `[YYYY+1]`, `[MMM]`, `[DD]` … Datumsfelder | wörtlich übernehmen; TANGENTA setzt beim Öffnen Datum, Monats- und Wochentagsnamen in der Sprache der Vorlage ein |
| `⟦page⟧`, `⟦pages⟧` Seitenzahl, Seitenanzahl | übernehmen, umgebenden Text übersetzen («Page ⟦page⟧ sur ⟦pages⟧») |
| `⟦var:ref:kap-1:page⟧`, `⟦var:heading:Überschrift 1:first⟧` Verweise, Kolumnentitel | wörtlich übernehmen (Stilnamen darin passt `apply` an) |
| `⟦var:fn:…⟧` Fussnote, `⟦var:date:…⟧` Datum | Fussnotentext bzw. Datumsformat dürfen sich ändern |
| `{Vorname}`, `{Tisch}` Seriendruckfelder | übersetzen erlaubt, aber im ganzen Dokument gleich ({Vorname} → {Prénom} überall) |
| Tabulatoren `\t` (Preislisten, Verzeichnisse) | gleich viele (sonst Warnung) |

## Regeln

### Sprache und Land

- **fr** und **it** in Schweizer Ausprägung: CHF, Schweizer Adressen und Telefonnummern (`+41 21 …` bzw. `021 …`),
  fr mit Orten der Romandie (Lausanne, Neuchâtel, Fribourg, Sion, Yverdon …), it mit Tessiner Orten (Lugano,
  Bellinzona, Locarno, Mendrisio …), passende Postleitzahlen (1000–1999 Romandie, 6500–6999 Tessin). Erfundene Orte
  wie «Talwil» durch erfundene oder kleine echte Orte der Region ersetzen, erfundene Strassen in der Landessprache
  («Rue des Artisans 12», «Via ai Ronchi 7»).
- **en** international verständlich; Schweizer Adressen, Telefonnummern und CHF dürfen bleiben.
- Erfundene Firmen und Personen der Sprache anpassen (Lukas Brunner → Luc Bovet bzw. Luca Bernasconi), Firmennamen
  nur, wenn sie als Wort verstanden werden; E-Mail-Adressen, Webadressen und QR-Inhalte dazu passend ändern (alles
  erfunden, Endung `.ch`).
- Zahlen und Daten in der Form der Sprache: fr-CH «12.50», «1'250.–», «7 mars 2027», «19 h 30»; it-CH «12.50»,
  «7 marzo 2027», «ore 19.30»; en «12.50», «7 March 2027», «7:30 pm» oder «19:30». Französische Typografie:
  schmales geschütztes Leerzeichen (U+202F) vor `; ! ?`, geschütztes Leerzeichen (U+00A0) vor `:` und in
  «Guillemets», typografischer Apostroph `’` (d’annuler, l’atelier) – die Zeichen direkt in die JSON-Datei schreiben.
- Kalender: Monats- und Wochentagsnamen der Sprache (auch Abkürzungen wie «Mo Di Mi» → «lu ma me»), Feiertage der
  Region (Romandie z. B. Lundi du Jeûne fédéral; Tessin z. B. San Giuseppe, Ognissanti).
- Schule und Kinder: Inhalte sinnvoll für die Zielsprache anpassen, nicht wörtlich (Wortlisten, Reime, Vokabelkarten:
  «Vokabelkarten Englisch» wird in en zu einer anderen Fremdsprache, z. B. Französisch).
- Ton wie im Deutschen (Sie/Du-Form: fr vous/tu, it Lei/tu entsprechend); keine Gendersprache.

### Passung

- Kein Überlauf (`overflow` leer), nichts ragt neu über die Seite (`outside` leer).
- Grafiktext höchstens wenig breiter als im Deutschen (bis etwa 10 %); sonst kürzer formulieren, erst dann den
  Schriftgrad leicht verringern (`scale` 0.85–1.0) oder die Sperrung lockern. Nie die Gestaltung zerstören: keine
  Texte verschieben, Rahmen vergrössern oder Objekte löschen. Geht es nicht, melden.
- Bilder mit eingebranntem deutschem Text (Schild, Tafel, Grafik) und Logos mit deutschem Wort melden, nicht ändern.

### Namen und Stile

- Objekt-, Ebenen- und Seitennamen erscheinen im Objekt-Manager: kurz und sachlich übersetzen («Hintergrund» →
  «Arrière-plan»). Standardnamen füllt `--lang` vor (Ebene, Master-Ebene, Seite, Vorderseite, Rückseite,
  Hintergrund).
- Stilnamen übersetzen («Überschrift 1» → «Titre 1» / «Titolo 1» / «Heading 1»); `apply` benennt alle Verweise um.

## Erfahrungen aus dem Pilot (Visitenkarten, 12 Fassungen)

- Aufwand je Vorlage etwa 15–25 Minuten: Bilder der deutschen Vorlage ansehen, übersetzen, ein bis zwei Runden
  nachbessern. Die meiste Zeit kosten Objektnamen und die Sichtprüfung, nicht die Texte.
- `notable` ist ein Hinweis, das Bild entscheidet: Eine Funktionszeile 50 % breiter war unproblematisch (freie Fläche
  bis zum Logo), eine Zeile nur 3 % breiter stiess an einen Kreis (Studio-Karte fr) – nur das Bild zeigte es.
- Typische Probleme: Beschriftungen in Etiketten und Kreisen und Adresszeilen mit gemeinsamer rechter Kante, die
  linksbündig gesetzt sind (→ `align`), gesperrte Versalzeilen (→ kürzer oder `tracking`), Wortmarken aus zwei
  Läufen (fett + hell: beide Teile übersetzen, etwa «linden|holz» → «linden|wood», «bois|clair», «arte|legno»),
  Mengentext mit festem Rahmen (Absagehinweis): kürzer formulieren, `check` und `overflow` beachten.
- Erfundene Firmen, Personen, Strassen, Orte, E-Mail- und Webadressen samt QR-Code-Inhalten gemeinsam anpassen
  (die vCard im QR-Code erscheint als eigene Einträge `qr/…`).

## Was die Werkzeuge tun

- `texts.py extract` zieht alle sichtbaren Texte heraus: Absätze aller Texte (auch Masterseite, Gruppen,
  SuperClip-Inhalte), Tabellenzellen ohne Formeln und reine Zahlen, QR-Code-Inhalte (ausser Swiss-QR-Zahlungsdaten),
  Strichcodes mit Buchstaben, QR-Rechnung (Namen, Adressen, Mitteilung), Titel von Inhaltsverzeichnissen, Namen und
  Stile. Absätze ohne Buchstaben und Ziffern (Zierrat) und Zahlen bis drei Zeichen (Kalendertage) bleiben aussen vor.
  Mit `--previous <alt.json>` übernimmt ein neuer Auszug alle Übersetzungen, deren deutscher Text gleich blieb
  (nach Änderungen an der deutschen Vorlage).
- `texts.py apply` schreibt in eine Kopie der deutschen Vorlage: Texte, Namen, Stile samt Verweisen (Absätze,
  Folgestil, Verzeichnisebenen, Kolumnentitel, Tabellenbezüge in Formeln), `manifest.json` mit `title` und
  `language`, QR-Rechnung mit Beschriftung in der Zielsprache; `thumbnail.png` fällt weg. Bei Fehlern schreibt es nichts.
- `tangenta --template-refresh` rechnet ohne Benutzerdaten (eine QR-Rechnung «Zahlungsempfänger aus den Optionen»
  erscheint als graues Muster) und setzt eigene Beschriftungen in der Sprache der Vorlage (manifest `language`,
  eingebettete Übersetzung von TANGENTA).
- `tangenta --template-refresh` rechnet das Vorschaubild (480 px, erste Seite, Datumsfelder gefüllt wie beim Öffnen)
  und speichert die Datei; `--no-save` nur prüfen. Rückgabe 1 bei Lade- oder Speicherfehler.
- `texts.py manifest <datei.vte> --title … --lang …` setzt nur das Manifest (ohne Angaben: zeigen).

## Abgabe

Je Vorlage im Bericht: Datei, Titel, Auffälligkeiten (gekürzt, `scale`, gemeldete Bilder mit deutschem Text, nicht
lösbare Passung). Übersetzungsdateien `$J.json` im Prüfordner aufbewahren: Ändert sich die deutsche Vorlage, geht der
neue Auszug mit `--previous` schnell.
