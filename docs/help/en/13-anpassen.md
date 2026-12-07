# Customizing

You can adapt TANGENTA to the way you work: settings in the Options dialog, custom toolbars, custom shortcuts, the interface language, and the size of icons and bars.

## The Options dialog {#dlg-options}

Open **Tools > Options …** (`Ctrl+J`). On the left is a tree of pages; on the right, the selected page with a blue title. At the bottom are the OK, Cancel, and Help buttons.

- **OK** applies all changes; **Cancel** discards them.
- Grayed-out fields belong to features that TANGENTA does not have yet. Their tooltip reads "Coming in a later version of TANGENTA".
- Many places in the program open the options directly on the matching page, for example **View > Snap To > Settings …**, a double-click on the corner between the rulers, or the ⚙ button in the AI window.

<!-- Image: Options dialog with the tree expanded, Workspace > General page -->

The tree has three main areas.

### Workspace

Settings that apply to your work with TANGENTA, regardless of the document.

| Page | Contents |
|---|---|
| General | startup behavior, 'New Document' dialog box, number of undo levels, Language, center dialog boxes, check for new versions at startup |
| Display | tooltips, full-screen preview with page border, default mouse wheel action (zoom or scroll) |
| Edit | constrain angle (default 15 degrees), edit bitmaps by double-clicking, behavior of new SuperClip frames |
| Snap to Objects | snapping on and off (`Alt+Z`), snap radius, markers, screen tip, snap to page, snap modes node, edge, and center |
| Dynamic Guides | on and off (`Alt+Shift+D`), tick marks, spacing, list of angles |
| Alignment Guides | on and off (`Alt+Shift+A`), color, groups or individual objects, margins |
| Warnings | list of warning messages |
| Scripts | script folder and time limit for scripts (see [Scripts](14-skripte.md)) |
| Save | automatic backup and interval, folder for backups, backup copy on save |
| SuperTrace | image type for quick tracing, performance or quality, merge colors (see [Bitmaps](08-bitmaps.md#dlg-trace)) |
| Plug-ins | reserved for plug-in folders |
| Text | paragraph text frames, fonts, spell checking, QuickCorrect (see [Text](06-text.md)) |
| Toolbox | tool settings: Dimension, Shape Recognition, Freehand/Bézier, Pick Tool, Ellipse Tool, Eraser Tool, Rectangle Tool, Table Tool, Connector Tool, Mesh Fill, Knife, Graph Paper, Spiral, Angular Dimension, Zoom/Pan |
| Customization | Command Bars, Commands (shortcuts), Color Palette, Application |

> **Tip:** Under **Toolbox > Pick Tool**, you choose how `Ctrl` and `Shift` behave when dragging: "Classic" (Ctrl = constrain, Shift = from the center) or "Windows standard" (Ctrl = duplicate original, Shift = constrain).

### Document

Settings that belong to the current document.

| Page | Contents |
|---|---|
| General | fill open curves, view mode, duplicate distance |
| Page Size | size and orientation, page border, rendering resolution, bleed |
| Layout | Full Page, Book, Booklet, Tent Card, Side-Fold or Top-Fold, Parallel Fold; facing pages |
| Label | normal paper or label sheet |
| Background | no background, solid color, or bitmap |
| Guidelines | show and snap to guidelines, colors; subpages Horizontal, Vertical, Guidelines (slanted), and Presets |
| Grid | document grid, baseline grid, pixel grid |
| Rulers | arrow-key nudge distance (larger with `Shift`, smaller with `Ctrl`), units, origin, tick divisions, drawing scale |
| Save | optimization of the saved file |
| HTML Export | settings for **File > Publish to the Web: HTML …** |

For more information, see the chapters [Pages and Layers](11-seiten-ebenen.md) and [Files](12-dateien.md).

### Global

Settings for the entire program.

| Page | Contents |
|---|---|
| Print | default print style, print current page only; subpage Driver Compatibility |
| Bitmap Effects | preview method for bitmap effects, last used values |
| Filters | supported image formats; subpage Associate (associate file types with TANGENTA, on Windows) |
| Color | spot colors (planned) |
| Image Search | API keys for the image archives, with test (see [Image Search](10-bildersuche.md)) |
| AI | AI access, default for "may edit", path to Claude Code (see [AI Assistant](09-ki.md#dlg-ai-accounts)) |
| Web Search | the AI's search service: SearXNG or Brave Search |

## Custom toolbars {#dlg-customize-toolbars}

Put frequently used commands on your own toolbars. Every menu command can be placed there, including tools.

[Video: TANGENTA basics for beginners – all the important tools in one course](https://www.youtube.com/watch?v=Gho-_xoUqXM)

### Creating a toolbar

1. Open **Tools > Options > Workspace > Customization > Command Bars**.
2. In the "Custom Toolbars" area, click **New …**.
3. Enter a name and confirm with OK.

The new bar appears at the top of the main window in its own row. As long as it is empty, it shows the hint "Drag commands here".

In the "Custom Toolbars" area, you can also:

- show or hide a bar with its checkbox
- rename a bar with **Rename …**
- remove a bar with **Delete** (with confirmation)

### Adding commands

1. With the options open, switch to the **Workspace > Customization > Commands** page.
2. At the top left, choose the group: a menu such as "File" or "Arrange", "Toolbox" for the tools, or "Nudge" for the arrow-key commands.
3. Drag a command from the list onto your toolbar. A black line shows where it will be inserted.

A command appears at most once on the same bar. If you drag it in a second time, TANGENTA just moves it.

![Options, Commands page, a command being dragged onto a custom toolbar](img/dlg-options-commands.png)

### Arranging, separators, removing

While the Options dialog is open, the custom toolbars are in edit mode and outlined with a dashed blue border. The rest of the main window is locked during this time.

- **Move**: Drag a button to another position on the same bar or to another custom bar.
- **Remove**: Drag the button out of the bar and drop it anywhere.
- **Right-click a button**: "Insert Separator Before" or "Remove from Toolbar".
- **Right-click an empty area of the bar**: "Append Separator".

When the options are not open, the buttons work normally. Hold down `Alt` to move a button or drag it out.

### Moving bars

Each custom toolbar has a handle at its start. Drag the handle to dock the bar to another edge of the window or to let it float freely. TANGENTA remembers the contents and position of the bars.

## Changing shortcuts {#dlg-shortcuts}

Every menu command, every tool, and the arrow-key nudge commands can have their own shortcut. The default assignments are listed in the [Shortcuts](15-tastenkuerzel.md) chapter.

1. Open **Tools > Options > Workspace > Customization > Commands**.
2. At the top left, choose the group, then the command in the list.
3. On the right, switch to the **Shortcut Keys** tab.
4. Click in the "New shortcut key:" field and press the key combination you want.
5. Under "Currently assigned to:", you can see whether the shortcut already belongs to another command.
6. Click **Assign**.
7. Close the options with OK.

A shortcut always belongs to only one command. If you assign a shortcut that is already in use, the previous command loses it.

Other buttons on the Shortcut Keys tab:

- **Delete** removes the shortcut of the selected command. The "Current shortcut keys:" list shows the current shortcut.
- **Reset All** restores all shortcuts to their defaults.

The other tabs:

- **General** shows the short description of the command ("Tooltip help:") and where it can be found ("Currently available in:"), including your custom toolbars.
- **Appearance** shows the title and icon of the command.

> **Caution:** Drawing-area shortcuts such as `Space` and the arrow keys only work when the drawing area has focus. In fields and lists of the dockers, these keys keep their normal meaning.

## Interface language

TANGENTA speaks Deutsch, English, Français, Italiano, Español, Português, and 简体中文 (Simplified Chinese). Unless you choose otherwise, it follows your system language; if TANGENTA does not support that language, it appears in English.

1. Choose **View > Language**. In every language, the menu name also includes "(Language)" so that you can find it even in an unfamiliar language.
2. Choose a language or "Same as system".
3. The new language takes effect the next time you start the program. TANGENTA asks whether to restart right away. If there are unsaved changes, it asks before restarting.

You find the same choice under **Tools > Options > Workspace > General** in the "Language:" field.

> **Tip:** The spell-check language is independent of this. It is set under **Tools > Options > Workspace > Text > QuickCorrect** in the "Language:" field.

## Interface size

If icons, bars, and text are too small or too large, set the size under **View > Interface Size**:

| Entry | Effect |
|---|---|
| 70% to 200% | enlarges or reduces the entire interface in steps (70, 75, 80, 90, 100, 110, 125, 150, 175, 200%) |
| Fit to Screen Size (currently …%) | icons, bars, and the color palette are the same size on every screen, regardless of the system scaling |

The default is 100% without fitting to the screen size; TANGENTA then follows the system scaling like other programs. If the interface takes up too much room on a 4K screen with high system scaling, choose 90%, 80%, or 75%: the page and drawing area get more space and the text stays sharp. The new size takes effect the next time you start the program; TANGENTA offers to restart right away.

## Other customizations

- **Show and hide bars**: **Tools > Options > Workspace > Customization > Command Bars**: Menu bar, Status bar, Standard, Property bar, Toolbox, Rulers.
- **Dockers**: show and hide them via **Window > Dockers**, move them by their title bar (see [The interface](02-oberflaeche.md)).
- **Window positions**: When you exit, TANGENTA remembers the size and position of the main window, the dockers, and the custom toolbars.
- **Calibrated rulers**: Under **Tools > Options > Workspace > Toolbox > Zoom/Pan**, **Calibrate Rulers …** matches the on-screen ruler to a real ruler so that 100% zoom corresponds to actual size.
