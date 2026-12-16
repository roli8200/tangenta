# Effets

Les effets modifient l'apparence des objets sans détruire les objets eux-mêmes : mélanges, contours, ombres, extrusions, enveloppes, transparence, lentilles, et plus encore. La plupart des effets restent réglables tant que vous ne les séparez pas ou ne les convertissez pas. Ce chapitre décrit tous les effets, le SuperClip, les symboles et les clones, ainsi que les codes QR, les codes-barres et la QR-facture suisse.

## Vue d'ensemble

Vous accédez aux effets par le menu **Effets** et par le menu volant des outils interactifs de la boîte à outils (voir [Outils](03-werkzeuge.md#tool-effects)). La barre de propriétés affiche les réglages de chaque effet.

| Effet | Menu / outil | Raccourci |
|---|---|---|
| Mélange | **Effets > Mélange** | |
| Mélange le long d'un tracé | **Effets > Mélange le long d’un tracé …** | |
| Contour | **Effets > Contour** | `Ctrl+F9` |
| Enveloppe | **Effets > Enveloppe** | `Ctrl+F7` |
| Extrusion | **Effets > Extrusion** | |
| 3D réelle | **Effets > 3D > Convertir en 3D** | `Ctrl+Alt+3` |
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

## Enveloppe {#docker-envelope}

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

## 3D réelle {#docker-3d}

La 3D réelle transforme des objets vectoriels en corps dans l'espace, qu'un lanceur de rayons calcule avec lumière, matériau, ombres et reflets (sur la carte graphique, sinon sur le processeur).

- **Effets > 3D > Convertir en 3D** (`Ctrl+Alt+3`) fait de la sélection un objet 3D ; chaque objet (un groupe comme un tout) devient un corps de la même scène. **Convertir en 3D individuellement** crée un objet 3D distinct pour chaque objet, **Annuler la 3D** rétablit les objets d'origine.
- **Insérer un solide de base** (sphère, cube, cylindre, cône, tore, capsule), **Importer un modèle 3D (OBJ, STL)**, **Insérer une flamme** et **Flammes depuis le corps** se trouvent dans le même menu.
- Avec l'outil **Pivoter en 3D**, vous faites pivoter la scène et les corps à la souris et faites glisser les lumières comme des soleils sur le cercle.

Dans le menu fixe **3D**, vous réglez tout : **Forme** (profondeur, gonflement, corps de révolution, biseau, tranches, position), **Matériau** (bibliothèque, surface, motif), **Lumière** et **Scène** (caméra, environnement, ombre sur la page, qualité, impression et exportation). Chaque modification est une étape d'annulation. Tous les champs sont décrits dans la section [Menu fixe 3D](#docker-3d-settings).

### Menu fixe 3D {#docker-3d-settings}

Vous ouvrez le menu fixe via **Effets > 3D > Menu fixe 3D** ou **Fenêtre > Menus fixes > 3D** ; après **Effets > 3D > Convertir en 3D** (`Ctrl+Alt+3`), **Insérer un solide de base**, **Insérer une flamme** et **Importer un modèle 3D (OBJ, STL) …**, il apparaît automatiquement. Il affiche les réglages de l'objet 3D sélectionné. Chaque modification agit immédiatement et constitue une étape d'annulation distincte. Dans les champs numériques, vous pouvez aussi saisir des calculs, p. ex. `120/4`.

**En haut du menu fixe**

- Titre : le nom de l'objet 3D (sinon « Objet 3D »). Si aucun objet 3D n'est sélectionné, on lit ici « Aucun objet 3D sélectionné » avec une remarque, et les onglets sont masqués.
- **Convertir en 3D** : la sélection devient un objet 3D ; chaque objet (un groupe comme un tout) devient un corps de la même scène. Le bouton n'apparaît que si la sélection contient des objets qui ne sont pas encore en 3D.
- **Séparément** : chaque objet sélectionné devient un objet 3D distinct. N'apparaît que si plusieurs objets sont sélectionnés.
- **Annuler la 3D** : retour aux objets dont l'objet 3D est issu. S'il a été déplacé, pivoté ou mis à l'échelle depuis, cela s'applique aussi aux objets d'origine. N'apparaît que pour les objets 3D convertis ; les solides de base, les flammes et les modèles n'ont pas d'objets d'origine.
- **Corps :** choisit à quels corps s'appliquent les champs qui concernent un corps (onglet **Forme** sans le groupe **Scène entière**, onglet **Matériau**) :
    - **Tous les corps** (s'il n'y a qu'un seul corps, l'entrée s'appelle **Objet entier**)
    - un corps isolé, p. ex. **Corps 2** ou **Corps 2 : Flamme** ; les corps combinés portent la mention « (soudé) », « (découpe) » ou « (intersection) »

    Les champs affichent les valeurs du corps choisi ou du premier corps ; une modification s'applique à tous les corps choisis. Les champs qui ne correspondent pas au type du corps sont masqués, de même que les groupes sans champ correspondant.
- Ligne d'état tout en bas : « Calcul en cours … », puis « Calcul en cours : … échantillons sur … », à la fin « Calculé avec … : … échantillons, … s » avec la méthode de calcul (p. ex. CPU ou Vulkan) et un éventuel message d'erreur.

> **Astuce :** Une flamme sur un objet 3D (**Insérer une flamme** avec un objet 3D sélectionné, **Flammes depuis le corps**) est un corps à part entière de la scène. Choisissez-le sous **Corps :** pour que le groupe **Feu** apparaisse.

**Onglet Forme**

| Champ | Effet | Plage (par défaut) |
|---|---|---|
| **Groupe « Forme »** | Forme du corps | |
| **Type :** | Comment le contour devient un corps : **Extruder** le tire en ligne droite en profondeur, **Gonfler** bombe la surface vers l'avant, **Corps de révolution** fait tourner le contour autour d'un axe vertical. Uniquement pour les corps issus d'objets vectoriels. | Extruder, Gonfler, Corps de révolution (Extruder) |
| **Solide de base :** | Forme du solide de base. Uniquement pour les solides de base. | Sphère, Cube, Cylindre, Cône, Tore, Capsule (comme inséré) |
| **Profondeur :** | Extruder : profondeur du corps. Gonfler : hauteur du bombé. Flammes depuis un corps : profondeur de la surface d'où montent les flammes. | 0,1 à 2000 mm (à la conversion, 20 % du plus petit côté de la sélection, 1 à 40 mm) |
| **Bombé vers l'intérieur :** | Uniquement pour Gonfler : jusqu'où le bombé s'étend du bord vers l'intérieur, en % de la forme. | 1 à 100 % (100 %) |
| **Bombé devant et derrière** | Uniquement pour Gonfler : la face arrière est également bombée. | activé/désactivé (désactivé) |
| **Axe de rotation :** | Uniquement pour Corps de révolution : position de l'axe sur la largeur du contour, 0 % = bord gauche, 100 % = bord droit. | 0 à 100 % (0 %) |
| **Largeur :** | Uniquement pour les solides de base : largeur ; pour la sphère, le cylindre, le cône et la capsule, le diamètre, pour le tore, le diamètre extérieur. | 0,1 à 5000 mm (40 mm) |
| **Hauteur :** | Solides de base sauf la sphère et le tore : hauteur. | 0,1 à 5000 mm (40 mm) |
| **Profondeur :** | Uniquement pour le cube et le tore : pour le cube, la profondeur, pour le tore, l'épaisseur du tube. | 0,1 à 5000 mm (cube 40 mm, tore 12 mm) |
| **Arrondir les arêtes :** | Uniquement pour le cube et le cylindre : rayon des arêtes arrondies ; agit au plus jusqu'à la moitié de la plus petite dimension. | 0 à 1000 mm (0 mm) |
| **Rayon en haut :** | Uniquement pour le cône : rayon en haut en % du rayon de base ; 0 % = pointu, 100 % = aussi large qu'en bas. | 0 à 100 % (0 %) |
| **Échelle :** | Uniquement pour les modèles 3D (OBJ, STL) : taille du modèle. | 1 à 10000 % (100 %) |
| **Groupe « Feu »** | Uniquement pour les flammes. Des particules montent de la source, tourbillonnent, refroidissent et deviennent de la fumée. | |
| **Hauteur des flammes :** | Hauteur à laquelle montent les flammes. | 0,5 à 5000 mm (quatre fois la largeur de la source, 24 mm pour une flamme insérée seule ; flammes depuis le corps : 70 % de la hauteur du contour) |
| **Largeur de la source :** | Diamètre du disque horizontal d'où montent les flammes (comme une mèche). Uniquement pour les flammes insérées, pas pour les flammes depuis un corps. | 0,1 à 5000 mm (6 mm pour une flamme insérée seule ; sur un objet 3D, 30 % de la plus petite dimension (largeur ou profondeur) du corps le plus haut, 1 à 60 mm) |
| **Turbulence :** | Intensité des tourbillons des flammes. | 0 à 100 % (30 % ; flammes depuis le corps 45 %) |
| **Température :** | Température dans la partie la plus chaude ; elle détermine la couleur. Plus chaud = plus clair et plus blanc. Valeurs indicatives : braises 1000 K, feu de bois 1400 K, bougie 1900 K, flamme de gaz 2200 K. | 800 à 12000 K (1900 K ; flammes depuis le corps 1500 K) |
| **Luminosité :** | Éclat des flammes. | 0 à 1000 % (100 %) |
| **Fumée :** | Fumée au-dessus des flammes. | 0 à 100 % (0 %) |
| **Valeur aléatoire :** | Une autre valeur donne une autre flamme. | 1 à 99999 (1) |
| **Groupe « Combinaison »** | Uniquement si un corps isolé, à partir du deuxième, est choisi sous **Corps :** ; pas pour les modèles et les flammes. **Disposition > Mise en forme** (Souder, Découper, Intersection) crée de telles combinaisons lorsque vous l'appliquez à des objets 3D. | |
| **Avec les corps précédents :** | Comment le corps agit sur ce que donnent les corps précédents depuis le dernier corps indépendant : **Indépendant** (reste seul), **Soudé** (ne fait plus qu'un avec eux), **Découpe** (découpe sa forme dans ceux-ci), **Intersection** (seule la partie commune reste). Pour la découpe et l'intersection, le corps sert d'outil et est lui-même invisible. | Indépendant, Soudé, Découpe, Intersection (Indépendant) |
| **Transition douce :** | Transition douce entre les corps combinés sur cette largeur ; 0 = arête vive. Pas pour **Indépendant**. | 0 à 1000 mm (0 mm) |
| **Groupe « Découper en tranches »** | Pas pour les modèles et les flammes. | |
| **Tranches :** | Découpe le corps en autant de tranches horizontales. | 1 à 64 (1 = **aucune**) |
| **Joint :** | Écart entre les tranches. À partir de 2 tranches. | 0 à 1000 mm (2 mm) |
| **Rotation par tranche :** | Chaque tranche est tournée d'autant de plus autour de la verticale. À partir de 2 tranches. | −180 à 180° (0°) |
| **Couleurs :** | **Toutes identiques**, **Arc-en-ciel** (à partir de la couleur de base) ou **Plus sombre vers le bas**. À partir de 2 tranches. | Toutes identiques, Arc-en-ciel, Plus sombre vers le bas (Toutes identiques) |
| **Groupe « Biseau »** | Uniquement pour le type **Extruder**. | |
| **Biseau :** | Forme de l'arête avant. | Aucun, Plat, Arrondi, Gorge (Aucun) |
| **Largeur :** | Jusqu'où le biseau pénètre dans la surface. Pas pour **Aucun**. | 0 à 500 mm (1 mm) |
| **Profondeur :** | Jusqu'où le biseau s'étend en profondeur. Pas pour **Aucun**. | 0 à 500 mm (1 mm) |
| **Même biseau à l'arrière** | L'arête arrière reçoit aussi le même biseau. Pas pour **Aucun**. | activé/désactivé (désactivé) |
| **Groupe « Position du corps »** | S'applique aux corps choisis sous **Corps :**. | |
| **Rotation x :** | Fait pivoter le corps autour de son propre centre ; les valeurs positives basculent le bord supérieur vers l'arrière. | −360 à 360° (0°) |
| **Rotation y :** | Les valeurs positives font pivoter le côté droit vers l'arrière. | −360 à 360° (0°) |
| **Rotation z :** | Fait pivoter dans le plan ; les valeurs positives dans le sens horaire. | −360 à 360° (0°) |
| **Déplacement x :** | Déplace le corps ; positif = vers la droite. | −10000 à 10000 mm (0 mm) |
| **Déplacement y :** | Positif = vers le bas, comme sur la page. | −10000 à 10000 mm (0 mm) |
| **Déplacement z :** | Positif = vers la caméra. | −10000 à 10000 mm (0 mm) |
| **Projette une ombre** | Le corps projette des ombres. | activé/désactivé (activé) |
| **Reçoit les ombres** | Des ombres apparaissent sur le corps. | activé/désactivé (activé) |
| **Groupe « Scène entière »** | S'applique toujours à l'ensemble de l'objet 3D. | |
| **Rotation x :** | Fait pivoter toute la scène autour de son centre, directions comme ci-dessus. | −360 à 360° (0° ; solides de base sauf la sphère −20°) |
| **Rotation y :** | comme ci-dessus | −360 à 360° (0° ; solides de base sauf la sphère 30°) |
| **Rotation z :** | comme ci-dessus | −360 à 360° (0°) |
| **Les corps projettent des ombres les uns sur les autres** | Les corps s'ombragent mutuellement. Uniquement avec plusieurs corps. | activé/désactivé (activé) |

Sous l'onglet figure la remarque : avec l'outil **Pivoter en 3D** (**Effets > 3D > Pivoter en 3D**), vous faites pivoter la scène et les corps directement à la souris.

**Onglet Matériau**

Les champs s'appliquent aux parties des corps choisis sous **Corps :** et **Partie :**. Une partie a sa propre forme et son propre matériau : dans un groupe, chaque objet devient une partie, dans un texte chaque couleur, dans les modèles 3D chaque groupe de matériaux.

| Champ | Effet | Plage (par défaut) |
|---|---|---|
| **Partie :** | **Toutes les parties** ou une partie isolée (**Partie 1**, **Partie 2** … ou son nom). Ne peut être choisi que si un corps isolé avec plusieurs parties est choisi sous **Corps :**. | (Toutes les parties) |
| **Groupe « Bibliothèque »** | Matériaux prêts à l'emploi : matériaux calculés (nets à toutes les tailles, aperçu sous forme de sphère calculée) et matériaux photo. | |
| Catégorie (liste déroulante) | N'affiche qu'une catégorie, p. ex. Bois, Pierre, Mur, Sol, Métal, Tissu et cuir, Plastique et peinture, Nature, Divers. | **Tous** et les catégories existantes (Tous) |
| Champ de recherche **Rechercher** | Filtre par nom, identifiant et source ; s'il y a plusieurs mots, ils doivent tous apparaître. | (vide) |
| Liste | Un clic applique le matériau aux parties choisies et remplace tout leur matériau. La taille du motif dépend du corps : pour les matériaux photo, 60 % de sa plus grande dimension (5 à 2000 mm), les motifs calculés en proportion. Menu contextuel : **Appliquer**, **Retirer de la bibliothèque** (uniquement les éléments téléchargés), source. L'infobulle indique la source et la licence. | |
| **Autres matériaux …** | Ouvre la boîte de dialogue **Télécharger des matériaux** (ambientCG, Poly Haven). | |
| Mention de la source | Matériaux photo et HDRI d'ambientCG et de Poly Haven, librement utilisables (CC0) ; les liens ouvrent les sites web. | |
| **Groupe « Surface »** | | |
| **Couleur :** | Couleur de base ; un clic ouvre le choix de la couleur. Si vous donnez à l'objet 3D une nouvelle couleur de remplissage, toutes les parties reçoivent cette couleur. | Champ de couleur (à la conversion, la couleur de remplissage, sans remplissage la couleur de contour ; images : blanc ; solides de base : #c83c28, un rouge) |
| **Couleur propre pour les côtés et le biseau** | Les côtés et le biseau reçoivent une couleur propre ; à l'activation, une version un peu plus sombre de la couleur. | activé/désactivé (désactivé ; images converties : activé) |
| **Couleur des côtés :** | Couleur des côtés et du biseau. Uniquement si le champ au-dessus est activé. | Champ de couleur (images converties : #ebebeb, gris clair) |
| **Brillance :** | Intensité des points de brillance. | 0 à 100 % (60 % à la conversion et pour les solides de base ; images 30 %) |
| **Rugosité :** | 0 % = lisse, plus élevé = plus mat. Dans la bibliothèque, p. ex. Chrome 2 %, Marbre blanc 6 %, Béton 85 %. | 0 à 100 % (20 %) |
| **Métal :** | 100 % = métal ; la couleur est alors celle du reflet (chrome, or, cuivre). | 0 à 100 % (0 %) |
| **Réflexion :** | Reflet net sur la surface ; dans la bibliothèque, p. ex. Jade 5 %, Marbre blanc 8 %. | 0 à 100 % (0 %) |
| **Transparence (verre) :** | Rend la partie transparente comme du verre ; Verre clair 95 %, Diamant 100 %. | 0 à 100 % (0 %) |
| **Indice de réfraction :** | Intensité avec laquelle le matériau transparent réfracte la lumière : eau 1,33, verre 1,5, cristal 1,6, diamant 2,42. Uniquement si **Transparence** est supérieure à 0. | 1,00 à 3,00 (1,50) |
| **Translucidité :** | La lumière pénètre et se diffuse à l'intérieur, comme dans le marbre, la cire, le jade ou la peau ; Cire de bougie 85 %, Jade 80 %. | 0 à 100 % (0 %) |
| **Pénétration de la lumière :** | Distance moyenne que parcourt la lumière à l'intérieur. Uniquement si **Translucidité** est supérieure à 0. | 0,05 à 500 mm (3 mm) |
| **Émission :** | La partie émet sa propre lumière. | 0 à 100 % (0 %) |
| **Brossé (brillance directionnelle) :** | Brillance en stries comme sur le métal brossé ; les stries suivent la direction x du corps. | 0 à 100 % (0 %) |
| **Dispersion (feu) :** | Décompose la lumière en couleurs dans le matériau transparent : le « feu » d'un diamant ; 100 % correspond à une différence d'indice de réfraction de 0,1 entre le bleu et le rouge. Diamant 44 %, Cristal 15 %. Uniquement si **Transparence** est supérieure à 0. | 0 à 100 % (0 %) |
| **Groupe « Motif »** | | |
| **Motif :** | Image ou motif calculé sur la surface : Aucun, Image, Carreaux, Rayures, Bois, Marbre, Bruit, Brossé, Granit, Béton, Briques, Carrelage, Hexagones, Terrazzo, Liège, Cuir, Tissu, Carbone, Martelé, Rouille, Paillettes métallisées, Planches, Tôle larmée, Crépi, Camouflage, Points, Vagues, Nuages, Lave, Écailles, Chevrons, Vannerie, Tôle perforée, Malachite. | 34 entrées (Aucun ; images converties : Image) |
| **Projection :** | Comment le motif est appliqué sur le corps : **Plane** (dans le plan de la page ; une image convertie reste disposée comme avant), **Cube**, **Cylindre**, **Sphère**, **UV (modèle)** (coordonnées d'image d'un modèle 3D). Si vous choisissez un motif calculé, **UV (modèle)** passe à **Cube**. Pas pour **Aucun**. | Plane, Cube, Cylindre, Sphère, UV (modèle) (Plane ; depuis la bibliothèque : Cube) |
| **Taille :** | Taille d'une répétition du motif. Pas pour **Aucun**. | 0,1 à 10000 mm (10 mm ; depuis la bibliothèque : selon la taille du corps) |
| **Couleur 2 :** | Deuxième couleur du motif calculé. Uniquement pour les motifs calculés (pas **Aucun** ni **Image**). | Champ de couleur (#3c3c3c) |
| **Couleur 3 :** | Troisième couleur du motif calculé ; tous les motifs ne l'utilisent pas. Uniquement pour les motifs calculés. | Champ de couleur (#141414) |
| **Relief :** | Le motif paraît en relief. Uniquement pour les motifs calculés. | 0 à 100 % (0 % ; Chêne de la bibliothèque 15 %) |
| **Profondeur de la structure :** | Intensité de la structure de surface. Uniquement pour les matériaux photo avec carte de normales. | 0 à 400 % (100 %) |

**Onglet Lumière**

Tout en haut figure la liste des lumières, chaque ligne avec un champ de couleur et p. ex. « Lumière 1 : Soleil, 135°, hauteur 50°, 90 % » (type, direction, hauteur, intensité). Le type est **Soleil**, **Lumière ponctuelle**, **Projecteur**, **Tube** ou **Surface**. Un clic choisit la lumière pour les champs en dessous. Une nouvelle scène a deux lumières : une lumière principale (soleil, direction 135°, hauteur 50°, intensité 90 %, projette des ombres) et une lumière d'appoint (direction −40°, hauteur 25°, intensité 35 %, sans ombres).

| Champ | Effet | Plage (par défaut) |
|---|---|---|
| **Ajouter une lumière** | Ajoute une lumière et la choisit : soleil, direction 45°, hauteur 35°, intensité 50 %. | |
| **Retirer** | Retire la lumière choisie. | |
| **Groupe « Lumière sélectionnée »** | Uniquement si une lumière est choisie. | |
| **Type de lumière :** | Préréglage pour la lumière choisie (voir ci-dessous) ; définit le type, la taille, l'écart, la température de couleur et l'intensité, les préréglages de soleil en outre le ciel. La liste revient ensuite sur **Choisir un préréglage …**. | Choisir un préréglage …, Projecteur de studio, Softbox, Tube néon, Éclairage LED indirect, Ampoule à incandescence, Soleil direct, Soleil par temps couvert, Soleil dans la brume, Lumière du matin, Lumière du soir |
| **Direction :** | D'où vient la lumière : 0° = de droite, puis dans le sens antihoraire. | −360 à 360° (135°) |
| **Hauteur :** | 0° = rasante, 90° = de face. | 0 à 90° (50°) |
| **Type :** | **Soleil ou lumière ponctuelle**, **Tube** (tube néon) ou **Surface** (softbox, éclairage LED indirect). Le tube et la surface se trouvent à l'écart indiqué du centre de la scène et sont tournés vers lui. Lors du passage à Tube ou Surface, un écart de 0 devient un écart de 500 mm ; un tube dont le diamètre dépasserait la moitié de la longueur reçoit 600 × 26 mm. | Soleil ou lumière ponctuelle, Tube, Surface (Soleil ou lumière ponctuelle) |
| **Écart :** | Écart par rapport au centre de la scène. 0 = **infinie (soleil)**. Une lumière ponctuelle avec écart est une sphère lumineuse (ampoule). L'intensité s'applique au centre de la scène : plus loin = même luminosité à cet endroit, mais lumière plus parallèle et ombres plus dures. Tube et surface : au moins 10 mm. | 0 à 1000000 mm (0 = infinie) |
| **Diamètre :** | Lumière ponctuelle avec écart : diamètre de la sphère lumineuse. | 1 à 100000 mm (60 mm) |
| **Longueur :** | Uniquement pour le tube : longueur. | 1 à 100000 mm (voir **Type :**, typiquement 600 mm) |
| **Diamètre :** | Uniquement pour le tube : diamètre. | 1 à 10000 mm (voir **Type :**, typiquement 26 mm) |
| **Largeur :** | Uniquement pour la surface : largeur. | 1 à 100000 mm (60 mm) |
| **Hauteur de la surface :** | Uniquement pour la surface : hauteur. | 1 à 100000 mm (60 mm) |
| **Cône de lumière :** | Lumière ponctuelle avec écart : angle d'ouverture ; au-dessus de 0, elle devient un projecteur. | 0 à 179° (0 = **tout autour**) |
| **Bord du cône adouci :** | Sur quel pourcentage du cône la lumière s'estompe. Uniquement si **Cône de lumière** est supérieur à 0. | 1 à 100 % (30 %) |
| **Couleur :** | Couleur de la lumière. | Champ de couleur (#ffffff, blanc) |
| **Température de couleur :** | Couleur de la lumière en kelvins, en plus de la couleur ; 0 = **désactivée (couleur seule)**, les valeurs inférieures à 1000 K deviennent 1000 K. Valeurs indicatives : bougie 1900 K, ampoule 2700 K, halogène 3200 K, néon 4000 K, soleil de midi 5500 K, ciel couvert 6500 K. | 0 à 20000 K, pas de 100 K (désactivée) |
| **Intensité :** | Luminosité de la lumière au centre de la scène. | 0 à 400 % (90 %) |
| **Projette une ombre** | La lumière projette des ombres. | activé/désactivé (activé) |
| **Taille du soleil :** | Uniquement pour le soleil (lumière ponctuelle sans écart) : taille du disque solaire ; plus grand = ombres plus douces. | 0 à 100 % (25 %) |
| **Groupe « Lumière ambiante »** | | |
| **Éclaircissement :** | Dans quelle mesure la lumière de l'environnement (studio photo ou ciel) éclaircit la scène. | 0 à 100 % (18 %) |

Les préréglages sous **Type de lumière :** règlent la couleur sur blanc et activent **Projette une ombre**, avec en plus :

- Lampes :
    - **Projecteur de studio** : lumière ponctuelle, écart 700 mm, diamètre 80 mm, cône de lumière 35°, bord 35 %, 5600 K, intensité 110 %
    - **Softbox** : surface 500 × 500 mm, écart 600 mm, 5600 K, intensité 95 %
    - **Tube néon** : tube de 600 mm de long, 26 mm de diamètre, écart 350 mm, 4300 K, intensité 80 %
    - **Éclairage LED indirect** : surface 1000 × 160 mm, écart 450 mm, 3200 K, intensité 70 %
    - **Ampoule à incandescence** : lumière ponctuelle, écart 400 mm, diamètre 60 mm, 2700 K, intensité 85 %
- Soleils (règlent en outre l'environnement sur **Ciel (position du soleil)** et retirent un HDRI) :
    - **Soleil direct** : taille du soleil 2 %, 5500 K, intensité 120 % ; brume 2,5, nébulosité 0 %
    - **Soleil par temps couvert** : taille 100 %, 6500 K, intensité 35 % ; brume 6, nébulosité 85 %
    - **Soleil dans la brume** : taille 40 %, 5000 K, intensité 60 % ; brume 9, nébulosité 45 %
    - **Lumière du matin** : basse depuis la gauche (direction 165°, hauteur 30°), taille 4 %, 3600 K, intensité 100 % ; brume 3, nébulosité 0 %
    - **Lumière du soir** : basse depuis la droite (direction 15°, hauteur 25°), taille 5 %, 2600 K, intensité 90 % ; brume 4,5, nébulosité 5 %

Sous l'onglet figure la remarque : avec l'outil **Pivoter en 3D**, vous faites glisser les lumières comme des soleils sur le cercle ; en maintenant la touche `Shift` enfoncée, vous modifiez leur écart (tout à l'extérieur = infiniment loin, comme le soleil).

**Onglet Scène**

| Champ | Effet | Plage (par défaut) |
|---|---|---|
| **Groupe « Caméra »** | | |
| **Écart :** | Écart de la caméra par rapport à la cible ; plus près = perspective plus marquée. Pas en projection parallèle. | 10 à 100000 mm (800 mm) |
| **Panoramique :** | Déplace la caméra latéralement autour de la cible ; positif = caméra vers la droite. | −180 à 180° (0°) |
| **Inclinaison :** | Caméra vers le haut et vers le bas ; positif = caméra vers le haut. | −89 à 89° (0°) |
| **Projection parallèle (sans point de fuite)** | Image sans point de fuite : les arêtes parallèles restent parallèles. | activé/désactivé (désactivé) |
| **Ouverture (profondeur de champ) :** | Diamètre d'ouverture ; au-dessus de 0, seul le plan de netteté est net, l'image devient floue devant et derrière. Pas en projection parallèle. | 0 à 200 mm (0 = pas de profondeur de champ) |
| **Plan de netteté :** | Position du plan net devant (−) ou derrière (+) la cible. Uniquement si **Ouverture** est supérieure à 0. | −5000 à 5000 mm (0 mm) |
| **Halo lumineux :** | Les zones claires débordent sur leur entourage. | 0 à 200 % (20 %) |
| **Filtre étoile :** | Rayons en étoile sur les points de brillance. | 0 à 200 % (0 %) |
| **Groupe « Environnement »** | Ce qui se reflète dans la scène et l'éclaire de tous côtés. | |
| **Sans HDRI (studio photo ou ciel)** | Bouton : retire le HDRI ; au lieu d'une photo d'environnement, un studio photo calculé avec softbox ou un ciel selon la position du soleil. | |
| Catégorie, champ de recherche **Rechercher**, liste | Environnements HDRI (photos panoramiques) ; choix et recherche comme dans l'onglet **Matériau**, catégories p. ex. Studio, Extérieur, Intérieur. Un clic définit le HDRI ; il se reflète et éclaire la scène. | (aucun HDRI) |
| **Autres HDRI …** | Ouvre la boîte de dialogue **Télécharger des environnements HDRI** (Poly Haven). | |
| **Rotation :** | Fait pivoter le HDRI autour de l'axe perpendiculaire à la page. Uniquement avec un HDRI. | −360 à 360° (0°) |
| **Intensité :** | Luminosité du HDRI. Uniquement avec un HDRI. | 0 à 1000 % (100 %) |
| **Sans HDRI :** | **Studio photo** ou **Ciel (position du soleil)** ; la position du soleil est donnée par le premier soleil parmi les lumières. Uniquement sans HDRI. | Studio photo, Ciel (position du soleil) (Studio photo) |
| **Brume :** | Uniquement pour le ciel : 2 = clair, 10 = brumeux. | 2,0 à 10,0 (3,0) |
| **Nébulosité :** | Uniquement pour le ciel. | 0 à 100 % (0 %) |
| **Murs :** | Uniquement pour le studio photo : couleur des murs. | Champ de couleur (#70747e, gris) |
| **Sol :** | Uniquement pour le studio photo : couleur du sol. | Champ de couleur (#e2e5ec, gris clair) |
| **Groupe « Page »** | La page se trouve comme un sol sous le point le plus bas des corps. | |
| **Projeter une ombre sur la page** | Les corps projettent une ombre sur la page. | activé/désactivé (activé) |
| **Opacité :** | Opacité de cette ombre. Uniquement si le champ au-dessus est activé. | 0 à 100 % (55 %) |
| **Distance à la page :** | La page se trouve autant de mm sous le point le plus bas. Uniquement si **Projeter une ombre sur la page** est activé. | 0 à 1000 mm (0 mm) |
| **Groupe « Calcul »** | | |
| **Qualité :** | **Brouillon** : 1 échantillon par pixel, 3 rebonds de lumière, sans occlusion ambiante. **Normale** : 16 échantillons, 6 rebonds de lumière. **Élevée** : 64 échantillons, 10 rebonds de lumière. Dans la vue, TANGENTA calcule quatre fois plus d'échantillons et affine l'image progressivement. | Brouillon, Normale, Élevée (Normale) |
| **Groupe « Impression et exportation »** | Voir aussi [La 3D à l'impression et à l'exportation](#print-3d). | |
| **Sortie :** | **Matriciel haute résolution** : l'image calculée dans la résolution de sortie. **Vectoriel simplifié** : des surfaces planes ombrées selon la lumière au lieu d'une image, l'ombre en paliers ; uniquement pour des scènes opaques et non réfléchissantes sans verre, feu ni profondeur de champ, sinon c'est l'image qui est sortie. | Matriciel haute résolution, Vectoriel simplifié (Matriciel haute résolution) |
| **Résolution maximale :** | PDF, SVG et EPS calculent l'image 3D à cette résolution, les imprimantes et les images de résolution inférieure à la leur. À 600 dpi, plus aucun pixel n'est visible à l'impression. Uniquement pour **Matriciel haute résolution**. | 72 à 2400 dpi, pas de 100 (600 dpi) |
| **Échantillons :** | Échantillons par pixel pour l'impression et l'exportation ; plus = ombres douces et verre plus calmes, mais calcul plus long. 0 = **selon la qualité**. Uniquement pour **Matriciel haute résolution**. | 0 à 4096, pas de 16 (selon la qualité) |
| **Bords en tracé vectoriel (nets à tout agrandissement)** | Dans le PDF, le SVG et à l'impression, les corps sont découpés selon leur contour en tracé vectoriel ; les ombres sur la page et le halo restent doux. Uniquement pour **Matriciel haute résolution**. | activé/désactivé (activé) |

Sous l'onglet figure la remarque : vous choisissez la méthode de calcul (carte graphique ou processeur) sous **Outils > Options > Global > 3D**.

Pour en savoir plus : [La 3D à l'impression et à l'exportation](#print-3d), [Télécharger des matériaux et des environnements](#dlg-material-download), [3D réelle](#docker-3d).

### Télécharger des matériaux et des environnements {#dlg-material-download}

Dans la bibliothèque de matériaux du menu fixe **3D**, **Autres matériaux …** ou **Autres HDRI …** (pour les environnements) récupèrent des surfaces supplémentaires sur Internet. La boîte de dialogue s'appelle **Télécharger des matériaux** ou **Télécharger des environnements HDRI**.

| Champ | Effet |
|---|---|
| **Source :** | **ambientCG** (matériaux uniquement) ou **Poly Haven** ; tous les contenus sont librement utilisables (CC0) |
| Champ de recherche et **Rechercher** | mot-clé en anglais, p. ex. wood, marble, metal ou studio, sunset, forest |
| Liste | les résultats avec miniature ; sélectionnez-en un ou plusieurs |
| **Charger plus** | récupère d'autres résultats |
| **Résolution :** | **1K**, **2K** ou **4K** : 1K suffit pour la plupart des objets sur la page, 4K pour les grandes surfaces à l'impression |
| **Télécharger** | télécharge les éléments sélectionnés et les place dans la bibliothèque |

Une barre indique la progression, le résultat figure en dessous. Dans le menu contextuel de la bibliothèque, **Retirer de la bibliothèque** retire un élément téléchargé ; la source figure dans l'infobulle.

### La 3D à l'impression et à l'exportation {#print-3d}

À l'écran, vous voyez l'objet 3D en résolution d'écran. À l'impression et lors de l'exportation en PDF, SVG, EPS ou image, TANGENTA le recalcule aussi finement que la sortie l'exige – à l'impression, aucun pixel n'est visible :

- **PDF, SVG et EPS** reçoivent l'image dans la **Résolution maximale** de la scène (600 dpi par défaut). Les **imprimantes** et les **images** (PNG, JPEG, TIFF …) reçoivent leur propre résolution, au plus celle de la scène.
- **Bords en tracé vectoriel** : dans les PDF, SVG, EPS et à l'impression, les corps sont découpés selon leur contour en tracé vectoriel. Le bord contre la page reste donc net à tout agrandissement. Les ombres sur la page, le halo et les flammes ne font pas partie du contour : ils restent doux et ne sont pas coupés. Avec la profondeur de champ (ouverture), les bords sont volontairement flous ; il n'y a alors pas de découpe.
- Les grandes images sont calculées en tuiles et écrites dans le PDF sous forme de plusieurs images ; la mémoire de travail reste ainsi faible, même à 1200 dpi et plus. Les objets très grands sont limités à 400 mégapixels au plus.
- Pendant le calcul, une fenêtre affiche la progression ; **Annuler** arrête l'impression ou l'exportation sans écrire de fichier à moitié.
- Le résultat est mémorisé : une deuxième exportation de la même scène dans la même résolution ne recalcule rien.

Vous trouvez les réglages dans le menu fixe **3D**, onglet **Scène**, groupe **Impression et exportation** :

| Champ | Effet |
|---|---|
| **Sortie** | **Matriciel haute résolution** : l'image calculée comme ci-dessus. **Vectoriel simplifié** : uniquement des surfaces vectorielles, voir ci-dessous |
| **Résolution maximale** | résolution de l'image 3D dans les PDF, SVG et EPS, limite supérieure pour les imprimantes et les images (72 à 2400 dpi) |
| **Échantillons** | échantillons par pixel pour l'impression et l'exportation ; **selon la qualité** reprend le niveau de qualité de la scène. Davantage d'échantillons rendent les ombres douces et le verre plus calmes, mais prennent plus de temps. |
| **Bords en tracé vectoriel** | découper les corps selon leur contour (désactivé : l'image 3D est sortie sans modification) |

Astuce : pour les affiches et les grands tirages, 600 dpi suffisent généralement ; le bord net vient du tracé vectoriel, pas de la résolution.

**Vectoriel simplifié** sort l'objet 3D entièrement sans image : les corps se décomposent en faces de même orientation, chaque face est ombrée d'une seule couleur selon les lumières de la scène, et les faces voisines de même couleur sont réunies. Les côtés plats deviennent ainsi une surface chacun, les arrondis deviennent des bandes. L'ombre sur la page devient trois paliers semi-transparents. Cela convient aux traceurs de découpe, à la sérigraphie, aux logos et aux fichiers qui doivent rester petits. Les reflets, les points de brillance, les détails fins des motifs et les ombres que les corps projettent les uns sur les autres manquent. Les scènes avec du verre, des reflets, du feu ou de la profondeur de champ ne peuvent pas être sorties en vectoriel ; elles restent sorties sous forme d'image. À l'écran, la vue calculée reste affichée.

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

## Biseau {#dlg-bevel}

**Effets > Biseau …** donne à la zone sélectionnée un bord éclairé en trois dimensions.

| Champ | Effet |
|---|---|
| **Style :** | **Aucun**, **Bord adouci** ou **Relief** |
| **Décalage :** | **Jusqu'au centre** ou une **Distance :** fixe en mm depuis le bord |
| **Intensité :** | force de la lumière et de l'ombre |
| **Direction de la lumière :** | direction d'où vient la lumière (0 à 360°) |
| **Hauteur de la lumière :** | hauteur de la lumière (1 à 89°) |

## SuperClip {#superclip}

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

## QR-facture suisse {#dlg-qrbill}

**Édition > QR-facture suisse …** place la section paiement avec le récépissé au bord inférieur de la page : 210 × 105 mm, récépissé 62 mm, section paiement 148 mm, Swiss QR Code 46 × 46 mm avec croix suisse, tailles de police et titres exactement selon les prescriptions de SIX (Implementation Guidelines 2.4, Style Guide 1.1). Tout est vectoriel : le code QR reste net à l'impression, et dans le PDF le texte est un vrai texte, que l'on peut rechercher. Un double-clic sur la QR-facture ou **Modifier la QR-facture …** dans la barre de propriétés rouvre la boîte de dialogue.

| Onglet | Contenu |
|---|---|
| **Créancier** | case **Créancier depuis les options** avec les boutons **Saisir dans les options …**, **Reprendre des options** et **Enregistrer dans les options** (voir ci-dessous) ; groupe **Compte et adresse** : **IBAN :** (IBAN ou QR-IBAN de Suisse ou du Liechtenstein), nom, rue et numéro, NPA et localité, pays – tels que le compte est libellé à la banque |
| **Débiteur** | groupe **Payable par** : adresse du payeur ; laissée vide, elle donne un champ à remplir à la main |
| **Montant et référence** | groupe **Montant et monnaie** : **Monnaie :** CHF ou EUR, **Montant :** (laisser vide si le payeur l'inscrit lui-même) ; groupe **Référence** : **Type de référence :** et **Référence :** |
| **Communication** | **Communication :** (par exemple le numéro de facture), **Infos facture :** (informations de facture pour la comptabilité, commencent par `//`) ; groupe **Procédures alternatives** : jusqu'à deux (par exemple eBill) |
| **Apparence** | **Langue :**, **Police :** (Arial, Helvetica, Frutiger ou Liberation Sans), **Lignes de séparation :**, fond blanc |

À droite, la boîte de dialogue affiche l'aperçu de la section paiement et, en dessous, ce qui manque encore ou n'est pas correct. Chaque champ est vérifié dès la saisie : un champ erroné ou manquant reçoit un cadre rouge et, à son extrémité, un signe rouge dont l'info-bulle indique la raison ; un IBAN valable reçoit une coche verte. Si la QR-facture est valable, la boîte de dialogue indique la version et la taille du code QR.

### Créancier depuis les options

Le mieux est de saisir une seule fois le compte et l'adresse de votre entreprise sous **Outils > Options > Global > QR-facture** (voir [Options](13-anpassen.md#dlg-options-qrbill)). Une QR-facture avec **Créancier depuis les options** affiche et imprime alors ces données ; dans la boîte de dialogue, les champs sont bleus et verrouillés. Si vous modifiez les options plus tard (nouvelle adresse, autre compte), toutes ces QR-factures suivent immédiatement.

- Les QR-factures nouvellement insérées ont la case cochée dès qu'un compte ou une adresse figure dans les options. Le modèle de facture fourni utilise lui aussi les données des options.
- Si les options sont vides, la QR-facture affiche à la place du code QR « Créancier manquant – Outils › Options › Global › QR-facture ». La barre d'état signale la même chose après l'ouverture du document et tant que la QR-facture est sélectionnée. Dans la boîte de dialogue, **Saisir dans les options …** ouvre directement la bonne page ; la boîte de dialogue affiche ensuite les nouvelles données.
- Les images d'aperçu des modèles fournis sont créées sans vos données : à la place du code QR figure un **Spécimen** gris.
- **Reprendre des options** insère les données des options comme données fixes de cette seule QR-facture. La case reste décochée ; les modifications ultérieures des options ne s'appliquent pas à elle.
- **Enregistrer dans les options** enregistre le compte et l'adresse de cette QR-facture dans les options et coche la case. Le bouton est grisé tant que la case est cochée, tant que les données sont incomplètes ou non valables (« Saisissez d’abord des données valables ») et lorsque exactement ces données figurent déjà dans les options (« Les options contiennent déjà ces données ») ; l'info-bulle du bouton en indique chaque fois la raison. De même, **Reprendre des options** est grisé tant que les options ne contiennent rien.
- Décocher la case : la QR-facture utilise de nouveau ses propres données ; si elle n'en avait pas, celles des options restent comme données propres. Ce réglage se trouve aussi dans la barre de propriétés.

**Transmettre des documents :** à l'enregistrement, TANGENTA écrit une copie des données utilisées dans le fichier ; le PDF et l'impression les contiennent de toute façon, dans la section paiement comme dans le code QR. Si quelqu'un ouvre le fichier `.vek` sur un autre ordinateur, voici ce qui s'applique :

| Sur l'autre ordinateur | La QR-facture affiche |
|---|---|
| case cochée, les options y contiennent des données | les données des options de **cet** ordinateur – elles sont prioritaires |
| case cochée, les options y sont vides | la copie enregistrée, donc la même facture que chez l'expéditeur |
| case décochée | toujours les données propres de la QR-facture, les options ne comptent pas |

Si une facture doit rester exactement telle quelle chez le destinataire (par exemple pour une comptabilité qui établit elle-même des QR-factures), décochez **Créancier depuis les options** avant de la transmettre.

### Montant tiré d'un tableau {#dlg-qrbill-cell}

À côté de chaque champ se trouve un symbole de tableau (**Depuis un tableau …**). Il ouvre une vue d'ensemble des tableaux du document ; cliquez sur la cellule dont la valeur va dans la QR-facture. Pour le montant, le dernier nombre de la colonne de droite est déjà choisi – en général le total. Le champ indique alors en bleu de quel tableau et de quelle cellule provient la valeur.

La boîte de dialogue **Valeur depuis un tableau** affiche en haut, sous **Tableau :**, les tableaux du document et en dessous les cellules du tableau choisi. Cliquez sur la cellule ; sous le tableau figurent son adresse et sa valeur, par exemple « Cellule D7 : … ». **OK** ou un double-clic la reprend. Si le document ne contient aucun tableau, la boîte de dialogue le signale et **OK** reste grisé.

Si vous modifiez ensuite une quantité ou un prix dans le tableau, le tableau recalcule le total, et le montant et le code QR suivent immédiatement. Le symbole à côté d'un champ lié supprime de nouveau le lien. Si le tableau est supprimé, la QR-facture affiche un avertissement à la place du code QR.

### Publipostage et champs de date

Tous les champs peuvent contenir des champs de publipostage comme `{Nom}` ou `{Montant}`. **Fichier > Publipostage …** insère les valeurs pour chaque enregistrement – chaque facture reçoit ainsi son propre code QR avec le bon montant et le bon payeur. Sans enregistrement, la QR-facture indique quels champs n'ont pas encore de valeur. Les champs de date comme `[YY][MM][DD]` sont remplis par TANGENTA à l'ouverture d'un modèle, y compris dans la QR-facture.

### Règles vérifiées par TANGENTA

- L'IBAN doit commencer par CH ou LI, comporter 21 caractères et avoir le bon chiffre de contrôle.
- Une **QR-IBAN** (établissement 30000–31999) ne va qu'avec la **référence QR** (QRR, 27 chiffres avec chiffre de contrôle) et uniquement en CHF. Un IBAN ordinaire va avec la **Creditor Reference** (SCOR, commence par RF) ou **sans référence** (NON). **Ajouter le chiffre de contrôle** complète un numéro de facture pour en faire une référence valable.
- Les adresses sont structurées : nom, NPA, localité et pays sont obligatoires (nom 70 caractères au plus, localité 35 au plus).
- La communication et les informations de facture ont ensemble 140 caractères au plus ; sont autorisés les lettres latines avec accents, les chiffres et les signes de ponctuation usuels, mais pas les guillemets typographiques ni les tirets typographiques.
- Le montant est compris entre 0.01 et 999 999 999.99 ; 0.00 uniquement avec la communication « NE PAS UTILISER POUR LE PAIEMENT ».

Une QR-facture non valable affiche à la place du code QR un cadre rouge avec les raisons, à l'écran comme à l'impression. **Partager en PDF** la signale comme problème dans le contrôle en amont, de même qu'une QR-facture mise à l'échelle : elle doit être imprimée en taille originale.

### Apparence

| Réglage | Effet |
|---|---|
| **Langue :** | **Langue de la page** reprend la langue du document ou de la version linguistique de la page (sinon celle de l'interface) ; ou une langue fixe : allemand, français, italien, anglais, romanche |
| **Lignes de séparation :** | **Sans lignes de séparation** pour le papier prédécoupé ; **avec ciseaux** ou **avec la mention « A détacher avant le versement »** si la facture est envoyée en PDF |
| **Fond blanc** | masque les couleurs et les images sous la section paiement |

La langue, la monnaie, les lignes de séparation, la police et le fond se changent aussi directement dans la barre de propriétés, de même qu'un montant fixe.

> **Astuce :** Le modèle fourni **Facture et offre (avec section paiement QR)** (Fichier > Nouveau à partir d’un modèle …, catégorie Bureau) contient une QR-facture dont le montant est lié au total du tableau des positions. Le compte et l'adresse proviennent des options, le payeur est un exemple.

### Pas à pas : facture avec section paiement QR {#qrbill-steps}

1. **Remplir les options :** **Outils > Options …**, page **Global > QR-facture**. Saisissez le compte (IBAN ou QR-IBAN), le nom, la rue, le numéro, le NPA, la localité et le pays – exactement tels que le compte est libellé à la banque. TANGENTA vérifie chaque champ immédiatement ; « ✔ Complet et valable » signifie que tout est correct. Enregistrez avec **OK**. Cette étape n'est nécessaire qu'une seule fois.
2. **Choisir le modèle :** **Fichier > Nouveau à partir d’un modèle …**, catégorie **Bureau**, modèle **Facture et offre (avec section paiement QR)**. La section paiement en bas de la facture affiche déjà votre compte et votre adresse. L'en-tête, la ligne d'expéditeur et le pied de page sont du texte ordinaire : remplacez-y l'exemple par vos données.
3. **Payeur et montant :** un double-clic sur la section paiement ouvre la boîte de dialogue. Dans l'onglet **Débiteur**, saisissez l'adresse du client, et sous **Communication** le numéro de facture. Le montant est lié au total du tableau des positions : si vous modifiez des quantités ou des prix dans le tableau, le montant et le code QR suivent. Avec une QR-IBAN, choisissez sous **Montant et référence** le type de référence **Référence QR** et faites du numéro de facture une référence valable avec **Ajouter le chiffre de contrôle**.
4. **Vérifier :** sous l'aperçu doit figurer « La QR-facture est valable ». Les champs rouges et le signe rouge en fin de champ indiquent ce qui manque encore ou n'est pas correct.
5. **PDF ou impression :** **Fichier > Partager en PDF …** pour l'envoi par e-mail, **Fichier > Imprimer …** pour le papier. Le contrôle en amont signale une QR-facture non valable ou mise à l'échelle.

> **Attention :**
>
> - **Perforation :** pour le papier perforé, choisissez sous **Apparence** « Sans lignes de séparation ». Pour le PDF et les impressions sur papier ordinaire, les lignes de séparation sont nécessaires (« avec ciseaux » ou « avec mention »), afin que le payeur puisse détacher proprement la section paiement.
> - **Papier et imprimante :** imprimez toujours en taille originale (100 %, pas « Ajuster à la page »), sur du papier A4 blanc ; la section paiement se trouve au bord inférieur de la page et ne doit être ni déplacée ni mise à l'échelle.
> - **QR-IBAN uniquement avec référence QR :** une QR-IBAN (établissement 30000–31999) ne va qu'avec la référence QR et uniquement en CHF ; un IBAN ordinaire va avec la Creditor Reference ou sans référence.

## Photomosaïque et pointillisme {#dlg-mosaic}

**Effets > Photomosaïque …** reconstruit une image sélectionnée à partir des images d'un dossier, et **Effets > Pointillisme …** la reconstruit sous forme de grille vectorielle de cercles, de carrés ou d'une deuxième forme sélectionnée. Les effets sous **Effets > Ajuster** et **Effets > Correction** agissent sur les images ; le chapitre [Bitmaps](08-bitmaps.md#dlg-color-corrections) les décrit.

### Photomosaïque {#dlg-photo-mosaic}

**Effets > Photomosaïque …** (une image sélectionnée) :

| Champ | Effet |
|---|---|
| **Bibliothèque d'images :** | dossier contenant les images des vignettes (**Parcourir …**) ; en dessous figure le nombre d'images trouvées |
| **Colonnes :**, **Lignes :** | nombre de vignettes ; **Auto** pour les lignes donne des cellules carrées d'après les proportions |
| **Ajustement des couleurs :** | rapproche les vignettes de la couleur de l'original |
| **Répétitions :** | nombre maximal d'apparitions d'une même image (**Illimité** = sans limite) |
| **Pas d'images identiques côte à côte** | évite que des vignettes identiques soient voisines |
| **Sortie :** | **Groupe d'images** (chaque vignette est une image distincte) ou **Image unique** |
| **Résolution des vignettes :** | largeur d'une vignette en pixels |
| **Remplacer l'original** | l'image de départ est remplacée par la mosaïque |

L'aperçu montre la mosaïque ; il s'agrandit avec la fenêtre. Plus le dossier contient d'images et plus leurs couleurs sont variées, plus la mosaïque reproduit fidèlement l'original.

### Pointillisme {#dlg-pointillize}

**Effets > Pointillisme …** (une image sélectionnée, plus un deuxième objet pour **Forme personnalisée**) :

| Champ | Effet |
|---|---|
| **Forme :** | **Cercle**, **Carré** ou **Forme personnalisée** (sélectionnez un deuxième objet en plus de l'image ; sa forme est utilisée) |
| **Méthode :** | **Couleur**, **Taille selon la luminosité** ou **Couleur et taille** |
| **Pas de la grille :** | distance entre les points de la grille (densité) |
| **Échelle :**, **Taille minimale :** | taille des formes en % du pas de la grille, ou plus petite forme lors de la modulation de taille |
| **Angle de la grille :**, **Rotation des formes :** | angle de la grille et des différentes formes |
| **Décalage aléatoire :** | décalage aléatoire des points en % du pas de la grille |
| **Limiter les couleurs :** | nombre de couleurs (**Toutes** = sans limite) |
| **Couleur :** | couleur des formes avec la méthode **Taille selon la luminosité** |
| **Grandes formes dans les zones claires** | inverse la modulation de taille (pas avec la méthode **Couleur**) |
| **Résultat :** | **Objets individuels**, **Un groupe par couleur** ou **Un objet par couleur** |
| **Conserver l'original** | l'image reste sous la grille |
