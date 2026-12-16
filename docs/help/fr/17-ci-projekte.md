# CI et projets

Un CI (Corporate Identity, identité visuelle) définit l'apparence des imprimés d'un client : couleurs de la marque, polices, styles de paragraphe, logos, textes fixes et format de page. TANGENTA conserve le CI dans un fichier distinct, le **paquet CI**, et y lie les documents. Les projets regroupent les documents d'une commande dans un dossier avec un CI propre.

## De quoi s'agit-il ? {#ci-overview}

Imaginez le CI comme un cahier de règles que le service graphique (dans les grandes entreprises, le service « Intake ») crée une fois et tient à jour. Quiconque conçoit ensuite un flyer, une carte de visite ou une annonce lie son document à ce cahier de règles. TANGENTA en reprend les styles et les couleurs et veille au respect des règles.

- **Paquet CI** (extension **.vci**) : un fichier contenant des couleurs, des styles de paragraphe et de caractère, les polices autorisées, des logos, des variables de texte (par exemple des mentions légales), un format de page avec surface de composition et grille, si vous le souhaitez une page maître et des références à des modèles. Chaque élément a un nom ou un rôle, par exemple la couleur « Rouge de la marque », le style de paragraphe « Titre » ou le logo « Logo principal couleur ».
- **Trois niveaux** : client → projet → publication. Le CI client s'applique à tout ; un CI de projet complète ou modifie certains éléments pour une campagne ; une publication (par exemple la carte de visite) peut encore s'en écarter.
- **Verrous** : un élément verrouillé ne peut être modifié ni à un niveau inférieur ni dans le document.
- **Lié plutôt que copié** : le document mémorise avec quel paquet et dans quelle version il travaille. Si Intake modifie le CI, TANGENTA demande à la prochaine ouverture : « CI mis à jour – appliquer ? ».
- Le document conserve lui-même l'état repris : il reste utilisable même sans accès au paquet, et les verrous continuent de s'appliquer.

## Niveaux et cascade {#ci-cascade}

Chaque paquet CI appartient à un niveau et renvoie à son CI parent. Pour un document, TANGENTA combine les niveaux de haut en bas :

| Cas | Résultat |
|---|---|
| Un niveau inférieur contient un élément qui n'existe pas plus haut | L'élément s'ajoute (compléter). |
| Un niveau inférieur contient un élément de même nom et de même type | Il remplace celui du niveau supérieur (redéfinir). |
| L'élément supérieur est verrouillé | Il reste tel quel. L'écart en dessous ne s'applique pas ; l'Éditeur CI l'affiche en rouge avec « verrouillé dans … – non appliqué ». |
| Un niveau interdit les couleurs ou les polices hors CI | L'interdiction s'applique aussi à tous les niveaux inférieurs. |

Chaque élément indique son **Origine**, par exemple « Client Rösterei Talwind, verrouillé » ou « Projet Herbstaktion (redéfinit Client) ». Le format de page que reçoit un document est celui du niveau le plus bas.

TANGENTA cherche le CI parent d'abord à l'emplacement enregistré (relatif au paquet), puis dans le dossier CI global d'après le nom de fichier et enfin d'après l'identifiant du paquet. S'il manque, ou si deux paquets renvoient l'un à l'autre en boucle, TANGENTA le signale au lieu d'utiliser un CI incomplet.

## Verrous et règles {#ci-rules}

Les éléments verrouillés sont signalés dans le document par un **cadenas** et ne peuvent être ni modifiés ni supprimés :

- Dans le menu fixe **Styles**, **Redéfinir**, **Renommer …** et **Supprimer** sont grisés ; l'infobulle en indique la raison : « Verrouillé par le CI « Nom » ». **Modifier …** ouvre le style en consultation seule.
- Dans la **Palette du document**, les couleurs verrouillées portent un petit cadenas ; **Modifier la couleur …** et **Retirer de la palette** sont grisés.
- Dans la **barre de propriétés** (sans sélection), le format de papier, la largeur, la hauteur ainsi que Portrait et Paysage sont grisés si le CI verrouille le format de page.

