# 算法竞赛题解集

基于 [Typst](https://typst.app) 的算法竞赛题解 / 习题册模板：把分散的题面、题解、代码编译成单本 PDF，也可单独编译某场比赛或某道题。

## 快速开始

```bash
./build.sh                                    # 全部：大合集 + 所有比赛 + 所有单题
./build.sh index                              # 只编译大合集
./build.sh contest Contest/abc480             # 只编译某场比赛
./build.sh problem Contest/abc480/e/main.typ  # 只编译某道题

./build.sh print                              # 打印版全集（正式版式 + 留白）→ build/print/
./build.sh print contest Contest/Collection-26.11   # 某场比赛的打印版

LAYOUT=formal ./build.sh contest Contest/UESTC_XCPC_Fun_2026_Final  # 正式题册版式（默认 compact）
SOLUTION=off ./build.sh                       # 习题册：只留题面，不印题解
SOLUTION=on LAYOUT=formal ./build.sh contest Contest/abc480         # 正式版式也带题解
```

产物均在 `build/` 下，目录结构镜像源文件；打印版单独输出到 `build/print/`，互不覆盖。手动编译单文件记得加 `--root .`，如 `typst compile Contest/abc480/e/main.typ out.pdf --root .`。

> 留白只在打印模式（`PRINT=on` / `./build.sh print`）下插入：标题页和每道题都从正面（奇数页）开始，上一块结束在正面时自动补一页「本页有意留白」。`build.sh` 编译后会用 `print-plan.py` 复核，落到偶数页直接报错。只用 `LAYOUT=formal` 不会补空白页。

## 目录结构

```
.
├── build.sh                 # 一键编译
├── print-plan.py            # 打印模式：测量留白位置后回填编译
├── typst.toml               # 包信息
├── config.typ               # 全局配置（开关与文案）
├── lib.typ                  # 共享函数（make-problem / samples / code-block 等）
├── style.typ                # 样式注入点（字体、代码块外观等）
├── index.typ                # 大合集入口
└── Contest/
    └── <contest-id>/        # 一场比赛（如 abc480）
        ├── main.typ         # 比赛入口（标题页 + 汇总各题）
        └── <problem-id>/    # 一道题（如 a、b、e）
            ├── main.typ               # 题目入口
            ├── <problem-id>.prob.typ  # 题面
            ├── <problem-id>.sol.typ   # 题解
            └── <problem-id>.cpp       # 参考代码
```

## 约定

- 比赛目录名 = 比赛 id（`abc480`）；题目目录名 = 题目 id（`a`、`b`、`e`）。
- 同一题目目录内，题面 / 题解 / 代码文件名必须等于题目 id：`e.prob.typ`、`e.sol.typ`、`e.cpp`。
- 题面 `*.prob.typ` 正常填写；题解 `*.sol.typ` 写成占位模板；参考代码 `*.cpp` 留空（本仓库目前只录题面）。
- 导入 `lib.typ` 的路径按层级写：比赛入口用 `../../lib.typ`，题目文件用 `../../../lib.typ`，`index.typ` 用 `"lib.typ"`。

## 添加一道题

> **题解与代码留空约定**：本仓库目前只录入题面，不写题解。添加题目时，参考代码 `*.cpp` 一律留空（保持空文件）；题解 `*.sol.typ` 统一写成占位模板：导入 `code-block`、正文写一句 `TODO` 占位，并在文末调用 `#code-block(read("<pid>.cpp"))`。题面 `*.prob.typ` 正常填写。

以在 `AAAsample` 下添加题目 `c` 为例，新建目录 `Contest/AAAsample/c/`。

**1. `main.typ`（题目入口）**

```typ
#import "../../../lib.typ": *

#let contest-id = "AAAsample"      // 比赛 id（写死，勿 import 比赛入口）
#let problem-id = "c"
#let title = "题目名称"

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

`make-problem` 还可传 `time-limit` / `memory-limit`，默认 `2 seconds` / `512 megabytes`（正式模式显示）。

**2. `c.prob.typ`（题面）**

```typ
#import "../../../lib.typ": section, samples

=== 题目描述
题目正文……

=== 约束条件
……

=== 输入格式
……

=== 输出格式
……

=== 样例
#samples(
  ("1 2", "3", "1.in / 1.out"),
  ("…", "…", "2.in / 2.out"),
)
```

`samples` 一次收齐全部样例：正式模式合并成一张表（表头固定 `standard input` / `standard output`，每组一行，表格放不下整张换页，仅在高于一页时才跨页）；紧凑模式保持「小标题 + 输入 + 输出」两块代码。每组写作 `(输入, 输出)`，后两项可选：`(输入, 输出, 小标题)`、`(输入, 输出, 小标题, 补充说明)`。小标题只在紧凑模式显示。

**3. `c.sol.typ`（题解占位）**

```typ
#import "../../../lib.typ": code-block

