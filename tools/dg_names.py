#!/usr/bin/env python3
"""
Names for the game's variables in its data segment (DGROUP): writes
src/dg_names.h, and with --apply puts the names in the rewrites (src/rw_*.c)
where they use one of those offsets. The code doesn't change: --check (run by
scripts/names-check.sh) compares the rewrites' machine code with and without
the names.

  tools/dg_names.py [--apply]      (from the top of the repository, with the
                                    game's SCORCH.EXE in Original_EXE)
  tools/dg_names.py --check        compile the rewrites with the names and with
                                    the offsets back in their place and compare
                                    their machine code (scripts/names-check.sh)

Every name comes from something that shows what the variable is:
  - the settings: the game's settings reader (13b5:0005, src/rw_rest.c) looks
    up each scorch.cfg key by its text and stores the value it parsed in one
    variable (or copies the text into one buffer): DG_CFG_<key>;
  - the item table: 48 records of 0x34 bytes whose price and bundle (+4, +6)
    are the shop's ($400/10 for the Baby Missile, ...): DG_ITEMS;
  - the game's text table: far pointers to its texts, the item names first in
    the same order as the records: DG_TEXTS, DG_ITEM_NAMES, and the computer
    players' kinds among them (Moron ... Sentient): DG_AI_KIND_NAMES;
  - what the port's own code already names and uses: the state record's wind,
    aim and tanks (src/main.c), the test clock's tick count and keyboard
    variables (src/machine.c), and the graphics library's variables and the
    screen modes (src/hal.c, checked there against the game's code).
Each one is checked against the game's own bytes or code here; a check that
fails stops the tool.
"""
import re
import struct
import sys

EXE = 'Original_EXE/SCORCH.EXE'
OUT = 'src/dg_names.h'


def dgroup():
    exe = open(EXE, 'rb').read()
    hdr = struct.unpack('<14H', exe[:28])
    img = bytearray(exe[hdr[4] * 16:])
    for i in range(hdr[3]):
        o, s = struct.unpack('<HH', exe[hdr[12] + 4 * i:hdr[12] + 4 * i + 4])
        p = s * 16 + o
        v = struct.unpack('<H', img[p:p + 2])[0]
        img[p:p + 2] = struct.pack('<H', (v + 0x110) & 0xffff)
    return bytes(img[(0x5048 - 0x110) * 16:][:0x10000])


D = dgroup()


def cstr(o):
    return D[o:D.index(b'\0', o)].decode('latin1')


def word(o):
    return struct.unpack('<H', D[o:o + 2])[0]


def check(ok, what):
    if not ok:
        sys.exit('dg_names: %s' % what)


def known():
    """the names src/dg_names.h has now: name -> offset"""
    try:
        return {m.group(1): int(m.group(2), 16)
                for m in re.finditer(r'#define (DG_\w+) +0x([0-9a-f]{4})', open(OUT).read())}
    except OSError:
        return {}


def unnamed(t, names):
    """t with the names in the rewrites' accesses back as offsets"""
    def sub(m):
        o = names[m.group(2)] + (2 if m.group(3) else 0)
        return '%s(0x%04x' % (m.group(1), o)
    return re.sub(r'\b(DGW|SET_DGW|DSA|CALLF_PTR)\((DG_\w+)( \+ 2)?(?=[,)])', sub, t)


