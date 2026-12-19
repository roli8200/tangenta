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
| All .deb and .rpm at once | | `bash packaging/linux/package-all.sh` |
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
10.08.0 from https://github.com/ArtifexSoftware/ghostpdl-downloads, and ONNX Runtime for the local AI
models from NuGet (checked against fixed SHA-256 sums; all addresses, versions and sums of these downloads are in
`packaging/third-party-downloads.json`, read by `tools/third-party.ps1`; download folder: variable `VEK_DEPS_ROOT`,
otherwise `%USERPROFILE%`): ONNX Runtime with DirectML 1.24.4
(`Microsoft.ML.OnnxRuntime.DirectML`, the newest DirectML build) and the WebGPU plugin 0.6.0
(`Microsoft.ML.OnnxRuntime.EP.WebGpu`, `onnxruntime_providers_webgpu.dll` plus `dxcompiler.dll`), so that the models
run on the graphics card (see "AI models on the graphics card" in 5.1). `DirectML.dll` 1.15.4 itself
(`Microsoft.AI.DirectML`, Microsoft license, not open source) is **not** in the program folder or the MSI (decision
16.12.2026); the offline setup carries it (18.12.2026), the online setup, the MSI (`DIRECTML=1`) and TANGENTA download
it from nuget.org when needed (see "DirectML" in 5.2). `build-windows.ps1 -BundleDirectML` still bundles it, for internal builds only. `build-windows.ps1 -CpuOnlyAi`
(also `package-windows.ps1 -CpuOnlyAi`) takes ONNX Runtime 1.32.0 without graphics card support instead. On
Linux, TANGENTA uses the system Ghostscript (`libgs10`); the Linux packages bring their own ONNX
Runtime 1.32.0 and its WebGPU plugin.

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
                templates (bundled templates in de, en, fr, it), fonts (list of bundled fonts)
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
`DNF_PKGS` and `ZYPPER_PKGS` in `packaging/linux/build-deps.sh` show what to install there.
On AlmaLinux/Rocky 9 the system GCC 11 is too old for TANGENTA; install `gcc-toolset-14-gcc-c++` and
activate it with `source /opt/rh/gcc-toolset-14/enable`. Arch and others are not tested but should work.

---

## 5. Installation packages

### 5.1 Preparation: fonts and AI models

Every installation package brings three extras: the templates, the bundled fonts and the AI models. The
templates are part of the source code: `packaging/templates/<language>/<category>/*.vte` in German,
English, French and Italian (`de`, `en`, `fr`, `it`). Installed, they keep this structure under the global
template folder; TANGENTA shows the folder of its user interface language, otherwise `en`, otherwise `de`.
Everything else a package needs is in the repository too or is downloaded with a fixed address and SHA-256, so
that GitHub can build the packages (`.github/workflows/windows.yml`): the fonts in `packaging/fonts/bundled`, the
style transfer models in `packaging/models`, the other AI models from the addresses in `src/core/Matting.cpp`.

**Fonts.** `packaging/fonts/fonts-approved.json` lists the bundled font families, all under free
licenses. The files, their license texts and the index `fonts-index.json` are in `packaging/fonts/bundled`;
`package-windows.ps1` takes them from there. To update them, `tools/fonts/fetch_fonts.py` downloads them
(Google Fonts as static TTF styles, the others from their sources on GitHub, GitLab or CTAN), adds the license file
of each family, checks that umlauts, ß, € and «» are present and writes everything to `build/fonts-cache` (another
folder: variable `VEK_FONT_CACHE`; for the repository `VEK_FONT_CACHE=packaging/fonts/bundled`), together with the
index `fonts-index.json`. On Windows:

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
| `RealESRGAN_x4plus.onnx`, `realesr-general-x4v3.onnx` | Increase resolution with AI (best quality, fast) | `Upscale` |
| `adain-encoder.onnx`, `adain-decoder.onnx` | style transfer, always part of the program | |

The two style transfer models have no download address. They are the encoder and decoder of
pytorch-AdaIN, converted to ONNX, and are in the repository: `packaging/models` (source and license in
`packaging/LICENSE-AdaIN.txt`; `tools/models/adain-export.py` converts them again from the published weights and
gives the same files byte for byte with torch 2.15.0).

- **Windows:** the model cache is `%USERPROFILE%\deps\tangenta-models` (another folder: variable
  `VEK_MODEL_CACHE`). `package-windows.ps1` downloads the other models into it by itself and checks
  them; the style transfer models come from `packaging/models`.
- **Linux, Flatpak and macOS:** the scripts take fonts and models from `build/extras` (another folder:
  variable `TANGENTA_EXTRAS`). Download the models from the addresses in `Matting.cpp` (and compare
  the SHA-256) or copy them from a Windows model cache:

  ```sh
  mkdir -p build/extras/models
  cp -R packaging/fonts/bundled build/extras/fonts    # with fonts-index.json
  cp packaging/models/adain-*.onnx build/extras/models/
  cp <folder with the models>/*.onnx build/extras/models/   # the downloaded models
  ```

  The .deb, .rpm and Flatpak scripts stop with `Fehlt: …` if `models/adain-encoder.onnx` or
  `fonts/fonts-index.json` is missing. The macOS script warns and builds the package without the
  missing parts.

**AI models on the graphics card.** All local models run on ONNX Runtime, which TANGENTA loads at
run time (`src/core/Matting.cpp`); `src/core/AiDevice.h` picks where they compute. Per system, the
fastest path first, each only if its library and driver are present, the processor always last:

