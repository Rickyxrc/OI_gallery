#!/usr/bin/env python3
"""计算并编译“打印模式”文档。

打印模式下，比赛标题页和每道题都必须从纸张正面（奇数页）开始。若前一块
内容结束在正面（奇数页），下一块就会落在背面，需要补一页“本页有意留白”。

第几页取决于内容排版结果，无法在一次排版内可靠地自洽（Typst 的布局迭代
会因级联位移而不收敛）。因此这里分两步、必要时多轮：

1. 用 `typst query` 跑排版，取出每个标题页 / 题目的起始页与页数；
2. 按顺序模拟分页，算出哪些位置需要留白；
3. 带着 `--input blank-before=...` 再跑一遍，直到留白计划不再变化（通常 1~2 轮）；
4. 用最终计划正式编译出 PDF。

用法：
  print-plan.py <输入.typ> <输出.pdf> <项目根目录> <show-solution> <layout> [typst]
"""

import json
import subprocess
import sys


def run(cmd):
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode != 0:
        sys.stderr.write(result.stderr)
        raise SystemExit(result.returncode)
    return result.stdout


def collect(metas):
    """按文档顺序返回 [(key, 起始页, 页数)]。"""
    items, starts = [], {}
    for m in metas:
        value = m.get("value", m)
        kind, key, page = value.get("kind"), value.get("key"), value.get("page")
        if kind == "cover":
            items.append((key, page, 1))
        elif kind == "problem":
            starts[key] = page
        elif kind == "end":
            items.append((key, starts[key], page - starts[key] + 1))
    return items


def plan_from(items, current):
    """由当前排版反推“不留白时”的起始页，再模拟分页算出留白位置。"""
    base, seen = [], 0
    for key, start, length in items:
        base.append((key, start - seen - (1 if key in current else 0), length))
        if key in current:
            seen += 1

    blanks, shift = [], 0
    for key, start, _length in base:
        if (start + shift) % 2 == 0:
            blanks.append(key)
            shift += 1
    return blanks


def main():
    if len(sys.argv) < 6:
        sys.stderr.write(__doc__)
        raise SystemExit(2)

    src, out, root, show, layout = sys.argv[1:6]
    typst = sys.argv[6] if len(sys.argv) > 6 else "typst"

    common = [
        "--root", root,
        "--input", f"layout={layout}",
        "--input", f"show-solution={show}",
    ]

    plan = []
    converged = False
    for _ in range(6):
        probe = run([
            typst, "query", src, "metadata", *common,
            "--input", "print=true",
            "--input", f"blank-before={','.join(plan)}",
        ])
        items = collect(json.loads(probe or "[]"))
        new_plan = plan_from(items, plan)
        if new_plan == plan:
            converged = True
            break
        plan = new_plan
    if not converged:
        print("   警告：留白计划未收敛，请检查内容是否有奇数页/偶数页反复变化", file=sys.stderr)

    if plan:
        print(f"   打印模式留白：{len(plan)} 页")

    # 复核：标题页与每道题都必须从纸张正面（奇数页）开始。
    probe = run([
        typst, "query", src, "metadata", *common,
        "--input", "print=true",
        "--input", f"blank-before={','.join(plan)}",
    ])
    items = collect(json.loads(probe or "[]"))
    wrong = [key for key, start, _ in items if start % 2 == 0]
    if wrong:
        raise SystemExit(
            "错误：以下内容没有从纸张正面开始（奇数页），请检查留白计划：\n  "
            + "\n  ".join(f"{key}（第 {start} 页）" for key, start, _ in items if start % 2 == 0)
        )
    print(f"   复核通过：{len(items)} 个起始页均为奇数页")

    run([
        typst, "compile", src, out, *common,
        "--input", "print=true",
        "--input", f"blank-before={','.join(plan)}",
    ])


if __name__ == "__main__":
    main()
