# JavaScript 脚本

使用 JavaScript 脚本，您可以自动完成重复性任务：在网格中创建形状、一次更改多个对象、计算数值。本章介绍脚本泊坞窗、脚本文件夹和脚本接口。

## 脚本泊坞窗 {#docker-script}

通过 **工具 > 脚本 > 脚本编辑器** 或 **窗口 > 泊坞窗 > 脚本** 打开该泊坞窗。

<!-- Image: Scripts docker with a sample script and output -->

| 区域 | 功能 |
|---|---|
| 顶部的下拉列表 | **（新脚本）** 或脚本文件夹中的某个脚本；选择后会将其加载到编辑器中 |
| **运行** 按钮 | 运行编辑器中的脚本；在编辑器中按 `Ctrl+Enter` 也可以 |
| **保存到脚本文件夹** 按钮 | 询问名称并将其保存为 `.js` 文件 |
| **打开脚本文件夹** 按钮 | 在文件管理器中打开该文件夹 |
| 编辑器 | 源代码；第一次打开时包含一个示例脚本 |
| 输出 | 脚本用 `console.log` 输出的所有内容；错误消息以红色显示 |

### 编写和运行脚本

1. 选择 **（新脚本）** 或已保存的脚本。
2. 在编辑器中编写或更改代码。
3. 按 `Ctrl+Enter` 或单击 **运行**。
4. 如果对结果不满意，`Ctrl+Z` 可撤销整个运行。

值得了解：

- 一次运行是 **一个** 撤销步骤。
- 如果发生错误，文档保持不变；错误消息显示在输出中。
- 如果脚本运行时间超过时间限制（默认 30 秒），它将被中止。
- 脚本无法访问文件、网络或其他程序。

## 脚本文件夹和脚本菜单

保存的脚本以 `.js` 文件的形式存储在脚本文件夹中。**工具 > 脚本** 菜单包含：

- **脚本编辑器**：打开泊坞窗。
- **运行脚本…**：让您选择任意 `.js` 文件并运行它。
- 脚本文件夹中的所有脚本，可直接运行
- **打开脚本文件夹**

如果从菜单运行的脚本失败，泊坞窗会打开并显示错误消息。

在 **工具 > 选项 > 工作区 > 脚本** 下，您可以设置：

| 设置 | 含义 |
|---|---|
| **脚本文件夹：** | 存放脚本的文件夹；留空 = 程序数据文件夹中的 `Skripte` 文件夹（在 Windows 上为 `%APPDATA%\Tangenta\Tangenta\Skripte`） |
| **脚本超时中止：** | 以秒为单位的时间限制（1–3600） |

> **提示：** 将经常使用的脚本存储在脚本文件夹中。这样它们会直接出现在 **工具 > 脚本** 菜单中。

## 接口基础

脚本使用 JavaScript（ECMAScript 7），并通过 `tg` 对象操作文档。

- 尺寸以 **毫米** 为单位，使用页面坐标：(0,0) 位于左上角，y 向下增大。
- 颜色写作 `"#rrggbb"`、`"#rrggbbaa"` 或名称，例如 `"orange"` 或 `"royalblue"`；`null` 表示无颜色。
- 新对象使用默认的填充和轮廓。运行后，最后创建的对象会被选中（或者是 `tg.select` 设置的对象）。

## tg 对象

| 属性 / 函数 | 含义 |
|---|---|
| `tg.pageCount` | 页数 |
| `tg.currentPage` | 当前页面（从 1 开始），可以设置 |
| `tg.pageWidth`, `tg.pageHeight` | 当前页面的大小，单位为 mm |
| `tg.version` | 脚本接口的版本 |
| `tg.rectangle(x, y, w, h, radius?)` | 矩形，可选圆角 |
| `tg.ellipse(x, y, w, h)` | 椭圆 |
| `tg.polygon(x, y, w, h, corners?, star?)` | 多边形或星形（默认 5 个角） |
| `tg.line(x1, y1, x2, y2)` | 直线 |
| `tg.polyline([[x, y], …], closed?)` | 折线 |
| `tg.text(x, y, text, pt?, font?)` | 美术字（默认 24 pt） |
| `tg.selection()` | 所选对象 |
| `tg.select(obj)` 或 `tg.select([obj, …])` | 设置所选内容 |
| `tg.objects()` | 当前页面上的所有对象 |
| `tg.find(id)` | 按编号查找对象 |
| `console.log(…)`, `tg.print(…)` | 在泊坞窗中输出 |

## 对象

`tg` 的函数返回具有以下属性和函数的对象：

| 属性 / 函数 | 含义 |
|---|---|
| `id`, `type` | 编号和类型（`rectangle`、`ellipse`、`polygon`、`curve`、`text`、`table`、`image` …） |
| `x`, `y`, `width`, `height` | 边界矩形；设置这些值会移动或缩放对象 |
| `fill`, `stroke`, `strokeWidth` | 填充色、轮廓色、轮廓宽度（mm） |
| `text` | 文本对象的内容 |
| `name` | 对象管理器中的名称 |
| `move(dx, dy)`, `moveTo(x, y)` | 移动，相对移动或移动到某个位置 |
| `rotate(degrees, cx?, cy?)` | 逆时针旋转；不指定中心时绕中心旋转 |
| `scale(sx, sy?)` | 围绕中心缩放 |
| `duplicate(dx?, dy?)` | 复制；返回新对象 |
| `remove()` | 删除 |
| `properties()`, `get(name)`, `set(name, value)` | 读取和设置属性栏中的值，例如多边形的 `points`、表格的 `rows`/`columns` |

## 示例

圆形网格，按列着色：

```js
const colors = ["crimson", "orange", "gold", "seagreen", "royalblue"];
for (let r = 0; r < 4; r++)
    for (let c = 0; c < colors.length; c++) {
        const k = tg.ellipse(20 + c * 30, 20 + r * 30, 24, 24);
        k.fill = colors[c];
        k.stroke = null;
    }
```

将所有所选对象向右移动 5 mm，并为它们设置红色轮廓：

```js
for (const o of tg.selection()) {
    o.move(5, 0);
    o.stroke = "red";
}
```

输出页面信息：

```js
console.log(tg.currentPage, "/", tg.pageCount, "–", tg.pageWidth, "x", tg.pageHeight, "mm");
```

> **提示：** [AI 助手](09-ki.md#docker-ai)会使用类似的脚本自行绘制简单的形状。
