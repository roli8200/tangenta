# Modifier des objets

Ce chapitre montre comment sélectionner, déplacer, mettre à l'échelle, faire pivoter et ordonner des objets, comment les aligner, les grouper et les combiner en nouvelles formes, et comment modifier des courbes nœud par nœud.

## Sélectionner

La plupart des commandes agissent sur la sélection. Vous sélectionnez avec l'outil [Sélecteur](03-werkzeuge.md#tool-pick).

| Action | Effet |
|---|---|
| clic sur un objet | le sélectionne |
| `Shift`+clic | ajoute un objet à la sélection ou l'en retire |
| glisser dans une zone vide | cadre de sélection : sélectionne les objets qui s'y trouvent entièrement |
| `Shift`+glisser dans une zone vide | complète la sélection avec le cadre |
| `Ctrl+A` | **Édition > Tout sélectionner > Tout sélectionner** |
| `Esc` ou clic dans une zone vide | annule la sélection |

Sous **Édition > Tout sélectionner**, vous trouvez aussi **Texte** (tous les objets texte) et **Nœuds** (tous les nœuds de la courbe en cours de modification avec l'outil Forme). **Édition > Rechercher et remplacer > Rechercher des objets …** sélectionne des objets selon leurs propriétés.

La barre d'état indique ce qui est sélectionné. Les objets verrouillés affichent de petits cadenas au lieu des poignées.

### Rechercher des objets {#dlg-find-objects}

**Édition > Rechercher et remplacer > Rechercher des objets …** sélectionne tous les objets de la page qui correspondent aux critères :

| Champ | Effet |
|---|---|
| **Type :** | **Tous les types**, **Rectangles**, **Ellipses**, **Polygones et étoiles**, **Courbes**, **Texte**, **Images**, **Groupes**, **Tableaux** ou **Clones et symboles** |
| **Le nom contient :** | uniquement les objets dont le nom (Gestionnaire d'objets) contient ce texte ; les majuscules et les minuscules ne comptent pas |
| **Même remplissage que l'objet sélectionné** | uniquement les objets ayant exactement le même remplissage que l'objet sélectionné en premier |
| **Même contour que l'objet sélectionné** | la même chose pour la couleur et la largeur du contour |

**Sélectionner** remplace la sélection par les objets trouvés ; la barre d'état indique combien d'objets ont été trouvés. Pour les deux conditions « Même … », sélectionnez d'abord un objet de référence.

## Transformer

<!-- Image: selection in scale mode and in rotate/skew mode -->

### Déplacer

- Faites glisser l'objet. `Ctrl` limite le mouvement à l'horizontale ou à la verticale.
- Pendant le glissement, l'original reste en place et la nouvelle position apparaît sous forme de contour bleu. Une étape d'annulation n'est créée qu'au relâchement.
- Pendant le déplacement, la sélection s'aligne sur les nœuds, les centres, les bords, les repères et la page (voir [Alignement magnétique](#snapping)).
- Saisissez des valeurs exactes dans **Position x (centre)** et **Position y (centre)** dans la barre de propriétés.

### Décaler avec les touches fléchées

| Touche | Effet |
|---|---|
| touche fléchée | décale de la distance de décalage de la page (par défaut 0.1 mm) |
| `Shift`+touche fléchée | super-décalage : un multiple de la distance |
| `Ctrl`+touche fléchée | micro-décalage : une fraction de la distance |

Définissez la distance dans la barre de propriétés lorsque rien n'est sélectionné : **Distance de décalage (touches fléchées)**. Définissez les facteurs du super-décalage et du micro-décalage (par défaut ×2 et ÷2) sous **Outils > Options …**, page **Règles**, dans **Super décalage (Maj)** et **Micro décalage (Ctrl)**. Les touches fléchées ne fonctionnent que lorsque la zone de dessin a le focus.

### Mettre à l'échelle et étirer

- Faites glisser une **poignée d'angle** : mise à l'échelle proportionnelle.
- Faites glisser une **poignée latérale** : uniquement plus large/plus étroit ou plus haut/plus bas.
- `Shift` : à partir du centre. `Ctrl` : par pas de 100 %.
- Valeurs exactes : **Largeur**, **Hauteur**, **Échelle horizontale**, **Échelle verticale** dans la barre de propriétés. Avec **Conserver les proportions**, les deux directions changent ensemble. Une échelle en pourcentage se rapporte à la taille actuelle ; ensuite, le champ revient à 100 %.

### Faire pivoter et incliner

1. Cliquez une seconde fois sur l'objet sélectionné. Les poignées deviennent des doubles flèches et le centre de rotation ⊙ apparaît au milieu.
2. Faites glisser une **poignée d'angle** pour faire pivoter (`Ctrl` : pas de 15°), ou une **poignée latérale** pour incliner.
3. Vous pouvez auparavant faire glisser le centre de rotation ⊙ à un autre endroit.

Un nouveau clic revient à la mise à l'échelle. Vous pouvez aussi saisir l'angle directement dans **Angle de rotation (sens antihoraire)**. Pour faire pivoter, appliquer un miroir, mettre à l'échelle et incliner librement autour d'un point quelconque, utilisez l'outil [Transformation libre](03-werkzeuge.md#tool-transform).

### Appliquer un miroir

- Boutons **Miroir horizontal** et **Miroir vertical** dans la barre de propriétés ou dans le menu **Disposition**.
- Ou faites glisser une poignée avec `Ctrl` au-delà du côté opposé (−100 %).

**Disposition > Effacer les transformations** supprime à nouveau la rotation, l'inclinaison et le miroir.

### Copier en faisant glisser

| Action | Effet |
|---|---|
| clic droit pendant le glissement (déplacement, mise à l'échelle, rotation, inclinaison) | l'original reste, une copie est créée à la nouvelle position au relâchement (une étape d'annulation) |
| `Space` pendant le glissement | dépose immédiatement une copie à la position actuelle, et vous continuez à faire glisser |
| glisser avec le bouton droit de la souris | au relâchement, un menu demande : **Déplacer ici**, **Copier ici**, **Copier le remplissage ici**, **Copier le contour ici**, **Copier toutes les propriétés ici**, **SuperClip à l'intérieur** |

### Dupliquer {#dlg-duplicate}

| Commande | Touche | Effet |
|---|---|---|
| **Édition > Dupliquer** | `Ctrl+D` | copie décalée de la distance de duplication |
| **Édition > Dupliquer sur place** | `+` du pavé numérique | copie sans décalage |
| **Édition > Duplication multiple …** | `Ctrl+Shift+D` | nombre de copies avec décalage horizontal et vertical |
| **Édition > Répéter** | `Ctrl+R` | répète la dernière commande sur la sélection actuelle |

Définissez la distance de duplication dans la barre de propriétés lorsque rien n'est sélectionné (**Distance de duplication horizontale**, **Distance de duplication verticale**).

Dans la boîte de dialogue **Duplication multiple**, saisissez le **Nombre de copies :** ainsi que le **Décalage horizontal :** et le **Décalage vertical :** ; chaque copie est décalée de cette valeur par rapport à la précédente. Pour des grilles de nombreuses copies (carrelages, motifs), les [clones en mosaïque](07-effekte.md#dlg-tiled-clones) conviennent aussi ; pour des cartes de visite sur une feuille d'impression, utilisez l'[imposition](12-dateien.md#dlg-imposition).

[Vidéo : L'outil Sélecteur – mettre à l'échelle, miroir, rotation, inclinaison, dupliquer](https://www.youtube.com/watch?v=NiArYGaMrtI)

## Menu fixe Transformations {#docker-transform}

Le menu fixe **Transformations** transforme la sélection avec des valeurs exactes. Ouvrez-le via **Disposition > Transformations** ou directement avec un raccourci :

| Page | Touche | Champs |
|---|---|---|
| Position | `Alt+F7` | H, V en mm ; **Position relative** déplace de ces valeurs au lieu de déplacer à cette position |
| Rotation | `Alt+F8` | angle en degrés (sens antihoraire) |
| Mise à l'échelle et miroir | `Alt+F9` | H, V en % ; **Miroir horizontal**, **Miroir vertical**, **Proportionnel** |
| Taille | `Alt+F10` | L, H en mm ; **Proportionnel** |
| Inclinaison | – | H, V en degrés |

<!-- Image: Transformations docker, Rotate page with reference point -->

1. Choisissez la page en haut et saisissez les valeurs.
2. Dans la grille 3×3, choisissez le **Point de référence** sur le cadre de délimitation de la sélection (par exemple l'angle autour duquel faire pivoter).
3. Saisissez un nombre sous **Copies** si vous souhaitez créer des copies. Chaque copie est transformée par rapport à la précédente ; vous créez ainsi par exemple des rangées ou des rosaces.
4. Cliquez sur **Appliquer**.

## Ordre

Modifiez l'ordre d'empilement sous **Disposition > Ordre** ou dans le menu contextuel :

| Commande | Touche |
|---|---|
| Premier plan de la page | `Ctrl+Home` |
| Arrière-plan de la page | `Ctrl+End` |
| Premier plan du calque | `Shift+Page Up` |
| Arrière-plan du calque | `Shift+Page Down` |
| Avancer d'un plan | `Ctrl+Page Up` |
| Reculer d'un plan | `Ctrl+Page Down` |
| Devant … / Derrière … | cliquez ensuite sur l'objet devant ou derrière lequel la sélection est placée (`Esc` annule) |
| Inverser l'ordre | – |

**Premier plan du calque** et **Arrière-plan du calque** sont aussi disponibles sous forme de boutons dans la barre de propriétés. Le chapitre [Pages et calques](11-seiten-ebenen.md) décrit les calques et les pages.

## Aligner et distribuer {#docker-align}

### Alignement rapide

Pour les cas les plus courants, il existe sous **Disposition > Aligner et distribuer** des commandes accessibles avec une seule touche :

| Commande | Touche |
|---|---|
| Aligner à gauche / Aligner à droite | `L` / `R` |
| Aligner en haut / Aligner en bas | `T` / `B` |
| Centrer horizontalement / Centrer verticalement | `E` / `C` |
| Centrer sur la page | `P` |
| Centrer horizontalement sur la page / Centrer verticalement sur la page | – |

La référence est l'**objet sélectionné en dernier** (dans l'ordre où vous avez cliqué). Si vous avez sélectionné avec un cadre, il s'agit de l'objet en haut à gauche. Un objet seul s'aligne sur la page.

### Boîte de dialogue Aligner et distribuer {#dlg-align}

**Disposition > Aligner et distribuer > Aligner et distribuer …** (`Ctrl+Shift+A`, également disponible sous forme de bouton dans la barre de propriétés lorsque plusieurs objets sont sélectionnés) ouvre une fenêtre avec deux onglets. Elle reste ouverte ; **Appliquer** agit toujours sur la sélection actuelle.

![Boîte de dialogue Aligner et distribuer, onglet Aligner](img/dlg-align.png)

- Onglet **Aligner** : **Gauche**, **Centré** ou **Droite** et **Haut**, **Milieu** ou **Bas**. Sous **Aligner les objets sur :**, choisissez la référence : **Objets actifs**, **Bord de la page**, **Centre de la page**, **Grille** ou **Point spécifié** (avec x et y en mm). **Pour le texte :** est réglé sur **Cadre de sélection** : le texte est aligné selon son cadre de délimitation.
- Onglet **Distribuer** : horizontalement **Gauche**, **Centré**, **Espacement**, **Droite**, verticalement **Haut**, **Milieu**, **Espacement**, **Bas**. **Espacement** crée des intervalles égaux entre les objets. Sous **Distribuer sur**, choisissez **Étendue de la sélection** (entre les objets les plus éloignés) ou **Étendue de la page** (sur toute la page).

## Grouper et combiner

| Commande (menu Disposition) | Touche | Effet |
|---|---|---|
| Grouper | `Ctrl+G` | réunit la sélection en un groupe ; les objets restent indépendants |
| Dissocier | `Ctrl+U` | dissout le groupe sélectionné |
| Dissocier tout | – | dissout aussi les groupes imbriqués |
| Fusionner | `Ctrl+L` | transforme plusieurs objets en une courbe comportant plusieurs sous-tracés |
| Séparer | `Ctrl+K` | divise une courbe en ses sous-tracés |

`Ctrl+K` sépare aussi le mélange, le contour, l'extrusion et l'ombre bloc de l'objet source. Le texte artistique se divise en lignes, une ligne seule en mots, un mot seul en caractères ; le texte reste du texte et reste en place.

## Verrouiller

- **Disposition > Verrouiller l'objet** : l'objet peut être sélectionné, mais ne peut plus être déplacé ni modifié. Il affiche de petits cadenas au lieu des poignées.
- **Disposition > Déverrouiller l'objet** supprime le verrouillage de la sélection, **Déverrouiller tous les objets** celui de tous les objets.

Le menu contextuel affiche toujours celui des deux éléments qui convient.

## Liens et texte de remplacement {#links}

Un **lien** rend un objet ou un passage de texte cliquable dans le PDF : une page web, une adresse e-mail, un numéro de téléphone ou une autre page du document. Une invitation mène ainsi directement à l'inscription, une offre à la boutique en ligne. Un **texte de remplacement** décrit en une phrase une image ou une illustration pour les personnes qui ne voient pas ce qu'elle montre ; les lecteurs d'écran le lisent à voix haute.

| Où | Lien | Texte de remplacement |
|---|---|---|
| Menu | **Édition > Lien …** | **Édition > Texte de remplacement …** |
| Menu contextuel (clic droit sur l'objet) | **Lien …** | **Texte de remplacement …** |
| Pendant la saisie (clic droit dans le texte) | **Lien …** pour le passage sélectionné | – |
| Clavier | `Ctrl+H` (« H » comme hyperlien), dans les deux perspectives, pendant la saisie pour le passage sélectionné | – |
| Menu fixe [Propriétés de l'objet](05-fuellung-kontur.md#docker-properties) | champ **Lien :** | champ **Texte de remplacement :** |

Si vous survolez un objet lié avec la souris, l'info-bulle affiche l'adresse. Pendant la saisie, les passages liés sont soulignés d'un fin pointillé bleu ; ce trait n'apparaît qu'à l'écran, pas à l'impression.

### Insérer un lien {#dlg-link}

1. Sélectionnez l'objet ou, pendant la saisie, sélectionnez le texte. Sans sélection, TANGENTA prend le lien sous le curseur ou le mot au curseur.
2. Choisissez **Lien …** (ou `Ctrl+H`).
3. Choisissez le type et saisissez l'adresse, puis cliquez sur **OK**.

| Type | Saisie | Enregistré sous |
|---|---|---|
| **Site web** | `www.exemple.ch` ou une adresse complète | `https://www.exemple.ch` (si `https://` manque, TANGENTA l'ajoute) |
| **E-mail** | `nom@exemple.ch` | `mailto:nom@exemple.ch` |
| **Téléphone** | `+41 71 123 45 67` (espaces, `-`, `/` et parenthèses autorisés) | `tel:+41711234567` |
| **Page du document** | la page choisie dans la liste | saut vers cette page |

Sous le champ figure ce qui sera enregistré ou, en rouge, la raison pour laquelle la saisie n'est pas valable ; **OK** n'est possible qu'avec une adresse valide. Si vous tapez une adresse e-mail ou un numéro de téléphone sous **Site web**, TANGENTA reconnaît lui-même le bon type. TANGENTA n'accepte jamais d'autres types d'adresses (par exemple `javascript:` ou `file:`).

Pour du texte, **Souligner le texte lié** est présélectionné, afin que l'on voie dans le PDF où cliquer. Si vous continuez à taper à la fin d'un lien, le nouveau texte n'en fait plus partie.

**Supprimer le lien** apparaît lorsqu'un lien existe déjà ; pour du texte, son soulignement disparaît aussi. Chaque modification est une étape pour **Annuler**.

Avec l'option **Créer automatiquement les liens hypertexte** de la [Correction rapide](20-optionen.md#opt-text-quickcorrect), les adresses web (`www.…`, `https://…`) et les adresses e-mail deviennent des liens dès la saisie, dès qu'elles sont suivies d'une espace ou d'une fin de paragraphe.

### Texte de remplacement {#dlg-alt-text}

1. Sélectionnez l'image ou l'illustration.
2. Choisissez **Texte de remplacement …**.
3. Décrivez en une phrase ce que l'on voit, puis cliquez sur **OK**.

À gauche de la boîte de dialogue, vous voyez un aperçu de la sélection. Le compteur en dessous recommande environ 150 caractères au plus ; les sauts de ligne deviennent des espaces. La simple décoration (lignes, arrière-plans) n'a pas besoin de texte de remplacement. Un texte de remplacement placé sur un groupe ou un cadre photo s'applique aussi à l'image qu'il contient.

### Ce qui se retrouve dans la sortie {#links-output}

| Sortie | Liens | Texte de remplacement |
|---|---|---|
| **Partager en PDF**, **PDF à envoyer** | zones cliquables au-dessus de l'objet ou, ligne par ligne, au-dessus du passage de texte, même pivotées et sur chaque page ; désactivables avec **Inclure les hyperliens** | comme description du lien, si l'objet a un lien |
| **Fichier > Exporter …** en PDF | cliquables (même sans Ghostscript) | comme ci-dessus |
| **SVG** et **HTML** | `<a>` au-dessus de l'objet ; dans le HTML, les liens vers une page sautent à la section de cette page | `<title>` et `aria-label` avec le rôle « image » |
| **PDF/X** et **PDF pour l’imprimerie** | supprimés (la norme interdit les zones cliquables dans le format fini) | – |

> **Limite :** TANGENTA ne crée pas encore de PDF entièrement balisé et accessible (PDF/UA) avec ordre de lecture et texte de remplacement sur chaque image ; Qt et Ghostscript n'écrivent aucune structure pour le contenu des pages. Dans le PDF, le texte de remplacement ne figure donc que pour les objets liés. Pour les pages web et le SVG, il est complet.

Le [contrôle en amont](12-dateien.md#dlg-pdf) signale sur demande les images sans texte de remplacement : onglet **Document**, **Signaler les images sans texte de remplacement**.

## Mise en forme : souder, découper, intersection

Avec les commandes de mise en forme, vous combinez plusieurs objets en de nouveaux contours. Elles sont disponibles sous **Disposition > Mise en forme**, sous forme de boutons dans la barre de propriétés (dès qu'au moins deux objets sont sélectionnés) et dans le menu fixe **Mise en forme**.

<!-- Image: result of Weld, Trim, and Intersect on two circles -->

| Commande | Résultat |
|---|---|
| Souder | tous les objets sont fusionnés en un seul contour |
| Découper | la cible perd ce que les autres objets recouvrent ; les autres restent |
| Intersection | nouvel objet à partir de la surface commune ; les originaux restent |
| Simplifier | chaque objet perd ce qui est recouvert par les objets situés au-dessus |
| Avant moins arrière | l'objet le plus en avant moins tous les autres ; les autres disparaissent |
| Arrière moins avant | l'objet le plus en arrière moins tous les autres ; les autres disparaissent |
| Limite | nouveau contour autour de l'ensemble, sans trous et sans remplissage, au-dessus des objets ; les originaux restent |

Via le menu et la barre de propriétés, la **cible** de Souder, Découper et Intersection est l'objet sélectionné en dernier. Le résultat reprend le style de la cible. Les lignes ouvertes sont conservées sous forme de segments de ligne dans la mesure où elles se trouvent dans la surface de l'autre objet.

**Avec des images :** lorsqu'une image est concernée, le résultat n'est pas une courbe mais un SuperClip avec un masque ; l'image et la
forme sont conservées. Une image détourée découpe selon son sujet, et non selon le rectangle de l'image : Découper retire le sujet de la
cible, Intersection ne conserve que la partie de la cible située dans le sujet. Souder et Simplifier ne fonctionnent pas avec des images. Voir
[Images comme masques](07-effekte.md).

**Avec un espacement :** à droite des boutons Découper et Intersection dans la barre de propriétés, la case **Espacement** active
un espacement ; le curseur (jusqu'à 20 mm) et le champ (jusqu'à 1000 mm) le règlent. Lors du **découpage**, l'objet découpant agit comme
s'il était agrandi de l'espacement : un espace subsiste tout autour de l'outil, l'outil lui-même reste inchangé (p. ex. un texte sur une
surface avec 2 mm d'espace autour des lettres). L'**intersection** est réduite de l'espacement et garde ainsi sa distance
avec les deux originaux. Les angles de l'espacement sont arrondis comme avec l'outil Contour. L'espacement s'applique aussi via le
menu ; avec des images, le cadre du SuperClip est agrandi ou réduit en conséquence (si l'outil lui-même est une image, il découpe
sans espacement).

[Vidéo : Créer une carte de menu complète – motifs, souder, photos et typographie](https://www.youtube.com/watch?v=DI_K6VM9rEI)

### Menu fixe Mise en forme {#docker-shaping}

**Disposition > Mise en forme > Mise en forme …** ouvre le menu fixe **Mise en forme**. Il affiche un aperçu de l'opération choisie et vous permet de décider ce qui reste des originaux.

1. Sélectionnez les objets source.
2. Choisissez l'opération dans le menu fixe.
3. Cochez ou décochez **Conserver l'objet source d'origine** et **Conserver l'objet cible d'origine**. Par défaut : Découper conserve la source, Intersection conserve les deux.
4. Cliquez sur **Souder à**, **Découper** ou **Intersection avec**, puis cliquez sur l'objet cible. Pour les autres opérations, cliquez sur **Appliquer** ; elles s'appliquent à la sélection.

**Lignes ouvertes épaisses comme surfaces (dès 0,5 mm de contour)** (activé) : les lignes ouvertes avec un contour épais sont soudées, découpées et intersectées selon leur largeur visible. Vous pouvez ainsi, par exemple, découper un lettrage en bandes avec des traits épais. Pour les lignes plus fines, ou avec l'option désactivée : uniquement la ligne elle-même, comme auparavant.

## Convertir en courbes

- **Disposition > Convertir en courbes** (`Ctrl+Q`) transforme un rectangle, une ellipse, un polygone, un texte et les autres formes de base en une courbe dont vous pouvez modifier librement les nœuds. Les traits de média artistique sont alors décomposés. Les propriétés de la forme de base (par exemple le rayon des angles) ne peuvent plus être modifiées ensuite.
- **Disposition > Convertir le contour en objet** (`Ctrl+Shift+Q`) transforme le contour en une surface remplie, par exemple pour les traceurs de découpe.
- **Disposition > Joindre les courbes** relie les extrémités proches les unes des autres des courbes ouvertes sélectionnées. Si l'extrémité rencontre son propre point de départ, la courbe est fermée.

## Modifier les nœuds avec l'outil Forme

Modifiez les courbes avec l'outil [Forme](03-werkzeuge.md#tool-shape) (`F10`). Sélectionnez la courbe et passez à l'outil Forme, ou cliquez sur la courbe avec l'outil Forme.

<!-- Image: curve with selected nodes, control points, and node menu -->

### Sélectionner et déplacer des nœuds

- Un clic sur un nœud le sélectionne, `Shift`+clic ajoute à la sélection, un cadre tracé dans une zone vide en sélectionne plusieurs. **Édition > Tout sélectionner > Nœuds** (`Ctrl+Shift+Alt+A`) les sélectionne tous.
- Un glissement déplace les nœuds sélectionnés ; `Ctrl` limite le mouvement à l'horizontale ou à la verticale.
- Un clic sur un segment sélectionne son nœud final. Faire glisser un segment de courbe le courbe.
- Les nœuds sélectionnés affichent les points de contrôle des segments de courbe adjacents ; faites-les glisser pour modifier la courbure.

### Ajouter et supprimer des nœuds

- Un double-clic sur la ligne y ajoute un nœud.
- Un double-clic sur un nœud le supprime, `Del` supprime tous les nœuds sélectionnés.
- **Ajouter un nœud** dans la barre de propriétés ajoute un nouveau nœud au milieu du segment qui précède chaque nœud sélectionné.

### Commandes de nœud

Les commandes se trouvent dans la barre de propriétés et dans le menu des nœuds (clic droit sur un nœud) :

| Commande | Effet |
|---|---|
| Ajouter un nœud / Supprimer le nœud | voir ci-dessus |
| Convertir en ligne | le segment devient droit |
| Convertir en courbe | le segment reçoit des points de contrôle et peut être courbé |
| Nœud angulaire | les points de contrôle sont indépendants : un angle est créé |
| Nœud lisse | les points de contrôle sont alignés, mais peuvent avoir des longueurs différentes |
| Nœud symétrique | les points de contrôle sont alignés et ont la même longueur |
| Fermer/ouvrir la courbe | relie le début et la fin, ou ouvre la courbe |
| Inverser le sens | inverse le sens du tracé (important par exemple pour les pointes de flèche) |

Les types de nœud n'existent que pour les nœuds ayant des segments des deux côtés. Pour joindre des courbes séparées, utilisez **Disposition > Joindre les courbes** ; pour séparer des sous-tracés, utilisez **Séparer** (`Ctrl+K`).

### Transformer plusieurs nœuds

Lorsque plusieurs nœuds sont sélectionnés, **Étirer et mettre à l'échelle les nœuds** ou **Faire pivoter ou incliner les nœuds** place un cadre autour d'eux, et vous les transformez comme des objets (`Shift` : à partir du centre, `Ctrl` : pas de 15° lors de la rotation). **Miroir horizontal des nœuds** et **Miroir vertical des nœuds** appliquent un miroir aux nœuds sélectionnés.

[Vidéo : Bordure ornementale à partir d'un carré – faire pivoter des nœuds avec l'outil Forme](https://www.youtube.com/watch?v=pE20JQipODE)

### Formes de base sans conversion

- **Rectangle :** faire glisser un nœud d'angle arrondit les angles, même pour les rectangles pivotés ou inclinés. Si **Coins identiques** est désactivé, seul cet angle change.
- **Ellipse :** faire glisser le nœud vers l'intérieur crée un secteur, vers l'extérieur un arc (`Ctrl` : pas de 15°).
- **Polygone et étoile :** un nœud entraîne tous les nœuds correspondants. Faire glisser les sommets crée une étoile ; faire glisser les milieux des côtés crée un polygone à côtés courbes. `Ctrl` limite le mouvement à la direction radiale.

## Menu fixe Angles {#docker-corners}

Le menu fixe **Angles** (**Fenêtre > Menus fixes > Angles**) modifie les angles vifs des courbes et des formes de base.

1. Sélectionnez les objets. Si seuls certains angles doivent changer, sélectionnez ces nœuds avec l'outil Forme.
2. Choisissez **Congé**, **Feston** ou **Chanfrein**.
3. Saisissez le **Rayon** (pour le chanfrein, la **Distance**) en mm.
4. Cliquez sur **Appliquer**.

La remarque dans le menu fixe indique sur quoi il agit : tous les angles vifs de la sélection ou uniquement les nœuds sélectionnés. Les formes de base sont alors converties en courbes ; la position, le style et les effets sont conservés. Le rayon est en mm, même pour les objets mis à l'échelle.

[Vidéo : Motif de cubes à partir d'hexagones – arrondir les angles et Remplissage intelligent](https://www.youtube.com/watch?v=-cqhIu04bSM)

## Alignement magnétique {#snapping}

Lorsque vous dessinez, déplacez et mettez à l'échelle, les points s'alignent sur d'autres objets, les repères, la grille et la page. Une indication à côté du point d'alignement montre sur quoi l'alignement s'est fait.

- **Mise à l'échelle proportionnelle** (glisser un angle) : l'angle déplacé s'aligne et les proportions sont conservées. S'il s'aligne sur un repère vertical ou horizontal, cette ligne détermine la nouvelle taille.
- **Outil Forme :** les nœuds et les points de contrôle s'alignent aussi pendant que vous les faites glisser, y compris lorsque vous modifiez la forme d'une image.
- La portée d'alignement est indiquée en pixels d'écran (**Rayon d'alignement**, voir ci-dessous). En zoom arrière, elle couvre donc davantage de millimètres sur la page, en zoom avant moins.

Activez et désactivez l'alignement sous **Affichage > Aligner sur** :

| Élément | Touche |
|---|---|
| Repères | – |
| Objets | `Alt+Z` |
| Page | – |
| Grille | `Ctrl+Y` |
| Repères dynamiques | `Alt+Shift+D` |
| Repères d'alignement | `Alt+Shift+A` |
| Grille de ligne de base | – |

**Affichage > Aligner sur > Paramètres …** ouvre la page **Aligner sur les objets** dans les options. Vous y définissez :

- le **Rayon d'alignement** en pixels : la distance à laquelle la souris doit s'approcher.
- **Afficher les marques de position d'alignement** et **Info-bulle à l'écran**.
- les types d'alignement : **Nœud**, **Intersection**, **Point médian**, **Quadrant**, **Tangente**, **Perpendiculaire**, **Bord**, **Centre**, **Ligne de base du texte**.

Les **Repères dynamiques** affichent des lignes temporaires passant par les points d'alignement pendant que vous dessinez (avec une info-bulle indiquant l'angle et la distance). Les **Repères d'alignement** indiquent quand les bords ou les centres de l'objet déplacé s'alignent avec d'autres objets. Leurs réglages se trouvent sur les pages d'options du même nom. Le chapitre [Pages et calques](11-seiten-ebenen.md#guides) décrit les repères, la grille et la grille de ligne de base.

### Espacements égaux et centre de la page {#equal-spacing}

Si vous déplacez un objet à côté d'autres objets, il s'aligne dès que son espacement par rapport à son voisin est égal à l'espacement de l'autre côté ou à celui entre les voisins suivants. Des segments violets avec la cote en mm indiquent les espacements égaux, horizontalement dans une rangée et verticalement dans une colonne. Lors du déplacement, l'objet s'aligne aussi sur le centre horizontal et vertical de la page ; une ligne en tirets l'indique. Lors du redimensionnement, TANGENTA affiche et capte de la même façon les espacements égaux.

Vous répartissez ainsi régulièrement trois objets ou plus sans mesurer. Cela vaut dans les deux perspectives. Vous pouvez désactiver cette fonction sous **Outils > Options > Espace de travail > Repères d'alignement** avec **Afficher les espacements égaux** (voir [Repères d'alignement](20-optionen.md#opt-ws-alignment-guides)).

## Graphiques {#charts}

Un graphique représente des nombres sous forme de colonnes, de barres, de courbe, d'aires, de secteurs, d'anneau ou d'indicateur de progression. C'est un objet à part entière : les nombres restent enregistrés dans le document et le graphique se redessine à chaque modification. C'est du dessin vectoriel, net à toutes les tailles ; le texte utilise la police standard du document.

> **Procédure :** pas à pas dans [Graphique à partir d'un tableau Excel ou Calc](18-ablaeufe.md#workflow-chart).

| Type | Usage | Particularités |
|---|---|---|
| **Histogramme** | comparer des valeurs, par exemple le chiffre d'affaires par trimestre | aussi empilé |
| **Graphique à barres** | comme les colonnes, mais horizontal ; adapté aux noms longs | aussi empilé |
| **Graphique en courbes** | évolution dans le temps | lissé, avec points |
| **Graphique en aires** | évolution avec surface remplie | aussi empilé, lissé |
| **Graphique en secteurs** | parts d'un tout | uniquement la première série |
| **Graphique en anneau** | comme les secteurs, avec un trou au centre | uniquement la première série |
| **Indicateur de progression** | une valeur par rapport à un maximum, en anneau ou en barre, avec un grand nombre | uniquement la première valeur |

Tous les types sauf l'indicateur de progression existent aussi **en 3D** : colonnes et barres se dressent comme pavés, cylindres, cônes ou pyramides devant un sol et un mur du fond avec les lignes de la grille, secteurs et anneau sont inclinés et ont une paroi latérale, lignes et aires se placent comme des rubans l'un derrière l'autre. Les solides sont ombrés en tons dégradés de la couleur de la série (lumière en haut à gauche) ; axes, valeurs et légende restent à plat. En 3D aussi, tout reste du graphisme vectoriel.

### Insérer

- **Insertion > Graphique > Graphique …** ouvre la boîte de dialogue [Données du graphique](#dlg-chart) : choisir le type, saisir ou coller les nombres, **Insérer**.
- **Insertion > Graphique > Histogramme** (et les autres types) insère directement le graphique avec des données d'exemple au milieu de la page visible.
- En « Simple » : onglet **Éléments**, section **Graphiques** avec des modèles comme « Colonnes 100 % », « Demi-anneau » et « Jauge » (voir [Graphiques en « Simple »](21-einfach.md#simple-elemente-charts)).

Un nouveau graphique reprend les couleurs du document : les couleurs de marque si un paquet CI est lié, sinon les couleurs propres de la palette du document, sinon les couleurs par défaut. L'insertion est une étape d'annulation.

### Modifier

- Un **double-clic** sur le graphique ou **Modifier les données du graphique …** dans le menu contextuel (clic droit) ouvre la boîte de dialogue [Données du graphique](#dlg-chart) avec tous les réglages.
- Pour un graphique sélectionné, la **barre de propriétés** affiche la position et la taille, le **Type de graphique**, selon le type **Empilé** (alors aussi **100 % (parts)**), **Lissé**, **Afficher les points** et **Demi-cercle** (secteurs, anneau ; pour la progression **Demi-cercle (jauge)**), la **Légende** (aucune, en haut, à droite, en bas), **Afficher les valeurs**, **3D** (activée, avec en plus **Forme du solide**, **Profondeur en pourcentage** et **Inclinaison**), pour secteurs et anneau **Extraire les parts en pourcentage**, **Modifier les données du graphique …** et les couleurs (un clic sur le champ de couleur affiche la couleur de chaque série pour la modifier).
- En « Simple », la barre contextuelle affiche **Type**, **Modifier les données …**, **Couleurs**, **Légende**, afficher les valeurs et empilé et **3D** (un menu : **Affichage 3D** activé ou désactivé, forme du solide, inclinaison **À plat de face**, **Légèrement du dessus** ou **Fortement du dessus**, pour secteurs et anneau **Extraire les parts** ; voir [La barre contextuelle](21-einfach.md#simple-context)).
- Déplacez, mettez à l'échelle et faites pivoter le graphique comme n'importe quel autre objet. La taille de police des libellés se règle dans la boîte de dialogue.

Chaque modification des données ou des réglages est une étape d'annulation.

### Convertir en formes et textes

**Disposition > Convertir en courbes** (`Ctrl+Q`) transforme le graphique en un groupe ordinaire de formes et de textes, en « Simple » **Plus … > Convertir en formes et textes**. Vous pouvez ensuite mettre en forme chaque colonne et chaque libellé individuellement, mais vous ne pouvez plus modifier les nombres. C'est une étape d'annulation.

### Sortie et limites

- À l'écran, à l'impression, dans les PDF, dans les images ainsi qu'en SVG et EPS, le graphique apparaît sous forme de dessin vectoriel ; dans le PDF, les libellés restent du vrai texte, consultable.
- Les formats sans graphique propre (par exemple CDR, AI et DXF) le reçoivent sous forme de groupe de courbes et de textes.
- Un graphique comporte au plus 100 catégories et 12 séries.
- Les versions plus anciennes de TANGENTA (jusqu'à 0.95) ne connaissent pas les graphiques et ne peuvent pas ouvrir les documents qui en contiennent. Si quelqu'un doit ouvrir le document avec une version plus ancienne, convertissez d'abord les graphiques en formes et textes.

## Données du graphique {#dlg-chart}

La boîte de dialogue s'appelle **Insérer un graphique** lors de l'insertion et **Modifier les données du graphique** lors de la modification. En haut, vous choisissez le type ; à gauche se trouvent les données, à droite l'aperçu et en dessous les onglets **Apparence** et **Couleurs et police**. L'aperçu affiche immédiatement chaque modification. **Insérer** ou **OK** applique le tout en une seule étape d'annulation, **Annuler** l'abandonne.

### Type

Les boutons du haut montrent les sept types avec une petite image dans les couleurs choisies : **Histogramme**, **Graphique à barres**, **Graphique en courbes**, **Graphique en aires**, **Graphique en secteurs**, **Graphique en anneau** et **Indicateur de progression**. Un clic change le type ; les données sont conservées.

### Données

Le tableau est structuré comme dans un tableur :

- La **première ligne** contient les noms des séries, par exemple « 2025 » et « 2026 ».
- La **première colonne** contient les catégories, par exemple « T1 » à « T4 » ou les mois.
- Les autres cellules contiennent les nombres. Écrivez-les comme d'habitude, en français avec une virgule (`12,5`).

Sous le tableau figure le nombre de catégories et de séries. Les cellules sans nombre valide sont rouges et restent vides dans le graphique.

| Bouton | Effet |
|---|---|
| **Ajouter une catégorie (ligne)** | nouvelle ligne à la fin |
| **Supprimer les lignes sélectionnées** | supprime les catégories sélectionnées |
| **Ajouter une série (colonne)** | nouvelle colonne à la fin |
| **Supprimer les séries sélectionnées** | supprime les séries sélectionnées |
| **Reprendre le tableau du presse-papiers (Excel, LibreOffice Calc)** | remplace les données par le tableau copié |
| **Importer un tableau (CSV, Excel, Calc) …** | lit un fichier : `.csv`, `.tsv`, `.txt`, `.xlsx` ou `.ods` |

**Coller depuis Excel ou Calc :** dans le tableur, sélectionnez les cellules avec les en-têtes, copiez-les (`Ctrl+C`), cliquez dans le tableau de la boîte de dialogue et appuyez sur `Ctrl+V`. TANGENTA reconnaît lui-même si la première ligne contient des noms et la première colonne des catégories. Si le fichier importé ne contient aucun tableau ou aucun nombre, la boîte de dialogue le signale.

Si la première colonne ne contient que des années comme « 2020 » à « 2026 », sous un titre comme « Année » ou un coin vide, elles comptent aussi comme catégories. `Ctrl+V` colle à partir de la cellule choisie, comme dans un tableur ; **Reprendre le tableau du presse-papiers** remplace au contraire toutes les données.

### Apparence

| Champ | Effet | S'applique à |
|---|---|---|
| **Titre :** | titre au-dessus du graphique ; vide = sans titre | tous |
| **Légende :** | **Aucune**, **En haut**, **À droite** ou **En bas** | tous sauf progression |
| **Afficher les valeurs** | écrit le nombre sur chaque colonne, chaque point ou chaque secteur | tous sauf progression |
| **Quadrillage** | lignes repères aux valeurs de l'axe, derrière les colonnes et les courbes | colonnes, barres, courbes, aires |
| **Empilé** | séries superposées au lieu de côte à côte | colonnes, barres, aires |
| **Lissé** | courbes arrondies au lieu d'angles | courbes, aires |
| **Afficher les points** | points sur les valeurs | courbes |
| **Unité :** | caractères après les nombres, par exemple %, CHF, € ou kg ; vide = aucune | tous |
| **Décimales :** | **Automatique** ou 0 à 4 | tous |
| **Angle de départ :** | où commence le premier secteur (0 à 359 degrés) | secteurs, anneau |
| **Taille du trou :** | taille du trou en pour cent | anneau, progression en anneau |
| **Maximum :** | la valeur qui correspond à l'anneau ou à la barre complète (100 = pour cent) | progression |
| **Style :** | **Anneau** ou **Barre** | progression |
| **3D :** | activer ou désactiver l'**Affichage 3D** ; **Profondeur** en pourcentage (50 % = colonnes aussi profondes que larges, secteurs et anneau épais d'un quart du rayon) et **Inclinaison** en degrés (10 à 80 : à quel point on regarde d'en haut) | tous sauf progression |
| **Forme du solide :** | **Pavé**, **Cylindre**, **Cône** ou **Pyramide** ; empilés, cônes et pyramides forment un seul solide par catégorie, la pointe se situant à la somme | colonnes, barres en 3D |
| **Extraire :** | écarte les parts vers l'extérieur de ce pourcentage du rayon, **Toutes les parts** ou une seule (aussi à plat) | secteurs, anneau |

### Couleurs et police

| Champ | Effet |
|---|---|
| **Palette :** | **Couleurs de marque (CI « … »)** si un paquet CI est lié, **Couleurs du document**, **Par défaut**, **Tons bleus**, **Tons chauds**, **Tons verts**, **Niveaux de gris** ou **Couleurs personnalisées**. La palette « Par défaut » est choisie de sorte que les couleurs voisines restent distinctes même en cas de daltonisme. |
| **Par série :** ou **Par catégorie :** | un bouton de couleur par série, pour les secteurs et l'anneau par catégorie ; une couleur personnalisée fait passer la palette à **Couleurs personnalisées** |
| **Texte :** | couleur des libellés |
| **Arrière-plan :** | activer ou désactiver la **Surface derrière le graphique** et choisir sa couleur |
| **Taille de police :** | taille des libellés en points |
| **Coins des colonnes :** | coins arrondis en mm (colonnes, barres) |
| **Épaisseur du trait :** | épaisseur de la ligne en mm (courbes, aires) |
