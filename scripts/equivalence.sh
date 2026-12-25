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
# so the result does not depend on how many instructions any code takes),
# matches of four computer players (tests/ai4*.txt: 640x480, 320x240 to the
# final scores, 1024x768, 640x480 with the settings in tests/ai4_arms.cfg, and
# 640x480 on mountains from the game's .MTN files, which it reads from
# Original_EXE/mtn, and two matches of the kinds of computer player the others don't
# use: in teams with synchronous play and other rules (tests/ai4_team.cfg), and with
# simultaneous play, traces, talking tanks and the free market (tests/ai4_rules.cfg);
# also on the poll clock, a session that changes values in every settings dialog with
# the mouse (tests/screens.txt) and one of a player against a computer player that
# buys, sells and uses items (tests/items.txt), and two people at one keyboard who
# buy nearly every weapon and fire them one after another (tests/arsenal.txt), and
# two who open the game's System Menu and try what it offers (tests/sysmenu.txt), and a
# match of four computer players with rules no other session uses: random walls, sky
# and land, falling tanks, a hostile environment and more (tests/ai4_wild.cfg), and
# one that saves the game from the shop, buys, restores the save and plays on
# (tests/savegame.txt), and a match of four computer players with delays, talking
# tanks, flat land and the flying shots' sound (tests/ai4_delay.cfg), and the title
# and main menu in the game's own default mode, 360x480 (tests/menu_360.txt))
# must give the same trace, state record (--state-log) and sound log
# (--sound-log) in the recompiled build and the interpreter, and the same
# picture in every frame and the same sounds with the native heap and
# without it, and the frames, sounds and states must match the checksums
# kept in tests/golden/poll.sha256. The game's functions rewritten as plain C
# (src/rewrite.c) must give the same frames, sounds and states as the
# translated code alone (--no-rewrite), and with --rewrite-check 100000 every
# call runs the rewrite and the original from the same state and must find no
# difference in what the caller can see (for a C function: AX, DX where it
# returns a long, SI, DI, BP, SP and the segments; for the others all but BX,
# CX, ES and the flags), the FPU's registers in use, time, the stack above
# the stack pointer and the data the function owns (the first 100 calls of each function and every
# 100000th in all of the memory and the picture: comparing all of it takes
# about 10 ms, too long for each of 69 million calls).
# The sessions on the instruction-counted clock (cover ... weapons, big,
# pieces, shop_big) run the translated code alone (--no-rewrite): the
# rewrites and the host's C library take other numbers of instructions, so
# their time differs; the rewrites are checked on the poll clock.
# The game's data segment lives outside the DOS memory while main() runs with
# the rewrites (src/mv.h): every such run must say it moved, and the runs above
# (moved) must match the interpreter's and the translated code's (not moved).
# The interpreter runs also list the game functions they reach: the summary
# (scripts/coverage.sh) is in build/eq/coverage.txt.
# Usage: scripts/equivalence.sh [arm]   (arm: also run the Miyoo build under
# QEMU via docker --platform linux/arm/v7 and compare it with the PC)
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT" || exit 1
OUT=build/eq
mkdir -p "$OUT" build/shots