| System | Paths | Files next to ONNX Runtime |
|---|---|---|
| Windows | DirectML, then WebGPU over Direct3D 12 | `onnxruntime.dll` (DirectML build), `onnxruntime_providers_shared.dll`, `onnxruntime_providers_webgpu.dll`, `dxcompiler.dll`; `DirectML.dll` only if the setup or the MSI downloaded it (otherwise TANGENTA offers it once, see 5.2) |
| Linux | WebGPU over Vulkan, then CUDA if the CUDA plugin is installed | `libonnxruntime.so`, `libonnxruntime_providers_webgpu.so`; CUDA: `libonnxruntime_providers_cuda.so` (not bundled, about 300 MB, needs CUDA 12.8+/13 and cuDNN 9 on the system) |
| macOS | none yet (later WebGPU over Metal or CoreML) | |

"Automatic" (Options > Global > AI, key `global/ai/gpu`) takes the discrete card with the most memory.
Models that need more graphics memory than the card has stay on the processor (`Model::needs`); if a
card fails on a model, it falls back to the processor, remembers this per model and card, and says so
once in the status bar. Variables for tests and measurements: `VEK_AI_DEVICE` (`auto`, `cpu` or a card
key such as `10de:1cb6:0`), `VEK_NO_GPU` (do not look for cards), `VEK_ORT_WEBGPU` and `VEK_ORT_CUDA`
(plugin files), `VEK_AI_SOFTWARE_GPU` (also accept software Vulkan such as lavapipe),
`VEK_AI_IGNORE_NEEDS` (every model on every card), `VEK_AI_BENCH=1` (test `aiDeviceBenchmark`).
For a build folder on Windows, copy the DLLs above (and `DirectML.dll` 1.15.4 from the NuGet package) next to the
test programs (the `onnxruntime.dll` in System32 is version 1.10 and too old; the `DirectML.dll` there is 1.8 and
fails, so TANGENTA never uses it).

**On Windows: denoiser.** `package-windows.ps1` puts Open Image Denoise 2.5.1
(https://github.com/RenderKit/oidn/releases) into the Windows packages. It downloads the release once (address and
SHA-256 in `packaging/third-party-downloads.json`) and unpacks it to `%USERPROFILE%\deps\oidn-2.5.1.x64.windows`
(another folder: variable `VEK_OIDN_DIR`).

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

3. For the setup's slides and font samples: Python with Pillow and fontTools
   (`python -m pip install pillow fonttools`).

**Build:**

```powershell
mingw32-make packages
```

This builds and tests the release, puts it into `build\dist\TANGENTA` (as in 3.10) and packs it. The
same without Make, with optional switches:

```powershell
powershell -ExecutionPolicy Bypass -File tools\package-windows.ps1 [-SkipBuild] [-SkipTests] [-LegacyBundles]
    [-BuildDir <build folder>] [-Dist <program folder>] [-Out <target>] [-FontCache <folder>] [-Work <folder>]
    [-QtRoot <aqtinstall folder>] [-Stage Binaries] [-SignedBinaries <folder>] [-AllowTestSignature]
```

`-SkipBuild` packs the existing `build\dist\TANGENTA` without building again (the build folder, default
`%USERPROFILE%\build\tangenta-release`, must contain `tangenta-setup.exe`), `-SkipTests` builds without
running the tests, `-LegacyBundles` also builds the previous Burn setups (`…-burn-setup.exe`,
`…-burn-setup-offline.exe`) until the new setup is accepted.

Result in `build\packages`:

- `TANGENTA-<version>-x64.msi` for network deployment; it contains the AI models
- `TANGENTA-<version>-x64-setup.exe`, the setup with its own user interface; it downloads the AI models
  during installation
- `TANGENTA-<version>-x64-setup-offline.exe`, the same setup with the AI models built in

**The setup (since 0.95).** `TANGENTA-<version>-x64-setup.exe` is a small native stub
(`packaging\windows\setup-stub.cpp`, no Qt, statically linked) with a payload appended
(`packaging\windows\setup-payload.h`): the setup user interface `tangenta-setup.exe` (Qt Widgets,
`src\setup`) with the Qt DLLs it needs (LZMS-compressed), pictures and font samples, the MSI without
models and, offline, the models. The stub unpacks the user interface to `%TEMP%` and starts it as the
user. Only when installing does it start itself once more with administrator rights (one UAC prompt):
that copy reads the package from its own running image, checks it against a SHA-256 in its resources,
unpacks it into a folder only administrators can access (`%SystemRoot%\SystemTemp`) and drives the MSI
through the Windows Installer API (progress, current file, Cancel = roll back). Then it downloads the
models (SHA-256 checked) or copies them, caches the setup in `%ProgramData%\TANGENTA-Setup` and adds
the entry under **Settings › Apps** (Change, Uninstall); the MSI itself is hidden there
(`ARPSYSTEMCOMPONENT=1`). An older setup (up to 0.94) is removed from **Apps** after the update, the
models stay. The log is in `%SystemRoot%\Logs\TANGENTA`.

**Setup copy (decision 15.12.2026).** The option «Setup-Dateien für spätere Änderungen behalten (… MB)»
on the page *Destination folder and options* (also under **Change**) decides whether the setup is kept in
`%ProgramData%\TANGENTA-Setup`; default on, silently `KEEPSETUP=0`. That folder always holds the small
`tangenta-setup-helper.exe` (`setup-stub.cpp` with `-DSETUP_HELPER`), which **Apps › Change** starts. With
the copy it starts the copy. Without it, it asks for the setup of the installed version (file dialog) or
downloads it from `SETUPURL` (default: the GitHub release of the version), checks the SHA-256 against
the value stored at installation and then starts it; the setup offers Change, Repair and Remove and can
keep the copy again. **Apps › Uninstall** uses the copy when there is one, otherwise
`MsiExec.exe /X{ProductCode}`: Windows Installer removes TANGENTA without any setup, and the commit
action `RemoveSetupEntry` deletes the **Apps** entry and the cache folder afterwards. The values for the
helper are in the **Apps** entry (`HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\TANGENTA`:
`KeepSetup`, `SetupFile`, `SetupSha256`, `SetupBytes`, `SetupUrl`).

