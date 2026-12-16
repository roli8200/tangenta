# Téléchargement – TANGENTA

> Télécharger TANGENTA : setup, setup hors ligne et MSI pour Windows 10/11, paquet d’installation et image disque pour macOS 13 et plus récent, .deb pour Debian et Ubuntu, .rpm pour Fedora, RHEL et openSUSE, et Flatpak. Gratuit, avec installation silencieuse.

URL: https://tangenta.ch/fr/download.html

Téléchargement · version 0.94

# Télécharger  TANGENTA.

Gratuit pour Windows, macOS et Linux. Tous les paquets se trouvent sur GitHub avec la version actuelle.

### Windows 10 / 11

Setup avec assistant qui télécharge les modèles d’IA pendant l’installation, setup hors ligne avec les modèles intégrés ou MSI avec les modèles pour le déploiement en réseau. Tous installables en silence.

[Télécharger le setup](https://github.com/roli8200/tangenta/releases/download/v0.94/TANGENTA-0.94-x64-setup.exe)

- [Setup hors ligne avec modèles d’IA](https://github.com/roli8200/tangenta/releases/download/v0.94/TANGENTA-0.94-x64-setup-offline.exe)
- [MSI pour le déploiement](https://github.com/roli8200/tangenta/releases/download/v0.94/TANGENTA-0.94-x64.msi)

```
TANGENTA-0.94-x64-setup.exe /quiet
msiexec /i TANGENTA-0.94-x64.msi /qn
```

### macOS 13 ou plus récent

Paquet d’installation pour les Mac avec puce Apple et avec processeur Intel. Vous choisissez les modèles de documents, les polices et les modèles d’IA pendant l’installation.

[Télécharger le paquet d’installation](https://github.com/roli8200/tangenta/releases/download/v0.94/TANGENTA-0.94-macos.pkg)

- [Image disque, programme seul](https://github.com/roli8200/tangenta/releases/download/v0.94/TANGENTA-0.94-macos.dmg)

```
sudo installer -pkg TANGENTA-0.94-macos.pkg -target /
```

### Debian et Ubuntu

Un paquet programme pour chacun de Debian 12, Debian 13, Ubuntu 24.04 et 26.04, avec son propre Qt 6.10, plus trois paquets complémentaires communs.

[Télécharger le .deb (Debian 13)](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta_0.94-1.debian13_amd64.deb)

Programme par système :

- [Debian 12](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta_0.94-1.debian12_amd64.deb)
- [Debian 13](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta_0.94-1.debian13_amd64.deb)
- [Ubuntu 24.04](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta_0.94-1.ubuntu24.04_amd64.deb)
- [Ubuntu 26.04](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta_0.94-1.ubuntu26.04_amd64.deb)

Compléments pour tous :

- [Modèles](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-templates_0.94-1_all.deb)
- [Polices](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-fonts_0.94-1_all.deb)
- [Modèles d’IA](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-models_0.94-1_all.deb)

```
sudo apt install ./tangenta_0.94-1.debian13_amd64.deb ./tangenta-templates_0.94-1_all.deb \
./tangenta-fonts_0.94-1_all.deb ./tangenta-models_0.94-1_all.deb
```

### Fedora, RHEL et openSUSE

Un paquet programme pour chacun de Fedora 43, AlmaLinux, Rocky Linux et RHEL 9 et 10, openSUSE Tumbleweed et Leap 16, plus les trois mêmes paquets complémentaires. Sous openSUSE, installez avec `zypper`.

[Télécharger le .rpm (Fedora 43)](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-0.94-1.fc43.x86_64.rpm)

Programme par système :

- [Fedora 43](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-0.94-1.fc43.x86_64.rpm)
- [AlmaLinux / Rocky / RHEL 9](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-0.94-1.el9.x86_64.rpm)
- [AlmaLinux / Rocky / RHEL 10](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-0.94-1.el10.x86_64.rpm)
- [openSUSE Tumbleweed](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-0.94-1.suse.tw.x86_64.rpm)
- [openSUSE Leap 16](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-0.94-1.suse.lp160.x86_64.rpm)

Compléments pour tous :

- [Modèles](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-templates-0.94-1.noarch.rpm)
- [Polices](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-fonts-0.94-1.noarch.rpm)
- [Modèles d’IA](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-models-0.94-1.noarch.rpm)

```
sudo dnf install ./tangenta-0.94-1.fc43.x86_64.rpm ./tangenta-templates-0.94-1.noarch.rpm \
./tangenta-fonts-0.94-1.noarch.rpm ./tangenta-models-0.94-1.noarch.rpm
```

### Autres systèmes Linux

Flatpak pour Arch, Mint et tous les autres systèmes avec Flatpak, avec modèles, polices et transfert de style. Le runtime vient de Flathub.

[Télécharger le Flatpak](https://github.com/roli8200/tangenta/releases/download/v0.94/TANGENTA-0.94-x86_64.flatpak)

- [Avec tous les modèles d’IA, sans Internet](https://github.com/roli8200/tangenta/releases/download/v0.94/TANGENTA-0.94-x86_64-models.flatpak)

```
flatpak install --user TANGENTA-0.94-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

### GitHub

Tous les paquets se trouvent sur GitHub. Les sommes de contrôle permettent de vérifier les fichiers téléchargés.

[SHA256SUMS-0.94.txt](https://github.com/roli8200/tangenta/releases/download/v0.94/SHA256SUMS-0.94.txt)

- [Tous les fichiers et sommes de contrôle →](https://github.com/roli8200/tangenta/releases/tag/v0.94)

```
sha256sum --ignore-missing -c SHA256SUMS-0.94.txt
```

**01** / Windows

## Installer sous Windows

1. Télécharger **TANGENTA-0.94-x64-setup.exe** et le lancer. Il télécharge les modèles d’IA pendant l’installation ; pour les ordinateurs sans Internet, prenez **TANGENTA-0.94-x64-setup-offline.exe** avec les modèles intégrés.
2. Accepter la licence et choisir **Installer**. Le setup demande les droits d’administrateur et installe pour tous les utilisateurs.
3. À la fin s’ouvre la sélection des polices fournies : cocher les cases, regarder l’aperçu, **Appliquer**. Plus tard via **Outils › Installer des polices**.
4. Ouvrir TANGENTA depuis le menu Démarrer. Les fichiers `.vek` s’ouvrent ensuite d’un double-clic.

Si Windows affiche « Windows a protégé votre ordinateur », cliquez sur **Informations complémentaires**, puis sur **Exécuter quand même**. Les paquets ne sont pas encore signés numériquement.

**02** / Linux

## Installer sous Linux

1. Télécharger le paquet programme pour votre système et les trois paquets complémentaires pour les modèles, les polices et les modèles d’IA.
2. Les installer ensemble dans un terminal : avec `apt` sous Debian et Ubuntu, avec `dnf` sous Fedora, AlmaLinux, Rocky Linux et RHEL, avec `zypper` sous openSUSE (exemples ci-dessous). Omettez de la commande un complément dont vous ne voulez pas.
3. Ouvrir TANGENTA depuis le menu des applications ou taper `tangenta`. Désinstaller avec `sudo apt remove tangenta`, `sudo dnf remove tangenta` ou `sudo zypper remove tangenta`.
4. Autres systèmes : `flatpak install --user TANGENTA-0.94-x86_64.flatpak` ; sans Internet, prenez **TANGENTA-0.94-x86_64-models.flatpak** avec tous les modèles d’IA.

```
# Debian, Ubuntu
sudo apt install ./tangenta_0.94-1.debian13_amd64.deb ./tangenta-templates_0.94-1_all.deb \
./tangenta-fonts_0.94-1_all.deb ./tangenta-models_0.94-1_all.deb

# Fedora, AlmaLinux, Rocky Linux, RHEL
sudo dnf install ./tangenta-0.94-1.el10.x86_64.rpm ./tangenta-templates-0.94-1.noarch.rpm \
./tangenta-fonts-0.94-1.noarch.rpm ./tangenta-models-0.94-1.noarch.rpm

# openSUSE
sudo zypper install ./tangenta-0.94-1.suse.tw.x86_64.rpm ./tangenta-templates-0.94-1.noarch.rpm \
./tangenta-fonts-0.94-1.noarch.rpm ./tangenta-models-0.94-1.noarch.rpm
```

**03** / macOS

## Installer sur Mac

1. Télécharger **TANGENTA-0.94-macos.pkg** et double-cliquer dessus. Sous **Personnaliser**, vous choisissez les modèles, les polices et les modèles d’IA.
2. Programme seul : ouvrir **TANGENTA-0.94-macos.dmg** et glisser TANGENTA dans le dossier **Applications**.
3. Si macOS indique à l’ouverture ou au premier lancement que l’élément ne peut pas être ouvert, ouvrir **Réglages Système › Confidentialité et sécurité** et choisir **Ouvrir quand même** pour TANGENTA.

La version Mac n’est pas encore notariée par Apple et a été moins testée que les versions Windows et Linux ; vos retours sont les bienvenus. L’autorisation fonctionne aussi dans un terminal : `xattr -dr com.apple.quarantine /Applications/TANGENTA.app`

**04** / Configuration requise

## Ce dont votre ordinateur a besoin.

|  | Minimum | Recommandé |
|---|---|---|
| Système | Windows 10 (64 bits), macOS 13, Debian 12, Ubuntu 24.04, Fedora 43, RHEL 9, openSUSE Leap 16 | Windows 11, macOS 15, Debian 13, Ubuntu 26.04, RHEL 10 |
| Processeur | x86-64 avec 2 cœurs ou puce Apple | 4 cœurs ou plus |
| Mémoire | 4 Go | 8 Go |
| Espace disque | 500 Mo pour le programme | 2 Go avec modèles, polices, modèles d’IA et place pour les images |
| Écran | 1366 × 768 | Full HD ou plus |

**05** / Pour l’informatique

## Installation silencieuse.

Pour GPO, Intune, SCCM ou vos propres scripts. Le setup et le MSI s’installent dans `C:\Program Files\TANGENTA` ; une version plus récente remplace l’ancienne. `MODELS` accepte `All`, `None`, `Drawing` et `Matting`, `FONTS` accepte `Default` (en mode silencieux : toutes, tant qu’aucune sélection n’a jamais été faite), `All`, `None`, `Ask` (sélection après l’installation) ou des groupes parmi `Sans,Serif,Display,Script,Mono,Decorative,Historic`.

| Setup silencieux | `TANGENTA-0.94-x64-setup.exe /quiet` |
|---|---|
| Setup avec progression | `TANGENTA-0.94-x64-setup.exe /passive` |
| Setup hors ligne silencieux | `TANGENTA-0.94-x64-setup-offline.exe /quiet` |
| Dossier et raccourci sur le bureau | `TANGENTA-0.94-x64-setup.exe /quiet InstallFolder="D:\Programmes\TANGENTA" DesktopShortcut=1` |
| MSI silencieux | `msiexec /i TANGENTA-0.94-x64.msi /qn` |
| MSI sans modèles d’IA, polices sans empattement et à empattement seulement | `msiexec /i TANGENTA-0.94-x64.msi /qn MODELS=None FONTS=Sans,Serif` |
| MSI avec journal | `msiexec /i TANGENTA-0.94-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Désinstaller | `msiexec /x TANGENTA-0.94-x64.msi /qn` |
| macOS silencieux, toutes les parties | `sudo installer -pkg TANGENTA-0.94-macos.pkg -target /` |

**06** / Nouveautés 0.94

## Documents multilingues, vue livre, 156 modèles.

- Documents multilingues : versions linguistiques par page, traduction par IA, les modifications de l’original sont marquées, langues côte à côte
- Vue livre : le document comme un livret posé sur la table, pages tournées avec le coin corné, feuilles imposées pour la piqûre à cheval
- Documents longs : table des matières avec points de conduite, notes de bas de page, renvois, titres courants, grille de ligne de base et nouvelle boîte de dialogue des styles
- 156 modèles dans 15 catégories avec 226 familles de polices libres et champs de date ; le service informatique peut définir un dossier de modèles partagé
- Les traits artistiques observent avant de dessiner ; crayon, fusain et impressionnisme Monet par transfert de style, Dessiner avec l’IA
- Agrandir l’image avec l’IA, images comme masques, menu fixe Ajustements, coller des cellules depuis Excel ou Calc
- Modifier des documents depuis ThurWiki, SharePoint ou WebDAV et les y réenregistrer, avec verrouillage
- Aide en sept langues ; setup hors ligne, MSI avec modèles d’IA et polices au choix, paquet d’installation pour Mac, RPM pour Fedora, RHEL et openSUSE, Flatpak avec tous les modèles d’IA

**07** / Signature

## Code signing policy

Free code signing provided by [SignPath.io](https://about.signpath.io), certificate by [SignPath Foundation](https://signpath.org).

Les paquets Windows signés (setup, setup hors ligne et MSI) sont compilés à partir du code source public par GitHub Actions, sur des machines de GitHub. Chaque version n’est signée qu’après une validation manuelle ; Windows affiche alors « SignPath Foundation » comme éditeur. Seuls les fichiers propres à TANGENTA sont signés ; les bibliothèques open source fournies restent telles que leurs projets les publient. La version 0.94 n’est pas encore signée.

Rôles : committers et reviewers : [Roland Käser](https://github.com/roli8200). Approvers (validation de chaque signature) : [Roland Käser](https://github.com/roli8200).

**Confidentialité :** après chaque démarrage, TANGENTA demande à GitHub (api.github.com) la dernière version. GitHub reçoit alors le numéro de version du programme et, comme pour toute connexion, votre adresse IP et la langue de votre système. Pour désactiver cette recherche, décochez **Rechercher les nouvelles versions au démarrage** sous **Outils › Options › Espace de travail › Général**. Tout le reste, TANGENTA ne le transmet qu’à votre demande ; la [politique de confidentialité](https://tangenta.ch/fr/privacy.html) énumère ces fonctions et les services concernés.

**08** / Code source

## Vous préférez compiler vous-même ?

Le guide de compilation vous mène pas à pas d’un ordinateur vide à votre propre build, sous Windows et Linux. Il est rédigé en allemand.

```
git clone https://github.com/roli8200/tangenta.git
cd tangenta
make test && make run
```

[Vers le guide de compilation →](https://github.com/roli8200/tangenta/blob/main/BUILD.md)

## À vos crayons.

Gratuit, pour Windows, macOS et Linux, avec IA.

[Télécharger](https://tangenta.ch/fr/download.html) [Voir sur GitHub](https://github.com/roli8200/tangenta)
