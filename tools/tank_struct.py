#!/usr/bin/env python3
"""Stage 27: the rewrites read and write the tanks' records (0xCA bytes each
at DG_TANKS, src/tank.h) as a C struct, by field name, instead of a word at a
byte offset.

The records are reached three ways in the rewrites, and each access is turned
into the struct's field where the code shows which tank it is:
  - DS:[BX + DG_TANKS + field] right after BX became a tank's number times
    0xCA (an imul by 0xca): TANK_DS(rBX)->field;
  - ES:[BX + field] right after ES:BX was loaded from the current tank's
    pointer (les_bx_ds(DG_CUR_TANK)), or from the tank argument of the
    routines that take one (TANK_FUNCS of tools/dg_names.py): TANK_ES->field;
  - the same through a temporary address A on one line ({ uint32_t A = ...;
    ... rd16(A) ... wr16(A, v) }).
A field of 32 bits (a far pointer, cash, score) is read and written in halves
as the 16-bit code does: LO16() / HI16(), SET_LO16() / SET_HI16().

  tools/tank_struct.py --fields       the offsets the rewrites use
  tools/tank_struct.py src/rw_*.c     convert in place, print counts
"""
import re, sys, collections

sys.path.insert(0, "tools")
TANKS = 0xd568
SIZE = 0xca
TANK_FUNCS = {'play_0c62': 6, 'player_0b03': 6, 'player_0b6e': 6, 'player_0abe': 6, 'player_0320': 6,
              'player_0819': 0xa, 'listh_0038': 0xa}
# the fields with names (src/dg_names.h TANK_*): offset: (name, bits)
NAMED = {0x00: ("kind", 16), 0x18: ("in_play", 16), 0x94: ("side", 16), 0xaa: ("fuel", 16), 0x1c: ("red", 16), 0x1e: ("green", 16), 0x20: ("blue", 16), 0x30: ("team", 16),
         0x92: ("angle", 16), 0x9c: ("max_power", 16), 0x9e: ("power", 16),
         0xb2: ("items", 32), 0xb6: ("name", 32), 0xba: ("score", 32), 0xbe: ("cash", 32)}
TANK_NAMES = {"TANK_RED": 0x1c, "TANK_GREEN": 0x1e, "TANK_BLUE": 0x20, "TANK_TEAM": 0x30, "TANK_ANGLE": 0x92,
              "TANK_MAXPOWER": 0x9c, "TANK_POWER": 0x9e, "TANK_ITEMS": 0xb2, "TANK_NAME": 0xb6,
              "TANK_SCORE": 0xba, "TANK_CASH": 0xbe}

FUNC = re.compile(r"^(?:static )?int rw_(\w+)\(void\)$")
OFF = r"(TANK_[A-Z]+|0x[0-9a-f]+)"


def offset(tok):
    return TANK_NAMES[tok] if tok in TANK_NAMES else int(tok, 16)


def ends_context(l):
    """BX or ES may point somewhere else after this line"""
    return bool(re.search(r"\brBX = |\bsES = |les_bx|\brBL = |\brBH = |^L_\w+:|goto |return|CALL|GAME_STACK|"
                          r"pop16|xchg|\bLOOP\(", l)) or l.startswith("}")


def contexts(lines):
    """(line index, kind) of every line inside a context: 'es' (ES:BX is a
    tank) or 'ds' (BX is a tank's number times 0xCA)"""
    fn = None
    kind = None
    for i, l in enumerate(lines):
        m = FUNC.match(l)
        if m:
            fn, kind = m.group(1), None
            continue
        if fn is None:
            continue
        start = None
        if re.match(r"^\tles_bx_ds\(DG_CUR_TANK\);", l):
            start = "es"
        elif fn in TANK_FUNCS and re.match(r"^\tles_bx\(0x%x\);" % TANK_FUNCS[fn], l):
            start = "es"
        elif re.match(r"^\trBX = \(uint16_t\)alu_imul\(rBX, 0xca, 2, 0x[0-9a-f]+\);", l):
            start = "ds"
        if start:
            kind = start
            continue
        if kind and ends_context(l):
            # an assignment of BX or ES reads its value first
            if re.match(r"^\t+(rBX|sES) = [^;]*;$", l):
                yield i, kind
            kind = None
            continue
        if kind:
            yield i, kind


