#!/usr/bin/env python3
"""
Choose the game's variables and tables that only rewritten code uses, and move
them out of the DOS data segment (src/mv.h, docs/REWRITE_PLAN.md chunk 10).

  tools/mv_pick.py candidates OUT
        write the words of the data segment that may move (one offset a line)
  tools/mv_pick.py pick PROFILE...
        from the profiles of runs with --mv-profile OUT,PROFILE (every
        candidate moved): the words the rewrites used and nothing else touched
        in any run, joined into variables and tables where they are next to
        each other and the same function used them first, named by the part
        of the game that uses them; writes
        src/mv_list.h
  tools/mv_pick.py drop LOG...
        take out of src/mv_list.h every variable that a --mv-watch log shows
        something else touched (it was given back)

Run from the top of the repository, after `make` (candidates reads build/gen).

A word may move (candidates) unless:
  - a function that can run while they are moved names it by a fixed offset in
    DS (LIN(sDS, 0xo) in build/gen, the bytes of a byte, word or dword there):
    those accesses skip the moved variables' guard (src/cpu.h rdd16 and the
    others). That is every translated function but the rewritten ones, and the
    rewritten ones too where the rewrite can hand back to it (return 0);
  - another source file (src/*.c) names a constant near it: the port's native
    code may read it straight from memory;
  - the test clock watches it (machine.c poll_mark).
Every other access to a moved byte is guarded: the rewrites' own (src/mv.h)
find its native copy, and anything else gives it back to the data segment
first. So the choice can only cost moves, never change the game; the profiles
and the watch (--mv-watch) make sure the recorded sessions never give one back.
"""
import glob
import os
import re
import sys

LIST = 'src/mv_list.h'
HEAD = ('/* The variables moved out of the data segment (mv.h): MV(name, offset, bytes,\n'
        ' * what it is). Written by tools/mv_pick.py pick; the names say which part of\n'
        ' * the game uses each (tools/names.txt) and how, as far as that is known. */\n')


def read_list():
    out = []
    for m in re.finditer(r'^MV\((\w+), 0x([0-9a-f]+), (\d+), "(.*)"\)', open(LIST).read(), re.M):
        out.append((m.group(1), int(m.group(2), 16), int(m.group(3)), m.group(4)))
    return out


def write_list(vs):
    with open(LIST, 'w') as f:
        f.write(HEAD)
        for name, o, n, what in sorted(vs, key=lambda v: v[1]):
            f.write('MV(%s, 0x%04x, %d, "%s")\n' % (name, o, n, what))


def rewrites():
    lst = open('src/rewrite_list.h').read()
    return {m.group(1): (m.group(2), m.group(3))
            for m in re.finditer(r'RW\((\w+), 0x([0-9a-f]+), 0x([0-9a-f]+)', lst)}


def candidates(out):
    name2addr = rewrites()
    hands_back = set()
    for f in glob.glob('src/rw_*.c'):
        for m in re.finditer(r'\nint rw_(\w+)\(void\)\n\{\n(.*?)\n\}\n', open(f).read(), re.S):
            if 'return 0;' in m.group(2):
                hands_back.add(m.group(1))
    done = set('%s:%s' % v for k, v in name2addr.items() if k not in hands_back)
    excl = set()
    for g in glob.glob('build/gen/seg_*.c'):
        seg = os.path.basename(g)[4:8]
        t = open(g).read()
        for m in re.finditer(r'\nvoid f_%s_([0-9a-f]{4})[a-z_0-9]*\(void\)\n\{\n(.*?)\n\}\n' % seg, t, re.S):
            if '%s:%s' % (seg, m.group(1)) in done:
                continue
            for c in re.findall(r'LIN\(sDS, 0x([0-9a-f]+)\)', m.group(2)):
                v = int(c, 16)
                excl.update(range(v - 3, v + 4))
    for f in glob.glob('src/*.c'):
        b = os.path.basename(f)
        if b.startswith('rw_') or b in ('rewrite.c', 'mv.c'):
            continue
        for c in re.findall(r'0x([0-9a-fA-F]{4})\b', open(f).read()):
            v = int(c, 16)
            excl.update(range(v - 1, v + 0x42))
    m = open('src/machine.c').read()
    for o, n in re.findall(r'poll_mark\(dg \+ 0x([0-9A-Fa-f]+), (0x[0-9A-Fa-f]+|\d+)\)', m):
        o = int(o, 16)
        excl.update(range(o - 1, o + int(n, 0)))
    words = [o for o in range(0, 0x10000, 2) if o not in excl and o + 1 not in excl]
    open(out, 'w').write(''.join('%04x\n' % o for o in words))
    print('%d of 32768 words may move' % len(words))