def settings():
    src = unnamed(open('src/rw_rest.c').read(), known())
    b = re.search(r'\nint rw_config_0005\(void\)\n\{\n(.*?)\n\}\n', src, re.S)
    check(b, 'the settings reader (rw_config_0005) is not in src/rw_rest.c')
    parts = re.split(r'push16\(0x([0-9a-f]+)\);\n\tIC\(\d+\);\n\tCALLF\(0x157a, 0x00d4', b.group(1))
    out = []
    for k in range(1, len(parts), 2):
        key, seg = cstr(int(parts[k], 16)), parts[k + 1]
        check(re.match(r'^[A-Z0-9_]+$', key), 'not a setting: %r' % key)
        m = re.match(r'.{0,200}?push16\(rDX\);\n\tpush16\(rAX\);\n\tpush16\(sDS\);\n\tpush16\(0x([0-9a-f]+)\);'
                     r'\n\tIC\(\d+\);\n\tCALLF\(0x0110, 0x584d', seg, re.S)
        if m:  # a text: strcpy into a buffer
            out.append((int(m.group(1), 16), 'CFG_' + key, 'setting %s in scorch.cfg: its text' % key))
            continue
        st = re.findall(r'SET_DGW\(0x([0-9a-f]+), ', seg)
        if not st:
            continue
        o, what = int(st[0], 16), 'word'
        if len(st) > 1 and int(st[1], 16) == o - 2 and \
                re.search(r'SET_DGW\(0x%04x, rDX\);\n\tSET_DGW\(0x%04x, rAX\)' % (o, o - 2), seg):
            o, what = o - 2, 'dword'
        out.append((o, 'CFG_' + key, 'setting %s in scorch.cfg (%s)' % (key, what)))
    check(len(out) >= 40, 'only %d settings found' % len(out))
    return out


def tables():
    out = []
    # the text table: far pointers into the data segment, from 0x1f90
    o, n = 0x1f90, 0
    while word(o + 2) == 0x5048:
        o += 4
        n += 1
    check(cstr(word(0x1f90)) == 'Baby Missile' and n > 200, 'the text table is not at 0x1f90')
    out.append((0x1f90, 'TEXTS', 'the game\'s texts: %d far pointers' % n))
    out.append((0x1f90, 'ITEM_NAMES', 'the items\' names: the first 48 of DG_TEXTS, as DG_ITEMS'))
    ai = 0x2074
    check([cstr(word(ai + 4 * k)) for k in range(3)] == ['Moron', 'Shooter', 'Poolshark'],
          'the computer players\' kinds are not at 0x2074')
    out.append((ai, 'AI_KIND_NAMES', 'the kinds of computer player\'s names (Moron, Shooter ...)'))
    # the items: price and bundle at +4 and +6, as the shop shows them
    shop = [(400, 10), (1875, 5), (10000, 3), (12000, 1), (10000, 2), (7000, 2)]
    check([struct.unpack('<HH', D[0x11f6 + k * 0x34 + 4:0x11f6 + k * 0x34 + 8]) for k in range(6)] == shop,
          'the item records are not at 0x11f6')
    out.append((0x11f6, 'ITEMS', 'the items (weapons, then accessories): 48 records of 0x34 bytes, '
                                 'price +4, bundle +6'))
    return out


def port_names():
    out = []
    main = open('src/main.c').read()
    for n in ('WIND', 'ANGLE', 'POWER', 'TANKS'):
        m = re.search(r'#define DG_%s 0x([0-9A-Fa-f]{4}) *(?:/\* *(.*?) *\*/)?' % n, main)
        check(m, 'DG_%s is not in src/main.c' % n)
        what = {'WIND': 'the wind, as the status line shows it',
                'ANGLE': 'the aim being worked on: its angle',
                'POWER': 'the aim being worked on: its power',
                'TANKS': 'the tanks\' records, 0xCA bytes each'}[n]
        out.append((int(m.group(1), 16), n, what))
    mach = open('src/machine.c').read()
    for o, name, what in ((0xEE78, 'TIMER_TICKS', 'the game\'s timer tick count (its INT 8 handler)'),
                          (0x5034, 'KBD_STATE', 'its keyboard handler\'s state (INT 9)'),
                          (0xD0B2, 'KEY_BUF_HEAD', 'its key buffer'),
                          (0xD2BE, 'KEYS_HELD', 'its tables of keys held')):
        check('dg + 0x%04X' % o in mach, 'the test clock no longer watches %04x' % o)
        out.append((o, name, what))
    hal = open('src/hal.c').read()
    for name, what in (('PAL_BUF', 'the colour table being set (hal.c)'),
                       ('FG_COLOR', 'the graphics library: the colour (byte)'),
                       ('FG_COLORW', 'the graphics library: the colour twice (VESA fills)'),
                       ('FG_PITCH', 'the graphics library: bytes per row'),
                       ('FG_WBANK', 'the graphics library: far pointer, switch the bank for writing'),
                       ('FG_RBANK', 'the graphics library: far pointer, switch the bank for reading'),
                       ('FG_PLANES', 'the graphics library: Mode X map masks'),
                       ('FG_LBANK', 'the graphics library: VESA, the line\'s current bank'),
                       ('FG_VSEG', 'the graphics library: the picture segment of getimage/putimage'),
                       ('MODES', 'the screen modes: records of 0x44 bytes'),
                       ('MODE_COUNT', 'how many screen modes'),
                       ('TK_TAB', 'the tank shapes\' sizes')):
        m = re.search(r'#define %s 0x([0-9a-fA-F]{4})\b' % name, hal)
        check(m, '%s is not in src/hal.c' % name)
        out.append((int(m.group(1), 16), name, what))
    return out


