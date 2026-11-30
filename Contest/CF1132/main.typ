#import "../../lib.typ": *

#let title = "Codeforces Round 1132 (Div. 2)"

#import "a1/main.typ": content as a1, title as a1-title
#import "a2/main.typ": content as a2, title as a2-title
#import "b/main.typ": content as b, title as b-title
#import "c1/main.typ": content as c1, title as c1-title
#import "c2/main.typ": content as c2, title as c2-title

// 封面题目列表
#let problems = (
  ("A1", a1-title),
  ("A2", a2-title),
  ("B", b-title),
  ("C1", c1-title),
  ("C2", c2-title),
)

// 供大合集导入：作为一节（比赛标题 + 各题）
#let contest = () => [
  #if layout == "formal" {
    contest-cover(title, problems: problems)
  } else {
    heading(level: 1, numbering: none, title)
  }
  #a1()
  #a2()
  #b()
  #c1()
  #c2()
]

// 单独编译本场比赛（单级目录，先输出目录）
#show: article
#if layout != "formal" { outline(title: outline-title, depth: 2) }
#contest()
