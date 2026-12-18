# Questions fréquentes

Vous trouverez ici des réponses aux questions courantes et de l'aide lorsque quelque chose ne fonctionne pas comme prévu.

## Installation et démarrage

### Windows affiche « Windows a protégé votre ordinateur »

Les paquets d'installation de TANGENTA ne sont pas encore signés. Windows SmartScreen affiche donc un avertissement lors de la première exécution du programme d'installation.

1. Dans le message, cliquez sur **Informations complémentaires**.
2. Cliquez sur **Exécuter quand même**.

Téléchargez TANGENTA uniquement depuis https://tangenta.ch ou depuis la page GitHub du projet. Le fichier `SHA256SUMS-<version>.txt` vous permet de vérifier que le fichier téléchargé n'a pas été modifié.

### macOS refuse d'ouvrir TANGENTA

La version Mac n'a pas encore été notariée par Apple. macOS refuse donc le premier lancement.

1. Ouvrez **Réglages Système > Confidentialité et sécurité**.
2. Faites défiler vers le bas et cliquez sur **Ouvrir quand même** à côté de la remarque concernant TANGENTA.

Vous pouvez aussi supprimer l'attribut de quarantaine dans le Terminal :

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

Ensuite, TANGENTA démarre normalement. L'installation est décrite dans le chapitre [Premiers pas](01-erste-schritte.md).

### L'interface s'affiche dans la mauvaise langue

TANGENTA suit la langue de votre système ; s'il ne prend pas en charge cette langue, il s'affiche en anglais. Choisissez la langue sous **Affichage > Langue** (en allemand : Ansicht > Sprache). Elle prend effet au prochain démarrage du programme. Voir [Personnaliser](13-anpassen.md).

### Les icônes et les barres sont trop petites ou trop grandes

Réglez un autre niveau sous **Affichage > Taille de l'interface** (70% à 200%) ou choisissez « Adapter à la taille de l'écran ». La modification prend effet après un redémarrage.

### Comment être informé des nouvelles versions ?

**Aide > Rechercher une nouvelle version …** interroge GitHub (`api.github.com`) sur la dernière version publiée. Si l'option « Rechercher les nouvelles versions au démarrage » est activée sous **Outils > Options > Espace de travail > Général**, TANGENTA effectue cette vérification à chaque démarrage. Seule la version du programme est envoyée ; comme pour toute requête, GitHub voit votre adresse IP. Vous choisissez dans le setup si TANGENTA recherche de lui-même ; sans ce choix, TANGENTA pose la question une fois après le premier démarrage (voir [Nouvelles versions](01-erste-schritte.md#setup-updatecheck)). **Aide > À propos de TANGENTA …** affiche la version installée.

### Comment modifier plus tard les polices, les modèles de documents ou les modèles d'IA ? (Windows)

Ouvrez **Paramètres > Applications > TANGENTA > Modifier** et choisissez **Modifier** dans le setup. Les onglets **Modèles d’IA**, **Polices** et **Gabarits** (les modèles de documents) montrent ce qui est installé ; cochez ou décochez les cases et cliquez sur **Appliquer**. Si le setup n'a pas conservé de copie de lui-même, il demande le setup de la version installée ou le télécharge. Voir [Modifier, réparer ou supprimer plus tard](01-erste-schritte.md#setup-maintenance).

## IA

### Le champ d'accès IA est grisé

Cela concerne la boîte de dialogue **Bitmaps > Optimiser l'image avec l'IA …**. La sélection de l'accès et le bouton de requête sont grisés, et en dessous figure « Pas encore d'accès IA approprié. ».

Cause : vous avez seulement configuré l'accès « Claude (abonnement via Claude Code) ». Cet accès fonctionne avec l'Assistant IA, mais ne peut pas transmettre d'images. La retouche d'image nécessite un accès avec sa propre clé API :

- Pour « L'IA retouche l'image », un accès à OpenAI ou à Google Gemini.
- Pour « L'IA propose des valeurs de réglage », n'importe quel accès avec une clé API (par exemple Claude, OpenAI, Gemini ou Ollama).

