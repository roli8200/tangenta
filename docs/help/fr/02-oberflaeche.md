# L'interface

Ce chapitre montre où se trouve chaque élément dans la fenêtre principale : menus, barres, boîte à outils, palette de couleurs, menus fixes, barre d'état et règles. Il traite aussi du zoom et des modes d'affichage, des fenêtres de document multiples et de l'échange via le presse-papiers.

Ce chapitre décrit la perspective « Avancé » avec tous les outils. La perspective « Simple » affiche à la place une barre latérale avec modèles, éléments, texte et photos, une barre contextuelle épurée et la bande des pages ; elle a son propre chapitre : [Travailler simplement](21-einfach.md). Vous changez à tout moment avec le bouton en haut à droite, à côté des menus, qui affiche la perspective actuelle, ou sous **Fenêtre > Perspective** ; le document reste tel quel.

## La fenêtre principale en un coup d'œil

![fenêtre principale avec les zones légendées (barre de menus, barre d'outils standard, barre de propriétés, boîte à outils, zone de dessin avec règles, onglets de page, menus fixes, palette de couleurs, barre d'état)](img/main-window.png)

| Zone | Emplacement | Utilisation |
|---|---|---|
| Barre de menus | en haut | toutes les commandes, classées par thème |
| Barre d'outils standard | sous la barre de menus | Nouveau, Ouvrir, Enregistrer, presse-papiers, Annuler, Niveau de zoom, Aligner sur, Assistant IA |
| Barre de propriétés | en dessous | champs pour l'objet ou l'outil sélectionné |
| Boîte à outils | à gauche | outils de dessin et de modification |
| Zone de dessin | au centre | la page avec les règles, les onglets de page en bas |
| Menus fixes | à droite | Gestionnaire d'objets, Propriétés de l'objet et autres fenêtres sous forme d'onglets |
| Palette de couleurs | tout à droite | couleur de remplissage et de contour en un clic |
| Barre d'état | en bas | position de la souris, informations sur la sélection, le remplissage et le contour |

Pour choisir les barres visibles, utilisez **Outils > Options > Espace de travail > Personnalisation > Barres de commandes** : Barre de menus, Barre d'état, Standard, Barre de propriétés, Boîte à outils et Règles.

