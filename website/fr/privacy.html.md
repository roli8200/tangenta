# Confidentialité – TANGENTA

> Ce que TANGENTA transmet sur Internet : la recherche de nouvelles versions, que vous pouvez désactiver, et des fonctions qui n’utilisent des services en ligne qu’à votre demande.

URL: https://tangenta.ch/fr/privacy.html

Confidentialité

# Ce que TANGENTA  envoie sur Internet.

TANGENTA fonctionne sur votre ordinateur. Le programme ne collecte aucune donnée d’utilisation, n’envoie aucun rapport de plantage et ne contient ni publicité ni outil d’analyse. Vos documents restent sur votre ordinateur, sauf si vous les ouvrez ou les enregistrez sur un serveur ou si vous les confiez à une IA.

**01** / Automatiquement

## Seulement la recherche de nouvelles versions, et seulement si vous êtes d’accord.

Si vous acceptez, TANGENTA demande à GitHub (api.github.com) la dernière version quelques secondes après chaque démarrage. GitHub reçoit alors le numéro de version de TANGENTA et, comme pour toute connexion, votre adresse IP et la langue de votre système ; rien d’autre. Si une version plus récente est disponible, TANGENTA vous le signale.

Le setup Windows pose la question ; sur les autres systèmes, TANGENTA la pose une fois après le premier démarrage. Tant que vous n’avez pas répondu, il ne cherche pas. Vous pouvez modifier ce choix sous **Outils › Options › Espace de travail › Général** (**Rechercher les nouvelles versions au démarrage**). **Aide › Rechercher une nouvelle version …** permet toujours de lancer la recherche vous-même. Sous Windows avec une carte graphique, le setup télécharge en plus `DirectML.dll` depuis nuget.org pendant l’installation.

**02** / Seulement à votre demande

## Tout le reste, c’est vous qui le déclenchez.

| Fonction | Déclencheur | Service | Ce qui est transmis |
|---|---|---|---|
| Modèles d’IA dans le setup | Setup Windows avec « Installation standard » ou votre choix sous « Installation personnalisée » ; aussi en installation silencieuse, sauf avec `MODELS=None`. Le setup hors ligne ne télécharge rien. | github.com, huggingface.co | téléchargement des fichiers de modèles, version du setup |
| Modifier l’installation | « Modifier » dans les paramètres de Windows, si le fichier de setup manque : bouton de téléchargement | github.com ou l’adresse indiquée lors de l’installation | téléchargement du fichier de setup |
| Modèles d’IA dans le programme | votre confirmation ou un bouton de téléchargement | github.com, huggingface.co | téléchargement des fichiers de modèles |
| Assistant IA et IA d’image | votre question ou un bouton (traduire ; améliorer, étendre, générer ou détourer des images), uniquement avec un accès que vous avez configuré vous-même | le fournisseur de cet accès : Anthropic, OpenAI, Google Gemini, DeepSeek ou votre propre serveur (Ollama, LiteLLM) | votre instruction, les contenus nécessaires du document (textes, structure, pages ou parties d’image sous forme d’image), votre clé |
| Claude via votre abonnement | comme ci-dessus | Anthropic, via le programme Claude Code sur votre ordinateur ; TANGENTA n’ouvre pour cela qu’une interface sur votre propre ordinateur | comme ci-dessus |
| Recherche web de l’IA | L’IA cherche sur le web en traitant votre question. | votre moteur de recherche (votre propre serveur SearXNG ou Brave Search avec votre clé), les pages web publiques que l’IA consulte | termes de recherche, consultation des pages |
| Recherche d’images | votre recherche et le défilement vers d’autres résultats | Wikimedia Commons, Openverse, Icons8 ; avec votre clé Pixabay, Unsplash, Pexels, Adobe Stock, Getty Images/iStock, Magnific/Flaticon | terme de recherche, langue, votre clé le cas échéant ; téléchargement des aperçus et de l’image choisie ; pour Unsplash, la notification de téléchargement exigée |
| Matériaux et HDRI (3D) | « Autres matériaux … » ou « Autres HDRI … » | ambientCG, Poly Haven | téléchargement du catalogue et des fichiers choisis ; terme de recherche seulement à ambientCG |
| Ouvrir depuis une adresse | « Ouvrir depuis une adresse … » ou un lien `tangenta:` | le serveur que vous indiquez (WebDAV, p. ex. ThurWiki ou SharePoint) | le document et votre connexion ; tant qu’il est ouvert, TANGENTA renouvelle le verrou toutes les 20 minutes |
| Liens | un clic sur un lien, p. ex. « TANGENTA sur le Web », « Vidéos tutoriels » ou une source de police | votre navigateur (tangenta.ch, YouTube, Google Fonts et autres) | comme toute page ouverte dans le navigateur |
| Envoyer un feedback | « Aide › Envoyer un feedback … » et votre clic sur « Envoyer » | tangenta.ch (InterSoft Networks) | type et texte du message, votre adresse e-mail si vous l’indiquez ; avec la case cochée, version, numéro de build, système d’exploitation, langue de l’interface et perspective |

