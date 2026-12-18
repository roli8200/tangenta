# 入门

本章带您从安装一直到保存第一幅绘图：安装 TANGENTA、创建文档、绘制形状、保存、重新打开以及撤销操作步骤。

## 安装

安装包可在下载页面（https://tangenta.ch/download.html）和 GitHub（https://github.com/roli8200/tangenta/releases/latest）上获取。在下面的示例中，`0.96` 代表版本号；请使用您所下载文件的版本号。

在每个系统上，TANGENTA 都附带三个附加组件，您可以选择安装或不安装：

| 附加组件 | 内容 |
|---|---|
| 模板 | 156 个用于传单、卡片、日历、信函等的模板，每个都有德语、英语、法语和意大利语版本；您可以安装一种或多种语言（参见[模板](12-dateien.md#templates)） |
| 字体 | 226 个模板所使用的免费字体系列；在 Windows 上，您在安装程序中就已选择字体，安装程序会直接将其安装到 Windows 中 |
| AI 模型 | 用于“抠图”、绘图风格和“用 AI 提高分辨率”的模型；如果不安装，TANGENTA 会在首次使用时从互联网下载 |

风格迁移始终是程序的一部分。

### Windows 10 和 11 {#setup-windows}

| 文件 | 用途 |
|---|---|
| `TANGENTA-0.96-x64-setup.exe` | 带向导的安装程序；在安装过程中下载 AI 模型 |
| `TANGENTA-0.96-x64-setup-offline.exe` | 同上，但已内置 AI 模型，无需联网 |
| `TANGENTA-0.96-x64.msi` | 网络分发，例如通过 GPO、Intune 或脚本；包含 AI 模型 |

1. 下载 `TANGENTA-0.96-x64-setup.exe`，然后双击该文件。
2. 按照安装程序的各个页面操作（见下文）。开始安装时，Windows 会询问一次管理员权限。
3. 在最后保持 **启动 TANGENTA** 处于勾选状态，或者稍后从“开始”菜单启动 TANGENTA。

安装包目前尚未签名。如果 Windows 显示“Windows 已保护你的电脑”消息，请单击 **更多信息**，然后单击 **仍要运行**。

安装程序会将 `.vek` 绘图和 `.vte` 模板与 TANGENTA 关联。资源管理器以 **缩略图** 形式并在 **预览窗格**（在资源管理器中按 `Alt+P`）中显示这两种文件，因此无需打开就能认出一幅绘图。

#### 安装程序的各个页面

1. **许可证：** TANGENTA 是依据 GNU General Public License 第 3 版发布的自由软件。您可以出于任何目的使用、分发和修改本程序。勾选 **我已阅读许可条款**，然后单击 **下一步**。您无需接受任何条款：GPL 只规定在什么条件下可以分发和修改 TANGENTA。
2. **您希望如何安装 TANGENTA？** 选择 **典型安装**（推荐）或 **自定义安装…**。下方显示程序、AI 模型、字体和模板需要多少空间，以及驱动器上还有多少可用空间。
3. **自定义安装**（仅在选择时出现）：**AI 模型**、**字体** 和 **语言和模板** 选项卡，见下文。
4. **目标文件夹和选项：** **安装到：**（默认为 `C:\Program Files\TANGENTA`，**浏览…** 可选择其他文件夹）、**桌面快捷方式**、**用 TANGENTA 打开绘图 (.vek) 和模板 (.vte)**、**保留安装文件以便日后更改**（附有以 MB 为单位的大小，见下文）以及 **自动检查新版本**（默认开启，见 [新版本](#setup-updatecheck)）。
5. **安装：** 一组幻灯片展示 TANGENTA 的功能；您可以用下方的圆点自行翻页。再下方显示当前正在安装的文件（“正在安装：…”“正在安装字体：…”“正在下载：…”）以及带百分比的进度条。**取消** 会撤销所有更改。
6. **完成：** **启动 TANGENTA** 以您的普通权限启动程序，**观看视频教程** 打开教程。

**典型安装** 包括：

| 部分 | 安装的内容 |
|---|---|
| 程序 | 安装到 `C:\Program Files\TANGENTA` |
| AI 模型 | 全部；安装程序在安装过程中下载它们（“offline”安装程序自带这些模型），并通过校验和检查每个文件 |
| 字体 | 全部 226 个字体系列，安装到 Windows（`C:\Windows\Fonts`），可供所有程序使用，例如也可在 Word 中使用 |
| 模板 | 采用 Windows 的显示语言：德语、法语或意大利语，其他任何语言则为英语；为所有用户安装到 `C:\ProgramData\Tangenta\Vorlagen` |
| 用于显卡的 DirectML | 仅限有显卡时：安装程序从 nuget.org 下载 Microsoft 的 `DirectML.dll`（约 9 MB），见 [DirectML](#setup-directml) |

#### 自定义安装：AI 模型、字体、模板 {#setup-custom}

每个选项卡底部都有 **全选**、**全不选** 和 **推荐** 按钮。右下角显示所选内容在目标驱动器上需要多少空间以及还有多少可用空间。**重置**（左下角）恢复典型安装的选择；在 **更改** 时，则恢复当前已安装的选择。

| 选项卡 | 内容 | 推荐 |
|---|---|---|
| **AI 模型** | 每个 AI 模型及其 **模型**、**用途**、**许可证** 和 **大小**。这些模型在您的计算机上运行，不会发送任何数据。风格迁移“始终包含”。有显卡时，下方还会显示 **使用显卡：下载 Microsoft 的 DirectML**（见 [DirectML](#setup-directml)）。 | 所有模型 |
| **字体** | 按分组列出的字体系列（无衬线体、衬线体、标题与海报字体、手写与笔刷体、等宽与技术字体、装饰字体、历史字体）。每个名称都以其自身的字体显示；工具提示显示许可证和字形。**搜索…** 可查找字体系列。 | 所有分组中约 30 个常用字体系列 |
| **语言和模板** | 顶部为 **程序语言**（Deutsch 始终包含，另有 English、Français、Italiano、Español、Português、简体中文；合计约 6 MB），其下与之分开的是 **模板语言**（Deutsch、English、Français、Italiano）和 **类别**，带有数量和大小。两种语言选择相互独立，例如程序使用法语，模板使用德语和法语。 | 全部程序语言；模板为 Windows 的语言，所有类别 |

所选字体由安装程序安装到 Windows 中，可供所有程序使用。未选字体不会安装，也不会放入程序文件夹。如果您打开的模板使用了这样的字体，TANGENTA 会以相似的字体代替显示。已从其他来源安装在计算机上的字体，安装程序不会改动。卸载 TANGENTA 时，正好会移除安装程序所安装的那些字体。

#### 以后更改、修复或移除 {#setup-maintenance}

再次启动安装程序，或在 Windows 中选择 **设置 > 应用 > TANGENTA > 修改**。安装程序会识别现有安装并询问“您想执行什么操作？”：

| 选择 | 效果 |
|---|---|
| **更新到版本 …** | 仅在运行较新版本的安装程序时出现：以您当前的选择安装新版本 |
| **更改** | 添加或移除 AI 模型、字体和模板，选项卡与自定义安装相同；也可以在此更改“保留安装文件”选项 |
| **修复** | 恢复丢失或损坏的文件，包括字体。如果 Windows 正占用某个字体，安装程序会在最后提示：“使用 TANGENTA 之前请重新启动计算机。” |
| **移除** | 从计算机中移除 TANGENTA。您的绘图和设置将保留。 |

如果已安装更新的版本，安装程序会说明这一点，并且不做任何更改。

**保留安装文件以便日后更改：** 打开时（默认），安装程序会在 `C:\ProgramData\TANGENTA-Setup` 中保留自身的副本。关闭时可以节省这部分空间。此时：

- **移除** 始终可行，也可以通过 **设置 > 应用** 进行；Windows 为此不需要安装程序。
- **更改** 和 **修复** 需要已安装版本的安装程序。TANGENTA 会要求提供：选择 **选择安装文件…**（例如从“下载”文件夹中），或者让它下载。该文件会通过其校验和（SHA-256）进行检查；TANGENTA 会拒绝其他文件。

> **提示：** Windows 提供哪些字体，以后同样可以通过 **更改** 的 **字体** 选项卡更改。程序中的 **工具 > 安装字体…** 会通过 **打开安装程序** 直接转到那里。

#### 新版本 {#setup-updatecheck}

只有在您希望时，TANGENTA 才会自行检查新版本。安装程序在 **目标文件夹和选项** 页面上询问：**自动检查新版本**（默认开启）。开启后，TANGENTA 每次启动后都会向 GitHub（`api.github.com`）查询是否有更新的版本；只发送程序版本号。以后可在 **工具 > 选项 > 工作区 > 常规** 中更改（“启动时检查新版本”）。使用 MSI 时，用 `UPDATECHECK=0` 或 `1` 来选择。

如果没有做出这一选择（便携版、macOS、Linux 或 0.96 之前的安装），TANGENTA 会在首次启动后询问一次：“自动检查新版本？”，可选 **是** 和 **否**。在您回答之前，TANGENTA 不会检查。**帮助 > 检查新版本…** 始终可用。

#### 用于显卡的 DirectML {#setup-directml}

在 Windows 上，AI 模型使用 Microsoft 的 **DirectML** 运行最快。`DirectML.dll` 采用 Microsoft 的许可证，并非开源，因此不包含在安装包中。有显卡时，安装程序会在安装过程中从 nuget.org 的软件包“Microsoft.AI.DirectML” 1.15.4 下载它：只下载该文件本身（约 9 MB），按其校验和（SHA-256）核对，并连同 Microsoft 的许可证文本（`DirectML-LICENSE.txt`）一起放到程序旁边。如果下载失败，安装仍会继续。

没有 DirectML 时，模型使用显卡上的 **WebGPU** 或在处理器上运行。如果缺少 DirectML（“offline”安装程序、没有网络的 MSI），TANGENTA 会在首次使用显卡计算时提供一次下载，并事先说明要下载什么以及从哪里下载。MSI 在 `DIRECTML=1`（默认）时会自行下载 DirectML；`DIRECTML=0` 则不下载。卸载 TANGENTA 时，下载的文件也会被删除。

#### 面向管理员的静默安装 {#setup-silent}

| 任务 | 命令 |
|---|---|
| 安装程序，无提示 | `TANGENTA-0.96-x64-setup.exe /quiet` |
| 安装程序，仅显示进度 | `TANGENTA-0.96-x64-setup.exe /passive` |
| 目标文件夹和桌面快捷方式 | `TANGENTA-0.96-x64-setup.exe /quiet INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| 不含绘图模型和抠图模型 | `TANGENTA-0.96-x64-setup.exe /quiet InstallDrawingModels=0 InstallMattingModel=0` |
| 仅安装推荐的字体 | `TANGENTA-0.96-x64-setup.exe /quiet FONTS=Recommended` |
| 所有语言的模板 | `TANGENTA-0.96-x64-setup.exe /quiet TEMPLATELANG=All` |
| 程序仅含德语和法语，模板为德语和法语 | `TANGENTA-0.96-x64-setup.exe /quiet UILANG=fr TEMPLATELANG=de,fr` |
| 用于学校：“简单”，不询问 | `TANGENTA-0.96-x64-setup.exe /quiet PERSPECTIVE=Simple ASKPERSPECTIVE=0` |
| 卸载（安装程序） | `TANGENTA-0.96-x64-setup.exe /uninstall /quiet` |
| MSI，无提示 | `msiexec /i TANGENTA-0.96-x64.msi /qn` |
| MSI，指定目标文件夹 | `msiexec /i TANGENTA-0.96-x64.msi /qn INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| MSI，不含 AI 模型 | `msiexec /i TANGENTA-0.96-x64.msi /qn MODELS=None` |
| MSI，不检查新版本且不含 DirectML | `msiexec /i TANGENTA-0.96-x64.msi /qn UPDATECHECK=0 DIRECTML=0` |
| MSI，含法语和意大利语模板 | `msiexec /i TANGENTA-0.96-x64.msi /qn TEMPLATELANG=fr,it` |
| MSI，程序仅含德语和英语 | `msiexec /i TANGENTA-0.96-x64.msi /qn UILANG=en` |
| MSI，生成日志文件 | `msiexec /i TANGENTA-0.96-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| 卸载（MSI） | `msiexec /x TANGENTA-0.96-x64.msi /qn` |

安装程序的其他开关：`/lang 1033` 选择安装程序的语言（1031 德语、1033 英语、1036 法语、1040 意大利语、3082 西班牙语、2070 葡萄牙语、2052 中文）；`--modify`、`--repair` 和 `--uninstall` 直接以相应的选择启动。安装程序接受下表中的所有属性，并将其他任何 `属性=值` 原样传给 MSI。下表中的属性，安装程序也接受小写形式（`InstallFolder` = `INSTALLFOLDER`）；只有 MSI 才认识的属性请用大写。

| 属性 | 取值 | 默认值 |
|---|---|---|
| `INSTALLFOLDER` | 目标文件夹 | `C:\Program Files\TANGENTA` |
| `DESKTOPSHORTCUT` | `1` 在桌面上创建快捷方式 | `0` |
| `ASSOCIATE` | `0`：不将 `.vek` 和 `.vte` 与 TANGENTA 关联 | `1` |
| `FONTS` | `All`、`None`、`Recommended`（约 30 个常用字体系列）、分组 `Sans`、`Serif`、`Display`、`Script`、`Mono`、`Decorative`、`Historic`、字体系列名称（`Open Sans,Lora`，也可与分组混用，用 `,` 或 `;` 分隔）或 `@C:\路径\字体.txt`（每行一项） | 空或 `Default`：更新时保留之前的选择，否则为全部 |
| `MODELS` | `All`、`None` 或分组：`Drawing`（绘图、素描和深度）、`Matting`（抠图）、`Upscale`（用 AI 提高分辨率），也可组合，例如 `Drawing,Matting`。风格迁移始终包含。使用安装程序时也可以用 `InstallDrawingModels=0`、`InstallMattingModel=0` 和 `InstallUpscaleModels=0`。 | `All` |
| `TEMPLATELANG` | `de`、`en`、`fr`、`it`、列表（例如 `de,fr`）、`All` 或 `None` | 空：更新时使用已安装版本的语言，否则使用 Windows 的显示语言（`de`、`fr`、`it`，其他任何语言均为 `en`） |
| `UILANG` | 程序语言：`en`、`fr`、`it`、`es`、`pt`、`zh`、列表（例如 `fr,it`）、`All` 或 `None`（仅德语）。德语始终包含：它是源语言，也是帮助的备用语言。与 `TEMPLATELANG` 相互独立。如果用户设置的语言缺失，TANGENTA 会使用 Windows 的语言启动，否则使用英语，再否则使用德语；**语言**菜单只显示已安装的语言。 | 空：更新时以及使用**更改**时保留原有选择，否则为 `All` |
| `TEMPLATECATS` | 用英文文件夹名称表示的类别，例如 `Flyers,Business-Cards,Calendars`；此外还有 Brochures、Cards、Clubs、Household、Invitations、Labels、Menus、Office、Posters、School、Social-Media 和 Vouchers-and-Certificates | 空或 `All`：全部（更新时为之前的类别） |
| `PERSPECTIVE` | `Simple`、`Advanced`、`Illustrator` 或 `InDesign`：尚未使用过任何界面模式的每个用户启动 TANGENTA 时所用的界面模式（参见[两种工作方式](21-einfach.md#simple-perspectives)和[面向转换用户](21-einfach.md#perspective-adobe)） | 空：无预设 |
| `ASKPERSPECTIVE` | `0` 或 `1`：“新建和打开文档时询问界面模式”的默认设置 | 空：询问 |
| `UPDATECHECK` | `1` 或 `0`：TANGENTA 启动后自动检查新版本（只向 `api.github.com` 发送程序版本号）或不检查；TANGENTA 之后不再询问（见 [新版本](#setup-updatecheck)） | `1`，更新时沿用之前的选择 |
| `DIRECTML` | `1` 或 `0`：是否从 nuget.org 下载用于显卡的 `DirectML.dll`（见 [DirectML](#setup-directml)）；仅限有显卡时，出错不会中止安装 | `1` |
| `KEEPSETUP` | 仅限安装程序：`0` 表示不保留安装程序的副本；此时 **更改** 会要求提供安装程序，或将其下载 | `1` |
| `SETUPURL` | 仅限安装程序：在没有保留副本时，**更改** 从哪个网址（`https://…`）下载安装程序，例如公司网络中自己的服务器 | 此版本在 GitHub 上的发布页面 |

所选的值保存在 `HKLM\Software\TANGENTA` 中（例如 `TemplateLanguages`、`UiLanguages`、`TemplateCategories`、`DefaultPerspective`、`AskPerspective`、`UpdateCheck`）。安装程序的日志位于 `C:\Windows\Logs\TANGENTA`。

> **注意：** 如果安装在系统账户下运行（Intune、组策略），则以该账户的语言为准，通常是安装 Windows 时所用的语言。因此请在这种情况下明确指定 `TEMPLATELANG`。从 0.94（模板尚无语言文件夹）更新时，会替换旧的附带模板；IT 部门另外放入的文件会保留。

### macOS 13 或更高版本

两个文件均可在搭载 Apple 芯片和 Intel 处理器的 Mac 上运行：

| 文件 | 用途 |
|---|---|
| `TANGENTA-0.96-macos.pkg` | 安装器；在 **自定** 下选择模板、字体和 AI 模型 |
| `TANGENTA-0.96-macos.dmg` | 仅含程序，拖入 **应用程序** 文件夹即可 |

使用 `.pkg` 时，双击该文件并按照安装器操作。使用 `.dmg` 时，打开磁盘映像，将 TANGENTA 拖入 **应用程序** 文件夹，然后从那里启动。

Mac 版目前尚未经过 Apple 公证。因此 macOS 在首次打开时会拒绝运行：

1. 打开 **系统设置 > 隐私与安全性**。
2. 向下滚动，在关于 TANGENTA 的提示旁单击 **仍要打开**。

您也可以在“终端”中移除隔离标记：

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

面向 IT 部门的静默安装（包含所有组件）：

```sh
sudo installer -pkg TANGENTA-0.96-macos.pkg -target /
```

**模板** 组件包含全部四种语言；TANGENTA 以界面语言显示模板。如需选择组件，请使用 `installer -showChoiceChangesXML -pkg TANGENTA-0.96-macos.pkg > choices.xml` 将组件写入文件，修改后使用 `-applyChoiceChangesXML choices.xml` 进行安装。字体安装到 `/Library/Fonts/TANGENTA`，模板和模型安装到 `/Library/Application Support/Tangenta`。

### Debian 和 Ubuntu

Debian 12、Debian 13、Ubuntu 24.04 和 Ubuntu 26.04 各有一个程序包，另外还有适用于所有这些系统的附加包：按语言划分的模板包（`tangenta-templates-de`、`tangenta-templates-en`、`tangenta-templates-fr`、`tangenta-templates-it`）、`tangenta-fonts` 和 `tangenta-models`。程序包中已包含 Qt 6.10。将这些包放在同一个文件夹中，然后在终端中安装，例如连同德语模板一起安装：

```sh
sudo apt install ./tangenta_0.96-1~debian13_amd64.deb ./tangenta-templates-de_0.96-1_all.deb \
     ./tangenta-fonts_0.96-1_all.deb ./tangenta-models_0.96-1_all.deb
```

不需要的附加组件可在命令中省略。可以同时安装多种模板语言；TANGENTA 以界面语言显示模板（否则显示英语模板）。卸载：`sudo apt remove tangenta tangenta-templates-de tangenta-fonts tangenta-models`

在 0.94 及更早的版本中，只有一个包含德语模板的 `tangenta-templates` 包。更新时（`apt upgrade`），同名的空过渡包会像以前一样安装德语模板；之后您可以将其卸载。

### Fedora、AlmaLinux、Rocky Linux、RHEL 和 openSUSE

Fedora 43（`fc43`）、AlmaLinux、Rocky Linux 和 RHEL 9 与 10（`el9`、`el10`）、openSUSE Tumbleweed（`suse.tw`）以及 openSUSE Leap 16（`suse.lp160`）各有一个程序包，另外还有与 Debian 相同的附加包（`tangenta-templates-de`、`-en`、`-fr`、`-it`、`tangenta-fonts`、`tangenta-models`）：

```sh
sudo dnf install ./tangenta-0.96-1.fc43.x86_64.rpm ./tangenta-templates-de-0.96-1.noarch.rpm \
     ./tangenta-fonts-0.96-1.noarch.rpm ./tangenta-models-0.96-1.noarch.rpm
```

在 openSUSE 上，对相同的文件使用 `sudo zypper install`。卸载：`sudo dnf remove tangenta` 或 `sudo zypper remove tangenta`（附加包同理）。

从软件源安装时，dnf 和 zypper 会自行选择模板语言：dnf 会为系统上已安装语言包（`langpacks-de` 等）的每种语言安装模板，zypper 则安装系统语言的模板，另外再加上英语模板。从 0.94 更新时，德语模板会保留在其新位置。

### 其他 Linux 系统（Flatpak）

适用于 Arch、Mint 以及所有其他支持 Flatpak 的系统。模板（全部四种语言）、字体和风格迁移已包含在包中；这些字体仅对 TANGENTA 可见。共有两个包，二选一安装：

| 文件 | 内容 |
|---|---|
| `TANGENTA-0.96-x86_64.flatpak` | 需要时从互联网下载其他 AI 模型 |
| `TANGENTA-0.96-x86_64-models.flatpak` | 包含所有 AI 模型，无需联网 |

安装时，Flatpak 会从 Flathub 获取 KDE 运行时（Qt 6.10）。

```sh
flatpak install --user TANGENTA-0.96-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

IT 部门如何在 Linux 和 macOS 上设置共享模板文件夹，请参见[模板文件夹](12-dateien.md#template-folders-linux-mac)。

> **提示：** 要检查下载的文件是否未被更改，请使用校验和文件 `SHA256SUMS-0.96.txt`：`sha256sum --ignore-missing -c SHA256SUMS-0.96.txt`

## 首次启动 {#first-start}

启动时，TANGENTA 会短暂显示带有版本号的启动画面。随后打开主窗口，其中有一个空白的 A4 纵向文档。

用户界面跟随系统语言。要选择其他语言，请使用 **视图 > 语言**；更改在下次启动时生效（参见[自定义](13-anpassen.md)）。

启动时执行的操作在 **工具 > 选项 > 工作区 > 常规** 中的“启动 TANGENTA 时：”字段里设置：

| 设置 | 效果 |
|---|---|
| 新建文档 | 空白文档（默认） |
| 从模板新建文档 | 显示模板对话框，并将所选模板作为新的未命名文档打开 |
| 打开文档 | 显示“打开”对话框 |
| 打开最近编辑的文档 | 打开最近保存或打开的文件 |
| 无 / 欢迎屏幕 | 不含文档的首页：**新建文档**、**打开** 以及最近打开的文件 |

如果您在资源管理器中双击打开文件，TANGENTA 会显示文件名和进度，直到加载完成，绝不会显示空白页面。

**简单还是高级：** TANGENTA 有两种工作方式。“简单”在左侧显示一个包含模板、形状、文本和照片的栏，顶部只显示最必要的内容；“高级”显示所有工具、菜单和泊坞窗。您可以随时在右上角菜单旁边切换。新建或打开文档时，TANGENTA 会询问您想如何编辑它。刚接触 TANGENTA？请从“简单”开始，并阅读[简单模式](21-einfach.md)一章。

<!-- Image: main window right after the first start -->

有关菜单、各种栏和泊坞窗的概述，请参见[用户界面](02-oberflaeche.md)一章。

## 创建新文档 {#dlg-new-document}

选择 **文件 > 新建**（`Ctrl+N`）。TANGENTA 会在单独的文档窗口中创建一个带有 A4 页面的新文档。此时 TANGENTA 会询问您要在“简单”还是“高级”中工作（参见[新建和打开时的询问](21-einfach.md#simple-perspectives)）。

制作海报、传单、名片或社交媒体帖子时，也可以从[首页](21-einfach.md#simple-start)开始：单击某个格式或模板，即可直接创建尺寸合适的文档。

如果您想在创建文档时选择大小和页数，请在 **工具 > 选项 > 工作区 > 常规** 中打开“显示「新建文档」对话框”选项。之后 **文件 > 新建** 会打开“创建新文档”对话框：

| 字段 | 含义 |
|---|---|
| 页面大小 | A3、A4、A5、A6、Letter、Legal 或自定义 |
| 宽度、高度 | 以 mm 为单位的页面大小；字段可以计算（`297/2`） |
| 横向 | 交换宽度和高度 |
| 页数 | 新文档中的页数 |
| 页面视图 | **单页视图**、**多页视图**（所有页面并排显示）或 **书本视图（书籍、小册子）**（像打开的小册子那样显示对开页，参见[书本视图](11-seiten-ebenen.md#book-view)） |
| 始终显示此对话框 | 关闭后，下次不再显示此对话框 |

## 更改页面大小

您可以随时在属性栏中更改页面大小：

1. 选择选择工具，然后单击空白区域，使没有任何对象被选中。
2. 此时属性栏显示页面字段：“纸张类型”、“页面宽度”、“页面高度”、“纵向”和“横向”按钮，以及“所有页面”或“当前页面”。
3. 选择一种大小，或输入宽度和高度，然后按 `Enter` 确认。页面会在四边同等地放大或缩小，内容保持居中。

在同一状态下，可在“单位：”中设置标尺和所有长度字段的度量单位。如果您在长度字段中输入单位（`10 pt`、`2 in`、`3 cm`），TANGENTA 会自动换算数值。

其他方法：

- **布局 > 切换页面方向** 在纵向和横向之间切换当前页面。
- **工具 > 选项 > 文档 > 页面大小** 包含大小、方向、出血和分辨率。

有关页面的更多信息，请参见[页面和图层](11-seiten-ebenen.md#pages)一章。

## 绘制第一个形状

1. 按 `F6` 或单击左侧工具箱中的矩形。
2. 按住鼠标按钮，在页面上拖出一个矩形。
    - 按住 `Ctrl`，会绘制正方形。
    - 按住 `Shift`，会从中心向外绘制。
3. 松开鼠标按钮。矩形保持选中状态。
4. 用鼠标左键单击右侧边缘调色板中的色样：矩形获得该填充色。
5. 用鼠标右键单击色样：这会更改轮廓颜色。
6. 按 `Space` 切换到选择工具。现在您可以移动矩形，或拖动控制手柄缩放它。再次按 `Space` 返回矩形工具。

用 `F7` 绘制椭圆形，用 `Y` 绘制多边形，用 `F5` 手绘。[工具](03-werkzeuge.md)一章介绍了所有工具。

<!-- Image: rectangle with selection handles, color palette next to it -->

[视频：TANGENTA 新手基础——一门课程掌握所有重要工具](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## 保存

TANGENTA 以自有格式“TANGENTA 文档”保存绘图，扩展名为 `.vek`。

1. 选择 **文件 > 保存**（`Ctrl+S`）。
2. 首次保存时，TANGENTA 会询问文件夹和文件名。如果您没有输入扩展名，会自动添加 `.vek`。
3. 此后，`Ctrl+S` 会直接保存到同一文件，不再询问。状态栏显示“已保存：…”。

使用 **文件 > 另存为**（在 Linux 和 macOS 上为 `Ctrl+Shift+S`）以新名称或在其他位置保存。

### 备份副本

TANGENTA 通过两种方式保护您的工作。两者都在 **工具 > 选项 > 工作区 > 保存** 中设置。

- **保存时创建备份副本**（已开启）：在覆盖之前，TANGENTA 会将上一个版本以 `Backup_of_<file name>` 的形式存放在同一文件夹中。
- **自动备份**（已开启，每 20 分钟）：已修改的文档会保存为 `AutoBackup_of_<name>.vek`，默认位于用户的临时文件夹中。您也可以在“默认文件夹：”中选择特定文件夹。

> **提示：** 要创建 PDF、SVG 或 PNG 等其他格式，请使用 **文件 > 导出**（`Ctrl+E`）。参见[文件](12-dateien.md)。

## 打开

1. 选择 **文件 > 打开**（`Ctrl+O`）。
2. 选择文件。“所有支持的文件”列表显示 TANGENTA 文档、其他程序的绘图（CDR、CMX）、PDF 和 Illustrator、SVG、PostScript 和 DXF，以及图像。

每个打开的文件都显示在单独的文档窗口中。如果当前文档仍为空且未更改，打开的文件将替换它。要在打开的文档之间切换，请使用 `Ctrl+F6` 或 **窗口** 菜单（参见[多个文档](02-oberflaeche.md#windows)）。

- 如果您打开图像文件，TANGENTA 会创建一个新文档并将图像放入其中。
- CDR、PDF 或 SVG 等外部格式会被转换为可编辑的对象。文件的每一页都成为文档的一页。如果缺少字体，TANGENTA 会询问如何替换。
- 使用 **文件 > 导入**（`Ctrl+I`）可将图像和矢量图形导入当前文档，而不是打开新文档。
- 您可以将图像从文件管理器或浏览器直接拖到绘图区。

在 Windows 上，您可以将 `.vek` 文件与 TANGENTA 关联，以便双击即可打开：**工具 > 选项 > 全局 > 过滤器 > 关联**。

有关格式、导入和导出的更多信息，请参见[文件](12-dateien.md#formats)一章。

## 在 ThurWiki 中或在 SharePoint 服务器上编辑 {#remote}

TANGENTA 可以直接编辑来自 **ThurWiki**、**本地部署的 SharePoint 服务器** 或其他 WebDAV 存储的绘图，并将其保存回原处——就像 Word 和 Excel 一样。

- **从 ThurWiki 打开**：在文档库中，对文档选择 **在 TANGENTA 中编辑**。首次使用时，浏览器会询问是否允许打开 TANGENTA。
- **通过地址打开**：选择 **文件 > 从地址打开**，然后粘贴文档的地址（例如从 SharePoint 复制的地址）。

在您工作期间，该绘图对其他人处于 **已锁定** 状态；标题栏显示服务器。**保存**（Ctrl+S）会将其写回；在 ThurWiki 中，每次保存都会创建一个新版本（“使用 TANGENTA 保存”）。关闭时，TANGENTA 会解除锁定。

- **登录**：在公司网络中，TANGENTA 通常会使用您的 Windows 账户自动登录 SharePoint 服务器。否则它会询问用户名和密码（见下文）。
- **如果其他人正在编辑** 该绘图，TANGENTA 会提供以只读方式打开。请使用 **另存为** 将您的更改保存为单独的文件。
- **另存为** 会将绘图变为您计算机上的单独文件，并解除服务器上的锁定。
- **最近打开的文件** 列出该地址；单击它会再次从服务器打开绘图。

### 登录 {#dlg-remote-login}

如果服务器要求登录，TANGENTA 会打开 **登录** 对话框。顶部显示哪个服务器在为哪个绘图请求登录。

| 字段 | 作用 |
|---|---|
| **用户：** | 您在服务器上的用户名 |
| **密码：** | 密码。对于 ThurWiki：使用您的用户名和个人资料中的 **应用密码**，而不是您的账户密码 |
| **在此计算机上记住登录** | 将用户名和密码存储在 Windows 凭据管理器中；下次 TANGENTA 不再询问 |

**登录** 发送这些信息。如果信息有误，对话框会再次打开，并显示提示“用户名或密码错误。”。

## 撤销

- **编辑 > 撤销**（`Ctrl+Z`）撤销最后一步。菜单项会注明该步骤，例如“撤销：填充”。
- `Ctrl+Shift+Z` 恢复已撤销的步骤（**编辑** 菜单中的第二项）。
- **编辑 > 重复**（`Ctrl+R`）将最后一个命令再次应用于当前选择。

您还可以在标准工具栏中找到撤销和重做按钮。要设置 TANGENTA 保留多少步，请使用 **工具 > 选项 > 工作区 > 常规** 中的“常规：”字段（默认：150）。

> **提示：** AI 助手在一次回复中所做的更改，或脚本在一次运行中所做的操作，只需按一次 `Ctrl+Z` 即可全部撤销。

## 关闭文档和退出

- **文件 > 关闭**（`Ctrl+F4`）关闭当前文档，**文件 > 全部关闭** 关闭所有文档。
- 关闭最后一个文档后，TANGENTA 会显示首页：**新建文档**、**打开**、**入门**、**教程视频** 以及可单击的最近打开的文件。您也可以将文件拖到此区域。打开文档后，工具、各种栏和泊坞窗会重新出现。
- **文件 > 退出**（`Alt+F4`）退出 TANGENTA。

如果文档有未保存的更改，TANGENTA 会先询问：“文档已修改。保存更改吗？”请选择保存、放弃或取消。
