# CI and Projects

A CI (corporate identity) defines what a customer's printed matter looks like: corporate colors, fonts, paragraph styles, logos, fixed texts and the page format. TANGENTA keeps the CI in a file of its own, the **CI package**, and links documents to it. Projects group the documents of a job in a folder with its own CI.

## What it is about {#ci-overview}

Think of the CI as a rulebook that the graphics department (in larger companies the "Intake" department) creates once and then maintains. Anyone who later designs a flyer, a business card or an advertisement links their document to this rulebook. TANGENTA takes the styles and colors from it and makes sure the rules are followed.

- **CI package** (extension **.vci**): a file with colors, paragraph and character styles, allowed fonts, logos, text variables (for example an imprint), page format with type area and grid, optionally a master page and references to templates. Each element has a name or role, such as the color "Corporate red", the paragraph style "Title" or the logo "Main logo color".
- **Three levels**: Customer → Project → Publication. The customer CI applies to everything; a project CI adds or changes individual elements for a campaign; a publication (such as the business card) can deviate once more.
- **Locks**: a locked element can be changed neither at a lower level nor in the document.
- **Linked, not copied**: the document remembers which package it works with and in which version. If Intake changes the CI, TANGENTA asks the next time the document is opened: "CI updated – apply?".
- The document keeps the applied state itself: it remains usable even without access to the package, and the locks still apply.

## Levels and cascade {#ci-cascade}

Every CI package belongs to a level and refers to its parent CI. For a document, TANGENTA merges the levels from top to bottom:

| Case | Result |
|---|---|
| A lower level has an element that does not exist above | The element is added (supplement). |
| A lower level has an element of the same kind with the same name | It replaces the upper one (override). |
| The upper element is locked | It stays as it is. The deviation below does not apply; the CI Editor shows it in red with "locked in … – not applied". |
| A level forbids non-CI colors or fonts | The ban also applies to all levels below. |

Each element shows its **Origin**, for example "Customer Rösterei Talwind, locked" or "Project Herbstaktion (overrides Customer)". The page format a document gets is that of the lowest level.

TANGENTA looks for the parent CI first at the saved location (relative to the package), then in the global CI folder by file name and finally by the package's ID. If it is missing, or if two packages refer to each other in a circle, TANGENTA reports this instead of using half a CI.

## Locks and rules {#ci-rules}

Locked elements are marked with a **lock** in the document and cannot be changed or deleted:

- In the **Styles** docker, **Redefine**, **Rename …** and **Delete** are grayed out, and the tooltip names the reason: "Locked by the CI “Name”". **Edit …** opens the style for viewing only.
- In the **document palette**, locked colors carry a small lock; **Edit colour …** and **Remove from palette** are grayed out.
- In the **property bar** (with nothing selected), paper size, width, height and portrait and landscape are grayed out if the CI locks the page format.

Anything attempted anyway (for example via a script) is rejected by TANGENTA and reported in the status bar.

Each CI specifies in the CI Editor whether **non-CI colors** and **non-CI fonts** are allowed. If they are forbidden:

- the color picker offers only the colors of the CI (a small window with the swatches and their names),
- TANGENTA rejects non-CI colors from the color palette,
- the font list shows only the fonts of the CI and the fonts of its styles.

