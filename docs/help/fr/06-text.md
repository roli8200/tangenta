# Texte

TANGENTA propose deux sortes de texte : le texte artistique pour les titres, les lettrages et les courtes légendes, et le texte courant pour les textes plus longs dans des cadres. Ce chapitre vous montre comment saisir du texte, le mettre en forme, l'adapter à un trajet, le faire passer d'un cadre à l'autre, l'aligner sur la grille de ligne de base et vérifier son orthographe.

## Saisir du texte

Choisissez l'outil **Texte** (`F8`), voir aussi [Outils](03-werkzeuge.md#tool-text).

- **Texte artistique** : cliquez sur la zone de dessin et commencez à taper. La ligne de base de la première ligne se trouve au point cliqué. Le texte artistique n'a pas de cadre ; vous commencez chaque nouvelle ligne avec `Enter`.
- **Texte courant** : tracez un cadre et tapez. Le texte passe automatiquement à la ligne au bord du cadre.

Pour modifier un texte existant, cliquez dessus avec l'outil Texte. `Esc` met fin à la modification. Un texte dont vous avez supprimé tous les caractères disparaît lorsque vous terminez la modification.

Pendant la saisie, les touches suivantes s'appliquent :

| Touche | Effet |
|---|---|
| `Enter` | nouveau paragraphe |
| `Tab` | insérer une tabulation |
| `Ctrl+Left arrow` / `Ctrl+Right arrow` | un mot en arrière / en avant |
| `Home` / `End` | début de ligne / fin de ligne |
| `Ctrl+Home` / `Ctrl+End` | début du texte / fin du texte |
| `Ctrl+Backspace` / `Ctrl+Del` | supprimer le mot à gauche / à droite |
| `Shift`+clic ou glisser | sélectionner du texte |
| `Ctrl+B` / `Ctrl+I` / `Ctrl+U` | gras / italique / souligné |
| `Esc` | terminer la modification |

> **Astuce :** Pendant la saisie, toutes les touches appartiennent au texte. Les raccourcis à une lettre comme `F` ou `T` ne changent alors pas d'outil.

### Zones de texte à hauteur automatique {#text-autoheight}

Les textes que vous insérez en « Simple » sont des **zones de texte** : des cadres de texte courant dont la hauteur suit le texte. Le texte passe à la ligne à la largeur du cadre ; si vous écrivez davantage, le cadre s'agrandit en hauteur, si vous supprimez du texte, il diminue. Ainsi, le texte ne déborde jamais et il ne reste aucun espace vide sous le texte.

- Les poignées de gauche et de droite modifient la largeur ; le cadre conserve sa hauteur automatique.
- Si vous faites glisser la poignée du haut ou du bas en « Avancé », la zone de texte devient un cadre de texte courant ordinaire avec cette hauteur fixe.
- Si vous liez une zone de texte à un autre cadre, les hauteurs fixes de la chaîne s'appliquent.

