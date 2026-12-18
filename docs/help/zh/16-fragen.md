# 常见问题

这里是常见问题的解答，以及在某些功能未按预期工作时的帮助。

## 安装和启动

### Windows 报告“Windows 已保护你的电脑”

TANGENTA 的安装包尚未签名。因此，第一次运行安装程序时，Windows SmartScreen 会显示警告。

1. 在消息中单击 **更多信息**。
2. 单击 **仍要运行**。

请只从 https://tangenta.ch 或项目的 GitHub 页面下载 TANGENTA。您可以使用文件 `SHA256SUMS-<version>.txt` 检查下载的文件是否被篡改。

### macOS 无法打开 TANGENTA

Mac 版本尚未经过 Apple 公证。因此，macOS 会拒绝第一次启动。

1. 打开 **系统设置 > 隐私与安全性**。
2. 向下滚动，然后单击有关 TANGENTA 的提示旁边的 **仍要打开**。

或者，在终端中删除隔离标记：

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

之后，TANGENTA 即可正常启动。安装方法在[入门](01-erste-schritte.md)一章中介绍。

### 界面以错误的语言显示

TANGENTA 跟随您的系统语言；如果不支持该语言，则以英语显示。在 **视图 > 语言**（德语：Ansicht > Sprache）下选择语言。它在下次启动程序时生效。参见[自定义](13-anpassen.md)。

### 图标和工具栏太小或太大

在 **视图 > 界面大小** 下设置其他级别（70% 到 200%），或选择“适合屏幕大小”。更改在重新启动后生效。

### 如何得知新版本？

