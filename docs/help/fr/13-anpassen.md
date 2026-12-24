# Personnaliser

Vous pouvez adapter TANGENTA à votre façon de travailler : paramètres de la boîte de dialogue Options, barres d'outils personnalisées, raccourcis personnalisés, langue de l'interface, jeu de couleurs clair ou sombre et taille des icônes et des barres.

## La boîte de dialogue Options {#dlg-options}

Chaque page de la boîte de dialogue est décrite avec tous ses champs dans le chapitre [Options en détail](20-optionen.md) ; `F1` et **?** y mènent directement.

Ouvrez **Outils > Options …** (`Ctrl+J`). À gauche se trouve une arborescence de pages ; à droite, la page sélectionnée avec un titre bleu. En bas se trouvent les boutons OK, Annuler et Aide.

- **OK** applique toutes les modifications ; **Annuler** les rejette.
- Les champs grisés correspondent à des fonctions que TANGENTA ne possède pas encore. Leur info-bulle indique « Prévu dans une version ultérieure de TANGENTA ».
- De nombreux endroits du programme ouvrent les options directement à la page correspondante, par exemple **Affichage > Aligner sur > Paramètres …**, un double-clic sur le coin entre les règles ou le bouton ⚙ de la fenêtre IA.

<!-- Image: Options dialog with the tree expanded, Workspace > General page -->

L'arborescence comporte trois grandes zones.

### Espace de travail

Paramètres qui s'appliquent à votre travail avec TANGENTA, indépendamment du document.

| Page | Contenu |
|---|---|
| Général | comportement au démarrage, boîte de dialogue « Nouveau document », nombre de niveaux d'annulation, langue, jeu de couleurs (clair ou sombre), centrage des boîtes de dialogue, recherche de nouvelles versions au démarrage |
| Affichage | info-bulles, aperçu plein écran avec bord de page, action par défaut de la molette (zoom ou défilement) |
| Édition | contrainte d'angle (15 degrés par défaut), modification des bitmaps par double-clic, comportement des nouveaux cadres SuperClip |
| Aligner sur les objets | alignement activé ou désactivé (`Alt+Z`), rayon d'alignement, marqueurs, info-bulle à l'écran, alignement sur la page, modes d'alignement nœud, bord et centre |
| Repères dynamiques | activés ou désactivés (`Alt+Shift+D`), graduations, espacement, liste des angles |
| Repères d'alignement | activés ou désactivés (`Alt+Shift+A`), couleur, groupes ou objets individuels, marges |
| Avertissements | liste des messages d'avertissement |
| Scripts | dossier des scripts et limite de temps pour les scripts (voir [Scripts](14-skripte.md)) |
| Enregistrement | sauvegarde automatique et intervalle, dossier des sauvegardes, copie de sauvegarde à l'enregistrement |
| SuperTrace | type d'image pour la vectorisation rapide, performances ou qualité, fusion des couleurs (voir [Bitmaps](08-bitmaps.md#dlg-trace)) |
| Modules externes | réservé aux dossiers de modules externes |
| Texte | cadres de texte de paragraphe, polices, vérification orthographique, correction rapide (voir [Texte](06-text.md)) |
| Boîte à outils | paramètres des outils : Cote, Reconnaissance de formes, Main levée/Bézier, Outil Sélecteur, Outil Ellipse, Outil Gomme, Outil Rectangle, Outil Tableau, Outil Connecteur, Remplissage maillé, Couteau, Papier millimétré, Spirale, Cote angulaire, Zoom/Panoramique |
| Personnalisation | Barres de commandes, Commandes (raccourcis), Palette de couleurs, Application |

