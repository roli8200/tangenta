# Premiers pas

Ce chapitre vous accompagne de l'installation jusqu'à votre premier dessin enregistré : installer TANGENTA, créer un document, dessiner une forme, l'enregistrer, la rouvrir et annuler des étapes.

## Installation

Vous trouverez les paquets d'installation sur la page de téléchargement (https://tangenta.ch/download.html) et sur GitHub (https://github.com/roli8200/tangenta/releases/latest). Dans les exemples suivants, `0.95` représente le numéro de version ; utilisez le numéro de votre fichier.

Sur chaque système, TANGENTA est livré avec trois compléments que vous pouvez installer ou laisser de côté :

| Complément | Contenu |
|---|---|
| Modèles | 156 modèles de flyers, cartes, calendriers, lettres et plus encore, chacun en allemand, en anglais, en français et en italien ; vous installez une ou plusieurs langues (voir [Modèles](12-dateien.md#templates)) |
| Polices | 226 familles de polices libres utilisées par les modèles ; sous Windows, vous choisissez après l'installation lesquelles sont installées |
| Modèles d'IA | modèles pour « Détourer l'image » et les styles de dessin ; sans eux, TANGENTA les télécharge depuis Internet lors de leur première utilisation |

Le transfert de style fait toujours partie du programme.

### Windows 10 et 11

| Fichier | Utilisation |
|---|---|
| `TANGENTA-0.95-x64-setup.exe` | Installation avec un assistant ; télécharge les modèles d'IA pendant l'installation |
| `TANGENTA-0.95-x64-setup-offline.exe` | la même chose avec les modèles d'IA intégrés, sans connexion Internet |
| `TANGENTA-0.95-x64.msi` | Déploiement en réseau, par exemple via GPO, Intune ou un script ; contient les modèles d'IA |

1. Téléchargez `TANGENTA-0.95-x64-setup.exe`.
2. Double-cliquez sur le fichier et suivez l'assistant.
3. À la fin, le setup ouvre la sélection des polices fournies. Cochez les polices que vous souhaitez installer et cliquez sur **Appliquer** (voir [Installer les polices fournies](06-text.md#dlg-fonts)). Vous pouvez aussi fermer la sélection et la faire plus tard via **Outils > Installer des polices**.
4. Lancez TANGENTA depuis le menu Démarrer.

Le setup associe les dessins `.vek` et les modèles `.vte` à TANGENTA. L'Explorateur affiche les deux sous forme de **miniatures** et dans le **volet de visualisation** (dans l'Explorateur `Alt+P`) ; vous reconnaissez ainsi un dessin sans l'ouvrir.

**Langue des modèles :** le setup installe les modèles dans la langue d'affichage de Windows : allemand, français ou italien, et anglais pour toute autre langue. Lors d'une mise à jour, les langues de la version installée sont conservées. Pour choisir d'autres langues ou plusieurs langues, utilisez `TemplateLang` (setup) ou `TEMPLATELANG` (MSI), voir ci-dessous. Les modèles se trouvent dans le dossier de modèles global sous `C:\ProgramData\Tangenta\Vorlagen\<langue>\<catégorie>` ; TANGENTA affiche les modèles dans la langue de l'interface.

Les paquets ne sont pas encore signés. Si Windows affiche le message « Windows a protégé votre ordinateur », cliquez sur **Informations complémentaires**, puis sur **Exécuter quand même**.

Installation silencieuse pour les administrateurs :

| Tâche | Commande |
|---|---|
| Setup, sans questions | `TANGENTA-0.95-x64-setup.exe /quiet` |
| Setup avec affichage de la progression | `TANGENTA-0.95-x64-setup.exe /passive` |
| Dossier cible et raccourci sur le bureau | `TANGENTA-0.95-x64-setup.exe /quiet InstallFolder="D:\Programme\TANGENTA" DesktopShortcut=1` |
| Setup sans modèles de dessin ni de détourage | `TANGENTA-0.95-x64-setup.exe /quiet InstallDrawingModels=0 InstallMattingModel=0` |
| Setup avec certaines polices seulement | `TANGENTA-0.95-x64-setup.exe /quiet FONTS=Sans,Serif` |
| Setup avec les modèles dans toutes les langues | `TANGENTA-0.95-x64-setup.exe /quiet TemplateLang=All` |
| Désinstaller le setup | `TANGENTA-0.95-x64-setup.exe /uninstall /quiet` |
| MSI, sans questions | `msiexec /i TANGENTA-0.95-x64.msi /qn` |
| MSI avec dossier cible | `msiexec /i TANGENTA-0.95-x64.msi /qn INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| MSI sans modèles d'IA | `msiexec /i TANGENTA-0.95-x64.msi /qn MODELS=None` |
| MSI avec certaines polices seulement | `msiexec /i TANGENTA-0.95-x64.msi /qn FONTS=Sans,Serif` |
| MSI avec les modèles français et italiens | `msiexec /i TANGENTA-0.95-x64.msi /qn TEMPLATELANG=fr,it` |
| MSI sans modèles | `msiexec /i TANGENTA-0.95-x64.msi /qn TEMPLATELANG=None` |
| MSI avec fichier journal | `msiexec /i TANGENTA-0.95-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Désinstaller le MSI | `msiexec /x TANGENTA-0.95-x64.msi /qn` |

Valeurs pour **MODELS** : `All` (par défaut), `None`, `Drawing` (modèles de dessin), `Matting` (détourage) ou `Drawing,Matting`. Valeurs pour **FONTS** (également pour le setup) : `Default` (par défaut lors d'une installation silencieuse : toutes, tant qu'aucune sélection n'a jamais été faite sur l'ordinateur ; lors d'une mise à jour, la sélection précédente est conservée), `All`, `None`, `Ask` (sélection des polices après l'installation ; par défaut lorsque le setup ou le MSI s'exécute avec une interface) ou une liste des groupes `Sans`, `Serif`, `Display`, `Script`, `Mono`, `Decorative`, `Historic`. Tous les fichiers de police se trouvent dans le dossier du programme sous `fonts` ; seules les polices choisies sont installées, et ce pour tous les utilisateurs. TANGENTA ignore les polices déjà présentes sur l'ordinateur. Lors de la désinstallation de TANGENTA, les polices que TANGENTA a installées pour tous les utilisateurs sont supprimées.

Valeurs pour **TEMPLATELANG** (MSI) ou **TemplateLang** (setup) :

| Valeur | Effet |
|---|---|
| vide (par défaut) | lors d'une mise à jour, les langues de la version installée, sinon la langue d'affichage de Windows : `de`, `fr`, `it`, et `en` pour toute autre langue |
| `de`, `en`, `fr` ou `it` | modèles dans cette langue |
| liste, par exemple `de,fr` | modèles dans ces langues |
| `All`, `None` | les quatre langues ou aucun modèle |

> **Attention :** Si l'installation s'exécute sous le compte système (Intune, stratégie de groupe), c'est la langue de ce compte qui s'applique, en général la langue dans laquelle Windows a été installé. Indiquez-y donc `TEMPLATELANG` explicitement. Les langues choisies sont enregistrées dans `HKLM\Software\TANGENTA` sous `TemplateLanguages`. Une mise à jour depuis la version 0.94 (modèles encore sans dossiers de langue) remplace les anciens modèles fournis ; les fichiers ajoutés par le service informatique sont conservés.

### macOS 13 ou version ultérieure

Les deux fichiers fonctionnent sur les Mac équipés d'une puce Apple et sur ceux équipés d'un processeur Intel :

| Fichier | Utilisation |
|---|---|
| `TANGENTA-0.95-macos.pkg` | Programme d'installation ; sous **Personnaliser**, vous choisissez les modèles, les polices et les modèles d'IA |
| `TANGENTA-0.95-macos.dmg` | uniquement le programme, à glisser dans le dossier **Applications** |

Avec le `.pkg`, double-cliquez sur le fichier et suivez le programme d'installation. Avec le `.dmg`, ouvrez l'image disque, glissez TANGENTA dans le dossier **Applications** et lancez-le depuis cet emplacement.

La version Mac n'est pas encore notarisée par Apple. macOS refuse donc de l'ouvrir la première fois :

1. Ouvrez **Réglages Système > Confidentialité et sécurité**.
2. Faites défiler vers le bas et cliquez sur **Ouvrir quand même** à côté de la remarque concernant TANGENTA.

Vous pouvez aussi supprimer l'attribut de quarantaine dans le Terminal :

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

Installation silencieuse pour le service informatique, avec toutes les parties :

```sh
sudo installer -pkg TANGENTA-0.95-macos.pkg -target /
```

La partie **Vorlagen** (les modèles) contient les quatre langues ; TANGENTA affiche les modèles dans la langue de l'interface. Pour une sélection, écrivez les parties dans un fichier avec `installer -showChoiceChangesXML -pkg TANGENTA-0.95-macos.pkg > choices.xml`, adaptez-le et installez avec `-applyChoiceChangesXML choices.xml`. Les polices sont placées dans `/Library/Fonts/TANGENTA`, les modèles de documents et les modèles d'IA dans `/Library/Application Support/Tangenta`.

### Debian et Ubuntu

Il existe un paquet programme pour chacune des versions Debian 12, Debian 13, Ubuntu 24.04 et Ubuntu 26.04, ainsi que des paquets complémentaires communs : les modèles par langue (`tangenta-templates-de`, `tangenta-templates-en`, `tangenta-templates-fr`, `tangenta-templates-it`), `tangenta-fonts` et `tangenta-models`. Qt 6.10 est inclus dans le paquet programme. Placez les paquets dans un même dossier et installez-les dans un terminal, par exemple avec les modèles allemands :

```sh
sudo apt install ./tangenta_0.95-1~debian13_amd64.deb ./tangenta-templates-de_0.95-1_all.deb \
     ./tangenta-fonts_0.95-1_all.deb ./tangenta-models_0.95-1_all.deb
```

Omettez les compléments dont vous ne voulez pas. Plusieurs langues de modèles peuvent être installées côte à côte ; TANGENTA affiche les modèles dans la langue de l'interface (sinon en anglais). Désinstaller : `sudo apt remove tangenta tangenta-templates-de tangenta-fonts tangenta-models`

Jusqu'à la version 0.94, il existait un seul paquet `tangenta-templates` avec les modèles allemands. Lors d'une mise à jour (`apt upgrade`), le paquet de transition vide du même nom installe les modèles allemands comme auparavant ; vous pouvez ensuite le supprimer.

### Fedora, AlmaLinux, Rocky Linux, RHEL et openSUSE

Il existe un paquet programme pour chacun des systèmes Fedora 43 (`fc43`), AlmaLinux, Rocky Linux et RHEL 9 et 10 (`el9`, `el10`), openSUSE Tumbleweed (`suse.tw`) et openSUSE Leap 16 (`suse.lp160`), ainsi que les mêmes paquets complémentaires que pour Debian (`tangenta-templates-de`, `-en`, `-fr`, `-it`, `tangenta-fonts`, `tangenta-models`) :

```sh
sudo dnf install ./tangenta-0.95-1.fc43.x86_64.rpm ./tangenta-templates-de-0.95-1.noarch.rpm \
     ./tangenta-fonts-0.95-1.noarch.rpm ./tangenta-models-0.95-1.noarch.rpm
```

Sous openSUSE, utilisez `sudo zypper install` avec les mêmes fichiers. Désinstaller : `sudo dnf remove tangenta` ou `sudo zypper remove tangenta` (et de même pour les paquets complémentaires).

Depuis un dépôt de paquets, dnf et zypper choisissent eux-mêmes la langue des modèles : dnf installe les modèles de chaque langue dont le pack de langue (`langpacks-de`, etc.) est présent sur le système, zypper ceux des langues du système et, en plus, les modèles anglais. Une mise à jour depuis la version 0.94 conserve les modèles allemands à leur nouvel emplacement.

### Autres systèmes Linux (Flatpak)

Pour Arch, Mint et tous les autres systèmes disposant de Flatpak. Les modèles (dans les quatre langues), les polices et le transfert de style sont inclus dans le paquet ; les polices ne sont visibles que pour TANGENTA. Il existe deux paquets ; installez l'un ou l'autre :

| Fichier | Contenu |
|---|---|
| `TANGENTA-0.95-x86_64.flatpak` | télécharge les autres modèles d'IA depuis Internet en cas de besoin |
| `TANGENTA-0.95-x86_64-models.flatpak` | avec tous les modèles d'IA, sans connexion Internet |

Lors de l'installation, Flatpak récupère le runtime KDE (Qt 6.10) sur Flathub.

```sh
flatpak install --user TANGENTA-0.95-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

La façon dont le service informatique définit un dossier de modèles partagé sous Linux et macOS est décrite sous [Dossiers de modèles](12-dateien.md#template-folders-linux-mac).

> **Astuce :** Pour vérifier que les fichiers téléchargés n'ont pas été modifiés, utilisez le fichier de sommes de contrôle `SHA256SUMS-0.95.txt` : `sha256sum --ignore-missing -c SHA256SUMS-0.95.txt`

## Le premier démarrage {#first-start}

Au démarrage, TANGENTA affiche brièvement un écran de démarrage avec le numéro de version. La fenêtre principale s'ouvre ensuite avec un document A4 vide au format portrait.

L'interface suit la langue de votre système. Pour choisir une autre langue, utilisez **Affichage > Langue** ; le changement prend effet au prochain démarrage (voir [Personnalisation](13-anpassen.md)).

Ce qui se passe au démarrage se règle sous **Outils > Options > Espace de travail > Général**, dans le champ « Au démarrage de TANGENTA : » :

| Réglage | Effet |
|---|---|
| Nouveau document | document vide (par défaut) |
| Nouveau document à partir d'un modèle | affiche la boîte de dialogue des modèles et ouvre le modèle choisi comme nouveau document sans titre |
| Ouvrir un document | affiche la boîte de dialogue Ouvrir |
| Ouvrir le dernier document modifié | ouvre le dernier fichier enregistré ou ouvert |
| Rien / Écran d'accueil | page d'accueil sans document : **Nouveau document**, **Ouvrir** et les fichiers ouverts récemment |

Si vous ouvrez un fichier en double-cliquant dessus dans l'Explorateur, TANGENTA affiche le nom du fichier et la progression jusqu'à la fin du chargement, jamais une page vide.

<!-- Image: main window right after the first start -->

Pour une vue d'ensemble des menus, des barres et des menus fixes, voir le chapitre [L'interface](02-oberflaeche.md).

## Créer un nouveau document {#dlg-new-document}

Choisissez **Fichier > Nouveau** (`Ctrl+N`). TANGENTA crée un nouveau document avec une page A4 dans sa propre fenêtre de document.

Si vous souhaitez choisir le format et le nombre de pages lors de la création du document, activez l'option « Afficher la boîte de dialogue « Nouveau document » » sous **Outils > Options > Espace de travail > Général**. **Fichier > Nouveau** ouvre alors la boîte de dialogue « Créer un nouveau document » :

| Champ | Signification |
|---|---|
| Format de page | A3, A4, A5, A6, Letter, Legal ou Personnalisé |
| Largeur, Hauteur | format de la page en mm ; les champs calculent (`297/2`) |
| Paysage | intervertit la largeur et la hauteur |
| Nombre de pages | nombre de pages du nouveau document |
| Affichage des pages | **Affichage page par page**, **Affichage multipage** (toutes les pages côte à côte) ou **Vue livre (livre, brochure)** (doubles pages comme une brochure ouverte, voir [Vue livre](11-seiten-ebenen.md#book-view)) |
| Toujours afficher cette boîte de dialogue | si cette option est désactivée, la boîte de dialogue n'apparaît plus la fois suivante |

## Modifier le format de page

Vous pouvez modifier le format de page à tout moment dans la barre de propriétés :

1. Choisissez l'outil Sélecteur et cliquez sur une zone vide afin que rien ne soit sélectionné.
2. La barre de propriétés affiche maintenant les champs de la page : « Format de papier », « Largeur de la page », « Hauteur de la page », les boutons « Portrait » et « Paysage », ainsi que « Toutes les pages » ou « Page active ».
3. Choisissez un format ou saisissez la largeur et la hauteur, puis confirmez avec `Enter`. La page s'agrandit ou se réduit de la même façon de tous les côtés ; le contenu reste au milieu.

Dans le même état, définissez sous « Unités : » l'unité de mesure des règles et de tous les champs de longueur. Si vous saisissez une unité dans un champ de longueur (`10 pt`, `2 in`, `3 cm`), TANGENTA convertit la valeur.

Autres possibilités :

- **Mise en page > Changer l'orientation de la page** fait passer la page active du format portrait au format paysage et inversement.
- **Outils > Options > Document > Format de page** contient le format, l'orientation, le fond perdu et la résolution.

Pour en savoir plus sur les pages, voir le chapitre [Pages et calques](11-seiten-ebenen.md#pages).

## Dessiner votre première forme

1. Appuyez sur `F6` ou cliquez sur le rectangle dans la boîte à outils à gauche.
2. Maintenez le bouton de la souris enfoncé et tracez un rectangle sur la page.
    - Avec `Ctrl`, vous obtenez un carré.
    - Avec `Shift`, le rectangle s'agrandit à partir du centre.
3. Relâchez le bouton de la souris. Le rectangle reste sélectionné.
4. Cliquez avec le bouton gauche sur une nuance de la palette de couleurs, sur le bord droit : le rectangle reçoit ce remplissage.
5. Cliquez avec le bouton droit sur une nuance : cela modifie la couleur du contour.
6. Appuyez sur `Space` pour passer à l'outil Sélecteur. Vous pouvez maintenant déplacer le rectangle ou le mettre à l'échelle avec les poignées. Une nouvelle pression sur `Space` vous ramène à l'outil Rectangle.

Utilisez `F7` pour dessiner des ellipses, `Y` pour les polygones et `F5` pour le dessin à main levée. Le chapitre [Outils](03-werkzeuge.md) explique tous les outils.

<!-- Image: rectangle with selection handles, color palette next to it -->

[Vidéo : Les bases de TANGENTA pour débutants – tous les outils importants en un cours](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## Enregistrer

TANGENTA enregistre les dessins dans son propre format « Document TANGENTA » avec l'extension `.vek`.

1. Choisissez **Fichier > Enregistrer** (`Ctrl+S`).
2. Lors du premier enregistrement, TANGENTA demande un dossier et un nom de fichier. L'extension `.vek` est ajoutée si vous n'en saisissez pas.
3. Ensuite, `Ctrl+S` enregistre dans le même fichier sans poser de question. La barre d'état indique « Enregistré : … ».

Utilisez **Fichier > Enregistrer sous …** (sous Linux et macOS `Ctrl+Shift+S`) pour enregistrer sous un nouveau nom ou à un autre emplacement.

### Copies de sauvegarde

TANGENTA protège votre travail de deux façons. Vous réglez les deux sous **Outils > Options > Espace de travail > Enregistrer**.

- **Créer une copie de sauvegarde à l'enregistrement** (activé) : avant d'écraser le fichier, TANGENTA place la version précédente sous le nom `Backup_of_<file name>` dans le même dossier.
- **Sauvegarder automatiquement** (activé, toutes les 20 minutes) : les documents modifiés sont enregistrés sous `AutoBackup_of_<name>.vek`, par défaut dans le dossier temporaire de l'utilisateur. Sous « Dossier par défaut : », vous pouvez choisir un dossier précis à la place.

> **Astuce :** Pour créer d'autres formats comme PDF, SVG ou PNG, utilisez **Fichier > Exporter …** (`Ctrl+E`). Voir [Fichiers](12-dateien.md).

## Ouvrir

1. Choisissez **Fichier > Ouvrir …** (`Ctrl+O`).
2. Choisissez le fichier. La liste « Tous les fichiers pris en charge » affiche les documents TANGENTA, les dessins d'autres programmes (CDR, CMX), PDF et Illustrator, SVG, PostScript et DXF, ainsi que les images.

Chaque fichier ouvert apparaît dans sa propre fenêtre de document. Si le document actif est encore vide et non modifié, le fichier ouvert le remplace. Pour passer d'un document ouvert à l'autre, utilisez `Ctrl+F6` ou le menu **Fenêtre** (voir [Plusieurs documents](02-oberflaeche.md#windows)).

- Si vous ouvrez un fichier image, TANGENTA crée un nouveau document et y place l'image.
- Les formats externes comme CDR, PDF ou SVG sont convertis en objets modifiables. Chaque page du fichier devient une page du document. S'il manque des polices, TANGENTA demande comment les remplacer.
- Utilisez **Fichier > Importer …** (`Ctrl+I`) pour placer des images et des graphiques vectoriels dans le document actif au lieu d'en ouvrir un nouveau.
- Vous pouvez glisser des images depuis le gestionnaire de fichiers ou le navigateur directement sur la zone de dessin.

Sous Windows, vous pouvez associer les fichiers `.vek` à TANGENTA afin qu'ils s'ouvrent par un double-clic : **Outils > Options > Global > Filtres > Associer**.

Pour en savoir plus sur les formats, l'importation et l'exportation, voir le chapitre [Fichiers](12-dateien.md#formats).

## Modifier dans ThurWiki ou sur un serveur SharePoint {#remote}

TANGENTA peut modifier un dessin directement depuis **ThurWiki**, depuis un **serveur SharePoint interne** ou un autre espace de stockage WebDAV, puis l'y réenregistrer – comme Word et Excel.

- **Depuis ThurWiki** : dans la bibliothèque, choisissez **Modifier dans TANGENTA** sur le document. La première fois, le navigateur demande s'il peut ouvrir TANGENTA.
- **Avec l'adresse** : **Fichier > Ouvrir depuis une adresse …** et collez l'adresse du document (par exemple copiée depuis SharePoint).

Pendant que vous travaillez, le dessin est **verrouillé** pour les autres ; la barre de titre affiche le serveur. **Enregistrer** (Ctrl+S) le réenregistre sur le serveur ; dans ThurWiki, chaque enregistrement crée une nouvelle version (« Enregistré avec TANGENTA »). Lorsque vous le fermez, TANGENTA libère le verrou.

- **Connexion** : sur le réseau de l'entreprise, TANGENTA se connecte généralement automatiquement au serveur SharePoint avec votre compte Windows. Sinon, il demande un nom d'utilisateur et un mot de passe (voir ci-dessous).
- **Si quelqu'un d'autre modifie** le dessin, TANGENTA propose de l'ouvrir en lecture seule. Conservez vos modifications avec **Enregistrer sous** dans un fichier séparé.
- **Enregistrer sous** fait du dessin un fichier séparé sur votre ordinateur et libère le verrou sur le serveur.
- **Fichiers récents** affiche l'adresse ; un clic dessus rouvre le dessin depuis le serveur.

### Se connecter {#dlg-remote-login}

Si le serveur exige une connexion, TANGENTA ouvre la boîte de dialogue **Se connecter**. En haut figure le serveur qui le demande et pour quel dessin.

| Champ | Effet |
|---|---|
| **Utilisateur :** | votre nom d'utilisateur sur le serveur |
| **Mot de passe :** | le mot de passe. Pour ThurWiki : votre nom d'utilisateur et un **mot de passe d'application** issu de votre profil, pas le mot de passe de votre compte |
| **Mémoriser la connexion sur cet ordinateur** | enregistre l'utilisateur et le mot de passe dans le Gestionnaire d'identification de Windows ; la fois suivante, TANGENTA ne les demande plus |

**Se connecter** envoie les indications. Si elles étaient fausses, la boîte de dialogue s'ouvre à nouveau avec le message « L’utilisateur ou le mot de passe était incorrect. ».

## Annuler

- **Édition > Annuler** (`Ctrl+Z`) annule la dernière étape. L'élément de menu nomme l'étape, par exemple « Annuler : Remplissage ».
- `Ctrl+Shift+Z` rétablit l'étape annulée (deuxième élément du menu **Édition**).
- **Édition > Répéter** (`Ctrl+R`) applique à nouveau la dernière commande à la sélection actuelle.

Vous trouvez aussi les boutons Annuler et Rétablir dans la barre d'outils standard. Pour définir le nombre d'étapes que TANGENTA conserve, utilisez le champ « Normal : » sous **Outils > Options > Espace de travail > Général** (par défaut : 150).

> **Astuce :** Tout ce que l'Assistant IA modifie dans une réponse ou ce qu'un script fait en une exécution est annulé par un seul `Ctrl+Z`.

## Fermer un document et quitter

- **Fichier > Fermer** (`Ctrl+F4`) ferme le document actif, **Fichier > Fermer tout** ferme tous les documents.
- Une fois le dernier document fermé, TANGENTA affiche la page d'accueil : **Nouveau document**, **Ouvrir**, **Premiers pas**, **Vidéos tutoriels** et les fichiers ouverts récemment, sur lesquels il suffit de cliquer. Vous pouvez aussi glisser des fichiers sur cette zone. Les outils, les barres et les menus fixes réapparaissent dès qu'un document est ouvert.
- **Fichier > Quitter** (`Alt+F4`) quitte TANGENTA.

Si un document contient des modifications non enregistrées, TANGENTA demande d'abord : « Le document a été modifié. Enregistrer les modifications ? » Choisissez Enregistrer, Ignorer ou Annuler.
