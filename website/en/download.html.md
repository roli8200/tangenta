# Download – TANGENTA

> Download TANGENTA: setup, offline setup and MSI for Windows 10/11, installer package and disk image for macOS 13 and newer, .deb for Debian and Ubuntu, .rpm for Fedora, RHEL and openSUSE, and a Flatpak. Free of charge, with silent installation.

URL: https://tangenta.ch/en/download.html

Download · version 0.94

# Download  TANGENTA.

Free of charge for Windows, macOS and Linux. All packages are on GitHub with the current release.

### Windows 10 / 11

Setup with a wizard that downloads the AI models during installation, an offline setup with the models built in, or an MSI with the models for network deployment. All install silently.

[Download setup](https://github.com/roli8200/tangenta/releases/download/v0.94/TANGENTA-0.94-x64-setup.exe)

- [Offline setup with AI models](https://github.com/roli8200/tangenta/releases/download/v0.94/TANGENTA-0.94-x64-setup-offline.exe)
- [MSI for deployment](https://github.com/roli8200/tangenta/releases/download/v0.94/TANGENTA-0.94-x64.msi)

```
TANGENTA-0.94-x64-setup.exe /quiet
msiexec /i TANGENTA-0.94-x64.msi /qn
```

### macOS 13 or newer

Installer package for Macs with Apple silicon and with Intel processors. You choose templates, fonts and AI models while installing.

[Download installer package](https://github.com/roli8200/tangenta/releases/download/v0.94/TANGENTA-0.94-macos.pkg)

- [Disk image, program only](https://github.com/roli8200/tangenta/releases/download/v0.94/TANGENTA-0.94-macos.dmg)

```
sudo installer -pkg TANGENTA-0.94-macos.pkg -target /
```

### Debian and Ubuntu

One program package each for Debian 12, Debian 13, Ubuntu 24.04 and 26.04, with its own Qt 6.10, plus three extra packages for all.

[Download .deb (Debian 13)](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta_0.94-1.debian13_amd64.deb)

Program per system:

- [Debian 12](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta_0.94-1.debian12_amd64.deb)
- [Debian 13](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta_0.94-1.debian13_amd64.deb)
- [Ubuntu 24.04](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta_0.94-1.ubuntu24.04_amd64.deb)
- [Ubuntu 26.04](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta_0.94-1.ubuntu26.04_amd64.deb)

Extra packages for all:

- [Templates](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-templates_0.94-1_all.deb)
- [Fonts](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-fonts_0.94-1_all.deb)
- [AI models](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-models_0.94-1_all.deb)

```
sudo apt install ./tangenta_0.94-1.debian13_amd64.deb ./tangenta-templates_0.94-1_all.deb \
./tangenta-fonts_0.94-1_all.deb ./tangenta-models_0.94-1_all.deb
```

### Fedora, RHEL and openSUSE

One program package each for Fedora 43, AlmaLinux, Rocky Linux and RHEL 9 and 10, and openSUSE Tumbleweed and Leap 16, plus the same three extra packages. On openSUSE, install with `zypper`.

[Download .rpm (Fedora 43)](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-0.94-1.fc43.x86_64.rpm)

Program per system:

- [Fedora 43](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-0.94-1.fc43.x86_64.rpm)
- [AlmaLinux / Rocky / RHEL 9](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-0.94-1.el9.x86_64.rpm)
- [AlmaLinux / Rocky / RHEL 10](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-0.94-1.el10.x86_64.rpm)
- [openSUSE Tumbleweed](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-0.94-1.suse.tw.x86_64.rpm)
- [openSUSE Leap 16](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-0.94-1.suse.lp160.x86_64.rpm)

Extra packages for all:

- [Templates](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-templates-0.94-1.noarch.rpm)
- [Fonts](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-fonts-0.94-1.noarch.rpm)
- [AI models](https://github.com/roli8200/tangenta/releases/download/v0.94/tangenta-models-0.94-1.noarch.rpm)

```
sudo dnf install ./tangenta-0.94-1.fc43.x86_64.rpm ./tangenta-templates-0.94-1.noarch.rpm \
./tangenta-fonts-0.94-1.noarch.rpm ./tangenta-models-0.94-1.noarch.rpm
```

### Other Linux systems

Flatpak for Arch, Mint and every other system with Flatpak, with templates, fonts and style transfer. The runtime comes from Flathub.

[Download Flatpak](https://github.com/roli8200/tangenta/releases/download/v0.94/TANGENTA-0.94-x86_64.flatpak)

- [With all AI models, for offline use](https://github.com/roli8200/tangenta/releases/download/v0.94/TANGENTA-0.94-x86_64-models.flatpak)

```
flatpak install --user TANGENTA-0.94-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

### GitHub

All packages are on GitHub. Use the checksums to verify your downloads.

[SHA256SUMS-0.94.txt](https://github.com/roli8200/tangenta/releases/download/v0.94/SHA256SUMS-0.94.txt)

- [All files and checksums →](https://github.com/roli8200/tangenta/releases/tag/v0.94)

```
sha256sum --ignore-missing -c SHA256SUMS-0.94.txt
```

**01** / Windows

## Installing on Windows

1. Download **TANGENTA-0.94-x64-setup.exe** and run it. It downloads the AI models during installation; for computers without internet access, take **TANGENTA-0.94-x64-setup-offline.exe** with the models built in.
2. Accept the licence and choose **Install**. The setup needs administrator rights and installs for all users.
3. At the end, the selection of bundled fonts opens: tick the boxes, look at the preview, **Apply**. Later under **Tools › Install fonts**.
4. Open TANGENTA from the Start menu. From then on, `.vek` files open with a double-click.

If Windows shows “Windows protected your PC”, click **More info** and then **Run anyway**. The packages are not yet digitally signed.

**02** / Linux

## Installing on Linux

1. Download the program package for your system and the three extra packages for templates, fonts and AI models.
2. Install them all together in a terminal: with `apt` on Debian and Ubuntu, with `dnf` on Fedora, AlmaLinux, Rocky Linux and RHEL, with `zypper` on openSUSE (examples below). Leave out any extra you do not want.
3. Open TANGENTA from the application menu or type `tangenta`. Remove it with `sudo apt remove tangenta`, `sudo dnf remove tangenta` or `sudo zypper remove tangenta`.
4. Other systems: `flatpak install --user TANGENTA-0.94-x86_64.flatpak`; without internet access, take **TANGENTA-0.94-x86_64-models.flatpak** with all AI models.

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

## Installing on a Mac

1. Download **TANGENTA-0.94-macos.pkg** and double-click it. Under **Customize** you choose templates, fonts and AI models.
2. Program only: open **TANGENTA-0.94-macos.dmg** and drag TANGENTA into the **Applications** folder.
3. If macOS reports on opening or on first start that it cannot be opened, open **System Settings › Privacy & Security** and choose **Open Anyway** next to TANGENTA.

The Mac version is not yet notarized by Apple and has had less testing than the Windows and Linux versions; feedback is welcome. You can also allow it in a terminal: `xattr -dr com.apple.quarantine /Applications/TANGENTA.app`

**04** / System requirements

## What your computer needs.

|  | Minimum | Recommended |
|---|---|---|
| System | Windows 10 (64-bit), macOS 13, Debian 12, Ubuntu 24.04, Fedora 43, RHEL 9, openSUSE Leap 16 | Windows 11, macOS 15, Debian 13, Ubuntu 26.04, RHEL 10 |
| Processor | x86-64 with 2 cores or Apple silicon | 4 cores or more |
| Memory | 4 GB | 8 GB |
| Disk space | 500 MB for the program | 2 GB with templates, fonts, AI models and room for images |
| Display | 1366 × 768 | Full HD or higher |

**05** / For IT

## Silent installation.

For GPO, Intune, SCCM or your own scripts. Setup and MSI install to `C:\Program Files\TANGENTA`; a newer version replaces an older one. `MODELS` takes `All`, `None`, `Drawing` and `Matting`, `FONTS` takes `Default` (silent: all, as long as no selection has ever been made), `All`, `None`, `Ask` (selection after installation) or groups from `Sans,Serif,Display,Script,Mono,Decorative,Historic`.

| Setup, silent | `TANGENTA-0.94-x64-setup.exe /quiet` |
|---|---|
| Setup with progress | `TANGENTA-0.94-x64-setup.exe /passive` |
| Offline setup, silent | `TANGENTA-0.94-x64-setup-offline.exe /quiet` |
| Folder and desktop shortcut | `TANGENTA-0.94-x64-setup.exe /quiet InstallFolder="D:\Programs\TANGENTA" DesktopShortcut=1` |
| MSI, silent | `msiexec /i TANGENTA-0.94-x64.msi /qn` |
| MSI without AI models, sans and serif fonts only | `msiexec /i TANGENTA-0.94-x64.msi /qn MODELS=None FONTS=Sans,Serif` |
| MSI with log | `msiexec /i TANGENTA-0.94-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Uninstall | `msiexec /x TANGENTA-0.94-x64.msi /qn` |
| macOS, silent, all parts | `sudo installer -pkg TANGENTA-0.94-macos.pkg -target /` |

**06** / New in 0.94

## Multilingual documents, book view, 156 templates.

- Multilingual documents: language versions per page, AI translation, changes in the original are marked, languages side by side
- Book view: the document as a booklet on the table, turn pages with the dog-ear, printer’s spreads for saddle stitching
- Long documents: table of contents with leader dots, footnotes, cross references, running heads, baseline grid and a new style dialog
- 156 templates in 15 categories with 226 free font families and date fields; IT can set a shared template folder
- Artistic strokes look before they draw; pencil, charcoal and Monet impressionism by style transfer, Draw with AI
- Expand image with AI, images as masks, Adjustments docker, paste cells from Excel or Calc
- Edit documents from ThurWiki, SharePoint or WebDAV and save them back, with locking
- Help in seven languages; offline setup, MSI with selectable AI models and fonts, installer package for the Mac, RPM for Fedora, RHEL and openSUSE, Flatpak with all AI models

**07** / Signing

## Code signing policy

Free code signing provided by [SignPath.io](https://about.signpath.io), certificate by [SignPath Foundation](https://signpath.org).

Signed Windows packages (setup, offline setup and MSI) are built from the public source code by GitHub Actions on GitHub-hosted runners. Each release is signed only after a manual approval; Windows then shows “SignPath Foundation” as the publisher. Only TANGENTA’s own files are signed; bundled open source libraries stay as their projects publish them. Version 0.94 is not signed yet.

Team roles: committers and reviewers: [Roland Käser](https://github.com/roli8200). Approvers: [Roland Käser](https://github.com/roli8200).

**Privacy:** After each start, TANGENTA asks GitHub (api.github.com) for the latest version. GitHub receives the program version and, as with any connection, your IP address and your system language. To switch this off, clear **Check for new versions at startup** under **Tools › Options › Workspace › General**. Everything else TANGENTA transfers only when you ask for it; the [privacy policy](https://tangenta.ch/en/privacy.html) lists these features and the services involved.

**08** / Source code

## Prefer to build it yourself?

The build guide takes you step by step from an empty computer to your own build, on Windows and Linux. It is written in German.

```
git clone https://github.com/roli8200/tangenta.git
cd tangenta
make test && make run
```

[Go to the build guide →](https://github.com/roli8200/tangenta/blob/main/BUILD.md)

## Start drawing.

Free of charge, for Windows, macOS and Linux, with AI.

[Download](https://tangenta.ch/en/download.html) [View on GitHub](https://github.com/roli8200/tangenta)
