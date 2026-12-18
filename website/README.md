# tangenta.ch

Statische Seite (HTML + CSS, ohne Fremdskripte und ohne externe Schriften), Vorbild getartcraft.com.

- Seiten entstehen aus `src/build.py` (Vorlage) und `src/i18n/<sprache>.py` (Texte): `python website/src/build.py`.
  Deutsch liegt im Wurzelordner, Englisch, Französisch und Italienisch in `en/`, `fr/`, `it/`.
  Die HTML-Dateien nie direkt bearbeiten, sie werden beim nächsten Bau überschrieben.
- Der Bau erzeugt ausserdem je Seite eine Markdown-Fassung (`<seite>.html.md`, für Sprachmodelle),
  `llms.txt` (llmstxt.org), `sitemap.xml` mit hreflang-Alternativen und `robots.txt`; dazu in jedem
  Seitenkopf canonical, hreflang, Open Graph, Twitter-Card und JSON-LD (Organisation, WebPage, SoftwareApplication).
  Der Webserver sollte `.md` als `text/markdown; charset=utf-8` ausliefern.
- `styles.css` und Bilder in `img/` gelten für alle Sprachen
- Bildschirmfotos kommen aus dem Schaufenster-Test:
  `VEK_SHOWCASE_DIR=docs/screenshots VEK_AI_LIVE=1 VEK_NETWORK_TESTS=1 tst_tools showcase`,
  danach `docs/screenshots/0[1-8]-*.png` (ohne 05) nach `website/img/` kopieren.
- Feedback (Hilfe › Feedback senden im Programm, Formular `feedback.html`): `feedback.php` liefert die Aufgabe für den
  Arbeitsnachweis (ALTCHA-Schema) und nimmt Nachrichten an; `feedback.js` ist das eigene Skript des Formulars (auch Worker).
  Die Einstellungen liegen ausserhalb von public_html (Vorlage `feedback-config.sample.php`, nie mit echtem Schlüssel einchecken);
  ohne sie antwortet `feedback.php` mit 503. Prüfung: `python website/tests/feedback_test.py` (PHP 8.2, `php -S`, Mails in eine Datei).
- Veröffentlichen: den Ordner auf den Webserver legen, ohne `src/`, `tests/`, die Vorlage der Feedback-Einstellungen und diese Datei
  (z.B. `rsync -a --exclude src --exclude tests --exclude feedback-config.sample.php --exclude README.md website/ server:/var/www/tangenta.ch/`).
