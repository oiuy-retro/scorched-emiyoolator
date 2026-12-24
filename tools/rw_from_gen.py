#!/usr/bin/env python3
# tools/rw_from_gen.py SEG OFF NAME: write a first draft of a rewrite (src/rw_*.c)
# from the translated function f_SEG_OFF in build/gen/seg_SEG.c: the same
# instructions, with the helpers of src/rewrite_impl.h (CALLF, CALL_OWN, LOOP,
# STACK_CHECK, BAIL_RW, the game's variables by name), x87.h for the floating
# point, and the original's jumps kept as labels L_ip. Used for 182b:0005,
# 182b:081b and 33d2:00ff (stage 9); the draft is then read over and checked
# like any rewrite (--rewrite-trace against --no-rewrite).
import re, sys
seg, off, name = sys.argv[1], sys.argv[2], sys.argv[3]
SEGV = int(seg, 16)
import os
src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'build', 'gen', 'seg_%s.c' % seg)).read()
m = re.search(r'\nvoid f_%s_%s[a-z_0-9]*\(void\)\n\{\n(.*?)\n\}\n' % (seg, off), src, re.S)
lines = m.group(1).split('\n')
# drop resume switch
i = 0
if lines[0].strip().startswith('switch (cpu.ip)'):
    while not lines[i].strip().startswith('goto L_%s' % off):
        i += 1
    i += 1
lines = lines[i:]
# the rewrite's own hook in the translated code
if lines[0].strip().startswith('if (unlikely(rw_on) && rw_run('):
    lines = lines[2:]
# code the translator placed before the entry (a jump target in front of it):
# keep the jump to the entry (stage 32: 0110:231d started at 22ee without it)
if lines and lines[0].strip() not in ('L_%s:;' % off, 'goto L_%s;' % off):
    lines = ['\tgoto L_%s;' % off] + lines
SEGN = {0: 'sES', 1: 'sCS', 2: 'sSS', 3: 'sDS'}
EAB = {0: 'rBX + rSI', 1: 'rBX + rDI', 2: 'rBP + rSI', 3: 'rBP + rDI', 4: 'rSI', 5: 'rDI', 6: 'rBP', 7: 'rBX'}

def addr(segn, ea, disp):
    d = disp if disp < 0x8000 else disp - 0x10000
    if ea == 8:
        if segn == 3: return 'DSA(0x%04x)' % disp
        return 'LIN(%s, 0x%04x)' % (SEGN[segn], disp)
    base = EAB[ea]
    ex = base if d == 0 else ('%s %s 0x%x' % (base, '-' if d < 0 else '+', abs(d)))
    if segn == 2 and ea == 6: return 'SSA(%s)' % ex
    return 'LIN(%s, (uint16_t)(%s))' % (SEGN[segn], ex)

OPS = ['X87_ADD', 'X87_MUL', 'X87_COM', 'X87_COMP', 'X87_SUB', 'X87_SUBR', 'X87_DIV', 'X87_DIVR']
def fpu(esc, modrm, a):
    if modrm >= 0xc0: return 'x87_reg(%d, 0x%02x);' % (esc, modrm)
    reg = (modrm >> 3) & 7
    if esc in (0, 4, 2, 6):
        f = {0: 'x87_op_m32', 4: 'x87_op_m64', 2: 'x87_op_i32', 6: 'x87_op_i16'}[esc]
        return '%s(%s, %s);' % (f, OPS[reg], a)
    t = {(1, 0): 'x87_fld_m32(%s);', (1, 2): 'x87_fst_m32(%s, 0);', (1, 3): 'x87_fst_m32(%s, 1);',
         (1, 5): 'x87_fldcw_m(%s);', (1, 7): 'x87_fstcw_m(%s);',
         (5, 0): 'x87_fld_m64(%s);', (5, 2): 'x87_fst_m64(%s, 0);', (5, 3): 'x87_fst_m64(%s, 1);',
         (5, 7): 'x87_fstsw_m(%s);',
         (3, 0): 'x87_fild_m32(%s);', (3, 2): 'x87_fist_m32(%s, 0);', (3, 3): 'x87_fist_m32(%s, 1);', (3, 5): 'x87_fld_m80(%s);', (3, 7): 'x87_fstp_m80(%s);',
         (7, 0): 'x87_fild_m16(%s);', (7, 2): 'x87_fist_m16(%s, 0);', (7, 3): 'x87_fist_m16(%s, 1);'}
    return t[(esc, reg)] % a