[Vidéo : Les bases de TANGENTA pour débutants – tous les outils importants en un cours](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## Barre de menus

| Menu | Contenu |
|---|---|
| Fichier | Nouveau, Ouvrir, Fermer, Enregistrer, Importer, Exporter, Partager en PDF, Imprimer, Aperçu avant impression, Imposition, Quitter |
| Édition | Annuler, Répéter, presse-papiers, Symbole, Dupliquer, Cloner, Duplication multiple, Tout sélectionner, Rechercher et remplacer, Propriétés de l'objet |
| Insertion | Image depuis un fichier, Image depuis la recherche, Générer une image avec l’IA, Mise en page, Placer une page, Créer un nouveau tableau, Graphique, Code QR, Code-barres, QR-facture suisse, Étiquettes, Maquette |
| Affichage | modes d'affichage, Affichage multipage, Aperçu plein écran, Zoom, Règles, Repères, Grille, Aligner sur, Taille de l'interface, Langue |
| Mise en page | insérer, dupliquer, renommer, supprimer, déplacer et parcourir des pages, changer l'orientation |
| Disposition | Transformations, Aligner et distribuer, Ordre, Grouper, Convertir en courbes, Fusionner, Mise en forme, Verrouiller, Miroir, Remplissage, Contour |
| Effets | Flou, Transparence, Ajuster, Correction, Mélange, Contour, Enveloppe, Extrusion, Lentille, Perspective, SuperClip et plus encore |
| Bitmaps | Recherche d'images, Optimiser l'image avec l'IA, Augmenter la résolution avec l'IA, Agrandir l'image avec l'IA, Assistant de détourage (également avec IA), vectorisation, effets bitmap |
| Texte | Adapter le texte au trajet, Puces, Lettrine, Cadres de texte courant, Vérification orthographique |
| Tableau | insérer, sélectionner, supprimer et distribuer des tableaux, fusionner les cellules |
| Outils | Options, Assistant IA, Scripts |
| Fenêtre | organiser et changer de fenêtre de document, Menus fixes, Perspective |
| Aide | Sommaire de l’aide, TANGENTA sur le Web, Rechercher une nouvelle version, Envoyer un avis, À propos de TANGENTA |

La plupart des commandes de menu affichent une icône et, le cas échéant, le raccourci clavier. Lorsque vous cliquez avec le bouton droit sur des objets, TANGENTA affiche un menu contextuel : Grouper, Convertir en courbes, Séparer, Annuler, Couper, Copier, Supprimer, Verrouiller l'objet et Ordre.

## Barre d'outils standard

De gauche à droite, la barre d'outils standard contient :

- **Nouveau**, **Ouvrir**, **Enregistrer**
- **Couper**, **Copier**, **Coller**
- **Annuler** et **Rétablir**
- le champ **Niveau de zoom** : « Zoom sur la page » ou un niveau fixe de 10 % à 1600 % ; vous pouvez aussi saisir un nombre et confirmer avec `Enter`
- le bouton **Aligner sur** avec les mêmes commutateurs que **Affichage > Aligner sur** (Repères, Objets, Page, Grille, Repères dynamiques, Repères d'alignement, Grille de ligne de base)
- le bouton **Assistant IA** avec les commandes d’IA réunies : **Créer du contenu avec l’IA …** ouvre le menu fixe IA ; **Générer une image avec l’IA …**, **Optimiser l'image avec l'IA …**, **Agrandir l’image avec l’IA …** et **Augmenter la résolution avec l’IA …** sont les mêmes commandes que dans le menu **Bitmaps**. Ce qui n’est pas possible pour l’instant, par exemple sans image sélectionnée, est grisé.

## Barre de propriétés

La barre de propriétés s'adapte : elle affiche toujours les champs qui correspondent à l'outil actif et à la sélection.

- **Rien n'est sélectionné** : format de papier, largeur et hauteur de la page, portrait ou paysage, « Toutes les pages » ou « Page active », unités, distance de décalage pour les touches fléchées et distance de duplication.
- **Un objet est sélectionné** : position, taille, échelle, angle de rotation, miroir, épaisseur du contour, style de ligne et pointes de flèche, plus des champs selon le type d'objet (par exemple les rayons des angles pour un rectangle ou la police pour un texte).
- **Un outil est actif** : les réglages de l'outil, comme le nombre de pointes du polygone.

Les champs numériques calculent : saisissez `297/2` ou `(210-20)*0.5`. La virgule décimale fonctionne aussi. `Enter` ou la sortie du champ applique la valeur. Avec une unité après le nombre (`10 pt`, `2 in`, `3 cm`), TANGENTA convertit la valeur.

<!-- Image: property bar with nothing selected and with a rectangle selected -->

## Boîte à outils

La boîte à outils sur le bord gauche contient les outils. Un clic sélectionne un outil ; beaucoup ont aussi un raccourci clavier, indiqué dans l'info-bulle.

- **Menus déroulants** : les boutons comportant un petit triangle regroupent des outils apparentés. Cliquez sur le triangle ou maintenez le bouton de la souris enfoncé pour ouvrir le menu déroulant. Le bouton affiche ensuite le dernier outil choisi.
- **Contour** et **Remplissage** : ces deux boutons ouvrent une liste de commandes, par exemple Plume de contour, Couleur de contour, Filet ou Remplissage uniforme, Remplissage dégradé, Remplissage motif.
- **Recherche d'images** : tout en bas ; ouvre la recherche de photos et d'icônes libres.
- `Space` sur la zone de dessin bascule entre l'outil Sélecteur et le dernier outil utilisé.

Les groupes de haut en bas :

| Groupe | Outils |
|---|---|
| Sélecteur | Sélecteur |
| Forme | Forme, Barbouillage, Tourbillon, Attraction, Répulsion, Maculage, Rendre rugueux, Transformation libre |
| Rognage | Rognage, Couteau, Gomme, Supprimer le segment virtuel |
| Zoom | Zoom, Panoramique |
| Courbes | Main levée, Ligne 2 points, Bézier, Média artistique, Dessin intelligent, Plume, B-Spline, Polyligne, Courbe 3 points |
| Rectangle | Rectangle, Rectangle 3 points |
| Ellipse | Ellipse, Ellipse 3 points |
| Polygone | Polygone, Étoile, Étoile complexe, Papier millimétré, Spirale |
| Formes parfaites | Formes de base, Formes de flèches, Formes d'organigramme, Formes de bannières et d'étoiles, Formes de légendes |
| Texte, Tableau | Texte, Tableau |
| Cote | Cote parallèle, Cote horizontale ou verticale, Cote angulaire |
| Connecteur | Connecteur droit, Connecteur à angle droit, Connecteur à angle droit arrondi |
| Pipette | Pipette couleur, Pipette d'attributs |
| Outils interactifs | Remplissage interactif, Remplissage maillé, Remplissage intelligent, Mélange, Contour, Déformer, Ombre portée, Ombre bloc, Enveloppe, Extrusion, Transparence, Flou |

Chaque outil est décrit dans le chapitre [Outils](03-werkzeuge.md).

## Palette de couleurs

La palette de couleurs est une barre étroite sur le bord droit de la fenêtre, à droite des menus fixes.

- **Clic gauche** sur une nuance : couleur de remplissage de la sélection.
- **Clic droit** sur une nuance : couleur de contour de la sélection.
- **Glisser** une nuance sur un objet : remplit cet objet, même s'il n'est pas sélectionné.
- Le bouton en haut de la palette la déploie pour afficher davantage de couleurs à la fois.
- Avec le remplissage interactif, un clic sur la palette colore le nœud de dégradé sélectionné.

Pour en savoir plus sur les couleurs, voir le chapitre [Remplissage et contour](05-fuellung-kontur.md).

## Menus fixes

Les menus fixes sont des fenêtres de travail qui s'ancrent à droite de la zone de dessin. Plusieurs menus fixes sont empilés sous forme d'onglets ; les onglets sont disposés verticalement le long du bord droit de la zone d'ancrage. Un clic sur un onglet amène la fenêtre correspondante au premier plan.

Pour les afficher ou les masquer : **Fenêtre > Menus fixes** et l'élément souhaité. Une coche indique quelles fenêtres sont ouvertes.

| Menu fixe | Utilisation | Aide |
|---|---|---|
| Gestionnaire d'objets | pages, calques et objets sous forme d'arborescence | [Gestionnaire d'objets](11-seiten-ebenen.md#docker-objects) |
| Mise en forme | souder, découper, intersection avec aperçu | [Menu fixe Mise en forme](04-objekte.md#docker-shaping) |
| Propriétés de l'objet | toutes les propriétés de la sélection (`Alt+Enter`) | [Propriétés de l'objet](05-fuellung-kontur.md#docker-properties) |
| Gestionnaire de symboles | symboles du document (`Ctrl+F3`) | [Symboles et clones](07-effekte.md#docker-symbols) |
| Transformations | Position, Rotation, Mise à l'échelle et miroir, Taille, Inclinaison | [Menu fixe Transformations](04-objekte.md#docker-transform) |
| Scripts | éditeur de scripts JavaScript | [Scripts](14-skripte.md#docker-script) |
| Lentille | effets de lentille (`Alt+F3`) | [Lentille](07-effekte.md#docker-lens) |
| Enveloppe | enveloppes avec préréglages (`Ctrl+F7`) | [Enveloppe](07-effekte.md#docker-envelope) |
| Angles | arrondir, festonner ou chanfreiner les angles | [Menu fixe Angles](04-objekte.md#docker-corners) |
| Propriétés du texte | espacements, retraits, colonnes et habillage du texte | [Menu fixe Propriétés du texte](06-text.md#docker-text) |
| Styles | styles de paragraphe, de caractère, d'objet et de couleur | [Styles](06-text.md#docker-styles) |
| Effets de tracé | effets de tracé, dessin symétrique et en perspective | [Effets de tracé](07-effekte.md#docker-path-effects) |
| 3D | forme, matériau, lumière et scène des objets en 3D réelle | [Menu fixe 3D](07-effekte.md#docker-3d-settings) |
| Effets | effets bitmap d'un objet sous forme de pile | [Effets bitmap sur les objets vectoriels](07-effekte.md#docker-effects) |
| Ajustements | corrections d'image avec des curseurs | [Ajustements](07-effekte.md#docker-adjustments) |
| Média artistique | bibliothèque de traits pour le pinceau et le pulvérisateur | [Menu fixe Média artistique](03-werkzeuge.md#docker-artistic) |
| Pages | miniatures de toutes les pages | [Menu fixe Pages](11-seiten-ebenen.md#docker-pages) |
| IA | Assistant IA (`Ctrl+Alt+K`) | [Assistant IA](09-ki.md#docker-ai) |

Dans la barre de titre de chaque menu fixe se trouvent, à droite, trois petits boutons : **?** ouvre l'aide sur ce menu fixe (comme `F1` lorsque vous y travaillez), les deux autres servent à détacher et à fermer.

Déplacer les menus fixes :

- Si vous faites glisser un menu fixe par sa barre de titre hors de la zone d'ancrage, il flotte librement au-dessus de la fenêtre principale.
- Si vous le ramenez vers le bord droit ou gauche de la fenêtre, il s'ancre à nouveau. Si vous le relâchez au-dessus d'un autre menu fixe, il y devient un onglet supplémentaire.

TANGENTA mémorise la position et la taille des menus fixes lorsque vous quittez le programme.

![zone d'ancrage avec onglets verticaux, Gestionnaire d'objets au premier plan](img/docker-objects.png)

## Zone de dessin, règles et onglets de page

La zone de dessin affiche la page active. Les règles se trouvent à gauche et en haut, dans l'unité de mesure que vous avez définie.

- **Tirer un repère** : faites glisser depuis une règle vers la zone de dessin. Ramener le repère dans la règle ou appuyer sur `Del` supprime le repère (voir [Pages et calques](11-seiten-ebenen.md#guides)).
- **Déplacer l'origine** : faites glisser depuis l'angle entre les deux règles vers la zone de dessin. La nouvelle origine se trouve alors à cet endroit.
- **Réglages des règles** : double-cliquez sur l'angle entre les règles. Cela ouvre **Outils > Options > Document > Règles**.
- **Afficher ou masquer les règles** : **Affichage > Règles**.

Sous la zone de dessin se trouve la barre des pages :

- les boutons « Première page », « Page précédente », « Page suivante », « Dernière page » ainsi que « Insérer une page avant » et « Insérer une page après »
- l'affichage du numéro de page, par exemple « 1 sur 3 »
- un onglet par page : un clic change de page, un glisser réorganise les pages, un clic droit ouvre les commandes de page

`Page Up` et `Page Down` passent à la page précédente et à la page suivante.

## Barre d'état

La barre d'état en bas affiche :

- à gauche, la position du pointeur de la souris sur la page
- au milieu, des informations sur la sélection et de courts messages, comme « Enregistré : … » ou des indications de l'outil actif
- à droite, le remplissage et le contour de la sélection
- pendant les opérations longues (ouverture, enregistrement, importation, exportation, PDF, impression, publipostage, vectorisation, effets), un cercle qui tourne à droite, un texte avec pourcentage et une barre de progression bleue ; le pointeur de la souris se transforme en sablier (en flèche avec sablier lorsque TANGENTA continue de calculer en arrière-plan – vous pouvez alors continuer à travailler)

## Zoom et affichage

### Zoomer et faire défiler

| Action | Effet |
|---|---|
| molette de la souris | zoomer |
| `Ctrl` + molette de la souris, `Shift` + molette de la souris | déplacer la vue |
| glisser avec le bouton central de la souris | déplacer la vue |
| **Affichage > Zoom avant** (`Ctrl++`) | zoomer en avant |
| **Affichage > Zoom arrière** (`F3`) | zoomer en arrière |
| **Affichage > Zoom sur la page** (`Shift+F4`) | afficher la page entière |
| **Affichage > Zoom sur la sélection** (`Shift+F2`) | la sélection remplit la fenêtre |
| **Affichage > Zoom sur tous les objets** (`F4`) | afficher tous les objets |
| Outil Zoom (`Z`) | un clic zoome en avant, `Shift`+clic ou un clic droit zoome en arrière, un rectangle tracé remplit la fenêtre |
| Outil Panoramique (`H`) | déplacer la vue avec la souris |

Pour choisir si la molette de la souris zoome ou fait défiler, utilisez le champ « Action par défaut de la molette de la souris : » sous **Outils > Options > Espace de travail > Affichage**. D'autres réglages de zoom et de panoramique se trouvent sous **Outils > Options > Espace de travail > Boîte à outils > Zoom/Panoramique**.

### Modes d'affichage

Dans le menu **Affichage**, vous choisissez la précision avec laquelle TANGENTA dessine :

| Affichage | Rendu |
|---|---|
| Fil de fer simple | contours uniquement ; les bitmaps apparaissent sous forme de cadres |
| Fil de fer | contours uniquement ; les bitmaps apparaissent en niveaux de gris |
| Brouillon | remplissages et contours sans lissage, sans flou, transparence ni modes de fusion ; effets bitmap masqués |
| Normal | comme Brouillon, mais avec les effets bitmap |
| Amélioré | rendu complet avec lissage (par défaut) |
| Pixel | tel que la page apparaîtrait sous forme d'image pixel à 96 dpi, agrandie sans lissage |

Vous trouvez le même réglage sous **Outils > Options > Document > Général** dans le champ « Mode d'affichage : ».

Autres commandes d'affichage :

- **Affichage > Affichage multipage** affiche toutes les pages côte à côte et modifiables ; **Affichage > Zoom sur toutes les pages** les fait toutes tenir dans la fenêtre.
- **Affichage > Aperçu plein écran** (`F9`) affiche la page sans fenêtres ni barres. **Affichage > Aperçu des objets sélectionnés** n'affiche que la sélection.
- **Affichage > Règles**, **Repères**, **Grille** et **Grille de ligne de base** activent et désactivent ces aides.
- **Affichage > Aligner sur** définit sur quoi les objets s'alignent lors du dessin et du déplacement (voir [Modifier des objets](04-objekte.md#snapping)).
- **Affichage > Profondeur de couleur de l'écran …** indique combien de bits par canal de couleur vos écrans utilisent.

## Plusieurs documents {#windows}

TANGENTA ouvre chaque document dans sa propre fenêtre de document à l'intérieur de la fenêtre principale. Au départ, la fenêtre de document est agrandie et occupe toute la zone de dessin ; les nouvelles fenêtres de document reprennent cet état. Après **Fenêtre > Cascade** ou **Fenêtre > Mosaïque**, vous voyez plusieurs documents en même temps.

Le menu **Fenêtre** contient :

| Commande | Effet |
|---|---|
| Cascade | dispose les fenêtres de document en cascade |
| Mosaïque | répartit l'espace entre toutes les fenêtres de document |
| Fenêtre suivante (`Ctrl+F6`) | passe au document suivant |
| Fenêtre précédente (`Ctrl+Shift+F6`) | passe au document précédent |
| Fermer (`Ctrl+F4`) | ferme le document actif |
| Fermer tout | ferme tous les documents |
| Menus fixes | affiche et masque les menus fixes |
| liste numérotée | tous les documents ouverts ; le document actif est coché, un clic amène un document au premier plan |

Astuces :

- Si le document actif est vide, sans titre et non modifié, un document nouvellement ouvert le remplace au lieu d'ouvrir une autre fenêtre.
- Pour copier des objets d'un document à un autre, utilisez `Ctrl+C` et `Ctrl+V`.
- Lorsque vous quittez le programme, TANGENTA amène chaque document modifié au premier plan et demande s'il faut l'enregistrer.

<!-- Image: two document windows side by side, Window menu open -->

## Presse-papiers et autres programmes {#clipboard}

TANGENTA échange du contenu avec d'autres programmes via le presse-papiers, dans les deux sens.

### Copier depuis TANGENTA

**Édition > Copier** (`Ctrl+C`) et **Édition > Couper** (`Ctrl+X`) placent la sélection dans le presse-papiers sous plusieurs formes à la fois :

- en tant qu'objets TANGENTA, pour les coller dans TANGENTA avec toutes leurs propriétés
- en tant que graphique vectoriel SVG, par exemple pour Inkscape ou les programmes bureautiques qui acceptent le SVG
- en tant que PNG avec transparence et en tant que bitmap, pour la retouche d'image, le traitement de texte et l'e-mail (au maximum 300 dpi et 4000 pixels sur le côté le plus long)
- en tant que texte, si la sélection contient des objets texte

Les objets verrouillés peuvent être copiés, mais pas coupés.

### Coller dans TANGENTA

**Édition > Coller** (`Ctrl+V`) prend le meilleur format disponible dans cet ordre :

1. objets TANGENTA
2. fichiers (images, graphiques vectoriels), par exemple copiés depuis le gestionnaire de fichiers
3. graphiques vectoriels SVG, collés sous forme d'objets modifiables
4. image (PNG, avec transparence)
5. image (bitmap)
6. texte, collé sous forme de texte artistique au centre de la page

Lors du collage, TANGENTA réduit les grandes images, comme les captures d'écran, au format de la page. Le collage et la mise à l'échelle forment ensemble une seule étape d'annulation.

Si vous souhaitez un format précis, choisissez **Édition > Collage spécial …** et le format souhaité dans le champ « En tant que : ». Vous pouvez ainsi, par exemple, coller le texte d'une page web en tant que texte plutôt qu'en tant qu'image.

> **Astuce :** Vous pouvez aussi glisser des images directement depuis le gestionnaire de fichiers ou le navigateur sur la zone de dessin.
