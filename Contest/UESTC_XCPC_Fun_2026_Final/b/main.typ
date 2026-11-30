#import "../../../lib.typ": *

#let contest-id = "UESTC_XCPC_Fun_2026_Final"
#let problem-id = "b"
#let title = "啊，仿佛昨日隐形的边重现"
#let statement = include problem-id + ".prob.typ"
#let solution = include problem-id + ".sol.typ"
#let content_ = title_ => make-problem(
  contest-id: contest-id, problem-id: problem-id, title: title_,
  statement: statement, solution: solution,
  time-limit: "1 second", memory-limit: "1024 megabytes",
)
#let content = content_(upper(problem-id) + ". " + title)
#show: article
#if layout == "formal" { content() } else { content_(contest-id + " " + upper(problem-id) + ". " + title)() }
