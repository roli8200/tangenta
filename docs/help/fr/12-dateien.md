# Fichiers, importation, exportation et impression

Ce chapitre décrit les formats de fichier que TANGENTA lit et écrit, et explique comment enregistrer, exporter, produire des PDF, imprimer et imposer des documents pour l'impression.

## Formats de fichier {#formats}

| Format | Ouvrir / importer | Exporter |
|---|---|---|
| VEK (document TANGENTA) | oui | Enregistrer |
| CDR, CMX | oui | CDR (version 16/X6 et 13/X3) |
| PDF | oui | oui |
| AI (Adobe Illustrator) | oui | oui |
| SVG | oui | oui |
| EPS, PS | oui (via Ghostscript) | EPS |
| DXF | oui | oui |
| PNG, JPEG, TIFF, WebP, BMP, GIF | oui | oui |
| PSD, PCX | oui | oui |
| ICO | oui | oui |
| Données RAW d'appareil photo (NEF, CR2, CR3, ARW, DNG, RAF, ORF …) | oui | |
| HTML | | oui |
| TTF (glyphes de police) | | oui |

### Ouvrir et importer {#import}

- **Fichier > Ouvrir …** (`Ctrl+O`) ouvre un fichier comme document distinct. Les fichiers vectoriels (CDR, CMX, PDF, AI, SVG, EPS, PS, DXF) reçoivent un nouveau document à leur format de page ; chaque page du fichier devient une page du document. Les images s'ouvrent dans un nouveau document A4.
- Si TANGENTA est déjà lancé, un double-clic sur un fichier dans l'Explorateur l'ouvre dans le programme en cours et ramène sa fenêtre au premier plan ; aucun second programme ne démarre. Si une boîte de dialogue est ouverte, le fichier s'ouvre dès qu'elle est fermée. Avec `tangenta --new-instance`, vous lancez volontairement un second programme.
- **Fichier > Importer …** (`Ctrl+I`) place un ou plusieurs fichiers dans le document actif. Un fichier vectoriel arrive sous forme de groupe sur la page active. S'il comporte plusieurs pages (par exemple un PDF), la boîte de dialogue **Importer des pages** demande lesquelles : **Toutes les pages**, **Une seule page :** ou **Pages de :** … **à** …. Une seule page arrive sur la page active, plusieurs pages arrivent comme nouvelles pages à la suite ; le contenu existant reste inchangé (voir [Importer des pages](#dlg-import-pages)).

Si un fichier TANGENTA contient plusieurs fois le même numéro d'objet (par exemple à cause d'un script qui génère des fichiers), TANGENTA rend les numéros uniques à l'ouverture. Les références comme le texte sur un tracé, les clones et les connecteurs pointent alors vers l'objet de la même page. Un message indique combien de numéros et de références ont été ajustés ; vérifiez le document et enregistrez-le. Le texte sur un tracé ne suit qu'un tracé situé sur la même page ou sur la page maître.

