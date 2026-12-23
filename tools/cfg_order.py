#!/usr/bin/env python3
"""The game reads scorch.cfg one setting at a time in a fixed order (the
config routine, 1b2e:0005 rewritten as rw_config_0005 in src/rw_rest.c),
and its look-up (157a:00d4, rw_cfg_00d4 in src/rw_util.c) reads on from the
line after the last setting it found, without going back: it opens the file
again only after it has read to the end without finding a setting. So a
setting written after one the game reads later is skipped, and the game keeps
its own value for it. The test sessions' settings (tests/*.cfg, with the
GRAPHICS_MODE line that scripts/equivalence.sh writes: first, or where a
session sets FLY_SOUND after the settings the game reads before it) must be in
the game's order.

  tools/cfg_order.py            the settings each tests/*.cfg would lose; exit 1 if any
  tools/cfg_order.py --fix      put each tests/*.cfg's settings in the game's order
"""
import glob, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))


def game_order():
    """the settings in the order the config routine looks them up"""
    import dg_names
    src = open("src/rw_rest.c").read()
    b = re.search(r"\nint rw_config_0005\(void\)\n\{\n(.*?)\n\}\n", src, re.S).group(1)
    keys = [dg_names.cstr(int(m.group(1), 16)) for m in re.finditer(
        r"push16\(sDS\);\n\tpush16\((0x[0-9a-f]+)\);\n\tIC\(\d+\);\n\tCALLF\(0x157a, 0x00d4", b)]
    if len(keys) < 40 or keys[4] != "GRAPHICS_MODE":
        sys.exit("cfg_order: the config routine is not where it was")
    return keys


def read_as_game(lines, keys):
    """the settings the game finds in lines, as its look-up does"""
    found, pos = {}, None
    for k in keys:
        if pos is None:
            pos = 0
        while pos < len(lines):
            l = lines[pos]
            pos += 1
            if l.startswith(";") or "=" not in l:
                continue
            if l.split("=", 1)[0] == k:
                found[k] = l.split("=", 1)[1]
                break
        else:
            pos = None
    return found


def settings(path):
    return [l.rstrip("\n") for l in open(path) if l.strip() and not l.startswith("#")]


def skipped(given, keys):
    """the settings of a session's file the game skips, as fresh() in
    scripts/equivalence.sh writes it"""
    fly = any(l.startswith("FLY_SOUND=") for l in given)
    first = [l for l in given if fly and l.split("=", 1)[0] in keys[:4]]
    lines = first + ["GRAPHICS_MODE=640x480"] + [l for l in given if l not in first]
    found = read_as_game(lines, keys)
    return [l.split("=", 1)[0] for l in lines if l.split("=", 1)[0] not in found]


def main():
    keys = game_order()
    bad = 0
    for p in sorted(glob.glob("tests/*.cfg")):
        given = settings(p)
        lost = skipped(given, keys)
        if lost and "--fix" in sys.argv[1:]:
            # only a file the game would skip lines of is rewritten
            head = [l for l in open(p) if l.startswith("#")]
            rank = {k: i for i, k in enumerate(keys)}
            given.sort(key=lambda l: rank.get(l.split("=", 1)[0], len(keys)))
            open(p, "w").write("".join(head) + "".join(l + "\n" for l in given))
            lost = skipped(given, keys)
        if lost:
            print("cfg_order: %s: the game skips %s" % (p, ", ".join(lost)))
            bad = 1
    if not bad:
        print("cfg_order: the game reads every setting of the sessions' settings files")
    return bad


if __name__ == "__main__":
    sys.exit(main())
