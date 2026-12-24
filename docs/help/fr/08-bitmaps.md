# Bitmaps

Ce chapitre explique comment importer des photos et d'autres images en pixels dans TANGENTA, les ajuster, leur appliquer des effets, les convertir en vecteurs, les améliorer avec l'IA et les détourer. La plupart des commandes se trouvent dans le menu **Bitmaps** ; certaines corrections de couleur se trouvent sous **Effets > Ajuster**.

## Importer des images

- **Fichier > Importer …** (`Ctrl+I`) place une ou plusieurs images dans le document actif.
- **Fichier > Ouvrir …** (`Ctrl+O`) ouvre une image comme nouveau document (format de page A4).
- **Insertion > Image depuis la recherche …** ou **Bitmaps > Recherche d'images …** recherche sur Internet des photos et des icônes libres, voir [Recherche d'images](10-bildersuche.md#dlg-image-search).
- **Bitmaps > Générer une image avec l’IA …** fait peindre par une IA une image d'après votre description, voir [Générer une image avec l’IA](#dlg-ai-generate).

TANGENTA lit tous les formats d'image pris en charge par Qt (PNG, JPEG, TIFF y compris 16 bits, WebP, GIF, BMP …), ainsi que PSD et PCX.

### Fichiers RAW d'appareil photo

Vous ouvrez et importez les fichiers RAW des appareils photo numériques comme n'importe quelle autre image, par exemple NEF, NRW, CR2, CR3, CRW, ARW, SRF, SR2, DNG, RAF, ORF, RW2, PEF, SRW, RWL, 3FR, IIQ, X3F, ERF, KDC, MRW et RAW. TANGENTA les développe à l'importation avec 16 bits par couche, la balance des blancs de l'appareil et l'espace colorimétrique sRGB. Ensuite, vous modifiez l'image comme n'importe quelle autre, par exemple avec l'[Éditeur de réglage d'image](#dlg-image-adjust).

> **Astuce :** Sous **Outils > Options > Global > Filtres > Associer**, vous pouvez définir que les fichiers NEF s'ouvrent dans TANGENTA par un double-clic (sous Windows).

## Convertir en bitmap {#dlg-convert-bitmap}

**Bitmaps > Convertir en bitmap …** convertit les objets vectoriels sélectionnés en image en pixels.

| Champ | Effet | Par défaut |
|---|---|---|
| **Résolution :** | 36 à 2400 dpi ; plus de dpi donne une image plus nette, mais plus volumineuse | la résolution de rendu sous **Outils > Options … > Document > Taille de page** |
| **Arrière-plan transparent** | autour des objets, l'image reste transparente ; sans coche, elle est remplie de blanc | activé |

## Rogner le bitmap, masque de couleur, mode {#bitmap-commands}

| Commande | Effet |
|---|---|
| **Bitmaps > Rogner le bitmap** | Pour une image recadrée (cadre plus petit que l'image), les pixels situés hors du cadre sont supprimés définitivement. Le fichier devient plus petit. |
| **Bitmaps > Masque de couleur bitmap …** | Masque une couleur : choisissez la couleur sous **Masquer la couleur** et, sous **Tolérance** (0–100 %), définissez jusqu'à quel point les couleurs similaires sont incluses. |
| **Bitmaps > Mode** | Convertit l'image en **Noir et blanc (1 bit) …** (avec **Seuil**), **Niveaux de gris (8 bits)**, **Niveaux de gris (16 bits)**, **Bichromie (8 bits) …** ou **Bichromie (16 bits) …** (deux couleurs, pondération de la deuxième couleur). |
| **Bitmaps > Rééchantillonner …** | Recalcule l'image selon une nouvelle résolution, voir ci-dessous. |
| **Bitmaps > Redresser l'image …** | Redresse une image de travers, voir ci-dessous. |

Les boîtes de dialogue de **Noir et blanc (1 bit) …** et **Bichromie …** sont décrites dans [Effets bitmap en détail](19-bitmap-effekte.md#fx-mode-bw).

### Masque de couleur bitmap {#dlg-color-mask}

**Bitmaps > Masque de couleur bitmap …** rend une couleur de l'image transparente, par exemple un arrière-plan blanc. L'aperçu montre le résultat sur un damier.

| Champ | Effet | Par défaut |
|---|---|---|
| **Masquer la couleur :** | la couleur qui doit disparaître (champ de couleur) | blanc |
| **Tolérance (%) :** | 0 à 100 : dans quelle mesure une couleur peut s'écarter tout en étant masquée ; une valeur plus élevée inclut aussi des tons similaires (ombres, anticrénelage) | 10 |

### Rééchantillonner {#dlg-resample}

**Bitmaps > Rééchantillonner …** recalcule l'image selon un nouveau nombre de pixels. La taille sur la page reste la même.

| Champ | Effet |
|---|---|
| **Résolution :** | 10 à 4800 dpi, rapportés à la taille sur la page ; la résolution actuelle est proposée. Une valeur plus faible rend le fichier plus petit (p. ex. 150 dpi pour l'écran, 300 dpi pour l'impression) ; une valeur plus élevée ne rend pas une image plus nette |
| **Nouvelle taille :** | affiche le nombre de pixels qui en résulte |

### Redresser l'image {#dlg-straighten}

**Bitmaps > Redresser l'image …** redresse une image photographiée ou numérisée de travers, avec aperçu.

| Champ | Effet | Par défaut |
|---|---|---|
| **Angle de rotation (0,1°) :** | −450 à 450 en dixièmes de degré, soit −45° à +45° ; 15 signifie 1,5° | 0 |
| **Rogner (1/0) :** | 1 : l'image est agrandie jusqu'à ce qu'il ne reste aucun bord oblique (les bords disparaissent) ; 0 : l'image est seulement pivotée, des coins transparents apparaissent dans les angles | 1 |

## Boîtes de dialogue avec aperçu

Presque toutes les commandes d'image ouvrent une boîte de dialogue avec un aperçu :

- Sous l'aperçu, vous basculez entre **Résultat seul** et **Avant/après**. En mode Avant/après, la moitié gauche montre l'original et la moitié droite le résultat.
- À droite des curseurs se trouve un histogramme du résultat.
- Les zones transparentes apparaissent sur un damier.
- **OK** applique le résultat à l'image entière en pleine résolution. Chaque application constitue une étape d'annulation (`Ctrl+Z`).

Sous **Outils > Options > Global > Effets bitmap**, vous définissez la méthode d'aperçu avec laquelle les boîtes de dialogue s'ouvrent et si elles affichent les dernières valeurs utilisées.

## Éditeur de réglage d'image {#dlg-image-adjust}

**Bitmaps > Éditeur de réglage d'image …** réunit les principales corrections photo dans une seule boîte de dialogue.

![Éditeur de réglage d'image avec aperçu avant/après et curseurs](img/dlg-image-adjust.jpg)

| Réglage | Effet |
|---|---|
| **Réglage automatique** | Interrupteur : étire automatiquement la plage tonale avant que les curseurs agissent. |
| **Température** | plus chaud (plus jaune) ou plus froid (plus bleu) |
| **Teinte** | décalage entre vert et magenta, contre les dominantes de couleur |
| **Saturation** | couleurs plus intenses ou plus pâles |
| **Luminosité** | image entière plus claire ou plus sombre |
| **Contraste** | différence entre clair et sombre |
| **Tons clairs** | uniquement les zones claires |
| **Ombres** | uniquement les zones sombres |
| **Tons moyens** | les niveaux de luminosité moyens |

**Rétablir l'original** remet tous les curseurs à zéro et désactive le réglage automatique.

**Bitmaps > Réglage automatique** applique uniquement la correction tonale automatique, sans boîte de dialogue.

### Autres corrections de couleur {#dlg-color-corrections}

Sous **Effets > Ajuster** et **Effets > Correction**, d'autres corrections avec aperçu sont disponibles. Chaque boîte de dialogue est décrite avec tous ses champs dans le chapitre [Effets bitmap en détail](19-bitmap-effekte.md#fx-adjust-bci) :

| Commande | Brève description |
|---|---|
| **Amélioration du contraste**, **Égalisation locale …** | améliorent le contraste globalement ou par zone |
| **Équilibrage échantillon/cible …** | pour les ombres, les tons moyens et les tons clairs, prélevez un **Échantillon** avec la pipette dans l'aperçu et attribuez à chacun une **Couleur cible** |
| **Courbe de tonalité …** | voir [Courbe de tonalité](#dlg-tone-curve) |
| **Luminosité/Contraste/Intensité …** (`Ctrl+B`), **Équilibre des couleurs …** (`Ctrl+Shift+B`), **Gamma …** | curseurs classiques |
| **Teinte/Saturation/Luminosité …** (`Ctrl+Shift+U`) | décaler les couleurs, la saturation et la luminosité |
| **Correction sélective …** | modifier une plage de **Couleurs** (rouges, jaunes … noirs) en cyan, magenta, jaune et noir, de manière **Relative** ou **Absolue** |
| **Remplacer les couleurs …** | remplacer une **Ancienne couleur** (aussi avec la pipette) par une **Nouvelle couleur** ; **Plage**, teinte, saturation, luminosité |
| **Désaturer** | convertir en niveaux de gris |
| **Mélangeur de couches …** | pour chaque **Couche de sortie**, mélanger les proportions de rouge, de vert, de bleu et d'une constante |
| **Inverser**, **Postériser …** | négatif ; réduire le nombre de niveaux de tons |

## Courbe de tonalité {#dlg-tone-curve}

**Effets > Ajuster > Courbe de tonalité …** modifie la répartition de la luminosité à l'aide d'une courbe. La valeur d'entrée figure à l'horizontale, la valeur de sortie à la verticale ; la diagonale signifie « aucune modification ».

1. Sous **Couche active**, choisissez RVB (toutes les couches) ou une seule couche (**Rouge**, **Vert**, **Bleu**).
2. Cliquez sur la courbe pour placer un point et faites-le glisser. Vers le haut, l'image s'éclaircit ; vers le bas, elle s'assombrit. Une légère forme en S augmente le contraste.
3. Pour supprimer un point, faites-le glisser loin hors du champ. Il reste toujours deux points.
4. **Réinitialiser la couche active** réinitialise uniquement la courbe de la couche sélectionnée.

![courbe de tonalité en S dans la couche RVB](img/dlg-tone-curve.jpg)

## Effets bitmap {#dlg-bitmap-effects}

Dans le menu **Bitmaps**, les effets sont classés en groupes :

| Groupe | Effets |
|---|---|
| **Effets 3D** | Rotation 3D, Perspective, Sphère, Cylindre, Page enroulée, Relief, Pincement/Gonflement |
| **Traits artistiques** | Postériser, Fusain, Impressionnisme, Aquarelle, Carte à gratter, Papier ondulé, Bloc à croquis, Peinture à l'huile |
| **Flou** | Lisser, Adoucir, Flou gaussien, Flou de mouvement, Flou radial, Flou de zoom |
| **Transformation des couleurs** | Solarisation, Psychédélique, Similitramé |
| **Contour** | Trouver les contours, Détection des contours, Suivi des contours |
| **Créatif** | Tissu, Bloc de verre, Cadre, Verre fumé, Cristalliser, Mosaïque, Vignette |
| **Distorsion** | Pixéliser, Ondulation, Tourbillon, Vent, Mosaïque de carreaux, Diffusion |
| **Bruit** | Ajouter du bruit, Supprimer le bruit |
| **Netteté** | Accentuer, Masque flou |

Chaque effet doté de réglages ouvre une boîte de dialogue d'aperçu avec des curseurs. **Réinitialiser** rétablit les valeurs par défaut. Chacune de ces boîtes de dialogue est décrite avec tous ses champs, ses plages et ses valeurs par défaut dans le chapitre [Effets bitmap en détail](19-bitmap-effekte.md) ; `F1` ou **?** dans la boîte de dialogue mènent directement à la section correspondante.

**Appliqué à une image**, l'effet modifie directement les pixels.

**Appliqué à un objet vectoriel, à un texte ou à un groupe**, l'effet est attaché comme effet dynamique : l'objet reste modifiable. Le menu fixe **Effets** liste les effets de l'objet ; vous pouvez y afficher et masquer, modifier, réordonner ou supprimer les effets, ou les convertir définitivement en bitmap avec **Appliquer les effets** (voir [Effets](07-effekte.md#docker-effects)).

### Boîtes de dialogue particulières

**Cylindre**, **Page enroulée** et **Cadre** (Créatif) ont leurs propres boîtes de dialogue : voir [Cylindre](19-bitmap-effekte.md#fx-3d-cylinder), [Page enroulée](19-bitmap-effekte.md#fx-3d-pagecurl) et [Cadre](19-bitmap-effekte.md#fx-creative-frame). Sur un cadre SuperClip, l'effet **Cadre** découpe le contenu selon le bord calculé.

### Dessiner et peindre comme à la main

**Bloc à croquis**, **Fusain**, **Aquarelle** et **Impressionnisme** travaillent comme un artiste : ils simplifient d'abord l'image (feuillages, filets et petits détails encombrants deviennent des zones calmes), puis dessinent les contours, et ajoutent enfin les tons, les hachures ou la couleur. Un réglage portant le même nom fonctionne de la même manière dans chacun d'eux :

- **Détails (peu – beaucoup)** : à gauche une esquisse rapide des grandes formes, à droite chaque détail.
- **Liberté du trait** : à gauche des lignes nettes et continues, à droite des traits d'esquisse libres avec des lignes de recherche.
- **Laisser / Gommer / Réserver les lumières** : quelle part des zones claires reste en papier blanc.
- **Bord ouvert** : le dessin se fond irrégulièrement dans le papier vers le bord de l'image.

Dans **Bloc à croquis**, vous réglez en plus les hachures, l'espacement des hachures, la direction (suivant la forme ou toujours selon l'**Angle de la main**), les hachures croisées dans les ombres, la **dureté du crayon** de H (clair et fin) à 6B (tendre et foncé) et la texture du papier. **Fusain** ajoute **Fusain sur les surfaces** et **Estomper** ; **Aquarelle** ajoute une **Esquisse au crayon** qui transparaît sous les lavis, ainsi que l'**Intensité des couleurs**.

**Impressionnisme** propose en haut la liste **Style** : Monet (d'après « Impression, soleil levant » : TANGENTA analyse d'abord l'image – ce qui est proche et essentiel est travaillé, le lointain seulement suggéré dans la brume –, pose un fond léger avec quelques touches réfléchies, puis peint le tout par transfert de style avec la facture du tableau de Monet ; **Facture du modèle** règle l'intensité, **Couleurs (photo – modèle)** détermine si les couleurs de la photo sont conservées ou si l'harmonie de couleurs de Monet est utilisée), Renoir (doux et chaud), Pissarro (touches denses et croisées), Sisley (clair et froid), Van Gogh (longs coups de pinceau amples avec contours), Seurat (points de couleur pure) et Cézanne (plans de couleur obliques avec contours bleus). **Longueur des touches** et **Ombres colorées** partent du style choisi (milieu = comme le peintre) ; **Toile visible** et **Contours** s'y ajoutent.

**Modèles de dessin :** Bloc à croquis, Fusain et l'esquisse de l'Aquarelle dessinent les contours comme à la main avec les modèles « Informative Drawings » (licence MIT) ; avec le modèle de profondeur « Depth Anything V2 » (Apache-2.0), TANGENTA voit ce qui se trouve au premier plan et ce qui n'est qu'esquissé au loin. S'ils manquent, la boîte de dialogue affiche en haut **Télécharger les modèles de dessin** : deux modèles de dessin d'environ 17 MB chacun et le modèle de profondeur d'environ 27 MB, soit environ 61 MB au total, téléchargés une seule fois et vérifiés par somme de contrôle. Sans les modèles, TANGENTA calcule les lignes lui-même ; tous les réglages fonctionnent quand même. Les effets sont calculés en arrière-plan : le pointeur de la souris affiche le sablier et une barre de progression défile sous l'aperçu.

[Vidéo : les effets bitmap en un coup d'œil : 8 effets sur une photo](https://www.youtube.com/watch?v=zhL5F3JGeNI)

[Vidéo : photo avec cadre effiloché et teinte rouge : effet de cadre et produit](https://www.youtube.com/watch?v=ErBpKuSLqDo)

### Dessiner avec l'IA {#dlg-ai-art}

**Bitmaps > Traits artistiques > Dessiner avec l’IA …** offre un second avis sur les traits calculés : un modèle d'image (OpenAI ou Google Gemini, accès comme pour [Optimiser l'image avec l'IA](#dlg-ai-image)) redessine l'image.

- **Style** : **Croquis au crayon**, **Dessin au fusain**, **Dessin à l’encre**, **Aquarelle** ou **Impressionnisme** avec **Dans le style de** Monet, Renoir, Pissarro, Sisley, van Gogh, Seurat ou Cézanne.
- **Paramètres** : curseurs comme pour les traits calculés, selon le style, par exemple **Détails**, **Contours**/**Bord**, **Souplesse**, **Hachures**, **Dureté**, **Maculage**, **Eau**, **Intensité des couleurs**, **Taille du trait**, **Longueur du trait** et **Lumières**. Les modèles d'image n'ont pas de curseurs de style propres ; TANGENTA inscrit le réglage sous forme d'instruction dans la requête. Au milieu (valeur par défaut), rien n'est ajouté ; vers les extrémités, de plus en plus nettement. L'effet est donc moins précis qu'avec les effets calculés. **Fidélité à la photo** s'applique à tous les styles : faible = interprétation libre du sujet, élevée = formes et détails comme sur la photo (avec gpt-image-1, également le réglage « input_fidelity »). Les curseurs sont mémorisés pour chaque style.
- **Souhait** : en complément, par exemple « arrière-plan seulement suggéré ».
- **Dessiner** envoie l'image à l'IA ; chaque nouvelle requête donne une nouvelle **variante**, avec l'original à gauche pour comparaison.
- **Appliquer** remplace les pixels de l'image (annulable). Les images détourées restent détourées.

L'IA conserve la composition et les proportions, mais réinvente les détails. Les effets calculés, en revanche, fonctionnent sans Internet, exactement sur l'original et comme effets dynamiques.

## SuperTrace et vectorisation rapide {#dlg-trace}

> **Procédure :** pas à pas dans [Vectoriser un logo ou une esquisse](18-ablaeufe.md#workflow-trace).

SuperTrace convertit une image en pixels en courbes vectorielles, par exemple un logo numérisé.

- **Bitmaps > Vectorisation rapide** vectorise sans boîte de dialogue. Vous choisissez le préréglage utilisé sous **Outils > Options > Espace de travail > SuperTrace** (**Vectorisation rapide :** « Dernier utilisé » ou un type d'image fixe). À cet endroit, **Performances** détermine aussi dans quelle mesure l'image est réduite au préalable (plus rapide ou plus précis).
- **Bitmaps > Vectorisation de contour** ouvre la boîte de dialogue **SuperTrace** avec un préréglage : **Dessin au trait**, **Logo**, **Logo détaillé**, **Clipart**, **Image de faible qualité** ou **Image de haute qualité**.

![Boîte de dialogue SuperTrace avec aperçu avant et après](img/dlg-trace.jpg)

### Aperçu

En haut, vous choisissez l'**Aperçu** : **Avant et après**, **Grand aperçu** ou **Superposition filaire** (avec **Transparence** réglable). La molette de la souris zoome et vous déplacez la vue avec la souris ; des boutons permettent aussi de faire un zoom avant, un zoom arrière et d'ajuster toute l'image.

### Onglet Paramètres

| Réglage | Effet |
|---|---|
| **Type d'image** | préréglage comme ci-dessus ; règle tous les curseurs en conséquence |
| **Détail** | Un faible niveau de détail fusionne les petites taches avec leur entourage. |
| **Lissage** | Lisse les contours et économise des nœuds. |
| **Lissage des angles** | Des valeurs plus élevées arrondissent les angles. |
| **Supprimer l'image d'origine** | L'image est supprimée après la vectorisation. |
| **Supprimer l'arrière-plan** | Omet la couleur d'arrière-plan : **Choisir la couleur automatiquement** (couleur de bord la plus fréquente) ou **Spécifier la couleur :** (échantillon de couleur ou pipette, puis clic dans l'aperçu) |
| **Supprimer la couleur de toute l'image** | Sans la coche, seules les zones de cette couleur qui touchent le bord de l'image disparaissent. |
| **Fusionner les objets adjacents de même couleur** | moins de courbes, mais plus grandes |
| **Supprimer le chevauchement des objets** | Chaque zone de couleur se trouve uniquement dans sa propre région au lieu d'être empilée sur les autres. |
| **Grouper les objets par couleur** | Les courbes de même couleur sont réunies dans un groupe. |
| **Détecter les dégradés** | Les dégradés de couleur deviennent de véritables remplissages dégradés au lieu de nombreux paliers de couleur. Pour les logos avec arrière-plan, activez d'abord **Supprimer l'arrière-plan**. Avec **Lignes de contour**, cela évite des lignes aux paliers de couleur d'un dégradé. |

En haut à droite, vous choisissez le **Type de vectorisation** :

- **Contour (surfaces)** : zones colorées, comme décrit ci-dessus.
- **Ligne médiane (traits)** : les lignes sombres deviennent des traits le long de leur milieu, avec une épaisseur de contour réglable. Convient aux dessins au trait, aux plans et à l'écriture manuscrite.
- **Lignes de contour (contours seuls)** : uniquement les contours des zones sous forme de lignes, par exemple pour les traceurs de découpe ou les lasers.

Pendant que TANGENTA recalcule après une modification, l'aperçu affiche **Recalcul en cours …** ; ensuite, il affiche l'état actuel.

### Onglet Couleurs

Sous **Nombre de couleurs**, vous définissez combien de couleurs sont utilisées pour la vectorisation ; **Trier par** classe la liste par **Fréquence** ou **Similarité**. Sélectionnez plusieurs couleurs et cliquez sur **Fusionner** pour les réunir en une seule couleur ; **Modifier …** change la couleur sélectionnée.

### Résultat

**Détails du résultat de la vectorisation** affiche le nombre de courbes, de nœuds et de couleurs. Avec les boutons **Annuler** et **Rétablir**, vous reculez et avancez dans la boîte de dialogue, **Réinitialiser** rétablit le préréglage, **Options …** ouvre les options de SuperTrace et **Aide** affiche de brèves instructions. **OK** crée les courbes sous forme de groupe.

[Vidéo : contour d'image pour découpe laser et plotter de découpe : ligne de coupe autour d'une figure](https://www.youtube.com/watch?v=NNYndGIMJc4)

## Vectorisation par ligne médiane {#trace-centerline}

**Bitmaps > Vectorisation par ligne médiane …** transforme les dessins au trait, les plans, l'écriture manuscrite ou les signatures en lignes ouvertes le long du milieu des traits, contrairement à SuperTrace, qui vectorise les contours sous forme de surfaces. Les lignes reçoivent l'épaisseur de trait mesurée comme contour et des extrémités arrondies.

| Réglage | Effet |
|---|---|
| **Seuil (0 = automatique) :** | à partir de quelle luminosité un pixel compte comme trait ; 0 détermine le seuil automatiquement |
| **Ligne la plus courte (pixels) :** | les morceaux plus courts sont supprimés (taches, effilochures) |
| **Lissage :** | plus élevé = moins de nœuds, lignes plus calmes |
| **Même largeur (1/0) :** | 1 : une épaisseur de contour commune dans une seule courbe ; 0 : chaque ligne avec sa propre épaisseur, comme courbe distincte |

L'aperçu montre l'image estompée avec les lignes trouvées en rouge. Le résultat est placé au-dessus de l'image ; les croisements divisent les lignes en sous-tracés distincts.

## Générer une image avec l’IA {#dlg-ai-generate}

**Bitmaps > Générer une image avec l’IA …** fait peindre par un modèle d'image une image d'après votre description : une photo, une illustration, une aquarelle. C'est utile lorsque la [Recherche d'images](10-bildersuche.md#dlg-image-search) ne trouve pas de photo libre adaptée. En « Simple », la même boîte de dialogue s'ouvre depuis l'onglet **Éléments**, l'onglet **IA** et **Image IA …** dans la barre contextuelle d'un cadre photo vide, voir [Générer une image avec l’IA en « Simple »](21-einfach.md#simple-elemente-ai).

1. Sous **Que doit montrer l’image ?**, décrivez le sujet avec vos propres mots, par exemple « Champ de tournesols dans la lumière du soir, montagnes en arrière-plan ». Le français suffit. `Enter` génère les images, `Shift+Enter` commence une nouvelle ligne.
2. Choisissez le **Style** : **Photo**, **Illustration**, **Aquarelle**, **Flat design** (formes simples aux couleurs franches, sans dégradés), **3D**, **Dessin**, **Peinture à l’huile** ou **BD**.
3. Vérifiez les **Proportions :** (voir ci-dessous) et choisissez sous **Variantes :** combien d'images l'IA peint : 1, 2, 3 ou 4.
4. Cliquez sur **Générer les images**. La [fenêtre de progression](09-ki.md#ai-progress) montre ce qui se passe ; vous pouvez y annuler la requête. L'IA a généralement besoin d'une demi-minute à deux minutes.
5. Sous **Variantes**, cliquez sur la meilleure image. **Générer d’autres variantes** interroge à nouveau l'IA ; les variantes précédentes restent affichées.
6. Insérez la variante avec l'un des boutons du bas. Un double-clic sur une variante a le même effet que le bouton en gras.

| Proportions | Présélectionnées si … |
|---|---|
| **Comme le cadre** | un cadre photo est sélectionné |
| **Comme l’image** | une image est sélectionnée |
| **Comme la page**, par exemple « (A4 Portrait) » | rien de tout cela n'est sélectionné |
| **Carré (1:1)**, **Paysage (3:2)**, **Portrait (2:3)**, **Écran large (16:9)** | au choix |

OpenAI peint des images de 1024 × 1024, 1536 × 1024 ou 1024 × 1536 pixels ; TANGENTA commande le format le plus proche et le recadre au centre selon les proportions choisies. Google Gemini reçoit les proportions avec la requête.

| Bouton | Effet |
|---|---|
| **Insérer** ou **Insérer comme nouvelle image** | La variante est placée comme nouvelle image au milieu de la page : aussi grande que la page si elle en a les proportions, sinon au plus 60 % de la page. |
| **Placer dans le cadre** (un cadre photo est sélectionné) | La variante remplit le cadre. Un double-clic sur le cadre sélectionne l'image qu'il contient, pour la déplacer. |
| **Remplacer l’image** (une image est sélectionnée) | La variante remplace les pixels de l'image. La position, la taille, le cadre et les effets sont conservés ; si les proportions diffèrent, TANGENTA recadre au centre. |

L'insertion est une seule étape d'annulation. Le nom de l'image (onglet **Calques** ou Gestionnaire d'objets) indique sa provenance, par exemple « Image IA (OpenAI, gpt-image-2) : Champ de tournesols dans la lumière du soir ». Votre description devient le [texte de remplacement](04-objekte.md#dlg-alt-text) de l'image.

### Pour l'impression : augmenter la résolution

Une image de l'IA a au plus environ 1500 pixels. Sur une feuille A4, cela donne environ 125 dpi ; l'impression demande environ 300 dpi. Pour les formats papier, la boîte de dialogue indique donc sous le bouton combien de dpi l'image a à la taille choisie et propose **Augmenter ensuite la résolution pour l’impression** (activé ; TANGENTA mémorise le choix). Si la case est cochée et que l'image a moins de 300 dpi, [Augmenter la résolution avec l’IA](#dlg-ai-upscale) s'ouvre après l'insertion avec la nouvelle image. L'augmentation de la résolution s'effectue sur votre ordinateur et ne coûte rien. Pour les formats d'écran en pixels (Instagram, présentation), cette proposition n'apparaît pas : l'image de l'IA y suffit.

### Accès IA, données et coûts

- La boîte de dialogue a besoin d'un [accès IA](09-ki.md#dlg-ai-accounts) à **OpenAI** ou **Google Gemini** avec clé API, comme [Optimiser l'image avec l'IA](#dlg-ai-image). Sous **Accès IA :**, vous choisissez l'accès, le modèle d'image et, pour OpenAI, la qualité (**Élevée**, **Moyenne** par défaut, **Faible**). Sans accès adapté, la boîte de dialogue affiche une remarque avec **Configurer l’IA …**.
- Au-dessus du bouton **Générer les images** est indiqué où va la description : votre description (avec le style, complétée en anglais) est envoyée au fournisseur choisi et y est traitée. TANGENTA n'envoie à cette occasion aucune image de votre document.
- La facturation se fait à l'usage auprès du fournisseur, pas par TANGENTA. Chaque variante est une image distincte : 4 variantes coûtent environ deux fois plus que 2. OpenAI peint toutes les variantes en une seule requête, Gemini l'une après l'autre.
- L'IA ne place pas de texte dans l'image, sauf si la description le demande. Placez plutôt les titres et les textes par-dessus, comme texte dans TANGENTA : ils restent nets et modifiables.

> **Attention :** Vérifiez soigneusement les images de l'IA avant l'impression, surtout les mains, les visages et l'écriture. Les conditions d'utilisation du fournisseur s'appliquent aux images de l'IA.

## Optimiser l'image avec l'IA {#dlg-ai-image}

**Bitmaps > Optimiser l'image avec l'IA …** améliore une photo sélectionnée à l'aide d'un service d'IA. Sous **Méthode**, vous choisissez entre deux approches :

- **L'IA retouche l'image** : un modèle d'image (OpenAI ou Google Gemini) retouche une copie de l'image. TANGENTA transfère le résultat sur l'original.
- **L'IA propose des valeurs de réglage** : l'IA voit une copie réduite et propose seulement des valeurs pour les curseurs ; le calcul est effectué dans TANGENTA sur l'original. Rapide et peu coûteux, mais limité à ces curseurs.

Les deux méthodes nécessitent un [accès IA](09-ki.md#dlg-ai-accounts) avec votre propre clé API. **Configurer …** à côté du champ **Accès IA** ouvre directement **Outils > Options > Global > IA**.

![Boîte de dialogue Optimiser l'image avec l'IA, méthode « L'IA retouche l'image »](img/dlg-ai-image.jpg)

### Pourquoi le champ Accès IA est grisé

Le champ est verrouillé si aucun accès approprié n'est configuré. La boîte de dialogue affiche alors une remarque.

- L'accès **Claude (abonnement via Claude Code)** ne peut pas transmettre d'images et n'apparaît jamais ici.
- Pour **L'IA retouche l'image**, seuls les accès **OpenAI** et **Google Gemini** apparaissent, car seuls ceux-ci proposent un modèle d'image.
- Pour **L'IA propose des valeurs de réglage**, Claude avec une clé API, DeepSeek, Ollama et LiteLLM conviennent aussi, à condition que le modèle sélectionné puisse voir des images.

### L'IA retouche l'image

1. Choisissez l'**Accès IA** et, sous **Modèle d'image**, le modèle du fournisseur (pour OpenAI, par exemple gpt-image-2, gpt-image-1.5, gpt-image-1-mini ; pour Gemini, gemini-2.5-flash-image ou gemini-3-pro-image-preview). Vous pouvez saisir vos propres noms de modèles. Pour OpenAI, vous choisissez aussi la qualité **Élevée**, **Moyenne** ou **Faible** : plus elle est élevée, plus le résultat est précis, plus cela prend de temps et plus cela coûte.
2. Sous **Objectif**, choisissez le rendu souhaité : **Naturel et équilibré**, **Vivant, couleurs éclatantes**, **Chaud**, **Froid**, **Clair et accueillant**, **Ambiance, plus sombre** ou **Pour l'impression**.
3. Sous **Améliorer**, cochez les tâches :
    - **Supprimer la dominante de couleur, balance des blancs**
    - **Exposition et contraste**
    - **Couleurs naturelles et éclatantes**
    - **Mettre le ciel en valeur**
    - **Accentuer, faire ressortir les détails**
    - **Supprimer le bruit**
    - **Lisser la peau (portrait)**
    - **Restaurer une photo ancienne**
    - **Coloriser une photo noir et blanc**
4. Sous **Souhait**, vous pouvez aussi décrire avec vos propres mots ce qui doit changer, par exemple « ciel un peu plus bleu, visages plus clairs ».
5. Sous **Appliquer**, choisissez comment le résultat est intégré à l'image (voir ci-dessous).
6. Cliquez sur **Retoucher avec l'IA** (Entrée dans le champ **Souhait** a le même effet). La réponse prend généralement d'une demi-minute à deux minutes.

#### Appliquer : couleur et lumière ou image IA

- **Reporter couleur et lumière sur l'original** : l'original conserve sa pleine résolution, sa profondeur de couleur et sa netteté. Les couleurs, la balance des blancs, l'exposition et les corrections de grandes zones de l'IA sont transférées. C'est le réglage par défaut.
- **Utiliser l'image IA** : l'image de l'IA remplace l'original. Elle fait au plus 1536 pixels et est agrandie à la taille de l'original ; les détails peuvent changer.

Les tâches accentuer, supprimer le bruit, lisser la peau, restaurer et coloriser modifient le contenu de l'image. Elles ne peuvent pas être transférées sous forme de couleur et de lumière : si vous cochez l'une d'elles, TANGENTA règle automatiquement **Appliquer** sur **Utiliser l'image IA**.

> **Astuce :** Si l'IA a décalé ou redessiné l'image, la boîte de dialogue le signale. Avec « couleur et lumière », ce sont alors surtout la couleur et la luminosité globales qui sont transférées.

#### Variantes, intensité et réglage fin

Chaque nouveau clic sur **Autre variante** envoie une nouvelle requête et crée une autre variante. Sous **Variante**, vous comparez tous les résultats.

| Curseur | Effet |
|---|---|
| **Intensité (%)** | 0 % = original, 100 % = résultat de l'IA, jusqu'à 150 % amplifié |
| **Local (%)** | uniquement avec « couleur et lumière » : finesse avec laquelle les corrections de grandes zones de l'IA (ciel, zones éclaircies) sont transférées ; 0 = une seule correspondance de couleurs pour toute l'image |
| Température, Teinte, Saturation, Luminosité, Contraste, Tons clairs, Ombres, Tons moyens | réglage fin comme dans l'[Éditeur de réglage d'image](#dlg-image-adjust) |
| **Étirer d'abord les tons (comme Réglage automatique)** | correction tonale automatique avant les curseurs |

**OK** applique la variante sélectionnée avec tous les curseurs à l'image.

### L'IA propose des valeurs de réglage

1. Choisissez l'**Accès IA**, l'**Objectif** et, sous **L'IA peut modifier**, les domaines autorisés : **Dominante de couleur (température, teinte)**, **Exposition et contraste**, **Saturation**.
2. Saisissez un **Souhait** si nécessaire.
3. Cliquez sur **Demander à l'IA**. L'IA règle les curseurs ; un commentaire de l'IA apparaît sous le bouton.
4. Ajustez les curseurs si nécessaire ou cliquez sur **Redemander à l'IA**. **OK** applique les valeurs.

### Coûts

La facturation se fait à l'usage auprès du fournisseur, pas par TANGENTA. Pour la retouche d'image, TANGENTA envoie l'image avec au plus 1536 pixels ; pour les propositions de réglage, une copie réduite.

## Augmenter la résolution avec l’IA {#dlg-ai-upscale}

> **Procédure :** pas à pas dans [Augmenter la résolution des images pour l'impression](18-ablaeufe.md#workflow-upscale).

Une photo qui apparaît en grand à l'impression a besoin de beaucoup de pixels : environ 300 dpi à la taille imprimée. Si elle en a trop peu, elle paraît floue ou pixelisée. **Bitmaps > Augmenter la résolution avec l’IA …** recalcule l'image avec davantage de pixels. Une IA y ajoute des détails fins qui manquent dans l'original ; le résultat paraît plus net qu'un simple agrandissement.

- La taille sur la page reste exactement la même. Seuls les pixels sont remplacés ; le cadre, le recadrage, la rotation et les effets restent inchangés.
- Tout est calculé sur votre ordinateur. Aucune image ne quitte l'ordinateur et cela ne coûte rien.
- Un JPEG reste un JPEG (haute qualité), une image avec transparence est enregistrée en PNG. Les fichiers gardent ainsi une taille raisonnable.

Sélectionnez une image et ouvrez la boîte de dialogue. En « Simple », vous pouvez aussi utiliser **Augmenter la résolution** dans la barre contextuelle ou dans l'onglet **IA**.

| Champ | Signification |
|---|---|
| **Image :** | pixels de l'image et sa taille sur la page en mm |
| **Résolution :** | la résolution effective en dpi à cette taille |
| **Cible :** | **Pour l’impression : 300 dpi** (par défaut), **Pour les grands formats : 400 dpi**, **Taille double (2 ×)** ou **Taille quadruple (4 ×)**. En dessous figurent les nouveaux pixels, le facteur, la nouvelle résolution et la taille approximative du fichier. Si l'image atteint déjà la cible, la boîte de dialogue indique « rien à faire ». TANGENTA n'agrandit pas plus de huit fois. |
| **Qualité :** | **Meilleure qualité (photos)** : modèle Real-ESRGAN x4plus, pour les photos. **Rapide** : modèle Real-ESRGAN General x4v3, environ dix fois plus rapide, un peu plus doux. En dessous figurent la durée approximative et l'indication si c'est le processeur ou la carte graphique qui calcule. |
| **Images :** | **Uniquement l’image sélectionnée** ou **Toutes les images sous … dpi** dans le document. Le seuil est de 300 dpi ; la boîte de dialogue indique combien d'images sont en dessous. Sont comptées toutes les pages, la page maître et toutes les langues d'un document multilingue, chacune avec sa taille sur la page. |

**Aperçu :** à gauche, la boîte de dialogue montre le centre de l'image à la résolution cible, pixel par pixel : à gauche sans IA (simplement agrandi), à droite avec IA. Vous voyez ainsi avant le calcul ce qu'apporte l'IA.

**Augmenter la résolution** lance le calcul. Une fenêtre de progression indique l'avancement, par exemple pour plusieurs images « Augmentation de la résolution avec l’IA : image 2 sur 5 … ». Après **Annuler**, toutes les images restent telles qu'elles étaient. Toutes les images recalculées forment ensemble une seule étape d'annulation. La barre d'état indique ensuite combien d'images ont été traitées.

**Quelle qualité ?** Si une carte graphique dédiée calcule (voir [Carte graphique pour les modèles d'IA](09-ki.md#ai-gpu)), **Meilleure qualité (photos)** est présélectionné, sinon **Rapide**. Sur le processeur, « Meilleure qualité » peut facilement durer une demi-heure pour une grande photo ; « Rapide » suffit pour la plupart des imprimés. L'indication de durée se fonde sur des mesures effectuées sur votre ordinateur et devient plus précise à chaque exécution.

**Modèles :** l'installation standard fournit les deux modèles Real-ESRGAN (licence BSD-3-Clause). S'ils manquent, la boîte de dialogue affiche **Télécharger les modèles** : TANGENTA les télécharge une seule fois depuis Internet, les vérifie et les place dans le dossier des modèles. Vos images ne sont pas transmises.

> **Astuce :** Le contrôle en amont de **Partager en PDF** (en CMJN et PDF/X : bitmaps de moins de 150 dpi) et le rapport de [Rassembler pour la sortie](12-dateien.md#collect-output) (images de moins de 200 dpi) révèlent aussi les images trop petites. Tous deux proposent **Bitmaps > Augmenter la résolution avec l’IA …** comme solution.

> **Attention :** L'IA invente des détails. Pour du texte dans l'image, des visages et des motifs fins, elle peut se tromper. Vérifiez le résultat dans l'aperçu et avec un zoom de 100 %.

## Agrandir l'image avec l'IA {#dlg-ai-expand}

**Bitmaps > Agrandir l’image avec l’IA …** peint une bordure manquante autour d'une photo, en accord avec l'image : plus de ciel, plus de prairie, le prolongement d'un mur. C'est souvent nécessaire en mise en page : une photo au format portrait doit remplir un cadre au format paysage, ou il manque quelques millimètres de fond perdu au bord de la page pour l'impression.

L'original est conservé pixel par pixel. C'est seulement aux bords agrandis qu'il se fond doucement dans la nouvelle bordure, sur une bande étroite. L'image s'agrandit de la nouvelle bordure et reste en place.

| Réglage | Signification |
|---|---|
| **Agrandir** | **Remplir le cadre** : jusqu'au cadre, si l'image se trouve dans un cadre SuperClip ou si son cadre a été agrandi avec l'outil Forme. **Jusqu’au bord de la page avec fond perdu** : sur les côtés proches du bord de la page, au-delà du bord. **Proportions** : de manière égale des deux côtés, par exemple en 16:9 ou au format A. **Libre** : vos propres valeurs pour chaque côté. |
| **Fond perdu** | jusqu'où l'image dépasse le bord de la page (les imprimeries demandent généralement 2 ou 3 mm) |
| **Nouveau bord** | Gauche, Haut, Droite, Bas en mm, tels qu'ils apparaissent dans le document. Modifier une valeur ici bascule sur **Libre**. En dessous, vous voyez la nouvelle taille en mm et en pixels ainsi que la part de la nouvelle bordure dans la surface. |
| **Dans le nouveau bord** | vide = prolonger l'image de manière adaptée ; sinon un souhait, par exemple « plus de ciel avec des nuages » |
| **Accès IA**, **Modèle d'image** | accès à OpenAI ou Google Gemini avec une clé API, comme pour [Optimiser l'image avec l'IA](#dlg-ai-image) |

**Agrandir** envoie l'image à l'IA ; la fenêtre de progression montre ce qui se passe. Chaque nouvelle requête (**Autre variante**) donne une nouvelle variante ; parcourez-les avec les flèches. **Appliquer** insère la variante affichée ; **Édition > Annuler** rétablit l'image d'origine.

Bon à savoir :

- L'IA travaille avec au plus 1500 pixels environ. Avec les grandes photos, la nouvelle bordure est donc moins nette que l'original ; pour quelques millimètres de fond perdu, cela ne se remarque pas.
- Plus la nouvelle bordure est grande par rapport à l'image, plus l'IA doit inventer. Si elle est plus grande que l'image elle-même, la boîte de dialogue vous avertit.
- Pour un fond perdu sans IA, l'imposition propose **Compléter le fond perdu manquant (refléter le bord de page)**, voir [Préparer pour l'impression](12-dateien.md#print-ready).

## Assistant de détourage {#dlg-cutout-assistant}

> **Procédure :** pas à pas dans [Détourer une image](18-ablaeufe.md#workflow-cutout).

**Bitmaps > Assistant de détourage …** supprime l'arrière-plan d'une photo. Essayez d'abord l'IA : **Détourer avec l'IA** trouve le sujet et le marque. Si ce n'est pas tout à fait juste, corrigez à la main ou marquez tout à la main : vous peignez une bande sur le bord, remplissez l'intérieur, et TANGENTA calcule l'opacité de chaque pixel de la bande. Les cheveux fins sont préservés et les franges de couleur de l'ancien arrière-plan peuvent être supprimées.

![Assistant de détourage avec une bande verte autour d'une personne aux cheveux](img/dlg-cutout-assistant.jpg)

### Détourer avec l'IA {#dlg-cutout}

En haut de l'assistant, choisissez la **Méthode** et cliquez sur **Détourer avec l'IA** :

- **Local, au pixel près (hors ligne)** : un modèle de détourage trouve le sujet sur votre ordinateur. Aucune image ne quitte l'ordinateur.
- **OpenAI (contour depuis le cloud)** : envoie l'image à OpenAI (gpt-image-1.5). Seul le contour est utilisé ; les couleurs restent celles de l'original. Cela nécessite un accès OpenAI avec une clé API ; OpenAI facture les coûts.

L'IA pose la bande verte sur le bord et remplit le sujet ; l'aperçu apparaît aussitôt. Vérifiez les bords sur différents arrière-plans et en zoomant. Là où il manque quelque chose ou là où il en reste trop, corrigez avec les outils ci-dessous (voir les étapes). `Ctrl+Z` supprime à nouveau le marquage de l'IA.

Lors du premier détourage local, TANGENTA demande s'il doit télécharger une fois le modèle **BiRefNet** (environ 224 MB, licence MIT). Le fichier est vérifié et enregistré dans le dossier de données du programme sous `models`. Ensuite, le détourage fonctionne sans Internet.

> **Remarque :** Le détourage local nécessite ONNX Runtime. Il est inclus dans les paquets pour Windows, Linux et les Mac avec puce Apple ; sur les Mac avec processeur Intel, vous l'installez vous-même (voir [Questions fréquentes](16-fragen.md)). Le détourage à la main fonctionne sans lui.

### Procédure à la main

1. **Tracer le bord** : faites glisser une bande sur le bord de l'objet, à moitié sur l'objet, à moitié sur l'arrière-plan. Pour les cheveux et la fourrure, peignez plus large afin que toutes les mèches fines se trouvent dans la bande verte. Le bord de l'image ferme la bande.
2. **Remplissage** : cliquez à l'intérieur du bord (pas sur la bande) pour remplir l'objet. Si presque toute l'image est ensuite remplie, le bord présente une lacune : annulez l'étape, fermez la lacune avec **Tracer le bord** et remplissez à nouveau.
3. Cliquez sur **Aperçu**. TANGENTA calcule les bords ; une barre de progression indique l'avancement. Une fois l'aperçu calculé, il est recalculé automatiquement après chaque modification.
4. Vérifiez le résultat sur différents arrière-plans. S'il manque quelque chose ou s'il reste de l'arrière-plan, corrigez le bord à cet endroit avec **Tracer le bord** et la **Gomme**, puis remplissez à nouveau avec **Remplissage**.
5. Choisissez le **Résultat** et cliquez sur **OK**.

### Outils

| Outil | Effet |
|---|---|
| **Tracer le bord** | peint la bande verte sur le bord |
| **Gomme** | efface le bord tracé et le remplissage |
| **Remplissage** | remplit l'intérieur du bord |
| **Main** | déplace l'image ; également en maintenant la `barre d'espace` ou avec le bouton central de la souris |

Sous **Options de l'outil**, vous réglez la **Taille de la pointe** en pixels ; les touches `[` et `]` la diminuent et l'augmentent. La molette de la souris zoome ; les boutons au-dessus de l'image font un zoom avant, un zoom arrière et affichent l'image en **Taille réelle (1:1)** ou en **Image entière**. La zone **Conseils** explique l'outil actuellement sélectionné.

### Aperçu

- **Afficher le marquage**, **Afficher le remplissage** : afficher ou masquer la bande et le remplissage.
- **Afficher l'image originale** : afficher l'image non modifiée.
- **Arrière-plan** : **Damier**, **Blanc**, **Noir**, **Gris** ou **Vert**. Vérifiez les bords sur des arrière-plans clairs et sombres : cela révèle les franges et les restes.

### Bords

| Réglage | Effet |
|---|---|
| **Supprimer la frange de couleur** | Les bords semi-transparents (cheveux) prennent la couleur de l'objet au lieu de celle de l'ancien arrière-plan. |
| **Déplacer le bord** | déplacer le bord vers l'intérieur (−) ou vers l'extérieur (+), en pixels ; contre les franges claires ou sombres |
| **Bord adouci** | rend le bord plus doux |
| **Dureté des bords** | rend les transitions semi-transparentes plus dures |

### Résultat

- **Détourage** : l'image est remplacée par le sujet détouré.
- **Détourage et image originale** : le sujet est placé comme copie à la même position, au-dessus de l'original inchangé.

### Annuler

Dans l'assistant, `Ctrl+Z` annule la dernière étape et `Ctrl+Y` la rétablit (également via les boutons sous l'image). **Réinitialiser** supprime tous les marquages. Après **OK**, l'ensemble du détourage constitue une seule étape d'annulation dans le document.
