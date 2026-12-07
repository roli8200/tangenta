# Vorlagen Runde 3 (Ziel insgesamt ~150)

Wie `_Auftrag.md` und `_Auftrag-Runde2.md` (Werkzeuge von Teil A, Recherche, Stilmix, keine Doppelungen, Bildauflösung).
Ergänzungen aus Runde 1/2:
- Bildmodell: **gpt-image-2** (gpt-image-1 nimmt die API nicht mehr an).
- **Testdateien nie in `packaging/templates`** ablegen – der Ordner geht 1:1 ins Setup.
- Vor jeder Vorlage `packaging/templates/*/*.vte` und alle `vorlagen-*.json` prüfen (andere Teile arbeiten gleichzeitig).
- Cormorant Garamond hat Mediävalziffern («1.» wirkt wie «I.») – für Zahlen andere Schrift.
- Datum mit Wochentag ohne `[YYYY]` (sonst stimmt der Wochentag nicht).

| Teil | Thema (je 12 Vorlagen) | Box |
|------|------------------------|-----|
| F | **Jahreszeiten & Feiertage (Schweiz)**: Osterflyer, Muttertagskarte, Valentinskarte, Sommerfest-Plakat, 1.-August-Feier (Gemeinde), Herbstmarkt, Erntedank/Chilbi, Halloween-Party, Weihnachtsmarkt-Plakat, Adventskalender zum Ausdrucken, Silvester-/Neujahrsapéro-Einladung, Fasnacht-Plakat | `:84` / `~/tg84` |
| G | **Business & Marketing**: Firmenbroschüre 4 Seiten, Produktdatenblatt, Messe-Rollup 85×200 cm, Angebotsflyer Handwerk, Stellenanzeige, Firmenjahresplaner A3, Mitarbeiterzertifikat, Briefumschlag DL mit Absender, Präsentationsfolien 16:9 (5 Folien), Newsletter-Kopf, Referenzblatt/Case Study, Kundenumfrage-Formular | `:85` / `~/tg85` |
| H | **Social Media, Digital & Kreativ**: Instagram-Beitragsserie (3 Seiten), Instagram-Story 1080×1920, YouTube-Vorschaubild 1280×720, Facebook-Titelbild, LinkedIn-Banner, Podcast-Cover, E-Book-/Buchcover, Album-Cover, Konzertplakat, Fotobuch-Doppelseite, Moodboard, Zitatkarte | `:86` / `~/tg86` |

Jeder Teil startet sein eigenes Xvfb/KWin auf seinem Display (wie `~/tg81/start69.sh`, eigene TANGENTA-Konfiguration und
eigener MCP-Port wie bei Teil B: `~/tg81/startB.sh`).
