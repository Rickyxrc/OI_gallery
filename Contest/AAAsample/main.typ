#import "../../lib.typ": *

#let title = "AAAsample"

#import "a/main.typ": content as a, title as a-title
#import "b/main.typ": content as b, title as b-title

// 封面题目列表
#let problems = (
  ("A", a-title),
  ("B", b-title),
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
]

// 单独编译本场比赛（单级目录）
#show: article
#if layout != "formal" { outline(title: outline-title, depth: 2) }
// #set document(title: title)
#contest()