def accesses(l, kind):
    """(match span, offset, bits, is_write, value or None) on a line"""
    out = []
    if kind == "es":
        for m in re.finditer(r"\bSET_ESW\(%s, " % OFF, l):
            out.append(("setesw", m, offset(m.group(1))))
        for m in re.finditer(r"(?<!SET_)\bESW\(%s\)" % OFF, l):
            out.append(("esw", m, offset(m.group(1))))
        base = r"LIN\(sES, \(uint16_t\)\(rBX \+ 0x([0-9a-f]+)\)\)"
    else:
        base = r"LIN\(sDS, \(uint16_t\)\(rBX \+ 0x([0-9a-f]+)\)\)"
    for m in re.finditer(r"\b(rd16|rd8)\(" + base + r"\)", l):
        o = int(m.group(2), 16) - (TANKS if kind == "ds" else 0)
        out.append((m.group(1), m, o))
    for m in re.finditer(r"\{ uint32_t A = " + base + r"; ", l):
        o = int(m.group(1), 16) - (TANKS if kind == "ds" else 0)
        out.append(("A", m, o))
    return [x for x in out if 0 <= x[2] < SIZE]


def fields_used(paths):
    c = collections.Counter()
    for p in paths:
        lines = open(p).read().split("\n")
        for i, kind in contexts(lines):
            for what, m, o in accesses(lines[i], kind):
                bits = 8 if what in ("rd8", "wr8") or (what == "A" and re.search(r"rd8\(A\)|wr8\(A", lines[i])) else 16
                c[(o, bits)] += 1
    return c


def field_expr(tk, o, bits=16):
    """C for reading the word (or byte) at o of the tank tk, and a function
    of a value for writing it"""
    for fo, (name, fb) in NAMED.items():
        if fb == 32 and o in (fo, fo + 2) and bits == 16:
            half = "LO16" if o == fo else "HI16"
            return ("%s(%s->%s)" % (half, tk, name),
                    lambda v, half=half, name=name: "SET_%s(%s->%s, %s)" % (half, tk, name, v))
    if o in NAMED and NAMED[o][1] == 16 and bits == 16:
        name = NAMED[o][0]
    else:
        name = "%s_%02x" % ("b" if bits == 8 else "w", o)
    cast = "(uint%d_t)" % bits
    return ("%s->%s" % (tk, name),
            lambda v: "%s->%s = %s" % (tk, name, v if v.startswith(cast + "(") else "%s(%s)" % (cast, v)))


