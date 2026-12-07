## TANGENTA 0.94

TANGENTA 0.94 is about **documents that are more than one page**: **multilingual documents** with AI translation,
a **book view** that shows your brochure like a booklet on the table, everything for **long documents** (table of
contents, footnotes, cross references, running heads, clean typesetting), **156 templates** with date fields, and
a new **style dialog**. Artistic strokes now **look before they draw**, AI can **expand images** and **draw for
you**, documents from **ThurWiki, SharePoint or WebDAV** open and save back, and TANGENTA installs the way IT
departments want it on **Windows, macOS and Linux** – now also as **RPM** and with the **help in seven languages**.

### New: multilingual documents
- **Language versions per page**: add languages to a document; each page exists once per language and shares
  pictures and layout with the original.
- **Translate with AI**: a page or the whole document, keeping fonts, styles and layout.
- **What changed in the original**: changed text is marked (word comparison with arrows), and only changed parts
  are translated again.
- **Languages side by side** on screen and in the book view; PDF and print of one or all languages.
- Language picker at the bottom of the window: a pill with code and name, the list shows the state of each language.

### New: book view
- The document as a **booklet on the table**: title page on the right, turn pages with the **dog-ear**, spreads as a
  whole, objects across the spine.
- The **table is a desk**: sketches and notes next to the booklet stay visible, are never printed and stay where
  they are when you turn the page.
- **Prepare for print**: the booklet as printer's spreads for saddle stitching, with bleed and crop marks.

### New: long documents
- **Text variables**: page number, page count ("page 3 of 12"), **running heads** from a paragraph style, date and
  file name – they update themselves.
- **Table of contents** from paragraph styles, with levels, **leader dots** and page numbers that stay current;
  last tab right-aligned at the margin with leader characters (price lists, menus).
- **Footnotes** at the bottom of the text frame, numbered through, and **cross references** ("see page 12").
- **Widows and orphans** are avoided, also a single word on the last line of a paragraph.
- **Baseline grid per paragraph style** like in InDesign; **Text > Insert** and the context menu while typing offer
  fields, footnotes and cross references.
- New **style dialog** for paragraph and character styles, with "style for next paragraph", modelled on Word:
  tabs for font, spacing and indents, line spacing 1/1.5/2 with one click.

### New: templates
- **Templates (.vte)** work like Word templates: opening one gives a new, untitled document; saving never
  overwrites the template.
- **156 templates** in 15 categories – flyers, invitations, business cards, calendars, brochures, letters, menus,
  vouchers and certificates, posters, labels, social media and more – with preview pictures and **226 free font families**.
- **Choosing fonts** (Windows): the setup places the bundled fonts in the program folder and at the end opens a
  selection by group with a preview of all styles; they are installed for all users or only for you. Later under
  **Tools > Install fonts**, also for removing them. Templates look right in TANGENTA even without installing their
  fonts.
- **Date fields** such as `[DD]. [MMM] [YYYY]` or `[YYYY+1]` are filled in with today's date when you open a
  template, in the language of the page.
- **Global and own template folders**: IT can set a shared folder (also a network drive) on Windows (registry/GPO),
  Linux (`/etc/tangenta/tangenta.ini`) and macOS (configuration profile) and lock it if wanted.
- **Explorer thumbnails** for .vek and .vte files on Windows.

### New: drawing, images and AI
- **Artistic strokes look before they draw**: a depth model and the subject decide what is drawn in detail and
  what is only suggested. **Pencil and charcoal** take the texture of real drawings by style transfer,
  **Monet impressionism** paints in the manner of "Impression, soleil levant" with the colours of your photo.
- **Draw with AI** as a second opinion next to the artistic strokes, with sliders per style.
- **Expand image with AI**: fill a frame, extend to the page edge including bleed, a chosen aspect ratio or freely;
  the result is aligned with the original and the seams are matched.
- **Images as masks**: cut-out images trim or punch out other objects with their subject, not with the picture
  rectangle; **Trim and Intersect with a gap** (e.g. text over a shape with 2 mm air around the letters).
- **Adjustments docker** for colour and tone, acting on all selected objects in one undo step; **document palette**
  at the bottom with your own colours.
- **Paste cells from Excel or Calc**: recognised as a table; into formatted tables only the values.
- **Mail merge** placeholders in braces: `{Name}`.
- Perspective shadows of cut-out images start at the feet.

### New: working with documents
- **Edit documents from ThurWiki, SharePoint or WebDAV** and save them back – with locking, so two people do not
  overwrite each other.
- **Work without a document**, a loading indicator instead of an empty page, and progress for every long task.
- **Artistic text** keeps its anchor: centred text grows to both sides as you type, right-aligned text to the
  left.
- **Snapping**: proportional scaling at a corner snaps the corner to guidelines; the Shape tool snaps nodes,
  control points and image frames; with Ctrl (horizontal/vertical only) the free direction still snaps.
