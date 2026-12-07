# Getting Started

This chapter takes you from installation to your first saved drawing: set up TANGENTA, create a document, draw a shape, save it, open it again, and undo steps.

## Installation

You can find the installation packages on the download page (https://tangenta.ch/download.html) and on GitHub (https://github.com/roli8200/tangenta/releases/latest). In the following examples, `0.94` stands for the version number; use the number of your file.

On every system, TANGENTA comes with three extras that you can install or leave out:

| Extra | Contents |
|---|---|
| Templates | 156 templates for flyers, cards, calendars, letters and more (see [Templates](12-dateien.md#templates)) |
| Fonts | 226 free font families used by the templates; on Windows you choose after the installation which ones are installed |
| AI models | models for "Remove background" and the drawing styles; without them TANGENTA downloads them from the internet the first time they are used |

Style transfer is always part of the program.

### Windows 10 and 11

| File | Purpose |
|---|---|
| `TANGENTA-0.94-x64-setup.exe` | Installation with a wizard; downloads the AI models during installation |
| `TANGENTA-0.94-x64-setup-offline.exe` | the same with built-in AI models, no internet needed |
| `TANGENTA-0.94-x64.msi` | Network deployment, for example via GPO, Intune, or a script; contains the AI models |

1. Download `TANGENTA-0.94-x64-setup.exe`.
2. Double-click the file and follow the wizard.
3. At the end, the setup opens the selection of bundled fonts. Check the fonts you want to install and click **Apply** (see [Installing bundled fonts](06-text.md#dlg-fonts)). You can also close the selection and make it later under **Tools > Install fonts**.
4. Start TANGENTA from the Start menu.

The packages are not signed yet. If Windows shows the message "Windows protected your PC", click **More info** and then **Run anyway**.

Silent installation for administrators:

| Task | Command |
|---|---|
| Setup, no prompts | `TANGENTA-0.94-x64-setup.exe /quiet` |
| Setup with progress display | `TANGENTA-0.94-x64-setup.exe /passive` |
| Target folder and desktop shortcut | `TANGENTA-0.94-x64-setup.exe /quiet InstallFolder="D:\Programme\TANGENTA" DesktopShortcut=1` |
| Setup without drawing or background-removal models | `TANGENTA-0.94-x64-setup.exe /quiet InstallDrawingModels=0 InstallMattingModel=0` |
| Remove setup | `TANGENTA-0.94-x64-setup.exe /uninstall /quiet` |
| MSI, no prompts | `msiexec /i TANGENTA-0.94-x64.msi /qn` |
| MSI with target folder | `msiexec /i TANGENTA-0.94-x64.msi /qn INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| MSI without AI models | `msiexec /i TANGENTA-0.94-x64.msi /qn MODELS=None` |
| MSI with certain fonts only | `msiexec /i TANGENTA-0.94-x64.msi /qn FONTS=Sans,Serif` |
| MSI with log file | `msiexec /i TANGENTA-0.94-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Remove MSI | `msiexec /x TANGENTA-0.94-x64.msi /qn` |

Values for **MODELS**: `All` (default), `None`, `Drawing` (drawing models), `Matting` (background removal) or `Drawing,Matting`. Values for **FONTS** (also for the setup): `Default` (default for a silent installation: all, as long as no selection has ever been made on the computer; on an update the previous selection is kept), `All`, `None`, `Ask` (font selection after the installation; default when the setup or MSI runs with a user interface) or a list of the groups `Sans`, `Serif`, `Display`, `Script`, `Mono`, `Decorative`, `Historic`. All font files are placed in the program folder under `fonts`; only the selected ones are installed, and for all users. TANGENTA skips fonts that are already present on the computer. When you remove TANGENTA, the fonts that TANGENTA installed for all users are removed as well.

### macOS 13 or later

Both files run on Macs with Apple silicon and with Intel processors:

| File | Purpose |
|---|---|
| `TANGENTA-0.94-macos.pkg` | Installer; under **Customize** you choose templates, fonts and AI models |
| `TANGENTA-0.94-macos.dmg` | only the program, to drag into the **Applications** folder |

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
sudo installer -pkg TANGENTA-0.94-macos.pkg -target /
```

For a selection, write the parts to a file with `installer -showChoiceChangesXML -pkg TANGENTA-0.94-macos.pkg > choices.xml`, adjust it and install with `-applyChoiceChangesXML choices.xml`. The fonts go to `/Library/Fonts/TANGENTA`, templates and models to `/Library/Application Support/Tangenta`.

### Debian and Ubuntu

There is one program package each for Debian 12, Debian 13, Ubuntu 24.04 and Ubuntu 26.04, plus three extra packages for all of them: `tangenta-templates`, `tangenta-fonts` and `tangenta-models`. Qt 6.10 is included in the program package. Put the packages in one folder and install them in a terminal:

```sh
sudo apt install ./tangenta_0.94-1.debian13_amd64.deb ./tangenta-templates_0.94-1_all.deb \
     ./tangenta-fonts_0.94-1_all.deb ./tangenta-models_0.94-1_all.deb
```

Leave out any extra you do not want. Remove: `sudo apt remove tangenta tangenta-templates tangenta-fonts tangenta-models`

### Fedora, AlmaLinux, Rocky Linux, RHEL and openSUSE

There is one program package each for Fedora 43 (`fc43`), AlmaLinux, Rocky Linux and RHEL 9 and 10 (`el9`, `el10`), openSUSE Tumbleweed (`suse.tw`) and openSUSE Leap 16 (`suse.lp160`), plus the same three extra packages as for Debian:

```sh
sudo dnf install ./tangenta-0.94-1.fc43.x86_64.rpm ./tangenta-templates-0.94-1.noarch.rpm \
     ./tangenta-fonts-0.94-1.noarch.rpm ./tangenta-models-0.94-1.noarch.rpm
```

On openSUSE, use `sudo zypper install` with the same files. Remove: `sudo dnf remove tangenta` or `sudo zypper remove tangenta` (and the extra packages likewise).

### Other Linux systems (Flatpak)

For Arch, Mint, and all other systems with Flatpak. Templates, fonts and style transfer are included in the package; the fonts are visible only to TANGENTA. There are two packages; install one or the other:

| File | Contents |
|---|---|
| `TANGENTA-0.94-x86_64.flatpak` | downloads the other AI models from the internet when needed |
| `TANGENTA-0.94-x86_64-models.flatpak` | with all AI models, no internet needed |

Flatpak fetches the KDE runtime (Qt 6.10) from Flathub during installation.

```sh
flatpak install --user TANGENTA-0.94-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

How IT sets a shared template folder on Linux and macOS is described under [Template folders](12-dateien.md#template-folders-linux-mac).

> **Tip:** To check that the downloaded files are unchanged, use the checksum file `SHA256SUMS-0.94.txt`: `sha256sum --ignore-missing -c SHA256SUMS-0.94.txt`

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

<!-- Image: main window right after the first start -->

For an overview of menus, bars, and dockers, see the chapter [The User Interface](02-oberflaeche.md).

## Creating a new document

Choose **File > New** (`Ctrl+N`). TANGENTA creates a new document with an A4 page in its own document window.

If you want to choose the size and number of pages when creating the document, turn on the option "Show 'New Document' dialog box" under **Tools > Options > Workspace > General**. **File > New** then opens the dialog "Create a New Document":

| Field | Meaning |
|---|---|
| Page size | A3, A4, A5, A6, Letter, Legal, or Custom |
| Width, Height | page size in mm; the fields calculate (`297/2`) |
| Landscape | swaps width and height |
| Number of pages | number of pages in the new document |
| Page view | Single-Page View or Multi-Page View (all pages side by side) |
| Always show this dialog | when turned off, the dialog no longer appears next time |

## Changing the page size

You can change the page size at any time in the property bar:

1. Choose the Pick tool and click an empty area so that nothing is selected.
2. The property bar now shows the page fields: "Paper size", "Page width", "Page height", the buttons "Portrait" and "Landscape", and "All pages" or "Current page".
3. Choose a size or type the width and height and confirm with `Enter`.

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

### Editing in ThurWiki or on a SharePoint server {#remote}

TANGENTA can edit a drawing directly from **ThurWiki**, from an **on-premises SharePoint server** or another WebDAV store and save it back there – just like Word and Excel.

- **From ThurWiki**: in the library, choose **Edit in TANGENTA** on the document. The first time, the browser asks whether it may open TANGENTA.
- **With the address**: **File > Open from address …** and paste the address of the document (for example copied from SharePoint).

While you work, the drawing is **locked** for others; the title bar shows the server. **Save** (Ctrl+S) writes it back; in ThurWiki every save creates a new version ("Saved with TANGENTA"). When you close it, TANGENTA releases the lock.

- **Sign-in**: on the company network TANGENTA usually signs in to the SharePoint server automatically with your Windows account. Otherwise it asks for user name and password – for ThurWiki your user name and an **app password** from your profile. **Remember sign-in on this computer** stores it in the Windows Credential Manager.
- **If someone else is editing** the drawing, TANGENTA offers to open it read-only. Keep your changes with **Save as** as a separate file.
- **Save as** turns the drawing into a separate file on your computer and releases the lock on the server.
- **Recent files** lists the address; clicking it opens the drawing from the server again.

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
