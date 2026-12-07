# Building TANGENTA

This guide takes you step by step from an empty computer to your own build of TANGENTA, on
**Windows** and on **Linux** (Debian, Ubuntu). No programming experience is needed. All you have to
do is copy commands into a terminal. After each step you will find out how to tell that it worked.

At the end you also get the installation packages: MSI and two Setup.exe for Windows, .deb for Debian
and Ubuntu, .rpm for Fedora, AlmaLinux/Rocky/RHEL and openSUSE, and Flatpak for all other Linux systems.
The macOS packages (.dmg and .pkg) are built on a Mac (section 5.6).

**Contents**

1. [What gets built and how](#1-what-gets-built-and-how)
2. [What you need](#2-what-you-need)
3. [Windows step by step](#3-windows-step-by-step)
4. [Linux step by step](#4-linux-step-by-step)
5. [Installation packages](#5-installation-packages)
6. [Tests](#6-tests)
7. [Working with an IDE](#7-working-with-an-ide)
8. [Common problems](#8-common-problems)

**Quick reference**, if all tools are already installed:

| | Windows | Linux |
|---|---|---|
| Set up tools | `mingw32-make deps` | `make deps` (prints the apt command) |
| Build and test | `mingw32-make test` | `make test` |
| Run | `mingw32-make run` | `make run` |
| Fonts for the packages | `python tools\fonts\fetch_fonts.py` | `python3 tools/fonts/fetch_fonts.py` |
| Packages | `mingw32-make packages` | `make packages` (.deb) |
| .rpm packages | | `bash packaging/linux/package-rpm.sh` |
| Flatpak | | `bash packaging/flatpak/build-flatpak.sh` |

---

## 1. What gets built and how

TANGENTA is a C++20 program built on **Qt 6**, a library for windows, graphics and networking. The
core (`vekcore`) knows nothing about windows. It contains the document, undo, the file format,
geometry and import/export. The user interface (`vekapp`) builds on top of it.

Four smaller libraries are bundled with the source code (`third_party/`) and are built
automatically. You do not need to take care of them.

```mermaid
flowchart LR
    subgraph third_party [third_party – built along]
        miniz[miniz<br/>ZIP]
        potrace[potrace<br/>tracing]
        libraw[LibRaw<br/>camera raw data]
        hunspell[Hunspell<br/>spell checking]
    end
    subgraph qt [Qt 6.10]
        qtcore[Core · Gui · Widgets]
        qtmore[Svg · PrintSupport · Qml · Network]
    end
    core[vekcore<br/>document core]
    app[vekapp<br/>UI, tools, AI]
    exe[tangenta<br/>program]
    tcore[tst_core]
    trender[tst_render]
    ttools[tst_tools]
    trelease[tst_release]
    miniz --> core
    potrace --> core
    libraw --> core
    hunspell --> app
    qtcore --> core
    qtmore --> app
    core --> app --> exe
    core --> tcore
    core --> trender
    app --> ttools
    app --> trelease
```

This is how the tools work together:

- **CMake** reads the build description `CMakeLists.txt` and generates build jobs for Ninja from it.
- **Ninja** calls the **compiler** (GCC; on Windows its MinGW port) for each file, running as many
  jobs in parallel as the processor has cores.
- The **Makefile** wraps the long commands in short targets: `make test`, `make run`.

```mermaid
flowchart TD
    src[Source code<br/>git clone] --> cfg[Configure CMake<br/>build/release]
    cfg --> ninja[Ninja compiles<br/>GCC / MinGW]
    ninja --> tests[Tests<br/>tst_core · tst_render · tst_tools · tst_release<br/>headless]
    tests --> run[Run tangenta]
    tests --> pack{Packages}
    extras[(Fonts and AI models<br/>fetch_fonts.py, model cache)] -.-> pack
    pack -->|Windows| dist[build-windows.ps1<br/>windeployqt + Ghostscript] --> msi[WiX 4<br/>MSI + Setup.exe + Setup offline]
    pack -->|Linux| podman[Podman container per system<br/>Qt 6.10 bundled] --> deb[.deb Debian 12 / 13<br/>Ubuntu 24.04 / 26.04]
    podman --> rpm[.rpm Fedora 43, EL 9 / 10<br/>openSUSE Tumbleweed / Leap 16]
    pack -->|Linux| flatpak[flatpak-builder<br/>KDE runtime 6.10] --> fp[two .flatpak]
    pack -->|macOS| mac[package-macos.sh<br/>macdeployqt] --> dmg[.dmg + .pkg]
```

## 2. What you need

**Computer**

| | Minimum | Recommended |
|---|---|---|
| Operating system | Windows 10 (64-bit), Debian 12, Ubuntu 24.04 | Windows 11, Debian 13, Ubuntu 26.04 |
| RAM | 8 GB | 16 GB |
| Free disk space | 6 GB | 10 GB (with package builds) |
| Internet | for the downloads (about 1.5 GB); on first setup CMake also downloads libcdr, librevenge and Little CMS (2 MB in total, fixed checksum) | |

The first build takes 5 to 20 minutes depending on the computer; every later build only takes seconds
to a few minutes, because only what changed is recompiled.

**Tools at a glance** (sections 3 and 4 show how to install them)

| Tool | Version | Purpose | Source |
|---|---|---|---|
| Git | current | get the source code | https://git-scm.com/downloads |
| Python | 3.10 or newer | install helper programs (aqtinstall, CMake, Ninja) | https://www.python.org/downloads/ |
| CMake | 3.21 or newer | process the build description | https://cmake.org/download/ or `pip` |
| Ninja | 1.10 or newer | drive the compilation | https://ninja-build.org/ or `pip` |
| Qt | 6.10.3 (at least 6.7) | user interface library | https://www.qt.io/ via aqtinstall (`pip`) |
| Compiler | Windows: MinGW 13.1, Linux: GCC 12+ | compile C++ | via aqtinstall or `apt` |
| GNU Make | 4.x | short commands (`make test`) | Windows: included with MinGW, Linux: `apt` |
| aqtinstall | current | downloads Qt and MinGW without an account | https://github.com/miurahr/aqtinstall (`pip`) |

Only for the **installation packages** (section 5):

| Tool | Version | Purpose | Source |
|---|---|---|---|
| fontTools | current | download and check the bundled fonts (`tools/fonts/fetch_fonts.py`) | `pip install fonttools brotli` |
| 7-Zip | current | unpack Ghostscript and ONNX Runtime (Windows) | https://www.7-zip.org/ |
| .NET SDK | 8 | required by WiX (Windows) | https://dotnet.microsoft.com/download |
| WiX Toolset | 4.0.6 | build MSI and Setup.exe (Windows) | https://wixtoolset.org/ via `dotnet tool` |
| Podman or Docker | 4 or newer | build .deb and .rpm packages in containers (Linux) | `apt install podman` |
| flatpak, flatpak-builder | current | build the Flatpak packages (Linux) | `apt install flatpak flatpak-builder` |

The Windows script downloads Ghostscript (for EPS/PS import) by itself the first time, version
10.08.0 from https://github.com/ArtifexSoftware/ghostpdl-downloads, and ONNX Runtime 1.32.0 (for
"Remove background") from https://www.nuget.org/packages/Microsoft.ML.OnnxRuntime. On Linux, TANGENTA
uses the system Ghostscript (`libgs10`); the Linux packages bring their own ONNX Runtime.

---

## 3. Windows step by step

Everything in this section works **without administrator rights** (except 7-Zip and .NET for the
packages). Qt and MinGW are installed in your user folder under `%USERPROFILE%\Qt`, for example
`C:\Users\Anna\Qt`.

### 3.1 Open a terminal

Type or paste all commands into **PowerShell**:

1. Press the Windows key, type `PowerShell`, click **Windows PowerShell**.
2. A window opens with a line like `PS C:\Users\Anna>`. Paste commands there with a right-click and
   confirm with Enter.

> After you install a program, a terminal that was **already open** often does not know about it
> yet. In that case, close it and open a new one.

### 3.2 Install Git

1. Open https://git-scm.com/download/win, download **64-bit Git for Windows Setup** and run it.
2. Accept all defaults with **Next**, then click **Install** at the end.

Check (in a new PowerShell window):

```powershell
git --version
```

The expected answer looks like `git version 2.54.0.windows.1`.

### 3.3 Install Python

1. Open https://www.python.org/downloads/windows/ and download the latest **Windows installer
   (64-bit)** of Python 3.
2. In the first window of the installer, **tick "Add python.exe to PATH" at the bottom**. This is
   the most important click in this guide.
3. Choose **Install Now**.

Check:

```powershell
python --version
```

The expected answer is, for example, `Python 3.13.13`. If the Microsoft Store opens instead, that is
the Windows placeholder: under **Settings > Apps > Advanced app settings > App execution aliases**,
turn off the two switches for `python.exe` and `python3.exe`, then open a new terminal.

> **Alternative for Git and Python:** Windows 10/11 ships with the package manager `winget`:
> `winget install Git.Git Python.Python.3.13`. Then open a new terminal and check as above.

### 3.4 Install CMake, Ninja and aqtinstall

Python fetches these three helper programs itself:

```powershell
python -m pip install --user aqtinstall cmake ninja
```

Check:

```powershell
python -m cmake --version
python -m aqt version
```

The expected answers look like `cmake version 4.4.4` and `aqtinstall(aqt) v3.3.0 on Python 3.13.13` (the version numbers may be higher).
You can ignore a yellow pip warning that a folder is "not on PATH". TANGENTA always calls these
programs via `python -m`.

### 3.5 Install Qt and the MinGW compiler

aqtinstall downloads both directly from the official Qt server, without a Qt account. Unpacked they take about 1.8 GB; the download is smaller. This
takes 5 to 15 minutes depending on your connection:

```powershell
python -m aqt install-qt windows desktop 6.10.3 win64_mingw -m qtimageformats -O $env:USERPROFILE\Qt
python -m aqt install-tool windows desktop tools_mingw1310 qt.tools.win64_mingw1310 -O $env:USERPROFILE\Qt
```

Check:

```powershell
Test-Path $env:USERPROFILE\Qt\6.10.3\mingw_64\bin\Qt6Core.dll
Test-Path $env:USERPROFILE\Qt\Tools\mingw1310_64\bin\g++.exe
```

Both lines must print `True`.

> If you prefer the graphical **Qt Online Installer** (https://www.qt.io/download-qt-installer,
> requires a free Qt account): select **Qt 6.10.3 > MinGW 13.1.0 64-bit** and **Qt Image Formats**,
> and under **Developer and Designer Tools** also **MinGW 13.1.0 64-bit**. Install to
> `C:\Users\<Name>\Qt`; then all paths in this guide match.

### 3.6 Make the compiler permanently available

So that `mingw32-make` and `g++` work in every terminal, add the MinGW folder to your user's search
path (`PATH`). The command only changes your own user account:

```powershell
$mingw = "$env:USERPROFILE\Qt\Tools\mingw1310_64\bin"
[Environment]::SetEnvironmentVariable('Path', [Environment]::GetEnvironmentVariable('Path', 'User') + ";$mingw", 'User')
```

To do it by hand: press the Windows key, type `environment variables`, open **Edit environment
variables for your account**. Select **Path** at the top, click **Edit**, **New** and enter the folder
`C:\Users\<Name>\Qt\Tools\mingw1310_64\bin`.

Now **open a new PowerShell window** and check:

```powershell
mingw32-make --version
g++ --version
```

The expected answers are `GNU Make 4.2.1` and `g++.exe (x86_64-posix-seh-rev1, Built by MinGW-Builds project) 13.1.0`.

### 3.7 Get the source code

Create a working folder. A short path without spaces on a local drive works best, for example
`C:\dev`:

```powershell
mkdir C:\dev
cd C:\dev
git clone https://github.com/roli8200/tangenta.git
cd tangenta
```

Check: `dir` shows, among others, `CMakeLists.txt`, `Makefile`, `src` and `tests`.

This is how the source code is organized:

```
src/core        document core (Qt Core + Gui, no windows)
src/app         user interface: main window, canvas, tools, dialogs, AI
tests           tst_core (model), tst_tools (UI with real mouse and key events)
third_party     miniz, potrace, LibRaw, Hunspell
resources       icons, program logo, dictionaries, hyphenation, fonts
packaging       windows (Setup theme, texts, images), linux (.deb and .rpm), flatpak, macos,
                templates (bundled templates), fonts (list of bundled fonts)
tools           Windows scripts (dev.ps1, build-windows.ps1, package-windows.ps1), fonts/fetch_fonts.py
                and generators
docs            architecture, script API, options
website         website tangenta.ch
```

### 3.8 Build and test

In the folder `C:\dev\tangenta`:

```powershell
mingw32-make test
```

On the first run this sets up CMake, compiles everything into `build\release` and then runs all
tests. While compiling, Ninja counts along (`[123/265] Building CXX object …`).

At the end you should see a line like this (older CMake versions also append `, 0 tests failed`):

```
100% tests passed out of 4
```

If PowerShell fails with "running scripts is disabled on this system", see
[Common problems](#8-common-problems).

### 3.9 Run

```powershell
mingw32-make run
```

TANGENTA opens. From now on, after changing the source code, `mingw32-make run` is all you need. It
only recompiles what has changed.

More shortcuts:

```powershell
mingw32-make build                    # compile only
mingw32-make build BUILD_TYPE=Debug   # build with debug information into build\debug
mingw32-make clean                    # delete the build folder, the next build starts from scratch
mingw32-make help                     # all targets
```

Without Make, the same works with PowerShell alone: `powershell -ExecutionPolicy Bypass -File
tools\dev.ps1 test` (instead of `test` also `build`, `run`, `clean`, `deps`).

<details>
<summary>Completely by hand, without Makefile and scripts</summary>

```powershell
$env:PATH = "$env:USERPROFILE\Qt\Tools\mingw1310_64\bin;$env:USERPROFILE\Qt\6.10.3\mingw_64\bin;$env:PATH"
$ninja = python -c "import ninja,os;print(os.path.join(ninja.BIN_DIR,'ninja.exe'))"
python -m cmake -S . -B build\release -G Ninja "-DCMAKE_MAKE_PROGRAM=$ninja" -DCMAKE_BUILD_TYPE=Release `
    "-DCMAKE_PREFIX_PATH=$env:USERPROFILE\Qt\6.10.3\mingw_64" -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++
python -m cmake --build build\release
python -m cmake -E chdir build\release ctest --output-on-failure
```
</details>

### 3.10 A portable build to pass on

`build\release\tangenta.exe` only runs on your own computer, because it looks for the Qt files under
`%USERPROFILE%\Qt`. A build with everything it needs in one folder is created like this:

1. Install **7-Zip** (https://www.7-zip.org/, 64-bit x64). It must be installed to
   `C:\Program Files\7-Zip`, because the script looks for it there. This requires administrator
   rights.
2. Build:

   ```powershell
   mingw32-make dist
   ```

Result: `build\dist\TANGENTA` with `tangenta.exe`, the Explorer preview `tangenta-thumbs.dll`, the Qt
and MinGW DLLs, Ghostscript, ONNX Runtime, the dictionaries and the 3D material library. You can copy
this folder to any Windows 10/11 computer and run it there. Bundled fonts, templates and AI models are
not part of it; only the installation packages bring them (section 5).

---

## 4. Linux step by step

Debian 12 and 13 as well as Ubuntu 24.04 and 26.04 are tested. The commands run in a **terminal**
(on GNOME: press Super, type `Terminal`). `sudo` asks for your password once.

Which path fits?

| System | System Qt | Path |
|---|---|---|
| Debian 13, Ubuntu 26.04 | 6.8 or newer, sufficient | **A**: everything from `apt` |
| Debian 12, Ubuntu 24.04 | 6.4, too old (TANGENTA needs 6.7) | **B**: Qt 6.10 via aqtinstall |

`cat /etc/os-release` shows which system you have.

### 4.A Debian 13 and Ubuntu 26.04

**Step 1: Install tools and libraries**

```sh
sudo apt update
sudo apt install git build-essential cmake ninja-build \
     qt6-base-dev qt6-svg-dev qt6-declarative-dev qt6-tools-dev qt6-image-formats-plugins \
     libgl1-mesa-dev libxkbcommon-dev fonts-dejavu-core fonts-liberation libgs10
```

| Package | Purpose |
|---|---|
| `git` | get the source code |
| `build-essential` | GCC compiler and `make` |
| `cmake`, `ninja-build` | build description and compilation |
| `qt6-base-dev`, `qt6-svg-dev`, `qt6-declarative-dev` | Qt with SVG and the script engine |
| `qt6-tools-dev` | translation tools (English, French and Italian interface) |
| `qt6-image-formats-plugins` | TIFF, WebP and other image formats |
| `libgl1-mesa-dev`, `libxkbcommon-dev` | graphics and keyboard for Qt |
| `fonts-dejavu-core`, `fonts-liberation` | fonts required by the tests |
| `libgs10` | Ghostscript for EPS/PS import |

Check:

```sh
g++ --version     # g++ 14 or newer
cmake --version   # 3.31 or newer
```

**Step 2: Get the source code**

```sh
mkdir -p ~/dev && cd ~/dev
git clone https://github.com/roli8200/tangenta.git
cd tangenta
```

**Step 3: Build, test, run**

```sh
make test
make run
```

At the end of `make test` you should see a line like `100% tests passed, 0 tests failed out of 4`.

**Step 4 (optional): Install permanently**

```sh
sudo make install
```

This installs TANGENTA to `/usr/local` and sets up the start menu entry and the icons. Afterwards it
also starts with `tangenta` from any terminal.

### 4.B Debian 12 and Ubuntu 24.04

**Step 1: Install tools**

```sh
sudo apt update
sudo apt install git build-essential cmake ninja-build python3-venv \
     libgl1-mesa-dev libegl1 libxkbcommon-dev libxkbcommon-x11-0 libglib2.0-0 libfontconfig1 libdbus-1-3      libxcb-cursor0 fonts-dejavu-core fonts-liberation libgs10
```

The libraries `libglib2.0-0`, `libfontconfig1`, `libdbus-1-3` and `libxkbcommon-x11-0` are usually
already present on a desktop machine. On a server or in a container they are missing, and without
them the CMake setup aborts with `Failed to scan target tangenta for QML imports`.

On Debian 12 the Ghostscript package is also called `libgs10`.

**Step 2: Get Qt 6.10**

aqtinstall runs in its own Python environment under `~/.aqt`, so it does not change anything on the
system. Qt is installed to `~/Qt` (about 1 GB):

```sh
python3 -m venv ~/.aqt
~/.aqt/bin/pip install aqtinstall
~/.aqt/bin/aqt install-qt linux desktop 6.10.3 linux_gcc_64 -m qtimageformats -O ~/Qt
```

Check: `ls ~/Qt/6.10.3/gcc_64/bin/qmake` lists the file.

**Step 3: Get the source code**

```sh
mkdir -p ~/dev && cd ~/dev
git clone https://github.com/roli8200/tangenta.git
cd tangenta
```

**Step 4: Build, test, run**

With every `make` command, specify where Qt is located:

```sh
make test QT_DIR=~/Qt/6.10.3/gcc_64
make run  QT_DIR=~/Qt/6.10.3/gcc_64
```

> **TIFF missing on export:** The TIFF plugin of the official Qt needs `libtiff.so.5`, which no
> longer exists on Debian 12 and Ubuntu 24.04. TANGENTA then simply does not offer TIFF on export;
> everything else works. The finished .deb packages ship a matching plugin.

If you do not want to type this every time, set it once:

```sh
echo 'export QT_DIR=$HOME/Qt/6.10.3/gcc_64' >> ~/.bashrc
source ~/.bashrc
make test
```

### 4.C Other distributions

You need the same components as in 4.A: GCC 12 or newer, CMake 3.21+, Ninja, Qt 6.7+ with the
modules Base, Svg, Declarative (Qml) and Image Formats, OpenGL and xkbcommon development files, and the
DejaVu and Liberation fonts. If the distribution's Qt is older than 6.7, use path B.

Fedora 43, AlmaLinux/Rocky Linux 9 and 10, openSUSE Tumbleweed and openSUSE Leap 16 are built and
tested with Qt 6.10.3 from aqtinstall (as in path B) whenever the .rpm packages are made (section 5.4). The package lists
`DNF_PKGS` and `ZYPPER_PKGS` at the top of `packaging/linux/build-rpm.sh` show what to install there.
On AlmaLinux/Rocky 9 the system GCC 11 is too old for TANGENTA; install `gcc-toolset-14-gcc-c++` and
activate it with `source /opt/rh/gcc-toolset-14/enable`. Arch and others are not tested but should work.

---

## 5. Installation packages

### 5.1 Preparation: fonts and AI models

Every installation package brings three extras: the templates, the bundled fonts and the AI models. The
templates are part of the source code (`packaging/templates`, `.vte` files by category). Fonts and
models are not in the repository; prepare them once before you build packages.

**Fonts.** `packaging/fonts/fonts-approved.json` lists the bundled font families, all under free
licenses. `tools/fonts/fetch_fonts.py` downloads them (Google Fonts as static TTF styles, the others from
their sources on GitHub, GitLab or CTAN), adds the license file of each family, checks that umlauts, ß,
€ and «» are present and writes everything to `build/fonts-cache`, together with the index
`fonts-index.json`. On Windows:

```powershell
python -m pip install --user fonttools brotli
python tools\fonts\fetch_fonts.py
```

On Linux and macOS, use a Python environment of its own, as in 4.B:

```sh
python3 -m venv ~/.fontenv && ~/.fontenv/bin/pip install fonttools brotli
~/.fontenv/bin/python tools/fonts/fetch_fonts.py
```

Files already downloaded are kept, so a second run is quick. `fetch_fonts.py --check` only checks the
files and rewrites the index. Without a login, GitHub answers only 60 queries per hour; if that is not
enough, set the variable `GITHUB_TOKEN` to a personal access token.

**AI models.** The models are ONNX files. Their download address, size and SHA-256 are in
`src/core/Matting.cpp`:

| File | Used for | Group |
|---|---|---|
| `BiRefNet-general-bb_swin_v1_tiny-epoch_232.onnx` | Remove background | `Matting` |
| `informative-drawings-lineart.onnx`, `informative-drawings-opensketch.onnx` | line art and sketch | `Drawing` |
| `depth-anything-v2-small-q.onnx` | depth | `Drawing` |
| `adain-encoder.onnx`, `adain-decoder.onnx` | style transfer, always part of the program | |

The two style transfer models have no download address. They are the encoder and decoder of
pytorch-AdaIN, converted to ONNX (source and license in `packaging/LICENSE-AdaIN.txt`). Provide them
yourself.

- **Windows:** the model cache is `%USERPROFILE%\deps\tangenta-models` (another folder: variable
  `VEK_MODEL_CACHE`). `package-windows.ps1` downloads the other models into it by itself and checks
  them. If the style transfer models are missing, it stops with `Stiltransfer-Modell fehlt`.
- **Linux, Flatpak and macOS:** the scripts take fonts and models from `build/extras` (another folder:
  variable `TANGENTA_EXTRAS`). Download the models from the addresses in `Matting.cpp` (and compare
  the SHA-256) or copy them from a Windows model cache:

  ```sh
  mkdir -p build/extras/models
  cp -R build/fonts-cache build/extras/fonts          # with fonts-index.json
  cp <folder with the models>/*.onnx build/extras/models/   # all models, including adain-*.onnx
  ```

  The .deb, .rpm and Flatpak scripts stop with `Fehlt: …` if `models/adain-encoder.onnx` or
  `fonts/fonts-index.json` is missing. The macOS script warns and builds the package without the
  missing parts.

**Optional on Windows: denoiser.** If Open Image Denoise 2.5.1
(https://github.com/RenderKit/oidn/releases) is unpacked to `%USERPROFILE%\deps\oidn-2.5.1.x64.windows`
(another folder: variable `VEK_OIDN_DIR`), the Windows packages include it. Otherwise the script warns
and the packages work without denoising.

### 5.2 Windows: MSI and Setup.exe

**One-time setup** (in addition to section 3, 7-Zip from 3.10 and the preparation in 5.1):

1. Install the **.NET SDK 8**: https://dotnet.microsoft.com/download/dotnet/8.0, under **SDK** the
   **Windows x64 Installer**. Check with `dotnet --version` (new terminal); the answer is `8.0.…`.
2. Install **WiX 4.0.6** and its three extensions:

   ```powershell
   dotnet tool install --global wix --version 4.0.6
   wix extension add -g WixToolset.UI.wixext/4.0.6
   wix extension add -g WixToolset.Bal.wixext/4.0.6
   wix extension add -g WixToolset.Util.wixext/4.0.6
   ```

   Check: `wix --version` answers `4.0.6+…`. If the terminal cannot find `wix`, open a new one.

**Build:**

```powershell
mingw32-make packages
```

This builds and tests the release, puts it into `build\dist\TANGENTA` (as in 3.10) and packs it. The
same without Make, with two optional switches:

```powershell
powershell -ExecutionPolicy Bypass -File tools\package-windows.ps1 [-SkipBuild] [-SkipTests]
```

`-SkipBuild` packs the existing `build\dist\TANGENTA` without building again, `-SkipTests` builds without
running the tests.

Result in `build\packages`:

- `TANGENTA-<version>-x64.msi` for network deployment; it contains the AI models
- `TANGENTA-<version>-x64-setup.exe` with a setup wizard; it downloads the AI models during installation
- `TANGENTA-<version>-x64-setup-offline.exe`, the same setup with the AI models built in, for computers
  without internet access

`tools\package-windows.ps1` works in these steps:

1. It adds to the program folder: the license, Open Image Denoise (if present), the style transfer
   models in `models`, all bundled fonts in `fonts` (with `fonts-index.json` and `fonts-approved.json`)
   and their licenses in `fonts-licenses`.
2. It generates the WiX sources (`build\wix\*.wxs`) from the program folder. The templates from
   `packaging\templates` go to the global template folder `C:\ProgramData\Tangenta\Vorlagen\<category>`;
   the MSI writes this folder to `HKLM\Software\TANGENTA` as `GlobalTemplateFolder` (with
   `GlobalTemplateFolderHasPriority` = 0, which an update never overwrites). An update replaces only
   the bundled templates; files added by the IT stay.
3. It builds two MSI: `TANGENTA-<version>-x64.msi` with the AI models, and an MSI without models in
   `build\wix` for the two setups.
4. It compiles `tangenta-models.exe` (from `packaging\windows\model-helper.cpp`) with MinGW. In the
   setups, it puts the models into `<target folder>\models` and removes them on uninstall.
5. It builds the online and the offline Setup.exe from the MSI without models.

**Fonts.** The MSI does not install the fonts into Windows itself (no font components). It copies all
font files into `<target folder>\fonts`; which of them Windows gets is decided by the property `FONTS`,
and `tangenta.exe` does the work in three custom actions:

| Custom action | When | Command |
|---|---|---|
| `InstallBundledFonts` | first installation, if `FONTS` is neither `Ask` nor `None` | `tangenta.exe --install-fonts "<FONTS>"` |
| `ChooseBundledFonts` | at the end of the installation, if `FONTS` = `Ask` | `tangenta.exe --fonts-dialog` (the selection dialog of **Tools > Install fonts**) |
| `RemoveBundledFonts` | uninstall, not on an update | `tangenta.exe --remove-fonts` |

Values for `FONTS`:

| Value | Effect |
|---|---|
| `Ask` | open the font selection after the installation; the default when the MSI runs with its full user interface |
| `Default` | all fonts, as long as no selection has ever been made on this computer; the default for a silent installation |
| `All`, `None` | all fonts or none |
| `Sans,Serif,Display,Script,Mono,Decorative,Historic` | only these groups (any combination) |

Fonts that are already present on the computer are skipped. TANGENTA records the fonts it installed
(`Software\TANGENTA\InstalledFonts` in the registry), and `--remove-fonts` removes only those.

**AI models in the MSI.** The property `MODELS` chooses which models the standalone MSI installs:
`All` (default), `None`, `Drawing` (line art, sketch and depth), `Matting` (Remove background) or
`Drawing,Matting`. The style transfer models are always installed.

**Setup.exe.** The Setup.exe uses its own theme from `packaging\windows`: `theme.xml` (layout),
`loc\*.wxl` (texts in German, English, French, Italian, Spanish, Portuguese and Chinese; Windows picks
the user's language, `/lang <LCID>` forces one) and `art\*.png` (made by
`python tools\make-installer-art.py`). It shows the GPL v3 in a reading area, asks for the target folder
and offers the AI models. The online setup downloads the models itself while installing (with progress
and checksum); the offline setup carries them inside. On the first run the script downloads the models
once to the model cache (5.1) to compute the SHA-512 that Burn checks. If a download fails, the
installation continues without that model. When an older version is installed, the setup suggests its
target folder again.

The setup passes these variables on; all of them can be set on the command line and are remembered
for later updates:

| Variable | Default | Effect |
|---|---|---|
| `InstallFolder` | `C:\Program Files\TANGENTA` | target folder (MSI property `INSTALLFOLDER`) |
| `DesktopShortcut` | `0` | `1` creates a desktop shortcut (MSI property `DESKTOPSHORTCUT`) |
| `InstallDrawingModels` | `1` | `0` leaves out line art, sketch and depth |
| `InstallMattingModel` | `1` | `0` leaves out the model for Remove background |
| `FONTS` | `Ask` | as for the MSI; with `/quiet` or `/passive` the setup turns `Ask` into `Default` |

```mermaid
flowchart LR
    b[Release build] --> d[build/dist/TANGENTA<br/>windeployqt]
    f[(fonts-cache<br/>model cache)] --> d
    t[packaging/templates] --> w
    d --> w[*.wxs<br/>generated from the folder]
    w --> m[TANGENTA-x.y-x64.msi<br/>with AI models]
    w --> m0[MSI without models]
    m0 --> s[TANGENTA-x.y-x64-setup.exe<br/>downloads the models]
    m0 --> so[TANGENTA-x.y-x64-setup-offline.exe<br/>models built in]
```

**Silent installation**, for example via GPO, Intune or a script:

| Task | Command |
|---|---|
| Setup, silent | `TANGENTA-0.94-x64-setup.exe /quiet` |
| Setup with progress bar, no questions | `TANGENTA-0.94-x64-setup.exe /passive` |
| Target folder and desktop shortcut | `TANGENTA-0.94-x64-setup.exe /quiet InstallFolder="D:\Programs\TANGENTA" DesktopShortcut=1` |
| Without downloading the AI models | `TANGENTA-0.94-x64-setup.exe /quiet InstallDrawingModels=0 InstallMattingModel=0` |
| Setup with certain font groups only | `TANGENTA-0.94-x64-setup.exe /quiet FONTS=Sans,Serif` |
| Setup in a given language | `TANGENTA-0.94-x64-setup.exe /lang 1033` (1031 de, 1033 en, 1036 fr, 1040 it, 3082 es, 2070 pt, 2052 zh) |
| Log file | `TANGENTA-0.94-x64-setup.exe /quiet /log C:\Temp\tangenta-setup.log` |
| Uninstall | `TANGENTA-0.94-x64-setup.exe /uninstall /quiet` |
| MSI, silent | `msiexec /i TANGENTA-0.94-x64.msi /qn` |
| MSI with target folder | `msiexec /i TANGENTA-0.94-x64.msi /qn INSTALLFOLDER="D:\Programs\TANGENTA" DESKTOPSHORTCUT=1` |
| MSI without AI models | `msiexec /i TANGENTA-0.94-x64.msi /qn MODELS=None` |
| MSI without fonts | `msiexec /i TANGENTA-0.94-x64.msi /qn FONTS=None` |
| MSI with log file | `msiexec /i TANGENTA-0.94-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Remove MSI | `msiexec /x TANGENTA-0.94-x64.msi /qn` |

All packages install for all users to `C:\Program Files\TANGENTA`. This requires administrator rights.
They create a start menu entry, associate `.vek` drawings and `.vte` templates with TANGENTA, show
preview images of both in Explorer (`tangenta-thumbs.dll`), list TANGENTA under **Open with** for the
vector formats it imports and register the link protocol `tangenta:`. A newer version replaces an older
one.

### 5.3 Linux: .deb for Debian and Ubuntu

The packages are built in containers. That way every system gets a matching package, no matter which
Linux you build on. You need Podman (or Docker) and the fonts and models in `build/extras` (5.1):

```sh
sudo apt install podman
make packages                      # all: debian12 debian13 ubuntu24.04 ubuntu26.04
make packages DEB_TARGETS=debian12 # just one
```

`make packages` calls `packaging/linux/package-linux.sh`; you can also call it directly with the
systems as arguments. The first run downloads Qt and the container images and takes about 30 minutes
per system. Result in `build/packages`:

| File | Contents |
|---|---|
| `tangenta_<version>-1~<system>_amd64.deb` | the program with its own Qt, one per system, for example `tangenta_0.94-1~debian12_amd64.deb` |
| `tangenta-templates_<version>-1_all.deb` | templates in `/usr/share/tangenta/vorlagen` |
| `tangenta-fonts_<version>-1_all.deb` | fonts in `/usr/share/fonts/truetype/tangenta` |
| `tangenta-models_<version>-1_all.deb` | AI models in `/usr/share/tangenta/models` |

The three `_all` packages are the same for all systems and are built only once per version (only if
they are not yet in `build/packages`). `tangenta` recommends them: from a package source, `apt install
tangenta` installs them as well, `--no-install-recommends` installs only the program. The Liberation
fonts are not in `tangenta-fonts`; it depends on the distribution's `fonts-liberation` instead.

`package-linux.sh` starts a fresh container for each system. Inside it runs `build-deb.sh`, which
performs the following steps:

1. It installs the compiler and libraries.
2. It fetches Qt 6.10.3 with aqtinstall. Qt is then kept in `~/.cache/tangenta-pkg` (another folder:
   variable `TANGENTA_CACHE`) and shared by all containers. The TIFF plugin is built once per system
   from the Qt sources, with libtiff built in.
3. It builds TANGENTA and runs **all tests**.
4. It copies the required Qt libraries and plugins to `/opt/tangenta`, adds ONNX Runtime 1.32.0 and
   sets the runtime paths with `patchelf`. The style transfer models go to `/usr/share/tangenta/models`.
5. `dpkg-shlibdeps` determines the package dependencies; the script generates the control file and
   maintainer scripts.
6. It builds the three `_all` packages, if they are missing.

Afterwards a second, empty container installs the program together with the three extra packages and
checks that all libraries are present, that the models, templates and fonts are in place, that removing
`tangenta-fonts` removes the fonts again and that the program starts. The output of both containers
is kept in `build/packages/build-<system>.log` and `install-<system>.log`.

```mermaid
flowchart LR
    c1[Container<br/>debian:12] --> d1[tangenta_x.y-1~debian12_amd64.deb]
    c2[Container<br/>debian:13] --> d2[…~debian13…]
    c3[Container<br/>ubuntu:24.04] --> d3[…~ubuntu24.04…]
    c4[Container<br/>ubuntu:26.04] --> d4[…~ubuntu26.04…]
    c1 --> a[tangenta-templates · tangenta-fonts<br/>tangenta-models _all.deb]
    q[(Qt cache<br/>~/.cache/tangenta-pkg)] -.-> c1 & c2 & c3 & c4
    d1 & d2 & d3 & d4 --> p[Test installation<br/>in a fresh container each]
```

Install and remove:

```sh
sudo apt install ./tangenta_0.94-1~debian12_amd64.deb ./tangenta-templates_0.94-1_all.deb \
     ./tangenta-fonts_0.94-1_all.deb ./tangenta-models_0.94-1_all.deb
sudo apt remove tangenta tangenta-templates tangenta-fonts tangenta-models
```

The program package installs TANGENTA together with its own Qt under `/opt/tangenta`. In addition it
adds the link `/usr/bin/tangenta`, the start menu entry, the icons, the file type
`application/x-tangenta` (`*.vek`) and the empty folder `/etc/tangenta`. There, the IT can preset the
global template folder in `/etc/tangenta/tangenta.ini`:

```ini
[Templates]
GlobalTemplateFolder=/srv/vorlagen
GlobalTemplateFolderHasPriority=1
```

Without this file, users choose the folder themselves. `GlobalTemplateFolderHasPriority=0` turns the
folder into a mere suggestion. The packages never bring a `tangenta.ini` of their own.

### 5.4 Linux: .rpm for Fedora, AlmaLinux/Rocky/RHEL and openSUSE

The .rpm packages are built the same way as the .deb packages, in containers with Podman or Docker
and with the fonts and models from `build/extras` (5.1). There is no Make target; call the script
directly:

```sh
bash packaging/linux/package-rpm.sh              # all: fedora43 el9 el10 tumbleweed leap16
bash packaging/linux/package-rpm.sh fedora43 el9 # only these
```

| Target | Container image | Package |
|---|---|---|
| `fedora43` | Fedora 43 | `tangenta-<version>-1.fc43.x86_64.rpm` |
| `el9` | AlmaLinux 9 | `tangenta-<version>-1.el9.x86_64.rpm` (also for Rocky Linux and RHEL 9) |
| `el10` | AlmaLinux 10, x86-64-v2 edition | `tangenta-<version>-1.el10.x86_64.rpm` (also for Rocky Linux and RHEL 10) |
| `tumbleweed` | openSUSE Tumbleweed | `tangenta-<version>-1.suse.tw.x86_64.rpm` |
| `leap16` | openSUSE Leap 16.0 | `tangenta-<version>-1.suse.lp160.x86_64.rpm` |

In addition, once per version for all targets: `tangenta-templates-<version>-1.noarch.rpm`,
`tangenta-fonts-<version>-1.noarch.rpm` (fonts in `/usr/share/fonts/tangenta`) and
`tangenta-models-<version>-1.noarch.rpm`. `tangenta` recommends them (`Recommends`): dnf and zypper
install them along, except with `--setopt=install_weak_deps=False` or `--no-recommends`.

Inside the container, `packaging/linux/build-rpm.sh` works like `build-deb.sh`: compiler and libraries,
Qt 6.10.3 from the shared cache, TIFF plugin, build with **all tests**, Qt and ONNX Runtime to
`/opt/tangenta`. A few differences:

- On `el9`, GCC 11 is too old for TANGENTA; the script uses `gcc-toolset-14`. On `el9` and `el10`,
  `patchelf` comes from PyPI because it is only available in EPEL.
- The packages are made with `rpmbuild` from a generated `.spec` file, without a source package.
- The bundled libraries (Qt, ICU, ONNX Runtime) do not appear as dependencies, and nothing under
  `/opt/tangenta` is offered to other packages. The script checks both.
- The AlmaLinux 10 standard image needs a processor with x86-64-v3; the script therefore uses the
  x86-64-v2 edition. The package is plain x86_64 and runs on both.

The test installation in a fresh container checks the same as for .deb (with `dnf` or `zypper`;
the packages are not signed, so zypper gets `--allow-unsigned-rpm`).

Install and remove, for example on Fedora:

```sh
sudo dnf install ./tangenta-0.94-1.fc43.x86_64.rpm ./tangenta-templates-0.94-1.noarch.rpm \
     ./tangenta-fonts-0.94-1.noarch.rpm ./tangenta-models-0.94-1.noarch.rpm
sudo dnf remove tangenta tangenta-templates tangenta-fonts tangenta-models
```

On openSUSE use `sudo zypper install` and `sudo zypper remove` with the same arguments. Contents and
`/etc/tangenta` are the same as in the .deb packages.

### 5.5 Linux: Flatpak

For Arch, Mint and all other systems with Flatpak. Once:

```sh
sudo apt install flatpak flatpak-builder
```

Build (the fonts and models from `build/extras` are needed, see 5.1):

```sh
bash packaging/flatpak/build-flatpak.sh          # both packages
bash packaging/flatpak/build-flatpak.sh ohne     # only the package without AI models
bash packaging/flatpak/build-flatpak.sh mit      # only the package with AI models
```

The arguments are German: `ohne` (without), `mit` (with), `beide` (both, the default). Result in
`build/packages`:

| File | Contents |
|---|---|
| `TANGENTA-<version>-x86_64.flatpak` | program, templates, fonts and style transfer; downloads the other AI models when needed |
| `TANGENTA-<version>-x86_64-models.flatpak` | the same with all AI models, no internet needed |

Both have the same app ID `ch.tangenta.Tangenta`; install one or the other. The script adds Flathub
for the current user and installs the KDE runtime and SDK 6.10 (Qt 6.10) from there. The build itself
follows the manifest `packaging/flatpak/ch.tangenta.Tangenta.yml`: ONNX Runtime 1.32.0 from NuGet, then
TANGENTA without tests (the build needs network access, because CMake downloads libraries, see
section 2), then the extras from `build/extras`. If `TANGENTA_EXTRAS` points to another folder, the
script links it to `build/extras`, because the manifest expects it there. The work folder is
`~/.cache/tangenta-flatpak` (another folder: variable `TANGENTA_FLATPAK_WORK`).

Inside the Flatpak, the templates are in `/app/share/tangenta/vorlagen` and the fonts in
`/app/share/fonts/tangenta`; the fonts are visible only to TANGENTA. The IT preset from
`/etc/tangenta/tangenta.ini` of the computer also applies to the Flatpak: TANGENTA reads it in the
sandbox as `/run/host/etc/tangenta/tangenta.ini` (permission `--filesystem=host-etc:ro`).

Install and start:

```sh
flatpak install --user TANGENTA-0.94-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

Flatpak fetches the KDE runtime from Flathub during installation.

### 5.6 macOS: .dmg and .pkg

The Mac version is built on a Mac. The program runs on macOS 13 or later, on Apple silicon and on Intel
processors (universal binary). The workflow `.github/workflows/macos.yml` performs exactly these steps
on GitHub on every push to `main` and for every version tag; there, failing tests are only reported
for now and do not stop the build.

You need the Xcode command line tools (`xcode-select --install`), Homebrew (https://brew.sh/) and
Python 3:

```sh
brew install ninja
python3 -m venv ~/.aqt && ~/.aqt/bin/pip install aqtinstall
~/.aqt/bin/aqt install-qt mac desktop 6.10.3 clang_64 -m qtimageformats -O ~/Qt
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
      -DCMAKE_PREFIX_PATH=$HOME/Qt/6.10.3/macos -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Then prepare fonts and models in `build/extras` (5.1) and pack:

```sh
packaging/macos/package-macos.sh build ~/Qt/6.10.3/macos
```

Result in the build folder (not in `build/packages`):

| File | Contents |
|---|---|
| `build/TANGENTA-<version>-macos.dmg` | only the program, to drag into the **Applications** folder |
| `build/TANGENTA-<version>-macos.pkg` | installer; under **Customize** you choose templates, fonts and AI models |

`package-macos.sh` copies Qt into the program with `macdeployqt` and adds ONNX Runtime 1.32.0, the
style transfer models and the Qt translations. The ONNX Runtime package contains only the version for
Apple silicon; on Intel Macs, local background removal is therefore not available. The installer puts
the parts here:

| Part | Folder |
|---|---|
| Program | `/Applications/TANGENTA.app` |
| Templates | `/Library/Application Support/Tangenta/Vorlagen` (global template folder) |
| Fonts | `/Library/Fonts/TANGENTA` (for all programs) |
| AI models | `/Library/Application Support/Tangenta/models` |

**Signing.** Without settings, the program is signed ad hoc (it then starts after right-click > Open)
and the installer is not signed. With a "Developer ID Application" identity in the keychain in the
variable `MACOS_SIGN_IDENTITY`, the program is signed with the hardened runtime; a "Developer ID
Installer" identity in `MACOS_INSTALLER_IDENTITY` signs the installer.

Silent installation for the IT, with all parts:

```sh
sudo installer -pkg TANGENTA-0.94-macos.pkg -target /
```

For a selection, write the parts to a file with `installer -showChoiceChangesXML -pkg
TANGENTA-0.94-macos.pkg > choices.xml`, adjust it and install with `-applyChoiceChangesXML choices.xml`.
On the Mac, the IT presets the global template folder with the keys `GlobalTemplateFolder` and
`GlobalTemplateFolderHasPriority` of `ch.tangenta.Tangenta`, as a configuration profile
(`/Library/Managed Preferences`) or in `/Library/Preferences/ch.tangenta.Tangenta.plist`.

---

## 6. Tests

| Test | Content |
|---|---|
| `tst_core` | document model, undo, file format, geometry, import/export |
| `tst_render` | 3D raytracer on the CPU and, where available, on the GPU |
| `tst_tools` | UI tested the way a person uses it: real mouse and key events on windows, tools, dialogs |
| `tst_release` | release check: all menu commands, dialogs and tools in the main window ([docs/release-tests.md](docs/release-tests.md)) |

All of them run headless (`QT_QPA_PLATFORM=offscreen`, set by CTest itself). You can run individual tests
directly, for example `build/release/tst_tools aiToolsAndMcp`.

Some tests need network access or credentials. They only run when the corresponding variable is
set:

| Variable | Effect |
|---|---|
| `VEK_SCREENSHOT_DIR=<folder>` | save screenshots of the user interface |
| `VEK_NETWORK_TESTS=1` | image search against Wikimedia Commons and Icons8 |
| `VEK_KEY_PIXABAY`, `VEK_KEY_PEXELS`, `VEK_KEY_UNSPLASH`, `VEK_KEY_MAGNIFIC` | key check against the services |
| `VEK_MAGNIFIC_KEY` | a real (billed) Magnific download |
| `VEK_AI_LIVE=1` | AI via the installed Claude Code (your own subscription) |

For contributors: every new feature gets a test in `tests/`, and `make test` must pass before every
pull request.

## 7. Working with an IDE

The terminal is enough for building. For reading and changing the code, an IDE helps:

- **Qt Creator** (https://download.qt.io/official_releases/qtcreator/, free). **File > Open File
  or Project** and select `CMakeLists.txt`. Under **Edit > Preferences > Kits**, register the Qt
  under `…\Qt\6.10.3\mingw_64` (or `~/Qt/6.10.3/gcc_64` or the system Qt) and the compiler once, if
  Qt Creator does not find them by itself.
- **Visual Studio Code** (https://code.visualstudio.com/) with the **CMake Tools** extension. Open the
  folder and choose the MinGW GCC or the system GCC as the kit. Specify the Qt path in
  `.vscode/settings.json`: `"cmake.configureSettings": { "CMAKE_PREFIX_PATH": "C:/Users/<Name>/Qt/6.10.3/mingw_64" }`.

The structure of the code is described in [docs/architecture.md](docs/architecture.md), the script API
in [docs/scripting.md](docs/scripting.md).

## 8. Common problems

| Message | Cause and fix |
|---|---|
| `python` opens the Microsoft Store | Turn off the app execution aliases (section 3.3) or reinstall Python with "Add python.exe to PATH" ticked. |
| `The term 'mingw32-make' is not recognized …` | The MinGW folder is missing from `PATH` (section 3.6), or the terminal was already open before: open a new one. |
| `… cannot be loaded because running scripts is disabled on this system` | The Makefile works around this by itself. If you start `tools\*.ps1` directly, use `powershell -ExecutionPolicy Bypass -File tools\dev.ps1 test`. |
| `Qt fehlt unter …\Qt\6.10.3\mingw_64` | Run section 3.5 or check whether Qt is installed in a different folder. |
| `Could not find a package configuration file provided by "Qt6"` | CMake cannot find Qt: on Linux pass `QT_DIR=…/gcc_64` (path B), on Windows install Qt to `%USERPROFILE%\Qt`. |
| `Failed to scan target tangenta for QML imports: 127` | The Qt from aqtinstall cannot find `libglib-2.0.so.0`: install the full package list from 4.B step 1. |
| `Could not find a configuration file for package "Qt6" … version: 6.4` | System Qt too old: use path B (section 4.B). |
| Errors after switching Qt or the compiler | The old CMake cache no longer fits: `make clean` or `mingw32-make clean`, then build again. |
| `qt.qpa.plugin: Could not load the Qt platform plugin "xcb"` | `sudo apt install libxcb-cursor0` |
| Tests involving text fail (Linux) | Fonts are missing: `sudo apt install fonts-dejavu-core fonts-liberation` |
| Build aborts with "virtual memory exhausted" or `Killed` | Not enough RAM for many parallel compile jobs: `cmake --build build/release -j 2` |
| Build is very slow (Windows) | The virus scanner checks every generated file. Adding the folder `C:\dev` as an exclusion helps a lot. Network drives are slow as well. |
| `windeployqt` reports dxcompiler.dll | Harmless; TANGENTA does not need these files. |
| `7z.exe` not found (with `dist`/`packages`) | Install 7-Zip to `C:\Program Files\7-Zip` (section 3.10). |
| `wix` not found | Open a new terminal. Otherwise add `%USERPROFILE%\.dotnet\tools` to `PATH`. |
| `Stiltransfer-Modell fehlt: …` (with `packages`) | The style transfer models are not in the model cache (section 5.1). |
| Warning `Keine Schriften (… fonts-index.json fehlt)` | The packages would be built without fonts: run `tools\fonts\fetch_fonts.py` first (section 5.1). |
| `Fehlt: …/models bzw. …/fonts` (.deb, .rpm, Flatpak) | Fonts or models are missing in `build/extras` (section 5.1). |
| `ModuleNotFoundError: No module named 'fontTools'` | `pip install fonttools brotli` in the Python that runs `fetch_fonts.py` (section 5.1). |
| `podman: command not found` | `sudo apt install podman` |

If none of this helps, open an issue at https://github.com/roli8200/tangenta/issues. Include your
system, the command and the last 30 lines of the output.