> **Astuce :** Sous **Boîte à outils > Outil Sélecteur**, vous choisissez le comportement de `Ctrl` et `Shift` lors du glissement : « Classique » (Ctrl = contrainte, Maj = à partir du centre) ou « Standard Windows » (Ctrl = dupliquer l'original, Maj = contrainte).

### Document

Paramètres propres au document actif.

| Page | Contenu |
|---|---|
| Général | remplir les courbes ouvertes, mode d'affichage, distance de duplication |
| Taille de page | taille et orientation, bord de page, résolution de rendu, fond perdu |
| Mise en page | Page entière, Livre, Brochure, Carte tente, Pli latéral ou Pli supérieur, Pli parallèle ; pages en vis-à-vis |
| Étiquette | papier normal ou planche d'étiquettes (voir [Étiquettes](12-dateien.md#labels)) |
| Arrière-plan | pas d'arrière-plan, couleur unie ou bitmap |
| Repères | afficher les repères et s'y aligner, couleurs ; sous-pages Horizontal, Vertical, Repères (inclinés) et Prédéfinitions |
| Grille | grille du document, grille de lignes de base, grille de pixels |
| Règles | distance de décalage des touches fléchées (plus grande avec `Shift`, plus petite avec `Ctrl`), unités, origine, graduations, échelle du dessin |
| Enregistrement | optimisation du fichier enregistré |
| Exportation HTML | paramètres pour **Fichier > Publier sur le Web : HTML …** |

Pour plus d'informations, consultez les chapitres [Pages et calques](11-seiten-ebenen.md) et [Fichiers](12-dateien.md).

### Global

Paramètres de l'ensemble du programme.

| Page | Contenu |
|---|---|
| Impression | style d'impression par défaut, impression de la page active uniquement ; sous-page Compatibilité des pilotes |
| Effets bitmap | méthode d'aperçu des effets bitmap, dernières valeurs utilisées |
| QR-facture | créancier (compte et adresse) pour la QR-facture suisse, monnaie et langue des nouvelles QR-factures (voir [ci-dessous](#dlg-options-qrbill)) |
| Filtres | formats d'image pris en charge ; sous-page Associer (associer des types de fichier à TANGENTA, sous Windows) |
| Couleur | couleurs d'accompagnement (prévu) |
| Recherche d'images | clés API des archives d'images, avec test (voir [Recherche d'images](10-bildersuche.md)) |
| IA | accès IA, valeur par défaut pour « peut modifier », chemin vers Claude Code (voir [Assistant IA](09-ki.md#dlg-ai-accounts)) |
| Recherche web | le service de recherche de l'IA : SearXNG ou Brave Search |

### Mon adresse {#opt-global-me}

La page **Global > Mon adresse** contient votre adresse d'expéditeur (nom ou société, rue et numéro, NPA et localité). Elle figure sur les étiquettes d'expéditeur dans « Simple » (voir [Étiquettes](21-einfach.md#simple-labels)). Sans indications, c'est le créancier de la QR-facture qui est utilisé.

### QR-facture {#dlg-options-qrbill}

La page **Global > QR-facture** contient les données qu'une QR-facture suisse requiert à votre sujet en tant que créancier. Elles s'appliquent à toute QR-facture avec **Créancier depuis les options** – celles nouvellement insérées et celles issues de modèles comme **Facture et offre (avec section paiement QR)**. Le fonctionnement de la QR-facture elle-même est décrit sous [QR-facture suisse](07-effekte.md#dlg-qrbill).

| Champ | Contenu |
|---|---|
| **Compte (IBAN ou QR-IBAN) :** | IBAN de Suisse ou du Liechtenstein, 21 caractères ; saisi avec ou sans espaces, présenté en blocs de quatre lorsque vous quittez le champ |
| **Nom :** | titulaire du compte (entreprise ou nom), 70 caractères au plus |
| **Rue et numéro :** | séparés, comme l'exige la norme depuis novembre 2025 (adresse structurée) |
| **NPA et localité :** | numéro postal sans indicatif de pays (8000, et non CH-8000), localité 35 caractères au plus |
| **Pays :** | code à deux lettres, par exemple CH, LI ou DE (CH par défaut) |
| **Monnaie :** | CHF ou EUR pour les QR-factures nouvellement insérées |
| **Langue de la section paiement :** | **Langue de la page** ou une langue fixe : allemand, français, italien, anglais, romanche – pour les QR-factures nouvellement insérées |

TANGENTA vérifie pendant la saisie avec les mêmes règles que la QR-facture : un champ erroné ou manquant reçoit un cadre rouge, et les raisons figurent en dessous (par exemple « Le chiffre de contrôle de l’IBAN est faux »). « ✔ Complet et valable » signifie que tout est correct. Avec une **QR-IBAN**, une remarque apparaît : les factures avec ce compte exigent une référence QR et la monnaie CHF ; les nouvelles QR-factures règlent donc d'emblée le type de référence sur la référence QR.

- Les données ne s'appliquent qu'avec **OK**. Ensuite, toutes les QR-factures avec **Créancier depuis les options** suivent immédiatement, y compris dans les documents ouverts.
- Elles restent en local, liées à votre utilisateur. Les documents enregistrés en contiennent une copie, afin qu'un autre ordinateur sans données propres affiche la même facture ; s'il a ses propres données, ce sont celles-ci qui s'appliquent.
- Les QR-factures existantes conservent leur monnaie et leur langue ; ces deux valeurs par défaut ne s'appliquent qu'à l'insertion.
- Le bouton **Enregistrer dans les options** de la boîte de dialogue de la QR-facture remplit également cette page.

## Barres d'outils personnalisées {#dlg-customize-toolbars}

Placez les commandes fréquemment utilisées sur vos propres barres d'outils. Toutes les commandes de menu peuvent y être placées, y compris les outils.

[Vidéo : les bases de TANGENTA pour débutants : tous les outils importants en un seul cours](https://www.youtube.com/watch?v=Gho-_xoUqXM)

### Créer une barre d'outils

1. Ouvrez **Outils > Options > Espace de travail > Personnalisation > Barres de commandes**.
2. Dans la zone « Barres d'outils personnalisées », cliquez sur **Nouveau …**.
3. Saisissez un nom et confirmez avec OK.

La nouvelle barre apparaît en haut de la fenêtre principale, sur sa propre rangée. Tant qu'elle est vide, elle affiche l'indication « Faites glisser des commandes ici ».

Dans la zone « Barres d'outils personnalisées », vous pouvez aussi :

- afficher ou masquer une barre avec sa case à cocher
- renommer une barre avec **Renommer …**
- supprimer une barre avec **Supprimer** (avec confirmation)

### Ajouter des commandes

1. Les options étant ouvertes, passez à la page **Espace de travail > Personnalisation > Commandes**.
2. En haut à gauche, choisissez le groupe : un menu comme « Fichier » ou « Disposition », « Boîte à outils » pour les outils, ou « Décalage » pour les commandes des touches fléchées.
3. Faites glisser une commande de la liste vers votre barre d'outils. Une ligne noire indique où elle sera insérée.

Une commande apparaît au plus une fois sur une même barre. Si vous la faites glisser une deuxième fois, TANGENTA se contente de la déplacer.

![Options, page Commandes, une commande glissée vers une barre d'outils personnalisée](img/dlg-options-commands.png)

### Organiser, séparateurs, retirer

Tant que la boîte de dialogue Options est ouverte, les barres d'outils personnalisées sont en mode édition et entourées d'une bordure bleue en tirets. Le reste de la fenêtre principale est verrouillé pendant ce temps.

- **Déplacer** : faites glisser un bouton vers une autre position sur la même barre ou vers une autre barre personnalisée.
- **Retirer** : faites glisser le bouton hors de la barre et déposez-le n'importe où.
- **Clic droit sur un bouton** : « Insérer un séparateur avant » ou « Retirer de la barre ».
- **Clic droit sur une zone vide de la barre** : « Ajouter un séparateur ».

Lorsque les options ne sont pas ouvertes, les boutons fonctionnent normalement. Maintenez `Alt` enfoncée pour déplacer un bouton ou le faire glisser hors de la barre.

### Déplacer les barres

Chaque barre d'outils personnalisée possède une poignée à son début. Faites glisser la poignée pour ancrer la barre à un autre bord de la fenêtre ou pour la laisser flotter librement. TANGENTA mémorise le contenu et la position des barres.

## Modifier les raccourcis {#dlg-shortcuts}

Chaque commande de menu, chaque outil et les commandes de décalage par touches fléchées peuvent avoir leur propre raccourci. Les affectations par défaut figurent dans le chapitre [Raccourcis clavier](15-tastenkuerzel.md).

1. Ouvrez **Outils > Options > Espace de travail > Personnalisation > Commandes**.
2. En haut à gauche, choisissez le groupe, puis la commande dans la liste.
3. À droite, passez à l'onglet **Raccourcis clavier**.
4. Cliquez dans le champ « Nouvelle touche de raccourci : » et appuyez sur la combinaison de touches souhaitée.
5. Sous « Actuellement affecté à : », vous voyez si le raccourci appartient déjà à une autre commande.
6. Cliquez sur **Affecter**.
7. Fermez les options avec OK.

Un raccourci n'appartient toujours qu'à une seule commande. Si vous affectez un raccourci déjà utilisé, la commande précédente le perd.

Autres boutons de l'onglet Raccourcis clavier :

- **Supprimer** retire le raccourci de la commande sélectionnée. La liste « Touches de raccourci actuelles : » affiche le raccourci actuel.
- **Tout réinitialiser** rétablit tous les raccourcis à leurs valeurs par défaut.

Les autres onglets :

- **Général** affiche la brève description de la commande (« Aide de l'info-bulle : ») et l'endroit où elle se trouve (« Actuellement disponible dans : »), y compris vos barres d'outils personnalisées.
- **Apparence** affiche le titre et l'icône de la commande.

> **Attention :** Les raccourcis de la zone de dessin comme `Space` et les touches fléchées ne fonctionnent que lorsque la zone de dessin a le focus. Dans les champs et les listes des menus fixes, ces touches conservent leur signification habituelle.

## Langue de l'interface

TANGENTA parle Deutsch, English, Français, Italiano, Español, Português et 简体中文 (chinois simplifié). Sauf si vous en décidez autrement, il suit la langue de votre système ; si TANGENTA ne prend pas en charge cette langue, il s'affiche en anglais.

1. Choisissez **Affichage > Langue**. Dans chaque langue, le nom du menu comporte aussi « (Language) », afin que vous le trouviez même dans une langue que vous ne connaissez pas.
2. Choisissez une langue ou « Comme le système ».
3. La nouvelle langue prend effet au prochain démarrage du programme. TANGENTA demande s'il doit redémarrer immédiatement. S'il y a des modifications non enregistrées, il demande avant de redémarrer.

Vous trouvez le même choix sous **Outils > Options > Espace de travail > Général** dans le champ « Langue (Language) : ».

> **Astuce :** La langue de la vérification orthographique en est indépendante. Elle se règle sous **Outils > Options > Espace de travail > Texte > Correction rapide** dans le champ « Langue : ».

## Jeu de couleurs : clair ou sombre {#color-scheme}

TANGENTA peut afficher son interface en clair (comme jusqu'ici) ou en sombre. Le mode sombre ménage les yeux quand la lumière est faible et fait mieux ressortir le dessin.

1. Ouvrez **Outils > Options > Espace de travail > Général**.
2. Dans le champ « Jeu de couleurs : », choisissez l'une des possibilités :

| Entrée | Effet |
|---|---|
| Comme le système | suit le réglage du système d'exploitation (sous Windows : **Paramètres > Personnalisation > Couleurs > Choisir votre mode d’application par défaut**) et change avec lui lorsque vous le modifiez |
| Clair | interface claire (par défaut) |
| Sombre | menus, barres, menus fixes, boîtes de dialogue, aide et barres de titre sombres ; la zone autour de la page devient gris foncé |

3. Cliquez sur OK. Le jeu de couleurs change immédiatement, sans redémarrage.

Dans le jeu de couleurs sombre, la page et tout ce que vous dessinez gardent leurs vraies couleurs : une page blanche reste blanche, les images d'aperçu des boîtes de dialogue montrent le dessin comme sur le papier. Dans le jeu sombre, les icônes sont dessinées en clair afin de rester bien visibles sur les barres sombres. Dans les deux jeux de couleurs, le texte a assez de contraste avec son fond (au moins 4,5:1).

## Taille de l'interface

Si les icônes, les barres et le texte sont trop petits ou trop grands, réglez la taille sous **Affichage > Taille de l'interface** :

| Entrée | Effet |
|---|---|
| 70% à 200% | agrandit ou réduit toute l'interface par paliers (70, 75, 80, 90, 100, 110, 125, 150, 175, 200%) |
| Adapter à la taille de l'écran (actuellement …%) | les icônes, les barres et la palette de couleurs ont la même taille sur chaque écran, quelle que soit la mise à l'échelle du système |

La valeur par défaut est 100% sans adaptation à la taille de l'écran ; TANGENTA suit alors la mise à l'échelle du système comme les autres programmes. Si l'interface prend trop de place sur un écran 4K avec une mise à l'échelle système élevée, choisissez 90%, 80% ou 75% : la page et la zone de dessin disposent de plus d'espace et le texte reste net. La nouvelle taille prend effet au prochain démarrage du programme ; TANGENTA propose de redémarrer immédiatement.

## Autres personnalisations

- **Afficher et masquer les barres** : **Outils > Options > Espace de travail > Personnalisation > Barres de commandes** : Barre de menus, Barre d'état, Standard, Barre de propriétés, Boîte à outils, Règles.
- **Menus fixes** : affichez-les et masquez-les via **Fenêtre > Menus fixes**, déplacez-les par leur barre de titre (voir [L'interface](02-oberflaeche.md)).
- **Position des fenêtres** : lorsque vous quittez, TANGENTA mémorise la taille et la position de la fenêtre principale, des menus fixes et des barres d'outils personnalisées.
- **Règles étalonnées** : sous **Outils > Options > Espace de travail > Boîte à outils > Zoom/Panoramique**, **Étalonner les règles …** fait correspondre la règle à l'écran à une règle réelle, afin qu'un zoom de 100% corresponde à la taille réelle.
