# Protezione dei dati – TANGENTA

> Cosa trasmette TANGENTA su Internet: la ricerca di nuove versioni, che si può disattivare, e funzioni che usano servizi online solo su sua richiesta.

URL: https://tangenta.ch/it/privacy.html

Protezione dei dati

# Cosa TANGENTA  invia su Internet.

TANGENTA lavora sul suo computer. Il programma non raccoglie dati di utilizzo, non invia rapporti sugli arresti anomali e non contiene né pubblicità né strumenti di analisi. I suoi documenti restano sul suo computer, a meno che non li apra o li salvi su un server o li faccia elaborare da un’IA.

**01** / Automaticamente

## Solo la ricerca di nuove versioni, e solo se è d’accordo.

Se accetta, alcuni secondi dopo ogni avvio TANGENTA chiede a GitHub (api.github.com) l’ultima versione. GitHub riceve il numero di versione di TANGENTA e, come per ogni connessione, il suo indirizzo IP e la lingua del sistema; nient’altro. Se è uscita una versione più recente, TANGENTA lo segnala.

Il setup di Windows lo chiede; sugli altri sistemi TANGENTA lo chiede una volta dopo il primo avvio. Finché non risponde, TANGENTA non cerca. Può cambiare la scelta in **Strumenti › Opzioni › Area di lavoro › Generale** (**Cerca nuove versioni all’avvio**). Con **Aiuto › Cerca nuova versione …** può sempre cercare a mano. In Windows con una scheda grafica il setup scarica inoltre `DirectML.dll` da nuget.org durante l’installazione.

**02** / Solo su sua richiesta

## Tutto il resto lo avvia lei.

| Funzione | Avvio | Servizio | Cosa viene trasmesso |
|---|---|---|---|
| Modelli IA nel setup | Setup Windows con «Installazione tipica» o con la sua scelta in «Installazione personalizzata»; anche nell’installazione silenziosa, salvo con `MODELS=None`. Il setup offline non scarica nulla. | github.com, huggingface.co | download dei file dei modelli, versione del setup |
| Modificare l’installazione | «Modifica» nelle impostazioni di Windows, se manca il file di setup: pulsante per scaricarlo | github.com o l’indirizzo indicato durante l’installazione | download del file di setup |
| Modelli IA nel programma | la sua conferma o un pulsante di download | github.com, huggingface.co | download dei file dei modelli |
| Assistente IA e IA per immagini | la sua domanda o un pulsante (tradurre; migliorare, estendere, generare o scontornare immagini), solo con un accesso configurato da lei | il fornitore di questo accesso: Anthropic, OpenAI, Google Gemini, DeepSeek o un suo server (Ollama, LiteLLM) | la sua istruzione, i contenuti necessari del documento (testi, struttura, pagine o parti di immagine come immagine), la sua chiave |
| Claude tramite il suo abbonamento | come sopra | Anthropic, tramite il programma Claude Code sul suo computer; TANGENTA apre a tale scopo solo un’interfaccia sul suo computer | come sopra |
| Ricerca web dell’IA | L’IA cerca sul web mentre elabora la sua domanda. | il suo motore di ricerca (un suo server SearXNG o Brave Search con la sua chiave), le pagine web pubbliche che l’IA apre | termini di ricerca, richiesta delle pagine |
| Ricerca di immagini | la sua ricerca e lo scorrimento verso altri risultati | Wikimedia Commons, Openverse, Icons8; con la sua chiave Pixabay, Unsplash, Pexels, Adobe Stock, Getty Images/iStock, Magnific/Flaticon | termine di ricerca, lingua, eventualmente la sua chiave; download delle anteprime e dell’immagine scelta; per Unsplash la notifica di download richiesta |
| Materiali e HDRI (3D) | «Altri materiali …» o «Altri HDRI …» | ambientCG, Poly Haven | download del catalogo e dei file scelti; termine di ricerca solo ad ambientCG |
| Apri da indirizzo | «Apri da indirizzo …» o un link `tangenta:` | il server che lei indica (WebDAV, p. es. ThurWiki o SharePoint) | il documento e il suo accesso; finché è aperto, TANGENTA rinnova il blocco ogni 20 minuti |
| Link | un clic su un link, p. es. «TANGENTA sul Web», «Video tutorial» o una fonte di caratteri | il suo browser (tangenta.ch, YouTube, Google Fonts e altri) | come ogni pagina aperta nel browser |
| Invia feedback | «Aiuto › Invia feedback …» e il suo clic su «Invia» | tangenta.ch (InterSoft Networks) | tipo e testo del messaggio, il suo indirizzo e-mail se lo indica; con la spunta versione, numero di build, sistema operativo, lingua dell’interfaccia e prospettiva |

TANGENTA salva chiavi e password solo sul suo computer e le invia solo al servizio a cui appartengono; su Windows le password dei server restano in Gestione credenziali di Windows. L’interfaccia MCP per altri programmi di IA è disattivata e, anche se attivata, è raggiungibile solo dal suo computer.

**03** / Servizi

## Informative sulla privacy dei servizi.

Cosa fa un servizio con i dati che riceve è regolato dalla sua informativa sulla privacy:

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

**04** / Questo sito

## E tangenta.ch?

Le pagine non impostano cookie e non caricano script o caratteri di terzi. Dove una pagina mostra un video, il player proviene da YouTube; YouTube (Google) riceve così il suo indirizzo IP e può impostare propri cookie.

**05** / Feedback

## Quando ci scrive.

Con **Aiuto › Invia feedback …** nel programma o con il [modulo di feedback](https://tangenta.ch/it/feedback.html) di questo sito ci invia un messaggio. Vengono trasmessi il tipo (errore, desiderio, complimento o domanda), il suo testo e, se lo indica, il suo indirizzo e-mail. Con la spunta «Invia versione, build e versione di Windows» si aggiungono numero di versione, numero di build, sistema operativo, lingua dell’interfaccia e prospettiva; il modulo del sito invia invece l’identificazione del browser e la lingua della pagina. Il dialogo e il modulo mostrano esattamente cosa viene inviato.

Leggiamo il messaggio per correggere errori, valutare desideri e risponderle se ha indicato un indirizzo e-mail. Viene inviato per e-mail al team di TANGENTA (InterSoft Networks) e salvato anche come file sul server di tangenta.ch, dove viene cancellato dopo 12 mesi. Non lo trasmettiamo a terzi e non lo usiamo per pubblicità.

Protezione dagli abusi senza servizi di terzi: prima dell’invio il suo computer risolve un piccolo compito di calcolo (circa un secondo). Per evitare che il servizio venga sommerso, il server accetta al massimo cinque messaggi all’ora dalla stessa connessione; a questo scopo salva un hash con sale del suo indirizzo IP, non l’indirizzo stesso. Non ci sono captcha, cookie o script di terzi.

**06** / Contatto

## Domande?

Editore: Roland Käser (InterSoft Networks), [intersoft-networks.ch](https://intersoft-networks.ch). Le domande su TANGENTA si pongono su [GitHub](https://github.com/roli8200/tangenta/issues); i messaggi lì sono pubblici. Per scriverci in modo riservato usi il [modulo di feedback](https://tangenta.ch/it/feedback.html).

Aggiornato al 18 dicembre 2026
