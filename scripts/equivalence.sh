#!/bin/sh
# Equivalence check: the recompiled build and the interpreter must produce
# byte-identical event traces (state at every interrupt delivery) for each
# test session in tests/, and the result must not depend on the frame rate.
# The same holds with the native routines on (--native, hal.c): there the
# recompiled build is compared with the interpreter running them too, with
# the native heap (nheap.c, on with --native) and without it.
# A session at a screen mode bigger than 1024x768 (tests/big.txt, desktop
# builds, native routines only) compares the recompiled build with the
# interpreter too, and so does the same session at 3840x2160 with the
# pieces twice as big (--scale-style pieces --picture-scale 2), and a
# session that reaches the shop that way (tests/shop_big.txt).
# On the poll clock (--poll-clock: time moves only when the game looks at it,
# so the result does not depend on how many instructions any code takes), a
# match of four computer players (tests/ai4.txt) must give the same trace in
# the recompiled build and the interpreter, and the same picture in every one
# of its 18,000 frames with the native heap and without it.
# The interpreter runs also list the game functions they reach: the summary
# (scripts/coverage.sh) is in build/eq/coverage.txt.
# Usage: scripts/equivalence.sh [arm]   (arm: also run the Miyoo build under
# QEMU via docker --platform linux/arm/v7 and compare it with the PC)
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT" || exit 1
OUT=build/eq
mkdir -p "$OUT" build/shots

