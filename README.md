# GitIgnoreMarkup — 独立 .gitignore 标记/逆向标记系统（C++）

> 通用 .gitignore 行解析/序列化 + 图形化编辑对话框组件。
> 发布协议：**OIHS 1.2**（见 `LICENSE`）。命名空间 `GitIgnoreMarkup`，
> 仅依赖 Qt6 + HiBerGUILibrary，可复用于任意 C++/Qt 项目。

## 这是什么

两大部分（同一个库 target `GitIgnoreMarkup`）：

1. **纯逻辑部分**（`gitignore_markup.{h,cpp}`，仅依赖 Qt Core）——.gitignore 的
   标记/逆向标记系统：
   - 标准行格式：`<规则>` = 活动规则；`#! <规则>` = 临时取消忽略（未勾选，可重新勾选恢复）；
     `#> <文本>` = **下一行标注**；`#{ <文本>` + `#}` = **下一组标注·首尾标记**（成对）；
     `# <文本>` = 普通注释；空行忽略。
   - 解析/序列化往返无损：未勾选规则写 `#! ` 前缀、组标记成对输出（孤立组结束丢弃、
     末尾未闭合自动补 `#}`）。
   - 供 CLI / 其他宿主复用，无 GUI 依赖。
2. **编辑 GUI 组件**（`gitignore_dialog.{h,cpp}`，依赖 Qt Widgets + **HiBerGUILibrary**
   的 CodeEditor / GitIgnoreHighlighter）——编辑/查看仓库根 .gitignore 的对话框：
   Tab1 图形化编辑（行列表勾选/标注/组/通配符/预设/自动总结）+ Tab2 直接编辑（Qt 版
   CodeEditor + GitIgnoreHighlighter 高亮），保存后 `saved(absPath)` 信号由宿主负责
   git add / 刷新 Git 面板。

## 目录结构

```
GitIgnoreMarkup/
├── CMakeLists.txt          # 自包含: project + find_package(Qt6/nlohmann_json) + 库 + 示例
├── vcpkg.json              # 依赖: nlohmann-json + webview2 (vcpkg 单一 manifest: 须含 HiBerGUILibCPP 子模块 find_package 所需包)
├── LICENSE                 # OIHS 1.2
├── README.md
├── .gitmodules             # HiBerGUILibCPP (git submodule, 提供 HiBerGUILibrary)
├── HiBerGUILibCPP/         # git submodule (独立构建时自动引入; 宿主提供 target 时跳过)
├── include/
│   ├── gitignore_markup.h  # 纯逻辑核心 (GitIgnoreMarkup 命名空间)
│   └── gitignore_dialog.h  # GitIgnoreDialog (GUI 组件)
├── src/
│   ├── gitignore_markup.cpp
│   └── gitignore_dialog.cpp
└── examples/               # 最小示例 (gim_demo, parseLines/serialize 往返演示)
    ├── CMakeLists.txt
    └── main.cpp
```

## 快速构建（Debug）

```powershell
# 需先 call vcvars64.bat（MSVC 环境）; clone 时用 --recursive 或先 submodule update --init
call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
cmake -B build -S . `
    -DCMAKE_TOOLCHAIN_FILE=H:/vcpkg/scripts/buildsystems/vcpkg.cmake `
    -DCMAKE_PREFIX_PATH=H:/Qt/6.11.1/msvc2022_64
cmake --build build --config Debug
```

产物（`build/Debug/`）：`GitIgnoreMarkup.lib`、`gim_demo.exe`（可选示例，
`-DGITIGNOREMARKUP_BUILD_EXAMPLES=OFF` 关闭）。

## 集成（CMake）

```cmake
# 方式一: 本仓库自带 HiBerGUILibCPP submodule (独立构建)
add_subdirectory(GitIgnoreMarkup)
# 方式二: 宿主已提供 HiBerGUILibrary target (如主工程已 add HiBerGUILibCPP) 时
#        本仓库自动跳过 submodule, 直接用宿主的 target
target_link_libraries(MyApp PRIVATE GitIgnoreMarkup)
```

源码侧（命名空间 `GitIgnoreMarkup`）：

```cpp
#include <gitignore_markup.h>

auto lines = GitIgnoreMarkup::parseLines(content);
lines.append(GitIgnoreMarkup::makeRule("node_modules/", true));
const QString out = GitIgnoreMarkup::serialize(lines);
```