INSN = re.compile(r'Insn I = \{(\d+),\d+,\d+,0x[0-9a-f]+,(\d+),\d+,0x[0-9a-f]+,(\d+),0x([0-9a-f]+),0x[0-9a-f]+,\{(\d+),(\d+),(\d+),(\d+),(\d+),0x([0-9a-f]+)')
out = []
pending_own = False
lastcomment = ''
for n, l in enumerate(lines):
    s = l.strip()
    ind = l[:len(l) - len(l.lstrip())]
    if s.startswith('/*'):
        lastcomment = s
        continue
    mm = INSN.search(l)
    if mm:
        op = int(mm.group(1)); esc = int(mm.group(3)); modrm = int(mm.group(4), 16)
        segn, ea, disp = int(mm.group(8)), int(mm.group(9)), int(mm.group(10), 16)
        if op == 105:
            out.append(ind + fpu(esc, modrm, addr(segn, ea, disp)))
            continue
        if op == 98:  # call far dword (indirect)
            ret = re.search(r'call_any\(ts, to, 0x[0-9a-f]+, (0x[0-9a-f]+)\)', l).group(1)
            if segn == 3 and ea == 8:
                out.append(ind + 'CALLF_PTR(0x%04x, %s);' % (disp, ret))
            else:
                out.append(ind + '{ uint32_t a_ = %s; uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, %s); }' % (addr(segn, ea, disp), ret))
            continue
        if op == 97:  # call word [ea]: a near call through a pointer
            ret = re.search(r'push16\((0x[0-9a-f]+)\); call_any', l).group(1)
            out.append(ind + '{ uint16_t t_ = rd16(%s); CALL_NEAR(t_, %s); }' % (addr(segn, ea, disp), ret))
            continue
        if op == 93:  # jmp word cs:[bx+disp] (jump table)
            out.append(ind + '{ uint16_t t = rd16(%s);' % addr(segn, ea, disp))
            continue
        raise SystemExit('unknown Insn op %d at line %d: %s' % (op, n, s))
    l = l.replace('cpu.icount += ', 'IC(').replace('IC(', 'IC(')
    l = re.sub(r'IC\((\d+);', r'IC(\1);', l)
    l = re.sub(r'CHECK\((0x[0-9a-f]+)\);', r'LOOP(\1);', l)
    l = re.sub(r'JUMP_ANY\((0x[0-9a-f]+), t\);', r'return jump_any(\1, t);', l)
    l = re.sub(r'\bBAIL\((0x[0-9a-f]+)\);', r'BAIL_RW(\1);', l)
    l = l.replace('exec_leave();', 'leave();')
    if s == 'cpu.ip = pop16(); sCS = pop16(); return;':
        out.append(ind + 'return retf();'); continue
    if s == 'return;':
        out.append(ind + 'return 1;'); continue
    if s.startswith('cpu.ip = pop16();') and s.endswith(' return;'):
        out.append(ind + s[:-len('return;')] + 'return 1;'); continue
    mc = re.match(r'push16\(0x%04x\); push16\((0x[0-9a-f]+)\);$' % SEGV, s)
    if mc:
        nx = lines[n + 1].strip()
        md = re.match(r'sCS = (0x[0-9a-f]+); cpu\.ip = (0x[0-9a-f]+); f_\w+\(\); RETURNED\(0x[0-9a-f]+, (0x[0-9a-f]+)\);$', nx)
        assert md and md.group(3) == mc.group(1), (n, s, nx)
        out.append(ind + 'CALLF(%s, %s, %s);' % (md.group(1), md.group(2), mc.group(1)))
        lines[n + 1] = '/* consumed */'
        continue
    mo = re.match(r'push16\((0x[0-9a-f]+)\);$', s)
    if mo and n + 1 < len(lines):
        nx = lines[n + 1].strip()
        md = re.match(r'sCS = 0x%04x; cpu\.ip = (0x[0-9a-f]+); f_\w+\(\); RETURNED\(0x[0-9a-f]+, (0x[0-9a-f]+)\);$' % SEGV, nx)
        def prev_is_push_cs():
            for k in range(len(out) - 1, -1, -1):
                t = out[k].strip()
                if t.startswith('IC('):
                    continue
                return t in ('push16((uint16_t)(sCS));', 'push16(sCS);')
            return False
        if md and re.match(r'/\* [0-9a-f]+: call 0x', lastcomment) and not prev_is_push_cs():
            # a near call: only the return address is pushed
            assert md.group(2) == mo.group(1)
            out.append(ind + 'CALL_NEAR(%s, %s);' % (md.group(1), mo.group(1)))
            lines[n + 1] = '/* consumed */'
            continue
        if md:
            assert md.group(2) == mo.group(1)
            # drop the "push16(sCS)" emitted before
            for k in range(len(out) - 1, -1, -1):
                if out[k].strip() == 'push16((uint16_t)(sCS));' or out[k].strip() == 'push16(sCS);':
                    del out[k]; break
                assert out[k].strip().startswith('IC('), out[k]
            out.append(ind + 'CALL_OWN(%s, %s);' % (md.group(1), mo.group(1)))
            lines[n + 1] = '/* consumed */'
            continue
    # accessors
    l = re.sub(r'LIN\(sSS, \(uint16_t\)\(rBP \+ 0x([0-9a-f]+)\)\)',
               lambda x: 'SSA(rBP %s 0x%x)' % (('-', 0x10000 - int(x.group(1), 16)) if int(x.group(1), 16) >= 0x8000 else ('+', int(x.group(1), 16))), l)
    l = re.sub(r'LIN\(sDS, 0x([0-9a-f]+)\)', r'DSA(0x\1)', l)
    l = re.sub(r'\(uint16_t\)\((r[A-Z][A-Z]|s[A-Z]S)\)', r'\1', l)
    out.append(l)