TODO

#code-block(read("c.cpp"))
```

**4. `c.cpp`（参考代码，留空）**

**5. 挂到比赛入口 `Contest/AAAsample/main.typ`**

```typ
#import "c/main.typ": content as c

#let contest = () => [
  = #title
  #a()
  #b()
  #c()
]
```

完成，运行 `./build.sh` 即可看到新题。

## 添加一场比赛

以 `abc999`（含题目 `a`）为例：

1. 新建 `Contest/abc999/a/`，按上一节第 1~4 步创建四个文件（`contest-id` 写 `"abc999"`，`problem-id` 写 `"a"`）。
2. 新建比赛入口 `Contest/abc999/main.typ`：

   ```typ
   #import "../../lib.typ": *

   #let title = "abc999"

   // 题目的 title 也导入，供封面列出题目清单
   #import "a/main.typ": content as a, title as a-title

   // 封面题目列表：((题号, 题名), ...)
   #let problems = (("A", a-title),)

   // 供大合集导入：正式模式先出标题页，紧凑模式用一级标题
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

3. 在 `index.typ` 中**追加**到末尾（不按 AtCoder / ICPC / NOIP 等类别插队）：`#import "Contest/abc999/main.typ" as contest_abc999` 加在 import 区末尾，`#contest_abc999.contest()` 加在已有比赛之后。

> 只维护单题、不需要比赛入口时，可跳过第 2、3 步，`./build.sh` 仍会编译该单题。

## 版式与配置

开关与文案集中在 `config.typ`，也可用环境变量或 `--input` 临时覆盖：

| 配置 | 说明 |
| --- | --- |
| `layout` | `compact`（默认，代码高亮 + 行号 + 边框）或 `formal`（纯黑白题册：页眉、独立题页、每场比赛一页封面、显示资源限制） |
| `show-solution` | 是否印题解。紧凑模式默认开，正式模式默认关 |
| `print-mode` | 打印留白，仅在正式模式生效 |
| `solution-title` / `outline-title` | 「题解」「目录」文案 |

正式模式的封面由 `contest-cover(title, subtitle:, contest-date:, location:, problems:)` 生成，含比赛名、可选英文名 / 日期 / 地点，以及两列「题目列表」，不放学校 logo。所有样式集中在 `style.typ` 的 `article()` 内（字体、字号、`par.leading`、`par.spacing`、标题间距、代码块外观等），`set` / `show` 规则写在这里才生效。

## 录入题面

题面多来自 AtCoder。若 `web_fetch` 打不开（域名解析为非公网 IP），改用 `curl`：

```bash
curl -sS -A "Mozilla/5.0" \
  "https://atcoder.jp/contests/abc481/tasks/abc481_e?lang=en" \
  -o /tmp/abc481_e.html
```

从 HTML 的 `lang-en` 区块提取各小节（`<var>` 是公式，`<pre>` 是格式与样例），翻译时：标题保留英文原文；小节用 `题目描述 / 约束条件 / 输入格式 / 输出格式 / 样例`；数学改写为 Typst 写法（`\le`→`<=`、`\ge`→`>=`、`\ne`→`!=`、`\times`→`times`、`\dots`→`dots`）；输入输出格式与样例统一用 `#samples(...)` 或代码围栏，不要用 `#raw`。

`UESTC_XCPC_Fun_2026_Final` 的题面据扫描件识别录入，样例另存为各题目录下的 `sample-*.in` / `sample-*.out`，原题插图保留为图片。

## 依赖

- [Typst](https://typst.app)（编译引擎）
- Python 3（仅打印模式需要，`print-plan.py` 先测量留白位置）
- 字体 `LXGW WenKai`（霞鹜文楷，中文回退字体，可在 `style.typ` 换成系统中已有中文字体）
- Typst 包 `@preview/codly:1.3.0`、`@preview/codly-languages:0.1.1`（仅紧凑模式高亮用，首次编译自动下载）