## 公共 API（逐字摘自头文件）

### gitignore_markup.h（`namespace GitIgnoreMarkup`，纯逻辑）

| 符号 | 说明 |
|------|------|
| `enum class LineKind { Comment, LineLabel, GroupBegin, GroupEnd, DisabledRule, Rule };` | 行类型（注释 / 下一行标注 `#>` / 组开始 `#{` / 组结束 `#}` / 临时取消 `#!` / 活动规则） |
| `struct Line { LineKind kind; QString prefix; QString text; bool checked; }` | 行数据（prefix = 标准前缀不含内容；checked = Rule/DisabledRule 勾选态） |
| `QVector<Line> parseLines(const QString& content)` | 解析文本 → 行列表（空行丢弃；Rule/DisabledRule checked 相应置位） |
| `QString serialize(const QVector<Line>& lines)` | 序列化行列表 → 文本（空行不输出；未勾选规则 → `#! `；组首尾成对） |
| `bool isComment/isLineLabel/isGroupBegin/isGroupEnd/isDisabledRule(const QString& trimmed)` | 行首判定（trimmed 前缀匹配） |
| `Line makeRule(pattern, checked) / makeDisabledRule(pattern) / makeLineLabel(text) / makeGroupBegin(title) / makeGroupEnd() / makeComment(text)` | 便捷构造 |
| `QString prefixFor(LineKind kind)` | 标准标记行（供高亮器/UI 判定标签） |

### gitignore_dialog.h（`namespace GitIgnoreMarkup`，GUI 组件）

| 符号 | 说明 |
|------|------|
| `class GitIgnoreDialog : public QDialog` | 编辑/查看仓库根 .gitignore 的对话框 |
| `explicit GitIgnoreDialog(const QString& repoRoot, int initialTab = 0, QWidget* parent = nullptr)` | 构造（repoRoot = 仓库根目录，initialTab 0=图形化 / 1=直接编辑） |
| `signals: void saved(const QString& absPath)` | 任一页保存后发出（宿主负责 git add + Git 面板刷新） |

## 注意事项

- **HiBerGUILibrary 依赖**：仓库以 git submodule 引用 `HiBerGUILibCPP`
  （`git@github.com:HiBer2007/HiBerGUILibCPP.git`），独立构建时自动
  `add_subdirectory`；**宿主已提供 HiBerGUILibrary target 时自动跳过**
  （CMake `if(NOT TARGET HiBerGUILibrary)` 守卫），避免重复定义。
- **clone 须知**：克隆本仓库必须 `git clone --recursive` 或
  `git submodule update --init --recursive`，否则 HiBerGUILibCPP 目录为空、构建失败。
- **循环依赖铁律**：HiBerGUILibrary **不得**链接本库（GitIgnoreHighlighter 自包含
  前缀判定，不 include gitignore_markup.h）；依赖方向单向
  `GitIgnoreMarkup → HiBerGUILibrary → 无`。
- **磁盘格式**：标准格式 `#>`/`#{`/`#}`/`#!` 首尾标记往返无损；图形化渲染的
  缩进/`▶`/`>>>` 仅显示层，经 `stripDisplayPrefix` 剥离后序列化。

## 在 HiBer2007 主工程中的使用

主工程（NeoServerUpdateModpack）以 **git submodule** 引用本仓库
（`modules/GitIgnoreMarkup`），`add_subdirectory` 路径与 target 名均不变
（宿主已 add HiBerGUILibCPP，守卫自动跳过嵌套引入）；NeoWorkspaceEditor 链本库。

## 许可证

本项目采用 **OH IT'S HiBer'S SHIT 私有许可证（OIHS）版本 1.2**。OIHS 是私有、源码可用的许可证，不是开源许可证，不向公众授予使用许可。

除 OIHS 1.2 明确允许的情形外，任何使用均须取得单独的书面 OIHS-UAL；商业使用须取得明确允许商业使用的 UAL。官方发布的二进制发行文件可无需 UAL 用于非商业用途。贡献受 OIHS-CLA 管辖（参见 https://github.com/HiBer2007/OIHS）。

- 英文正式文本：[LICENSE](LICENSE)
- 中文译本：[LICENSE.CN](LICENSE.CN)

SPDX-License-Identifier: LicenseRef-OIHS-1.2
