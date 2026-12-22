#!/usr/bin/env python3
"""Stage 25: the rewrites' calls of the C library routines that src/rw_libc.c
does on the host become direct C calls (LIB_CALL, src/libc_game.h); stage 26:
so do their calls of the game's functions in src/game_math.c (random, rand,
the long multiply, float to long: GAME_STACK, src/game.h), which need the
flags after the call dead too; stage 27: the long shifts and the long division
(GAME_STACK as well), whose BX and CX are their own.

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
# stage 26: the game's functions in src/game_math.c, by (segment, offset):
# (words of arguments, the C statement); the result as the game's own leaves it
GAME = {
    (0x2d09, 0x048b): (1, "rAX = game_random(a_[0]);"),
    (0x0110, 0x1fa5): (0, "rAX = game_rand();"),
    (0x0110, 0x17a6): (0, "{ uint32_t p_ = game_lxmul((uint32_t)rDX << 16 | rAX, (uint32_t)rCX << 16 | rBX); "
                          "rAX = (uint16_t)p_; rDX = (uint16_t)(p_ >> 16); }"),
    (0x0110, 0x14df): (0, "{ uint32_t v_ = game_ftol(x87_pop()); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }"),
}
# stage 27: the long shifts (DX:AX by CL; BX and CX must be dead after them) and
# the long division (callee pops its four words; by 0, or with an interrupt due
# on the poll clock, the original runs)
SHIFT = "{ uint32_t v_ = %s((uint32_t)rDX << 16 | rAX, rCL); rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }"
for ip, fn in ((0x18c4, "game_lshl"), (0x18e5, "game_lsar"), (0x1905, "game_lshr")):
    GAME[(0x0110, ip)] = (0, SHIFT % fn, "regs")
LDIV = ("{ uint32_t a_l = (uint32_t)a_[1] << 16 | a_[0], b_l = (uint32_t)a_[3] << 16 | a_[2], v_; "
        "game_ldiv_stack((uint16_t)(rSP - 12), %s, a_l, b_l); v_ = game_ldiv(a_l, b_l, %s); "
        "rAX = (uint16_t)v_; rDX = (uint16_t)(v_ >> 16); }")
for ip, how in ((0x1816, "0"), (0x181d, "GAME_LUNSIGNED"), (0x182d, "GAME_LUNSIGNED | GAME_LMOD")):
    GAME[(0x0110, ip)] = (4, LDIV % (how, how), "pop")
REGS_READ = re.compile(r"\br(BX|BL|BH|CX|CL|CH)\b")
REGS_SET = re.compile(r"^\t+r(BX|CX) = (?!.*\br(BX|BL|BH|CX|CL|CH)\b)")


def regs_dead(lines, i, cfun=False):
    """BX and CX (which the shifts and the division leave as their own) are
    set before anything reads them, or the C function returns first"""
    dead = set()
    for l in lines[i:]:
        if l is None:
            continue
        m = REGS_SET.match(l)
        if m:
            dead.add(m.group(1))
            if dead == {"BX", "CX"}:
                return True
            continue
        if "les_bx(" in l and not REGS_READ.search(l.replace("les_bx(", "")):
            dead.add("BX")
            if dead == {"BX", "CX"}:
                return True
            continue
        for r in REGS_READ.findall(l):
            if r[0] + "X" not in dead:
                return False
        if cfun and re.search(r"\breturn retf\(\);", l):
            return True
        c = re.search(r"\bCALLF\(0x([0-9a-f]{4}), 0x([0-9a-f]{4})", l)
        if c and (c.group(1) != "0110" or int(c.group(2), 16) in LIB or
                  SIG.get("crt_" + c.group(2), "").startswith(("55 8b ec", "c8 "))):
            return True  # a C function of the game's or of the library's: it reads no registers
        if re.match(r"^L_\w+:", l) or re.search(r"goto |return|CALL|^\}", l):
            return False
    return False
CALL = re.compile(r"^(\t+)(CALLF\(0x(0110|2d09), 0x([0-9a-f]{4}), (0x[0-9a-f]+)\)|CALL_OWN\(0x([0-9a-f]{4}), (0x[0-9a-f]+)\));$")
PUSH = re.compile(r"^(\t+)push16\((.*)\);$")
IC = re.compile(r"^\t+IC\(\d+\);$")
ADDSP = re.compile(r"^\t+rSP = \(uint16_t\)alu_add\(rSP, 0x([0-9a-f]+), 0, 2, (0x[0-9a-f]+|\w+)\);$")
POP = re.compile(r"^(\t+)(r[A-Z]{2}) = pop16\(\);$")
FUNC = re.compile(r"^(static )?int \w+\(void\)$")
BAD_BETWEEN = re.compile(r"(^L_\w+:)|goto |return|CALL|pop16|rSP|[{}]|cond\(|^\s*if ")


SIG = dict(re.findall(r'RW\((\w+), 0x\w+, 0x\w+, "([^"]*)"', open("src/rewrite_list.h").read()))


def flags_dead(lines, i, cfun=False):
    """the routine's flags are overwritten before anything reads them: by a
    flag-setting operation, a call (the game's functions don't read the
    flags they are called with) or, in a C function, its return"""
    for l in lines[i:]:
        if l is None:
            continue
        if "cond(" in l or "cpu." in l or "get_pf" in l or "flags" in l.lower():
            return False
        if re.search(r"alu_(add|sub|logic)\(", l) or re.search(r"\bCALL(F|_OWN)\(", l):
            return True
        if cfun and re.search(r"\breturn retf\(\);", l):
            return True
        if re.match(r"^L_\w+:", l) or re.search(r"goto |return|CALL|^\}", l):
            return False
    return False


def convert(path):
    lines = open(path).read().split("\n")
    own = 0x0110 if "rw_crt" in path else None  # CALL_OWN's segment: the file's
    full = pushed = kept = 0
    funcs = set()
    i = 0
    while i < len(lines):
        m = lines[i] is not None and CALL.match(lines[i])
        key = m and ((int(m.group(3), 16), int(m.group(4), 16)) if m.group(3) else (own, int(m.group(6), 16)))
        if not m or (key[0] != 0x0110 or key[1] not in LIB) and key not in GAME:
            i += 1
            continue
        game = key in GAME
        f = i
        while lines[f] is None or not FUNC.match(lines[f]):
            f -= 1
        fname = re.match(r"^(?:static )?int rw_(\w+)\(void\)$", lines[f]).group(1)
        sg = SIG.get(fname, "")
        cfun = sg.startswith("55 8b ec") or sg.startswith("c8 ")
        kind = None
        if game:
            n, expr = GAME[key][:2]
            kind = GAME[key][2] if len(GAME[key]) > 2 else None
            # the compiler's code never reads the registers a runtime helper
            # leaves as its own; the runtime's own code is checked
            if kind and own and not regs_dead(lines, i + 1, cfun):
                kept += 1
                i += 1
                continue
        else:
            lid, n, expr = LIB[key[1]]
        ind, call, ret = m.group(1), m.group(2), m.group(5) or m.group(7)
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
        if kind == "pop":
            a, pops, tierA = None, [], True
            ok = flags_dead(lines, i + 1, cfun)
        elif n == 0:
            ok = flags_dead(lines, i + 1, cfun)
        elif a and int(a.group(1), 16) == 2 * n:
            ok = True  # the add sets (or kills) the flags after the call
        elif len(pops) == n:
            ok = flags_dead(lines, pops[-1] + 1, cfun)
        else:
            ok = flags_dead(lines, i + 1, cfun)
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
        if game and n == 0:
            lines[i] = "%sGAME_STACK_PUSHED(%s); %s" % (ind, ret, expr)
            full += 1
        elif kind == "pop":
            lines[i] = ("%sif (unlikely(!(a_[2] | a_[3])) || lib_due()) { push16(a_[3]); push16(a_[2]); push16(a_[1]); "
                        "push16(a_[0]); %s; } else { GAME_STACK(4, %s); %s }") % (ind, call, ret, expr)
            full += 1
        elif tierA:
            if game:
                lines[i] = "%sGAME_STACK(%d, %s); %s" % (ind, n, ret, expr)
            else:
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
            if game:
                lines[i] = "%sGAME_STACK_PUSHED(%s); %s" % (ind, ret, expr)
            else:
                lines[i] = "%sLIB_CALL_PUSHED(%s, %s, %s, %s);" % (ind, lid, call, ret, expr)
            pushed += 1
        f = i
        while lines[f] is None or not FUNC.match(lines[f]):
            f -= 1
        if n:
            funcs.add(f)
        i += 1
    for f in sorted(funcs, reverse=True):
        assert lines[f + 1] == "{"
        if not (lines[f + 2] or "").startswith("\tuint16_t a_[5];"):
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
