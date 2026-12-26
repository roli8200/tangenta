# Getting Started

This chapter takes you from installation to your first saved drawing: set up TANGENTA, create a document, draw a shape, save it, open it again, and undo steps.

## Installation

You can find the installation packages on the download page (https://tangenta.ch/download.html) and on GitHub (https://github.com/roli8200/tangenta/releases/latest). In the following examples, `0.95` stands for the version number; use the number of your file.

On every system, TANGENTA comes with three extras that you can install or leave out:

| Extra | Contents |
|---|---|
| Templates | 306 templates for flyers, cards, calendars, letters and more, each in German, English, French and Italian; you install one or more languages (see [Templates](12-dateien.md#templates)) |
| Fonts | 226 free font families used by the templates; on Windows you choose them in the setup, and the setup installs them directly in Windows |
| AI models | models for "Remove background", the drawing styles and "Increase Resolution with AI"; without them TANGENTA downloads them from the internet the first time they are used |

Style transfer is always part of the program.

### Windows 10 and 11 {#setup-windows}

| File | Purpose |
|---|---|
| `TANGENTA-0.95-x64-setup.exe` | Setup with a wizard; downloads the AI models during installation |
| `TANGENTA-0.95-x64-setup-offline.exe` | the same with built-in AI models, no internet needed |
| `TANGENTA-0.95-x64.msi` | Network deployment, for example via GPO, Intune, or a script; contains the AI models |

1. Download `TANGENTA-0.95-x64-setup.exe` and double-click the file.
2. Follow the pages of the setup (see below). Windows asks once for administrator rights when the installation begins.
3. At the end, leave **Start TANGENTA** turned on, or start TANGENTA later from the Start menu.

The packages are not signed yet. If Windows shows the message "Windows protected your PC", click **More info** and then **Run anyway**.

The setup associates `.vek` drawings and `.vte` templates with TANGENTA. Explorer shows both as **thumbnails** and in the **preview pane** (`Alt+P` in Explorer), so you can recognize a drawing without opening it.

#### The pages of the setup

1. **License:** TANGENTA is free software under the GNU General Public License, version 3. You may use the program for any purpose, share it and change it. Check **I have read the license terms** and click **Next**. You do not have to accept anything: the GPL only sets the conditions under which you share and change TANGENTA.
2. **How would you like to install TANGENTA?** Choose **Typical installation** (recommended) or **Custom installation …**. Below the choice you see how much space the program, AI models, fonts and templates need and how much is free on the drive.
3. **Custom installation** (only if chosen): the tabs **Models**, **Fonts** and **Languages and templates**, see below.
4. **Destination folder and options:** **Install to:** (default `C:\Program Files\TANGENTA`; **Browse …** chooses another folder), **Desktop shortcut**, **Open drawings (.vek) and templates (.vte) with TANGENTA**, **Keep setup files for later changes** (with the size in MB, see below) and **Check for new versions automatically** (default on, see [New versions](#setup-updatecheck)).
5. **Installation:** A slideshow shows what TANGENTA can do; use the dots below it to browse yourself. Below that you see the file being installed ("Installing: …", "Installing font: …", "Downloading: …") and a bar with the percentage. **Cancel** undoes all changes.
6. **Finish:** **Start TANGENTA** starts the program with your normal rights, **Watch the video tutorials** opens the tutorials.

**Typical installation** means:

| Part | What is installed |
|---|---|
| Program | in `C:\Program Files\TANGENTA` |
| AI models | all; the setup downloads them during installation (the "offline" setup brings them along) and verifies each file by its checksum |
| Fonts | all 226 families, in Windows (`C:\Windows\Fonts`) for all programs, for example also for Word |
| Templates | in the Windows display language: German, French or Italian, and English for any other language; for all users under `C:\ProgramData\Tangenta\Vorlagen` |
| DirectML for the graphics card | only with a graphics card: the setup downloads Microsoft's `DirectML.dll` (about 9 MB) from nuget.org, see [DirectML](#setup-directml) |

#### Custom installation: Models, Fonts, Templates {#setup-custom}

Each tab has the buttons **All**, **None** and **Recommended** at the bottom. At the bottom right you see how much space the selection needs on the destination drive and how much is free. **Reset** (bottom left) restores the selection of the typical installation, or, with **Change**, the selection that is installed now.

| Tab | Contents | Recommended |
|---|---|---|
| **Models** | every AI model with **Model**, **Used for**, **License** and **Size**. The models run on your computer without sending any data. Style transfer is "always included". With a graphics card, **Use the graphics card: download DirectML from Microsoft** appears below it (see [DirectML](#setup-directml)). | all models |
| **Fonts** | the font families by group (Sans serif, Serif, Display, Script and brush, Monospace and technical, Decorative, Historic). Each name is shown in its own font; the tooltip gives the license and styles. **Search …** finds a family. | about 30 popular families from all groups |
| **Languages and templates** | at the top the **Program languages** (Deutsch is always included, plus English, Français, Italiano, Español, Português, 简体中文; about 6 MB together), below them, separate from these, the **Template languages** (Deutsch, English, Français, Italiano) and the **Categories** with number and size. The two language choices are independent, for example the program in French with German and French templates. | all program languages; templates in the Windows language, all categories |

The setup installs the selected fonts in Windows; they are available to all programs. Fonts that are not selected are not installed, not even in the program folder. If you open a template that uses such a font, TANGENTA shows a similar font instead. The setup leaves fonts that are already on the computer from another source untouched. When you remove TANGENTA, exactly the fonts that the setup installed are removed.

#### Changing, repairing or removing later {#setup-maintenance}

Run the setup again, or choose **Settings > Apps > TANGENTA > Modify** in Windows. The setup detects the installation and asks "What would you like to do?":

| Choice | Effect |
|---|---|
| **Update to version …** | only with the setup of a newer version: installs it with your current selection |
| **Change** | add or remove AI models, fonts and templates, with the same tabs as for the custom installation; the option "Keep setup files" can also be changed here |
| **Repair** | restores missing or damaged files, including the fonts. If Windows is keeping a font open, the setup asks at the end: "Please restart the computer before using TANGENTA." |
| **Remove** | removes TANGENTA from the computer. Your drawings and settings are kept. |

If a newer version is already installed, the setup says so and changes nothing.

**Keep setup files for later changes:** When this is turned on (default), the setup keeps a copy of itself in `C:\ProgramData\TANGENTA-Setup`. When it is turned off, this space is saved. Then:

- **Remove** always works, also via **Settings > Apps**; Windows does not need the setup for it.
- **Change** and **Repair** need the setup of the installed version. TANGENTA asks for it: choose **Choose setup file …** (for example from the "Downloads" folder) or let it download the setup. The file is verified by its checksum (SHA-256); TANGENTA rejects any other file.

> **Tip:** Which fonts Windows provides can also be changed later with **Change**, tab **Fonts**. In the program, **Tools > Install fonts …** takes you there directly with **Open Setup**.

#### New versions {#setup-updatecheck}

TANGENTA only looks for new versions by itself if you want it to. The setup asks on the **Destination folder and options** page: **Check for new versions automatically** (default on). When it is on, TANGENTA asks GitHub (`api.github.com`) after each start whether there is a newer version; only the program version is sent. You can change this later under **Tools > Options > Workspace > General** ("Check for new versions at startup"). With the MSI you choose it with `UPDATECHECK=0` or `1`.

Without this choice (portable version, macOS, Linux or an installation before 0.95), TANGENTA asks once after the first start: "Check for new versions automatically?" with **Yes** and **No**. Until you answer, TANGENTA does not search. **Help > Check for New Version …** always works.

#### DirectML for the graphics card {#setup-directml}

On Windows the AI models compute fastest with **DirectML** from Microsoft. `DirectML.dll` is under a Microsoft license and is not open source, so it is not included in the package. With a graphics card, the setup downloads it from nuget.org during installation, from the package "Microsoft.AI.DirectML" 1.15.4: only the file itself (about 9 MB), verified by its checksum (SHA-256), and places it next to the program together with Microsoft's license text (`DirectML-LICENSE.txt`). If this fails, the installation continues anyway.

Without DirectML, the models compute with **WebGPU** on the graphics card or on the processor. If DirectML is missing (setup "offline", MSI without internet), TANGENTA offers once to download it the first time it computes on the graphics card, and says beforehand what it downloads and from where. The MSI downloads DirectML itself with `DIRECTML=1` (default); `DIRECTML=0` leaves it out. When TANGENTA is removed, the downloaded file is removed too.

#### Silent installation for administrators {#setup-silent}

| Task | Command |
|---|---|
| Setup, no prompts | `TANGENTA-0.95-x64-setup.exe /quiet` |
| Setup with progress display only | `TANGENTA-0.95-x64-setup.exe /passive` |
| Target folder and desktop shortcut | `TANGENTA-0.95-x64-setup.exe /quiet INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| without drawing and background-removal models | `TANGENTA-0.95-x64-setup.exe /quiet InstallDrawingModels=0 InstallMattingModel=0` |
| only the recommended fonts | `TANGENTA-0.95-x64-setup.exe /quiet FONTS=Recommended` |
| templates in all languages | `TANGENTA-0.95-x64-setup.exe /quiet TEMPLATELANG=All` |
| program only in German and French, templates in German and French | `TANGENTA-0.95-x64-setup.exe /quiet UILANG=fr TEMPLATELANG=de,fr` |
| for a school: "Simple", without the question | `TANGENTA-0.95-x64-setup.exe /quiet PERSPECTIVE=Simple ASKPERSPECTIVE=0` |
| Remove setup | `TANGENTA-0.95-x64-setup.exe /uninstall /quiet` |
| MSI, no prompts | `msiexec /i TANGENTA-0.95-x64.msi /qn` |
| MSI with target folder | `msiexec /i TANGENTA-0.95-x64.msi /qn INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| MSI without AI models | `msiexec /i TANGENTA-0.95-x64.msi /qn MODELS=None` |
| MSI without checking for new versions and without DirectML | `msiexec /i TANGENTA-0.95-x64.msi /qn UPDATECHECK=0 DIRECTML=0` |
| MSI with French and Italian templates | `msiexec /i TANGENTA-0.95-x64.msi /qn TEMPLATELANG=fr,it` |
| MSI with the program only in German and English | `msiexec /i TANGENTA-0.95-x64.msi /qn UILANG=en` |
| MSI with log file | `msiexec /i TANGENTA-0.95-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Remove MSI | `msiexec /x TANGENTA-0.95-x64.msi /qn` |

Further switches of the setup: `/lang 1033` selects the language of the setup (1031 German, 1033 English, 1036 French, 1040 Italian, 3082 Spanish, 2070 Portuguese, 2052 Chinese); `--modify`, `--repair` and `--uninstall` start directly with that choice. The setup accepts all properties in the table below and passes any other `PROPERTY=value` unchanged to the MSI. The setup also understands the properties in the table in mixed case (`InstallFolder` = `INSTALLFOLDER`); write properties that only the MSI knows in capitals.

| Property | Values | Default |
|---|---|---|
| `INSTALLFOLDER` | destination folder | `C:\Program Files\TANGENTA` |
| `DESKTOPSHORTCUT` | `1` creates a shortcut on the desktop | `0` |
| `ASSOCIATE` | `0`: do not associate `.vek` and `.vte` with TANGENTA | `1` |
| `FONTS` | `All`, `None`, `Recommended` (about 30 popular families), groups `Sans`, `Serif`, `Display`, `Script`, `Mono`, `Decorative`, `Historic`, names of families (`Open Sans,Lora`, also mixed with groups, separated by `,` or `;`) or `@C:\Path\fonts.txt` (one entry per line) | empty or `Default`: on an update the previous selection, otherwise all |
| `MODELS` | `All`, `None` or groups: `Drawing` (drawing, sketch and depth), `Matting` (remove background), `Upscale` (Increase Resolution with AI), also combined like `Drawing,Matting`. Style transfer is always included. With the setup, `InstallDrawingModels=0`, `InstallMattingModel=0` and `InstallUpscaleModels=0` also work. | `All` |
| `TEMPLATELANG` | `de`, `en`, `fr`, `it`, a list like `de,fr`, `All` or `None` | empty: on an update the languages of the installed version, otherwise the Windows display language (`de`, `fr`, `it`, and `en` for any other language) |
| `UILANG` | program languages: `en`, `fr`, `it`, `es`, `pt`, `zh`, a list like `fr,it`, `All` or `None` (German only). German is always included: source language and fallback of the help. Independent of `TEMPLATELANG`. If a user's chosen language is missing, TANGENTA starts in the Windows language, otherwise English, otherwise German; the **Language** menu shows only the installed languages. | empty: on an update and on **Change** the previous selection, otherwise `All` |
| `TEMPLATECATS` | categories with their English folder names, for example `Flyers,Business-Cards,Calendars`; the others are Brochures, Cards, Clubs, Household, Invitations, Labels, Menus, Office, Posters, School, Social-Media and Vouchers-and-Certificates | empty or `All`: all (on an update the previous ones) |
| `PERSPECTIVE` | `Simple`, `Advanced`, `Illustrator` or `InDesign`: the perspective in which TANGENTA starts for every user who has not used one yet (see [Two ways of working](21-einfach.md#simple-perspectives) and [For Switchers](21-einfach.md#perspective-adobe)) | empty: no default |
| `ASKPERSPECTIVE` | `0` or `1`: default for "Ask for the perspective when creating and opening" | empty: ask |
| `UPDATECHECK` | `1` or `0`: TANGENTA checks for new versions automatically after startup (only the program version goes to `api.github.com`) or does not; TANGENTA then no longer asks (see [New versions](#setup-updatecheck)) | `1`, on an update the previous choice |
| `DIRECTML` | `1` or `0`: download `DirectML.dll` for the graphics card from nuget.org or not (see [DirectML](#setup-directml)); only with a graphics card, an error does not abort the installation | `1` |
| `KEEPSETUP` | setup only: `0` keeps no copy of the setup; **Change** then asks for the setup or downloads it | `1` |
| `SETUPURL` | setup only: web address (`https://…`) from which **Change** downloads the setup when no copy was kept, for example your own server in the company network | the release of this version on GitHub |

The chosen values are stored in `HKLM\Software\TANGENTA` (for example `TemplateLanguages`, `UiLanguages`, `TemplateCategories`, `DefaultPerspective`, `AskPerspective`, `UpdateCheck`). The setup log is in `C:\Windows\Logs\TANGENTA`.

> **Caution:** If the installation runs under the system account (Intune, Group Policy), the language of that account applies, usually the language in which Windows was installed. Specify `TEMPLATELANG` explicitly there. An update from 0.94 (templates still without language folders) replaces the old bundled templates; files added by IT are kept.

### macOS 13 or later

Both files run on Macs with Apple silicon and with Intel processors:

| File | Purpose |
|---|---|
| `TANGENTA-0.95-macos.pkg` | Installer; under **Customize** you choose templates, fonts and AI models |
| `TANGENTA-0.95-macos.dmg` | only the program, to drag into the **Applications** folder |

With the `.pkg`, double-click the file and follow the installer. With the `.dmg`, open the disk image, drag TANGENTA into the **Applications** folder and start it from there.

The Mac version is not notarized by Apple yet. macOS therefore refuses to open it the first time:

1. Open **System Settings > Privacy & Security**.
2. Scroll down and click **Open Anyway** next to the notice about TANGENTA.

Alternatively, remove the quarantine flag in Terminal:

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

Silent installation for IT, with all parts:

```sh
sudo installer -pkg TANGENTA-0.95-macos.pkg -target /
```

The **Templates** part contains all four languages; TANGENTA shows the templates in the language of the user interface. For a selection, write the parts to a file with `installer -showChoiceChangesXML -pkg TANGENTA-0.95-macos.pkg > choices.xml`, adjust it and install with `-applyChoiceChangesXML choices.xml`. The fonts go to `/Library/Fonts/TANGENTA`, templates and models to `/Library/Application Support/Tangenta`.

### Debian and Ubuntu

There is one program package each for Debian 12, Debian 13, Ubuntu 24.04 and Ubuntu 26.04, plus extra packages for all of them: the templates per language (`tangenta-templates-de`, `tangenta-templates-en`, `tangenta-templates-fr`, `tangenta-templates-it`), `tangenta-fonts` and `tangenta-models`. Qt 6.10 is included in the program package. Put the packages in one folder and install them in a terminal, for example with the German templates:

```sh
sudo apt install ./tangenta_0.95-1.debian13_amd64.deb ./tangenta-templates-de_0.95-1_all.deb \
     ./tangenta-fonts_0.95-1_all.deb ./tangenta-models_0.95-1_all.deb
```

Leave out any extra you do not want. Several template languages can be installed side by side; TANGENTA shows the templates in the language of the user interface (otherwise English). Remove: `sudo apt remove tangenta tangenta-templates-de tangenta-fonts tangenta-models`

Up to 0.94 there was a single package `tangenta-templates` with the German templates. On an update (`apt upgrade`), the empty transitional package of the same name installs the German templates as before; afterwards you can remove it.

### Fedora, AlmaLinux, Rocky Linux, RHEL and openSUSE

There is one program package each for Fedora 43 (`fc43`), AlmaLinux, Rocky Linux and RHEL 9 and 10 (`el9`, `el10`), openSUSE Tumbleweed (`suse.tw`) and openSUSE Leap 16 (`suse.lp160`), plus the same extra packages as for Debian (`tangenta-templates-de`, `-en`, `-fr`, `-it`, `tangenta-fonts`, `tangenta-models`):

```sh
sudo dnf install ./tangenta-0.95-1.fc43.x86_64.rpm ./tangenta-templates-de-0.95-1.noarch.rpm \
     ./tangenta-fonts-0.95-1.noarch.rpm ./tangenta-models-0.95-1.noarch.rpm
```

On openSUSE, use `sudo zypper install` with the same files. Remove: `sudo dnf remove tangenta` or `sudo zypper remove tangenta` (and the extra packages likewise).

From a package repository, dnf and zypper choose the template language themselves: dnf installs the templates of every language whose language pack (`langpacks-de` etc.) is on the system, zypper those of the system languages plus English. An update from 0.94 keeps the German templates in their new location.

### Other Linux systems (Flatpak)

For Arch, Mint, and all other systems with Flatpak. Templates (in all four languages), fonts and style transfer are included in the package; the fonts are visible only to TANGENTA. There are two packages; install one or the other:

| File | Contents |
|---|---|
| `TANGENTA-0.95-x86_64.flatpak` | downloads the other AI models from the internet when needed |
| `TANGENTA-0.95-x86_64-models.flatpak` | with all AI models, no internet needed |

Flatpak fetches the KDE runtime (Qt 6.10) from Flathub during installation.

```sh
flatpak install --user TANGENTA-0.95-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

How IT sets a shared template folder on Linux and macOS is described under [Template folders](12-dateien.md#template-folders-linux-mac).

> **Tip:** To check that the downloaded files are unchanged, use the checksum file `SHA256SUMS-0.95.txt`: `sha256sum --ignore-missing -c SHA256SUMS-0.95.txt`

## The first start {#first-start}

At startup, TANGENTA briefly shows a splash screen with the version number. Then the main window opens with an empty A4 portrait document.

The user interface follows the language of your system. To choose a different language, use **View > Language**; it takes effect at the next start (see [Customizing](13-anpassen.md)).

What happens at startup is set under **Tools > Options > Workspace > General**, in the field "On TANGENTA startup:":

| Setting | Effect |
|---|---|
| New Document | empty document (default) |
| New Document from Template | shows the template dialog and opens the chosen template as a new, untitled document |
| Open Document | shows the Open dialog |
| Open Last Edited Document | opens the most recently saved or opened file |
| Nothing / Welcome Screen | start page without a document: **New Document**, **Open** and the recently opened files |

If you open a file by double-clicking it in Explorer, TANGENTA shows the file name and progress until it has finished loading, never an empty page.

**Simple or Advanced:** TANGENTA has two ways of working. "Simple" shows a bar on the left with templates, shapes, text and photos and only the essentials at the top; "Advanced" shows all tools, menus and dockers. You can switch at any time at the top right next to the menus. When you create or open a document, TANGENTA asks how you would like to work on it. New to TANGENTA? Start with "Simple" and read the chapter [Working in Simple](21-einfach.md).

<!-- Image: main window right after the first start -->

For an overview of menus, bars, and dockers, see the chapter [The User Interface](02-oberflaeche.md).

## Creating a new document {#dlg-new-document}

Choose **File > New** (`Ctrl+N`). TANGENTA creates a new document with an A4 page in its own document window. TANGENTA asks whether you want to work in "Simple" or "Advanced" (see [The question when creating and opening](21-einfach.md#simple-perspectives)).

For a poster, flyer, business card or a social media post, you can also use the [start page](21-einfach.md#simple-start): one click on a format or a template creates the document in the right size right away.

If you want to choose the size and number of pages when creating the document, turn on the option "Show 'New Document' dialog box" under **Tools > Options > Workspace > General**. **File > New** then opens the dialog "Create a New Document":

| Field | Meaning |
|---|---|
| Page size | A3, A4, A5, A6, Letter, Legal, or Custom |
| Width, Height | page size in mm; the fields calculate (`297/2`) |
| Landscape | swaps width and height |
| Number of pages | number of pages in the new document |
| Page view | **Single-Page View**, **Multi-Page View** (all pages side by side) or **Book view (book, booklet)** (double-page spreads like an open booklet, see [Book view](11-seiten-ebenen.md#book-view)) |
| Always show this dialog | when turned off, the dialog no longer appears next time |

## Changing the page size

You can change the page size at any time in the property bar:

1. Choose the Pick tool and click an empty area so that nothing is selected.
2. The property bar now shows the page fields: "Paper size", "Page width", "Page height", the buttons "Portrait" and "Landscape", and "All pages" or "Current page".
3. Choose a size or type the width and height and confirm with `Enter`. The page grows or shrinks equally on all sides; the content stays in the middle.

In the same state, set the unit of measurement for the rulers and all length fields under "Units:". If you type a unit into a length field (`10 pt`, `2 in`, `3 cm`), TANGENTA converts the value.

Other ways:

- **Layout > Switch Page Orientation** switches the current page between portrait and landscape.
- **Tools > Options > Document > Page Size** contains size, orientation, bleed, and resolution.

For more about pages, see the chapter [Pages and Layers](11-seiten-ebenen.md#pages).

## Drawing your first shape

1. Press `F6` or click the rectangle in the toolbox on the left.
2. Hold down the mouse button and drag a rectangle on the page.
    - With `Ctrl`, it becomes a square.
    - With `Shift`, it grows from the center.
3. Release the mouse button. The rectangle stays selected.
4. Left-click a color swatch in the color palette on the right edge: the rectangle gets this fill.
5. Right-click a color swatch: this changes the outline color.
6. Press `Space` to switch to the Pick tool. Now you can move the rectangle or scale it with the handles. Pressing `Space` again takes you back to the Rectangle tool.

Use `F7` to draw ellipses, `Y` for polygons, and `F5` for freehand. The chapter [Tools](03-werkzeuge.md) explains all tools.

<!-- Image: rectangle with selection handles, color palette next to it -->

[Video: TANGENTA basics for beginners – all important tools in one course](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## Saving

TANGENTA saves drawings in its own format "TANGENTA Document" with the extension `.vek`.

1. Choose **File > Save** (`Ctrl+S`).
2. The first time you save, TANGENTA asks for a folder and file name. The extension `.vek` is added if you do not enter one.
3. After that, `Ctrl+S` saves to the same file without asking. The status bar reports "Saved: …".

Use **File > Save As …** (on Linux and macOS `Ctrl+Shift+S`) to save under a new name or in a different location.

### Backup copies

TANGENTA protects your work in two ways. You set both under **Tools > Options > Workspace > Save**.

- **Make backup copy on save** (on): Before overwriting, TANGENTA puts the previous version as `Backup_of_<file name>` in the same folder.
- **Back up automatically** (on, every 20 minutes): Modified documents are saved as `AutoBackup_of_<name>.vek`, by default in the user's temporary folder. Under "Default folder:" you can choose a specific folder instead.

> **Tip:** To create other formats such as PDF, SVG, or PNG, use **File > Export …** (`Ctrl+E`). See [Files](12-dateien.md).

## Opening

1. Choose **File > Open …** (`Ctrl+O`).
2. Choose the file. The list "All supported files" shows TANGENTA documents, drawings from other programs (CDR, CMX), PDF and Illustrator, SVG, PostScript, and DXF, as well as images.

Each opened file appears in its own document window. If the current document is still empty and unchanged, the opened file replaces it. To switch between open documents, use `Ctrl+F6` or the **Window** menu (see [Multiple documents](02-oberflaeche.md#windows)).

- If you open an image file, TANGENTA creates a new document and places the image in it.
- Foreign formats such as CDR, PDF, or SVG are converted into editable objects. Each page of the file becomes a page of the document. If fonts are missing, TANGENTA asks how to replace them.
- Use **File > Import …** (`Ctrl+I`) to bring images and vector graphics into the current document instead of opening a new one.
- You can drag images from the file manager or the browser directly onto the drawing area.

On Windows, you can associate `.vek` files with TANGENTA so that they open with a double-click: **Tools > Options > Global > Filters > Associate**.

For more about formats, import, and export, see the chapter [Files](12-dateien.md#formats).

## Editing in ThurWiki or on a SharePoint server {#remote}

TANGENTA can edit a drawing directly from **ThurWiki**, from an **on-premises SharePoint server** or another WebDAV store and save it back there – just like Word and Excel.

- **From ThurWiki**: in the library, choose **Edit in TANGENTA** on the document. The first time, the browser asks whether it may open TANGENTA.
- **With the address**: **File > Open from address …** and paste the address of the document (for example copied from SharePoint).

While you work, the drawing is **locked** for others; the title bar shows the server. **Save** (Ctrl+S) writes it back; in ThurWiki every save creates a new version ("Saved with TANGENTA"). When you close it, TANGENTA releases the lock.

- **Sign-in**: on the company network TANGENTA usually signs in to the SharePoint server automatically with your Windows account. Otherwise it asks for user name and password (see below).
- **If someone else is editing** the drawing, TANGENTA offers to open it read-only. Keep your changes with **Save as** as a separate file.
- **Save as** turns the drawing into a separate file on your computer and releases the lock on the server.
- **Recent files** lists the address; clicking it opens the drawing from the server again.

### Signing in {#dlg-remote-login}

If the server requires you to sign in, TANGENTA opens the **Sign in** dialog. At the top it says which server is asking for which drawing.

| Field | Effect |
|---|---|
| **User:** | your user name on the server |
| **Password:** | the password. For ThurWiki: your user name and an **app password** from your profile, not your account password |
| **Remember sign-in on this computer** | stores user name and password in the Windows Credential Manager; next time TANGENTA does not ask again |

**Sign in** sends the details. If they were wrong, the dialog opens again with the note "User name or password was wrong."

## Undo

- **Edit > Undo** (`Ctrl+Z`) reverses the last step. The menu item names the step, for example "Undo: Fill".
- `Ctrl+Shift+Z` restores the undone step (second item in the **Edit** menu).
- **Edit > Repeat** (`Ctrl+R`) applies the last command again to the current selection.

You can also find the buttons for Undo and Redo in the standard toolbar. To set how many steps TANGENTA keeps, use the field "Regular:" under **Tools > Options > Workspace > General** (default: 150).

> **Tip:** Whatever the AI Assistant changes in one reply or a script does in one run is reversed by a single `Ctrl+Z`.

## Closing a document and exiting

- **File > Close** (`Ctrl+F4`) closes the current document, **File > Close All** closes all documents.
- Once the last document is closed, TANGENTA shows the start page: **New Document**, **Open**, **Getting Started**, **Tutorial Videos** and the recently opened files to click. You can also drag files onto this area. Tools, bars and dockers reappear as soon as a document is open.
- **File > Exit** (`Alt+F4`) exits TANGENTA.

If a document has unsaved changes, TANGENTA asks first: "The document has been modified. Save changes?" Choose Save, Discard, or Cancel.
