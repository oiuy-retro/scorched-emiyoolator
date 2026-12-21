#!/usr/bin/env python3
"""
Choose the game's variables that only rewritten code uses, and move them out of
the DOS data segment (src/mv.h, docs/REWRITE_PLAN.md chunk 10).

  tools/mv_pick.py scan     choose them: write src/mv_list.h
  tools/mv_pick.py drop LOG...
                            take out of src/mv_list.h every offset that a
                            --mv-watch log shows something else used, with
                            the words next to it (most likely one table)
  tools/mv_pick.py apply    make the rewrites use the native copies of the
                            listed ones: DGW(0xo) -> MVW(o), SET_DGW(0xo, v) ->
                            SET_MVW(o, v) in src/rw_*.c, and back for any
                            MVW(o) whose offset is no longer listed

Run from the top of the repository, after `make` (scan reads build/gen).

A word (two bytes at offset o of DGROUP) is chosen when:
  - every rewrite that names it uses a plain DGW(o) / SET_DGW(o, v) (or the
    MVW forms), and each of those rewrites is checked by the trace
    (rw_calls_out in src/rewrite.c) and never hands over to the interpreter
    (no BAIL_RW, no jump_any);
  - no rewrite reaches near it another way (DSA, les_bx_ds, CALLF_PTR, an
    address built from DS);
  - no function that is still translated (build/gen) names it: not as a
    direct address (LIN(sDS, o), with the bytes of a byte, word or dword
    there), nor as the base of a table or record, an address loaded into a
    register, or an instruction's constant (o-3 up to o+0x41 then);
  - no other source file (src/*.c) names a constant near it, so the native
    parts of the port (hal.c, settings.c, ...) don't read it;
  - the test clock (machine.c poll_mark) doesn't watch it.
This only picks the candidates. `--mv-watch FILE` checks them in a real run:
every access to the data segment's copy while they are moved is logged, and
`drop` takes those out; scripts/equivalence.sh runs every recorded session
that way and expects none.
"""
import glob
import os
import re
import sys

LIST = 'src/mv_list.h'
HEAD = ('/* The variables moved out of the data segment: their offsets in it (mv.h).\n'
        ' * Written by tools/mv_pick.py. */\n')

ACC = r'\b(SET_DGW|DGW|SET_MVW|MVW)\((?:0x)?([0-9a-f]{1,4})\b'


def read_list():
    return [int(x, 16) for x in re.findall(r'^MV\(([0-9a-f]+)\)', open(LIST).read(), re.M)]


def write_list(offs):
    with open(LIST, 'w') as f:
        f.write(HEAD + ''.join('MV(%04x)\n' % o for o in sorted(set(offs))))


