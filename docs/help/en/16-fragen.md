# Frequently Asked Questions

Here you find answers to common questions and help when something does not work as expected.

## Installation and startup

### Windows reports "Windows protected your PC"

The TANGENTA installation packages are not yet signed. Windows SmartScreen therefore shows a warning the first time you run the setup.

1. In the message, click **More info**.
2. Click **Run anyway**.

Download TANGENTA only from https://tangenta.ch or from the project's GitHub page. You can use the file `SHA256SUMS-<version>.txt` to check that the downloaded file has not been altered.

### macOS will not open TANGENTA

The Mac version has not yet been notarized by Apple. macOS therefore refuses the first launch.

1. Open **System Settings > Privacy & Security**.
2. Scroll down and click **Open Anyway** next to the notice about TANGENTA.

Alternatively, remove the quarantine flag in Terminal:

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

After that, TANGENTA starts normally. Installation is described in the [Getting Started](01-erste-schritte.md) chapter.

### The interface appears in the wrong language

TANGENTA follows your system language; if it does not support that language, it appears in English. Choose the language under **View > Language** (German: Ansicht > Sprache). It takes effect the next time you start the program. See [Customizing](13-anpassen.md).

### Icons and bars are too small or too large

Set a different level under **View > Interface Size** (70% to 200%) or choose "Fit to Screen Size". The change takes effect after a restart.

### How do I find out about new versions?

