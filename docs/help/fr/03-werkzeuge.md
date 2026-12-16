# Outils

Ce chapitre décrit tous les outils de la **Boîte à outils** sur le bord gauche de la fenêtre : ce qu'ils font, comment les utiliser avec la souris et les touches de modification, et quels réglages la barre de propriétés propose pour eux.

[Vidéo : Les bases de TANGENTA pour débutants – tous les outils importants en un cours](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## La boîte à outils

<!-- Image: toolbox with an open flyout -->

- Un bouton comportant un petit triangle est un **menu déroulant** : cliquez sur le triangle ou maintenez le bouton de la souris enfoncé pour voir les autres outils du groupe. Le bouton affiche ensuite le dernier outil choisi.
- La plupart des outils ont un raccourci clavier (voir le tableau). Vous pouvez attribuer d'autres raccourcis sous **Outils > Options …** dans les commandes du groupe « Boîte à outils ».
- Sur la zone de dessin, `Space` bascule entre le **Sélecteur** et le dernier outil de dessin utilisé (Rectangle, Ellipse, Polygone, Étoile, Étoile complexe, Spirale, Papier millimétré, Main levée, Ligne 2 points, Bézier, Média artistique).
- La **barre de propriétés** en haut s'adapte à l'outil actif et à la sélection. La plupart des réglages s'appliquent aux nouveaux objets et, si quelque chose est sélectionné, également à la sélection.
- Tout en bas de la boîte à outils, le bouton **Recherche d'images** ouvre la recherche de photos et d'icônes libres (voir [Recherche d'images](10-bildersuche.md)). Ce n'est pas un outil.

| Outil | Touche |
|---|---|
| Sélecteur | `Space` (bascule) |
| Forme | `F10` |
| Gomme | `X` |
| Zoom / Panoramique | `Z` / `H` |
| Main levée | `F5` |
| Média artistique | `I` |
| Dessin intelligent | `Shift+S` |
| Rectangle / Ellipse | `F6` / `F7` |
| Polygone / Papier millimétré / Spirale | `Y` / `D` / `A` |
| Texte | `F8` |
| Remplissage interactif / Remplissage maillé | `G` / `M` |

## Sélecteur {#tool-pick}

Utilisez l'outil **Sélecteur** pour sélectionner, déplacer, mettre à l'échelle, faire pivoter et incliner des objets.

- **Cliquez** sur un objet pour le sélectionner ; `Shift`+clic l'ajoute à la sélection ou l'en retire.
- `Ctrl`+clic sélectionne un objet isolé à l'intérieur d'un groupe sans dissocier le groupe (pas avec l'affectation des touches « Standard Windows », où `Ctrl` duplique pendant le glissement).
- **Faire glisser dans une zone vide** trace un cadre de sélection. Seuls les objets entièrement compris dans le cadre sont sélectionnés. Avec `Shift`, ils sont ajoutés à la sélection existante.
- **Faire glisser un objet** déplace la sélection. Pendant le glissement, l'original reste en place et la nouvelle position apparaît sous forme de contour bleu.
- Les **poignées d'angle** mettent à l'échelle proportionnellement, les **poignées latérales** dans une seule direction.
- Un **second clic** sur la sélection passe en mode rotation et inclinaison : les poignées d'angle font pivoter autour du centre de rotation ⊙ (déplaçable), les poignées latérales inclinent.
- `Esc` annule la sélection. Un double-clic sur un texte l'ouvre avec l'outil Texte.

| Touche de modification | Effet |
|---|---|
| `Ctrl` pendant le déplacement | uniquement horizontalement ou verticalement |
| `Shift` pendant la mise à l'échelle | à partir du centre |
| `Ctrl` pendant la mise à l'échelle | par pas de 100 % (en glissant au-delà du côté opposé : miroir) |
| `Ctrl` pendant la rotation | par pas de 15° |
| clic droit pendant le glissement | l'original reste, une copie est créée au relâchement |
| `Space` pendant le glissement | dépose immédiatement une copie et continue le glissement |

Cliquez sur un objet avec le **bouton droit de la souris** pour ouvrir le menu contextuel. Si vous faites plutôt glisser en maintenant le bouton droit enfoncé, un menu apparaît au relâchement : **Déplacer ici**, **Copier ici**, **Copier le remplissage ici**, **Copier le contour ici**, **Copier toutes les propriétés ici**, **SuperClip à l'intérieur** ou **Annuler**.

Lorsque rien n'est sélectionné, la barre de propriétés affiche la page (format de papier, orientation, unités, distances de décalage et de duplication) ; avec une sélection, elle affiche la position, la taille, l'échelle, l'angle de rotation, le miroir et les champs propres au type d'objet. Tout le reste concernant la sélection et la transformation se trouve dans le chapitre [Objets](04-objekte.md).

> **Astuce :** Sous **Outils > Options …**, page **Espace de travail > Boîte à outils > Outil Sélecteur**, vous pouvez modifier le comportement de `Ctrl` et `Shift` : « Classique » (`Ctrl` = contrainte, `Shift` = à partir du centre) ou « Standard Windows » (`Ctrl` = dupliquer l'original, `Shift` = contrainte, `Alt` = à partir du centre). Vous y trouvez aussi le curseur en croix et « Considérer tous les objets comme remplis ».

[Vidéo : L'outil Sélecteur – mettre à l'échelle, miroir, rotation, inclinaison, dupliquer](https://www.youtube.com/watch?v=NiArYGaMrtI)

## Forme et outils de mise en forme {#tool-shape}

### Forme

L'outil **Forme** (`F10`) modifie les nœuds d'une courbe. Sélectionnez une courbe et passez à l'outil Forme, ou cliquez directement sur un objet avec l'outil Forme.

<!-- Image: Shape tool with nodes and control points -->

- Cliquez sur un nœud et faites-le glisser pour le déplacer ; `Shift` ajoute à la sélection, un cadre tracé dans une zone vide sélectionne plusieurs nœuds. `Ctrl` limite le mouvement à l'horizontale ou à la verticale.
- Les nœuds sélectionnés affichent leurs points de contrôle ; faites-les glisser pour façonner la courbe.
- Faire glisser un segment le courbe ; un segment droit devient une courbe. Cela fonctionne aussi pour le contour d'une image : double-cliquez sur le bord pour ajouter un nœud, faites glisser le bord pour rogner l'image selon une vague ou un arc.
- Un double-clic sur la ligne ajoute un nœud, un double-clic sur un nœud le supprime. `Del` supprime les nœuds sélectionnés.
- Un clic droit sur un nœud ouvre le menu des nœuds.
- **Édition > Tout sélectionner > Nœuds** (`Ctrl+Shift+Alt+A`) sélectionne tous les nœuds de la courbe.

La barre de propriétés affiche les commandes de nœud : **Ajouter un nœud**, **Supprimer le nœud**, **Convertir en ligne**, **Convertir en courbe**, **Nœud angulaire**, **Nœud lisse**, **Nœud symétrique**, **Fermer/ouvrir la courbe**, **Inverser le sens**, ainsi que **Étirer et mettre à l'échelle les nœuds**, **Faire pivoter ou incliner les nœuds**, **Miroir horizontal des nœuds** et **Miroir vertical des nœuds**, de même que l'indication « … nœud(s) sélectionné(s) sur … ».

L'outil Forme modifie directement les formes de base, sans les convertir en courbes :

- **Rectangle :** faire glisser un nœud d'angle arrondit les angles (tous, ou un seul si « Coins identiques » est désactivé).
- **Ellipse :** faire glisser le nœud vers l'intérieur crée un secteur, vers l'extérieur un arc (`Ctrl` : pas de 15°).
- **Polygone et étoile :** faire glisser un nœud entraîne tous les nœuds correspondants.

Pour une image, l'outil Forme modifie le cadre de l'image, ce qui rogne l'image. Les détails se trouvent dans le chapitre [Objets](04-objekte.md), section « Modifier les nœuds avec l'outil Forme ».

[Vidéo : Bordure ornementale à partir d'un carré – faire pivoter des nœuds avec l'outil Forme](https://www.youtube.com/watch?v=pE20JQipODE)

### Barbouillage, Tourbillon, Attraction, Répulsion, Maculage, Rendre rugueux

Ces outils du menu déroulant Forme déforment les objets sélectionnés avec une pointe ronde tant que vous faites glisser ou maintenez le bouton de la souris enfoncé. Sans sélection, ils agissent sur l'objet situé sous la souris. Les formes de base et le texte deviennent alors des courbes.

| Outil | Effet |
|---|---|
| Barbouillage | le contour suit le mouvement de la souris, en s'estompant doucement |
| Maculage | comme Barbouillage, mais avec une pointe dure : étire des renflements |
| Tourbillon | enroule le contour sous la pointe tant que vous maintenez le bouton |
| Attraction | attire le contour vers le centre de la pointe |
| Répulsion | repousse le contour loin du centre de la pointe |
| Rendre rugueux | rend le bord sous la pointe dentelé |

Dans la barre de propriétés, réglez la **Taille de la pointe (rayon)** en mm et la **Force** en %. Chaque trait constitue une étape d'annulation.

## Transformation libre {#tool-transform}

La **Transformation libre** se trouve également dans le menu déroulant Forme. Sélectionnez d'abord les objets. Un clic définit le centre de rotation, un glissement transforme la sélection autour de ce point. Choisissez le mode dans la barre de propriétés :

- **Rotation libre**
- **Miroir libre** – par rapport à la ligne passant par le centre de rotation dans la direction du glissement
- **Mise à l'échelle libre**
- **Inclinaison libre**

## Rognage, Couteau, Gomme {#tool-crop}

### Rognage

1. Sélectionnez les objets que vous souhaitez rogner (sans sélection, l'outil s'applique à tout ce qui se trouve sur la page).
2. Tracez un rectangle avec l'outil **Rognage**. Déplacez-le ou modifiez-le avec les poignées ; la zone extérieure est assombrie.
3. Double-cliquez à l'intérieur du rectangle ou appuyez sur `Enter`. Tout ce qui se trouve entièrement à l'extérieur disparaît.

`Esc` supprime le rectangle. La barre de propriétés affiche la position et la taille du cadre de rognage ainsi que le bouton **Supprimer le cadre de rognage**.

### Couteau

L'outil **Couteau** coupe des objets le long d'une ligne : clic, clic coupe en ligne droite, un glissement coupe librement. Chaque objet traversé par la ligne (avec une sélection, uniquement les objets sélectionnés) se divise en deux parties. Sous **Outils > Options …**, page **Couteau**, vous définissez si les parties sont conservées avec **Conserver comme un seul objet** et si l'outil doit **Fermer automatiquement l'objet**.

### Gomme

La **Gomme** (`X`) supprime des objets sélectionnés tout ce qui se trouve sous la pointe le long du trajet de la souris (sans sélection, de tous les objets touchés). Les surfaces restent un seul objet. Dans la barre de propriétés : **Épaisseur de la gomme**, **Pointe ronde**, **Pointe carrée**. Les options (page **Outil Gomme**) proposent aussi **Réduire automatiquement les nœuds des objets obtenus**.

### Supprimer le segment virtuel

Un clic sur un segment de ligne le supprime jusqu'aux intersections les plus proches avec d'autres objets ou avec lui-même. Un cadre tracé supprime tous les segments qui s'y trouvent entièrement. L'outil fonctionne sur les lignes et les surfaces composées de nœuds, pas sur les groupes, les images ou le texte.

[Vidéo : Logo en moulinet à partir d'un cercle et de pilules – Supprimer le segment virtuel et Remplissage intelligent](https://www.youtube.com/watch?v=EVehL4Kwtvc)

## Zoom et Panoramique {#tool-zoom}

- **Zoom** (`Z`) : un clic zoome en avant, `Shift`+clic ou un clic droit zoome en arrière, un rectangle tracé zoome sur cette zone.
- **Panoramique** (`H`) : un glissement déplace la vue.

Quel que soit l'outil, la molette de la souris zoome et le bouton central de la souris déplace la vue. Sous **Outils > Options …**, page **Zoom/Panoramique**, vous définissez si le bouton droit de la souris zoome en arrière ou affiche un menu contextuel (**Zoom avant**, **Zoom arrière**, **Zoom sur la page**, **Zoom 100 %**). Pour en savoir plus sur l'affichage, voir le chapitre [L'interface](02-oberflaeche.md).

## Dessiner des courbes {#tool-curve}

Le menu déroulant contenant **Main levée** regroupe tous les outils pour les lignes et les courbes. Vous modifiez les courbes terminées avec l'outil [Forme](#tool-shape).

### Main levée

**Main levée** (`F5`) :

- Clic, clic trace une ligne droite du premier au second point.
- Un glissement trace une ligne libre qui suit la souris.
- Un double-clic à l'extrémité d'une ligne commence immédiatement le segment suivant.
- Un clic sur une extrémité de la courbe sélectionnée la prolonge ; si le prolongement se termine sur l'autre extrémité, la courbe se ferme.
- `Ctrl` aligne la direction par pas de 15°, `Esc` annule.

Réglez le lissage et les seuils sous **Outils > Options …**, page **Main levée/Bézier** : **Lissage à main levée**, **Seuil d'angle**, **Seuil de ligne droite**, **Jonction auto.**.

[Vidéo : Des lignes à main levée lisses avec un seul réglage – Lissage à main levée](https://www.youtube.com/watch?v=Qrj84PMCOR0)

### Ligne 2 points

Un glissement trace un segment de ligne droite. `Ctrl` aligne par pas de 15°. Comme avec Main levée, un clic sur une extrémité de la courbe sélectionnée la prolonge.

### LiveSketch {#tool-livesketch}

Dessinez comme avec un crayon, en plusieurs traits. Un trait tracé dans les quatre secondes environ à proximité de la dernière ligne l'améliore : repasser dessus fait la moyenne entre l'ancien et le nouveau trait, et poursuivre depuis une extrémité la prolonge. Après une pause, ou loin de la dernière ligne, une nouvelle courbe commence. Chaque amélioration constitue sa propre étape d'annulation.

### Bézier

**Bézier** place les nœuds un par un :

- Un clic place un nœud angulaire ; le segment qui y mène est droit.
- Cliquer et faire glisser place un nœud symétrique ; le segment devient une courbe.
- Un clic sur le premier nœud ferme la courbe.
- Un double-clic, `Enter` ou un changement d'outil termine la courbe, `Esc` l'abandonne. `Space` termine la courbe et passe au Sélecteur.
- Si le premier clic commence sur une extrémité de la courbe sélectionnée, la courbe est prolongée.

[Vidéo : Création de logo : goutte de lotus avec l'outil Bézier et des dégradés](https://www.youtube.com/watch?v=WoF8l2iVe-w)

### Plume

**Plume** fonctionne comme Bézier, mais affiche la ligne en cours de création pendant que vous dessinez, dans la couleur et l'épaisseur du contour par défaut.

### Dessin intelligent

**Dessin intelligent** (`Shift+S`) reconnaît les formes : dessinez librement. Après un court délai, le trait devient une forme de base reconnue (ligne, rectangle, ellipse, triangle, quadrilatère) ou une courbe lissée. Tant que le délai court, vous pouvez continuer à dessiner. Réglez le délai sous **Outils > Options …**, page **Reconnaissance de formes**.

### B-Spline

Les clics placent des points de contrôle ; la courbe passe en douceur à côté d'eux. Un double-clic ou `Enter` termine, un clic sur le premier point ferme, `Esc` abandonne.

[Vidéo : Créer un flyer de voyage – ruban en B-splines, Remplissage intelligent, photo dans SuperClip](https://www.youtube.com/watch?v=76vrZ5WbWgU)

### Polyligne

Les clics placent des segments droits, un glissement dessine librement entre eux. Un double-clic ou `Enter` termine, un clic sur le point de départ ferme, `Esc` abandonne.

### Courbe 3 points

1. Tracez une ligne du début à la fin de la courbe (`Ctrl` : pas de 15°).
2. Déplacez la souris pour définir la courbure, puis cliquez.

## Média artistique {#tool-artistic}

**Média artistique** (`I`, dans le menu déroulant Main levée) trace un trait lissé d'épaisseur variable. La courbe reste modifiable avec l'outil Forme, et le trait la suit. Les réglages s'appliquent aux nouveaux traits et aux traits de média sélectionnés.

<!-- Image: Artistic Media property bar with brush selection -->

Choisissez le type dans la barre de propriétés :

| Type | Effet |
|---|---|
| Préréglage | trait avec un profil d'épaisseur ; forme sous **Forme du trait** |
| Pinceau | un motif est étiré le long du trajet (**Coup de pinceau**, **Répéter le motif au lieu de l'étirer**) |
| Pulvérisateur | des objets sont pulvérisés le long du trajet (**Liste de pulvérisation**, **Variation de taille**, **Espacement des touches**, **Objets par touche**, **Rotation aléatoire (sinon le long du trajet)**, **Décalage perpendiculaire au trajet**, **Ordre des objets**) |
| Calligraphique | plume fixe avec **Angle de la plume** |
| Pression | épaisseur selon la pression du stylet ; avec la souris, vous modifiez l'épaisseur pendant le dessin avec les touches fléchées haut/bas |

Tous les types disposent du **Lissage à main levée** et de la **Largeur du trait** (pour le pulvérisateur, **Taille des objets**).

`Ctrl+K` (**Séparer**) divise un trait de pinceau ou de pulvérisation en ses parties colorées et son trajet.

### Menu fixe Média artistique {#docker-artistic}

**Fenêtre > Menus fixes > Média artistique** affiche la bibliothèque de traits avec miniatures.

| Élément | Effet |
|---|---|
| Liste déroulante en haut | **Utilisés récemment**, **Préréglages**, **Pinceaux**, **Listes de pulvérisation** ou **Traits personnalisés** |
| Liste | un clic applique le trait aux objets sélectionnés ; la barre d'état l'indique |
| **Appliquer** | comme un clic sur le trait sélectionné |
| **Supprimer** | supprime un trait personnalisé de la bibliothèque |
| **Enregistrer les objets sélectionnés comme :** | **Coup de pinceau** (les objets sont étirés le long du trajet) ou **Liste de pulvérisation** (les objets sont pulvérisés le long du trajet), avec **Nom** et **Enregistrer** ; les objets doivent pour cela avoir un remplissage ou un contour |

Les traits personnalisés apparaissent ensuite sous **Traits personnalisés** et dans la barre de propriétés de l'outil.

## Rectangle {#tool-rectangle}

- **Rectangle** (`F6`) : tracez le rectangle. `Ctrl` crée un carré, `Shift` dessine à partir du centre. Les points de début et de fin s'alignent. Ensuite, l'outil Sélecteur est de nouveau actif et le nouveau rectangle est sélectionné.
- **Rectangle 3 points** : tracez d'abord un côté de base (`Ctrl` : pas de 15°), puis définissez la hauteur avec la souris et cliquez. Vous pouvez ainsi créer aussi des rectangles pivotés.

Pour un rectangle sélectionné, la barre de propriétés affiche le **Type d'angle** (Coin arrondi, Coin festonné ou Coin chanfreiné), les quatre rayons d'angle et **Coins identiques**. Définissez les valeurs par défaut des nouveaux rectangles sous **Outils > Options …**, page **Outil Rectangle** (type d'angle, angles du rectangle, mise à l'échelle des angles).

## Ellipse {#tool-ellipse}

- **Ellipse** (`F7`) : tracez comme pour le rectangle ; `Ctrl` crée un cercle, `Shift` dessine à partir du centre.
- **Ellipse 3 points** : tracez d'abord un axe passant par le centre, puis définissez la moitié de l'autre axe et cliquez.

Lorsque rien n'est sélectionné, définissez le type des nouvelles ellipses dans la barre de propriétés : **Ellipse**, **Secteur** ou **Arc**, ainsi que **Angle de départ**, **Angle de fin** et **Changer de sens (sens horaire)**. Les mêmes champs apparaissent pour une ellipse sélectionnée.

## Polygone, Étoile, Spirale, Papier millimétré {#tool-polygon}

Vous tracez tous les outils de ce menu déroulant comme un rectangle (`Ctrl` = largeur et hauteur égales, `Shift` = à partir du centre). Comme pour Rectangle et Ellipse, l'outil Sélecteur est ensuite de nouveau actif ; `Space` vous ramène à l'outil de dessin. Sans sélection, les réglages de la barre de propriétés s'appliquent aux nouveaux objets.

| Outil | Ce qui est créé | Barre de propriétés |
|---|---|---|
| Polygone (`Y`) | polygone régulier | Pointes ou côtés du polygone |
| Étoile | pointes et creux en alternance | Pointes de l'étoile, Acuité des pointes |
| Étoile complexe | polygone étoilé : chaque sommet est relié à un sommet plus éloigné | Pointes de l'étoile, Acuité des pointes |
| Papier millimétré (`D`) | groupe de cellules (rectangles) | Colonnes, Lignes |
| Spirale (`A`) | spirale qui remplit le rectangle tracé | Révolutions de la spirale, Spirale symétrique, Spirale logarithmique, Expansion de la spirale (logarithmique) |

Les polygones et les étoiles restent des polygones même après une mise à l'échelle. Avec l'outil [Forme](#tool-shape), vous pouvez obtenir à partir d'un polygone une étoile ou un polygone à côtés courbes.

## Formes parfaites {#tool-shapes}

Cinq outils créent des formes prêtes à l'emploi que vous pouvez ajuster ensuite :

| Outil | Formes |
|---|---|
| Formes de base | Parallélogramme, Trapèze, Triangle, Triangle rectangle, Losange, Hexagone, Octogone, Croix, Anneau, Cylindre, Cube, Cœur, Éclair, Cadre |
| Formes de flèches | flèches vers la droite, la gauche, le haut, le bas, flèches doubles, flèche quadruple |
| Formes d'organigramme | Processus, Processus alternatif, Décision, Données, Processus prédéfini, Document, Terminaison, Préparation, Entrée manuelle, Connecteur, Base de données, Renvoi de page |
| Formes de bannières et d'étoiles | Ruban, Ruban ondulé, étoiles à 5 et 8 branches, Explosion, Sceau |
| Formes de légendes | Légende rectangulaire, arrondie et ovale, Bulle de pensée |

1. Choisissez l'outil et la forme dans la barre de propriétés.
2. Tracez la forme.
3. Faites glisser la poignée rouge pour la modifier (retrait, épaisseur, pointe de la légende, etc.).

Si vous choisissez une autre forme dans la liste alors qu'une forme est sélectionnée, la forme est remplacée.

## Texte {#tool-text}

L'outil **Texte** (`F8`) :

- **Un clic** place un texte artistique ; la ligne de base de la première ligne se trouve au point cliqué.
- **Un glissement** trace un cadre pour du texte courant.
- **Un clic dans un texte existant** le modifie à cet endroit.

`Esc`, un clic à l'extérieur ou un changement d'outil met fin à la modification ; ce n'est qu'alors qu'une étape d'annulation est créée. La barre de propriétés affiche la police, la taille de police, le gras, l'italique, le soulignement et l'alignement. Tout le reste, y compris la liaison des cadres, se trouve dans le chapitre [Texte](06-text.md).

## Tableau {#tool-table}

- Tracez un tableau avec l'outil **Tableau**. Les lignes et les colonnes proviennent de **Outils > Options …**, page **Outil Tableau**.
- Un clic dans une cellule commence la modification ; saisissez le texte. Avec l'outil Sélecteur, un double-clic dans la cellule suffit. Le curseur se place à la fin du contenu ; ce que vous tapez s'y ajoute.
- `Ctrl+A` sélectionne tout le contenu de la cellule ; la saisie suivante le remplace, `Backspace` ou `Del` vide la cellule, une touche fléchée annule la sélection.
- Selon l'option, `Tab` passe à la cellule suivante ou insère une tabulation ; `Shift+Tab` revient en arrière. Les touches fléchées changent de cellule si la cellule est vide.
- `Shift`+clic ou un glissement sur plusieurs cellules sélectionne une plage.
- Une couleur de la palette (clic gauche) colore le fond de la cellule active.
- `Esc` ou un clic à l'extérieur met fin à la modification.
- **Style de tableau** dans la barre de propriétés met en forme tout le tableau à partir d'une couleur d'accent : style (Lignes, Bandes, Arrondi, Cadre, Grille, Ligne d’en-tête seule, Sobre), ligne de titre, ligne d'en-tête et ligne de total, première colonne et **Couleur d’accent …**. Les nouvelles lignes reprennent le style ; les couleurs que vous donnez vous-même aux cellules sont prioritaires (voir [Tableaux en « Simple »](21-einfach.md#simple-elemente-tables)).

### Coller depuis Excel ou Calc {#table-paste}

Copiez des cellules dans Excel ou LibreOffice Calc et collez-les dans TANGENTA avec `Ctrl+V` :

- **Rien n'est sélectionné :** TANGENTA reconnaît les cellules comme un tableau (et non comme une image) et ouvre **Importer un tableau** ; vous y choisissez la zone visible.
- **Un tableau est sélectionné :** seules les valeurs sont remplacées, à partir de la première cellule. La police, les couleurs, les bordures et les largeurs de colonne sont conservées ; les lignes ou colonnes manquantes sont ajoutées au format de la dernière. Vous mettez ainsi à jour un tableau soigneusement mis en forme avec de nouveaux chiffres.
- **Tableau en cours de modification :** les valeurs commencent à la cellule active ; ensuite, la plage collée est sélectionnée.
- Une cellule isolée sans tableau sélectionné devient du texte. **Édition > Collage spécial …** propose aussi **Tableau (Excel, Calc)** ou **Image** au choix.

### Créer un nouveau tableau {#dlg-new-table}

**Tableau > Créer un nouveau tableau …** crée un tableau au milieu de la page active, sans avoir à le tracer.

| Champ | Effet | Par défaut |
|---|---|---|
| **Lignes :** | nombre de lignes (1 à 200) | comme sous **Outils > Options … > Espace de travail > Boîte à outils > Outil Tableau** |
| **Colonnes :** | nombre de colonnes (1 à 200) | idem |
| **Hauteur :** | hauteur de l'ensemble du tableau en mm ; les lignes se la partagent à parts égales | 60 mm |
| **Largeur :** | largeur de l'ensemble du tableau en mm ; les colonnes se la partagent à parts égales | 120 mm |

Les champs acceptent des calculs (`297/2`). **OK** crée le tableau, en une seule étape d'annulation.

### Importer un tableau {#dlg-table-import}

La boîte de dialogue **Importer un tableau** apparaît lorsque vous collez des cellules depuis Excel ou Calc (`Ctrl+V`, rien de sélectionné), lorsque vous choisissez un fichier de tableur avec **Tableau > Importer un tableau (CSV, Excel, Calc) …** ou lorsque vous l'ouvrez avec **Fichier > Importer …**. En haut figure ce qui est inséré (« Insérer … comme tableau. »).

| Champ | Effet |
|---|---|
| **Feuille :** | uniquement pour les fichiers à plusieurs feuilles : quelle feuille |
| **Importer : une copie des données, indépendante du fichier** | (par défaut) les valeurs sont reprises une seule fois dans le document |
| **Lier : si le fichier change, TANGENTA reprend les modifications automatiquement** | le tableau reste lié au fichier. Ce choix n'existe que pour l'importation d'un fichier, pas depuis le presse-papiers |
| **Zone visible** | quelle partie du tableau est visible sur la page, voir [Définir l'extrait visible](#dlg-table-window) |

**Insérer** crée le tableau.

### Définir l'extrait visible {#dlg-table-window}

Un grand tableau n'a pas besoin de figurer entièrement sur la page : l'extrait détermine quelles lignes et colonnes sont visibles. Vous le définissez lors de l'importation (partie **Zone visible**) ou plus tard pour un tableau sélectionné avec **Tableau > Extrait > Définir l’extrait visible …** (également dans le menu contextuel du tableau). Les deux affichent la même chose :

- **Aperçu** comme dans un tableur, avec les lettres de colonne et les numéros de ligne. Sélectionnez avec la souris la zone qui doit être visible. La zone est un cadre avec des poignées : faire glisser les coins et les bords le modifie, faire glisser l'intérieur le déplace, faire glisser à l'extérieur crée une nouvelle sélection. Un clic sur les lettres de colonne ou les numéros de ligne sélectionne des colonnes ou des lignes entières.
- **Visible de** … **à** … : la même zone sous forme d'adresses de cellules, par exemple `A1` à `P34`.
- **Tout afficher** : le tableau entier.
- **Lignes d’en-tête fixes :** et **Colonnes fixes à gauche :** restent en place lors du défilement (sur fond bleu dans l'aperçu), par exemple la ligne de titre.
- En dessous, un résumé, par exemple « Visible : Lignes 1–20 sur 300, plus la ligne d’en-tête 1 ; les 6 colonnes. ». Si tout n'est pas visible, faites défiler le tableau sur la page avec la molette, `Shift`+molette ou les barres de défilement du tableau.

**Appliquer** (ou **Insérer** lors de l'importation) définit l'extrait.

Dans le menu **Tableau**, vous trouvez **Créer un nouveau tableau …**, **Convertir le texte en tableau …**, l'insertion, la sélection et la suppression de lignes et de colonnes, **Répartir les lignes uniformément**, **Répartir les colonnes uniformément** et **Fusionner les cellules** (`Ctrl+M`).

## Cote {#tool-dimension}

Trois outils dans le menu déroulant : **Cote parallèle**, **Cote horizontale ou verticale** et **Cote angulaire**.

1. Cliquez sur le premier et le second point (pour la cote angulaire, le sommet et les deux côtés). Les points s'alignent.
2. Définissez la position de la ligne de cote avec la souris et cliquez. Pour la cote horizontale ou verticale, la direction du glissement détermine si elle est horizontale ou verticale.

`Esc` annule. Réglez le style, la précision, les unités, le préfixe et le suffixe du texte de cote sous **Outils > Options …**, pages **Cote** et **Cote angulaire**. La police correspond à celle définie par défaut pour le texte artistique.

## Connecteur {#tool-connector}

**Connecteur droit**, **Connecteur à angle droit** et **Connecteur à angle droit arrondi** relient deux objets, par exemple dans les organigrammes.

- Faites glisser du premier au second objet. Les extrémités s'alignent sur les angles, les milieux des côtés et le centre. En dehors des objets, une extrémité reste libre.
- Si vous déplacez les objets ensuite, le connecteur suit.
- **Disposition > Détacher le connecteur** (également dans le menu contextuel) détache le connecteur des objets.

Sous **Outils > Options …**, page **Outil Connecteur**, activez **Utiliser les points d'ancrage géométriques comme points d'alignement** (les extrémités s'alignent alors aussi sur les nœuds) et définissez la **Distance des lignes par rapport aux objets**.

## Pipettes {#tool-eyedropper}

### Pipette couleur

1. Cliquez sur un point du dessin. La couleur est prélevée telle qu'elle est affichée (fond et transparence compris).
2. Cliquez ensuite à l'intérieur d'un objet pour définir son remplissage, ou sur son bord (ou avec `Shift`) pour définir la couleur du contour.
3. `Ctrl`+clic ou `Esc` prélève une nouvelle couleur.

Dans la barre de propriétés : **Sélection depuis le bureau** (prélever une couleur n'importe où sur l'écran) et **Ajouter à la palette**.

### Pipette d'attributs

Un clic sur un objet prélève ses attributs ; ensuite, chaque clic les applique à l'objet cliqué (`Ctrl` = prélever à nouveau, `Esc`). Dans la barre de propriétés, choisissez ce qui est appliqué : **Propriétés (remplissage, contour, texte)**, **Transformations (taille, rotation)**, **Effets (transparence, flou)**.

## Contour et Remplissage {#tool-outline}

Les deux boutons **Contour** et **Remplissage** ne sont pas des outils, mais des menus déroulants avec des commandes pour la sélection. Les mêmes commandes se trouvent sous **Disposition > Contour** et **Disposition > Remplissage**.

| Contour | Remplissage |
|---|---|
| Plume de contour … (`F12`) | Remplissage uniforme … (`Shift+F11`) |
| Couleur de contour … (`Shift+F12`) | Remplissage dégradé … (`F11`) |
| Aucun contour | Remplissage motif … |
| Filet, 0.25 mm, 0.5 mm, 1 mm, 2 mm | Remplissage texture … |
| | Aucun remplissage |

C'est souvent plus simple avec la palette de couleurs : un clic gauche définit le remplissage, un clic droit le contour. Plus d'informations dans le chapitre [Remplissage et contour](05-fuellung-kontur.md).

## Remplissage interactif {#tool-fill}

Le **Remplissage interactif** (`G`) se trouve dans le dernier menu déroulant de la boîte à outils et crée des dégradés directement sur l'objet.

<!-- Image: Interactive Fill with gradient line and node window -->

- Faites glisser sur un objet : un dégradé est créé du point de départ au point d'arrivée. Vous pouvez déplacer les extrémités ensuite. `Ctrl` aligne l'angle par pas de 15°.
- Cliquez sur un nœud : une petite fenêtre avec la couleur, la pipette, la transparence et la position apparaît à côté du nœud. Un clic sur une couleur de la palette colore le nœud sélectionné.
- Un double-clic sur la ligne de dégradé ajoute un nœud, un clic droit sur un nœud intermédiaire le supprime.
- Faites glisser une couleur de la palette sur un nœud ou sur la ligne pour le colorer ou pour ajouter un nœud.

Dans la barre de propriétés : **Type de remplissage** (Aucun remplissage, Uniforme, Linéaire, Radial, Conique), **Couleur de départ**, **Couleur de fin**, **Angle du dégradé**, **Remplissage des bords** et **Modifier le remplissage dégradé … (F11)**.

## Remplissage maillé {#tool-mesh}

Le **Remplissage maillé** (`M`) colore un objet à l'aide d'une grille de nœuds.

1. Sélectionnez un objet et cliquez à l'intérieur avec l'outil. Un maillage est créé avec les colonnes et les lignes définies dans les options (page **Remplissage maillé**).
2. Cliquez sur des nœuds (`Shift` ajoute, un cadre en sélectionne plusieurs) et faites-les glisser.
3. Cliquez sur une couleur de la palette : elle colore les nœuds sélectionnés (sans sélection, tous les nœuds).

`Ctrl+A` sélectionne tous les nœuds, `Del` supprime le maillage, `Esc` annule la sélection de nœuds. Dans la barre de propriétés : **Nombre de colonnes du maillage**, **Nombre de lignes du maillage** (les couleurs sont conservées) et **Supprimer le remplissage maillé**.

## Remplissage intelligent {#tool-smartfill}

Le **Remplissage intelligent** transforme une zone fermée en un objet distinct. Cliquez à l'intérieur d'une zone délimitée par des lignes quelconques : formes fermées, lignes et courbes ouvertes, même dans des groupes. TANGENTA crée un nouvel objet courbe fermé exactement de cette forme, placé au-dessus. Les originaux sont conservés.

Dans la barre de propriétés :

- **Remplissage :** Par défaut, Spécifier (avec couleur de remplissage) ou Aucun.
- **Contour :** Par défaut, Spécifier (avec épaisseur et couleur de contour) ou Aucun.
- **Écart :** les interstices jusqu'à cette largeur sont considérés comme fermés.
- **À l'intérieur des contours** (bouton) : la nouvelle zone s'arrête au bord intérieur visible des lignes épaisses au lieu de leur ligne médiane – pratique pour les logos composés de traits épais.

[Vidéo : La lettre T en ruban plié – Remplissage intelligent et dégradé](https://www.youtube.com/watch?v=kMmbYMK-XjA)
[Vidéo : Monogramme en anneau à quatre couleurs : Remplissage intelligent avec des lignes de construction ouvertes](https://www.youtube.com/watch?v=jchlvRJj8hI)

## Outils d'effets interactifs {#tool-effects}

Les outils d'effets se trouvent dans le même menu déroulant que le Remplissage interactif. Ils agissent sur l'objet sur lequel vous commencez à faire glisser. Le chapitre [Effets](07-effekte.md) décrit les effets eux-mêmes.

### Mélange

Faites glisser d'un objet à un autre. Des étapes intermédiaires sont créées entre eux, qui fondent régulièrement la forme, le remplissage et le contour. Si vous modifiez le début ou la fin, les étapes suivent. Dans la barre de propriétés : **Étapes du mélange**, **Direction du mélange (rotation)**, **Nouveau tracé : attacher le mélange à un tracé**, **Inverser l’ordre (fin en dessous)** ; pour un mélange sur un tracé, également **Détacher du tracé**, **Mélange sur tout le tracé** et **Faire pivoter tous les objets (selon le tracé)**.

[Vidéo : Ressort hélicoïdal à partir de deux cercles : mélange le long d'un tracé](https://www.youtube.com/watch?v=AO6bjf3GnCc)

### Contour

Faites glisser depuis le bord de l'objet vers l'extérieur ou vers l'intérieur. Dans la barre de propriétés : **Vers le centre**, **Contour intérieur**, **Contour extérieur**, **Étapes du contour**, **Décalage du contour**, **Couleur de remplissage du contour**, **Couleur du contour de l'effet Contour** et **Supprimer le contour**.

### Déformer

Faites glisser en vous éloignant de l'objet ; la longueur du glissement détermine l'intensité. Choisissez le type dans la barre de propriétés :

- **Pousser et tirer** – en glissant vers l'extérieur, le contour se bombe vers l'extérieur ; en glissant vers l'intérieur, il se creuse vers l'intérieur.
- **Zigzag** – avec **Fréquence du zigzag** et les options **Aléatoire**, **Lisse** (vagues au lieu de zigzags) et **Local** (l'amplitude diminue du centre vers l'extérieur).
- **Tourbillon**

[Vidéo : Lettrage 3D rainuré à partir de lignes – Perspective, Déformer, Mélange](https://www.youtube.com/watch?v=pBJzuD48PWU)

### Ombre portée

Faites glisser en vous éloignant de l'objet : une ombre plate avec ce décalage est créée. Si vous commencez au bord inférieur ou supérieur, une ombre en perspective est créée. Les ombres existantes affichent une poignée de début et une poignée de fin ; vous pouvez déplacer la poignée de fin. Dans la barre de propriétés : **Préréglages** (par exemple Plat en bas à droite, Lueur (centre), Perspective en haut, Bord intérieur, Lueur interne), **Type d'ombre** (Ombre portée ou Ombre intérieure), angle, étirement, fondu, décalage, **Opacité de l'ombre**, **Adoucissement de l'ombre**, **Couleur de l'ombre**, **Mode de fusion de l'ombre** et **Supprimer l'ombre**.

### Ombre bloc

Faites glisser depuis l'objet dans une direction : une ombre pleine et plate est créée. Vous pouvez déplacer la poignée de fin pour modifier la direction et la profondeur. Dans la barre de propriétés : **Profondeur de l'ombre bloc**, **Direction de l'ombre bloc**, **Couleur de l'ombre bloc**, **Agrandir l'ombre bloc**, **Simplifier : omettre la partie sous l'objet**, **Supprimer les trous**, **Inclure le contour de l'objet**, **Séparer l'ombre bloc (Ctrl+K)** et **Supprimer l'ombre bloc**.

### Enveloppe

Huit poignées (angles et milieux des côtés) déforment l'enveloppe de l'objet. L'objet lui-même est conservé ; le texte reste du texte. Dans la barre de propriétés : **Préréglages** (Arc vers le haut, Renflement, Drapeau, Perspective, Cercle, Cœur, Vague …), les modes **Mode Ligne droite**, **Mode Arc simple**, **Mode Arc double**, **Mode Sans contrainte**, le **Mode de mappage** (Libre, Horizontal, Original, Mastic, Vertical) ainsi que **Ajouter une nouvelle enveloppe**, **Créer une enveloppe à partir de l'objet** et **Supprimer l'enveloppe**.

[Vidéo : Mettre un texte en forme : enveloppe à partir d'un objet, dégradé doré et double contour](https://www.youtube.com/watch?v=mULVFW4GiXg)

### Extrusion

Faites glisser depuis l'objet vers le point de fuite. Pour une extrusion existante, déplacez le point de fuite (croix). Dans la barre de propriétés : **Type d'extrusion** (Petit arrière (point de fuite) ou Arrière parallèle), **Profondeur d'extrusion**, **Couleur d'extrusion**, **Éclairage (ombrage des côtés)**, **Faire pivoter l'extrusion** (faites glisser la sphère, avec `Shift` autour de l'axe de vision, ou saisissez les angles X, Y, Z), **Réinitialiser la rotation** et **Supprimer l'extrusion**.

### Transparence et Flou

**Transparence** et **Flou** fonctionnent de la même façon : faites glisser sur un objet pour créer un dégradé linéaire (d'opaque à transparent ou de net à flou). Vous pouvez déplacer les extrémités ensuite ; `Ctrl` aligne l'angle par pas de 15°. Un clic sur une extrémité de la transparence affiche une fenêtre avec sa valeur.

Dans la barre de propriétés, choisissez le type (Aucun, Uniforme, Linéaire, Radial, Conique, et pour la transparence aussi Motif), les valeurs **Début** et **Fin**, et pour la transparence le **Mode de fusion**.

> **Astuce :** **Effets > Ajouter une perspective** lance un autre outil interactif : quatre poignées d'angle déforment l'objet en perspective. L'objet est pour cela converti en courbes ; `Esc` termine.