def modules():
    mods, fnames = {}, {}
    for l in open('tools/names.txt'):
        m = re.match(r'module ([0-9a-f]{4}) (\S+)', l)
        if m:
            mods[m.group(1)] = m.group(2)
        m = re.match(r'([0-9a-f]{4}):([0-9a-f]{4}) (\S+)', l)
        if m:
            fnames[(m.group(1), m.group(2))] = m.group(3)
    return mods, fnames


def enclosing(seg, ip):
    """the rewritten or translated function that holds seg:ip"""
    p = 'build/gen/seg_%s.c' % seg
    if not os.path.exists(p):
        return None
    offs = sorted(int(o, 16) for o in re.findall(r'^void f_%s_([0-9a-f]{4})' % seg, open(p).read(), re.M))
    best = None
    for o in offs:
        if o <= ip:
            best = o
    return None if best is None else '%04x' % best


def pick(profiles):
    used, other, who = {}, set(), {}
    for p in profiles:
        for line in open(p):
            o, u, x, w = line.split()
            o = int(o, 16)
            if int(x):
                other.add(o)
            if int(u):
                used[o] = used.get(o, 0) + int(u)
                who.setdefault(o, w)
    words = sorted(o for o in used if o not in other)
    mods, fnames = modules()
    rws = {v: k for k, v in rewrites().items()}
    fn = {}
    for o in words:
        seg, ip = who[o].split(':')
        fn[o] = (seg, enclosing(seg, int(ip, 16)))
    # words next to each other that the same function used first: one variable
    # or table
    groups, cur = [], []
    for o in words + [None]:
        if cur and (o is None or o != cur[-1] + 2 or fn[o] != fn[cur[-1]]):
            groups.append(cur)
            cur = []
        if o is not None:
            cur.append(o)
    vs = []
    for g in groups:
        seg, f = fn[g[0]]
        part = mods.get(seg, 'seg' + seg)
        user = rws.get((seg, f)) or fnames.get((seg, f)) or '%s_%s' % (part, f)
        n = 2 * len(g)
        kind = 'table' if n > 4 else 'var'
        name = '%s_%s_%04x' % (part, kind, g[0])
        what = '%s of %d bytes, first used by %s (%s:%s)' % (
            'a table' if kind == 'table' else 'a variable', n, user, seg, f)
        vs.append((name, g[0], n, what))
    write_list(vs)
    print('%d words the rewrites used and nothing else touched: %d variables and %d tables'
          % (len(words), sum(1 for v in vs if v[2] <= 4), sum(1 for v in vs if v[2] > 4)))


def drop(logs):
    vs = read_list()
    hit = set()
    for p in logs:
        for line in open(p):
            m = re.match(r'(read|write) ([0-9a-f]{4}) ', line)
            if m:
                hit.add(int(m.group(2), 16))
    gone = [v for v in vs if any(v[1] <= h < v[1] + v[2] for h in hit)]
    write_list([v for v in vs if v not in gone])
    print('dropped %d: %s' % (len(gone), ' '.join(v[0] for v in gone)))


if __name__ == '__main__':
    if len(sys.argv) < 2 or sys.argv[1] not in ('candidates', 'pick', 'drop'):
        sys.exit(__doc__)
    {'candidates': lambda: candidates(sys.argv[2]), 'pick': lambda: pick(sys.argv[2:]),
     'drop': lambda: drop(sys.argv[2:])}[sys.argv[1]]()