- **Edit > Deselect**; interface size 70 % and 75 % for 4K screens with high system scaling.

### Languages
- The **help** is now available in German, English, French, Italian, Spanish, Portuguese (Brazil) and
  Chinese (Simplified) – 17 chapters each, with the same menu and dialog names as the program.
- All messages of the program are translated, including the descriptions the AI assistant receives for its tools;
  Portuguese is consistently Brazilian Portuguese.

### Installation and deployment
- **Windows**: new setup in seven languages, as an online setup (downloads the AI models) and an offline setup
  (models built in). The **MSI** contains the AI models and takes `MODELS=All|None|Drawing|Matting` and
  `FONTS=Default|All|None|Ask|Sans,Serif,Display,Script,Mono,Decorative,Historic`.
- **macOS**: besides the disk image, an **installer package (.pkg)** in which you choose templates, fonts and AI
  models; silent installation for IT with `installer`.
- **Linux**: Debian and Ubuntu packages, now also **RPM** for Fedora 43, AlmaLinux/Rocky Linux/RHEL 9 and 10 and
  openSUSE Tumbleweed and Leap 16. Templates, fonts and AI models come as separate packages
  (`tangenta-templates`, `tangenta-fonts`, `tangenta-models`) that are installed along by default.
- **Flatpak** in two variants: with templates, fonts and style transfer, or additionally with all AI models for
  computers without internet access.

### Fixed
- **Text on path after copying**: files with duplicate object numbers (e.g. from scripts) moved text on a path to
  another object, also on another page. TANGENTA now repairs such files when opening them and reports it; copies
  made with Duplicate, Paste or Duplicate Page follow their own copied path, clone or connector.
- **4K screens**: large photos were shown incompletely when zooming (a strip at the bottom or on the side was
  missing), and they were loaded at a needlessly high resolution.
- PDF/A export on Fedora and RHEL, the cut-out assistant with wide system fonts, bold with variable fonts,
  font names with a weight ("Sniglet ExtraBold").
- PDF export in the exact page format, SuperTrace keeps small text in its own colour.
- Many fixes found while recording the tutorial videos and by the automatic release tests, which now also run on
  every supported Linux distribution and on a simulated 4K screen.

### Packages
| File | System |
|---|---|
| `TANGENTA-0.94-x64-setup.exe` | Windows 10/11, setup wizard, downloads the AI models (`/quiet`, `/passive`) |
| `TANGENTA-0.94-x64-setup-offline.exe` | Windows 10/11, setup wizard with built-in AI models |
| `TANGENTA-0.94-x64.msi` | Windows, network deployment (`msiexec /i … /qn MODELS=… FONTS=…`) |
| `TANGENTA-0.94-macos.pkg` | macOS 13 or newer, installer with templates, fonts and AI models to choose |
| `TANGENTA-0.94-macos.dmg` | macOS 13 or newer, the program only |
| `tangenta_0.94-1.debian13_amd64.deb` etc. | Debian 12/13, Ubuntu 24.04/26.04, plus `tangenta-templates`, `tangenta-fonts`, `tangenta-models` |
| `tangenta-0.94-1.fc43.x86_64.rpm` etc. | Fedora 43, AlmaLinux/Rocky/RHEL 9 and 10, openSUSE Tumbleweed/Leap 16, plus the three extra packages |
| `TANGENTA-0.94-x86_64.flatpak` | every Linux system with Flatpak |
| `TANGENTA-0.94-x86_64-models.flatpak` | the same with all AI models |

**AI features** need your own API key (OpenAI or Google Gemini for image editing and expanding, any supported
provider for translating) or a Claude subscription for the assistant; costs are billed by the provider.

**macOS:** the Mac version is not notarized by Apple yet. On first start open *System Settings → Privacy & Security*
and click *Open Anyway*, or run `xattr -dr com.apple.quarantine /Applications/TANGENTA.app`.

**Windows:** the packages are not signed yet. If Windows shows "Windows protected your PC", click *More info* → *Run anyway*.

Checksums: `SHA256SUMS-0.94.txt` (`sha256sum --ignore-missing -c SHA256SUMS-0.94.txt`).

### A free alternative to CorelDRAW
Looking for a **free CorelDRAW alternative** for Windows, macOS or Linux? TANGENTA works the way CorelDRAW users
are used to – menus, shortcuts, dockers, PowerClip-style SuperClip, PowerTRACE-style SuperTrace – opens **CDR and
CMX** files, and goes far beyond it: multilingual documents with AI translation, a book view, real 3D with a path
tracer, an AI assistant that draws vectors in your document, AI image editing and local background removal, tables
with Excel import, and all of it free and open source under the GPL.

*CorelDRAW, PowerClip and PowerTRACE are trademarks of Corel Corporation. TANGENTA is an independent project and is
not affiliated with or endorsed by Corel Corporation.*