def scan():
    src = {f: open(f).read() for f in glob.glob('src/rw_*.c')}
    rwc = open('src/rewrite.c').read()
    lst = open('src/rewrite_list.h').read()
    name2addr = {m.group(1): (m.group(2), m.group(3))
                 for m in re.finditer(r'RW\((\w+), 0x([0-9a-f]+), 0x([0-9a-f]+)', lst)}
    i = rwc.index('rw_calls_out')
    traced = set(re.findall(r'\[RW_(\w+)\]', rwc[i:rwc.index('};', i)]))
    funcs = {}
    for t in src.values():
        for m in re.finditer(r'\nint rw_(\w+)\(void\)\n\{\n(.*?)\n\}\n', t, re.S):
            funcs[m.group(1)] = m.group(2)
    word, other, bails = {}, set(), set()
    for n, b in funcs.items():
        if 'BAIL_RW' in b or 'jump_any' in b:
            bails.add(n)
        for m in re.finditer(ACC, b):
            word.setdefault(int(m.group(2), 16), set()).add(n)
        for m in re.finditer(r'\b(DSA|les_bx_ds|CALLF_PTR)\(0x([0-9a-f]+)', b):
            o = int(m.group(2), 16)
            other.update(range(o - 3, o + 6))
        for m in re.finditer(r'LIN\(sDS, \(uint16_t\)\(0x([0-9a-f]+)', b):
            o = int(m.group(1), 16)
            other.update(range(o - 3, o + 6))
    cands = set()
    for o, users in word.items():
        if any(u not in traced or u in bails or u not in name2addr for u in users):
            continue
        if o in other or o + 1 in other:
            continue
        cands.add(o)
    done = set('%s:%s' % v for k, v in name2addr.items() if k not in bails)
    excl = set()
    for g in glob.glob('build/gen/seg_*.c'):
        seg = os.path.basename(g)[4:8]
        t = open(g).read()
        for m in re.finditer(r'\nvoid f_%s_([0-9a-f]{4})[a-z_0-9]*\(void\)\n\{\n(.*?)\n\}\n' % seg, t, re.S):
            if '%s:%s' % (seg, m.group(1)) in done:
                continue
            body = m.group(2)
            for c in re.findall(r'LIN\(sDS, 0x([0-9a-f]+)\)', body):
                v = int(c, 16)
                excl.update(range(v - 3, v + 2))
            bases = re.findall(r'LIN\(s[DE]S, \(uint16_t\)\(r[A-Z]{2} \+ 0x([0-9a-f]+)\)', body)
            bases += re.findall(r'= \(uint16_t\)\(0x([0-9a-f]+)u?\)', body)
            for line in body.split('\n'):
                if 'Insn I' in line:
                    bases += re.findall(r'0x([0-9a-f]{3,4})\b', line)
                elif 'push16(0x' in line and not ('call' in line or 'sCS =' in line or 'f_' in line):
                    bases += re.findall(r'push16\(0x([0-9a-f]+)\)', line)
            for c in bases:
                v = int(c, 16)
                if v >= 0x100:
                    excl.update(range(v - 3, v + 0x42))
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
    final = sorted(o for o in cands if o not in excl and o + 1 not in excl)
    write_list(final)
    print('%d words named by rewrites, %d only by traced ones, %d chosen' % (len(word), len(cands), len(final)))


def drop(logs):
    offs = set(read_list())
    hit = set()
    for p in logs:
        for line in open(p):
            m = re.match(r'(read|write) ([0-9a-f]{4}) by', line)
            if m:
                hit.add(int(m.group(2), 16) & ~1)
                hit.add((int(m.group(2), 16) - 1) & 0xffff)
    gone = set(o for o in offs if o in hit or o + 1 in hit)
    # words next to each other are most likely one table: one of them used
    # by something else, the whole run goes
    run = []
    for o in sorted(offs) + [None]:
        if run and (o is None or o != run[-1] + 2):
            if gone & set(run):
                gone |= set(run)
            run = []
        if o is not None:
            run.append(o)
    gone = sorted(gone)
    write_list(offs - set(gone))
    print('dropped %d: %s' % (len(gone), ' '.join('%04x' % o for o in gone)))


def apply():
    offs = set(read_list())
    n_to = n_back = 0
    for f in sorted(glob.glob('src/rw_*.c')):
        t = open(f).read()

        def to_mv(m):
            nonlocal n_to
            o = int(m.group(2), 16)
            if o not in offs:
                return m.group(0)
            n_to += 1
            return '%s(%04x' % ('SET_MVW' if m.group(1) == 'SET_DGW' else 'MVW', o)

        def to_dg(m):
            nonlocal n_back
            o = int(m.group(2), 16)
            if o in offs:
                return m.group(0)
            n_back += 1
            return '%s(0x%04x' % ('SET_DGW' if m.group(1) == 'SET_MVW' else 'DGW', o)

        u = re.sub(r'\b(SET_DGW|DGW)\(0x([0-9a-f]{1,4})(?=[,)])', to_mv, t)
        u = re.sub(r'\b(SET_MVW|MVW)\(([0-9a-f]{4})(?=[,)])', to_dg, u)
        if u != t:
            open(f, 'w').write(u)
    print('%d accesses now native, %d back to the data segment' % (n_to, n_back))


if __name__ == '__main__':
    if len(sys.argv) < 2 or sys.argv[1] not in ('scan', 'drop', 'apply'):
        sys.exit(__doc__)
    if sys.argv[1] == 'scan':
        scan()
    elif sys.argv[1] == 'drop':
        drop(sys.argv[2:])
    else:
        apply()