ms() { case $1 in ai4|ai4_320|ai4_arms) echo 300000;; ai4_1024|ai4_mtn|ai4_team|ai4_rules) echo 120000;; screens) echo 62000;; items) echo 190000;; arsenal) echo 600000;; sysmenu) echo 80000;; ai4_wild|ai4_calm|ai4_delay) echo 300000;; savegame) echo 62000;; inventory) echo 162000;; battle_keys) echo 115000;; quit) echo 80000;; defense_panel) echo 131000;; battle_360) echo 27000;; teams_keys|simultaneous) echo 80000;; guidance) echo 138000;; simul_people) echo 70000;; menu_360) echo 30000;; cover) echo 90000;; mouse) echo 7000;; big) echo 60000;; shop_big) echo 120000;; walkfire) echo 18500;; mod2) echo 21600;; rounds) echo 240000;; weapons) echo 150000;; esac; }
pad() { case $1 in cover|ai4*|screens|items|arsenal|sysmenu|savegame|menu_360|inventory|battle_keys|quit|defense_panel|battle_360|teams_keys|simultaneous|guidance|simul_people) echo "";; *) echo "--pad";; esac; }
fresh() { # a clean game directory with the port's first-start settings
	rm -rf "$1"; mkdir -p "$1"
	for f in Original_EXE/*; do [ -f "$f" ] && cp "$f" "$1"/; done
	# the game reads its settings in its own order, and skips one written after
	# a setting it reads later (tools/cfg_order.py): GRAPHICS_MODE comes after
	# FLY_SOUND, so where a session sets that, its settings from before
	# GRAPHICS_MODE in the game's order go before it
	c=/dev/null; [ -n "${3:-}" ] && [ -f "tests/$3.cfg" ] && c="tests/$3.cfg"
	e='^(MAXPLAYERS|MAXROUNDS|SOUND|FLY_SOUND)='; grep -q '^FLY_SOUND=' "$c" || e='^$'
	{ grep -E "$e" "$c"
	  printf 'GRAPHICS_MODE=%s\n' "${2:-320x240}"
	  grep -vE "$e" "$c"; } > "$1/SCORCH.CFG"
	# the mountain files, only for the sessions made for them (*mtn*)
	case "${3:-}" in *mtn*) cp Original_EXE/mtn/*.MTN "$1"/;; esac
}
run() { # binary test name extra-args [graphics mode]
	d=$OUT/run_$3; fresh "$d" "${5:-}" "$2"
	./build/host/$1 --dir "$d" --headless $(pad $2) $4 --ms "$(ms $2)" --script tests/$2.txt \
		--trace-events "$OUT/$3.txt" --log "$OUT/$3.log"
}

make host interp >/dev/null || exit 1
# the sessions' settings files must be in the game's order, or it skips some
python3 tools/cfg_order.py || exit 1
for t in cover mouse walkfire mod2 rounds weapons; do
	run scorch $t c_$t "--no-rewrite" &
	run scorch-interp $t i_$t "--entries-out $OUT/i_$t.ent" &
	run scorch $t f30_$t "--no-rewrite --fps 30" &
	run scorch $t n_$t "--native --no-rewrite" &
	run scorch-interp $t ni_$t "--native --entries-out $OUT/ni_$t.ent" &
	run scorch $t nd_$t "--native --no-native-heap --no-rewrite" &
	run scorch-interp $t nid_$t "--native --no-native-heap" &
done
run scorch big n_big "--native --no-rewrite" 1920x1200 &
run scorch-interp big ni_big "--native" 1920x1200 &
run scorch big n_pieces "--native --no-rewrite --scale-style pieces --picture-scale 2" 3840x2160 &
run scorch-interp big ni_pieces "--native --scale-style pieces --picture-scale 2" 3840x2160 &
run scorch shop_big n_shop "--native --no-rewrite --scale-style pieces --picture-scale 2" 3840x2160 &
run scorch-interp shop_big ni_shop "--native --scale-style pieces --picture-scale 2" 3840x2160 &
poll() { # test mode: the poll clock runs
	l="--native --poll-clock"
	run scorch $1 p_$1 "$l --frame-log-all $OUT/p_$1.frames --sound-log $OUT/p_$1.snd --state-log $OUT/p_$1.state" $2 &
	run scorch-interp $1 pi_$1 "$l --sound-log $OUT/pi_$1.snd --state-log $OUT/pi_$1.state --entries-out $OUT/pi_$1.ent" $2 &
	run scorch $1 pd_$1 "$l --no-native-heap --frame-log-all $OUT/pd_$1.frames --sound-log $OUT/pd_$1.snd" $2 &
	run scorch $1 px_$1 "$l --rewrite-check 100000 --rewrite-trace $OUT/px_$1.rwt --frame-log-all $OUT/px_$1.frames --sound-log $OUT/px_$1.snd --state-log $OUT/px_$1.state" $2 &
	run scorch $1 pr_$1 "$l --no-rewrite --rewrite-trace $OUT/pr_$1.rwt --frame-log-all $OUT/pr_$1.frames --sound-log $OUT/pr_$1.snd --state-log $OUT/pr_$1.state" $2 &
}
POLL="ai4:640x480 ai4_320:320x240 ai4_1024:1024x768 ai4_arms:640x480 ai4_mtn:640x480 ai4_team:640x480 ai4_rules:640x480 screens:640x480 items:640x480 arsenal:640x480 sysmenu:640x480 ai4_wild:640x480 ai4_calm:640x480 savegame:640x480 ai4_delay:640x480 menu_360:360x480 inventory:640x480 battle_keys:640x480 quit:640x480 defense_panel:640x480 battle_360:360x480 teams_keys:640x480 simultaneous:640x480 guidance:640x480 simul_people:640x480"
for tm in $POLL; do poll "${tm%%:*}" "${tm#*:}"; done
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
same() { # file file: identical and not empty
	[ -s "$1" ] && cmp -s "$1" "$2"
}
# the settings session (tests/screens.txt) and the 360x480 one (tests/menu_360.txt)
# never leave the main menu, which makes no sound: their sound logs are empty, and
# must be the same (empty) too. So are those of the teams and simultaneous-play
# sessions (tests/teams_keys.txt, simultaneous.txt): their extra setup steps take
# the keys that start the round's sound in tests/sysmenu.txt
same_snd() { # test file file
	case $1 in screens|menu_360|teams_keys|simultaneous) cmp -s "$2" "$3";; *) same "$2" "$3";; esac
}
# native heap vs DOS heap: in the sessions with people in the shop
# (tests/items.txt, tests/arsenal.txt, and tests/guidance.txt, which goes back to
# the shop when its round ends) the two runs take different paths through
# the heap code, and one stretch of frames catches the "Earned interest" box
# being redrawn at a different moment (one row of it); the pictures meet again
# after it. There the sounds and the last frame must be the same (every frame is
# still compared with the interpreter's and with the translated code's below).
# In the matches with unusual rules (tests/ai4_wild.txt, ai4_calm.txt) the computer players aim
# differently with the two heaps from their first turns (fast computers and air
# viscosity each do it, with the translated code alone too), so the two runs play
# different matches: there the heaps are not compared, and every frame, sound and
# state is still compared with the interpreter's and the translated code's below.
# So does tests/ai4_rules.txt since the game reads all of its settings (stage 28):
# with both its starting cash and its Greedy scoring the matches part about 24 s in,
# with the translated code alone too, and without either of the two they don't.
# tests/simul_people.txt has ai4_rules' settings and parts the same way, about 30 s in
# (the DOS heap's frames and sounds are the same with the translated code alone).
heap_same() { # test
	if [ "$1" = ai4_wild ] || [ "$1" = ai4_calm ] || [ "$1" = ai4_rules ] || [ "$1" = simul_people ]; then
		return 0
	elif [ "$1" = items ] || [ "$1" = arsenal ] || [ "$1" = guidance ]; then
		same_snd "$1" "$OUT/p_$1.snd" "$OUT/pd_$1.snd" &&
			[ "$(tail -1 "$OUT/p_$1.frames")" = "$(tail -1 "$OUT/pd_$1.frames")" ] && [ -s "$OUT/p_$1.frames" ]
	else
		same "$OUT/p_$1.frames" "$OUT/pd_$1.frames" && same_snd "$1" "$OUT/p_$1.snd" "$OUT/pd_$1.snd"
	fi
}
for tm in $POLL; do
	t=${tm%%:*}
	if same "$OUT/p_$t.txt" "$OUT/pi_$t.txt" && same "$OUT/p_$t.state" "$OUT/pi_$t.state" &&
		same_snd $t "$OUT/p_$t.snd" "$OUT/pi_$t.snd" && grep -q "poll clock: .* 0 waits without one" "$OUT/p_$t.log"; then
		r=identical
	else
		r=DIFFERENT; fail=1
	fi
	echo "$t (poll clock): native vs interpreter native, trace, state and sound: $r ($(wc -l < "$OUT/pi_$t.txt") events, $(grep -c '^t=' "$OUT/p_$t.state") states, $(wc -l < "$OUT/p_$t.snd") sound changes)"
	if heap_same $t; then
		r=identical
	else
		r=DIFFERENT; fail=1
	fi
	if [ "$t" = items ] || [ "$t" = arsenal ] || [ "$t" = guidance ]; then w="the sounds and the last frame"; else w="every frame and sound"; fi
	if [ "$t" = ai4_wild ] || [ "$t" = ai4_calm ] || [ "$t" = ai4_rules ] || [ "$t" = simul_people ]; then w="not compared"; r="(the two heaps play different matches)"; fi
	echo "$t (poll clock): $w, native heap vs DOS heap: $r ($(wc -l < "$OUT/p_$t.frames") frames)"
	if same "$OUT/p_$t.frames" "$OUT/pr_$t.frames" && same_snd $t "$OUT/p_$t.snd" "$OUT/pr_$t.snd" &&
		same "$OUT/p_$t.state" "$OUT/pr_$t.state"; then
		r=identical
	else
		r=DIFFERENT; fail=1
	fi
	echo "$t (poll clock): every frame, sound and state, rewritten functions vs translated code only: $r"
	# the rewrites that call other functions: the machine's state as each
	# starts and returns, the same with the originals
	if same "$OUT/px_$t.rwt" "$OUT/pr_$t.rwt"; then r=identical; else r=DIFFERENT; fail=1; fi
	echo "$t (poll clock): rewritten functions that call others, state at each start and return vs the originals: $r ($(wc -l < "$OUT/pr_$t.rwt") lines)"
	# every call of a rewritten function run both ways: no difference logged,
	# each one reached and checked, and the game the same as without checking
	calls=$(grep -h "^rewrite .* calls," "$OUT/px_$t.log")
	if same "$OUT/p_$t.frames" "$OUT/px_$t.frames" && same "$OUT/p_$t.state" "$OUT/px_$t.state" &&
		[ -n "$calls" ] && ! echo "$calls" | grep "different" | grep -qv " 0 different" &&
		! grep -q "^rewrite check" "$OUT/px_$t.log"; then
		r="no difference"
	else
		r=DIFFERENT; fail=1
		grep -h "^rewrite check" "$OUT/px_$t.log" | head -5
	fi
	echo "$t (poll clock): rewritten functions checked against the original on every call: $r"
	echo "$calls" | sed 's/^/  /'
	grep -h "^exit" "$OUT/p_$t.log"
done
# the poll clock runs' frames, sounds and states must also match the expected
# ones in tests/golden (only checksums: the game is not in the repository).
# They were made with the blank VGA fonts that GitHub Actions uses (9728 zero
# bytes in build/fonts.bin); the real fonts change the hotkey letters' pixels.
# A change that is meant to change the game updates them: UPDATE_GOLDEN=1.
for tm in $POLL; do
	t=${tm%%:*}
	for k in frames snd state; do
		(cd "$OUT" && sha256sum "p_$t.$k")
	done
done > "$OUT/golden.sha256"
if [ "${UPDATE_GOLDEN:-0}" = 1 ]; then
	cp "$OUT/golden.sha256" tests/golden/poll.sha256
	echo "golden: tests/golden/poll.sha256 updated"
elif cmp -s "$OUT/golden.sha256" tests/golden/poll.sha256; then
	echo "golden (poll clock runs' frames, sounds and states): identical"
else
	echo "golden (poll clock runs' frames, sounds and states): DIFFERENT"
	diff tests/golden/poll.sha256 "$OUT/golden.sha256"
	fail=1
fi
# the data segment (src/mv.h): moved in every run of the recompiled build with
# the rewrites (but --rewrite-check, which compares all of memory), so all the
# comparisons above that involve those runs had it in native memory
mv=0; mvn=0
for f in "$OUT"/*.log; do
	n=$(basename "$f" .log)
	case $n in p_*|pd_*) ;; *) continue ;; esac
	mvn=$((mvn + 1))
	grep -q "^moved the data segment out of the DOS memory" "$f" || { mv=1; echo "$n: not moved"; }
done
if [ $mv = 0 ] && [ $mvn -gt 0 ]; then r=identical; else r=DIFFERENT; fail=1; fi
echo "data segment out of the DOS memory: moved in all $mvn runs with the rewrites: $r"
# what the drawing done as C leaves on the stack below the stack pointer must be
# what the original's code leaves (scripts/stack-check.sh): every session
for p in $POLL; do echo "${p%%:*} ${p#*:}"; done |
	OUT=$OUT xargs -P "$(nproc)" -n 2 scripts/stack-check.sh > "$OUT/stack.txt" || fail=1
sort "$OUT/stack.txt"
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
