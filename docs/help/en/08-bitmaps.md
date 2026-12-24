# Bitmaps

This chapter describes how you bring photos and other pixel images into TANGENTA, adjust them, apply effects, convert them to vectors, improve them with AI, and cut them out. Most commands are in the **Bitmaps** menu; you find some color corrections under **Effects > Adjust**.

## Importing images

- **File > Import …** (`Ctrl+I`) places one or more images in the current document.
- **File > Open …** (`Ctrl+O`) opens an image as a new document (page size A4).
- **Insert > Image from Search …** or **Bitmaps > Image Search …** searches the internet for free photos and icons, see [Image Search](10-bildersuche.md#dlg-image-search).
- **Bitmaps > Generate Image with AI …** lets an AI paint an image from your description, see [Generate Image with AI](#dlg-ai-generate).

TANGENTA reads all image formats that Qt supports (PNG, JPEG, TIFF including 16-bit, WebP, GIF, BMP …), plus PSD and PCX.

### Camera raw files

You open and import raw files from digital cameras like any other image, for example NEF, NRW, CR2, CR3, CRW, ARW, SRF, SR2, DNG, RAF, ORF, RW2, PEF, SRW, RWL, 3FR, IIQ, X3F, ERF, KDC, MRW, and RAW. TANGENTA develops them on import with 16 bits per channel, the camera's white balance, and the sRGB color space. After that, you edit the image like any other, for example with the [Image Adjustment Editor](#dlg-image-adjust).

> **Tip:** Under **Tools > Options > Global > Filters > Associate**, you can specify that NEF files open in TANGENTA when double-clicked (on Windows).

## Converting to a bitmap {#dlg-convert-bitmap}

**Bitmaps > Convert to Bitmap …** converts the selected vector objects into a pixel image.

| Field | Effect | Default |
|---|---|---|
| **Resolution:** | 36 to 2400 dpi; more dpi gives a sharper but larger image | the rendering resolution under **Tools > Options … > Document > Page Size** |
| **Transparent background** | the image stays transparent around the objects; without the check mark it is filled with white | on |

## Crop bitmap, color mask, mode {#bitmap-commands}

| Command | Effect |
|---|---|
| **Bitmaps > Crop Bitmap** | For a cropped image (frame smaller than the image), the pixels outside the frame are removed permanently. The file becomes smaller. |
| **Bitmaps > Bitmap Color Mask …** | Hides a color: choose the color under **Hide Color**, and under **Tolerance** (0–100 %) set how far similar colors are included. |
| **Bitmaps > Mode** | Converts the image to **Black and White (1-bit) …** (with **Threshold**), **Grayscale (8-bit)**, **Grayscale (16-bit)**, **Duotone (8-bit) …**, or **Duotone (16-bit) …** (two colors, weighting of the second color). |
| **Bitmaps > Resample …** | Recalculates the image to a new resolution, see below. |
| **Bitmaps > Straighten Image …** | Straightens a skewed image, see below. |

The dialogs of **Black and White (1-bit) …** and **Duotone …** are described in [Bitmap effects in detail](19-bitmap-effekte.md#fx-mode-bw).

### Bitmap Color Mask {#dlg-color-mask}

**Bitmaps > Bitmap Color Mask …** makes one color of the image transparent, such as a white background. The preview shows the result on a checkerboard.

| Field | Effect | Default |
|---|---|---|
| **Hide color:** | the color that should disappear (color field) | White |
| **Tolerance (%):** | 0 to 100: how much a color may deviate and still be hidden; higher values also take similar tones (shadows, anti-aliasing) | 10 |

### Resample {#dlg-resample}

**Bitmaps > Resample …** recalculates the image to a new pixel count. The size on the page stays the same.

| Field | Effect |
|---|---|
| **Resolution:** | 10 to 4800 dpi, relative to the size on the page; the current resolution is suggested. Lower values make the file smaller (e.g. 150 dpi for the screen, 300 dpi for print); higher values do not make an image sharper |
| **New size:** | shows the resulting pixel count |

### Straighten Image {#dlg-straighten}

**Bitmaps > Straighten Image …** straightens a skewed photo or scan, with preview.

| Field | Effect | Default |
|---|---|---|
| **Rotation angle (0.1°):** | −450 to 450 in tenths of a degree, i.e. −45° to +45°; 15 means 1.5° | 0 |
| **Crop (1/0):** | 1: the image is enlarged just enough that no slanted edges remain (the edges are cut off); 0: the image is only rotated, and transparent wedges appear in the corners | 1 |

## Preview dialogs

Almost all image commands open a dialog with a preview:

- Below the preview, you switch between **Result Only** and **Before/After**. In Before/After, the left half shows the original and the right half the result.
- To the right of the sliders is a histogram of the result.
- Transparent areas appear on a checkerboard.
- **OK** applies the result to the entire image at full resolution. Each application is one undo step (`Ctrl+Z`).

Under **Tools > Options > Global > Bitmap Effects**, you specify which preview method the dialogs open with and whether they show the most recently used values.

## Image Adjustment Editor {#dlg-image-adjust}

**Bitmaps > Image Adjustment Editor …** combines the most important photo corrections in one dialog.

![Image Adjustment Editor with before/after preview and sliders](img/dlg-image-adjust.jpg)

| Setting | Effect |
|---|---|
| **Auto Adjust** | Switch: stretches the tonal range automatically before the sliders take effect. |
| **Temperature** | warmer (more yellow) or cooler (more blue) |
| **Tint** | shift between green and magenta, against color casts |
| **Saturation** | stronger or paler colors |
| **Brightness** | entire image lighter or darker |
| **Contrast** | difference between light and dark |
| **Highlights** | only the light areas |
| **Shadows** | only the dark areas |
| **Midtones** | the middle brightness levels |

**Reset to Original** sets all sliders to zero and turns automatic adjustment off.

**Bitmaps > Auto Adjust** applies only the automatic tonal correction, without a dialog.

### More color corrections {#dlg-color-corrections}

Under **Effects > Adjust** and **Effects > Correction**, more corrections with preview are available. Each dialog with all its fields is described in the chapter [Bitmap effects in detail](19-bitmap-effekte.md#fx-adjust-bci):

| Command | Brief description |
|---|---|
| **Contrast Enhancement**, **Local Equalization …** | improve contrast globally or by area |
| **Sample/Target Balance …** | for shadows, midtones, and highlights, take a **Sample** with the eyedropper in the preview and assign a **Target color** to each |
| **Tone Curve …** | see [Tone curve](#dlg-tone-curve) |
| **Brightness/Contrast/Intensity …** (`Ctrl+B`), **Color Balance …** (`Ctrl+Shift+B`), **Gamma …** | classic sliders |
| **Hue/Saturation/Brightness …** (`Ctrl+Shift+U`) | shift colors, saturation, and brightness |
| **Selective Color …** | change a **Colors** range (Reds, Yellows … Blacks) in cyan, magenta, yellow, and black, **Relative** or **Absolute** |
| **Replace Colors …** | replace an **Old color** (also with the eyedropper) with a **New color**; **Range**, hue, saturation, brightness |
| **Desaturate** | convert to grayscale |
| **Channel Mixer …** | for each **Output channel**, mix the proportions of red, green, blue, and a constant |
| **Invert**, **Posterize …** | negative; reduce the number of tone levels |

## Tone curve {#dlg-tone-curve}

**Effects > Adjust > Tone Curve …** changes the brightness distribution with a curve. The input value runs horizontally, the output value vertically; the diagonal means "no change".

1. Under **Active channel**, choose RGB (all channels) or a single channel (**Red**, **Green**, **Blue**).
2. Click the curve to set a point and drag it. Up makes it lighter, down darker. A slight S shape increases contrast.
3. To remove a point, drag it far out of the field. Two points always remain.
4. **Reset Active Channel** resets only the curve of the selected channel.

![tone curve with an S curve in the RGB channel](img/dlg-tone-curve.jpg)

## Bitmap effects {#dlg-bitmap-effects}

In the **Bitmaps** menu, the effects are arranged in groups:

| Group | Effects |
|---|---|
| **3D Effects** | 3D Rotate, Perspective, Sphere, Cylinder, Page Curl, Emboss, Pinch/Punch |
| **Art Strokes** | Posterize, Charcoal, Impressionist, Watercolor, Scraperboard, Wavy Paper, Sketch pad, Oil Paint |
| **Blur** | Smooth, Soften, Gaussian blur, Motion blur, Radial blur, Zoom blur |
| **Color transform** | Solarize, Psychedelic, Halftone |
| **Contour** | Find edges, Edge detect, Trace contour |
| **Creative** | Fabric, Glass Block, Frame, Smoked Glass, Crystallize, Mosaic, Vignette |
| **Distort** | Pixelate, Ripple, Swirl, Wind, Tile, Diffuse |
| **Noise** | Add noise, Remove noise |
| **Sharpen** | Sharpen, Unsharp mask |

Every effect with settings opens a preview dialog with sliders. **Reset** restores the defaults. Each of these dialogs with all fields, ranges and defaults is described in the chapter [Bitmap effects in detail](19-bitmap-effekte.md); `F1` or **?** in the dialog jumps straight to the matching section.

**Applied to an image**, the effect changes the pixels directly.

**Applied to a vector object, a text, or a group**, the effect is attached as a live effect: the object remains editable. The **Effects** docker lists the object's effects; there you can show and hide, edit, reorder, or delete them, or convert them permanently into a bitmap with **Apply Effects** (see [Effects](07-effekte.md#docker-effects)).

### Special dialogs

**Cylinder**, **Page Curl** and **Frame** (Creative) have their own dialogs: see [Cylinder](19-bitmap-effekte.md#fx-3d-cylinder), [Page Curl](19-bitmap-effekte.md#fx-3d-pagecurl) and [Frame](19-bitmap-effekte.md#fx-creative-frame). On a SuperClip frame, the **Frame** effect clips the contents at the calculated edge.

### Drawing and painting as if by hand

**Sketch pad**, **Charcoal**, **Watercolor**, and **Impressionist** work like an artist: they first simplify the picture (foliage, nets, and small clutter become calm areas), then draw the outlines, and finally add tone, hatching, or color. A control with the same name works the same way in all of them:

- **Detail (sparse – rich)**: on the left a quick sketch of the large shapes, on the right every detail.
- **Looseness**: on the left clean, continuous lines, on the right loose sketch strokes with searching lines.
- **Leave / Erase / Reserve Highlights**: how much of the bright areas stays white paper.
- **Open Edge**: the drawing fades irregularly into the paper toward the edge of the picture.

In **Sketch pad** you also control hatching, hatch spacing, direction (following the form or always at the **Hand Angle**), cross-hatching in the shadows, the **pencil grade** from H (light and fine) to 6B (soft and dark), and the paper texture. **Charcoal** adds **Charcoal on Areas** and **Smudge**; **Watercolor** adds a **Pencil Underdrawing** that shows through the washes, and **Color Strength**.

**Impressionist** has the **Style** list at the top: Monet (after "Impression, Sunrise": TANGENTA first looks at the image – what is near and essential is worked out, the distance only hinted in the haze –, lays a thin ground with a few deliberate marks and then paints it all by style transfer with the brushwork of Monet's painting; **Brushwork of the model** sets how strongly, **Colours (photo – model)** whether the photo's colours stay or Monet's colour harmony is used), Renoir (soft and warm), Pissarro (dense, crossed strokes), Sisley (light and cool), Van Gogh (long, sweeping brushstrokes with outlines), Seurat (dots of pure color), and Cézanne (slanted color planes with blue outlines). **Stroke Length** and **Colored Shadows** start from the chosen style (middle = like the painter); **Canvas Showing** and **Outlines** add to it.

**Drawing models:** Sketch pad, Charcoal, and the Watercolor underdrawing draw the outlines as if by hand with the “Informative Drawings” models (MIT license); with the depth model “Depth Anything V2” (Apache-2.0), TANGENTA sees what lies in front and what is only hinted at in the distance. If they are missing, the dialog shows **Download Drawing Models** at the top: two drawing models of about 17 MB each and the depth model of about 27 MB, about 61 MB in total, downloaded once and verified with a checksum. Without the models TANGENTA computes the lines itself; all controls still work. The effects compute in the background: the mouse pointer shows the hourglass, and a progress bar runs below the preview.

[Video: Bitmap effects at a glance: 8 effects on one photo](https://www.youtube.com/watch?v=zhL5F3JGeNI)

[Video: Photo with a frayed frame and red tint – frame effect and multiply](https://www.youtube.com/watch?v=ErBpKuSLqDo)

### Draw with AI {#dlg-ai-art}

**Bitmaps > Art Strokes > Draw with AI …** is the second opinion on the computed strokes: an image model (OpenAI or Google Gemini, account as in [Optimize Image with AI](#dlg-ai-image)) redraws the image.

- **Style**: **Pencil sketch**, **Charcoal drawing**, **Ink drawing**, **Watercolor**, or **Impressionism** with **In the style of** Monet, Renoir, Pissarro, Sisley, van Gogh, Seurat, or Cézanne.
- **Settings**: sliders as for the computed strokes, depending on the style, e.g. **Details**, **Outlines**/**Edge**, **Looseness**, **Hatching**, **Hardness**, **Smudge**, **Water**, **Color strength**, **Stroke size**, **Stroke length** and **Lights**. The image models have no style sliders of their own; TANGENTA writes the setting as an instruction into the request. In the middle (default) nothing is added, towards the ends ever more clearly. The effect is therefore less exact than with the computed effects. **Closeness to photo** applies to all styles: low = free interpretation of the subject, high = shapes and details as in the photo (with gpt-image-1 also the "input_fidelity" setting). The sliders are remembered per style.
- **Wish**: in addition, e.g. "background only hinted".
- **Draw** sends the image to the AI; each further request gives a new **variant**, with the original on the left for comparison.
- **Apply** replaces the pixels of the image (can be undone). Cut-out images stay cut out.

The AI keeps composition and proportions but invents details anew. The computed effects, on the other hand, work without the internet, exactly on the original, and as live effects.

## SuperTrace and Quick Trace {#dlg-trace}

> **Workflow:** Step by step under [Tracing a logo or sketch](18-ablaeufe.md#workflow-trace).

SuperTrace converts a pixel image into vector curves, for example a scanned logo.

- **Bitmaps > Quick Trace** traces without a dialog. You choose which preset it uses under **Tools > Options > Workspace > SuperTrace** (**Quick Trace:** "Last used" or a fixed image type). There, **Performance** also controls how much the image is reduced beforehand (faster versus more accurate).
- **Bitmaps > Outline Trace** opens the **SuperTrace** dialog with a preset: **Line Art**, **Logo**, **Detailed Logo**, **Clipart**, **Low-Quality Image**, or **High-Quality Image**.

![SuperTrace dialog with before-and-after preview](img/dlg-trace.jpg)

### Preview

At the top, you choose the **Preview**: **Before and After**, **Large Preview**, or **Wireframe Overlay** (with adjustable **Transparency**). The mouse wheel zooms, and you pan the view with the mouse; there are also buttons for Zoom In, Zoom Out, and Fit Whole Image.

### Settings tab

| Setting | Effect |
|---|---|
| **Type of image** | preset as above; sets all sliders accordingly |
| **Detail** | Low detail merges small spots with their surroundings. |
| **Smoothing** | Smooths the outlines and saves nodes. |
| **Corner smoothness** | Higher values round off corners. |
| **Delete original image** | The image is removed after tracing. |
| **Remove background** | Leaves out the background color: **Automatically choose color** (most frequent edge color) or **Specify color:** (color swatch or eyedropper, then click in the preview) |
| **Remove color from entire image** | Without the checkmark, only the areas of this color that touch the image edge disappear. |
| **Merge adjacent objects of the same color** | fewer, larger curves |
| **Remove object overlap** | Each color area lies only in its own region instead of being stacked on top of each other. |
| **Group objects by color** | Curves of the same color go into one group. |
| **Detect gradients** | Color gradients become real gradient fills instead of many color steps. For logos with a background, turn on **Remove background** first. With **Contour lines**, this avoids lines at the color steps of a gradient. |

At the top right, you choose the **Trace type**:

- **Outline (areas)**: colored areas, as described above.
- **Centerline (strokes)**: dark lines become strokes along their middle, with an adjustable outline width. Suited to line drawings, plans, and handwriting.
- **Contour lines (outlines only)**: only the outlines of the areas as lines, for example for cutting plotters or lasers.

While TANGENTA recalculates after a change, the preview shows **Recalculating …**; afterwards it shows the current state.

### Colors tab

Under **Number of colors**, you set how many colors are used for tracing; **Sort by** orders the list by **Frequency** or **Similarity**. Select several colors and click **Merge** to combine them into one color; **Edit …** changes the selected color.

### Result

**Trace Result Details** shows the number of curves, nodes, and colors. With the **Undo** and **Redo** buttons, you step back and forward within the dialog, **Reset** restores the preset, **Options …** opens the SuperTrace options, and **Help** shows brief instructions. **OK** creates the curves as a group.

[Video: Image outline for laser and vinyl cutters: cut line around a figure](https://www.youtube.com/watch?v=NNYndGIMJc4)

## Centerline trace {#trace-centerline}

**Bitmaps > Centerline trace …** turns line drawings, plans, handwriting or signatures into open lines along the middle of the strokes – unlike SuperTrace, which traces outlines as areas. The lines get the measured stroke width as outline and round ends.

| Setting | Effect |
|---|---|
| **Threshold (0 = automatic):** | from which brightness a pixel counts as a stroke; 0 determines the threshold automatically |
| **Shortest line (pixels):** | shorter pieces are dropped (specks, frays) |
| **Smoothing:** | higher = fewer nodes, calmer lines |
| **Same width (1/0):** | 1: one common outline width in one curve; 0: each line with its own width as its own curve |

The preview shows the image faded with the lines found in red. The result is placed above the image; crossings split the lines into separate subpaths.

## Generate Image with AI {#dlg-ai-generate}

**Bitmaps > Generate Image with AI …** has an image model paint an image from your description: a photo, an illustration, a watercolor. This helps where the [Image Search](10-bildersuche.md#dlg-image-search) finds no suitable free photo. In "Simple", the same dialog opens from the **Elements** tab, the **AI** tab and **AI Image …** in the context bar of an empty photo frame, see [Generate Image with AI in "Simple"](21-einfach.md#simple-elemente-ai).

1. Under **What should the image show?**, describe the subject in your own words, for example "sunflower field in evening light, mountains in the background". `Enter` generates the images, `Shift+Enter` starts a new line.
2. Choose the **Style**: **Photo**, **Illustration**, **Watercolor**, **Flat** (simple shapes in clear colors, without gradients), **3D**, **Drawing**, **Oil Painting** or **Comic**.
3. Check the **Aspect ratio:** (see below) and, under **Variants:**, choose how many images the AI paints: 1, 2, 3 or 4.
4. Click **Generate Images**. The [progress window](09-ki.md#ai-progress) shows what is happening; you can cancel the request there. The AI usually needs half a minute to two minutes.
5. Under **Variants**, click the best image. **Generate More Variants** asks the AI again; the previous variants stay.
6. Insert the variant with one of the buttons at the bottom. A double-click on a variant works like the button shown in bold.

| Aspect ratio | Preselected when … |
|---|---|
| **Same as frame** | a photo frame is selected |
| **Same as image** | an image is selected |
| **Same as page**, for example "(A4 Portrait)" | none of these is selected |
| **Square (1:1)**, **Landscape (3:2)**, **Portrait (2:3)**, **Widescreen (16:9)** | free choice |

OpenAI paints images with 1024 × 1024, 1536 × 1024 or 1024 × 1536 pixels; TANGENTA orders the closest format and crops it centered to the chosen aspect ratio. Google Gemini receives the aspect ratio with the request.

| Button | Effect |
|---|---|
| **Insert** or **Insert as New Image** | The variant is placed as a new image in the middle of the page: in the aspect ratio of the page as large as the page, otherwise at most 60% of the page. |
| **Place in Frame** (a photo frame is selected) | The variant fills the frame. A double-click on the frame selects the image inside it, for moving it. |
| **Replace Image** (an image is selected) | The variant replaces the pixels of the image. Position, size, frame and effects stay; TANGENTA crops a different aspect ratio centered. |

Inserting is one undo step. The name of the image (**Layers** tab or Object Manager) states its origin, for example "AI image (OpenAI, gpt-image-2): Sunflower field in evening light". Your description becomes the [alt text](04-objekte.md#dlg-alt-text) of the image.

### For print: increasing the resolution

An image from the AI has at most about 1500 pixels. On an A4 sheet, that is about 125 dpi; print needs about 300 dpi. For paper formats, the dialog therefore shows below the button how many dpi the image has at the chosen size and offers **Then increase the resolution for print** (turned on; TANGENTA remembers your choice). If the checkbox is checked and the image is below 300 dpi, [Increase Resolution with AI](#dlg-ai-upscale) opens with the new image after inserting. Upscaling runs on your computer and costs nothing. For screen formats in pixels (Instagram, presentation), this option is missing; there the AI's image is enough.

### AI account, data and costs

- The dialog needs an [AI account](09-ki.md#dlg-ai-accounts) for **OpenAI** or **Google Gemini** with an API key, like [Optimize Image with AI](#dlg-ai-image). Under **AI access:**, choose the account, the image model and, for OpenAI, the quality (**High**, **Medium** as the default, **Low**). Without a suitable account, the dialog shows a note with **Set Up AI …**.
- Above the **Generate Images** button, the dialog says where the description goes: your description (with the style, supplemented in English) is sent to the selected provider and processed there. TANGENTA does not send any images from your document.
- Billing is by usage with the provider, not by TANGENTA. Each variant is a separate image: 4 variants cost about twice as much as 2. OpenAI paints all variants in one request, Gemini one after the other.
- The AI does not put any lettering into the image unless the description asks for it. It is better to set titles and texts on top of it as text in TANGENTA: they stay sharp and editable.

> **Caution:** Check images from the AI carefully before printing, especially hands, faces and lettering. The provider's terms of use apply to images from the AI.

## Optimize Image with AI {#dlg-ai-image}

**Bitmaps > Optimize Image with AI …** improves a selected photo with an AI service. Under **Method**, you choose between two approaches:

- **AI edits the image**: An image model (OpenAI or Google Gemini) edits a copy of the image. TANGENTA transfers the result to the original.
- **AI suggests slider values**: The AI sees a reduced copy and only suggests values for the sliders; the calculation is done in TANGENTA on the original. Fast and inexpensive, but limited to these sliders.

Both methods require an [AI account](09-ki.md#dlg-ai-accounts) with your own API key. **Set Up …** next to the **AI Account** field opens **Tools > Options > Global > AI** directly.

![Optimize Image with AI dialog, method "AI edits the image"](img/dlg-ai-image.jpg)

### Why the AI Account field is grayed out

The field is locked if no suitable account is set up. The dialog then shows a note.

- The **Claude (subscription via Claude Code)** account cannot pass images and never appears here.
- For **AI edits the image**, only **OpenAI** and **Google Gemini** accounts appear, because only these offer an image model.
- For **AI suggests slider values**, Claude with an API key, DeepSeek, Ollama, and LiteLLM are also suitable, provided the selected model can see images.

### AI edits the image

1. Choose the **AI Account** and, under **Image model**, the provider's model (for OpenAI, for example, gpt-image-2, gpt-image-1.5, gpt-image-1-mini; for Gemini, gemini-2.5-flash-image or gemini-3-pro-image-preview). You can type in your own model names. For OpenAI, you also choose the quality **High**, **Medium**, or **Low**: higher is more accurate, takes longer, and costs more.
2. Under **Target**, choose the look you want: **Natural and balanced**, **Vivid, strong colors**, **Warm**, **Cool**, **Bright and friendly**, **Atmospheric, darker**, or **For print**.
3. Under **Improve**, check the tasks:
    - **Remove color cast, white balance**
    - **Exposure and contrast**
    - **Natural, vivid colors**
    - **Enhance the sky**
    - **Sharpen, bring out details**
    - **Remove noise**
    - **Smooth skin (portrait)**
    - **Restore old photo**
    - **Colorize black-and-white photo**
4. Under **Request**, you can also describe in your own words what should change, for example "sky a bit bluer, faces brighter".
5. Under **Apply**, choose how the result gets into the image (see below).
6. Click **Let AI Edit** (Enter in the **Request** field does the same). The response usually takes half a minute to two minutes.

#### Apply: color and light or AI image

- **Apply color and light to the original**: The original keeps its full resolution, color depth, and sharpness. The AI's colors, white balance, exposure, and large-area corrections are transferred. This is the default.
- **Use AI Image**: The AI's image replaces the original. It has at most 1536 pixels and is upscaled to the original size; details may change.

The tasks sharpen, remove noise, smooth skin, restore, and colorize change image content. They cannot be transferred as color and light: if you check one of them, TANGENTA automatically sets **Apply** to **Use AI Image**.

> **Tip:** If the AI has shifted or redrawn the image, the dialog reports it. With "color and light", mainly the overall color and brightness are then transferred.

#### Variants, amount, and fine-tuning

Each further click on **Another Variant** sends a new request and creates another variant. Under **Variant**, you compare all results.

| Slider | Effect |
|---|---|
| **Amount (%)** | 0 % = original, 100 % = the AI's result, up to 150 % amplified |
| **Local (%)** | only with "color and light": how finely the AI's large-area corrections (sky, brightened areas) are transferred; 0 = a single color mapping for the whole image |
| Temperature, Tint, Saturation, Brightness, Contrast, Highlights, Shadows, Midtones | fine-tuning as in the [Image Adjustment Editor](#dlg-image-adjust) |
| **Stretch tonal range first (like Auto Adjust)** | automatic tonal correction before the sliders |

**OK** applies the selected variant with all sliders to the image.

### AI suggests slider values

1. Choose the **AI Account**, **Target**, and, under **The AI may change**, the permitted areas: **Color cast (temperature, tint)**, **Exposure and contrast**, **Saturation**.
2. Enter a **Request** if needed.
3. Click **Ask AI**. The AI sets the sliders; a comment from the AI appears below the button.
4. Adjust the sliders if needed or click **Ask AI Again**. **OK** applies the values.

### Costs

Billing is by usage with the provider, not by TANGENTA. For image editing, TANGENTA sends the image at a maximum of 1536 pixels; for slider suggestions, a reduced copy.

## Increase Resolution with AI {#dlg-ai-upscale}

> **Workflow:** Step by step under [Upscaling images for print](18-ablaeufe.md#workflow-upscale).

A photo that appears large in print needs many pixels: about 300 dpi at the printed size. If it has too few, it looks blurry or pixelated. **Bitmaps > Increase Resolution with AI …** upscales the image to more pixels. An AI adds fine details that are missing in the original; this looks sharper than ordinary enlarging.

- The size on the page stays exactly the same. Only the pixels are replaced; frame, cropping, rotation and effects stay as they are.
- Everything is computed on your computer. No image leaves the computer, and there are no costs.
- A JPEG stays a JPEG (high quality), an image with transparency is saved as PNG. This keeps the files reasonably small.

Select an image and open the dialog. In "Simple", you can also use **Increase Resolution** in the context bar or in the **AI** tab.

| Field | Meaning |
|---|---|
| **Image:** | the image's pixels and its size on the page in mm |
| **Resolution:** | the effective resolution in dpi at this size |
| **Target:** | **For print: 300 dpi** (default), **For large prints: 400 dpi**, **Double size (2 ×)** or **Quadruple size (4 ×)**. Below it you see the new pixels, the factor, the new resolution and the approximate file size. If the image already meets the target, the dialog reports "nothing to do here". TANGENTA does not upscale by more than a factor of eight. |
| **Quality:** | **Best quality (photos)**: model Real-ESRGAN x4plus, for photos. **Fast**: model Real-ESRGAN General x4v3, about ten times faster, slightly softer. Below it you see about how long it takes and whether the processor or the graphics card computes. |
| **Images:** | **Only the selected image** or **All images below … dpi** in the document. The threshold is 300 dpi; the dialog states how many images are below it. All pages, the master page and all languages of a multilingual document are counted, each with its size on the page. |

**Preview:** On the left, the dialog shows the center of the image at the target resolution, pixel for pixel: on the left without AI (only enlarged), on the right with AI. This way you see what the AI brings before computing.

**Increase Resolution** starts. A progress window shows the status, with several images for example "Increasing resolution with AI: image 2 of 5 …". After **Cancel**, all images stay as they were. All upscaled images together are a single undo step. The status bar then reports how many images have been upscaled.

**Which quality?** If a dedicated graphics card computes (see [Graphics card for AI models](09-ki.md#ai-gpu)), **Best quality (photos)** is preselected, otherwise **Fast**. On the processor, "Best quality" can easily take half an hour for a large photo; "Fast" is enough for most print jobs. The time estimate is based on measurements on your computer and becomes more accurate with every run.

**Models:** The typical installation includes the two Real-ESRGAN models (BSD-3-Clause license). If they are missing, the dialog shows **Download Models**: TANGENTA downloads them once from the internet, verifies them and places them in the model folder. Your images are not transferred.

> **Tip:** Which images are too small is also revealed by the preflight of **Share as PDF** (with CMYK and PDF/X: bitmaps below 150 dpi) and the report of [Collect for output](12-dateien.md#collect-output) (images below 200 dpi). Both name **Bitmaps > Increase Resolution with AI …** as the remedy.

> **Caution:** The AI invents details. With text in the image, faces and fine patterns, it can get things wrong. Check the result in the preview and at 100% zoom.

## Expand Image with AI {#dlg-ai-expand}

**Bitmaps > Expand Image with AI …** paints a missing border onto a photo, matching the image: more sky, more meadow, the continuation of a wall. This is often needed in layout work: a portrait photo has to fill a landscape frame, or a few millimetres of bleed are missing at the page edge for printing.

The original is kept pixel for pixel. Only at the expanded edges does it blend softly into the new border in a narrow band. The image grows by the new border and stays in place.

| Setting | Meaning |
|---|---|
| **Expand** | **Fill frame**: up to the frame, if the image sits in a SuperClip frame or its frame was enlarged with the Shape tool. **To the page edge with bleed**: on the sides that are close to the page edge, beyond the edge. **Aspect ratio**: evenly on both sides, e.g. to 16:9 or the A format. **Free**: your own values per side. |
| **Bleed** | how far the image reaches beyond the page edge (print shops usually want 2 or 3 mm) |
| **New border** | Left, Top, Right, Bottom in mm as they appear in the document. Changing a value here switches to **Free**. Below, you see the new size in mm and pixels and the share of the new border in the area. |
| **In the new border** | empty = continue the image fittingly; otherwise a wish, e.g. "more sky with clouds" |
| **AI account**, **Image model** | access to OpenAI or Google Gemini with an API key, as in [Optimize Image with AI](#dlg-ai-image) |

**Expand** sends the image to the AI; the progress window shows what is happening. Each further request (**Another Variant**) gives a new variant; browse with the arrows. **Apply** inserts the variant shown; **Edit > Undo** restores the original image.

Good to know:

- The AI works with at most about 1500 pixels. With large photos, the new border is therefore less sharp than the original; for a few millimetres of bleed this is not noticeable.
- The larger the new border compared to the image, the more the AI has to invent. If it is larger than the image itself, the dialog warns you.
- For bleed without AI, imposition offers **Fill missing bleed (mirror the page edge)**, see [Prepare for print](12-dateien.md#print-ready).

## Cutout Assistant {#dlg-cutout-assistant}

> **Workflow:** Step by step under [Cutting out an image](18-ablaeufe.md#workflow-cutout).

**Bitmaps > Cutout Assistant …** removes the background of a photo. Try AI first: **Cut out with AI** finds the subject and marks it. If that is not quite right, touch it up by hand or mark everything by hand: you paint a band over the edge, fill the inside, and TANGENTA calculates the opacity of each pixel in the band. Fine hair is preserved, and color fringes from the old background can be removed.

![Cutout Assistant with a green band around a person with hair](img/dlg-cutout-assistant.jpg)

### Cut out with AI {#dlg-cutout}

At the top of the assistant, choose the **Method** and click **Cut out with AI**:

- **Local, pixel-accurate (offline)**: A cutout model finds the subject on your computer. No image leaves the computer.
- **OpenAI (outline from the cloud)**: Sends the image to OpenAI (gpt-image-1.5). Only the outline is used; the colors remain those of the original. This requires an OpenAI account with an API key; OpenAI bills the costs.

The AI lays the green band over the edge and fills the subject; the preview appears right away. Check the edges against different backgrounds and zoomed in. Where something is missing or too much remains, touch it up with the tools below (see the steps). `Ctrl+Z` removes the AI marking again.

The first time you cut out locally, TANGENTA asks whether it should download the **BiRefNet** model (about 224 MB, MIT license) once. The file is verified and saved in the program data folder under `models`. After that, cutting out works without the internet.

> **Note:** Local cutout requires ONNX Runtime. It is included in the packages for Windows, Linux, and Macs with Apple silicon; on Macs with an Intel processor, you install it yourself (see [Frequently asked questions](16-fragen.md)). Cutting out by hand works without it.

### Procedure by hand

1. **Draw Edge**: Drag a band across the edge of the object, half on the object and half on the background. For hair and fur, paint wider so that all the fine strands lie inside the green band. The edge of the image closes the band.
2. **Fill**: Click inside the edge (not on the band) to fill the object. If almost the whole image is filled afterwards, the edge has a gap: undo the step, close the gap with **Draw Edge**, and fill again.
3. Click **Preview**. TANGENTA calculates the edges; a progress bar shows the status. Once the preview has been calculated, it is recalculated automatically after every change.
4. Check the result on different backgrounds. If something is missing or background is left over, correct the edge there with **Draw Edge** and the **Eraser** and fill again with **Fill**.
5. Choose the **Result** and click **OK**.

### Tools

| Tool | Effect |
|---|---|
| **Draw Edge** | paints the green band over the edge |
| **Eraser** | removes the drawn edge and the fill again |
| **Fill** | fills the inside of the edge |
| **Hand** | moves the image; also with the `Space` bar held down or the middle mouse button |

Under **Tool Options**, you set the **Nib size** in pixels; the `[` and `]` keys decrease and increase it. The mouse wheel zooms; the buttons above the image zoom in, zoom out, and show the image at **Actual Size (1:1)** or as the **Whole Image**. The **Tips** area explains the currently selected tool.

### Preview

- **Show marking**, **Show fill**: show or hide the band and the fill.
- **Show original image**: show the unchanged image.
- **Background**: **Checkerboard**, **White**, **Black**, **Gray**, or **Green**. Check the edges on light and dark backgrounds: this reveals fringes and remnants.

### Edges

| Setting | Effect |
|---|---|
| **Remove color fringe** | Semi-transparent edges (hair) take on the color of the object instead of that of the old background. |
| **Shift edge** | shift the edge inward (−) or outward (+), in pixels; against light or dark fringes |
| **Soft Edge** | makes the edge softer |
| **Edge hardness** | makes semi-transparent transitions harder |

### Result

- **Cutout**: The image is replaced by the cut-out subject.
- **Cutout and original image**: The subject is placed as a copy in the same position above the unchanged original.

### Undo

In the assistant, `Ctrl+Z` undoes the last step and `Ctrl+Y` redoes it (also via the buttons below the image). **Reset** deletes all markings. After **OK**, the entire cutout is a single undo step in the document.
