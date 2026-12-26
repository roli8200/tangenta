# Travailler simplement

TANGENTA propose deux façons de travailler. En « Simple », vous créez des flyers, des affiches, des cartes et des publications pour les réseaux sociaux en quelques clics : modèles, formes, textes et photos se trouvent dans une barre à gauche ; vous cliquez dessus ou les faites glisser sur la page. « Avancé » est l'interface complète avec tous les outils, menus et menus fixes. Ce chapitre explique « Simple » pas à pas.

> **Procédure :** la création d'un flyer, de la page d'accueil jusqu'au PDF pour l'imprimerie, est décrite dans [Créer un flyer en « Simple »](18-ablaeufe.md#workflow-flyer-simple).

## Deux façons de travailler : Simple et Avancé {#simple-perspectives}

Une **perspective** est un environnement de travail enregistré. Elle détermine uniquement ce que vous voyez dans la fenêtre : barres, menus et menus fixes. Elle ne modifie jamais le document.

| Perspective | Pour qui | Ce que vous voyez |
|---|---|---|
| **Simple** | débutants, écoles, associations, créations rapides | barre latérale avec modèles, éléments, texte et photos, une barre contextuelle épurée, la bande des pages et **Fichier > Télécharger …** ; menus courts |
| **Avancé** | tous ceux qui travaillent avec le dessin vectoriel classique | tous les outils, menus, menus fixes et la palette de couleurs, comme avant |

Les deux perspectives travaillent sur le même document. La sélection, les étapes d'annulation et les options sont conservées lors du changement. Vous pouvez donc changer en plein travail, par exemple pour une seule commande, puis revenir.

S'y ajoutent, pour ceux qui changent de logiciel, les perspectives **Adobe® Illustrator®** et **Adobe® InDesign®** : toutes les commandes d'« Avancé », disposées et dotées de raccourcis clavier comme dans le programme habituel (voir [Pour ceux qui changent](#perspective-adobe)).

### Changer

- **En haut à droite, à côté des menus**, un bouton affiche la perspective dans laquelle vous vous trouvez, par exemple **Avancé**. Un clic ouvre la liste de toutes les perspectives : **Simple**, **Avancé**, sous **Pour ceux qui changent** les perspectives [Adobe® Illustrator® et Adobe® InDesign®](#perspective-adobe), vos perspectives personnalisées et les commandes pour enregistrer, réinitialiser et supprimer. Un clic sur une perspective suffit pour changer.
- **Fenêtre > Perspective** contient la même liste.
- En « Simple », chaque menu se termine par **Toutes les commandes : passer à « Avancé »**.

Chaque perspective mémorise sa propre disposition des barres et des menus fixes. Ce que vous configurez dans « Avancé » y reste, même si vous travaillez entre-temps en « Simple ».

### La question à la création et à l'ouverture

Lorsque vous créez ou ouvrez un document, TANGENTA demande dans la fenêtre **Choisir la perspective** : « Comment souhaitez-vous travailler sur « Nom » ? ». Cela vaut pour **Fichier > Nouveau**, **Nouveau à partir d’un modèle …**, **Ouvrir …**, les fichiers récents, la page d'accueil et les fichiers que vous faites glisser dans la fenêtre.

1. Cliquez sur **Simple** ou **Avancé**. La perspective dans laquelle vous vous trouvez est présélectionnée ; `Enter` la confirme.
2. Si vous ne voulez plus voir la question, cochez d'abord **Ne plus demander**. TANGENTA ouvre alors toujours dans la perspective actuelle.

Sous les deux boutons figure le lien **Vous venez d’Adobe Illustrator ou d’InDesign ? …**. Il déploie deux boutons supplémentaires : **Adobe® Illustrator®** et **Adobe® InDesign®**. Si l'une de ces deux perspectives est la perspective actuelle, ils sont déjà déployés.

Aucune question n'est posée lors de l'importation dans un document ouvert, du publipostage et de la récupération après un plantage.

Sous **Outils > Options > Espace de travail > Général**, groupe **Perspective** :

| Champ | Effet | Par défaut |
|---|---|---|
| **Perspective au démarrage :** | **Simple**, **Avancé**, **Dernière utilisée**, **Adobe® Illustrator®** ou **Adobe® InDesign®** | Dernière utilisée |
| **Demander la perspective lors de la création et de l’ouverture** | réactive la question après que vous avez choisi « Ne plus demander » | activé |

Si vous démarrez TANGENTA pour la première fois ou venez d'une version plus ancienne, vous commencez dans « Avancé », sauf si le réglage par défaut de l'ordinateur en décide autrement (voir ci-dessous).

### Perspectives personnalisées

Vous pouvez enregistrer la disposition des barres et des menus fixes sous un nom de votre choix, par exemple « Avancé » avec le gestionnaire d'objets ouvert, sous le nom « Photos ».

| Commande sous **Fenêtre > Perspective** | Effet |
|---|---|
| **Enregistrer la perspective sous …** | enregistre la disposition actuelle sous un nom ; elle se fonde sur la perspective actuelle (Simple, Avancé, Adobe® Illustrator® ou Adobe® InDesign®) |
| Nom d'une perspective personnalisée | passe à cette perspective |
| **Réinitialiser la perspective** | rétablit les barres et les menus fixes de la perspective actuelle tels qu'ils sont à la livraison |
| **Supprimer une perspective personnalisée …** | supprime une perspective personnalisée |

Les perspectives personnalisées figurent dans la liste du bouton en haut à droite et sous **Fenêtre > Perspective**. Si une perspective personnalisée est choisie, le bouton affiche son nom (abrégé s'il est très long) ; son info-bulle indique la perspective sur laquelle elle se fonde.

### Réglage par défaut pour tous les utilisateurs d'un ordinateur

Les écoles, les associations et les entreprises peuvent définir dans quelle perspective TANGENTA démarre pour les nouveaux utilisateurs et s'il pose la question à la création et à l'ouverture.

| Valeur | Signification |
|---|---|
| `DefaultPerspective` | `Simple` (Simple), `Advanced` (Avancé), `Illustrator` (Adobe® Illustrator®) ou `InDesign` (Adobe® InDesign®) : s'applique à chaque utilisateur qui n'a encore utilisé aucune perspective (avec « Perspective au démarrage : Dernière utilisée », le réglage par défaut) |
| `AskPerspective` | `1` ou `0` : valeur par défaut de « Demander la perspective lors de la création et de l’ouverture » ; chaque utilisateur peut la modifier dans les options |

- **Windows :** lors de l'installation avec `PERSPECTIVE=Simple` et `ASKPERSPECTIVE=0`, par exemple `TANGENTA-0.95-x64-setup.exe /quiet PERSPECTIVE=Simple ASKPERSPECTIVE=0`. Le setup écrit les valeurs dans `HKLM\Software\TANGENTA` (voir [Installation](01-erste-schritte.md#setup-silent)).
- **Linux :** dans le fichier `/etc/tangenta/tangenta.ini`, section `[Perspective]` ; le Flatpak lit le même fichier de l'ordinateur.
- **macOS :** avec les mêmes clés dans `/Library/Preferences/ch.tangenta.Tangenta.plist` ou dans un profil de configuration.

```ini
# /etc/tangenta/tangenta.ini
[Perspective]
DefaultPerspective=Simple
AskPerspective=0
```

## Pour ceux qui changent : Adobe® Illustrator® et Adobe® InDesign® {#perspective-adobe}

Si vous avez travaillé jusqu'ici avec Adobe Illustrator ou Adobe InDesign, vous vous retrouvez aussitôt dans les perspectives **Adobe® Illustrator®** et **Adobe® InDesign®** : barres et menus fixes se trouvent là où ils sont dans le programme habituel, et les raccourcis clavier habituels s'appliquent. Les deux perspectives ont toutes les commandes et tous les menus d'« Avancé » ; seuls la disposition et les raccourcis clavier diffèrent.

| Perspective | Pour qui | Ce qui diffère d'« Avancé » |
|---|---|---|
| **Adobe® Illustrator®** | ceux qui ont créé des illustrations, des logos et des graphismes avec Illustrator | outils à gauche sur une colonne, barre de propriétés en haut en guise de panneau Contrôle, panneaux à droite, raccourcis clavier comme dans Illustrator |
| **Adobe® InDesign®** | ceux qui ont mis en page des brochures, des magazines et des documents de plusieurs pages avec InDesign | pages et calques en haut à droite, styles et propriétés du texte en dessous, raccourcis clavier comme dans InDesign |

### Changer {#perspective-adobe-switch}

- **En haut à droite, à côté des menus :** le bouton qui affiche la perspective actuelle ouvre la liste des perspectives ; sous **Pour ceux qui changent** figurent **Adobe® Illustrator®** et **Adobe® InDesign®**. Si l'une d'elles est choisie, le bouton affiche son nom.
- **Fenêtre > Perspective** contient la même liste.
- Dans la question à la création et à l'ouverture, le lien **Vous venez d’Adobe Illustrator ou d’InDesign ? …** déploie les deux perspectives sous forme de deux boutons supplémentaires.
- Sous **Outils > Options > Espace de travail > Général**, vous pouvez aussi choisir **Adobe® Illustrator®** ou **Adobe® InDesign®** pour **Perspective au démarrage :**.

Le document, la sélection et les étapes d'annulation sont conservés lors du changement. Chaque perspective mémorise sa propre disposition des barres et des menus fixes ; **Fenêtre > Perspective > Réinitialiser la perspective** rétablit la disposition d'origine. **Enregistrer la perspective sous …** crée une perspective personnalisée basée sur Illustrator ou InDesign ; elle a les mêmes raccourcis clavier.

### Raccourcis clavier {#perspective-adobe-keys}

Les raccourcis clavier Windows par défaut du programme habituel s'appliquent, pour autant que TANGENTA ait une commande qui fait la même chose. Les tableaux complets figurent sous [Raccourcis clavier pour ceux qui changent](15-tastenkuerzel.md#keys-switchers).

- Si le programme habituel attribue une touche dont TANGENTA se sert par ailleurs pour autre chose, c'est la touche du programme habituel qui s'applique, mais uniquement dans cette perspective. Exemple : en « Avancé », `F6` choisit le rectangle ; en « Adobe® Illustrator® », cette touche ouvre la couleur du remplissage, et le rectangle s'obtient avec `M`.
- Tous les autres raccourcis clavier de TANGENTA restent valables, par exemple `F10` pour l'outil Forme.
- Les menus et les info-bulles des outils affichent les raccourcis en vigueur.
- Les lettres seules comme `V`, `A`, `P`, `T` ou `M` n'agissent jamais tant que vous saisissez du texte ou qu'un champ de saisie a le curseur.
- Les raccourcis suivent la liste d'Adobe pour Windows avec un clavier américain. Les caractères comme `[`, `]`, `;` ou `'` se trouvent ailleurs sur les claviers français et suisses ; si un raccourci n'est pas accessible, choisissez la commande dans le menu.

### Adobe® Illustrator® {#perspective-illustrator}

| Zone | Emplacement | Équivalent dans Illustrator |
|---|---|---|
| Barre de menus | en haut | tous les menus d'« Avancé » |
| Barre de propriétés | sous les menus, sur toute la largeur | panneau Contrôle |
| Boîte à outils | à gauche, une colonne | barre d'outils |
| Menus fixes en haut à droite | **Propriétés de l'objet**, **Gestionnaire d'objets**, **Pages** | Propriétés, Calques, Plans de travail |
| Menus fixes en bas à droite | **Transformations**, **Mise en forme**, **Gestionnaire de symboles** | Transformation, Pathfinder, Symboles |
| Palette de couleurs | tout à droite | Nuancier |
| Pages et barre d'état | en bas | barre d'état |

La barre d'outils standard et la palette du document sont masquées, comme dans le programme habituel. **Fenêtre > Palette du document** affiche la palette du document, un clic droit sur une barre affiche la barre d'outils standard.

Voici comment s'appellent les commandes habituelles dans TANGENTA :

| Dans Illustrator | Dans TANGENTA |
|---|---|
| Masque d'écrêtage > Créer (`Ctrl+7`) | **Effets > SuperClip > Placer dans un cadre …** : cliquer ensuite sur le cadre |
| Tracé transparent (`Ctrl+8`) | **Disposition > Fusionner** |
| Vectoriser (`Ctrl+Shift+O`) | **Disposition > Convertir en courbes** |
| Répéter la transformation (`Ctrl+D`) | **Édition > Répéter** |
| Affichage Tracés (`Ctrl+Y`) | **Affichage > Fil de fer** activé puis désactivé |
| Plans de travail | pages (menu fixe **Pages**) |
| Alignement (`Shift+F7`) | boîte de dialogue **Disposition > Aligner et distribuer > Aligner et distribuer …** |
| Importer (`Ctrl+Shift+P`) | **Fichier > Importer …** |
| Assembler | **Fichier > Rassembler pour la sortie …** |

### Adobe® InDesign® {#perspective-indesign}

| Zone | Emplacement | Équivalent dans InDesign |
|---|---|---|
| Barre de menus | en haut | tous les menus d'« Avancé » |
| Barre de propriétés | sous les menus, sur toute la largeur | panneau Contrôle |
| Boîte à outils | à gauche, une colonne | barre d'outils |
| Menus fixes en haut à droite | **Pages**, **Gestionnaire d'objets** (avec la page maître tout en haut) | Pages avec gabarits, Calques |
| Menus fixes en bas à droite | **Styles**, **Propriétés du texte**, **Propriétés de l'objet** | Styles de paragraphe et de caractère ; Caractère, Paragraphe et Habillage ; Contour et Couleur |
| Règles et repères | au bord de la zone de dessin | Règles et repères (`Ctrl+R`, `Ctrl+;`) |
| Palette de couleurs | tout à droite | Nuancier |
| Pages et barre d'état | en bas | navigation entre les pages |

Les règles et les repères sont activés par défaut ; **Affichage > Règles** et **Affichage > Repères** s'appliquent de la même façon dans toutes les perspectives.

| Dans InDesign | Dans TANGENTA |
|---|---|
| Importer (`Ctrl+D`) | **Fichier > Importer …** |
| Dupliquer et décaler (`Ctrl+Alt+U`) | **Édition > Duplication multiple …** |
| Styles de paragraphe et de caractère (`F11`, `Shift+F11`) | menu fixe **Styles** |
| Habillage (`Ctrl+Alt+W`) | menu fixe **Propriétés du texte**, groupe **Habillage du texte** |
| Ajouter une page (`Ctrl+Shift+P`) | **Mise en page > Insérer une page** |
| Gabarits | la page maître, tout en haut du menu fixe **Gestionnaire d'objets** ; **Disposition > Déplacer vers la page maître** |
| Assembler (`Ctrl+Shift+Alt+P`) | **Fichier > Rassembler pour la sortie …** |

### Mentions de marque {#perspective-adobe-trademarks}

Adobe, Illustrator et InDesign sont des marques d’Adobe Inc. TANGENTA n’a aucun lien avec Adobe.

## La fenêtre en « Simple » {#simple-window}

| Zone | Emplacement | Utilisation |
|---|---|---|
| Barre de menus | en haut | menus courts avec les commandes les plus importantes, à droite le changement de perspective |
| [Barre supérieure](#simple-topbar) | en dessous | accueil, annuler, nom et format du document, **Redimensionner …**, **Rechercher**, **Options** (roue dentée) |
| [Barre contextuelle](#simple-context) | en dessous | couleur, police, taille et plus pour ce qui est sélectionné ; en plus le [menu contextuel](#simple-contextmenu) court avec le bouton droit de la souris |
| [Barre latérale](#simple-sidebar) | à gauche | modèles, marque, mises en page, éléments, texte, photos, recherche d'images, IA, étiquettes et calques |
| Zone de dessin | au centre | la page |
| [Bande des pages](#simple-pages) | à droite (ou en bas) | toutes les pages en miniatures, nouvelles pages, zoom |
| Barre d'état | tout en bas | position de la souris, informations sur la sélection, messages |

### Menus et raccourcis clavier {#simple-menus}

En « Simple », les menus n'affichent que les commandes les plus importantes :

| Menu | Commandes |
|---|---|
| **Fichier** | Nouveau, Nouveau à partir d'un modèle, Ouvrir, Fichiers récents, Enregistrer, Enregistrer sous, Enregistrer comme modèle, **Redimensionner …**, **Télécharger …**, **Vérifier avant l’impression …**, Partager en PDF, Exporter, Imprimer, Quitter |
| **Édition** | Annuler, Rétablir, Couper, Copier, Coller, Dupliquer, Supprimer, Tout sélectionner, **Lien …** (`Ctrl+H`), **Texte de remplacement …** |
| **Insertion** | Image depuis un fichier, Image depuis la recherche, Générer une image avec l’IA, Créer un nouveau tableau, Graphique, Code QR, Code-barres, QR-facture suisse, Étiquettes, Maquette |
| **Affichage** | Zoom avant, Zoom arrière, Zoom sur la page, Vue livre, **Pages à droite** ou **Pages en bas**, **Afficher la marge de sécurité**, Repères, **Colonnes et marges …**, Langue |
| **Disposition** | vers l'avant et vers l'arrière, Grouper, Dissocier |
| **Fenêtre** | Perspective, **Options …** (`Ctrl+J`) |
| **Aide** | comme dans « Avancé » (tout en haut, la **Recherche de commandes …**), plus **Afficher à nouveau les conseils** |

Tous les raccourcis clavier s'appliquent dans les deux perspectives, y compris ceux des commandes absentes des menus courts : `Ctrl+Z` annule, `F6` choisit l'outil Rectangle, `Ctrl+Q` convertit en courbes. En « Simple » s'ajoutent les [lettres T, R, C et L](#simple-letters).

Ce que les menus courts n'affichent pas, vous le trouvez avec la [Recherche de commandes](#simple-command-search) : appuyez sur `/` ou `Ctrl+F` et tapez ce que vous voulez faire.

## La page d'accueil {#simple-start}

La page d'accueil vous aide à démarrer : elle demande « Que souhaitez-vous créer ? » et propose des formats et des modèles à cliquer. Elle apparaît dans les deux perspectives lorsqu'aucun document n'est ouvert (par exemple après la fermeture du dernier document ou au démarrage avec **Écran d'accueil**). En « Simple », le bouton **Accueil** de la barre supérieure l'ouvre à tout moment par-dessus le document ; un second clic ramène au document.

**Rechercher :** saisissez dans le champ de recherche ce que vous souhaitez créer, par exemple « affiche fête d'été », « bon cadeau » ou « carte de visite ». La recherche trouve les formats et les modèles par nom, catégorie et mot-clé, même sans accents (« fete » trouve « fête »). Les résultats apparaissent dès la saisie. `Enter` ouvre le premier résultat, la flèche vers le bas passe aux résultats.

**Formats :** un clic crée un document vide à cette taille. Pour les formats en pixels, les règles affichent des pixels.

| Format | Taille |
|---|---|
| Affiche A3 | 297 × 420 mm |
| Flyer A5 | 148 × 210 mm |
| Carte de visite | 85 × 55 mm |
| Invitation A6 | 105 × 148 mm |
| Calendrier A3 paysage | 420 × 297 mm |
| Publication Instagram | 1080 × 1350 px |
| Présentation 16:9 | 1920 × 1080 px |
| Étiquettes | planche d'étiquettes, voir [Étiquettes](#simple-labels) |

**Page vide :** La rangée plus discrète en dessous crée un document vide dans un format de papier : **A3**, **A4**, **A5** et **A6** ; si Windows est réglé sur les États-Unis ou le Canada, aussi **Letter** et **Legal**. Le commutateur **Portrait | Paysage** fait pivoter l’aperçu des vignettes et la nouvelle page (A4 paysage = 297 × 210 mm) ; TANGENTA mémorise votre choix. **Taille personnalisée …** à la fin de la rangée ouvre la boîte de dialogue [Créer un nouveau document](01-erste-schritte.md#dlg-new-document). La recherche trouve aussi ces formats (« A4 », « vide »).

**À gauche** se trouvent **Nouveau document …**, **Nouveau à partir d’un modèle …** et **Ouvrir …**, en dessous les fichiers ouverts récemment et l'aide (**Premiers pas**, **Vidéos tutoriels**). Vous pouvez aussi simplement faire glisser des fichiers sur la page d'accueil.

Les **modèles** se trouvent à droite, avec leur nombre :

- Les boutons des catégories (**Tous**, Flyers, Cartes, Calendriers … et **Mes modèles**) n'affichent que cette catégorie.
- Sous **Couleur :**, choisissez une couleur dominante (Rouge, Orange, Jaune, Vert, Bleu, Violet, Sombre, Clair). Seuls restent les modèles dont l'aperçu est surtout de cette couleur. Un second clic supprime le filtre.
- Un clic sur un modèle l'ouvre comme nouveau document sans titre. Le modèle lui-même reste inchangé.
- Les modèles de plusieurs pages font défiler leurs pages au survol (« 2 sur 4 »).
- L'étoile en haut à droite d'un modèle l'ajoute aux favoris ; le bouton **Favoris** à côté de **Tous** n'affiche que ceux-ci (les mêmes favoris que dans l'onglet [Modèles](#simple-vorlagen)).
- Si aucun modèle n'est installé, la page indique ici où TANGENTA a cherché, avec **Choisir un dossier …** et **Installer les modèles avec le programme d’installation …**.

> **Astuce :** L'emplacement de vos modèles et la façon d'en créer sont décrits sous [Modèles](12-dateien.md#templates).

## La barre supérieure {#simple-topbar}

La barre supérieure n'existe qu'en « Simple ». De gauche à droite :

| Élément | Effet |
|---|---|
| **Accueil** | affiche la [page d'accueil](#simple-start) par-dessus le document ; un second clic ramène au document |
| Annuler, Rétablir | comme `Ctrl+Z` et `Ctrl+Shift+Z` |
| **Sélectionner**, **Modifier le trajet** | les deux outils : **Sélectionner** (flèche) marque, déplace, redimensionne, fait pivoter et étire ; **Modifier le trajet** modifie les points et les courbes d'une forme ou d'une ligne (comme l'outil Forme `F10` en « Avancé »). Après l'écriture, un clic à côté du texte ou `Échap` ramène à Sélectionner |
| Nom et format | nom du document et format de la page actuelle, par exemple « A3 Portrait · 297 × 420 mm » |
| **Redimensionner …** | le même document dans un autre format, voir [Redimensionner](#simple-resize) |
| **Redimensionner …** | dans un [document d'étiquettes](#simple-labels), en même temps la taille de toutes les étiquettes ; vous changez de planche dans l'onglet **Étiquettes** sous **1  Planche** (**Changer de planche …**), **Insérer un champ** se trouve sous **3  Conception** |
| **Rechercher** | ouvre la [Recherche de commandes](#simple-command-search) : trouver n'importe quelle commande et l'aide, aussi avec `/` |
| **Options** (roue dentée, tout à droite) | ouvre les [Options](20-optionen.md) : réglages du programme et du document. **Fenêtre > Options …** (`Ctrl+J`) fait la même chose ; la Recherche de commandes trouve aussi « Options » |

## La barre latérale {#simple-sidebar}

La barre latérale à gauche contient tout ce que vous placez sur la page. Elle se compose d'une rangée étroite de dix onglets et de la zone voisine, qui affiche l'onglet choisi. Si la fenêtre est peu haute, les boutons de la rangée rapetissent et finissent par n'afficher que leur icône ; le nom figure alors dans l'info-bulle.

| Onglet | Contenu |
|---|---|
| [Modèles](#simple-vorlagen) | créations prêtes à l'emploi pour la page, comme nouvelle page ou comme nouveau document |
| [Marque](#simple-marke) | couleurs de marque, polices, logos et styles de paragraphe du paquet CI ; [brandings, couleurs et polices](#simple-marke-styles) pour tout le document |
| [Mises en page](#simple-layouts) | mises en page de base avec emplacements de photo, textes et aplats de couleur pour la page actuelle |
| [Éléments](#simple-elemente) | formes, lignes, icônes, autocollants, cadres photo, grilles, graphiques, arrière-plans, tableau, code QR |
| [Texte](#simple-text) | titre, sous-titre, texte courant, les styles de paragraphe du document et des [combinaisons de polices](#simple-text-combos) prêtes à l'emploi |
| [Photos](#simple-fotos) | vos propres images et les images qui se trouvent déjà dans le document |
| [Recherche d'images](#simple-bildersuche) | photos et icônes libres d'Internet, avec auteur et licence |
| [IA](#simple-ki) | dessiner, améliorer, agrandir et détourer des images avec l'IA, traduire des textes |
| [Étiquettes](#simple-labels) | planche, liste, conception et impression d'un document d'étiquettes ; sinon **Créer des étiquettes …** |
| [Calques](#simple-ebenen) | les objets de la page sous forme de liste : sélectionner, ordonner, masquer, verrouiller |

Voici comment travailler avec la barre latérale :

- **Cliquer** insère un élément au milieu de la page visible et le sélectionne.
- **Faire glisser** le place exactement à l'endroit où vous relâchez le bouton de la souris.
- Un clic sur l'onglet déjà ouvert replie la zone. La page dispose alors de plus de place.
- Le bouton **?** en haut de la zone ouvre l'aide sur cet onglet.

Chaque insertion constitue une seule étape d'annulation. Vous modifiez ensuite la couleur, la police et la taille en haut, dans la [barre contextuelle](#simple-context).

## Modèles {#simple-vorlagen}

L'onglet **Modèles** affiche les modèles des dossiers de modèles sous forme de miniatures.

- **Rechercher des modèles** : le champ de recherche trouve les mêmes modèles que la recherche de la page d'accueil.
- Les boutons des catégories restreignent la liste ; **Tous** affiche de nouveau tout.
- En haut, sous **Adaptés à …**, figurent les modèles au format de la page actuelle ; en dessous, sous **Autres modèles**, les autres.
- **Favoris :** survolez un modèle avec la souris et cliquez sur l'étoile en haut à droite. Le modèle figure alors tout en haut, sous **Favoris** ; un second clic sur l'étoile l'en retire.
- **Utilisés récemment** affiche les modèles que vous avez appliqués, insérés ou ouverts en dernier.
- Si un modèle a plusieurs pages, il les fait défiler tant que la souris reste dessus ; en bas à gauche figure par exemple « 2 sur 4 ».

Un clic sur un modèle ouvre un menu :

| Commande | Effet |
|---|---|
| **Appliquer à cette page** | remplace les objets de la page actuelle par une page du modèle. S'il y a plusieurs pages, choisissez la page (par exemple le verso d'un flyer) dans le sous-menu. Si le modèle a une autre taille, il est ajusté et centré |
| **Insérer comme nouvelle page** | insère une page choisie ou **Les … pages** du modèle après la page actuelle, à la taille de page de votre document |
| **Remplacer toutes les pages par ces … …** | uniquement pour les modèles de plusieurs pages : le document reçoit toutes les pages du modèle, les pages existantes disparaissent. TANGENTA demande d'abord confirmation (avec **Ne plus demander**) |
| **Ouvrir comme nouveau document** | ouvre le modèle comme nouveau document sans titre |
| **Toutes les pages et modèles similaires …** | ouvre la [vue détaillée](#simple-vorlagen-details) |
| **Ajouter aux favoris** | comme l'étoile sur la vignette |

Appliquer, insérer et remplacer constituent chacun une étape d'annulation.

**Aucun modèle trouvé :** si aucun modèle n'est encore installé, l'onglet indique, au lieu d'une liste vide, dans quel dossier TANGENTA a cherché. **Choisir un dossier …** définit le dossier de modèles comme **Outils > Options > Global > Modèles** (voir [Dossiers de modèles](12-dateien.md#template-folders)) ; sous Windows, **Installer les modèles avec le programme d’installation …** ouvre le setup installé avec **Modifier**, où vous ajoutez les modèles, sinon la page de téléchargement sur tangenta.ch. La même chose figure sur la [page d'accueil](#simple-start).

### Pages et modèles similaires {#simple-vorlagen-details}

La vue détaillée affiche un modèle en grand, avec toutes ses pages :

1. Sous **Pages**, cliquez sur la page dont vous avez besoin. Le grand aperçu l'affiche.
2. Choisissez la commande : **Appliquer la page … à cette page**, **Insérer la page … comme nouvelle page**, **Insérer les … pages**, **Remplacer toutes les pages par ces … …** ou **Ouvrir comme nouveau document**.
3. L'étoile en haut à droite ajoute le modèle aux favoris.

Sous **Modèles similaires** figurent des modèles de la même catégorie, de la même couleur dominante ou du même format ; un clic affiche leurs détails. **‹ Modèles** ramène à la liste.

> **Astuce :** Dès la liste, vous voyez ce que contient un modèle de plusieurs pages : laissez le pointeur de la souris sur la vignette, elle fait alors défiler ses pages (« 2 sur 8 »).

## Mises en page {#simple-layouts}

L'onglet **Mises en page** prépare la page actuelle avec une mise en page de base : emplacements de photo, textes et aplats de couleur, adaptés au format portrait, paysage ou carré de la page. Les miniatures montrent chaque mise en page au format de votre page, dans les couleurs et les polices du document ; les cases grises avec un dégradé représentent les photos.

- **Cliquer** prépare la page actuelle, **faire glisser** sur la page aussi. C'est une seule étape d'annulation.
- S'il y a déjà quelque chose sur la page, TANGENTA demande : **Ajouter la mise en page** conserve les objets existants, **Remplacer la page** les supprime (un [arrière-plan](#simple-elemente-backgrounds) verrouillé reste), **Annuler** ne change rien. Avec **Ne plus demander**, la réponse vaut désormais ; **Demander à nouveau**, en bas de l'onglet, réactive la question.
- **Insérer des photos :** faites glisser une photo depuis [Photos](#simple-fotos), la [Recherche d'images](#simple-bildersuche) ou l'Explorateur de fichiers sur un emplacement portant « Faites glisser une photo ici ». Un double-clic déplace la photo dans l'emplacement.
- **Modifier les textes :** les textes sont des textes d'exemple dans les polices du document (avec un paquet CI, dans ses styles de paragraphe). Un double-clic sélectionne le texte, il suffit ensuite de taper.
- **Rechercher :** le champ en haut trouve les mises en page par nom, par type et par occasion, par exemple « 3 photos », « pleine page », « citation », « carte de visite » ou « QR-facture ».
- L'étoile sur une vignette ajoute une mise en page aux **Favoris** ; **Utilisés récemment** affiche les dernières mises en page appliquées.

Chaque groupe affiche les mises en page les plus importantes ; **Tout afficher ›** ouvre le groupe entier, **‹ Mises en page** ramène en arrière. « Pleine page » signifie que la photo va jusqu'au bord de la feuille (dans le fond perdu) ; ainsi, il ne reste aucun bord blanc après la coupe.

### Mises en page dans « Avancé » {#dlg-insert-layout}

Dans « Avancé » et dans les perspectives pour ceux qui changent de logiciel, **Insertion > Mise en page …** ouvre les mêmes mises en page dans la boîte de dialogue **Insérer une mise en page** : recherche, groupes, favoris et « Utilisés récemment » comme dans l’onglet. Un clic pose la mise en page sur la page actuelle et ferme la boîte de dialogue ; si la page contient déjà quelque chose, TANGENTA pose la question décrite plus haut. **Fermer** quitte sans modification. Pour remplir un cadre photo : sélectionnez-le, puis **Insertion > Image depuis un fichier …**. La mise en page pose aussi des repères verts sur les bords de ses cadres : photos, textes et vos propres objets s’y alignent avec **Aligner sur > Repères**, même après avoir déplacé ou supprimé un cadre. Les repères font partie de la mise en page : si une nouvelle mise en page remplace la page, ils disparaissent avec elle, et **Annuler** retire la mise en page et ses repères ensemble. Vos propres repères restent.

### Collage photo et grille {#simple-layouts-photos}

De un à seize champs photo : une grande photo, deux côte à côte ou l’une au-dessus de l’autre, une grande à gauche ou à droite avec deux à côté, trois colonnes, une grande photo avec une bande ou de petites photos autour, une mosaïque, un moulinet de cinq champs, un escalier de trois photos, deux portraits décalés, trois photos rondes, des grilles de quatre à seize champs et trois ou quatre Polaroids inclinés. Beaucoup existent aussi sans marge. L’espacement entre les champs est partout le même.

### Photo et texte {#simple-layouts-phototext}

Une photo avec un titre et du texte : photo en haut et texte en dessous, photo à gauche et texte à droite, photo pleine page avec un cadre de titre, photo avec légende, deux photos avec un titre, trois photos avec chacune un texte, une photo ronde avec du texte, une page de magazine à deux colonnes de texte, une grille suisse avec colonne latérale, un portrait avec photo ronde, un Polaroid avec du texte, une photo de galerie avec beaucoup de blanc, une bande de photos, un cadre de titre décalé sur la photo et du texte entre deux photos. S'y ajoutent une grande photo avec deux colonnes de texte, deux photos côte à côte avec du texte dessous, une photo à fond perdu à droite, trois photos les unes sous les autres, une photo ronde avec texte centré, deux photos avec légende, une photo à fond perdu en bas, une photo avec citation, une photo avec liste à puces et deux photos en diagonale avec textes.

### Texte {#simple-layouts-text}

Pages contenant uniquement du texte : titre et sous-titre, titre et texte, titre avec deux ou trois colonnes, une citation, une liste et un programme avec horaires (tabulation entre l'heure et le point du programme). S’y ajoutent des pages asymétriques avec colonne latérale, de grands caractères, des questions et réponses, trois étapes numérotées, deux articles l’un au-dessus de l’autre, deux listes comparées et un titre en bas avec beaucoup de blanc. Nouveautés : un titre à quatre colonnes, une affiche avec date et lieu, un début de chapitre avec grande initiale, une feuille d'information avec encadré, questions à gauche et réponses à droite, un poème en colonne étroite, une table des matières, trois sections avec intertitres, un planning hebdomadaire et une fiche de contact à quatre champs.

### Avec aplat de couleur {#simple-layouts-color}

Des mises en page avec une surface dans la couleur principale du document (avec un pack CI, sa couleur de marque) : bandeau de couleur en haut, photo avec un bandeau de couleur en bas, moitié photo et moitié couleur, aplat à gauche, une carte d’invitation sur un fond légèrement teinté, une photo sur un aplat, une citation entre deux photos, une photo sur un aplat décalé, une fine bande de couleur, un cadre de titre au milieu de la photo, un cadre coloré, un coin de couleur, un damier de photos et d’aplats, trois cartes de couleur, une étiquette de couleur et un bandeau de couleur en travers de la photo. S'y ajoutent un escalier de surfaces de couleur sur la photo, une grille de photos et de couleur, une colonne de couleur entre deux photos, un cadre en barres de couleur, trois bandes de couleur en haut, une surface sombre avec photo, deux photos au-dessus d'une surface de couleur, deux surfaces de couleur à côté de la photo, une petite photo sur une grande surface de couleur, un cadre de titre en haut à gauche sur la photo, une photo entre deux surfaces de couleur, trois photos au-dessus d'une bande de couleur, une citation sur fond de couleur, quatre bandes de couleur sur le bord et une surface sombre avec deux colonnes de texte. Les textes sur l’aplat sont clairs. Vous changez la couleur comme pour tout objet dans la [barre contextuelle](#simple-context).

### Mises en page par occasion {#simple-layouts-occasions}

D'autres catégories préparent une page pour un usage précis : **Flyer**, **Affiche**, **Invitation**, **Carte de vœux**, **Carte de visite**, **Lettre**, **Facture et devis**, **Menu**, **Réseaux sociaux** et **Présentation**. Ce sont des dispositions d'espaces réservés, pas des modèles finis : emplacements de photo, textes d'exemple, lignes et aplats de couleur dans la zone de composition, avec une marge par rapport au bord. Chaque catégorie propose 18 à 31 dispositions différentes, par exemple grille suisse, titre de magazine, pages divisées, cadres de couleur, Polaroids et photos rondes, listes de prix, programmes avec horaires, bon, facture au temps passé, rappel de paiement, bon de livraison, menu de fête, diapositives d’équipe et de calendrier, cartes pliées, cartes avec pochette photo, cartes de visite avec photo ou coin de couleur, lettres avec champ de logo ou colonne latérale, diapositives de chiffres clés, d'étapes et de forfaits.

- Chaque mise en page est prévue pour certains formats, par exemple « Carte de visite 85 × 55 mm » ou « Diapositive 16:9 ou 4:3 » ; l'info-bulle de la vignette les indique. Les mises en page adaptées à l'orientation de votre page (portrait, paysage, carré) figurent en tête de chaque catégorie. Sur d'autres formats, elles s'adaptent quand même.
- **Lettre** et **Facture et devis** placent l'adresse selon la norme suisse (SN 010130) à droite dans la fenêtre de l'enveloppe C5/C6 : à 118 mm du bord gauche et à 50 mm du bord supérieur. **Facture avec QR-facture** ajoute en bas la section paiement avec le récépissé (210 × 105 mm), avec le bénéficiaire, la monnaie et la langue indiqués sous **Outils › Options › Global › QR-facture** ; les autres champs s'arrêtent au-dessus. Sur une page plus petite qu'un A4 portrait, la section paiement est absente.
- Les couleurs et les polices suivent le style du document (rôles des couleurs dans l'onglet **Marque**) ou le paquet CI.
- Tous les textes sont marqués comme textes d'exemple : [Vérifier avant l’impression](#simple-print-check) les signale tant que vous ne les avez pas modifiés.

## Éléments {#simple-elemente}

L'onglet **Éléments** contient tout ce dont vous avez besoin pour la mise en forme. En haut se trouve un champ de recherche, puis viennent les sections **Formes**, **Lignes**, **Traits et accents**, **Illustrations**, **Images IA** (voir [Générer une image avec l’IA](#simple-elemente-ai)), **Icônes**, **Badges et autocollants**, **Cadres et grilles**, **Tableaux**, **Graphiques**, **Arrière-plans**, **Maquettes** et **Plus**. Chaque section affiche les éléments les plus importants ; **Tout afficher ›** ouvre la section entière, **‹ Éléments** ramène à la vue d'ensemble.

Si vous cliquez sur un élément, il se place au milieu de la page visible ; si vous le faites glisser, il se place là où vous le relâchez. Les couleurs suivent le document : si un paquet CI est lié, TANGENTA utilise sa couleur principale. Modifiez ensuite la couleur dans la [barre contextuelle](#simple-context).

**Favoris et utilisés récemment :** l'étoile qui apparaît au survol en haut à droite d'une vignette ajoute l'élément aux **Favoris** ; ils figurent tout en haut de l'onglet. En dessous, **Utilisés récemment** affiche les éléments que vous avez insérés en dernier.

**Rechercher :** saisissez votre terme dans le champ **Rechercher formes, icônes, autocollants …**. Les résultats sont classés par type, les meilleurs d'abord. La recherche porte sur les noms en français et en anglais, aussi sans accents : « téléphone », « phone », « flèche », « cœur » ou « soldes ». Dans une section ouverte, le champ **Rechercher dans « … »** ne cherche que dans cette section. Si la recherche ne trouve rien, l'onglet propose **Générer une image avec l’IA : « … »** : un clic ouvre la boîte de dialogue avec le terme recherché comme description (voir [Générer une image avec l’IA](#simple-elemente-ai)).

### Formes {#simple-elemente-shapes}

Environ 290 formes en 16 groupes : **Formes de base**, **Polygones** (pentagone à dodécagone, aussi arrondis), **Étoiles et sceaux** (4 à 24 branches, explosions, sceaux festonnés et ondulés, rosaces), **Flèches** (flèches pleines, coudées, courbes, circulaires et en demi-tour), **Organigramme**, **Bulles**, **Nuages**, **Cœurs**, **Bannières et rubans**, **Gouttes**, **Engrenages**, **Astérisques**, **Fleurs et formes organiques**, **Formes abstraites**, **Croix et signes plus** et **Formes de contour**.

**Tout afficher ›** présente chaque groupe sur une rangée ; **Tout (…) ›** à côté du nom du groupe ouvre le groupe entier, **‹ Formes** ramène à tous les groupes. La recherche trouve les formes en français et en anglais, aussi par le nom du groupe : « engrenage », « gear », « nuage », « sceau », « organigramme ».

Les formes restent modifiables. Les polygones et les étoiles gardent leurs angles et leurs branches, les rectangles leurs angles (**Angles** dans la barre contextuelle), les bulles et les flèches issues des formes parfaites leur poignée ; toutes les autres sont des courbes. Chaque forme arrive dans la couleur principale du document ; vous modifiez la couleur dans la barre contextuelle sous **Remplissage**, toutes les autres propriétés sous **Plus …**. Vous trouvez aussi les formes parfaites dans l'outil [Formes parfaites](03-werkzeuge.md#tool-shapes).

### Lignes {#simple-elemente-lines}

| Groupe | Éléments |
|---|---|
| **Lignes** | continue, tiretée (courte, longue), pointillée, tiret point, épaisse, filet, double ligne |
| **Lignes avec flèche** | pointes pleines et ouvertes, pointe fine, pointe barbelée, double pointe, demi-pointe, flèches tiretées et pointillées |
| **Extrémités de ligne** | points, anneaux, carrés et losanges (pleins et ouverts), ligne de cote, point et flèche |
| **Courbes et coudées** | ligne courbe et flèche courbe, arc, flèche coudée et flèche en escalier, ligne ondulée et ligne en zigzag, flèche en boucle |
| **Lignes dessinées à la main** | soulignements au pinceau, filets fins, traits de crayon et de craie, lignes en boucles, traits relevés, traits décalés, envolées, séparateurs et filets décoratifs (aussi avec une boucle au milieu) |

Les lignes dessinées à la main sont les mêmes que sous [Traits et accents](#simple-elemente-strokes) ; l'aperçu des lignes en montre quatre dans la deuxième rangée.

Si une ligne est sélectionnée, la [barre contextuelle](#simple-context) affiche, à côté de **Couleur** et **Épaisseur**, les boutons **Type de tiret** (continu, tireté, pointillé) et **Extrémités de ligne**. Ce dernier propose en haut le choix rapide (sans flèche, flèche à la fin, au début, aux deux extrémités) et, en dessous, toutes les extrémités séparément pour **Début** et **Fin** : flèches ouvertes et pleines, cercle, anneau, carré, losange (plein et ouvert), barre transversale et point. Cela vaut pour toute ligne, y compris une ligne que vous avez dessinée vous-même.

### Traits et accents {#simple-elemente-strokes}

Environ 135 traits qui semblent tracés à la main : **Soulignements** (dont des filets fins, des lignes en boucles, des traits relevés et des traits décalés), **Coups de pinceau et envolées**, **Séparateurs et filets décoratifs**, **Flèches dessinées à la main**, **Cercles et marques** (entouré, coché, point d'exclamation, étincelles) ainsi que **Accolades et cadres**. S'y ajoutent les coups de pinceau avec trait artistique : Coup de pinceau, Soulignement, Envolée, Entouré, Surligneur et Vague au pinceau.

Un trait est une surface remplie : vous changez sa couleur dans la barre contextuelle sous **Remplissage**, et il grandit avec l'objet lorsque vous l'agrandissez.

> **Astuce :** « Entouré » et « Surligneur » mettent un mot en valeur sur une affiche : faites glisser le trait sur le mot et placez-le derrière le texte avec **Position > Reculer** (ou avec le bouton droit de la souris : **Calque > Reculer**).

### Illustrations {#simple-elemente-graphics}

Plus de 9000 illustrations en couleur issues de trois collections libres : smileys, cœurs, personnes et gestes, animaux, plantes, nourriture et boissons, véhicules, musique, bureau et technique, symboles, drapeaux et logos de marques connues. **Tout afficher ›** les présente classées par thèmes, chacun avec une rangée d'exemples et son propre **Tout afficher ›**. S'y ajoutent des thèmes pour les occasions : **Fêtes et célébrations**, **Noël et hiver**, **Pâques et printemps**, **Carnaval et fête**, **Suisse et 1er Août** et **École et apprentissage**.

Dans un thème, choisissez le style en haut :

| Style | Aspect | Collection |
|---|---|---|
| **En relief** | dégradés doux, lumière et ombre | Microsoft Fluent Emoji (licence MIT) |
| **Dessiné** | couleurs nettes avec contour noir, comme dessiné | OpenMoji (CC BY-SA 4.0) |
| **À plat** | couleurs nettes sans contour | Microsoft Fluent Emoji (licence MIT) |
| **Logos** | logos de réseaux sociaux et de marques dans la couleur de la marque | Simple Icons (CC0) |

Recherchez en anglais ou en allemand ce que montre l'illustration : « heart », « cat », « pizza », « gift », « christmas tree », « dog » ou « switzerland » pour le drapeau suisse. Vous trouvez les logos par le nom de la marque, par exemple « Instagram », « WhatsApp » ou « YouTube ».

Une illustration arrive sur la page sous forme d'objets vectoriels avec ses propres couleurs : elle reste nette à l'agrandissement et s'imprime proprement. Les contours et les reflets doux s'adaptent à la taille lors de l'insertion. Un logo est une seule forme dans la couleur de la marque ; modifiez-la comme pour toute forme avec **Remplissage**.

#### Modifier les couleurs {#simple-graphics-colors}

Si vous sélectionnez une illustration multicolore, la barre contextuelle affiche, au lieu de **Remplissage**, le bouton **Modifier les couleurs** avec les couleurs principales de l'illustration. Un clic affiche les couleurs une à une ; cliquez sur l'une d'elles et choisissez la nouvelle couleur. Les tons plus clairs et plus foncés de la même couleur (ombres et dégradés) changent aussi, les autres couleurs restent. Chaque modification peut être annulée avec **Annuler**. Cela vaut aussi pour d'autres groupes composés de plusieurs couleurs.

> **Remarque sur les licences :** Vous pouvez utiliser les illustrations librement, y compris pour des imprimés commerciaux. Si vous transmettez une illustration d'OpenMoji, citez la source, par exemple « Illustration : OpenMoji, CC BY-SA 4.0 ». Les logos sont des marques de leurs propriétaires : utilisez-les uniquement là où la marque est visée (par exemple « Suivez-nous sur Instagram ») et respectez les directives de la marque. Les textes des licences se trouvent avec le programme (LICENSE-FluentEmoji.txt, LICENSE-OpenMoji.txt, LICENSE-SimpleIcons.txt).

Les illustrations se trouvent dans un fichier à part à côté du programme (graphics/graphics.pack, environ 11 Mo). S'il manque, la section affiche un avertissement ; réparez alors l'installation.

### Générer une image avec l’IA {#simple-elemente-ai}

Si vous ne trouvez ni photo ni illustration adaptée, une IA peint une image d'après votre description : une photo, une illustration, une aquarelle ou une illustration en flat design.

Voici comment ouvrir la boîte de dialogue **Générer une image avec l’IA** :

| Où | Quoi |
|---|---|
| Onglet **Éléments**, section **Images IA** (après les illustrations) | le grand bouton **Générer une image avec l’IA …** ; les deux exemples en dessous ouvrent la boîte de dialogue avec cette phrase |
| Recherche dans l'onglet **Éléments** ou [Recherche d'images](#simple-bildersuche) sans résultat | **Générer une image avec l’IA : « … »** avec le terme recherché comme description |
| Onglet [IA](#simple-ki) | **Générer une image avec l’IA** |
| [Barre contextuelle](#simple-context) d'un cadre photo vide | **Image IA …** : l'image est créée directement aux proportions du cadre |

1. Décrivez ce que l'image doit montrer, par exemple « Lac de montagne avec panorama alpin en automne ». Le français suffit.
2. Cliquez sur un **Style** : **Photo**, **Illustration**, **Aquarelle**, **Flat design**, **3D**, **Dessin**, **Peinture à l’huile** ou **BD**.
3. Les **Proportions** sont déjà choisies de façon adaptée : comme le cadre photo sélectionné, comme l'image sélectionnée, sinon comme la page. Sous **Variantes**, choisissez 1, 2, 3 ou 4 images.
4. Cliquez sur **Générer les images**, puis sur la meilleure variante.
5. **Insérer** la place au milieu de la page (sur toute la page si elle en a les proportions), **Placer dans le cadre** dans le cadre photo sélectionné, **Remplacer l’image** à la place de l'image sélectionnée. C'est une seule étape d'annulation.

Au-dessus du bouton est indiqué à quel fournisseur votre description est envoyée ; la facturation s'y fait à l'usage, chaque variante est une image distincte. Il faut pour cela un accès IA à OpenAI ou Google Gemini avec clé API ; s'il manque, **Configurer l’IA …** mène aux options.

> **Pour l'impression :** Une image de l'IA a environ 1000 à 1500 pixels, soit environ 125 dpi sur un flyer A4. Laissez cochée la case **Augmenter ensuite la résolution pour l’impression** : après l'insertion, [Augmenter la résolution](08-bitmaps.md#dlg-ai-upscale) s'ouvre avec la nouvelle image et la porte à 300 dpi sur votre ordinateur, sans frais.

La provenance et la description figurent ensuite dans le nom de l'image (onglet **Calques**), la description aussi comme texte de remplacement. Tous les réglages en détail : [Générer une image avec l’IA](08-bitmaps.md#dlg-ai-generate).

### Icônes {#simple-elemente-icons}

Plus de 5000 icônes de la collection libre **Tabler Icons** (licence MIT) : téléphone, e-mail, lieu, horloge, calendrier, personne, maison, voiture, cœur, flèches et bien d'autres. Dans **Tout afficher ›**, choisissez en haut **Contour** (lignes) ou **Plein** et, sous **Toutes les catégories**, une catégorie.

Une icône est placée sur la page sous forme de courbes vectorielles, dans la couleur de texte du document ou dans la couleur du CI. Si vous agrandissez une icône de type contour, l'épaisseur du trait augmente aussi ; l'icône garde son aspect.

> **Astuce :** Recherchez ce que montre l'icône, pas son usage : « téléphone » plutôt que « contact », « lieu » ou « carte » pour une adresse.

### Badges et autocollants {#simple-elemente-stickers}

Environ 90 accroche-regards prêts à l'emploi pour les affiches et les flyers, classés en groupes : **Sceaux et qualité** (« Nouveau », « Garantie », « Contrôlé », « Premium », « Bio »), **Rubans et coins** (ruban à pointes, ruban arqué, fanion, marque-page), **Étiquettes et pendentifs** (étiquette de prix, étiquette cadeau, badge nominatif, ticket), **Avis et panneaux**, **Tampons** (« Payé », « Terminé », « Original », « Spécimen », « Brouillon »), **Prix et promotions** (« Soldes », « −30 % », « 2 pour 1 », « Black Week », « Livraison gratuite »), **Bulles et réseaux sociaux** (« Salut ! », « J'aime », « En direct », « S'abonner »), **Occasions et saisons** (anniversaire 10, 25 et 50 ans, Nouvel An, Pâques, automne, hiver, Noël, « Nouvelle ouverture ») et **Évaluations et distinctions** (5 étoiles, médailles pour les places 1 à 3, coupe, « Gagnant », « Vainqueur du test »).

Un autocollant est un groupe de formes et de texte. Modifiez le texte par un double-clic et la couleur dans la barre contextuelle. Les textes apparaissent dans la langue de l'interface.

### Cadres et grilles {#simple-elemente-frames}

Les **cadres photo** sont des cadres vides destinés à recevoir une photo, environ 340 en onze groupes :

| Groupe | Cadres |
|---|---|
| **Formes de base** | rond, carré, arrondi, ovale, arche, hexagone, étoile, cœur, triangle, losange, capsule, goutte, nuage, bulle, sceau, écusson, ticket; en plus squircle, formes douces, arche et double arche avec bordure, fanion, oblique, vague en haut, galet et haricot … |
| **Film et photo** | Polaroid, photo instantanée horizontale et empilée, pellicule, négatif, diapositive, bande de photomaton, tirage à bord blanc, coins photo, timbre-poste, planche-contact, passe-partout, cadre en bois, carte d'identité, photo sur pince |
| **Appareils** | téléphone (aussi à l'horizontale et avec bouton), tablette, ordinateur portable, écran, écran tout-en-un, montre, fenêtre de navigateur, téléviseur : l'écran est le cadre, console portable, appareil photo numérique, tablette avec clavier, écran sur trépied |
| **Papier** | papier déchiré, bande de papier, photo scotchée, coin recourbé, coin corné, note épinglée, pile de papier, bord frangé, papier à bord ondulé ou en dents de scie, photo avec punaise, photo dans une enveloppe |
| **Fleurs**, **Taches de peinture** | fleurs, trèfle, quadrilobe ; formes organiques avec une tache de la couleur principale ou secondaire derrière |
| **Rétro** | cadres ornés ovale et festonné, Art déco, double cadre, cartouche, fenêtre cintrée, couronne de points, étiquette vintage, rayons, bord ondulé, arc-en-ciel, rayures, damier, télévision, appareil photo et cassette |
| **Fêtes et occasions** | boule de Noël, étoile pointue, cœur avec bordure, double cœur, œuf de Pâques, étiquette cadeau, couronne, ballon, guirlande de fanions, sapin de Noël, nœud |
| **Collages** | plusieurs cadres photo dans une forme : coupe en diagonale, cercles, nid d'abeilles, rangée d'arches, mélange de formes, triangles, magazine et escalier |
| **Lettres**, **Chiffres** | A à Z et 0 à 9 dans une police grasse : la photo remplit le caractère |

Les ornements, les taches de peinture et les couleurs des appareils font partie du cadre : sélectionnez-le et modifiez la couleur dans la barre contextuelle. Un cadre vide affiche « Faites glisser une photo ici ».

Les **grilles et collages** divisent la page en 2 à 25 cases, environ 165 dispositions classées par nombre de cases : grilles régulières, une grande case avec de petites à côté, mosaïques et moulinets, par exemple « Grille : 2 × 2 » ou « Grille : 5 cases, variante 3 ». La grille remplit la page à l'intérieur des marges, avec un petit espacement entre les cases. Chaque case est un cadre photo. Vous trouvez des pages entières avec texte et image sous [Modèles](#simple-vorlagen).

Pour placer une photo dans un cadre :

- Faites glisser une photo depuis l'onglet **Photos**, depuis l'Explorateur de fichiers ou depuis le bureau sur le cadre.
- Ou sélectionnez le cadre, puis cliquez sur une photo dans l'onglet **Photos**.

La photo remplit le cadre et est centrée. Un double-clic sur le cadre sélectionne la photo qu'il contient : déplacez-la ou agrandissez-la jusqu'à ce que le bon cadrage soit visible. Techniquement, le cadre est un [SuperClip](07-effekte.md#superclip).

### Tableaux {#simple-elemente-tables}

Près de 60 tableaux prêts à l'emploi, classés par usage. Chacun a un en-tête coloré, beaucoup ont en plus des bandes, des étiquettes colorées, des cellules fusionnées sur plusieurs lignes ou colonnes, un en-tête sur deux niveaux ou une ligne de total mise en valeur. Remplacez simplement les textes d'exemple par les vôtres.

| Groupe | Tableaux |
|---|---|
| **Pour commencer** | tableaux vides en six styles : En-tête et lignes, Bandes, Sobre, Titre et en-tête, Arrondi, Avec bordure |
| **Suivi** | Inventaire (avec images), Liste de contacts, Prospects, Commandes, Liste des membres |
| **Calcul** | Budget, Tableau des coûts, Lignes de facture (avec TVA), Plan d'épargne, Note de frais, Devis avec remise, Rapport trimestriel, Budget annuel, Caisse de l'association, Inventaire avec valeur, Chiffres clés avec année précédente, Carnet de route, Cotisations, Saisie du temps, Feuille d'heures, Fiche de paie, Comparaison objectif-réel |
| **Tâches** | Suivi des tâches, Liste de contrôle, Plan de projet, Planifier un événement |
| **Planification** | Planning hebdomadaire, Programme du jour, Emploi du temps, Plan des repas, Planning des équipes, Calendrier mensuel, Plan d'intervention avec blocs, Calendrier avec barres, Programme de congrès, Emploi du temps avec cours doubles |
| **Éducation** | Liste de présence, Relevé de notes, Devoirs, Bulletin avec moyenne |
| **Tarifs** | Liste de prix, Comparer les offres, Carte des boissons, Forfaits, Liste de prix avec groupes, Comparaison avec coches |
| **Stylisés** | Classement, Valeurs nutritionnelles, Coûts du projet par phase, Cartes de chiffres clés, Taux d'occupation (échelle de couleurs), Soirée jeux |

- **Modifier le texte :** double-cliquez dans une cellule et tapez, comme dans tout [tableau](03-werkzeuge.md#tool-table).
- **Cellules fusionnées :** le Rapport trimestriel, la Feuille d'heures et la Comparaison objectif-réel ont un en-tête sur deux niveaux ; le Budget annuel, le Bulletin et les Coûts du projet regroupent des lignes ; l'Emploi du temps, le Plan d'intervention et le Calendrier montrent cours doubles, équipes et barres comme une seule cellule. Vous fusionnez d'autres cellules comme dans tout [tableau](03-werkzeuge.md#tool-table) avec **Fusionner les cellules** dans le menu **Tableau**.
- **Les totaux se calculent seuls :** les tableaux Budget, Tableau des coûts, Lignes de facture, Devis (remise, TVA 8,1 % et total), Rapport trimestriel, Inventaire, Chiffres clés, Saisie du temps, Fiche de paie, Classement, Plan d'épargne, Note de frais et Relevé de notes contiennent des formules comme `=SUMME(B3:B7)` ou `=MITTELWERT(B3:D3)` (les noms allemands de SOMME et MOYENNE). Si vous modifiez un nombre, le total est aussitôt correct. Les montants apparaissent comme devise, par exemple « CHF 2’000.00 ». Nombres et devise suivent les paramètres régionaux de Windows, pas la langue de l'interface : avec la région Allemagne, le même montant s'affiche « 2.000,00 € ». La devise est l'euro ou le dollar américain là où la région les utilise, sinon le franc suisse.
- **Étiquettes :** les statuts comme « Terminé », « En cours » ou « En attente » et les catégories figurent sur une marque colorée. Vous tapez le texte comme d'habitude ; la couleur de la marque est la couleur de remplissage de la cellule.
- **Cellules d'image :** dans l'Inventaire, la colonne **Image** affiche des emplacements d'image vides. Faites-y glisser une photo, ou sélectionnez le tableau et cliquez sur une photo dans l'onglet **Photos** : elle remplit le prochain emplacement vide.

**Modifier le style :** si un tableau est sélectionné, la [barre contextuelle](#simple-context) affiche **Style**, **Couleur** et **Lignes**.

| Bouton | Effet |
|---|---|
| **Style** | **Lignes**, **Bandes**, **Bandes et lignes**, **Arrondi**, **Cadre**, **Grille**, **Ligne d’en-tête seule** ou **Sobre (sans couleur)** ; en dessous, activer et désactiver **Ligne de titre**, **Ligne d’en-tête**, **Lignes à bandes**, **Ligne de total**, **Mettre en valeur la première colonne** et **Arrondir les angles**, **Couleur d’accent …** |
| **Couleur** | la couleur d'accent : titre et en-tête intenses, bandes et ligne de total légèrement teintées |
| **Lignes** | couleur des lignes entre les rangées |

Un autre style ne modifie que l'apparence ; le titre, l'en-tête et la ligne de total restent. Les nouvelles lignes prennent aussitôt le style. Une couleur que vous donnez vous-même à une cellule est prioritaire sur le style. Si un paquet CI est lié, les nouveaux tableaux arrivent dans la couleur principale du CI. En « Avancé », vous trouvez le même menu sous **Style de tableau** dans la barre de propriétés.

### Graphiques {#simple-elemente-charts}

Une galerie de modèles en six groupes. Chaque modèle est un vrai graphique avec des données d'exemple adaptées :

| Groupe | Modèles |
|---|---|
| **Colonnes et barres** | Colonnes, Barres, Colonnes groupées, Barres groupées, Colonnes empilées, Barres empilées, Colonnes 100 %, Barres 100 % |
| **Lignes** | Courbes, Ligne avec points, Plusieurs courbes, Courbes lissées |
| **Secteurs et anneau** | Secteurs, Anneau, Demi-anneau, Demi-cercle |
| **Aires** | Aires, Aires empilées, Aire lissée |
| **Progression** | Progression, Barre de progression, Jauge |
| **3D** | 31 modèles : Colonnes 3D (simples, groupées, empilées, 100 %), Cylindres (simples, groupés, empilés), Cônes et pyramides (simples, empilés), Barres 3D (simples, groupées, empilées, 100 %), Barres en cylindres, cônes ou pyramides, Secteurs 3D (aussi détachés et mis en valeur), Anneau 3D (aussi détaché), Demi-anneau 3D, Demi-cercle 3D, Aires 3D (l'une derrière l'autre, empilées, 100 %, lissées), Lignes 3D (aussi lissées) |

- Un clic insère le graphique au milieu de la page visible ; un glisser le place à l'endroit où vous le relâchez.
- **Ajouter des données** (en haut dans **Tout afficher ›**) ouvre [Données du graphique](04-objekte.md#dlg-chart) : choisir le type et saisir vos propres chiffres ou les coller depuis Excel et Calc.
- Vous modifiez les chiffres d'un graphique inséré avec **Modifier les données …** dans la barre contextuelle ou par un double-clic sur le graphique.
- **100 %** montre les parts de chaque catégorie : chaque colonne va jusqu'à 100 %. **Demi-anneau**, **Demi-cercle** et **Jauge** ne dessinent que la moitié du cercle, de la gauche vers la droite en passant par le haut.
- **3D** montre colonnes et barres comme des solides devant un sol et un mur du fond, secteurs et anneau inclinés avec une paroi latérale, aires et lignes comme des rubans l'un derrière l'autre. Les étiquettes restent à plat et bien lisibles. Tout graphique (sauf la progression) peut aussi être affiché en 3D après coup avec **3D** dans la barre contextuelle : vous y choisissez aussi la forme du solide (pavé, cylindre, cône, pyramide), l'inclinaison et, pour secteurs et anneau, **Extraire les parts**.

Tout le reste est décrit sous [Graphiques](04-objekte.md#charts) et [Données du graphique](04-objekte.md#dlg-chart).

### Arrière-plans {#simple-elemente-backgrounds}

Un clic place un arrière-plan sur la page actuelle : **Couleurs** (d'abord les couleurs du document ou du CI, puis 66 tons de base clairs, moyens et foncés), **Dégradés** (dont « Dégradé dans la couleur principale » et « Dégradé couleur principale et secondaire », ainsi que plus de 70 dégradés et halos lumineux harmonisés) et 36 **Motifs** comme des points, des rayures, des carreaux, des losanges et des vagues : les uns discrets dans la couleur principale du document, les autres dans des univers de couleurs fixes comme Sable, Sauge, Ciel, Rosé, Nuit ou Craie.

- L'arrière-plan couvre toute la page, fond perdu compris.
- Il se trouve tout en dessous, sur le calque « Arrière-plan », et il est verrouillé. Vous ne le déplacez donc pas par mégarde en cliquant sur la page.
- Un autre arrière-plan remplace le précédent. La vignette de l'arrière-plan actuel est marquée tant que vous ne l'avez pas modifié.
- **Supprimer l’arrière-plan** (première entrée) le retire.

**Ajuster l'arrière-plan :** cliquez sur un endroit de la page où il n'y a que l'arrière-plan. Il est alors sélectionné : un cadre coloré autour de la page l'indique. Il reste verrouillé : les touches fléchées ne le déplacent pas, et le glisser trace comme d'habitude un cadre de sélection. La [barre contextuelle](#simple-context) affiche alors le groupe **Arrière-plan** :

| Bouton | Effet |
|---|---|
| **Couleur** | pour une couleur : la couleur de l'arrière-plan ; sous **Dégradés** aussi un dégradé |
| **Couleur 1**, **Couleur 2**, **Direction** | pour un dégradé : ses deux couleurs et la direction (**Du haut**, **En diagonale**, **De la gauche**, **Radial**) ; sous **Dégradés** un autre dégradé |
| **Motif**, **Fond**, **Taille** | pour un motif : la couleur du motif, la couleur de fond derrière lui et la taille de la vignette |
| **Transparence** | comme pour les autres objets, 0 % = opaque |
| **Modifier …** | ouvre **Éléments › Arrière-plans** ; un clic sur une vignette le remplace, il reste sélectionné |
| **Détacher** | en fait un objet ordinaire au même endroit, tout en dessous de la page. Il peut ensuite être déplacé, mis à l'échelle et pivoté |
| **Retirer** | le retire (aussi avec `Suppr`) |

Chaque modification est une étape d'annulation. `Échap` ou un clic sur un autre objet annule la sélection. Le [menu contextuel](#simple-contextmenu) d'un endroit vide propose aussi **Modifier l’arrière-plan** et **Supprimer l’arrière-plan**. Recolorer via la [Marque](#simple-marke-styles) reste possible.

### Maquettes {#simple-elemente-mockups}

Une **maquette** montre votre design sur une photo : le flyer tenu à deux mains, la carte de visite entre les doigts, l'affiche encadrée au mur, le site web sur l'ordinateur portable, l'étiquette sur le mug. Vous et vos clients voyez ainsi l'effet du résultat imprimé avant qu'il parte à l'imprimerie.

Les photos sont classées par groupes :

| Groupe | Photos |
|---|---|
| **Imprimés** (27) | flyer en main, devant un mur clair, sur le bureau, dans la vieille ville, en pile et sur le tableau en liège ; feuille A4 ; cartes postales ; cartes de visite entre les doigts, verticale, en pile et recto verso ; carte de vœux ; invitation avec enveloppe ; livre ; magazine ; brochure ; carnet ; menu ; papier à lettres avec enveloppe ; calendrier mural ; autocollants ronds et rectangulaires ; billet d'entrée ; photo instantanée |
| **Appareils** (17) | ordinateur portable, smartphone (en main, avec pouce, à l'horizontale, sur le bureau, deux côte à côte), tablette, écran, téléviseur, montre connectée, ordinateur portable et smartphone ensemble |
| **Vêtements et sacs** (12) | T-shirt (blanc, noir, sur cintre, porté), sweat à capuche, sweat-shirt, tote bag, sac en papier, tablier |
| **Emballages** (15) | mug, mug en main, pot de miel, bouteille de vin, flacon cosmétique, canette, bougie en pot, gobelet de café (le design suit l'arrondi) ; sachet de café, carton d'expédition, boîte de produit (face avant et côté), boîte à pizza, boîte cadeau, étiquette sur le couvercle, tube |
| **Murs et cadres** (16) | affiche encadrée, scotchée, sur un mur de briques et avec baguettes en bois ; cadre photo ; toile ; trois cadres ; panneau d'affichage ; arrêt de bus ; vitrine ; roll-up ; stop-trottoir ; plaque de porte |

**Insérer :** cliquez sur une photo. TANGENTA crée après la page actuelle une nouvelle page « Maquette » à la taille de la photo et y place la photo. Dans la surface de la photo se trouve votre page, déformée en perspective et avec la lumière de la photo : les ombres et les reflets restent, les doigts et les bandes adhésives passent par-dessus le design. Si la photo a plusieurs surfaces (par exemple recto et verso de deux cartes de visite), la deuxième surface affiche la page suivante.

- Si des objets sont sélectionnés au moment du clic, la maquette n'affiche que ces objets, par exemple un logo.
- Si vous faites glisser une photo sur la page, elle se place à cet endroit de la page actuelle au lieu d'une nouvelle page.
- Si une maquette est sélectionnée, un clic sur une autre photo ne change que la photo ; ce qu'elle affiche reste. Si la maquette est seule sur sa page, la page prend les proportions de la nouvelle photo (même grand côté) ; sinon, la nouvelle photo tient dans la surface de l’ancienne.

**Elle évolue avec le design :** si vous modifiez votre page, la maquette change aussitôt. Une maquette est enregistrée avec le document et est incluse en pleine résolution lors du téléchargement en PDF ou en image. Le moyen le plus rapide d'obtenir une image de la maquette est de télécharger la page « Maquette » en PNG ou JPG.

Dans la barre contextuelle d'une maquette :

| Bouton | Effet |
|---|---|
| **Affiche : page …** | la page qui se trouve dans la surface (s'il y a plusieurs surfaces, dans la première ; les autres affichent les pages suivantes) |
| **Remplir** / **Afficher en entier** | Remplir couvre entièrement la surface et coupe ce qui dépasse ; Afficher en entier montre toute la page avec un bord blanc |
| **Changer de photo** | autre photo, même page |
| **Convertir en image** | la maquette devient une photo ordinaire et ne suit plus le design |

> **Astuce :** Si le format de la page correspond à la photo (A5 portrait pour le flyer, 85 × 55 mm pour la carte de visite), le design apparaît sans bord et sans fond perdu. Sinon, choisissez **Afficher en entier**.

Les photos ont été créées pour TANGENTA avec une IA d'images ; elles ne montrent aucune personne réelle ni aucune marque. Elles se trouvent dans le fichier « mockups.tgm » à côté du programme. S'il manque, la section affiche un avertissement ; les maquettes déjà insérées sont conservées, car la photo et les surfaces sont enregistrées dans le document.

#### Insérer une maquette (Avancé) {#dlg-mockup}

En « Avancé », **Insertion > Maquette …** ouvre le même catalogue sous forme de boîte de dialogue : en haut le groupe et un champ de recherche, en dessous les photos. Sous **La maquette affiche :**, choisissez une page ou les objets sélectionnés ; avec **Sur une nouvelle page après la page actuelle (au format de la photo)**, vous décidez si la maquette reçoit sa propre page ou se place au milieu de la page actuelle. Un double-clic sur une photo l'insère aussitôt.

Dans la barre de propriétés d'une maquette figurent les mêmes réglages que dans la barre contextuelle de « Simple » : la page affichée par chaque surface, **Remplir** ou **Afficher en entier**, **Changer de photo …** et **Convertir en image**. Comme tout objet, une maquette peut être déplacée, mise à l'échelle, pivotée et dotée d'une transparence ou d'une ombre.

### Plus {#simple-elemente-more}

Les quatre éléments apparaissent sous forme de vignettes avec un véritable aperçu et leur nom en dessous. Un clic agit comme suit :

| Élément | Effet |
|---|---|
| **Tableau** | 3 × 3 cellules au milieu de la page, voir [Tableau](03-werkzeuge.md#tool-table) |
| **Code QR** | adresse web, contact ou texte en code QR, voir [Code QR](07-effekte.md#dlg-qrcode) |
| **QR-facture** | bulletin de versement suisse avec code QR, voir [QR-facture suisse](07-effekte.md#dlg-qrbill) |
| **Code-barres** | EAN-13 et autres ; vous modifiez le contenu dans la barre contextuelle, voir [Code-barres](07-effekte.md#barcode) |

## Texte {#simple-text}

| Bouton | Effet |
|---|---|
| **Ajouter un titre** | grand titre |
| **Ajouter un sous-titre** | taille moyenne |
| **Ajouter du texte courant** | texte normal pour d'autres informations |

Le nouveau texte se place au milieu de la page sous forme de **zone de texte** et est sélectionné. Double-cliquez sur le texte pour le modifier. Modifiez la police, la taille, la couleur et l'alignement dans la [barre contextuelle](#simple-context).

### La zone de texte {#simple-textfeld}

Une zone de texte fait passer le texte à la ligne selon sa largeur, comme un paragraphe dans une lettre :

- **Taper :** si une ligne devient trop longue, le texte passe à la ligne et la zone s'agrandit en hauteur. Si vous supprimez du texte, elle rapetisse de nouveau.
- **Modifier la largeur :** faites glisser la poignée de gauche ou de droite. Le texte se répartit à nouveau ; les lettres restent telles quelles.
- **Agrandir ou réduire :** faites glisser une poignée d'angle. La zone grandit avec sa police, sans être déformée.
- **Faire pivoter :** faites glisser la [poignée de rotation](#simple-handles) ronde sous la zone.

Une nouvelle zone de texte est aussi large que son texte d'exemple ; avec la lettre `T`, elle fait au moins la moitié de la largeur de la page. Si votre texte s'allonge, élargissez la zone avec la poignée latérale.

Les textes des documents plus anciens et de certains modèles n'ont pas de retour à la ligne (texte artistique) : chaque ligne est aussi longue que son texte. Si vous y faites glisser une poignée latérale, le texte devient une zone de texte de cette largeur, avec la même police et la même taille. Un double-clic modifie les deux sortes de la même façon.

D'autres modèles ont des cadres de texte à hauteur fixe. Si vous modifiez leur texte en « Simple », le cadre devient une zone de texte et s'agrandit avec le texte ; ainsi aucun texte ne disparaît en bas du cadre. Les cadres à plusieurs colonnes et les cadres liés gardent leur hauteur fixe.

> **Astuce :** En « Avancé », une zone de texte est un cadre de texte courant dont la hauteur suit le texte, voir [Zones de texte à hauteur automatique](06-text.md#text-autoheight).

Si le document a un paquet CI, les textes prennent ses styles de paragraphe (titre, sous-titre, texte de base). Sous **Styles de paragraphe du document** figurent tous les styles de paragraphe sous forme d'échantillons : un clic applique ce style au texte sélectionné ; si aucun texte n'est sélectionné, il insère un nouveau texte dans ce style.

> **Astuce :** La touche `T` insère aussitôt un texte, voir [Lettres T, R, C et L](#simple-letters).

### Combinaisons de polices {#simple-text-combos}

Sous **Combinaisons de polices** figurent environ 100 mises en forme de texte prêtes à l'emploi. Chacune est un groupe de textes en deux ou trois polices assorties, parfois avec une ligne, un cadre, une étiquette ou un bandeau de couleur. Elles sont classées par rubriques ; chaque rubrique montre quatre mises en forme, **Tout afficher ›** affiche toute la rubrique et **‹ Toutes les combinaisons** ramène à l'aperçu.

| Rubrique | Exemples |
|---|---|
| **Titres et sous-titres** | Titre avec sous-titre, Titre avec barre, étiquette ou surligné, Chapitre, grand chiffre |
| **Soldes et remises** | Soldes en triple, Grand pourcentage, Bouton soldes, Bandeau soldes, Black Week, Liquidation, Étiquette de remise |
| **Prix et offres** | Prix, Étiquette de prix, Prix dans un cercle, 2 pour 1, Nouvelle collection, Livraison gratuite, Bon cadeau |
| **Occasions et événements** | Été en fête, Festival, Inauguration, Concert, Marché hebdomadaire, Pool party, Soirée jeux, Lecture |
| **Invitations et Save the Date** | Invitation, Tu es invité, Save the Date encadré ou avec date, dîner, anniversaire, Mariage |
| **Citations et avis** | Citation, Citation encadrée, Maxime, Le saviez-vous ?, Un fait en chiffres, Avis important, Note manuscrite |
| **Cartes et menus** | Menu du jour, Carte des cafés, Plats avec prix, Menu de midi, Brunch, Happy Hour, Pizza, Desserts |
| **Horaires et infos** | Horaires d’ouverture (aussi en tableau), Ouvert, Congés annuels, Contact, Adresse, Réservation, Wi-Fi, On recrute |
| **Étiquettes** | Fait maison, Étiquette de bocal, Sceau nature, Fait main, Nouveau, Étiquette artisanale, Limité, Étiquette cadeau, Végan |
| **Vœux et fêtes** | Bienvenue, Merci, Joyeux Noël, Bonne année |

Tous les textes sont des textes d'exemple : tant que vous n'en modifiez pas un, [Vérifier avant l’impression](#simple-print-check) le signale.

- **Cliquer** insère la mise en forme au milieu de la page, au plus aux trois cinquièmes de la largeur de la page. **Faire glisser** la place à l'endroit où vous relâchez le bouton de la souris. Dans les deux cas, c'est une seule étape d'annulation.
- **Modifier le texte :** double-cliquez sur un texte du groupe et tapez le vôtre.
- **Couleurs :** les mises en forme arrivent dans les couleurs du document (paquet CI ou [palette de couleurs](#simple-marke-styles)) ; modifiez-les ensuite avec **Modifier les couleurs** dans la barre contextuelle.
- **Polices :** par défaut, chaque mise en forme utilise des polices libres fournies avec TANGENTA. Si le document a un paquet CI ou un [branding](#simple-marke-brandings), l'option **Dans les polices du CI** ou **Dans les polices du document** apparaît au-dessus : activée, les titres prennent la police de titre, les autres textes la police de texte. Si le CI n'autorise aucune police étrangère, l'option est toujours activée.

Si l'une des polices prévues manque sur votre ordinateur, TANGENTA en prend une semblable qui est installée. Avec **Outils > Installer des polices**, vous installez après coup les polices fournies.

## Photos {#simple-fotos}

L'onglet **Photos** est destiné à vos propres images :

- **Insérer une image …** choisit un fichier image sur votre ordinateur. Si un cadre photo est sélectionné, l’image va dans ce cadre ; si rien n’est sélectionné et que la page a exactement un cadre photo vide, elle y va.
- Faites glisser des images depuis l'Explorateur de fichiers sur le champ **Faites glisser vos images ici ou directement sur la page**, ou directement sur la page ou sur un cadre photo.
- **Images du document** affiche les images qui se trouvent déjà dans le document (celles de la page actuelle d'abord). Un clic insère une image une nouvelle fois, un glisser la place à l'endroit voulu ou dans un cadre photo. Si un cadre photo est sélectionné, l'image se place dans le cadre.
- **Rechercher des images sur Internet ›** ouvre l'onglet [Recherche d'images](#simple-bildersuche).

## Recherche d'images {#simple-bildersuche}

L'onglet **Recherche d’images** contient toute la [recherche d'images](10-bildersuche.md#dlg-image-search) : photos et icônes libres de Wikimedia Commons, Openverse et d'autres archives, avec auteur et licence.

1. Saisissez dans le champ de recherche ce que la photo doit montrer, par exemple « tournesol », et cliquez sur **Rechercher**.
2. Cliquez sur une photo : elle se place au milieu de la page. Ou faites-la glisser à l'endroit voulu ou sur un cadre photo.
3. Si un cadre photo est sélectionné, la photo cliquée se place dans le cadre. Un double-clic affiche la photo en grand.

Si la recherche ne trouve rien, **Générer une image avec l’IA : « … »** apparaît sous la remarque : l'IA peint ce que vous cherchez (voir [Générer une image avec l’IA](#simple-elemente-ai)).

Sous **Photos et icônes**, choisissez ce qui est recherché ; **Sources et licences** affiche les archives, l'option **libres d'utilisation uniquement** et les clés. **Afficher :** masque les résultats de certaines archives, **Charger plus** récupère d'autres résultats, **Résolution :** détermine la version insérée. L'auteur et la licence figurent ensuite dans le nom de l'image (onglet **Calques** ou gestionnaire d'objets) et brièvement dans la barre d'état. Certaines archives nécessitent une clé ; la façon de la saisir est décrite sous [Recherche d'images](10-bildersuche.md#dlg-image-search).

> **Attention :** De nombreuses licences libres exigent la mention de l'auteur. Indiquez la source sur votre œuvre terminée, comme l'exige la licence.

## Marque {#simple-marke}

L'onglet **Marque** affiche l'identité visuelle de votre entreprise ou de votre association issue du [paquet CI](17-ci-projekte.md#ci-overview) auquel le document est lié :

| Élément | Effet |
|---|---|
| **Couleurs de marque** | un clic colore l'objet sélectionné. La couleur reste liée au CI : si la couleur de marque change dans le CI, elle suit dans le document. |
| **Polices** | les polices autorisées ; un clic les applique au texte sélectionné |
| **Logos** | un clic insère le logo |
| **Styles de paragraphe** | les styles du CI, comme dans l'onglet Texte |

Sans paquet CI, l'onglet commence par la carte **Style actuel** (voir ci-dessous). En dessous figurent les couleurs **utilisées dans le document** : un clic sur une couleur ouvre la sélection de couleurs, et la couleur choisie la remplace dans tout le document, sur toutes les pages, en une seule étape d'annulation (comme [Modifier la couleur partout](#simple-color-replace)). Viennent ensuite les brandings, tout en bas la ligne **Lier un paquet CI …** (voir [Lier un document à un CI](17-ci-projekte.md#dlg-ci-link)). Avec un paquet CI, sa carte figure en haut, la carte **Style actuel** en dessous.

### Style du document {#simple-marke-styles}

La carte **Style actuel** montre d'un coup d'œil ce qui s'applique dans le document : en haut le nom du branding (ou **Style personnel**, avec **(personnalisé)** si vous avez ensuite modifié une couleur ou une police), dessous les cinq rôles de couleur et la police de titre et de texte, tout en bas un petit aperçu. Avec la carte, vous modifiez les couleurs et les polices de tout le document en une fois : toutes les pages, un clic, une seule étape d'annulation. Vous adaptez ainsi un modèle en quelques secondes aux couleurs de votre association ou de votre entreprise, même sans paquet CI.

Le style est un état du document et est enregistré avec lui, même si le document est encore vide : si vous choisissez un branding, une couleur ou une police, les nouveaux éléments, mises en page et textes prennent aussitôt ce style. Les anciens documents sans style enregistré affichent les couleurs et les polices que TANGENTA trouve dans leurs objets.

#### Rôles des couleurs {#simple-marke-roles}

Le style comporte cinq rôles de couleur, sous forme de champs ronds avec le nom en dessous (la valeur de couleur figure dans l'info-bulle) :

| Rôle | Sous le champ | Ce qui en fait partie |
|---|---|---|
| **Couleur principale** | Princ. | la teinte (hors noir, blanc et gris) qui couvre la plus grande surface, par exemple un bandeau de couleur ou le titre |
| **Couleur secondaire** | Second. | la teinte suivante |
| **Accent** | Accent | la couleur restante la plus intense, souvent de petits éléments accrocheurs |
| **Arrière-plan** | Fond | la couleur d'arrière-plan des pages ou l'[arrière-plan](#simple-elemente-backgrounds) |
| **Texte** | Texte | la couleur de la plupart des textes |

Un clic sur un champ ouvre la sélection de couleurs (avec **Autres couleurs …**) ; la nouvelle couleur remplace le rôle dans tout le document. Les tons plus clairs et plus foncés de la même couleur suivent : une nuance légère de la couleur principale devient une nuance légère de la nouvelle. Même si aucun objet du document n'a ce rôle, la couleur s'applique aussitôt : pour l'arrière-plan, elle définit la couleur d'arrière-plan des pages ; pour les autres rôles, les nouveaux éléments, mises en page et textes prennent cette couleur. Un document sans style affiche pour les rôles manquants une couleur de base discrète.

#### Polices du document {#simple-marke-fonts}

Sous les rôles de couleur figurent la **police de titre** (la plus grande police du document) et la **police de texte** (celle qui compte le plus de caractères), chacune écrite dans sa propre police ; sans texte dans le document, la police enregistrée du style s'applique. Un clic ouvre une liste avec un champ de recherche ; la police choisie s'applique à tous les titres ou à tout le reste du texte, les styles de paragraphe changent avec elle, en une seule étape d'annulation. Sont des titres les textes nettement plus grands que le corps de texte (au moins un quart), les paragraphes avec un style de titre et les textes « Titre » et « Sous-titre » de l'onglet Texte.

#### Brandings {#simple-marke-brandings}

Un **branding** est un ensemble de couleurs et de polices : une palette de cinq couleurs, une pour chaque rôle, et une paire de polices composée d'une police de titre et d'une police de texte. Il existe environ 100 brandings, classés par catégories : **Professionnel**, **Moderne**, **Élégant**, **Brochure**, **Chaud**, **Froid**, **Nature**, **Ludique**, **Printemps**, **Été**, **Automne**, **Hiver**, **Rétro** et **Festif**. Chaque catégorie montre une rangée de trois exemples ; **Tout afficher ›** montre toute la catégorie, **‹ Tous les brandings** ramène en arrière. Les vignettes montrent une petite page aux couleurs du branding, avec un titre dans la police de titre.

Si vous laissez un instant la souris sur un branding, une grande page d'exemple apparaît à côté de la bande des pages : titre et sous-titre dans la police de titre, un paragraphe dans la police de texte, les aplats en couleur principale, secondaire et d'accent, la couleur d'arrière-plan comme page et un cadre photo comme espace réservé. Vous voyez ainsi précisément les couleurs et les polices sans rien modifier. L'aperçu disparaît dès que la souris quitte la vignette.

Un clic applique le branding à tout le document, en une seule étape d'annulation. Les couleurs recolorent le document : aplats, dégradés, motifs, contours, texte, ombres portées, tableaux et diagrammes, ainsi que les styles de paragraphe, la [palette du document](05-fuellung-kontur.md) et la couleur d'arrière-plan des pages. Si le document n'a pas encore d'arrière-plan et que le fond de la palette n'est pas blanc, les pages le reçoivent comme couleur d'arrière-plan, afin que, par exemple, le texte clair d'une palette sombre reste lisible. Si en revanche le fond est sombre ou d'une couleur vive (par exemple une affiche rouge avec du texte blanc) et que la palette est claire, le clair et le foncé restent tels quels : le fond prend la couleur principale de la palette (ou sa couleur de texte foncée), le texte son fond clair. Pour les polices : tous les titres prennent la police de titre, le reste du texte la police de texte. Ce qui compte comme titre se décide d’après la taille du texte, page par page : une carte avec de longues listes de prix en petits caractères ne fait pas du texte courant d’un flyer sur une autre page un titre.

Le texte reste lisible : si un texte ne se détache presque plus de son fond après le changement de couleurs (par exemple un titre dans une couleur secondaire claire sur papier blanc), il garde sa teinte et devient plus foncé ou plus clair jusqu’à être bien lisible ; un texte neutre prend la couleur du texte ou du fond de la palette. Sur un dégradé, c’est la couleur à l’endroit du texte qui compte. Un texte clair reste clair, un texte foncé reste foncé ; il ne change de côté que si même le blanc ou le noir ne suffit pas de son côté et que l’autre côté est nettement plus lisible. Sinon, il reste tel quel, de même que le texte sur des photos et les couleurs maison d’une CI. Pour le reste, **Vérifier avant l’impression …** ne signale aucun contraste faible après un branding.

Le branding choisi vaut ensuite comme style du document et est enregistré avec lui : les nouvelles formes, autocollants, mises en page, textes et combinaisons de polices prennent ses couleurs et ses polices. Le branding choisi est encadré tant que vous ne l'avez pas modifié. Une vignette grisée nécessite une police absente de votre ordinateur ; son infobulle et l'indication au-dessus mènent à **Installer les polices …**.

#### Ce qui reste inchangé {#simple-marke-keep}

Les objets et les calques verrouillés conservent leurs couleurs et leurs polices (l'arrière-plan verrouillé sur le calque « Arrière-plan » change toutefois de couleur), de même que les photos et les maquettes. Les couleurs liées à une couleur de marque du CI restent liées au CI.

Avec un paquet CI, le **CI** figure en premier comme branding (couleurs de marque et polices du CI). Si le CI n'autorise ni couleurs ni polices étrangères, seul celui-ci est proposé ; s'il n'en autorise qu'un des deux, les brandings ne modifient que la partie autorisée.

### Couleurs des photos {#simple-photo-colors}

Si le document contient des photos, la section **Couleurs des photos** affiche leurs couleurs principales (celles des photos de la page actuelle d'abord). Un clic sur une couleur colore l'objet sélectionné. **Appliquer comme palette de couleurs** en fait une palette : les couleurs les plus intenses deviennent la couleur principale et la couleur secondaire, la plus claire (éclaircie) l'arrière-plan, la plus foncée la couleur du texte. Les mêmes couleurs de photos figurent dans la sélection de couleurs de la barre contextuelle sous **Couleurs photo**. Pour reprendre les couleurs d'une seule photo, cliquez sur la photo avec le bouton droit de la souris : **Reprendre les couleurs de la photo**.

### Changer la couleur partout {#simple-color-replace}

Remplacer une couleur du document par une autre sur toutes les pages :

1. Dans l'onglet **Marque**, cliquez sur **Changer la couleur partout …**.
2. Sous **Quelle couleur remplacer ?**, choisissez une couleur du document.
3. Choisissez la nouvelle couleur.

C'est exactement cette couleur qui est remplacée, partout où elle apparaît : remplissages, étapes de dégradé, motifs, contours, texte, effets et styles. L'opacité est conservée. Les objets verrouillés et les photos restent tels quels. Le tout constitue une seule étape d'annulation.

C'est plus rapide depuis la barre contextuelle : avec un objet sélectionné, ouvrez la sélection de couleurs, activez en bas **Changer partout** et cliquez sur la nouvelle couleur. Ce n'est alors pas seulement l'objet qui reçoit la nouvelle couleur, mais chaque endroit du document qui avait l'ancienne couleur.

Si des objets portent la couleur en tant que couleur de marque liée du CI, TANGENTA pose la question dans la fenêtre **Changer la couleur partout** : ces objets restent liés au CI et conservent leur couleur ; **Changer les autres** remplace la couleur à tous les autres endroits.

## IA {#simple-ki}

L'onglet **IA** réunit les fonctions d'IA sous forme de grands boutons. Un bouton reste grisé tant que rien d'approprié n'est sélectionné ; son info-bulle en indique la raison.

| Bouton | Effet | Nécessite |
|---|---|---|
| **Générer une image avec l’IA** | une nouvelle image d'après votre description, 1 à 4 variantes (voir [Générer une image avec l’IA](#simple-elemente-ai)) | accès IA avec modèle d'image |
| **Dessiner avec l’IA** | un modèle d'image dessine la photo au crayon, au fusain ou à l'aquarelle | accès IA avec modèle d'image |
| **Améliorer l’image** | optimiser les couleurs et la lumière avec l'IA | accès IA avec modèle d'image |
| **Agrandir l’image** | complète l'image manquante jusqu'au bord de la page avec fond perdu | accès IA avec modèle d'image |
| **Augmenter la résolution** | plus de pixels pour l'impression, la taille sur la page ne change pas | uniquement cet ordinateur |
| **Détourer** | supprime l'arrière-plan, sur cet ordinateur sans envoi | uniquement cet ordinateur |
| **Traits artistiques** | crayon, fusain, aquarelle et styles de peinture comme Monet ou Van Gogh, sans cloud | uniquement cet ordinateur |
| **Traduire le texte** | traduit les pages d'un document multilingue (voir [Documents multilingues](11-seiten-ebenen.md#languages)) | accès IA |
| **Assistant IA** | travailler avec l'IA dans le document : demander, modifier, créer (voir [Assistant IA](09-ki.md#docker-ai)) | accès IA |

Les boutons d'image ouvrent les versions simplifiées des outils d'image, voir [Modifier des images](#simple-image). Si aucun accès IA n'est encore configuré, **Configurer l’IA …** mène à **Outils > Options > Global > IA** (voir [Accès IA](09-ki.md#dlg-ai-accounts)). Pour les images, il faut un accès à OpenAI ou Google Gemini avec une clé API ; le fournisseur facture selon la consommation. Détourer, Augmenter la résolution et Traits artistiques calculent sur votre ordinateur et ne coûtent rien.

## Calques {#simple-ebenen}

L'onglet **Calques** liste les objets de la page actuelle. Le haut de la liste est au premier plan.

- Un **clic** sur une entrée sélectionne l'objet.
- **Faire glisser** dans la liste change l'ordre : ce que vous faites glisser vers le haut se trouve ensuite devant les autres objets.
- L'**œil** masque un objet et l'affiche de nouveau. Les objets masqués n'apparaissent ni à l'écran, ni à l'impression, ni dans les PDF et les images.
- Le **cadenas** verrouille un objet : il ne peut plus être déplacé ni modifié. Vous protégez ainsi, par exemple, un arrière-plan.

S'il n'y a encore rien sur la page, l'onglet l'indique. Le [gestionnaire d'objets](11-seiten-ebenen.md#docker-objects) d'« Avancé » offre davantage de possibilités.

## Lettres T, R, C et L {#simple-letters}

En « Simple », une seule lettre insère aussitôt un objet au milieu de la page visible et le sélectionne :

| Touche | Insère |
|---|---|
| `T` | une [zone de texte](#simple-textfeld) ; vous pouvez commencer à taper tout de suite |
| `R` | un rectangle |
| `C` | un cercle |
| `L` | une ligne |

Les lettres n'agissent que si vous n'êtes pas en train de modifier un texte et qu'aucun champ de saisie n'a le curseur. Lorsque vous tapez dans un texte ou dans un champ, elles s'écrivent normalement. Dans « Avancé », ces lettres n'ont pas cet effet.

## Recherche de commandes {#simple-command-search}

La **Recherche de commandes** trouve n'importe quelle commande de TANGENTA, y compris celles qui manquent dans les menus courts de « Simple », ainsi que les passages correspondants de l'aide. Vous accédez ainsi par exemple à « Adapter le texte au trajet », « Publipostage » ou « Imposition » sans passer en « Avancé ».

Voici comment l'ouvrir :

- appuyez sur `/` (uniquement en « Simple », pas pendant que vous écrivez dans un texte ou dans un champ),
- appuyez sur `Ctrl+F` (dans toutes les perspectives sauf « Adobe® InDesign® » : là, `Ctrl+F` recherche du texte comme d'habitude),
- cliquez sur **Rechercher** dans la [barre supérieure](#simple-topbar) ou
- choisissez **Aide > Recherche de commandes …**.

Tapez ce que vous voulez faire, par exemple « courbes », « fond perdu » ou « insérer une page ». Les résultats apparaissent dès la saisie, même sans accents (« resolution » trouve « résolution ») et avec des mots anglais (« export »).

| Partie de la liste | Signification |
|---|---|
| **Commandes** | le nom de la commande, en dessous son menu (par exemple **Bitmaps**), à droite le raccourci clavier ; les commandes à cocher affichent **activé** ou **désactivé** |
| commandes grisées | indisponibles pour l'instant ; la raison figure en dessous, par exemple « Sélectionnez d’abord une image. » |
| **Aide** | sections de l'aide ; un clic ouvre l'aide à cet endroit |
| **Rechercher dans toute l’aide : « … »** | ouvre l'aide avec toutes les pages qui contiennent ces mots |

Sans terme de recherche, la liste affiche **Utilisés récemment** et des **Suggestions** adaptées à la sélection, pour une image par exemple **Augmenter la résolution avec l’IA …**.

Avec `↑` et `↓`, vous choisissez un résultat, `Enter` l'exécute, `Esc` ferme la recherche ; un clic sur un résultat a le même effet que `Enter`. La commande agit exactement comme depuis le menu, avec sa propre étape d'annulation. En « Avancé », la Recherche de commandes existe aussi (`Ctrl+F`, **Aide > Recherche de commandes …**).

## La barre contextuelle {#simple-context}

La barre contextuelle en haut n'affiche que l'essentiel pour ce que vous avez sélectionné. C'est la barre de propriétés d'« Avancé » sous une forme courte, avec de grands boutons.

| Sélection | Boutons |
|---|---|
| rien | **Format de page** (avec **Taille personnalisée**), largeur et hauteur, **Portrait** et **Paysage**, **Arrière-plan** (couleur des pages), **Fond perdu :** |
| texte | **Police**, **Plus petit**, taille de police, **Plus grand**, **Couleur**, **Gras**, **Italique**, **Alignement** (aligné à gauche, centré, aligné à droite, justifié), **Souligné**, **Barré**, **Majuscules et minuscules**, **Liste**, **Espacements**, **Effets**, **Transparence**, voir [Mettre en forme le texte](#simple-context-text) et [Effets de texte](#simple-text-effects) |
| forme, groupe, cadre photo | **Remplissage**, **Contour** (épaisseur et couleur, **Aucun contour**), **Angles** (pour les rectangles), **Transparence**, **Miroir** ; pour un cadre photo vide, d'abord **Image IA …** (voir [Générer une image avec l’IA](#simple-elemente-ai)) |
| illustration (multicolore) | **Modifier les couleurs** au lieu de **Remplissage**, voir [Modifier les couleurs](#simple-graphics-colors), en plus **Contour**, **Transparence** et **Miroir** |
| ligne | **Couleur**, **Épaisseur**, **Type de tiret**, **Extrémités de ligne** (aussi **Début** et **Fin** séparément, voir [Lignes](#simple-elemente-lines)), **Transparence**, **Miroir** |
| image | les outils d'image, voir [Modifier des images](#simple-image) ; en plus **Bordure**, **Transparence** et **Miroir** |
| graphique | **Type**, **Modifier les données …**, **Couleurs**, **Légende**, afficher les valeurs, empilé, **3D**, **Transparence** |
| tableau | **Style**, **Couleur**, **Lignes**, **Transparence**, voir [Tableaux](#simple-elemente-tables) |
| arrière-plan de la page | **Couleur** ou **Couleur 1**, **Couleur 2** et **Direction** ou **Motif**, **Fond** et **Taille**, ainsi que **Transparence**, **Modifier …**, **Détacher** et **Retirer**, voir [Arrière-plans](#simple-elemente-backgrounds) |

À chaque sélection (sauf l'arrière-plan) s'ajoutent : **Position** (vers l'avant et vers l'arrière, aligner sur la page, voir [Position](#simple-position)), **Reproduire la mise en forme** (voir [Reproduire la mise en forme](#simple-format-painter)), **Dupliquer** (`Ctrl+D`), **Supprimer** (`Del`), **Verrouiller** ou **Déverrouiller** et **Plus …**.

Si la fenêtre est étroite, les boutons n'affichent que leur icône (le nom figure alors dans l'info-bulle), et le champ de la police se rétrécit.

**Plus …** ouvre les boîtes de dialogue complètes comme dans « Avancé », selon la sélection par exemple **Caractère et paragraphe …**, **Styles …**, **Remplissage …**, **Remplissage dégradé …**, **Plume de contour …**, **Angles …**, **Transformer …** et **Propriétés de l’objet …**. Si rien n'est sélectionné, il propose **Mise en page …**, **Arrière-plan …** et **Gérer les pages …** ; pour une image, toutes les commandes du menu **Bitmaps**.

**Choisir des couleurs :** un bouton de couleur ouvre une sélection avec les **Couleurs de marque** du CI, les **Couleurs du document**, les **Couleurs photo** (couleurs principales des photos du document, voir [Couleurs des photos](#simple-photo-colors)) et les **Couleurs de base** (40 couleurs : des gris, puis une teinte par colonne dans les nuances claire, vive, profonde et foncée) ; **Aucune** supprime la couleur, **Autres couleurs …** ouvre la boîte de dialogue complète des couleurs. Une couleur de marque reste liée au CI. Pour un **remplissage** (pas pour le contour ni le texte), les **Dégradés** suivent comme sous [Arrière-plans](#simple-elemente-backgrounds), les deux premiers tirés des couleurs du document ; **Tout afficher** les montre tous. Un clic remplit les objets sélectionnés avec le dégradé ; sa direction dépend de l'objet. Le dégradé actuel est marqué. Si la couleur actuelle apparaît aussi ailleurs dans le document, l'option **Changer partout** figure en bas : activée, la couleur choisie la remplace sur toutes les pages, voir [Changer la couleur partout](#simple-color-replace).

**Fond perdu :** distance jusqu'à laquelle les arrière-plans et les images peuvent dépasser le bord de la page. Les imprimeries demandent généralement 3 mm. La valeur s'applique aussi à **PDF pour l’imprimerie**.

### Mettre en forme le texte {#simple-context-text}

Si vous êtes en train de modifier un texte, les boutons agissent sur la sélection ou sur le paragraphe contenant le curseur ; si le texte est seulement sélectionné, sur tout le texte.

| Bouton | Effet |
|---|---|
| **Souligné**, **Barré** | trait sous le texte ou à travers le texte ; un second clic le retire |
| **Majuscules et minuscules** (aA) | **Comme saisi**, **MAJUSCULES**, **minuscules** ou **Petites majuscules**. Seul l'affichage change : si vous choisissez de nouveau **Comme saisi**, le texte apparaît tel que vous l'avez tapé |
| **Liste** | **Aucune liste**, **Puces** (•) ou **Numérotation** (1., 2., 3. …). Les numéros se suivent sur les paragraphes numérotés consécutifs ; chaque paragraphe (`Enter`) est un élément de la liste |
| **Espacements** | **Interlettrage** (en millièmes de la taille de police, −200 à 800 ; 0 = normal) et **Interligne** (50 à 300 % ; 100 % = normal), chacun avec un curseur. Pendant que vous faites glisser, vous voyez l'effet ; le tout constitue une seule étape d'annulation |
| **Transparence** | comme pour les formes, 0 % = opaque |

### Effets de texte {#simple-text-effects}

**Effets** dans la barre contextuelle ouvre, pour un texte sélectionné, une sélection avec des aperçus : chaque vignette montre les premiers caractères de votre texte dans sa police et sa couleur, avec l'effet. Un clic applique l'effet à tous les textes sélectionnés ; en dessous, le curseur **Intensité** règle la force de l'effet.

| Groupe | Effet | Résultat |
|---|---|---|
| **Style** | **Aucun** | retire l'effet de style ; un texte creux est de nouveau rempli |
| | **Ombre** | ombre en biais sous le texte ; intensité = distance et douceur |
| | **Soulevé** | ombre douce juste en dessous : le texte flotte au-dessus de la page |
| | **Creux** | seulement le contour des lettres, dans la couleur du texte ; intensité = épaisseur du trait |
| | **Contour** | bordure colorée autour des lettres, le remplissage reste ; intensité = largeur de la bordure |
| | **Lueur** | halo doux de la couleur du texte (pour un texte noir ou gris, dans la couleur principale du document) |
| | **Décalé** | lettres creuses sur un aplat de couleur décalé |
| | **Arrière-plan** | aplat de couleur derrière le texte pour le mettre en valeur ; intensité = débord autour du texte |
| | **Bloc** | ombre massive comme taillée dans un bloc |
| **Forme** | **Droit** | retire la déformation |
| | **Arche** | texte en arc ; curseur vers la droite = par le haut, vers la gauche = par le bas |
| | **Vague** | texte en vague |
| | **Renflement** | texte plus haut au milieu |
| | **Perspective** | le texte fuit vers l'arrière |

- Un style et une forme peuvent se combiner, par exemple **Ombre** avec **Arche**. Le curseur agit sur l'effet sur lequel vous avez cliqué en dernier ; l'intitulé à sa gauche le nomme.
- Chaque clic est une étape d'annulation, de même que chaque déplacement du curseur.
- Contour, Arrière-plan, Décalé et Bloc utilisent une couleur du document qui se distingue nettement du texte (généralement la couleur secondaire).
- Le texte reste du texte : vous continuez à le modifier par un double-clic. Si vous modifiez ensuite fortement le texte ou la largeur, cliquez à nouveau sur la forme pour qu'elle s'ajuste.
- Les effets sont ceux d'« Avancé » : [Ombre portée et ombre bloc](07-effekte.md), contour du texte et [Enveloppe](07-effekte.md#docker-envelope). Vous y réglez précisément la couleur, la direction et tout le reste. Dans le PDF et à l'impression, ils ont le même aspect que sur la page.

### Lignes, bordure et miroir {#simple-context-lines}

| Bouton | Effet |
|---|---|
| **Type de tiret** (lignes) | continu, tireté, pointillé et autres styles de ligne |
| **Extrémités de ligne** (lignes) | **Sans flèche**, **Flèche à la fin**, **Flèche au début**, **Flèches aux deux extrémités** |
| **Bordure** (images) | un cadre autour de l'image : **Aucune bordure**, une épaisseur (une image sans bordure en reçoit alors une gris foncé) et **Couleur de bordure …** |
| **Miroir** | **Miroir horizontal** (échanger la gauche et la droite) ou **Miroir vertical** (échanger le haut et le bas) |

### Position {#simple-position}

**Position** ouvre un panneau déroulant en deux parties. Il reste ouvert jusqu'à ce que vous cliquiez à côté ; vous essayez ainsi plusieurs positions l'une après l'autre.

| Partie | Boutons |
|---|---|
| **Calque** | **Mettre au premier plan**, **Avancer**, **Reculer**, **Mettre à l’arrière-plan**. Un arrière-plan verrouillé reste toujours tout en dessous |
| **Aligner sur la page** | **Gauche**, **Centre**, **Droite**, **Haut**, **Milieu**, **Bas** : place la sélection contre le bord de la page ou au milieu de la page |

Si plusieurs objets sont sélectionnés, **Aligner sur la page** les déplace comme un tout ; leur position les uns par rapport aux autres reste la même. Chaque clic est une étape d'annulation. Si vous voulez aligner des objets les uns sur les autres ou les placer au millimètre près, passez pour cette étape en « Avancé » (**Disposition > Aligner et distribuer**) ou utilisez **Plus … > Transformer …**.

### Reproduire la mise en forme {#simple-format-painter}

**Reproduire la mise en forme** (le rouleau de peinture) donne à un objet l'aspect d'un autre :

1. Sélectionnez l'objet qui a déjà l'aspect souhaité.
2. Cliquez dans la barre contextuelle sur **Reproduire la mise en forme** (ou dans le [menu contextuel](#simple-contextmenu)). Le pointeur de la souris devient un rouleau de peinture.
3. Cliquez sur l'objet qui doit recevoir cette mise en forme. `Esc` annule.

| De → vers | Ce qui est transféré |
|---|---|
| texte → texte | police, taille, couleur, gras, italique et les autres formats de caractère, le format de paragraphe (alignement, espacements), contour et transparence ; le texte lui-même reste |
| forme → forme | remplissage, contour (couleur, épaisseur, type de tiret, extrémités de ligne) et transparence |
| texte → forme, forme → texte | la couleur (la couleur du texte devient le remplissage et inversement), le contour et la transparence |
| depuis une image ou vers une image | bordure et transparence |

Le transfert est une étape d'annulation ; ensuite, l'objet cible est sélectionné.

## Poignées : redimensionner et faire pivoter {#simple-handles}

Un objet sélectionné affiche des poignées rondes aux angles, des barres sur les côtés et, en dessous, la **poignée de rotation**, un bouton rond avec une flèche.

| Poignée | Effet |
|---|---|
| angle | modifie la taille de façon uniforme, rien n'est déformé ; un texte grandit avec sa police |
| côté | modifie uniquement la largeur ou la hauteur d'une forme ou d'une image. Un texte n'a que les poignées de gauche et de droite : elles modifient la largeur de la [zone de texte](#simple-textfeld), les lettres restent telles quelles. Un cadre de texte à hauteur fixe a en plus les poignées du haut et du bas pour sa hauteur ; un texte pivoté n'a que les angles |
| poignée de rotation | fait pivoter autour du centre de la sélection. Elle s'enclenche à 0°, 45°, 90° … ; avec `Shift` ou `Ctrl`, elle tourne par pas de l'[Angle de contrainte](20-optionen.md#opt-ws-edit) (15° par défaut). L'angle s'affiche à côté du pointeur, compté dans le sens des aiguilles d'une montre (un quart de tour vers la droite affiche 90°) |

- Si plusieurs objets sont sélectionnés ou si un groupe contient du texte, il n'y a que les angles et la poignée de rotation ; ainsi aucune police n'est déformée.
- `Shift` pendant que vous faites glisser une poignée modifie la taille à partir du centre.
- Si la poignée de rotation se trouve en bas, hors de la fenêtre, elle s'affiche au-dessus de l'objet.

En « Avancé », les poignées habituelles s'appliquent : un second clic sur la sélection affiche les poignées de rotation et d'inclinaison.

## Le menu contextuel {#simple-contextmenu}

En « Simple », un clic droit sur un objet ouvre un menu court :

| Entrée | Effet |
|---|---|
| **Modifier les données du graphique …** | seulement pour un graphique, tout en haut : ouvre la boîte de dialogue [Données du graphique](04-objekte.md#dlg-chart) |
| **Copier**, **Coller**, **Dupliquer**, **Supprimer** | comme `Ctrl+C`, `Ctrl+V`, `Ctrl+D` et `Del` |
| **Reproduire la mise en forme** | voir [Reproduire la mise en forme](#simple-format-painter) |
| **Aligner sur la page ›** | **Gauche**, **Centre**, **Droite**, **Haut**, **Milieu**, **Bas**, comme sous [Position](#simple-position) |
| **Calque ›** | **Mettre au premier plan**, **Avancer**, **Reculer**, **Mettre à l’arrière-plan** |
| **Lien …**, **Texte de remplacement …** | un lien ou une description pour les lecteurs d'écran sur l'objet |
| **Reprendre les couleurs de la photo** | uniquement pour une photo : ses couleurs principales comme palette de couleurs sur tout le document, voir [Couleurs des photos](#simple-photo-colors) |
| **Verrouiller l'objet** ou **Déverrouiller l'objet** | un objet verrouillé ne peut plus être déplacé ni modifié |
| **Grouper** ou **Dissocier** | réunit plusieurs objets sélectionnés en un groupe ou le dissout |
| **Toutes les commandes …** | ouvre au même endroit le menu contextuel complet comme dans « Avancé » |

Un clic droit sur un emplacement vide propose **Coller**, **Tout sélectionner** et **Toutes les commandes …** ; si la page a un [arrière-plan](#simple-elemente-backgrounds), aussi **Modifier l’arrière-plan** (le sélectionne, la barre contextuelle affiche ses boutons) et **Supprimer l’arrière-plan**.

## Modifier des images {#simple-image}

Si vous sélectionnez une image, la barre contextuelle affiche les outils d'image. Ils proposent les fonctions d'image d'« Avancé » sous une forme simple : un clic ou quelques suggestions avec aperçu, au plus un curseur **Intensité**, puis **Appliquer**. **Plus …** ouvre chaque fois la boîte de dialogue complète avec tous les réglages. Chaque **Appliquer** est une étape d'annulation.

| Bouton | Effet |
|---|---|
| **Améliorer** | optimiser l'image avec l'IA : couleurs, lumière et netteté |
| **Agrandir** | agrandir l'image avec l'IA, par exemple jusqu'au bord de la page avec fond perdu |
| **Détourer** | supprimer l'arrière-plan en un clic ; la flèche à côté ouvre l'**Assistant de détourage …** |
| **Effets** | traits artistiques, filtres photo, créatif et 3D avec aperçus |
| **Recadrer** | tracer un cadre autour de l'image et recadrer |
| **Redresser** | redresser un horizon penché avec un curseur |
| **Vectoriser** | convertir en vecteurs (SuperTrace) |
| **Augmenter la résolution** | plus de pixels avec l'IA pour l'impression, la taille sur la page ne change pas |

Si un bouton est grisé, son info-bulle en indique la raison, par exemple : « L’image est verrouillée. Déverrouillez-la d’abord pour la modifier. »

### Améliorer {#simple-image-improve}

La boîte de dialogue **Améliorer l’image** propose les suggestions **Naturel**, **Vif**, **Chaud**, **Froid** et **Lumineux**.

- **Améliorer avec l’IA** envoie l'image au fournisseur d'IA configuré. L'IA a généralement besoin d'une demi-minute à deux minutes. Chaque demande donne une variante ; **Appliquer** la reprend, **Autre variante** interroge à nouveau l'IA.
- **Ajuster automatiquement sans IA** équilibre les tons et les couleurs directement dans TANGENTA, sans IA et sans frais.

S'il manque un accès IA avec modèle d'image, **Configurer l’IA …** mène aux options. Pour en savoir plus : [Optimiser l'image avec l'IA](08-bitmaps.md#dlg-ai-image).

### Agrandir {#simple-image-expand}

La boîte de dialogue **Agrandir l’image** fait peindre par l'IA l'image manquante sur les bords. Suggestions :

| Suggestion | Effet |
|---|---|
| **Jusqu’au bord de la page avec fond perdu** | l'image dépasse ensuite le bord de la page |
| **Rapport …** | complète l'image selon d'autres proportions |
| **Remplir le cadre** | remplit entièrement le cadre photo |
| **Libre (mm par côté) …** | dimensions personnalisées pour chaque côté |

L'aperçu montre la nouvelle taille en pixels et la bordure en damier que l'IA va peindre. **Agrandir avec l’IA** lance l'opération. Pour en savoir plus : [Agrandir l'image avec l'IA](08-bitmaps.md#dlg-ai-expand).

### Détourer

**Détourer** supprime l'arrière-plan en un clic. Le modèle d'IA calcule sur cet ordinateur, aucune image n'est envoyée. Une fenêtre affiche les étapes **Charger le modèle**, **L’IA cherche le sujet** et **Calculer les bords**. Pour les images difficiles (cheveux, verre, couleurs semblables), la flèche à côté du bouton ouvre l'[Assistant de détourage](08-bitmaps.md#dlg-cutout-assistant).

### Effets {#simple-image-effects}

La boîte de dialogue **Effets** affiche à gauche des aperçus de votre photo, classés par groupes :

| Groupe | Effets |
|---|---|
| **Traits artistiques** | Crayon, Fusain, Aquarelle, Peinture à l'huile et les styles de peinture Monet, Renoir, Van Gogh, Seurat et Cézanne |
| **Filtres photo** | Automatique, Plus chaud, Plus froid, Plus clair, Plus vif, Noir et blanc, Bichromie, Flou, Plus net |
| **Créatif** | Vignette, Cadre, Mosaïque, Cristaux, Bloc de verre, Similitramé, Affiche, Solarisation, Verre fumé |
| **3D** | Relief, Sphère, Gonflement, Pincement, Rotation, Perspective, Cylindre, Page enroulée |

1. Cliquez sur un aperçu. Le grand aperçu apparaît à droite.
2. Réglez avec **Intensité :** la force de l'effet.
3. **Comparer avant et après** affiche l'original pour comparaison.
4. Cliquez sur **Appliquer**.

**Plus …** ouvre la boîte de dialogue complète de cet effet, voir [Effets bitmap](08-bitmaps.md#dlg-bitmap-effects).

### Recadrer

**Recadrer** place sur l'image un cadre avec des poignées. Faites glisser les poignées jusqu'à ce que seul le cadrage souhaité se trouve dans le cadre, puis double-cliquez dans le cadre ou appuyez sur `Enter`.

### Redresser {#simple-image-straighten}

Faites glisser le curseur **Rotation :** jusqu'à ce que l'horizon ou les bords soient parallèles aux repères. Le bord est ensuite recadré pour qu'il ne reste aucun coin vide. **0°** remet le curseur à zéro. Pour en savoir plus : [Redresser l'image](08-bitmaps.md#dlg-straighten).

### Vectoriser {#simple-image-trace}

La vectorisation transforme l'image en surfaces vectorielles que l'on peut agrandir et recolorer sans perte de qualité. Choisissez une suggestion :

| Suggestion | Pour |
|---|---|
| **Logo** | peu d'aplats de couleur nets aux bords lisses |
| **Photo détaillée** | nombreuses couleurs et détails fins |
| **Dessin au trait** | lignes sombres sur fond clair, par exemple un croquis |

Pour en savoir plus : [SuperTrace](08-bitmaps.md#dlg-trace).

### Augmenter la résolution

**Augmenter la résolution** ouvre la boîte de dialogue [Augmenter la résolution avec l’IA](08-bitmaps.md#dlg-ai-upscale). Elle augmente la résolution des photos trop petites pour l'impression, si vous le souhaitez pour toutes les images du document à la fois.

### Dessiner avec l'IA {#simple-image-draw}

Choisissez un style (**Crayon**, **Fusain**, **Encre**, **Aquarelle**, **Impressionnisme**) et décrivez si vous le souhaitez ce que vous voulez, par exemple « trait doux » ou « plus de couleur ». **Dessiner** envoie l'image au modèle d'image. Pour en savoir plus : [Dessiner avec l'IA](08-bitmaps.md#dlg-ai-art).

## Pages : la bande des pages {#simple-pages}

La bande des pages à droite de la page montre toutes les pages en petites vignettes les unes sous les autres. La page actuelle est mise en évidence.

| Élément | Effet |
|---|---|
| clic sur une miniature | passe à cette page |
| Double-clic sur une vignette | passe à cette page et l’ajuste à la fenêtre |
| Touches fléchées | vers la page suivante ou précédente |
| glisser une miniature | réorganise les pages (une étape d'annulation) |
| Clic droit sur une vignette | **Dupliquer** ou **Supprimer** la page, ainsi que **Pages à droite** et **Pages en bas** |
| Clic droit à côté | **Pages à droite** et **Pages en bas** |
| **+** | insère après la page actuelle une page de même taille |
| **Affichage en grille** | affiche toutes les pages côte à côte (affichage multipage) ; vous pouvez aussi les y modifier |
| Zoom | **Zoom sur la page** ou un niveau fixe de 25 % à 400 % |

### À droite ou en bas {#simple-pages-placement}

Les écrans larges (16:9) manquent de hauteur, et les formats portrait comme les flyers, affiches et lettres dépendent de la hauteur. C’est pourquoi la bande est d’emblée à droite : la page devient plus grande. Si vous travaillez surtout en paysage, vous la préférerez peut-être sous la page.

- **Affichage › Pages en bas** : la bande est horizontale sous la page, les vignettes côte à côte.
- **Affichage › Pages à droite** : de nouveau verticale à droite.

Les deux mêmes commandes figurent dans le menu contextuel de la bande. TANGENTA mémorise votre choix pour le prochain démarrage. Si vous ouvrez via **Plus …** un panneau ancré comme **Propriétés de l’objet**, il se place à gauche de la bande ; la bande garde sa largeur.

### Taille de la bande {#simple-pages-size}

Tirez la bande par son bord, vers la page, pour l'élargir ou la rétrécir (en bas : l'agrandir ou la réduire en hauteur) : les vignettes grandissent et rétrécissent avec elle et restent nettes. Quand la bande est très étroite, le numéro de page s'affiche dans la vignette. TANGENTA mémorise séparément la taille pour la droite et pour le bas.

Dans une petite fenêtre, la bande devient plus compacte : les vignettes rétrécissent et portent elles-mêmes leur numéro. À droite, cela se produit dans une fenêtre étroite (moins de 1400 pixels de large), en bas dans une fenêtre basse (moins de 900 pixels de haut). Il reste ainsi plus de place pour la page.

## Redimensionner {#simple-resize}

**Redimensionner …**, dans la barre supérieure ou dans le menu **Fichier**, reproduit votre document dans un autre format, par exemple une affiche A4 en publication Instagram.

1. Choisissez un format dans la liste :
    - **Papier** : A0 à A6, Letter, Legal, Carte de visite
    - **Écran et réseaux sociaux** : Publication Instagram, Instagram carré, Story Instagram, Publication Facebook, Miniature YouTube, Présentation 16:9 (en pixels)
    - **Taille personnalisée …** : largeur et hauteur en mm ou en px
2. Pour les formats papier, choisissez l'**Orientation :** **Portrait** ou **Paysage**. Sous la liste figure la nouvelle taille de la page. Avec **Taille personnalisée …**, l'orientation échange largeur et hauteur (Paysage : la largeur est le côté le plus long).
3. Décidez si une copie est créée ou si ce document est modifié (voir ci-dessous).
4. Cliquez sur **Créer une copie** ou **Redimensionner**.

| Réglage | Effet |
|---|---|
| **Modifier ce document** désactivé (par défaut) | TANGENTA crée une copie au nouveau format, par exemple « Affiche (A4 Portrait) ». Votre document reste inchangé. |
| **Modifier ce document** activé | modifie le format de ce document ; une étape d'annulation |

Le contenu est mis à l'échelle de façon uniforme et centré, rien n'est déformé. Si les proportions ne correspondent pas, il reste de la place au bord. **Agrandir** (agrandir l'image avec l'IA) complète alors une photo jusqu'au bord. Si le format de page est verrouillé par le CI, TANGENTA le signale et ne modifie rien.

> **Astuce :** TANGENTA convertit les formats en pixels en mm à 96 dpi. Lors du téléchargement en image, l'image est créée exactement avec ces pixels.

## Étiquettes {#simple-labels}

Pour les expéditeurs, adresses, légendes, bocaux, dos de classeur, badges nominatifs et étiquettes rondes, la [page d'accueil](#simple-start) propose la tuile **Étiquettes**. La recherche la trouve aussi avec « autocollant », « étiquette d'adresse » ou « label ». Vous lancez la même chose à tout moment avec **Fichier > Nouvelles étiquettes …**, dans « Simple » comme dans « Avancé » ; ce dernier a en plus le menu **Outils > Étiquettes** (voir [Étiquettes](12-dateien.md#labels)).

**Deux étapes :** la boîte de dialogue demande d'abord **Pour quoi avez-vous besoin d'étiquettes ?** Chaque tuile montre un petit exemple : **Expéditeur**, **Adresses**, **Légendes** (petites boîtes, casiers, classement), **Bocaux et cadeaux**, **Dos de classeur**, **Badges nominatifs**, **Inventaire** (numéros), **Rond et CD/DVD** et **Personnel** (vide). Elle demande ensuite **Quelle planche ?** Saisissez la référence imprimée sur l'emballage dans le champ de recherche (par exemple « 3474 » ou « L7160 »), ou choisissez une des tuiles. En haut figurent les planches utilisées récemment, dessous celles qui conviennent à votre usage. **Tous les fabricants** déplie toute la liste d'environ 1500 planches. **Créer** crée le document : la page est une étiquette, déjà conçue, dans les couleurs et les polices du document.

Dans un document d'étiquettes, la barre supérieure indique la taille sous la forme « Étiquette 70 × 37 mm (Avery Zweckform 3474) » et, à côté, **Redimensionner …**. Vous choisissez une autre planche dans l'onglet **Étiquettes** sous **1  Planche** avec le lien **Changer de planche …** (il n'ouvre que la deuxième étape). Les deux changent la taille de toutes les étiquettes de la planche en même temps.

**L'onglet « Étiquettes » :** si vous ouvrez un document d'étiquettes, l'onglet **Étiquettes** s'ouvre à gauche dans la barre latérale (un second clic sur l'onglet le ferme, comme pour les autres). Il est plus large que les autres et suit le déroulement du travail de haut en bas : **1  Planche**, **2  Liste**, **3  Conception**, **4  Impression**. Pour un document ordinaire, il affiche « Ce document n'a pas d'étiquettes » et la carte **Créer des étiquettes …** (la même chose que **Fichier > Nouvelles étiquettes …**).

**Chaque étiquette séparément :** avec la section **3  Conception**, vous modifiez chaque étiquette pour elle-même, sans perdre la conception commune. Elle apparaît pour tout document d'étiquettes d'une seule page, aussi les plus anciens ; vous n'avez rien à activer. Les anciens documents de plusieurs pages ne l'ont pas. Voir [Section 3 « Conception »](#simple-labels-strip).

**2  Liste :** la liste est un tableau avec les colonnes de l'usage (par exemple Prénom, Nom, Rue, NPA, Localité) et la colonne **Quantité** (1 par défaut ; **toute la planche** remplit tous les emplacements libres). Vous modifiez les cellules directement ; sous la dernière ligne, la liste s'agrandit toute seule. La ligne choisie est l'étiquette actuelle. Au-dessus du tableau figure une barre d'outils avec des symboles (le nom figure dans l'info-bulle), avec à droite la navigation **‹ 4 sur 7 ›** :

- **Importer …** (feuille avec flèche ; tant que la liste est vide, avec texte et en bleu) récupère une liste depuis Excel, Calc ou un fichier CSV (si le classeur a plusieurs feuilles, TANGENTA demande la feuille). Vous vérifiez ensuite dans la boîte de dialogue [Importer la liste](#simple-labels-import) si la première ligne contient les en-têtes de colonnes et comment les colonnes s'appellent. Si la liste contient déjà des lignes, il demande : remplacer ou ajouter à la suite.
- **Nouvelle étiquette** (lignes avec un plus, `Ctrl+Entrée`) crée une nouvelle étiquette après celle choisie. Des cellules copiées depuis Excel ou une liste de lignes se collent avec `Ctrl+V` ; elles créent des lignes.
- **Supprimer la ligne** (lignes avec une croix, ou `Suppr`) supprime les lignes choisies ; avec la souris, vous en choisissez plusieurs. **Annuler** les ramène.
- **Colonnes** (menu) ajoute des colonnes, les renomme (aussi par double-clic sur l'en-tête de colonne) ou les supprime ; le même menu contient **Générer des numéros …**. Lors du renommage, les champs de l'étiquette suivent ; si vous supprimez une colonne dont l'étiquette a encore besoin, la liste le signale sous le tableau.
- Les lignes dont le texte, même réduit, ne tient pas sur l'étiquette figurent en orange dans la liste.

**Champs dans l'étiquette :** les colonnes figurent bien visibles comme **{Prénom}**, **{Nom}** et ainsi de suite dans l'étiquette, discrètement surlignées (seulement à l'écran, pas à l'impression). Vous écrivez simplement votre propre texte à côté, par exemple « Expéditeur : {Prénom} {Nom} ». Un bandeau d'information après l'importation l'explique une fois. Vous placez d'autres champs ainsi :

- clic sur un **en-tête de colonne** de la liste, ou
- **Insérer un champ** (sous **3  Conception**) : place le champ au point d'insertion, sans point d'insertion comme nouvelle ligne dans l'étiquette.

Des champs vides ne donnent pas de ligne vide : une ligne qui ne se compose que de champs vides disparaît. L'étiquette affiche les valeurs de l'étiquette choisie ; une info-bulle indique le nom d'un champ lorsque la souris s'y arrête. Si vous voulez voir les noms plutôt que les valeurs pour remanier le modèle, choisissez sous **3  Conception** pour **Affichage** l'option **Champs** ; avec **Données**, vous voyez de nouveau les valeurs.

**4  Impression :** la section montre toute la planche actuelle avec les vraies données comme papier (planche 1, planche 2 …). Un clic sur une étiquette dans la planche mène à cette étiquette : la grande étiquette saute à cet endroit. Le cadre dans la planche montre l'étiquette actuelle, un point orange une étiquette avec des valeurs propres. Un clic sur un emplacement libre crée une nouvelle étiquette ; la remarque « Clic : modifier l'étiquette · emplacement libre : nouvelle étiquette » l'indique. Au-dessus figure une barre d'outils : à gauche **Emplacements utilisés** avec le bouton crayon à côté, à droite « Planche 1 sur 2 » avec **‹ ›** pour feuilleter (aussi avec la molette de la souris sur le papier). Un clic sur le crayon (ou sur **Emplacements utilisés**) active le marquage : le bouton reste enfoncé en bleu, une fine barre d'information bleue affiche « Cliquez sur les emplacements déjà collés. », la zone autour de la planche reçoit un bord bleu, et un clic sur un emplacement de la première planche le marque comme **déjà utilisé** (un second clic le libère de nouveau). **Terminé** dans la barre d'information ou un second clic sur le crayon y met fin ; ensuite, on lit par exemple « Emplacements utilisés : 9 ». Vous continuez ainsi à imprimer une planche entamée. En bas à droite, **Essai d'impression** imprime sur du papier ordinaire avec les bords de toutes les étiquettes et **Imprimer …** (en bleu) imprime les planches ; pendant le marquage, les deux attendent.

### Section 3 « Conception » {#simple-labels-strip}

La section **3  Conception** figure dans l'onglet **Étiquettes**, dans les autres perspectives dans le menu fixe **Étiquettes** ([Étiquettes](12-dateien.md#labels-dock)). Elle ne contient que ce qui concerne l'aspect de l'étiquette : en haut une barre d'outils, dessous trois lignes avec le libellé à gauche et le choix à droite :

- **Insérer un champ** (menu) : place un champ de la liste dans l'étiquette, par exemple {Prénom}.
- **Comme les autres :** reprend toutes les valeurs propres que l'étiquette actuelle a reçues avec **Celle-ci seulement** : couleur, police, taille et position propres, objets ajoutés ou supprimés, une conception propre et un texte propre (en gras dans la liste). L'étiquette est ensuite exactement comme les autres. Les données de la liste restent toujours telles quelles (adresse, nom, aussi une valeur corrigée là), de même que la quantité et le **Modèle** choisi. Le bouton n'est actif que si l'étiquette a des valeurs propres ; **Annuler** rétablit tout en une étape.
- **Affichage :** **Données** montre sur l'étiquette les valeurs de la liste (par défaut), **Champs** les champs sous la forme {Nom}, discrètement surlignés (seulement à l'écran). En **Champs**, l'outil Texte modifie directement le modèle. Le choix vaut pour le document et est conservé à l'enregistrement.
- **S'applique à :** **Toutes** ou **Celle-ci seulement**, voir ci-dessous.
- **Modèle :** le choix pour une planche mixte, voir ci-dessous.

La navigation fait partie de la liste : **‹ 4 sur 12 ›** figure à droite dans la barre d'outils, juste au-dessus du tableau. Vous pouvez aussi saisir le numéro pour sauter directement à cet endroit. `Pg préc` et `Pg suiv` feuillettent aussi ; cliquer sur une ligne de la liste ou sur une étiquette dans la planche y mène également. Combien de fois une étiquette est imprimée figure dans la colonne **Quantité** du tableau (**toute la planche** remplit tous les emplacements libres). **Nouvelle étiquette** au-dessus du tableau (`Ctrl+Entrée`, aussi pendant la saisie) crée une nouvelle étiquette après l'actuelle et passe sur **Celle-ci seulement** : les champs de la liste (adresse, nom) restent vides, la première cellule est aussitôt ouverte pour l'écriture ; les textes fixes du modèle sont repris. Un clic sur un emplacement libre dans la planche fait de même. Un document sans liste (par exemple Expéditeur) affiche la ligne **Quantité** et obtient la liste avec le lien **Créer la liste**. Après `Ctrl+Entrée`, le focus reste dans la liste : vous continuez à saisir dans la ligne suivante. Tant que le focus est dans un champ ou une commande de la zone des étiquettes, les lettres seules ne déclenchent pas de raccourcis d'outils.

**La liste se remplit toute seule :** si, avec **Celle-ci seulement**, vous écrivez un texte propre sur une étiquette, la liste obtient d'elle-même une colonne, nommée comme le champ de texte (par exemple « Titre »), et le texte dans la ligne de cette étiquette. Inversement, une cellule de la liste modifie l'étiquette de cette ligne. Dans la liste, une valeur propre de l'étiquette figure en **gras**, un texte qu'elle hérite du modèle (« comme toutes ») en **gris**. Plusieurs lignes provenant d'Excel, d'un e-mail ou de notes se collent dans la liste avec `Ctrl+V` : chaque ligne devient une étiquette et reprend, comme avec **Nouvelle étiquette**, les autres colonnes de la ligne du dessus (par exemple l'année des dos de classeur). Vous récupérez un fichier CSV comme avant avec **Importer …**.

**Valeurs de champ sur l'étiquette :** l'étiquette affiche les valeurs au lieu des champs. Si vous écrivez dans une valeur, vous modifiez la valeur de cette étiquette, par exemple une faute de frappe dans une adresse ; le champ reste en place pour toutes les autres. Les lettres et chiffres à la fin d'une valeur font partie de la valeur. Un texte que vous insérez au début d'une valeur ou que vous terminez par une espace ou un signe de ponctuation devient du texte fixe et ne fait pas partie de la valeur. Si une sélection couvrant deux champs est remplacée, les deux champs restent et le nouveau texte est du texte fixe. Si vous supprimez entièrement une valeur (ou une sélection qui la couvre entièrement), vous retirez le champ de l'étiquette : avec **Toutes**, du modèle, avec **Celle-ci seulement**, du modèle de cette étiquette. Les données de la liste restent, dans toutes les lignes ; la ligne de remarque l'indique (« Champ {Rue} retiré de l'étiquette (pour toutes). Les données de la liste restent. »). Il en va de même pour un {champ} supprimé dans la vue **Champs**. Vider une cellule et supprimer une colonne se fait seulement dans la liste (**Colonnes › Supprimer la colonne**, aussi clic droit sur l'en-tête de colonne ; si la colonne contient des données, TANGENTA demande confirmation).

**Saisir de nouveaux champs :** si, dans la vue **Données** ou **Champs**, vous écrivez simplement {Rue} dans un texte (texte de champ, texte lié ou texte fixe), cela devient un champ ; la casse n'a pas d'importance. Si la colonne existe, **Données** affiche aussitôt les valeurs. Si elle n'existe pas, TANGENTA crée la colonne vide dans la liste lorsque la liste est vide ou a été saisie à la main (« Nouvelle colonne « Rue » dans la liste : saisissez-y les valeurs. », avec le lien **Annuler**) ; si vous vous êtes trompé et corrigez le champ, TANGENTA retire de nouveau la colonne vide toute seule. Les colonnes avec des données ou issues d'une importation, TANGENTA ne les retire jamais toute seule. Pour une liste importée (CSV ou Excel), aucune nouvelle colonne n'est créée : le champ reste comme champ inconnu (couleur d'avertissement à l'écran) dans l'étiquette et s'imprime vide ; la ligne de remarque indique les colonnes existantes. Aucun champ ne se perd en silence.

**S'applique à :** **Toutes** ou **Celle-ci seulement** indique à quoi s'applique une modification :

| Vous modifiez | **Toutes** | **Celle-ci seulement** |
|---|---|---|
| Écrire du texte | vaut pour toutes celles qui n'ont pas de texte propre à cet endroit | vaut seulement ici |
| Couleur, police, taille, position | toutes celles sans couleur ou police propre, etc. | seulement ici ; l'étiquette reçoit un point dans la planche |
| Remplacer une image ou un symbole, ajouter, déplacer, supprimer, afficher et masquer un objet | toutes | seulement ici (par exemple une étoile seulement sur « Important ») |
| Champ de la liste ({Prénom}) | le champ vaut pour toutes | corriger la valeur de cette ligne |

Si, avec **Toutes**, certaines étiquettes ont une valeur propre, elles la gardent, et sous la section figure par exemple « Les étiquettes 4 et 7 conservent leur propre couleur · **Modifier là aussi** ». Le lien reprend la modification là aussi (une étape d'annulation). La remarque disparaît après quelques secondes ou au prochain changement. Au-delà de trois étiquettes, la remarque n'indique que le nombre (« 12 étiquettes conservent leur propre couleur »). L'étiquette depuis laquelle vous modifiez suit toujours la modification et perd pour cela sa valeur propre de cette propriété, de même pour la police, la taille, la position et le texte. **Comme les autres** reprend tout ce qui est propre à une étiquette ; un clic droit sur un objet avec des valeurs propres propose **Comme toutes** pour ce seul objet.

**Valeur par défaut de « S'applique à » :** elle dépend de l'usage. Pour **Légendes**, **Dos de classeur**, **Bocaux et cadeaux**, **Rond et CD/DVD** et **Personnel**, c'est **Celle-ci seulement**, car chaque étiquette y est différente. Pour **Expéditeur**, **Adresses**, **Badges nominatifs** et **Inventaire**, c'est **Toutes**, car la différence y vient de la liste. Votre choix reste enregistré dans le document.

**Annuler :** un changement d'étiquette et la modification qui suit forment ensemble une étape d'annulation ; un changement seul est l'étape **Changer d'étiquette**.

**Modèles (planche mixte) :** toutes les étiquettes d'une planche ont la même taille, mais pas toujours le même modèle : par exemple un expéditeur et plusieurs petites boîtes sur la même planche. Le choix **Modèle** ouvre le menu : vous choisissez un modèle (le menu saute à sa première étiquette), vous en créez un nouveau avec **+ Nouveau modèle (copie de l'actuel)** ou **+ Nouveau modèle (vide)** (avec une première étiquette derrière), vous le renommez avec **Renommer le modèle …** ou le supprimez avec **Supprimer le modèle**. La suppression n'est possible que si plus aucune étiquette n'utilise le modèle. **Toutes** vaut alors pour les étiquettes du modèle de l'étiquette actuelle. L'impression, le PDF et l'aperçu de planche mélangent les modèles dans l'ordre de la liste. Si vous modifiez la taille de l'étiquette (**Redimensionner …** ou **Changer de planche …**), elle vaut pour tous les modèles en même temps, en une étape d'annulation.

### La liste et les planches {#simple-labels-list}

L'onglet **Étiquettes** suit le déroulement **1  Planche, 2  Liste, 3  Conception, 4  Impression** ; les sections se suivent, et l'onglet défile si la place manque. Chaque en-tête indique à droite discrètement un résumé (taille et nombre par planche, lignes et fichier, étiquettes et planches). Les commandes figurent comme symboles plats dans une barre d'outils chacune, les choix comme lignes avec libellé ; des boutons encadrés n'existent que pour **Essai d'impression** et **Imprimer …**. Chaque commande n'apparaît qu'une fois. Dans « Avancé », la même colonne figure dans le menu fixe **Étiquettes** avec barre de titre (fermable, déplaçable, aussi flottant) ; les sections peuvent y être dépliées et repliées ; voir [Étiquettes](12-dateien.md#labels-dock).

### Importer la liste {#simple-labels-import}

Après le choix du fichier, la boîte de dialogue **Importer la liste** montre les premières lignes du tableau avant que rien ne soit repris :

- **La première ligne contient les en-têtes de colonnes :** TANGENTA propose la coche ; vous pouvez la changer. L'aperçu montre aussitôt si la première ligne est un en-tête ou déjà une adresse. Ce que vous avez choisi pour une colonne (aussi **(ne pas reprendre)**) reste quand vous changez la coche ; TANGENTA ne réaffecte que les colonnes que vous n'avez pas touchées.
- **Champ :** au-dessus de chaque colonne figure le nom du champ. Il vient de l'en-tête ; sans en-tête, TANGENTA le devine d'après le contenu (quatre ou cinq chiffres donnent **NPA**, le texte qui suit **Localité**, un texte avec numéro de maison **Rue**, avec @ **E-mail**), sinon la colonne s'appelle « Colonne A », « Colonne B » et ainsi de suite. Vous choisissez un nom connu (Prénom, Nom, Société, Rue, NPA, Localité, Pays …) ou en saisissez un personnel. **(ne pas reprendre)** omet la colonne.
- Les noms deviennent les colonnes de la liste et donc les champs de l'étiquette, par exemple {NPA}.
- Si le fichier a plus de colonnes que n'en contient la boîte de dialogue, faites défiler l'aperçu horizontalement. La boîte s'ouvre assez large pour environ huit colonnes (jamais plus large que l'écran), et la largeur des colonnes suit le contenu.
- Sous l'aperçu figurent le fichier, pour un CSV le séparateur reconnu et le jeu de caractères, ainsi que le nombre d'adresses.

**Importer** reprend la liste et adapte l'étiquette à ses colonnes : un bloc d'adresse inchangé est reconstruit à partir des colonnes de la liste (une ligne par colonne ; prénom et nom ou NPA et localité sur une ligne) ; pour un texte modifié à la main, les champs sont adaptés aux colonnes et les champs sans colonne sont retirés de l'étiquette ; une remarque au-dessus de l'étiquette indique ce qui a été retiré ou manque encore. Le tout s'annule en une étape. **Annuler** laisse tout comme avant. Si, lors de la création des étiquettes, vous avez cliqué sur **Plus tard**, vous récupérez la liste avec **Importer …** dans l'onglet **Étiquettes** (dans « Avancé » dans le menu fixe) ou sous **Outils > Étiquettes > Importer la liste …**.

### Mon adresse pour les étiquettes d'expéditeur {#simple-labels-address}

Pour la première étiquette d'expéditeur, TANGENTA demande une fois le nom, la rue, le NPA et la localité. Avec **Mémoriser**, ils valent pour toutes les étiquettes suivantes ; vous pouvez les modifier sous **Options > Global > Mon adresse**.

### Générer des numéros {#simple-labels-numbers}

**Générer des numéros …** crée des numéros consécutifs dans la liste : préfixe (par exemple « INV- »), de, à et nombre de chiffres.

### Les trois cas fréquents {#simple-labels-cases}

**Une planche d'étiquettes d'expéditeur :** usage **Expéditeur**, choisissez la planche, **Créer**. Votre adresse figure déjà sur l'étiquette : issue de **Options > Global > Mon adresse**, sinon du créancier de la QR-facture ; si rien n'est enregistré, TANGENTA la demande une fois. La même étiquette figure sur tous les emplacements de la planche ; la **Quantité** détermine combien de fois elle est imprimée. **Imprimer** sort la planche.

**Étiquettes de destinataires à partir d'une liste d'adresses :** usage **Adresses**, choisissez la planche, **Créer**, puis **Importer …** et choisissez le fichier CSV ou Excel. L'étiquette contient les colonnes comme champs et affiche les valeurs de l'étiquette actuelle ; si l'étiquette porte déjà un exemple d'adresse issu de votre liste, TANGENTA en fait des champs. Avec **‹ ›** au-dessus de la liste, vous feuilletez les étiquettes. Vous supprimez les lignes dont vous n'avez pas besoin. Si la planche est entamée, vous activez le marquage avec le crayon à côté de **Emplacements utilisés** et cliquez sur les emplacements utilisés dans la planche. **Imprimer …** sort toutes les planches.

**Noms pour des petites boîtes de classement à partir d'une liste saisie :** usage **Légendes**, choisissez la planche, **Créer**. Saisissez les noms dans la colonne **Texte** de la liste, un par ligne. Le texte de l'étiquette rapetisse pour les noms longs et reste grand pour les courts. Pour des numéros consécutifs (par exemple INV-001 à INV-120), l'usage **Inventaire** offre le bouton **Générer des numéros …** : préfixe, de, à et nombre de chiffres.

**Dix dos de classeur, chacun différent :** usage **Dos de classeur**, choisissez la planche, **Créer**. **S'applique à** est déjà sur **Celle-ci seulement**. Sur l'étiquette 1, saisissez « Factures » et « 2027 » ; pour l'année, choisissez **Toutes**, alors elle vaut pour tous les classeurs. Avec `Ctrl+Entrée`, vous créez l'étiquette suivante et saisissez « Justificatifs » par-dessus. Et ainsi de suite jusqu'à l'étiquette 10. Sur « Impôts », choisissez le rouge et saisissez « 2026 » (seulement cette étiquette). **Imprimer …** sort 2 planches (7 et 3 étiquettes) ; le reste demeure libre.

**Bocaux de confiture :** usage **Bocaux et cadeaux**, choisissez la planche. Étiquette 1 : « Fraise » et l'image d'une fraise. `Ctrl+Entrée`, « Abricot », remplacez l'image, couleur de bandeau orange (seulement celle-ci). Avec **Toutes**, vous placez « Juillet 2027 » dans la date ; elle vaut pour toutes les sortes. Réglez la **Quantité** à 6 par sorte et imprimez.

**Petites boîtes de classement :** usage **Légendes**, choisissez la planche. Copiez les noms depuis vos notes et collez-les dans la liste : chaque ligne devient une étiquette. Ajoutez sur « Piles » le symbole éclair (seulement cette étiquette). Si la planche est entamée, cliquez sous **4  Impression** sur le crayon à côté de **Emplacements utilisés**, cliquez sur les emplacements utilisés et terminez avec **Terminé**. Puis imprimez.

**Télécharger :** pour un document d'étiquettes, **PDF pour l'imprimerie** et **PDF pour l'envoi** donnent les planches d'étiquettes à imprimer, avec toutes les lignes multipliées par la quantité et sans les emplacements utilisés. Les images (PNG, JPG) et SVG restent un fichier par étiquette.

> **Astuce :** imprimez d'abord avec **Essai d'impression** sur du papier ordinaire et tenez-le à contre-jour contre la planche d'étiquettes. Plus à ce sujet dans « Avancé » : [Étiquettes](12-dateien.md#labels).

## Télécharger {#simple-download}

**Fichier > Télécharger …** ne demande pas de format de fichier, mais l'usage :

| Usage | Résultat |
|---|---|
| **PDF pour l’imprimerie** | format fini avec fond perdu (valeur de la barre contextuelle, sinon 3 mm), fond perdu manquant complété par réflexion, préréglage Prépresse (CMJN) ; chaque page sur sa propre feuille avec format fini (TrimBox) et fond perdu (BleedBox) |
| **PDF à envoyer** | PDF léger, polices incorporées, texte consultable, [liens](04-objekte.md#links) cliquables |
| **Image PNG** | pour l'écran et le web, une image par page |
| **Image JPG** | pour les photos et les e-mails, fichiers légers, une image par page |
| **SVG** | graphisme vectoriel pour le web, un fichier par page |

1. Choisissez **Fichier > Télécharger …**, puis l'usage.
2. Sous **Pages :**, choisissez **Toutes** ou **Seulement** et indiquez les pages, par exemple `1-3, 5`.
3. Cliquez sur **Télécharger** et choisissez le dossier et le nom du fichier. Pour l'imprimerie, TANGENTA propose « Nom – pret-a-imprimer.pdf ».

La barre d'état indique ensuite où se trouve le fichier. Les images de plusieurs pages reçoivent un numéro dans leur nom, par exemple `Affiche-1.png`, `Affiche-2.png`. Les formats papier sont écrits en image à 150 dpi, les formats d'écran exactement avec leurs pixels.

Avant un **PDF pour l’imprimerie**, TANGENTA vérifie les pages choisies, voir [Vérifier avant l’impression](#simple-print-check) ; les règles d'un CI lié en font partie. Avant un **PDF à envoyer**, il vérifie seulement les règles du CI, comme pour **Partager en PDF**. Le CMJN nécessite Ghostscript ; s'il manque, le PDF est tout de même créé et la barre d'état indique ce qui manque.

> **Attention :** Pour l'impression, les photos ont besoin d'environ 300 dpi à la taille imprimée. La façon de trouver et d'agrandir les photos trop petites est décrite dans [Augmenter la résolution des images pour l'impression](18-ablaeufe.md#workflow-upscale).

Pour en savoir plus : [Préparer pour l'impression](12-dateien.md#print-ready), [PDF](12-dateien.md#dlg-pdf), [Exporter](12-dateien.md#dlg-export).

### Vérifier avant l’impression {#simple-print-check}

Avant d'écrire un **PDF pour l’imprimerie**, TANGENTA vérifie les pages choisies à la recherche des erreurs d'impression les plus fréquentes. S'il ne trouve rien, il télécharge directement. Sinon, il affiche la liste **Vérifier avant l’impression** :

- Chaque point indique le problème, la page et ce qu'il faut faire.
- **Aller à** affiche la page et sélectionne l'objet. Le téléchargement n'a alors pas lieu ; corrigez l'objet, puis cliquez de nouveau sur **Télécharger**.
- **Corriger** corrige le problème en un clic lorsque c'est possible ; TANGENTA vérifie ensuite de nouveau. Chaque **Corriger** est une étape d'annulation.
- **Télécharger quand même** écrit le PDF tel quel ; **Annuler** n'écrit rien.

Vous ouvrez aussi la liste sans télécharger : **Vérifier avant l’impression …** dans le volet de **Fichier > Télécharger …**, sous **PDF pour l’imprimerie**, ou **Fichier > Vérifier avant l’impression …**. Là, **Télécharger le PDF pour l’imprimerie …** télécharge ensuite sans autre vérification.

| Élément vérifié | Pourquoi | **Corriger** |
|---|---|---|
| texte, code QR, code-barres, tableau ou graphique dans la [marge de sécurité](#simple-guides) (4 mm de la coupe) | l'imprimerie coupe à environ 1 mm près ; ce qui est si près du bord paraît de travers ou est rogné | le place dans la zone sûre s'il y tient |
| texte qui dépasse le bord de la page | une partie disparaît à la coupe | le place dans la zone sûre |
| petites formes et images tout près du bord | comme pour le texte | les déplace vers l'intérieur |
| surfaces, photos et cadres qui atteignent le bord, mais pas tout à fait le fond perdu, ou qui s'arrêtent juste avant | après la coupe, il reste une bande blanche, ou le fond perdu complété par effet miroir se remarque | les étend jusqu'au bord du fond perdu : surfaces étirées, photos, cadres et groupes agrandis uniformément |
| images de moins de 300 dpi à la taille imprimée | elles paraissent floues à l'impression | ouvre [Augmenter la résolution avec l’IA](08-bitmaps.md#dlg-ai-upscale) pour cette image (sur demande pour toutes les images) |
| cadres photo vides (« Faites glisser une photo ici ») et cellules d'image vides de tableaux | ils restent vides à l'impression | supprime le cadre photo vide |
| texte d'exemple des mises en page et de l'onglet **Texte**, par exemple « Titre », « Votre texte ici … » ou « Lorem ipsum » | il serait imprimé tel quel | supprime le texte d'exemple |
| texte de moins de 6 pt | difficilement lisible à l'impression | agrandit les passages trop petits à 6 pt |
| contraste faible entre le texte et l'arrière-plan (moins de 3 : 1) | à l'impression, le texte paraît encore plus pâle | met le texte en noir ou en blanc, selon ce qui est le plus lisible |
| couleurs et polices qui n'appartiennent pas au CI lié | l'identité visuelle n'est pas respectée | – (choisir une couleur de marque ou une police dans l'onglet [Marque](#simple-marke)) |
| autres points du contrôle en amont du PDF : polices manquantes, QR-facture non valable, filets, couleurs RVB … | voir [PDF](12-dateien.md#dlg-pdf) | – |

Les points rouges sont des erreurs, les orange des avertissements. Les points avec un **i** bleu sont des remarques et ne bloquent pas le téléchargement. Par exemple, pour une surface unie qui va exactement jusqu'au bord, TANGENTA complète le fond perdu par effet miroir lors du téléchargement ; cela ne se voit pas.

> **Astuce :** Cochez en haut de la liste la case **Afficher la marge de sécurité sur la page**. Vous voyez alors déjà pendant la mise en forme la ligne à l'intérieur de laquelle le texte et les éléments importants doivent se trouver.

## Marge de sécurité, repères et colonnes {#simple-guides}

Le menu **Affichage** de « Simple » contient trois aides pour un alignement propre. Elles n'apparaissent qu'à l'écran, jamais à l'impression, dans le PDF ou dans les images.

| Commande | Effet |
|---|---|
| **Afficher la marge de sécurité** | une ligne pointillée orange à 4 mm à l'intérieur du bord de la page. Le texte, les logos et tout ce qui est important doivent rester à l'intérieur de cette ligne ; ce qui la dépasse peut être rogné à la coupe. Un second clic la masque |
| **Repères** | affiche et masque les repères |
| **Colonnes et marges …** | place des repères pour une marge tout autour et des colonnes de même largeur, voir [Colonnes et marges](#simple-columns) |

La ligne pointillée rouge à l'extérieur de la page est le fond perdu : les photos et les surfaces à fond perdu doivent dépasser du bord jusque-là. Vous le réglez dans la [barre contextuelle](#simple-context) sous **Fond perdu :**.

### Colonnes et marges {#simple-columns}

1. Choisissez **Affichage > Colonnes et marges …**.
2. Réglez **Marge :**, **Colonnes :** et **Espace entre les colonnes :**. L'aperçu à droite montre la page avec les colonnes.
3. Avec **Sur toutes les pages**, les lignes sont placées sur chaque page, sinon seulement sur la page actuelle.
4. Cliquez sur **Placer les repères**.

Les lignes apparaissent dans la couleur définie dans les options (vert). Un nouveau **Placer les repères** les remplace, **Supprimer les colonnes et marges** les retire ; les repères que vous avez tirés vous-même restent. Dans les deux cas, c'est une étape d'annulation. Les [repères](11-seiten-ebenen.md#guides) d'« Avancé » offrent davantage de possibilités (grille, lignes individuelles, couleurs).

## Conseils lors de la première utilisation {#simple-hinweise}

La première fois que vous travaillez en « Simple », TANGENTA affiche trois courts conseils avec une flèche :

1. **Tout pour insérer** pointe vers la barre latérale.
2. **Modifier** pointe vers la barre contextuelle.
3. **Terminé ?** pointe vers la barre de menus et nomme **Fichier > Télécharger …**.

**Suivant** passe au conseil suivant, **Terminé** ferme le dernier, **Ignorer** les ferme tous. Les conseils n'apparaissent que lorsqu'un document est ouvert, jamais par-dessus la page d'accueil et jamais en même temps que la question sur la perspective. Ils ne bloquent rien : vous pouvez continuer à travailler à côté.

TANGENTA n'affiche les conseils qu'une seule fois. **Aide > Afficher à nouveau les conseils** (uniquement en « Simple ») les affiche une nouvelle fois.
