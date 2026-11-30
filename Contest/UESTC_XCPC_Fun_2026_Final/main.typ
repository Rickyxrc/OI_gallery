#import "../../lib.typ": *

#let title = "2026 四川地区联合新生赛"
#let subtitle = "Sichuan Freshman Programming Contest 2026"
#let contest-date = "2026 年 11 月 29 日"
#let location = "Chengdu, China"
#import "a/main.typ": content as a, title as a-title
#import "b/main.typ": content as b, title as b-title
#import "c/main.typ": content as c, title as c-title
#import "d/main.typ": content as d, title as d-title
#import "e/main.typ": content as e, title as e-title
#import "f/main.typ": content as f, title as f-title
#import "g/main.typ": content as g, title as g-title
#import "h/main.typ": content as h, title as h-title
#import "i/main.typ": content as i, title as i-title
#import "j/main.typ": content as j, title as j-title
#import "k/main.typ": content as k, title as k-title
#import "l/main.typ": content as l, title as l-title
#import "m/main.typ": content as m, title as m-title

// 封面题目列表
#let problems = (
  ("A", a-title),
  ("B", b-title),
  ("C", c-title),
  ("D", d-title),
  ("E", e-title),
  ("F", f-title),
  ("G", g-title),
  ("H", h-title),
  ("I", i-title),
  ("J", j-title),
  ("K", k-title),
  ("L", l-title),
  ("M", m-title),
)

#let contest = () => [
  #if layout == "formal" {
    contest-cover(
      title,
      subtitle: subtitle,
      contest-date: contest-date,
      location: location,
      problems: problems,
    )
  } else {
    heading(level: 1, numbering: none, title)
  }
  #a()
  #b()
  #c()
  #d()
  #e()
  #f()
  #g()
  #h()
  #i()
  #j()
  #k()
  #l()
  #m()
]

#show: article
#if layout != "formal" { outline(title: outline-title, depth: 2) }
#contest()
