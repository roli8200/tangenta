# Options en détail

Ce chapitre décrit chaque page de la boîte de dialogue Options : tous les champs, leur effet et les valeurs définies par défaut. Un bref aperçu de la boîte de dialogue figure sous [La boîte de dialogue Options](13-anpassen.md#dlg-options).

- Ouvrez **Outils > Options …** (`Ctrl+J`). Certains endroits ouvrent les options directement à la bonne page, par exemple **Affichage > Aligner sur > Paramètres …**.
- Dans « Simple », vous ouvrez les options avec la roue dentée tout à droite de la barre supérieure ou avec **Fenêtre > Options …** (voir [La barre supérieure](21-einfach.md#simple-topbar)).
- En haut à gauche se trouve le champ **Rechercher dans les options** (`Ctrl+F` y place le curseur). Saisissez un ou plusieurs mots, par exemple « grille » ou « Redimensionner » : l'arborescence n'affiche plus que les pages où tous les mots apparaissent (dans les titres, libellés, listes de choix et info-bulles). La casse n'a pas d'importance, les tréma non plus (« groesse », « grosse » et « Grösse » trouvent la même chose). Sous le champ figure le nombre de pages ou « Aucun résultat ». Les champs correspondants de la page sont surlignés. `Entrée` saute à la page suivante trouvée, `Échap` vide d'abord le champ et ne ferme la fenêtre que si le champ est vide.
- À gauche se trouve l'arborescence avec les zones **Espace de travail**, **Document** et **Global**, à droite la page sélectionnée. Une entrée sans page propre (par exemple **Texte** ou **Boîte à outils**) affiche sa première sous-page.
- `F1`, le bouton « ? » en haut à droite et **Aide** en bas ouvrent l'aide à la section de la page actuellement affichée.
- Les modifications ne s'appliquent qu'avec **OK** ; **Annuler** les rejette. Font exception les boutons qui exécutent eux-mêmes une action, comme **Ajouter un cadre de page** ou les boutons des barres d'outils personnalisées.
- Les champs grisés correspondent à des fonctions que TANGENTA ne possède pas encore ; leur info-bulle indique « Prévu dans une version ultérieure de TANGENTA ». Dans les tableaux, ils portent la mention « (pas encore fonctionnel) », de même que les quelques champs utilisables qui n'ont encore aucun effet.
- La colonne « Par défaut » indique la valeur après une nouvelle installation ou dans un nouveau document.

## Espace de travail

Ces paramètres s'appliquent à votre travail avec TANGENTA, indépendamment du document. Ils sont enregistrés pour votre utilisateur.

### Général {#opt-ws-general}

Vous définissez ici comment TANGENTA démarre, combien d'étapes il peut annuler et à quoi ressemble l'interface.

| Champ | Effet | Par défaut |
|---|---|---|
| **Démarrage** (groupe) | | |
| **Au démarrage de TANGENTA :** | **Écran d'accueil** et **Rien** : page d'accueil sans document (Nouveau, Ouvrir, fichiers récemment ouverts) ; **Nouveau document** : un document vide ; **Nouveau document à partir d'un modèle** : la boîte de dialogue des modèles ; **Ouvrir un document** : la boîte de dialogue d'ouverture ; **Ouvrir le dernier document modifié** : le dernier fichier utilisé, s'il existe encore | Nouveau document |
| **Afficher la boîte de dialogue « Nouveau document »** | **Fichier > Nouveau** affiche la boîte de dialogue « Créer un nouveau document » avec le format et le nombre de pages, de même au démarrage avec « Nouveau document » ; désactivé, un document A4 d'une page est créé immédiatement | désactivé |
| **Rechercher les nouvelles versions au démarrage** | après le démarrage, interroge GitHub (`api.github.com`) sur la dernière version publiée et signale une version plus récente ; seule la version du programme est envoyée | le choix fait dans le setup ; sans lui, désactivé jusqu'à ce que vous répondiez à la question posée une fois après le premier démarrage |
| **Perspective** (groupe) | | |
| **Perspective au démarrage :** | **Simple**, **Avancé** ou **Dernière utilisée** : la perspective dans laquelle TANGENTA démarre. Si un utilisateur n'en a encore jamais utilisé, « Dernière utilisée » applique le réglage par défaut de l'ordinateur, sinon « Avancé ». | Dernière utilisée |
| **Demander la perspective lors de la création et de l’ouverture** | demande, pour Nouveau, Ouvrir et les modèles, si vous souhaitez travailler en « Simple » ou en « Avancé » ; réactive la question après que vous avez choisi « Ne plus demander » | activé (le service informatique peut l'imposer pour tous les utilisateurs) |
| **Niveaux d'annulation** (groupe) | | |
| **Normal :** | nombre d'étapes sur lesquelles **Édition > Annuler** peut revenir (1–99999) | 150 |
| **Effets bitmap :** | (pas encore fonctionnel) | 2 |
| **Interface utilisateur** (groupe) | | |
| **Langue (Language) :** | **Comme le système**, Deutsch, English, Français, Italiano, Español, Português ou 简体中文 ; le même choix que sous **Affichage > Langue**. La langue s'applique à partir du prochain démarrage. | Comme le système |
| **Jeu de couleurs :** | **Comme le système**, **Clair** ou **Sombre** ; change immédiatement avec **OK**, sans redémarrage | Clair |
| **Centrer les boîtes de dialogue à l'affichage** | activé : les boîtes de dialogue s'ouvrent centrées sur la fenêtre principale ; désactivé : chaque boîte de dialogue s'ouvre là où vous l'avez déplacée en dernier | activé |
| **Afficher les titres des menus fixes flottants** | (pas encore fonctionnel) | activé |
| **Exécuter automatiquement les menus contextuels à une seule entrée** | (pas encore fonctionnel) | désactivé |
| **Activer les sons** | (pas encore fonctionnel) | activé |

Pour en savoir plus : [Le premier démarrage](01-erste-schritte.md#first-start), [Créer un nouveau document](01-erste-schritte.md#dlg-new-document), [Deux façons de travailler : Simple et Avancé](21-einfach.md#simple-perspectives), [Jeu de couleurs : clair ou sombre](13-anpassen.md#color-scheme).

### Affichage {#opt-ws-display}

Paramètres de l'affichage à l'écran et de la molette de la souris.

| Champ | Effet | Par défaut |
|---|---|---|
| **Épreuvage des couleurs par défaut** | (pas encore fonctionnel) | désactivé |
| **Autres contrôles** (groupe) | | |
| **Rafraîchissement interruptible** | (pas encore fonctionnel) | activé |
| **Rafraîchissement manuel** | (pas encore fonctionnel) | désactivé |
| **Utiliser une image hors écran** | (pas encore fonctionnel) | activé |
| **Défilement automatique** | (pas encore fonctionnel) | activé |
| **Afficher les info-bulles** | affiche les info-bulles lorsque la souris se trouve sur un bouton ou un champ ; désactivé, aucune n'apparaît | activé |
| **Afficher le suivi des nœuds** | (pas encore fonctionnel) | désactivé |
| **Afficher les remplissages PostScript en mode d'affichage amélioré** | (pas encore fonctionnel) | activé |
| **Bitmaps anticrénelés en affichage Amélioré** | (pas encore fonctionnel) | activé |
| **Masquer le cadre de sélection pour les outils de courbe** | (pas encore fonctionnel) | désactivé |
| **Mettre en évidence le contour des objets sélectionnés** | (pas encore fonctionnel) | désactivé |
| **Aperçu plein écran** (groupe) | | |
| **Affichage Brouillon** / **Affichage Amélioré** | (pas encore fonctionnel) | Affichage Amélioré |
| **Afficher le bord de la page** | dessine à l'écran un cadre autour de la page ; même paramètre que sous **Document > Taille de page**, il appartient au document | activé |
| **Étapes de dégradé à l'aperçu :** | (pas encore fonctionnel) | 256 |
| **Action par défaut de la molette de la souris :** | **Zoom** : la molette agrandit ou réduit autour de la position de la souris ; **Défilement** : la molette fait défiler la vue verticalement. Avec `Ctrl`, la molette fait toujours défiler horizontalement, avec `Shift` verticalement. | Zoom |

Pour en savoir plus : [L'interface](02-oberflaeche.md) et [Zoom/Panoramique](#opt-tool-zoom).

### Édition {#opt-ws-edit}

Paramètres généraux pour la modification des objets.

| Champ | Effet | Par défaut |
|---|---|---|
| **Général** (groupe) | | |
| **Angle de contrainte :** | pas auquel l'angle s'enclenche lorsque vous faites pivoter ou inclinez avec l'outil Sélecteur en maintenant la touche de contrainte enfoncée (`Ctrl` en mode classique, voir [Outil Sélecteur](#opt-tool-pick)) ; de même lorsque vous faites glisser des remplissages et des effets interactifs avec `Ctrl` (1–90 degrés) | 15,0 degrés |
| **Précision du dessin :** | (pas encore fonctionnel ; la barre d'état affiche les coordonnées avec 3 décimales) | 3 décimales |
| **Taille min. des facettes d'extrusion :** | (pas encore fonctionnel) | 1,00 mm |
| **Taille des nœuds :** | **Petite**, **Moyenne** ou **Grande** (pas encore fonctionnel) | Petite |
| **Enregistrer la taille des facettes avec le document** | (pas encore fonctionnel) | désactivé |
| **Double-cliquer pour modifier les bitmaps** | activé : un double-clic sur une image ouvre l'[Éditeur de réglage d'image](08-bitmaps.md#dlg-image-adjust) ; désactivé : le double-clic ne fait que sélectionner | activé |
| **Afficher le sens de la courbe pendant la modification** | (pas encore fonctionnel) | activé |
| **Cadre SuperClip** (groupe) | | |
| **Centrer automatiquement le nouveau contenu du cadre SuperClip :** | ce qu'il advient des objets que vous placez dans un cadre SuperClip : **Lorsque le contenu se trouve entièrement hors du cadre** – il n'est déplacé au centre du cadre que dans ce cas ; **Toujours** – toujours au centre ; **Jamais** – le contenu conserve sa position | Lorsque le contenu se trouve entièrement hors du cadre |

Pour en savoir plus : SuperClip dans le chapitre [Effets](07-effekte.md).

### Aligner sur les objets {#opt-ws-snap}

Comment les points s'alignent sur d'autres objets et sur la page lors du dessin, du déplacement et de la mise à l'échelle. **Affichage > Aligner sur > Paramètres …** ouvre directement cette page.

| Champ | Effet | Par défaut |
|---|---|---|
| **Activer l'alignement sur les objets (Alt+Z)** | active ou désactive l'alignement sur les objets, comme **Affichage > Aligner sur > Objets** (`Alt+Z`) | activé |
| **Rayon d'alignement :** | zone de capture en pixels d'écran (1–50) : distance à laquelle un point doit s'approcher pour s'aligner | 10 pixels |
| **Afficher les marques de position d'alignement** | affiche un petit carré au point d'alignement | activé |
| **Info-bulle à l'écran** | indique à côté du point d'alignement sur quoi le point s'aligne | activé |
| **Aligner sur la page** | alignement sur la page, comme **Affichage > Aligner sur > Page** | désactivé |
| Liste des types d'alignement | les coches déterminent sur quoi les points s'alignent. **Nœud**, **Bord** et **Centre** peuvent être activés et désactivés. **Intersection**, **Milieu**, **Quadrant**, **Tangente** et **Perpendiculaire** sont grisés (pas encore fonctionnels). **Ligne de base du texte** est grisée, mais fonctionne : si vous déplacez du texte, le début et la fin de ses lignes de base s'alignent. | tous activés |
| **Tout sélectionner** / **Tout désélectionner** | pose ou retire toutes les coches de la liste | |

Pour en savoir plus : [Alignement magnétique](04-objekte.md#snapping).

### Repères dynamiques {#opt-ws-dynamic-guides}

Les repères dynamiques sont des repères temporaires qui apparaissent pendant le dessin et le déplacement, selon des angles fixes, à partir des nœuds et des centres d'autres objets.

| Champ | Effet | Par défaut |
|---|---|---|
| **Activer les repères dynamiques (Alt+Maj+D)** | active ou désactive, comme **Affichage > Aligner sur > Repères dynamiques** | désactivé |
| **Aligner sur les graduations** | le long d'un repère dynamique, le point s'aligne par pas de la valeur **Espacement des graduations :** | activé |
| **Info-bulle d'angle** | l'indication au point d'alignement donne l'angle du repère | activé |
| **Espacement des graduations :** | pas le long du repère (0,1–100 mm) | 2,5 mm |
| **Info-bulle de distance** | l'indication donne la distance au point de départ en mm | activé |
| Liste des angles | les coches déterminent selon quels angles des repères apparaissent : 0°, 30°, 45°, 60°, 90°, 120°, 135°, 150° | 0°, 45°, 90°, 135° |
| **Prolonger le long du segment** | (pas encore fonctionnel) | activé |

Pour en savoir plus : [Alignement magnétique](04-objekte.md#snapping), [Repères](11-seiten-ebenen.md#guides).

### Repères d'alignement {#opt-ws-alignment-guides}

Les repères d'alignement apparaissent lors du déplacement dès que les bords ou les centres de l'objet déplacé sont alignés avec ceux d'autres objets.

| Champ | Effet | Par défaut |
|---|---|---|
| **Repères d'alignement activés (Alt+Maj+A)** | active ou désactive, comme **Affichage > Aligner sur > Repères d'alignement** | désactivé |
| **Couleur :** | couleur des lignes ; un clic ouvre le choix de la couleur | Magenta (#ff00ff) |
| **Afficher les repères d'alignement pour :** | **Cadre de sélection d'un groupe** : un groupe compte comme un tout ; **Objets individuels d'un groupe** : chaque objet d'un groupe fournit ses propres lignes | Cadre de sélection d'un groupe |
| **Alignement bord sur centre** | les centres des objets fournissent aussi des lignes, pas seulement leurs bords | activé |
| **Utiliser les marges comme repères d'alignement** | lignes supplémentaires à la distance **Marge :** à l'extérieur des bords des objets | désactivé |
| **Marge :** | distance de ces lignes de marge par rapport aux bords des objets (0–100 mm) | 5,0 mm |
| **Afficher pour :** | **Marges uniquement** : uniquement les lignes de marge ; **Marges et objet** : lignes de marge et bords des objets | Marges et objet |
| **Afficher les espacements égaux** | lors du déplacement et du redimensionnement, affiche les espacements égaux avec les objets voisins et leur cote, et y aligne l'objet ; lors du déplacement, aussi sur le centre de la page. S'applique indépendamment de l'interrupteur **Repères d'alignement activés**, dans les deux perspectives. | activé |

Pour en savoir plus : [Alignement magnétique](04-objekte.md#snapping).

### Avertissements {#opt-ws-warnings}

Prévu pour activer et désactiver certains messages d'avertissement. La liste est grisée.

| Champ | Effet | Par défaut |
|---|---|---|
| **Afficher les avertissements pour :** (liste avec coches) | Entrées : Application d'une transparence à une couleur d'accompagnement, Remplissage motif hors mode RVB, Bitmaps bichromes, Application d'effets de lentille, Distorsion trop complexe, Masque progressif, Effets sur du texte avec graphiques, Collage et importation de texte, Importation de pages en vis-à-vis, Le format de fichier cible ne prend en charge que les pages simples, Modification de repères existants (pas encore fonctionnel) | toutes activées |

### Scripts {#opt-ws-scripts}

La page s'intitule « Scripts (JavaScript) » et définit où se trouvent vos scripts et combien de temps un script peut s'exécuter.

| Champ | Effet | Par défaut |
|---|---|---|
| **Dossier des scripts :** | dossier contenant vos scripts. Vide = dossier `Skripte` dans le dossier de données du programme ; le chemin exact figure sous le champ. | vide |
| **Interrompre le script après :** | limite de temps pour une exécution de script (1–3600 secondes) | 30 secondes |

Les scripts sont écrits en JavaScript (ECMAScript 7) et agissent sur le document via l'objet `tg`. Chaque exécution constitue une étape d'annulation ; en cas d'erreur, le document reste inchangé. Les scripts n'ont accès ni aux fichiers ni au réseau. Pour en savoir plus : [Menu fixe Scripts](14-skripte.md#docker-script).

### Enregistrement {#opt-ws-save}

Sauvegarde automatique et copie de sauvegarde à l'enregistrement.

| Champ | Effet | Par défaut |
|---|---|---|
| **Sauvegarde automatique** (groupe) | | |
| **Sauvegarder automatiquement** | enregistre régulièrement les documents modifiés sous `AutoBackup_of_<name>.vek` | activé |
| **toutes les (minutes) :** | intervalle entre les sauvegardes : 1, 2, 5, 10, 15, 20, 30, 45 ou 60 minutes | 20 |
| **Dossier par défaut :** | emplacement des sauvegardes : **Dossier temporaire de l'utilisateur** ou **Dossier spécifique** (celui du champ **Dossier :**) ; si ce dossier n'existe pas, TANGENTA utilise le dossier temporaire | Dossier temporaire de l'utilisateur |
| **Dossier :** | dossier pour **Dossier spécifique** | vide |
| **Parcourir …** | choisit le dossier et règle **Dossier par défaut :** sur **Dossier spécifique** | |
| **Enregistrement du texte dans une version antérieure** (groupe) | | |
| **Conserver l'apparence du texte** / **Garder le texte modifiable** | (pas encore fonctionnel) | Conserver l'apparence du texte |
| **Demander avant d'enregistrer** | (pas encore fonctionnel) | activé |
| **Créer une copie de sauvegarde à l'enregistrement** | avant d'écraser le fichier, place la version précédente sous le nom `Backup_of_<file name>` dans le même dossier | activé |

Pour en savoir plus : section « Copies de sauvegarde » du chapitre [Premiers pas](01-erste-schritte.md).

### SuperTrace {#opt-ws-supertrace}

Paramètres de la vectorisation d'images.

| Champ | Effet | Par défaut |
|---|---|---|
| **Vectorisation rapide :** | type d'image pour **Bitmaps > Vectorisation rapide** (sans boîte de dialogue) : **Dernière utilisation** reprend le type d'image choisi en dernier dans la boîte de dialogue SuperTrace (au début Logo) ; peuvent être choisis de façon fixe **Dessin au trait**, **Logo**, **Logo détaillé**, **Clipart**, **Image de faible qualité** et **Image de haute qualité** | Dernière utilisation |
| **Performances (meilleures performances … qualité supérieure) :** | curseur 0–100 : TANGENTA réduit l'image avant la vectorisation de sorte que son plus grand côté mesure au plus 400 (curseur tout à gauche) à 1600 pixels (tout à droite). À gauche, c'est plus rapide ; à droite, plus précis. S'applique à la vectorisation rapide et à la boîte de dialogue SuperTrace. | 50 |
| **Fusion des couleurs :** | couleur obtenue par **Fusionner** dans l'onglet **Couleurs** de la boîte de dialogue SuperTrace : **Fusion des couleurs moyenne** (moyenne des couleurs, pondérée par le nombre de pixels) ou **Fusionner avec la première couleur sélectionnée** | Fusion des couleurs moyenne |

Pour en savoir plus : [SuperTrace et vectorisation rapide](08-bitmaps.md#dlg-trace), [Vectoriser un logo ou une esquisse](18-ablaeufe.md#workflow-trace).

### Modules externes {#opt-ws-plugins}

Prévu pour les dossiers d'extensions. Toute la page est grisée.

| Champ | Effet | Par défaut |
|---|---|---|
| **Dossier des modules externes :** (liste) | (pas encore fonctionnel) | vide |
| **Ajouter …** / **Retirer** | (pas encore fonctionnel) | |

### Texte > Cadres de texte courant {#opt-text-frames}

Comment les cadres de texte courant apparaissent à l'écran.

| Champ | Effet | Par défaut |
|---|---|---|
| **Afficher la liaison des cadres de texte** | pour les cadres de texte courant liés, montre la liaison d'un cadre à l'autre | activé |
| **Afficher les cadres de texte** | affiche le cadre du texte courant en tirets, uniquement à l'écran ; en rouge si le texte ne tient pas dans le (dernier) cadre | activé |
| **Agrandir et réduire les cadres de texte courant pour ajuster le texte** | (pas encore fonctionnel) | désactivé |
| **Lors de la modification, appliquer la mise en forme des cadres de texte à :** | **tous les cadres liés**, **cadres sélectionnés uniquement** ou **cadres sélectionnés et suivants** (pas encore fonctionnel) | cadres sélectionnés et suivants |
| **Rendre compatibles web tous les nouveaux cadres de texte courant** | (pas encore fonctionnel) | désactivé |

Pour en savoir plus : texte courant dans le chapitre [Texte](06-text.md).

### Texte > Polices {#opt-text-fonts}

Quelles polices la liste des polices affiche, et comment.

| Champ | Effet | Par défaut |
|---|---|---|
| **Contenu de la liste des polices** (groupe) | | |
| **Afficher les polices TrueType** | la liste contient les polices vectorielles redimensionnables (TrueType et OpenType) | activé |
| **Afficher les symboles TrueType** | la liste contient aussi les polices de symboles | activé |
| **Afficher les polices Type 1** | (pas encore fonctionnel) | activé |
| **Afficher les symboles Type 1** | (pas encore fonctionnel) | activé |
| **Afficher uniquement les polices du document** | la liste n'affiche que les polices déjà présentes dans les textes et les tableaux du document | désactivé |
| **Menu flottant avec exemple de police à côté de la liste des polices** | (pas encore fonctionnel) | désactivé |
| **Menu déroulant des styles de police disponibles** | (pas encore fonctionnel) | activé |
| **Utiliser la police pour afficher le nom de la police** | la liste affiche chaque nom de police dans sa propre police | activé |
| **Nombre de polices récemment utilisées :** | ce nombre de polices utilisées en dernier figure en tête de la liste (0–20) | 5 |
| **Correspondance des polices :** | **Ne pas utiliser le catalogue de polices** ou **Utiliser le catalogue de polices à l'ouverture** (pas encore fonctionnel) | Utiliser le catalogue de polices à l'ouverture |
| **Correspondance des polices PANOSE …** | (pas encore fonctionnel) | |

> **Astuce :** Si le document est lié à un CI qui n'autorise pas les polices hors CI, la liste n'affiche que les polices du CI, indépendamment de ces paramètres (voir [Verrous et règles](17-ci-projekte.md#ci-rules)).

### Texte > Vérification orthographique {#opt-text-spelling}

Comment TANGENTA signale les fautes d'orthographe et propose des corrections.

| Champ | Effet | Par défaut |
|---|---|---|
| **Effectuer la vérification orthographique automatique** | souligne en rouge les mots inconnus pendant la modification | activé |
| **Visibilité des erreurs :** | **Afficher les erreurs dans tous les cadres de texte** : également dans les autres textes ; **Afficher les erreurs uniquement dans le cadre de texte sélectionné** : uniquement dans le texte que vous êtes en train de modifier | Afficher les erreurs uniquement dans le cadre de texte sélectionné |
| **Afficher (suggestions orthographiques) :** | nombre maximal de suggestions dans le menu contextuel et dans la boîte de dialogue Vérification orthographique (1–50) | 10 |
| **Ajouter les corrections à la Correction rapide** | si vous choisissez une suggestion dans le menu contextuel, la correction est ajoutée sous la forme `faux=correct` au **Texte de remplacement :** de la correction rapide | désactivé |
| **Afficher les erreurs ignorées** | les mots que vous avez ignorés avec **Tout ignorer** (menu contextuel) ou **Ignorer tout** (boîte de dialogue) restent soulignés en gris | activé |

Le dictionnaire suit la langue définie sous [Texte > Correction rapide](#opt-text-quickcorrect). Un clic droit sur un mot souligné en rouge affiche des suggestions ; **Texte > Vérification orthographique …** (`Ctrl+F12`) vérifie tout le document. Pour en savoir plus : [Vérifier l'orthographe](06-text.md#dlg-spell).

### Texte > Correction rapide {#opt-text-quickcorrect}

La correction rapide améliore le texte pendant la saisie.

| Champ | Effet | Par défaut |
|---|---|---|
| **Mettre une majuscule à la première lettre des phrases** | met en majuscule la première lettre après la fin d'une phrase | désactivé |
| **Corriger deux majuscules consécutives en début de mot** | « TAngenta » devient « Tangenta » | activé |
| **Mettre une majuscule aux noms des jours** | les jours de la semaine commencent par une majuscule | activé |
| **Créer automatiquement les liens hypertexte** | transforme en [liens](04-objekte.md#links), pendant la saisie, les adresses web (`www.…`, `https://…`) et les adresses e-mail dès qu'elles sont suivies d'une espace ou d'une fin de paragraphe | activé |
| **Langue :** | **Allemand (Suisse)**, **Allemand (Allemagne)**, **Anglais** ou **Français** ; détermine aussi le dictionnaire de la vérification orthographique | Allemand (Suisse) |
| **Remplacer les guillemets droits par des guillemets typographiques** | pendant la saisie, remplace les guillemets droits par les caractères des quatre champs situés en dessous | activé |
| **Utiliser des guillemets droits après les chiffres** | laisse droits les guillemets placés directement après des chiffres (signes de pouce et de minute) | activé |
| **Simples : ouvrant** | caractère du guillemet simple ouvrant | ‹ |
| **Simples : fermant** | caractère du guillemet simple fermant | › |
| **Doubles : ouvrant** | caractère du guillemet double ouvrant | « |
| **Doubles : fermant** | caractère du guillemet double fermant | » |
| **Remplacer le texte lors de la frappe** | pendant la saisie, remplace les abréviations selon la liste **Texte de remplacement :** | activé |
| **Texte de remplacement :** | entrées de la forme `ancien=nouveau`, séparées par un point-virgule ou un saut de ligne, p. ex. `pex=p. ex.;cdt=Cordialement` | vide |

Pour en savoir plus : correction rapide dans le chapitre [Texte](06-text.md).

### Boîte à outils > Cote {#opt-tool-dimension}

Valeurs par défaut du texte de cote des nouvelles cotes.

| Champ | Effet | Par défaut |
|---|---|---|
| **Style :** | **Décimal** ou **Fractionnaire** | Décimal |
| **Précision :** | nombre de décimales du texte de cote : `0`, `0.0`, `0.00` ou `0.000` | 0.00 |
| **Unités :** | unité du texte de cote : mm, cm, m, in, pt, px, pc, km ou ft | mm |
| **Préfixe :** | texte placé avant la valeur de cote | vide |
| **Suffixe :** | texte placé après la valeur de cote | vide |

La police et le contour de la cote proviennent des valeurs par défaut du texte artistique et des contours. L'échelle du dessin définie sous **Document > Règles** s'applique aussi au texte de cote. Pour en savoir plus : [Cote](03-werkzeuge.md#tool-dimension), [Règles](11-seiten-ebenen.md#rulers).

### Boîte à outils > Reconnaissance de formes {#opt-tool-shape-recognition}

Paramètre du dessin intelligent (`Shift+S`).

| Champ | Effet | Par défaut |
|---|---|---|
| **Délai :** | curseur 0,10–10,00 secondes : durée pendant laquelle vous pouvez continuer à dessiner après avoir relâché le bouton, avant que la forme soit reconnue | 1,00 seconde |

Pour en savoir plus : Dessin intelligent sous [Dessiner des courbes](03-werkzeuge.md#tool-curve).

### Boîte à outils > Main levée/Bézier {#opt-tool-freehand}

Comment un trait à main levée devient une courbe. Les valeurs en pixels sont des pixels d'écran.

| Champ | Effet | Par défaut |
|---|---|---|
| **Lissage à main levée :** | curseur 0–100 : intensité du lissage du trait ; plus de lissage donne moins de nœuds | 50 |
| **Seuil d'angle :** | à partir de quelle cassure un angle est conservé (1–10 pixels) ; des valeurs plus petites donnent plus d'angles | 5 pixels |
| **Seuil de ligne droite :** | écart maximal autorisé entre la courbe et le trait dessiné (1–10 pixels) | 5 pixels |
| **Jonction auto. :** | si un trait se termine aussi près de son début ou, lors du prolongement d'une courbe, de l'autre extrémité de celle-ci, la courbe est fermée (0–20 pixels) | 5 pixels |

Pour en savoir plus : [Dessiner des courbes](03-werkzeuge.md#tool-curve).

### Boîte à outils > Outil Sélecteur {#opt-tool-pick}

Comportement de l'outil Sélecteur.

| Champ | Effet | Par défaut |
|---|---|---|
| **Curseur en croix** | affiche à la position de la souris un réticule en pointillés sur toute la zone de dessin | désactivé |
| **Considérer tous les objets comme remplis** | un clic à l'intérieur sélectionne aussi les objets sans remplissage | activé |
| **Déplacement et transformation** (groupe) | | |
| **Redessiner les objets complexes** | pendant le glissement, l'objet lui-même apparaît au nouvel emplacement après le **Délai :** ; avant cela, et sans cette option, seul un contour bleu apparaît | activé |
| **Délai :** | temps d'attente correspondant (0–10 secondes) | 0,5 seconde |
| **Touches Ctrl et Maj** (groupe) | | |
| **Classique : Ctrl = contrainte, Maj = modifier à partir du centre** | `Ctrl` contraint (déplacement uniquement horizontal ou vertical, angle par pas de l'[Angle de contrainte](#opt-ws-edit)), `Shift` modifie à partir du centre ; `Ctrl`+clic sélectionne un objet à l'intérieur d'un groupe | sélectionné |
| **Standard Windows : Ctrl = dupliquer/conserver l'original, Maj = contrainte** | `Ctrl` au relâchement dépose une copie et laisse l'original en place, `Shift` contraint, `Alt` modifie à partir du centre | |

Pour en savoir plus : [Sélecteur](03-werkzeuge.md#tool-pick).

### Boîte à outils > Outil Ellipse {#opt-tool-ellipse}

Valeurs par défaut des nouvelles ellipses. La barre de propriétés de l'outil Ellipse règle les mêmes valeurs.

| Champ | Effet | Par défaut |
|---|---|---|
| **Ellipse** / **Secteur** / **Arc** | type de la nouvelle ellipse : ellipse fermée, secteur ou arc ouvert | Ellipse |
| **Angle de départ :** | début du secteur et de l'arc (−360 à 360 degrés) | 0,0 degré |
| **Angle de fin :** | fin du secteur et de l'arc (−360 à 360 degrés) | 270,0 degrés |
| **Sens anti-horaire** / **Sens horaire** | sens de parcours de l'angle de départ vers l'angle de fin | Sens anti-horaire |

Pour en savoir plus : [Ellipse](03-werkzeuge.md#tool-ellipse).

### Boîte à outils > Outil Gomme {#opt-tool-eraser}

Valeurs par défaut de l'outil Gomme.

| Champ | Effet | Par défaut |
|---|---|---|
| **Épaisseur :** | largeur de la pointe de la gomme (0,01–100 mm) | 1,00 mm |
| **Réduire automatiquement les nœuds des objets obtenus** | les bords des objets gommés reçoivent moins de nœuds ; désactivé, ils suivent la trace plus fidèlement | activé |

Pour en savoir plus : [Rognage, Couteau, Gomme](03-werkzeuge.md#tool-crop).

### Boîte à outils > Outil Rectangle {#opt-tool-rectangle}

Valeurs par défaut des nouveaux rectangles.

| Champ | Effet | Par défaut |
|---|---|---|
| **Type d'angle :** | **Arrondi**, **Festonné** ou **Chanfrein** | Arrondi |
| **Angles du rectangle :** | rayon d'angle pour les quatre angles (0–1000 mm) | 0,0 mm |
| **Mettre les angles à l'échelle** | si vous modifiez la taille d'un rectangle, les angles grandissent ou rétrécissent avec lui ; désactivé, ils conservent leur rayon. S'applique à tous les rectangles. | activé |

Pour en savoir plus : [Rectangle](03-werkzeuge.md#tool-rectangle).

### Boîte à outils > Outil Tableau {#opt-tool-table}

Valeurs par défaut des nouveaux tableaux et de la touche Tab dans les tableaux.

| Champ | Effet | Par défaut |
|---|---|---|
| **Lignes :** | lignes d'un nouveau tableau (1–99) | 3 |
| **Colonnes :** | colonnes d'un nouveau tableau (1–99) | 4 |
| **Lors de la modification d'un tableau, la touche Tab permet de :** | **Insérer une tabulation dans le texte** ou **Passer à la cellule suivante** | Passer à la cellule suivante |
| **Ordre de tabulation :** | **De gauche à droite, de haut en bas** ou **De droite à gauche, de haut en bas** | De gauche à droite, de haut en bas |

Pour en savoir plus : [Tableau](03-werkzeuge.md#tool-table).

### Boîte à outils > Outil Connecteur {#opt-tool-connector}

Valeurs par défaut des connecteurs.

| Champ | Effet | Par défaut |
|---|---|---|
| **Utiliser les points d'ancrage géométriques comme points d'alignement** | les extrémités d'un connecteur s'alignent non seulement sur les angles, les milieux des côtés et le centre d'un objet, mais aussi sur ses nœuds | activé |
| **Distance des lignes par rapport aux objets :** | distance entre la ligne et les objets reliés pour les nouveaux connecteurs (0–100 mm) ; modifiable individuellement dans la barre de propriétés | 8,0 mm |

Pour en savoir plus : [Connecteur](03-werkzeuge.md#tool-connector).

### Boîte à outils > Remplissage maillé {#opt-tool-mesh}

Valeur par défaut du maillage créé lorsque vous cliquez dans un objet avec l'outil Remplissage maillé.

| Champ | Effet | Par défaut |
|---|---|---|
| **Nombre de colonnes :** | colonnes du maillage (1–50) | 2 |
| **Nombre de lignes :** | lignes du maillage (1–50) | 2 |

Pour en savoir plus : [Remplissage maillé](03-werkzeuge.md#tool-mesh).

### Boîte à outils > Couteau {#opt-tool-knife}

Ce qu'il advient des parties que le couteau découpe.

| Champ | Effet | Par défaut |
|---|---|---|
| **Conserver comme un seul objet** | les deux parties restent un seul objet (une courbe) ; désactivé, deux objets sont créés | désactivé |
| **Fermer automatiquement l'objet** | les parties deviennent des surfaces fermées ; désactivé, elles restent des courbes ouvertes sans bord de coupe | activé |

Pour en savoir plus : [Rognage, Couteau, Gomme](03-werkzeuge.md#tool-crop).

### Boîte à outils > Papier millimétré {#opt-tool-graph-paper}

Valeur par défaut de l'outil Papier millimétré ; il crée un groupe de rectangles de même taille.

| Champ | Effet | Par défaut |
|---|---|---|
| **Nombre de cellules (largeur) :** | cellules côte à côte (1–99) | 4 |
| **Nombre de cellules (hauteur) :** | cellules les unes sous les autres (1–99) | 3 |

Pour en savoir plus : [Polygone, Étoile, Spirale, Papier millimétré](03-werkzeuge.md#tool-polygon).

### Boîte à outils > Spirale {#opt-tool-spiral}

Valeurs par défaut des nouvelles spirales ; la barre de propriétés règle les mêmes valeurs.

| Champ | Effet | Par défaut |
|---|---|---|
| **Symétrique** / **Logarithmique** | **Symétrique** : spires d'écartement égal ; **Logarithmique** : les spires s'écartent vers l'extérieur | Symétrique |
| **Nombre de révolutions :** | spires de la spirale (1–100) | 4 |
| **Expansion :** | curseur 1–100, uniquement pour les spirales logarithmiques : plus la valeur est élevée, plus les spires s'écartent rapidement | 100 |

Pour en savoir plus : [Polygone, Étoile, Spirale, Papier millimétré](03-werkzeuge.md#tool-polygon).

### Boîte à outils > Cote angulaire {#opt-tool-angular-dimension}

Valeurs par défaut du texte de cote des nouvelles cotes angulaires.

| Champ | Effet | Par défaut |
|---|---|---|
| **Précision :** | nombre de décimales : `0`, `0.0`, `0.00` ou `0.000` | 0.00 |
| **Unités :** | **°** (degrés), **Radians** ou **Grades** | ° |
| **Préfixe :** | texte placé avant la valeur de cote | vide |
| **Suffixe :** | texte placé après la valeur de cote | vide |

Comme pour la [Cote](#opt-tool-dimension), la police et le contour proviennent des valeurs par défaut du texte artistique et des contours. Pour en savoir plus : [Cote](03-werkzeuge.md#tool-dimension).

### Boîte à outils > Zoom/Panoramique {#opt-tool-zoom}

Bouton droit de la souris, niveau de zoom 100 % et molette de la souris.

| Champ | Effet | Par défaut |
|---|---|---|
| **Bouton droit de la souris pour l'outil Zoom :** | clic droit avec l'outil Zoom : **Zoom arrière** (moitié de l'agrandissement) ou **Menu contextuel** | Zoom arrière |
| **Bouton droit de la souris pour l'outil 'Panoramique' :** | même chose pour l'outil Panoramique : **Zoom arrière** ou **Menu contextuel** | Zoom arrière |
| **Zoom relatif à 1:1** | 100 % affiche la page en taille réelle, calculée à partir de la densité de pixels de l'écran ; désactivé, 100 % correspond à une résolution de 96 dpi | activé |
| **Centrer sur la souris lors du zoom avec la molette** | après chaque palier de zoom avec la molette, l'endroit situé sous la souris passe au centre de la fenêtre | désactivé |
| **Étalonner les règles …** | ouvre une boîte de dialogue avec une règle de 0 à 10 cm. Tenez une vraie règle contre l'écran et réglez la taille (10–400 %) de sorte que les centimètres correspondent. Après **OK** dans les deux boîtes de dialogue, la valeur s'applique à tous les documents. | 100 % |

Pour en savoir plus : [Étalonner les règles](11-seiten-ebenen.md#rulers), [Zoom et Panoramique](03-werkzeuge.md#tool-zoom).

### Personnalisation > Palette de couleurs {#opt-palette}

Prévu pour l'affichage de la palette de couleurs. Toute la page est grisée.

| Champ | Effet | Par défaut |
|---|---|---|
| **Mettre à jour automatiquement la palette du document** | (pas encore fonctionnel) | activé |
| **Nombre maximal de lignes de palette en mode ancré :** | (pas encore fonctionnel) | 1 |
| **Bordures larges** | (pas encore fonctionnel) | désactivé |
| **Grands échantillons** | (pas encore fonctionnel) | désactivé |
| **Afficher la case « Aucune couleur »** | (pas encore fonctionnel) | activé |
| **Bouton droit de la souris :** | **Menu contextuel** ou **Définir la couleur de contour** (pas encore fonctionnel) | Définir la couleur de contour |

### Personnalisation > Application {#opt-application}

Prévu pour une interface transparente. Toute la page est grisée.

| Champ | Effet | Par défaut |
|---|---|---|
| **Rendre l'interface utilisateur transparente** | (pas encore fonctionnel) | désactivé |
| **Barres de commandes** | (pas encore fonctionnel) | désactivé |
| **Menus fixes** | (pas encore fonctionnel) | désactivé |
| **Interface utilisateur avec informations de couleur** | (pas encore fonctionnel) | désactivé |
| **Niveau de transparence :** | (pas encore fonctionnel) | 0 % |

**Autres pages de l'espace de travail**, décrites en détail dans d'autres chapitres :

- **Personnalisation > Barres de commandes** : [Barres d'outils personnalisées](13-anpassen.md#dlg-customize-toolbars)
- **Personnalisation > Commandes** : [Modifier les raccourcis](13-anpassen.md#dlg-shortcuts)

## Document

Ces paramètres appartiennent au document actif et sont enregistrés avec lui ; un autre document a ses propres valeurs.

### Général {#opt-doc-general}

Paramètres de base, mode d'affichage et distance de duplication du document.

| Champ | Effet | Par défaut |
|---|---|---|
| **Paramètres de base** (groupe) | | |
| **Remplir les courbes ouvertes** | les courbes ouvertes affichent aussi leur remplissage ; désactivé, TANGENTA ne remplit que les parties fermées d'une courbe | désactivé |
| **Convertir automatiquement tous les bitmaps pour les effets bitmap** | (pas encore fonctionnel) | activé |
| **Mode d'affichage :** | **Brouillon**, **Amélioré**, **Fil de fer simple**, **Fil de fer**, **Normal** ou **Pixels**, comme les modes d'affichage du menu **Affichage** ; l'impression et l'exportation se font toujours en pleine qualité | Amélioré |
| **Distance de duplication** (groupe) | | |
| **Horizontal :** / **Vertical :** | décalage des duplicatas et des clones par rapport à l'original (−1000 à 1000 mm) ; même valeur que dans la barre de propriétés lorsque rien n'est sélectionné | 5,00 mm / 5,00 mm |
| **Couleurs** (groupe) | | |
| **Mode couleur par défaut :** | **RVB** ou **CMJN** (pas encore fonctionnel) | RVB |

TANGENTA travaille en RVB ; les images en couleur sont calculées en interne avec 16 bits par canal. Pour en savoir plus sur les modes d'affichage, consultez le chapitre [L'interface](02-oberflaeche.md).

### Taille de page {#opt-doc-page-size}

Taille, orientation, résolution et fond perdu des pages.

| Champ | Effet | Par défaut |
|---|---|---|
| **Taille et orientation** (groupe) | | |
| **Taille :** | **Personnalisé**, **A3**, **A4**, **A5**, **A6**, **Lettre US** ou **Légal US** ; un format définit la largeur et la hauteur tout en conservant l'orientation portrait ou paysage | format de la page active |
| **Largeur :** / **Hauteur :** | dimensions de la page (1–10000 mm) ; si elles ne correspondent à aucun format, **Taille :** passe sur **Personnalisé** | dimensions de la page active |
| **Portrait** / **Paysage** | intervertit la largeur et la hauteur si nécessaire | |
| **Appliquer la taille à la page active uniquement** | la nouvelle taille ne s'applique qu'à la page active ; sans coche, à toutes les pages | désactivé |
| **Afficher le bord de la page** | dessine à l'écran un cadre autour de la page | activé |
| **Ajouter un cadre de page** | crée immédiatement (et non seulement avec **OK**) un rectangle exactement aussi grand que la page active et placé sur elle | |
| **Résolution** (groupe) | | |
| **Résolution de rendu :** | résolution pour l'exportation bitmap et pour les images RAW sans résolution propre (72–2400 DPI) ; également la valeur par défaut de **Convertir en bitmap** | 300 DPI |
| **Fond perdu** (groupe) | | |
| **Fond perdu :** | largeur du fond perdu autour de la page (0–100 mm) ; s'applique à l'affichage ci-dessous et à la prédéfinition de repères **Zone de fond perdu** | 0,0 mm |
| **Afficher la zone de fond perdu** | affiche le fond perdu à l'écran sous la forme d'une ligne rouge en tirets autour de la page | désactivé |

Pour en savoir plus : [Pages](11-seiten-ebenen.md#pages), [PDF prêt à imprimer pour l'imprimerie](18-ablaeufe.md#workflow-print-pdf).

### Mise en page {#opt-doc-layout}

Comment les pages sont placées sur les feuilles, comment les pages en vis-à-vis apparaissent et comment l'affichage multipage dispose les pages.

| Champ | Effet | Par défaut |
|---|---|---|
| **Mise en page :** | **Pleine page** (une page par feuille), **Livre** et **Livret** (2 pages côte à côte), **Carte chevalet** (2 l'une sous l'autre), **Pli latéral** et **Pli supérieur** (4 chacun), **Pli parallèle** (3 côte à côte). En dessous figurent la largeur et la hauteur d'une page et le nombre de pages par feuille, à côté un aperçu de la feuille. Avec **OK**, chaque page prend la taille d'un champ de la feuille ; à l'impression, TANGENTA répartit les pages sur les feuilles. | Pleine page |
| **Pages en vis-à-vis** | affiche à côté de la page active sa page partenaire, uniquement à l'écran ; un clic sur la deuxième page en fait la page active | désactivé |
| **Livre : imprimer les objets qui passent la reliure sur les deux pages** | les objets qui dépassent la reliure apparaissent aussi sur la page voisine, dans le PDF et à l'impression | désactivé |
| **Commencer par :** | répartition des pages en vis-à-vis : **Page de droite** – la page 1 est seule à droite, puis suivent 2 et 3, 4 et 5 … ; **Page de gauche** – 1 et 2, 3 et 4 … | Page de droite |
| **Affichage multipage** (groupe) | | |
| **Afficher toutes les pages en même temps** | active l'affichage multipage, comme **Affichage > Affichage multipage** | désactivé |
| **Disposition :** | **Grille**, **Horizontal** ou **Vertical** | Grille |
| **Colonnes :** | pages par rangée dans la disposition en grille (1–50) | 4 |
| **Espacement entre les pages :** | espace entre les pages (0–1000 mm) | 40,0 mm |

Pour en savoir plus : affichage multipage dans le chapitre [Pages, calques et repères](11-seiten-ebenen.md), [Vue livre](11-seiten-ebenen.md#book-view), [Imprimer](12-dateien.md#dlg-print), [Brochure en piqûre à cheval](18-ablaeufe.md#workflow-booklet).

### Arrière-plan {#opt-doc-background}

Une couleur ou une image comme arrière-plan de toutes les pages.

| Champ | Effet | Par défaut |
|---|---|---|
| **Aucun arrière-plan** / **Uni** / **Bitmap** | type d'arrière-plan : aucun (la page reste blanche), une couleur ou une image | Aucun arrière-plan |
| **Couleur :** | couleur pour **Uni** ; un clic ouvre le choix de la couleur | Blanc (#ffffff) |
| **Bitmap :** | affiche le fichier image choisi, « (incorporé) » si l'image est contenue dans le document | vide |
| **Parcourir …** | choisit une image (PNG, JPEG, TIFF, BMP, WebP) et passe à **Bitmap** | |
| **Source :** | **Lié** : le document mémorise le chemin du fichier image ; **Incorporé** : avec **OK**, l'image est placée dans le document et enregistrée avec lui | Incorporé |
| **Taille personnalisée (sinon taille par défaut, en mosaïque)** | l'image est répétée en mosaïque à la taille **H :** × **V :** ; sans coche, à sa taille par défaut (selon la résolution du fichier image, 96 dpi si elle n'est pas indiquée) | désactivé |
| **H :** / **V :** | largeur et hauteur d'une tuile (0–10000 mm) | 0,0 mm |
| **Conserver les proportions** | avec **Taille personnalisée** : **V :** suit **H :** selon les proportions du fichier image (V n'est alors qu'un affichage), l'image n'est pas déformée | activé |
| **Imprimer et exporter l'arrière-plan** | l'arrière-plan apparaît aussi à l'impression et à l'exportation ; désactivé, uniquement à l'écran | activé |

### Repères {#opt-doc-guides}

La page **Repères** active et désactive les repères et définit leurs couleurs. Les sous-pages contiennent les listes des différents repères.

| Champ | Effet | Par défaut |
|---|---|---|
| **Afficher les repères** | comme **Affichage > Repères** | activé |
| **Aligner sur les repères** | comme **Affichage > Aligner sur > Repères** | désactivé |
| **Couleur par défaut des repères :** | couleur des repères | Bleu (#0000ff) |
| **Couleur par défaut des repères prédéfinis :** | couleur des repères issus des [Prédéfinitions](#opt-doc-guides-presets) | Vert (#008000) |

Pour en savoir plus : [Repères](11-seiten-ebenen.md#guides).

### Repères > Horizontal {#opt-doc-guides-horizontal}

Créer, déplacer et supprimer des repères horizontaux à l'aide de valeurs numériques. Les modifications de la liste s'appliquent avec **OK**.

| Champ | Effet | Par défaut |
|---|---|---|
| Champ de position | position du repère en mm, mesurée depuis le bord supérieur de la page | |
| **Sur cette page uniquement** | le repère ne s'applique qu'à la page active, sinon à toutes les pages ; la liste indique alors « (cette page uniquement) » | désactivé |
| Liste | tous les repères horizontaux ; un clic sur une entrée reprend ses valeurs dans les champs | |
| **Ajouter** | crée un repère avec les valeurs saisies | |
| **Déplacer** | donne au repère sélectionné les valeurs saisies | |
| **Supprimer** | supprime le repère sélectionné | |
| **Tout supprimer** | supprime tous les repères horizontaux | |
| **Afficher les repères** / **Aligner sur les repères** | comme sur la page [Repères](#opt-doc-guides) | activé / désactivé |

### Repères > Vertical {#opt-doc-guides-vertical}

Créer, déplacer et supprimer des repères verticaux à l'aide de valeurs numériques. Les modifications de la liste s'appliquent avec **OK**.

| Champ | Effet | Par défaut |
|---|---|---|
| Champ de position | position du repère en mm, mesurée depuis le bord gauche de la page | |
| **Sur cette page uniquement** | le repère ne s'applique qu'à la page active, sinon à toutes les pages ; la liste indique alors « (cette page uniquement) » | désactivé |
| Liste | tous les repères verticaux ; un clic sur une entrée reprend ses valeurs dans les champs | |
| **Ajouter** | crée un repère avec les valeurs saisies | |
| **Déplacer** | donne au repère sélectionné les valeurs saisies | |
| **Supprimer** | supprime le repère sélectionné | |
| **Tout supprimer** | supprime tous les repères verticaux | |
| **Afficher les repères** / **Aligner sur les repères** | comme sur la page [Repères](#opt-doc-guides) | activé / désactivé |

### Repères > Repères (inclinés) {#opt-doc-guides-slanted}

La sous-page **Repères** contient les repères inclinés. Les modifications de la liste s'appliquent avec **OK**.

| Champ | Effet | Par défaut |
|---|---|---|
| **X :** / **Y :** | un point par lequel passe le repère, en mm depuis le bord gauche ou le bord supérieur de la page | |
| **Angle :** | angle du repère (−360 à 360 degrés, dans le sens anti-horaire) | |
| **Sur cette page uniquement** | le repère ne s'applique qu'à la page active, sinon à toutes les pages | désactivé |
| Liste | tous les repères inclinés sous la forme « (x, y) angle° » ; un clic sur une entrée reprend ses valeurs dans les champs | |
| **Ajouter**, **Déplacer**, **Supprimer**, **Tout supprimer** | comme pour [Horizontal](#opt-doc-guides-horizontal) ; **Tout supprimer** supprime tous les repères inclinés | |

Un repère horizontal ou vertical apparaît dans la liste **Horizontal** ou **Vertical**.

### Repères > Prédéfinitions {#opt-doc-guides-presets}

Jeux de repères prêts à l'emploi pour les marges, les colonnes et les grilles.

| Champ | Effet | Par défaut |
|---|---|---|
| **Prédéfinitions standard** / **Prédéfinitions personnalisées** | indique si ce sont les jeux de la liste qui s'appliquent ou les valeurs du groupe **Personnalisé** | Prédéfinitions standard |
| Liste avec coches | **Marges d'un centimètre** : à 10 mm à l'intérieur des bords de la page ; **Zone de fond perdu** : à la distance du fond perdu à l'extérieur de la page (sans fond perdu, 3,175 mm) ; **Bords de page** : sur les bords de la page ; **Zone imprimable** : 4,233 mm à l'intérieur des bords de la page ; **Bulletin à trois colonnes** : marge de 12,7 mm et trois colonnes espacées de 6,35 mm ; **Grille de base** : tous les 25,4 mm dans les deux directions ; **Origine de la grille (coin supérieur gauche)** : un repère vertical et un repère horizontal passant par le coin supérieur gauche de la page. Avec **Prédéfinitions personnalisées**, seule la coche **Grille de base** compte. | toutes désactivées |
| **Personnalisé** (groupe) | s'applique avec **Prédéfinitions personnalisées** | |
| **Marges :** | repères à cette distance à l'intérieur des bords de la page (0 = aucun) | 12,70 mm |
| **Colonnes :** | divise la zone entre les marges en ce nombre de colonnes (1–50) | 3 |
| **Gouttière :** | distance entre les colonnes | 5,00 mm |
| **Grille horizontale (avec « Grille de base ») :** | uniquement si **Grille de base** est cochée : distance entre les lignes verticales de la grille | 25,40 mm |
| **Grille verticale :** | également uniquement avec **Grille de base** : distance entre les lignes horizontales de la grille | 25,40 mm |
| **Appliquer la prédéfinition** | insère dans les listes les repères de la prédéfinition choisie, avec les valeurs de cette page ; ils sont créés avec **OK**, **Annuler** les rejette | |

### Enregistrement {#opt-doc-save}

Prévu pour l'optimisation du fichier enregistré. Tous les champs sont grisés.

| Champ | Effet | Par défaut |
|---|---|---|
| **Enregistrer l'échange de présentation (CMX)** | (pas encore fonctionnel) | désactivé |
| **Optimisation des fichiers :** | | |
| **Utiliser la compression des bitmaps** | (pas encore fonctionnel) | activé |
| **Utiliser la compression des objets graphiques** | (pas encore fonctionnel) | activé |
| **Motifs de remplissage :** | **Enregistrer les motifs de remplissage avec le fichier** ou **Reconstruire les motifs de remplissage à l'ouverture du fichier** (pas encore fonctionnel) | Enregistrer les motifs de remplissage avec le fichier |
| **Mélanges et extrusions :** | **Enregistrer avec le fichier** ou **Recréer à l'ouverture du fichier** (pas encore fonctionnel) | Recréer à l'ouverture du fichier |

Les fichiers TANGENTA (`.vek`) sont des archives ZIP ; les images y sont stockées sans modification.

### Exportation HTML {#opt-doc-html}

Prévu pour **Fichier > Publier sur le Web : HTML …**. Tous les champs sont grisés.

| Champ | Effet | Par défaut |
|---|---|---|
| **Tolérance de position :** | (pas encore fonctionnel) | 0 |
| **Espace blanc dans l'image :** | (pas encore fonctionnel) | 100 |
| **Positionner l'espace blanc :** | (pas encore fonctionnel) | 4 |
| **Image map : client** | (pas encore fonctionnel) | activé |
| **Image map : serveur** | (pas encore fonctionnel) | désactivé |
| **NCSA** / **CERN** | (pas encore fonctionnel) | NCSA |

**Autres pages de la zone Document**, décrites en détail dans d'autres chapitres :

- **Étiquette** : [Étiquettes](12-dateien.md#labels)
- **Grille** : [Grille](11-seiten-ebenen.md#grid)
- **Règles** : [Règles](11-seiten-ebenen.md#rulers)

## Global

Paramètres de l'ensemble du programme. Ils sont enregistrés pour votre utilisateur.

### Impression {#opt-print}

Valeurs par défaut pour **Fichier > Imprimer …** et **Fichier > Aperçu avant impression …**.

| Champ | Effet | Par défaut |
|---|---|---|
| **Style d'impression par défaut :** | actuellement une seule entrée : **TANGENTA par défaut** | TANGENTA par défaut |
| **Imprimer par défaut uniquement la page actuelle** | la boîte de dialogue d'impression sélectionne d'emblée la page active, l'aperçu avant impression n'affiche que la page active | désactivé |

Les étiquettes (**Document > Étiquette**) et les mises en page comme **Livre** sont réparties sur les feuilles à l'impression. Pour en savoir plus : [Imprimer](12-dateien.md#dlg-print), [Imprimer sur votre propre imprimante](18-ablaeufe.md#workflow-print).

### Impression > Compatibilité des pilotes {#opt-print-driver}

Comment la feuille est placée sur le papier de l'imprimante.

| Champ | Effet | Par défaut |
|---|---|---|
| **Tout le texte en graphiques** | (pas encore fonctionnel) | désactivé |
| **Utiliser le découpage logiciel pour les remplissages** | (pas encore fonctionnel) | désactivé |
| **Sortir les bitmaps par blocs de 64 Ko** | (pas encore fonctionnel) | désactivé |
| **Envoyer les courbes de Bézier et les segments au pilote** | (pas encore fonctionnel) | désactivé |
| **Envoyer des bandes au pilote** | (pas encore fonctionnel) | désactivé |
| **L'imprimante peut adapter les formats de page du document** | TANGENTA règle le papier de l'imprimante sur la taille de la feuille ; désactivé, il centre la feuille sur le papier défini et la réduit si nécessaire | désactivé |

Le texte est toujours imprimé sous forme de courbes ; les autres options concernent d'anciens pilotes d'imprimante Windows et n'ont aucun effet dans TANGENTA.

### Effets bitmap {#opt-bitmap-effects}

Valeurs par défaut des boîtes de dialogue avec aperçu sous **Effets > Ajuster** et **Effets > Correction**.

| Champ | Effet | Par défaut |
|---|---|---|
| **Mode d'aperçu à l'ouverture :** | vue par laquelle l'aperçu commence : **Plein écran** et **Résultat seul** montrent le résultat, **Avant/après** l'original à gauche et le résultat à droite, **Dernière utilisation** la vue que vous avez choisie en dernier dans l'une de ces boîtes de dialogue | Dernière utilisation |
| **Afficher les dernières valeurs utilisées dans les champs de saisie** | les curseurs d'une boîte de dialogue commencent avec les valeurs que vous y avez appliquées en dernier avec **OK** | désactivé |

Dans chaque boîte de dialogue, l'aperçu peut être changé sous l'image. Pour en savoir plus : section « Boîtes de dialogue avec aperçu » du chapitre [Bitmaps](08-bitmaps.md).

### Filtres {#opt-filters}

Vue d'ensemble des formats que TANGENTA peut importer.

| Champ | Effet | Par défaut |
|---|---|---|
| **Réinitialiser** | (pas encore fonctionnel) | |

TANGENTA peut importer tous les formats d'image de Qt (PNG, JPEG, TIFF 16 bits, WebP, GIF, BMP …) et les données brutes d'appareil photo (NEF, CR2, CR3, ARW, DNG, RAF, ORF …). Pour en savoir plus : [Formats de fichier](12-dateien.md#formats).

### Filtres > Associer {#opt-associate}

Quels types de fichier sont associés à TANGENTA sous Windows.

| Champ | Effet | Par défaut |
|---|---|---|
| Liste avec coches : **VEK (TANGENTA)**, **SVG (Scalable Vector Graphics)**, **NEF (données brutes Nikon)**, **PNG** | Si vous modifiez les coches, TANGENTA réenregistre les types de fichier avec **OK**. Les fichiers VEK s'ouvrent ensuite dans TANGENTA par un double-clic ; les autres types apparaissent dans l'Explorateur sous « Ouvrir avec », sans remplacer le programme par défaut actuel. | VEK uniquement |

Sous macOS et Linux, la liste est grisée : le paquet de l'application ou le fichier desktop (`tangenta.desktop`) y associe les types de fichier ; sous macOS, le Finder choisit d'autres programmes sous **Lire les informations > Ouvrir avec**.

### Couleur {#opt-color}

Prévu pour les couleurs d'accompagnement. Tous les champs sont grisés.

| Champ | Effet | Par défaut |
|---|---|---|
| **Palette de tons directs par défaut :** | (pas encore fonctionnel) | Aucune (RVB uniquement) |
| **Couleurs PANTONE :** | (pas encore fonctionnel) | Aucune |
| **Afficher la boîte de dialogue « Sélectionner une palette de couleurs »** | (pas encore fonctionnel) | activé |

### Recherche d'images {#opt-image-search}

Clés API pour les archives de la recherche d'images. Wikimedia Commons, Openverse et Icons8 (petits PNG) fonctionnent sans clé. Un champ vide signifie : l'archive n'est pas interrogée. Les clés restent en local dans les paramètres de votre utilisateur et restent masquées même pendant la saisie ; l'info-bulle d'un champ indique d'où provient la clé.

| Champ | Effet | Par défaut |
|---|---|---|
| **Icons8:** | clé de developers.icons8.com ; elle permet d'obtenir les icônes en SVG et pas seulement en petits PNG | vide |
| **Magnific / Flaticon :** | clé de magnific.com/developers/dashboard ; Flaticon utilise la même clé. Magnific facture l'API séparément de l'abonnement. | vide |
| **Pixabay:** | clé du compte Pixabay sous « Documentation → API » | vide |
| **Unsplash:** | « Access Key » d'une application de unsplash.com/oauth/applications | vide |
| **Pexels:** | clé de pexels.com/api | vide |
| **Adobe Stock:** | clé de l'Adobe Developer Console ; uniquement des aperçus avec filigrane | vide |
| **Getty Images:** | clé de developers.gettyimages.com ; uniquement des aperçus avec filigrane | vide |
| **iStock:** | clé distincte, même interface que Getty ; uniquement des aperçus avec filigrane | vide |
| **Tester** (à côté de chaque champ) | vérifie la clé du champ, même si elle n'est pas encore enregistrée, par une petite recherche d'essai, sans rien télécharger ; le résultat s'affiche en dessous avec ✔ ou ✘ | |

Pour en savoir plus : [Recherche d'images](10-bildersuche.md#dlg-image-search).

### 3D {#opt-3d}

Avec quoi le lanceur de rayons calcule les objets 3D.

| Champ | Effet | Par défaut |
|---|---|---|
| **Calcul avec :** | **Automatique** choisit la méthode la plus rapide disponible sur cet ordinateur ; peuvent être choisis de façon fixe **CUDA** (NVIDIA), **Vulkan**, **Direct3D 11**, **OpenGL**, **Metal** et **Processeur**. Le processeur fonctionne toujours et calcule la même image, mais plus lentement. | Automatique |
| **Vérifier les cartes graphiques** | affiche en dessous les méthodes de calcul que TANGENTA trouve sur cet ordinateur | |

Pour en savoir plus : [3D réelle](07-effekte.md#docker-3d).

### Recherche web {#opt-web-search}

Avec quoi l'assistant IA effectue ses recherches sur le Web.

| Champ | Effet | Par défaut |
|---|---|---|
| **Service de recherche :** | **SearXNG (serveur personnel)**, un métamoteur de recherche libre sur votre propre serveur, ou **Brave Search API**, un service avec sa propre clé | SearXNG (serveur personnel) |
| **Adresse SearXNG :** | adresse de votre serveur SearXNG ; dans son `settings.yml`, l'entrée `json` doit figurer sous `search > formats` | `http://127.0.0.1:8888` |
| **Clé SearXNG (si requise) :** | nécessaire uniquement si votre serveur en exige une ; masquée | vide |
| **Clé Brave :** | clé de api-dashboard.search.brave.com (avec un quota gratuit) ; masquée | vide |
| **Tester** | vérifie le service de recherche choisi avec les valeurs de la boîte de dialogue, même si elles ne sont pas encore enregistrées ; le résultat s'affiche en dessous avec ✔ ou ✘ | |

Pour en savoir plus : [Assistant IA](09-ki.md#docker-ai).

**Autres pages de la zone Global**, décrites en détail dans d'autres chapitres :

- **Modèles** : [Dossiers de modèles](12-dateien.md#template-folders)
- **QR-facture** : [QR-facture](13-anpassen.md#dlg-options-qrbill)
- **IA** : [Accès IA](09-ki.md#dlg-ai-accounts)
- **MCP** : [Interface MCP pour programmes externes](09-ki.md#dlg-mcp)
