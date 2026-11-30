# 算法竞赛题解集

基于 [Typst](https://typst.app) 的算法竞赛题解 / 习题册模板。通过统一的脚本，可以把分散的题面、题解、代码编译成单个 PDF 大合集，也可以单独编译某场比赛或某道题。

## 快速开始

```bash
# 编译全部（大合集 + 所有比赛 + 所有单题）
./build.sh

# 只编译大合集
./build.sh index

# 只编译某场比赛
./build.sh contest Contest/abc480

# 只编译某道题
./build.sh problem Contest/abc480/e/main.typ

# 选择正式题册样式（默认 compact）：默认不印题解、纯黑白、代码无高亮/行号/边框
LAYOUT=formal ./build.sh contest Contest/UESTC_XCPC_Fun_2026_Final

# 打印版全集：正式模式 + 打印留白，输出到 build/print/（与 build/ 的紧凑版分开）
./build.sh print

# 只编译某场比赛的打印版（等价于 LAYOUT=formal PRINT=on，输出到 build/print/）
./build.sh print contest Contest/Collection-26.11

# 关闭题解（习题册样式，只保留题面）；正式模式默认就是关闭的
SOLUTION=off ./build.sh

# 想在正式模式里也带上题解：
SOLUTION=on LAYOUT=formal ./build.sh contest Contest/abc480
```

所有输出都放在 `build/` 目录，目录结构镜像源文件；`./build.sh print` 的打印版输出到 `build/print/`，两种产物互不覆盖。

> 注意：留白只在**打印模式**（`PRINT=on` / `./build.sh print`）下插入。只用 `LAYOUT=formal`（不带 `PRINT=on`）是普通正式题册，不会补空白页——每道题紧接上一题排版，可能落在纸张背面。`build.sh` 每次编译完都会打印「打印模式留白：N 页」和「复核通过：…均为奇数页」，编译后还会用 `print-plan.py` 复核每个标题页/题目是否真的落在奇数页，不满足会直接报错。

> 手动编译单个文件时记得加 `--root .`，例如：
> ```bash
> typst compile Contest/abc480/e/main.typ out.pdf --root .
> ```

## 目录结构

```
.
├── build.sh                 # 一键编译脚本
├── print-plan.py            # 打印模式：计算留白页位置并做两遍编译
├── typst.toml               # 包信息
├── config.typ               # 全局配置（开关与文案）
├── lib.typ                  # 共享函数（make-problem / code-block 等）
├── style.typ                # 样式注入点（字体、代码块外观等）
├── index.typ                # 大合集入口
└── Contest/                 # 比赛根目录
    ├── <contest-id>/        # 一场比赛（如 AAAsample、abc480）
    │   ├── main.typ         # 比赛入口（标题页 + 汇总各题）
    │   └── <problem-id>/    # 一道题（如 a、b、e）
    │       ├── main.typ     # 题目入口（组装题面 + 题解）
    │       ├── <problem-id>.prob.typ   # 题面
    │       ├── <problem-id>.sol.typ    # 题解
    │       └── <problem-id>.cpp        # 参考代码
    └── ...
```

## 文件组织规范

### 命名约定

- 比赛目录名 = 比赛 id，如 `AAAsample`、`abc480`。
- 题目目录名 = 题目 id（单个小写字母或题号），如 `a`、`b`、`e`。
- 同一题目目录内，题面 / 题解 / 代码三个文件的文件名必须与 `problem-id` 一致：

  ```
  <problem-id>.prob.typ
  <problem-id>.sol.typ
  <problem-id>.cpp
  ```

  例如题目 id 为 `e` 时，文件必须是 `e.prob.typ`、`e.sol.typ`、`e.cpp`。

### 导入路径（务必按目录层级写对）

| 文件位置 | 导入 `lib.typ` 的路径 |
| --- | --- |
| 比赛入口 `Contest/<cid>/main.typ` | `../../lib.typ` |
| 题目文件 `Contest/<cid>/<pid>/*.typ` | `../../../lib.typ` |

> `index.typ` 位于根目录，直接 `#import "lib.typ": *`。

## 添加一道题

> **题解与代码留空约定**：本仓库目前只录入题面，不写题解。添加题目时，参考代码 `*.cpp` 一律留空（保持空文件）；题解 `*.sol.typ` 统一写成占位模板：导入 `code-block`、正文写一句 `TODO` 占位，并在文末调用 `#code-block(read("<pid>.cpp"))`。题面 `*.prob.typ` 正常填写。

以在比赛 `AAAsample` 下添加题目 `c` 为例：

1. 新建目录 `Contest/AAAsample/c/`。

2. 新建 `Contest/AAAsample/c/main.typ`（题目入口）：

   ```typ
   #import "../../../lib.typ": *

   #let contest-id = "AAAsample"      // 比赛 id（直接写死，勿 import 比赛入口）
   #let problem-id = "c"              // 题目 id
   #let title = "题目名称"             // 题目标题

   #let statement = include problem-id + ".prob.typ"
   #let solution = include problem-id + ".sol.typ"

   #let content_ = title_ => make-problem(
     contest-id: contest-id,
     problem-id: problem-id,
     title: title_,
     statement: statement,
     solution: solution,
   )
   #let content = content_(upper(problem-id) + "." + title)

   #show: article

   #content_(contest-id + " " + upper(problem-id) + "." + title)()
   ```

3. 新建 `Contest/AAAsample/c/c.prob.typ`（题面）：

   ````typ
   #import "../../../lib.typ": section, samples

   === 题目描述
   题目正文……

   === 输入格式
   ……

   === 输出格式
   ……

   === 样例

   #samples(
     ("输入内容……", "输出内容……", "1.in / 1.out"),
     ("……", "……", "2.in / 2.out"),
   )
   ````

   `#samples(...)` 一次收齐这道题的全部样例，两种版式各自渲染：

   - 正式模式：所有样例放进**同一张**表格，表头固定 `standard input` / `standard output`，每组样例占一行；
   - 紧凑模式：保持原来的样子，每组样例前显示小标题（如 `1.in / 1.out`），输入、输出各是一块代码。

   每组写作 `(输入, 输出)`，后两项可选：`(输入, 输出, 小标题)` 或 `(输入, 输出, 小标题, 补充说明)`。小标题只在紧凑模式显示，补充说明（如「第一组的答案是……」）在紧凑模式下紧跟该组样例，在正式模式下排在表格之后。交互题的多次运行可写 `"第一次运行"` / `"第二次运行"`。