Pages: license (GPL v3, read checkbox), typical or custom installation, custom with the tabs
**Models**, **Fonts** (every family in its own font, search, licence on hover) and **Templates**
(languages and categories), target folder and options, installation with slideshow, finish. If TANGENTA
is installed: Update, Change, Repair, Remove. Texts in German, English, French, Italian, Spanish,
Portuguese and Chinese (`src\setup\SetupTexts.cpp`). Try it without installing anything:
`tangenta-setup.exe --ui <ui folder> --dry-run` (`--screenshots <folder>` saves every page).

**Fonts.** The MSI installs the chosen font families itself to `C:\Windows\Fonts`, for all programs; there
is no copy in the program folder. Each face is a plain file plus its value under
`HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Fonts` in the same component (no font table: its
`RegisterFonts` broadcast `WM_FONTCHANGE` once per face and took 258 of 314 s of a typical installation with the
setup window open). Instead the commit action `AnnounceFonts` sends one `WM_FONTCHANGE` after a successful
installation, change or removal, in the session of the process that runs Windows Installer (the setup or
`msiexec /qn`), 15.12.2026. Tested on Windows 11: after `msiexec /i … /qn` from an elevated prompt a WordPad that was
already open uses the new fonts; after an installation as SYSTEM (session 0) newly started programs see them, both
without signing in again. Rollback, repair, change and removal work through the components. The property `FONTS` decides which:

| Value | Effect |
|---|---|
| empty, `Default` | the selection of the installed version, otherwise all |
| `All`, `None` | all fonts or none |
| `Recommended` | about 30 popular families (`packaging\fonts\fonts-recommended.json`) |
| `Sans,Serif,Display,Script,Mono,Decorative,Historic` | these groups |
| `Open Sans,Lora` | these families (any mix with groups, separated by `,` or `;`) |
| `@C:\path\fonts.txt` | one entry per line |

Fonts that are already present on the computer from another source are left alone; fonts installed by
the old setup are taken over. Uninstalling removes exactly what the MSI installed. Changing the selection
later: **Settings › Apps › TANGENTA › Change**, tab **Fonts**.

**Templates.** The MSI carries the templates in German, English, French and Italian, but installs only
the languages in the property `TEMPLATELANG` and the categories in `TEMPLATECATS`:

| Value | Effect |
|---|---|
| `TEMPLATELANG` empty (default) | on an update the languages of the installed version; otherwise the display language of Windows: German `de`, French `fr`, Italian `it`, any other language `en` |
| `TEMPLATELANG=de`, `de,fr`, `All`, `None` | these languages |
| `TEMPLATECATS` empty (default), `All` | all categories (on an update the previous ones) |
| `TEMPLATECATS=Flyers,Business-Cards` | these categories (English folder names) |

The display language is that of the user who runs the installation (`GetUserDefaultUILanguage`, read by
the custom action `DetectTemplateLanguage` from `tangenta-msi.dll`, before `CostFinalize`). If the
installation runs as SYSTEM, for example from Intune or a GPO, set `TEMPLATELANG` explicitly. The four
language versions of a template contain the same images; every template group gets its own cabinet so
that the compression stores them only once (227 instead of 445 MB, measured 07.12.2026).

**Build number.** The fourth field of `FILEVERSION`/`PRODUCTVERSION` of every own binary (`tangenta.exe`,
`tangenta-thumbs.dll`, `tangenta-setup.exe`, `tangenta-setup-helper.exe`, the stub, `tangenta-msi.dll`) is a build
number, a continuous count since TANGENTA began (ROKA 18.12.2026), in this order: `-DVEK_BUILD_NUMBER=<n>`, else the
file `BUILD_NUMBER` in the source root (written for the GitHub snapshot, whose history is squashed), else
`git rev-list --count HEAD`, else 0 (0..65535; CMake configures again when HEAD moves). It is shown as «Version 0.95 ·
Build 673» in the splash and the setup header, «TANGENTA 0.95 Build 673» in **About** and `tangenta --version`
(`src/core/BuildInfo.h`, `<build>/generated/tangenta-build.h`, `VEK_RC_BUILD` in `tangenta-version-rc.h`). The MSI
`ProductVersion` and the **Apps** `DisplayVersion` stay `0.95` (the setup compares them). Without it Windows
Installer keeps the files of an older build of the same version on an update («Won't Overwrite; Existing file is of an
equal version», VM test 18.12.2026). The MSI stores it as `HKLM\Software\TANGENTA` `Build`, the setup manifest as
`build`; a different build of the same version is **Update** in the setup, not **Change** (`MajorUpgrade` with
`AllowSameVersionUpgrades`).

**Program languages.** Each language pack of the program (`lang\<code>.rcc` with translation and help:
`en`, `fr`, `it`, `es`, `pt`, `zh`, about 6 MB together) is a component of its own; the property `UILANG`
chooses them, independently of the template languages (Biel: program in French, templates in German and
French). `lang\de.rcc` (German is the source language and the fallback of the help) and
`lang\help-images.rcc` are always installed.

| Value | Effect |
|---|---|
| `UILANG` empty (default) | on an update or **Change** the languages of the installed version (`HKLM\Software\TANGENTA` `UiLanguages`); otherwise `All` |
| `UILANG=All` | all languages |
| `UILANG=en,fr`, `de,fr` | German and these languages |
| `UILANG=None` or `de` | German only |

The custom action `NormalizeSelection` (`tangenta-msi.dll`, before `CostFinalize`) turns the value into
`UILANGLIST`/`UILANGALL` for the component conditions and stores the choice as `UiLanguages`. If the
chosen language of a user is no longer installed, TANGENTA falls back to the display language of Windows
if installed, else English if installed, else German, without an error message; the language menu and
the options list only the installed languages.

