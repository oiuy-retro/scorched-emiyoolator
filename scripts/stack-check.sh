#!/bin/bash
# Stage 30: what the drawing functions done as C leave on the stack below the
# stack pointer must be what the original's code leaves, byte for byte: the
# game's computer shopper (2d09:0165) reads a list there that it never fills,
# so leftovers decide what it buys. One session is run with the rewrites and
# with the originals, the functions below traced and called through their
# addresses (--stack-check), and the logs compared call by call
# (tools/stack_cmp.py) through pipes as the two run. Functions that only the listed ones call (set_colour,
# point, lineto, moveto, fg_rect, getimage, putimage) are covered by them.
# Usage: scripts/stack-check.sh TEST [MODE] (MODE defaults to 640x480)
set -u
cd "$(dirname "$0")/.." || exit 1
source <(grep -E '^(ms|pad)\(\)' scripts/equivalence.sh; sed -n '/^fresh()/,/^}/p' scripts/equivalence.sh)
t=$1; m=${2:-640x480}; O=${OUT:-build/eq}/stack; mkdir -p "$O"
L="draw_point,draw_box,draw_hline,draw_vline,gfx_0168,gfx_01dc,getpixel"
for k in x r; do fresh "$O/run_$k$t" "$m" "$t"; rm -f "$O/$k$t.log"; mkfifo "$O/$k$t.log"; done
a="--stack-check $L"
./build/host/scorch --dir "$O/run_x$t" --headless $(pad $t) --native --poll-clock $a --stack-log "$O/x$t.log" --ms "$(ms $t)" --script tests/$t.txt --log /dev/null &
./build/host/scorch --dir "$O/run_r$t" --headless $(pad $t) --native --poll-clock --no-rewrite $a --stack-log "$O/r$t.log" --ms "$(ms $t)" --script tests/$t.txt --log /dev/null &
r=$(python3 tools/stack_cmp.py "$O/x$t.log" "$O/r$t.log"); s=$?
wait
rm -rf "$O/run_x$t" "$O/run_r$t" "$O/x$t.log" "$O/r$t.log"
echo "$t ($m): $r"
exit $s
