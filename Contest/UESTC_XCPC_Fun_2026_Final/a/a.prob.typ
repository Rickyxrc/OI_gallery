#import "../../../lib.typ": samples

=== 题目描述

“欢迎大家参赛！”菜猫代表十所主办学校走上台，“经过主办方认真研究，本次签到采用十选一的形式。”

台下的选手松了一口气：十道题里过一道，听起来还挺友好。

“十所学校里选一所，输出它的英文全称。”

刚打开算法模板的选手，又默默把模板关上了。

为了进一步降低大家的心理负担，主办方决定公开全部答案。以下十所学校共同主办本次比赛，按英文全称的字典序排列：

#table(
  columns: (auto, 1fr), stroke: 0.5pt, inset: 3pt,
  [*学校*], [*英文全称*],
  [阿坝师范学院], [Aba Teachers College],
  [成都东软学院], [Chengdu Neusoft University],
  [成都信息工程大学], [Chengdu University of Information Technology],
  [成都理工大学], [Chengdu University of Technology],
  [四川农业大学], [Sichuan Agricultural University],
  [四川大学], [Sichuan University],
  [西南民族大学], [Southwest Minzu University],
  [西南石油大学], [Southwest Petroleum University],
  [电子科技大学], [University of Electronic Science and Technology of China],
  [西华大学], [Xihua University],
)

“这道题真的没有别的要求吗？”

“有，”菜猫说，“只需要选择一所学校。如果把十所都写上，获得的将是十校联合颁发的 Wrong Answer。”

请任选上表中的一所学校，输出它的英文全称，完成签到。

菜猫对此充满信心，直到他看见有人开始复制样例。

=== 输入格式

本题没有输入。

=== 输出格式

输出一行，包含上表中任意一所学校的英文全称。

英文全称的单词、顺序和大小写须与表中一致，单词之间用一个空格分隔。不要输出中文校名、序号、引号或其他内容。

=== 样例

#samples(
  (read("sample-1.in"), read("sample-1.out"), "1.in / 1.out"),
)

=== 注释

样例输入中的“（本题输入为空）”仅为说明，实际输入文件不含任何数据。

Peking University 是北京大学的英文全称。北京大学在本题中友情出演样例，不在主办学校名单中；该输出仅演示格式，不是合法答案。实际提交时，请输出上表中任意一所学校的英文全称。