**帮助 > 检查新版本…** 向 GitHub（`api.github.com`）查询最新版本。如果 **工具 > 选项 > 工作区 > 常规** 下的“启动时检查新版本”选项已打开，TANGENTA 每次启动时都会进行检查。只发送程序版本号；与任何访问一样，GitHub 会看到您的 IP 地址。TANGENTA 是否自行检查，可在安装程序中选择；如果没有做出这一选择，TANGENTA 会在首次启动后询问一次（见 [新版本](01-erste-schritte.md#setup-updatecheck)）。**帮助 > 关于 TANGENTA…** 显示您安装的版本。

### 以后如何更改字体、模板或 AI 模型？（Windows）

打开 **设置 > 应用 > TANGENTA > 修改**，然后在安装程序中选择 **更改**。**AI 模型**、**字体** 和 **模板** 选项卡显示已安装的内容；勾选或取消勾选，然后单击 **应用**。如果安装程序没有保留自身的副本，它会要求提供已安装版本的安装程序，或者将其下载。参见[以后更改、修复或移除](01-erste-schritte.md#setup-maintenance)。

## AI

### AI 访问字段显示为灰色

这涉及 **位图 > 用 AI 优化图像…** 对话框。访问选择和请求按钮显示为灰色，其下方显示“尚无合适的 AI 访问。”

原因：您只设置了“Claude（通过 Claude Code 订阅）”访问。该访问可用于 AI 助手，但无法传递图像。图像编辑需要一个使用自己 API 密钥的访问：

- 对于“AI 编辑图像”，需要 OpenAI 或 Google Gemini 的访问。
- 对于“AI 建议滑块数值”，任何带 API 密钥的访问均可（例如 Claude、OpenAI、Gemini 或 Ollama）。

设置方法：

1. 在对话框中单击 **设置…**。这会打开 **工具 > 选项 > 全局 > AI**。
2. 单击 **新建…**，选择提供商，然后输入您的 API 密钥。
3. 用 **测试** 检查访问，然后单击“确定”关闭选项。

提供商会根据使用量向您收费。详细信息请参见[AI 助手](09-ki.md#dlg-ai-accounts)和[位图](08-bitmaps.md#dlg-ai-image)两章。

> **提示：** **抠图助手** 中的本地抠图（**用 AI 抠图**，“本地，像素级精确（离线）”）不需要 AI 访问。

### AI 助手报告 Claude Code 未安装或未登录

“Claude（通过 Claude Code 订阅）”访问使用 Claude Code 程序以及您的 Claude 订阅（Pro 或 Max）。

1. 安装 Claude Code（claude.com/claude-code）。
2. 打开 **工具 > 选项 > 全局 > AI**，选择该访问，然后单击 **登录**。登录在单独的窗口和浏览器中进行。
3. 然后单击 **测试**。

如果 TANGENTA 找不到 Claude Code，请在“Claude Code 路径：”字段中输入路径。如果该字段为空，TANGENTA 会自行搜索（PATH、npm、`~/.local/bin`）。

[视频：在 TANGENTA 中设置和使用 AI – 按要求生成徽标、文本和照片](https://www.youtube.com/watch?v=38FLp_RBsBg)

### 可以撤销 AI 所做的更改吗？

可以。按一次 `Ctrl+Z` 即可撤销 AI 助手在一次回复中所做的所有更改。如果不希望它进行更改，请取消选中 AI 窗口中的“允许修改”复选框。其默认值位于 **工具 > 选项 > 全局 > AI** 下：“AI 可以修改文档（AI 窗口中的默认设置）”。

## 图像

### 本地抠图报告“找不到 ONNX Runtime”

本地抠图需要 ONNX Runtime 库（版本 1.16 或更高）。从版本 0.93 起，它已包含在 Windows、Linux（.deb 和 Flatpak）以及配备 Apple 芯片的 Mac 的软件包中。如果仍然缺失，TANGENTA 会报告：“找不到 ONNX Runtime。”这涉及：

- **配备 Intel 处理器的 Mac**：官方 ONNX Runtime 软件包不包含适用于这些 Mac 的版本。请自行安装 ONNX Runtime，例如通过 Homebrew，以便能够找到 `libonnxruntime.dylib`。
- **自行构建的版本**：通过您的软件包管理器安装 ONNX Runtime，以便能够找到 `libonnxruntime.so.1`。
- **其他位置**：在启动 TANGENTA 之前，将环境变量 `VEK_ONNXRUNTIME` 设置为该库的完整路径。

抠图助手和 AI 图像编辑在没有 ONNX Runtime 的情况下也能工作。

第一次使用本地抠图时，TANGENTA 还会一次性下载抠图模型（约 224 MB），并会事先询问您。参见[位图](08-bitmaps.md#dlg-cutout)。

### 无法打开 EPS 或 PostScript 文件

对于 EPS、PS 和较旧的 AI 文件，TANGENTA 使用 Ghostscript 程序。它包含在 Windows 软件包中。在 Linux 和 macOS 上，请自行安装 Ghostscript，例如使用 `sudo apt install ghostscript` 或通过 Homebrew。如果 TANGENTA 报告“无法启动 Ghostscript。”，则说明它缺失或不在搜索路径中。

### 抠图或提高分辨率耗时很长

这些 AI 模型在您的计算机上运行。在显卡上，它们比在处理器上快很多倍。请检查 **工具 > 选项 > 全局 > AI** 中的 **AI 模型使用的显卡：** 字段；**自动** 会使用显存最大的独立显卡（参见[AI 模型使用的显卡](09-ki.md#ai-gpu)）。如果状态栏提示某个模型改在处理器上继续运行，说明显卡的显存不足以运行该模型。使用 **用 AI 提高分辨率** 时，如果没有显卡，请选择 **快速**：它比 **最佳质量（照片）** 快约十倍。

### 粘贴的屏幕截图比预期的小

粘贴时，TANGENTA 会将剪贴板中的大图像缩小到页面大小。之后请将图像缩放到所需的大小。参见[剪贴板](02-oberflaeche.md#clipboard)。

## 操作

### Space 或方向键等按键不起作用

这些键只有在绘图区具有焦点时才起作用。如果光标位于属性栏或泊坞窗的字段中，按键归该字段所有。请在绘图区上单击一次，然后重试。

输入文本时，按键也归文本工具所有。请先切换到选择工具。

### 菜单、工具和泊坞窗不见了

您可能正在“简单”界面模式中工作。它只显示精简的菜单、侧边栏和上下文栏。请单击右上角菜单旁边的 **简单** 按钮并选择 **高级**，或在任一菜单中单击 **所有命令：切换到「高级」**。您的文档保持不变。顺便一提，快捷键在两种界面模式中都有效。参见[简单模式](21-einfach.md#simple-perspectives)。

### 某个泊坞窗消失了

通过 **窗口 > 泊坞窗** 重新显示它。如果多个泊坞窗以选项卡形式叠放，请单击右边缘的垂直选项卡。

### 选项中的某个字段显示为灰色

灰色显示的字段属于 TANGENTA 尚不具备的功能。它们的工具提示为“将在 TANGENTA 的后续版本中提供”。

### 选项打开时主窗口没有响应

这是有意设计的：**工具 > 选项** 打开时，只有自定义工具栏仍可使用，以便您可以将命令拖到上面。单击“确定”或“取消”关闭选项。

### 可以撤销多少步？

默认为 150 步。您可以在 **工具 > 选项 > 工作区 > 常规** 的“常规：”字段中设置该数量。

## 文件和设置

### 在哪里可以找到自动备份？

TANGENTA 每 20 分钟将已更改的文档备份为 `AutoBackup_of_<name>.vek`，默认保存在您的用户临时文件夹中。保存时，它还会将上一个版本作为 `Backup_of_<file name>` 放在文件旁边。您可以在 **工具 > 选项 > 工作区 > 保存** 下设置这两项。

### TANGENTA 将设置存储在哪里？

设置（选项、快捷键、自定义工具栏、窗口位置、语言、界面大小、AI 访问和 API 密钥）按用户存储：

| 系统 | 位置 |
|---|---|
| Windows | 注册表中的 `HKEY_CURRENT_USER\Software\Tangenta\Tangenta` |
| macOS | `~/Library/Preferences/com.tangenta.Tangenta.plist` |
| Linux | `~/.config/Tangenta/Tangenta.conf` |
| Linux，Flatpak | `~/.var/app/ch.tangenta.Tangenta/config/Tangenta/Tangenta.conf` |

其他文件位于用户的数据文件夹中：脚本文件夹 `Skripte`、用户词典 `benutzerwoerterbuch.txt`、艺术笔的自定义笔触以及 AI 助手的历史记录。

| 系统 | 数据文件夹 |
|---|---|
| Windows | `%APPDATA%\Tangenta\Tangenta` |
| macOS | `~/Library/Application Support/Tangenta/Tangenta` |
| Linux | `~/.local/share/Tangenta/Tangenta` |

抠图模型存储在本地数据文件夹的 `models` 子文件夹中（在 Windows 上为 `%LOCALAPPDATA%\Tangenta\Tangenta\models`）。

> **注意：** API 密钥存储在这些设置中。请勿共享设置文件。

### 如何将 TANGENTA 重置为默认设置？

退出 TANGENTA，然后删除上述注册表项或设置文件。下次启动时，TANGENTA 将使用默认设置。这也会删除自定义快捷键、工具栏和 AI 访问。

只重置快捷键更简单：**工具 > 选项 > 工作区 > 自定义 > 命令**，“快捷键”选项卡，**全部重置**。

### 双击 .vek 文件无法打开？

在 Windows 上，您可以在 **工具 > 选项 > 全局 > 过滤器 > 关联** 下关联文件类型。勾选“VEK (TANGENTA)”会使 TANGENTA 成为 `.vek` 文件的默认程序。SVG、NEF 和 PNG 会出现在资源管理器的“打开方式”下，而不会替换现有的默认程序。在 macOS 和 Linux 上，由应用程序包或桌面文件关联文件类型。

### 资源管理器不显示 .vek 文件的预览？

在 Windows 上，安装程序会为 `.vek` 绘图和 `.vte` 模板设置缩略图和预览窗格（在资源管理器中按 `Alt+P`）。两者都显示 TANGENTA 在保存时写入文件的预览图像。没有预览图像的文件（例如由脚本生成的文件）在预览窗格中显示“未保存预览”；请用 TANGENTA 打开并保存一次。

### 有哪些命令行选项？

`tangenta --help` 会输出这些选项，而不打开窗口：

| 调用 | 效果 |
|---|---|
| `tangenta Datei …` | 打开这些文件（也包括 `tangenta:` 链接） |
| `tangenta --mcp` 或 `--mcp=PORT` | 启用 [MCP 接口](09-ki.md#dlg-mcp) |
| `tangenta --template-refresh …` | 模板工具：重新计算预览图像，写入报告；不打开窗口 |
| `tangenta --install-fonts`、`--remove-fonts`、`--apply-fonts` | 安装或移除字体（供安装程序使用） |

TANGENTA 会报告未知选项并退出，而不是将其当作文件名。

### 可以打开 CorelDRAW 文件吗？

可以。**文件 > 打开…** 将 CDR 和 CMX 文件读取为可编辑的曲线和文本。参见[文件](12-dateien.md#cdr)。

## 更多帮助

- 教程视频：https://tangenta.ch/tutorials.html
- 报告错误和提出建议：**帮助 > 发送反馈…**（见[发送反馈](00-index.md#dlg-feedback)）、https://tangenta.ch/feedback.html 或 https://github.com/roli8200/tangenta/issues
