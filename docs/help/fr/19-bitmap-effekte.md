# Effets bitmap en détail

Ce chapitre décrit chaque boîte de dialogue d'effet des menus **Bitmaps** et **Effets** avec tous ses champs, leurs plages, leurs valeurs par défaut et leurs effets. Vous trouverez une vue d'ensemble des groupes sous [Effets bitmap](08-bitmaps.md#dlg-bitmap-effects).

## Fonctionnement des boîtes de dialogue

Toutes les boîtes de dialogue d'effet sont construites de la même manière (voir aussi [Boîtes de dialogue avec aperçu](08-bitmaps.md)) :

- L'aperçu se trouve à gauche, les champs à droite avec, en dessous, un histogramme du résultat. Sous l'aperçu, vous basculez entre **Résultat seul** et **Avant/après**. En mode Avant/après, la partie gauche montre l'original ; vous pouvez faire glisser la ligne de séparation ou la déplacer d'un clic dans l'image. **−**, **+** et **Image entière** zooment, tout comme la molette de la souris ; une fois l'image agrandie, vous déplacez la portion visible en la faisant glisser, et un double-clic affiche à nouveau l'image entière.
- Le curseur et le champ numérique vont ensemble : faites glisser le curseur ou saisissez la valeur. Les champs dont le nom contient « (1/0) » sont des interrupteurs : 1 = activé, 0 = désactivé. Les boîtes de dialogue comportant de nombreux curseurs les présentent dans une zone défilante.
- Un clic sur un champ de couleur ouvre la [boîte de dialogue des couleurs](05-fuellung-kontur.md#dlg-color).
- **Réinitialiser** rétablit les valeurs par défaut indiquées dans les tableaux ci-dessous. Seules les boîtes de dialogue **Cylindre** et **Page enroulée** n'ont pas ce bouton.
- **OK** applique l'effet, **Annuler** l'abandonne.
- **Appliqué à une image**, l'effet modifie les pixels en pleine résolution. Cela constitue une seule étape d'annulation (`Ctrl+Z`). Les effets gourmands sont calculés en arrière-plan ; si cela dure plus longtemps, une fenêtre de progression apparaît avec **Annuler**.
- **Appliqué à un objet vectoriel, à un texte ou à un groupe**, l'effet est attaché comme effet dynamique ; l'objet reste modifiable. Dans le menu fixe **Effets**, vous le rouvrez par un double-clic, le désactivez, modifiez l'ordre ou le supprimez (voir [Effets](07-effekte.md#docker-effects)).
- **Valeurs en pixels** (signalées dans les tableaux par « pixels » dans la plage) : sur une image, elles désignent les pixels de cette image. Pour les effets dynamiques, elles se rapportent à 300 dpi, soit environ 12 pixels par millimètre. Si TANGENTA pixellise plus finement ou plus grossièrement selon le zoom ou la sortie, il convertit ces valeurs en conséquence afin que l'effet garde la même taille.
- Les effets aléatoires (par exemple Ajouter du bruit, Diffusion, Vent, Mosaïque de carreaux, Cristalliser) produisent toujours le même motif avec les mêmes valeurs.
- Sous **Outils > Options > Global > Effets bitmap**, vous définissez avec quel aperçu les boîtes de dialogue s'ouvrent (**Mode d'aperçu à l'ouverture**) et si elles affichent les dernières valeurs utilisées.

## Mode {#fx-group-mode}

Sous **Bitmaps > Mode**, vous convertissez les couleurs d'une image. **Niveaux de gris (8 bits)** et **Niveaux de gris (16 bits)** agissent sans boîte de dialogue : chaque pixel devient gris selon sa luminosité, arrondi à 256 niveaux en 8 bits.

### Noir et blanc {#fx-mode-bw}

**Bitmaps > Mode > Noir et blanc (1 bit) …**

Transforme l'image en noir et blanc purs. Les zones transparentes restent transparentes.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Seuil :** | 0 à 255 (128) | Les pixels dont la luminosité atteint cette valeur deviennent blancs, tous les autres noirs. Plus élevé = plus de noir. |

Si de fines lignes sombres disparaissent, augmentez le seuil ; si l'image devient trop sombre, abaissez-le.

### Bichromie {#fx-mode-duotone}

**Bitmaps > Mode > Bichromie (8 bits) …** et **Bitmaps > Mode > Bichromie (16 bits) …**

Convertit l'image, selon sa luminosité, en deux encres d'impression sur papier blanc ; les couleurs se superposent comme à l'impression. La couleur 1 porte les ombres, la couleur 2 les tons moyens. Les deux entrées de menu ouvrent la même boîte de dialogue : en 8 bits, le résultat est arrondi à 256 niveaux par couche ; en 16 bits, il conserve toute la profondeur.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Couleur 1 (ombres) :** | champ de couleur (#000000, noir) | couleur des tons sombres |
| **Couleur 2 :** | champ de couleur (#965f28, un brun) | couleur des tons moyens |
| **Pondération couleur 2 :** | 0 à 100 (50) | Plus élevé = la couleur 2 devient plus intense et s'étend davantage vers les tons clairs, la couleur 1 se retire dans les tons les plus sombres. Plus bas = davantage de couleur 1. |

## Ajuster et correction {#fx-group-adjust}

**Effets > Ajuster** et **Effets > Correction** contiennent des corrections de couleur et de tonalité. Un bref aperçu se trouve sous [Autres corrections de couleur](08-bitmaps.md#dlg-color-corrections). Agissent sans boîte de dialogue :

- **Amélioration du contraste** : étire les luminosités de toutes les couches ensemble sur toute la plage ; les couleurs sont conservées.
- **Désaturer** : convertit l'image en niveaux de gris.
- **Inverser** (sous **Effets > Correction**) : crée un négatif.

La section [Courbe de tonalité](08-bitmaps.md#dlg-tone-curve) décrit **Courbe de tonalité …**.

### Égalisation locale {#fx-adjust-localequalize}

**Effets > Ajuster > Égalisation locale …**

Égalise la luminosité par zones : TANGENTA divise l'image en fenêtres de la taille réglée, redistribue les luminosités dans chaque fenêtre et passe en douceur d'une fenêtre à l'autre. Les parties ternes de l'image gagnent ainsi en contraste. L'amplification est limitée afin que le bruit ne ressorte pas. Les couleurs deviennent seulement plus claires ou plus sombres ; les pixels transparents ne sont pas touchés.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Largeur (pixels) :** | 4 à 2000 pixels (100) | largeur d'une fenêtre |
| **Hauteur (pixels) :** | 4 à 2000 pixels (100) | hauteur d'une fenêtre |

De petites fenêtres agissent très localement ; une fenêtre aussi grande que l'image égalise toute l'image d'un seul tenant.

### Équilibrage échantillon/cible {#fx-adjust-sampletarget}

**Effets > Ajuster > Équilibrage échantillon/cible …**

Corrige les dominantes de couleur et les valeurs tonales à l'aide de trois paires de couleurs : pour les ombres, les tons moyens et les tons clairs, vous prélevez chaque fois un **Échantillon** dans l'image et définissez la couleur qu'il doit avoir dans le résultat (**Cible**). TANGENTA trace, pour chaque couche de couleur, une courbe passant par les trois paires. Pour chaque couche, ce qui est plus sombre que l'échantillon des ombres prend la valeur de la cible des ombres, et ce qui est plus clair que l'échantillon des tons clairs prend la valeur de la cible des tons clairs.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Ombres :** Échantillon, Cible | champs de couleur (#000000 et #000000) | Échantillon : couleur d'un endroit sombre de l'image ; Cible : la couleur qu'il doit prendre |
| **Tons moyens :** Échantillon, Cible | champs de couleur (#808080 et #808080) | idem pour un ton moyen |
| **Tons clairs :** Échantillon, Cible | champs de couleur (#ffffff et #ffffff) | idem pour un endroit clair |
| **Pipette** (par ligne) | bouton | Activez la pipette et cliquez dans l'aperçu : la couleur à cet endroit devient l'échantillon. Pour les tons moyens, la pipette règle en même temps la cible sur le gris neutre de même luminosité. |

> **Astuce :** Avec la pipette des tons moyens, cliquez sur un endroit qui devrait être gris, par exemple un mur ou une route. Vous supprimez ainsi une dominante de couleur en une seule étape.

### Luminosité/Contraste/Intensité {#fx-adjust-bci}

**Effets > Ajuster > Luminosité/Contraste/Intensité …** (`Ctrl+B`)

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Luminosité :** | −100 à 100 (0) | décale toutes les valeurs tonales uniformément vers le clair (+) ou vers le sombre (−) |
| **Contraste :** | −100 à 100 (0) | + écarte les tons autour du gris moyen (le sombre plus sombre, le clair plus clair), − rend l'image plus terne |
| **Intensité :** | −100 à 100 (0) | éclaircit (+) ou assombrit (−) les tons moyens ; les extrémités de l'échelle tonale sont conservées |

Pendant la modification d'un texte, `Ctrl+B` met plutôt en gras.

### Équilibre des couleurs {#fx-adjust-colorbalance}

**Effets > Ajuster > Équilibre des couleurs …** (`Ctrl+Shift+B`)

Décale les couleurs entre couleurs complémentaires, surtout dans les tons moyens ; les ombres et les lumières changent moins. Vous compensez ainsi les dominantes de couleur.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Cyan – Rouge :** | −100 à 100 (0) | + plus de rouge, − plus de cyan |
| **Magenta – Vert :** | −100 à 100 (0) | + plus de vert, − plus de magenta |
| **Jaune – Bleu :** | −100 à 100 (0) | + plus de bleu, − plus de jaune |

Si une photo présente une dominante jaune, tirez **Jaune – Bleu** légèrement vers le plus.

### Gamma {#fx-adjust-gamma}

**Effets > Ajuster > Gamma …**

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Valeur gamma (×100) :** | 10 à 500 (100) | la valeur gamma multipliée par 100. 100 (= 1.0) laisse l'image inchangée, des valeurs plus élevées éclaircissent les tons moyens, des valeurs plus basses les assombrissent. Le noir et le blanc sont conservés. |

### Teinte/Saturation/Luminosité {#fx-adjust-hsl}

**Effets > Ajuster > Teinte/Saturation/Luminosité …** (`Ctrl+Shift+U`)

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Teinte :** | −180 à 180 (0) | fait tourner toutes les couleurs d'autant de degrés sur le cercle chromatique ; le gris reste gris. ±180 donne les couleurs complémentaires. |
| **Saturation :** | −100 à 100 (0) | − plus pâle, entièrement gris à −100 ; + plus intense |
| **Luminosité :** | −100 à 100 (0) | + vers le blanc, − vers le noir ; ±100 donne du blanc pur ou du noir pur |

### Correction sélective {#fx-adjust-selectivecolor}

**Effets > Ajuster > Correction sélective …**

Modifie uniquement une plage de couleurs, par exemple les rouges, au moyen des proportions des encres cyan, magenta, jaune et noir. Les curseurs s'appliquent par plage de couleurs : choisissez la plage en haut, réglez les curseurs, puis passez à la suivante. Toutes les plages agissent ensemble. Un pixel compte d'autant plus pour une plage de couleurs qu'il présente nettement cette teinte ; les blancs sont les pixels clairs, les noirs les pixels sombres et les neutres les pixels moyens peu colorés.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Couleurs :** | Rouges, Jaunes, Verts, Cyans, Bleus, Magentas, Blancs, Neutres, Noirs (Rouges) | la plage modifiée ; les curseurs affichent ses valeurs |
| **Cyan (%) :** | −100 à 100 (0) | + plus de cyan (moins de rouge), − moins de cyan |
| **Magenta (%) :** | −100 à 100 (0) | + plus de magenta (moins de vert), − moins de magenta |
| **Jaune (%) :** | −100 à 100 (0) | + plus de jaune (moins de bleu), − moins de jaune |
| **Noir (%) :** | −100 à 100 (0) | + plus sombre, − plus clair ; agit sur les trois couches de couleur |
| **Méthode :** | Relative, Absolue (Relative) | Relative : la modification dépend de la quantité de couleur présente. Absolue : la modification est une quantité fixe. |

### Remplacer les couleurs {#fx-adjust-replacecolors}

**Effets > Ajuster > Remplacer les couleurs …**

Remplace une couleur, ainsi que les couleurs similaires, par une autre. Les nuances sont conservées : TANGENTA décale la teinte, la saturation et la luminosité des pixels concernés de la différence entre l'ancienne et la nouvelle couleur. Si l'ancienne couleur est un gris, les pixels prennent la teinte de la nouvelle couleur.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Ancienne couleur :** | champ de couleur (#ff0000, rouge) avec le bouton **Pipette** | la couleur qui est remplacée ; avec la pipette, vous cliquez dessus dans l'aperçu |
| **Nouvelle couleur :** | champ de couleur (#0000ff, bleu) | la couleur qui prend sa place |
| **Plage :** | 0 à 100 (30) | degré de ressemblance qu'une couleur doit avoir avec l'ancienne pour être remplacée elle aussi. Dans la moitié intérieure de la plage, le remplacement est total, vers l'extérieur il s'estompe en douceur ; 0 = uniquement cette couleur exacte. |
| **Teinte :** | −180 à 180 (0) | fait tourner en plus la teinte des pixels remplacés (degrés) |
| **Saturation :** | −100 à 100 (0) | rend en plus les pixels remplacés plus pâles (−) ou plus intenses (+) |
| **Luminosité :** | −100 à 100 (0) | rend en plus les pixels remplacés plus sombres (−) ou plus clairs (+) |

### Mélangeur de couches {#fx-adjust-channelmixer}

**Effets > Ajuster > Mélangeur de couches …**

Recompose chaque couche de couleur du résultat à partir de proportions des trois couches d'entrée. Choisissez en haut la **Couche de sortie** et réglez son mélange ; chaque couche de sortie conserve ses propres valeurs. La couche de sortie s'obtient par rouge × proportion de rouge + vert × proportion de vert + bleu × proportion de bleu + constante, divisé par 100.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Couche de sortie :** | Rouge, Vert, Bleu (Rouge) | la couche du résultat qui est réglée |
| **Rouge (%) :** | −200 à 200 (100 pour la couche de sortie Rouge, sinon 0) | proportion de la couche d'entrée rouge |
| **Vert (%) :** | −200 à 200 (100 pour la couche de sortie Vert, sinon 0) | proportion de la couche d'entrée verte |
| **Bleu (%) :** | −200 à 200 (100 pour la couche de sortie Bleu, sinon 0) | proportion de la couche d'entrée bleue |
| **Constante (%) :** | −100 à 100 (0) | élève (+) ou abaisse (−) la couche de sortie d'une proportion fixe de la valeur maximale |

> **Astuce :** Pour une image en niveaux de gris, réglez le même mélange pour les trois couches de sortie, par exemple Rouge 30, Vert 59, Bleu 11. C'est aussi la pondération qu'utilise **Désaturer**.

### Postériser {#fx-correction-posterize}

**Effets > Correction > Postériser …**

Réduit le nombre de niveaux de tons ; les dégradés deviennent des paliers.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Niveaux :** | 2 à 32 (4) | nombre de niveaux de tons par couche de couleur ; moins de niveaux = zones plus grossières |

**Bitmaps > Traits artistiques > Postériser …** agit de manière similaire (6 niveaux par défaut).

## Effets 3D {#fx-group-3d}

**Bitmaps > Effets 3D** déforme l'image comme si elle se trouvait dans l'espace ou sur une surface bombée. Le résultat conserve la taille de l'image.

### Rotation 3D {#fx-3d-rotate}

**Bitmaps > Effets 3D > Rotation 3D …**

Fait pivoter l'image comme une carte dans l'espace, avec un raccourcissement perspectif. L'image pivotée est ajustée au format précédent ; les autres zones deviennent transparentes.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Vertical (degrés) :** | −75 à 75 (20) | bascule l'image autour de l'axe horizontal |
| **Horizontal (degrés) :** | −75 à 75 (20) | fait pivoter l'image autour de l'axe vertical |

### Perspective {#fx-3d-perspective}

**Bitmaps > Effets 3D > Perspective …**

Raccourcit un bord de l'image de sorte qu'elle semble fuir en biais dans la profondeur. L'image déformée est ajustée au format précédent ; les autres zones deviennent transparentes.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Horizontal (%) :** | −100 à 100 (40) | + raccourcit le bord droit, − le bord gauche |
| **Vertical (%) :** | −100 à 100 (0) | + raccourcit le bord supérieur, − le bord inférieur |

À 100, le bord raccourci ne mesure plus qu'un dixième du bord opposé.

### Sphère {#fx-3d-sphere}

**Bitmaps > Effets 3D > Sphère …**

Bombe le centre de l'image vers l'avant comme une sphère : dans un cercle autour du centre de l'image, dont le diamètre correspond au plus petit côté de l'image, le centre est agrandi et le bord comprimé. En dehors du cercle, l'image reste inchangée.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Force :** | 0 à 100 (60) | 0 = aucun bombement, 100 = sphère complète |

### Cylindre {#fx-3d-cylinder}

**Bitmaps > Effets 3D > Cylindre …**

Courbe l'image dans une direction, comme si elle était enroulée autour d'un cylindre.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Mode :** | Horizontal, Vertical (Horizontal) | Horizontal : l'image se courbe sur la largeur (axe vertical). Vertical : elle se courbe sur la hauteur (axe horizontal). |
| **Pourcentage :** | −100 à 100 (40) | + vers l'extérieur : centre agrandi, bords comprimés ; − vers l'intérieur : centre comprimé ; 0 = inchangé |

### Page enroulée {#fx-3d-pagecurl}

**Bitmaps > Effets 3D > Page enroulée …**

Enroule un coin de l'image comme une feuille de papier. L'enroulement est ombré et projette une ombre sur l'image ; sous le coin enroulé apparaît l'arrière-plan.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Coin :** | quatre boutons : en haut à gauche, en haut à droite, en bas à droite, en bas à gauche (en bas à droite) | le coin qui s'enroule |
| **Direction :** | Vertical, Horizontal (Vertical) | Vertical : le coin s'enroule vers le haut ou vers le bas. Horizontal : il s'enroule latéralement. |
| **Papier :** | Opaque, Transparent (Opaque) | Opaque : le verso affiche la couleur de l'enroulement. Transparent : l'image transparaît en miroir, éclaircie par la couleur de l'enroulement. |
| **Couleur de l'enroulement :** | champ de couleur (#ffffff, blanc) | couleur du verso du papier |
| **Couleur d'arrière-plan :** | champ de couleur (#ffffff, blanc) et interrupteur **Transparent** (désactivé) | ce qui devient visible sous le coin enroulé ; avec **Transparent**, l'endroit reste transparent |
| **Largeur (%) :** | 1 à 100 (50) | jusqu'où la zone enroulée s'étend dans la largeur de l'image |
| **Hauteur (%) :** | 1 à 100 (50) | jusqu'où la zone enroulée s'étend dans la hauteur de l'image |

### Relief {#fx-3d-emboss}

**Bitmaps > Effets 3D > Relief …**

Fait apparaître l'image comme estampée : les différences de luminosité deviennent des arêtes avec un côté clair et un côté sombre. Les bords des surfaces opaques reçoivent aussi une arête ; les zones transparentes restent transparentes.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Autre couleur :** | champ de couleur (#c8a03c, un ton doré) | couleur de base du relief lorsque **Couleur** est sur 3 |
| **Profondeur :** | 1 à 100 (20) | à quel point les arêtes ressortent |
| **Direction (degrés) :** | 0 à 359 (135) | direction du relief : détermine quel côté d'une arête devient clair et lequel devient sombre |
| **Couleur (0 originale, 1 gris, 2 noir, 3 autre) :** | 0 à 3 (0) | couleur de base : 0 = couleurs de l'image, 1 = gris moyen, 2 = noir, 3 = **Autre couleur** |

### Pincement/Gonflement {#fx-3d-pinch}

**Bitmaps > Effets 3D > Pincement/Gonflement …**

Bombe le centre de l'image vers l'extérieur ou le tire vers l'intérieur. L'effet agit dans un cercle autour du centre de l'image dont le diamètre correspond au plus petit côté de l'image ; à l'extérieur, l'image reste inchangée.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Intensité (− pincer, + gonfler) :** | −100 à 100 (50) | + bombe le centre vers l'extérieur (l'agrandit), − le tire vers l'intérieur (le réduit) |

## Traits artistiques {#fx-group-art}

**Bitmaps > Traits artistiques** transforme l'image en dessin ou en peinture. La façon dont procèdent **Bloc à croquis**, **Fusain**, **Aquarelle** et **Impressionnisme** est décrite dans le chapitre [Bitmaps](08-bitmaps.md#dlg-bitmap-effects), section « Dessiner et peindre comme à la main ». Le calcul de ces effets prend plus de temps ; une barre de progression défile alors sous l'aperçu. À la fin du menu se trouve **Dessiner avec l’IA …**, voir [Dessiner avec l'IA](08-bitmaps.md#dlg-ai-art).

**Modèles de dessin :** pour **Bloc à croquis**, **Fusain** et **Aquarelle**, la boîte de dialogue affiche en haut une remarque avec le bouton **Télécharger les modèles de dessin** lorsque les modèles « Informative Drawings » (lignes comme à la main) ou le modèle de profondeur « Depth Anything V2 » (ce qui est au premier plan et ce qui est au loin) manquent. La remarque indique la taille, la provenance et l'emplacement d'enregistrement. Les modèles sont téléchargés une seule fois et vérifiés ; ensuite, la remarque disparaît et l'aperçu montre les lignes des modèles. Sans les modèles, TANGENTA calcule les lignes lui-même. La remarque n'apparaît que si ONNX Runtime est présent.

### Postériser {#fx-art-posterize}

**Bitmaps > Traits artistiques > Postériser …**

Réduit le nombre de niveaux de couleur et donne à l'image un aspect d'affiche, en aplats. Les zones transparentes restent transparentes.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Niveaux :** | 2 à 32 (6) | nombre de niveaux par couche de couleur ; moins de niveaux = zones de couleur uniformes plus grandes |

### Fusain {#fx-art-charcoal}

**Bitmaps > Traits artistiques > Fusain …**

Dessine l'image au fusain sur papier clair : peu de niveaux de tons en larges traits, contours vigoureux, grain du papier. Les zones transparentes restent transparentes. Pour les modèles de dessin, voir plus haut.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Taille :** | 1 à 20 pixels (3) | largeur du fusain : les contours, les larges traits et le grain deviennent plus grossiers |
| **Bord :** | 0 à 100 (50) | force des contours |
| **Détails (peu – beaucoup) :** | 0 à 100 (40) | à gauche seulement les grandes formes, à droite chaque détail |
| **Liberté du trait (net – gestuel) :** | 0 à 100 (65) | à gauche des contours nets, à droite des traits libres et gestuels |
| **Fusain sur les surfaces :** | 0 à 100 (60) | quantité de fusain que reçoivent les surfaces (traits faits avec le côté du fusain) |
| **Estomper :** | 0 à 100 (50) | estompé au doigt dans le sens des traits ; 0 = pas estompé |
| **Gommer les lumières :** | 0 à 100 (50) | traits clairs dégagés à la gomme dans les lumières ; 0 = aucun |
| **Texture du papier :** | 0 à 100 (50) | intensité du grain du papier ; le fusain n'adhère que sur les reliefs |
| **Angle de la main (degrés) :** | −90 à 90 (−55) | direction de base des traits, telle que la main les guide ; sur les formes nettes, ils suivent en partie la forme |
| **Bord ouvert :** | 0 à 100 (0) | le dessin se fond irrégulièrement dans le papier vers le bord de l'image ; 0 = dessiné jusqu'au bord |

### Impressionnisme {#fx-art-impressionism}

**Bitmaps > Traits artistiques > Impressionnisme …**

Repeint l'image avec des touches de pinceau dans la manière d'un peintre. La liste **Style** se trouve en haut de la boîte de dialogue. Avec **Monet**, TANGENTA peint en plus l'image préparée par transfert de style avec la facture du tableau « Impression, soleil levant » de Monet ; il faut pour cela les modèles de transfert de style fournis et ONNX Runtime, sinon **Facture du modèle** reste sans effet. Sur une photo, le calcul de l'effet peut prendre un moment.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Style :** | Sans modèle ; Monet – impression, lumière et brume ; Renoir – doux et chaleureux ; Pissarro – touches denses et croisées ; Sisley – lumineux et frais ; Van Gogh – touches ondoyantes ; Seurat – points de couleur pure ; Cézanne – plans de couleur et contours (Monet) | manière de peindre : longueur et direction des touches, harmonie des couleurs, ombres, contours et toile d'après le modèle |
| **Taille du trait (pixels) :** | 3 à 100 pixels (16) | taille des touches de pinceau |
| **Coloration :** | 0 à 100 (30) | à quel point les touches deviennent colorées et rompues |
| **Luminosité :** | −100 à 100 (0) | plus clair ou plus sombre |
| **Résolution (détaillé – libre) :** | 0 à 100 (40) | à gauche, les formes restent lisibles avec des touches fines ; à droite, les détails se dissolvent en touches plus grandes et en brume |
| **Longueur des touches (courte – longue) :** | 0 à 100 (50) | 50 = comme le style choisi, à gauche plus courtes, à droite plus longues ; sans effet avec Seurat (points) |
| **Ombres colorées :** | 0 à 100 (50) | ombres tirant vers le bleu-violet ; 50 = comme le style. Sans effet avec « Sans modèle » et Monet. |
| **Toile visible :** | 0 à 100 (0) | la toile claire transparaît entre les touches (en plus du style) |
| **Contours :** | 0 à 100 (0) | contours sombres en plus du style ; sans effet avec Monet |
| **Facture du modèle :** | 0 à 100 (80) | uniquement avec Monet : intensité du transfert de style ; 0 = désactivé |
| **Couleurs (photo – modèle) :** | 0 à 100 (0) | uniquement avec Monet : à gauche, les couleurs de la photo sont conservées ; à droite, l'image adopte l'harmonie de couleurs de Monet |

### Aquarelle {#fx-art-watercolor}

**Bitmaps > Traits artistiques > Aquarelle …**

Peint l'image à l'aquarelle : lavis du clair au foncé, bords diffus, granulation dans le papier, au besoin avec une esquisse préalable au crayon. Le papier blanc transparaît. Pour les modèles de dessin, voir plus haut.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Taille du pinceau :** | 1 à 50 pixels (5) | taille des lavis |
| **Granulation :** | 0 à 100 (50) | la couleur s'accumule dans les pores du papier |
| **Quantité d'eau :** | 0 à 100 (50) | jusqu'où la couleur diffuse et à quel point les bords des lavis se dessinent |
| **Luminosité :** | −100 à 100 (0) | plus clair ou plus sombre |
| **Résolution (détaillé – libre) :** | 0 à 100 (40) | à gauche des lavis plus nombreux et plus fins, à droite des surfaces plus grandes et plus libres |
| **Détails (peu – beaucoup) :** | 0 à 100 (50) | à gauche des surfaces de couleur calmes au lieu de petits détails, à droite chaque détail |
| **Esquisse au crayon :** | 0 à 100 (30) | légères lignes de crayon qui transparaissent sous les lavis ; 0 = aucune |
| **Réserver les lumières :** | 0 à 100 (30) | les endroits très clairs restent en papier blanc |
| **Intensité des couleurs :** | 0 à 100 (50) | 50 = couleurs comme dans l'image, à gauche plus pâles, à droite plus intenses |
| **Bord ouvert :** | 0 à 100 (0) | l'aquarelle se fond dans le papier vers le bord de l'image ; 0 = peint jusqu'au bord |

### Carte à gratter {#fx-art-scraperboard}

**Bitmaps > Traits artistiques > Carte à gratter …**

Compose l'image de lignes claires obliques sur fond noir, comme sur une carte à gratter : plus un endroit est clair, plus les lignes sont larges. Les zones transparentes restent transparentes.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Densité :** | 1 à 100 (50) | espacement des lignes ; plus élevé = lignes plus serrées |
| **Largeur du trait :** | 1 à 100 (50) | largeur des lignes dans les zones claires |
| **En couleur (1/0) :** | 0 à 1 (0) | 0 = lignes blanches, 1 = lignes dans les couleurs de l'image |

### Papier ondulé {#fx-art-wavypaper}

**Bitmaps > Traits artistiques > Papier ondulé …**

Place l'image sur un papier ondulé à structure fibreuse : des ondes irrégulières décalent et ombrent légèrement l'image, des fibres claires et sombres prennent la couleur différemment. La longueur d'onde dépend de la taille de l'image.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Pression du pinceau :** | 0 à 100 (50) | intensité des ondes et de la structure du papier |
| **En couleur (1/0) :** | 0 à 1 (1) | 1 = couleurs de l'image, 0 = niveaux de gris |

### Bloc à croquis {#fx-art-sketch}

**Bitmaps > Traits artistiques > Bloc à croquis …**

Dessine l'image comme une esquisse au crayon sur papier : contours avec une pression variable, hachures par groupes de traits, graphite légèrement estompé, beaucoup de papier blanc dans la lumière. Les zones transparentes restent transparentes. Pour les modèles de dessin, voir plus haut.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Largeur du trait (pixels) :** | 1 à 20 pixels (3) | largeur du crayon ; détermine aussi la largeur et l'espacement des traits de hachure |
| **Détails (peu – beaucoup) :** | 0 à 100 (50) | à gauche une esquisse rapide des grandes formes, à droite chaque détail |
| **Lignes :** | 0 à 100 (70) | intensité des contours ; 0 = pas de contours |
| **Liberté du trait (net – esquissé) :** | 0 à 100 (40) | à gauche des lignes nettes et continues, à droite des traits d'esquisse libres avec de petites interruptions |
| **Hachures :** | 0 à 100 (60) | ton par hachures ; 0 = lignes seules |
| **Écart des hachures (serré – large) :** | 0 à 100 (50) | espacement des traits de hachure |
| **Direction (forme – main) :** | 0 à 100 (25) | à gauche, les hachures suivent davantage la forme ; à droite, elles suivent toujours l'angle de la main |
| **Angle de la main (degrés) :** | −90 à 90 (−50) | direction des hachures donnée par la main |
| **Hachures croisées :** | 0 à 100 (50) | hachures supplémentaires posées en travers dans les ombres ; 0 = aucune |
| **Laisser les lumières :** | 0 à 100 (50) | quelle part des zones claires reste en papier blanc |
| **Crayon (H – 6B) :** | 0 à 100 (50) | dureté du crayon : à gauche H (clair et fin), à droite 6B (tendre et foncé) |
| **Texture du papier :** | 0 à 100 (50) | intensité de la structure du papier ; dans les creux du papier, le blanc demeure |
| **Bord ouvert :** | 0 à 100 (0) | le dessin se fond irrégulièrement dans le papier vers le bord de l'image ; 0 = dessiné jusqu'au bord |

### Peinture à l’huile {#fx-art-oilpaint}

**Bitmaps > Traits artistiques > Peinture à l’huile …**

Regroupe les pixels voisins en taches de couleur, comme des touches de peinture à l'huile : chaque pixel reçoit la couleur moyenne du niveau de luminosité le plus fréquent dans son voisinage.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Taille du pinceau :** | 1 à 8 (3) | rayon du voisinage en pixels de l'image pixellisée (non converti pour les effets dynamiques) ; plus grand = taches plus grossières |
| **Niveaux de couleur :** | 2 à 64 (20) | nombre de niveaux de luminosité entre lesquels le voisinage est réparti ; moins = surfaces plus grandes et plus calmes |

## Flou {#fx-group-blur}

### Lisser {#fx-blur-smooth}

**Bitmaps > Flou > Lisser …**

Lisse l'image avec un petit filtre de moyenne (3 × 3 pixels), appliqué plusieurs fois de suite selon la force.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Force :** | 1 à 100 (40) | nombre de passes : une en dessous de 40, deux à partir de 40, trois à partir de 60, quatre à partir de 80, cinq à 100. Les valeurs d'un même palier ont le même effet. |

### Adoucir {#fx-blur-soften}

**Bitmaps > Flou > Adoucir …**

Mélange à l'image une version légèrement adoucie. L'opacité reste celle de l'original, seules les couleurs deviennent plus douces.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Pourcentage :** | 1 à 100 (50) | proportion de la version adoucie mélangée à l'image |

Même à 100, l'effet reste discret. Pour un flou marqué, utilisez le **Flou gaussien**.

### Flou gaussien {#fx-blur-gaussian}

**Bitmaps > Flou > Flou gaussien …**

Rend l'image uniformément floue. Pour les effets dynamiques, la zone pixellisée s'agrandit en conséquence afin que le bord flou ne soit pas coupé.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Rayon (pixels) :** | 1 à 200 pixels (10) | intensité du flou ; il s'étend environ 1.5 fois plus loin que le rayon |

Pour un léger adoucissement, 2 à 5 pixels suffisent ; de grandes valeurs brouillent fortement le sujet.

### Flou de mouvement {#fx-blur-motion}

**Bitmaps > Flou > Flou de mouvement …**

Brouille l'image dans une direction, comme si le sujet ou l'appareil photo avait bougé.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Distance (pixels) :** | 1 à 200 pixels (20) | longueur du flou |
| **Direction (degrés) :** | 0 à 359 (0) | 0 = horizontal, 90 = vertical. Le flou s'étend aussi loin des deux côtés ; 0 et 180 ont donc le même effet. |

### Flou radial {#fx-blur-radial}

**Bitmaps > Flou > Flou radial …**

Brouille l'image par une rotation autour du centre de l'image ; plus on s'éloigne du centre, plus l'effet est fort.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Force :** | 1 à 100 (20) | angle de rotation du flou ; 100 correspond à 30 degrés |

### Flou de zoom {#fx-blur-zoom}

**Bitmaps > Flou > Flou de zoom …**

Brouille l'image en rayons dirigés vers le centre de l'image ; le centre reste net, le flou augmente vers l'extérieur.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Force :** | 1 à 100 (30) | longueur du flou ; à 100, il couvre un quart du chemin jusqu'au centre de l'image |

## Transformation des couleurs {#fx-group-color}

### Solarisation {#fx-color-solarize}

**Bitmaps > Transformation des couleurs > Solarisation …**

Inverse dans chaque couche de couleur les valeurs supérieures au niveau (comme un négatif) ; les valeurs inférieures restent inchangées.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Niveau :** | 0 à 255 (128) | valeur à partir de laquelle l'inversion s'applique ; 255 = aucune modification, 0 = négatif presque complet |

### Psychédélique {#fx-color-psychedelic}

**Bitmaps > Transformation des couleurs > Psychédélique …**

Triple les valeurs de couleur et les fait déborder : les dégradés deviennent des bandes de couleur criardes répétées plusieurs fois.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Niveau :** | 0 à 255 (60) | décale les bandes de couleur ; d'autres valeurs donnent d'autres couleurs |

### Similitramé {#fx-color-halftone}

**Bitmaps > Transformation des couleurs > Similitramé …**

Convertit l'image en une trame de points noirs sur fond blanc : plus un endroit est sombre, plus le point est grand. Les couleurs sont perdues. Les zones transparentes restent transparentes, les zones semi-transparentes conservent leur opacité.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Taille de cellule (pixels) :** | 2 à 100 pixels (8) | espacement des points de trame ; plus grand = trame plus grossière |

## Contour {#fx-group-contour}

Les effets sous **Bitmaps > Contour** produisent une image opaque en niveaux de gris ; les couleurs et la transparence de l'original sont perdues.

### Trouver les contours {#fx-contour-findedges}

**Bitmaps > Contour > Trouver les contours …**

Dessine les contours de l'image en sombre sur fond blanc.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Force :** | 1 à 100 (50) | plus élevé = contours plus sombres, les contours faibles deviennent aussi visibles |

### Détection des contours {#fx-contour-detectedges}

**Bitmaps > Contour > Détection des contours …**

Dessine les contours de l'image en clair sur fond noir.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Force :** | 1 à 100 (50) | plus élevé = contours plus clairs, les contours faibles deviennent aussi visibles |

### Suivi des contours {#fx-contour-trace}

**Bitmaps > Contour > Suivi des contours …**

Trace de fines lignes noires sur fond blanc partout où la luminosité franchit le seuil, vers le haut ou vers le bas.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Seuil :** | 0 à 255 (128) | luminosité à la limite de laquelle les lignes apparaissent |

## Créatif {#fx-group-creative}

### Tissu {#fx-creative-fabric}

**Bitmaps > Créatif > Tissu …**

Tisse l'image en armure toile : les fils passent alternativement au-dessus et au-dessous des fils transversaux et prennent les couleurs de l'image.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Taille (pixels) :** | 3 à 200 pixels (16) | largeur d'un fil |
| **Complexité :** | 0 à 100 (50) | davantage de brins par fil (jusqu'à quatre), plus torsadés et plus irréguliers |
| **Luminosité :** | −100 à 100 (0) | plus clair ou plus sombre |
| **Rotation (degrés) :** | −90 à 90 (0) | fait pivoter la direction des fils |

### Bloc de verre {#fx-creative-glassblock}

**Bitmaps > Créatif > Bloc de verre …**

Montre l'image à travers des briques de verre : chaque bloc agrandit légèrement sa portion d'image et la déforme par de fines ondulations ; des joints sombres et des chanfreins avec un côté clair et un côté sombre séparent les blocs.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Largeur des blocs (pixels) :** | 4 à 2000 pixels (60) | largeur d'un bloc |
| **Hauteur des blocs (pixels) :** | 4 à 2000 pixels (60) | hauteur d'un bloc |

### Cadre {#fx-creative-frame}

**Bitmaps > Créatif > Cadre …**

Pose une bordure décorative autour de l'image. Les modèles sont calculés et s'adaptent à la taille de l'image ; le résultat ne dépend pas de la résolution.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Modèle de cadre :** | Papier déchiré, Coup de pinceau, Bord flou, Timbre-poste, Éclaboussures, Vague, Ovale, Ciseaux cranteurs (Papier déchiré) | forme du bord ; la liste affiche une vignette d'aperçu pour chaque modèle |
| **Mode :** | Masque (bord transparent), Bord coloré (Masque) | Masque : le bord devient transparent. Bord coloré : le bord est peint par-dessus l'image dans la couleur du cadre ; l'opacité de l'image est conservée. |
| **Couleur du cadre :** | champ de couleur (#ffffff, blanc) | couleur du bord, uniquement en mode **Bord coloré** |
| **Largeur du bord (%) :** | 1 à 50 (12) | largeur du bord en pourcentage du plus petit côté de l'image |
| **Opacité (%) :** | 0 à 100 (100) | intensité du bord ; en dessous de 100, l'image reste en partie visible dans le bord |
| **Douceur (%) :** | 0 à 100 (10) | douceur de la transition entre l'image et le bord |
| **Échelle (%) :** | 10 à 300 (100) | taille du cadre par rapport à l'image ; ce qui se trouve en dehors d'un cadre réduit fait partie du bord |
| **Rotation (degrés) :** | −180 à 180 (0) | fait pivoter le cadre autour du centre de l'image |
| **Variation :** | 1 à 100 (1) | autre forme aléatoire pour **Papier déchiré**, **Coup de pinceau** et **Éclaboussures** |

[Vidéo : photo avec cadre effiloché et teinte rouge : effet de cadre et produit](https://www.youtube.com/watch?v=ErBpKuSLqDo)

### Verre fumé {#fx-creative-smokedglass}

**Bitmaps > Créatif > Verre fumé …**

Montre l'image comme derrière un verre teinté et dépoli : la couleur du verre filtre et voile, le dépoli diffuse et brouille ; s'y ajoutent un grain fin et un léger reflet de lumière en haut à gauche.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Couleur :** | champ de couleur (#202020, gris foncé) | couleur du verre |
| **Teinte (%) :** | 0 à 100 (50) | intensité de la teinte du verre ; 0 = aucune teinte |
| **Flou (%) :** | 0 à 100 (20) | intensité du dépoli ; il dépend de la taille de l'image (à 100, environ 2 % du plus grand côté). 0 = verre clair |

### Cristalliser {#fx-creative-crystallize}

**Bitmaps > Créatif > Cristalliser …**

Décompose l'image en cellules polygonales irrégulières ; chaque cellule prend la couleur de son noyau.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Taille de cellule (pixels) :** | 2 à 200 pixels (16) | taille approximative d'une cellule |

### Mosaïque {#fx-creative-mosaic}

**Bitmaps > Créatif > Mosaïque …**

Compose l'image de tesselles carrées dans leur couleur moyenne, séparées par des joints clairs.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Taille des tesselles (pixels) :** | 2 à 200 pixels (12) | longueur du côté d'une tesselle |

### Vignette {#fx-creative-vignette}

**Bitmaps > Créatif > Vignette …**

Fait passer le bord de l'image progressivement à la couleur choisie ; le centre n'est pas touché. La forme suit les proportions de l'image.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Couleur :** | champ de couleur (#000000, noir) | couleur vers laquelle le bord se fond |
| **Intensité (%) :** | 0 à 100 (60) | couverture de la couleur dans les coins ; 100 = coins entièrement dans la couleur |
| **Zone intérieure (%) :** | 5 à 100 (50) | taille du centre non touché ; plus grand = la vignette commence plus loin vers l'extérieur |

## Distorsion {#fx-group-distort}

### Pixéliser {#fx-distort-pixelate}

**Bitmaps > Distorsion > Pixéliser …**

Compose l'image de blocs carrés grossiers ; chaque bloc prend la couleur moyenne de ses pixels.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Taille des pixels :** | 1 à 200 pixels (10) | longueur du côté d'un bloc |

### Ondulation {#fx-distort-ripple}

**Bitmaps > Distorsion > Ondulation …**

Décale l'image en ondes, à la fois horizontalement et verticalement.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Amplitude (pixels) :** | 0 à 200 pixels (8) | ampleur du déplacement des pixels |
| **Période (pixels) :** | 2 à 1000 pixels (60) | longueur d'onde |

### Tourbillon {#fx-distort-swirl}

**Bitmaps > Distorsion > Tourbillon …**

Fait tourner l'image le plus fortement au centre ; vers les coins, la rotation diminue jusqu'à zéro.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Rotations complètes :** | −10 à 10 (0) | tours complets de 360 degrés chacun |
| **Degrés supplémentaires :** | −359 à 359 (120) | angle qui s'y ajoute |

L'angle de rotation au centre vaut rotations × 360 + degrés ; les valeurs négatives tournent dans l'autre sens.

### Vent {#fx-distort-wind}

**Bitmaps > Distorsion > Vent …**

Étire des traînées vers la droite à partir des pixels, comme soufflées par le vent ; les pixels clairs laissent des traînées plus longues que les pixels sombres.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Force :** | 1 à 200 pixels (30) | longueur maximale des traînées |

### Mosaïque de carreaux {#fx-distort-tiles}

**Bitmaps > Distorsion > Mosaïque de carreaux …**

Découpe l'image en carreaux de même taille et les décale aléatoirement les uns par rapport aux autres ; ce qui est ainsi libéré devient blanc.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Carreaux par ligne :** | 1 à 100 (8) | nombre de carreaux côte à côte ; il y en a autant les uns au-dessus des autres |
| **Décalage (%) :** | 0 à 100 (20) | ampleur du décalage aléatoire des carreaux ; 0 = pas de décalage |

### Diffusion {#fx-distort-diffuse}

**Bitmaps > Distorsion > Diffusion …**

Remplace chaque pixel par un pixel aléatoire de son voisinage ; les surfaces deviennent granuleuses, les bords effilochés.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Distance (pixels) :** | 1 à 50 pixels (4) | distance maximale du pixel de remplacement |

## Bruit {#fx-group-noise}

### Ajouter du bruit {#fx-noise-add}

**Bitmaps > Bruit > Ajouter du bruit …**

Pose un grain aléatoire sur l'image. Les zones transparentes restent libres.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Intensité (%) :** | 0 à 100 (25) | écart aléatoire maximal des valeurs de couleur ; 0 = pas de bruit |
| **Monochrome (1/0) :** | 0 à 1 (0) | 1 = même écart dans toutes les couches (grain gris), 0 = chaque couche séparément (bruit coloré) |

### Supprimer le bruit {#fx-noise-median}

**Bitmaps > Bruit > Supprimer le bruit …**

Remplace chaque valeur de couleur par la valeur médiane de son voisinage. Les valeurs aberrantes isolées, comme la poussière ou les pixels parasites, disparaissent.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Rayon (pixels) :** | 1 à 10 (2) | taille du voisinage : 1 = 3 × 3 pixels, 2 = 5 × 5 pixels, etc. La valeur s'applique en pixels de l'image pixellisée et n'est pas convertie pour les effets dynamiques. |

Pour des pixels parasites isolés, 1 ou 2 suffisent ; des valeurs plus grandes effacent aussi les détails fins.

## Netteté {#fx-group-sharpen}

### Accentuer {#fx-sharpen-sharpen}

**Bitmaps > Netteté > Accentuer …**

Renforce les contours de l'image. L'effet correspond à **Masque flou** avec le double de la force comme pourcentage, un rayon de 1.5 pixel et un seuil de 0.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Force :** | 1 à 100 (40) | intensité du renforcement des contours ; 40 correspond à 80 % dans Masque flou |

### Masque flou {#fx-sharpen-unsharp}

**Bitmaps > Netteté > Masque flou …**

Accentue la netteté en amplifiant la différence entre l'image et une version adoucie. Les trois curseurs permettent de régler l'accentuation plus finement qu'avec **Accentuer**.

| Champ | Plage (par défaut) | Effet |
|---|---|---|
| **Pourcentage :** | 1 à 500 (100) | intensité ; à 100, la différence est ajoutée une fois |
| **Rayon (pixels) :** | 1 à 50 pixels (2) | rayon de l'adoucissement utilisé pour la comparaison ; petit = contours fins, grand = liserés de contraste plus larges |
| **Seuil :** | 0 à 255 (0) | les différences inférieures à cette valeur ne sont pas touchées ; 0 = tout est accentué |

Si du bruit apparaît dans les surfaces lisses lors de l'accentuation, augmentez le **Seuil**.