def convert(path):
    lines = open(path).read().split("\n")
    n = 0
    for i, kind in list(contexts(lines)):
        l = lines[i]
        tk = "TANK_ES" if kind == "es" else "TANK_DS(rBX)"
        acc = accesses(l, kind)
        if not acc:
            continue
        new = l
        for what, m, o in acc:
            if what == "A":
                bits = 8 if re.search(r"rd8\(A\)|wr8\(A", l) else 16
                rd, wr = field_expr(tk, o, bits)
                seg = new
                pre = seg.replace(m.group(0), "{ ", 1)
                pre = re.sub(r"\brd(8|16)\(A\)", rd, pre)
                pre = re.sub(r"\bwr(8|16)\(A, (\(uint\d+_t\)\(r\))\)", lambda mm: wr(mm.group(2)), pre)
                if re.search(r"\bA\b", pre.replace("{ ", "", 1)):
                    continue  # A used another way: leave the line
                new = pre
                n += 1
            elif what in ("esw",):
                rd, wr = field_expr(tk, o)
                new = new.replace(m.group(0), rd, 1)
                n += 1
            elif what in ("rd16", "rd8"):
                rd, wr = field_expr(tk, o, 16 if what == "rd16" else 8)
                new = new.replace(m.group(0), rd, 1)
                n += 1
        # writes: SET_ESW(x, v); and wr16(LIN(..), v); a whole statement each
        mm = re.match(r"^(\t+)SET_ESW\(%s, (.*)\);$" % OFF, new)
        if mm and kind == "es":
            rd, wr = field_expr(tk, offset(mm.group(2)))
            new = "%s%s;" % (mm.group(1), wr(mm.group(3)))
            n += 1
        base = r"LIN\(s%s, \(uint16_t\)\(rBX \+ 0x([0-9a-f]+)\)\)" % ("ES" if kind == "es" else "DS")
        mm = re.match(r"^(\t+)wr(16|8)\(" + base + r", (.*)\);$", new)
        if mm:
            o = int(mm.group(3), 16) - (TANKS if kind == "ds" else 0)
            if 0 <= o < SIZE:
                rd, wr = field_expr(tk, o, int(mm.group(2)))
                new = "%s%s;" % (mm.group(1), wr(mm.group(4)))
                n += 1
        lines[i] = new
    if n:
        s = "\n".join(lines)
        if '#include "tank.h"' not in s:
            s = s.replace('#include "rewrite_impl.h"\n', '#include "rewrite_impl.h"\n#include "tank.h"\n', 1)
        open(path, "w").write(s)
    return n


def field_offset(name):
    for o, (n, b) in NAMED.items():
        if n == name:
            return o
    return int(name[2:], 16)


def plain(t):
    """t with the struct's fields back as the word accesses they were (for
    tools/dg_names.py, which reads its evidence from the code that way)"""
    F = r"(\w+)"
    es = lambda o: "ESW(0x%x)" % o
    t = re.sub(r"\bTANK_ES->%s = \(uint16_t\)\((.*)\);$" % F,
               lambda m: "SET_ESW(0x%x, %s);" % (field_offset(m.group(1)), m.group(2)), t, flags=re.M)
    t = re.sub(r"\bSET_(LO|HI)16\(TANK_ES->%s, (.*)\);$" % F,
               lambda m: "SET_ESW(0x%x, %s);" % (field_offset(m.group(2)) + (2 if m.group(1) == "HI" else 0), m.group(3)),
               t, flags=re.M)
    t = re.sub(r"\b(LO|HI)16\(TANK_ES->%s\)" % F,
               lambda m: es(field_offset(m.group(2)) + (2 if m.group(1) == "HI" else 0)), t)
    t = re.sub(r"\bTANK_ES->%s" % F, lambda m: es(field_offset(m.group(1))), t)
    ds = lambda o: "LIN(sDS, (uint16_t)(rBX + 0x%04x))" % (TANKS + o)
    t = re.sub(r"\bTANK_DS\(rBX\)->%s = \(uint16_t\)\((.*)\);$" % F,
               lambda m: "wr16(%s, %s);" % (ds(field_offset(m.group(1))), m.group(2)), t, flags=re.M)
    t = re.sub(r"\b(LO|HI)16\(TANK_DS\(rBX\)->%s\)" % F,
               lambda m: "rd16(%s)" % ds(field_offset(m.group(2)) + (2 if m.group(1) == "HI" else 0)), t)
    t = re.sub(r"\bTANK_DS\(rBX\)->%s" % F, lambda m: "rd16(%s)" % ds(field_offset(m.group(1))), t)
    return t


if __name__ == "__main__":
    if sys.argv[1:] == ["--fields"]:
        import glob
        for (o, b), k in sorted(fields_used(sorted(glob.glob("src/rw_*.c"))).items()):
            print("%02x %2d %4d %s" % (o, b, k, NAMED.get(o, ("",))[0]))
        sys.exit(0)
    tot = 0
    for p in sys.argv[1:]:
        k = convert(p)
        if k:
            print("%-22s %4d field accesses" % (p, k))
        tot += k
    print("all %d" % tot)
