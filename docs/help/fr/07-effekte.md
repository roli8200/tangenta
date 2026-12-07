# Effets

Les effets modifient l'apparence des objets sans détruire les objets eux-mêmes : mélanges, contours, ombres, extrusions, enveloppes, transparence, lentilles, et plus encore. La plupart des effets restent réglables tant que vous ne les séparez pas ou ne les convertissez pas. Ce chapitre décrit tous les effets, le SuperClip, les symboles et les clones, ainsi que les codes QR.

## Vue d'ensemble

Vous accédez aux effets par le menu **Effets** et par le menu volant des outils interactifs de la boîte à outils (voir [Outils](03-werkzeuge.md#tool-effects)). La barre de propriétés affiche les réglages de chaque effet.

| Effet | Menu / outil | Raccourci |
|---|---|---|
| Mélange | **Effets > Mélange** | |
| Mélange le long d'un tracé | **Effets > Mélange le long d’un tracé …** | |
| Contour | **Effets > Contour** | `Ctrl+F9` |
| Enveloppe | **Effets > Enveloppe** | `Ctrl+F7` |
| Extrusion | **Effets > Extrusion** | |
| Distorsion | **Effets > Distorsion** | |
| Biseau | **Effets > Biseau …** | |
| Lentille | **Effets > Lentille …** | `Alt+F3` |
| Perspective | **Effets > Ajouter une perspective** | |
| Transparence | **Effets > Transparence …** | |
| Flou | **Effets > Flou …** | |
| Ombre portée, ombre intérieure | Outil **Ombre portée** | |
| Ombre bloc | Outil **Ombre bloc** | |

Pour tous les effets :

- **Effets > Supprimer l'effet** retire les effets des objets sélectionnés.
- **Effets > Copier l'effet > Effets de …** et **Effets > Cloner l'effet > Effets de …** : sélectionnez les objets cibles, choisissez la commande, puis cliquez sur l'objet dont vous voulez appliquer les effets.
- **Effets > Cloner l'effet > Lié à …** applique les effets de la même manière, mais les garde liés : si vous modifiez plus tard les effets de la source, les effets des cibles changent aussi. **Délier** met fin à ce lien ; les effets restent tels quels.
- **Disposition > Séparer** (`Ctrl+K`) sépare les mélanges, contours, extrusions et ombres bloc en objets individuels ordinaires.

## Mélange

Un mélange crée une série d'étapes intermédiaires entre deux objets, qui transforment progressivement la forme et la couleur de l'un en l'autre.

1. Dessinez deux objets, par exemple deux étoiles de couleurs différentes.
2. Choisissez **Effets > Mélange** (ou l'outil **Mélange**).
3. Faites glisser du premier objet vers le second.

Lorsque le mélange est sélectionné, la barre de propriétés affiche :

| Champ | Effet |
|---|---|
| **Étapes du mélange** | nombre d'étapes intermédiaires (1 à 999, 20 par défaut) |
| **Direction du mélange (rotation)** | fait pivoter en plus les étapes intermédiaires, en degrés |
| **Nouveau tracé : attacher le mélange à un tracé** | voir ci-dessous |
| **Inverser l’ordre (fin en dessous)** | place l'objet de fin à l'arrière |

Si vous modifiez ensuite l'un des deux objets d'extrémité (forme, couleur, position), le mélange suit.

<!-- Image: blend between two stars -->

### Mélange le long d'un tracé

1. Sélectionnez le mélange et un tracé (par exemple une courbe ou un cercle), puis choisissez **Effets > Mélange le long d’un tracé …**.
2. Si seul le mélange est sélectionné, cliquez sur le tracé après avoir choisi la commande.

Lorsque le mélange est attaché à un tracé, la barre de propriétés propose en plus :

- **Détacher du tracé**
- **Mélange sur tout le tracé** : répartit les étapes sur toute la longueur du tracé.
- **Faire pivoter tous les objets (selon le tracé)** : oriente chaque étape selon la direction du tracé.

[Vidéo : un ressort à partir de deux cercles : mélange le long d'un tracé](https://www.youtube.com/watch?v=AO6bjf3GnCc)

## Contour

L'effet Contour crée des copies du contour décalées régulièrement vers l'intérieur ou vers l'extérieur, comme les courbes de niveau d'une carte.

1. Choisissez **Effets > Contour** (`Ctrl+F9`).
2. Faites glisser sur l'objet : en vous éloignant du centre pour l'extérieur, vers le centre pour l'intérieur. La longueur du glissement détermine le décalage.

Réglages dans la barre de propriétés :

| Champ | Effet |
|---|---|
| **Vers le centre**, **Contour intérieur**, **Contour extérieur** | direction ; **Vers le centre** remplit l'objet jusqu'au centre |
| **Étapes du contour** | nombre de lignes |
| **Décalage du contour** | distance entre les lignes |
| **Couleur de remplissage**, **Couleur de contour** | couleur de la dernière étape ; les étapes intermédiaires passent de la couleur de l'objet à celle-ci |
| **Supprimer le contour** | retire l'effet |

[Vidéo : créer un flyer scolaire : dégradé radial, mélange, souder, SuperClip, contour](https://www.youtube.com/watch?v=iQoI5JG7NBE)

## Distorsion

L'outil **Distorsion** (**Effets > Distorsion**) déforme le contour d'un objet. Faites glisser en vous éloignant de l'objet ; la longueur du glissement détermine l'intensité. L'objet devient alors une courbe.

Choisissez le type dans la barre de propriétés :

- **Pousser et tirer** : tire les bords vers l'extérieur ou vers l'intérieur (formes de fleur ou d'étoile).
- **Zigzag** : ajoute des zigzags au contour. **Fréquence du zigzag** en fixe le nombre. En complément : **Aléatoire** (l'amplitude varie), **Lisse** (des vagues au lieu de zigzags) et **Local** (l'amplitude diminue du centre vers l'extérieur).
- **Tourbillon** : enroule le contour en spirale autour du centre.

## Ombre portée et ombre intérieure

L'outil **Ombre portée** (dans le menu volant des outils interactifs) place une ombre douce sous l'objet ou à l'intérieur de l'objet.

1. Choisissez l'outil et faites glisser sur l'objet.
   - Glisser depuis le centre : une ombre plate, décalée dans la direction du glissement.
   - Glisser depuis le bord inférieur ou supérieur : une ombre en perspective, qui semble projetée sur le sol.
2. Faites glisser la poignée de fin pour modifier l'ombre. Le petit curseur sur la ligne règle l'opacité.

Réglages dans la barre de propriétés :

| Champ | Effet |
|---|---|
| **Préréglages** | ombres toutes prêtes, par exemple **Plat en bas à droite**, **Lueur (centre)**, **Perspective en haut** ; pour les ombres intérieures **Bord intérieur**, **Lueur interne**, **Intérieur en haut à gauche**, etc. |
| **Type d'ombre** | **Ombre portée** (sous l'objet) ou **Ombre intérieure** (à l'intérieur de l'objet, le long des bords intérieurs) |
| **Angle de l'ombre**, **Étirement de l'ombre** | inclinaison et longueur d'une ombre en perspective |
| **Décalage horizontal de l'ombre** / **Vertical** | décalage d'une ombre plate |
| **Opacité de l'ombre** | degré d'opacité de l'ombre |
| **Adoucissement de l'ombre** | douceur avec laquelle le bord s'estompe |
| **Fondu de l'ombre** | une ombre en perspective s'éclaircit vers son extrémité |
| **Couleur de l'ombre** | couleur de l'ombre |
| **Mode de fusion de l'ombre** | les nouvelles ombres se multiplient avec l'arrière-plan |
| **Supprimer l'ombre** | retire l'ombre |

<!-- Image: lettering with a perspective shadow and a circle with an inner shadow -->

[Vidéo : lettrage avec motif floral et ombre intérieure : SuperClip dans le texte](https://www.youtube.com/watch?v=WC3aLc3fIvE)

## Ombre bloc

L'outil **Ombre bloc** crée une ombre vectorielle pleine sans bord adouci, comme un bloc poussé en profondeur.

1. Choisissez l'outil et faites glisser depuis l'objet dans la direction souhaitée. Avec `Ctrl`, la direction s'aligne par pas de 15°.
2. Faites glisser la poignée de fin pour modifier la direction et la profondeur.

Dans la barre de propriétés : **Profondeur de l'ombre bloc**, **Direction de l'ombre bloc**, **Couleur de l'ombre bloc**, **Agrandir l'ombre bloc**, **Simplifier : omettre la partie sous l'objet**, **Supprimer les trous**, **Inclure le contour de l'objet**, **Séparer l'ombre bloc (Ctrl+K)** et **Supprimer l'ombre bloc**.

## Enveloppe

Une enveloppe place un cadre déformable autour de l'objet ; l'objet s'adapte à la forme du cadre. Le texte reste modifiable en tant que texte.

1. Sélectionnez l'objet et choisissez **Effets > Enveloppe** (`Ctrl+F7`). Le menu fixe **Enveloppe** s'ouvre.
2. Cliquez sur **Nouvelle enveloppe** : une enveloppe rectangulaire apparaît autour de l'objet.
3. Faites glisser les poignées de l'enveloppe pour la déformer.

Dans le menu fixe et dans la barre de propriétés :

- **Choisir un modèle :** formes toutes prêtes comme **Arc vers le haut**, **Arc vers le bas**, **Renflement**, **Taille**, **Drapeau**, **Perspective**, **Cercle**, **Losange**, **Coussin**, **Tonneau**, **Écusson**, **Cœur** ou **Vague**.
- **Enveloppe à partir de l'objet …** : utilise la forme d'un autre objet comme enveloppe ; cliquez ensuite sur cet objet.
- Modes pour faire glisser les poignées : **Mode Ligne droite**, **Mode Arc simple**, **Mode Arc double**, **Mode Sans contrainte**.
- **Mappage :** manière dont l'objet est projeté dans l'enveloppe : **Libre**, **Horizontal**, **Original**, **Mastic** ou **Vertical**.
- **Ajouter par-dessus l'enveloppe existante** : une nouvelle enveloppe agit en plus de l'enveloppe existante.
- **Supprimer l'enveloppe**, **Appliquer**.

Les mêmes réglages sont disponibles avec l'outil **Enveloppe** dans le menu volant des outils interactifs.

<!-- Image: lettering in the "Arc Up" envelope with handles -->

[Vidéo : courber un texte en forme : enveloppe à partir d'un objet, dégradé doré et double contour](https://www.youtube.com/watch?v=mULVFW4GiXg)

## Extrusion

Une extrusion prolonge l'objet en profondeur pour qu'il paraisse en trois dimensions.

1. Choisissez **Effets > Extrusion** (ou l'outil **Extruder**).
2. Faites glisser en vous éloignant de l'objet. Les faces latérales s'étendent jusqu'au pointeur de la souris.
3. Faites ensuite glisser la poignée du point de fuite pour modifier la direction et la profondeur.

Réglages dans la barre de propriétés :

| Champ | Effet |
|---|---|
| **Type d'extrusion** | **Petit arrière (point de fuite)** : l'arrière devient plus petit ; **Arrière parallèle** : l'arrière garde la même taille |
| **Profondeur d'extrusion** | profondeur des faces latérales |
| **Couleur d'extrusion** | couleur des faces latérales |
| **Éclairage (ombrage des côtés)** | ombre les faces latérales plus clair ou plus foncé selon leur orientation |
| **Supprimer l'extrusion** | retire l'effet |

### Faire pivoter l'extrusion dans l'espace

Sous **Faire pivoter l'extrusion**, vous trouvez une sphère : faites-la glisser pour faire pivoter librement l'extrusion dans l'espace ; avec `Shift`, elle pivote autour de l'axe de vision. Saisissez des valeurs exactes dans les champs :

- **X :** rotation autour de l'axe horizontal (bascule)
- **Y :** rotation autour de l'axe vertical (panoramique)
- **Z :** rotation dans le plan

**Réinitialiser la rotation** remet tous les angles à 0.

<!-- Image: extruded letter rotated in space, with the rotation sphere in the property bar -->

## Perspective

**Effets > Ajouter une perspective** place un quadrilatère avec quatre poignées d'angle sur l'objet sélectionné. Faites glisser les angles pour déformer l'objet en perspective, par exemple pour qu'il semble posé sur une surface inclinée. L'objet est alors converti en courbes. `Esc` quitte l'outil.

[Vidéo : lettrage 3D rainuré fait de lignes : perspective, distorsion, mélange](https://www.youtube.com/watch?v=pBJzuD48PWU)

## Transparence

**Effets > Transparence …** sélectionne l'outil **Transparence**. Faites glisser sur l'objet pour créer un dégradé de transparence. Choisissez le type dans la barre de propriétés :

- **Aucune**, **Uniforme**, **Linéaire**, **Radial**, **Conique** ou **Motif**
- **Début :** et **Fin :** transparence au début et à la fin du dégradé (pour **Uniforme**, seulement **Début :**)
- **Mode de fusion** : voir ci-dessous
- pour **Motif** : **Choisir le motif de transparence …**

Lorsque vous cliquez sur un nœud du dégradé, une petite fenêtre à côté affiche la transparence de ce nœud.

Vous pouvez aussi définir une transparence simple et uniforme dans le menu fixe [Propriétés de l'objet](05-fuellung-kontur.md#docker-properties).

## Flou

**Effets > Flou …** sélectionne l'outil **Flou**. Il fonctionne comme l'outil Transparence : de manière uniforme ou sous forme de dégradé tracé sur l'objet. Le flou agit sur n'importe quel objet, y compris les groupes, le texte et les images ; les tracés restent nets et modifiables.

## Modes de fusion

Le mode de fusion détermine comment un objet se combine avec tout ce qui se trouve en dessous. Vous le réglez dans la barre de propriétés de l'outil Transparence ou dans le menu fixe **Propriétés de l'objet** sous **Mode de fusion :**.

Les choix comprennent notamment **Normal**, **Produit**, **Écran**, **Superposition**, **Lumière tamisée**, **Lumière crue**, **Densité couleur −**, **Densité couleur +**, **Ajouter**, **Soustraire**, **Différence**, **Exclusion**, **Si plus clair**, **Si plus foncé**, **Teinte**, **Saturation**, **Couleur**, **Luminosité** et **Inverser**.

> **Astuce :** **Produit** teinte une photo sans éclaircir les zones sombres, par exemple avec un rectangle rouge sur une image en noir et blanc.

[Vidéo : photo avec cadre effiloché et teinte rouge : effet de cadre et produit](https://www.youtube.com/watch?v=ErBpKuSLqDo)

## Lentille {#docker-lens}

Une lentille modifie l'apparence de tout ce qui se trouve en dessous : l'objet lentille agit comme un filtre ou une loupe.

1. Dessinez une forme sur les objets, par exemple un cercle, et sélectionnez-la.
2. Choisissez **Effets > Lentille …** (`Alt+F3`). Le menu fixe **Lentille** s'ouvre.
3. Sous **Type :**, choisissez la lentille, réglez les valeurs et cliquez sur **Appliquer**.

| Type | Effet |
|---|---|
| **Éclaircir** | éclaircit (ou assombrit) |
| **Ajout de couleur** | ajoute une couleur |
| **Limite de couleur** | ne laisse passer qu'une seule couleur |
| **Palette de couleurs personnalisée** | fait correspondre la luminosité à une plage entre deux couleurs (**De :** / **À :**) |
| **Fish-eye** | bombe l'image sous la lentille (**Taux :**) |
| **Carte thermique** | fausses couleurs comme une caméra thermique (**Rotation de la palette :**) |
| **Inverser** | inverse les couleurs |
| **Agrandir** | loupe (**Facteur :**) |
| **Niveaux de gris teintés** | niveaux de gris dans une couleur |
| **Transparence** | rend la lentille translucide |
| **Filaire** | affiche les objets sous-jacents uniquement sous forme de contours, dans leur propre couleur de contour et de remplissage |
| **Effet bitmap** | applique un effet bitmap (**Effet :**) à la zone sous la lentille |

Autres réglages :

- **Figé** : ce que la lentille affiche actuellement devient des objets distincts que vous pouvez déplacer.
- **Point de vue** : la lentille montre ce qui se trouve autour de ce point (**X :**, **Y :**) au lieu de ce qui se trouve directement en dessous.

<!-- Image: circle as a magnifying glass over a map, Lens docker -->

## Biseau

**Effets > Biseau …** donne à la zone sélectionnée un bord éclairé en trois dimensions.

| Champ | Effet |
|---|---|
| **Style :** | **Aucun**, **Bord adouci** ou **Relief** |
| **Décalage :** | **Jusqu'au centre** ou une **Distance :** fixe en mm depuis le bord |
| **Intensité :** | force de la lumière et de l'ombre |
| **Direction de la lumière :** | direction d'où vient la lumière (0 à 360°) |
| **Hauteur de la lumière :** | hauteur de la lumière (1 à 89°) |

## SuperClip

Avec le SuperClip, vous placez des photos, des motifs ou des graphiques dans un cadre : dans une forme, un cercle ou même dans un texte. Seul ce qui se trouve à l'intérieur du cadre est visible ; le contenu reste déplaçable et remplaçable.

**Placer un contenu dans un cadre :**

1. Sélectionnez le contenu, par exemple une photo.
2. Choisissez **Effets > SuperClip > Placer dans un cadre …**.
3. Cliquez sur le cadre.

Plus rapide par glisser-déposer : faites glisser le contenu sur le cadre avec l'outil Sélecteur et appuyez sur `W` avant de relâcher : le contenu entre dans le cadre (en plus du contenu existant). Avec `R` au lieu de `W`, il remplace le contenu existant.

**Autres commandes du menu Effets > SuperClip :**

| Commande | Effet |
|---|---|
| **Extraire le contenu** | ressort le contenu du cadre |
| **Modifier le SuperClip** | sélectionne le contenu pour que vous puissiez le déplacer, le mettre à l'échelle ou le modifier |
| **Terminer la modification** | revient au cadre |
| **Créer un cadre SuperClip vide** | transforme l'objet sélectionné en un cadre vide pour un contenu ajouté plus tard |
| **Verrouiller le contenu dans le SuperClip** | le contenu se déplace avec le cadre |
| **Afficher l’extérieur (découper la forme)** | n'affiche le contenu qu'à l'extérieur du cadre : la forme du cadre devient un trou |
| **Masquer le cadre (masque seulement)** | le cadre lui-même n'est pas affiché et agit seulement comme masque |
| **Centrer le contenu**, **Ajuster le contenu proportionnellement**, **Remplir le cadre proportionnellement**, **Étirer le contenu à la taille du cadre** | ajuste le contenu au cadre |

Lorsqu'un SuperClip est sélectionné, une petite barre apparaît au-dessus du dessin avec **Modifier le SuperClip**, **Sélectionner le contenu du SuperClip**, **Extraire le contenu**, **Verrouiller le contenu (se déplace avec le cadre)** et **Ajuster le contenu**. Pendant la modification, terminez avec **Terminé** ou `Esc`.

### Images comme masques

Une image peut aussi servir de cadre. Si elle est détourée (voir [Assistant de détourage](08-bitmaps.md)), ce n'est pas le rectangle
de l'image qui découpe, mais le sujet : là où l'image est opaque, le contenu apparaît ; là où elle est transparente, il
n'apparaît pas. Vous pouvez ainsi remplir la silhouette d'une personne avec un motif ou une deuxième photo, par exemple.

**Afficher l’extérieur (découper la forme)** inverse cela : le contenu reçoit un trou en forme du sujet, comme un lettrage
dont la silhouette est découpée. **Masquer le cadre** n'affiche plus l'image elle-même ; elle agit alors seulement comme masque. Vous pouvez
aussi activer ces deux options dans la barre du SuperClip. Tout reste non destructif : **Extraire le contenu** restitue les
originaux.

Le moyen le plus rapide passe par les commandes de façonnage (chapitre [Objets](04-objekte.md)) : **Découper** avec une image détourée comme outil
découpe son sujet dans la cible, **Intersection** ne garde que la partie de la cible située dans le sujet. Cela
fonctionne aussi dans l'autre sens : une photo peut être découpée avec une forme vectorielle sans être transformée en courbe.

<!-- Image: photo inside lettering as a SuperClip, with the SuperClip bar -->

[Vidéo : créer un flyer immobilier complet : cadres photo, SuperClip et typographie](https://www.youtube.com/watch?v=2BEWZDCxU9A)

## Ajustements {#docker-adjustments}

Le menu fixe **Ajustements** (**Fenêtre > Menus fixes > Ajustements**) corrige les images directement avec des curseurs, sans boîte de dialogue. Il agit sur l'objet sélectionné : les images comme les objets vectoriels, le texte et les groupes. Les ajustements sont ajoutés à la pile d'effets sous forme d'effets dynamiques : l'objet lui-même reste inchangé et les valeurs peuvent être modifiées à tout moment.

| Section | Curseurs |
|---|---|
| **Balance des blancs** | Température (plus froid–plus chaud), Teinte (vert–magenta) |
| **Lumière** | Luminosité, Contraste, Tons clairs, Ombres, Tons moyens |
| **Couleur** | Teinte, Saturation, Luminosité |
| **Balance des couleurs** | Cyan–Rouge, Magenta–Vert, Jaune–Bleu |

- Cliquez sur un titre pour déplier ou replier une section.
- La **case à cocher** à droite désactive puis réactive une section, pratique pour comparer avec l'original.
- La flèche de **réinitialisation** remet une section à zéro, **Tout réinitialiser** en bas réinitialise tout.
- **Préréglages** en haut règle plusieurs curseurs à la fois (par exemple *Plus chaud*, *Éclaircir les ombres*, *Couleurs vives*, *Noir et blanc*). Avec **+**, vous enregistrez les réglages actuels comme préréglage personnel.
- **Appliquer** convertit l'objet avec tous ses effets en image ; ensuite, les ajustements ne peuvent plus être modifiés.

Relâcher un curseur crée une étape d'annulation. Les sections apparaissent aussi dans le menu fixe **Effets**, où vous pouvez modifier leur ordre.

## Effets bitmap sur les objets vectoriels {#docker-effects}

Les filtres du menu **Bitmaps** (flou, effets artistiques, cadres, etc.) agissent aussi sur les objets vectoriels et le texte. Ils n'y modifient pas les objets, mais sont attachés comme **effet dynamique** : l'objet reste modifiable et l'effet est recalculé à chaque modification. Sur une image, en revanche, les filtres modifient les pixels. Le chapitre [Bitmaps](08-bitmaps.md#dlg-bitmap-effects) décrit chacun des filtres.

Le menu fixe **Effets** (**Fenêtre > Menus fixes > Effets**) liste les effets dynamiques de l'objet sélectionné, de haut en bas, dans l'ordre dans lequel ils sont appliqués.

| Élément | Effet |
|---|---|
| Coche (œil) | activer ou désactiver l'effet |
| Double-clic sur un effet, **Modifier …** | ouvrir les réglages de l'effet |
| **Monter (appliquer plus tôt)** / **Descendre (appliquer plus tard)** | modifier l'ordre |
| **Supprimer l'effet** | retirer l'effet |
| **Appliquer les effets** | convertit l'objet avec ses effets en bitmap |

<!-- Image: Effects docker with two live effects on a text -->

[Vidéo : les effets bitmap en un coup d'œil : 8 effets sur une photo](https://www.youtube.com/watch?v=zhL5F3JGeNI)

## Effets de tracé {#docker-path-effects}

Les effets de tracé modifient la forme d'un objet sans la détruire : vous continuez à modifier la forme d'origine (par exemple avec l'outil Forme), tandis que le résultat est dessiné et exporté. Le menu fixe **Effets de tracé** (**Fenêtre > Menus fixes > Effets de tracé**) liste les effets de l'objet sélectionné ; ils s'appliquent dans l'ordre.

| Effet | Effet sur la forme |
|---|---|
| **Rendre rugueux** | déplace la ligne au hasard perpendiculairement à sa direction : **Espacement :** entre les points, **Intensité :** du déplacement, **Aléa :** pour un autre motif, **Lisse** pour des transitions arrondies au lieu de dentelées |
| **Arrondir les angles** | arrondit tous les angles vifs avec le **Rayon :** |
| **Courber** | courbe la forme le long d'un arc ; **Courbure :** en % d'un demi-cercle, une valeur négative courbe vers le bas |
| **Motif le long du tracé** | répète une forme le long de la ligne (**Répéter**) ou l'étire une seule fois sur toute la longueur ; **Espacement :** entre les répétitions, **Largeur :** perpendiculairement à la ligne |
| **Symétrie miroir** | ajoute l'image miroir par rapport à un axe passant par **Centre X :** / **Centre Y :** selon l'angle **Axe :** |
| **Symétrie de rotation** | ajoute **Nombre :** copies pivotées autour du centre |

Choisissez l'effet dans la liste en haut et cliquez sur **Ajouter**. Pour **Motif le long du tracé**, sélectionnez ensemble la ligne et la forme du motif ; l'objet sélectionné le plus haut devient le motif. La case à cocher devant un effet l'active ou le désactive, **Monter** / **Descendre** modifient l'ordre et **Retirer** le supprime. **Disposition > Convertir en courbes** transforme le résultat en courbe fixe.

### Dessin symétrique

Avec **Dessiner les nouvelles formes en symétrie**, toutes les courbes, tous les rectangles, ellipses et polygones nouvellement dessinés reçoivent automatiquement un effet de symétrie : **Miroir** par rapport à un axe (angle **Axe :**) ou **Rotation** avec **Nombre :** copies. Définissez le centre avec **Centre de la page**, **Centre de la sélection** ou par des valeurs numériques. Tant que le mode est actif, la zone de dessin affiche l'axe ou les rayons sous forme de ligne pointillée orange.

### Dessin en perspective

Dans la zone **Dessin en perspective**, activez **Dessiner les nouvelles formes sur le plan** et choisissez le **Plan :** **Sol**, **Mur gauche**, **Mur droit** ou **De la sélection**. Pour ce dernier, sélectionnez d'abord un quadrilatère, par exemple une courbe à quatre nœuds, et cliquez sur **Reprendre le quadrilatère sélectionné**. Le plan apparaît sous forme de grille bleue.

Tout ce que vous dessinez maintenant avec les outils Rectangle, Ellipse, Polygone ou courbe se trouve sur le plan : un rectangle devient un trapèze dans la grille, un cercle une ellipse en perspective. Les angles que vous faites glisser restent là où vous les avez placés. Les formes conservent l'effet de tracé **Perspective** et restent modifiables à plat ; combinées au dessin symétrique, les copies sont créées sur le plan.

## Symboles et clones {#docker-symbols}

Les symboles et les clones sont des références à un original : lorsque vous modifiez l'original, toutes les références changent avec lui. Cela vous fait gagner du temps avec les logos, les icônes ou les éléments décoratifs qui apparaissent plusieurs fois.

### Clones

1. Sélectionnez un objet.
2. Choisissez **Édition > Cloner**.

Vous pouvez déplacer, mettre à l'échelle et faire pivoter le clone. Il reprend la forme, la couleur et les effets de l'original.

### Clones en mosaïque {#dlg-tiled-clones}

**Édition > Clones en mosaïque …** crée un motif de lignes et de colonnes à partir d'un objet sélectionné. L'aperçu montre immédiatement le résultat.

| Réglage | Effet |
|---|---|
| **Lignes :** / **Colonnes :** | taille de la grille ; l'original forme la tuile en haut à gauche |
| **Symétrie :** | **Décaler**, **Refléter les colonnes**, **Refléter colonnes et lignes**, **Pivoter de 180° en alternance** ou **Pivoter de 90° (rosace à 4)** |
| **Écart horizontal :** / **Écart vertical :** | écart entre les tuiles en % de la taille de l'objet (négatif : chevauchement) |
| **Décalage par ligne :** | décale chaque ligne de % de la largeur, par exemple 50 % pour un motif de briques |
| **Rotation :** / **Échelle :** | rotation en degrés et changement de taille en %, qui augmentent d'une colonne à l'autre (champ de gauche) ou d'une ligne à l'autre (champ de droite) |
| **Clones liés (suivent l’original)** | les tuiles sont des clones : modifiez l'original et tout le motif change. Sans cette option, des copies indépendantes sont créées |
| **Teinte (copies seulement) :** | pour les copies, fait tourner la teinte du remplissage et du contour de l'angle indiqué par colonne ou par ligne |

Les tuiles sont placées dans un groupe « Clones en mosaïque » à côté de l'original.

### Symboles

1. Sélectionnez un ou plusieurs objets.
2. Choisissez **Édition > Symbole > Nouveau symbole …** et saisissez un nom.

Les objets deviennent la définition du symbole ; une instance du symbole prend leur place.

Le menu fixe **Gestionnaire de symboles** (**Édition > Symbole > Gestionnaire de symboles**, `Ctrl+F3`) liste tous les symboles du document avec le nombre de leurs instances :

- **Insérer** (ou double-clic) : place une instance au centre de la page active.
- **Renommer …** : donne un nouveau nom au symbole.
- **Supprimer** : retire le symbole. Ce n'est possible que lorsqu'aucune instance n'est utilisée.

### Retour à des objets ordinaires

**Édition > Symbole > Reconvertir en objets** transforme les clones ou les instances de symbole sélectionnés en objets indépendants qui ne suivent plus l'original.

## Code QR {#dlg-qrcode}

**Édition > Insérer un code QR …** crée un code QR sous forme d'objet vectoriel. Il reste modifiable : lorsqu'un code QR est sélectionné, **Modifier le code QR …** dans la barre de propriétés ouvre la même boîte de dialogue.

1. Sous **Contenu :**, choisissez le type : **Texte**, **Site web**, **E-mail**, **Téléphone**, **SMS**, **Wi-Fi** ou **Carte de visite**.
2. Remplissez les champs, par exemple l'adresse web ou, pour le Wi-Fi, **Nom du réseau :**, **Mot de passe :** et **Chiffrement :**.
3. Réglez l'apparence sous **Apparence** et cliquez sur **OK**.

| Réglage | Effet |
|---|---|
| **Correction d’erreurs :** | **L – 7 %**, **M – 15 %**, **Q – 25 %** ou **H – 30 %**. Une correction d'erreurs plus élevée reste lisible même si le code est sale ou porte un logo au centre, mais nécessite plus de modules |
| **Modules :** | **Carrés** ou **Points** |
| **Zone de silence :** | marge vide autour du code, en modules ; la norme en exige 4 |
| **Couleur :** | couleur des modules |
| **Arrière-plan :** | case à cocher et couleur pour un arrière-plan |
| **Taille :** | longueur du côté en mm (uniquement lors de l'insertion) |

Sous l'aperçu, la boîte de dialogue affiche la version, le nombre de modules et la quantité de données. Si les modules deviennent trop petits pour l'impression, elle vous avertit.

> **Astuce :** Testez toujours un code QR avec un téléphone mobile avant l'impression.

[Vidéo : flyer d'entreprise avec photomosaïque et code QR : rectangles pivotés, SuperClip, mode de fusion](https://www.youtube.com/watch?v=VYYiiuXrGNw)

## Code-barres {#barcode}

**Édition > Insérer un code-barres** place un code-barres au centre de la page. Il reste un objet modifiable : dans la barre de propriétés, choisissez le type (**EAN-13**, **EAN-8**, **UPC-A**, **Code 128** ou **ITF (2 parmi 5 entrelacé)**), saisissez le contenu et activez ou désactivez le texte lisible sous les barres.

- Pour EAN et UPC, le numéro sans chiffre de contrôle suffit ; TANGENTA l'ajoute. Un chiffre de contrôle erroné est signalé, et le code est alors affiché sous forme de cadre vide.
- Code 128 accepte les lettres, les chiffres et la ponctuation (sans trémas) ; un contenu uniquement numérique de longueur paire est codé de manière particulièrement compacte.
- Les barres utilisent la couleur de remplissage de l'objet. La mise à l'échelle modifie la largeur et la hauteur des modules ; pour l'impression, la largeur de module EAN ne devrait pas descendre sous 0.26 mm (taille par défaut 0.33 mm).

## Photomosaïque et pointillisme

**Effets > Photomosaïque …** reconstruit une image sélectionnée à partir des images d'un dossier, et **Effets > Pointillisme …** la reconstruit sous forme de grille vectorielle de cercles, de carrés ou d'une deuxième forme sélectionnée. Les effets sous **Effets > Ajuster** et **Effets > Correction** agissent sur les images. Le chapitre [Bitmaps](08-bitmaps.md) décrit les deux.
