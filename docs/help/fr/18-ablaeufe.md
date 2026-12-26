# Pas à pas

Certaines tâches nécessitent plusieurs commandes dans le bon ordre : imprimer une brochure, créer un PDF pour l'imprimerie, publier un document en plusieurs langues. Ce chapitre vous guide dans ces procédures du début à la fin. Chaque procédure indique l'objectif, les étapes avec les commandes de menu exactes et les erreurs typiques ; les sections liées expliquent les réglages en détail.

## Vue d'ensemble {#workflows}

| Vous voulez … | Procédure |
|---|---|
| imprimer un document sur votre imprimante | [Imprimer sur votre propre imprimante](#workflow-print) |
| envoyer un PDF à une imprimerie | [PDF prêt à imprimer pour l'imprimerie](#workflow-print-pdf) |
| répartir des pages sur des feuilles plus grandes pour l'impression | [Imposition : quelle disposition pour quel usage](#workflow-imposition) |
| imprimer une brochure agrafée | [Brochure en piqûre à cheval](#workflow-booklet) |
| placer huit pages sur une feuille et la plier | [Cahier de 8 pages](#workflow-signature) |
| imprimer des cartes de visite ou des étiquettes | [Cartes de visite et étiquettes sur une feuille](#workflow-step-repeat) |
| étiqueter des classeurs ou des petites boîtes, chaque étiquette différente | [Étiqueter des dos de classeur](#workflow-label-spines) |
| publier un document en plusieurs langues | [Documents multilingues](#workflow-languages) |
| imprimer des lettres, des cartes ou des badges avec des noms variables | [Publipostage](#workflow-print-merge) |
| créer un modèle pour vous-même ou pour l'entreprise | [Créer et partager un modèle](#workflow-template) |
| mettre en page un livre, un rapport ou un magazine | [Livres et documents longs](#workflow-book) |
| supprimer l'arrière-plan d'une photo | [Détourer une image](#workflow-cutout) |
| transformer un logo numérisé en vecteurs | [Vectoriser un logo ou une esquisse](#workflow-trace) |
| rassembler tous les fichiers pour l'imprimerie ou des collègues | [Rassembler les fichiers pour la transmission](#workflow-collect) |
| créer des images pour un site web ou les réseaux sociaux | [Exporter pour le web et les réseaux sociaux](#workflow-web) |
| créer rapidement un flyer, sans les nombreux outils | [Créer un flyer en « Simple »](#workflow-flyer-simple) |
| rendre plus nettes pour l'impression des photos trop petites | [Augmenter la résolution des images pour l'impression](#workflow-upscale) |
| présenter des chiffres d'Excel ou de Calc sous forme de graphique | [Graphique à partir d'un tableau Excel ou Calc](#workflow-chart) |

## Imprimer sur votre propre imprimante {#workflow-print}

Vous voulez imprimer un document sur votre imprimante de bureau ou personnelle, en entier ou seulement certaines pages, en recto seul ou en recto verso.

1. Choisissez **Fichier > Imprimer …** (`Ctrl+P`). La boîte de dialogue d'impression s'ouvre ; à droite, l'aperçu montre la feuille telle qu'elle sera imprimée sur le papier.
2. Sous **Général**, choisissez l'**Imprimante**. Le **Papier** suit la page : avec **Page : Adapter l'orientation** (par défaut), les pages en paysage vont sur du papier en paysage, même si le portrait et le paysage alternent dans le même travail.
3. Choisissez la **Plage d'impression** : **Toutes les pages**, la **Page actuelle**, la **Sélection** ou **Pages :** avec une saisie comme `1-3, 5`. Avec **Impaires seulement** et **Paires seulement**, vous imprimez en recto verso à la main.
4. Réglez les **Copies** et, si l'imprimante en est capable, **Recto verso :** dans l'onglet **Mise en page** (**Bord long** pour les pages en portrait, **Bord court** pour le paysage).
5. Dans l'onglet **Couleur**, choisissez **Couleur**, **Niveaux de gris** ou **Noir et blanc**. L'onglet **Problèmes** avertit par exemple si une page est plus grande que le papier et serait coupée ; un clic montre l'endroit dans le document.
6. Cliquez sur **Imprimer**. **Aperçu avant impression** montre d'abord le grand aperçu, **Appliquer** mémorise les réglages sans imprimer.

**Papier et format de page :** par défaut, TANGENTA imprime à la taille réelle (100 %), au centre du papier. Si la page est plus grande que le papier, choisissez **Ajuster au papier** (réduit) ou un papier plus grand sous **Papier :** (onglet **Mise en page**). Si vous n'imprimez le plus souvent que la page active, cochez **Imprimer par défaut uniquement la page actuelle** sous **Outils > Options … > Global > Impression**. Vous enregistrez les réglages récurrents en bas comme **Style d'impression**.

**Couleurs :** TANGENTA transmet les couleurs du document (RVB) au pilote d'imprimante ; les ajustements de couleur comme le mode économique se règlent sous **Réglages de l'imprimante …**. TANGENTA convertit lui-même les niveaux de gris et le noir et blanc. Les couleurs lumineuses de l'écran paraissent souvent plus ternes sur le papier.

**Étiquettes et cartes pliées :** si une planche d'étiquettes est choisie sous **Outils > Options … > Document > Étiquette**, chaque page est placée sur l'étiquette suivante. Une disposition sous **Document > Mise en page** (**Livre**, **Livret**, **Carte chevalet**, **Pli latéral**, **Pli supérieur**, **Pli parallèle**) répartit plusieurs pages sur une feuille. Voir [Étiquettes](12-dateien.md#labels).

Pour en savoir plus : [Imprimer](12-dateien.md#dlg-print).

## PDF prêt à imprimer pour l'imprimerie {#workflow-print-pdf}

Vous voulez faire imprimer professionnellement une affiche, un flyer ou un calendrier. Les imprimeries demandent généralement un PDF au **format fini plus fond perdu** : ce qui doit aller jusqu'au bord est imprimé quelques millimètres plus grand tout autour, puis coupé. Ainsi, aucun liseré blanc n'apparaît au bord.

**Préparer le document**

1. Créez d'emblée le document au **format fini** (par exemple A4 ou 85 x 55 mm), avec **Fichier > Nouveau** ou dans la barre de propriétés lorsque rien n'est sélectionné.
2. Demandez à l'imprimerie quel **fond perdu** elle souhaite (souvent 2 ou 3 mm). Saisissez-le sous **Outils > Options … > Document > Taille de page** dans **Fond perdu :** et activez **Afficher la zone de fond perdu** : une ligne rouge en tirets montre alors jusqu'où les images et les surfaces doivent dépasser le bord de la page.
3. Étirez les images d'arrière-plan et les surfaces de couleur qui doivent aller jusqu'au bord **jusqu'à la ligne en tirets**. Les textes et logos importants gardent en revanche quelques millimètres de distance par rapport au bord de la page.
4. Vérifiez les images : à l'impression, elles ont besoin d'environ 300 dpi à la taille imprimée. Une image fortement agrandie devient floue. Augmentez la résolution des images trop petites avec [Augmenter la résolution des images pour l'impression](#workflow-upscale).

**Écrire le PDF**

Il existe deux méthodes ; demandez à l'imprimerie ce qu'elle exige.

- **Format fini + fond perdu** (imposition ; en CMJN ou en PDF/X si nécessaire) :
    1. Ouvrez **Fichier > Imposition …** et choisissez sous **Disposition :** **Préparer pour l’impression (format fini + fond perdu)**.
    2. Réglez **Fond perdu :** (2 mm proposés) et laissez **Taille :** sur **Taille d’origine (100 %)** si le document a été créé au format fini.
    3. Laissez **Compléter le fond perdu manquant (refléter le bord de page)** activé : là où une image ou une surface s'arrête exactement au bord de la page, TANGENTA reflète la bordure extérieure dans le fond perdu.
    4. **Enregistrer en PDF …** ; le nom proposé est « … – pret-a-imprimer.pdf ». Chaque page devient une feuille PDF distincte avec le format fini (TrimBox) et le fond perdu (BleedBox), sans traits de coupe. Si l'imprimerie exige du CMJN ou du PDF/X, choisissez **Prépresse** ou **PDF/X-3** sous **Prédéf. PDF :** dans la fenêtre d'enregistrement ; **Paramètres …** ouvre les autres paramètres PDF.
- **CMJN ou PDF/X** (si l'imprimerie l'exige expressément) :
    1. **Fichier > Partager en PDF …**, sous **Prédéf. PDF :** choisissez **Prépresse**, **PDF/X-1a** ou **PDF/X-3**, puis ouvrez **Paramètres …**.
    2. Onglet **Prépresse** : activez **Limite de fond perdu :** et saisissez le fond perdu ; **Traits de coupe** et les autres **Repères d'impression** uniquement si l'imprimerie les demande.
    3. Onglet **Couleur** : **Sortie des couleurs en :** **CMJN**.
    4. Onglet **Objets** : laissez **Incorporer les polices dans le document** activé (ou **Exporter tout le texte en courbes** si l'imprimerie ne veut pas de polices).
    5. Dernier onglet (**Aucun problème** ou **Problème(s)**) : le contrôle en amont signale par exemple les images de moins de 150 dpi, les filets de moins de 0,1 mm, la conversion de RVB en CMJN ou l'absence de Ghostscript. Corrigez ce que vous pouvez corriger et cliquez sur **OK**.

> **Attention :** CMJN, PDF/X, les signets et les mots de passe nécessitent Ghostscript. S'il manque, TANGENTA écrit quand même le PDF, mais sans ces éléments ; le contrôle en amont vous en avertit à l'avance.

**Vérifier avant l'envoi**

- Ouvrez le PDF dans un lecteur PDF et vérifiez chaque page : les images vont-elles jusque dans le fond perdu ? Rien d'important ne se trouve-t-il trop près du bord ?
- Le nombre et l'ordre des pages sont-ils corrects ? Les imprimeries veulent des pages individuelles et non une brochure imposée, sauf accord contraire.
- Si vous aurez de nouveau besoin du fichier ouvert plus tard, ou si quelqu'un d'autre poursuit le travail, rassemblez tout dans un dossier avec [Rassembler les fichiers pour la transmission](#workflow-collect).

Pour en savoir plus : [Préparer pour l'impression](12-dateien.md#print-ready), [PDF](12-dateien.md#dlg-pdf).

## Imposition : quelle disposition pour quel usage {#workflow-imposition}

L'imposition consiste à répartir les pages sur des feuilles d'impression plus grandes, de sorte qu'après l'impression, le pliage et la coupe, on obtienne le produit souhaité. Tout se fait sous **Fichier > Imposition …** ; le document lui-même reste inchangé.

| Disposition | Usage | Procédure |
|---|---|---|
| **Préparer pour l’impression (format fini + fond perdu)** | PDF pour l'imprimerie, chaque page séparément | [PDF prêt à imprimer](#workflow-print-pdf) |
| **Brochure – piqûre à cheval (2 pages par face de feuille)** | brochure, programme : encarter les feuilles les unes dans les autres, les plier au milieu et les agrafer | [Brochure](#workflow-booklet) |
| **Cahier de 8 pages – pli croisé (4 pages par face de feuille)** | petits formats (A6 à partir d'A4, A5 à partir d'A3) : une feuille est pliée deux fois | [Cahier](#workflow-signature) |
| **Poses multiples (pages dans l'ordre)** | plusieurs pages différentes sur une feuille, par exemple quatre cartes A6 sur A4 | choisir les colonnes et les lignes, imprimer, couper |
| **Répéter la pose (p. ex. cartes de visite)** | la même page autant de fois que possible sur une feuille | [Cartes de visite](#workflow-step-repeat) |
| **Pages individuelles (avec fond perdu et repères)** | chaque page sur une feuille plus grande avec traits de coupe, à couper soi-même | choisir un papier plus grand que la page |

Pour chaque disposition :

1. **Papier :** le format de feuille dans l'imprimante (par exemple **A4** ou **SRA3**). TANGENTA choisit lui-même le format portrait ou paysage.
2. **Pages :** de … **à** … – quelles pages du document.
3. **Taille :** **Taille d’origine (100 %)**, **Ajuster au papier**, un format cible comme **En A5 (148 x 210 mm)** ou **Personnalisé**. Si les pages ne tiennent pas, TANGENTA propose un bouton pour les réduire.
4. L'aperçu à droite montre chaque feuille ; **Précédent** et **Suivant** (ou `Page Up`/`Page Down`) permettent de la parcourir, avec recto et verso pour les dispositions recto verso. En dessous figurent le nombre de feuilles obtenues et la façon de les finir.
5. **Imprimer …** envoie les feuilles à l'imprimante, **Enregistrer en PDF …** les écrit dans un fichier.

> **Astuce :** Imprimez une feuille d'essai sur du papier ordinaire, pliez-la et vérifiez l'ordre et la position avant d'imprimer tout le tirage.

Pour en savoir plus : [Imposition](12-dateien.md#dlg-imposition).

## Brochure en piqûre à cheval {#workflow-booklet}

Vous voulez imprimer une brochure agrafée, par exemple un programme A5 sur du papier A4 : quatre pages par feuille, les feuilles encartées les unes dans les autres, pliées au milieu et agrafées.

1. **Nombre de pages :** une brochure compte toujours un multiple de 4 pages (4, 8, 12 …), car chaque feuille porte quatre pages. S'il manque des pages, TANGENTA ajoute des pages vides à la fin ; prévoyez plutôt vous-même où doivent se trouver les pages vides (par exemple à l'intérieur de la couverture).
2. **Format :** créez les pages au format fini, ici A5. Un document A4 déjà terminé peut aussi être réduit (étape 5). Avec la [Vue livre](11-seiten-ebenen.md#book-view), vous voyez les doubles pages comme dans la brochure terminée.
3. Ouvrez **Fichier > Imposition …** et choisissez sous **Disposition :** **Brochure – piqûre à cheval (2 pages par face de feuille)**.
4. **Papier :** **A4 (210 x 297 mm)**. TANGENTA place les deux pages A5 côte à côte sur un A4 paysage.
5. **Taille :** **Taille d’origine (100 %)** pour des pages A5 ; pour des pages A4, choisissez **En A5 (148 x 210 mm)**.
6. **Retournement recto verso :** **sur le bord court** – c'est ainsi qu'une imprimante retourne un A4 paysage en impression recto verso. TANGENTA règle l'imprimante en conséquence à l'impression.
7. **Chasse :** dans les brochures épaisses (beaucoup de feuilles ou papier lourd), les feuilles intérieures dépassent vers l'extérieur après le pliage. Une chasse de quelques dixièmes de millimètre rapproche du dos les pages des feuilles intérieures. Pour les brochures minces, elle reste à 0.
8. Vérifiez dans l'aperçu le recto et le verso de chaque feuille. Sous l'aperçu figurent par exemple « 2 feuilles recto verso » et les instructions d'assemblage.
9. **Imprimer …** (recto verso) ou **Enregistrer en PDF …**.
10. Après l'impression, **encartez les feuilles les unes dans les autres dans l'ordre d'impression**, pliez-les au milieu et agrafez-les dans le pli.

> **Attention :** Si votre imprimante ne peut pas imprimer en recto verso, enregistrez les feuilles en PDF. Dans le PDF, chaque recto est suivi de son verso ; depuis un lecteur PDF, imprimez d'abord les pages impaires, remettez la pile retournée dans l'imprimante et imprimez les pages paires. Essayez le retournement avec une seule feuille.

> **Astuce :** Pour une imprimerie, n'envoyez pas de brochure imposée, mais un [PDF prêt à imprimer](#workflow-print-pdf) avec des pages individuelles ; l'imposition est faite par l'imprimerie.

## Cahier de 8 pages {#workflow-signature}

Vous voulez imprimer de petites pages de façon économique, par exemple un petit livret A6 sur A4 ou une brochure A5 sur A3 : une feuille porte quatre pages sur chaque face et est pliée deux fois (pli croisé).

1. Créez le document au format fini ; le nombre de pages est un multiple de 8 (TANGENTA complète les pages manquantes par des pages vides).
2. **Fichier > Imposition …**, **Disposition :** **Cahier de 8 pages – pli croisé (4 pages par face de feuille)**, **Papier :** par exemple **A4 (210 x 297 mm)** pour des pages A6.
3. **Cahiers :** **encartées (piqûre à cheval)** si plusieurs cahiers sont encartés les uns dans les autres et agrafés, ou **assemblées (dos carré collé)** s'ils sont empilés et reliés.
4. **Espacement :** pour les cahiers, il s'agit de la rogne de tête, coupée après le pliage.
5. **Retournement recto verso :** selon la façon dont votre imprimante retourne la feuille ; **Chasse** comme pour la brochure.
6. **Imprimer …** ou **Enregistrer en PDF …**.
7. Pliez chaque feuille d'abord dans la largeur (têtes l'une sur l'autre), puis dans la longueur. Selon votre choix, encartez plusieurs cahiers les uns dans les autres et agrafez-les, ou empilez-les dans l'ordre et reliez-les, puis rognez en tête et en gouttière.

> **Attention :** Certaines pages sont à l'envers sur la feuille ; c'est normal. Ne modifiez pas la rotation, mais vérifiez l'ordre sur une feuille d'essai pliée.

## Cartes de visite et étiquettes sur une feuille {#workflow-step-repeat}

Vous voulez imprimer plusieurs fois sur une feuille une carte de visite, un badge nominatif ou une étiquette.

**Sur du papier normal ou du carton, puis couper**

1. Créez le document au format fini, par exemple 85 x 55 mm. Pour un verso, créez une deuxième page.
2. **Fichier > Imposition …**, **Disposition :** **Répéter la pose (p. ex. cartes de visite)**.
3. **Papier :** par exemple **A4 (210 x 297 mm)** ou **SRA3**. **Colonnes / lignes :** sur **auto**, TANGENTA place autant de cartes que possible ; sinon, saisissez le nombre vous-même.
4. **Espacement :** entre les cartes ; **Fond perdu :** si la carte est en couleur jusqu'au bord.
5. **Repères :** les **Traits de coupe** indiquent où couper.
6. Chaque page remplit sa propre feuille : la feuille 1 est le recto, la feuille 2 le verso. Imprimez le verso au dos de la même feuille et vérifiez d'abord la position par une impression d'essai, à contre-jour.
7. **Imprimer …** ou **Enregistrer en PDF …**, puis coupez le long des traits de coupe.

**Sur une planche d'étiquettes**

1. Sous **Outils > Options … > Document > Étiquette**, choisissez **Étiquettes** et, dans l'arborescence **Types d'étiquettes**, votre planche, par exemple avec la référence imprimée sur l'emballage (« L7160 ») ou la taille (« 70 x 37 ») ; si elle n'y figure pas, saisissez les dimensions avec **Personnaliser l'étiquette …** et enregistrez-les comme étiquette personnalisée. Avec **OK**, les pages prennent la taille d'une étiquette.
2. Créez une page pour chaque étiquette. Si toutes les étiquettes doivent être identiques, réglez sous **À l'impression** **Chaque page :** sur **remplit toute la planche** ; sinon, chaque page donne une étiquette.
3. Si la planche est déjà entamée, saisissez sous **Commencer à l'étiquette n° :** la première étiquette libre.
4. **Fichier > Imprimer …** : chaque page est placée sur son étiquette. Sous forme de fichier : **Fichier > Exporter …** en PDF, **Planches d'étiquettes (pour l'impression)**.
Pour des adresses issues d'un tableau : [Publipostage](12-dateien.md#dlg-print-merge) ; chaque enregistrement va sur l'étiquette suivante. Le plus simple passe par **Fichier > Nouvelles étiquettes …** (dans « Simple » et « Avancé ») : choisissez l'usage **Adresses**, puis **Importer …** dans l'onglet ou le menu fixe **Étiquettes**, ou sous **Outils > Étiquettes > Importer la liste …** ; dans la boîte de dialogue, vous vérifiez les en-têtes de colonnes, les colonnes figurent comme champs dans l'étiquette, voir [Étiquettes](21-einfach.md#simple-labels).

> **Attention :** Imprimez d'abord sur du papier ordinaire et posez-le à contre-jour sur une planche d'étiquettes. Si l'imprimante imprime avec un décalage, corrigez **Marge gauche** et **Marge supérieure** sous **Personnaliser l'étiquette …**. Pour l'essai d'impression, activez **Imprimer aussi les bords des étiquettes**.

Pour en savoir plus : [Étiquettes](12-dateien.md#labels), [Imposition](12-dateien.md#dlg-imposition).

## Étiqueter des dos de classeur {#workflow-label-spines}

Vous voulez étiqueter dix dos de classeur : chacun a un titre différent, l'un une autre couleur, tous la même année. Dans « Simple », cela se fait étiquette par étiquette dans l'onglet **Étiquettes** ; dans les autres perspectives, la même chose vaut dans le menu fixe **Étiquettes**.

1. **Créer les étiquettes :** choisissez **Fichier > Nouvelles étiquettes …**, l'usage **Dos de classeur**, la planche (saisissez la référence de l'emballage dans le champ de recherche) et **Créer**. Sous **3  Conception**, **S'applique à** est déjà sur **Celle-ci seulement**.
2. **Écrire l'étiquette 1 :** saisissez sur l'étiquette « Factures » et « 2027 ». La liste de l'onglet **Étiquettes** se remplit toute seule.
3. **Modifier quelque chose pour toutes :** pour l'année, choisissez **Toutes** sous **S'applique à**, puis cela vaut pour tous les classeurs. Choisissez ensuite de nouveau **Celle-ci seulement**.
4. **Autres étiquettes :** appuyez sur `Ctrl+Entrée` (ou sur le symbole **Nouvelle étiquette** au-dessus du tableau) et saisissez « Justificatifs » par-dessus le texte sélectionné. Et ainsi de suite jusqu'à l'étiquette 10. Plusieurs titres à la fois se collent dans la liste avec `Ctrl+V`.
5. **Rendre une étiquette différente :** feuilletez avec **‹ ›** au-dessus de la liste (ou d'un clic dans la planche) jusqu'à « Impôts », choisissez le rouge et saisissez « 2026 ». L'étiquette porte ensuite un point dans la planche ; **Comme les autres** reprend la couleur propre ; l'année saisie fait partie des données de la liste et y reste (modifiez-la au besoin dans la liste).
6. **Planche entamée :** sous **4  Impression**, cliquez sur le crayon à côté de **Emplacements utilisés**. Le bouton reste enfoncé en bleu et une barre d'information bleue apparaît : cliquez sur les emplacements déjà collés et terminez avec **Terminé**. Ensuite, on lit combien d'emplacements sont déjà utilisés, par exemple « Emplacements utilisés : 2 ».
7. **Imprimer :** d'abord **Essai d'impression** sur du papier ordinaire, puis **Imprimer …**. Avec dix étiquettes et 7 par planche, on obtient 2 planches (7 et 3 étiquettes) ; le reste demeure libre.

> **Astuce :** si d'autres étiquettes ont leur propre couleur et que vous changez la couleur avec **Toutes**, elles gardent la leur et TANGENTA les signale sous la section **3  Conception** ; l'étiquette depuis laquelle vous modifiez suit la nouvelle couleur. **Modifier là aussi** reprend la nouvelle couleur également là.

Pour en savoir plus : [Étiquettes dans « Simple »](21-einfach.md#simple-labels), [Section 3 « Conception »](21-einfach.md#simple-labels-strip), [Étiquettes](12-dateien.md#labels).

## Documents multilingues {#workflow-languages}

Vous voulez publier une brochure, une carte de menu ou un mode d'emploi en plusieurs langues, avec une mise en page commune et un PDF par langue.

1. **Terminer l'original :** mettez d'abord entièrement en page le document dans la langue d'origine. Les styles de paragraphe et les cadres de texte chaînés sont utiles, car les textes traduits sont souvent plus longs.
2. **Ajouter une langue :** **Mise en page > Langues > Nouvelle langue …**. La première fois, choisissez sous **Langue du document :** la langue de l'original, puis sous **Nouvelle langue :** la langue cible.
3. **Faire traduire :** avec **Traduire tout de suite toutes les pages avec l’IA**, TANGENTA traduit immédiatement toutes les pages ; il faut pour cela un accès IA sous **Outils > Options … > Global > IA**. Sans cette case, des copies de l'original sont créées, que vous traduisez vous-même ou plus tard avec **Traduire la page** ou **Traduire toutes les pages** (dans la barre des langues au-dessus de la règle ou sous **Mise en page > Langues**).
4. **Vérifier :** passez d'une langue à l'autre avec les onglets de la barre des langues. Un point vert signifie traduite, gris pas encore traduite, orange obsolète. **Langues côte à côte** affiche l'original et la traduction côte à côte. Faites attention aux cadres de texte qui débordent, à la césure et aux sauts de ligne ; corrigez directement sur la page de la langue concernée.
5. **Modifier plus tard :** si vous modifiez ensuite l'original, la traduction est marquée comme obsolète et les endroits modifiés sont encadrés. **Traduire les modifications** ne reprend que ces endroits ; vos corrections dans la traduction sont conservées.
6. **Sortie :** pour les documents multilingues, **Fichier > Partager en PDF …** pose la question : **Toutes les langues (un PDF chacune)** écrit par exemple `brochure-de-CH.pdf` et `brochure-en-US.pdf`, **Seulement …** uniquement la langue affichée. L'impression et l'exportation utilisent la langue affichée.

> **Attention :** Les pages nouvelles, supprimées et déplacées s'appliquent à toutes les langues, de même que la page maître et la taille de page. Créez donc la structure des pages complète avant de traduire.

> **Astuce :** Faites relire la traduction de l'IA par une personne qui connaît bien la langue, en particulier pour les textes publicitaires et les termes techniques.

Pour en savoir plus : [Documents multilingues](11-seiten-ebenen.md#languages).

## Publipostage {#workflow-print-merge}

Vous voulez imprimer plusieurs fois le même document avec des données variables, par exemple des invitations avec des noms, des badges nominatifs ou des bons numérotés.

1. **Préparer les données :** créez un tableau dans un tableur : dans la première ligne les noms de champ (par exemple Prénom, Nom, Entreprise), en dessous un enregistrement par ligne. Enregistrez-le comme **fichier CSV**.
2. **Placer les champs :** écrivez dans les textes du document les noms de champ entre accolades, par exemple « Chère {Prénom} {Nom} ». L'orthographe doit correspondre exactement à la première ligne du tableau.
3. Ouvrez **Fichier > Publipostage …** et choisissez **Ouvrir le tableau de données …**.
4. **Vérifier :** la boîte de dialogue liste les champs du document et signale ceux pour lesquels il n'existe pas de colonne. Avec **Aperçu de l’enregistrement :** ou un clic dans le tableau, vous voyez un enregistrement sur la zone de dessin ; faites attention aux noms longs qui ne tiennent pas dans le cadre. **Afficher les champs** affiche de nouveau les champs.
5. **Sélection :** sous **Enregistrements :**, limitez si nécessaire la sortie, par exemple « 1-3, 7 » ; vide signifie tous.
6. **Sortie :** **Enregistrer en PDF …** écrit tous les enregistrements dans un PDF (chaque enregistrement avec toutes les pages), **Imprimer …** les envoie à l'imprimante.

> **Attention :** Le publipostage sort chaque page sur une feuille distincte. Pour plusieurs badges nominatifs ou adresses sur une feuille, choisissez d'abord sous **Document > Étiquette** la [planche d'étiquettes](12-dateien.md#labels) : chaque enregistrement va alors sur l'étiquette suivante.

Pour en savoir plus : [Publipostage](12-dateien.md#dlg-print-merge).

## Créer et partager un modèle {#workflow-template}

Vous voulez réutiliser sans cesse un papier à lettres, un flyer ou une facture, pour vous-même ou pour toute l'entreprise.

1. **Mettre en page :** créez le document tel que chaque nouveau document doit commencer : format de page, page maître (logo, pied de page), styles, textes d'exemple.
2. **Champs de date :** là où la date du jour doit figurer, écrivez des champs entre crochets, par exemple « Genève, [D] [MMM] [YYYY] ». TANGENTA insère la date du jour à l'ouverture du modèle.
3. **Enregistrer :** **Fichier > Enregistrer comme modèle …** propose votre propre dossier de modèles. Si vous placez le modèle dans un sous-dossier, il apparaît dans la boîte de dialogue des modèles sous cette catégorie (par exemple « Lettres »). TANGENTA enregistre une image d'aperçu de la première page ; le document ouvert conserve son nom.
4. **Essayer :** **Fichier > Nouveau à partir d’un modèle …** ouvre la boîte de dialogue des modèles. Un double-clic crée un nouveau document sans titre ; le modèle reste inchangé.
5. **Pour toute l'entreprise :** copiez le fichier `.vte` dans le **dossier de modèles global** (dossier défini sous **Outils > Options … > Global > Modèles**, par défaut sous Windows `C:\ProgramData\Tangenta\Vorlagen` ; seuls les administrateurs peuvent y écrire). Si votre compte peut y écrire, la boîte de dialogue d'enregistrement de **Enregistrer comme modèle …** indique ce dossier dans son titre, et vous enregistrez directement dedans. Le service informatique peut aussi définir un dossier réseau pour tous les ordinateurs, voir [Dossiers de modèles](12-dateien.md#template-folders).
6. **Langues :** dans le dossier global, les modèles fournis sont rangés dans des dossiers de langue (`de`, `en`, `fr`, `it`) ; un sous-dossier placé dans l'un d'eux n'apparaît que lorsque l'interface est dans cette langue. Un dossier de catégorie placé directement dans le dossier de modèles apparaît dans toutes les langues.
7. **Modifier :** créez un document à partir du modèle, adaptez-le et enregistrez-le avec **Enregistrer comme modèle …** sous le même nom.

> **Attention :** Un document créé à partir d'un modèle est un nouveau document. **Fichier > Enregistrer** demande donc un nom et écrit un fichier `.vek` ordinaire ; le modèle lui-même ne change qu'avec **Enregistrer comme modèle …**.

Pour en savoir plus : [Modèles](12-dateien.md#templates).

## Livres et documents longs {#workflow-book}

Vous voulez mettre en page un rapport, un magazine ou un livre de nombreuses pages, avec des numéros de page, des en-têtes et une table des matières.

1. **Créer :** **Fichier > Nouveau** avec la boîte de dialogue « Créer un nouveau document » (si nécessaire, activez « Afficher la boîte de dialogue « Nouveau document » » sous **Outils > Options … > Espace de travail > Général**) : format de page, **Nombre de pages :** et **Affichage des pages :** **Vue livre (livre, brochure)**. Pour une brochure agrafée, choisissez un nombre de pages divisible par 4.
2. **Styles :** dans le menu fixe **Styles** (**Fenêtre > Menus fixes > Styles**), créez des styles de paragraphe, par exemple « Titre 1 », « Titre 2 » et « Corps de texte ». Si vous utilisez des styles, vous modifiez plus tard toute la mise en forme à un seul endroit.
3. **Page maître :** ce qui doit figurer sur chaque page (en-tête, logo, bordure), placez-le sur la page, puis déplacez-le sur la page maître avec **Disposition > Déplacer vers la page maître**.
4. **Numéros de page :** **Mise en page > Insérer le numéro de page > Sur toutes les pages** place un numéro de page courant. Un titre courant (le titre du chapitre en cours) se place comme variable sur la page maître avec **Texte > Insérer**.
5. **Texte courant :** les textes longs s'écoulent de page en page à travers des cadres de texte courant chaînés (voir [Lier des cadres de texte courant](06-text.md)) ; une **grille de ligne de base** maintient les lignes des colonnes voisines à la même hauteur.
6. **Table des matières :** sur la page souhaitée, **Mise en page > Table des matières …**, cochez les styles de paragraphe des titres et choisissez les niveaux. Les numéros de page restent à jour d'eux-mêmes ; après une modification des titres, **Mise en page > Mettre à jour les tables des matières** récupère les nouveaux textes.
7. **Renvois :** « voir page 12 » s'insère avec **Texte > Insérer > Renvoi …** ; le numéro de page suit la cible.
8. **Contrôler :** **Affichage > Vue livre** affiche les doubles pages comme dans le livre imprimé, la [vérification orthographique](06-text.md#dlg-spell) contrôle tout le document.
9. **Sortie :** sous forme de [PDF prêt à imprimer](#workflow-print-pdf) pour l'imprimerie, ou vous-même sous forme de [brochure](#workflow-booklet).

> **Astuce :** Dans la vue livre, les objets peuvent passer par-dessus la reliure (le milieu), par exemple une image sur deux pages. Pour un texte qui passe par-dessus la reliure, laissez un petit espace au milieu.

Pour en savoir plus : [Vue livre](11-seiten-ebenen.md#book-view), [Variables de texte](11-seiten-ebenen.md#text-variables), [Table des matières](11-seiten-ebenen.md#toc), [Styles](06-text.md#docker-styles).

## Détourer une image {#workflow-cutout}

Vous voulez extraire une personne ou un objet d'une photo afin que l'arrière-plan disparaisse, par exemple pour un flyer.

1. Sélectionnez l'image et ouvrez **Bitmaps > Assistant de détourage …**.
2. **Avec l'IA :** choisissez en haut la **Méthode** (**Local, au pixel près (hors ligne)** sur votre ordinateur, ou via OpenAI) et cliquez sur **Détourer avec l'IA**. Lors du premier détourage local, TANGENTA télécharge une seule fois le modèle.
3. **Vérifier :** sous **Arrière-plan**, passez d'un fond clair à un fond sombre et zoomez sur les bords. C'est sur **Noir** et **Blanc** que les cheveux et les bords fins révèlent le mieux les défauts.
4. **Corriger :** s'il manque quelque chose ou s'il reste de l'arrière-plan, peignez avec **Tracer le bord** une bande sur le bord, retirez l'excédent avec la **Gomme** et remplissez à nouveau avec **Remplissage**. Sans IA, procédez de la même façon : une bande sur tout le bord, remplir l'intérieur, **Aperçu**.
5. **Bords :** **Supprimer la frange de couleur** contre les restes de l'ancien arrière-plan dans les cheveux, **Déplacer le bord** contre les franges claires ou sombres.
6. **Résultat :** **Détourage** remplace l'image par le sujet, **Détourage et image originale** place le sujet au-dessus de la photo inchangée. **OK**.

> **Attention :** Si le bord peint présente une lacune, **Remplissage** remplit presque toute l'image. Annulez l'étape (`Ctrl+Z`), fermez la lacune et remplissez à nouveau.

Pour en savoir plus : [Assistant de détourage](08-bitmaps.md#dlg-cutout-assistant).

## Vectoriser un logo ou une esquisse {#workflow-trace}

Vous n'avez un logo que sous forme d'image (numérisation, photo, petit fichier PNG) ou une esquisse à la main, et vous voulez en faire des vecteurs que l'on peut agrandir et modifier à volonté.

1. **Importez l'image** (**Fichier > Importer …**) et sélectionnez-la. Plus la numérisation est grande et propre, meilleur est le résultat ; redressez d'abord une feuille numérisée de travers avec **Bitmaps > Redresser l'image …**.
2. **Surfaces (logo) :** **Bitmaps > Vectorisation de contour > Logo …** (pour les détails fins **Logo détaillé …**). Dans la boîte de dialogue **SuperTrace** :
    - Activez **Supprimer l'arrière-plan** pour que le fond blanc ne devienne pas une surface.
    - Avec **Détail** et **Lissage**, trouvez l'équilibre entre précision et calme ; dans l'onglet **Couleurs**, réglez le **Nombre de couleurs** sur les couleurs du logo et réunissez les couleurs semblables avec **Fusionner**.
    - **Grouper les objets par couleur** facilite une recoloration ultérieure.
    - **OK** crée les courbes sous forme de groupe.
3. **Lignes (esquisse, plan, signature) :** **Bitmaps > Vectorisation par ligne médiane …** transforme les traits en lignes ouvertes ayant l'épaisseur de trait mesurée ; dans la boîte de dialogue **SuperTrace**, le **Type de vectorisation** **Ligne médiane (traits)** existe aussi pour cela.
4. **Rapidement sans boîte de dialogue :** **Bitmaps > Vectorisation rapide** utilise le préréglage défini sous **Outils > Options … > Espace de travail > SuperTrace**.
5. **Retoucher :** placez le résultat à côté de l'original et comparez. Modifiez les courbes individuelles avec l'outil [Forme](04-objekte.md) ; supprimez l'image lorsque vous n'en avez plus besoin (ou activez **Supprimer l'image d'origine** dans la boîte de dialogue).

> **Astuce :** Pour les traceurs de découpe et les lasers, choisissez comme **Type de vectorisation** **Lignes de contour (contours seuls)**.

Pour en savoir plus : [SuperTrace](08-bitmaps.md#dlg-trace), [Vectorisation par ligne médiane](08-bitmaps.md#trace-centerline).

## Rassembler les fichiers pour la transmission {#workflow-collect}

Vous voulez transmettre un document à une imprimerie, à une agence ou à un autre ordinateur, avec tout ce qui va avec.

1. Enregistrez le document.
2. Choisissez **Fichier > Rassembler pour la sortie …** et un dossier cible. TANGENTA y crée le dossier « ‹Nom› – Sortie ».
3. Il contient : une copie du document (`.vek`), un PDF de toutes les pages, les dossiers « Polices » (tous les fichiers de police utilisés) et « Images » (les images sous leur forme d'origine), pour les pages placées le dossier « Documents liés », ainsi que le rapport « Infos-sortie.txt ».
4. Lisez le message final : il indique les polices dont le fichier est introuvable et les images de faible résolution (moins de 200 dpi). Remplacez ces images, augmentez leur résolution avec [Augmenter la résolution des images pour l'impression](#workflow-upscale) ou clarifiez la question avec le destinataire.
5. Compressez le dossier (par exemple en ZIP) et envoyez-le.

> **Attention :** Vérifiez la licence des polices avant de transmettre des fichiers de police. Un PDF sans fichiers de police suffit souvent : dans le [PDF prêt à imprimer](#workflow-print-pdf), les polices sont incorporées.

Pour en savoir plus : [Rassembler pour la sortie](12-dateien.md#collect-output).

## Exporter pour le web et les réseaux sociaux {#workflow-web}

Vous voulez créer un graphique, une publication ou une bannière sous forme d'image pour un site web ou les réseaux sociaux.

1. **Créer le format :** créez la page dans les proportions demandées par la plateforme, par exemple carrée pour une image de 1080 x 1080 pixels. Dans la barre de propriétés (rien de sélectionné), vous pouvez aussi choisir **Pixels** sous **Unités :**.
2. **Mettre en page :** gardez les textes importants un peu à l'écart du bord ; certaines plateformes rognent les bords ou y superposent des boutons.
3. **Exporter :** **Fichier > Exporter …** (`Ctrl+E`), choisissez le type de fichier :
    - **PNG** pour les graphiques, les logos et les textes, aussi avec **Arrière-plan transparent** ;
    - **JPEG** pour les photos, **Qualité** autour de 80–90 % ;
    - **WebP** pour les sites web (fichiers légers, aussi avec transparence) ;
    - **SVG** pour les logos et les symboles de sites web qui doivent rester nets à toute échelle.
4. Dans la boîte de dialogue **Exporter – …**, saisissez sous **Largeur** le nombre de pixels demandé ; **Hauteur** et **Résolution** s'adaptent, les proportions sont conservées. **Objets sélectionnés uniquement** n'exporte que la sélection, par exemple un logo isolé.
5. **Mode couleur :** **Couleurs RVB (24 bits)** pour les écrans.

> **Astuce :** **Fichier > Publier sur le Web : HTML …** écrit plusieurs pages sous forme de petit site web.

> **Astuce :** En « Simple », c'est plus court : **Redimensionner …** transforme par exemple une affiche en publication Instagram (1080 × 1350 px), **Fichier > Télécharger … > Image PNG** écrit chaque page exactement avec ces pixels. Voir [Redimensionner](21-einfach.md#simple-resize) et [Télécharger](21-einfach.md#simple-download).

Pour en savoir plus : [Exporter](12-dateien.md#dlg-export).

## Créer un flyer en « Simple » {#workflow-flyer-simple}

Vous voulez créer rapidement un flyer, par exemple pour la fête d'une association, et le confier à l'imprimerie sous forme de PDF. Pour cela, la perspective « Simple » suffit.

1. **Commencer :** cliquez en haut à droite, à côté des menus, sur le bouton qui affiche la perspective actuelle et choisissez **Simple**. Si aucun document n'est ouvert, vous voyez la page d'accueil ; sinon, **Accueil** dans la barre supérieure l'ouvre.
2. **Choisir un modèle ou un format :** saisissez « flyer » dans le champ de recherche de la page d'accueil. Cliquez sur un modèle qui vous plaît ou sur le format **Flyer A5** pour une page vide. Si TANGENTA demande comment vous souhaitez travailler, cliquez sur **Simple**.
3. **Appliquer un modèle à une page vide (si vous avez commencé à vide) :** ouvrez à gauche l'onglet **Modèles**, cliquez sur un modèle et choisissez **Appliquer à cette page**.
4. **Modifier les textes :** double-cliquez sur un texte du modèle et tapez votre texte. Modifiez la police, la taille, la couleur et l'alignement en haut, dans la barre contextuelle. Insérez un texte supplémentaire dans l'onglet **Texte** ou avec la touche `T`.
5. **Insérer des photos :** ouvrez l'onglet **Photos**, recherchez un sujet et faites glisser la photo sur un cadre photo du modèle ou à un endroit libre. Faites glisser vos propres photos depuis l'Explorateur de fichiers sur la page ou insérez-les avec **Insérer une image …**. Un double-clic sur le cadre sélectionne la photo qu'il contient ; déplacez-la ou agrandissez-la jusqu'à ce que le cadrage convienne.
6. **Décorer (si vous le souhaitez) :** dans l'onglet **Éléments**, vous trouvez des autocollants comme « Nouveau » ou « Ouverture », des icônes et des arrière-plans. Un clic les insère ; modifiez la couleur dans la barre contextuelle.
7. **Vérifier le fond perdu :** cliquez sur une zone vide à côté de la page afin que rien ne soit sélectionné. La barre contextuelle affiche **Fond perdu :** ; saisissez la valeur de l'imprimerie (généralement 3 mm). Les arrière-plans et les photos qui vont jusqu'au bord doivent dépasser le bord de la page.
8. **Télécharger :** choisissez **Fichier > Télécharger …**, puis sur **PDF pour l’imprimerie**. Laissez **Toutes** les pages choisies et cliquez sur **Télécharger**. Enregistrez le fichier ; TANGENTA propose « Nom – pret-a-imprimer.pdf ».
9. **Enregistrer :** enregistrez aussi le flyer avec **Fichier > Enregistrer** (`Ctrl+S`) sous forme de fichier `.vek`. C'est la seule façon de pouvoir le modifier plus tard.

> **Attention :** Les textes et logos importants ont besoin de quelques millimètres de distance par rapport au bord de la page ; sinon, l'imprimerie risque de les couper.

> **Attention :** Pour l'impression, les photos ont besoin d'environ 300 dpi à la taille imprimée. Augmentez la résolution des photos trop petites avec [Augmenter la résolution des images pour l'impression](#workflow-upscale). De nombreuses photos libres exigent la mention de l'auteur : indiquez la source en petit sur le flyer.

Pour en savoir plus : [Travailler simplement](21-einfach.md), [La page d'accueil](21-einfach.md#simple-start), [Télécharger](21-einfach.md#simple-download), [PDF prêt à imprimer pour l'imprimerie](#workflow-print-pdf).

## Augmenter la résolution des images pour l'impression {#workflow-upscale}

Vous voulez faire imprimer un document, mais certaines photos ont trop peu de pixels pour leur taille sur la page. À l'impression, elles seraient floues. Avec l'IA, vous augmentez la résolution de toutes les photos trop petites en une seule fois, sans que la mise en page change.

1. **Trouver les images trop petites :** choisissez **Fichier > Partager en PDF …**, sous **Prédéf. PDF :** **Prépresse**, et cliquez sur **Paramètres …**. Le dernier onglet (**Aucun problème** ou **Problème(s)**) signale par exemple « 2 bitmaps à moins de 150 dpi » et indique la résolution la plus basse. **Fichier > Rassembler pour la sortie …** cite dans son rapport les images de moins de 200 dpi. La boîte de dialogue de l'étape suivante donne la vue d'ensemble précise.
2. **Ouvrir la boîte de dialogue :** sélectionnez n'importe quelle photo du document et ouvrez **Bitmaps > Augmenter la résolution avec l’IA …**. En « Simple », cliquez dans la barre contextuelle sur **Augmenter la résolution**.
3. **Choisir la cible :** laissez **Pour l’impression : 300 dpi**. Pour les grands formats que l'on regarde de près, choisissez **Pour les grands formats : 400 dpi**.
4. **Toutes les images trop petites :** sous **Images :**, choisissez **Toutes les images sous 300 dpi**. La boîte de dialogue indique combien d'images sont concernées (toutes les pages, page maître et langues) et la taille approximative des fichiers après le calcul.
5. **Choisir la qualité :** avec une carte graphique dédiée, **Meilleure qualité (photos)** est présélectionné, sinon **Rapide**. La ligne en dessous indique la durée approximative. Regardez dans l'aperçu à gauche ce que l'IA fait du centre de l'image (à gauche sans, à droite avec IA).
6. **Lancer :** cliquez sur **Augmenter la résolution**. Si les modèles manquent, téléchargez-les d'abord avec **Télécharger les modèles** (une seule fois). Pendant le calcul, une fenêtre indique l'avancement ; **Annuler** laisse toutes les images telles qu'elles étaient.
7. **Vérifier et enregistrer :** zoomez à 100 % et vérifiez les photos, en particulier les visages et le texte dans l'image. Si quelque chose ne vous plaît pas, `Ctrl+Z` annule toutes les images en une seule étape. Enregistrez le document et écrivez le PDF pour l'imprimerie (voir [PDF prêt à imprimer pour l'imprimerie](#workflow-print-pdf)) ; le contrôle en amont ne signale plus ces images.

> **Attention :** Si vous disposez des photos dans une meilleure résolution (par exemple l'original de l'appareil photo au lieu d'une image réduite reçue par e-mail), insérez-les d'abord. L'IA ajoute des détails qu'elle invente ; une vraie photo plus grande est toujours meilleure.

> **Astuce :** Sur le processeur, « Meilleure qualité » prend du temps pour les grandes photos. Calculez d'abord avec **Rapide** et vérifiez le résultat ; pour la plupart des imprimés, cela suffit. Vous réglez une carte graphique sous [Carte graphique pour les modèles d'IA](09-ki.md#ai-gpu).

Pour en savoir plus : [Augmenter la résolution avec l’IA](08-bitmaps.md#dlg-ai-upscale), [PDF](12-dateien.md#dlg-pdf), [Rassembler pour la sortie](12-dateien.md#collect-output).

## Graphique à partir d'un tableau Excel ou Calc {#workflow-chart}

Vous avez des chiffres dans Microsoft Excel ou LibreOffice Calc, par exemple le chiffre d'affaires par trimestre, et vous voulez en faire un graphique pour un rapport ou une affiche.

1. **Préparer le tableau :** écrivez dans la première ligne les noms des séries (par exemple « 2025 », « 2026 ») et dans la première colonne les catégories (par exemple « T1 » à « T4 »). Les cellules ne contiennent que des nombres, sans unité comme « CHF ».
2. **Copier :** dans Excel ou Calc, sélectionnez tout le tableau, première ligne et première colonne comprises, et copiez-le (`Ctrl+C`).
3. **Ouvrir la boîte de dialogue :** dans TANGENTA, choisissez **Insertion > Graphique > Graphique …**. En « Simple », insérez un type dans l'onglet **Éléments** sous **Graphiques**, puis cliquez dans la barre contextuelle sur **Modifier les données …**.
4. **Choisir le type :** cliquez en haut sur le type, par exemple **Histogramme**.
5. **Coller :** cliquez dans le tableau de la boîte de dialogue et appuyez sur `Ctrl+V` (ou sur le bouton **Reprendre le tableau du presse-papiers (Excel, LibreOffice Calc)**). L'aperçu affiche aussitôt le graphique. Sous le tableau figure le nombre de catégories et de séries reconnues. Les cellules rouges ne contiennent pas de nombre.
6. **Au lieu de copier : lire un fichier :** **Importer un tableau (CSV, Excel, Calc) …** lit directement un fichier `.xlsx`, `.ods` ou `.csv`.
7. **Mettre en forme :** dans l'onglet **Apparence**, saisissez le **Titre :**, choisissez la **Légende :** et activez **Afficher les valeurs** ; sous **Unité :**, choisissez par exemple CHF ou %. Dans l'onglet **Couleurs et police**, choisissez la **Palette :** ; si un paquet CI est lié, les couleurs de marque y figurent.
8. **Insérer :** cliquez sur **Insérer** (ou **OK**). Déplacez et mettez à l'échelle le graphique comme n'importe quel objet.

> **Attention :** Le graphique reprend les nombres ; il ne reste pas lié au fichier Excel ou Calc. Si les nombres changent, double-cliquez sur le graphique et collez à nouveau le tableau.

> **Attention :** Les graphiques en secteurs et en anneau n'affichent que la première série. Pour comparer plusieurs années, utilisez des colonnes ou des barres.

> **Astuce :** Si le document doit aussi s'ouvrir avec une version plus ancienne de TANGENTA (jusqu'à 0.95) ou si vous voulez mettre en forme librement des colonnes individuelles, convertissez à la fin le graphique en formes et textes avec **Disposition > Convertir en courbes** (`Ctrl+Q`).

Pour en savoir plus : [Graphiques](04-objekte.md#charts), [Données du graphique](04-objekte.md#dlg-chart).

## Autres procédures {#workflow-more}

- **Créer une QR-facture :** la façon de créer une facture avec une section paiement QR suisse et de la lier à un tableau est décrite sous [QR-facture suisse](07-effekte.md#dlg-qrbill).
- **CI et projets :** la façon de définir les couleurs, les polices et les logos d'une entreprise comme CI et de les utiliser dans les documents est décrite dans le chapitre [Projets CI](17-ci-projekte.md).
