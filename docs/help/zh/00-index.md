# TANGENTA 帮助

欢迎使用 TANGENTA。本帮助介绍如何使用本程序绘图、设计、编辑图像，以及打印或分享您的作品。

## TANGENTA 是什么？ {#about}

TANGENTA 是一款适用于 Windows、macOS 和 Linux 的免费矢量图形程序。它面向所有使用经典矢量图形工作的人：菜单、快捷键、泊坞窗和工具都位于您预期的位置。`F6` 绘制矩形，`Ctrl+Q` 转换为曲线，`G` 启动交互式填充。

- **绘图和形状**：矩形、椭圆形、多边形、星形、螺纹、手绘、贝塞尔、艺术笔、完美形状、表格、尺度和连接器；节点编辑、焊接、修剪、刻刀和橡皮擦。
- **填充、轮廓和效果**：渐变填充、图样、底纹、网状填充、调和、轮廓图、立体化、封套、阴影、透明度、透镜和 SuperClip。
- **文本**：美术字和段落文本、链接的文本框、路径文本、基线网格和拼写检查。
- **图像**：可导入直至相机原始数据的各种图像，图像校正、位图效果、SuperTrace（将位图转换为矢量）、AI 图像编辑和抠图。
- **AI 助手**：在您的文档中描述、绘制并操作 TANGENTA。
- **文件**：自有格式 `.vek`；可打开 CDR、CMX、PDF、AI、SVG、EPS 和 DXF；可导出 PDF、SVG、EPS、DXF、CDR 以及常用图像格式。

TANGENTA 是依据 GNU General Public License 第 3 版发布的自由软件。您可以在任意多台计算机上免许可费使用它，在公司中也同样可以。

### 关于 TANGENTA {#dlg-about}

**帮助 > 关于 TANGENTA…** 显示启动画面，下方列出：

- 已安装的 TANGENTA 版本、Qt 版本和操作系统（报告错误时需要这些信息），
- 许可证（GNU General Public License 第 3 版）和发布者，
- 指向 **tangenta.ch** 和 **GitHub 上的源代码** 的链接。

**关闭**（或 `Esc`）关闭该窗口。要检查是否有更新的版本，请使用 **帮助 > 检查新版本…**。

![TANGENTA 主窗口，正在编辑一张海报](img/main-window.png)

## 本帮助的结构

各章内容循序渐进。如果您是新用户，请从前两章开始。如果您想完成某项具体任务，例如打印小册子或为印刷厂制作 PDF，可以在[分步指南](18-ablaeufe.md)一章中找到从头到尾的操作流程。

本帮助提供德语、英语、法语、意大利语、西班牙语、葡萄牙语和中文版本。显示哪种语言取决于您在 **视图 > 语言** 中设置的界面语言。

| 章节 | 内容 |
|---|---|
| [入门](01-erste-schritte.md) | 安装、第一个文档、页面大小、保存、打开、撤销 |
| [用户界面](02-oberflaeche.md) | 主窗口、各种栏、泊坞窗、调色板、视图、缩放、多个文档、剪贴板 |
| [工具](03-werkzeuge.md) | 工具箱中的所有工具 |
| [编辑对象](04-objekte.md) | 选择、变换、排列顺序、对齐、群组、造形、编辑曲线 |
| [填充和轮廓](05-fuellung-kontur.md) | 填充、轮廓、颜色、调色板 |
| [文本](06-text.md) | 美术字、段落文本、基线网格、拼写检查 |
| [效果](07-effekte.md) | 调和、轮廓图、立体化、封套、阴影、透明度、透镜、SuperClip 等 |
| [位图](08-bitmaps.md) | 导入和调整图像、位图效果、SuperTrace、AI 图像编辑、抠图 |
| [AI 助手](09-ki.md) | AI 助手和 AI 账户 |
| [图片搜索](10-bildersuche.md) | 查找并插入免费照片和图标 |
| [页面和图层](11-seiten-ebenen.md) | 页面、主页面、图层、对象管理器、辅助线、网格 |
| [文件](12-dateien.md) | 格式、导入和导出、CDR、PDF、打印、拼版 |
| [自定义](13-anpassen.md) | 选项、自定义工具栏、快捷键、语言、界面大小 |
| [脚本](14-skripte.md) | 使用 JavaScript 自动执行任务 |
| [快捷键](15-tastenkuerzel.md) | 按区域列出的所有快捷键 |
| [常见问题](16-fragen.md) | 常见问题解答和问题处理帮助 |
| [CI 和项目](17-ci-projekte.md) | 以 CI 包形式管理的企业形象、客户 → 项目 → 出版物三级层叠、锁定、签名、项目、CI 检查 |
| [分步指南](18-ablaeufe.md) | 从头到尾的操作流程：打印、可印刷的 PDF、小册子和拼版、多语言文档、套打、模板、书籍、抠图、描摹、转交文件、网页 |
| [位图效果详解](19-bitmap-effekte.md) | 每个效果和校正对话框及其所有字段 |
| [选项详解](20-optionen.md) | “选项”对话框的每一页及其所有字段 |