4. 新建 `Contest/AAAsample/c/c.sol.typ`（题解，占位模板）：

   ```typ
   #import "../../../lib.typ": code-block

   TODO

   #code-block(read("c.cpp"))
   ```

5. 新建 `Contest/AAAsample/c/c.cpp`（参考代码）。

6. 在比赛入口 `Contest/AAAsample/main.typ` 中导入并挂载这道题：

   ```typ
   #import "c/main.typ": content as c

   #let contest = () => [
     = #title
     #a()
     #b()
     #c()
   ]
   ```

完成。运行 `./build.sh` 即可看到新增题目。

## 录入题目内容（读题与翻译）

题面内容通常来自 AtCoder 等 OJ。录入流程：

1. 抓取英文题面。AtCoder 题目页（`https://atcoder.jp/contests/<cid>/tasks/<cid>_<pid>?lang=en`）可能无法通过 `web_fetch` 访问（域名解析为非公网 IP），此时用 `curl` 抓取：

   ```bash
   curl -sS -A "Mozilla/5.0" \
     "https://atcoder.jp/contests/abc481/tasks/abc481_e?lang=en" \
     -o /tmp/abc481_e.html
   ```

2. 从 HTML 的 `lang-en` 区块提取各小节（Problem Statement / Constraints / Input / Output / Sample）。其中 `<var>…</var>` 是数学公式，`<pre>…</pre>` 是输入输出格式与样例。

3. 翻译为中文并填入 `*.prob.typ`：

   - 标题 `title` 保留 AtCoder 原始英文标题；
   - 小节标签用中文：`题目描述 / 约束条件 / 输入格式 / 输出格式 / 样例`；
   - 数学公式改写为 Typst 数学：`\le`→`<=`、`\ge`→`>=`、`\ne`→`!=`、`\times`→`times`、`\dots`→`dots` 等。

4. 输入输出格式与样例统一用 `` ``` `` 代码围栏（不要用 `#raw`），例如：

   ````typ
   ==== 1.in / 1.out

   ```
   1 2
   ```

   ```
   3
   ```
   ````

## 添加一场比赛

以添加比赛 `abc999`（含题目 `a`）为例：

1. 新建目录 `Contest/abc999/a/`，并按「添加一道题」的第 2~5 步创建四个文件（注意 `contest-id` 写 `"abc999"`，`problem-id` 写 `"a"`）。

2. 新建比赛入口 `Contest/abc999/main.typ`：

   ```typ
   #import "../../lib.typ": *

   #let title = "abc999"

   // 题目的 title 也导入，供封面列出题目清单
   #import "a/main.typ": content as a, title as a-title

   // 封面题目列表：((题号, 题名), ...)
   #let problems = (
     ("A", a-title),
   )

   // 供大合集导入：作为一节（正式模式先出标题页，紧凑模式用一级标题）
   #let contest = () => [
     #if layout == "formal" {
       contest-cover(title, problems: problems)
     } else {
       heading(level: 1, numbering: none, title)
     }
     #a()
   ]

   // 单独编译本场比赛（紧凑模式先输出目录；正式模式由标题页代替）
   #show: article
   #if layout != "formal" { outline(title: outline-title, depth: 2) }
   #contest()
   ```

