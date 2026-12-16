# Travailler simplement

TANGENTA propose deux façons de travailler. En « Simple », vous créez des flyers, des affiches, des cartes et des publications pour les réseaux sociaux en quelques clics : modèles, formes, textes et photos se trouvent dans une barre à gauche ; vous cliquez dessus ou les faites glisser sur la page. « Avancé » est l'interface complète avec tous les outils, menus et menus fixes. Ce chapitre explique « Simple » pas à pas.

> **Procédure :** la création d'un flyer, de la page d'accueil jusqu'au PDF pour l'imprimerie, est décrite dans [Créer un flyer en « Simple »](18-ablaeufe.md#workflow-flyer-simple).

## Deux façons de travailler : Simple et Avancé {#simple-perspectives}

Une **perspective** est un environnement de travail enregistré. Elle détermine uniquement ce que vous voyez dans la fenêtre : barres, menus et menus fixes. Elle ne modifie jamais le document.

| Perspective | Pour qui | Ce que vous voyez |
|---|---|---|
| **Simple** | débutants, écoles, associations, créations rapides | barre latérale avec modèles, éléments, texte et photos, une barre contextuelle épurée, la bande des pages et le bouton **Télécharger** ; menus courts |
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

- **Windows :** lors de l'installation avec `PERSPECTIVE=Simple` et `ASKPERSPECTIVE=0`, par exemple `TANGENTA-0.96-x64-setup.exe /quiet PERSPECTIVE=Simple ASKPERSPECTIVE=0`. Le setup écrit les valeurs dans `HKLM\Software\TANGENTA` (voir [Installation](01-erste-schritte.md#setup-silent)).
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
| [Barre supérieure](#simple-topbar) | en dessous | accueil, annuler, nom et format du document, **Redimensionner …**, **Télécharger** |
| [Barre contextuelle](#simple-context) | en dessous | couleur, police, taille et plus pour ce qui est sélectionné ; en plus le [menu contextuel](#simple-contextmenu) court avec le bouton droit de la souris |
| [Barre latérale](#simple-sidebar) | à gauche | modèles, mises en page, éléments, texte, photos, recherche d'images, marque, IA et calques |
| Zone de dessin | au centre | la page |
| [Bande des pages](#simple-pages) | en bas | toutes les pages en miniatures, nouvelles pages, zoom |
| Barre d'état | tout en bas | position de la souris, informations sur la sélection, messages |

### Menus et raccourcis clavier {#simple-menus}

En « Simple », les menus n'affichent que les commandes les plus importantes :

| Menu | Commandes |
|---|---|
| **Fichier** | Nouveau, Nouveau à partir d'un modèle, Ouvrir, Fichiers récents, Enregistrer, Enregistrer sous, Enregistrer comme modèle, **Redimensionner …**, **Télécharger …**, Partager en PDF, Exporter, Imprimer, Quitter |
| **Édition** | Annuler, Rétablir, Couper, Copier, Coller, Dupliquer, Supprimer, Tout sélectionner, **Lien …** (`Ctrl+H`), **Texte de remplacement …** |
| **Affichage** | Zoom avant, Zoom arrière, Zoom sur la page, Vue livre, Langue |
| **Disposition** | vers l'avant et vers l'arrière, Grouper, Dissocier |
| **Fenêtre** | Perspective |
| **Aide** | comme dans « Avancé », plus **Afficher à nouveau les conseils** |

Tous les raccourcis clavier s'appliquent dans les deux perspectives, y compris ceux des commandes absentes des menus courts : `Ctrl+Z` annule, `F6` choisit l'outil Rectangle, `Ctrl+Q` convertit en courbes. En « Simple » s'ajoutent les [lettres T, R, C et L](#simple-letters).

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
| Taille personnalisée … | ouvre la boîte de dialogue [Créer un nouveau document](01-erste-schritte.md#dlg-new-document) |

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
| Nom et format | nom du document et format de la page actuelle, par exemple « A3 Portrait · 297 × 420 mm » |
| **Redimensionner …** | le même document dans un autre format, voir [Redimensionner](#simple-resize) |
| **Télécharger** | PDF pour l'imprimerie, PDF à envoyer, image ou SVG, voir [Télécharger](#simple-download) |

## La barre latérale {#simple-sidebar}

La barre latérale à gauche contient tout ce que vous placez sur la page. Elle se compose d'une rangée étroite de neuf onglets et de la zone voisine, qui affiche l'onglet choisi. Si la fenêtre est peu haute, les boutons de la rangée rapetissent et finissent par n'afficher que leur icône ; le nom figure alors dans l'info-bulle.

| Onglet | Contenu |
|---|---|
| [Modèles](#simple-vorlagen) | créations prêtes à l'emploi pour la page, comme nouvelle page ou comme nouveau document |
| [Mises en page](#simple-layouts) | mises en page de base avec emplacements de photo, textes et aplats de couleur pour la page actuelle |
| [Éléments](#simple-elemente) | formes, lignes, icônes, autocollants, cadres photo, grilles, graphiques, arrière-plans, tableau, code QR |
| [Texte](#simple-text) | titre, sous-titre, texte courant et les styles de paragraphe du document |
| [Photos](#simple-fotos) | vos propres images et les images qui se trouvent déjà dans le document |
| [Recherche d'images](#simple-bildersuche) | photos et icônes libres d'Internet, avec auteur et licence |
| [Marque](#simple-marke) | couleurs de marque, polices, logos et styles de paragraphe du paquet CI |
| [IA](#simple-ki) | dessiner, améliorer, agrandir et détourer des images avec l'IA, traduire des textes |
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
- **Rechercher :** le champ en haut trouve les mises en page par nom et par type, par exemple « 3 photos », « pleine page », « citation » ou « colonnes ».
- L'étoile sur une vignette ajoute une mise en page aux **Favoris** ; **Utilisés récemment** affiche les dernières mises en page appliquées.

Chaque groupe affiche les mises en page les plus importantes ; **Tout afficher ›** ouvre le groupe entier, **‹ Mises en page** ramène en arrière. « Pleine page » signifie que la photo va jusqu'au bord de la feuille (dans le fond perdu) ; ainsi, il ne reste aucun bord blanc après la coupe.

### Photos uniquement {#simple-layouts-photos}

Un à six emplacements de photo : une grande photo, deux côte à côte ou superposées, une grande à gauche et deux à droite, trois colonnes, des grilles de quatre et six cases, cinq photos et trois Polaroid inclinés. Beaucoup existent aussi en pleine page. L'espacement entre les emplacements est partout le même.

### Photo et texte {#simple-layouts-phototext}

Une photo avec titre et texte : photo en haut et texte en dessous, photo à gauche et texte à droite, photo pleine page avec un encadré de titre, photo avec légende, deux photos avec titre, trois photos avec chacune un texte, une photo ronde avec texte et une page de magazine avec deux colonnes de texte.

### Texte {#simple-layouts-text}

Pages contenant uniquement du texte : titre et sous-titre, titre et texte, titre avec deux ou trois colonnes, une citation, une liste et un programme avec horaires (tabulation entre l'heure et le point du programme).

### Avec aplat de couleur {#simple-layouts-color}

Mises en page avec un aplat dans la couleur principale du document (avec un paquet CI, sa couleur de marque) : bandeau de couleur en haut, photo avec bandeau de couleur en bas, moitié photo et moitié couleur, aplat de couleur à gauche, une carte d'invitation sur un fond légèrement teinté, une photo sur un aplat de couleur et une citation entre deux photos. Les textes sur l'aplat sont clairs. Vous modifiez la couleur comme pour tout objet dans la [barre contextuelle](#simple-context).

## Éléments {#simple-elemente}

L'onglet **Éléments** contient tout ce dont vous avez besoin pour la mise en forme. En haut se trouve un champ de recherche, puis viennent les sections **Formes**, **Lignes**, **Traits et accents**, **Illustrations**, **Icônes**, **Badges et autocollants**, **Cadres et grilles**, **Tableaux**, **Graphiques**, **Arrière-plans**, **Maquettes** et **Plus**. Chaque section affiche les éléments les plus importants ; **Tout afficher ›** ouvre la section entière, **‹ Éléments** ramène à la vue d'ensemble.

Si vous cliquez sur un élément, il se place au milieu de la page visible ; si vous le faites glisser, il se place là où vous le relâchez. Les couleurs suivent le document : si un paquet CI est lié, TANGENTA utilise sa couleur principale. Modifiez ensuite la couleur dans la [barre contextuelle](#simple-context).

**Favoris et utilisés récemment :** l'étoile qui apparaît au survol en haut à droite d'une vignette ajoute l'élément aux **Favoris** ; ils figurent tout en haut de l'onglet. En dessous, **Utilisés récemment** affiche les éléments que vous avez insérés en dernier.

**Rechercher :** saisissez votre terme dans le champ **Rechercher formes, icônes, autocollants …**. Les résultats sont classés par type, les meilleurs d'abord. La recherche porte sur les noms en français et en anglais, aussi sans accents : « téléphone », « phone », « flèche », « cœur » ou « soldes ». Dans une section ouverte, le champ **Rechercher dans « … »** ne cherche que dans cette section.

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

Si une ligne est sélectionnée, la [barre contextuelle](#simple-context) affiche, à côté de **Couleur** et **Épaisseur**, les boutons **Type de tiret** (continu, tireté, pointillé) et **Extrémités de ligne**. Ce dernier propose en haut le choix rapide (sans flèche, flèche à la fin, au début, aux deux extrémités) et, en dessous, toutes les extrémités séparément pour **Début** et **Fin** : flèches ouvertes et pleines, cercle, anneau, carré, losange (plein et ouvert), barre transversale et point. Cela vaut pour toute ligne, y compris une ligne que vous avez dessinée vous-même.

### Traits et accents {#simple-elemente-strokes}

Environ 130 traits qui semblent tracés à la main : **Soulignements**, **Coups de pinceau et envolées**, **Séparateurs et filets décoratifs**, **Flèches dessinées à la main**, **Cercles et marques** (entouré, coché, point d'exclamation, étincelles) ainsi que **Accolades et cadres**. S'y ajoutent les coups de pinceau avec trait artistique : Coup de pinceau, Soulignement, Envolée, Entouré, Surligneur et Vague au pinceau.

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

### Icônes {#simple-elemente-icons}

Plus de 5000 icônes de la collection libre **Tabler Icons** (licence MIT) : téléphone, e-mail, lieu, horloge, calendrier, personne, maison, voiture, cœur, flèches et bien d'autres. Dans **Tout afficher ›**, choisissez en haut **Contour** (lignes) ou **Plein** et, sous **Toutes les catégories**, une catégorie.

Une icône est placée sur la page sous forme de courbes vectorielles, dans la couleur de texte du document ou dans la couleur du CI. Si vous agrandissez une icône de type contour, l'épaisseur du trait augmente aussi ; l'icône garde son aspect.

> **Astuce :** Recherchez ce que montre l'icône, pas son usage : « téléphone » plutôt que « contact », « lieu » ou « carte » pour une adresse.

### Badges et autocollants {#simple-elemente-stickers}

Une quarantaine d'accroche-regards prêts à l'emploi pour les affiches et les flyers : sceaux (« Nouveau », « Top », « Qualité », « Bio »), explosions (« Soldes », « Promo », « Wow ! »), étiquettes et étiquettes de prix, rubans (« Best-seller », « Ouverture »), rubans d'angle, tampons (« Limité ») et bulles avec texte.

Un autocollant est un groupe de formes et de texte. Modifiez le texte par un double-clic et la couleur dans la barre contextuelle. Les textes apparaissent dans la langue de l'interface.

### Cadres et grilles {#simple-elemente-frames}

Les **cadres photo** sont des cadres vides destinés à recevoir une photo, plus de 120 en neuf groupes :

| Groupe | Cadres |
|---|---|
| **Formes de base** | rond, carré, arrondi, ovale, arche, hexagone, étoile, cœur, triangle, losange, capsule, goutte, nuage, bulle, sceau, écusson, ticket … |
| **Film et photo** | Polaroid, photo instantanée horizontale et empilée, pellicule, négatif, diapositive, bande de photomaton, tirage à bord blanc, coins photo, timbre-poste |
| **Appareils** | téléphone (aussi à l'horizontale et avec bouton), tablette, ordinateur portable, écran, écran tout-en-un, montre, fenêtre de navigateur, téléviseur : l'écran est le cadre |
| **Papier** | papier déchiré, bande de papier, photo scotchée, coin recourbé, coin corné, note épinglée, pile de papier, bord frangé |
| **Fleurs**, **Taches de peinture** | fleurs, trèfle, quadrilobe ; formes organiques avec une tache de la couleur principale ou secondaire derrière |
| **Rétro** | cadres ornés ovale et festonné, Art déco, double cadre, cartouche, fenêtre cintrée, couronne de points, étiquette vintage, rayons, bord ondulé |
| **Lettres**, **Chiffres** | A à Z et 0 à 9 dans une police grasse : la photo remplit le caractère |

Les ornements, les taches de peinture et les couleurs des appareils font partie du cadre : sélectionnez-le et modifiez la couleur dans la barre contextuelle. Un cadre vide affiche « Faites glisser une photo ici ».

Les **grilles et collages** divisent la page en 2 à 25 cases, environ 160 dispositions classées par nombre de cases : grilles régulières, une grande case avec de petites à côté, mosaïques et moulinets, par exemple « Grille : 2 × 2 » ou « Grille : 5 cases, variante 3 ». La grille remplit la page à l'intérieur des marges, avec un petit espacement entre les cases. Chaque case est un cadre photo. Vous trouvez des pages entières avec texte et image sous [Modèles](#simple-vorlagen).

Pour placer une photo dans un cadre :

- Faites glisser une photo depuis l'onglet **Photos**, depuis l'Explorateur de fichiers ou depuis le bureau sur le cadre.
- Ou sélectionnez le cadre, puis cliquez sur une photo dans l'onglet **Photos**.

La photo remplit le cadre et est centrée. Un double-clic sur le cadre sélectionne la photo qu'il contient : déplacez-la ou agrandissez-la jusqu'à ce que le bon cadrage soit visible. Techniquement, le cadre est un [SuperClip](07-effekte.md#superclip).

### Tableaux {#simple-elemente-tables}

Une trentaine de tableaux prêts à l'emploi, classés par usage. Chacun a un en-tête coloré, beaucoup ont en plus des bandes, des étiquettes colorées ou une ligne de total. Remplacez simplement les textes d'exemple par les vôtres.

| Groupe | Tableaux |
|---|---|
| **Pour commencer** | tableaux vides en six styles : En-tête et lignes, Bandes, Sobre, Titre et en-tête, Arrondi, Avec bordure |
| **Suivi** | Inventaire (avec images), Liste de contacts, Prospects, Commandes, Liste des membres |
| **Calcul** | Budget, Tableau des coûts, Lignes de facture (avec TVA), Plan d'épargne, Note de frais |
| **Tâches** | Suivi des tâches, Liste de contrôle, Plan de projet, Planifier un événement |
| **Planification** | Planning hebdomadaire, Programme du jour, Emploi du temps, Plan des repas, Planning des équipes |
| **Éducation** | Liste de présence, Relevé de notes, Devoirs |
| **Tarifs** | Liste de prix, Comparer les offres, Carte des boissons, Forfaits |

- **Modifier le texte :** double-cliquez dans une cellule et tapez, comme dans tout [tableau](03-werkzeuge.md#tool-table).
- **Les totaux se calculent seuls :** les tableaux Budget, Tableau des coûts, Lignes de facture, Plan d'épargne, Note de frais et Relevé de notes contiennent des formules comme `=SUMME(B3:B7)` ou `=MITTELWERT(B3:D3)`. Si vous modifiez un nombre, le total est aussitôt juste. Les montants s'affichent comme monnaie, par exemple « CHF 2’000.00 ». Les nombres et la monnaie suivent les paramètres régionaux de Windows, et non la langue de l'interface : avec la région Allemagne, le même montant s'écrit « 2.000,00 € ». La monnaie est l'euro ou le dollar américain là où la région les utilise, sinon le franc suisse.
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

Une galerie de modèles en cinq groupes. Chaque modèle est un véritable graphique avec des données d'exemple adaptées :

| Groupe | Modèles |
|---|---|
| **Colonnes et barres** | Colonnes, Barres, Colonnes groupées, Barres groupées, Colonnes empilées, Barres empilées, Colonnes 100 %, Barres 100 % |
| **Lignes** | Courbes, Ligne avec points, Plusieurs courbes, Courbes lissées |
| **Secteurs et anneau** | Secteurs, Anneau, Demi-anneau, Demi-cercle |
| **Aires** | Aires, Aires empilées, Aire lissée |
| **Progression** | Progression, Barre de progression, Jauge |

- Un clic insère le graphique au milieu de la page visible ; un glisser le place à l'endroit où vous le relâchez.
- **Ajouter des données** (en haut dans **Tout afficher ›**) ouvre [Données du graphique](04-objekte.md#dlg-chart) : choisir le type et saisir vos propres chiffres ou les coller depuis Excel et Calc.
- Vous modifiez les chiffres d'un graphique inséré avec **Modifier les données …** dans la barre contextuelle ou par un double-clic sur le graphique.
- **100 %** montre les parts de chaque catégorie : chaque colonne va jusqu'à 100 %. **Demi-anneau**, **Demi-cercle** et **Jauge** ne dessinent que la moitié du cercle, de la gauche vers la droite en passant par le haut.

Tout le reste est décrit sous [Graphiques](04-objekte.md#charts) et [Données du graphique](04-objekte.md#dlg-chart).

### Arrière-plans {#simple-elemente-backgrounds}

Un clic place un arrière-plan sur la page actuelle : **Couleurs** (d'abord les couleurs du document ou du CI), **Dégradés** (dont « Dégradé dans la couleur principale » et « Dégradé couleur principale et secondaire ») et **Motifs** comme des points, des rayures, des carreaux et des vagues.

- L'arrière-plan couvre toute la page, fond perdu compris.
- Il se trouve tout en dessous, sur le calque « Arrière-plan », et il est verrouillé. Vous ne le déplacez donc pas par mégarde en cliquant sur la page.
- Un autre arrière-plan remplace le précédent.
- **Supprimer l’arrière-plan** (première entrée) le retire.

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
- Si une maquette est sélectionnée, un clic sur une autre photo ne change que la photo ; ce qu'elle affiche reste.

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

En « Avancé », **Édition > Maquette …** ouvre le même catalogue sous forme de boîte de dialogue : en haut le groupe et un champ de recherche, en dessous les photos. Sous **La maquette affiche :**, choisissez une page ou les objets sélectionnés ; avec **Sur une nouvelle page après la page actuelle (au format de la photo)**, vous décidez si la maquette reçoit sa propre page ou se place au milieu de la page actuelle. Un double-clic sur une photo l'insère aussitôt.

Dans la barre de propriétés d'une maquette figurent les mêmes réglages que dans la barre contextuelle de « Simple » : la page affichée par chaque surface, **Remplir** ou **Afficher en entier**, **Changer de photo …** et **Convertir en image**. Comme tout objet, une maquette peut être déplacée, mise à l'échelle, pivotée et dotée d'une transparence ou d'une ombre.

### Plus {#simple-elemente-more}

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

## Photos {#simple-fotos}

L'onglet **Photos** est destiné à vos propres images :

- **Insérer une image …** choisit un fichier image sur votre ordinateur.
- Faites glisser des images depuis l'Explorateur de fichiers sur le champ **Faites glisser vos images ici ou directement sur la page**, ou directement sur la page ou sur un cadre photo.
- **Images du document** affiche les images qui se trouvent déjà dans le document (celles de la page actuelle d'abord). Un clic insère une image une nouvelle fois, un glisser la place à l'endroit voulu ou dans un cadre photo. Si un cadre photo est sélectionné, l'image se place dans le cadre.
- **Rechercher des images sur Internet ›** ouvre l'onglet [Recherche d'images](#simple-bildersuche).

## Recherche d'images {#simple-bildersuche}

L'onglet **Recherche d’images** contient toute la [recherche d'images](10-bildersuche.md#dlg-image-search) : photos et icônes libres de Wikimedia Commons, Openverse et d'autres archives, avec auteur et licence.

1. Saisissez dans le champ de recherche ce que la photo doit montrer, par exemple « tournesol », et cliquez sur **Rechercher**.
2. Cliquez sur une photo : elle se place au milieu de la page. Ou faites-la glisser à l'endroit voulu ou sur un cadre photo.
3. Si un cadre photo est sélectionné, la photo cliquée se place dans le cadre. Un double-clic affiche la photo en grand.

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

Si le document n'est lié à aucun paquet CI, l'onglet l'indique et propose **Lier un paquet CI …** (voir [Lier un document à un CI](17-ci-projekte.md#dlg-ci-link)). En dessous figurent les **Couleurs du document**, à cliquer.

## IA {#simple-ki}

L'onglet **IA** réunit les fonctions d'IA sous forme de grands boutons. Un bouton reste grisé tant que rien d'approprié n'est sélectionné ; son info-bulle en indique la raison.

| Bouton | Effet | Nécessite |
|---|---|---|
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

## La barre contextuelle {#simple-context}

La barre contextuelle en haut n'affiche que l'essentiel pour ce que vous avez sélectionné. C'est la barre de propriétés d'« Avancé » sous une forme courte, avec de grands boutons.

| Sélection | Boutons |
|---|---|
| rien | **Format de page** (avec **Taille personnalisée**), largeur et hauteur, **Portrait** et **Paysage**, **Arrière-plan** (couleur des pages), **Fond perdu :** |
| texte | **Police**, **Plus petit**, taille de police, **Plus grand**, **Couleur**, **Gras**, **Italique**, **Alignement** (aligné à gauche, centré, aligné à droite, justifié), **Souligné**, **Barré**, **Majuscules et minuscules**, **Liste**, **Espacements**, **Transparence**, voir [Mettre en forme le texte](#simple-context-text) |
| forme, groupe, cadre photo | **Remplissage**, **Contour** (épaisseur et couleur, **Aucun contour**), **Angles** (pour les rectangles), **Transparence**, **Miroir** |
| illustration (multicolore) | **Modifier les couleurs** au lieu de **Remplissage**, voir [Modifier les couleurs](#simple-graphics-colors), en plus **Contour**, **Transparence** et **Miroir** |
| ligne | **Couleur**, **Épaisseur**, **Type de tiret**, **Extrémités de ligne** (aussi **Début** et **Fin** séparément, voir [Lignes](#simple-elemente-lines)), **Transparence**, **Miroir** |
| image | les outils d'image, voir [Modifier des images](#simple-image) ; en plus **Bordure**, **Transparence** et **Miroir** |
| graphique | **Type**, **Modifier les données …**, **Couleurs**, **Légende**, afficher les valeurs, empilé, **Transparence** |
| tableau | **Style**, **Couleur**, **Lignes**, **Transparence**, voir [Tableaux](#simple-elemente-tables) |

À chaque sélection s'ajoutent : **Position** (vers l'avant et vers l'arrière, aligner sur la page, voir [Position](#simple-position)), **Reproduire la mise en forme** (voir [Reproduire la mise en forme](#simple-format-painter)), **Dupliquer** (`Ctrl+D`), **Supprimer** (`Del`), **Verrouiller** ou **Déverrouiller** et **Plus …**.

Si la fenêtre est étroite, les boutons n'affichent que leur icône (le nom figure alors dans l'info-bulle), et le champ de la police se rétrécit.

**Plus …** ouvre les boîtes de dialogue complètes comme dans « Avancé », selon la sélection par exemple **Caractère et paragraphe …**, **Styles …**, **Remplissage …**, **Remplissage dégradé …**, **Plume de contour …**, **Angles …**, **Transformer …** et **Propriétés de l’objet …**. Si rien n'est sélectionné, il propose **Mise en page …**, **Arrière-plan …** et **Gérer les pages …** ; pour une image, toutes les commandes du menu **Bitmaps**.

**Choisir des couleurs :** un bouton de couleur ouvre une sélection avec les **Couleurs de marque** du CI, les **Couleurs du document** et les **Couleurs de base** ; **Aucune** supprime la couleur, **Autres couleurs …** ouvre la boîte de dialogue complète des couleurs. Une couleur de marque reste liée au CI.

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
| **Verrouiller l'objet** ou **Déverrouiller l'objet** | un objet verrouillé ne peut plus être déplacé ni modifié |
| **Grouper** ou **Dissocier** | réunit plusieurs objets sélectionnés en un groupe ou le dissout |
| **Toutes les commandes …** | ouvre au même endroit le menu contextuel complet comme dans « Avancé » |

Un clic droit sur un emplacement vide propose **Coller**, **Tout sélectionner** et **Toutes les commandes …**.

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

La bande des pages, en bas, affiche toutes les pages en miniatures. La page actuelle est mise en évidence.

| Élément | Effet |
|---|---|
| clic sur une miniature | passe à cette page |
| glisser une miniature | réorganise les pages (une étape d'annulation) |
| clic droit | **Dupliquer** ou **Supprimer** la page |
| **+** | insère après la page actuelle une page de même taille |
| **Affichage en grille** | affiche toutes les pages côte à côte (affichage multipage) ; vous pouvez aussi les y modifier |
| Zoom | **Zoom sur la page** ou un niveau fixe de 25 % à 400 % |

Dans une fenêtre peu haute (par exemple sur un petit ordinateur portable), la bande devient plus étroite : les miniatures rapetissent et portent elles-mêmes leur numéro. La page garde ainsi plus de place.

## Redimensionner {#simple-resize}

**Redimensionner …**, dans la barre supérieure ou dans le menu **Fichier**, reproduit votre document dans un autre format, par exemple une affiche A4 en publication Instagram.

1. Choisissez un format dans la liste :
    - **Papier** : A0 à A6, Letter, Legal, Carte de visite
    - **Écran et réseaux sociaux** : Publication Instagram, Instagram carré, Story Instagram, Publication Facebook, Miniature YouTube, Présentation 16:9 (en pixels)
    - **Taille personnalisée …** : largeur et hauteur en mm ou en px
2. Pour les formats papier, choisissez l'**Orientation :** **Portrait** ou **Paysage**. Sous la liste figure la nouvelle taille de la page.
3. Décidez si une copie est créée ou si ce document est modifié (voir ci-dessous).
4. Cliquez sur **Créer une copie** ou **Redimensionner**.

| Réglage | Effet |
|---|---|
| **Modifier ce document** désactivé (par défaut) | TANGENTA crée une copie au nouveau format, par exemple « Affiche (A4 Portrait) ». Votre document reste inchangé. |
| **Modifier ce document** activé | modifie le format de ce document ; une étape d'annulation |

Le contenu est mis à l'échelle de façon uniforme et centré, rien n'est déformé. Si les proportions ne correspondent pas, il reste de la place au bord. **Agrandir** (agrandir l'image avec l'IA) complète alors une photo jusqu'au bord. Si le format de page est verrouillé par le CI, TANGENTA le signale et ne modifie rien.

> **Astuce :** TANGENTA convertit les formats en pixels en mm à 96 dpi. Lors du téléchargement en image, l'image est créée exactement avec ces pixels.

## Télécharger {#simple-download}

**Télécharger**, dans la barre supérieure (ou **Fichier > Télécharger …**), ne demande pas de format de fichier, mais l'usage :

| Usage | Résultat |
|---|---|
| **PDF pour l’imprimerie** | format fini avec fond perdu (valeur de la barre contextuelle, sinon 3 mm), fond perdu manquant complété par réflexion, préréglage Prépresse (CMJN) ; chaque page sur sa propre feuille avec format fini (TrimBox) et fond perdu (BleedBox) |
| **PDF à envoyer** | PDF léger, polices incorporées, texte consultable, [liens](04-objekte.md#links) cliquables |
| **Image PNG** | pour l'écran et le web, une image par page |
| **Image JPG** | pour les photos et les e-mails, fichiers légers, une image par page |
| **SVG** | graphisme vectoriel pour le web, un fichier par page |

1. Cliquez sur **Télécharger** et choisissez l'usage.
2. Sous **Pages :**, choisissez **Toutes** ou **Seulement** et indiquez les pages, par exemple `1-3, 5`.
3. Cliquez sur **Télécharger** et choisissez le dossier et le nom du fichier. Pour l'imprimerie, TANGENTA propose « Nom – pret-a-imprimer.pdf ».

La barre d'état indique ensuite où se trouve le fichier. Les images de plusieurs pages reçoivent un numéro dans leur nom, par exemple `Affiche-1.png`, `Affiche-2.png`. Les formats papier sont écrits en image à 150 dpi, les formats d'écran exactement avec leurs pixels.

Si le document est lié à un CI, TANGENTA vérifie les règles du CI avant un PDF, comme pour **Partager en PDF**. Le CMJN nécessite Ghostscript ; s'il manque, le PDF est tout de même créé et la barre d'état indique ce qui manque.

> **Attention :** Pour l'impression, les photos ont besoin d'environ 300 dpi à la taille imprimée. La façon de trouver et d'agrandir les photos trop petites est décrite dans [Augmenter la résolution des images pour l'impression](18-ablaeufe.md#workflow-upscale).

Pour en savoir plus : [Préparer pour l'impression](12-dateien.md#print-ready), [PDF](12-dateien.md#dlg-pdf), [Exporter](12-dateien.md#dlg-export).

## Conseils lors de la première utilisation {#simple-hinweise}

La première fois que vous travaillez en « Simple », TANGENTA affiche trois courts conseils avec une flèche :

1. **Tout pour insérer** pointe vers la barre latérale.
2. **Modifier** pointe vers la barre contextuelle.
3. **Terminé ?** pointe vers **Télécharger**.

**Suivant** passe au conseil suivant, **Terminé** ferme le dernier, **Ignorer** les ferme tous. Les conseils n'apparaissent que lorsqu'un document est ouvert, jamais par-dessus la page d'accueil et jamais en même temps que la question sur la perspective. Ils ne bloquent rien : vous pouvez continuer à travailler à côté.

TANGENTA n'affiche les conseils qu'une seule fois. **Aide > Afficher à nouveau les conseils** (uniquement en « Simple ») les affiche une nouvelle fois.
