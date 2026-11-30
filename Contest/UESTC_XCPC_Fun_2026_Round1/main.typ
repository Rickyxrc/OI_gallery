#import "../../lib.typ": *

#let title = "The 17th UESTC Fun Programming Contest Round 1"

#import "a/main.typ": content as a, title as a-title
#import "b/main.typ": content as b, title as b-title
#import "c/main.typ": content as c, title as c-title
#import "d/main.typ": content as d, title as d-title
#import "e/main.typ": content as e, title as e-title
#import "f/main.typ": content as f, title as f-title

// 封面题目列表
#let problems = (
  ("A", a-title),
  ("B", b-title),
  ("C", c-title),
  ("D", d-title),
  ("E", e-title),
  ("F", f-title),
)

// 供大合集导入：作为一节（比赛标题 + 各题）
#let contest = () => [
  #if layout == "formal" {
    contest-cover(title, problems: problems)
  } else {
    heading(level: 1, numbering: none, title)
  }
  #a()
  #b()
  #c()
  #d()
  #e()
  #f()
]

// 单独编译本场比赛（单级目录，先输出目录）
#show: article
#if layout != "formal" { outline(title: outline-title, depth: 2) }
#contest()