3. 在大合集入口 `index.typ` 中导入并挂载这场比赛。无论比赛类别（AtCoder / ICPC / NOIP / Codeforces 等），一律添加到最后：`#import` 追加到 import 区末尾，`#contest_abc999.contest()` 追加到 `#outline(...)` 之后已有比赛的末尾，不要按类别插到中间。

   ```typ
   #import "Contest/abc999/main.typ" as contest_abc999

   #show: article
   #set document(title: "算法竞赛题解集")
   #outline(title: outline-title, depth: 2)

   #contest_abc999.contest()
   ```

> 如果某场比赛暂时只维护单题、不需要比赛入口，也可以省略第 2、3 步，仅创建题目目录；`./build.sh` 仍会自动编译该单题。

> 单独编译比赛入口时：紧凑模式先输出一份目录（`#outline`，列出本场比赛的各题标题，文案用 `outline-title`，深度与 `index.typ` 一致）；正式模式则先输出一页比赛封面。封面只包含比赛名（+ 可选英文名、日期、地点）与「题目列表」，不放置学校 logo；英文名、日期、地点通过 `contest-cover` 的 `subtitle` / `contest-date` / `location` 传入（如 `UESTC_XCPC_Fun_2026_Final`），不传则只显示比赛名与题目列表。

## 配置说明

所有开关与文案集中在 `config.typ`：

- `show-solution`：是否显示题解（`true` = 题解，`false` = 习题册）。紧凑模式默认显示；**正式模式默认关闭**（题册只放题面）。可用 `SOLUTION=on ./build.sh ...` 或 `--input show-solution=true` 覆盖。
- `solution-title`：题解小标题文案（默认「题解」）。
- `outline-title`：目录标题文案（默认「目录」）。
- `layout`：排版样式。`compact` 是原有紧凑样式（保留语法高亮、行号与代码框）；`formal` 模仿比赛题册，使用页眉、独立题页、每场比赛一页标题页和题目资源限制，**纯黑白**：代码只输出等宽纯文本，不要高亮、行号、底色和边框。正式模式的封面由 `contest-cover(title, subtitle: none, contest-date: none, location: none, problems: ())` 生成：比赛名、可选英文名/日期/地点，以及两列「题目列表」（不含学校 logo）。可在 `config.typ` 中设置默认值，或通过 `LAYOUT=formal ./build.sh ...` / `typst compile ... --input layout=formal` 临时选择。
- `print-mode`：打印模式（仅正式模式生效）。标题页与每道题都从纸张正面（奇数页）开始；若某题占奇数页、下一题会落到背面，就自动补一页「本页有意留白」。用 `./build.sh print`、`PRINT=on ./build.sh ...` 或 `--input print=true` 开启。留白位置由 `print-plan.py` 先排版测量、再回填编译，不需要手动加空页；单题编译不会插留白页。编译前还会再查一遍每个标题页/题目的起始页，发现落在偶数页就报错而不是静默产出错版。

题目入口的 `make-problem` 可选填 `time-limit` 和 `memory-limit`；没有填写时使用默认值 `2 seconds` / `512 megabytes`（正式模式会显示；输入输出固定为 `standard input` / `standard output`）。样例统一交给 `#samples(...)` 一次写完（每组 `(输入, 输出, 小标题, 补充说明)`，后两项可选），两种版式各自渲染：正式模式把**全部样例**并排放进同一张表格，表头固定 `standard input` / `standard output`，每组占一行；紧凑模式保持原来的样子——小标题（如 `1.in / 1.out`）加输入、输出两块代码。所有题面的样例都已改为该写法，不再直接放代码块。

正式模式下这张表不会被切成两半：放得下一页时整体排在“样例”标题之后（当前页放不下就整张挪到下一页）；只有表格本身高于一整页时才会跨页。

`UESTC_XCPC_Fun_2026_Final` 的题面根据扫描件识别、核对并录入为可编辑的 Typst 文字；样例输入和输出分别保存在各题目录的 `sample-*.in` / `sample-*.out` 中。原题的插图保留为图片。

所有样式集中在 `style.typ` 的 `article()` 函数体内（字体、字号、行距 `par.leading`、段距 `par.spacing`、标题与列表间距、代码块外观等），`set` / `show` 规则必须写在这里才能生效；两种版式分别有各自的行距/段距取值。

## 依赖

- [Typst](https://typst.app)（编译引擎）
- Python 3（仅 `PRINT=on` 打印模式会用到：`print-plan.py` 先排版测量留白位置）
- 字体：`LXGW WenKai`（霞鹜文楷，中文回退字体，可在 `style.typ` 中替换为你系统中已安装的中文字体）
- Typst 包：`@preview/codly:1.3.0`、`@preview/codly-languages:0.1.1`（仅紧凑模式用于代码高亮，首次编译会自动下载；正式模式是纯黑白排版，不加载这两个包）
