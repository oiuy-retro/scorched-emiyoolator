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
  - the tanks' records: the turn routine (29c5:0c62, src/rw_play.c) keeps its
    tank, a far pointer, in DG_CUR_TANK and shows the tank's power and angle
    after the texts "Power" and "Angle", sets a colour from its red, green and
    blue and writes its name; the players routines (2b26:0b03, 0b6e) work out
    its most power and keep its power under it; and the records are found as
    DG_TANKS + 0xCA * n; the routine that sets a tank up for a game (2b26:0320)
    sets every item's count in the table at +b2 (99 Baby Missiles) and its
    cash at +be to INITIAL_CASH; the score routine (2b26:0819) gives the big
    number at +ba as its score, and the scores screen writes "Team %d" with
    +30. The fields are TANK_<name>, offsets in a
    record, named where the record is DG_CUR_TANK's or one of those routines'
    tank;
  - what the port's own code already names and uses: the state record's wind
    (src/main.c), the test clock's tick count and keyboard
    variables (src/machine.c), and the graphics library's variables and the
    screen modes (src/hal.c, checked there against the game's code).
Each one is checked against the game's own bytes or code here; a check that
fails stops the tool.
"""
import re
import struct
import sys
sys.path.insert(0, 'tools')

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
                for m in re.finditer(r'#define ((?:DG|TANK)_\w+) +0x([0-9a-f]{1,4})\b', open(OUT).read())}
    except OSError:
        return {}


def plain_src(p):
    """a rewrite's source with the tanks' fields as plain word accesses
    (tools/tank_struct.py), as the evidence below reads it"""
    import tank_struct
    return tank_struct.plain(open(p).read())


def unnamed(t, names):
    """t with the names in the rewrites' accesses back as offsets"""
    def sub(m):
        o = names[m.group(2)] + (2 if m.group(3) else 0)
        return '%s(0x%04x' % (m.group(1), o)
    t = re.sub(r'\b(DGW|SET_DGW|DSA|CALLF_PTR|les_bx_ds)\((DG_\w+)( \+ 2)?(?=[,)])', sub, t)
    t = re.sub(r'\b(alu_add\(r[A-D]X), (DG_\w+),', lambda m: '%s, 0x%04x,' % (m.group(1), names[m.group(2)]), t)
    t = re.sub(r'\b(ESW|SET_ESW)\((TANK_\w+)(?=[,)])', lambda m: '%s(0x%x' % (m.group(1), names[m.group(2)]), t)
    t = re.sub(r'(rBX \+ )(TANK_\w+)\)', lambda m: '%s0x%04x)' % (m.group(1), names[m.group(2)]), t)
    t = re.sub(r'(alu_add\(rAX, )(TANK_\w+),', lambda m: '%s0x%x,' % (m.group(1), names[m.group(2)]), t)
    return t


def settings():
    src = unnamed(plain_src('src/rw_rest.c'), known())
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
    for n in ('WIND',):
        m = re.search(r'#define DG_%s 0x([0-9A-Fa-f]{4}) *(?:/\* *(.*?) *\*/)?' % n, main)
        check(m, 'DG_%s is not in src/main.c' % n)
        what = {'WIND': 'the wind, as the status line shows it'}[n]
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


# the routines whose first argument (bp+6) is a tank's record, by the
# evidence below: the turn routine and the players routines that set power
# the routines whose argument at bp+n is a tank: n
TANK_FUNCS = {'play_0c62': 6, 'player_0b03': 6, 'player_0b6e': 6, 'player_0abe': 6, 'player_0320': 6,
              'player_0819': 0xa, 'listh_0038': 0xa}


def body(src, name):
    b = re.search(r'\nint rw_%s\(void\)\n\{\n(.*?)\n\}\n' % name, src, re.S)
    check(b, 'rw_%s is not where it was' % name)
    return b.group(1)


def text_at(o):
    """the game text that the far pointer at o in the text table points to"""
    return cstr(word(o))


def tanks():
    """the tanks' records and the fields the code shows: (DG names, TANK names)"""
    play = unnamed(plain_src('src/rw_play.c'), known())
    turn = body(play, 'play_0c62')
    # it keeps its tank (bp+6, a far pointer) in 5182
    check(re.search(r'rDX = BPW\(0x8\);\n\trAX = BPW\(0x6\);\n\tSET_DGW\(0x5184, rDX\);\n\tSET_DGW\(0x5182, rAX\);', turn),
          'the turn routine no longer keeps its tank in 5182')
    # "Power:" then the tank's +9e as %4d, "Angle:" then its +92 as %2d
    for label, fmt, f in (('Power', '%4d', 0x9e), ('Angle', '%2d', 0x92)):
        lo = [o for o in range(0x1f90, 0x2400, 4) if text_at(o) == label]
        check(lo, 'no text %s' % label)
        pat = (r'push16\(DGW\(0x%04x\)\);\n\tpush16\(DGW\(0x%04x\)\);\n\tpush16\(sDS\);\n\tpush16\(0x57b[26a]\);'
               r'.{0,400}?les_bx\(0x6\);\n\tpush16\(ESW\(0x%x\)\);\n\tpush16\(sDS\);\n\tpush16\(0x([0-9a-f]{4})\);'
               % (lo[0] + 2, lo[0], f))
        m = re.search(pat, turn, re.S)
        check(m and cstr(int(m.group(1), 16)) == fmt, 'the status line no longer shows %s from +%x' % (label, f))
    # colour 0xa3 set from the tank's +1c, +1e, +20 (467b:0005, the palette
    # helper), then its name, the far pointer at +b6, written (dotext)
    check(re.search(r'push16\(ESW\(0x20\)\);\n\tles_bx\(0x6\);\n\tpush16\(ESW\(0x1e\)\);\n\tles_bx\(0x6\);\n\t'
                    r'push16\(ESW\(0x1c\)\);\n\tpush16\(0xa3\);\n\tIC\(\d+\);\n\tCALLF\(0x467b, 0x0005', turn),
          'the status line no longer sets the tank\'s colour')
    check(re.search(r'push16\(ESW\(0xb8\)\);\n\tpush16\(ESW\(0xb6\)\);(\n\t[^\n]*){1,8}?CALLF\(0x4699, 0x0684', turn),
          'the status line no longer writes the tank\'s name')
    # 0b03: +9c = 1000 * a ratio, and power over it is brought down to it by
    # 0b6e, which sets +9e and keeps it from 0 to +9c
    p3 = body(play, 'player_0b03')
    check(re.search(r'rAX = 0x3e8;.*?SET_ESW\(0x9c, rAX\);.*?rAX = ESW\(0x9e\);\n\tles_bx\(0x6\);\n\t'
                    r'\{ \(void\)alu_sub\(rAX, ESW\(0x9c\)', p3, re.S), 'player_0b03 no longer works out the most power')
    p6 = body(play, 'player_0b6e')
    check('rBX + 0x009c' in p6 and 'rBX + 0x009e' in p6, 'player_0b6e no longer keeps the power under the most')
    p0 = body(play, 'player_0abe')
    check(re.search(r'rAX = ESW\(0x9e\);\n\trAX = \(uint16_t\)alu_add\(rAX, BPW\(0xa\).*?CALL_OWN\(0x0b6e', p0, re.S),
          'player_0abe no longer changes the power through 0b6e')
    # records of 0xCA bytes from d568: their address worked out that way
    n = 0
    for p in __import__('glob').glob('src/rw_*.c'):
        n += len(re.findall(r'alu_imul\(rAX, 0xca, 2, 0x0\);\n\trAX = \(uint16_t\)alu_add\(rAX, 0xd568,',
                            unnamed(plain_src(p), known())))
    check(n >= 4, 'the tanks\' records are no longer found as d568 + 0xCA * n')
    # 0320 sets a tank up for a game (its tank at bp+6): every item's count,
    # a word in the table at the far pointer +b2, to 0 for the 48 items of
    # DG_ITEMS (99 for the first, the Baby Missile), and the big number at
    # +be (0c07:02c4 sets one from a long) to INITIAL_CASH (0 in team mode 2,
    # where the team's cash is used)
    p2 = body(play, 'player_0320')
    check(word(0x1bb6) == 48 and 'DGW(0x1bb6)' in p2 and
          re.search(r'rBX \+ 0x00b2\)\); uint16_t o_ = rd16\(A\), s_ = rd16\(A \+ 2\); rBX = o_; sES = s_; \}\n\t'
                    r'rAX = rSI;\n\trAX = \(uint16_t\)alu_add\(rAX, rAX, 0, 2, 0x0\);\n\t'
                    r'rBX = \(uint16_t\)alu_add\(rBX, rAX, 0, 2, 0x0\);\n\twr16\(LIN\(sES, rBX\), 0x63\);', p2),
          'player_0320 no longer sets the items\' counts at +b2')
    check(re.search(r'push16\(DGW\(0x516c\)\);\n\tpush16\(DGW\(0x516a\)\);.{0,120}?rAX = BPW\(0x6\);\n\t'
                    r'rAX = \(uint16_t\)alu_add\(rAX, 0xbe, 0, 2, 0x3f\);\n\tpush16\(BPW\(0x8\)\);\n\tpush16\(rAX\);'
                    r'\n\tIC\(\d+\);\n\tCALLF\(0x0c07, 0x02c4', p2, re.S),
          'player_0320 no longer gives a tank its starting cash at +be')
    # 0819 (the score of a tank at bp+a) counts each item's worth from them
    check(re.search(r'rBX \+ 0x00b2\).*?rBX \+ 0x1210\).*?rBX \+ 0x11fc\)', body(play, 'player_0819'), re.S),
          'player_0819 no longer reads the items\' counts')
    # 0819, a tank's score (its result at bp+6, its tank at bp+a): with any
    # SCORING but 2 a copy (0c07:0089) of the big number at the tank's +ba;
    # with 2, its cash and its items' worth
    p8 = body(play, 'player_0819')
    check(re.search(r'alu_sub\(DGW\(0x%04x\), 0x2, 0, 2, 0x3f\);' % dict((n, o) for o, n, w in settings())['CFG_SCORING'], p8)
          and re.search(r'rAX = BPW\(0xa\);\n\trAX = \(uint16_t\)alu_add\(rAX, 0xba, 0, 2, 0x3f\);\n\t'
                        r'push16\(BPW\(0xc\)\);\n\tpush16\(rAX\);\n\tpush16\(BPW\(0x8\)\);\n\tpush16\(BPW\(0x6\)\);'
                        r'\n\tIC\(\d+\);\n\tCALLF\(0x0c07, 0x0089', p8),
          'player_0819 no longer gives the big number at +ba as the score')
    # the scores screen writes "Team %d" with the tank's +30 plus one, and
    # 1199:0038 (a tank's cash, at bp+a) takes its team's record by +30
    sc = unnamed(plain_src('src/rw_screens.c'), known())
    check(cstr(0x4fd8) == 'Team %d' and re.search(r'rAX = ESW\(0x30\);\n\trAX = \(uint16_t\)alu_inc\(rAX, 2, 0x3e\);\n\t'
                                                    r'push16\(rAX\);\n\tpush16\(sDS\);\n\tpush16\(0x4fd8\);', sc),
          'the scores screen no longer writes the tank\'s team')
    lh = body(unnamed(plain_src('src/rw_util.c'), known()), 'listh_0038')
    check(re.search(r'les_bx\(0xa\);\n\trBX = ESW\(0x30\);\n\trBX = \(uint16_t\)alu_imul\(rBX, 0x16', lh),
          'listh_0038 no longer finds the tank\'s team record')
    dg = [(0x5182, 'CUR_TANK', 'far pointer: the tank whose turn it is (the turn routine keeps its tank here)'),
          (0xd568, 'TANKS', 'the tanks\' records, 0xCA bytes each (DG_TANKS + 0xCA * n), fields TANK_*')]
    fields = [(0x1c, 'TANK_RED', 'in a tank\'s record: its colour, red (0 to 63)'),
              (0x1e, 'TANK_GREEN', 'its colour, green'),
              (0x20, 'TANK_BLUE', 'its colour, blue'),
              (0x30, 'TANK_TEAM', 'its team, from 0 (the scores screen\'s "Team %d" is it plus one)'),
              (0x92, 'TANK_ANGLE', 'its angle (the status line\'s "Angle")'),
              (0x9c, 'TANK_MAXPOWER', 'the most power it can have (1000 at full health)'),
              (0x9e, 'TANK_POWER', 'its power (the status line\'s "Power")'),
              (0xb2, 'TANK_ITEMS', 'far pointer to its count of each item, a word each in DG_ITEMS order'),
              (0xb6, 'TANK_NAME', 'far pointer to its name'),
              (0xba, 'TANK_SCORE', 'its score, a big number (the score routine gives it, but with SCORING 2)'),
              (0xbe, 'TANK_CASH', 'its cash, a big number (0c07:02c4 sets one from a long; INITIAL_CASH at the start)')]
    return dg, fields


def names():
    dg, fields = tanks()
    out = [(o, 'DG_' + n, w) for o, n, w in settings() + tables() + port_names() + dg] + fields
    seen = {}
    for o, n, w in out:
        check(n not in seen, 'two %s' % n)
        seen[n] = o
    return sorted([v for v in out if v[1].startswith('DG_')], key=lambda v: (v[0], v[1])) + \
        [v for v in out if not v[1].startswith('DG_')]


def write(vs):
    with open(OUT, 'w') as f:
        f.write('/*\n * The game\'s variables in its data segment that are known, by their offset\n'
                ' * in it. Written by tools/dg_names.py, which says where each name comes from.\n */\n'
                '#ifndef DG_NAMES_H\n#define DG_NAMES_H\n')
        for o, n, w in vs:
            f.write(('#define %-28s 0x%04x /* %s */\n' if n.startswith('DG_') else
                     '#define %-28s 0x%02x   /* %s */\n') % (n, o, w))
        f.write('#endif\n')
    print('%d names' % len(vs))


def apply(vs, old):
    # old: the names the rewrites have now (read before the header is written)
    # one name per offset: the first in the list (a variable before a table at the same place)
    byoff = {}
    for o, n, w in vs:
        if n in ('DG_ITEM_NAMES', 'DG_TANKS') or not n.startswith('DG_'):
            continue
        byoff.setdefault(o, n)
    field = {o: n for o, n, w in vs if n.startswith('TANK_')}
    dword = {o: n for o, n, w in vs if '(dword)' in w}
    total = 0
    for p in sorted(__import__('glob').glob('src/rw_*.c')):
        t0 = open(p).read()
        t = unnamed(t0, old)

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
        u = re.sub(r'\b(DGW|SET_DGW|DSA|CALLF_PTR|les_bx_ds)\(0x([0-9a-f]{1,4})(?=[,)])', sub, t)

        def tanks_at(m):
            nonlocal total
            total += 1
            return m.group(1) + 'DG_TANKS,'
        u = re.sub(r'(alu_imul\(rAX, 0xca, 2, 0x0\);\n\trAX = \(uint16_t\)alu_add\(rAX, )0xd568,', tanks_at, u)

        def fields(block):
            nonlocal total

            def f(m):
                nonlocal total
                o = int(m.group(2), 16)
                if o in field:
                    total += 1
                    return '%s(%s' % (m.group(1), field[o])
                return m.group(0)

            def g(m):
                nonlocal total
                o = int(m.group(2), 16)
                if o in field:
                    total += 1
                    return '%s%s)' % (m.group(1), field[o])
                return m.group(0)
            block = re.sub(r'\b(ESW|SET_ESW)\((0x[0-9a-f]+)(?=[,)])', f, block)
            return re.sub(r'(rBX \+ )(0x00[0-9a-f]{2})\)', g, block)

        # the current tank: from its load up to the next change of ES:BX
        lines = u.split('\n')
        on = False
        for k, ln in enumerate(lines):
            if 'les_bx_ds(DG_CUR_TANK)' in ln:
                on = True
                continue
            if on and re.search(r'les_bx|sES = |rBX = |^\S|^L_|CALL|goto|return', ln):
                on = False
            if on:
                lines[k] = fields(ln)
        u = '\n'.join(lines)
        # the routines whose bp+6 is a tank: every les_bx(0x6) block
        for fn, arg in TANK_FUNCS.items():
            m = re.search(r'\nint rw_%s\(void\)\n\{\n.*?\n\}\n' % fn, u, re.S)
            if not m:
                continue
            ls = m.group(0).split('\n')
            on = False
            for k, ln in enumerate(ls):
                if re.search(r'les_bx\(0x%x\);' % arg, ln):
                    on = True
                    continue
                if on and re.search(r'les_bx|sES = |rBX = |^\S|^L_|CALL|goto|return', ln):
                    on = False
                if on:
                    ls[k] = fields(ln)
            fn_t = '\n'.join(ls)

            def addr(m):
                nonlocal total
                o = int(m.group(2), 16)
                if o in field:
                    total += 1
                    return m.group(1) + field[o]
                return m.group(0)
            # a field's address worked out from the tank (bp+6) itself
            fn_t = re.sub(r'(rAX = BPW\(0x%x\);\n\trAX = \(uint16_t\)alu_add\(rAX, )(0x[0-9a-f]+)(?=,)' % arg, addr, fn_t)
            u = u[:m.start()] + fn_t + u[m.end():]
        if u != t0:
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
    old = known()
    vs = names()
    write(vs)
    if '--apply' in sys.argv[1:]:
        apply(vs, old)
