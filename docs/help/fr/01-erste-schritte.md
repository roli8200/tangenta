# Premiers pas

Ce chapitre vous accompagne de l'installation jusqu'à votre premier dessin enregistré : installer TANGENTA, créer un document, dessiner une forme, l'enregistrer, la rouvrir et annuler des étapes.

## Installation

Vous trouverez les paquets d'installation sur la page de téléchargement (https://tangenta.ch/download.html) et sur GitHub (https://github.com/roli8200/tangenta/releases/latest). Dans les exemples suivants, `0.95` représente le numéro de version ; utilisez le numéro de votre fichier.

Sur chaque système, TANGENTA est livré avec trois compléments que vous pouvez installer ou laisser de côté :

| Complément | Contenu |
|---|---|
| Modèles | 306 modèles de flyers, cartes, calendriers, lettres et plus encore, chacun en allemand, en anglais, en français et en italien ; vous installez une ou plusieurs langues (voir [Modèles](12-dateien.md#templates)) |
| Polices | 226 familles de polices libres utilisées par les modèles ; sous Windows, vous les choisissez dès le setup, et le setup les installe directement dans Windows |
| Modèles d'IA | modèles pour « Détourer l'image », les styles de dessin et « Augmenter la résolution avec l’IA » ; sans eux, TANGENTA les télécharge depuis Internet lors de leur première utilisation |

Le transfert de style fait toujours partie du programme.

### Windows 10 et 11 {#setup-windows}

| Fichier | Utilisation |
|---|---|
| `TANGENTA-0.95-x64-setup.exe` | Setup avec un assistant ; télécharge les modèles d'IA pendant l'installation |
| `TANGENTA-0.95-x64-setup-offline.exe` | la même chose avec les modèles d'IA intégrés, sans connexion Internet |
| `TANGENTA-0.95-x64.msi` | Déploiement en réseau, par exemple via GPO, Intune ou un script ; contient les modèles d'IA |

1. Téléchargez `TANGENTA-0.95-x64-setup.exe` et double-cliquez sur le fichier.
2. Suivez les pages du setup (voir ci-dessous). Windows demande une fois les droits d'administrateur au début de l'installation.
3. À la fin, laissez **Démarrer TANGENTA** activé, ou lancez TANGENTA plus tard depuis le menu Démarrer.

Les paquets ne sont pas encore signés. Si Windows affiche le message « Windows a protégé votre ordinateur », cliquez sur **Informations complémentaires**, puis sur **Exécuter quand même**.

Le setup associe les dessins `.vek` et les modèles `.vte` à TANGENTA. L'Explorateur affiche les deux sous forme de **miniatures** et dans le **volet de visualisation** (dans l'Explorateur `Alt+P`) ; vous reconnaissez ainsi un dessin sans l'ouvrir.

#### Les pages du setup

1. **Licence :** TANGENTA est un logiciel libre sous licence GNU General Public License, version 3. Vous pouvez utiliser le programme à toutes fins, le redistribuer et le modifier. Cochez **J’ai lu les conditions de la licence** et cliquez sur **Suivant**. Vous n'avez rien à accepter : la GPL règle uniquement les conditions auxquelles vous pouvez redistribuer et modifier TANGENTA.
2. **Comment souhaitez-vous installer TANGENTA ?** Choisissez **Installation standard** (recommandée) ou **Installation personnalisée …**. En dessous figurent l'espace nécessaire au programme, aux modèles d'IA, aux polices et aux modèles, ainsi que l'espace libre sur le lecteur.
3. **Installation personnalisée** (uniquement si vous l'avez choisie) : les onglets **Modèles d’IA**, **Polices** et **Langues et gabarits**, voir ci-dessous.
4. **Dossier de destination et options :** **Installer dans :** (par défaut `C:\Program Files\TANGENTA` ; **Parcourir …** permet de choisir un autre dossier), **Raccourci sur le Bureau**, **Ouvrir les dessins (.vek) et gabarits (.vte) avec TANGENTA**, **Conserver les fichiers d'installation pour des modifications ultérieures** (avec la taille en Mo, voir ci-dessous) et **Rechercher automatiquement les nouvelles versions** (activé par défaut, voir [Nouvelles versions](#setup-updatecheck)).
5. **Installation :** une série d'images montre ce que TANGENTA sait faire ; les points en dessous permettent de les faire défiler vous-même. Plus bas figurent le fichier en cours d'installation (« Installation : … », « Installation de la police : … », « Téléchargement : … ») et une barre avec le pourcentage. **Annuler** annule toutes les modifications.
6. **Terminé :** **Démarrer TANGENTA** lance le programme avec vos droits normaux, **Voir les tutoriels vidéo** ouvre les tutoriels.

L'**installation standard** comprend :

| Élément | Ce qui est installé |
|---|---|
| Programme | dans `C:\Program Files\TANGENTA` |
| Modèles d'IA | tous ; le setup les télécharge pendant l'installation (le setup « offline » les contient déjà) et vérifie chaque fichier à l'aide de sa somme de contrôle |
| Polices | les 226 familles, dans Windows (`C:\Windows\Fonts`), pour tous les programmes, par exemple aussi pour Word |
| Modèles | dans la langue d'affichage de Windows : allemand, français ou italien, et anglais pour toute autre langue ; pour tous les utilisateurs sous `C:\ProgramData\Tangenta\Vorlagen` |
| DirectML pour la carte graphique | uniquement avec une carte graphique : le setup télécharge `DirectML.dll` de Microsoft (environ 9 Mo) depuis nuget.org, voir [DirectML](#setup-directml) |

#### Installation personnalisée : modèles d'IA, polices, gabarits {#setup-custom}

Dans le setup, les modèles de documents s'appellent « gabarits », pour les distinguer des modèles d'IA. Chaque onglet comporte en bas les boutons **Tout**, **Aucun** et **Recommandés**. En bas à droite figurent l'espace nécessaire à la sélection sur le lecteur de destination et l'espace libre. **Réinitialiser** (en bas à gauche) rétablit la sélection de l'installation standard ou, avec **Modifier**, la sélection actuellement installée.

| Onglet | Contenu | Recommandés |
|---|---|---|
| **Modèles d’IA** | chaque modèle d'IA avec **Modèle**, **Usage**, **Licence** et **Taille**. Les modèles s'exécutent sur votre ordinateur sans envoyer de données. Le transfert de style est « toujours inclus ». Avec une carte graphique, **Utiliser la carte graphique : télécharger DirectML de Microsoft** figure en dessous (voir [DirectML](#setup-directml)). | tous les modèles |
| **Polices** | les familles de polices par groupes (Sans empattement, Avec empattement, Titres et affiches, Manuscrites et pinceau, Techniques et machine à écrire, Décoratives, Historiques). Chaque nom est affiché dans sa propre police ; l'info-bulle indique la licence et les styles. **Rechercher …** trouve une famille. | une trentaine de familles populaires de tous les groupes |
| **Langues et gabarits** | en haut les **Langues du programme** (Deutsch est toujours incluse, plus English, Français, Italiano, Español, Português, 简体中文 ; environ 6 Mo au total), en dessous, séparées de celles-ci, les **Langues des gabarits** (Deutsch, English, Français, Italiano) et les **Catégories** avec leur nombre et leur taille. Les deux choix de langue sont indépendants, par exemple le programme en français avec des gabarits allemands et français. | toutes les langues du programme ; gabarits dans la langue de Windows, toutes les catégories |

Le setup installe les polices choisies dans Windows ; elles sont disponibles pour tous les programmes. Les polices non choisies ne sont pas installées, pas même dans le dossier du programme. Si vous ouvrez un modèle qui utilise une telle police, TANGENTA affiche une police semblable. Le setup ne touche pas aux polices déjà présentes sur l'ordinateur par une autre source. Lors de la désinstallation de TANGENTA, ce sont exactement les polices installées par le setup qui sont supprimées.

#### Modifier, réparer ou supprimer plus tard {#setup-maintenance}

Relancez le setup, ou choisissez dans Windows **Paramètres > Applications > TANGENTA > Modifier**. Le setup reconnaît l'installation et demande « Que souhaitez-vous faire ? » :

| Choix | Effet |
|---|---|
| **Mettre à jour vers la version …** | uniquement avec le setup d'une version plus récente : installe celle-ci avec votre sélection actuelle |
| **Modifier** | ajouter ou supprimer des modèles d'IA, des polices et des gabarits, avec les mêmes onglets que pour l'installation personnalisée ; l'option « Conserver les fichiers d'installation » peut aussi être modifiée ici |
| **Réparer** | rétablit les fichiers manquants ou endommagés, y compris les polices. Si Windows garde une police ouverte, le setup demande à la fin : « Veuillez redémarrer l’ordinateur avant d’utiliser TANGENTA. » |
| **Supprimer** | supprime TANGENTA de l'ordinateur. Vos dessins et paramètres sont conservés. |

Si une version plus récente est déjà installée, le setup l'indique et ne modifie rien.

**Conserver les fichiers d'installation pour des modifications ultérieures :** activée (par défaut), cette option fait conserver au setup une copie de lui-même dans `C:\ProgramData\TANGENTA-Setup`. Désactivée, elle économise cet espace. Dans ce cas :

- **Supprimer** fonctionne toujours, aussi via **Paramètres > Applications** ; Windows n'a pas besoin du setup pour cela.
- **Modifier** et **Réparer** ont besoin du setup de la version installée. TANGENTA le demande : choisissez **Choisir le fichier d'installation …** (par exemple dans le dossier « Téléchargements ») ou laissez-le télécharger. Le fichier est vérifié à l'aide de sa somme de contrôle (SHA-256) ; TANGENTA refuse tout autre fichier.

> **Astuce :** Vous modifiez aussi plus tard les polices que Windows met à disposition avec **Modifier**, onglet **Polices**. Dans le programme, **Outils > Installer des polices …** y mène directement avec **Ouvrir le programme d’installation**.

#### Nouvelles versions {#setup-updatecheck}

TANGENTA ne recherche de lui-même de nouvelles versions que si vous le souhaitez. Le setup le demande sur la page **Dossier de destination et options** : **Rechercher automatiquement les nouvelles versions** (activé par défaut). Si l'option est activée, TANGENTA demande à GitHub (`api.github.com`) après chaque démarrage s'il existe une version plus récente ; seule la version du programme est envoyée. Vous pouvez modifier ce choix plus tard sous **Outils > Options > Espace de travail > Général** (« Rechercher les nouvelles versions au démarrage »). Avec le MSI, vous le choisissez avec `UPDATECHECK=0` ou `1`.

Sans ce choix (version portable, macOS, Linux ou installation antérieure à 0.95), TANGENTA pose la question une fois après le premier démarrage : « Rechercher automatiquement les nouvelles versions ? » avec **Oui** et **Non**. Tant que vous n'avez pas répondu, TANGENTA ne recherche rien. **Aide > Rechercher une nouvelle version …** fonctionne toujours.

#### DirectML pour la carte graphique {#setup-directml}

Sous Windows, les modèles d'IA calculent le plus vite avec **DirectML** de Microsoft. `DirectML.dll` est soumis à une licence de Microsoft et n'est pas open source ; c'est pourquoi il n'est pas inclus dans le paquet. Avec une carte graphique, le setup le télécharge pendant l'installation depuis nuget.org, à partir du paquet « Microsoft.AI.DirectML » 1.15.4 : uniquement le fichier lui-même (environ 9 Mo), vérifié à l'aide de sa somme de contrôle (SHA-256), et le place à côté du programme avec le texte de licence de Microsoft (`DirectML-LICENSE.txt`). En cas d'échec, l'installation se poursuit quand même.

Sans DirectML, les modèles calculent avec **WebGPU** sur la carte graphique ou sur le processeur. Si DirectML manque (setup « offline », MSI sans Internet), TANGENTA propose une fois de le télécharger lors du premier calcul sur la carte graphique, et indique auparavant ce qu'il télécharge et d'où. Le MSI télécharge lui-même DirectML avec `DIRECTML=1` (par défaut) ; `DIRECTML=0` l'omet. Lors de la désinstallation de TANGENTA, le fichier téléchargé est également supprimé.

#### Installation silencieuse pour les administrateurs {#setup-silent}

| Tâche | Commande |
|---|---|
| Setup, sans questions | `TANGENTA-0.95-x64-setup.exe /quiet` |
| Setup avec affichage de la progression uniquement | `TANGENTA-0.95-x64-setup.exe /passive` |
| Dossier cible et raccourci sur le bureau | `TANGENTA-0.95-x64-setup.exe /quiet INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| sans modèles de dessin ni de détourage | `TANGENTA-0.95-x64-setup.exe /quiet InstallDrawingModels=0 InstallMattingModel=0` |
| uniquement les polices recommandées | `TANGENTA-0.95-x64-setup.exe /quiet FONTS=Recommended` |
| modèles dans toutes les langues | `TANGENTA-0.95-x64-setup.exe /quiet TEMPLATELANG=All` |
| programme seulement en allemand et en français, gabarits allemands et français | `TANGENTA-0.95-x64-setup.exe /quiet UILANG=fr TEMPLATELANG=de,fr` |
| pour une école : « Simple », sans question | `TANGENTA-0.95-x64-setup.exe /quiet PERSPECTIVE=Simple ASKPERSPECTIVE=0` |
| Désinstaller le setup | `TANGENTA-0.95-x64-setup.exe /uninstall /quiet` |
| MSI, sans questions | `msiexec /i TANGENTA-0.95-x64.msi /qn` |
| MSI avec dossier cible | `msiexec /i TANGENTA-0.95-x64.msi /qn INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| MSI sans modèles d'IA | `msiexec /i TANGENTA-0.95-x64.msi /qn MODELS=None` |
| MSI sans recherche de nouvelles versions et sans DirectML | `msiexec /i TANGENTA-0.95-x64.msi /qn UPDATECHECK=0 DIRECTML=0` |
| MSI avec les modèles français et italiens | `msiexec /i TANGENTA-0.95-x64.msi /qn TEMPLATELANG=fr,it` |
| MSI avec le programme seulement en allemand et en anglais | `msiexec /i TANGENTA-0.95-x64.msi /qn UILANG=en` |
| MSI avec fichier journal | `msiexec /i TANGENTA-0.95-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Désinstaller le MSI | `msiexec /x TANGENTA-0.95-x64.msi /qn` |

Autres options du setup : `/lang 1033` choisit la langue du setup (1031 allemand, 1033 anglais, 1036 français, 1040 italien, 3082 espagnol, 2070 portugais, 2052 chinois) ; `--modify`, `--repair` et `--uninstall` démarrent directement avec ce choix. Le setup accepte toutes les propriétés du tableau ci-dessous et transmet telle quelle au MSI toute autre `PROPRIETE=valeur`. Le setup comprend aussi les propriétés du tableau écrites en minuscules (`InstallFolder` = `INSTALLFOLDER`) ; écrivez en majuscules les propriétés que seul le MSI connaît.

| Propriété | Valeurs | Par défaut |
|---|---|---|
| `INSTALLFOLDER` | dossier cible | `C:\Program Files\TANGENTA` |
| `DESKTOPSHORTCUT` | `1` crée un raccourci sur le bureau | `0` |
| `ASSOCIATE` | `0` : ne pas associer `.vek` et `.vte` à TANGENTA | `1` |
| `FONTS` | `All`, `None`, `Recommended` (une trentaine de familles populaires), groupes `Sans`, `Serif`, `Display`, `Script`, `Mono`, `Decorative`, `Historic`, noms de familles (`Open Sans,Lora`, aussi mélangés avec des groupes, séparés par `,` ou `;`) ou `@C:\Chemin\polices.txt` (une entrée par ligne) | vide ou `Default` : lors d'une mise à jour, la sélection précédente, sinon toutes |
| `MODELS` | `All`, `None` ou des groupes : `Drawing` (dessin, esquisse et profondeur), `Matting` (détourer l'image), `Upscale` (augmenter la résolution avec l'IA), aussi combinés, comme `Drawing,Matting`. Le transfert de style est toujours inclus. Avec le setup, `InstallDrawingModels=0`, `InstallMattingModel=0` et `InstallUpscaleModels=0` fonctionnent aussi. | `All` |
| `TEMPLATELANG` | `de`, `en`, `fr`, `it`, une liste comme `de,fr`, `All` ou `None` | vide : lors d'une mise à jour, les langues de la version installée, sinon la langue d'affichage de Windows (`de`, `fr`, `it`, et `en` pour toute autre langue) |
| `UILANG` | langues du programme : `en`, `fr`, `it`, `es`, `pt`, `zh`, une liste comme `fr,it`, `All` ou `None` (allemand seulement). L’allemand est toujours inclus : langue source et langue de secours de l’aide. Indépendant de `TEMPLATELANG`. Si la langue choisie par un utilisateur manque, TANGENTA démarre dans la langue de Windows, sinon en anglais, sinon en allemand ; le menu **Langue** n’affiche que les langues installées. | vide : lors d’une mise à jour et avec **Modifier**, la sélection précédente, sinon `All` |
| `TEMPLATECATS` | catégories avec leurs noms de dossier anglais, par exemple `Flyers,Business-Cards,Calendars` ; existent aussi Brochures, Cards, Clubs, Household, Invitations, Labels, Menus, Office, Posters, School, Social-Media et Vouchers-and-Certificates | vide ou `All` : toutes (lors d'une mise à jour, les précédentes) |
| `PERSPECTIVE` | `Simple`, `Advanced`, `Illustrator` ou `InDesign` : perspective dans laquelle TANGENTA démarre pour chaque utilisateur qui n'en a encore utilisé aucune (voir [Deux façons de travailler](21-einfach.md#simple-perspectives) et [Pour ceux qui changent](21-einfach.md#perspective-adobe)) | vide : aucun réglage par défaut |
| `ASKPERSPECTIVE` | `0` ou `1` : valeur par défaut de « Demander la perspective lors de la création et de l’ouverture » | vide : demander |
| `UPDATECHECK` | `1` ou `0` : TANGENTA recherche ou non automatiquement les nouvelles versions après le démarrage (seule la version du programme est envoyée à `api.github.com`) ; TANGENTA ne pose alors plus la question (voir [Nouvelles versions](#setup-updatecheck)) | `1`, lors d'une mise à jour le choix précédent |
| `DIRECTML` | `1` ou `0` : télécharger ou non `DirectML.dll` pour la carte graphique depuis nuget.org (voir [DirectML](#setup-directml)) ; uniquement avec une carte graphique, une erreur n'interrompt pas l'installation | `1` |
| `KEEPSETUP` | setup uniquement : `0` ne conserve aucune copie du setup ; **Modifier** demande alors le setup ou le télécharge | `1` |
| `SETUPURL` | setup uniquement : adresse web (`https://…`) depuis laquelle **Modifier** télécharge le setup en l'absence de copie conservée, par exemple un serveur propre dans le réseau de l'entreprise | la publication de cette version sur GitHub |

Les valeurs choisies sont enregistrées dans `HKLM\Software\TANGENTA` (par exemple `TemplateLanguages`, `UiLanguages`, `TemplateCategories`, `DefaultPerspective`, `AskPerspective`, `UpdateCheck`). Le journal du setup se trouve dans `C:\Windows\Logs\TANGENTA`.

> **Attention :** Si l'installation s'exécute sous le compte système (Intune, stratégie de groupe), c'est la langue de ce compte qui s'applique, en général la langue dans laquelle Windows a été installé. Indiquez-y donc `TEMPLATELANG` explicitement. Une mise à jour depuis la version 0.94 (modèles encore sans dossiers de langue) remplace les anciens modèles fournis ; les fichiers ajoutés par le service informatique sont conservés.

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
sudo apt install ./tangenta_0.95-1.debian13_amd64.deb ./tangenta-templates-de_0.95-1_all.deb \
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

**Simple ou Avancé :** TANGENTA propose deux façons de travailler. « Simple » affiche à gauche une barre avec modèles, formes, texte et photos et, en haut, uniquement l'essentiel ; « Avancé » affiche tous les outils, menus et menus fixes. Vous changez à tout moment en haut à droite, à côté des menus. Lorsque vous créez ou ouvrez un document, TANGENTA demande comment vous souhaitez y travailler. Vous découvrez TANGENTA ? Commencez par « Simple » et lisez le chapitre [Travailler simplement](21-einfach.md).

<!-- Image: main window right after the first start -->

Pour une vue d'ensemble des menus, des barres et des menus fixes, voir le chapitre [L'interface](02-oberflaeche.md).

## Créer un nouveau document {#dlg-new-document}

Choisissez **Fichier > Nouveau** (`Ctrl+N`). TANGENTA crée un nouveau document avec une page A4 dans sa propre fenêtre de document. TANGENTA demande alors si vous souhaitez travailler en « Simple » ou en « Avancé » (voir [La question à la création et à l'ouverture](21-einfach.md#simple-perspectives)).

Pour une affiche, un flyer, une carte de visite ou une publication pour les réseaux sociaux, vous pouvez aussi passer par la [page d'accueil](21-einfach.md#simple-start) : un clic sur un format ou un modèle crée directement le document à la bonne taille.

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
