#!/usr/bin/env python3
"""Stage 25: the rewrites' calls of the C library routines that src/rw_libc.c
does on the host become direct C calls (LIB_CALL, src/libc_game.h).

Each call site is a run of pushes, the far call into the runtime segment
(CALLF(0x0110, ip, ret), or CALL_OWN(ip, ret) in the runtime's own code) and
the caller's clean-up. Where the clean-up comes right after the call (an
`add sp` or pops), the pushes become a_[] values and the call a LIB_CALL: the
arguments never touch the game's stack. Where the caller cleans up later
(with another call's words), the pushes stay and the call is a
LIB_CALL_PUSHED. A site stays as it was where its pushes aren't plain (a
label, a jump, another call or a stack access among them) or where code after
it reads flags the routine would have left.

  tools/lib_calls.py src/rw_*.c       convert in place, print counts
"""
import re, sys

P = lambda k: "FP(a_[%d], a_[%d])" % (k + 1, k)
LIB = {  # ip: (id, words, expr)
    0x5902: ("L_STRLEN", 2, "lib_strlen(%s)" % P(0)),
    0x584d: ("L_STRCPY", 4, "lib_strcpy(%s, %s)" % (P(0), P(2))),
    0x579f: ("L_STRCAT", 4, "lib_strcat(%s, %s)" % (P(0), P(2))),
    0x581d: ("L_STRCMP", 4, "lib_strcmp(%s, %s)" % (P(0), P(2))),
    0x58c1: ("L_STRICMP", 4, "lib_stricmp(%s, %s)" % (P(0), P(2))),
    0x57de: ("L_STRCHR", 3, "lib_strchr(%s, a_[2])" % P(0)),
    0x4d07: ("L_MEMCPY", 5, "lib_memcpy(%s, %s, a_[4])" % (P(0), P(2))),
    0x4d2b: ("L_SETMEM", 4, "lib_setmem(%s, a_[2], (uint8_t)a_[3])" % P(0)),
    0x4d51: ("L_MEMSET", 4, "lib_memset(%s, a_[2], a_[3])" % P(0)),
    0x21b2: ("L_TOLOWER", 1, "lib_tolower(a_[0])"),
    0x21e2: ("L_TOUPPER", 1, "lib_toupper(a_[0])"),
    0x577a: ("L_SPRINTF", 5, "lib_vsprintf(%s, %s, a_[4])" % (P(0), P(2))),
}
CALL = re.compile(r"^(\t+)(CALLF\(0x0110, 0x([0-9a-f]{4}), (0x[0-9a-f]+)\)|CALL_OWN\(0x([0-9a-f]{4}), (0x[0-9a-f]+)\));$")
PUSH = re.compile(r"^(\t+)push16\((.*)\);$")
IC = re.compile(r"^\t+IC\(\d+\);$")
ADDSP = re.compile(r"^\t+rSP = \(uint16_t\)alu_add\(rSP, 0x([0-9a-f]+), 0, 2, (0x[0-9a-f]+|\w+)\);$")
POP = re.compile(r"^(\t+)(r[A-Z]{2}) = pop16\(\);$")
FUNC = re.compile(r"^(static )?int \w+\(void\)$")
BAD_BETWEEN = re.compile(r"(^L_\w+:)|goto |return|CALL|pop16|rSP|[{}]|cond\(|^\s*if ")


def flags_dead(lines, i):
    """the routine's flags are overwritten before anything reads them"""
    for l in lines[i:]:
        if l is None:
            continue
        if "cond(" in l or "cpu." in l or "get_pf" in l or "flags" in l.lower():
            return False
        if re.search(r"alu_(add|sub|logic)\(", l):
            return True
        if re.match(r"^L_\w+:", l) or re.search(r"goto |return|CALL|^\}", l):
            return False
    return False


def convert(path):
    lines = open(path).read().split("\n")
    full = pushed = kept = 0
    funcs = set()
    i = 0
    while i < len(lines):
        m = lines[i] is not None and CALL.match(lines[i])
        ip = m and int(m.group(3) or m.group(5), 16)
        if not m or ip not in LIB:
            i += 1
            continue
        lid, n, expr = LIB[ip]
        ind, call, ret = m.group(1), m.group(2), m.group(4) or m.group(6)
        # the n pushes before it
        pushes, j = [], i - 1
        while j >= 0 and len(pushes) < n:
            l = lines[j]
            if l is None:
                pass
            elif PUSH.match(l):
                pushes.append(j)
            elif not IC.match(l) and BAD_BETWEEN.search(l):
                break
            j -= 1
        if len(pushes) < n:
            kept += 1
            i += 1
            continue
        # pushes[0] is the last push: the first argument, a_[0]
        # the clean-up right after it
        k = i + 1
        while IC.match(lines[k]):
            k += 1
        a = ADDSP.match(lines[k])
        pops = []
        if not a:
            q = k
            while len(pops) < n and (POP.match(lines[q]) or IC.match(lines[q])):
                if POP.match(lines[q]):
                    pops.append(q)
                q += 1
        tierA = (a and int(a.group(1), 16) == 2 * n) or len(pops) == n
        if a and int(a.group(1), 16) == 2 * n:
            ok = True  # the add sets (or kills) the flags after the call
        elif len(pops) == n:
            ok = flags_dead(lines, pops[-1] + 1)
        else:
            ok = flags_dead(lines, i + 1)
        if not ok:
            kept += 1
            i += 1
            continue
        for idx, pj in enumerate(pushes):
            pm = PUSH.match(lines[pj])
            if tierA:
                lines[pj] = "%sa_[%d] = %s;" % (pm.group(1), idx, pm.group(2))
            else:
                lines[pj] = "%spush16(a_[%d] = %s);" % (pm.group(1), idx, pm.group(2))
        if tierA:
            lines[i] = "%sLIB_CALL(%d, %s, %s, %s, %s);" % (ind, n, lid, call, ret, expr)
            if a:
                mask = a.group(2)
                lines[k] = None if mask == "0x0" else \
                    "%s(void)alu_add((uint16_t)(rSP - 0x%x), 0x%x, 0, 2, %s);" % (ind, 2 * n, 2 * n, mask)
            else:
                for idx, q in enumerate(pops):
                    pm = POP.match(lines[q])
                    lines[q] = "%s%s = a_[%d];" % (pm.group(1), pm.group(2), idx)
            full += 1
        else:
            lines[i] = "%sLIB_CALL_PUSHED(%s, %s, %s, %s);" % (ind, lid, call, ret, expr)
            pushed += 1
        f = i
        while lines[f] is None or not FUNC.match(lines[f]):
            f -= 1
        funcs.add(f)
        i += 1
    for f in sorted(funcs, reverse=True):
        assert lines[f + 1] == "{"
        lines.insert(f + 2, "\tuint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */")
    if full or pushed:
        open(path, "w").write("\n".join(l for l in lines if l is not None))
    return full, pushed, kept


if __name__ == "__main__":
    tot = [0, 0, 0]
    for p in sys.argv[1:]:
        r = convert(p)
        if any(r):
            print("%-22s %3d direct, %3d with pushed arguments, %3d left" % ((p,) + r))
        tot = [x + y for x, y in zip(tot, r)]
    print("%-22s %3d direct, %3d with pushed arguments, %3d left" % (("all",) + tuple(tot)))
