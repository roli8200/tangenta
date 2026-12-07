# Vorlagen Runde 2 (ROKA 03.12.2026: «insgesamt etwa 150 Vorlagen»)

Grundlage bleibt `_Auftrag.md` (Regeln, Ablage, Schriften, Bilder, Qualität). Ergänzungen:

- **Werkzeuge von Teil A benutzen:** `C:/Users/isn-roland.INTERSOFT/Claude/tangenta-vorlagen-A/` (`vte.py` Baukasten,
  `pruefen.sh`/`pruefe.py` öffnen in TANGENTA und holen Seitenbilder per MCP, `vorschau.py`). Nur lesen/kopieren;
  eigene Skripte in `C:/Users/isn-roland.INTERSOFT/Claude/tangenta-vorlagen-<Teil>/`.
- **Vorhandene Vorlagen ansehen** (`packaging/templates/*/*.png`, `vorlagen-A.json`, `vorlagen-B.json`) – keine Doppelungen,
  eigenständige Gestaltung, Stilmix (nicht alles Playfair + Lato). Schriften aus `fonts-approved.json` (jetzt 228 Familien).
- **Neue Kategorien erlaubt:** `Etiketten`, `Karten` (Gruss-/Glückwunschkarten), `Schule`, `Verein`.
- **Bildauflösung:** KI-Bilder (gpt-image-1, max. 1536 px) für grosse randabfallende Flächen mit Pillow LANCZOS ×2
  hochrechnen und leicht schärfen (UnsharpMask), Ziel ≥ 200 dpi in der Druckgrösse.
- **Recherche:** «Freie Vorlagen <Art>», Canva/Adobe-Express/Vistaprint/Microsoft-Vorlagen als Ideen ansehen – Stil und
  Aufbau übernehmen, nie kopieren (eigene Texte, Bilder, Farben, Anordnung).
- Ablage `vorlagen-<Teil>.json`, sonst wie `_Auftrag.md`. Nichts hochladen, keine Artifacts, Quellcode nicht ändern.

| Teil | Thema (je 12 Vorlagen) | Box |
|------|------------------------|-----|
| C | **Gastro & Handel**: Restaurant-Speisekarte (mehrseitig), Café-Karte, Getränke-/Weinkarte, Pizzeria-Flyer, Tischset, Laden-Eröffnung, Rabatt-/Sale-Plakat, Wein- oder Bieretikett, Treuekarte (Stempelkarte), Preisschilder/Regaletiketten, Take-away-Flyer, Food-Truck-Plakat | `:80` / `~/tg80` |
| D | **Privat & Feste**: Geburtstagseinladung Erwachsene, Save-the-Date, Hochzeits-Menükarte + Tischkarten, Danksagungskarte, Geburtsanzeige, Trauerkarte (würdig, schlicht), Weihnachtskarte, Neujahrskarte, Osterkarte, Glückwunschkarte, Abschiedsfest-Einladung, Fotocollage A4 | `:82` / `~/tg82` |
| E | **Verein, Schule, Büro**: Vereinsplakat (Generalversammlung), Mitgliederausweis, Vereinsnewsletter (2 Seiten), Stundenplan, Arbeitsblatt Primarschule, Kurszertifikat, Rechnung/Offerte (Firmenvorlage), Namensschilder/Tischaufsteller, Infografik A3, Pressemitteilung, Visitenkarte modern (anders als Teil A), Briefpapier Verein | `:83` / `~/tg83` (eigenes Xvfb/KWin wie start69.sh) |
