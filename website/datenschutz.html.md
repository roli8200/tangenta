# Datenschutz – TANGENTA

> Was TANGENTA über das Internet überträgt: die Suche nach neuen Versionen, die sich abschalten lässt, und Funktionen, die nur auf Ihren Wunsch Dienste im Internet nutzen.

URL: https://tangenta.ch/datenschutz.html

Datenschutz

# Was TANGENTA  ins Internet sendet.

TANGENTA arbeitet auf Ihrem Rechner. Das Programm sammelt keine Nutzungsdaten, sendet keine Absturzberichte und enthält weder Werbung noch Analysewerkzeuge. Ihre Dokumente bleiben auf Ihrem Rechner, ausser Sie öffnen oder speichern sie auf einem Server oder lassen eine KI damit arbeiten.

**01** / Von selbst

## Nur die Suche nach neuen Versionen.

Einige Sekunden nach jedem Start fragt TANGENTA bei GitHub (api.github.com) nach der neuesten Version. GitHub erhält dabei die Versionsnummer von TANGENTA und, wie bei jeder Verbindung, Ihre IP-Adresse und die Spracheinstellung Ihres Systems, sonst nichts. Ist eine neuere Version erschienen, weist TANGENTA darauf hin.

Abschalten: unter **Extras › Optionen › Arbeitsbereich › Allgemein** den Haken bei **Beim Start nach neuen Versionen suchen** entfernen. Mit **Hilfe › Nach neuer Version suchen …** fragen Sie dann von Hand.

**02** / Nur auf Ihren Wunsch

## Alles andere lösen Sie selbst aus.

| Funktion | Auslöser | Dienst | Was übertragen wird |
|---|---|---|---|
| KI-Modelle im Setup | Windows-Setup mit „Typische Installation“ oder Ihrer Auswahl unter „Angepasste Installation“; still installiert, ausser mit `MODELS=None`. Das Offline-Setup lädt nichts. | github.com, huggingface.co | Abruf der Modelldateien, Versionsnummer des Setups |
| Setup ändern | „Ändern“ in den Windows-Einstellungen, wenn die Setup-Datei fehlt: Knopf „Herunterladen“ | github.com oder die Adresse, die beim Installieren vorgegeben wurde | Abruf der Setup-Datei |
| KI-Modelle im Programm | Ihre Bestätigung oder ein Knopf zum Herunterladen | github.com, huggingface.co | Abruf der Modelldateien |
| KI-Assistent und Bild-KI | Ihre Frage oder ein Knopf (Übersetzen, Bilder verbessern, erweitern, erzeugen oder freistellen), nur mit einem Zugang, den Sie selbst eingerichtet haben | der Anbieter dieses Zugangs: Anthropic, OpenAI, Google Gemini, DeepSeek oder Ihr eigener Server (Ollama, LiteLLM) | Ihre Anweisung, die nötigen Inhalte des Dokuments (Texte, Aufbau, Seiten oder Bildausschnitte als Bild), Ihr Schlüssel |
| Claude über Ihr Abo | wie oben | Anthropic, über das Programm Claude Code auf Ihrem Rechner; TANGENTA öffnet dafür nur eine Schnittstelle auf Ihrem eigenen Rechner | wie oben |
| Websuche der KI | Die KI sucht im Web, während sie Ihre Frage bearbeitet. | Ihre Suchmaschine (eigener SearXNG-Server oder Brave Search mit Ihrem Schlüssel), die öffentlichen Webseiten, die die KI aufruft | Suchbegriffe, Abruf der Seiten |
| Bildersuche | Ihre Suche und das Weiterblättern | Wikimedia Commons, Openverse, Icons8; mit Ihrem Schlüssel Pixabay, Unsplash, Pexels, Adobe Stock, Getty Images/iStock, Magnific/Flaticon | Suchbegriff, Sprache, gegebenenfalls Ihr Schlüssel; Abruf der Vorschaubilder und des gewählten Bildes; bei Unsplash die verlangte Download-Meldung |
| Materialien und HDRIs (3D) | „Weitere Materialien …“ oder „Weitere HDRIs …“ | ambientCG, Poly Haven | Abruf des Katalogs und der gewählten Dateien; Suchbegriff nur an ambientCG |
| Von Adresse öffnen | „Von Adresse öffnen …“ oder ein Link `tangenta:` | der Server, den Sie angeben (WebDAV, z. B. ThurWiki oder SharePoint) | das Dokument und Ihre Anmeldung; solange es offen ist, erneuert TANGENTA die Sperre alle 20 Minuten |
| Links | Klick auf einen Link, z. B. „TANGENTA im Web“, „Tutorial-Videos“ oder eine Schriftquelle | Ihr Browser (tangenta.ch, YouTube, Google Fonts und andere) | wie bei jedem Seitenaufruf im Browser |

Schlüssel und Kennwörter speichert TANGENTA nur auf Ihrem Rechner und sendet sie nur an den Dienst, zu dem sie gehören; Kennwörter für Server liegen unter Windows in der Windows-Anmeldeverwaltung. Die MCP-Schnittstelle für andere KI-Programme ist ausgeschaltet und auch eingeschaltet nur auf Ihrem eigenen Rechner erreichbar.

**03** / Dienste

## Datenschutzerklärungen der Dienste.

Was ein Dienst mit den Daten macht, die er erhält, regelt seine eigene Datenschutzerklärung:

- [GitHub](https://docs.github.com/en/site-policy/privacy-policies/github-general-privacy-statement)
- [Hugging Face](https://huggingface.co/privacy)
- [Anthropic (Claude)](https://www.anthropic.com/legal/privacy)
- [OpenAI](https://openai.com/policies/privacy-policy/)
- [Google (Gemini, YouTube)](https://policies.google.com/privacy)
- [DeepSeek](https://cdn.deepseek.com/policies/en-US/deepseek-privacy-policy.html)
- [Brave Search](https://search.brave.com/help/privacy-policy)
- [Wikimedia Commons](https://foundation.wikimedia.org/wiki/Policy:Privacy_policy)
- [Openverse](https://openverse.org/privacy)
- [Icons8](https://icons8.com/privacy-policy)
- [Pixabay](https://pixabay.com/service/privacy/)
- [Unsplash](https://unsplash.com/privacy)
- [Pexels](https://www.pexels.com/privacy-policy/)
- [Adobe Stock](https://www.adobe.com/privacy/policy.html)
- [Getty Images, iStock](https://www.gettyimages.com/company/privacy-policy)
- [Magnific, Flaticon](https://www.magnific.com/legal/privacy)
- [ambientCG](https://docs.ambientcg.com/legal/)
- [Poly Haven](https://polyhaven.com/privacy)

**04** / Diese Webseite

## Und tangenta.ch?

Die Seiten setzen keine Cookies und laden keine fremden Skripte oder Schriften. Wo eine Seite ein Video zeigt, kommt der Player von YouTube; YouTube (Google) erhält dabei Ihre IP-Adresse und kann eigene Cookies setzen.

**05** / Kontakt

## Fragen?

Herausgeber: Roland Käser (InterSoft Networks), [intersoft-networks.ch](https://intersoft-networks.ch). Fragen zu TANGENTA stellen Sie auf [GitHub](https://github.com/roli8200/tangenta/issues); Beiträge dort sind öffentlich.

Stand: 16. Dezember 2026
