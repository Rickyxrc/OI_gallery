#import "../../lib.typ": *

#let title = "ICPC2026_Wuhan"

#import "d/main.typ": content as d, title as d-title
#import "g/main.typ": content as g, title as g-title
#import "j/main.typ": content as j, title as j-title
#import "k/main.typ": content as k, title as k-title

// 封面题目列表
#let problems = (
  ("D", d-title),
  ("G", g-title),
  ("J", j-title),
  ("K", k-title),
)

// 供大合集导入：作为一节（比赛标题 + 各题）
#let contest = () => [
  #if layout == "formal" {
    contest-cover(title, problems: problems)
  } else {
    heading(level: 1, numbering: none, title)
  }
  #d()
  #g()
  #j()
  #k()
]

// 单独编译本场比赛（单级目录）
#show: article
#if layout != "formal" { outline(title: outline-title, depth: 2) }
#contest()
