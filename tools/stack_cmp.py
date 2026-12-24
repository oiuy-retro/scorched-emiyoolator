#!/usr/bin/env python3
"""Stage 30: compare two --stack-log streams, a run with the rewrites and one
of the originals (--no-rewrite), call by call as they come (pipes, so no file
grows): on each return of a listed function, every byte below the stack
pointer that either call changed must hold the same value in both. (A byte
neither call changed holds what earlier code left, which this does not judge:
code the listed functions don't cover can leave different bytes there that
later code overwrites.) Prints the calls compared and exits 1 on a
difference, showing the first few.

  tools/stack_cmp.py REWRITES.log ORIGINALS.log

A line is "NAME N CHANGED... |HEX": the call's name and number, the offsets
below the stack pointer (hex) of the bytes the call changed, and all 128.
Runs of identical lines are compared a block at a time.
"""
import collections, io, itertools, sys

NAMES = ("draw_point", "draw_box", "draw_hline", "draw_vline", "gfx_0168", "gfx_01dc", "getpixel",
         # stage 34: the players', teams' and computer players' routines (src/game_logic.c)
         "player_06be", "player_11f6", "player_15e3", "player_198d", "player_1a20", "physics_0ec1",
         "ai_3c7b_033c", "shark_0241", "ai_331d_0004", "team_0008", "team_018c", "player_1606",
         "player_1648", "player_06e9", "player_0718", "tank_0ad4")


def block(f):
    b = f.read(1 << 20)
    if b and not b.endswith(b"\n"):
        b += f.readline()
    return b


def main():
    n, bad, shown = collections.Counter(), 0, []
    fx, fr = open(sys.argv[1], "rb"), open(sys.argv[2], "rb")
    while True:
        a, b = block(fx), block(fr)
        if a != b:
            break
        if not a:
            a = None
            break
        a = b"\n" + a
        for nm in NAMES:
            n[nm] += a.count(b"\n" + nm.encode() + b" ")
    if a is not None:
        # from the first block that differs, line by line
        for la, lb in itertools.zip_longest(itertools.chain(io.BytesIO(a), fx),
                                            itertools.chain(io.BytesIO(b), fr), fillvalue=b""):
            ha, _, da = la.decode().rstrip("\n").partition(" |")
            hb, _, db = lb.decode().rstrip("\n").partition(" |")
            pa, pb = ha.split(), hb.split()
            n[(pb or pa)[0]] += 1
            if la == lb:
                continue
            diff = None
            if pa[:2] == pb[:2]:
                diff = sorted(o for o in set(int(x, 16) for x in pa[2:] + pb[2:])
                              if da[2 * o - 2:2 * o] != db[2 * o - 2:2 * o])
            if diff is None or diff:
                bad += 1
                if len(shown) < 5:
                    shown.append(" ".join(pb[:2] or pa[:2]) + (": -" + ", -".join(
                        "%x %s/%s" % (o, da[2 * o - 2:2 * o], db[2 * o - 2:2 * o]) for o in diff[:8])
                        if diff else ": not the same call (%s / %s)" % (" ".join(pa[:2]), " ".join(pb[:2]))))
    n = collections.Counter({k: v for k, v in n.items() if v})
    if not n:
        # 360x480: the game draws with its own routines for that mode (3e7e)
        print("stack below the stack pointer: none of these functions runs in this mode")
        return 0
    print("stack below the stack pointer: %d calls compared (%s), %s" % (
        sum(n.values()), ", ".join("%s %d" % kv for kv in sorted(n.items())),
        "identical" if not bad else "DIFFERENT in %d" % bad))
    for s in shown:
        print("  " + s)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