txt = '\n'.join(x for x in out if x.strip() != '/* consumed */')
# unused labels
used = set(re.findall(r'goto (L_[0-9a-f]+);', txt))
txt = '\n'.join(x for x in txt.split('\n') if not (re.match(r'^L_[0-9a-f]+:;$', x) and x[:-2] not in used))
left = [x for x in txt.split('\n') if re.search(r'RETURNED|call_any|ea_linear|fpu_exec|opnd_read|static const Insn', x)]
if left:
    sys.stderr.write('LEFTOVER:\n' + '\n'.join(left) + '\n')
t = 'int rw_%s(void)\n{\n' % name + txt + '\n}\n'
# names and shorter forms
def bp(m):
    v = m.group(1); n = m.group(2)
    return ('BPW(-0x%s)' if v == '-' else 'BPW(0x%s)') % n
# memory accessors
t = re.sub(r'rds16\(SSA\(rBP ([+-]) 0x([0-9a-f]+)\)\)', lambda m: 'BPW(%s0x%s)' % ('-' if m.group(1) == '-' else '', m.group(2)), t)
t = re.sub(r'wrs16\(SSA\(rBP ([+-]) 0x([0-9a-f]+)\), ', lambda m: 'SET_BPW(%s0x%s, ' % ('-' if m.group(1) == '-' else '', m.group(2)), t)
t = re.sub(r'rd16\(DSA\((0x[0-9a-f]+)\)\)', r'DGW(\1)', t)
t = re.sub(r'wr16\(DSA\((0x[0-9a-f]+)\), ', r'SET_DGW(\1, ', t)
t = re.sub(r'rd16\(LIN\(sES, \(uint16_t\)\(rBX \+ 0x0*([0-9a-f]+)\)\)\)', r'ESW(0x\1)', t)
t = re.sub(r'wr16\(LIN\(sES, \(uint16_t\)\(rBX \+ 0x0*([0-9a-f]+)\)\), ', r'SET_ESW(0x\1, ', t)
# compare with memory
t = re.sub(r'\{ uint32_t A = ([^;]+); \(void\)alu_sub\(rds?16\(A\), ', lambda m: '{ (void)alu_sub(%s, ' % ({'DSA': 'DGW', 'SSA': 'BPW'}.get(m.group(1)[:3], None) and conv_a(m.group(1))), t) if False else t
def a2r(a):
    m = re.match(r'DSA\((0x[0-9a-f]+)\)$', a)
    if m: return 'DGW(%s)' % m.group(1)
    m = re.match(r'SSA\(rBP ([+-]) 0x([0-9a-f]+)\)$', a)
    if m: return 'BPW(%s0x%s)' % ('-' if m.group(1) == '-' else '', m.group(2))
    return None