Pour en configurer un :

1. Dans la boîte de dialogue, cliquez sur **Configurer …**. Cela ouvre **Outils > Options > Global > IA**.
2. Cliquez sur **Nouveau …**, choisissez le fournisseur et saisissez votre clé API.
3. Vérifiez l'accès avec **Tester** et fermez les options avec OK.

Le fournisseur vous facture selon l'utilisation. Les détails se trouvent dans les chapitres [Assistant IA](09-ki.md#dlg-ai-accounts) et [Bitmaps](08-bitmaps.md#dlg-ai-image).

> **Astuce :** Le détourage local dans l'**Assistant de détourage** (**Détourer avec l'IA**, « Local, au pixel près (hors ligne) ») ne nécessite pas d'accès IA.

### L'Assistant IA signale que Claude Code n'est pas installé ou pas connecté

L'accès « Claude (abonnement via Claude Code) » utilise le programme Claude Code avec votre abonnement Claude (Pro ou Max).

1. Installez Claude Code (claude.com/claude-code).
2. Ouvrez **Outils > Options > Global > IA**, sélectionnez l'accès et cliquez sur **Se connecter**. La connexion a lieu dans une fenêtre séparée et dans le navigateur.
3. Cliquez ensuite sur **Tester**.

Si TANGENTA ne trouve pas Claude Code, saisissez le chemin dans le champ « Chemin de Claude Code : ». Si le champ est vide, TANGENTA effectue lui-même la recherche (PATH, npm, `~/.local/bin`).

