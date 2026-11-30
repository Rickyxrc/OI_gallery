#import "config.typ": layout

#let contest-header = state("contest-header", (none, none))

// 正式版（比赛题册）的页边距与正文高度。正文高度用于判断样例表格能否整页放下，
// 改这里就等于同时改了版心和样例表格的“整页”阈值。
#let formal-margins = (top: 2.8cm, bottom: 2.5cm, x: 2.2cm)
#let formal-page-body = 29.7cm - formal-margins.top - formal-margins.bottom

// ============================================================
//  样式注入点：你所有的样式都写在这里。
//
//  重要：set / show 规则必须直接写在 article() 函数体内，
//        写在外层或嵌套函数里不会生效。
// ============================================================

#let article(body) = {
  set page(
    paper: "a4",
    margin: if layout == "formal" { formal-margins } else { 2cm },
    numbering: if layout == "formal" { none } else { "1" },
    header: if layout == "formal" { context {
      let info = contest-header.get()
      if info.first() != none {
        align(center)[#info.first()#if info.last() != none [\ #info.last()]]
        line(length: 100%, stroke: 0.5pt)
      }
    } } else { none },
    footer: if layout == "formal" { context align(center)[第 #counter(page).display() 页] } else { auto },
  )
  show heading.where(level: 2): it => if layout == "formal" {
    block(above: 0.4em, below: 0.5em, text(size: 16pt, weight: "bold", it.body))
  } else { it }
  show heading.where(level: 3): it => if layout == "formal" {
    block(above: 1.2em, below: 0.5em, text(size: 13pt, weight: "bold", it.body))
  } else { it }

  // 行距与段距：正式版紧凑（接近比赛题册），紧凑版略松（网页式阅读）。
  // leading 是行与行之间额外的间距，行高 = 1em + leading。
  set par(
    leading: if layout == "formal" { 0.52em } else { 0.6em },
    spacing: if layout == "formal" { 0.9em } else { 1.1em },
  )

  // 列表项之间留出呼吸空间（题面里常有分数、上下标，行会变高）。
  set list(spacing: if layout == "formal" { 0.55em } else { 0.7em })
  set enum(spacing: if layout == "formal" { 0.55em } else { 0.7em })

  // 正文字体字号：拉丁字母/数学用 New Computer Modern，中文回退到霞鹜文楷 LXGW WenKai
  set text(size: 11pt, lang: "zh", font: if layout == "formal" { ("New Computer Modern", "Songti SC", "LXGW WenKai") } else { ("New Computer Modern", "LXGW WenKai") })

  // 不显示标题编号，题号直接写在标题里（如 "A. 两数之和"）
  set heading(numbering: none)

  // ---- 自定义标题外观示例（可自行修改/删除）----
  // show heading: it => {
  //   set block(above: 1.4em, below: 0.7em)
  //   it
  // }

  // ---- 自定义代码块外观示例（可自行修改/删除）----
  // show raw.where(block: true): set block(
  //   fill: rgb("#f6f8fa"),
  //   inset: 10pt,
  //   radius: 4pt,
  // )

  if layout == "compact" {
    // 紧凑模式：保留 code-block 的语法高亮、行号与代码框。
    import "@preview/codly:1.3.0": *
    import "@preview/codly-languages:0.1.1": *

    show: codly-init.with()

    show raw.line: set text(
      font: (
        (name: "Consolas", covers: "latin-in-cjk"),
        "LXGW WenKai", // 中文字体（请替换为你系统中已安装的中文字体名）
      ),
    )

    body
  } else {
    // 正式模式：纯黑白排版。代码只保留等宽纯文本，
    // 不要语法高亮、行号、底色和边框；链接等也统一为黑色。
    show raw.where(block: true): set text(font: ("Consolas", "DejaVu Sans Mono", "LXGW WenKai Mono"), size: 9pt)
    show raw.where(block: true): it => {
      if it.lang == none { it } else { raw(it.text, block: true) }
    }
    show link: set text(fill: black)
    body
  }
}

// 题面/题解内的小节标签：不是真正的标题，因此不进目录、不参与编号，
// 层级也永远正确。外观在这里定义，可自由调整。
#let section(label) = block(above: 1.1em, below: 0.4em, strong(label))
