#import "style.typ": article, section, contest-header, formal-page-body
#import "config.typ": outline-title, show-solution, solution-title, layout, print-mode

#let code-block(content, lang: "cpp") = raw(content, lang: lang, block: true)

// ============================================================
//  打印模式辅助
// ============================================================

// 题目未填写资源限制时使用的默认值。
#let default-time-limit = "2 seconds"
#let default-memory-limit = "512 megabytes"

// 打印模式下需要留白的位置，由 print-plan.py 预计算后通过
// --input blank-before="a,b,cover:xxx" 传入（逗号分隔）。
#let blank-keys = if print-mode {
  sys.inputs.at("blank-before", default: "")
    .split(",")
    .map(s => s.trim())
    .filter(s => s != "")
} else { () }
#let needs-blank(key) = key in blank-keys

// 一页“有意留白”：不显示页眉页脚，正文居中提示。
#let blank-page() = page(header: none, footer: none, fill: white)[
  #align(center + horizon, text(size: 11pt, fill: luma(150))[本页有意留白])
]

// 记录每个元素起始页，供 print-plan.py 计算留白位置。
#let mark-page(kind, key) = context metadata((kind: kind, key: key, page: here().page()))

// 比赛标题页：比赛名 + 英文名 + 日期 + 地点 + 题目列表（不含学校 logo）。
// problems 为 ((题号, 题名), ...)，按顺序排成两列表格。
#let contest-cover(
  title,
  subtitle: none,
  contest-date: none,
  location: none,
  problems: (),
) = {
  let key = "cover:" + title
  pagebreak(weak: true)
  if needs-blank(key) { blank-page() }
  let body = {
    set align(center)
    show heading.where(level: 1): set text(size: 26pt, weight: "bold")
    show heading.where(level: 1): set block(above: 0pt, below: 0pt)
    heading(level: 1, numbering: none, title)
    if subtitle != none {
      v(1.2em)
      text(size: 11pt, tracking: 0.05em, subtitle)
    }
    if contest-date != none {
      v(3em)
      text(size: 11pt, contest-date)
    }
    if location != none {
      v(1.3em)
      text(size: 10pt, fill: luma(70), location)
    }
    if problems.len() > 0 {
      v(if contest-date != none { 6.4cm } else { 2.2cm })
      text(size: 15pt, weight: "bold")[题目列表]
      v(1.3em)
      grid(
        columns: (1.2em, auto),
        column-gutter: 1.6em,
        row-gutter: 0.7em,
        align: left,
        ..problems.flatten(),
      )
    }
  }
  page(header: none, footer: none, fill: white, {
    mark-page("cover", key)
    if contest-date != none {
      v(2.5cm)
      body
    } else {
      align(center + horizon, block(width: 100%, body))
    }
  })
}

// ============================================================
//  题目
// ============================================================

#let make-problem(
  contest-id: none,
  problem-id: none,
  title: none,
  statement: none,
  solution: none,
  time-limit: none,
  memory-limit: none,
) = () => [
  #let time-limit = if time-limit == none { default-time-limit } else { time-limit }
  #let memory-limit = if memory-limit == none { default-memory-limit } else { memory-limit }
  #let key = contest-id + "/" + problem-id
  #if layout == "formal" {
    contest-header.update(if contest-id == "UESTC_XCPC_Fun_2026_Final" {
      ("2026 四川地区联合新生赛", "Chengdu, China, 2026/11/29")
    } else { (contest-id, none) })
    pagebreak(weak: true)
    if needs-blank(key) { blank-page() }
    mark-page("problem", key)
  }
  == #if layout == "formal" [题目 ]#title
  #if layout == "formal" [
    #block(inset: (left: 1.5em), below: 1em)[
      输入文件：#h(1em) #raw("standard input") \
      输出文件：#h(1em) #raw("standard output") \
      时间限制：#h(1em) #time-limit \
      内存限制：#h(1em) #memory-limit
    ]
  ]
  #statement

  #if show-solution [
    === #solution-title
    #solution
  ]
  #if layout == "formal" {
    mark-page("end", key)
  }
]

// 样例是纯文本，避免代码高亮器加入行号或背景。
#let sample-lines(value) = {
  // read() 读到的文件通常以换行结尾，去掉它，免得表格底部多出一个空行。
  let body = if type(value) == str { value.trim(regex("\n+$")) } else { value }
  set par(leading: 0.4em)
  text(font: ("Consolas", "DejaVu Sans Mono", "LXGW WenKai Mono"), size: 9pt, {
    for (i, line) in body.split("\n").enumerate() {
      if i > 0 { linebreak() }
      if line == "" { sym.zws } else { line }
    }
  })
}

// 样例板块：一道题的全部样例交给一次调用，保证正式模式只出一张表。
//
//   #samples(
//     ("输入 1", "输出 1", "1.in / 1.out"),
//     ("输入 2", "输出 2", "2.in / 2.out"),
//   )
//
// 每组是数组 (输入, 输出)，后两项可选：[小标题, 补充说明]。
//   正式模式：所有样例放进同一张表，表头固定 standard input / standard output，
//             不使用小标题，补充说明排在表格之后。
//   紧凑模式：保持原样——小标题加输入、输出两块代码，补充说明紧随其后。
#let samples(..groups) = {
  let entries = groups.pos().map(g => {
    if type(g) != array or g.len() < 2 {
      panic("samples(): 每组样例要写成 (输入, 输出) 这样的数组")
    }
    (
      input: g.at(0),
      output: g.at(1),
      label: if g.len() >= 3 { g.at(2) } else { none },
      note: if g.len() >= 4 { g.at(3) } else { none },
    )
  })
  if entries.len() == 0 { return }
  if layout == "formal" {
    context {
      let tbl = table(
        columns: (1fr, 1fr),
        stroke: 0.5pt,
        inset: 5pt,
        align: (col, row) => if row == 0 { center } else { left },
        table.header([#raw("standard input")], [#raw("standard output")]),
        // 每个单元格整体不可分割，跨页时整行一起挪到下一页，不会把一组样例切成两半。
        ..entries.map(e => (
          block(breakable: false, sample-lines(e.input)),
          block(breakable: false, sample-lines(e.output)),
        )).flatten(),
      )
      // 整张表放得下一页时不跨页：情愿整体挪到下一页，也不把表格切成两半。
      let fits-page = measure(block(width: 100%, tbl)).height <= formal-page-body
      block(breakable: not fits-page, width: 100%, above: 0.8em, below: 0.8em, tbl)
    }
    for e in entries {
      if e.note != none { e.note }
    }
  } else {
    for e in entries {
      if e.label != none { heading(level: 4, numbering: none, e.label) }
      raw(e.input, block: true)
      raw(e.output, block: true)
      if e.note != none { e.note }
    }
  }
}