def cmpfix(m):
    r = a2r(m.group(1))
    if r is None: return m.group(0)
    return '(void)alu_sub(%s, %s);' % (r, m.group(2))
t = re.sub(r'\{ uint32_t A = ([^;]+); \(void\)alu_sub\(rds?16\(A\), ([^;]*)\); \}', cmpfix, t)
def rmw(m):
    a, op, rest = m.group(1), m.group(2), m.group(3)
    r = a2r(a)
    if r is None: return m.group(0)
    s = 'SET_' + r[:3] + '(' + r[4:-1] + ', '
    return '%s%s(%s, %s));' % (s, op, r, rest)
t = re.sub(r'\{ uint32_t A = ([^;]+); uint32_t r = (alu_\w+)\(rds?16\(A\), ([^;]*)\); wrs?16\(A, r\); \}', rmw, t)
# reg = alu
t = re.sub(r'\{ uint32_t r = (alu_\w+\(.*?\)); (r[A-Z][A-Z]) = \(uint16_t\)\(?r\)?; \}', r'\2 = (uint16_t)\1;', t)
# les
t = re.sub(r'\{ uint32_t A = SSA\(rBP \+ 0x([0-9a-f]+)\); uint16_t o_ = rd16\(A\), s_ = rd16\(A \+ 2\); rBX = o_; sES = s_; \}', r'les_bx(0x\1);', t)
t = re.sub(r'\{ uint32_t A = SSA\(rBP - 0x([0-9a-f]+)\); uint16_t o_ = rd16\(A\), s_ = rd16\(A \+ 2\); rBX = o_; sES = s_; \}', r'les_bx(-0x\1);', t)
t = re.sub(r'\{ uint32_t A = DSA\((0x[0-9a-f]+)\); uint16_t o_ = rd16\(A\), s_ = rd16\(A \+ 2\); rBX = o_; sES = s_; \}', r'les_bx_ds(\1);', t)
# casts
for _ in range(2):
    t = re.sub(r'\(uint16_t\)\(((?:DGW|BPW|ESW)\([^()]*\))\)', r'\1', t)
t = re.sub(r'\(uint16_t\)\((r[A-Z][A-Z])\)', r'\1', t)
t = re.sub(r'(\b0x[0-9a-f]+)u\b', r'\1', t)
# one-line ifs
t = re.sub(r'if \((.*?)\) \{\n\t+(goto L_[0-9a-f]+;)\n\t+\}', r'if (\1)\n\t\t\2', t)

# prologue
m = re.search(r'\{\n\tgoto (L_[0-9a-f]+);\n\1:;\n', t)
if m and t.count('goto %s;' % m.group(1)) == 1:
    t = t.replace(m.group(0), '{\n', 1)
t = re.sub(r'push16\(rBP\); rBP = rSP; rSP = \(uint16_t\)\(rSP - (0x[0-9a-f]+)\);', r'enter(\1);', t)
def sc(m):
    n, lab, ip = m.group(1), m.group(2), m.group(3)
    return '\tSTACK_CHECK(%s, %s);\n%s:;\n' % (n, ip, lab)
t2 = re.sub(r'\t\(void\)alu_sub\(DGW\(0x519a\), rSP, 0, 2, 0x3f\);\n\tIC\((\d+)\);\n\tif \(cond\(7\)\)\n\t\tgoto (L_[0-9a-f]+);\n\tIC\(1\);\n\tCALLF\(0x0110, 0xa2ce, (0x[0-9a-f]+)\);\n\2:;\n', sc, t)
t = t2
# the label after the stack check stays only where a jump goes back to it
used2 = set(re.findall(r'goto (L_[0-9a-f]+);', t))
t = '\n'.join(x for x in t.split('\n') if not (re.match(r'^L_[0-9a-f]+:;$', x) and x[:-2] not in used2))
t = t.replace('push16((uint16_t)(0x0));', 'push16(0);')
# a jump straight into another translated function: the same jump, as jump_any
t = re.sub(r'cpu\.ip = (0x[0-9a-f]+); f_([0-9a-f]{4})_[0-9a-f]{4}[a-z_0-9]*\(\); return;', r'return jump_any(0x\2, \1);', t)
t = re.sub(r'\(uint16_t\)\((0x[0-9a-f]+)\)', r'\1', t)

sys.stdout.write(t)
