#import "../../lib.typ": *

#let title = "abc480"

#import "e/main.typ": content as e, title as e-title
#import "f/main.typ": content as f, title as f-title

// 封面题目列表
#let problems = (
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
  #e()
  #f()
]

// 单独编译本场比赛（单级目录）
#show: article
#if layout != "formal" { outline(title: outline-title, depth: 2) }
#contest()