### 打开帮助

- 按 `F1` 或选择 **帮助 > 帮助内容**，即可在程序中打开本帮助。`F1` 会直接跳到相应的位置：如果有对话框打开，跳到该对话框；如果您正在某个泊坞窗中工作，跳到该泊坞窗；否则跳到所选的工具。
- 对话框右上角、泊坞窗标题栏中取消停靠和关闭按钮旁边，各有一个小按钮 **?**（“此对话框的帮助”或“此泊坞窗的帮助”）。单击它即可打开正好关于该窗口的帮助。消息框、进度显示和文件选择对话框没有这个按钮；在 Windows 和 macOS 上自由浮动的泊坞窗也没有（此时它使用系统的窗口边框）；在这些地方请使用 `F1`。如果有对话框打开，帮助窗口从属于该对话框，并随之关闭。
- **帮助 > TANGENTA 网站 (tangenta.ch)** 打开包含功能介绍、下载和教程的网站。
- **帮助 > 关于 TANGENTA …** 显示已安装的版本。

### 本帮助中的书写约定

- 菜单命令以粗体和箭头表示：**文件 > 保存** 表示：菜单“文件”，命令“保存”。
- 按键这样表示：`Ctrl+Z`、`Shift`、`Alt`、`F1`。在 macOS 上，`Ctrl` 通常对应 Command 键 `⌘`。
- 注意事项以“提示”或“注意”突出显示。

## 教程视频

YouTube 上的视频教程逐步演示如何在 TANGENTA 中制作徽标、传单、图案和艺术字。视频以德语讲解，并带有英语音轨，YouTube 会根据您的语言设置自动选择。

入门：

- [视频：TANGENTA 新手基础——一门课程掌握所有重要工具](https://www.youtube.com/watch?v=Gho-_xoUqXM)
- [视频：TANGENTA——适用于 Windows 和 Linux 的免费矢量图形程序（介绍）](https://www.youtube.com/watch?v=TQNrNcHEbmg)
- [视频：选择工具——缩放、镜像、旋转、倾斜、再制](https://www.youtube.com/watch?v=NiArYGaMrtI)
- [视频：新手徽标设计：富有动感的花押字](https://www.youtube.com/watch?v=uUS2I5sUQF8)

程序功能：

- [视频：管理多个页面——页面泊坞窗和多页视图](https://www.youtube.com/watch?v=snarzYb2rqY)
- [视频：图片搜索：查找免费照片和图标，设置 API 密钥](https://www.youtube.com/watch?v=gYRQ35fvKL0)
- [视频：在 TANGENTA 中设置和使用 AI——按要求生成徽标、文本和照片](https://www.youtube.com/watch?v=38FLp_RBsBg)
- [视频：位图效果一览：在一张照片上演示 8 种效果](https://www.youtube.com/watch?v=zhL5F3JGeNI)

所有视频按类别整理在教程页面上：https://tangenta.ch/tutorials.html

YouTube 频道：https://www.youtube.com/channel/UCaCO4A6aae508OXRuN7OF1g