**Help > Check for New Version …** asks GitHub (`api.github.com`) for the latest release. If the option "Check for new versions at startup" under **Tools > Options > Workspace > General** is turned on, TANGENTA checks this every time it starts. Only the program version is sent; as with any request, GitHub sees your IP address. Whether TANGENTA searches by itself is chosen in the setup; without this choice, TANGENTA asks once after the first start (see [New versions](01-erste-schritte.md#setup-updatecheck)). **Help > About TANGENTA …** shows your installed version.

### How do I change fonts, templates or AI models later? (Windows)

Open **Settings > Apps > TANGENTA > Modify** and choose **Change** in the setup. The **Models**, **Fonts** and **Templates** tabs show what is installed; check or clear the boxes and click **Apply**. If the setup has not kept a copy of itself, it asks for the setup of the installed version or downloads it. See [Changing, repairing or removing later](01-erste-schritte.md#setup-maintenance).

## AI

### The AI access field is grayed out

This concerns the **Bitmaps > Optimize Image with AI …** dialog. The access selection and the request button are grayed out, and below them it says "No suitable AI access yet."

Cause: You have only set up the "Claude (subscription via Claude Code)" access. This access works with the AI Assistant but cannot pass images. Image editing requires an access with its own API key:

- For "AI edits the image", an access to OpenAI or Google Gemini.
- For "AI suggests slider values", any access with an API key (for example Claude, OpenAI, Gemini, or Ollama).

To set one up:

1. In the dialog, click **Set Up …**. This opens **Tools > Options > Global > AI**.
2. Click **New …**, choose the provider, and enter your API key.
3. Check the access with **Test** and close the options with OK.

The provider bills you based on usage. Details are in the chapters [AI Assistant](09-ki.md#dlg-ai-accounts) and [Bitmaps](08-bitmaps.md#dlg-ai-image).

> **Tip:** Local cutout in the **Cutout Assistant** (**Cut out with AI**, "Local, pixel-accurate (offline)") does not require an AI access.

### The AI Assistant reports that Claude Code is not installed or not signed in

The "Claude (subscription via Claude Code)" access uses the Claude Code program with your Claude subscription (Pro or Max).

1. Install Claude Code (claude.com/claude-code).
2. Open **Tools > Options > Global > AI**, select the access, and click **Sign In**. Sign-in takes place in a separate window and in the browser.
3. Then click **Test**.

If TANGENTA cannot find Claude Code, enter the path in the "Path to Claude Code:" field. If the field is empty, TANGENTA searches by itself (PATH, npm, `~/.local/bin`).

[Video: Setting up and using AI in TANGENTA – logo, text, and photo on request](https://www.youtube.com/watch?v=38FLp_RBsBg)

### Can I undo what the AI changed?

Yes. A single `Ctrl+Z` undoes everything the AI Assistant changes in one response. If you do not want it to make changes, clear the "may edit" checkbox in the AI window. The default for this is under **Tools > Options > Global > AI**: "AI may modify the document (default in the AI window)".

## Images

### Local cutout reports "ONNX Runtime was not found"

Local cutout requires the ONNX Runtime library (version 1.16 or later). From version 0.93 on, it is included in the packages for Windows, Linux (.deb and Flatpak), and Macs with Apple silicon. If it is missing anyway, TANGENTA reports: "ONNX Runtime was not found." This affects:

- **Macs with an Intel processor**: The official ONNX Runtime package does not include a build for them. Install ONNX Runtime yourself, for example via Homebrew, so that `libonnxruntime.dylib` can be found.
- **Self-built versions**: Install ONNX Runtime through your package manager so that `libonnxruntime.so.1` can be found.
- **Another location**: Set the environment variable `VEK_ONNXRUNTIME` to the full path of the library before you start TANGENTA.

The Cutout Assistant and AI image editing also work without ONNX Runtime.

The first time you use local cutout, TANGENTA also downloads the cutout model once (about 224 MB) and asks you first. See [Bitmaps](08-bitmaps.md#dlg-cutout).

### EPS or PostScript files cannot be opened

For EPS, PS, and older AI files, TANGENTA uses the Ghostscript program. It is included in the Windows packages. On Linux and macOS, install Ghostscript yourself, for example with `sudo apt install ghostscript` or via Homebrew. If TANGENTA reports "Ghostscript could not be started.", it is missing or not in the search path.

### Cutting out or increasing the resolution takes a very long time

These AI models compute on your computer. On a graphics card they are many times faster than on the processor. Check the field **Graphics card for AI models:** under **Tools > Options > Global > AI**; **Automatic** uses the dedicated card with the most memory (see [Graphics card for AI models](09-ki.md#ai-gpu)). If the status bar reports that a model continues on the processor, the card's memory is not enough for this model. For **Increase Resolution with AI** without a graphics card, choose **Fast**: it is about ten times faster than **Best quality (photos)**.

### A pasted screenshot is smaller than expected

TANGENTA scales large images from the clipboard down to the page size when pasting. Scale the image to the size you want afterward. See [Clipboard](02-oberflaeche.md#clipboard).

## Operation

### A key such as Space or the arrow keys does not work

These keys only work when the drawing area has focus. If the cursor is in a field of the property bar or a docker, the key belongs to that field. Click once on the drawing area and try again.

While you are typing text, the keys also belong to the Text tool. Switch to the Pick tool first.

### Menus, tools and dockers are missing

You are probably working in the "Simple" perspective. It shows only short menus, the sidebar and the context bar. Click the **Simple** button at the top right next to the menus and choose **Advanced**, or click **All commands: switch to “Advanced”** in a menu. Your document stays as it is. By the way, the shortcuts work in both perspectives. See [Working in Simple](21-einfach.md#simple-perspectives).

### A docker has disappeared

Show it again via **Window > Dockers**. If several dockers are stacked as tabs, click the vertical tab on the right edge.

### A field in the options is grayed out

Grayed-out fields belong to features that TANGENTA does not have yet. Their tooltip reads "Coming in a later version of TANGENTA".

### The main window does not respond while the options are open

This is intentional: while **Tools > Options** is open, only the custom toolbars remain usable so that you can drag commands onto them. Close the options with OK or Cancel.

### How many steps can I undo?

150 by default. You set the number under **Tools > Options > Workspace > General** in the "Regular:" field.

## Files and settings

### Where can I find my automatic backups?

TANGENTA backs up changed documents every 20 minutes as `AutoBackup_of_<name>.vek`, by default in your user's temporary folder. When you save, it also places the previous version next to the file as `Backup_of_<file name>`. You set both under **Tools > Options > Workspace > Save**.

### Where does TANGENTA store its settings?

The settings (options, shortcuts, custom toolbars, window positions, language, interface size, AI access, and API keys) are stored per user:

| System | Location |
|---|---|
| Windows | Registry under `HKEY_CURRENT_USER\Software\Tangenta\Tangenta` |
| macOS | `~/Library/Preferences/com.tangenta.Tangenta.plist` |
| Linux | `~/.config/Tangenta/Tangenta.conf` |
| Linux, Flatpak | `~/.var/app/ch.tangenta.Tangenta/config/Tangenta/Tangenta.conf` |

Other files are in the user's data folder: the script folder `Skripte`, the user dictionary `benutzerwoerterbuch.txt`, the custom strokes for Artistic Media, and the AI Assistant history.

| System | Data folder |
|---|---|
| Windows | `%APPDATA%\Tangenta\Tangenta` |
| macOS | `~/Library/Application Support/Tangenta/Tangenta` |
| Linux | `~/.local/share/Tangenta/Tangenta` |

The cutout model is stored in the local data folder in the `models` subfolder (on Windows `%LOCALAPPDATA%\Tangenta\Tangenta\models`).

> **Caution:** API keys are stored in these settings. Do not share the settings files.

### How do I reset TANGENTA to its defaults?

Exit TANGENTA and delete the registry entry or settings file mentioned above. The next time it starts, TANGENTA begins with the defaults. This also deletes custom shortcuts, toolbars, and AI access.

Resetting only the shortcuts is easier: **Tools > Options > Workspace > Customization > Commands**, Shortcut Keys tab, **Reset All**.

### .vek files do not open when double-clicked?

On Windows, you associate the file types under **Tools > Options > Global > Filters > Associate**. Checking "VEK (TANGENTA)" makes TANGENTA the default program for `.vek` files. SVG, NEF, and PNG appear in Explorer under "Open with" without replacing the existing default program. On macOS and Linux, the application bundle or the desktop file assigns the file types.

### Explorer does not show a preview of .vek files?

On Windows, the setup sets up thumbnails and the preview pane (`Alt+P` in Explorer) for `.vek` drawings and `.vte` templates. Both show the preview image that TANGENTA writes into the file when saving. Files without a preview image, such as those created by scripts, show "No preview saved" in the preview pane; open them once in TANGENTA and save them.

### Which command-line options are there?

`tangenta --help` prints the options without opening a window:

| Call | Effect |
|---|---|
| `tangenta file …` | opens the files (also `tangenta:` links) |
| `tangenta --mcp` or `--mcp=PORT` | turns on the [MCP interface](09-ki.md#dlg-mcp) |
| `tangenta --template-refresh …` | tool for templates: recalculate the preview image, write a report; without a window |
| `tangenta --install-fonts`, `--remove-fonts`, `--apply-fonts` | install or remove fonts (for the setup) |

TANGENTA reports an unknown option and exits instead of treating it as a file name.

### Can I open CorelDRAW files?

Yes. **File > Open …** reads CDR and CMX files as editable curves and text. See [Files](12-dateien.md#cdr).

## More help

- Tutorial videos: https://tangenta.ch/tutorials.html
- Report bugs and make suggestions: **Help > Send feedback …** (see [Send feedback](00-index.md#dlg-feedback)), https://tangenta.ch/feedback.html or https://github.com/roli8200/tangenta/issues
