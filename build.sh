#!/usr/bin/env bash
# 一键编译脚本。用法：
#   ./build.sh                                # 全部：大合集 + 所有比赛 + 所有单题
#   ./build.sh index                          # 只编译大合集
#   ./build.sh contest Contest/at123          # 只编译某场比赛
#   ./build.sh problem Contest/at123/a/a.typ  # 只编译某道题
#   ./build.sh print                          # 打印版全集：正式模式 + 打印留白
#   ./build.sh print contest Contest/at123    # 只编译某场比赛的打印版
#
# 题解开关（关闭 => 习题册样式）：SOLUTION=off ./build.sh ...
# 正式模式（比赛题册版式）：LAYOUT=formal ./build.sh ...
# 打印模式（正式模式下让每题从纸张正面开始，必要时补“本页有意留白”）：
#   LAYOUT=formal PRINT=on ./build.sh ...
#
# 默认输出到 build/（紧凑模式）；print 输出到 build/print/（正式打印版），
# 两种产物分开放，互不覆盖。也可以自己指定：OUT=... ./build.sh ...
# 手动编译单文件时记得加 --root .，例如：
#   typst compile Contest/at123/a/a.typ a.pdf --root .
set -euo pipefail
shopt -s nullglob
ROOT=$(cd "$(dirname "$0")" && pwd)
cd "$ROOT"
# print 子命令：正式模式 + 打印留白，默认输出到 build/print（可用 OUT 覆盖）。
if [ "${1:-}" = "print" ]; then
  shift
  LAYOUT=formal
  PRINT=on
  if [ -z "${OUT:-}" ]; then OUT=build/print; fi
fi
OUT=${OUT:-build}
# 题解默认值：正式模式默认不显示题解（纯题册），紧凑模式默认显示。
case "${SOLUTION:-auto}" in
  off|false|0|no) SHOW=false ;;
  on|true|1|yes) SHOW=true ;;
  *) if [ "${LAYOUT:-compact}" = "formal" ]; then SHOW=false; else SHOW=true; fi ;;
esac
case "${PRINT:-false}" in
  on|true|1|yes) PRINT_MODE=true ;;
  *) PRINT_MODE=false ;;
esac

# c <源文件> <输出> [是否启用打印留白，默认 yes]
# 打印模式的留白页位置需要先排版一次才能算出，因此交给 print-plan.py 做两遍编译；
# 单题编译不插留白页（“只在编译比赛的时候留空页”）。
c() {
  local src=$1 out=$2 allow_print=${3:-yes}
  mkdir -p "$(dirname "$out")"
  echo "=> $src  ->  $out"
  if [ "$allow_print" = "yes" ] && [ "$PRINT_MODE" = true ] && [ "${LAYOUT:-compact}" = "formal" ]; then
    python3 "$ROOT/print-plan.py" "$src" "$out" "$ROOT" "$SHOW" "$LAYOUT"
  else
    typst compile "$src" "$out" --root "$ROOT" \
      --input "show-solution=$SHOW" \
      --input "layout=${LAYOUT:-compact}" \
      --input "print=false"
  fi
}

case "${1:-all}" in
  index)
    c index.typ "$OUT/index.pdf"
    ;;
  contest)
    c "$2/main.typ" "$OUT/$2/main.pdf"
    ;;
  problem)
    c "$2" "$OUT/${2%.typ}.pdf" no
    ;;
  *)
    c index.typ "$OUT/index.pdf"
    for m in Contest/*/main.typ; do
      c "$m" "$OUT/${m%/main.typ}/main.pdf"
    done
    for p in Contest/*/*/*.typ; do
      b=$(basename "$p")
      case "$b" in *.prob.typ|*.sol.typ) continue;; esac
      c "$p" "$OUT/${p%.typ}.pdf" no
    done
    ;;
esac
echo "完成，输出目录：$OUT"