Ce qui est tenté malgré tout (par exemple au moyen d'un script), TANGENTA le refuse et le signale dans la barre d'état.

Chaque CI définit dans l'Éditeur CI si les **couleurs hors CI** et les **polices hors CI** sont autorisées. Si elles sont interdites :

- le choix des couleurs ne propose plus que les couleurs du CI (une petite fenêtre avec les champs de couleur et leurs noms),
- TANGENTA refuse les couleurs hors CI provenant de la palette de couleurs,
- la liste des polices n'affiche que les polices du CI et les polices de ses styles.

Ce qui arrive dans le document par un autre moyen (collé, importé) est repéré par la [Vérification CI](#dlg-ci-check).

### Nouveaux textes et objets dans un document avec CI {#ci-defaults}

Dans un document avec CI, tout ce qui est nouveau respecte d'emblée le CI :

- Le **nouveau texte** (outil Texte, numéro de page, texte inséré) reçoit le **style de base** du CI : la police, la taille et la couleur de ce style de paragraphe, et le paragraphe est lié au style. Le CI définit dans l'Éditeur CI de quel style de paragraphe il s'agit (**Style de base pour le nouveau texte**) ; sans indication, TANGENTA prend le style de paragraphe nommé « Grundtext », « Standard », « Fliesstext » ou « Text » (ces noms allemands sont recherchés tels quels), sinon le premier style de paragraphe du CI.
- Si le CI interdit les couleurs hors CI, les **nouvelles formes** n'ont pas de remplissage hors CI et reçoivent un contour dans la couleur du CI la plus foncée au lieu du noir ; le nouveau texte sans couleur de style propre prend lui aussi cette couleur.

### Couleurs comme référence {#ci-color-links}

Dans le CI, un style de paragraphe ou un logo peut porter sa couleur comme **référence** à une couleur du CI, p. ex. « Titre » en « Talwind-Rot ». Si Intake modifie la couleur « Talwind-Rot », le style de titre, tous les textes utilisant ce style et chaque logo du document suivent après l'application de la mise à jour, y compris ceux déjà placés. Les références naissent ainsi :

- **Reprendre du document actuel …** transforme en références les couleurs qui correspondent à un style de couleur du document (dans les styles, les logos et la page maître).
- Un logo créé **à partir de la sélection dans le document** renvoie aux couleurs du CI dont il porte la valeur.
- Dans la boîte de dialogue Style, le menu du bouton de la couleur du texte propose les styles de couleur (« Style de couleur « Nom » ») ; une couleur qui correspond exactement à un style de couleur devient elle aussi une référence. La description en bas indique alors « Couleur « Nom » (#valeur) ».

Il en va de même dans le document lui-même : si un style de couleur change, tous les styles et textes qui y renvoient suivent. Si vous recolorez à la main un tel texte pendant la saisie, la nouvelle valeur s'applique à cet endroit et ce n'est plus une référence.

### Choix des couleurs avec les couleurs du CI {#dlg-ci-colors}

Si le CI interdit les couleurs hors CI, chaque choix de couleur (remplissage, contour, couleur du texte …) ouvre une petite fenêtre au lieu de la boîte de dialogue des couleurs habituelle. En haut figure « Le CI « Nom » n’autorise que ses propres couleurs. », en dessous un bouton par couleur du CI avec champ de couleur, nom et valeur de couleur (p. ex. « Rouge de la marque  #c8102e »). La couleur actuelle est enfoncée si elle fait partie du CI. Cliquez sur une couleur et confirmez avec **OK** ; si aucune couleur n'est choisie, la fenêtre reste ouverte. **Annuler** laisse tout en l'état.

## L'Éditeur CI {#dlg-ci-editor}

**Mise en page > CI > Éditeur CI …** (également **Éditeur CI …** dans le menu fixe Projet/CI) ouvre l'éditeur avec lequel les graphistes ou Intake créent et tiennent à jour les paquets CI. En haut se trouvent les commandes :

| Commande | Effet |
|---|---|
| **Nouveau** | CI vide de niveau Client |
| **Ouvrir …** | ouvrir un paquet CI (.vci) |
| **Enregistrer**, **Enregistrer sous …** | enregistrer le paquet ; chaque enregistrement augmente la **Version** d'une unité |
| **Reprendre du document actuel …** | reprendre dans le CI les couleurs (styles de couleur et palette du document), les styles de paragraphe et de caractère, les polices des styles, le format de page avec surface de composition et grille, la page maître et la sélection comme logo ; les éléments de même nom sont remplacés |
| **Enregistrer signé …** | signer avec la clé privée et enregistrer (voir [Signer](#ci-signing)) |
| **Générer une paire de clés …** | créer une nouvelle clé pour Intake |

En dessous, un en-tête affiche le nom, le niveau (champ coloré), la version, l'état de la signature et le CI parent.

**Onglet Général** : nom, niveau (Client, Projet, Publication), description et identifiant ; **CI parent** avec **Choisir …** et **Aucun CI parent** ; les règles **Couleurs hors CI autorisées** et **Polices hors CI autorisées** ainsi que le **Style de base pour le nouveau texte** (voir [Nouveaux textes et objets](#ci-defaults)) ; la signature et les **Clés de confiance pour les niveaux inférieurs**.

**Onglets Couleurs, Styles, Polices, Logos, Variables de texte et Page** : à gauche la liste avec **Nom**, **Valeur**, **Origine** et **Verrou**, à droite un aperçu (champ de couleur, exemple de police, logo, page avec surface de composition). Les éléments propres apparaissent en noir, les éléments hérités en gris avec leur origine.

- **Nouveau …** crée un élément. Les couleurs reçoivent un nom et une couleur, les styles ouvrent la boîte de dialogue Style habituelle, les polices un rôle (p. ex. « police de la marque ») et une famille. Un logo est créé **à partir de la sélection dans le document** ou **à partir d'un fichier image** ; dans l'onglet Page, vous choisissez entre **Page et surface de composition**, **Page maître** (du document actuel) et **Modèle** (un fichier .vte).
- **Modifier …** (ou un double-clic) modifie un élément propre.
- **Redéfinir** reprend un élément hérité dans ce CI afin que vous puissiez le modifier ici. Pour un élément verrouillé à un niveau supérieur, le bouton est grisé.
- **Retirer** supprime un élément propre ; un élément hérité réapparaît ensuite avec son origine.
- La coche dans la colonne **Verrou** verrouille un élément pour tous les niveaux inférieurs et pour les documents.

Dans l'onglet **Page**, toutes les dimensions sont en millimètres ; 0 signifie « non défini ». Dans le document, les marges deviennent des repères (surface de composition), de même que les colonnes avec leur gouttière ; TANGENTA règle la grille de ligne de base et la grille du document dans les options du document.

### Police CI {#dlg-ci-font}

**Nouveau …** ou **Modifier …** dans l'onglet **Polices** de l'Éditeur CI :

| Champ | Effet |
|---|---|
| **Rôle :** | ce que représente la police, p. ex. « police de la marque » ou « mise en évidence » ; vide = le nom de la police |
| **Police :** | la famille de polices (liste avec recherche, comme dans la barre de propriétés) |

Sans police choisie, **OK** ne crée rien.

### Variable de texte {#dlg-ci-variable}

**Nouveau …** ou **Modifier …** dans l'onglet **Variables de texte** : un texte fixe que tous les documents du CI utilisent à l'identique.

| Champ | Effet |
|---|---|
| **Nom :** | nom de la variable, p. ex. « Mentions légales », « Expéditeur » ou « Slogan » ; sans nom, **OK** ne crée rien |
| **Texte :** | le texte, éventuellement sur plusieurs lignes |

### Page et surface de composition {#dlg-ci-page}

**Nouveau …** dans l'onglet **Page** avec le choix **Page et surface de composition** (ou **Modifier …** d'une telle page). Toutes les dimensions sont en mm ; 0 signifie « non défini ».

| Champ | Effet |
|---|---|
| **Nom :** | nom du format de page, p. ex. « Lettre A4 » |
| **Largeur :**, **Hauteur :** | taille de la page (au moins 1 mm) |
| **Marge supérieure :**, **Marge inférieure :** | surface de composition en haut et en bas |
| **Marge intérieure (gauche) :**, **Marge extérieure (droite) :** | surface de composition à gauche (intérieur) et à droite (extérieur) |
| **Colonnes :** | nombre de colonnes dans la surface de composition (1 à 12) |
| **Gouttière :** | espace entre les colonnes |
| **Grille de ligne de base :** | écart entre les lignes de base |
| **Première ligne de base :** | position de la première ligne de base |
| **Grille du document :** | écart de la grille du document |

Dans le document, les marges et les colonnes deviennent des repères (surface de composition).

### Reprendre du document actuel {#dlg-ci-take-over}

**Reprendre du document actuel …** dans la barre de l'Éditeur CI reprend dans le CI des éléments du document actuellement ouvert. Les éléments de même nom sont remplacés. Les nombres entre parenthèses indiquent combien le document en contient.

| Champ | Effet | Par défaut |
|---|---|---|
| **Couleurs (styles de couleur et palette du document, n)** | tous les styles de couleur et les couleurs de la palette du document | activé s'il y en a |
| **Styles de paragraphe et de caractère (n)** | tous les styles de paragraphe et de caractère | activé s'il y en a |
| **Polices des styles** | les polices utilisées par ces styles, comme polices CI | comme les styles |
| **Format de page, surface de composition et grille** | format de page, surface de composition et grille du document | activé |
| **Page maître** | les objets de la page maître | désactivé |
| **Sélection comme logo (n objet(s))** et nom (par défaut « Logo principal ») | les objets sélectionnés comme logo ; uniquement si quelque chose est sélectionné | désactivé |

**Appliquer** reprend en une fois tout ce qui est coché. Les couleurs des styles, des logos et de la page maître qui correspondent à un style de couleur du document arrivent dans le CI comme [référence](#ci-color-links) et suivent ainsi chaque modification ultérieure de la couleur.

## Signer {#ci-signing}

Les verrous protègent contre les erreurs. Contre les modifications intentionnelles, seule la **signature** protège : Intake signe le paquet avec une clé privée, et TANGENTA refuse tout paquet signé qui a été modifié ensuite, qu'il s'agisse d'une couleur, d'un style ou d'un logo.

1. **Générer une paire de clés …** : saisissez un nom pour la signature (p. ex. « Intake Exemple SA ») et enregistrez la **clé privée** dans un fichier (.vcikey). Ce fichier reste chez Intake ; il ne doit jamais se trouver dans le paquet CI ni sur un lecteur réseau accessible à tous. La **clé publique** se trouve ensuite dans le presse-papiers, avec son empreinte.
2. Intake remet la clé publique à l'informatique, qui l'inscrit dans `TrustedCiKeys` (voir [Dossier CI global](#ci-global-folder)).
3. **Enregistrer signé …** et choisissez le fichier de clé. Dans l'onglet Général figure ensuite « Signé par … le … » avec l'empreinte et l'indication si la clé est connue.

Si une agence peut gérer elle-même le CI du projet, Intake inscrit sa clé publique dans le CI client sous **Clés de confiance pour les niveaux inférieurs**. Les paquets inférieurs signés avec cette clé sont alors considérés comme dignes de confiance.

| Paquet | sans stratégie | avec `RequireSignedCi = 1` |
|---|---|---|
| non signé | autorisé | refusé |
| signé, clé connue | autorisé | autorisé |
| signé, clé inconnue | autorisé (« clé inconnue ») | refusé |
| signé puis modifié | **refusé** | **refusé** |

Quiconque modifie un paquet signé et l'enregistre sans clé en supprime la signature.

## Dossier CI global pour l'informatique {#ci-global-folder}

Les CI des clients se trouvent idéalement à un emplacement central, par exemple sur un lecteur réseau où seul Intake peut écrire. TANGENTA y cherche lors de la liaison et de la création de projets, et y trouve aussi les CI parents dont le chemin enregistré n'est plus valable. Vous définissez le dossier sous **Outils > Options … > Global > Modèles**, dans la section **Paquets CI pour tous les utilisateurs (global)** ; vide signifie le dossier `CI` à côté du dossier de modèles global, sous Windows `C:\ProgramData\Tangenta\CI`.

L'informatique peut imposer le dossier et les règles de signature aux mêmes endroits que le [dossier de modèles](12-dateien.md#template-folders) :

| Clé | Valeur | Signification |
|---|---|---|
| `GlobalCiFolder` | texte | dossier CI global |
| `GlobalCiFolderHasPriority` | `1` | le dossier s'applique toujours, le champ des options est verrouillé |
| `TrustedCiKeys` | texte | clés publiques d'Intake, séparées par une virgule, un point-virgule ou un espace |
| `RequireSignedCi` | `1` | uniquement les paquets signés avec une clé connue |

- **Windows** : sous `HKLM\Software\TANGENTA` (stratégie de groupe ou fichier .reg) ; `GlobalCiFolderHasPriority` et `RequireSignedCi` en DWORD.
- **Linux** : dans `/etc/tangenta/tangenta.ini`, section `[Ci]` ; si un dossier y est inscrit, il est obligatoire sans autre indication.
- **macOS** : dans le profil ou dans `ch.tangenta.Tangenta.plist`, clés au niveau supérieur.

```ini
# /etc/tangenta/tangenta.ini
[Ci]
GlobalCiFolder=/srv/firma/ci
TrustedCiKeys=Base64-Schlüssel-von-Intake
RequireSignedCi=1
```

## Projets {#ci-projects}

Un projet est un dossier contenant le fichier `project.json`, un CI propre et les sous-dossiers **Dokumente** (documents), **Bilder** (images) et **Ausgabe** (sorties) :

```
Herbstaktion 2027/
  project.json
  CI/Herbstaktion 2027.vci    CI du projet (hérite du CI client)
  Dokumente/
  Bilder/
  Ausgabe/
```

### Nouveau projet {#dlg-new-project}

**Fichier > Nouveau projet …** demande le **Nom**, l'**Emplacement** (par défaut : « TANGENTA-Projekte » sous Documents) et le **CI client** (depuis le dossier CI global, « Autre fichier … » ou « (sans CI client) »). **Créer** crée le dossier avec tout son contenu et un CI de projet vide qui hérite de tout le CI client. **Fichier > Ouvrir un projet …** ouvre un projet existant via son `project.json`.

Tant qu'un projet est ouvert :

- chaque **nouveau document** reçoit le CI du projet, y compris un nouveau document **créé à partir d'un modèle** ;
- **Enregistrer sous** propose le dossier **Dokumente** du projet ;
- le menu fixe Projet/CI affiche les documents du projet.

**Fichier > Partager en PDF …**, **Fichier > Exporter …** et **Fichier > Publier sur le Web : HTML …** proposent, pour un document situé dans le dossier du projet, le dossier **Ausgabe** (sorties) du projet, avec le nom du document (p. ex. « Flyer automne.pdf »), même si le projet n'est pas ouvert à ce moment-là.

### Menu fixe Projet/CI {#docker-project-ci}

**Fenêtre > Menus fixes > Projet/CI** (ou **Mise en page > CI > Menu fixe Projet/CI**) :

- En haut, le projet ouvert avec les boutons **Nouveau projet …**, **Ouvrir un projet …** et **Fermer le projet**, en dessous les documents (un double-clic ouvre), **Nouveau document** et **Dossier** (ouvre le dossier du projet dans le gestionnaire de fichiers).
- En dessous, le CI du document actif avec son nom, son niveau, sa version et la chaîne (« Rösterei Talwind → Herbstaktion 2027 »), avec **Lier …**, **Éditeur CI …** et **Vérifier …**. Si le document n'est pas encore lié, c'est le CI du projet qui y figure.
- Les éléments classés par type, chacun avec aperçu, **Origine** et cadenas.

Un double-clic utilise un élément : une **couleur** remplit la sélection, un **style** est appliqué, une **police** est appliquée au texte sélectionné, une **variable de texte** est insérée au curseur (cliquez pour cela dans le texte avec l'outil Texte), un **logo** est placé au milieu de la page et un **modèle** est ouvert comme nouveau document. Les logos et les couleurs peuvent aussi être glissés sur la zone de dessin.

Un double-clic sur un **style de paragraphe ou de caractère** pendant que vous écrivez avec l'outil Texte s'applique au paragraphe où se trouve le curseur ou aux caractères sélectionnés ; sinon, aux textes sélectionnés. Les variables de texte et les champs du paragraphe restent des variables. Après chaque double-clic, la zone de dessin est de nouveau prête : vous continuez à écrire directement.

Une variable de texte issue du CI reste une variable dans le texte : si Intake modifie les mentions légales, elles changent dans tous les documents après l'application de la mise à jour. Pendant la saisie, son nom y figure entre chevrons, p. ex. « ‹Mentions légales› » ; la vérification orthographique ne contrôle pas ces espaces réservés.

## Lier un document à un CI {#dlg-ci-link}

Sans projet, vous liez vous-même un document : **Mise en page > CI > Lier un CI …** affiche les paquets du dossier CI global avec leur niveau, leur version et leur emplacement ; **Autre fichier …** choisit un paquet ailleurs. Sous la liste figure la chaîne du paquet choisi avec le nombre d'éléments et d'éléments verrouillés. **Lier** reprend le CI en une seule étape d'annulation :

- Les styles de paragraphe, de caractère et de couleur du CI remplacent les styles de même nom du document ; les textes utilisant ces styles suivent.
- Les couleurs du CI figurent en tête de la palette du document.
- Le format de page s'applique à toutes les pages ; les marges et les colonnes deviennent des repères, la grille de ligne de base est réglée.
- Une page maître issue du CI est placée comme calque « CI: … » tout en bas de la page maître (verrouillé si l'élément est verrouillé dans le CI).

La référence au paquet est enregistrée de façon relative au document ; elle reste ainsi valable si vous déplacez tout le dossier du projet. **Mise en page > CI > Rompre le lien avec le CI** sépare le document du CI : les styles et les couleurs restent comme éléments propres, les verrous et les mises à jour disparaissent.

## Mettre à jour le CI {#ci-update}

À l'ouverture d'un document lié, TANGENTA relit le paquet (et ses CI parents). S'il existe un état plus récent, la barre **CI mis à jour – appliquer ?** apparaît au-dessus de la zone de dessin. Elle indique le CI de la chaîne qui a changé, avec ses versions, p. ex. « Rösterei Talwind (Client), version 1 → 2 », même si le document est lié au CI du projet, ainsi que le nombre de modifications :

- **Appliquer** met à jour les styles, les couleurs et le format de page (une seule étape d'annulation). Une couleur CI qui n'existe plus sous cette forme (p. ex. l'ancien Talwind-Rot) disparaît des couleurs personnelles de la palette du document ; si un objet l'utilise encore, elle figure parmi les couleurs utilisées.
- **Modifications …** affiche la vue d'ensemble : chaque modification comme **Nouveau**, **Modifié** ou **Supprimé** avec la valeur avant et après.
- **Plus tard** masque la barre ; le document conserve son état. **Mise en page > CI > Mettre à jour le CI** repose la question à tout moment.

### Vue d'ensemble des modifications {#dlg-ci-update}

**Modifications …** dans la barre ouvre la fenêtre **CI mis à jour**. En haut figure « Modifié : » avec chaque CI modifié de la chaîne et ses versions (p. ex. « Rösterei Talwind (Client), version 1 → 2 »), en dessous le CI auquel le document est lié et le nombre de modifications. La liste affiche pour chaque modification :

| Colonne | Contenu |
|---|---|
| **Modification** | **Nouveau**, **Modifié** ou **Supprimé** |
| **Élément** | quelle couleur, quel style, quelle police ou quel format de page |
| **Avant**, **Après** | l'ancienne et la nouvelle valeur |

**Appliquer** met à jour les styles, les couleurs et le format de page du document (une seule étape d'annulation), **Plus tard** ferme la fenêtre sans rien modifier.

Si le paquet est introuvable ou si TANGENTA le refuse (modifié, clé inconnue), la barre l'indique et le document continue de travailler avec l'état enregistré. Un élément retiré du CI reste dans le document comme style propre.

## Vérification CI {#dlg-ci-check}

**Mise en page > CI > Vérification CI …** (ou **Vérifier …** dans le menu fixe) liste toutes les couleurs et polices du document que le CI interdit : couleurs de remplissage, couleurs de contour, couleurs de texte et polices, chacune avec la page et l'objet (« Texte », « Courbe », « Rectangle » ou le nom de l'objet). La fenêtre reste ouverte à côté du document : **Aller à** (ou un double-clic) passe à la page et sélectionne l'objet, vous le corrigez et cliquez sur **Vérifier à nouveau**. TANGENTA ne vérifie pas les images ; leurs couleurs font partie de l'image.

Seul ce qui est visible est signalé. Le remplissage d'un texte dont tous les caractères ont leur propre couleur, un texte vide ou un contour de largeur 0 n'apparaissent pas dans la liste.

Avant **Fichier > Partager en PDF …**, TANGENTA vérifie automatiquement. S'il y a des infractions, la même liste apparaît comme avertissement : **Exporter quand même** écrit le PDF, **Fermer** interrompt. **Aller à** interrompt lui aussi l'exportation et sélectionne l'objet (« Exportation annulée » dans la barre d'état) ; après la correction, exportez à nouveau.

## Pas à pas {#ci-howto}

### Pour mettre le CI de l'entreprise à la disposition de tous les collaborateurs, je procède ainsi {#ci-howto-company}

1. Ouvrez un document type avec les couleurs de la marque (comme styles de couleur), les styles de paragraphe, le logo et le format de page, et sélectionnez le logo.
2. **Mise en page > CI > Éditeur CI …**, **Reprendre du document actuel …**, cochez tout, **Sélection comme logo** avec le nom « Logo principal couleur », **Appliquer**.
3. Dans l'onglet **Général**, saisissez le nom et le niveau **Client** ; si nécessaire, désactivez **Couleurs hors CI autorisées** et **Polices hors CI autorisées**.
4. Dans les onglets, verrouillez les éléments obligatoires (logo, couleurs de la marque, style de titre, mentions légales) avec la coche **Verrou**.
5. **Générer une paire de clés …** (une seule fois), puis **Enregistrer signé …** dans le dossier CI global, par exemple `\\server\ci\Muster AG.vci`.
6. L'informatique inscrit `GlobalCiFolder`, `GlobalCiFolderHasPriority = 1`, `TrustedCiKeys` (la clé publique de l'étape 5) et, si souhaité, `RequireSignedCi = 1` (voir [Dossier CI global](#ci-global-folder)).

### Pour créer un projet avec le CI client, je procède ainsi {#ci-howto-project}

1. **Fichier > Nouveau projet …**, saisissez le nom (p. ex. « Herbstaktion 2027 ») et l'emplacement, choisissez le paquet du client sous **CI client**, **Créer**.
2. Le menu fixe **Projet/CI** s'ouvre avec le projet.
3. **Nouveau document** dans le menu fixe (ou **Fichier > Nouveau**) : le document a immédiatement les styles, les couleurs et le format de page du client.
4. Enregistrer : TANGENTA propose le dossier **Dokumente** du projet.

### Pour qu'une publication s'écarte du CI, je procède ainsi {#ci-howto-publication}

1. **Mise en page > CI > Éditeur CI …**, **Nouveau** ; dans l'onglet **Général**, le nom (p. ex. « Carte de visite ») et, sous **CI parent** > **Choisir …**, le CI du projet dans le dossier `CI` du projet. Le niveau devient **Publication**.
2. Dans l'onglet **Page**, **Nouveau …** > **Page et surface de composition …** avec 85 × 55 mm ; modifiez un élément hérité avec **Redéfinir**, ajoutez-en un nouveau avec **Nouveau …**. Les éléments verrouillés du client ne peuvent pas être redéfinis.
3. **Enregistrer sous …** dans le dossier `CI` du projet.
4. Dans le document, **Mise en page > CI > Lier un CI …**, **Autre fichier …**, choisissez le nouveau paquet, **Lier**.

Si c'est le projet dans son ensemble qui doit s'écarter (par exemple une couleur d'automne au lieu de la couleur d'accentuation), cliquez sur **Éditeur CI …** dans le menu fixe : il ouvre le CI auquel le document est lié, ou le CI du projet. Redéfinissez-y la couleur d'accentuation et enregistrez.

### Pour modifier le CI et mettre à jour les documents, je procède ainsi {#ci-howto-update}

1. **Mise en page > CI > Éditeur CI …**, **Ouvrir …** le paquet, modifiez, ajoutez ou retirez des éléments.
2. **Enregistrer** ou **Enregistrer signé …** : la version augmente d'une unité.
3. Chaque document qui utilise le CI affiche à la prochaine ouverture **CI mis à jour – appliquer ?**. Avec **Modifications …**, vous voyez ce qui est nouveau, modifié ou supprimé ; **Appliquer** met le document à jour.
4. Ensuite, **Mise en page > CI > Vérification CI …** pour voir si le document contient encore des couleurs ou des polices que le CI n'autorise plus.
