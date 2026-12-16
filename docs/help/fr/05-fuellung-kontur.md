# Remplissage et contour

Chaque objet possède un remplissage (la surface) et un contour (la ligne de bordure). Ce chapitre montre comment choisir des couleurs, créer des dégradés, des motifs et des remplissages maillés, et définir des contours avec épaisseur, style de ligne, angles et pointes de flèche.

## Vue d'ensemble

Vous accédez au remplissage et au contour de plusieurs façons :

- **Palette de couleurs** sur le bord droit de la fenêtre : un clic gauche remplit, un clic droit colore le contour.
- **Disposition > Remplissage** et **Disposition > Contour** avec tous les types de remplissage et toutes les commandes de contour. Les mêmes commandes se trouvent dans les menus déroulants **Remplissage** et **Contour** de la boîte à outils.
- **Barre de propriétés** : épaisseur du contour, style de ligne et pointes de flèche de l'objet sélectionné.
- **Menu fixe Propriétés de l'objet** (`Alt+Enter`) : remplissage, contour, transparence et mode de fusion en un coup d'œil.

| Commande | Raccourci |
|---|---|
| Remplissage uniforme … | `Shift+F11` |
| Remplissage dégradé … | `F11` |
| Plume de contour … | `F12` |
| Couleur de contour … | `Shift+F12` |
| Remplissage interactif (outil) | `G` |
| Remplissage maillé (outil) | `M` |
| Propriétés de l'objet | `Alt+Enter` |

> **Astuce :** Si rien n'est sélectionné lorsque vous choisissez une couleur, celle-ci devient la valeur par défaut pour les objets que vous dessinez ensuite.

## Palette de couleurs

La palette de couleurs affiche les couleurs standard sous forme de nuances. La nuance **Aucun** (barrée) supprime le remplissage ou le contour.

- **Clic gauche** sur une nuance : remplissage des objets sélectionnés.
- **Clic droit** sur une nuance : couleur de contour des objets sélectionnés.
- **Glisser une couleur** : si vous faites glisser une nuance avec le bouton gauche de la souris sur un objet, cet objet reçoit la couleur comme remplissage – même s'il n'est pas sélectionné. Avec l'outil **Remplissage interactif**, une couleur glissée colore un nœud de dégradé ou ajoute un nouveau nœud sur la ligne de dégradé.
- Le bouton en haut de la palette (**Déplier la palette de couleurs**) affiche toutes les couleurs en colonnes côte à côte.
- Si toutes les couleurs ne tiennent pas dans la barre, faites défiler avec les flèches ou la molette de la souris.
- Lorsque vous passez la souris sur une nuance, l'info-bulle affiche le nom, les valeurs RVB et la valeur hexadécimale de la couleur.

Vous ajoutez vos propres couleurs avec la **Pipette couleur** (voir « Prélever des couleurs avec la pipette » ci-dessous).

<!-- Image: color palette, expanded on the right, with a tooltip over a color swatch -->

## Palette du document

La **palette du document** est la barre de couleurs située en bas, au-dessus de la barre d'état (**Fenêtre > Palette du document**). Elle appartient au document et est enregistrée avec lui.

- En tête se trouvent **+** (nouvelle couleur) et la case **aucune**, suivies de vos **couleurs personnelles**. Après un trait fin apparaissent automatiquement toutes les autres couleurs utilisées dans le document (remplissages, couleurs de dégradé, contours, couleurs de texte).
- Un **clic gauche** colore le remplissage de la sélection, un **clic droit** le contour. Une nuance peut être glissée sur la zone de dessin comme dans la palette de couleurs.
- **Nouvelle couleur** : cliquez sur **+** pour ouvrir la boîte de dialogue des couleurs.
- **Reprendre des couleurs de la palette de couleurs** : faites glisser une nuance de la palette de couleurs de droite (ou de la boîte de dialogue des couleurs) dans la palette du document.
- **Menu** : clic droit sur un emplacement vide, ou maintenez le bouton droit de la souris enfoncé sur une nuance. Il propose **Nouvelle couleur …**, **Ajouter les couleurs de la sélection**, pour les couleurs personnelles **Modifier la couleur …** et **Retirer de la palette**, et pour les couleurs utilisées **Conserver la couleur dans la palette**.

Les modifications de la palette du document peuvent être annulées.

## Choisir une couleur {#dlg-color}

La boîte de dialogue des couleurs apparaît partout où vous définissez une couleur unique : avec **Disposition > Remplissage > Remplissage uniforme …** (`Shift+F11`), **Disposition > Contour > Couleur de contour …** (`Shift+F12`) et avec chaque champ de couleur dans d'autres boîtes de dialogue.

La boîte de dialogue comporte deux onglets :

