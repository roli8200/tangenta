# Auftrag: Mitgelieferte Vorlagen für TANGENTA (ROKA 03.12.2026)

TANGENTA liefert einen Satz **ganzer, fertig gestalteter Vorlagen** mit (Datei › Neu aus Vorlage …).
Eine Vorlage ist ein vollständiges Dokument mit Bildern, Texten und Gestaltung, das man nur noch anpasst – kein Gerüst,
keine leeren Rahmen.

| Teil | Agent | Inhalt | Box |
|------|-------|--------|-----|
| A | Vorlagen aus Tutorials | **12 Vorlagen** aus den Tutorial-Videos – nur Videos, deren Ergebnis eine ganze, brauchbare Vorlage ergibt (Flyer, Speisekarte, Visitenkarte, Buchumschlag, Kalender, Jahresbericht, Plakat, Social-Media-Beitrag …), keine Technik-Demos | `:80` / `~/tg80` |
| B | Neue Vorlagen | **12 neue Vorlagen**, die es noch nicht gibt. Recherche im Web («Freie Vorlagen Flyer», «… Einladung», «… Visitenkarte», «… Gutschein», «… Urkunde», «… Briefpapier», «… Plakat Vereinsanlass», «… Geburtstagseinladung», «… Hochzeit», «… Etiketten», «… Preisliste», «… Wochenplan» u. ä.), die häufigsten Arten auswählen und **im Stil nachbauen** – eigene Texte, eigene Bilder, eigene Anordnung, nichts 1:1 kopieren | `:81` / `~/tg81` |

## Ablage (lokal, nichts hochladen, keine Artifacts)

`K:/Claude/vektoreditor/packaging/templates/<Kategorie>/<Name>.vte` und daneben `<Name>.png` (Vorschau, ca. 800 px breit).
Kategorien (Ordnernamen): `Flyer`, `Einladungen`, `Visitenkarten`, `Speisekarten`, `Plakate`, `Broschueren`, `Kalender`,
`Buero`, `Social-Media`, `Gutscheine-Urkunden`. Dateinamen deutsch, ohne Umlaute im Dateinamen (z. B. `Flyer-Immobilien.vte`).
Dazu je Teil eine Zeile pro Vorlage in `K:/Claude/vektoreditor/packaging/templates/vorlagen-A.json` bzw. `vorlagen-B.json`:
`{"datei", "titel_de", "titel_en", "kategorie", "format" (z. B. "A4 hoch", "A5 quer", "85×55 mm"), "seiten", "schriften": [...],
"bilder": [{"datei", "herkunft": "OpenAI gpt-image-1, Prompt …" | "Video NN"}], "quelle": "Video NN" | "Vorbild: <Art>, eigene Gestaltung"}`.

## Regeln

- **Format**: `.vte` ist dasselbe ZIP-Format wie `.vek`, nur die Endung unterscheidet sich. Dokumente wie in den Videos
  per Python erzeugen (Vorbilder: `D:/TangentaVideos/*/Content/*.py`, z. B. `10-Immobilien-Flyer/Content/flyer.py`,
  `11-Speisekarte/Content/menu.py`, `57-Buchansicht/Content/buch.py`, `71-Anpassungen-und-Dokumentpalette/Content/flyer.py`)
  und in TANGENTA auf der Box öffnen und prüfen. Bau `~/build-vek/tangenta-freigegeben` (0095o oder neuer).
- **Schriften**: ausschliesslich aus `K:/Claude/vektoreditor/packaging/fonts/fonts-approved.json` (diese installiert das
  Setup). Auf der Box fehlende Schriften nach `~/.local/share/fonts` laden (Google Fonts bzw. Quelle aus der Liste), `fc-cache`.
  Mehrere Schnitte (Bold, Italic) dürfen benutzt werden. Keine Windows-/Office-Schriften (Arial, Calibri, Segoe …).
- **Bilder**: neu mit OpenAI (`gpt-image-1`, Schlüssel aus `~/.credentials/.env` per Umgebungsvariable, **nie ausgeben**,
  Skill-Vorbild `/bild`) oder vorhandene KI-Bilder aus den Video-Ordnern. Keine Bilder aus dem Netz, keine Personen-
  Porträts realer Personen, keine Marken/Logos. Bildgrösse passend zur Druckgrösse (≈ 200–300 dpi), JPEG-Qualität so,
  dass eine Vorlage höchstens ~8 MB wird.
- **Inhalt**: Schweizer Hochdeutsch (ss statt ß), erfundene Firmen/Orte/Personen (realistisch, aber nicht existierend),
  Telefon 0XX XXX XX XX-Muster mit erfundenen Nummern, Adressen erfunden. Datumsfelder wie `[YYYY]` dort, wo sinnvoll
  (TANGENTA füllt sie beim Öffnen der Vorlage). Text so, dass man sofort sieht, was zu ersetzen ist.
- **Druck**: richtige Seitengrösse; Anschnitt 3 mm bei randabfallenden Bildern (siehe Video 58); Text mit Abstand zum Rand.
  Stile (Absatzstile) verwenden, wo es mehrere gleichartige Texte gibt (siehe Video 69).
- **Qualität**: Jede Vorlage muss auf den ersten Blick professionell wirken (ROKA: «schön und professionell»).
  Vorschau-PNG ansehen und nachbessern, bevor die nächste kommt.
- **Box**: Aufnahmen/Bildschirmfotos mit `flock ~/rec.lock`; eigenes Display/Ordner aus der Tabelle; KWin wie in
  `~/tg81/start69.sh`. TANGENTA-Quellcode **nicht ändern**; Fehler in TANGENTA melden (Schritte, Bild, erwartet/tatsächlich).
- README, Gedächtnisnotizen, Video-Ordner nicht ändern (nur lesen).

## Bericht

Liste der Vorlagen (Datei, Format, Schriften, Bilder), offene Punkte, gefundene Fehler. Auf Deutsch.
