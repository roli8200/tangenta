# Text

TANGENTA has two kinds of text: artistic text for titles, lettering, and short labels, and paragraph text for longer text in frames. This chapter shows you how to type text, format it, fit it to a path, flow it across several frames, align it to the baseline grid, and check its spelling.

## Typing text

Choose the **Text** tool (`F8`), see also [Tools](03-werkzeuge.md#tool-text).

- **Artistic text**: Click on the drawing area and start typing. The baseline of the first line sits at the click point. Artistic text has no frame; you start each new line with `Enter`.
- **Paragraph text**: Drag out a frame and type. The text wraps automatically at the edge of the frame.

To edit existing text, click it with the Text tool. `Esc` ends editing. Text from which you have deleted all characters disappears when you end editing.

While you type, these keys apply:

| Key | Effect |
|---|---|
| `Enter` | new paragraph |
| `Tab` | insert a tab |
| `Ctrl+Left arrow` / `Ctrl+Right arrow` | one word back / forward |
| `Home` / `End` | start of line / end of line |
| `Ctrl+Home` / `Ctrl+End` | start of text / end of text |
| `Ctrl+Backspace` / `Ctrl+Del` | delete word to the left / right |
| `Shift`+click or drag | select text |
| `Ctrl+B` / `Ctrl+I` / `Ctrl+U` | bold / italic / underline |
| `Esc` | end editing |

> **Tip:** While you are typing, all keys belong to the text. Letter shortcuts such as `F` or `T` do not switch tools then.

### Text fields with automatic height {#text-autoheight}

Texts you insert in "Simple" are **text fields**: paragraph text frames whose height follows the text. The text wraps at the width of the frame; if you write more, the frame becomes taller; if you delete text, it becomes shorter. This way, text never overflows, and no empty space remains below the text.

- The handles on the left and right change the width; the frame keeps its automatic height.
- If you drag the top or bottom handle in "Advanced", the text field becomes an ordinary paragraph text frame with this fixed height.
- If you link a text field to another frame, the fixed heights of the chain apply.

Older versions of TANGENTA read a text field as a paragraph text frame with the height it had when it was saved. More about working with text fields in "Simple": [The text field](21-einfach.md#simple-textfeld).

<!-- Image: artistic text and paragraph text with a dashed frame side by side -->

## Formatting characters and paragraphs

With the Text tool and with text selected, the property bar shows:

| Field | Effect |
|---|---|
| **Font** | choose or search for a font (see below) |
| **Font size** | size in points |
| **Bold**, **Italic**, **Underline** | style of the selected characters |
| **Align Left**, **Center**, **Align Right**, **Justify** | alignment of the paragraphs |
| **Use hyphenation** | paragraph text only: hyphenates words at the end of a line |
| **Snap to baseline grid** | paragraph text only, see [Baseline grid](#baseline-grid) |

While you type, font, size, and style apply to the selected characters or to what you type next. If the text object is only selected (not being edited), the settings apply to the entire text.

For **artistic text**, the alignment also decides which point stays put when the text gets longer or shorter: left-aligned the left edge, **centered the middle**, **right-aligned the right edge**. A right-aligned artistic text therefore grows to the left as you type, a centered one to both sides. This also applies when you change the font or size or when a date field of a template is filled in. Changing the alignment alone does not move the text.

You choose the **text color** as for any object: left-click a palette color to fill the letters, right-click to give them an outline. For more, see [Fill and outline](05-fuellung-kontur.md).

### Searching for a font

In the **Font** field, type part of the name, e.g. `pop`. The list shows all fonts that contain this text anywhere in their name; upper and lower case do not matter. If several fonts match, the list of matches stays open and you pick one. If you type a complete name and press `Enter`, that font is selected. Recently used fonts appear at the top of the list.

You set which fonts the list shows under **Tools > Options … > Workspace > Text > Fonts**.

### Tabs

When you edit paragraph text, the top ruler highlights the frame.

- Click in the ruler above the frame to set a tab.
- Drag a tab sideways to move it.
- Drag it down out of the ruler to remove it.

`Tab` moves the text to the next tab stop.

### Bullets and drop caps

In the **Text** menu, you turn two paragraph formats on and off:

- **Text > Bullets**: puts a bullet in front of the paragraph.
- **Text > Drop Cap**: enlarges the first letter of the paragraph across three lines.

In "Simple", you set numbered lists (1., 2., 3. …), strikethrough and capitalization in the context bar, see [Formatting text](21-einfach.md#simple-context-text). They are kept in "Advanced".

While you type, both commands apply to the paragraph containing the cursor or to all selected paragraphs; if a text object is only selected, they apply to the entire text.

<!-- Image: paragraph with a drop cap across three lines and a bulleted list -->

### Breaking apart artistic text and converting it to curves

- **Arrange > Break Apart** (`Ctrl+K`) splits artistic text: multi-line text into lines, one line into words, one word into individual characters. The parts remain text and stay in the same place.
- **Arrange > Convert to Curves** (`Ctrl+Q`) turns text into curves. After that, you can no longer edit the text, but you can reshape each letter with the Shape tool.

### Finding and replacing text {#dlg-replace-text}

- **Edit > Select All > Text** selects all text objects.
- **Edit > Find and Replace > Replace Text …** replaces a text in the entire document. In the dialog, enter **Find what:** and **Replace with:**; **Match case** and **Whole words only** narrow the search. **Replace All** replaces every occurrence, and the status bar reports the number. A single `Ctrl+Z` undoes everything.

[Video: Designing a complete real estate flyer – photo frames, SuperClip, and typography](https://www.youtube.com/watch?v=2BEWZDCxU9A)

## Text properties docker: spacing, indents and columns {#docker-text}

The **Text properties** docker (**Window > Dockers > Text properties**) sets letter spacing, paragraph, columns and text wrap. While you edit with the Text tool, it acts on the selected characters or the paragraphs containing the cursor; otherwise it acts on the whole selected texts.

| Setting | Effect |
|---|---|
| **Character** – **Letter spacing:** | space between letters in thousandths of the font size (‰ em); negative values move letters closer |
| **Paragraph** – **Line spacing:** | distance between lines in % of the normal line height |
| **Space before:** / **Space after:** | space before or after the paragraph in points (no space is added before the first paragraph of a frame) |
| **Left indent:** / **Right indent:** | distance of the paragraph from the frame edge in mm |
| **First line:** | additional indent of the first line; negative values give a hanging indent |
| **Baseline grid:** | how the paragraph follows the document's [baseline grid](#baseline-grid): **All lines**, **First line only** or **Do not align** |
| **Avoid widows and orphans** / **At least:** | when a paragraph breaks into the next column or linked frame, at least this many lines stay together at its start and end (2 to 5). An **orphan** (first line alone at the bottom) moves the whole paragraph over; against a **widow** (last line alone at the top) more lines move along. A **single word alone on the last line** of a paragraph (a runt) is avoided too: TANGENTA moves the word before it down to the last line. New paragraph text has the setting switched on with 2 lines; it is also part of paragraph styles. |
| **Last tab right-aligned at the edge** / **Leader:** | the last tab in the paragraph jumps right-aligned to the frame edge; dots, a line or dashes fill the gap (table of contents, price list: "Coffee ....... 4.50") |
| **Frame** – **Columns:** / **Column gap:** | divides a paragraph text frame into columns of equal width; text flows from column to column and then into linked frames |

### Text wrap

Paragraph text can flow around other objects. Select the object (image, shape, curve) and set the **Text wrap** area of the docker:

- **Wrap:** **None**, **Contour** (the text follows the shape of the object) or **Rectangle** (the text avoids the surrounding rectangle).
- **Offset:** space between the object and the text in mm.

The wrap affects all paragraph text on the same page; objects on the master page affect all pages. When you move the object, the text reflows immediately. A line takes the first free space next to the object that is wide enough.

## Styles {#docker-styles}

Styles store formatting under a name. When you change a style, every object that uses it changes too. The **Styles** docker (**Window > Dockers > Styles**) manages four kinds:

- **Paragraph styles**: font, alignment, spacing and indents of a paragraph.
- **Character styles**: font, size, style, colour and letter spacing of individual characters. A character style takes precedence over the paragraph style.
- **Object styles**: fill and outline of a shape.
- **Colour styles**: a named colour for fill or outline.

**Paragraph and character styles** are created with **New …** and changed with **Edit …** in the [style dialog](#dlg-style).

For object and colour styles:

1. Format an object or a text the way the style should look and select it.
2. Choose the kind at the top and click **New …**. Enter a name. The style is created and applied to the selected object at once.
3. Apply the style to other objects by double-clicking it in the list or with **Apply**. In the Text tool, this affects only the selected characters or paragraphs.
4. To change a style, reformat an object that uses it, select it and click **Redefine**. All objects with this style follow.

For colour styles, **New …** sets the colour in the colour dialog; **As fill** and **As outline** apply it, and **Change colour …** changes it for all objects. **Rename …** and **Delete** exist for all kinds; after deleting, objects keep their look but are no longer linked to the style. Styles are saved in the document, and every change can be undone.

### Style dialog {#dlg-style}

**New …** or **Edit …** in the **Styles** docker opens the dialog **New paragraph style** / **Modify paragraph style** or **New character style** / **Modify character style**. If a text is selected or being edited when you create the style, the dialog takes its format and assigns the new style right away. When you change a style, all texts with this style follow.

**Properties**

| Field | Effect |
|---|---|
| **Name:** | name of the style, e.g. "Heading 1" or "Emphasis" |
| **Based on:** | takes the values of an existing style as a starting point; **(none – values below)** |
| **Style for following paragraph:** | paragraph styles only: after Enter at the end of a paragraph with this style, typing continues in the style chosen here, e.g. "Body text" after "Heading 1"; **(same style)** |

**Formatting**

| Field | Effect |
|---|---|
| Font and **Font size** | typeface (list with search) and size in points |
| **Bold**, **Italic**, **Underline** | style and underline |
| **Font colour** | **Choose colour …** or **Object colour**: without its own colour, the text takes the fill of the text object |
| Alignment | paragraph styles only: **Left**, **Centred**, **Right**, **Justified** |
| Line spacing | paragraph styles only: **Single line spacing**, **1.5 line spacing**, **Double line spacing** |
| Spacing and indents | paragraph styles only: buttons **Increase space above (+6 pt)** / **Decrease space above (−6 pt)** and **Increase indent (+5 mm)** / **Decrease indent (−5 mm)** |

Below them are the tabs (all of them for paragraph styles, only **Characters** for character styles):

| Tab | Fields |
|---|---|
| **Spacing and indents** | **Space above:** and **Space below:** (space to the previous or next text or object, in points), **Line spacing:** (in % of the normal line height), **Left:**, **Right:** and **First line:** (indents in mm; a negative value for the first line gives a hanging indent), **Baseline grid:** (**All lines** for body text, **First line only** for headings, **Do not align** for captions, footnotes, quotes) and **Line spacing = grid** (every line exactly one grid step high) |
| **Text flow** | **Avoid widows and orphans** with **At least:** … lines; **Last tab right-aligned at the edge** with **Leader:** **None**, **Dots ……**, **Line ____** or **Dashes – – –** |
| **Bullets and drop cap** | **Bullet**; **Drop cap over:** … lines (**none**) |
| **Characters** | **Tracking:** in thousandths of the font size |

A preview shows the style between a preceding and a following paragraph, and a line below it lists all values in words. If the style is locked by a [CI](17-ci-projekte.md#ci-rules), the dialog shows a note at the top and can only be viewed (**Close**).

## Linking paragraph text frames

If a text does not fit in its frame, let it flow into additional frames. Linked frames form a chain; the text runs from one frame into the next.

**With the tab on the frame:**

1. Edit the paragraph text with the Text tool.
2. Click the tab at the bottom edge of the frame.
3. Drag out a new frame – or click an existing paragraph text frame. Clicking an empty area creates a new frame the size of the current one.

**With the menu:**

1. Select the frames in the order you want (the first one first, more with `Shift`+click).
2. Choose **Text > Paragraph Text Frames > Link**.

**Text > Paragraph Text Frames > Unlink** breaks the chain; each frame keeps the text it currently contains.

Under **Tools > Options … > Workspace > Text > Paragraph Text Frames**, you turn **Show text frame linking** and **Show text frames** on or off.

<!-- Image: two linked paragraph text frames with a connecting arrow -->

## Text on a path

Text can follow a line or the outline of an object, such as a circle.

1. Select the text and the path (`Shift`+click) and choose **Text > Fit Text to Path**.
2. Alternatively: Select only the text, choose **Text > Fit Text to Path**, and then click the object whose outline the text should follow.

When text on a path is selected, the property bar shows:

| Field | Effect |
|---|---|
| **Distance from path** | lifts the text off the path (in mm) |
| **Offset along path** | moves the start of the text along the path |
| **Mirror Side (text on the other side)** | puts the text on the other side of the path |
| **Straighten Text** | detaches the text from the path again |
| **Convert to Curves (Ctrl+Q)** | turns the text into curves |

**Text > Straighten Text** also detaches the text from the path.

<!-- Image: lettering running around the top of a circle -->

## Checking spelling {#dlg-spell}

### While typing

If automatic checking is on, TANGENTA underlines unknown words in red. The word directly before the cursor is checked only once you continue typing.

Right-click a word underlined in red:

- A suggestion (bold) replaces the word.
- **Ignore All** skips the word in the entire document.
- **Add to Dictionary** adds the word to your own dictionary.

### Checking the entire document

**Text > Spell Check …** (`Ctrl+F12`) checks all texts one after another. If a text is selected, the check starts there.

| Field / button | Effect |
|---|---|
| **Not in dictionary:** | the word found, in its context |
| **Replace with:** | the replacement; clicking a suggestion in the list puts it here, double-clicking replaces immediately |
| **Replace** | replaces the word and continues searching |
| **Ignore** | skips this occurrence |
| **Ignore All** | skips the word everywhere |
| **Add** | adds the word to your own dictionary |

When the check finds nothing more, it reports "Spell check complete.".

### Settings

Under **Tools > Options … > Workspace > Text > Spell Check**:

- **Perform automatic spell checking**
- **Error visibility:** in all text frames or only in the selected one
- **Show (spelling suggestions):** number of suggestions in the context menu
- **Add corrections to QuickCorrect**: When you choose a suggestion in the context menu, the correction is added to QuickCorrect as replacement text and applied automatically as you type from then on.
- **Show ignored errors**

The dictionary follows the language you set under **QuickCorrect**.

## QuickCorrect

QuickCorrect improves text as you type. You set it up under **Tools > Options … > Workspace > Text > QuickCorrect**:

| Setting | Effect |
|---|---|
| **Capitalize first letter of sentences** | capitalizes the first letter after the end of a sentence |
| **Correct two initial, consecutive capitals** | "TAngenta" becomes "Tangenta" |
| **Capitalize names of days** | days of the week start with a capital letter |
| **Language:** | German (Switzerland), German (Germany), English, or French; also determines the spell check dictionary |
| **Change straight quotes to typographic quotes** | replaces `"` and `'` as you type with the characters under **Single: Open** / **Close** and **Double: Open** / **Close** |
| **Use straight quotes after numbers** | keeps inch and minute marks straight after numbers |
| **Replace text while typing** | replaces abbreviations with the replacement text |
| **Replacement text:** | entries of the form `old=new`, separated by semicolons or new lines, e.g. `eg=e.g.;br=Best regards` |

## Installing bundled fonts {#dlg-fonts}

TANGENTA comes with 226 free font families (licenses OFL, Apache and similar). Installed fonts are available in all programs, for example in Word too.

**Windows:** You choose the fonts already in the setup, and the setup installs them directly in Windows: all of them with the typical installation, the selected ones with the custom installation (**Fonts** tab, see [Installation](01-erste-schritte.md#setup-custom)). Later you change the selection under **Settings > Apps > TANGENTA > Modify**, **Fonts** tab. **Tools > Install fonts …** explains this way; if the setup has kept a copy of itself, **Open Setup** opens it directly at **Change**.

The **Install fonts** dialog appears only if the fonts are in the program folder, for example in an installation created by an older version of TANGENTA:

| Part | Purpose |
|---|---|
| List on the left | fonts by group (sans-serif, serif, display, handwriting, technical, decorative, historic); for each family the number of styles, the license and the status |
| **Search** | shows only families whose name, group or license contains the search text |
| Preview on the right | all styles of the selected family with your own sample text and in a size you choose; the preview comes directly from the font file, nothing is installed for it |
| **All**, **None**, **Recommended**, **As installed** | checks all boxes, clears all of them, selects about 30 popular families from all categories or restores the current state |
| **For all users of this computer** | installs to `C:\Windows\Fonts`; Windows asks for administrator rights |
| **Only for me** | installs only for the signed-in user, without administrator rights |

A check mark means: install or keep installed. If you clear the check mark of an installed family, **Apply** removes it again. The **Status** column shows beforehand what will happen ("will be installed", "will be removed"), the line at the bottom shows the total. Families that are already on the computer from another source are shown in the list as "already on the system"; TANGENTA does not change them.

If the fonts are in the program folder, templates and documents with bundled fonts look right in TANGENTA even without installing them: when opening, TANGENTA loads the missing fonts for its own use. If a font is missing entirely (on Windows: not selected in the setup), TANGENTA shows a similar one. You only need to install them if you also need them in other programs or want to see them in the font list at all times.

On macOS you choose the fonts in the installer (**Customize**), on Linux with the package `tangenta-fonts`.

<!-- Image: Install fonts dialog with a preview of Barlow -->

## Font substitution when opening {#dlg-font-match}

When you open or import a file from another program (e.g. CDR or PDF) whose fonts are not installed on your computer, the **Font Substitution** dialog appears. For each missing font, it lists:

| Column | Content |
|---|---|
| **Font in the file** | name and style (bold, italic), and whether the outlines are embedded in the file |
| **As in the file** | text sample as it looks in the file (if embedded) |
| **Replace With** | the substitute font |
| **As Imported** | text sample with the selected substitute font |

Under **Replace With**, you can choose:

- similar installed fonts, with a percentage showing how well they match. The text remains editable.
- **As curves – exactly as in the file**: only with embedded outlines. The text looks exactly like the original but can no longer be edited as text.
- **Other Font …**: any installed font.

**Get Font** opens the font on Google Fonts (if it is available there), free alternatives, or a web search for the name. If you have installed a font in the meantime, click **Reload Fonts**: TANGENTA loads the new fonts and compares again.

Click **Import** to open the file with these substitutions, or **Cancel**.

<!-- Image: Font Substitution dialog with two missing fonts -->

## Baseline grid {#baseline-grid}

The baseline grid is a set of evenly spaced horizontal lines across the page. Paragraph text can place its lines on it, so lines in adjacent columns and frames sit at exactly the same height.

### Showing and setting up

- **View > Baseline grid** shows and hides the grid.
- **View > Snap To > Baseline grid** makes objects snap to the lines when you move them.
- You set the values under **Tools > Options … > Document > Grid** in the **Baseline grid** section:

| Setting | Effect |
|---|---|
| **Top line (from top):** | distance of the first line from the top edge of the page |
| **Line spacing:** | distance from line to line (in mm) |
| **Bottom line (from bottom):** | minimum distance of the last line from the bottom edge of the page |
| **Color:** | color of the lines |
| **Snap to grid** | snapping to the lines (as in the **View > Snap To** menu) |
| **Show grid** | grid visible (as with **View > Baseline grid**) |
| **Snap paragraph text to grid** | allows paragraph text to place its lines on the grid |
| **Reset moved lines (n)** | returns all individually moved lines to their places |

### Aligning paragraph text to the grid

1. Under **Tools > Options … > Document > Grid**, turn on **Snap paragraph text to grid**.
2. Select a paragraph text frame or edit it with the Text tool.
3. In the property bar, click **Snap to baseline grid**.

The lines of the frame now sit on the lines of the grid. For linked frames, the setting applies to the entire chain. The button is only active for paragraph text and only if the document allows snapping to the grid.

The grid belongs to the **document**: all frames on all pages align to the same lines, so lines in neighbouring columns and frames sit at the same height. The button on the frame only exempts a whole frame.

### Paragraph styles and the baseline grid {#grid-per-paragraph}

How closely a paragraph follows the grid is set in the **paragraph style** (style dialog, **Spacing and indents** tab, or the **Text properties** docker), field **Baseline grid:**

| Setting | typical for | Effect |
|---|---|---|
| **All lines** | body text (default) | every line sits on a grid line |
| **First line only** | headings | the first line sits on the grid, further lines use their own, tighter line spacing |
| **Do not align** | captions, footnotes, quotes in small type | own line spacing, independent of the grid |

The next paragraph with **All lines** always snaps back, so body text continues on the grid after a heading or caption.

- **Space above/below** is rounded up to whole grid lines. The style dialog shows below how many grid lines the spacing results in.
- **Line spacing = grid** chooses the line spacing so that every line is exactly one grid step high (two or more steps for large type). Recommended for body text: then there are no gaps.


### Editing lines with the mouse

When the grid is shown, handles appear on the lines beside the page. Drag them with the Pick tool:

| Handle | Effect |
|---|---|
| drag the first or last line | stretches or compresses the grid; the other end line stays put |
| drag any other line | moves only this line, e.g. for titles and subtitles |
| `Ctrl`+drag | moves only the dragged line (including the first or last) |
| `Shift`+drag | moves the entire grid |
| double-click a handle | resets a moved line |
| right-click a handle | menu with **Reset baseline**, **Reset all baselines**, and **Set up baseline grid …** |

A moved line keeps its offset even if you later change the spacing or the top line of the grid.

<!-- Image: page with baseline grid, handles at the page edge, two columns of paragraph text on the lines -->