**AI models in the MSI.** The property `MODELS` chooses which models the standalone MSI installs:
`All` (default), `None` or groups `Drawing` (line art, sketch and depth), `Matting` (Remove background),
`Upscale` (Increase resolution with AI, Real-ESRGAN, license in `packaging/LICENSE-RealESRGAN.txt`) … (`Drawing,Matting`).
The groups and all models come from `src\core\Matting.cpp`, new models appear by themselves. The style transfer
models are always installed.

**Other MSI properties:** `INSTALLFOLDER`, `DESKTOPSHORTCUT=1`, `ASSOCIATE=0` (do not associate `.vek`
and `.vte`), `UPDATECHECK=1|0` and `DIRECTML=1|0` (both below).

**Update check (decision 16.12.2026).** TANGENTA looks for new versions only with consent. The setup shows
«Check for new versions automatically» on its options page (default yes, with the note that only the program version
goes to api.github.com); the MSI takes `UPDATECHECK=1|0` (default `1`, on an upgrade the previous choice). Both store
it as `UpdateCheck` in `HKLM\Software\TANGENTA`, next to `DefaultPerspective`/`AskPerspective`; TANGENTA takes it as
the default of `ws/general/updateCheck` and does not ask. Without that value (portable, macOS, Linux, or installed
before 0.96) TANGENTA asks once after the start: «Automatically check for new versions? Yes / No»
(`src/app/UpdateCheck.h`). On macOS and Linux an administrator can preset `UpdateCheck = 0|1` in the system
configuration file (`/Library/Preferences/ch.tangenta.Tangenta.plist`, `/etc/tangenta/tangenta.ini`, as for the
perspective).

**DirectML (decisions 16.12. and 18.12.2026).** The offline setup carries `DirectML.dll` 1.15.4 and its `LICENSE.txt`
in its payload (`directml/`, taken by `package-windows.ps1` from the fixed NuGet entry and checked with `dllSha256` and
`licenseSha256`; signing is now done with SSL.com). Everything else stays as described here: `DirectML.dll` (Microsoft
DirectML license, not open source, so not in the MSI's program folder; its license §3e does not allow offering it on its own from our server, and
the inbox `DirectML.dll` of Windows 11, even 24H2/25H2, is 1.8 and too old) comes from the fixed nuget.org address of
`Microsoft.AI.DirectML` 1.15.4. Address, entry name, sizes and SHA-256 of the DLL and of `LICENSE.txt` are in
`packaging/third-party-downloads.json` (entry `directml`); CMake generates `<build>/generated/directml-source.h` from
it for TANGENTA, the setup and `tangenta-msi.dll`. The download reads only the central directory and the DLL entry
with HTTP range requests (about 9 MB instead of 202 MB, `src/core/ZipRange.h`), falls back to the whole package if the
server ignores ranges, checks size and SHA-256 and puts `DirectML.dll` and `DirectML-LICENSE.txt` next to
`onnxruntime.dll`. `onnxruntime.dll` loads `DirectML.dll` only on demand (delay load), so without it the models run
with WebGPU or on the processor.

| Where | When | How |
|---|---|---|
| Setup | graphics card present (online and offline setup); announced in the summary and in the **Models** tab (can be switched off) | `SetupWorker::placeDirectMl` after the MSI: offline copied from the payload, online downloaded; failures do not stop the installation; silently `DIRECTML=0` |
| Setup, update and **Change** | `DirectML.dll` already in the target folder, also without a detected graphics card | stays: the setup keeps the box ticked, saves the DLL before the MSI (an older MSI with the DLL as a component removes it) and puts it back afterwards; only unticking (or `DIRECTML=0`) removes it |
| MSI | `DIRECTML=1` (default), only with a hardware graphics card | custom action `DownloadDirectML` in `tangenta-msi.dll` (WinHTTP, deferred, `Return="ignore"`); the setup passes `DIRECTML=0` and downloads itself |
| TANGENTA | DLL missing (offline setup, MSI without network, portable) and «Graphics card for AI models» is not «Processor»: once, at the first model run on a card | asks with source, size and license, downloads into `%LOCALAPPDATA%\Tangenta\Tangenta\directml` (`VEK_DIRECTML_DIR`) and loads it before ONNX Runtime (`src/app/DirectMlOffer.h`) |

Uninstalling removes the downloaded `DirectML.dll` and its license file (custom action `RemoveDownloadedModels`).

The setup takes the same properties on its command line and passes any other `PROPERTY=value` on to
the MSI:

| Switch | Effect |
|---|---|
| `/quiet` | no user interface (asks once for administrator rights unless already elevated) |
| `/passive` | only the progress page |
| `/lang 1033` | language (1031 de, 1033 en, 1036 fr, 1040 it, 3082 es, 2070 pt, 2052 zh) |
| `--modify`, `--repair`, `--uninstall` | start with this maintenance action |
| `InstallFolder=…`, `DesktopShortcut=1` | as `INSTALLFOLDER`, `DESKTOPSHORTCUT` (silent default 0; with the user interface the desktop shortcut is preselected on a new installation) |
| `InstallDrawingModels=0`, `InstallMattingModel=0`, `Install<Group>Models=0`, `MODELS=…` | leave out models |
| `FONTS=…`, `TemplateLang=…`, `UiLang=…`, `TEMPLATECATS=…`, `ASSOCIATE=0` | as for the MSI (`UiLang` = `UILANG`; typical: all program languages) |
| `UPDATECHECK=0` | TANGENTA does not check for new versions automatically (default `1`, on an upgrade the previous choice); passed to the MSI |
| `DIRECTML=0` | do not download `DirectML.dll` from nuget.org (default `1` with a graphics card); the setup downloads it itself and passes `DIRECTML=0` to the MSI |
| `KEEPSETUP=0` | do not keep the setup copy (default `1`); **Change** then asks for the setup or downloads it |
| `SETUPURL=https://…` | where **Change** without a copy downloads the setup (default: GitHub release of the version) |