ms() { case $1 in ai4) echo 300000;; cover) echo 90000;; mouse) echo 7000;; big) echo 60000;; shop_big) echo 120000;; walkfire) echo 18500;; mod2) echo 21600;; rounds) echo 240000;; weapons) echo 150000;; esac; }
pad() { case $1 in cover|ai4) echo "";; *) echo "--pad";; esac; }
fresh() { # a clean game directory with the port's first-start settings
	rm -rf "$1"; mkdir -p "$1"
	cp Original_EXE/* "$1"/
	printf 'GRAPHICS_MODE=%s\n' "${2:-320x240}" > "$1/SCORCH.CFG"
}
run() { # binary test name extra-args [graphics mode]
	d=$OUT/run_$3; fresh "$d" "${5:-}"
	./build/host/$1 --dir "$d" --headless $(pad $2) $4 --ms "$(ms $2)" --script tests/$2.txt \
		--trace-events "$OUT/$3.txt" --log "$OUT/$3.log"
}

make host interp >/dev/null || exit 1
for t in cover mouse walkfire mod2 rounds weapons; do
	run scorch $t c_$t "" &
	run scorch-interp $t i_$t "--entries-out $OUT/i_$t.ent" &
	run scorch $t f30_$t "--fps 30" &
	run scorch $t n_$t "--native" &
	run scorch-interp $t ni_$t "--native --entries-out $OUT/ni_$t.ent" &
	run scorch $t nd_$t "--native --no-native-heap" &
	run scorch-interp $t nid_$t "--native --no-native-heap" &
done
run scorch big n_big "--native" 1920x1200 &
run scorch-interp big ni_big "--native" 1920x1200 &
run scorch big n_pieces "--native --scale-style pieces --picture-scale 2" 3840x2160 &
run scorch-interp big ni_pieces "--native --scale-style pieces --picture-scale 2" 3840x2160 &
run scorch shop_big n_shop "--native --scale-style pieces --picture-scale 2" 3840x2160 &
run scorch-interp shop_big ni_shop "--native --scale-style pieces --picture-scale 2" 3840x2160 &
run scorch ai4 p_ai4 "--native --poll-clock --frame-log-all $OUT/p_ai4.frames" 640x480 &
run scorch-interp ai4 pi_ai4 "--native --poll-clock --entries-out $OUT/pi_ai4.ent" 640x480 &
run scorch ai4 pd_ai4 "--native --no-native-heap --poll-clock --frame-log-all $OUT/pd_ai4.frames" 640x480 &
wait
fail=0
for t in cover mouse walkfire mod2 rounds weapons; do
	for v in c f30; do
		if cmp -s "$OUT/${v}_$t.txt" "$OUT/i_$t.txt"; then r=identical; else r=DIFFERENT; fail=1; fi
		echo "$t: $v vs interpreter: $r ($(wc -l < "$OUT/i_$t.txt") events)"
	done
	if cmp -s "$OUT/n_$t.txt" "$OUT/ni_$t.txt"; then r=identical; else r=DIFFERENT; fail=1; fi
	echo "$t: native vs interpreter native: $r ($(wc -l < "$OUT/ni_$t.txt") events)"
	if cmp -s "$OUT/nd_$t.txt" "$OUT/nid_$t.txt"; then r=identical; else r=DIFFERENT; fail=1; fi
	echo "$t: native, DOS heap vs interpreter: $r ($(wc -l < "$OUT/nid_$t.txt") events)"
	grep -h "^exit" "$OUT/c_$t.log" "$OUT/n_$t.log"
done
if cmp -s "$OUT/n_big.txt" "$OUT/ni_big.txt" && grep -q "Fastgraph mode 27 at 1920x1200" "$OUT/n_big.log"; then
	r=identical
else
	r=DIFFERENT; fail=1
fi
echo "big (1920x1200): native vs interpreter native: $r ($(wc -l < "$OUT/ni_big.txt") events)"
grep -h "^exit" "$OUT/n_big.log"
if cmp -s "$OUT/n_pieces.txt" "$OUT/ni_pieces.txt" && grep -q "pieces 2 times as big" "$OUT/n_pieces.log"; then
	r=identical
else
	r=DIFFERENT; fail=1
fi
echo "pieces (3840x2160, 2x): native vs interpreter native: $r ($(wc -l < "$OUT/ni_pieces.txt") events)"
grep -h "^exit" "$OUT/n_pieces.log"
if cmp -s "$OUT/n_shop.txt" "$OUT/ni_shop.txt" && grep -q "pieces 2 times as big" "$OUT/n_shop.log"; then
	r=identical
else
	r=DIFFERENT; fail=1
fi
echo "shop_big (3840x2160, 2x): native vs interpreter native: $r ($(wc -l < "$OUT/ni_shop.txt") events)"
grep -h "^exit" "$OUT/n_shop.log"
if cmp -s "$OUT/p_ai4.txt" "$OUT/pi_ai4.txt" && grep -q "poll clock: .* 0 waits without one" "$OUT/p_ai4.log"; then
	r=identical
else
	r=DIFFERENT; fail=1
fi
echo "ai4 (poll clock): native vs interpreter native: $r ($(wc -l < "$OUT/pi_ai4.txt") events)"
if cmp -s "$OUT/p_ai4.frames" "$OUT/pd_ai4.frames" && [ "$(wc -l < "$OUT/p_ai4.frames")" -gt 17000 ]; then
	r=identical
else
	r=DIFFERENT; fail=1
fi
echo "ai4 (poll clock): every frame, native heap vs DOS heap: $r ($(wc -l < "$OUT/p_ai4.frames") frames)"
grep -h "^exit" "$OUT/p_ai4.log" "$OUT/pd_ai4.log"
sh scripts/coverage.sh "$OUT"/*.ent > "$OUT/coverage.txt"
head -3 "$OUT/coverage.txt"

if [ "${1:-}" = arm ]; then
	[ -x build/miyoo/scorch ] || scripts/build-miyoo.sh >/dev/null
	for t in cover walkfire mod2 rounds weapons; do
		d=$OUT/arm_$t; fresh "$d"
		sed 's#build/shots/#/game/#' tests/$t.txt > "$d/s.txt"
		docker run --rm --platform linux/arm/v7 -v "$ROOT/build/miyoo:/app:ro" -v "$ROOT/$d:/game" \
			debian:bookworm-slim /app/scorch --dir /game --headless $(pad $t) --ms "$(ms $t)" \
			--script /game/s.txt --log /game/log.txt --trace-events /game/ev.txt &
	done
	wait
	for t in cover walkfire mod2 rounds weapons; do
		if cmp -s "$OUT/arm_$t/ev.txt" "$OUT/i_$t.txt"; then r=identical; else r=DIFFERENT; fail=1; fi
		echo "$t: ARM vs PC interpreter: $r"
	done
fi
exit $fail