def names():
    out = [(o, 'DG_' + n, w) for o, n, w in settings() + tables() + port_names()]
    seen = {}
    for o, n, w in out:
        check(n not in seen, 'two %s' % n)
        seen[n] = o
    return sorted(out, key=lambda v: (v[0], v[1]))


def write(vs):
    with open(OUT, 'w') as f:
        f.write('/*\n * The game\'s variables in its data segment that are known, by their offset\n'
                ' * in it. Written by tools/dg_names.py, which says where each name comes from.\n */\n'
                '#ifndef DG_NAMES_H\n#define DG_NAMES_H\n')
        for o, n, w in vs:
            f.write('#define %-28s 0x%04x /* %s */\n' % (n, o, w))
        f.write('#endif\n')
    print('%d names' % len(vs))


def apply(vs):
    # one name per offset: the first in the list (a variable before a table at the same place)
    byoff = {}
    for o, n, w in vs:
        if n in ('DG_ITEM_NAMES',):
            continue
        byoff.setdefault(o, n)
    dword = {o: n for o, n, w in vs if '(dword)' in w}
    total = 0
    for p in sorted(__import__('glob').glob('src/rw_*.c')):
        t = open(p).read()

        def sub(m):
            nonlocal total
            o = int(m.group(2), 16)
            if o in byoff:
                total += 1
                return '%s(%s' % (m.group(1), byoff[o])
            if o - 2 in dword:
                total += 1
                return '%s(%s + 2' % (m.group(1), dword[o - 2])
            return m.group(0)
        u = re.sub(r'\b(DGW|SET_DGW|DSA|CALLF_PTR)\(0x([0-9a-f]{1,4})(?=[,)])', sub, t)
        if u != t:
            if '#include "dg_names.h"' not in u:
                u = u.replace('#include "rewrite_impl.h"\n', '#include "rewrite_impl.h"\n#include "dg_names.h"\n', 1)
            open(p, 'w').write(u)
    print('%d uses named in the rewrites' % total)


def check_code():
    """the rewrites compile to the same machine code with the names as without"""
    import glob
    import os
    import subprocess
    import tempfile
    names = known()
    d = tempfile.mkdtemp()
    cc = ['cc', '-std=gnu99', '-O2', '-g0', '-fno-strict-aliasing', '-Isrc', '-DNATIVE_HEAP', '-c']
    bad = 0
    for p in sorted(glob.glob('src/rw_*.c')):
        b = os.path.basename(p)[:-2]
        t = open(p).read()
        u = unnamed(t, names)
        if u == t:
            continue
        open(os.path.join(d, b + '.c'), 'w').write(u)
        texts = []
        for src, o in ((p, b + '.named.o'), (os.path.join(d, b + '.c'), b + '.o')):
            o = os.path.join(d, o)
            subprocess.run(cc + ['-o', o, src], check=True)
            subprocess.run(['objcopy', '-O', 'binary', '-j', '.text', o, o + '.text'], check=True)
            texts.append(open(o + '.text', 'rb').read())
        if texts[0] != texts[1]:
            print('dg_names: %s: different machine code with the names' % p)
            bad = 1
    if not bad:
        print('dg_names: the rewrites\' machine code is the same with the names')
    return bad


if __name__ == '__main__':
    if '--check' in sys.argv[1:]:
        sys.exit(check_code())
    vs = names()
    write(vs)
    if '--apply' in sys.argv[1:]:
        apply(vs)
