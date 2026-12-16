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
| publier un document en plusieurs langues | [Documents multilingues](#workflow-languages) |
| imprimer des lettres, des cartes ou des badges avec des noms variables | [Publipostage](#workflow-print-merge) |
| créer un modèle pour vous-même ou pour l'entreprise | [Créer et partager un modèle](#workflow-template) |
| mettre en page un livre, un rapport ou un magazine | [Livres et documents longs](#workflow-book) |
| supprimer l'arrière-plan d'une photo | [Détourer une image](#workflow-cutout) |
| transformer un logo numérisé en vecteurs | [Vectoriser un logo ou une esquisse](#workflow-trace) |
| rassembler tous les fichiers pour l'imprimerie ou des collègues | [Rassembler les fichiers pour la transmission](#workflow-collect) |
| créer des images pour un site web ou les réseaux sociaux | [Exporter pour le web et les réseaux sociaux](#workflow-web) |

## Imprimer sur votre propre imprimante {#workflow-print}

Vous voulez imprimer un document sur votre imprimante de bureau ou personnelle, en entier ou seulement certaines pages, en recto seul ou en recto verso.

1. Vérifiez les pages avec **Fichier > Aperçu avant impression …**. L'aperçu montre chaque page telle qu'elle sera imprimée sur le papier.
2. Choisissez **Fichier > Imprimer …** (`Ctrl+P`). La boîte de dialogue d'impression de votre système s'ouvre.
3. Choisissez l'imprimante et, dans la plage d'impression, **toutes les pages**, la **page active** ou une plage de … à ….
4. **Recto verso :** activez l'impression recto verso dans les paramètres de l'imprimante (dans la boîte de dialogue d'impression, généralement sous « Propriétés » ou « Préférences »). Pour les pages au format portrait, retournez sur le bord long, pour le format paysage sur le bord court.
5. Cliquez sur **Imprimer**.

**Papier et format de page :** sans autre réglage, TANGENTA place chaque page au centre du papier et la réduit si elle ne tient pas ; elle n'est jamais agrandie. Si le papier doit suivre le format de la page (par exemple des pages A3 sur une imprimante A3), activez **L'imprimante peut adapter les formats de page du document** sous **Outils > Options … > Global > Impression > Compatibilité des pilotes**. Si vous n'imprimez le plus souvent que la page active, cochez **Imprimer par défaut uniquement la page actuelle** sous **Global > Impression**.

**Couleurs :** TANGENTA transmet les couleurs du document (RVB) au pilote d'imprimante ; les ajustements de couleur comme le mode économique ou les niveaux de gris se règlent dans le pilote. Les couleurs lumineuses de l'écran paraissent souvent plus ternes sur le papier.

**Étiquettes et cartes pliées :** si une planche d'étiquettes est choisie sous **Outils > Options … > Document > Étiquette**, chaque page est placée sur l'étiquette suivante. Une disposition sous **Document > Mise en page** (**Livre**, **Livret**, **Carte chevalet**, **Pli latéral**, **Pli supérieur**, **Pli parallèle**) répartit plusieurs pages sur une feuille. Voir [Étiquettes](12-dateien.md#labels).

Pour en savoir plus : [Imprimer](12-dateien.md#dlg-print).

## PDF prêt à imprimer pour l'imprimerie {#workflow-print-pdf}

Vous voulez faire imprimer professionnellement une affiche, un flyer ou un calendrier. Les imprimeries demandent généralement un PDF au **format fini plus fond perdu** : ce qui doit aller jusqu'au bord est imprimé quelques millimètres plus grand tout autour, puis coupé. Ainsi, aucun liseré blanc n'apparaît au bord.

**Préparer le document**

1. Créez d'emblée le document au **format fini** (par exemple A4 ou 85 x 55 mm), avec **Fichier > Nouveau** ou dans la barre de propriétés lorsque rien n'est sélectionné.
2. Demandez à l'imprimerie quel **fond perdu** elle souhaite (souvent 2 ou 3 mm). Saisissez-le sous **Outils > Options … > Document > Taille de page** dans **Fond perdu :** et activez **Afficher la zone de fond perdu** : une ligne rouge en tirets montre alors jusqu'où les images et les surfaces doivent dépasser le bord de la page.
3. Étirez les images d'arrière-plan et les surfaces de couleur qui doivent aller jusqu'au bord **jusqu'à la ligne en tirets**. Les textes et logos importants gardent en revanche quelques millimètres de distance par rapport au bord de la page.
4. Vérifiez les images : à l'impression, elles ont besoin d'environ 300 dpi à la taille imprimée. Une image fortement agrandie devient floue.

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
    5. Dernier onglet (**Aucun problème** ou **Problème(s)**) : le contrôle préalable signale par exemple les images de moins de 150 dpi, les filets de moins de 0,1 mm, la conversion de RVB en CMJN ou l'absence de Ghostscript. Corrigez ce que vous pouvez corriger et cliquez sur **OK**.

> **Attention :** CMJN, PDF/X, les signets et les mots de passe nécessitent Ghostscript. S'il manque, TANGENTA écrit quand même le PDF, mais sans ces éléments ; le contrôle préalable vous en avertit à l'avance.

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

1. Sous **Outils > Options … > Document > Étiquette**, choisissez **Étiquettes** et, dans la liste **Types d'étiquettes**, votre planche ; si elle n'y figure pas, saisissez les dimensions avec **Personnaliser l'étiquette …**. Avec **OK**, les pages prennent la taille d'une étiquette.
2. Créez une page pour chaque étiquette. Si toutes les étiquettes doivent être identiques, dupliquez la page terminée (**Mise en page > Dupliquer la page …**) jusqu'à ce que la planche soit pleine.
3. **Fichier > Imprimer …** : chaque page est placée sur l'étiquette suivante de la planche.

> **Attention :** Imprimez d'abord sur du papier ordinaire et posez-le à contre-jour sur une planche d'étiquettes. Si l'imprimante imprime avec un décalage, corrigez **Marge gauche (mm) :** et **Marge supérieure (mm) :** sous **Personnaliser l'étiquette …**.

Pour en savoir plus : [Étiquettes](12-dateien.md#labels), [Imposition](12-dateien.md#dlg-imposition).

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

> **Attention :** Le publipostage sort chaque page sur une feuille distincte. Pour plusieurs badges nominatifs sur une feuille, enregistrez les enregistrements en PDF et imprimez celui-ci avec plusieurs pages par feuille depuis un lecteur PDF, ou créez les badges avec les [étiquettes](12-dateien.md#labels).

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
4. Lisez le message final : il indique les polices dont le fichier est introuvable et les images de faible résolution (moins de 200 dpi). Remplacez ces images ou clarifiez la question avec le destinataire.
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

Pour en savoir plus : [Exporter](12-dateien.md#dlg-export).

## Autres procédures {#workflow-more}

- **Créer une QR-facture :** la façon de créer une facture avec une section paiement QR suisse et de la lier à un tableau est décrite sous [QR-facture suisse](07-effekte.md#dlg-qrbill).
- **CI et projets :** la façon de définir les couleurs, les polices et les logos d'une entreprise comme CI et de les utiliser dans les documents est décrite dans le chapitre [Projets CI](17-ci-projekte.md).
