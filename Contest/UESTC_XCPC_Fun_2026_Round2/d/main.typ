#import "../../../lib.typ": *

#let contest-id = "UESTC_XCPC_Fun_2026_Round2"
#let problem-id = "d"
#let title = "Slacking Off with Git"

#let statement = include problem-id + ".prob.typ"
#let solution = include problem-id + ".sol.typ"

#let content_ = title_ => make-problem(
  contest-id: contest-id,
  problem-id: problem-id,
  title: title_,
  statement: statement,
  solution: solution,
)
#let content = content_(upper(problem-id) + "." + title)

#show: article

#content_(contest-id + " " + upper(problem-id) + "." + title)()
