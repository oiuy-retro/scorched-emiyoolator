#!/bin/sh
# Names change nothing but names: translate the game with tools/names.txt and
# without it, take the names back out of the first, and the two must be the
# same byte for byte. Needs the game (Original_EXE/SCORCH.EXE).
# Usage: scripts/names-check.sh
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT" || exit 1
make build/tools/recomp >/dev/null || exit 1
T=build/names-check
rm -rf "$T"; mkdir -p "$T/named" "$T/plain"
E=""; [ -f tools/entries.txt ] && E=tools/entries.txt
build/tools/recomp Original_EXE/SCORCH.EXE "$T/named" $E --names tools/names.txt 2>/dev/null || exit 1
build/tools/recomp Original_EXE/SCORCH.EXE "$T/plain" $E 2>/dev/null || exit 1
for f in "$T"/named/*.c "$T"/named/*.h; do
	sed -e 's/\(f_[0-9a-f]\{4\}_[0-9a-f]\{4\}\)_[a-z0-9_]*/\1/g' \
	    -e '1s/ of the game, .*\*\// of the game *\//' "$f" > "$f.plain"
	mv "$f.plain" "$f"
done
if diff -r "$T/named" "$T/plain" >/dev/null; then
	n=$(grep -c '^[0-9a-f]*:[0-9a-f]* ' tools/names.txt)
	m=$(grep -c '^module ' tools/names.txt)
	g=$(grep -c '^module [0-9a-f]* [a-z0-9_]* ?' tools/names.txt)
	f=$(grep -c '^void f_' "$T/plain/funcs.h")
	s=$(ls "$T"/plain/seg_*.c | wc -l)
	echo "names: only names differ ($n of $f functions named, $m of $s code segments sorted into parts of the game, $g of those by a guess)"
else
	echo "names: the code DIFFERS, not only the names"
	diff -r "$T/named" "$T/plain" | head -20
	exit 1
fi
# the names of the game's variables in the rewrites (tools/dg_names.py): the
# same machine code with them as with the offsets
python3 tools/dg_names.py --check || exit 1
