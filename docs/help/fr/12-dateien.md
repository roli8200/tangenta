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

### Ouvrir et importer

- **Fichier > Ouvrir …** (`Ctrl+O`) ouvre un fichier comme document distinct. Les fichiers vectoriels (CDR, CMX, PDF, AI, SVG, EPS, PS, DXF) reçoivent un nouveau document à leur format de page ; chaque page du fichier devient une page du document. Les images s'ouvrent dans un nouveau document A4.
- **Fichier > Importer …** (`Ctrl+I`) place un ou plusieurs fichiers dans le document actif. Un fichier vectoriel arrive sous forme de groupe sur la page active.

Si un fichier TANGENTA contient plusieurs fois le même numéro d'objet (par exemple à cause d'un script qui génère des fichiers), TANGENTA rend les numéros uniques à l'ouverture. Les références comme le texte sur un tracé, les clones et les connecteurs pointent alors vers l'objet de la même page. Un message indique combien de numéros et de références ont été ajustés ; vérifiez le document et enregistrez-le. Le texte sur un tracé ne suit qu'un tracé situé sur la même page ou sur la page maître.

Les fichiers vectoriels sont lus sous forme de courbes et de texte modifiables. Si des polices utilisées dans le fichier manquent, TANGENTA demande s'il faut les remplacer ou les convertir en courbes (voir [Remplacement des polices à l'ouverture](06-text.md#dlg-font-match)).

| Format | Remarques |
|---|---|
| PDF, AI | TANGENTA lit directement les fichiers PDF et les fichiers AI compatibles PDF ; les anciens fichiers AI via Ghostscript. |
| EPS, PS | sont convertis en PDF via Ghostscript, puis lus |
| SVG | y compris les fichiers d'Inkscape |
| DXF | dessins provenant de programmes de CAO |
| Images | voir [Bitmaps](08-bitmaps.md) |

### Fichiers CorelDRAW (CDR, CMX) {#cdr}

TANGENTA ouvre directement les fichiers CDR et CMX, sans programme supplémentaire. Il importe les courbes, les remplissages (y compris les remplissages dégradés et les remplissages en maille), les contours, la transparence, les contenus PowerClip (sous forme de SuperClip dans TANGENTA), le texte, les calques et toutes les pages.

À l'exportation, choisissez comme type de fichier **CDR – dessin vectoriel (version 16, X6)** ou **CDR – dessin vectoriel (version 13, X3)**. Les courbes, les remplissages, les contours, les calques et les pages sont écrits.

## Enregistrer

- **Fichier > Enregistrer** (`Ctrl+S`) enregistre au format TANGENTA `.vek`.
- **Fichier > Enregistrer sous …** (`Ctrl+Shift+S`) enregistre sous un nouveau nom.

Les fichiers TANGENTA (`.vek`) sont des archives ZIP ; les images insérées y sont stockées sans modification. Sous **Outils > Options > Espace de travail > Enregistrement**, activez **Créer une copie de sauvegarde à l'enregistrement**.

Sous Windows, vous pouvez définir sous **Outils > Options > Global > Filtres > Associer** que les fichiers `.vek` s'ouvrent dans TANGENTA par un double-clic.

## Modèles {#templates}

Un modèle (extension **.vte**) est un document à partir duquel vous créez sans cesse de nouveaux documents : papier à en-tête, calendrier, flyer à la mise en page fixe. Il se comporte comme un modèle Word :

- **Fichier > Enregistrer comme modèle …** enregistre une copie du document comme modèle dans **votre dossier de modèles** (par défaut « TANGENTA-Vorlagen » sous Documents), avec une image d'aperçu de la première page. Un sous-dossier devient une catégorie dans la boîte de dialogue des modèles. Le document ouvert conserve son nom.
- **Fichier > Nouveau à partir d’un modèle …** (aussi sur la page d'accueil) ouvre la **boîte de dialogue des modèles** : à gauche les catégories (Flyers, Invitations, Cartes de visite …, plus « Tous les modèles » et « Mes modèles »), à droite les modèles sous forme de vignettes avec image d'aperçu, en haut un champ de recherche. Un double-clic ou **Nouveau document** ouvre un **nouveau document sans titre** avec le contenu du modèle ; le modèle lui-même reste inchangé. **Parcourir …** sélectionne un modèle ou un dessin dans un autre dossier. Un double-clic sur un fichier .vte dans l'Explorateur crée également un nouveau document.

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
| **TTF – Police TrueType (sélection comme glyphe)** | Les objets sélectionnés deviennent un glyphe d'une police. Vous indiquez **Nom de la police :**, **Caractère :**, **Hauteur de l'objet :**, **Bord inférieur (ligne de base = 0) :** et **Espacement à gauche et à droite :** en unités de police (un cadratin = 1000 unités). Une police TANGENTA existante est complétée. |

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

Vous pouvez créer un PDF de deux façons :

- **Fichier > Partager en PDF …** : dans la boîte de dialogue d'enregistrement, choisissez un préréglage sous **Prédéf. PDF :** ; **Paramètres …** ouvre tous les paramètres.
- **Fichier > Exporter …** avec le type de fichier PDF ouvre directement la boîte de dialogue **Paramètres PDF**. Si quelque chose est sélectionné, la plage d'exportation est réglée sur **Sélection**.

Les préréglages intégrés sont **Prépresse**, **Web**, **Diffusion de documents**, **Édition**, **PDF/X-1a**, **PDF/X-3**, **Archivage (CMJN)** et **Archivage (RVB)**. Avec **+**, vous enregistrez les paramètres actuels comme préréglage personnalisé, et avec **−**, vous supprimez un préréglage personnalisé. TANGENTA mémorise le dernier préréglage utilisé.

![Paramètres PDF, onglet Général](img/dlg-pdf.png)

| Onglet | Paramètres principaux |
|---|---|
| **Général** | **Plage d'exportation** (**Document actif**, **Sélection**, **Page active**, **Pages :** par exemple `1-3, 5`), **Format de page** (**Tel que défini dans TANGENTA** ou **Déterminée par les objets sélectionnés**), **Prédéf. PDF :**, **Compatibilité :** (Acrobat 4.0 à 9.0, PDF/X-1a, PDF/X-3, PDF/A-1b, PDF/A-2b) |
| **Couleur** | **Sortie des couleurs en :** **Natif** (comme dans le document, RVB), **RVB**, **CMJN** ou **Niveaux de gris** ; **Incorporer le profil de couleur : sRGB IEC61966-2.1** ; **Conserver la surimpression du document** |
| **Document** | **Auteur :**, **Mots-clés :**, **Sujet :**, **Optimiser pour un affichage web rapide**, **Générer des signets** (un par page avec son nom), **Générer des vignettes**, **Au démarrage, afficher :**, **Codage** ASCII 85 ou binaire |
| **Objets** | **Compression des bitmaps** (aucune, ZIP, JPEG avec qualité JPEG), **Sous-échantillonnage des bitmaps** pour la couleur, les niveaux de gris et le monochrome, **Compresser le texte et les dessins au trait**, **Exporter tout le texte en courbes**, **Incorporer les polices dans le document**, **Incorporer les polices Base 14**, **Sous-ensembles de polices**, **Rendre les remplissages complexes en bitmaps** (pour les anciennes flasheuses) |
| **Prépresse** | **Limite de fond perdu :** en mm, **Repères d'impression** : **Traits de coupe**, **Repères de montage**, **Informations sur le fichier**, **Échelles densitométriques**. Avec un fond perdu ou des repères, la page PDF devient plus grande ; le format fini (TrimBox) et le fond perdu (BleedBox) sont enregistrés dans le PDF. |
| **Sécurité** | **Mot de passe d'ouverture du document**, **Mot de passe des autorisations**, **Impression autorisée :**, **Modifications autorisées :**, **Autoriser la copie de texte, d'images et d'autres contenus** |
| **Aucun problème** / **Problème(s)** | Contrôle préalable : liste les problèmes possibles avec une explication. **Ne plus vérifier** le désactive. S'il signale des erreurs, TANGENTA demande confirmation avant d'écrire le fichier. |

Certains paramètres nécessitent Ghostscript : la sortie CMJN et en niveaux de gris, PDF/X, PDF/A-2b, la protection par mot de passe, l'auteur et les mots-clés, les signets, les vignettes et l'affichage web rapide. Si Ghostscript manque, TANGENTA écrit quand même le PDF et signale ce qui manque. Le contrôle préalable vous en avertit à l'avance.

## Imprimer {#dlg-print}

- **Fichier > Imprimer …** (`Ctrl+P`) ouvre la boîte de dialogue d'impression du système. Vous pouvez imprimer toutes les pages, la page active ou une plage de pages.
- **Fichier > Aperçu avant impression …** affiche les pages avant l'impression.

Sous **Outils > Options > Global > Impression**, vous définissez si seule la page active est imprimée par défaut. Sous **Compatibilité des pilotes**, **L'imprimante peut adapter les formats de page du document** détermine comment la page est placée sur le papier : sans cette option, la feuille est centrée sur le papier et réduite si nécessaire. Le texte est toujours imprimé sous forme de courbes.

Les étiquettes et les dispositions comme « Livre » des options du document sont réparties sur les feuilles à l'impression.

## Publipostage {#dlg-print-merge}

Le publipostage imprime un document plusieurs fois avec des données variables, par exemple des badges nominatifs, des invitations ou des bons.

1. Écrivez des champs dans vos textes, par exemple « Chère {Prénom} {Nom} ». Les noms de champ sont placés entre accolades { }. Les champs entre guillemets « » des anciens documents fonctionnent toujours.
2. Créez un tableau de données sous forme de fichier CSV, par exemple dans un tableur. La première ligne contient les noms de champ (Prénom, Nom …), chaque ligne suivante un enregistrement. TANGENTA reconnaît lui-même le séparateur (point-virgule, virgule, tabulation).
3. Choisissez **Fichier > Publipostage …** et **Ouvrir le tableau de données …**.
4. Avec **Aperçu de l’enregistrement :** ou un clic dans le tableau, la zone de dessin montre à quoi ressemble un enregistrement. **Afficher les champs** affiche de nouveau les champs.
5. Si nécessaire, limitez la sortie sous **Enregistrements :**, par exemple « 1-3, 7 ». Vide signifie tous.
6. **Enregistrer en PDF …** écrit tous les enregistrements dans un seul PDF (chaque enregistrement avec toutes les pages), **Imprimer …** les envoie à l'imprimante.

La boîte de dialogue indique quels champs le document contient et lesquels n'ont pas de colonne dans le tableau. Les champs sans colonne restent inchangés.

## Rassembler pour la sortie {#collect-output}

**Fichier > Rassembler pour la sortie …** place tout ce dont une imprimerie ou un autre ordinateur a besoin dans un nouveau dossier « ‹Nom› – Sortie » du dossier cible choisi :

- une copie du document (.tng) et un PDF de toutes les pages,
- dans le dossier « Polices », les fichiers de toutes les polices utilisées dans le document,
- dans le dossier « Images », les images sous leur forme d'origine,
- le rapport « Infos-sortie.txt » avec les formats de page, les polices, les images et leur résolution effective.

Les polices sans fichier de police et les images de moins de 200 dpi sont signalées à la fin et dans le rapport.

> **Attention :** Vérifiez la licence d'une police avant de transmettre des fichiers de police.

## Imposition {#dlg-imposition}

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

**Imprimer …** imprime les feuilles imposées ; **Enregistrer en PDF …** les écrit dans un fichier PDF.

### Préparer pour l'impression {#print-ready}

Les imprimeries veulent généralement les données sous forme de PDF au **format fini plus fond perdu** : pour un calendrier A3 avec 2 mm de fond perdu, chaque page PDF mesure 301 x 424 mm (297 + 2 x 2 mm, 420 + 2 x 2 mm). Après l'impression, elle est coupée au format fini.

1. Ouvrez **Fichier > Imposition …** et choisissez **Préparer pour l’impression (format fini + fond perdu)** sous **Disposition**.
2. Réglez le **Fond perdu**, par exemple **2 mm** (TANGENTA propose 2 mm). TANGENTA désactive les traits de coupe et les informations sur le fichier, car les imprimeries n'en veulent généralement pas.
3. **Taille :** **Taille d’origine** si le document a déjà le format fini ; sinon, par exemple, **En A3** pour agrandir des pages A4 en A3.
4. Laissez **Compléter le fond perdu manquant (refléter le bord de page)** activé si des photos ou des surfaces s'arrêtent exactement au bord de la page.
5. **Enregistrer en PDF …** : le nom proposé est « … – pret-a-imprimer.pdf ».

Le PDF contient le format fini (TrimBox) et le fond perdu (BleedBox) pour chaque page, afin que l'imprimerie coupe correctement. Le format du papier n'a pas d'importance ici : chaque page devient sa propre feuille PDF.