Whatever gets into the document by other means (pasted, imported) is found by the [CI Check](#dlg-ci-check).

### New text and objects in a CI document {#ci-defaults}

In a document with a CI, anything new starts out in the CI right away:

- **New text** (Text tool, page number, inserted text) gets the CI's **base style**: the font, size and color of this paragraph style, and the paragraph is linked to the style. Which paragraph style this is, the CI specifies in the CI Editor (**Base style for new text**); if none is specified, TANGENTA takes a paragraph style named "Grundtext", "Standard", "Fliesstext" or "Text" (German names for body text), otherwise the first paragraph style of the CI.
- If the CI forbids non-CI colors, **new shapes** have no non-CI fill and an outline in the darkest CI color instead of black; new text whose style has no color of its own also takes this color.

### Colors as references {#ci-color-links}

A paragraph style or a logo in the CI can carry its color as a **reference** to a CI color, e.g. "Title" in "Talwind red". If Intake changes the color "Talwind red", then once the update is applied, the Title style, all texts with this style and every logo in the document follow, including those already placed. References are created like this:

- **Take from Current Document …** turns colors that match a color style of the document into references (in styles, logos and the master page).
- A logo created with **Logo from the Selection in the Document …** refers to the CI colors whose values it carries.
- In the style dialog, the menu on the font color button offers the color styles ("Color style “Name”"); a color that exactly matches a color style also becomes a reference. The description at the bottom then says "Color “Name” (#value)".

The same applies in the document itself: if a color style changes, all styles and texts that refer to it follow. If you recolor such a text by hand while typing, the new value applies at that point, and it is no longer a reference.

### Choosing from the CI colors {#dlg-ci-colors}

If the CI forbids non-CI colors, every color selection (fill, outline, font color …) opens a small window instead of the usual color dialog. At the top it says "The CI “Name” only allows its own colors.", and below it there is a button for each color of the CI with swatch, name and color value (e.g. "Corporate red  #c8102e"). The current color is pressed in if it belongs to the CI. Click a color and confirm with **OK**; without a chosen color the window stays open. **Cancel** leaves everything as it was.

## The CI Editor {#dlg-ci-editor}

**Layout > CI > CI Editor …** (also **CI Editor …** in the Project/CI docker) opens the editor that designers or Intake use to create and maintain CI packages. The commands are at the top:

| Command | Effect |
|---|---|
| **New** | empty CI of the Customer level |
| **Open …** | opens a CI package (.vci) |
| **Save**, **Save As …** | saves the package; every save increases the **Version** by one |
| **Take from Current Document …** | brings colors (color styles and document palette), paragraph and character styles, the fonts of the styles, page format with type area and grid, the master page and the selection as a logo into the CI; elements with the same name are replaced |
| **Save Signed …** | signs with the private key and saves (see [Signing](#ci-signing)) |
| **Generate Key Pair …** | creates a new key for Intake |

Below them, a header shows the name, the level (colored field), the version, the state of the signature and the parent CI.

**General tab**: name, level (Customer, Project, Publication), description and ID; **Parent CI** with **Choose …** and **No parent CI**; the rules **Non-CI colors allowed** and **Non-CI fonts allowed** as well as the **Base style for new text** (see [New text and objects](#ci-defaults)); the signature and the **Trusted keys for the levels below**.

**Colors, Styles, Fonts, Logos, Text variables and Page tabs**: on the left the list with **Name**, **Value**, **Origin** and **Lock**, on the right a preview (swatch, font sample, logo, page with type area). Own elements appear in black, inherited ones in gray with their origin.

- **New …** creates an element. Colors get a name and a color, styles open the usual style dialog, fonts get a role (e.g. "corporate font") and a family. A logo is created with **Logo from the Selection in the Document …** or **Logo from an Image File …**; on the Page tab you choose between **Page and type area**, **Master Page** (from the current document) and **Template** (a .vte file).
- **Edit …** (or a double-click) changes an own element.
- **Override** takes an inherited element into this CI so that you can change it here. For an element locked above, the button is grayed out.
- **Remove** deletes an own element; an inherited one then reappears with its origin.
- The check mark in the **Lock** column locks an element for all levels below and for the documents.

On the **Page** tab, all dimensions are in millimeters; 0 means "not specified". In the document, the margins become guidelines (type area), and so do columns with column gap; TANGENTA sets the baseline grid and the document grid in the document options.

### CI Font {#dlg-ci-font}

**New …** or **Edit …** on the **Fonts** tab of the CI Editor:

| Field | Effect |
|---|---|
| **Role:** | what the font stands for, e.g. "corporate font" or "emphasis"; empty = the name of the font |
| **Font:** | the font family (list with search, as in the property bar) |

Without a chosen font, **OK** creates nothing.

### Text variable {#dlg-ci-variable}

**New …** or **Edit …** on the **Text variables** tab: a fixed text that all documents of the CI use in the same way.

| Field | Effect |
|---|---|
| **Name:** | name of the variable, e.g. "imprint", "sender" or "slogan"; without a name, **OK** creates nothing |
| **Text:** | the text, also over several lines |

### Page and type area {#dlg-ci-page}

**New …** on the **Page** tab with the choice **Page and type area** (or **Edit …** on such a page). All dimensions in mm; 0 means "not specified".

| Field | Effect |
|---|---|
| **Name:** | name of the page format, e.g. "Letter A4" |
| **Width:**, **Height:** | page size (at least 1 mm) |
| **Top margin:**, **Bottom margin:** | type area at the top and bottom |
| **Inside margin (left):**, **Outside margin (right):** | type area on the left (inside) and on the right (outside) |
| **Columns:** | number of columns in the type area (1 to 12) |
| **Column gap:** | gap between the columns |
| **Baseline grid:** | distance between the baselines |
| **First baseline:** | where the first baseline lies |
| **Document grid:** | spacing of the document grid |

In the document, the margins and columns become guidelines (type area).

### Take from Current Document {#dlg-ci-take-over}

**Take from Current Document …** in the toolbar of the CI Editor brings elements from the document that is currently open into the CI. Elements with the same name are replaced. The numbers in parentheses say how much the document contains.

| Field | Effect | Default |
|---|---|---|
| **Colors (color styles and document palette, n)** | all color styles and the colors of the document palette | on if there are any |
| **Paragraph and character styles (n)** | all paragraph and character styles | on if there are any |
| **Fonts of the styles** | the fonts these styles use, as CI fonts | like the styles |
| **Page format, type area and grid** | page format, type area and grid of the document | on |
| **Master Page** | the objects of the master page | off |
| **Selection as logo (n objects)** and name (default "Main logo") | the selected objects as a logo; only if something is selected | off |

**Apply** brings in everything that is checked in one go. Colors in styles, logos and the master page that match a color style of the document go into the CI as a [reference](#ci-color-links) and thus follow every later change of that color.

## Signing {#ci-signing}

Locks protect against mistakes. Only the **signature** protects against intent: Intake signs the package with a private key, and TANGENTA rejects any signed package that was changed afterwards, be it a color, a style or a logo.

1. **Generate Key Pair …**: enter a name for the signature (e.g. "Intake Example Ltd") and save the **private key** as a file (.vcikey). This file stays with Intake; it never belongs in the CI package and never on a network drive shared by everyone. The **public key** is then in the clipboard, together with its fingerprint.
2. Intake gives the public key to IT. IT enters it as `TrustedCiKeys` (see [Global CI folder](#ci-global-folder)).
3. **Save Signed …** and choose the key file. The General tab then shows "Signed by … on …" with the fingerprint and whether the key is known.

If an agency is allowed to maintain the project CI itself, Intake enters the agency's public key in the customer CI under **Trusted keys for the levels below**. Packages below that are signed with this key are then trusted.

| Package | without policy | with `RequireSignedCi = 1` |
|---|---|---|
| not signed | allowed | rejected |
| signed, key known | allowed | allowed |
| signed, key unknown | allowed ("key unknown") | rejected |
| signed and changed afterwards | **rejected** | **rejected** |

Anyone who changes a signed package and saves it without the key removes the signature.

## Global CI folder for IT {#ci-global-folder}

The customer CIs are best kept in a central place, for example on a network drive to which only Intake may write. TANGENTA looks there when linking and when creating projects, and also finds parent CIs there whose saved path is no longer correct. You set the folder under **Tools > Options … > Global > Templates** in the **CI packages for all users (global)** section; empty means the folder `CI` next to the global template folder, on Windows `C:\ProgramData\Tangenta\CI`.

IT can preset the folder and the signature rules in the same places as the [template folder](12-dateien.md#template-folders):

| Key | Value | Meaning |
|---|---|---|
| `GlobalCiFolder` | text | global CI folder |
| `GlobalCiFolderHasPriority` | `1` | the folder always applies; the field in the options is locked |
| `TrustedCiKeys` | text | public keys from Intake, separated by comma, semicolon or space |
| `RequireSignedCi` | `1` | only signed packages with a known key |

- **Windows**: under `HKLM\Software\TANGENTA` (Group Policy or .reg file); `GlobalCiFolderHasPriority` and `RequireSignedCi` as DWORD.
- **Linux**: in `/etc/tangenta/tangenta.ini` in the `[Ci]` section; if a folder is entered there, it is binding without any further setting.
- **macOS**: in the profile or in `ch.tangenta.Tangenta.plist`, keys at the top level.

```ini
# /etc/tangenta/tangenta.ini
[Ci]
GlobalCiFolder=/srv/firma/ci
TrustedCiKeys=Base64-Schlüssel-von-Intake
RequireSignedCi=1
```

## Projects {#ci-projects}

A project is a folder with the file `project.json`, its own CI and the subfolders **Dokumente** (documents), **Bilder** (images) and **Ausgabe** (output):

```
Herbstaktion 2027/
  project.json
  CI/Herbstaktion 2027.vci    Projekt-CI (erbt vom Kunden-CI)
  Dokumente/
  Bilder/
  Ausgabe/
```

### New Project {#dlg-new-project}

**File > New Project …** asks for the **Name**, the **Location** (default: "TANGENTA-Projekte" under Documents) and the **Customer CI** (from the global CI folder, "Other File …" or "(no customer CI)"). **Create** creates the folder with everything in it and an empty project CI that inherits everything from the customer CI. **File > Open Project …** opens an existing project via its `project.json`.

As long as a project is open:

- every **new document** gets the project CI, including a new document **from a template**;
- **Save As** suggests the project's **Dokumente** folder;
- the Project/CI docker shows the documents of the project.

**File > Share as PDF …**, **File > Export …** and **File > Publish to the Web: HTML …** suggest the project's **Ausgabe** (output) folder for a document in the project folder, with the name of the document (e.g. "Autumn flyer.pdf"), even if the project is not open at the moment.

### Project/CI docker {#docker-project-ci}

**Window > Dockers > Project/CI** (or **Layout > CI > Project/CI Docker**):

- At the top, the open project with the buttons **New Project …**, **Open Project …** and **Close Project**, below it the documents (a double-click opens one), **New Document** and **Folder** (opens the project folder in the file manager).
- Below that, the CI of the active document with name, level, version and the chain ("Rösterei Talwind → Herbstaktion 2027"), with **Link …**, **CI Editor …** and **Check …**. If the document is not linked yet, the project CI is shown there.
- The elements, sorted by kind, each with preview, **Origin** and lock.

A double-click uses an element: a **color** fills the selection, a **style** is applied, a **font** is set on the selected text, a **text variable** is inserted at the text cursor (click into the text with the Text tool first), a **logo** is placed in the middle of the page, and a **template** is opened as a new document. Logos and colors can also be dragged onto the drawing area.

Double-clicking a **paragraph or character style** while you are typing with the Text tool applies it to the paragraph at the text cursor or to the selected characters; otherwise it applies to the selected texts. Text variables and fields in the paragraph remain variables. After each double-click the drawing area is ready again: you simply keep typing.

A text variable from the CI stays a variable in the text: if Intake changes the imprint, it changes in all documents once the update is applied. While you are typing, the variable appears there as its name in angle brackets, e.g. "‹imprint›"; the spell check skips these placeholders.

## Linking a document to a CI {#dlg-ci-link}

Without a project, you link a document yourself: **Layout > CI > Link CI …** shows the packages in the global CI folder with level, version and location; **Other File …** chooses a package elsewhere. Below the list is the chain of the selected package with the number of elements and of locked ones. **Link** applies the CI in one undo step:

- Paragraph, character and color styles of the CI replace styles of the document with the same name; texts with these styles follow.
- The CI colors appear at the front of the document palette.
- The page format applies to all pages; the margins and columns become guidelines, and the baseline grid is set.
- A master page from the CI is added as the layer "CI: …" at the very bottom of the master page (locked if the element is locked in the CI).

The reference to the package is saved relative to the document, so it stays valid when you move the whole project folder. **Layout > CI > Unlink CI** separates the document from the CI: styles and colors remain as the document's own, locks and updates no longer apply.

## Updating the CI {#ci-update}

When you open a linked document, TANGENTA reads the package (and its parent CIs) again. If there is a newer state, the bar **CI updated – apply?** appears above the drawing area. It names the CI in the chain that has changed, with its versions, e.g. "Rösterei Talwind (Customer), version 1 → 2", even if the document is linked to the project CI, and the number of changes:

- **Apply** brings styles, colors and page format up to date (one undo step). A CI color that no longer exists in this form (e.g. the old Talwind red) disappears from the own colors of the document palette; if an object still uses it, it appears among the used colors.
- **Changes …** shows the overview: each change as **New**, **Changed** or **Removed** with the value before and after.
- **Later** hides the bar; the document keeps its state. **Layout > CI > Update CI** asks again at any time.

### Overview of changes {#dlg-ci-update}

**Changes …** in the bar opens the **CI Updated** window. At the top it says "Changed:" with each changed CI of the chain and its versions (e.g. "Rösterei Talwind (Customer), version 1 → 2"), below that the CI the document is linked to, and the number of changes. The list shows for each change:

| Column | Contents |
|---|---|
| **Change** | **New**, **Changed** or **Removed** |
| **Element** | which color, style, font or page format |
| **Before**, **After** | the old and the new value |

**Apply** brings the document's styles, colors and page format up to date (one undo step), **Later** closes the window without changing anything.

If the package is missing or TANGENTA rejects it (changed, unknown key), the bar says so, and the document continues to work with the saved state. An element that was removed from the CI remains in the document as a style of its own.

## CI Check {#dlg-ci-check}

**Layout > CI > CI Check …** (or **Check …** in the docker) lists all colors and fonts in the document that the CI forbids: fill colors, outline colors, text colors and fonts, each with page and object ("Text", "Curve", "Rectangle" or the name of the object). The window stays open next to the document: **Go to** (or a double-click) switches to the page and selects the object, you correct it and click **Check again**. TANGENTA does not check images; their colors belong to the image.

Only what can be seen is reported. The fill of a text whose characters all have a color of their own, an empty text or an outline of width 0 do not appear in the list.

Before **File > Share as PDF …**, TANGENTA checks by itself. If there are violations, the same list appears as a warning: **Export anyway** writes the PDF, **Close** cancels. **Go to** also cancels the export and selects the object ("Export cancelled" in the status bar); after correcting it, export again.

## Step by Step {#ci-howto}

### How to make the company CI available to all employees {#ci-howto-company}

1. Open a sample document with the corporate colors (as color styles), the paragraph styles, the logo and the page format, and select the logo.
2. **Layout > CI > CI Editor …**, **Take from Current Document …**, check everything, **Selection as logo** with the name "Main logo color", **Apply**.
3. On the **General** tab, enter the name and the level **Customer**; if needed, switch off **Non-CI colors allowed** and **Non-CI fonts allowed**.
4. On the tabs, lock the binding elements (logo, corporate colors, title style, imprint) with the **Lock** check mark.
5. **Generate Key Pair …** (only once), then **Save Signed …** into the global CI folder, for example `\\server\ci\Muster AG.vci`.
6. IT enters `GlobalCiFolder`, `GlobalCiFolderHasPriority = 1`, `TrustedCiKeys` (the public key from step 5) and, if desired, `RequireSignedCi = 1` (see [Global CI folder](#ci-global-folder)).

### How to create a project with the customer CI {#ci-howto-project}

1. **File > New Project …**, enter the name (e.g. "Herbstaktion 2027") and location, choose the customer's package under **Customer CI**, **Create**.
2. The **Project/CI** docker opens with the project.
3. **New Document** in the docker (or **File > New**): the document immediately has the customer's styles, colors and page format.
4. Save: TANGENTA suggests the project's **Dokumente** folder.

### How to make a publication deviate from the CI {#ci-howto-publication}

1. **Layout > CI > CI Editor …**, **New**; on the **General** tab, enter the name (e.g. "Business card") and under **Parent CI** > **Choose …** the project CI in the project's `CI` folder. The level becomes **Publication**.
2. On the **Page** tab, **New …** > **Page and type area** with 85 × 55 mm; change an inherited element with **Override**, add a new one with **New …**. Locked elements of the customer cannot be overridden.
3. **Save As …** in the project's `CI` folder.
4. In the document, **Layout > CI > Link CI …**, **Other File …**, choose the new package, **Link**.

If the project as a whole should deviate (for example an autumn color instead of the accent color), click **CI Editor …** in the docker: it opens the CI the document is linked to, or the project CI. There you override the accent color and save.

### How to change the CI and bring the documents up to date {#ci-howto-update}

1. **Layout > CI > CI Editor …**, **Open …** the package, change, add or remove elements.
2. **Save** or **Save Signed …**: the version goes up by one.
3. Every document that uses the CI shows **CI updated – apply?** the next time it is opened. With **Changes …** you see what is new, changed or removed; **Apply** brings the document up to date.
4. Then **Layout > CI > CI Check …** to see whether the document still contains colors or fonts that the CI no longer allows.