TANGENTA enregistre les clés et les mots de passe uniquement sur votre ordinateur et ne les envoie qu’au service auquel ils appartiennent ; sous Windows, les mots de passe des serveurs sont conservés dans le Gestionnaire d’identification. L’interface MCP pour d’autres programmes d’IA est désactivée et, même activée, n’est accessible que depuis votre propre ordinateur.

**03** / Services

## Politiques de confidentialité des services.

Ce qu’un service fait des données qu’il reçoit relève de sa propre politique de confidentialité :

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

**04** / Ce site

## Et tangenta.ch ?

Les pages ne déposent aucun cookie et ne chargent ni scripts ni polices de tiers. Lorsqu’une page affiche une vidéo, le lecteur provient de YouTube ; YouTube (Google) reçoit alors votre adresse IP et peut déposer ses propres cookies.

**05** / Feedback

## Quand vous nous écrivez.

Avec **Aide › Envoyer un feedback …** dans le programme ou le [formulaire de feedback](https://tangenta.ch/fr/feedback.html) de ce site, vous nous envoyez un message. Sont transmis : le type (bug, souhait, compliment ou question), votre texte et, si vous l’indiquez, votre adresse e-mail. Avec la case « Joindre la version, le build et la version de Windows », s’y ajoutent le numéro de version, le numéro de build, le système d’exploitation, la langue de l’interface et la perspective ; le formulaire du site envoie à la place l’identification de votre navigateur et la langue de la page. Le dialogue et le formulaire montrent exactement ce qui sera envoyé.

Nous lisons votre message pour corriger des bugs, examiner des souhaits et vous répondre si vous avez indiqué une adresse e-mail. Il est envoyé par e-mail à l’équipe TANGENTA (InterSoft Networks) et enregistré en plus comme fichier sur le serveur de tangenta.ch, où il est supprimé après 12 mois. Nous ne le transmettons pas à des tiers et ne l’utilisons pas pour de la publicité.

Protection contre les abus sans services tiers : avant l’envoi, votre ordinateur résout une petite tâche de calcul (environ une seconde). Pour éviter que le service soit inondé, le serveur accepte au plus cinq messages par heure d’une même connexion ; pour cela, il enregistre une empreinte salée (hash) de votre adresse IP, pas l’adresse elle-même. Il n’y a ni captcha, ni cookies, ni script de tiers.

**06** / Contact

## Des questions ?

Éditeur : Roland Käser (InterSoft Networks), [intersoft-networks.ch](https://intersoft-networks.ch). Posez vos questions sur TANGENTA sur [GitHub](https://github.com/roli8200/tangenta/issues) ; les messages y sont publics. Pour nous écrire de manière confidentielle, utilisez le [formulaire de feedback](https://tangenta.ch/fr/feedback.html).

Mise à jour : 18 décembre 2026
