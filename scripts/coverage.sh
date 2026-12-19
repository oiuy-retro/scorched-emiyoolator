#!/bin/sh
# Which of the game's translated functions (build/gen) the recorded sessions
# run: give it the --entries-out files of interpreter runs (equivalence.sh
# writes them to build/eq/*.ent). Prints how many are reached, then every
# translated function with "ran" or "never ran", by segment. A function the
# recordings never reach cannot be checked, so it is not rewritten until a
# recording reaches it (docs/REWRITE_PLAN.md).
# Usage: scripts/coverage.sh build/eq/*.ent > coverage.txt
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
tmp="${TMPDIR:-/tmp}/coverage.$$"
mkdir -p "$tmp" || exit 1
grep -ho "^void f_[0-9a-f]*_[0-9a-f]*" "$ROOT"/build/gen/seg_*.c | sed 's/^void f_//; s/_/:/' | sort -u > "$tmp/all"
cat "$@" | grep -v '^#' | awk '{print $1}' | sort -u > "$tmp/hit"
comm -12 "$tmp/all" "$tmp/hit" > "$tmp/ran"
all=$(wc -l < "$tmp/all")
ran=$(wc -l < "$tmp/ran")
echo "translated functions the recordings run: $ran of $all ($((ran * 100 / all))%)"
echo "from $# runs: $*"
echo
comm -23 "$tmp/all" "$tmp/ran" | sed 's/$/ never ran/' > "$tmp/never"
sed 's/$/ ran/' "$tmp/ran" | cat - "$tmp/never" | sort
rm -rf "$tmp"