- **Modèles** : sous **Modèle :**, choisissez entre RGB et HSB. Dans le grand champ, vous réglez la saturation et la luminosité ; dans la bande verticale à côté, la teinte.
- **Palettes** : la **Palette RVB par défaut** sous forme de grille. Avec le curseur **Teinte :**, vous éclaircissez la couleur choisie (100 = couleur pleine).

Sur le côté droit de la boîte de dialogue :

- **Pipette** (icône en haut à gauche) : cliquez dessus, puis n'importe où sur l'écran pour prélever une couleur – même en dehors de TANGENTA.
- **Aperçu** : l'ancienne couleur en haut, la nouvelle couleur en bas.
- **Hex** : la valeur de la couleur sous forme de nombre hexadécimal, par exemple `1F5FAE`. Vous pouvez la saisir directement.
- Trois champs numériques avec les valeurs du modèle choisi (R, G, B ou H, S, B).
- **Nom :** choisissez une couleur nommée de la palette standard.

Confirmez avec **OK**.

## Remplissage uniforme

Un remplissage uniforme est une couleur unique.

1. Sélectionnez l'objet.
2. Cliquez sur une couleur de la palette – ou choisissez **Disposition > Remplissage > Remplissage uniforme …** (`Shift+F11`) et réglez la couleur dans la [boîte de dialogue des couleurs](#dlg-color).

**Disposition > Remplissage > Aucun remplissage** rend l'intérieur de l'objet transparent ; seul le contour reste visible.

## Remplissage dégradé {#dlg-gradient}

Un dégradé passe d'une couleur à une autre, en traversant autant de couleurs intermédiaires que souhaité. Ouvrez la boîte de dialogue avec **Disposition > Remplissage > Remplissage dégradé …** (`F11`). Si l'objet n'a pas encore de dégradé, la boîte de dialogue commence par un dégradé linéaire de la couleur de remplissage précédente vers le blanc.

Réglages de la boîte de dialogue **Remplissage dégradé** :

| Champ | Effet |
|---|---|
| **Type :** | **Linéaire** (rectiligne), **Radial** (circulaire à partir du centre) ou **Conique** (autour du point central) |
| **Décalage du centre** – **Horizontal :** / **Vertical :** | déplace le centre des dégradés radiaux et coniques, en pourcentage de la taille de l'objet |
| **Angle :** | direction du dégradé en degrés |
| **Remplissage du bord :** | part au début et à la fin qui affiche la couleur d'extrémité sans changement (0 à 49 %) |

Sous **Mélange de couleurs**, choisissez :

- **Deux couleurs** : **De :** et **À :** définissent la couleur de départ et la couleur de fin ; le curseur **Point médian :** déplace le point où les deux couleurs sont mélangées à parts égales.
- **Personnalisé** : sur la barre de couleurs, vous ajoutez autant de points de couleur que vous le souhaitez. Un clic sélectionne un point de couleur, un glissement le déplace, un double-clic en ajoute un nouveau, `Del` supprime le point sélectionné. Pour le point sélectionné, réglez **Position :** (en %) et **Couleur :**.

L'aperçu affiche le dégradé dans les proportions de l'objet.

![Boîte de dialogue Remplissage dégradé avec un dégradé personnalisé composé de trois points de couleur](img/dlg-gradient.png)

### Modifier le dégradé directement dans l'objet

Avec l'outil **Remplissage interactif** (`G`), vous créez des dégradés directement sur la zone de dessin ; voir aussi [Outils](03-werkzeuge.md#tool-fill).

1. Sélectionnez l'objet et appuyez sur `G`.
2. Faites glisser sur l'objet : un dégradé linéaire de la couleur de remplissage précédente vers le blanc est créé le long de la ligne tracée.
3. Faites glisser les extrémités pour modifier la direction et la longueur.

Autres actions :

- **Cliquer sur un nœud** : une petite fenêtre apparaît à côté du nœud avec la couleur, la pipette, la transparence du nœud et – pour les nœuds intermédiaires – sa position.
- **Double-cliquer sur la ligne de dégradé** : ajoute à cet endroit un nœud de la couleur présente en ce point.
- **Clic droit sur un nœud intermédiaire** ou `Del` : le supprime.
- **Cliquer sur une couleur de la palette** pendant qu'un nœud est sélectionné : colore le nœud.
- **Glisser une couleur de la palette sur un nœud ou sur la ligne** : colore le nœud ou ajoute un nouveau nœud de cette couleur.
- Avec deux couleurs, déplacez le point médian avec le curseur au milieu de la ligne.

Dans la barre de propriétés, vous définissez le **Type de remplissage** (Aucun remplissage, Uniforme, Linéaire, Radial, Conique), la **Couleur de départ**, la **Couleur de fin**, l'**Angle du dégradé** et le **Remplissage des bords**. **Remplissage dégradé …** ouvre la boîte de dialogue.

[Vidéo : La lettre T en ruban plié – Remplissage intelligent et dégradé](https://www.youtube.com/watch?v=kMmbYMK-XjA)
[Vidéo : Infographie avec des rubans de papier pliés – dégradés, reflet et teinte](https://www.youtube.com/watch?v=WIikt-8EeLI)
[Vidéo : Création de logo : goutte de lotus avec l'outil Bézier et des dégradés](https://www.youtube.com/watch?v=WoF8l2iVe-w)

## Remplissage motif et texture {#dlg-pattern}

**Disposition > Remplissage > Remplissage motif …** et **Disposition > Remplissage > Remplissage texture …** ouvrent la boîte de dialogue **Remplissage motif et texture**. En haut, choisissez le type :

- **Bicolore** : un motif de la liste en deux couleurs. **Premier plan :** et **Arrière-plan :** définissent les couleurs.
- **Bitmap** : une image est répétée en mosaïque. Avec **Charger une image …**, choisissez votre propre fichier image (PNG, JPEG, BMP, GIF, TIFF).
- **Texture** : une structure générée de la liste en deux couleurs (**Couleur 1 :**, **Couleur 2 :**). **Aléatoire** crée une nouvelle variante de la même texture.

**Mosaïque :** définit la taille d'un carreau du motif en millimètres. L'aperçu à droite montre le résultat.

<!-- Image: Pattern and Texture Fill dialog with a texture selected -->

## Remplissage maillé

Un remplissage maillé place une grille de nœuds sur l'objet ; chaque nœud a sa propre couleur, et les couleurs se fondent en douceur entre eux. Vous obtenez ainsi des transitions de couleur dans plusieurs directions, par exemple pour des reflets ou des tissus.

1. Choisissez l'outil **Remplissage maillé** (`M`) ; voir aussi [Outils](03-werkzeuge.md#tool-mesh).
2. Cliquez à l'intérieur de l'objet. Le maillage est créé avec la couleur de remplissage précédente.
3. Cliquez sur un nœud, puis sur une couleur de la palette.

Autres actions :

- **Glisser des nœuds** : déplace les nœuds sélectionnés.
- `Shift`+clic : ajoute des nœuds à la sélection ou les en retire.
- Glisser à l'intérieur de l'objet à côté des nœuds : cadre de sélection sur plusieurs nœuds.
- Dans la barre de propriétés, réglez le **Nombre de colonnes du maillage** et le **Nombre de lignes du maillage**. **Supprimer le maillage** le retransforme en remplissage uniforme.

La valeur par défaut pour les nouveaux maillages se trouve sous **Outils > Options … > Espace de travail > Boîte à outils > Remplissage maillé**.

<!-- Image: ellipse with mesh fill, mesh with selected nodes -->

## Contour

Le contour est la ligne qui borde un objet ou qui forme une ligne ouverte.

La méthode rapide :

- **Clic droit** sur une couleur de la palette : couleur du contour.
- **Disposition > Contour** : **Filet**, **0.25 mm**, **0.5 mm**, **1 mm**, **2 mm** définissent directement l'épaisseur ; **Aucun contour** le supprime.
- **Barre de propriétés** : le champ **Largeur de contour** et la liste **Style de ligne**. Pour les lignes aux extrémités ouvertes, **Pointe de flèche au début** et **Pointe de flèche à la fin** s'y ajoutent.

Si vous souhaitez continuer à modifier le contour comme un objet distinct et remplissable, choisissez **Disposition > Convertir le contour en objet** (`Ctrl+Shift+Q`).

### Plume de contour {#dlg-outline-pen}

Vous trouvez tous les réglages du contour dans la boîte de dialogue **Plume de contour** : **Disposition > Contour > Plume de contour …** (`F12`).

| Réglage | Effet |
|---|---|
| **Couleur :** | couleur du contour ; **Aucun contour** supprime le contour |
| **Largeur :** | épaisseur de la ligne en mm |
| **Style :** | continu ou en tirets/pointillés |
| **Angles** | **En pointe**, **Arrondi** ou **Biseauté** |
| **Extrémités de ligne** | **Plate**, **Arrondi** ou **Carrée** |
| **Position du contour** | **Centré** sur le tracé, entièrement **Intérieur** ou entièrement **Extérieur** |
| **Pointes de flèche** – **Début :** / **Fin :** | pointe de flèche aux extrémités de la ligne, par exemple Flèche ouverte, Triangle, Barbelé, Cercle, Carré, Losange, Barre, Double flèche, Point |
| **Derrière le remplissage** | le contour se trouve derrière le remplissage ; des contours épais, seule la moitié extérieure reste visible |
| **Mettre à l'échelle avec l'objet** | l'épaisseur du contour augmente et diminue lorsque vous mettez l'objet à l'échelle |
| **Calligraphie** – **Étirement :** / **Angle :** | donne à la plume la forme d'une ellipse : en dessous de 100 %, la plume s'aplatit, et l'angle la fait pivoter. La ligne devient ainsi plus épaisse ou plus fine selon sa direction. **Par défaut** rétablit 100 % et 0° |
| **Largeur variable** | l'épaisseur varie le long de la ligne : préréglages comme **Effilé aux deux extrémités**, **Effilé à la fin**, **Bombé**, **Pincé** ou **Coup de pinceau**. Dans le profil en dessous, faites glisser les points (épaisseur en multiple de l'épaisseur du contour) ; un double-clic ajoute un point, un clic droit le supprime |

L'**Aperçu :** à droite affiche une surface et une ligne ouverte avec les réglages actuels.

![Boîte de dialogue Plume de contour avec pointes de flèche et plume calligraphique](img/dlg-outline-pen.png)

[Vidéo : Mettre un texte en forme : enveloppe à partir d'un objet, dégradé doré et double contour](https://www.youtube.com/watch?v=mULVFW4GiXg)

## Propriétés de l'objet {#docker-properties}

Le menu fixe **Propriétés de l'objet** affiche les principales propriétés de la sélection et vous permet de les modifier directement. Ouvrez-le avec **Édition > Propriétés de l'objet** (`Alt+Enter`) ou **Fenêtre > Menus fixes > Propriétés de l'objet**.

En haut s'affiche ce qui est sélectionné (un objet avec son type, ou le nombre d'objets). En dessous :

| Champ | Effet |
|---|---|
| **Nom :** | nom personnalisé de l'objet ; il apparaît dans le Gestionnaire d'objets et dans la barre d'état (uniquement pour un objet seul) |
| **Remplissage :** | affiche le type ou la couleur de remplissage ; un clic ouvre la boîte de dialogue des couleurs pour un remplissage uniforme |
| **Contour :** | affiche la couleur du contour ; un clic ouvre la boîte de dialogue des couleurs |
| **Largeur du contour :** | épaisseur en mm |
| **Style de ligne :** | **Continu** ou l'un des styles de tirets |
| **Transparence :** | transparence uniforme en pourcentage |
| **Mode de fusion :** | manière dont l'objet est combiné avec ce qui se trouve en dessous ; voir [Effets](07-effekte.md) |
| **Flou :** | flou gaussien en mm |
| **Verrouillé** | protège l'objet contre la sélection et les modifications |
| **Lien :** | adresse web, adresse e-mail, numéro de téléphone ou `#seite-N` ; une adresse non valide reste entourée de rouge et ne modifie rien. **…** ouvre la boîte de dialogue [Insérer un lien](04-objekte.md#dlg-link) |
| **Texte de remplacement :** | courte description pour les lecteurs d'écran ; **…** ouvre la boîte de dialogue [Texte de remplacement](04-objekte.md#dlg-alt-text) |

## Prélever des couleurs avec la pipette

Les pipettes partagent un menu déroulant dans la boîte à outils ; voir aussi [Outils](03-werkzeuge.md#tool-eyedropper).

### Pipette couleur

1. Choisissez la **Pipette couleur**.
2. Cliquez sur un point du dessin. La couleur est prélevée et affichée sous forme de nuance à côté du pointeur de la souris ; le pointeur se transforme en pot de peinture.
3. Cliquez à l'intérieur d'un objet pour le remplir avec cette couleur. Un clic sur le bord de l'objet (ou avec la touche `Shift` enfoncée) définit plutôt la couleur du contour.

- `Ctrl`+clic prélève une nouvelle couleur, `Esc` abandonne la couleur prélevée.
- **Sélection depuis le bureau** dans la barre de propriétés : prélever une couleur n'importe où sur l'écran, même dans un autre programme.
- **Ajouter à la palette** : la couleur prélevée apparaît comme couleur personnalisée dans la palette de couleurs.

### Pipette d'attributs

La **Pipette d'attributs** transfère des propriétés entières d'un objet à d'autres.

1. Dans la barre de propriétés, choisissez ce qui est transféré : **Propriétés (remplissage, contour, texte)**, **Transformations (taille, rotation)** et/ou **Effets (transparence, flou)**.
2. Cliquez sur l'objet source.
3. Cliquez l'un après l'autre sur les objets qui doivent recevoir les propriétés.

`Ctrl`+clic prélève un nouvel objet source, `Esc` termine.

### Copier des propriétés {#dlg-copy-properties}

**Édition > Copier les propriétés de …** transfère des propriétés de façon ciblée aux objets sélectionnés : cochez **Plume de contour (largeur, style de ligne, flèches)**, **Couleur de contour**, **Remplissage** et/ou **Propriétés du texte**, puis cliquez sur l'objet dont proviennent les propriétés.
