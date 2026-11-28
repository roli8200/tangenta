# Getting Started

This chapter takes you from installation to your first saved drawing: set up TANGENTA, create a document, draw a shape, save it, open it again, and undo steps.

## Installation

You can find the installation packages on the download page (https://tangenta.ch/download.html) and on GitHub (https://github.com/roli8200/tangenta/releases/latest). In the following examples, `0.92` stands for the version number; use the number of your file.

### Windows 10 and 11

There are two packages:

| File | Purpose |
|---|---|
| `TANGENTA-0.92-x64-setup.exe` | Installation with a wizard, for a single computer |
| `TANGENTA-0.92-x64.msi` | Network deployment, for example via GPO, Intune, or a script |

1. Download `TANGENTA-0.92-x64-setup.exe`.
2. Double-click the file and follow the wizard.
3. Start TANGENTA from the Start menu.

The packages are not signed yet. If Windows shows the message "Windows protected your PC", click **More info** and then **Run anyway**.

Silent installation for administrators:

| Task | Command |
|---|---|
| Setup, no prompts | `TANGENTA-0.92-x64-setup.exe /quiet` |
| Setup with progress display | `TANGENTA-0.92-x64-setup.exe /passive` |
| Target folder and desktop shortcut | `TANGENTA-0.92-x64-setup.exe /quiet InstallFolder="D:\Programme\TANGENTA" DesktopShortcut=1` |
| Uninstall setup | `TANGENTA-0.92-x64-setup.exe /uninstall /quiet` |
| MSI, no prompts | `msiexec /i TANGENTA-0.92-x64.msi /qn` |
| MSI with target folder | `msiexec /i TANGENTA-0.92-x64.msi /qn INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| MSI with log file | `msiexec /i TANGENTA-0.92-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Uninstall MSI | `msiexec /x TANGENTA-0.92-x64.msi /qn` |

### macOS 13 or later

`TANGENTA-0.92-macos.dmg` runs on Macs with Apple silicon and with Intel processors.

1. Double-click the disk image to open it.
2. Drag TANGENTA to the **Applications** folder.
3. Start TANGENTA from the Applications folder.

The Mac version is not yet notarized by Apple. macOS therefore refuses to open it the first time:

1. Open **System Settings > Privacy & Security**.
2. Scroll down and click **Open Anyway** next to the note about TANGENTA.

Alternatively, remove the quarantine flag in Terminal:

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

### Debian and Ubuntu

There is one package each for Debian 12, Debian 13, Ubuntu 24.04, and Ubuntu 26.04. Qt 6.10 is included in the package. Choose the package for your system and install it in the terminal:

```sh
sudo apt install ./tangenta_0.92-1.debian12_amd64.deb
```

Uninstall: `sudo apt remove tangenta`

### Other Linux systems (Flatpak)

For Fedora, openSUSE, Arch, Mint, and all other systems with Flatpak. Flatpak fetches the KDE runtime (Qt 6.10) from Flathub during installation.

```sh
flatpak install --user TANGENTA-0.92-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

> **Tip:** To check that the downloaded files are unchanged, use the checksum file `SHA256SUMS-0.92.txt`: `sha256sum --ignore-missing -c SHA256SUMS-0.92.txt`

## The first start

At startup, TANGENTA briefly shows a splash screen with the version number. Then the main window opens with an empty A4 portrait document.

The user interface follows the language of your system. To choose a different language, use **View > Language**; it takes effect at the next start (see [Customizing](13-anpassen.md)).

What happens at startup is set under **Tools > Options > Workspace > General**, in the field "On TANGENTA startup:":

| Setting | Effect |
|---|---|
| New Document | empty document (default) |
| New Document from Template | asks for a file and opens it as a new, untitled document |
| Open Document | shows the Open dialog |
| Open Last Edited Document | opens the most recently saved or opened file |
| Nothing / Welcome Screen | empty document; TANGENTA has no Welcome screen |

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

## Undo

- **Edit > Undo** (`Ctrl+Z`) reverses the last step. The menu item names the step, for example "Undo: Fill".
- `Ctrl+Shift+Z` restores the undone step (second item in the **Edit** menu).
- **Edit > Repeat** (`Ctrl+R`) applies the last command again to the current selection.

You can also find the buttons for Undo and Redo in the standard toolbar. To set how many steps TANGENTA keeps, use the field "Regular:" under **Tools > Options > Workspace > General** (default: 150).

> **Tip:** Whatever the AI Assistant changes in one reply or a script does in one run is reversed by a single `Ctrl+Z`.

## Closing a document and exiting

- **File > Close** (`Ctrl+F4`) closes the current document, **File > Close All** closes all documents.
- **File > Exit** (`Alt+F4`) exits TANGENTA.

If a document has unsaved changes, TANGENTA asks first: "The document has been modified. Save changes?" Choose Save, Discard, or Cancel.
