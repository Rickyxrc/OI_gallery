#import "../../lib.typ": *

#let title = "The 17th UESTC Fun Programming Contest Round 2"

#import "b/main.typ": content as b
#import "c/main.typ": content as c
#import "d/main.typ": content as d
#import "e/main.typ": content as e

// 供大合集导入：作为一节（比赛标题 + 各题）
#let contest = () => [
  = #title
  #b()
  #c()
  #d()
  #e()
]

// 单独编译本场比赛（单级目录，先输出目录）
#show: article
#outline(title: outline-title, depth: 2)
#contest()
