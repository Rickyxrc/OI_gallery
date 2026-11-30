// ============================================================
//  全局配置：开关与文案
// ============================================================

// 版式：compact 保留原有样式；formal 模仿比赛题册。
// 可用 --input layout=formal 临时覆盖。
#let layout = sys.inputs.at("layout", default: "compact")
#assert(layout in ("compact", "formal"), message: "layout 必须为 compact 或 formal")

// 是否显示题解。正式模式默认关闭（题册只放题面），紧凑模式默认开启。
// 可用 --input show-solution=true/false 或 SOLUTION=on/off 覆盖。
#let show-solution = (
  sys.inputs.at("show-solution", default: if layout == "formal" { "false" } else { "true" }) == "true"
)

// 题解小标题文案
#let solution-title = "题解"

// 目录标题文案
#let outline-title = "目录"

// 打印模式：仅在正式模式下生效。标题页与每道题都从纸张正面（奇数页）开始；
// 若某题占奇数页（结束在正面），会自动补一页“本页有意留白”，让下一题回到正面。
// 可用 PRINT=on（build.sh）或 --input print=true 开启。
#let print-input = sys.inputs.at("print", default: "false")
#let print-mode = layout == "formal" and print-input in ("true", "on", "1", "yes")
