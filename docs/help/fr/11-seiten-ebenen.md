# Pages, calques et repères

Un document peut comporter de nombreuses pages, ainsi qu'une page maître pour tout ce qui doit apparaître sur chaque page. Ce chapitre explique comment ajouter, organiser et redimensionner des pages, comment travailler avec les calques et le Gestionnaire d'objets, et comment les repères, les grilles et les règles vous aident à placer les objets avec précision.

## Pages {#pages}

### Changer de page

- Cliquez sur l'onglet d'une page en bas de la fenêtre du document.
- Appuyez sur `Page Up` / `Page Down` ou choisissez **Mise en page > Page précédente** / **Mise en page > Page suivante**.
- Double-cliquez sur une miniature dans le menu fixe [Pages](#docker-pages).

### Insérer, supprimer et organiser des pages

Vous trouvez les commandes de page dans le menu **Mise en page**, dans le menu contextuel d'un onglet de page (clic droit) et dans le menu fixe **Pages** :

| Commande | Effet |
|---|---|
| **Insérer une page** | ouvre la boîte de dialogue **Insérer des pages** : **Nombre de pages :**, **Insérer :** **Avant** ou **Après**, par rapport à **Page :** |
| **Insérer une page avant** / **Insérer une page après** | une page vide directement à côté de la page active (menu contextuel) |
| **Dupliquer la page …** | copie la page ; vous choisissez **Avant la page sélectionnée** ou **Après la page sélectionnée** et **Copier uniquement les calques** (page vide avec les mêmes calques) ou **Copier les calques et leur contenu** |
| **Renommer la page …** | un **Nom de la page :** personnalisé ; si le champ reste à « Page n », la page conserve son nom automatique |
| **Déplacer la page …** | déplace la page vers une **Nouvelle position :** |
| **Supprimer la page** | supprime la page active, contenu compris |
| **Changer l'orientation de la page** | bascule entre portrait et paysage |

Le moyen le plus rapide de réordonner les pages consiste à faire glisser un onglet de page vers une nouvelle position.

### Insérer des pages {#dlg-insert-pages}

**Mise en page > Insérer une page** (également **Insérer des pages …** dans le menu contextuel d'un onglet de page ou dans le menu fixe Pages) :

| Champ | Effet | Par défaut |
|---|---|---|
| **Nombre de pages :** | combien de pages vides (1 à 999) | 1 |
| **Insérer :** | **Avant** ou **Après** | Après |
| **Page :** | avant ou après quelle page | la page active |

Dans un document multilingue, les nouvelles pages sont créées dans toutes les langues.

### Dupliquer la page {#dlg-duplicate-page}

**Mise en page > Dupliquer la page …** copie la page active :

| Champ | Effet | Par défaut |
|---|---|---|
| **Insérer la nouvelle page :** | **Avant la page sélectionnée** ou **Après la page sélectionnée** | Après |
| **Copier uniquement les calques** | une page vide avec les mêmes calques | |
| **Copier les calques et leur contenu** | une copie complète avec tous les objets | activé |

### Déplacer la page {#dlg-move-page}

**Mise en page > Déplacer la page …** place une page à un autre endroit :

| Champ | Effet | Par défaut |
|---|---|---|
| **Page :** | quelle page (numéro) | la page active |
| **Nouvelle position :** | à quelle position elle va ; les autres pages se décalent | la page active |

C'est plus rapide en faisant glisser l'onglet de page ou la miniature du menu fixe Pages vers la nouvelle position.

> **Astuce :** Si vous avez supprimé une page par erreur, **Édition > Annuler** la rétablit.

### Taille de page

Lorsque rien n'est sélectionné, la barre de propriétés de l'outil Sélecteur affiche les paramètres de la page :

| Champ | Effet |
|---|---|
| **Format de papier** | un format standard comme A4, ou **Personnalisé** |
| **Largeur de la page**, **Hauteur de la page** | dimensions personnalisées ; la page s'agrandit ou se réduit de la même façon de tous les côtés, le contenu reste au milieu |
| **Portrait**, **Paysage** | orientation |
| **Toutes les pages** / **Page active** | si la taille s'applique à toutes les pages ou seulement à la page active |
| **Unités :** | unité de mesure des règles et de tous les champs numériques |
| **Distance de décalage (touches fléchées)** | distance parcourue par un objet à chaque pression sur une touche fléchée |
| **Distance de duplication horizontale** / **Vertical** | décalage lors de la duplication |

Pour d'autres options, allez dans **Outils > Options … > Document > Taille de page** (`Ctrl+J`), notamment **Appliquer la taille à la page active uniquement**, **Afficher le bord de la page** et **Fond perdu :**.

Dans l'affichage multipage, vous pouvez aussi redimensionner une page avec la souris (voir ci-dessous).

[Vidéo : gérer plusieurs pages : menu fixe Pages et affichage multipage](https://www.youtube.com/watch?v=snarzYb2rqY)

## Menu fixe Pages {#docker-pages}

Le menu fixe **Pages** (**Fenêtre > Menus fixes > Pages**) affiche toutes les pages sous forme de miniatures.

- **Rechercher** : filtre les pages par nom.
- **Ajouter une page** : insère une page vide après la page active.
- **Supprimer la page** : supprime la page active.
- **Affichage multipage** : active ou désactive l'affichage multipage.
- **Paramètres de l'affichage multipage** (icône d'engrenage) : **Disposition :** **Grille**, **Horizontal** ou **Vertical**, ainsi que **Colonnes :** et **Espacement :**.
- **Options** : toutes les commandes de page sous forme de menu.
- En bas, choisissez **Affichage en liste** ou **Affichage en grille**, et réglez la **Taille des miniatures** avec le curseur.

Faites glisser une miniature vers une autre position pour déplacer la page ; une ligne bleue indique le point d'insertion. Double-cliquez sur une miniature pour afficher la page.

![Menu fixe Pages en affichage en grille avec six miniatures](img/docker-pages.png)

## Affichage multipage

**Affichage > Affichage multipage** affiche toutes les pages côte à côte ; toutes restent modifiables. **Affichage > Zoom sur toutes les pages** zoome de façon à rendre toutes les pages visibles.

- Cliquez à l'intérieur d'une page pour en faire la page active.
- Faites glisser des objets d'une page à une autre.
- Cliquez sur le nom d'une page pour sélectionner la page ; faites un clic droit dessus pour afficher les commandes de page.
- Lorsqu'une page est sélectionnée, faites glisser ses poignées pour l'agrandir ou la réduire. Maintenez `Shift` enfoncée pour la garder centrée.

Vous définissez la disposition dans le menu fixe **Pages**, sous l'icône d'engrenage.

<!-- Image: Multi-page view with four pages in a grid, one page selected -->

## Vue livre {#book-view}

> **Procédures :** pas à pas dans [Livres et documents longs](18-ablaeufe.md#workflow-book) et [Brochure en piqûre à cheval](18-ablaeufe.md#workflow-booklet).

**Affichage > Vue livre** affiche le document comme une brochure posée devant vous sur la table. Au début, vous ne voyez que la couverture ; la tranche à droite montre les pages encore à venir. Ensuite, deux pages sont toujours ouvertes côte à côte : 2 et 3, 4 et 5 … La dernière page (quatrième de couverture) est seule à gauche.

- **Tourner les pages :** cliquez sur le coin corné en bas à droite ; il se soulève lorsque la souris passe dessus. La feuille tourne autour du dos, puis la double page suivante s'ouvre devant vous. Le coin corné en bas à gauche permet de revenir en arrière. `Page Down` et `Page Up` tournent aussi les pages.
- **Mettre en page :** les deux pages de la double page sont modifiables ; un clic sur l'autre page agit immédiatement sur celle-ci. Les objets peuvent passer par-dessus la reliure (le milieu), par exemple une image sur les deux pages : elle apparaît sur les deux pages, dans le PDF comme à l'impression.
- **Reliure :** l'ombre au milieu et les bords des pages ne sont affichés qu'à l'écran.
- **Autres affichages :** un objet appartient à la page sur laquelle vous l'avez créé. Si vous désactivez la vue livre, le document reste un livre : ce qui passe par-dessus la reliure est aussi affiché sur la page voisine, et le PDF et l'impression le restituent sur les deux pages, chaque page avec sa partie, coupée à la reliure. Vous modifiez l'objet sur sa propre page. Vous pouvez désactiver ce comportement sous **Outils > Options … > Document > Mise en page** (vue livre désactivée) avec **Livre : imprimer les objets qui passent la reliure sur les deux pages**.
- **Texte par-dessus la reliure :** un titre peut s'étendre sur les deux pages ; laissez un petit espace au milieu pour qu'aucune lettre ne disparaisse dans le pli.
- **Langues :** les onglets de langue changent la langue de tout le livre ; **Côte à côte** place en dessous la double page de la deuxième langue (voir [Documents multilingues](#languages)).

Pour créer un nouveau livre, utilisez **Nouveau document …** sur la page d'accueil ou **Fichier > Nouveau** avec l'affichage **Vue livre (livre, brochure)**. Si **Fichier > Nouveau** crée immédiatement un document sans rien demander, activez « Afficher la boîte de dialogue « Nouveau document » » sous **Outils > Options … > Espace de travail > Général**. Pour les brochures agrafées, choisissez un nombre de pages divisible par 4. La vue livre est enregistrée avec le document.

## Page maître

La page maître contient tout ce qui doit apparaître sur **chaque** page, comme un logo, un en-tête, un arrière-plan ou une bordure de page.

- **Disposition > Déplacer vers la page maître** déplace les objets sélectionnés vers la page maître. Ils apparaissent alors sur toutes les pages.
- **Disposition > Déplacer vers la page actuelle** les ramène sur la page active.

Lorsqu'un objet de la page maître est sélectionné, la barre d'état affiche le suffixe « (page maître) ». Dans le [Gestionnaire d'objets](#docker-objects), la page maître se trouve tout en haut.

Une page de ce document ou d'un autre peut aussi être posée sur une autre page comme objet lié, par exemple une annonce dans un magazine ou un flyer réduit dans une vue d'ensemble : voir [Placer une page](12-dateien.md#dlg-place-page).

## Documents multilingues {#languages}

> **Procédure :** pas à pas dans [Documents multilingues](18-ablaeufe.md#workflow-languages).

Un document peut exister en plusieurs langues, par exemple une brochure en allemand, en anglais et en français. Chaque page existe alors dans chaque langue comme une page à part entière : les textes, les images et la mise en page peuvent être modifiés librement pour chaque langue, la structure des pages reste commune.

### Ajouter une langue {#dlg-new-language}

1. Choisissez **Mise en page > Langues > Nouvelle langue …** (ou « + » dans la barre des langues). En haut, la boîte de dialogue **Nouvelle langue** explique : chaque page est créée comme copie dans la nouvelle langue ; textes, images et mise en page peuvent ensuite être modifiés librement par langue, et les nouvelles pages existent automatiquement dans toutes les langues.
2. **Langue du document :** la première fois, choisissez la langue dans laquelle le document est rédigé (par exemple « Deutsch (Schweiz) ») ; ensuite, elle est seulement affichée. **Nouvelle langue :** choisissez la langue cible ; la liste propose une langue qui n'existe pas encore dans le document.
3. Avec **Traduire tout de suite toutes les pages avec l’IA**, TANGENTA traduit toutes les pages à l'aide de l'accès IA défini sous **Outils > Options > Global > IA** (voir [IA](09-ki.md)). Sans cette option, chaque page est créée sous forme de copie ; vous traduisez plus tard page par page ou à la main.

### Changer de langue

- **Barre des langues au-dessus de la règle :** un onglet par langue. Le point sur l'onglet indique l'état de la page active : vert traduite, gris pas encore traduite (copie de l'original), orange obsolète. « + » ajoute une autre langue.
- **Choix rapide à côté des onglets de page, en bas :** le code de la langue active, par exemple « EN » ; un clic affiche toutes les langues et les commandes.
- La page reste la même lorsque vous changez de langue. Dans une langue traduite, les onglets de page portent le même point de couleur.

### Traduire

- **Traduire la page** (à droite de la barre des langues) traduit la page active à partir de l'original. La mise en forme à l'intérieur d'un paragraphe (gras, italique, couleur) est conservée, de même que les numéros de page ; les cellules de tableau contenant du texte sont également traduites.
- **Traduire toutes les pages** (menu « ⋯ » ou **Mise en page > Langues**) traite toutes les pages non traduites ou obsolètes. Vous pouvez continuer à travailler pendant ce temps ; **Annuler** interrompt l'opération.
- Si vous modifiez ensuite la page d'origine, la traduction est marquée comme **obsolète**. Dans l'affichage traduit, chaque endroit modifié est **encadré** : orange « texte modifié » ou « modifié » (position, taille, format, image), vert en tirets « nouveau dans l’original », rouge en tirets « supprimé dans l’original ». Pointez un cadre avec la souris pour voir la comparaison mot à mot : mots supprimés en rouge et barrés, nouveaux mots en vert.
- **Traduire les modifications** reprend uniquement ces endroits de l'original et ne traduit que les textes modifiés et nouveaux. Tout le reste de la page, y compris vos propres corrections, est conservé. Une seule annulation revient sur les deux.
- **Retraduire toute la page** (menu « ⋯ ») remplace la page par une nouvelle traduction de l'original. Pour les documents provenant de versions antérieures, qui ne mémorisaient pas encore l'état au moment de la traduction, le bouton s'appelle **Retraduire** et fait cela.
- **Recopier la page depuis l’original** rétablit la page à l'état de l'original sans la traduire.

Chacune de ces étapes peut être annulée avec `Ctrl+Z`.

### Langues côte à côte {#languages-compare}

**Côte à côte** dans la barre des langues affiche à côté la même page dans une deuxième langue ; la flèche permet de choisir la langue. Avec **Pages en vis-à-vis**, la double page de la deuxième langue se trouve en dessous, rangée par rangée. Un clic sur la deuxième langue bascule vers celle-ci.

### Ce qui s'applique par langue

- **Pages :** les pages nouvelles, supprimées, déplacées et dupliquées s'appliquent à toutes les langues. La taille de page est la même dans toutes les langues.
- **Les cadres de texte chaînés** suivent la même chaîne dans chaque langue de manière indépendante ; un débordement n'apparaît que dans la langue concernée.
- **Césure** suit la langue de la page (allemand, anglais, français, italien, espagnol, portugais).
- **Vérification orthographique** change avec la langue affichée (les dictionnaires pour l'allemand, l'anglais, le français, l'italien, l'espagnol et le portugais sont inclus).
- **Page maître :** elle est commune à toutes les langues.
- **Partager en PDF** pose la question pour les documents multilingues : **Toutes les langues (un PDF chacune)** écrit par exemple `brochure-de-CH.pdf` et `brochure-en-US.pdf`. L'impression et l'exportation utilisent la langue affichée.
- **Supprimer la langue** (menu « ⋯ ») supprime une langue avec toutes ses pages ; la langue d'origine est toujours conservée.

## Calques {#layers}

Chaque page contient des objets répartis en calques. Dans un nouveau document, chaque page possède le calque « Calque 1 » et la page maître le calque « Calque maître 1 ». Les fichiers provenant d'autres programmes, comme les fichiers CDR, apportent leurs propres calques.

Vous gérez les calques dans le [Gestionnaire d'objets](#docker-objects) :

- **Calque actif** : cliquez sur le nom d'un calque pour en faire le calque actif (en gras). Les nouveaux objets vont dans ce calque.
- **Nouveau calque** crée un calque au-dessus du calque actif ; **Nouveau calque maître (sur toutes les pages)** crée un calque de page maître dont le contenu apparaît sur chaque page.
- **Renommer** : double-cliquez sur le nom. Cela fonctionne aussi pour les objets.
- Les trois icônes à droite font basculer le calque entre **visible/masqué**, **imprimé/non imprimé** et **verrouillé/modifiable**. Les objets des calques masqués ou verrouillés ne peuvent pas être sélectionnés ; les calques non imprimables sont omis à l'impression et à l'exportation.
- **Monter le calque** / **Descendre le calque** modifient l'ordre des calques.
- **Déplacer la sélection vers le calque actif** place les objets sélectionnés dans le calque actif (ou dans celui sur lequel vous avez cliqué).
- **Supprimer le calque** supprime le calque avec son contenu. Le dernier calque d'une page est conservé.

Les mêmes commandes sont disponibles dans le menu contextuel (clic droit) du Gestionnaire d'objets.

À l'intérieur d'un calque, vous organisez les objets avec **Disposition > Ordre** :

| Commande | Raccourci |
|---|---|
| **Premier plan de la page** | `Ctrl+Home` |
| **Arrière-plan de la page** | `Ctrl+End` |
| **Premier plan du calque** | `Shift+Page Up` |
| **Arrière-plan du calque** | `Shift+Page Down` |
| **Avancer d'un plan** | `Ctrl+Page Up` |
| **Reculer d'un plan** | `Ctrl+Page Down` |

## Gestionnaire d'objets {#docker-objects}

Le **Gestionnaire d'objets** (**Fenêtre > Menus fixes > Gestionnaire d'objets**) affiche la structure du document sous forme d'arborescence : la **Page maître** en haut, puis les pages, les calques de chaque page et les objets de chaque calque. L'objet situé au premier plan est toujours en haut.

- La page active est affichée en gras et dépliée.
- Les groupes peuvent être dépliés (« Groupe de 3 objets »).
- Les objets portant un nom personnalisé apparaissent sous ce nom. Vous attribuez le nom dans le menu fixe [Propriétés de l'objet](05-fuellung-kontur.md#docker-properties).
- Les calques masqués apparaissent grisés, le calque actif en gras.
- La barre au-dessus de l'arborescence contient les commandes des [calques](#layers) :

| Bouton | Effet |
|---|---|
| **Nouveau calque** | crée un nouveau calque au-dessus du calque actif |
| **Nouveau calque maître (sur toutes les pages)** | crée un calque de la page maître ; son contenu apparaît sur toutes les pages |
| **Supprimer le calque** | supprime le calque avec son contenu (le dernier calque d'une page est conservé) |
| **Monter le calque**, **Descendre le calque** | modifient l'ordre des calques |
| **Déplacer la sélection vers le calque actif** | place les objets sélectionnés dans le calque actif |

À droite de chaque calque, trois symboles basculent entre **Visible**/**Masqué**, **Imprimé et exporté**/**Non imprimé** et **Modifiable**/**Verrouillé**. Un clic sur le nom fait d'un calque le calque actif (les nouveaux objets y arrivent), un double-clic renomme les calques et les objets.

Cliquez sur une entrée pour sélectionner l'objet ; utilisez `Ctrl`+clic ou `Shift`+clic pour en sélectionner plusieurs. Si l'objet se trouve sur une autre page, TANGENTA passe à cette page. Inversement, le Gestionnaire d'objets met toujours en évidence ce que vous sélectionnez dans la zone de dessin, ce qui est utile pour retrouver un objet caché.

![Gestionnaire d'objets avec page maître, deux pages et un groupe déplié](img/docker-objects.png)

## Numéros de page {#page-numbers}

**Mise en page > Insérer le numéro de page** ajoute des numéros de page automatiques :

- **Sur toutes les pages** place le numéro de page en bas au centre, sur le calque maître « Numéros de page ». Chaque page affiche son propre numéro.
- **Sur le calque actif** le place uniquement sur la page active.
- **Numéro de page comme champ de texte** et **Nombre de pages comme champ de texte** insèrent un champ au curseur pendant que vous modifiez un texte, par exemple « Page # sur # ».

Pendant la modification, un champ apparaît sous la forme « # » ; sinon, il affiche le numéro de page. Les champs peuvent être mis en forme comme le reste du texte, et ils sont corrects à l'impression, à l'exportation et dans l'affichage multipage.

## Variables de texte {#text-variables}

**Texte > Insérer** (ou **clic droit > Insérer** pendant la saisie) insère une variable dont TANGENTA remplit la valeur pour chaque page : au
curseur pendant la saisie, sinon à la fin du texte sélectionné ; si rien n'est sélectionné, le numéro de page, « Page x sur y »,
la date, le nom du fichier et le titre courant créent un nouveau texte en bas au centre de la page. **Numéro de page sur toutes les pages** et
**Table des matières …** se trouvent également ici :

| Variable | Valeur |
|---|---|
| **« Page x sur y »** | insère « Page # sur # » avec les deux champs de numéro de page |
| **Titre courant (paragraphe d’un style)** | le texte du premier ou du dernier paragraphe de la page ayant le style de paragraphe choisi, par exemple le titre du chapitre. Si la page n'en contient pas, le dernier qui précède est utilisé. |
| **Date (aujourd’hui)** | la date du jour à l'affichage, à l'impression et à l'exportation |
| **Nom du fichier** | le nom du fichier sans son extension |
| **Note de bas de page …** | une note de bas de page : un numéro en exposant dans le texte (numéroté sur tout le document) et, en bas du cadre de texte de paragraphe, un court filet et le texte de la note dans une taille plus petite ; le texte au-dessus remonte en conséquence. Pour la modifier, supprimez la note et insérez-la de nouveau. |
| **Renvoi …** | une référence à un paragraphe ayant un style de paragraphe (par exemple un titre), voir [Renvoi](#dlg-cross-reference) |

Pendant la modification, une variable apparaît sous forme de balise, par exemple « ‹Titre courant : Titre 1› », sinon sous forme de sa valeur. Un titre courant
a généralement sa place sur la page maître (en-tête de page) : chaque page affiche alors le chapitre dans lequel elle se trouve, et il suit immédiatement lorsque
vous modifiez un titre. Contrairement aux champs de date des modèles ([DD], [MMM] …), qui sont remplis une seule fois à l'ouverture du modèle,
les variables de texte restent dynamiques. Elles sont conservées lorsqu'une page est traduite.

### Renvoi {#dlg-cross-reference}

**Texte > Insérer > Renvoi …** (pendant la saisie, également dans le menu contextuel) insère au curseur une référence à un autre paragraphe. La boîte de dialogue **Renvoi** liste les cibles possibles : tous les paragraphes ayant un style de paragraphe, par exemple les titres, chacun sous la forme « p. 3 · Titre 1 · Accès » (page, style, texte).

| Champ | Effet |
|---|---|
| Liste | la cible ; un double-clic la reprend directement |
| **Forme :** | **voir page 12**, **Numéro de page : 12** (uniquement le numéro), **Texte de la cible** ou **« Texte », page 12** |

La page et le texte restent à jour même si la cible est déplacée ou renommée ; si la cible manque, « ?? » apparaît. S'il n'existe aucun paragraphe avec un style de paragraphe, **OK** est grisé : créez d'abord des titres avec un [style de paragraphe](06-text.md#docker-styles).

## Table des matières {#toc}

**Mise en page > Table des matières …** crée une table des matières à partir de tous les paragraphes ayant certains styles de paragraphe
(Fenêtre > Menus fixes > Styles), par exemple « Titre 1 » et « Titre 2 » :

1. Dans la boîte de dialogue, cochez les styles de paragraphe et choisissez pour chacun un niveau (colonne **Niveau**) (le niveau 2 et les suivants sont en retrait, le niveau 1
   est en gras). Les styles dont le nom contient « Titre », « Chapitre » ou « Intitulé » sont proposés.
2. **Titre :** titre de la table (vide = aucun).
3. **Points de conduite :** points, ligne, tirets ou rien entre l'entrée et le numéro de page ; **Numéros de page alignés à droite** place le numéro
   de page au bord droit.

La table est créée sous forme de texte de paragraphe sur la page active et peut être déplacée, redimensionnée, chaînée et mise en forme comme n'importe quel
texte. **Les numéros de page restent à jour d'eux-mêmes**, même lorsque des pages sont ajoutées. Si vous modifiez le texte d'un
titre, **Mise en page > Mettre à jour les tables des matières** récupère les nouvelles entrées. Lorsqu'une table est sélectionnée, **Mise en page > Table des
matières …** ouvre ses paramètres pour les modifier.

## Repères {#guides}

Les repères sont des lignes qui vous servent à aligner les objets. Ils ne sont ni imprimés ni exportés.

### Créer et modifier des repères

1. Affichez les règles (**Affichage > Règles**).
2. Faites glisser un repère horizontal depuis la règle supérieure ou un repère vertical depuis la règle de gauche sur la page.

- **Déplacer** : cliquez sur le repère et faites-le glisser.
- **Supprimer** : faites-le glisser dans la règle, ou sélectionnez-le et appuyez sur `Del`.
- **Rotation** : cliquez deux fois sur le repère. Des poignées de rotation apparaissent aux extrémités ; vous pouvez déplacer librement le centre de rotation ⊙, même en dehors de la ligne.

Lorsqu'un repère est sélectionné, la barre de propriétés affiche :

| Champ | Effet |
|---|---|
| **Point d'ancrage x** / **Point d'ancrage y** | position du repère |
| **Angle du repère (sens antihoraire)** | repères inclinés |
| **Rendre horizontal** / **Rendre vertical** | règle l'angle sur 0° ou 90° |
| **Repère sur toutes les pages** / **Repère sur cette page uniquement** | si le repère s'applique à toutes les pages (par défaut) ou seulement à la page active |

### Afficher et aligner

- **Affichage > Repères** affiche et masque les repères.
- **Affichage > Aligner sur > Repères** fait s'aligner les objets sur les repères lorsque vous les déplacez.
- **Affichage > Aligner sur > Repères dynamiques** (`Alt+Shift+D`) affiche des repères temporaires dérivés des points d'autres objets pendant que vous dessinez et déplacez.
- **Affichage > Aligner sur > Repères d'alignement** (`Alt+Shift+A`) affiche des lignes dès que les bords ou les centres de deux objets sont alignés.

### Saisir des repères avec précision

Sous **Outils > Options … > Document > Repères**, vous créez des repères avec des valeurs numériques :

- **Horizontal** et **Vertical** : saisissez une position et cliquez sur **Ajouter** ; **Déplacer** ou **Supprimer** les entrées sélectionnées, ou **Tout supprimer**. **Sur cette page uniquement** limite un nouveau repère à la page active.
- **Repères** : repères inclinés avec un point et un **Angle :**.
- **Prédéfinitions** : ensembles tout prêts comme **Marges d'un centimètre**, **Zone de fond perdu**, **Bords de page**, **Zone imprimable**, **Bulletin à trois colonnes** ou **Grille de base**. Sous **Prédéfinitions personnalisées**, vous définissez vous-même les **Marges :**, les **Colonnes :**, la **Gouttière :** et la grille. **Appliquer la prédéfinition** crée les repères.

Sur la page principale **Repères**, vous réglez **Afficher les repères**, **Aligner sur les repères** et les couleurs.

<!-- Image: Page with guidelines from the "Three-column newsletter" preset -->

[Vidéo : créer une couverture de livre avec une forme de goutte : Remplissage intelligent et repères](https://www.youtube.com/watch?v=mnA88k2pVYM)

## Grille {#grid}

La grille du document est un quadrillage régulier sur la page.

- **Affichage > Grille** l'affiche et la masque.
- **Affichage > Aligner sur > Grille** (`Ctrl+Y`) fait s'aligner les objets sur la grille.

Paramètres sous **Outils > Options … > Document > Grille** :

| Paramètre | Effet |
|---|---|
| **Définir :** | **Lignes de grille par millimètre** ou **Espacement en millimètres** |
| **Horizontal :** / **Vertical :** | densité ou espacement dans les deux directions |
| **Aligner sur la grille**, **Afficher la grille** | comme dans le menu **Affichage** |
| **En lignes** / **En points** | mode d'affichage de la grille |

Sur la même page, vous réglez la [Grille de ligne de base](06-text.md#baseline-grid) pour le texte de paragraphe et la **Grille de pixels**. La grille de pixels n'apparaît qu'à partir d'un grossissement de 800% ; **Aligner sur les pixels** fait s'aligner les objets sur des pixels entiers.

## Règles {#rulers}

**Affichage > Règles** affiche et masque les règles en haut et à gauche. Elles indiquent les mesures dans l'unité du document et la position de la souris.

- **Déplacer l'origine** : faites glisser depuis le coin situé entre les deux règles jusque dans la zone de dessin. L'origine est alors placée à cet endroit.
- **Options des règles** : double-cliquez sur le coin entre les règles.
- **Changer d'unité** : lorsque rien n'est sélectionné, choisissez l'unité dans la barre de propriétés sous **Unités :**. Vous pouvez aussi saisir une autre unité dans les champs numériques, comme `10 pt` ou `3 cm` ; TANGENTA la convertit.

Sous **Outils > Options … > Document > Règles** :

| Paramètre | Effet |
|---|---|
| **Décalage :** | déplacement à chaque pression sur une touche fléchée |
| **Super décalage (Maj) : ×** / **Micro décalage (Ctrl) : ÷** | facteur pour les touches fléchées avec `Shift` ou `Ctrl` |
| **Unités** – **Horizontal :** / **Vertical :** | unités de mesure des règles |
| **Origine** – **Horizontal :** / **Vertical :** | position de l'origine |
| **Graduations par unité :** | graduations sur les règles |
| **Afficher les règles** | comme **Affichage > Règles** |
| **Échelle du dessin** – **1 mm sur la page équivaut à (mm) :** | pour les dessins à l'échelle : avec 100, les règles et la barre d'état affichent les dimensions réelles pour 1:100 |

Lorsque vous modifiez un texte de paragraphe, vous placez les tabulations dans la règle supérieure ; voir [Texte](06-text.md).

### Étalonner les règles {#dlg-calibrate-rulers}

Pour que le zoom à 100 % corresponde à la taille réelle, ajustez une fois la règle à l'écran avec une vraie règle : **Outils > Options … > Espace de travail > Boîte à outils > Zoom/Panoramique**, bouton **Étalonner les règles …**. Tenez une règle contre l'écran et réglez la taille en pourcentage de sorte que les centimètres de la règle dessinée correspondent à ceux de la vraie règle. **OK** applique la valeur ; elle vaut pour tous les documents.
