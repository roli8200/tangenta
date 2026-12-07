# Effects

Effects change the appearance of objects without destroying the objects themselves: blends, contour lines, shadows, extrusions, envelopes, transparency, lenses, and more. Most effects remain adjustable until you break them apart or convert them. This chapter describes all effects, SuperClip, symbols and clones, and QR codes.

## Overview

You reach the effects through the **Effects** menu and through the flyout of the interactive tools in the toolbox (see [Tools](03-werkzeuge.md#tool-effects)). The property bar shows the settings of each effect.

| Effect | Menu / tool | Shortcut |
|---|---|---|
| Blend | **Effects > Blend** | |
| Blend along a path | **Effects > Blend along path …** | |
| Contour | **Effects > Contour** | `Ctrl+F9` |
| Envelope | **Effects > Envelope** | `Ctrl+F7` |
| Extrusion | **Effects > Extrude** | |
| Distort | **Effects > Distort** | |
| Bevel | **Effects > Bevel …** | |
| Lens | **Effects > Lens …** | `Alt+F3` |
| Perspective | **Effects > Add Perspective** | |
| Transparency | **Effects > Transparency …** | |
| Blur | **Effects > Blur …** | |
| Drop shadow, inner shadow | **Drop Shadow** tool | |
| Block shadow | **Block Shadow** tool | |

For all effects:

- **Effects > Clear Effect** removes the effects of the selected objects.
- **Effects > Copy Effect > Effects From …** and **Effects > Clone Effect > Effects From …**: Select the target objects, choose the command, and click the object whose effects you want to apply.
- **Effects > Clone Effect > Linked to …** applies the effects in the same way but keeps them linked: when you later change the effects of the source, the effects of the targets change too. **Unlink** ends this; the effects stay as they are.
- **Arrange > Break Apart** (`Ctrl+K`) breaks blends, contours, extrusions, and block shadows apart into individual, ordinary objects.

## Blend

A blend creates a series of intermediate steps between two objects that gradually transform shape and color from one into the other.

1. Draw two objects, e.g. two stars in different colors.
2. Choose **Effects > Blend** (or the **Blend** tool).
3. Drag from the first object to the second.

When the blend is selected, the property bar shows:

| Field | Effect |
|---|---|
| **Blend Steps** | number of intermediate steps (1 to 999, default 20) |
| **Blend Direction (Rotation)** | additionally rotates the intermediate steps, in degrees |
| **New path: attach the blend to a path** | see below |
| **Reverse order (end at the bottom)** | moves the end object to the back |

If you then change one of the two end objects (shape, color, position), the blend follows.

<!-- Image: blend between two stars -->

### Blend along a path

1. Select the blend and a path (e.g. a curve or a circle) and choose **Effects > Blend along path …**.
2. If only the blend is selected, click the path after choosing the command.

When the blend is attached to a path, the property bar adds:

- **Detach from path**
- **Blend along full path**: distributes the steps along the entire length of the path.
- **Rotate all objects (along the path direction)**: aligns each step with the direction of the path.

[Video: Coil spring from two circles: blend along a path](https://www.youtube.com/watch?v=AO6bjf3GnCc)

## Contour

The Contour effect creates evenly offset copies of the outline toward the inside or outside – like contour lines on a map.

1. Choose **Effects > Contour** (`Ctrl+F9`).
2. Drag on the object: away from the center for outward, toward the center for inward. The length of the drag determines the offset.

Settings in the property bar:

| Field | Effect |
|---|---|
| **To Center**, **Inside Contour**, **Outside Contour** | direction; **To Center** fills the object up to the center |
| **Contour steps** | number of lines |
| **Contour offset** | distance between the lines |
| **Fill color**, **Outline color** | color of the last step; the steps in between transition from the object's color to it |
| **Clear Contour** | removes the effect |

[Video: Designing a school flyer – radial gradient, blend, weld, SuperClip, contour](https://www.youtube.com/watch?v=iQoI5JG7NBE)

## Distort

The **Distort** tool (**Effects > Distort**) deforms the outline of an object. Drag away from the object; the length of the drag determines the strength. The object becomes a curve in the process.

Choose the type in the property bar:

- **Push and Pull**: pulls the edges outward or inward (flower or star shapes).
- **Zipper**: adds zigzags to the outline. **Zipper frequency** sets their number. In addition: **Random** (the amplitude varies), **Smooth** (waves instead of zigzags), and **Local** (the amplitude decreases from the center outward).
- **Twister**: twists the outline in a spiral around the center.

## Drop shadow and inner shadow

The **Drop Shadow** tool (in the flyout of the interactive tools) places a soft shadow beneath the object or inside the object.

1. Choose the tool and drag on the object.
   - Drag from the center: a flat shadow, offset in the direction of the drag.
   - Drag from the bottom or top edge: a perspective shadow that looks as if cast on the ground.
2. Drag the end handle to change the shadow. The small slider on the line sets the opacity.

Settings in the property bar:

| Field | Effect |
|---|---|
| **Presets** | ready-made shadows, e.g. **Flat Bottom Right**, **Glow (Center)**, **Perspective Top**; for inner shadows **Inner Edge**, **Inner Glow**, **Inner Top Left**, etc. |
| **Shadow Type** | **Drop Shadow** (beneath the object) or **Inner Shadow** (inside the object, along the inner edges) |
| **Shadow angle**, **Shadow stretch** | slant and length of a perspective shadow |
| **Horizontal shadow offset** / **vertical** | offset of a flat shadow |
| **Shadow opacity** | how opaque the shadow is |
| **Shadow feathering** | how softly the edge fades out |
| **Shadow fade** | a perspective shadow becomes lighter toward its end |
| **Shadow color** | color of the shadow |
| **Shadow merge mode** | new shadows multiply with the background |
| **Clear Shadow** | removes the shadow |

<!-- Image: lettering with a perspective shadow and a circle with an inner shadow -->

[Video: Lettering with a floral pattern and inner shadow – SuperClip in text](https://www.youtube.com/watch?v=WC3aLc3fIvE)

## Block shadow

The **Block Shadow** tool creates a solid vector shadow without a soft edge, like a block pushed into depth.

1. Choose the tool and drag from the object in the direction you want. With `Ctrl`, the direction snaps in 15° steps.
2. Drag the end handle to change direction and depth.

In the property bar: **Block shadow depth**, **Block shadow direction**, **Block shadow color**, **Expand block shadow**, **Simplify: omit the part under the object**, **Remove holes**, **Include the object's outline**, **Break Apart Block Shadow (Ctrl+K)**, and **Clear Block Shadow**.

## Envelope

An envelope places a deformable frame around the object; the object adapts to the shape of the frame. Text remains editable as text.

1. Select the object and choose **Effects > Envelope** (`Ctrl+F7`). The **Envelope** docker opens.
2. Click **New Envelope**: a rectangular envelope appears around the object.
3. Drag the handles of the envelope to deform it.

In the docker and in the property bar:

- **Choose a preset:** ready-made shapes such as **Arc Up**, **Arc Down**, **Bulge**, **Waist**, **Flag**, **Perspective**, **Circle**, **Diamond**, **Pillow**, **Barrel**, **Shield**, **Heart**, or **Wave**.
- **Envelope from Object …**: uses the shape of another object as the envelope; then click that object.
- Modes for dragging the handles: **Straight Line Mode**, **Single Arc Mode**, **Double Arc Mode**, **Unconstrained Mode**.
- **Mapping:** how the object is mapped into the envelope: **Free**, **Horizontal**, **Original**, **Putty**, or **Vertical**.
- **Add New on Top of Existing Envelope**: a new envelope acts in addition to the existing one.
- **Clear Envelope**, **Apply**.

The same settings are available with the **Envelope** tool in the flyout of the interactive tools.

<!-- Image: lettering in the "Arc Up" envelope with handles -->

[Video: Bending text into shape: envelope from object, gold gradient, and double contour](https://www.youtube.com/watch?v=mULVFW4GiXg)

## Extrusion

An extrusion extends the object into depth so that it looks three-dimensional.

1. Choose **Effects > Extrude** (or the **Extrude** tool).
2. Drag away from the object. The side faces extend to the mouse pointer.
3. Then drag the vanishing point handle to change direction and depth.

Settings in the property bar:

| Field | Effect |
|---|---|
| **Extrusion type** | **Small Back (Vanishing Point)**: the back gets smaller; **Parallel Back**: the back stays the same size |
| **Extrusion depth** | depth of the side faces |
| **Extrusion color** | color of the side faces |
| **Lighting (shading of the sides)** | shades the side faces lighter or darker depending on their direction |
| **Clear Extrusion** | removes the effect |

### Rotating the extrusion in space

Under **Rotate Extrusion**, you find a sphere: drag it to rotate the extrusion freely in space; with `Shift`, it rotates around the viewing axis. Enter exact values in the fields:

- **X:** rotation around the horizontal axis (tilt)
- **Y:** rotation around the vertical axis (pan)
- **Z:** rotation in the plane

**Reset Rotation** sets all angles to 0.

<!-- Image: extruded letter rotated in space, with the rotation sphere in the property bar -->

## Perspective

**Effects > Add Perspective** places a quadrilateral with four corner handles over the selected object. Drag the corners to distort the object in perspective, e.g. so that it looks as if it were lying on an inclined surface. The object is converted to curves in the process. `Esc` ends the tool.

[Video: Grooved 3D lettering made of lines – perspective, distort, blend](https://www.youtube.com/watch?v=pBJzuD48PWU)

## Transparency

**Effects > Transparency …** selects the **Transparency** tool. Drag across the object to create a transparency gradient. Choose the type in the property bar:

- **None**, **Uniform**, **Linear**, **Radial**, **Conical**, or **Pattern**
- **Start:** and **End:** transparency at the start and end of the gradient (for **Uniform**, only **Start:**)
- **Merge Mode**: see below
- for **Pattern**: **Choose transparency pattern …**

When you click a node of the gradient, a small window next to it shows the transparency of that node.

You can also set a simple, uniform transparency in the [Object Properties](05-fuellung-kontur.md#docker-properties) docker.

## Blur

**Effects > Blur …** selects the **Blur** tool. It works like the Transparency tool: uniformly or as a gradient dragged across the object. Blur works on any object, including groups, text, and images; the paths stay sharp and editable.

## Merge modes

The merge mode determines how an object is combined with everything beneath it. You set it in the property bar of the Transparency tool or in the **Object Properties** docker under **Merge mode:**.

The choices include **Normal**, **Multiply**, **Screen**, **Overlay**, **Soft Light**, **Hard Light**, **Color Dodge**, **Color Burn**, **Add**, **Subtract**, **Difference**, **Exclusion**, **If Lighter**, **If Darker**, **Hue**, **Saturation**, **Color**, **Luminosity**, and **Invert**.

> **Tip:** **Multiply** tints a photo without lightening the dark areas – for example, with a red rectangle over a black-and-white image.

[Video: Photo with a frayed frame and red tint – frame effect and multiply](https://www.youtube.com/watch?v=ErBpKuSLqDo)

## Lens {#docker-lens}

A lens changes how everything beneath it looks – the lens object acts like a filter or a magnifying glass.

1. Draw a shape over the objects, e.g. a circle, and select it.
2. Choose **Effects > Lens …** (`Alt+F3`). The **Lens** docker opens.
3. Under **Type:**, choose the lens, set the values, and click **Apply**.

| Type | Effect |
|---|---|
| **Brighten** | lightens (or darkens) |
| **Color Add** | adds a color |
| **Color Limit** | lets only one color through |
| **Custom Color Map** | maps brightness to a range between two colors (**From:** / **To:**) |
| **Fish Eye** | bulges the image beneath the lens (**Rate:**) |
| **Heat Map** | false colors like a thermal camera (**Palette rotation:**) |
| **Invert** | inverts the colors |
| **Magnify** | magnifying glass (**Amount:**) |
| **Tinted Grayscale** | grayscale in one color |
| **Transparency** | makes the lens translucent |
| **Wireframe** | shows underlying objects only as outlines in their own outline and fill color |
| **Bitmap Effect** | applies a bitmap effect (**Effect:**) to the area beneath the lens |

More settings:

- **Frozen**: what the lens currently shows becomes separate objects that you can move.
- **Viewpoint**: the lens shows what lies around this point (**x:**, **y:**) instead of what lies directly beneath it.

<!-- Image: circle as a magnifying glass over a map, Lens docker -->

## Bevel

**Effects > Bevel …** gives the selected area a three-dimensionally lit edge.

| Field | Effect |
|---|---|
| **Style:** | **None**, **Soft Edge**, or **Emboss** |
| **Offset:** | **To center** or a fixed **Distance:** in mm from the edge |
| **Intensity:** | strength of light and shadow |
| **Light direction:** | the direction the light comes from (0 to 360°) |
| **Light elevation:** | how high the light is (1 to 89°) |

## SuperClip

With SuperClip, you place photos, patterns, or graphics inside a frame: in a shape, a circle, or even in text. Only what lies inside the frame is visible; the contents remain movable and replaceable.

**Placing contents inside a frame:**

1. Select the contents, e.g. a photo.
2. Choose **Effects > SuperClip > Place Inside Frame …**.
3. Click the frame.

Faster by dragging: drag the content over the frame with the Pick tool and press `W` before releasing – the content goes into the frame (added to existing content). With `R` instead of `W`, it replaces the existing content.

**More commands in the Effects > SuperClip menu:**

| Command | Effect |
|---|---|
| **Extract Contents** | takes the contents back out of the frame |
| **Edit SuperClip** | selects the contents so you can move, scale, or change them |
| **Finish Editing** | returns to the frame |
| **Create Empty SuperClip Frame** | turns the selected object into an empty frame for contents you add later |
| **Lock Contents to SuperClip** | the contents move along with the frame |
| **Show Outside (Cut Out Shape)** | shows the contents only outside the frame: the frame's shape becomes a hole |
| **Hide Frame (Mask Only)** | the frame itself is not shown and only acts as a mask |
| **Center Contents**, **Fit Contents Proportionally**, **Fill Frame Proportionally**, **Stretch Contents to Fit Frame** | fits the contents to the frame |

When a SuperClip is selected, a small bar appears above the drawing with **Edit SuperClip**, **Select SuperClip contents**, **Extract Contents**, **Lock Contents (moves with the frame)**, and **Fit Contents**. When editing, finish with **Done** or `Esc`.

### Images as masks

An image can be the frame as well. If it is cut out (see [Cutout Assistant](08-bitmaps.md)), it is not the image
rectangle that clips but the subject: where the image is opaque the contents show, where it is transparent they do
not. This lets you fill the silhouette of a person with a pattern or a second photo, for example.

**Show Outside (Cut Out Shape)** reverses this: the contents get a hole in the shape of the subject, such as lettering
with the silhouette cut out of it. **Hide Frame** no longer shows the image itself; it then only acts as a mask. You can
also switch both in the bar on the SuperClip. Everything stays non-destructive: **Extract Contents** brings the
originals back.

The quickest way is the shaping commands (chapter [Objects](04-objekte.md)): **Trim** with a cut-out image as the tool
cuts its subject out of the target, **Intersect** keeps only the part of the target that lies within the subject. It
also works the other way round: a photo can be trimmed with a vector shape without turning it into a curve.

<!-- Image: photo inside lettering as a SuperClip, with the SuperClip bar -->

[Video: Designing a complete real estate flyer – photo frames, SuperClip, and typography](https://www.youtube.com/watch?v=2BEWZDCxU9A)

## Adjustments {#docker-adjustments}

The **Adjustments** docker (**Window > Dockers > Adjustments**) corrects images directly with sliders, without a dialog. It works on the selected object – images as well as vector objects, text and groups. The adjustments are added to the effect stack as live effects: the object itself stays unchanged and the values can be changed at any time.

| Section | Sliders |
|---|---|
| **White balance** | Temperature (cooler–warmer), Tint (green–magenta) |
| **Light** | Brightness, Contrast, Highlights, Shadows, Midtones |
| **Colour** | Hue, Saturation, Lightness |
| **Colour balance** | Cyan–Red, Magenta–Green, Yellow–Blue |

- Click a title to expand or collapse a section.
- The **check box** on the right switches a section off and on again – handy for comparing with the original.
- The **reset** arrow sets a section back to zero, **Reset all** at the bottom resets everything.
- **Presets** at the top sets several sliders at once (for example *Warmer*, *Lighten shadows*, *Vivid colours*, *Black and white*). Use **+** to save the current settings as your own preset.
- **Apply** converts the object with all its effects into an image; after that the adjustments can no longer be changed.

Releasing a slider creates one undo step. The sections also appear in the **Effects** docker, where they can be reordered.

## Bitmap effects on vector objects {#docker-effects}

The filters from the **Bitmaps** menu (blur, artistic effects, frames, etc.) also work on vector objects and text. There they do not change the objects but are attached as a **live effect**: the object remains editable, and the effect is recalculated with every change. On an image, by contrast, the filters change the pixels. The chapter [Bitmaps](08-bitmaps.md#dlg-bitmap-effects) describes the individual filters.

The **Effects** docker (**Window > Dockers > Effects**) lists the live effects of the selected object, from top to bottom in the order in which they are applied.

| Control | Effect |
|---|---|
| Checkmark (eye) | turn the effect on or off |
| Double-click an effect, **Edit …** | open the effect's settings |
| **Move Up (apply earlier)** / **Move Down (apply later)** | change the order |
| **Delete Effect** | remove the effect |
| **Apply Effects** | converts the object together with its effects into a bitmap |

<!-- Image: Effects docker with two live effects on a text -->

[Video: Bitmap effects at a glance: 8 effects on one photo](https://www.youtube.com/watch?v=zhL5F3JGeNI)

## Path effects {#docker-path-effects}

Path effects change the shape of an object without destroying it: you keep editing the original shape (for example with the Shape tool), while the result is drawn and exported. The **Path effects** docker (**Window > Dockers > Path effects**) lists the effects of the selected object; they apply in order.

| Effect | Effect on the shape |
|---|---|
| **Roughen** | displaces the line randomly across its direction: **Spacing:** between points, **Strength:** of the displacement, **Random seed:** for a different pattern, **Smooth** for round instead of jagged transitions |
| **Round corners** | rounds all sharp corners with the **Radius:** |
| **Bend** | curves the shape along an arc; **Bend:** in % of a semicircle, negative bends downwards |
| **Pattern along path** | repeats a shape along the line (**Repeat**) or stretches it once over the whole length; **Spacing:** between repetitions, **Width:** across the line |
| **Mirror symmetry** | adds the mirror image across an axis through **Centre X:** / **Centre Y:** at the angle **Axis:** |
| **Rotational symmetry** | adds **Count:** rotated copies around the centre |

Choose the effect in the list at the top and click **Add**. For **Pattern along path**, select the line and the pattern shape together; the topmost selected object becomes the pattern. The check box in front of an effect turns it off and on, **Up** / **Down** change the order, and **Remove** deletes it. **Arrange > Convert to Curves** turns the result into a fixed curve.

### Symmetry drawing

With **Draw new shapes symmetrically**, all newly drawn curves, rectangles, ellipses and polygons automatically get a symmetry effect: **Mirror** across an axis (angle **Axis:**) or **Rotate** with **Count:** copies. Set the centre with **Page centre**, **Selection centre** or as numbers. While the mode is on, the drawing area shows the axis or the spokes as an orange dashed line.

### Perspective drawing

In the **Perspective drawing** area, switch on **Draw new shapes on the plane** and choose the **Plane:** **Floor**, **Left wall**, **Right wall** or **From selection**. For the last one, first select a quadrilateral, for example a curve with four nodes, and click **Use the selected quadrilateral**. The plane appears as a blue grid.

Whatever you now draw with the Rectangle, Ellipse, Polygon or curve tools lies on the plane: a rectangle becomes a trapezoid in the grid, a circle a perspective ellipse. The corners you drag stay where you dragged them. The shapes keep the **Perspective** path effect and remain editable flat; together with symmetry drawing, the copies are created on the plane.

## Symbols and clones {#docker-symbols}

Symbols and clones are references to an original: when you change the original, all references change with it. This saves work with logos, icons, or decorative elements that appear multiple times.

### Clones

1. Select an object.
2. Choose **Edit > Clone**.

You can move, scale, and rotate the clone. It takes its shape, color, and effects from the original.

### Tiled clones {#dlg-tiled-clones}

**Edit > Tiled clones …** creates a pattern of rows and columns from a selected object. The preview shows the result immediately.

| Setting | Effect |
|---|---|
| **Rows:** / **Columns:** | size of the grid; the original forms the top-left tile |
| **Symmetry:** | **Shift**, **Mirror columns**, **Mirror columns and rows**, **Rotate 180° alternately** or **Rotate by 90° (4-fold rosette)** |
| **Horizontal gap:** / **Vertical gap:** | gap between the tiles in % of the object size (negative: overlapping) |
| **Shift per row:** | shifts each row by % of the width, for example 50 % for a brick pattern |
| **Rotate:** / **Scale:** | rotation in degrees and size change in % that grows from column to column (left field) or row to row (right field) |
| **Linked clones (follow the original)** | the tiles are clones: change the original, and the whole pattern changes. Without this option, independent copies are created |
| **Hue (copies only):** | for copies, rotates the hue of fill and outline per column or row by the given angle |

The tiles are placed in a group "Tiled clones" next to the original.

### Symbols

1. Select one or more objects.
2. Choose **Edit > Symbol > New Symbol …** and enter a name.

The objects become the symbol definition; an instance of the symbol takes their place.

The **Symbol Manager** docker (**Edit > Symbol > Symbol Manager**, `Ctrl+F3`) lists all symbols in the document with the number of their instances:

- **Insert** (or double-click): places an instance in the center of the current page.
- **Rename …**: gives the symbol a new name.
- **Delete**: removes the symbol. This is only possible once no instance is in use.

### Back to ordinary objects

**Edit > Symbol > Convert Back to Objects** turns selected clones or symbol instances into independent objects that no longer follow the original.

## QR code {#dlg-qrcode}

**Edit > Insert QR code …** creates a QR code as a vector object. It remains editable: when a QR code is selected, **Edit QR code …** in the property bar opens the same dialog.

1. Under **Content:**, choose the type: **Text**, **Website**, **Email**, **Phone**, **SMS**, **Wi-Fi**, or **Business card**.
2. Fill in the fields, e.g. the web address or, for Wi-Fi, **Network name:**, **Password:**, and **Encryption:**.
3. Set the look under **Appearance** and click **OK**.

| Setting | Effect |
|---|---|
| **Error correction:** | **L – 7 %**, **M – 15 %**, **Q – 25 %**, or **H – 30 %**. Higher error correction reads even when dirty or with a logo in the center, but needs more modules |
| **Modules:** | **Squares** or **Dots** |
| **Quiet zone:** | blank margin around the code, in modules; the standard requires 4 |
| **Color:** | color of the modules |
| **Background:** | checkbox and color for a background |
| **Size:** | edge length in mm (only when inserting) |

Below the preview, the dialog shows the version, number of modules, and amount of data. If the modules become too small for printing, it warns you.

> **Tip:** Always test a QR code with a mobile phone before printing.

[Video: Company flyer with photo mosaic and QR code – rotated rectangles, SuperClip, merge mode](https://www.youtube.com/watch?v=VYYiiuXrGNw)

## Barcode {#barcode}

**Edit > Insert barcode** places a barcode in the centre of the page. It remains an editable object: in the property bar, choose the type (**EAN-13**, **EAN-8**, **UPC-A**, **Code 128** or **ITF (Interleaved 2 of 5)**), enter the content, and switch the human-readable text below the bars on or off.

- For EAN and UPC, the number without the check digit is enough; TANGENTA adds it. A wrong check digit is reported, and the code is then shown as an empty frame.
- Code 128 accepts letters, digits and punctuation (without umlauts); digit-only content of even length is encoded particularly compactly.
- The bars use the fill colour of the object. Scaling changes the module width and height; for printing, the EAN module width should not be below 0.26 mm (default size 0.33 mm).

## Photo mosaic and pointillizer

**Effects > Photo Mosaic …** rebuilds a selected image from the images in a folder, and **Effects > Pointillizer …** rebuilds it as a vector grid of circles, squares, or a second selected shape. The effects under **Effects > Adjust** and **Effects > Correction** work on images. The chapter [Bitmaps](08-bitmaps.md) describes both.