```mermaid
flowchart LR
    b[Release build] --> d[build/dist/TANGENTA<br/>windeployqt]
    f[(fonts-cache<br/>model cache)] --> w
    t[packaging/templates] --> w
    d --> w[*.wxs<br/>generated from the folder]
    w --> m[TANGENTA-x.y-x64.msi<br/>with AI models]
    w --> m0[MSI without models]
    m0 --> s[TANGENTA-x.y-x64-setup.exe<br/>stub + tangenta-setup + MSI]
    m0 --> so[TANGENTA-x.y-x64-setup-offline.exe<br/>models built in]
```

**Silent installation**, for example via GPO, Intune or a script:

| Task | Command |
|---|---|
| Setup, silent | `TANGENTA-0.95-x64-setup.exe /quiet` |
| Setup with progress page, no questions | `TANGENTA-0.95-x64-setup.exe /passive` |
| Target folder and desktop shortcut | `TANGENTA-0.95-x64-setup.exe /quiet InstallFolder="D:\Programs\TANGENTA" DesktopShortcut=1` |
| Without downloading the AI models | `TANGENTA-0.95-x64-setup.exe /quiet MODELS=None` |
| Only the recommended fonts | `TANGENTA-0.95-x64-setup.exe /quiet FONTS=Recommended` |
| Templates in all languages | `TANGENTA-0.95-x64-setup.exe /quiet TemplateLang=All` |
| Program in German and French only, German and French templates | `TANGENTA-0.95-x64-setup.exe /quiet UiLang=fr TemplateLang=de,fr` |
| Without keeping the setup copy | `TANGENTA-0.95-x64-setup.exe /quiet KEEPSETUP=0` |
| Uninstall | `"%ProgramData%\TANGENTA-Setup\TANGENTA-0.95-x64-setup.exe" --uninstall --quiet` |
| Uninstall without setup copy | `MsiExec.exe /X{ProductCode} /qn` (`QuietUninstallString` of the **Apps** entry) |
| MSI, silent | `msiexec /i TANGENTA-0.95-x64.msi /qn` |
| MSI with target folder | `msiexec /i TANGENTA-0.95-x64.msi /qn INSTALLFOLDER="D:\Programs\TANGENTA" DESKTOPSHORTCUT=1` |
| MSI without AI models | `msiexec /i TANGENTA-0.95-x64.msi /qn MODELS=None` |
| MSI without fonts | `msiexec /i TANGENTA-0.95-x64.msi /qn FONTS=None` |
| MSI without update check and without download from nuget.org | `msiexec /i TANGENTA-0.95-x64.msi /qn UPDATECHECK=0 DIRECTML=0` |
| MSI with French and Italian templates | `msiexec /i TANGENTA-0.95-x64.msi /qn TEMPLATELANG=fr,it` |
| MSI with the program in German and English only | `msiexec /i TANGENTA-0.95-x64.msi /qn UILANG=en` |
| MSI with log file | `msiexec /i TANGENTA-0.95-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Remove MSI | `msiexec /x TANGENTA-0.95-x64.msi /qn` |

Exit codes as Windows Installer: 0 success, 3010 restart needed, 1602 cancelled, 1603 failure, 1638 a
newer version is installed, 1639 invalid command line.

All packages install for all users to `C:\Program Files\TANGENTA`. This requires administrator rights.
They create a start menu entry, associate `.vek` drawings and `.vte` templates with TANGENTA, show
preview images of both in Explorer, as thumbnails and in the preview pane (`tangenta-thumbs.dll`),
list TANGENTA under **Open with** for the vector formats it imports and register the link protocol
`tangenta:`. A newer version replaces an older one.

**On GitHub and code signing.** `.github/workflows/windows.yml` builds the same packages on a GitHub-hosted
Windows runner (tags `v*`, branches `ci/**`, by hand), runs `tst_core` and uploads the artifact
`TANGENTA-windows`. Qt and MinGW come from aqtinstall (`VEK_QT_ROOT`, also understood by `build-windows.ps1`
and `package-windows.ps1` as `-QtRoot`). The workflow builds the graphics card version without `DirectML.dll`
(variable or input `TANGENTA_AI` = `gpu`, default) or with `-CpuOnlyAi` (`cpu`); it never bundles `DirectML.dll`,
because it is not open source (see "DirectML" above). Signing through the SignPath Foundation is off until the
repository variable `SIGNPATH_ENABLED` is `true`; then `package-windows.ps1 -Stage Binaries` hands the own program
files to a first signing request and `-SignedBinaries <folder>` builds MSI and setups with the signed files, which a
second request signs. Details: `packaging/windows/signpath/README.md`.

### 5.3 Linux: .deb for Debian and Ubuntu

The packages are built in containers. That way every system gets a matching package, no matter which
Linux you build on. You need Podman (or Docker) and the fonts and models in `build/extras` (5.1):

```sh
sudo apt install podman
make packages                      # all: debian12 debian13 ubuntu24.04 ubuntu26.04
make packages DEB_TARGETS=debian12 # just one
```

`make packages` calls `packaging/linux/package-linux.sh`; you can also call it directly with the
systems as arguments. It builds the systems one after the other; to build all .deb and .rpm packages
at the same time, use `package-all.sh` (5.4). Result in `build/packages`:

| File | Contents |
|---|---|
| `tangenta_<version>-1~<system>_amd64.deb` | the program with its own Qt, one per system, for example `tangenta_0.94-1~debian12_amd64.deb` |
| `tangenta-templates-<language>_<version>-1_all.deb` | templates of one language in `/usr/share/tangenta/vorlagen/<language>`, for `de`, `en`, `fr` and `it` |
| `tangenta-templates_<version>-1_all.deb` | empty transitional package for updates from 0.94 (see below) |
| `tangenta-fonts_<version>-1_all.deb` | fonts in `/usr/share/fonts/truetype/tangenta` |
| `tangenta-models_<version>-1_all.deb` | AI models in `/usr/share/tangenta/models` |

The `_all` packages are the same for all systems and are built only once per version (only if they are
not yet in `build/packages`). `tangenta` recommends the fonts, the models and templates in one language:
from a package source, `apt install tangenta` installs them as well, `--no-install-recommends` installs
only the program. apt cannot choose a package by the system language, so the recommendation is
`tangenta-templates-en | tangenta-templates-de | tangenta-templates-fr | tangenta-templates-it | tangenta-templates`: without
a choice apt takes English (as TANGENTA itself falls back to English); a language that is already
installed or named on the command line is enough (`apt install tangenta tangenta-templates-fr`).
Several languages can be installed side by side. The Liberation fonts are not in `tangenta-fonts`; it
depends on the distribution's `fonts-liberation` instead.

Up to 0.94 there was one package `tangenta-templates` with the German templates and without a language
level. From 0.95 on, `tangenta-templates` is an empty transitional package that depends on
`tangenta-templates-de | -en | -fr | -it`: an update (`apt upgrade`) replaces the old package with it and
installs the German templates, as before; afterwards it can be removed. For this, `tangenta` lists
`tangenta-templates` as the last alternative of its recommendation; otherwise apt would install the English
templates for the recommendation first, and the transitional package would be content with them. The language packages declare
`Breaks: tangenta-templates (<< 0.95)`, so installing one of them removes or updates the old package and
its folders without a language level disappear (they share no files, so no `Replaces` is needed).

`package-linux.sh` first builds the three `_all` packages if they are missing (`build-deb.sh --extras`).
Then, for each system, it starts a container from the system's **builder image** and runs
`build-deb.sh` in it, which performs the following steps:

1. The compiler and libraries are already in the builder image. `packaging/linux/build-deps.sh`
   installs them once per system; the image is kept as `localhost/tangenta-builder:<system>-<checksum>`
   (more in 5.4, "Caches"). In a plain distribution image, `build-deb.sh` runs `build-deps.sh` itself.
2. It fetches Qt 6.10.3 with aqtinstall. Qt is then kept in `~/.cache/tangenta-pkg` (another folder:
   variable `TANGENTA_CACHE`) and shared by all containers. The TIFF plugin is built once per system
   from the Qt sources, with libtiff built in.
3. It builds TANGENTA with ccache and runs **all tests**, four test programs at the same time
   (`ctest -j4`; under `package-all.sh` one after the other, see 5.4). On Linux, every test program
   gets its own home, settings, data, cache and temp folders in the build folder
   (`test-home/<test>`), so the programs cannot disturb each other's settings and files.
4. It copies the required Qt libraries and plugins to `/opt/tangenta`, adds ONNX Runtime 1.32.0 with
   its WebGPU plugin 0.6.0 (`libonnxruntime_providers_webgpu.so`, AI models on the graphics card over
   Vulkan; the package recommends `libvulkan1`) and sets the runtime paths with `patchelf`. The style transfer models go to `/usr/share/tangenta/models`.
5. `dpkg-shlibdeps` determines the package dependencies; the script generates the control file and
   maintainer scripts.

Afterwards a second container, started from the **plain distribution image** (not the builder image,
so that a missing dependency still shows), installs the program together with the three extra
packages and checks that all libraries are present, that the models, templates and fonts are in place,
that removing `tangenta-fonts` removes the fonts again and that the program starts. The output of both
containers is kept in `build/packages/build-<system>.log` and `install-<system>.log`.
`package-linux.sh --extras`, `--build <system>` and `--trial <system>` run just one of these parts.

```mermaid
flowchart LR
    c1[Builder image<br/>debian12] --> d1[tangenta_x.y-1~debian12_amd64.deb]
    c2[Builder image<br/>debian13] --> d2[…~debian13…]
    c3[Builder image<br/>ubuntu24.04] --> d3[…~ubuntu24.04…]
    c4[Builder image<br/>ubuntu26.04] --> d4[…~ubuntu26.04…]
    c1 --> a[tangenta-templates-de/en/fr/it · tangenta-fonts<br/>tangenta-models _all.deb]
    q[(~/.cache/tangenta-pkg<br/>Qt · ccache)] -.-> c1 & c2 & c3 & c4
    d1 & d2 & d3 & d4 --> p[Test installation<br/>in a fresh debian/ubuntu image each]
```

Install and remove:

```sh
sudo apt install ./tangenta_0.95-1~debian12_amd64.deb ./tangenta-templates-de_0.95-1_all.deb \
     ./tangenta-fonts_0.95-1_all.deb ./tangenta-models_0.95-1_all.deb
sudo apt remove tangenta tangenta-templates-de tangenta-fonts tangenta-models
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
directly (or `package-all.sh`, below, for all .deb and .rpm packages at once):

```sh
bash packaging/linux/package-rpm.sh              # all: fedora43 el9 el10 tumbleweed leap16
bash packaging/linux/package-rpm.sh fedora43 el9 # only these
```

As with `package-linux.sh`, the switches `--extras`, `--build <target>` and `--trial <target>` run just
one part.

| Target | Container image | Package |
|---|---|---|
| `fedora43` | Fedora 43 | `tangenta-<version>-1.fc43.x86_64.rpm` |
| `el9` | AlmaLinux 9 | `tangenta-<version>-1.el9.x86_64.rpm` (also for Rocky Linux and RHEL 9) |
| `el10` | AlmaLinux 10, x86-64-v2 edition | `tangenta-<version>-1.el10.x86_64.rpm` (also for Rocky Linux and RHEL 10) |
| `tumbleweed` | openSUSE Tumbleweed | `tangenta-<version>-1.suse.tw.x86_64.rpm` |
| `leap16` | openSUSE Leap 16.0 | `tangenta-<version>-1.suse.lp160.x86_64.rpm` |

In addition, once per version for all targets: `tangenta-templates-<language>-<version>-1.noarch.rpm`
for `de`, `en`, `fr` and `it` (templates in `/usr/share/tangenta/vorlagen/<language>`),
`tangenta-fonts-<version>-1.noarch.rpm` (fonts in `/usr/share/fonts/tangenta`) and
`tangenta-models-<version>-1.noarch.rpm`. `tangenta` recommends the fonts and the models: dnf and
zypper install them along, except with `--setopt=install_weak_deps=False` or `--no-recommends`.
The templates come through the language packages themselves: each has
`Supplements: (tangenta and langpacks-<language>)` and `Provides: locale(tangenta:<language>)`, and
`tangenta-templates-en` also `Supplements: (tangenta unless (langpacks-de or langpacks-fr or langpacks-it))`.
dnf (Fedora, AlmaLinux, Rocky, RHEL) installs the templates of every language whose `langpacks-<language>`
is installed and nothing else; without a German, French or Italian langpack it installs the English ones.
`tangenta` itself has no template recommendation: with `(en or de or fr or it)` libsolv picked German, and
an `if … else` chain in `Recommends` made dnf install `langpacks-de` as well (tested 08.12.2026 with
stand-in packages in Fedora 43 and AlmaLinux 9: none → en; langpacks-de → de only; de + en → both).
zypper (openSUSE) installs the templates of the system languages (`zypper locales`) and, as openSUSE has no
`langpacks-*` packages, the English ones as well (tested on 07.12.2026 in a Tumbleweed container).
`tangenta-templates-de` replaces the package `tangenta-templates` of 0.94 (German templates without a
language level) with `Obsoletes`/`Provides`, so an update (`dnf upgrade`, `zypper update`) keeps the
German templates in their new place. Only this one package may replace it, otherwise an update would
install all four.

Inside the container, `packaging/linux/build-rpm.sh` works like `build-deb.sh`: compiler and libraries
from the builder image, Qt 6.10.3 from the shared cache, TIFF plugin, build with ccache and **all
tests**, Qt and ONNX Runtime to `/opt/tangenta`. A few differences:

- On `el9`, GCC 11 is too old for TANGENTA; the script uses `gcc-toolset-14`. On `el9` and `el10`,
  `patchelf` comes from PyPI because it is only available in EPEL.
- The packages are made with `rpmbuild` from a generated `.spec` file, without a source package.
  The payload is compressed with zstd level 19 as before, from rpm 4.17 on with several threads
  (`w19T<threads>.zstdio`, variable `TANGENTA_ZSTD_THREADS`); the format is the same, every rpm from
  4.14 on reads it. rpm 4.16 (`el9`) does not know the thread setting and would read `w19T4` as
  level 4, so `el9` keeps the single-threaded `w19.zstdio`.
- The bundled libraries (Qt, ICU, ONNX Runtime) do not appear as dependencies, and nothing under
  `/opt/tangenta` is offered to other packages. The script checks both.
- The AlmaLinux 10 standard image needs a processor with x86-64-v3; the script therefore uses the
  x86-64-v2 edition. The package is plain x86_64 and runs on both.

The test installation in a fresh container checks the same as for .deb (with `dnf` or `zypper`;
the packages are not signed, so zypper gets `--allow-unsigned-rpm`).

Install and remove, for example on Fedora:

```sh
sudo dnf install ./tangenta-0.95-1.fc43.x86_64.rpm ./tangenta-templates-de-0.95-1.noarch.rpm \
     ./tangenta-fonts-0.95-1.noarch.rpm ./tangenta-models-0.95-1.noarch.rpm
sudo dnf remove tangenta tangenta-templates-de tangenta-fonts tangenta-models
```

On openSUSE use `sudo zypper install` and `sudo zypper remove` with the same arguments. Contents and
`/etc/tangenta` are the same as in the .deb packages.

**All Linux packages at once.** `packaging/linux/package-all.sh` builds and checks all nine systems
(4 × .deb, 5 × .rpm) side by side, with the same steps and checks as `package-linux.sh` and
`package-rpm.sh`:

```sh
bash packaging/linux/package-all.sh                 # all nine
bash packaging/linux/package-all.sh debian12 el9    # only these
```

1. In the background it creates the builder images that are missing (four at a time) and builds the
   three `_all.deb` and the three `noarch.rpm` extra packages, once each and only if they are missing.
2. For each system it builds and tests the program in the builder image (`--build`) and then, as soon
   as the extra packages are ready, runs the test installation in the plain distribution image
   (`--trial`). A new system starts as long as fewer than three systems are compiling
   (`TANGENTA_COMPILING`) and fewer than nine are running (`TANGENTA_PARALLEL`): while the next
   systems compile, the first ones run their tests and test installations. At the end of its build
   each system often compiles only `tst_tools.cpp` (several minutes on one core); when the load is
   below half the cores and no system has started for two minutes, the next one starts anyway. With a
   full ccache, compiling takes half a minute, so practically all systems run at the same time.
3. All containers together run at most as many compilers as the computer has cores (variable
   `TANGENTA_SLOTS`): every compiler call first takes one of these places
   (`packaging/linux/compile-slot.py`, lock files in `~/.cache/tangenta-pkg/slots`). That way the
   containers share the processor without overloading it or the memory.
4. The tests run as in the old two-strand chain: within a system one test program after the other,
   and at most two systems testing at the same time (variables `TANGENTA_TEST_JOBS=1`,
   `TANGENTA_TEST_SLOTS=2`, lock files in `slots-test`). They also have priority: Linux first shares
   the processor between sessions ("autogroup") and only then by `nice`, and every container is a
   session of its own; so `packaging/linux/prio.py` starts compiling in a session of its own with
   priority 19 and the tests in one with priority 0, while the rest of each container, the test
   installations and the builder images run with priority 10. The reason: `tst_tools` and
   `tst_render` use all cores for the 3D renderer, and two tests have time limits that
   `VEK_NO_TIMING` does not switch off: in `tst_release` a handle must follow the mouse within
   120 ms, in `tst_core` SuperTrace of a noisy photo must take less than 5 s. With `ctest -j4` next to
   the compilers of other systems these failed (132 ms, 146 ms, 5.9 s, 7.6 s), even with only one
   system testing. When `package-linux.sh` or `package-rpm.sh` run alone, the four test programs run
   in parallel (`ctest -j4`).
5. `/build` and `/tmp` of the build containers are in memory (`TANGENTA_TMPFS=1`), so several build
   folders at the same time take no disk space.
6. At the end it checks every log for `100% tests passed`, `Startprobe: läuft`,
   `Vorlagen: alle Sprachen vollständig` (every language package has as many templates as
   `packaging/templates/<language>`) and `tangenta-fonts entfernt: Schriften weg` and lists the
   packages. The exit code is 0 only if all systems passed.

Other settings: `TANGENTA_JOBS` (compilers per container, default: all cores) and
`TANGENTA_ZSTD_THREADS` (rpm compression threads, default 4).
`package-all.sh` stops at the start if less than 8 GB plus the expected space for packages and new
builder images is free.

The overview with the time per system is in `build/packages/package-all.log`; the detailed logs are
the same as before (`build-<system>.log`, `install-<system>.log`, plus `image-<system>.log` for the
builder images and `build-extras-deb.log`, `build-extras-rpm.log`).

**Caches.** Everything that makes the next run faster is kept outside the source folder:

| What | Where | Size | Renewed |
|---|---|---|---|
| Qt 6.10.3, TIFF plugins, ONNX Runtime | `~/.cache/tangenta-pkg` | 1.6 GB | when missing |
| ccache, one per system | `~/.cache/tangenta-pkg/ccache/<system>` | about 30 MB per system and version, at most `CCACHE_MAXSIZE` (1 GB) | automatically (oldest entries go first) |
| Builder images | Podman: `localhost/tangenta-builder:<system>-<checksum>` | 0.7–1.0 GB per system on top of the distribution image | when `build-deps.sh` or the distribution image changes, or after 7 days (`TANGENTA_BUILDER_MAX_DAYS`); the old image is deleted |
| Ninja build log, one per system | `~/.cache/tangenta-pkg/ninja-log/<system>` | < 1 MB | every build; Ninja 1.12 and newer use the durations to start the longest files first |

To start from scratch, delete the ccache folder and the builder images
(`podman rmi $(podman images -q localhost/tangenta-builder)`). Without ccache: `TANGENTA_CCACHE=0`.

**Times**, measured on 07.12.2026 with version 0.95 on the build VM (16 vCPU under KVM with about
10 % steal time, 46 GB RAM):

| | Before: two strands, one system after the other | `package-all.sh`, cold (no builder images, empty ccache) | `package-all.sh`, warm |
|---|---|---|---|
| All nine systems with tests and test installations | 2 h 36 min | 1 h 50 min | 41 min |
| One system, compiling | no ccache; about 13 min when alone | 26–48 min, three or four systems sharing the processor | 1:10–1:40 min (ccache: 405 of 406 compiler calls hit) |
| One system, start to package ready | .rpm 27–32 min (fedora43 49 min with the noarch packages), .deb 20–30 min | 34–71 min | 11–37 min (most of it waiting for a test slot) |
| Test installation | part of the above | 1:00–2:05 min | 0:57–1:57 min |

The cold run is limited by compiling: one system needs about 140 CPU minutes (Release, `-O3`), all
nine about 21 CPU hours, that is at least 80–90 minutes on this machine however they are arranged.
Warm, the tests set the pace: one test program after the other per system and two systems at a time
(see 4. above), 7–9 minutes per system. During both runs at least 10 GB of disk space stayed free.

**GitHub Actions.** The workflow `.github/workflows/linux.yml` ("Linux") builds the same packages on GitHub with
the same scripts, so no build machine is needed. It starts on pushes to `ci/**`, on tags `v*` and by hand
(Actions, Linux, Run workflow: `tests` = `core` or `all`, `targets` = `alle` or a list such as `debian12 el9`).
One job loads Qt once (aqtinstall, cached), one job builds the extra packages once (templates, fonts, models;
`prepare-extras.sh` takes them from the repository and the model addresses in `src/core/Matting.cpp`), and one
job per system builds its package with Docker, runs the tests, installs the package in a fresh base image and
uploads it as artifact `tangenta-linux-<system>` with `SHA256SUMS` (the extra packages: `tangenta-linux-zusatzpakete`).
ccache, the Qt build times and the TIFF plugin are cached per system. Environment variables for the scripts, also
usable on the build machine: `TANGENTA_ENGINE` (`docker` or `podman`) and `TANGENTA_TESTS` (`full`: all tests must
pass, the default; `core`: only `tst_core`; `all`: `tst_core` must pass, the others are only reported in the log
as "Bericht übrige Tests"). A failing system does not stop the others. Flatpak (5.5) is not built on GitHub.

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

Inside the Flatpak, the templates of all four languages are in `/app/share/tangenta/vorlagen/<language>`
and the fonts in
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
| Templates | `/Library/Application Support/Tangenta/Vorlagen/<language>` (global template folder, all four languages) |
| Fonts | `/Library/Fonts/TANGENTA` (for all programs) |
| AI models | `/Library/Application Support/Tangenta/models` |

An installer package does not remove files of an older version by itself. Before it installs the
templates, the part "Templates" therefore deletes the templates its previous version installed (as
listed by `pkgutil --files ch.tangenta.vorlagen`; up to 0.94 they had no language level); files added
by the IT stay.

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