Les versions plus anciennes de TANGENTA lisent une zone de texte comme un cadre de texte courant de la hauteur qu'elle avait à l'enregistrement. Pour en savoir plus sur le travail avec les zones de texte en « Simple » : [La zone de texte](21-einfach.md#simple-textfeld).

<!-- Image: artistic text and paragraph text with a dashed frame side by side -->

## Mettre en forme les caractères et les paragraphes

Avec l'outil Texte et lorsqu'un texte est sélectionné, la barre de propriétés affiche :

| Champ | Effet |
|---|---|
| **Police** | choisir ou rechercher une police (voir ci-dessous) |
| **Taille de police** | taille en points |
| **Gras**, **Italique**, **Souligné** | style des caractères sélectionnés |
| **Aligné à gauche**, **Centré**, **Aligné à droite**, **Justifié** | alignement des paragraphes |
| **Utiliser la césure** | texte courant uniquement : coupe les mots en fin de ligne |
| **Aligner sur la grille de lignes de base** | texte courant uniquement, voir [Grille de ligne de base](#baseline-grid) |

Pendant la saisie, la police, la taille et le style s'appliquent aux caractères sélectionnés ou à ce que vous tapez ensuite. Si l'objet texte est seulement sélectionné (et non en cours de modification), les réglages s'appliquent à tout le texte.

Pour le **texte artistique**, l'alignement détermine aussi quel point reste fixe lorsque le texte s'allonge ou se raccourcit : aligné à gauche, le bord gauche ; **centré, le milieu** ; **aligné à droite, le bord droit**. Un texte artistique aligné à droite s'étend donc vers la gauche pendant la saisie, un texte centré des deux côtés. Cela vaut aussi lorsque vous changez la police ou la taille ou lorsqu'un champ de date d'un modèle est rempli. Modifier uniquement l'alignement ne déplace pas le texte.

Vous choisissez la **couleur du texte** comme pour tout objet : un clic gauche sur une couleur de la palette remplit les lettres, un clic droit leur donne un contour. Pour en savoir plus, voir [Remplissage et contour](05-fuellung-kontur.md).

### Rechercher une police

Dans le champ **Police**, tapez une partie du nom, par exemple `pop`. La liste affiche toutes les polices dont le nom contient ce texte à un endroit quelconque ; les majuscules et les minuscules n'ont pas d'importance. Si plusieurs polices correspondent, la liste des résultats reste ouverte et vous en choisissez une. Si vous tapez un nom complet et appuyez sur `Enter`, cette police est sélectionnée. Les polices utilisées récemment apparaissent en haut de la liste.

Vous définissez les polices affichées dans la liste sous **Outils > Options … > Espace de travail > Texte > Polices**.

### Tabulations

Lorsque vous modifiez un texte courant, la règle supérieure met le cadre en évidence.

- Cliquez dans la règle au-dessus du cadre pour placer une tabulation.
- Faites glisser une tabulation latéralement pour la déplacer.
- Faites-la glisser vers le bas hors de la règle pour la supprimer.

`Tab` déplace le texte jusqu'au taquet de tabulation suivant.

### Puces et lettrines

Dans le menu **Texte**, vous activez et désactivez deux formats de paragraphe :

- **Texte > Puces** : place une puce devant le paragraphe.
- **Texte > Lettrine** : agrandit la première lettre du paragraphe sur trois lignes.

En « Simple », vous définissez les listes numérotées (1., 2., 3. …), le barré et les majuscules et minuscules dans la barre contextuelle, voir [Mettre en forme le texte](21-einfach.md#simple-context-text). Ils sont conservés en « Avancé ».

Pendant la saisie, les deux commandes s'appliquent au paragraphe contenant le curseur ou à tous les paragraphes sélectionnés ; si un objet texte est seulement sélectionné, elles s'appliquent à tout le texte.

<!-- Image: paragraph with a drop cap across three lines and a bulleted list -->

### Séparer un texte artistique et le convertir en courbes

- **Disposition > Séparer** (`Ctrl+K`) divise un texte artistique : un texte sur plusieurs lignes en lignes, une ligne en mots, un mot en caractères isolés. Les parties restent du texte et restent au même endroit.
- **Disposition > Convertir en courbes** (`Ctrl+Q`) transforme le texte en courbes. Ensuite, vous ne pouvez plus modifier le texte, mais vous pouvez remodeler chaque lettre avec l'outil Forme.

### Rechercher et remplacer du texte {#dlg-replace-text}

- **Édition > Tout sélectionner > Texte** sélectionne tous les objets texte.
- **Édition > Rechercher et remplacer > Remplacer le texte …** remplace un texte dans tout le document. Dans la boîte de dialogue, saisissez **Rechercher :** et **Remplacer par :** ; **Respecter la casse** et **Mots entiers uniquement** restreignent la recherche. **Remplacer tout** remplace chaque occurrence, la barre d'état indique leur nombre. Un seul `Ctrl+Z` annule le tout.

[Vidéo : Créer un flyer immobilier complet – cadres photo, SuperClip et typographie](https://www.youtube.com/watch?v=2BEWZDCxU9A)

## Menu fixe Propriétés du texte : espacements, retraits et colonnes {#docker-text}

Le menu fixe **Propriétés du texte** (**Fenêtre > Menus fixes > Propriétés du texte**) règle l'interlettrage, le paragraphe, les colonnes et l'habillage du texte. Pendant que vous modifiez avec l'outil Texte, il agit sur les caractères sélectionnés ou sur les paragraphes contenant le curseur ; sinon, il agit sur l'ensemble des textes sélectionnés.

| Réglage | Effet |
|---|---|
| **Caractère** – **Interlettrage :** | espace entre les lettres en millièmes de la taille de police (‰ cadratin) ; les valeurs négatives rapprochent les lettres |
| **Paragraphe** – **Interligne :** | distance entre les lignes en % de la hauteur de ligne normale |
| **Espace avant :** / **Espace après :** | espace avant ou après le paragraphe en points (aucun espace n'est ajouté avant le premier paragraphe d'un cadre) |
| **Retrait gauche :** / **Retrait droit :** | distance du paragraphe par rapport au bord du cadre en mm |
| **Première ligne :** | retrait supplémentaire de la première ligne ; les valeurs négatives donnent un retrait suspendu |
| **Grille de ligne de base :** | comment le paragraphe suit la [grille de ligne de base](#baseline-grid) du document : **Toutes les lignes**, **Première ligne seulement** ou **Ne pas aligner** |
| **Éviter les veuves et les orphelines** / **Au moins :** | lorsqu'un paragraphe passe dans la colonne suivante ou dans un cadre lié, au moins ce nombre de lignes restent ensemble au début et à la fin du paragraphe (2 à 5). Une **orpheline** (première ligne seule en bas) fait passer tout le paragraphe ; contre une **veuve** (dernière ligne seule en haut), davantage de lignes sont déplacées. Un **mot seul sur la dernière ligne** d'un paragraphe est également évité : TANGENTA descend le mot précédent sur la dernière ligne. Le texte courant nouveau a ce réglage activé avec 2 lignes ; il fait aussi partie des styles de paragraphe. |
| **Dernière tabulation alignée à droite sur le bord** / **Points de conduite :** | la dernière tabulation du paragraphe saute, alignée à droite, jusqu'au bord du cadre ; des points, une ligne ou des tirets remplissent l'espace (table des matières, liste de prix : « Café ....... 4.50 ») |
| **Cadre** – **Colonnes :** / **Gouttière :** | divise un cadre de texte courant en colonnes de largeur égale ; le texte passe de colonne en colonne, puis dans les cadres liés |

### Habillage du texte

Le texte courant peut contourner d'autres objets. Sélectionnez l'objet (image, forme, courbe) et réglez la zone **Habillage du texte** du menu fixe :

- **Habillage :** **Aucun**, **Contour** (le texte suit la forme de l'objet) ou **Rectangle** (le texte évite le rectangle englobant).
- **Écart :** espace entre l'objet et le texte en mm.

L'habillage concerne tout le texte courant de la même page ; les objets de la page maître concernent toutes les pages. Lorsque vous déplacez l'objet, le texte se recompose immédiatement. Une ligne occupe le premier espace libre à côté de l'objet qui est suffisamment large.

## Styles {#docker-styles}

Les styles enregistrent une mise en forme sous un nom. Lorsque vous modifiez un style, chaque objet qui l'utilise change aussi. Le menu fixe **Styles** (**Fenêtre > Menus fixes > Styles**) gère quatre sortes de styles :

- **Styles de paragraphe** : police, alignement, espacements et retraits d'un paragraphe.
- **Styles de caractère** : police, taille, style, couleur et interlettrage de caractères isolés. Un style de caractère prime sur le style de paragraphe.
- **Styles d'objet** : remplissage et contour d'une forme.
- **Styles de couleur** : une couleur nommée pour le remplissage ou le contour.

Les **styles de paragraphe et de caractère** se créent avec **Nouveau …** et se modifient avec **Modifier …** dans la [boîte de dialogue Style](#dlg-style).

Pour les styles d'objet et de couleur, procédez ainsi :

1. Mettez en forme un objet ou un texte tel que le style doit apparaître, puis sélectionnez-le.
2. Choisissez la sorte de style en haut et cliquez sur **Nouveau …**. Saisissez un nom. Le style est créé et appliqué immédiatement à l'objet sélectionné.
3. Appliquez le style à d'autres objets en double-cliquant dessus dans la liste ou avec **Appliquer**. Avec l'outil Texte, cela ne concerne que les caractères ou les paragraphes sélectionnés.
4. Pour modifier un style, remettez en forme un objet qui l'utilise, sélectionnez-le et cliquez sur **Redéfinir**. Tous les objets ayant ce style suivent.

Pour les styles de couleur, **Nouveau …** définit la couleur dans la boîte de dialogue des couleurs ; **Comme remplissage** et **Comme contour** l'appliquent, et **Modifier la couleur …** la change pour tous les objets. **Renommer …** et **Supprimer** existent pour toutes les sortes de styles ; après une suppression, les objets conservent leur apparence, mais ne sont plus liés au style. Les styles sont enregistrés dans le document, et chaque modification peut être annulée.

### Boîte de dialogue Style {#dlg-style}

**Nouveau …** ou **Modifier …** dans le menu fixe **Styles** ouvre la boîte de dialogue **Nouveau style de paragraphe** / **Modifier le style de paragraphe** ou **Nouveau style de caractère** / **Modifier le style de caractère**. Si un texte est sélectionné ou en cours de modification lorsque vous créez le style, la boîte de dialogue reprend sa mise en forme et attribue immédiatement le nouveau style. Si vous modifiez un style, tous les textes utilisant ce style suivent.

**Propriétés**

| Champ | Effet |
|---|---|
| **Nom :** | nom du style, p. ex. « Titre 1 » ou « Accentuation » |
| **Basé sur :** | reprend les valeurs d'un style existant comme point de départ ; **(aucun – valeurs ci-dessous)** |
| **Style du paragraphe suivant :** | styles de paragraphe uniquement : après Entrée à la fin d'un paragraphe de ce style, la saisie continue dans ce style, p. ex. « Corps de texte » après « Titre 1 » ; **(même style)** |

**Mise en forme**

| Champ | Effet |
|---|---|
| Police et **Taille de police** | police (liste avec recherche) et taille en points |
| **Gras**, **Italique**, **Souligné** | style et soulignement |
| **Couleur du texte** | **Choisir la couleur …** ou **Couleur de l’objet** : sans couleur propre, le texte prend le remplissage de l'objet texte |
| Alignement | styles de paragraphe uniquement : **Gauche**, **Centré**, **Droite**, **Justifié** |
| Interligne | styles de paragraphe uniquement : **Interligne simple**, **Interligne 1,5**, **Interligne double** |
| Espacements et retraits | styles de paragraphe uniquement : boutons **Augmenter l’espace au-dessus (+6 pt)** / **Réduire l’espace au-dessus (−6 pt)** et **Augmenter le retrait (+5 mm)** / **Réduire le retrait (−5 mm)** |

En dessous figurent les onglets (tous pour les styles de paragraphe, seulement **Caractères** pour les styles de caractère) :

| Onglet | Champs |
|---|---|
| **Espacements et retraits** | **Espace au-dessus :** et **Espace en dessous :** (espace jusqu'au texte ou à l'objet précédent ou suivant, en points), **Interligne :** (en % de la hauteur de ligne normale), **Gauche :**, **Droite :** et **Première ligne :** (retraits en mm ; une valeur négative pour la première ligne donne un retrait suspendu), **Grille de ligne de base :** (**Toutes les lignes** pour le texte courant, **Première ligne seulement** pour les titres, **Ne pas aligner** pour les légendes, notes et citations) et **Interligne = grille** (chaque ligne mesure exactement un pas de grille) |
| **Enchaînement** | **Éviter les veuves et les orphelines** avec **Au moins :** … lignes ; **Dernière tabulation alignée à droite sur le bord** avec **Points de conduite :** **Aucun**, **Points ……**, **Ligne ____** ou **Tirets – – –** |
| **Puces et lettrine** | **Puce** ; **Lettrine sur :** … lignes (**aucune**) |
| **Caractères** | **Interlettrage :** en millièmes de la taille de police |

Un aperçu montre le style entre un paragraphe précédent et un paragraphe suivant, et une ligne en dessous récapitule toutes les valeurs en toutes lettres. Si le style est verrouillé par un [CI](17-ci-projekte.md#ci-rules), la boîte de dialogue affiche une remarque en haut et ne permet que la consultation (**Fermer**).

## Lier des cadres de texte courant

Si un texte ne tient pas dans son cadre, faites-le continuer dans d'autres cadres. Les cadres liés forment une chaîne ; le texte passe d'un cadre au suivant.

**Avec l'onglet du cadre :**

1. Modifiez le texte courant avec l'outil Texte.
2. Cliquez sur l'onglet au bord inférieur du cadre.
3. Tracez un nouveau cadre – ou cliquez sur un cadre de texte courant existant. Un clic dans une zone vide crée un nouveau cadre de la taille du cadre actuel.

**Avec le menu :**

1. Sélectionnez les cadres dans l'ordre souhaité (le premier d'abord, les suivants avec `Shift`+clic).
2. Choisissez **Texte > Cadres de texte courant > Lier**.

**Texte > Cadres de texte courant > Délier** rompt la chaîne ; chaque cadre conserve le texte qu'il contient à ce moment-là.

Sous **Outils > Options … > Espace de travail > Texte > Cadres de texte courant**, vous activez ou désactivez **Afficher la liaison des cadres de texte** et **Afficher les cadres de texte**.

<!-- Image: two linked paragraph text frames with a connecting arrow -->

## Texte sur trajet

Un texte peut suivre une ligne ou le contour d'un objet, par exemple un cercle.

1. Sélectionnez le texte et le trajet (`Shift`+clic) et choisissez **Texte > Adapter le texte au trajet**.
2. Ou bien : sélectionnez uniquement le texte, choisissez **Texte > Adapter le texte au trajet**, puis cliquez sur l'objet dont le texte doit suivre le contour.

Lorsqu'un texte sur trajet est sélectionné, la barre de propriétés affiche :

| Champ | Effet |
|---|---|
| **Distance du trajet** | éloigne le texte du trajet (en mm) |
| **Décalage le long du trajet** | déplace le début du texte le long du trajet |
| **Inverser le côté (texte de l'autre côté)** | place le texte de l'autre côté du trajet |
| **Redresser le texte** | détache à nouveau le texte du trajet |
| **Convertir en courbes (Ctrl+Q)** | transforme le texte en courbes |

**Texte > Redresser le texte** détache aussi le texte du trajet.

<!-- Image: lettering running around the top of a circle -->

## Vérifier l'orthographe {#dlg-spell}

### Pendant la saisie

Si la vérification automatique est activée, TANGENTA souligne en rouge les mots inconnus. Le mot situé juste avant le curseur n'est vérifié que lorsque vous continuez à taper.

Cliquez avec le bouton droit sur un mot souligné en rouge :

- Une suggestion (en gras) remplace le mot.
- **Ignorer tout** ignore le mot dans tout le document.
- **Ajouter au dictionnaire** ajoute le mot à votre dictionnaire personnel.

### Vérifier tout le document

**Texte > Vérification orthographique …** (`Ctrl+F12`) vérifie tous les textes l'un après l'autre. Si un texte est sélectionné, la vérification commence à cet endroit.

| Champ / bouton | Effet |
|---|---|
| **Absent du dictionnaire :** | le mot trouvé, dans son contexte |
| **Remplacer par :** | le remplacement ; un clic sur une suggestion de la liste la place ici, un double-clic remplace immédiatement |
| **Remplacer** | remplace le mot et poursuit la recherche |
| **Ignorer** | ignore cette occurrence |
| **Ignorer tout** | ignore le mot partout |
| **Ajouter** | ajoute le mot à votre dictionnaire personnel |

Lorsque la vérification ne trouve plus rien, elle affiche « Vérification orthographique terminée. ».

### Réglages

Sous **Outils > Options … > Espace de travail > Texte > Vérification orthographique** :

- **Effectuer la vérification orthographique automatique**
- **Visibilité des erreurs :** dans tous les cadres de texte ou uniquement dans le cadre sélectionné
- **Afficher (suggestions orthographiques) :** nombre de suggestions dans le menu contextuel
- **Ajouter les corrections à la Correction rapide** : lorsque vous choisissez une suggestion dans le menu contextuel, la correction est ajoutée à la Correction rapide comme texte de remplacement et appliquée ensuite automatiquement pendant la saisie.
- **Afficher les erreurs ignorées**

Le dictionnaire suit la langue que vous définissez sous **Correction rapide**.

## Correction rapide

La Correction rapide améliore le texte pendant la saisie. Vous la configurez sous **Outils > Options … > Espace de travail > Texte > Correction rapide** :

| Réglage | Effet |
|---|---|
| **Mettre une majuscule à la première lettre des phrases** | met en majuscule la première lettre après la fin d'une phrase |
| **Corriger deux majuscules consécutives en début de mot** | « TAngenta » devient « Tangenta » |
| **Mettre une majuscule aux noms des jours** | les jours de la semaine commencent par une majuscule |
| **Langue :** | Allemand (Suisse), Allemand (Allemagne), Anglais ou Français ; détermine aussi le dictionnaire de la vérification orthographique |
| **Remplacer les guillemets droits par des guillemets typographiques** | remplace `"` et `'` pendant la saisie par les caractères définis sous **Simples : ouvrant** / **fermant** et **Doubles : ouvrant** / **fermant** |
| **Utiliser des guillemets droits après les chiffres** | conserve droits les signes de pouce et de minute après les chiffres |
| **Remplacer le texte lors de la frappe** | remplace les abréviations par le texte de remplacement |
| **Texte de remplacement :** | entrées de la forme `old=new`, séparées par des points-virgules ou des sauts de ligne, p. ex. `eg=e.g.;br=Best regards` |

## Installer les polices fournies {#dlg-fonts}

TANGENTA est livré avec 226 familles de polices libres (licences OFL, Apache et similaires). Les polices installées sont disponibles dans tous les programmes, par exemple aussi dans Word.

**Windows :** vous choisissez les polices dès le setup, et le setup les installe directement dans Windows : toutes avec l'installation standard, celles que vous avez choisies avec l'installation personnalisée (onglet **Polices**, voir [Installation](01-erste-schritte.md#setup-custom)). Par la suite, vous modifiez la sélection sous **Paramètres > Applications > TANGENTA > Modifier**, onglet **Polices**. **Outils > Installer des polices …** explique cette marche à suivre ; si le setup a conservé une copie de lui-même, **Ouvrir le programme d’installation** l'ouvre directement sur **Modifier**.

La boîte de dialogue **Installer des polices** n'apparaît que si les polices se trouvent dans le dossier du programme, par exemple dans une installation créée par une version plus ancienne de TANGENTA :

| Élément | Rôle |
|---|---|
| Liste à gauche | polices par groupe (sans empattement, à empattements, titrage, manuscrites, techniques, décoratives, historiques) ; pour chaque famille, le nombre de styles, la licence et l'état |
| **Rechercher** | n'affiche que les familles dont le nom, le groupe ou la licence contient le texte recherché |
| Aperçu à droite | tous les styles de la famille choisie avec votre propre texte d'essai et dans une taille au choix ; l'aperçu provient directement du fichier de police, rien n'est installé pour cela |
| **Toutes**, **Aucune**, **Recommandées**, **Comme installé** | coche toutes les cases, les décoche toutes, choisit une trentaine de familles populaires de toutes les catégories ou rétablit l'état actuel |
| **Pour tous les utilisateurs de cet ordinateur** | installe dans `C:\Windows\Fonts` ; Windows demande les droits d'administrateur |
| **Uniquement pour moi** | installe uniquement pour l'utilisateur connecté, sans droits d'administrateur |

Une case cochée signifie : installer ou laisser installée. Si vous décochez une famille installée, **Appliquer** la supprime. La colonne **Statut** indique à l'avance ce qui va se passer (« sera installée », « sera supprimée »), la ligne du bas indique le total. Les familles déjà présentes sur l'ordinateur par un autre moyen apparaissent dans la liste comme « déjà présente dans le système » ; TANGENTA ne les modifie pas.

Si les polices se trouvent dans le dossier du programme, les modèles et documents qui utilisent les polices fournies s'affichent correctement dans TANGENTA même sans installation : à l'ouverture, TANGENTA charge les polices manquantes pour son propre usage. S'il manque complètement une police (sous Windows : non choisie dans le setup), TANGENTA en affiche une semblable. Vous ne devez les installer que si vous en avez aussi besoin dans d'autres programmes ou si vous voulez toujours les voir dans la liste des polices.

Sous macOS, vous choisissez les polices dans le programme d'installation (**Personnaliser**), sous Linux avec le paquet `tangenta-fonts`.

<!-- Image : boîte de dialogue Installer des polices avec un aperçu de Barlow -->

## Substitution de polices à l'ouverture {#dlg-font-match}

Lorsque vous ouvrez ou importez un fichier d'un autre programme (p. ex. CDR ou PDF) dont les polices ne sont pas installées sur votre ordinateur, la boîte de dialogue **Substitution de polices** apparaît. Pour chaque police manquante, elle indique :

| Colonne | Contenu |
|---|---|
| **Police dans le fichier** | nom et style (gras, italique), et si les contours sont incorporés dans le fichier |
| **Comme dans le fichier** | échantillon de texte tel qu'il apparaît dans le fichier (s'il est incorporé) |
| **Remplacer par** | la police de remplacement |
| **Après l'importation** | échantillon de texte avec la police de remplacement choisie |

Sous **Remplacer par**, vous pouvez choisir :

- des polices installées similaires, avec un pourcentage indiquant leur degré de correspondance. Le texte reste modifiable.
- **En courbes – exactement comme dans le fichier** : uniquement avec des contours incorporés. Le texte apparaît exactement comme l'original, mais ne peut plus être modifié en tant que texte.
- **Autre police …** : n'importe quelle police installée.

**Obtenir la police** ouvre la police sur Google Fonts (si elle y est disponible), des alternatives libres ou une recherche web sur son nom. Si vous avez installé une police entre-temps, cliquez sur **Recharger les polices** : TANGENTA charge les nouvelles polices et compare à nouveau.

Cliquez sur **Importer** pour ouvrir le fichier avec ces substitutions, ou sur **Annuler**.

<!-- Image: Font Substitution dialog with two missing fonts -->

## Grille de ligne de base {#baseline-grid}

La grille de ligne de base est un ensemble de lignes horizontales régulièrement espacées sur la page. Le texte courant peut y placer ses lignes, de sorte que les lignes des colonnes et des cadres voisins se trouvent exactement à la même hauteur.

### Afficher et configurer

- **Affichage > Grille de ligne de base** affiche et masque la grille.
- **Affichage > Aligner sur > Grille de ligne de base** aligne les objets sur les lignes lorsque vous les déplacez.
- Vous définissez les valeurs sous **Outils > Options … > Document > Grille**, dans la section **Grille de ligne de base** :

| Réglage | Effet |
|---|---|
| **Ligne supérieure (depuis le haut) :** | distance de la première ligne par rapport au bord supérieur de la page |
| **Espacement des lignes :** | distance d'une ligne à l'autre (en mm) |
| **Ligne inférieure (depuis le bas) :** | distance minimale de la dernière ligne par rapport au bord inférieur de la page |
| **Couleur :** | couleur des lignes |
| **Aligner sur la grille** | alignement sur les lignes (comme dans le menu **Affichage > Aligner sur**) |
| **Afficher la grille** | grille visible (comme avec **Affichage > Grille de ligne de base**) |
| **Aligner le texte courant sur la grille** | permet au texte courant de placer ses lignes sur la grille |
| **Réinitialiser les lignes déplacées (n)** | remet à leur place toutes les lignes déplacées individuellement |

### Aligner le texte courant sur la grille

1. Sous **Outils > Options … > Document > Grille**, activez **Aligner le texte courant sur la grille**.
2. Sélectionnez un cadre de texte courant ou modifiez-le avec l'outil Texte.
3. Dans la barre de propriétés, cliquez sur **Aligner sur la grille de lignes de base**.

Les lignes du cadre reposent maintenant sur les lignes de la grille. Pour les cadres liés, le réglage s'applique à toute la chaîne. Le bouton n'est actif que pour le texte courant et seulement si le document autorise l'alignement sur la grille.

La grille appartient au **document** : tous les cadres de toutes les pages s'alignent sur les mêmes lignes, de sorte que les lignes des colonnes et des cadres voisins se trouvent à la même hauteur. Le bouton du cadre ne fait qu'exclure un cadre entier.

### Styles de paragraphe et grille de ligne de base {#grid-per-paragraph}

La façon dont un paragraphe suit la grille se règle dans le **style de paragraphe** (boîte de dialogue des styles, onglet **Espacements et retraits**, ou menu fixe **Propriétés du texte**), champ **Grille de ligne de base :**

| Réglage | typique pour | Effet |
|---|---|---|
| **Toutes les lignes** | corps de texte (par défaut) | chaque ligne repose sur une ligne de la grille |
| **Première ligne seulement** | titres | la première ligne repose sur la grille, les lignes suivantes utilisent leur propre interligne, plus serré |
| **Ne pas aligner** | légendes, notes de bas de page, citations en petits caractères | interligne propre, indépendant de la grille |

Le paragraphe suivant avec **Toutes les lignes** se réaligne toujours, de sorte que le corps de texte continue sur la grille après un titre ou une légende.

- L'**espace au-dessus/en dessous** est arrondi au nombre entier de lignes de grille supérieur. La boîte de dialogue des styles indique en dessous à combien de lignes de grille correspond l'espacement.
- **Interligne = grille** choisit l'interligne de sorte que chaque ligne occupe exactement un pas de grille (deux pas ou plus pour les grands corps). Recommandé pour le corps de texte : il n'y a alors pas de trous.


### Modifier les lignes avec la souris

Lorsque la grille est affichée, des poignées apparaissent sur les lignes à côté de la page. Faites-les glisser avec l'outil Sélecteur :

| Poignée | Effet |
|---|---|
| glisser la première ou la dernière ligne | étire ou comprime la grille ; l'autre ligne d'extrémité reste en place |
| glisser une autre ligne | déplace uniquement cette ligne, p. ex. pour les titres et sous-titres |
| `Ctrl`+glisser | déplace uniquement la ligne glissée (y compris la première ou la dernière) |
| `Shift`+glisser | déplace toute la grille |
| double-clic sur une poignée | réinitialise une ligne déplacée |
| clic droit sur une poignée | menu avec **Réinitialiser la ligne de base**, **Réinitialiser toutes les lignes de base** et **Configurer la grille de lignes de base …** |

Une ligne déplacée conserve son décalage même si vous modifiez ensuite l'espacement ou la ligne supérieure de la grille.

<!-- Image: page with baseline grid, handles at the page edge, two columns of paragraph text on the lines -->