Les fichiers vectoriels sont lus sous forme de courbes et de texte modifiables. Si des polices utilisées dans le fichier manquent, TANGENTA demande s'il faut les remplacer ou les convertir en courbes (voir [Remplacement des polices à l'ouverture](06-text.md#dlg-font-match)).

| Format | Remarques |
|---|---|
| PDF, AI | TANGENTA lit directement les fichiers PDF et les fichiers AI compatibles PDF ; les anciens fichiers AI via Ghostscript. |
| EPS, PS | sont convertis en PDF via Ghostscript, puis lus |
| SVG | y compris les fichiers d'Inkscape |
| DXF | dessins provenant de programmes de CAO |
| Images | voir [Bitmaps](08-bitmaps.md) |

### Importer des pages {#dlg-import-pages}

Si vous importez avec **Fichier > Importer …** un fichier de plusieurs pages (PDF, AI, CDR …), la boîte de dialogue **Importer des pages** demande : « ‹Fichier› contient n pages. Lesquelles faut-il importer ? »

| Choix | Effet |
|---|---|
| **Toutes les pages** | chaque page du fichier devient une nouvelle page après la page active |
| **Une seule page :** | une page ; elle arrive sous forme de groupe sur la page active |
| **Pages de :** … **à** … | une plage ; plusieurs pages arrivent comme nouvelles pages à la suite |

Si le fichier doit devenir un document à part entière, ouvrez-le avec **Fichier > Ouvrir …** au lieu de l'importer.

### Fichiers CDR et CMX {#cdr}

TANGENTA ouvre directement les fichiers CDR et CMX, sans programme supplémentaire. Il importe les courbes, les remplissages (y compris les remplissages dégradés et les remplissages en maille), les contours, la transparence, les contenus de cadres (sous forme de SuperClip dans TANGENTA), le texte, les calques et toutes les pages.

À l'exportation, choisissez comme type de fichier **CDR – dessin vectoriel (version 16, X6)** ou **CDR – dessin vectoriel (version 13, X3)**. Les courbes, les remplissages, les contours, les calques et les pages sont écrits.

## Placer une page {#dlg-place-page}

Avec **Insertion > Placer une page …** (aussi sous **Édition**), vous posez une page de ce document ou d'un autre document TANGENTA sur la page active comme **objet lié**, à la manière d'un fichier placé dans un programme de mise en page. L'objet montre la page avec tous ses objets sous forme vectorielle et la suit automatiquement : si vous modifiez la page source, l'objet change avec elle.

1. Choisissez **Ce document** ou **Autre fichier :** et, avec **Parcourir …**, un document (.vek).
2. Choisissez la page dans la liste des vignettes. Les pages qui s'afficheraient elles-mêmes (par exemple la page active) sont verrouillées.
3. **Placer** pose la page en taille originale au milieu de la page active.

Vous pouvez déplacer, mettre à l'échelle, faire pivoter et incliner l'objet comme n'importe quel autre ; le contenu est déformé avec lui. Dans le [Gestionnaire d'objets](11-seiten-ebenen.md#docker-objects), il s'appelle par exemple « Page 3 de flyer.vek ».

**Barre de propriétés** (objet sélectionné) :

| Élément | Effet |
|---|---|
| Source | nom du fichier ou « Ce document » ; en rouge si la source manque (l'info-bulle indique le chemin complet) |
| Liste des pages | affiche une autre page de la même source (une étape d'annulation) |
| Rogner à la page | activé : le cadre est la page source ; désactivé : le cadre est le rectangle englobant du contenu |
| Inclure les objets de la page maître | affiche aussi les objets de la page maître de la source (par défaut : activé) |
| **Modifier la source** | ce document : saute à la page source ; autre fichier : l'ouvre dans TANGENTA. Un double-clic sur l'objet a le même effet |
| **Mettre à jour** | recharge le fichier source |
| **Rompre le lien** | remplace l'objet par un groupe de copies modifiables des objets source, au même endroit et à la même taille ; si le contenu dépasse du cadre, un SuperClip le rogne comme avant. Une étape d'annulation |

Le remplissage et le contour de l'objet servent de fond et de bordure à la page placée ; une page nouvellement placée n'en a pas.

**Autres fichiers :** Le chemin est enregistré relativement au document (avec en plus le chemin absolu comme solution de repli) ; si vous déplacez les deux fichiers ensemble, le lien est conservé. TANGENTA surveille le fichier : lorsque vous l'enregistrez (même depuis TANGENTA), TANGENTA recharge la page placée ; si le document n'est pas au premier plan à ce moment-là, au plus tard lorsque vous y revenez. Le document mémorise le dernier état vu de la source. **Si le fichier manque**, l'objet affiche cet état avec un signe d'avertissement orange « Fichier manquant » ; la barre d'état le signale à l'ouverture, et le contrôle en amont sous **Partager en PDF** également. Si la page manque dans la source, une croix rouge apparaît.

**Autoréférence :** Une page ne peut s'afficher elle-même ni directement ni par d'autres pages ou fichiers (A montre B, B montre A). TANGENTA le refuse au placement ; si une telle boucle existe déjà dans un fichier, l'objet reste vide et porte le signe d'avertissement « La page s’affiche elle-même ».

**Langues :** Si la page source a des versions linguistiques (voir [Documents multilingues](11-seiten-ebenen.md#languages)), l'objet affiche la version dans la langue que le document montre ou sort en ce moment ; si elle manque, l'original. Les numéros de page et les variables de texte de la page source affichent les valeurs de leur propre document.

**Sortie :** PDF, SVG, l'impression et les autres exportations sortent la page placée sous forme vectorielle, le texte reste du texte (comme dans le reste du document). **Rassembler pour la sortie** copie aussi les documents liés.

## Enregistrer

- **Fichier > Enregistrer** (`Ctrl+S`) enregistre au format TANGENTA `.vek`.
- **Fichier > Enregistrer sous …** (`Ctrl+Shift+S`) enregistre sous un nouveau nom.

Les fichiers TANGENTA (`.vek`) sont des archives ZIP ; les images insérées y sont stockées sans modification. Sous **Outils > Options > Espace de travail > Enregistrement**, activez **Créer une copie de sauvegarde à l'enregistrement**.

Sous Windows, vous pouvez définir sous **Outils > Options > Global > Filtres > Associer** que les fichiers `.vek` s'ouvrent dans TANGENTA par un double-clic.

## Modèles {#templates}

> **Procédure :** pas à pas dans [Créer et partager un modèle](18-ablaeufe.md#workflow-template).

Un modèle (extension **.vte**) est un document à partir duquel vous créez sans cesse de nouveaux documents : papier à en-tête, calendrier, flyer à la mise en page fixe. Il se comporte comme un modèle Word :

- **Fichier > Enregistrer comme modèle …** enregistre une copie du document comme modèle dans **votre dossier de modèles** (par défaut « TANGENTA-Vorlagen » sous Documents), avec une image d'aperçu de la première page. Un sous-dossier devient une catégorie dans la boîte de dialogue des modèles. Le document ouvert conserve son nom.
- **Fichier > Nouveau à partir d’un modèle …** (aussi sur la page d'accueil) ouvre la [boîte de dialogue des modèles](#dlg-templates). Elle crée à partir du modèle choisi un **nouveau document sans titre** ; le modèle lui-même reste inchangé. Un double-clic sur un fichier .vte dans l'Explorateur crée également un nouveau document.

### La boîte de dialogue des modèles {#dlg-templates}

La boîte de dialogue **Nouveau depuis un modèle** (titre « Choisir un modèle ») :

| Élément | Effet |
|---|---|
| Catégories à gauche | **Tous les modèles**, les catégories (sous-dossiers des dossiers de modèles, p. ex. Flyers, Invitations, Cartes de visite) et **Mes modèles** |
| **Rechercher …** en haut à droite | filtre les modèles selon le texte recherché |
| Vignettes | les modèles avec image d'aperçu ; vos propres modèles sont signalés par « mon modèle ». Un double-clic ouvre le modèle comme nouveau document |
| Ligne en bas | de quels dossiers proviennent les modèles (pour tous les utilisateurs et les vôtres, sous forme de liens) et où régler les dossiers (**Outils > Options … > Global > Modèles**) |
| **Parcourir …** | sélectionne un modèle (.vte) ou un dessin (.vek) dans un autre dossier |
| **Nouveau document** | ouvre le modèle sélectionné comme nouveau document |

S'il n'existe encore aucun modèle, une remarque indique comment en créer avec **Fichier > Enregistrer comme modèle …**.

### Modèles en plusieurs langues

Les modèles fournis existent en allemand, en anglais, en français et en italien ; vous choisissez les langues installées lors de l'installation (voir [Installation](01-erste-schritte.md)). Le dossier de modèles contient pour cela un sous-dossier par langue, nommé d'après le code de la langue (`de`, `en`, `fr`, `it`, de même `es`, `pt`, `zh`), avec les catégories à l'intérieur. La boîte de dialogue des modèles n'affiche que les modèles dans la langue de l'interface ; s'il n'y en a pas, les modèles anglais, sinon les modèles allemands. Les sous-dossiers portant un autre nom sont des catégories ordinaires ; vos propres modèles apparaissent donc toujours.

Un document créé à partir d'un modèle retient la langue de celui-ci : les champs de date écrivent les mois et les jours de la semaine dans cette langue, la césure la suit (dans les documents sans [versions linguistiques](11-seiten-ebenen.md#languages) propres), et la section paiement de la [QR-facture](07-effekte.md#dlg-qrbill) avec le récépissé est rédigée dans cette langue.

### Dossiers de modèles {#template-folders}

TANGENTA lit les modèles dans deux dossiers, tous deux définis sous **Outils > Options … > Global > Modèles** :

| Dossier | Par défaut | Contenu |
|---|---|---|
| **Global** (pour tous les utilisateurs) | `C:\ProgramData\Tangenta\Vorlagen` | les modèles fournis (installés par le programme d'installation) et les modèles d'entreprise du service informatique ; seuls les administrateurs peuvent y écrire |
| **Mes modèles** (local, par utilisateur) | `Documents\TANGENTA-Vorlagen` | vos propres modèles |

Le service informatique peut aussi définir les dossiers via le registre ou les stratégies de groupe, par exemple un lecteur réseau contenant les modèles de l'entreprise :

| Clé | Valeur | Signification |
|---|---|---|
| `HKLM\Software\TANGENTA` | `GlobalTemplateFolder` | dossier global pour tous les utilisateurs (le programme d'installation écrit la valeur par défaut) |
| `HKLM\Software\TANGENTA` | `GlobalTemplateFolderHasPriority` | `1` : ce dossier s'applique toujours, le champ dans les options est verrouillé ; `0` (par défaut) : le choix de l'utilisateur est prioritaire |
| `HKCU\Software\TANGENTA` | `GlobalTemplateFolder` | dossier global choisi par l'utilisateur (TANGENTA l'écrit lorsqu'il est modifié dans les options) |
| `HKCU\Software\TANGENTA` | `LocalTemplateFolder` | le dossier de modèles personnel de l'utilisateur |

Ordre de priorité pour le dossier global : réglage informatique avec priorité, sinon le choix de l'utilisateur (options ou HKCU), sinon le réglage informatique sans priorité, sinon `C:\ProgramData\Tangenta\Vorlagen`. Une mise à jour de TANGENTA ne remplace que les modèles fournis ; les modèles ajoutés sont conservés.

#### Linux et macOS {#template-folders-linux-mac}

| Système | Dossier global (par défaut) | Réglage informatique |
|---|---|---|
| Linux (.deb, .rpm) | `/usr/share/tangenta/vorlagen` (paquet **tangenta-templates**) | fichier `/etc/tangenta/tangenta.ini` |
| Linux (Flatpak) | `/app/share/tangenta/vorlagen` (inclus dans le paquet) | le même fichier `/etc/tangenta/tangenta.ini` de l'ordinateur |
| macOS | `/Library/Application Support/Tangenta/Vorlagen` (partie « Templates » du paquet d'installation) | profil ou fichier `ch.tangenta.Tangenta.plist` |

Sous Linux, les paquets créent seulement le dossier vide `/etc/tangenta` ; **sans** `tangenta.ini`, chaque utilisateur peut choisir le dossier global dans les options. Si le service informatique veut le définir, il crée (en tant que root) ce fichier :

```ini
# /etc/tangenta/tangenta.ini
[Templates]
GlobalTemplateFolder=/srv/company/tangenta-templates
# 1 (default): this folder always applies, the field in the options is locked
# 0: only a suggestion, the user's choice comes first
GlobalTemplateFolderHasPriority=1
```

- Si `GlobalTemplateFolderHasPriority` manque, `1` s'applique : celui qui crée le fichier impose le dossier. `0` ou `false` en fait une simple suggestion.
- Si `GlobalTemplateFolder` est vide ou si le fichier manque, le choix de l'utilisateur ou la valeur par défaut du tableau s'applique.
- Le Flatpak lit le fichier de l'ordinateur en lecture seule (dans le bac à sable sous `/run/host/etc/tangenta/tangenta.ini`). Le dossier doit être visible pour le Flatpak, c'est-à-dire se trouver dans le dossier personnel, sous `/media` ou `/run/media` ; sinon, accordez l'accès avec `flatpak override --filesystem=<folder>:ro ch.tangenta.Tangenta`.
- TANGENTA lit le fichier à l'ouverture des options ou de la boîte de dialogue des modèles ; aucun redémarrage n'est nécessaire.

Sous macOS, les mêmes clés `GlobalTemplateFolder` (texte) et `GlobalTemplateFolderHasPriority` (nombre ou oui/non, 1 par défaut) s'appliquent au niveau supérieur des réglages de `ch.tangenta.Tangenta`. TANGENTA lit d'abord un profil de configuration déployé (`/Library/Managed Preferences/ch.tangenta.Tangenta.plist`, MDM), sinon `/Library/Preferences/ch.tangenta.Tangenta.plist`, créé par exemple avec :

```sh
sudo defaults write /Library/Preferences/ch.tangenta.Tangenta GlobalTemplateFolder "/Volumes/Company/TANGENTA-Templates"
sudo defaults write /Library/Preferences/ch.tangenta.Tangenta GlobalTemplateFolderHasPriority -int 1
```

Sous Linux et macOS, TANGENTA mémorise le choix de l'utilisateur uniquement dans ses propres paramètres (pas de registre).

#### Travailler avec des modèles

- **Enregistrer** demande un nom la première fois (suggestion : le nom du modèle) et écrit un document ordinaire. Le modèle lui-même reste inchangé.
- **Champs de date :** écrivez des champs entre crochets dans le modèle, et TANGENTA y insère la date du jour à l'ouverture : **[YYYY]** année (2027), **[YY]** (27), **[YYYY+1]** année suivante ou **[YYYY-1]** année précédente (par exemple pour les cartes de vœux en décembre), **[MM]** mois (03), **[M]** (3), **[MMM]** nom du mois (mars), **[DD]** jour (06), **[D]** (6), **[DDDD]** jour de la semaine (samedi), **[HH]** heure (09), **[H]** (9), **[mm]** minute, **[ss]** seconde. Les majuscules et les minuscules comptent (**[MM]** mois, **[mm]** minute). Les noms des mois et des jours de la semaine sont dans la langue de la page. Exemple : « Genève, [D] [MMM] [YYYY] ». Dans le modèle lui-même, les champs restent tels quels.
- Pour modifier un modèle, créez un document à partir de celui-ci, adaptez-le et enregistrez-le avec **Enregistrer comme modèle …** sous le même nom.

Sous **Outils > Options … > Espace de travail > Général**, **Au démarrage de TANGENTA : Nouveau document à partir d'un modèle** démarre directement avec le choix d'un modèle.

## Exporter {#dlg-export}

> **Procédure :** pas à pas dans [Exporter pour le web et les réseaux sociaux](18-ablaeufe.md#workflow-web).

**Fichier > Exporter …** (`Ctrl+E`) écrit le document ou la sélection dans un autre format.

1. Dans la boîte de dialogue de fichier, choisissez le **type de fichier** et le nom. Si vous ne saisissez pas d'extension, TANGENTA ajoute celle du type sélectionné. TANGENTA mémorise le dossier et le format.
2. Selon le format, une boîte de dialogue **Exporter – …** avec des paramètres suit.
3. Cliquez sur **Exporter**.

![Boîte de dialogue Exporter – PNG avec résolution, largeur et hauteur](img/dlg-export.png)

**Objets sélectionnés uniquement** n'exporte que la sélection (un rectangle autour des objets sélectionnés). Si quelque chose est sélectionné, la case est déjà cochée. La taille de la zone en mm est indiquée en dessous.

### Formats vectoriels

| Format | Remarques |
|---|---|
| **SVG – Scalable Vector Graphics** | pour les sites web et les autres programmes vectoriels |
| **AI – Adobe Illustrator** | |
| **EPS – Encapsulated PostScript** | Le format ne peut pas représenter la transparence, les ombres, le flou ni les lentilles. Ces zones sont insérées avec ce qui se trouve en dessous sous forme d'image, exactement dans leur forme ; tout ce qui est opaque reste vectoriel. Vous choisissez la résolution pour cela sous **Pixelliser les transparences à :**. |
| **DXF – AutoCAD** | pour la CAO, les lasers et les traceurs ; transparence comme pour EPS |
| **CDR – dessin vectoriel** | version 16 (X6) ou 13 (X3), voir [CDR](#cdr) |
| **TTF – Police TrueType (sélection comme glyphe)** | voir [Exporter comme glyphe de police](#dlg-export-glyph) |

### Exporter comme glyphe de police {#dlg-export-glyph}

Avec le type de fichier **TTF – Police TrueType (sélection comme glyphe)**, les objets sélectionnés deviennent un glyphe d'une police, par exemple un logo ou un symbole que vous pouvez ensuite taper dans n'importe quel programme. Sélectionnez d'abord les objets qui forment le glyphe. Dans la boîte de dialogue **Exporter comme glyphe de police**, indiquez :

| Champ | Effet |
|---|---|
| **Nom de la police :** | nom de la police ; une police TANGENTA existante (le même fichier) est complétée par ce glyphe |
| **Caractère :** | la touche ou le caractère auquel l'objet est attribué |
| **Hauteur de l'objet :** | en unités de police ; un cadratin compte 1000 unités, les capitales mesurent environ 700 |
| **Bord inférieur (ligne de base = 0) :** | à quelle distance au-dessus (positif) ou en dessous (négatif) de la ligne de base l'objet commence |
| **Espacement à gauche et à droite :** | espace libre à côté du glyphe |

### Formats d'image

PNG, JPEG, TIFF, WebP, BMP, GIF, ICO, PSD et PCX :

| Paramètre | Effet |
|---|---|
| **Résolution** | en dpi ; la taille en pixels découle de la zone et de la résolution |
| **Largeur**, **Hauteur** | en pixels ; les modifier change la résolution, les proportions sont conservées |
| **Mode couleur :** | **Couleurs RVB (24 bits)**, **Niveaux de gris (8 bits)** ou **Noir et blanc (1 bit)** |
| **Arrière-plan transparent** | uniquement pour les formats avec transparence (PNG, TIFF, WebP, GIF, ICO, PSD) |
| **Qualité :** | pour JPEG et WebP, 1–100% (90% par défaut) |

### HTML

**HTML – toutes les pages** comme type de fichier, ou **Fichier > Publier sur le Web : HTML …**, écrit toutes les pages du document sous forme de page web.

## PDF {#dlg-pdf}

> **Procédure :** pas à pas dans [PDF prêt à imprimer pour l'imprimerie](18-ablaeufe.md#workflow-print-pdf).

Vous pouvez créer un PDF de deux façons :

- **Fichier > Partager en PDF …** : dans la boîte de dialogue d'enregistrement, choisissez un préréglage sous **Prédéf. PDF :** ; **Paramètres …** ouvre tous les paramètres.
- **Fichier > Exporter …** avec le type de fichier PDF ouvre directement la boîte de dialogue **Paramètres PDF**. Si quelque chose est sélectionné, la plage d'exportation est réglée sur **Sélection**.

Les préréglages intégrés sont **Prépresse**, **Web**, **Diffusion de documents**, **Édition**, **PDF/X-1a**, **PDF/X-3**, **Archivage (CMJN)** et **Archivage (RVB)**. Avec **+**, vous enregistrez les paramètres actuels comme préréglage personnalisé, et avec **−**, vous supprimez un préréglage personnalisé. TANGENTA mémorise le dernier préréglage utilisé.

![Paramètres PDF, onglet Général](img/dlg-pdf.png)

| Onglet | Paramètres principaux |
|---|---|
| **Général** | **Plage d'exportation** (**Document actif**, **Sélection**, **Page active**, **Pages :** par exemple `1-3, 5`), **Format de page** (**Tel que défini dans TANGENTA** ou **Déterminée par les objets sélectionnés**), **Prédéf. PDF :**, **Compatibilité :** (Acrobat 4.0 à 9.0, PDF/X-1a, PDF/X-3, PDF/A-1b, PDF/A-2b) |
| **Couleur** | **Sortie des couleurs en :** **Natif** (comme dans le document, RVB), **RVB**, **CMJN** ou **Niveaux de gris** ; **Incorporer le profil de couleur : sRGB IEC61966-2.1** ; **Conserver la surimpression du document** |
| **Document** | **Auteur :**, **Mots-clés :**, **Sujet :**, **Optimiser pour un affichage web rapide**, **Inclure les hyperliens** ([liens](04-objekte.md#links) cliquables ; désactivé en PDF/X), **Générer des signets** (un par page avec son nom), **Générer des vignettes**, **Au démarrage, afficher :**, **Codage** ASCII 85 ou binaire, **Accessibilité** : **Signaler les images sans texte de remplacement** (contrôle en amont) |
| **Objets** | **Compression des bitmaps** (aucune, ZIP, JPEG avec qualité JPEG), **Sous-échantillonnage des bitmaps** pour la couleur, les niveaux de gris et le monochrome, **Compresser le texte et les dessins au trait**, **Exporter tout le texte en courbes**, **Incorporer les polices dans le document**, **Incorporer les polices Base 14**, **Sous-ensembles de polices**, **Rendre les remplissages complexes en bitmaps** (pour les anciennes flasheuses) |
| **Prépresse** | **Limite de fond perdu :** en mm, **Repères d'impression** : **Traits de coupe**, **Repères de montage**, **Informations sur le fichier**, **Échelles densitométriques**. Avec un fond perdu ou des repères, la page PDF devient plus grande ; le format fini (TrimBox) et le fond perdu (BleedBox) sont enregistrés dans le PDF. |
| **Sécurité** | **Mot de passe d'ouverture du document**, **Mot de passe des autorisations**, **Impression autorisée :**, **Modifications autorisées :**, **Autoriser la copie de texte, d'images et d'autres contenus** |
| **Aucun problème** / **Problème(s)** | Contrôle en amont : liste les problèmes possibles avec une explication. **Ne plus vérifier** le désactive. S'il signale des erreurs, TANGENTA demande confirmation avant d'écrire le fichier. Pour les bitmaps de moins de 150 dpi (CMJN et PDF/X), il indique la résolution la plus basse et propose comme solution [Augmenter la résolution avec l’IA](08-bitmaps.md#dlg-ai-upscale). |

Certains paramètres nécessitent Ghostscript : la sortie CMJN et en niveaux de gris, PDF/X, PDF/A-2b, la protection par mot de passe, l'auteur et les mots-clés, les signets, les vignettes et l'affichage web rapide. Si Ghostscript manque, TANGENTA écrit quand même le PDF et signale ce qui manque. Le contrôle en amont vous en avertit à l'avance.

## Imprimer {#dlg-print}

> **Procédure :** pas à pas dans [Imprimer sur votre propre imprimante](18-ablaeufe.md#workflow-print).

**Fichier > Imprimer …** (`Ctrl+P`) ouvre la boîte de dialogue d'impression. À gauche, quatre onglets définissent ce qui est imprimé et comment ; à droite, un **aperçu** montre la feuille : le papier au bon format et dans la bonne orientation, avec la page dessus et la marge non imprimable de l'imprimante hachurée. La ligne dessous indique le papier, l'orientation, l'échelle et la feuille, par exemple « A4 paysage · 100 % · Feuille 1 sur 8 ». Avec ◀ et ▶, vous feuilletez les feuilles. Si la page est réduite ou coupée, le cadre et la ligne deviennent rouges. L'aperçu suit chaque modification.

**Le papier suit la page.** Avec **Page : Adapter l'orientation** (par défaut), le papier pivote d'une feuille à l'autre : les pages en paysage vont sur du papier en paysage, les pages en portrait sur du papier en portrait, même si elles alternent dans le même travail. Si un pilote d'imprimante n'accepte pas le changement en cours de travail, TANGENTA fait pivoter le contenu de 90° au lieu de le réduire. Il en va de même pour l'aperçu avant impression et le publipostage.

### Général

| Zone | Réglage |
|---|---|
| **Destination** | **Imprimante :** (l'imprimante par défaut est présélectionnée, la dernière utilisée est mémorisée) avec **Réglages de l'imprimante …** (ouvre la boîte de dialogue du système avec les réglages du pilote ; ce qu'elle renvoie s'applique). **Page :** **Adapter l'orientation** (l'orientation effective figure entre parenthèses), **Portrait** ou **Paysage**. S'y ajoutent **État**, **Position** et **Commentaire** de l'imprimante. **Imprimer dans un fichier (PDF)** demande un nom de fichier à l'impression. |
| **Plage d'impression** | **Toutes les pages**, **Page actuelle**, **Sélection** (seulement les objets sélectionnés) ou **Pages :** avec une saisie comme `1-3, 5`. S'y ajoutent **Paires et impaires**, **Impaires seulement** ou **Paires seulement** (pour Toutes les pages et Pages, par exemple pour l'impression recto verso à la main). Une saisie non valide devient rouge. |
| **Copies** | **Nombre de copies :** et **Assembler** (1-2-3, 1-2-3 au lieu de 1-1, 2-2, 3-3) ; le croquis montre les piles. |
| **Imprimer comme image** | Envoie chaque page à l'imprimante comme image, avec la résolution choisie (**ppp**) ; cela aide avec les imprimantes qui rendent mal les lignes, les dégradés ou les polices. |

Sous les onglets, vous réglez le **Style d'impression** : des réglages enregistrés pour le papier, l'orientation, la taille, le recto verso et la couleur. **Standard TANGENTA** est la valeur par défaut. Si vos réglages diffèrent de tous les styles, **Modifié (non enregistré)** s'affiche ; **Enregistrer sous …** crée un style personnel, **Supprimer** le retire. Les styles valent pour tous les documents.

### Couleur

**Couleur**, **Niveaux de gris** ou **Noir et blanc**. TANGENTA convertit lui-même les niveaux de gris et le noir et blanc (la page est pour cela imprimée comme image, l'aperçu l'affiche déjà ainsi ; vous réglez la résolution sous **Imprimer comme image** dans l'onglet Général).

### Mise en page

| Zone | Réglage |
|---|---|
| **Papier et taille** | **Papier :** **Comme le document** ou l'un des formats que l'imprimante connaît. Si l'imprimante n'a pas le papier de la page, une remarque figure dans l'onglet Problèmes et la page va sur le papier par défaut. **Taille :** **Taille réelle (100 %)** (par défaut), **Ajuster au papier** ou **Taille personnalisée** en pourcentage. La page est centrée sur le papier. |
| **Recto verso** | **Désactivé**, **Bord long** ou **Bord court**, seulement si l'imprimante en est capable. |
| **Imposition** | Montre comment les pages arrivent sur la feuille : la disposition (**Pleine page**, **Livre**, **Livret** …) ou la planche d'étiquettes, le format de feuille et le nombre de feuilles. **Imposition …** ouvre l'[imposition](#dlg-imposition) ; vous y réglez aussi les traits de coupe, le fond perdu et les repères de pliage. |

### Problèmes

L'onglet s'appelle **Aucun problème** ou **n problèmes**, avec un signe d'avertissement. Il vérifie la plage d'impression choisie comme le [contrôle avant l'impression](21-einfach.md#simple-print-check) (texte au bord, petite police, faible contraste, images à faible résolution, champs oubliés, CI) et, en plus, les réglages : page et papier d'orientation différente avec une orientation fixe, page plus grande que le papier à 100 % (elle serait coupée) et réduction. Un clic sur un constat affiche l'endroit dans le document.

### Boutons

**Aperçu avant impression** ouvre le grand aperçu avec les mêmes réglages, le bouton **»** à côté affiche ou masque l'aperçu à droite (TANGENTA s'en souvient), **Imprimer** imprime, **Annuler** ferme, **Appliquer** mémorise les réglages sans imprimer, **Aide** (`F1`) ouvre cette section. TANGENTA mémorise dans le document la plage, les copies, l'orientation et la taille (**Document** sous **Outils > Options**), et pour tous les documents la dernière imprimante utilisée.

Sous **Outils > Options > Global > Impression**, vous définissez si seule la page active est imprimée par défaut, quel style d'impression s'applique et comment le papier s'oriente par défaut (**Orientation du papier à l'impression**, valable pour le publipostage et l'impression sans boîte de dialogue). Sous **Compatibilité des pilotes**, **L'imprimante peut adapter les formats de page du document** détermine si le papier prend le format de la feuille ; sans cette option, le papier de l'imprimante reste, la feuille est centrée dessus et réduite si nécessaire. Le texte est toujours imprimé sous forme de courbes.

Les étiquettes et les dispositions comme « Livre » des options du document sont réparties sur les feuilles à l'impression (pour les étiquettes avec position de départ, remplissage et bords, voir [Étiquettes](#label-printing)).

### Aperçu avant impression {#dlg-print-preview}

**Fichier > Aperçu avant impression …** affiche les pages telles qu'elles seront imprimées (toutes les pages, ou seulement la page active si **Imprimer par défaut uniquement la page actuelle** est activé sous **Outils > Options … > Global > Impression**). La barre en haut est l'aperçu avant impression du système : ajuster à la page ou à la largeur, zoom, portrait et paysage, navigation entre les pages, mise en page et impression. Les étiquettes et les dispositions comme « Livre » apparaissent sur leurs feuilles comme à l'impression.

Pour l'impression et l'exportation, les objets 3D sont calculés dans la résolution de la sortie et découpés nettement selon leur contour en tracé vectoriel ; voir [La 3D à l'impression et à l'exportation](07-effekte.md#print-3d).

## Configurer la planche d'étiquettes {#dlg-label-stock}

La boîte de dialogue pour les étiquettes personnelles et les dimensions de planche : voir [Étiquettes](#labels).

## Étiquettes {#labels}

> **Procédure :** pas à pas dans [Cartes de visite et étiquettes sur une feuille](18-ablaeufe.md#workflow-step-repeat).

Pour les planches d'étiquettes (étiquettes d'adresse, badges nominatifs, autocollants, étiquettes de CD), choisissez **Étiquettes** sous **Outils > Options … > Document > Étiquette** et sélectionnez la planche dans l'arborescence **Types d'étiquettes**. Le catalogue comprend environ 1500 planches de plus de 30 fabricants (Avery, Avery Zweckform, Herma, Endisch, Rayfilm, Online Labels, Dymo, Brother et d'autres), avec des étiquettes rectangulaires, rondes et ovales et des disques CD/DVD en A4, Letter et d'autres formats de planche. Les données des modèles proviennent de la base de modèles gLabels (licence MIT).

- **Champ de recherche** au-dessus de l'arborescence : saisissez le fabricant, la référence ou la taille, par exemple « L7160 », « Zweckform », « 70 x 37 », « rond » ou « CD ». Tous les mots doivent correspondre. L'arborescence n'affiche que les résultats ; sous **Étiquettes personnalisées** figurent vos planches enregistrées.
- Chaque entrée s'appelle « Référence – largeur × hauteur mm, n par planche ». À droite, l'aperçu montre la planche avec toutes les étiquettes dans leur forme (coins arrondis, cercles, trou de CD) ; dessous figure une ligne comme « 63,5 × 38,1 mm · 3 × 7 = 21 par planche · A4 ».
- Avec **OK**, chaque page du document prend la taille d'une étiquette. Créez une page par étiquette.
- **Personnaliser l'étiquette …** vous permet de saisir les dimensions vous-même, voir ci-dessous.
- **Papier normal** revient en arrière : chaque page est de nouveau imprimée comme une feuille entière ; l'arborescence et les boutons sont alors grisés.
- Pour les étiquettes rondes, ovales et arrondies, la zone de dessin montre la forme sous forme de ligne de repère en pointillés (seulement avec **Afficher la marge de page**). Ce qui se trouve à l'extérieur est assombri et omis à l'impression.

### À l'impression {#label-printing}

Sous **À l'impression** sur la page **Étiquette**, vous réglez comment les pages arrivent sur la planche :

| Réglage | Effet |
|---|---|
| **Commencer à l'étiquette n° :** | pour les planches entamées : la première étiquette imprimée ; les emplacements précédents restent vides. L'aperçu les montre en gris. |
| **Chaque page :** **occupe une étiquette** | chaque page va sur la prochaine étiquette libre ; lorsque la planche est pleine, une nouvelle commence |
| **Chaque page :** **remplit toute la planche** | la même étiquette sur tous les emplacements ; chaque page donne une planche distincte (la première à partir de la position de départ) |
| **Chaque page :** **est imprimée plusieurs fois** | chaque page est placée n fois de suite sur la planche |
| **Imprimer aussi les bords des étiquettes** | dessine les bords de toutes les étiquettes ; pour un essai sur du papier ordinaire |

**Fichier > Imprimer …** et l'aperçu avant impression répartissent ainsi les pages sur les planches. Cela vaut aussi pour l'**exportation** en PDF (**Fichier > Exporter …**, format PDF) : sous **Étiquettes**, choisissez **Planches d'étiquettes (pour l'impression)** (par défaut, une page PDF par planche) ou **Étiquettes individuelles** (une page PDF par étiquette). Dans un document d’étiquettes, **Fichier > Partager en PDF …** écrit aussi les planches, une page PDF par planche.

Dans « Simple », cela se fait avec l'onglet **Étiquettes** de la barre latérale : **Importer …** (l'importation adapte l'étiquette aux colonnes de la liste), les colonnes figurent comme {champs} dans l'étiquette, et chaque étiquette peut être modifiée séparément (voir [Étiquettes](21-einfach.md#simple-labels)) ; l'affectation est ensuite un publipostage ordinaire avec les noms de colonne comme {champs}.

### Les étiquettes dans les menus et le menu fixe {#labels-dock}

L'assistant **Pour quoi avez-vous besoin d'étiquettes ?** (usage, puis planche) se lance dans les deux perspectives avec **Fichier > Nouvelles étiquettes …** (sous **Nouveau à partir d'un modèle …**), même sans document ouvert, et avec la tuile **Étiquettes** de la page d'accueil. Le menu **Outils > Étiquettes** contient :

- **Nouvelles étiquettes …** : comme dans le menu Fichier.
- **Importer la liste …** : récupère la liste d'adresses (CSV, Excel, Calc). Avant la reprise, vous vérifiez dans la boîte de dialogue [Importer la liste](21-einfach.md#simple-labels-import) les en-têtes de colonnes et les noms des champs.
- **Nouvelle étiquette** (`Ctrl+Entrée`) : crée une étiquette de plus.
- **Changer de planche d'étiquettes …** : choisir une autre planche ; la taille de tous les modèles de la planche change en même temps.
- **Menu fixe Étiquettes** : affiche ou masque le menu fixe.
- **Essai d'impression** et **Imprimer les étiquettes …**.

Ce qu'un document d'étiquettes requiert est grisé sans un tel document ; la barre d'état en indique la raison.

Dans toutes les perspectives sauf « Simple » (aussi Illustrator et InDesign), le menu fixe **Étiquettes** s'ouvre à droite dès qu'un document d'étiquettes devient actif (aussi après l'ouverture d'un fichier) ; pour les autres documents, il est masqué. Dans « Simple », les mêmes sections figurent dans l'onglet **Étiquettes** de la barre latérale (voir [Étiquettes](21-einfach.md#simple-labels)). Il suit le déroulement du travail de haut en bas : **choisir la planche, récupérer la liste, concevoir l'étiquette, imprimer**. Quatre sections numérotées se suivent ; leur en-tête (flèche, numéro, titre, à droite un résumé discret) déplie et replie la section, TANGENTA s'en souvient, et tout le menu fixe défile si la place manque. Les commandes figurent comme symboles plats dans une barre d'outils chacune (le nom figure dans l'info-bulle), les choix comme lignes avec le libellé à gauche ; des boutons encadrés n'existent que pour **Essai d'impression** et **Imprimer …**. Chaque commande n'apparaît qu'une fois :

1. **Planche :** le nom de la planche (« Avery 7160 ») et, à droite, le lien **Changer de planche …** ; la taille et le nombre par planche (« 64 × 38,1 mm · 21 par planche ») figurent dans l'en-tête.
2. **Liste :** une barre d'outils avec les symboles **Importer …** (avec texte et en bleu si la liste est vide), **Nouvelle étiquette**, **Supprimer la ligne** et **Colonnes** (menu, qui contient aussi **Générer des numéros …**), avec à droite la navigation **‹ 4 sur 7 ›**. Dessous, le tableau ; la ligne choisie est l'étiquette actuelle dans la zone de dessin. Combien de fois une étiquette est imprimée figure dans la colonne **Quantité** du tableau. **Nouvelle étiquette** (aussi `Ctrl+Entrée`) crée une nouvelle étiquette après celle choisie ; les champs de la liste (adresses) restent vides, les textes fixes du modèle sont repris.
3. **Conception :** en haut **Insérer un champ** (menu) et **Comme les autres** ; dessous les lignes **Affichage** (**Données** ou **Champs** : les valeurs de la liste ou les champs sous la forme {Nom} ; vous saisissez de nouveaux {champs} dans les deux vues), **S'applique à** (**Toutes** ou **Celle-ci seulement**) et **Modèle** (choix). S'il y a quelque chose à signaler (« L'étiquette 4 conserve sa propre couleur · **Modifier là aussi** »), la ligne de remarque figure dessous.
4. **Imprimer :** en haut une barre d'outils avec **Emplacements utilisés** et le bouton crayon à côté, à droite « Planche 1 sur 2 » avec **‹ ›** pour feuilleter (aussi avec la molette de la souris sur le papier) ; dessous toute la planche en aperçu (un clic sur une étiquette y mène), en bas à droite **Essai d'impression** et **Imprimer …** (en bleu). Le crayon (ou un clic sur **Emplacements utilisés**) active le marquage : le bouton reste enfoncé en bleu, une fine barre d'information bleue montre le mode d'emploi et **Terminé**, la zone autour de la planche a un bord bleu, et **Essai d'impression** et **Imprimer …** attendent que vous cliquiez sur **Terminé**. Si des emplacements sont déjà marqués, on lit par exemple « Emplacements utilisés : 9 ».

Dans la zone de dessin, vous modifiez l'étiquette actuelle avec tous les outils ; `Pg préc` et `Pg suiv` feuillettent. Ce que font **Affichage** et **S'applique à** est décrit sous [Section 3 « Conception »](21-einfach.md#simple-labels-strip). Si vous fermez le menu fixe, il reste fermé pour ce document ; **Outils > Étiquettes > Menu fixe Étiquettes** ou **Fenêtre > Menu fixe** le ramènent. Comme tout menu fixe, il peut être déplacé et détaché, et reste utilisable comme fenêtre flottante.

Le [publipostage](#dlg-print-merge) place chaque enregistrement sur l'étiquette suivante : enregistrements fois pages du document donnent les étiquettes, avec position de départ et bords comme ci-dessus. **Remplit toute la planche** et **plusieurs fois** ne s'appliquent pas alors.

### Personnaliser l'étiquette {#dlg-label-custom}

Si votre planche ne figure pas dans le catalogue ou si l'imprimante imprime de façon décalée, saisissez vous-même les dimensions sous **Outils > Options … > Document > Étiquette** avec **Personnaliser l'étiquette …** (prérempli avec la planche choisie). L'aperçu de la boîte de dialogue suit chaque saisie.

| Champ | Effet |
|---|---|
| **Planche :** | A4, Letter, Legal, A5, A6, A3 ou **Taille personnalisée …** avec **Largeur de la planche** et **Hauteur de la planche** |
| **Forme :** | **Rectangle** (avec **Rayon des coins**), **Rond** (un **Diamètre**), **Ovale** ou **CD/DVD** (diamètre et **Diamètre du trou**) |
| **Largeur de l'étiquette**, **Hauteur de l'étiquette** | taille d'une étiquette ; chaque page prend cette taille |
| **Colonnes**, **Lignes** | nombre d'étiquettes côte à côte et l'une sous l'autre sur une planche |
| **Marge gauche**, **Marge droite**, **Marge supérieure**, **Marge inférieure** | distance de la grille par rapport aux bords de la feuille ; vous compensez ainsi une imprimante qui imprime de façon décalée |
| **Espacement horizontal**, **Espacement vertical** | espace entre les étiquettes |

Trois modes vont ensemble : sans coche, vous saisissez **Marge gauche**, **Marge supérieure** et les espacements ; TANGENTA calcule les marges droite et inférieure. **Marges automatiques (grille centrée)** calcule toutes les marges à partir des espacements. **Espacement automatique** calcule les espacements à partir des marges ; avec **Marges égales**, la marge droite est la même que la gauche et l'inférieure la même que la supérieure.

Si les étiquettes ne tiennent pas sur la planche, une remarque rouge figure dans la boîte de dialogue et **OK** est bloqué.

**Enregistrer comme étiquette personnalisée …** range la planche sous un nom ; elle figure ensuite pour tous les documents sous **Étiquettes personnalisées**. **Supprimer** retire à nouveau une planche enregistrée.

Si le même motif doit figurer plusieurs fois sur du papier normal ou du carton sans créer une page pour chaque exemplaire, utilisez lors de l'[imposition](#dlg-imposition) la disposition **Répéter la pose (p. ex. cartes de visite)**.

## Publipostage {#dlg-print-merge}

> **Procédure :** pas à pas dans [Publipostage](18-ablaeufe.md#workflow-print-merge).

Le publipostage imprime un document plusieurs fois avec des données variables, par exemple des badges nominatifs, des invitations ou des bons.

1. Écrivez des champs dans vos textes, par exemple « Chère {Prénom} {Nom} ». Les noms de champ sont placés entre accolades { }. Les champs entre guillemets « » des anciens documents fonctionnent toujours.
2. Créez un tableau de données sous forme de fichier CSV, par exemple dans un tableur. La première ligne contient les noms de champ (Prénom, Nom …), chaque ligne suivante un enregistrement. TANGENTA reconnaît lui-même le séparateur (point-virgule, virgule, tabulation).
3. Choisissez **Fichier > Publipostage …** et **Ouvrir le tableau de données …**.
4. Avec **Aperçu de l’enregistrement :** ou un clic dans le tableau, la zone de dessin montre à quoi ressemble un enregistrement. **Afficher les champs** affiche de nouveau les champs.
5. Si nécessaire, limitez la sortie sous **Enregistrements :**, par exemple « 1-3, 7 ». Vide signifie tous.
6. **Enregistrer en PDF …** écrit tous les enregistrements dans un seul PDF (chaque enregistrement avec toutes les pages), **Imprimer …** les envoie à l'imprimante.

Si une [planche d'étiquettes](#labels) est choisie sous **Document > Étiquette**, chaque enregistrement va sur l'étiquette suivante ; les planches sont remplies, avec la position de départ **Commencer à l'étiquette n°** pour les planches entamées.

La boîte de dialogue indique quels champs le document contient et lesquels n'ont pas de colonne dans le tableau. Les champs sans colonne restent inchangés.

## Rassembler pour la sortie {#collect-output}

> **Procédure :** pas à pas dans [Rassembler les fichiers pour la transmission](18-ablaeufe.md#workflow-collect).

**Fichier > Rassembler pour la sortie …** place tout ce dont une imprimerie ou un autre ordinateur a besoin dans un nouveau dossier « ‹Nom› – Sortie » du dossier cible choisi :

- une copie du document (.vek) et un PDF de toutes les pages,
- dans le dossier « Polices », les fichiers de toutes les polices utilisées dans le document,
- dans le dossier « Images », les images sous leur forme d'origine,
- dans le dossier « Documents liés », les documents dont proviennent les [pages placées](#dlg-place-page) ; la copie du document pointe vers ces fichiers,
- le rapport « Infos-sortie.txt » avec les formats de page, les polices, les images et leur résolution effective.

Les polices sans fichier de police et les images de moins de 200 dpi sont signalées à la fin et dans le rapport. Pour les images trop petites, le message propose comme solution **Bitmaps > Augmenter la résolution avec l’IA …** (voir [Augmenter la résolution avec l’IA](08-bitmaps.md#dlg-ai-upscale)).

> **Attention :** Vérifiez la licence d'une police avant de transmettre des fichiers de police.

## Imposition {#dlg-imposition}

> **Procédures :** pas à pas dans [Quelle disposition pour quel usage](18-ablaeufe.md#workflow-imposition), [Brochure en piqûre à cheval](18-ablaeufe.md#workflow-booklet), [Cahier de 8 pages](18-ablaeufe.md#workflow-signature) et [Cartes de visite et étiquettes sur une feuille](18-ablaeufe.md#workflow-step-repeat).

**Fichier > Imposition …** dispose les pages sur des feuilles plus grandes pour l'impression, par exemple pour une brochure ou pour plusieurs cartes de visite sur une feuille. À droite, vous voyez un aperçu de chaque feuille, recto et verso.

<!-- Image: Imposition with a booklet on landscape A4 and crop marks -->

| Paramètre | Signification |
|---|---|
| **Disposition :** | **Préparer pour l’impression (format fini + fond perdu)**, **Brochure – piqûre à cheval (2 pages par face de feuille)**, **Cahier de 8 pages – pli croisé (4 pages par face de feuille)**, **Poses multiples (pages dans l'ordre)**, **Répéter la pose (p. ex. cartes de visite)**, **Pages individuelles (avec fond perdu et repères)** |
| **Papier :** | A4, A3, SRA3, A5, SRA4, A2, Letter, Tabloid ou **Personnalisé** avec votre propre largeur et hauteur |
| **Pages :** | quelles pages du document (de … **à** …) |
| **Retournement recto verso :** | **sur le bord court** ou **sur le bord long**, selon la façon dont l'imprimante retourne la feuille en impression recto verso (brochure et cahier uniquement). Pour une brochure sur A4 paysage : bord court. |
| **Cahiers :** | **encartées (piqûre à cheval)** ou **assemblées (dos carré collé)** (cahier de 8 pages uniquement) |
| **Colonnes / lignes :** | nombre d'exemplaires par feuille ; **auto** en place le plus possible (poses multiples, répéter la pose) |
| **Espacement :** | entre les exemplaires ; pour les cahiers, la rogne de tête |
| **Fond perdu :** | marge imprimée au-delà du format fini |
| **Compléter le fond perdu manquant (refléter le bord de page)** | Là où rien ne dépasse le bord de la page, le bord extérieur de la page est reflété dans le fond perdu. Ainsi, aucun bord blanc ne subsiste après la coupe, même si les images et les surfaces s'arrêtent exactement au bord de la page. Ce qui dépasse réellement le bord est prioritaire. |
| **Chasse :** | Les pages des feuilles intérieures se décalent vers le dos pour ne pas se déplacer vers l'extérieur après le pliage (brochure et cahier uniquement). |
| **Repères :** | **Traits de coupe**, **Repères de pliage**, **Informations sur le fichier** |

Sous l'aperçu, TANGENTA décrit le résultat et, pour les brochures et les cahiers, comment assembler, plier et agrafer les feuilles après l'impression.

**Imprimer …** imprime les feuilles imposées ; **Enregistrer en PDF …** les écrit dans un fichier PDF. Comme pour **Partager en PDF**, la fenêtre d'enregistrement propose un **Prédéf. PDF :** ; **Paramètres …** ouvre les paramètres PDF, par exemple pour le CMJN, le PDF/X ou **Exporter tout le texte en courbes** (onglet **Objets**). L'imposition fixe la plage d'exportation, le fond perdu et les repères ; c'est pourquoi **Plage d'exportation**, **Format de page** et l'onglet **Prépresse** n'y figurent pas.

### Préparer pour l'impression {#print-ready}

> **Procédure :** pas à pas dans [PDF prêt à imprimer pour l'imprimerie](18-ablaeufe.md#workflow-print-pdf).

Les imprimeries veulent généralement les données sous forme de PDF au **format fini plus fond perdu** : pour un calendrier A3 avec 2 mm de fond perdu, chaque page PDF mesure 301 x 424 mm (297 + 2 x 2 mm, 420 + 2 x 2 mm). Après l'impression, elle est coupée au format fini.

1. Ouvrez **Fichier > Imposition …** et choisissez **Préparer pour l’impression (format fini + fond perdu)** sous **Disposition**.
2. Réglez le **Fond perdu**, par exemple **2 mm** (TANGENTA propose 2 mm). TANGENTA désactive les traits de coupe et les informations sur le fichier, car les imprimeries n'en veulent généralement pas.
3. **Taille :** **Taille d’origine** si le document a déjà le format fini ; sinon, par exemple, **En A3** pour agrandir des pages A4 en A3.
4. Laissez **Compléter le fond perdu manquant (refléter le bord de page)** activé si des photos ou des surfaces s'arrêtent exactement au bord de la page.
5. **Enregistrer en PDF …** : le nom proposé est « … – pret-a-imprimer.pdf ».

Le PDF contient le format fini (TrimBox) et le fond perdu (BleedBox) pour chaque page, afin que l'imprimerie coupe correctement. Le format du papier n'a pas d'importance ici : chaque page devient sa propre feuille PDF.

> **Astuce :** Dans la perspective « Simple », **Fichier > Télécharger … > PDF pour l’imprimerie** fait la même chose en une seule étape : fond perdu repris de la barre contextuelle (sinon 3 mm), fond perdu manquant complété par réflexion, préréglage Prépresse. Voir [Télécharger](21-einfach.md#simple-download).