[Vidéo : configurer et utiliser l'IA dans TANGENTA : logo, texte et photo sur demande](https://www.youtube.com/watch?v=38FLp_RBsBg)

### Puis-je annuler ce que l'IA a modifié ?

Oui. Un seul `Ctrl+Z` annule tout ce que l'Assistant IA modifie dans une réponse. Si vous ne voulez pas qu'il apporte de modifications, décochez la case « peut modifier » dans la fenêtre IA. La valeur par défaut se trouve sous **Outils > Options > Global > IA** : « L'IA peut modifier le document (valeur par défaut dans la fenêtre IA) ».

## Images

### Le détourage local signale « ONNX Runtime est introuvable »

Le détourage local nécessite la bibliothèque ONNX Runtime (version 1.16 ou ultérieure). À partir de la version 0.93, elle est incluse dans les paquets pour Windows, Linux (.deb et Flatpak) et les Mac avec puce Apple. Si elle manque malgré tout, TANGENTA signale : « ONNX Runtime est introuvable. » Cela concerne :

- **Les Mac avec processeur Intel** : le paquet officiel d'ONNX Runtime ne contient pas de version pour eux. Installez ONNX Runtime vous-même, par exemple via Homebrew, de façon que `libonnxruntime.dylib` puisse être trouvée.
- **Les versions compilées soi-même** : installez ONNX Runtime via votre gestionnaire de paquets, de façon que `libonnxruntime.so.1` puisse être trouvée.
- **Un autre emplacement** : définissez la variable d'environnement `VEK_ONNXRUNTIME` avec le chemin complet de la bibliothèque avant de démarrer TANGENTA.

L'Assistant de détourage et la retouche d'image par IA fonctionnent aussi sans ONNX Runtime.

Lors de la première utilisation du détourage local, TANGENTA télécharge en outre une fois le modèle de détourage (environ 224 MB) et vous le demande au préalable. Voir [Bitmaps](08-bitmaps.md#dlg-cutout).

### Les fichiers EPS ou PostScript ne s'ouvrent pas

Pour les fichiers EPS, PS et les anciens fichiers AI, TANGENTA utilise le programme Ghostscript. Il est inclus dans les paquets Windows. Sous Linux et macOS, installez Ghostscript vous-même, par exemple avec `sudo apt install ghostscript` ou via Homebrew. Si TANGENTA signale « Impossible de démarrer Ghostscript. », il manque ou ne se trouve pas dans le chemin de recherche.

### Le détourage ou l'augmentation de la résolution prend beaucoup de temps

Ces modèles d'IA calculent sur votre ordinateur. Sur une carte graphique, ils sont bien plus rapides que sur le processeur. Vérifiez sous **Outils > Options > Global > IA** le champ **Carte graphique pour les modèles d’IA :** ; **Automatique** choisit la carte dédiée dotée du plus de mémoire (voir [Carte graphique pour les modèles d'IA](09-ki.md#ai-gpu)). Si la barre d'état signale qu'un modèle continue de calculer sur le processeur, la mémoire de la carte ne suffit pas pour ce modèle. Pour **Augmenter la résolution avec l’IA**, choisissez **Rapide** si vous n'avez pas de carte graphique : c'est environ dix fois plus rapide que **Meilleure qualité (photos)**.

### Une capture d'écran collée est plus petite que prévu

TANGENTA réduit les grandes images du presse-papiers à la taille de la page lors du collage. Mettez ensuite l'image à l'échelle à la taille souhaitée. Voir [Presse-papiers](02-oberflaeche.md#clipboard).

## Utilisation

### Une touche comme Espace ou les touches fléchées ne fonctionne pas

Ces touches ne fonctionnent que lorsque la zone de dessin a le focus. Si le curseur se trouve dans un champ de la barre de propriétés ou d'un menu fixe, la touche appartient à ce champ. Cliquez une fois dans la zone de dessin et réessayez.

Pendant la saisie d'un texte, les touches appartiennent aussi à l'outil Texte. Passez d'abord à l'outil Sélecteur.

### Des menus, des outils et des menus fixes manquent

Vous travaillez probablement dans la perspective « Simple ». Elle n'affiche que des menus courts, la barre latérale et la barre contextuelle. Cliquez en haut à droite, à côté des menus, sur le bouton **Simple** et choisissez **Avancé**, ou cliquez dans un menu sur **Toutes les commandes : passer à « Avancé »**. Votre document reste tel quel. Les raccourcis clavier fonctionnent d'ailleurs dans les deux perspectives. Voir [Travailler simplement](21-einfach.md#simple-perspectives).

### Un menu fixe a disparu

Affichez-le de nouveau via **Fenêtre > Menus fixes**. Si plusieurs menus fixes sont empilés sous forme d'onglets, cliquez sur l'onglet vertical au bord droit.

### Un champ des options est grisé

Les champs grisés correspondent à des fonctions que TANGENTA ne possède pas encore. Leur info-bulle indique « Prévu dans une version ultérieure de TANGENTA ».

### La fenêtre principale ne réagit pas pendant que les options sont ouvertes

C'est voulu : tant que **Outils > Options** est ouvert, seules les barres d'outils personnalisées restent utilisables, afin que vous puissiez y faire glisser des commandes. Fermez les options avec OK ou Annuler.

### Combien d'étapes puis-je annuler ?

150 par défaut. Vous définissez ce nombre sous **Outils > Options > Espace de travail > Général** dans le champ « Normal : ».

## Fichiers et paramètres

### Où trouver mes sauvegardes automatiques ?

TANGENTA sauvegarde les documents modifiés toutes les 20 minutes sous le nom `AutoBackup_of_<name>.vek`, par défaut dans le dossier temporaire de votre utilisateur. À l'enregistrement, il place en outre la version précédente à côté du fichier sous le nom `Backup_of_<file name>`. Vous réglez les deux sous **Outils > Options > Espace de travail > Enregistrement**.

### Où TANGENTA enregistre-t-il ses paramètres ?

Les paramètres (options, raccourcis, barres d'outils personnalisées, positions des fenêtres, langue, taille de l'interface, accès IA et clés API) sont enregistrés pour chaque utilisateur :

| Système | Emplacement |
|---|---|
| Windows | Registre sous `HKEY_CURRENT_USER\Software\Tangenta\Tangenta` |
| macOS | `~/Library/Preferences/com.tangenta.Tangenta.plist` |
| Linux | `~/.config/Tangenta/Tangenta.conf` |
| Linux, Flatpak | `~/.var/app/ch.tangenta.Tangenta/config/Tangenta/Tangenta.conf` |

D'autres fichiers se trouvent dans le dossier de données de l'utilisateur : le dossier des scripts `Skripte`, le dictionnaire personnel `benutzerwoerterbuch.txt`, les traits personnalisés du Média artistique et l'historique de l'Assistant IA.

| Système | Dossier de données |
|---|---|
| Windows | `%APPDATA%\Tangenta\Tangenta` |
| macOS | `~/Library/Application Support/Tangenta/Tangenta` |
| Linux | `~/.local/share/Tangenta/Tangenta` |

Le modèle de détourage est stocké dans le dossier de données local, dans le sous-dossier `models` (sous Windows `%LOCALAPPDATA%\Tangenta\Tangenta\models`).

> **Attention :** Les clés API sont enregistrées dans ces paramètres. Ne partagez pas les fichiers de paramètres.

### Comment rétablir les paramètres par défaut de TANGENTA ?

Quittez TANGENTA et supprimez l'entrée de registre ou le fichier de paramètres mentionné ci-dessus. Au prochain démarrage, TANGENTA commence avec les valeurs par défaut. Cela supprime aussi les raccourcis personnalisés, les barres d'outils et les accès IA.

Il est plus simple de ne réinitialiser que les raccourcis : **Outils > Options > Espace de travail > Personnalisation > Commandes**, onglet Raccourcis clavier, **Tout réinitialiser**.

### Les fichiers .vek ne s'ouvrent pas par un double-clic ?

Sous Windows, vous associez les types de fichier sous **Outils > Options > Global > Filtres > Associer**. Cocher « VEK (TANGENTA) » fait de TANGENTA le programme par défaut pour les fichiers `.vek`. SVG, NEF et PNG apparaissent dans l'Explorateur sous « Ouvrir avec », sans remplacer le programme par défaut existant. Sous macOS et Linux, le paquet de l'application ou le fichier desktop attribue les types de fichier.

### L'Explorateur n'affiche pas d'aperçu des fichiers .vek ?

Sous Windows, le setup configure les miniatures et le volet de visualisation (dans l'Explorateur `Alt+P`) pour les dessins `.vek` et les modèles `.vte`. Les deux affichent l'image d'aperçu que TANGENTA écrit dans le fichier à l'enregistrement. Les fichiers sans image d'aperçu, par exemple ceux créés par des scripts, affichent « Aucun aperçu enregistré » dans le volet de visualisation ; ouvrez-les et enregistrez-les une fois avec TANGENTA.

### Quelles options de ligne de commande existe-t-il ?

`tangenta --help` affiche les options sans ouvrir de fenêtre :

| Appel | Effet |
|---|---|
| `tangenta fichier …` | ouvre les fichiers (y compris les liens `tangenta:`) |
| `tangenta --mcp` ou `--mcp=PORT` | active l'[interface MCP](09-ki.md#dlg-mcp) |
| `tangenta --template-refresh …` | outil pour les modèles : recalculer l'image d'aperçu, écrire un rapport ; sans fenêtre |
| `tangenta --install-fonts`, `--remove-fonts`, `--apply-fonts` | installer ou supprimer des polices (pour le setup) |

TANGENTA signale une option inconnue et se ferme, au lieu de la traiter comme un nom de fichier.

### Puis-je ouvrir des fichiers CorelDRAW ?

Oui. **Fichier > Ouvrir …** lit les fichiers CDR et CMX sous forme de courbes et de texte modifiables. Voir [Fichiers](12-dateien.md#cdr).

## Aide supplémentaire

- Vidéos tutorielles : https://tangenta.ch/tutorials.html
- Signaler des erreurs et faire des suggestions : **Aide > Envoyer un avis …** (voir [Envoyer un avis](00-index.md#dlg-feedback)), https://tangenta.ch/feedback.html ou https://github.com/roli8200/tangenta/issues
