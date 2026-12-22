/*
 * Rewritten functions of the game's copy of the Borland C++ runtime (0110): the rest of
 * its routines that the recordings reach, after rw_crt.c (files and DOS calls,
 * streams, strings, memory, floating point). See rewrite_impl.h for how they still work on
 * the simulated machine.
 *
 * The functions were drafted from the translated code by
 * tools/rw_from_gen.py (the same instructions, with the game's variables by
 * name and the original's jumps kept as labels named by its addresses) and
 * then read over. The original's names are unknown, so they keep their
 * addresses.
 */
#include "rewrite_impl.h"
#include "hal.h"
#include "x87.h"

/* 0110:0500: a runtime routine (no calls; floating point) */
int rw_crt_0500(void)
{
	push16(rBP);
	rBP = rSP;
	{ uint32_t A = SSA(rBP + 0xd); uint32_t r = alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x7f), 1, 0x3f); wrs8(A, (uint8_t)(r)); }
	x87_fld_m64(SSA(rBP + 0x6));
	rBP = pop16();
	IC(7);
	return retf();
}

/* 0110:1421: a runtime routine (calls 1323; floating point) */
int rw_crt_1421(void)
{
	push16(rBP);
	rBP = rSP;
	x87_fld_m64(SSA(rBP + 0xe));
	rAX = BPW(0x14);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0xf0), 1, 0x0); rAL = (uint8_t)(r); }
	rBX = BPW(0xc);
	{ uint32_t r = alu_logic((uint32_t)(rBL) & (uint32_t)(0xf0), 1, 0x0); rBL = (uint8_t)(r); }
	rBX = (uint16_t)alu_shift(23, rBX, 1, 2, 0x9);
	x87_fld_m64(SSA(rBP + 0x6));
	IC(10);
	if (cond(4))
		goto L_1469;
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_1488;
	{ (void)alu_sub(rAX, 0xffe0, 0, 2, 0x1); }
	IC(2);
	if (cond(3))
		goto L_149e;
	{ (void)alu_sub(rBX, 0xffe0, 0, 2, 0x1); }
	IC(2);
	if (cond(3))
		goto L_1488;
	x87_reg(6, 0xf1);
	fpu_shortcut(0xf2);
	IC(2);
L_1450:;
	{ uint32_t A = SSA(rBP + 0x15); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x80), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_1467;
	x87_reg(1, 0xeb);
	{ uint32_t A = SSA(rBP + 0xd); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x80), 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_1464;
	x87_reg(6, 0xe9);
	IC(2);
	goto L_1467;
L_1464:;
	x87_reg(6, 0xc1);
	IC(1);
L_1467:;
	rBP = pop16();
	IC(2);
	return retf();
L_1469:;
	rCX = (uint16_t)alu_shift(21, rCX, 1, 2, 0x0);
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_14ae;
	IC(1);
	if (cond(2))
		goto L_1476;
	x87_reg(5, 0xd9);
	IC(2);
	LOOP(0x1467);
	goto L_1467;
L_1476:;
	x87_reg(5, 0xd8);
	x87_reg(5, 0xd8);
	x87_reg(1, 0xeb);
	rCX = (uint16_t)alu_shift(24, rCX, 1, 2, 0x3f);
	IC(5);
	if (cond(3)) {
		LOOP(0x1467);
		goto L_1467;
	}
	x87_reg(1, 0xe0);
	IC(2);
	LOOP(0x1467);
	goto L_1467;
L_1488:;
	x87_reg(5, 0xd8);
	x87_reg(5, 0xd8);
	x87_fld_m80(DSA(0xc028));
	{ uint32_t A = SSA(rBP + 0xd); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x80), 1, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_149c;
	x87_reg(1, 0xe0);
	IC(1);
L_149c:;
	IC(1);
	LOOP(0x1467);
	goto L_1467;
L_149e:;
	{ (void)alu_sub(rBX, 0xffe0, 0, 2, 0x1); }
	IC(2);
	if (cond(3))
		goto L_14ae;
	x87_reg(5, 0xd8);
	x87_reg(5, 0xd8);
	x87_reg(1, 0xee);
	IC(4);
	LOOP(0x1450);
	goto L_1450;
L_14ae:;
	x87_reg(5, 0xd8);
	x87_reg(5, 0xd8);
	x87_fld_m64(DSA(0xc032));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x8), 1);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0x0006));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0x000e));
	push16(rAX);
	push16(sDS);
	rAX = 0xc03a;
	push16(rAX);
	rAX = 0x1;
	push16(rAX);
	IC(20);
	CALL_OWN(0x1323, 0x14da);
	rSP = (uint16_t)alu_add(rSP, 0x16, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0110:1577: a runtime routine (no calls) */
int rw_crt_1577(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	(void)alu_sub(DGW(0xc060), 0x20, 0, 2, 0x3f);
	IC(6);
	if (cond(5))
		goto L_1588;
	rAX = 0x1;
	IC(2);
	goto L_15a4;
L_1588:;
	rBX = DGW(0xc060);
	rCL = (uint8_t)(0x2);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rBX = (uint16_t)alu_shift(23, rBX, n, 2, 0x0); }
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xf75c)), rDX);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xf75a)), rAX);
	{ uint32_t A = DSA(0xc060); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(9);
L_15a4:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:164f: a runtime routine (calls crt_1639) */
int rw_crt_164f(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALL_OWN(0x1639, 0x165f);
	rCX = pop16();
	rCX = pop16();
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(6);
	return retf();
}

/* 0110:17fe: a runtime routine (DOS int 21h) */
int rw_crt_17fe(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAH = (uint8_t)(0x25);
	rAL = (uint8_t)(rds8(SSA(rBP + 0x6)));
	push16(sDS);
	{ uint32_t A = SSA(rBP + 0x8); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDX = o_; sDS = s_; }
	IC(9);
	compiled_int(0x21, 0x180e);
	sDS = pop16();
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:1816: a runtime routine (no calls) */
int rw_crt_1816(void)
{
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	IC(2);
	goto L_1830;
L_1830:;
	push16(rBP);
	push16(rSI);
	push16(rDI);
	rBP = rSP;
	rDI = rCX;
	rAX = BPW(0xa);
	rDX = BPW(0xc);
	rBX = BPW(0xe);
	rCX = BPW(0x10);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x8);
	IC(11);
	if (cond(5))
		goto L_184f;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_18b4;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) | (uint32_t)(rBX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_18b4;
L_184f:;
	{ (void)alu_logic((uint32_t)(rDI) & (uint32_t)(0x1), 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_1871;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x10);
	IC(2);
	if (cond(9))
		goto L_1863;
	rDX = (uint16_t)alu_sub(0, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(0xc), 2, 0x0);
	IC(4);
L_1863:;
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x10);
	IC(2);
	if (cond(9))
		goto L_1871;
	rCX = (uint16_t)alu_sub(0, rCX, 0, 2, 0x0);
	rBX = (uint16_t)alu_sub(0, rBX, 0, 2, 0x1);
	rCX = (uint16_t)alu_sub(rCX, 0x0, cpu.cf, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(0x4), 2, 0x0);
	IC(4);
L_1871:;
	rBP = rCX;
	rCX = 0x20;
	push16(rDI);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(5);
L_187b:;
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x1);
	rDX = (uint16_t)alu_shift(21, rDX, 1, 2, 0x1);
	rSI = (uint16_t)alu_shift(21, rSI, 1, 2, 0x1);
	rDI = (uint16_t)alu_shift(21, rDI, 1, 2, 0x0);
	{ (void)alu_sub(rDI, rBP, 0, 2, 0x9); }
	IC(6);
	if (cond(2))
		goto L_1892;
	IC(1);
	if (cond(7))
		goto L_188d;
	{ (void)alu_sub(rSI, rBX, 0, 2, 0x1); }
	IC(2);
	if (cond(2))
		goto L_1892;
L_188d:;
	rSI = (uint16_t)alu_sub(rSI, rBX, 0, 2, 0x1);
	rDI = (uint16_t)alu_sub(rDI, rBP, cpu.cf, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	IC(3);
L_1892:;
	IC(1);
	if (--rCX != 0) {
		LOOP(0x187b);
		goto L_187b;
	}
	rBX = pop16();
	{ (void)alu_logic((uint32_t)(rBX) & (uint32_t)(0x2), 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_18a1;
	rAX = rSI;
	rDX = rDI;
	rBX = (uint16_t)alu_shift(24, rBX, 1, 2, 0x0);
	IC(3);
L_18a1:;
	{ (void)alu_logic((uint32_t)(rBX) & (uint32_t)(0x4), 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_18ae;
	rDX = (uint16_t)alu_sub(0, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x3f);
	IC(3);
L_18ae:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	cpu.ip = pop16(); sCS = pop16(); rSP += 0x8; return 1;
L_18b4:;
	if (unlikely(alu_div(0, rBX, 2))) { IC(0); BAIL_RW(0x18b4); }
	{ (void)alu_logic((uint32_t)(rDI) & (uint32_t)(0x2), 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_18bd;
	{ uint32_t t = rAX; rAX = rDX; rDX = (uint16_t)t; }
	IC(1);
L_18bd:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	IC(2);
	LOOP(0x18ae);
	goto L_18ae;
}

/* 0110:181d: a runtime routine (no calls) */
int rw_crt_181d(void)
{
	rCX = 0x1;
	IC(2);
	goto L_1830;
L_1830:;
	push16(rBP);
	push16(rSI);
	push16(rDI);
	rBP = rSP;
	rDI = rCX;
	rAX = BPW(0xa);
	rDX = BPW(0xc);
	rBX = BPW(0xe);
	rCX = BPW(0x10);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x8);
	IC(11);
	if (cond(5))
		goto L_184f;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_18b4;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) | (uint32_t)(rBX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_18b4;
L_184f:;
	{ (void)alu_logic((uint32_t)(rDI) & (uint32_t)(0x1), 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_1871;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x10);
	IC(2);
	if (cond(9))
		goto L_1863;
	rDX = (uint16_t)alu_sub(0, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(0xc), 2, 0x0);
	IC(4);
L_1863:;
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x10);
	IC(2);
	if (cond(9))
		goto L_1871;
	rCX = (uint16_t)alu_sub(0, rCX, 0, 2, 0x0);
	rBX = (uint16_t)alu_sub(0, rBX, 0, 2, 0x1);
	rCX = (uint16_t)alu_sub(rCX, 0x0, cpu.cf, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(0x4), 2, 0x0);
	IC(4);
L_1871:;
	rBP = rCX;
	rCX = 0x20;
	push16(rDI);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(5);
L_187b:;
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x1);
	rDX = (uint16_t)alu_shift(21, rDX, 1, 2, 0x1);
	rSI = (uint16_t)alu_shift(21, rSI, 1, 2, 0x1);
	rDI = (uint16_t)alu_shift(21, rDI, 1, 2, 0x0);
	{ (void)alu_sub(rDI, rBP, 0, 2, 0x9); }
	IC(6);
	if (cond(2))
		goto L_1892;
	IC(1);
	if (cond(7))
		goto L_188d;
	{ (void)alu_sub(rSI, rBX, 0, 2, 0x1); }
	IC(2);
	if (cond(2))
		goto L_1892;
L_188d:;
	rSI = (uint16_t)alu_sub(rSI, rBX, 0, 2, 0x1);
	rDI = (uint16_t)alu_sub(rDI, rBP, cpu.cf, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	IC(3);
L_1892:;
	IC(1);
	if (--rCX != 0) {
		LOOP(0x187b);
		goto L_187b;
	}
	rBX = pop16();
	{ (void)alu_logic((uint32_t)(rBX) & (uint32_t)(0x2), 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_18a1;
	rAX = rSI;
	rDX = rDI;
	rBX = (uint16_t)alu_shift(24, rBX, 1, 2, 0x0);
	IC(3);
L_18a1:;
	{ (void)alu_logic((uint32_t)(rBX) & (uint32_t)(0x4), 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_18ae;
	rDX = (uint16_t)alu_sub(0, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x3f);
	IC(3);
L_18ae:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	cpu.ip = pop16(); sCS = pop16(); rSP += 0x8; return 1;
L_18b4:;
	if (unlikely(alu_div(0, rBX, 2))) { IC(0); BAIL_RW(0x18b4); }
	{ (void)alu_logic((uint32_t)(rDI) & (uint32_t)(0x2), 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_18bd;
	{ uint32_t t = rAX; rAX = rDX; rDX = (uint16_t)t; }
	IC(1);
L_18bd:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	IC(2);
	LOOP(0x18ae);
	goto L_18ae;
}

/* 0110:182d: a runtime routine (no calls) */
int rw_crt_182d(void)
{
	rCX = 0x3;
	push16(rBP);
	push16(rSI);
	push16(rDI);
	rBP = rSP;
	rDI = rCX;
	rAX = BPW(0xa);
	rDX = BPW(0xc);
	rBX = BPW(0xe);
	rCX = BPW(0x10);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x8);
	IC(12);
	if (cond(5))
		goto L_184f;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_18b4;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) | (uint32_t)(rBX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_18b4;
L_184f:;
	{ (void)alu_logic((uint32_t)(rDI) & (uint32_t)(0x1), 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_1871;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x10);
	IC(2);
	if (cond(9))
		goto L_1863;
	rDX = (uint16_t)alu_sub(0, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) | (uint32_t)(0xc), 2, 0x0);
	IC(4);
L_1863:;
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x10);
	IC(2);
	if (cond(9))
		goto L_1871;
	rCX = (uint16_t)alu_sub(0, rCX, 0, 2, 0x0);
	rBX = (uint16_t)alu_sub(0, rBX, 0, 2, 0x1);
	rCX = (uint16_t)alu_sub(rCX, 0x0, cpu.cf, 2, 0x0);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(0x4), 2, 0x0);
	IC(4);
L_1871:;
	rBP = rCX;
	rCX = 0x20;
	push16(rDI);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x0);
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) ^ (uint32_t)(rSI), 2, 0x0);
	IC(5);
L_187b:;
	rAX = (uint16_t)alu_shift(23, rAX, 1, 2, 0x1);
	rDX = (uint16_t)alu_shift(21, rDX, 1, 2, 0x1);
	rSI = (uint16_t)alu_shift(21, rSI, 1, 2, 0x1);
	rDI = (uint16_t)alu_shift(21, rDI, 1, 2, 0x0);
	{ (void)alu_sub(rDI, rBP, 0, 2, 0x9); }
	IC(6);
	if (cond(2))
		goto L_1892;
	IC(1);
	if (cond(7))
		goto L_188d;
	{ (void)alu_sub(rSI, rBX, 0, 2, 0x1); }
	IC(2);
	if (cond(2))
		goto L_1892;
L_188d:;
	rSI = (uint16_t)alu_sub(rSI, rBX, 0, 2, 0x1);
	rDI = (uint16_t)alu_sub(rDI, rBP, cpu.cf, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	IC(3);
L_1892:;
	IC(1);
	if (--rCX != 0) {
		LOOP(0x187b);
		goto L_187b;
	}
	rBX = pop16();
	{ (void)alu_logic((uint32_t)(rBX) & (uint32_t)(0x2), 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_18a1;
	rAX = rSI;
	rDX = rDI;
	rBX = (uint16_t)alu_shift(24, rBX, 1, 2, 0x0);
	IC(3);
L_18a1:;
	{ (void)alu_logic((uint32_t)(rBX) & (uint32_t)(0x4), 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_18ae;
	rDX = (uint16_t)alu_sub(0, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x3f);
	IC(3);
L_18ae:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	cpu.ip = pop16(); sCS = pop16(); rSP += 0x8; return 1;
L_18b4:;
	if (unlikely(alu_div(0, rBX, 2))) { IC(0); BAIL_RW(0x18b4); }
	{ (void)alu_logic((uint32_t)(rDI) & (uint32_t)(0x2), 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_18bd;
	{ uint32_t t = rAX; rAX = rDX; rDX = (uint16_t)t; }
	IC(1);
L_18bd:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	IC(2);
	LOOP(0x18ae);
	goto L_18ae;
}

/* 0110:1983: a runtime routine (no calls) */
int rw_crt_1983(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDX = BPW(0x4);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x30);
	IC(7);
	if (cond(12))
		goto L_19a6;
	{ (void)alu_sub(rDX, 0x58, 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_1997;
L_1994:;
	rDX = 0x57;
	IC(1);
L_1997:;
	SET_DGW(0xc22e, rDX);
	rBX = rDX;
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rBX + 0xc230))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rDX = rAX;
	IC(6);
	goto L_19b4;
L_19a6:;
	rDX = (uint16_t)alu_sub(0, rDX, 0, 2, 0x0);
	{ (void)alu_sub(rDX, DGW(0xc6b2), 0, 2, 0x3f); }
	IC(3);
	if (cond(15)) {
		LOOP(0x1994);
		goto L_1994;
	}
	SET_DGW(0xc22e, 0xffff);
	IC(1);
L_19b4:;
	SET_DGW(0x007e, rDX);
	rAX = 0xffff;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(6);
	cpu.ip = pop16(); rSP += 0x2; return 1;
}

/* 0110:19d5: a runtime routine (DOS int 21h (ioctl)) */
int rw_crt_19d5(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAX = 0x4400;
	rBX = BPW(0x6);
	IC(7);
	compiled_int(0x21, 0x19e2);
	{ uint32_t t = rAX; rAX = rDX; rDX = (uint16_t)t; }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0x80), 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(6);
	return retf();
}

/* 0110:19ea: a runtime routine (no calls) */
int rw_crt_19ea(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	(void)alu_sub(BPW(0x8), 0x0, 0, 2, 0x3f);
	IC(6);
	if (cond(15))
		goto L_1a0c;
	IC(1);
	if (cond(12))
		goto L_19fd;
	(void)alu_sub(BPW(0x6), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(3))
		goto L_1a0c;
L_19fd:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rDX = (uint16_t)alu_sub(0, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x3f);
	IC(6);
	goto L_1a12;
L_1a0c:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	IC(2);
L_1a12:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:1abc: a runtime routine (calls crt_1983; DOS int 21h) */
int rw_crt_1abc(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc200)); uint32_t r = alu_logic((uint32_t)(rd16(A)) & (uint32_t)(0xfdff), 2, 0x3f); wr16(A, (uint16_t)(r)); }
	rAH = (uint8_t)(0x42);
	rAL = (uint8_t)(rds8(SSA(rBP + 0xc)));
	rBX = BPW(0x6);
	rCX = BPW(0xa);
	rDX = BPW(0x8);
	IC(13);
	compiled_int(0x21, 0x1adc);
	IC(1);
	if (cond(2))
		goto L_1ae0;
	IC(1);
	goto L_1ae5;
L_1ae0:;
	push16(rAX);
	IC(2);
	CALL_NEAR(0x1983, 0x1ae4);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	IC(1);
L_1ae5:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:1c2c: a runtime routine (no calls) */
int rw_crt_1c2c(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x4, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	rDX = DGW(0xc29c);
	rAX = DGW(0xc29a);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_DGW(0xc29c, rDX);
	SET_DGW(0xc29a, rAX);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(20);
	return retf();
}

/* 0110:1e97: a runtime routine (calls crt_1c5a) */
int rw_crt_1e97(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(BPW(0x6));
	IC(8);
	CALL_OWN(0x1c5a, 0x1ea4);
	rCX = pop16();
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:1fce: a runtime routine (calls crt_1983; DOS int 21h) */
int rw_crt_1fce(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc200)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x2), 1, 0x3f); }
	IC(8);
	if (cond(4))
		goto L_1fe5;
	rAX = 0x5;
	push16(rAX);
	IC(3);
	goto L_1ff9;
L_1fe5:;
	push16(sDS);
	rAH = (uint8_t)(0x3f);
	rBX = BPW(0x6);
	rCX = BPW(0xc);
	{ uint32_t A = SSA(rBP + 0x8); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDX = o_; sDS = s_; }
	IC(6);
	compiled_int(0x21, 0x1ff3);
	sDS = pop16();
	IC(2);
	if (cond(2))
		goto L_1ff8;
	IC(1);
	goto L_1ffc;
L_1ff8:;
	push16(rAX);
	IC(1);
L_1ff9:;
	IC(1);
	CALL_NEAR(0x1983, 0x1ffc);
L_1ffc:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:21b2: a runtime routine (no calls) */
int rwo_crt_21b2(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDX = BPW(0x6);
	{ (void)alu_sub(rDX, 0xffff, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_21c4;
	rAX = 0xffff;
	IC(2);
	goto L_21de;
L_21c4:;
	rAL = (uint8_t)(rDL);
	rAH = (uint8_t)(0x0);
	rBX = rAX;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc2eb)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x4), 1, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_21da;
	rAL = (uint8_t)(rDL);
	rAH = (uint8_t)(0x0);
	rAX = (uint16_t)alu_add(rAX, 0x20, 0, 2, 0x3f);
	IC(4);
	goto L_21de;
L_21da:;
	rAL = (uint8_t)(rDL);
	rAH = (uint8_t)(0x0);
	IC(2);
L_21de:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:21e2: a runtime routine (no calls) */
int rwo_crt_21e2(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDX = BPW(0x6);
	{ (void)alu_sub(rDX, 0xffff, 0, 2, 0x3f); }
	IC(7);
	if (cond(5))
		goto L_21f4;
	rAX = 0xffff;
	IC(2);
	goto L_220e;
L_21f4:;
	rAL = (uint8_t)(rDL);
	rAH = (uint8_t)(0x0);
	rBX = rAX;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc2eb)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x8), 1, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_220a;
	rAL = (uint8_t)(rDL);
	rAH = (uint8_t)(0x0);
	rAX = (uint16_t)alu_add(rAX, 0xffe0, 0, 2, 0x3f);
	IC(4);
	goto L_220e;
L_220a:;
	rAL = (uint8_t)(rDL);
	rAH = (uint8_t)(0x0);
	IC(2);
L_220e:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:24bf: a runtime routine (calls crt_2d82, lxmul_near, 1efe, 1822, crt_1e97, 1563; calls through a pointer) */
int rw_crt_24bf(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x1c, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	SET_BPW(-0xc, 0x1);
	SET_BPW(-0xe, 0x0);
	IC(10);
	CALL_OWN(0x2d82, 0x24d6);
	rBX = rAX;
	sES = rDX;
	rDX = ESW(0x2);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	SET_BPW(-0x10, rDX);
	SET_BPW(-0x12, rAX);
	rAX = (uint16_t)((uint16_t)(rBP + 0x0012));
	SET_BPW(-0x2, sSS);
	SET_BPW(-0x4, rAX);
	{ uint32_t A = SSA(rBP + 0x10); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x1), 1, 0x8); }
	IC(11);
	if (cond(4))
		goto L_2512;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), 0x4, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(-0x4);
	rDX = ESW(0xfffe);
	rAX = ESW(0xfffc);
	SET_BPW(-0x8, rDX);
	SET_BPW(-0xa, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x8)), 2, 0x8);
	IC(8);
	if (cond(5))
		goto L_252b;
	IC(1);
	goto L_2526;
L_2512:;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(-0x4);
	rAX = ESW(0xfffe);
	SET_BPW(-0x6, rAX);
	(void)alu_sub(BPW(-0x6), 0x0, 0, 2, 0x8);
	IC(6);
	if (cond(5))
		goto L_252b;
L_2526:;
	SET_BPW(-0xc, 0x0);
	IC(1);
L_252b:;
	{ uint32_t A = SSA(rBP + 0x10); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x10), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_2536;
	SET_BPW(-0xe, 0x4);
	IC(1);
L_2536:;
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_2541;
	IC(1);
	goto L_2608;
L_2541:;
	{ uint32_t A = SSA(rBP + 0x10); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x40), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_25c3;
	{ uint32_t A = SSA(rBP - 0xe); uint32_t r = alu_add(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rBX = BPW(0xa);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x3f);
	rDX = BPW(0xe);
	rAX = BPW(0xc);
	IC(6);
	CALL_NEAR(0x1f14, 0x2559);
	rAX = (uint16_t)alu_add(rAX, BPW(-0xe), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0xa), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x3f);
	push16(rDX);
	push16(rAX);
	IC(9);
	CALL_OWN(0x1efe, 0x256c);
	rCX = pop16();
	rCX = pop16();
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x8);
	IC(6);
	if (cond(5))
		goto L_257c;
	IC(1);
	goto L_2601;
L_257c:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	push16(rAX);
	push16(BPW(0xa));
	rAX = 0x1;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	push16(rAX);
	push16(rDX);
	IC(8);
	CALL_NEAR(0x1822, 0x258c);
	SET_BPW(-0x18, rAX);
	rAX = BPW(0x6);
	SET_BPW(-0x16, rAX);
	IC(4);
	goto L_259d;
L_2597:;
	rAX = BPW(0xa);
	{ uint32_t A = SSA(rBP - 0x18); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_259d:;
	rAX = BPW(-0xe);
	rAX = (uint16_t)alu_add(rAX, BPW(-0x16), 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x18), 0, 2, 0x9); }
	IC(4);
	if (cond(7)) {
		LOOP(0x2597);
		goto L_2597;
	}
	rAX = BPW(-0x18);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x16), 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0xe), 0, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(0x6);
	rAX = BPW(-0x16);
	wr16(LIN(sES, rBX), rAX);
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_add(rds16(A), 0x2, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(9);
	goto L_2608;
L_25c3:;
	rBX = BPW(0xa);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x3f);
	rDX = BPW(0xe);
	rAX = BPW(0xc);
	IC(5);
	CALL_NEAR(0x1f14, 0x25d1);
	rAX = (uint16_t)alu_add(rAX, BPW(-0xe), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x0);
	SET_BPW(-0x1a, rDX);
	SET_BPW(-0x1c, rAX);
	(void)alu_sub(BPW(-0x1a), 0x0, 0, 2, 0x3f);
	IC(6);
	if (cond(2))
		goto L_25ed;
	IC(1);
	if (cond(7))
		goto L_2601;
	(void)alu_sub(BPW(-0x1c), 0xffff, 0, 2, 0x3f);
	IC(2);
	if (cond(6))
		goto L_25ed;
	IC(1);
	goto L_2601;
L_25ed:;
	push16(BPW(-0x1c));
	IC(4);
	CALL_OWN(0x1e97, 0x25f5);
	rCX = pop16();
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x8);
	IC(5);
	if (cond(5))
		goto L_2608;
L_2601:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_273c;
L_2608:;
	{ uint32_t A = SSA(rBP + 0x10); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x10), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_2622;
	les_bx(0x6);
	rDX = BPW(0xe);
	rAX = BPW(0xc);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_add(rds16(A), 0x4, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(6);
L_2622:;
	(void)alu_sub(BPW(-0xc), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_262b;
	IC(1);
	goto L_271b;
L_262b:;
	rAX = BPW(0x10);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0x1a7), 2, 0x0);
	SET_BPW(-0x16, rAX);
	{ uint32_t A = SSA(rBP + 0x10); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(5);
	if (cond(4))
		goto L_263f;
	{ uint32_t A = SSA(rBP - 0x16); uint32_t r = alu_logic((uint32_t)(rds16(A)) & (uint32_t)(0xfeff), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_263f:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x18, rDX);
	SET_BPW(-0x1a, rAX);
	IC(5);
	goto L_26fd;
L_264e:;
	rAX = BPW(-0x16);
	SET_BPW(-0x14, rAX);
	rCX = 0x10;
	rBX = 0x2742;
	IC(4);
L_265a:;
	rAX = (uint16_t)(rd16(LIN(sCS, rBX)));
	{ (void)alu_sub(rAX, BPW(-0x14), 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_2669;
	rBX = (uint16_t)alu_add(rBX, 0x2, 0, 2, 0x3f);
	IC(2);
	if (--rCX != 0) {
		LOOP(0x265a);
		goto L_265a;
	}
	IC(1);
	goto L_26e5;
L_2669:;
	IC(1);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0x20)));
	return jump_any(0x0110, t); }
L_26e5:;
	IC(3);
	CALL_OWN(0x1563, 0x26ea);
	rAX = BPW(0xa);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x1a); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x0);
	rCX = 0xc;
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rDX = (uint16_t)alu_shift(23, rDX, n, 2, 0x0); }
	{ uint32_t A = SSA(rBP - 0x18); uint32_t r = alu_add(rds16(A), rDX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(7);
L_26fd:;
	rAX = BPW(0xe);
	rDX = BPW(0xc);
	{ uint32_t A = SSA(rBP + 0xc); uint32_t r = alu_sub(rds16(A), 0x1, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP + 0xe); uint32_t r = alu_sub(rds16(A), 0x0, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x9);
	IC(6);
	if (cond(6))
		goto L_2712;
	IC(1);
	LOOP(0x264e);
	goto L_264e;
L_2712:;
	IC(1);
	if (cond(5))
		goto L_271b;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x9);
	IC(2);
	if (cond(6))
		goto L_271b;
	IC(1);
	LOOP(0x264e);
	goto L_264e;
L_271b:;
	{ uint32_t A = SSA(rBP + 0x11); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x2), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_2736;
	IC(3);
	CALL_OWN(0x2d82, 0x2726);
	rBX = BPW(-0x10);
	rCX = BPW(-0x12);
	sES = rDX;
	{ uint32_t t = rAX; rAX = rBX; rBX = (uint16_t)t; }
	SET_ESW(0x2, rAX);
	wr16(LIN(sES, rBX), rCX);
	IC(6);
L_2736:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	IC(2);
L_273c:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:27c1: a runtime routine (no calls) */
int rw_crt_27c1(void)
{
	wrs8(LIN(sSS, rDI), (uint8_t)(rAL));
	rDI = (uint16_t)alu_inc(rDI, 2, 0x0);
	{ uint32_t A = SSA(rBP - 0x14); uint32_t r = alu_dec(rds8(A), 1, 0x3e); wrs8(A, (uint8_t)(r)); }
	IC(4);
	if (cond(5))
		goto L_27fd;
	push16(rBX);
	push16(rCX);
	push16(rDX);
	push16(sES);
	rAX = (uint16_t)((uint16_t)(rBP + 0xff6a));
	rDI = (uint16_t)alu_sub(rDI, rAX, 0, 2, 0x3f);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xff6a));
	push16(rAX);
	push16(rDI);
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(13);
	{ uint16_t t_ = rd16(SSA(rBP + 0xe)); CALL_NEAR(t_, 0x27e4); }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_27ed;
	SET_BPW(-0x16, 0x1);
	IC(1);
L_27ed:;
	SET_BPW(-0x14, 0x50);
	{ uint32_t A = SSA(rBP - 0x12); uint32_t r = alu_add(rds16(A), rDI, 0, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	rDI = (uint16_t)((uint16_t)(rBP + 0xff6a));
	sES = pop16();
	rDX = pop16();
	rCX = pop16();
	rBX = pop16();
	IC(7);
L_27fd:;
	IC(1);
	cpu.ip = pop16(); return 1;
}

/* 0110:2d25: a runtime routine (no calls) */
int rw_crt_2d25(void)
{
	sES = rAX;
	rDX = rBX;
	rCX = rBP;
	rBX = ESW(0x4);
	rBX = (uint16_t)alu_add(rBX, rCX, 0, 2, 0x0);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x0006)), rDX);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x0008)), rAX);
	rAX = rSP;
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x000a)), rAX);
	rAX = 0x5048;
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x000e)), rAX);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x0010)), rSI);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x0002)), 0x8373);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x0004)), 0x110);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x000c)), 0x0);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x0012)), 0x0);
	rAX = (uint16_t)(rds16(LIN(sSS, 0x0010)));
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x001a)), rAX);
	rAX = (uint16_t)(rds16(LIN(sSS, 0x0012)));
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x001c)), rAX);
	rAX = (uint16_t)(rds16(LIN(sSS, 0x0014)));
	wrs16(LIN(sSS, rBX), rAX);
	wrs16(LIN(sSS, 0x0014), rBX);
	IC(25);
	return retf();
}

/* 0110:2d82: a runtime routine (no calls) */
int rw_crt_2d82(void)
{
	rDX = sSS;
	rAX = 0x10;
	IC(3);
	return retf();
}

/* 0110:2d88: a runtime routine (no calls) */
int rw_crt_2d88(void)
{
	rDX = sSS;
	rAX = 0x14;
	IC(3);
	return retf();
}

/* 0110:2d8e: a runtime routine (calls crt_2d82, crt_2d88) */
int rw_crt_2d8e(void)
{
	sES = rAX;
	rDX = rBX;
	rCX = rBP;
	rBX = ESW(0x4);
	rBX = (uint16_t)alu_add(rBX, rCX, 0, 2, 0x0);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x0006)), rDX);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x0008)), rAX);
	rAX = rSP;
	rAX = (uint16_t)alu_add(rAX, 0x4, 0, 2, 0x3f);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x000a)), rAX);
	rAX = 0x5048;
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x000e)), rAX);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x0010)), rSI);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x0002)), 0x8373);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x0004)), 0x110);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x000c)), 0x0);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x0012)), 0x0);
	push16(rBX);
	IC(20);
	CALL_OWN(0x2d82, 0x2dd3);
	rBX = pop16();
	{ uint32_t t = rAX; rAX = rBX; rBX = (uint16_t)t; }
	sES = rDX;
	rCX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = ESW(0x2);
	rBX = rAX;
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x001a)), rCX);
	wrs16(LIN(sSS, (uint16_t)(rBX + 0x001c)), rDX);
	push16(rBX);
	IC(11);
	CALL_OWN(0x2d88, 0x2ded);
	rBX = pop16();
	{ uint32_t t = rAX; rAX = rBX; rBX = (uint16_t)t; }
	sES = rDX;
	rCX = (uint16_t)(rd16(LIN(sES, rBX)));
	wr16(LIN(sES, rBX), rAX);
	rBX = rAX;
	wrs16(LIN(sSS, rBX), rCX);
	IC(8);
	return retf();
}

/* 0110:2dfd: a runtime routine (calls crt_2d88) */
int rw_crt_2dfd(void)
{
	push16(rBP);
	rBP = rSP;
	IC(4);
	CALL_OWN(0x2d88, 0x2e04);
	rBX = BPW(0x6);
	{ uint32_t t = rAX; rAX = rBX; rBX = (uint16_t)t; }
	sES = rDX;
	wr16(LIN(sES, rBX), rAX);
	rBP = pop16();
	IC(6);
	cpu.ip = pop16(); sCS = pop16(); rSP += 0x2; return 1;
}

/* 0110:3236: a runtime routine (calls 3102, 3165) */
int rw_crt_3236(void)
{
	if (unlikely(hal_on) && hal_run(HAL_free))
		return 1;
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	wr16(LIN(sCS, 0x30fc), sDS);
	rDX = BPW(0x8);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x3f);
	IC(8);
	if (cond(4))
		goto L_3256;
	{ (void)alu_sub(rDX, rd16(LIN(sCS, 0x30f8)), 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_3253;
	IC(1);
	CALL_NEAR(0x3102, 0x3251);
	IC(1);
	goto L_3256;
L_3253:;
	IC(1);
	CALL_NEAR(0x3165, 0x3256);
L_3256:;
	sDS = (uint16_t)(rd16(LIN(sCS, 0x30fc)));
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:3757: a runtime routine (calls crt_1983; DOS int 21h) */
int rw_crt_3757(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(sDS);
	{ uint32_t A = SSA(rBP + 0xa); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDX = o_; sDS = s_; }
	rAH = (uint8_t)(0x44);
	rAL = (uint8_t)(rds8(SSA(rBP + 0x8)));
	rBX = BPW(0x6);
	rCX = BPW(0xe);
	IC(11);
	compiled_int(0x21, 0x376d);
	sDS = pop16();
	IC(2);
	if (cond(2))
		goto L_377c;
	(void)alu_sub(BPW(0x8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_377a;
	rAX = rDX;
	IC(2);
	goto L_3780;
L_377a:;
	IC(1);
	goto L_3780;
L_377c:;
	push16(rAX);
	IC(2);
	CALL_NEAR(0x1983, 0x3780);
L_3780:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:3fd3: a runtime routine (calls crt_1983; DOS int 21h) */
int rw_crt_3fd3(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(sDS);
	rCX = BPW(0xc);
	rAH = (uint8_t)(0x43);
	rAL = (uint8_t)(rds8(SSA(rBP + 0xa)));
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDX = o_; sDS = s_; }
	IC(10);
	compiled_int(0x21, 0x3fe6);
	sDS = pop16();
	IC(2);
	if (cond(2))
		goto L_3fec;
	{ uint32_t t = rAX; rAX = rCX; rCX = (uint16_t)t; }
	IC(2);
	goto L_3ff0;
L_3fec:;
	push16(rAX);
	IC(2);
	CALL_NEAR(0x1983, 0x3ff0);
L_3ff0:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:3ff4: a runtime routine (calls crt_1983, crt_4020) */
int rw_crt_3ff4(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDX = BPW(0x6);
	{ (void)alu_sub(rDX, DGW(0xc1fe), 0, 2, 0x3f); }
	IC(7);
	if (cond(2))
		goto L_400b;
	rAX = 0x6;
	push16(rAX);
	IC(3);
	CALL_NEAR(0x1983, 0x4009);
	IC(1);
	goto L_401c;
L_400b:;
	rBX = rDX;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xc200)), 0x0);
	push16(rDX);
	IC(7);
	CALL_OWN(0x4020, 0x401b);
	rCX = pop16();
	IC(1);
L_401c:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:4020: a runtime routine (calls crt_1983; DOS int 21h) */
int rw_crt_4020(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAH = (uint8_t)(0x3e);
	rBX = BPW(0x6);
	IC(7);
	compiled_int(0x21, 0x402c);
	IC(1);
	if (cond(2))
		goto L_403a;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xc200)), 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	goto L_403e;
L_403a:;
	push16(rAX);
	IC(2);
	CALL_NEAR(0x1983, 0x403e);
L_403e:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:40d0: a runtime routine (calls crt_4190, crt_3236, crt_3ff4, 1ae9, 2212) */
int rw_crt_40d0(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x2, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	SET_BPW(-0x2, 0xffff);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(9);
	if (cond(5))
		goto L_40e8;
	IC(1);
	goto L_4187;
L_40e8:;
	les_bx(0x6);
	rAX = ESW(0x12);
	{ (void)alu_sub(rAX, BPW(0x6), 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_40f7;
	IC(1);
	goto L_4187;
L_40f7:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0006)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_412f;
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_4116;
	push16(BPW(0x8));
	push16(rBX);
	IC(5);
	CALL_OWN(0x4190, 0x4110);
	rCX = pop16();
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(5))
		goto L_4187;
L_4116:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x4), 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_412f;
	push16(ESW(0xa));
	push16(ESW(0x8));
	IC(5);
	CALL_OWN(0x3236, 0x412d);
	rCX = pop16();
	rCX = pop16();
	IC(2);
L_412f:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(3);
	if (cond(12))
		goto L_4148;
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(6);
	CALL_OWN(0x3ff4, 0x4144);
	rCX = pop16();
	SET_BPW(-0x2, rAX);
	IC(2);
L_4148:;
	les_bx(0x6);
	SET_ESW(0x2, 0x0);
	SET_ESW(0x6, 0x0);
	wr16(LIN(sES, rBX), 0x0);
	wr8(LIN(sES, (uint16_t)(rBX + 0x0004)), (uint8_t)(0xff));
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0010)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_4187;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	push16(rAX);
	push16(rAX);
	push16(ESW(0x10));
	IC(7);
	CALL_NEAR(0x1ae9, 0x4175);
	push16(rDX);
	push16(rAX);
	IC(5);
	CALL_OWN(0x2212, 0x417c);
	rCX = pop16();
	rCX = pop16();
	les_bx(0x6);
	SET_ESW(0x10, 0x0);
	IC(4);
L_4187:;
	rAX = BPW(-0x2);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(6);
	return retf();
}

/* 0110:4190: a runtime routine (calls 4363, 5e2e) */
int rw_crt_4190(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x2, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(8);
	if (cond(5))
		goto L_41a8;
	IC(3);
	CALL_OWN(0x4363, 0x41a5);
	IC(1);
	goto L_4259;
L_41a8:;
	les_bx(0x6);
	rAX = ESW(0x12);
	{ (void)alu_sub(rAX, BPW(0x6), 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_41b7;
	IC(1);
	goto L_4254;
L_41b7:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_420e;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x8), 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_41df;
	rDX = ESW(0xe);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	{ (void)alu_sub(rDX, BPW(0x8), 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_41d9;
	IC(1);
	goto L_4259;
L_41d9:;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000c)); (void)alu_sub(rd16(A), rAX, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_4259;
L_41df:;
	les_bx(0x6);
	wr16(LIN(sES, rBX), 0x0);
	rDX = ESW(0xe);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	{ (void)alu_sub(rDX, BPW(0x8), 0, 2, 0x8); }
	IC(7);
	if (cond(5))
		goto L_4259;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000c)); (void)alu_sub(rd16(A), rAX, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_4259;
	rDX = ESW(0xa);
	rAX = ESW(0x8);
	SET_ESW(0xe, rDX);
	SET_ESW(0xc, rAX);
	IC(5);
	goto L_4259;
L_420e:;
	les_bx(0x6);
	rAX = ESW(0x6);
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x2, rAX);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_sub(rd16(A), rAX, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	push16(rAX);
	rDX = ESW(0xa);
	rAX = ESW(0x8);
	SET_ESW(0xe, rDX);
	SET_ESW(0xc, rAX);
	push16(rDX);
	push16(rAX);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(19);
	CALL_OWN(0x5e2e, 0x423d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_4259;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0003)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x2), 1, 0x8); }
	IC(3);
	if (cond(5))
		goto L_4259;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x10), 2, 0x3f); wr16(A, (uint16_t)(r)); }
	IC(1);
L_4254:;
	rAX = 0xffff;
	IC(2);
	goto L_425b;
L_4259:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_425b:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:4261: a runtime routine (calls crt_4b4a) */
int rw_crt_4261(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x4, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(11);
	goto L_4282;
L_4279:;
	les_bx(-0x4);
	wr8(LIN(sES, rBX), (uint8_t)(rCL));
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_4282:;
	{ (void)alu_sub(rCX, 0xa, 0, 2, 0x9); }
	IC(2);
	if (cond(4))
		goto L_42bd;
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_dec(rds16(A), 2, 0x38); wrs16(A, (uint16_t)(r)); }
	IC(2);
	if (cond(14))
		goto L_42bd;
	les_bx(0xc);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_dec(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	IC(3);
	if (cond(12))
		goto L_42a9;
	rDX = ESW(0xe);
	rSI = ESW(0xc);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000c)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	sES = rDX;
	rAL = (uint8_t)(rd8(LIN(sES, rSI)));
	rAH = (uint8_t)(0x0);
	IC(7);
	goto L_42b6;
L_42a9:;
	push16(BPW(0xe));
	push16(BPW(0xc));
	IC(5);
	CALL_OWN(0x4b4a, 0x42b4);
	rCX = pop16();
	rCX = pop16();
	IC(2);
L_42b6:;
	rCX = rAX;
	{ (void)alu_sub(rAX, 0xffff, 0, 2, 0x8); }
	IC(3);
	if (cond(5)) {
		LOOP(0x4279);
		goto L_4279;
	}
L_42bd:;
	{ (void)alu_sub(rCX, 0xffff, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_42d8;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	{ (void)alu_sub(rDX, BPW(0x8), 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_42d8;
	{ (void)alu_sub(rAX, BPW(0x6), 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_42d8;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_42f5;
L_42d8:;
	les_bx(-0x4);
	wr8(LIN(sES, rBX), (uint8_t)(0x0));
	les_bx(0xc);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x10), 1, 0x3f); }
	IC(5);
	if (cond(4))
		goto L_42ef;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_42f5;
L_42ef:;
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	IC(2);
L_42f5:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:42fb: a runtime routine (calls crt_1983; DOS int 21h) */
int rw_crt_42fb(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(sDS);
	rAH = (uint8_t)(0x2f);
	IC(7);
	compiled_int(0x21, 0x4305);
	push16(sES);
	push16(rBX);
	rAH = (uint8_t)(0x1a);
	{ uint32_t A = SSA(rBP + 0xa); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDX = o_; sDS = s_; }
	IC(5);
	compiled_int(0x21, 0x430e);
	rAH = (uint8_t)(0x4e);
	rCX = BPW(0xe);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDX = o_; sDS = s_; }
	IC(4);
	compiled_int(0x21, 0x4318);
	push16(flags_get());
	rCX = pop16();
	{ uint32_t t = rAX; rAX = rBX; rBX = (uint16_t)t; }
	rAH = (uint8_t)(0x1a);
	rDX = pop16();
	sDS = pop16();
	IC(7);
	compiled_int(0x21, 0x4321);
	push16(rCX);
	flags_set(pop16());
	sDS = pop16();
	IC(4);
	if (cond(2))
		goto L_432a;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_432e;
L_432a:;
	push16(rBX);
	IC(2);
	CALL_NEAR(0x1983, 0x432e);
L_432e:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:4332: a runtime routine (calls crt_1983; DOS int 21h) */
int rw_crt_4332(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(sDS);
	rAH = (uint8_t)(0x2f);
	IC(7);
	compiled_int(0x21, 0x433c);
	push16(sES);
	push16(rBX);
	rAH = (uint8_t)(0x1a);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDX = o_; sDS = s_; }
	IC(5);
	compiled_int(0x21, 0x4345);
	rAH = (uint8_t)(0x4f);
	IC(2);
	compiled_int(0x21, 0x4349);
	push16(flags_get());
	rCX = pop16();
	{ uint32_t t = rAX; rAX = rBX; rBX = (uint16_t)t; }
	rAH = (uint8_t)(0x1a);
	rDX = pop16();
	sDS = pop16();
	IC(7);
	compiled_int(0x21, 0x4352);
	push16(rCX);
	flags_set(pop16());
	sDS = pop16();
	IC(4);
	if (cond(2))
		goto L_435b;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_435f;
L_435b:;
	push16(rBX);
	IC(2);
	CALL_NEAR(0x1983, 0x435f);
L_435f:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:43af: a runtime routine (no calls) */
int rw_crt_43af(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x4, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	SET_BPW(-0x2, 0x0);
	les_bx(0xc);
	{ uint32_t A = SSA(rBP + 0xc); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rCL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAL = (uint8_t)(rCL);
	{ (void)alu_sub(rAL, 0x72, 0, 1, 0x8); }
	IC(12);
	if (cond(5))
		goto L_43d5;
	rDX = 0x1;
	SET_BPW(-0x4, 0x1);
	IC(3);
	goto L_43f8;
L_43d5:;
	{ (void)alu_sub(rCL, 0x77, 0, 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_43df;
	rDX = 0x302;
	IC(2);
	goto L_43e7;
L_43df:;
	{ (void)alu_sub(rCL, 0x61, 0, 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_43f3;
	rDX = 0x902;
	IC(1);
L_43e7:;
	SET_BPW(-0x2, 0x80);
	SET_BPW(-0x4, 0x2);
	IC(3);
	goto L_43f8;
L_43f3:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_447b;
L_43f8:;
	les_bx(0xc);
	rCL = (uint8_t)(rd8(LIN(sES, rBX)));
	{ uint32_t A = SSA(rBP + 0xc); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ (void)alu_sub(rCL, 0x2b, 0, 1, 0x8); }
	IC(5);
	if (cond(4))
		goto L_4419;
	les_bx(0xc);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x2b, 0, 1, 0x8); }
	IC(3);
	if (cond(5))
		goto L_4434;
	{ (void)alu_sub(rCL, 0x74, 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_4419;
	{ (void)alu_sub(rCL, 0x62, 0, 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_4434;
L_4419:;
	{ (void)alu_sub(rCL, 0x2b, 0, 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_4424;
	les_bx(0xc);
	rCL = (uint8_t)(rd8(LIN(sES, rBX)));
	IC(2);
L_4424:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) & (uint32_t)(0xfffc), 2, 0x0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(0x4), 2, 0x0);
	SET_BPW(-0x2, 0x180);
	SET_BPW(-0x4, 0x3);
	IC(4);
L_4434:;
	{ (void)alu_sub(rCL, 0x74, 0, 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_443f;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(0x4000), 2, 0x3f);
	IC(2);
	goto L_445d;
L_443f:;
	{ (void)alu_sub(rCL, 0x62, 0, 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_444a;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(0x8000), 2, 0x0);
	IC(2);
	goto L_4459;
L_444a:;
	rAX = DGW(0xc228);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0xc000), 2, 0x0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rAX), 2, 0x0);
	rAX = rDX;
	{ (void)alu_logic((uint32_t)(rAH) & (uint32_t)(0x80), 1, 0x3f); }
	IC(6);
	if (cond(4))
		goto L_445d;
L_4459:;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_logic((uint32_t)(rds16(A)) | (uint32_t)(0x40), 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_445d:;
	SET_DGW(0xc068, 0x110);
	SET_DGW(0xc066, 0x5fef);
	les_bx(0x8);
	wr16(LIN(sES, rBX), rDX);
	les_bx(0x4);
	rAX = BPW(-0x2);
	wr16(LIN(sES, rBX), rAX);
	rAX = BPW(-0x4);
	IC(8);
L_447b:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	cpu.ip = pop16(); rSP += 0xc; return 1;
}

/* 0110:4483: a runtime routine (calls crt_43af, crt_4e1f, crt_19d5, crt_55ee, crt_40d0) */
int rw_crt_4483(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x4, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(14);
	CALL_NEAR(0x43af, 0x449e);
	les_bx(0xe);
	SET_ESW(0x2, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_44d3;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(2);
	if (cond(13))
		goto L_44e3;
	push16(BPW(-0x4));
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x4)), 2, 0x3f);
	push16(rAX);
	push16(BPW(0xc));
	push16(BPW(0xa));
	IC(9);
	CALL_OWN(0x4e1f, 0x44c5);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx(0xe);
	wr8(LIN(sES, (uint16_t)(rBX + 0x0004)), (uint8_t)(rAL));
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	IC(5);
	if (cond(13))
		goto L_44e3;
L_44d3:;
	les_bx(0xe);
	wr8(LIN(sES, (uint16_t)(rBX + 0x0004)), (uint8_t)(0xff));
	SET_ESW(0x2, 0x0);
	IC(4);
	goto L_4538;
L_44e3:;
	les_bx(0xe);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(7);
	CALL_OWN(0x19d5, 0x44f1);
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_44ff;
	les_bx(0xe);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x200), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(2);
L_44ff:;
	rAX = 0x200;
	push16(rAX);
	les_bx(0xe);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0003)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x2), 1, 0x8); }
	IC(5);
	if (cond(4))
		goto L_4512;
	rAX = 0x1;
	IC(2);
	goto L_4514;
L_4512:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_4514:;
	push16(rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(9);
	CALL_OWN(0x55ee, 0x4524);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_453e;
	push16(BPW(0x10));
	push16(BPW(0xe));
	IC(5);
	CALL_OWN(0x40d0, 0x4536);
	rCX = pop16();
	rCX = pop16();
	IC(2);
L_4538:;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_454d;
L_453e:;
	les_bx(0xe);
	SET_ESW(0x10, 0x0);
	rDX = BPW(0x10);
	rAX = BPW(0xe);
	IC(4);
L_454d:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	cpu.ip = pop16(); rSP += 0xe; return 1;
}

/* 0110:4555: a runtime routine (no calls) */
int rw_crt_4555(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x4, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	SET_BPW(-0x2, sDS);
	SET_BPW(-0x4, 0xc06e);
	IC(7);
L_4565:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x30); }
	IC(3);
	if (cond(12))
		goto L_4586;
	rAX = BPW(-0x4);
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), 0x14, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	push16(rAX);
	rAX = 0x14;
	alu_mul1(1, DGW(0xc1fe), 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0xc06e, 0, 2, 0x0);
	rDX = pop16();
	{ (void)alu_sub(rDX, rAX, 0, 2, 0x1); }
	IC(9);
	if (cond(2)) {
		LOOP(0x4565);
		goto L_4565;
	}
L_4586:;
	les_bx(-0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0004)); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(3);
	if (cond(12))
		goto L_4596;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_459c;
L_4596:;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	IC(2);
L_459c:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	cpu.ip = pop16(); return 1;
}

/* 0110:45a2: a runtime routine (calls crt_4555, crt_4483) */
int rw_crt_45a2(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x4, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	IC(6);
	CALL_NEAR(0x4555, 0x45ad);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x8);
	IC(4);
	if (cond(5))
		goto L_45bd;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_45d5;
L_45bd:;
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	IC(9);
	CALL_NEAR(0x4483, 0x45d5);
L_45d5:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:4805: a runtime routine (no calls) */
int rw_crt_4805(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x6, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	les_bx(0x4);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(8);
	if (cond(13))
		goto L_4822;
	rCX = ESW(0x6);
	rCX = (uint16_t)alu_add(rCX, rd16(LIN(sES, rBX)), 0, 2, 0x0);
	rCX = (uint16_t)alu_inc(rCX, 2, 0x0);
	rAX = rCX;
	IC(5);
	goto L_482f;
L_4822:;
	les_bx(0x4);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, rDX, 0, 2, 0x0);
	rCX = rAX;
	IC(6);
L_482f:;
	SET_BPW(-0x2, rAX);
	les_bx(0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x40), 1, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_4883;
	les_bx(0x4);
	rDX = ESW(0xe);
	rAX = ESW(0xc);
	SET_BPW(-0x4, rDX);
	SET_BPW(-0x6, rAX);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(7);
	if (cond(13))
		goto L_487c;
	IC(1);
	goto L_4864;
L_4855:;
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(-0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0xa, 0, 1, 0x8); }
	IC(4);
	if (cond(5))
		goto L_4864;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_4864:;
	rAX = rCX;
	rCX = (uint16_t)alu_dec(rCX, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(5)) {
		LOOP(0x4855);
		goto L_4855;
	}
	IC(1);
	goto L_4883;
L_486d:;
	les_bx(-0x6);
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0xa, 0, 1, 0x8); }
	IC(4);
	if (cond(5))
		goto L_487c;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_487c:;
	rAX = rCX;
	rCX = (uint16_t)alu_dec(rCX, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(5)) {
		LOOP(0x486d);
		goto L_486d;
	}
L_4883:;
	rAX = BPW(-0x2);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(6);
	cpu.ip = pop16(); rSP += 0x4; return 1;
}

/* 0110:488e: a runtime routine (calls crt_4190, crt_4805, crt_1abc) */
int rw_crt_488e(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALL_OWN(0x4190, 0x489e);
	rCX = pop16();
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_48a9;
	rAX = 0xffff;
	IC(2);
	goto L_490c;
L_48a9:;
	(void)alu_sub(BPW(0xe), 0x1, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_48c6;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(14))
		goto L_48c6;
	push16(BPW(0x8));
	push16(rBX);
	IC(3);
	CALL_NEAR(0x4805, 0x48bf);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP + 0xc); uint32_t r = alu_sub(rds16(A), rDX, cpu.cf, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_48c6:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) & (uint32_t)(0xfe5f), 2, 0x3f); wr16(A, (uint16_t)(r)); }
	wr16(LIN(sES, rBX), 0x0);
	rDX = ESW(0xa);
	rAX = ESW(0x8);
	SET_ESW(0xe, rDX);
	SET_ESW(0xc, rAX);
	push16(BPW(0xe));
	push16(BPW(0xc));
	push16(BPW(0xa));
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(16);
	CALL_OWN(0x1abc, 0x48f8);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	{ (void)alu_sub(rDX, 0xffff, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_490a;
	{ (void)alu_sub(rAX, 0xffff, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_490a;
	rAX = 0xffff;
	IC(2);
	goto L_490c;
L_490a:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_490c:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:4910: a runtime routine (calls crt_1abc, crt_4805) */
int rw_crt_4910(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	rAX = 0x1;
	push16(rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(17);
	CALL_OWN(0x1abc, 0x492e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	{ (void)alu_sub(rDX, 0xffff, 0, 2, 0x8); }
	IC(5);
	if (cond(5))
		goto L_4944;
	{ (void)alu_sub(rAX, 0xffff, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_4944;
	IC(1);
	goto L_49e5;
L_4944:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(12))
		goto L_4950;
	IC(1);
	goto L_49d5;
L_4950:;
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = rAX;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc201)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x8), 1, 0x3f); }
	IC(6);
	if (cond(4))
		goto L_49c3;
	rAX = 0x2;
	push16(rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	rBX = BPW(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(12);
	CALL_OWN(0x1abc, 0x4976);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	{ (void)alu_sub(rDX, 0xffff, 0, 2, 0x8); }
	IC(5);
	if (cond(5))
		goto L_498b;
	{ (void)alu_sub(rAX, 0xffff, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_498b;
	IC(1);
	goto L_49eb;
L_498b:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(11);
	CALL_OWN(0x1abc, 0x49a2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	{ (void)alu_sub(rDX, 0xffff, 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_49b7;
	{ (void)alu_sub(rAX, 0xffff, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_49b7;
	rDX = 0xffff;
	rAX = 0xffff;
	IC(3);
	goto L_49eb;
L_49b7:;
	rDX = BPW(-0x6);
	rAX = BPW(-0x8);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	IC(4);
L_49c3:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALL_NEAR(0x4805, 0x49cc);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_add(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_add(rds16(A), rDX, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	IC(4);
	goto L_49e5;
L_49d5:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(3);
	CALL_NEAR(0x4805, 0x49de);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	{ uint32_t A = SSA(rBP - 0x4); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x1); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_sub(rds16(A), rDX, cpu.cf, 2, 0x3f); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_49e5:;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	IC(2);
L_49eb:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:4acf: a runtime routine (calls 4a8a, crt_5500) */
int rw_crt_4acf(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	les_bx(0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0003)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x2), 1, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_4ae1;
	IC(1);
	CALL_NEAR(0x4a8a, 0x4ae1);
L_4ae1:;
	les_bx(0x4);
	push16(ESW(0x6));
	rDX = ESW(0xa);
	rAX = ESW(0x8);
	SET_ESW(0xe, rDX);
	SET_ESW(0xc, rAX);
	push16(rDX);
	push16(rAX);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(14);
	CALL_OWN(0x5500, 0x4b05);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	les_bx(0x4);
	wr16(LIN(sES, rBX), rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x38);
	IC(5);
	if (cond(14))
		goto L_4b1b;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) & (uint32_t)(0xffdf), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	goto L_4b44;
L_4b1b:;
	les_bx(0x4);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_4b34;
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0xfe7f), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(0x20), 2, 0x3f);
	SET_ESW(0x2, rAX);
	IC(5);
	goto L_4b41;
L_4b34:;
	les_bx(0x4);
	wr16(LIN(sES, rBX), 0x0);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x10), 2, 0x3f); wr16(A, (uint16_t)(r)); }
	IC(3);
L_4b41:;
	rAX = 0xffff;
	IC(1);
L_4b44:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	cpu.ip = pop16(); rSP += 0x4; return 1;
}

/* 0110:4b4a: a runtime routine (calls crt_4b66) */
int rw_crt_4b4a(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	push16(BPW(0x8));
	push16(rBX);
	IC(10);
	CALL_OWN(0x4b66, 0x4b5d);
	rCX = pop16();
	rCX = pop16();
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(6);
	return retf();
}

/* 0110:4b66: a runtime routine (calls crt_4acf, 4a8a, crt_5500, 4053) */
int rw_crt_4b66(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(7);
	if (cond(5))
		goto L_4b76;
	IC(1);
	goto L_4c38;
L_4b76:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x39); }
	IC(3);
	if (cond(14))
		goto L_4b84;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(2);
	goto L_4bc8;
L_4b84:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x30); }
	IC(3);
	if (cond(12))
		goto L_4b9c;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd16(A)) & (uint32_t)(0x110), 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_4b9c;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x1), 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_4ba7;
L_4b9c:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x10), 2, 0x3f); wr16(A, (uint16_t)(r)); }
	IC(3);
	goto L_4c38;
L_4ba7:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x80), 2, 0x0); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0006)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_4bde;
	push16(BPW(0x8));
	push16(rBX);
	IC(3);
	CALL_NEAR(0x4acf, 0x4bbe);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_4c38;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_dec(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(2);
L_4bc8:;
	les_bx(0x6);
	rDX = ESW(0xe);
	rSI = ESW(0xc);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000c)); uint32_t r = alu_inc(rd16(A), 2, 0x3e); wr16(A, (uint16_t)(r)); }
	sES = rDX;
	rAL = (uint8_t)(rd8(LIN(sES, rSI)));
	IC(7);
	goto L_4c59;
L_4bde:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0003)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x2), 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_4beb;
	IC(1);
	CALL_NEAR(0x4a8a, 0x4beb);
L_4beb:;
	rAX = 0x1;
	push16(rAX);
	push16(sDS);
	rAX = 0xf7fc;
	push16(rAX);
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(12);
	CALL_OWN(0x5500, 0x4c02);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_4c3d;
	les_bx(0x6);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(7);
	CALL_OWN(0x4053, 0x4c17);
	rCX = pop16();
	{ (void)alu_sub(rAX, 0x1, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_4c27;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x10), 2, 0x3f); wr16(A, (uint16_t)(r)); }
	IC(3);
	goto L_4c38;
L_4c27:;
	les_bx(0x6);
	rAX = ESW(0x2);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0xfe7f), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(0x20), 2, 0x3f);
	SET_ESW(0x2, rAX);
	IC(5);
L_4c38:;
	rAX = 0xffff;
	IC(2);
	goto L_4c5b;
L_4c3d:;
	{ uint32_t A = DSA(0xf7fc); (void)alu_sub(rd8(A), 0xd, 0, 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_4c4e;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x40), 1, 0x8); }
	IC(3);
	if (cond(4)) {
		LOOP(0x4bde);
		goto L_4bde;
	}
L_4c4e:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) & (uint32_t)(0xffdf), 2, 0x3f); wr16(A, (uint16_t)(r)); }
	rAL = (uint8_t)(rd8(DSA(0xf7fc)));
	IC(3);
L_4c59:;
	rAH = (uint8_t)(0x0);
	IC(1);
L_4c5b:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:4d2b: a runtime routine (no calls) */
int rwo_crt_4d2b(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	rCX = BPW(0xa);
	rAL = (uint8_t)(rds8(SSA(rBP + 0xc)));
	rAH = (uint8_t)(rAL);
	cpu.df = 0;
	{ (void)alu_logic((uint32_t)(rDI) & (uint32_t)(0x1), 2, 0x3f); }
	IC(11);
	if (cond(4))
		goto L_4d46;
	IC(1);
	if (rCX == 0)
		goto L_4d4d;
	str_stos(1, 0x0);
	rCX = (uint16_t)alu_dec(rCX, 2, 0x0);
	IC(2);
L_4d46:;
	rCX = (uint16_t)alu_shift(24, rCX, 1, 2, 0x3f);
	str_stos(2, 0xf3);
	IC(3);
	if (cond(3))
		goto L_4d4d;
	str_stos(1, 0x0);
	IC(1);
L_4d4d:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:4d51: a runtime routine (calls crt_4d2b) */
int rwo_crt_4d51(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	a_[3] = BPW(0xa);
	a_[2] = BPW(0xc);
	a_[1] = BPW(0x8);
	a_[0] = BPW(0x6);
	IC(10);
	LIB_CALL(4, L_SETMEM, CALL_OWN(0x4d2b, 0x4d66), 0x4d66, lib_setmem(FP(a_[1], a_[0]), a_[2], (uint8_t)a_[3]));
	(void)alu_add((uint16_t)(rSP - 0x8), 0x8, 0, 2, 0x3f);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(7);
	return retf();
}

/* 0110:4e1f: a runtime routine (calls crt_3fd3, crt_1983, 4dea, crt_4020, crt_4fb5, crt_3757 and more) */
int rw_crt_4e1f(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	{ uint32_t A = SSA(rBP + 0xb); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0xc0), 1, 0x8); }
	IC(7);
	if (cond(5))
		goto L_4e36;
	rAX = DGW(0xc228);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0xc000), 2, 0x0);
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_logic((uint32_t)(rds16(A)) | (uint32_t)(rAX), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_4e36:;
	rAX = DGW(0x007e);
	SET_BPW(-0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(9);
	CALL_OWN(0x3fd3, 0x4e4a);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	rAX = BPW(-0x6);
	SET_DGW(0x007e, rAX);
	{ uint32_t A = SSA(rBP + 0xb); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x1), 1, 0x3f); }
	IC(6);
	if (cond(5))
		goto L_4e5f;
	IC(1);
	goto L_4ee7;
L_4e5f:;
	rAX = DGW(0xc22a);
	{ uint32_t A = SSA(rBP + 0xc); uint32_t r = alu_logic((uint32_t)(rds16(A)) & (uint32_t)(rAX), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(0xc);
	{ (void)alu_logic((uint32_t)(rAX) & (uint32_t)(0x180), 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_4e74;
	rAX = 0x1;
	push16(rAX);
	IC(3);
	CALL_NEAR(0x1983, 0x4e74);
L_4e74:;
	(void)alu_sub(BPW(-0x2), 0xffff, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_4eb3;
	(void)alu_sub(DGW(0xc22e), 0x2, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_4e87;
	push16(DGW(0xc22e));
	IC(2);
	goto L_4ebd;
L_4e87:;
	{ uint32_t A = SSA(rBP + 0xc); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_4e91;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(2);
	goto L_4e94;
L_4e91:;
	rAX = 0x1;
	IC(1);
L_4e94:;
	SET_BPW(-0x2, rAX);
	{ uint32_t A = SSA(rBP + 0xa); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0xf0), 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_4ece;
	push16(BPW(0x8));
	push16(BPW(0x6));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	IC(5);
	CALL_NEAR(0x4dea, 0x4ea9);
	SET_BPW(-0x8, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(13))
		goto L_4ec3;
	IC(1);
	goto L_4fac;
L_4eb3:;
	{ uint32_t A = SSA(rBP + 0xb); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x4), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_4ee7;
	rAX = 0x50;
	push16(rAX);
	IC(2);
L_4ebd:;
	IC(1);
	CALL_NEAR(0x1983, 0x4ec0);
	IC(1);
	goto L_4faf;
L_4ec3:;
	push16(BPW(-0x8));
	IC(4);
	CALL_OWN(0x4020, 0x4ecb);
	rCX = pop16();
	IC(2);
	goto L_4ee7;
L_4ece:;
	push16(BPW(0x8));
	push16(BPW(0x6));
	push16(BPW(-0x2));
	IC(4);
	CALL_NEAR(0x4dea, 0x4eda);
	SET_BPW(-0x8, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(12))
		goto L_4ee4;
	IC(1);
	goto L_4f6a;
L_4ee4:;
	IC(1);
	goto L_4fac;
L_4ee7:;
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(6);
	CALL_OWN(0x4fb5, 0x4ef5);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	SET_BPW(-0x8, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x30);
	IC(4);
	if (cond(12))
		goto L_4f6a;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(BPW(-0x8));
	IC(6);
	CALL_OWN(0x3757, 0x4f0a);
	rCX = pop16();
	rCX = pop16();
	SET_BPW(-0x4, rAX);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0x80), 1, 0x8); }
	IC(5);
	if (cond(4))
		goto L_4f39;
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_logic((uint32_t)(rds16(A)) | (uint32_t)(0x2000), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = SSA(rBP + 0xb); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x80), 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_4f45;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0xff), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(0x20), 2, 0x0);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	push16(rDX);
	push16(rAX);
	rAX = 0x1;
	push16(rAX);
	push16(BPW(-0x8));
	IC(11);
	CALL_OWN(0x3757, 0x4f34);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(2);
	goto L_4f45;
L_4f39:;
	{ uint32_t A = SSA(rBP + 0xb); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x2), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_4f45;
	push16(BPW(-0x8));
	IC(2);
	CALL_NEAR(0x4e09, 0x4f45);
L_4f45:;
	{ uint32_t A = SSA(rBP - 0x2); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x1), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_4f6a;
	{ uint32_t A = SSA(rBP + 0xb); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x1), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_4f6a;
	{ uint32_t A = SSA(rBP + 0xa); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0xf0), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_4f6a;
	rAX = 0x1;
	push16(rAX);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(8);
	CALL_OWN(0x3fd3, 0x4f67);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_4f6a:;
	(void)alu_sub(BPW(-0x8), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(12))
		goto L_4fac;
	SET_DGW(0xc06c, 0x110);
	SET_DGW(0xc06a, 0x2cfb);
	{ uint32_t A = SSA(rBP + 0xb); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x3), 1, 0x8); }
	IC(4);
	if (cond(4))
		goto L_4f87;
	rAX = 0x1000;
	IC(2);
	goto L_4f89;
L_4f87:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_4f89:;
	rDX = BPW(0xa);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) & (uint32_t)(0xf8ff), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x0);
	push16(rAX);
	{ uint32_t A = SSA(rBP - 0x2); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x1), 1, 0x8); }
	IC(6);
	if (cond(4))
		goto L_4f9d;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(2);
	goto L_4fa0;
L_4f9d:;
	rAX = 0x100;
	IC(1);
L_4fa0:;
	rDX = pop16();
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rAX), 2, 0x0);
	rBX = BPW(-0x8);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xc200)), rDX);
	IC(5);
L_4fac:;
	rAX = BPW(-0x8);
	IC(1);
L_4faf:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:4fb5: a runtime routine (calls crt_1983; DOS int 21h) */
int rw_crt_4fb5(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x2, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	rAL = (uint8_t)(0x1);
	rCX = BPW(0xa);
	{ (void)alu_logic((uint32_t)(rCX) & (uint32_t)(0x2), 2, 0x8); }
	IC(9);
	if (cond(5))
		goto L_4fd2;
	rAL = (uint8_t)(0x2);
	{ (void)alu_logic((uint32_t)(rCX) & (uint32_t)(0x4), 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_4fd2;
	rAL = (uint8_t)(0x0);
	IC(1);
L_4fd2:;
	push16(sDS);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDX = o_; sDS = s_; }
	rCL = (uint8_t)(0xf0);
	{ uint32_t r = alu_logic((uint32_t)(rCL) & (uint32_t)(rds8(SSA(rBP + 0xa))), 1, 0x0); rCL = (uint8_t)(r); }
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rCL), 1, 0x3f); rAL = (uint8_t)(r); }
	rAH = (uint8_t)(0x3d);
	IC(7);
	compiled_int(0x21, 0x4fe1);
	sDS = pop16();
	IC(2);
	if (cond(2))
		goto L_4ffe;
	SET_BPW(-0x2, rAX);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0xb8ff), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(0x8000), 2, 0x0);
	rBX = BPW(-0x2);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x3f);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xc200)), rAX);
	rAX = BPW(-0x2);
	IC(9);
	goto L_5002;
L_4ffe:;
	push16(rAX);
	IC(2);
	CALL_NEAR(0x1983, 0x5002);
L_5002:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:5500: a runtime routine (calls crt_1983, crt_1fce, 2000, crt_1abc) */
int rw_crt_5500(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x4, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	rAX = BPW(0x6);
	{ (void)alu_sub(rAX, DGW(0xc1fe), 0, 2, 0x3f); }
	IC(8);
	if (cond(2))
		goto L_551b;
	rAX = 0x6;
	push16(rAX);
	IC(3);
	CALL_NEAR(0x1983, 0x5518);
	IC(1);
	goto L_55c9;
L_551b:;
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x1); }
	IC(4);
	if (cond(2))
		goto L_5530;
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc201)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x2), 1, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_5535;
L_5530:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_55c9;
L_5535:;
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x1fce, 0x5546);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	SET_BPW(-0x2, rAX);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x3f); }
	IC(5);
	if (cond(2))
		goto L_555e;
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc201)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x40), 1, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_5563;
L_555e:;
	rAX = BPW(-0x2);
	IC(2);
	goto L_55c9;
L_5563:;
	rCX = BPW(-0x2);
	{ uint32_t A = SSA(rBP + 0x8); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	rDI = rSI;
	rBX = rSI;
	cpu.df = 0;
	IC(5);
L_556e:;
	str_lods(1, 0, 0x0);
	{ (void)alu_sub(rAL, 0x1a, 0, 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_55a4;
	{ (void)alu_sub(rAL, 0xd, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_557d;
	str_stos(1, 0x0);
	IC(2);
	if (--rCX != 0) {
		LOOP(0x556e);
		goto L_556e;
	}
	IC(1);
	goto L_559c;
L_557d:;
	IC(1);
	if (--rCX != 0) {
		LOOP(0x556e);
		goto L_556e;
	}
	push16(sES);
	push16(rBX);
	rAX = 0x1;
	push16(rAX);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffd));
	push16(sSS);
	push16(rAX);
	push16(BPW(0x6));
	IC(11);
	CALL_OWN(0x2000, 0x5592);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rBX = pop16();
	sES = pop16();
	cpu.df = 0;
	rAL = (uint8_t)(rds8(SSA(rBP - 0x3)));
	str_stos(1, 0x0);
	IC(6);
L_559c:;
	{ (void)alu_sub(rDI, rBX, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_55a2;
	IC(1);
	LOOP(0x5535);
	goto L_5535;
L_55a2:;
	IC(1);
	goto L_55c6;
L_55a4:;
	push16(rBX);
	rAX = 0x1;
	push16(rAX);
	rCX = (uint16_t)alu_sub(0, rCX, 0, 2, 0x1);
	rAX = (uint16_t)alu_sub(rAX, rAX, cpu.cf, 2, 0x3f);
	push16(rAX);
	push16(rCX);
	push16(BPW(0x6));
	IC(11);
	CALL_OWN(0x1abc, 0x55b7);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc200)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x200), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rBX = pop16();
	IC(5);
L_55c6:;
	rDI = (uint16_t)alu_sub(rDI, rBX, 0, 2, 0x3f);
	{ uint32_t t = rAX; rAX = rDI; rDI = (uint16_t)t; }
	IC(2);
L_55c9:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:55ee: a runtime routine (calls crt_488e, crt_3236, 3340) */
int rw_crt_55ee(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	les_bx(0x6);
	rAX = ESW(0x12);
	{ (void)alu_sub(rAX, BPW(0x6), 0, 2, 0x3f); }
	IC(8);
	if (cond(4))
		goto L_5602;
	IC(1);
	goto L_56d9;
L_5602:;
	(void)alu_sub(BPW(0xe), 0x2, 0, 2, 0x3f);
	IC(2);
	if (cond(14))
		goto L_560b;
	IC(1);
	goto L_56d9;
L_560b:;
	(void)alu_sub(BPW(0x10), 0x7fff, 0, 2, 0x3f);
	IC(2);
	if (cond(6))
		goto L_5615;
	IC(1);
	goto L_56d9;
L_5615:;
	(void)alu_sub(DGW(0xc8c6), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_562b;
	(void)alu_sub(BPW(0x6), 0xc082, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_562b;
	SET_DGW(0xc8c6, 0x1);
	IC(2);
	goto L_563f;
L_562b:;
	(void)alu_sub(DGW(0xc8c4), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_563f;
	(void)alu_sub(BPW(0x6), 0xc06e, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_563f;
	SET_DGW(0xc8c4, 0x1);
	IC(1);
L_563f:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_565c;
	rAX = 0x1;
	push16(rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	push16(BPW(0x8));
	push16(rBX);
	IC(10);
	CALL_OWN(0x488e, 0x5659);
	rSP = (uint16_t)alu_add(rSP, 0xa, 0, 2, 0x0);
	IC(1);
L_565c:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x4), 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_5675;
	push16(ESW(0xa));
	push16(ESW(0x8));
	IC(5);
	CALL_OWN(0x3236, 0x5673);
	rCX = pop16();
	rCX = pop16();
	IC(2);
L_5675:;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) & (uint32_t)(0xfff3), 2, 0x0); wr16(A, (uint16_t)(r)); }
	SET_ESW(0x6, 0x0);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_add(rAX, 0x5, 0, 2, 0x0);
	SET_ESW(0xa, rDX);
	SET_ESW(0x8, rAX);
	SET_ESW(0xe, rDX);
	SET_ESW(0xc, rAX);
	(void)alu_sub(BPW(0xe), 0x2, 0, 2, 0x8);
	IC(12);
	if (cond(4))
		goto L_5709;
	(void)alu_sub(BPW(0x10), 0x0, 0, 2, 0x9);
	IC(2);
	if (cond(6))
		goto L_5709;
	SET_DGW(0xc064, 0x110);
	SET_DGW(0xc062, 0x6031);
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0xc)), 2, 0x3f);
	IC(5);
	if (cond(5))
		goto L_56de;
	push16(BPW(0x10));
	IC(4);
	CALL_OWN(0x3340, 0x56c4);
	rCX = pop16();
	SET_BPW(0xc, rDX);
	SET_BPW(0xa, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_56d9;
	les_bx(0x6);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x4), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(3);
	goto L_56de;
L_56d9:;
	rAX = 0xffff;
	IC(2);
	goto L_570b;
L_56de:;
	les_bx(0x6);
	rDX = BPW(0xc);
	rAX = BPW(0xa);
	SET_ESW(0xe, rDX);
	SET_ESW(0xc, rAX);
	SET_ESW(0xa, rDX);
	SET_ESW(0x8, rAX);
	rAX = BPW(0x10);
	SET_ESW(0x6, rAX);
	(void)alu_sub(BPW(0xe), 0x1, 0, 2, 0x8);
	IC(11);
	if (cond(5))
		goto L_5709;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x8), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(1);
L_5709:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_570b:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:579f: a runtime routine (no calls) */
int rwo_crt_579f(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	cpu.df = 0;
	push16(sDS);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	rDX = rDI;
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x0); rAL = (uint8_t)(r); }
	rCX = 0xffff;
	str_scas(1, 0xf2);
	push16(sES);
	rSI = (uint16_t)((uint16_t)(rDI + 0xffff));
	{ uint32_t A = SSA(rBP + 0xa); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	rCX = 0xffff;
	str_scas(1, 0xf2);
	{ uint32_t r = ~(uint32_t)(rCX); rCX = (uint16_t)(r); }
	rDI = (uint16_t)alu_sub(rDI, rCX, 0, 2, 0x0);
	push16(sES);
	sDS = pop16();
	sES = pop16();
	{ uint32_t t = rDI; rDI = rSI; rSI = (uint16_t)t; }
	{ (void)alu_logic((uint32_t)(rSI) & (uint32_t)(0x1), 2, 0x8); }
	IC(24);
	if (cond(4))
		goto L_57cf;
	str_movs(1, 3, 0x0);
	rCX = (uint16_t)alu_dec(rCX, 2, 0x0);
	IC(2);
L_57cf:;
	rCX = (uint16_t)alu_shift(24, rCX, 1, 2, 0x3f);
	str_movs(2, 3, 0xf3);
	IC(3);
	if (cond(3))
		goto L_57d6;
	str_movs(1, 3, 0x0);
	IC(1);
L_57d6:;
	{ uint32_t t = rAX; rAX = rDX; rDX = (uint16_t)t; }
	rDX = sES;
	sDS = pop16();
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(7);
	return retf();
}

/* 0110:57de: a runtime routine (no calls) */
int rwo_crt_57de(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	cpu.df = 0;
	push16(sDS);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sDS = s_; }
	rBL = (uint8_t)(rds8(SSA(rBP + 0xa)));
	{ (void)alu_logic((uint32_t)(rSI) & (uint32_t)(0x1), 2, 0x8); }
	IC(10);
	if (cond(4))
		goto L_57fa;
	str_lods(1, 3, 0x0);
	{ (void)alu_sub(rAL, rBL, 0, 1, 0x9); }
	IC(3);
	if (cond(4))
		goto L_5812;
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(rAL), 1, 0x8); rAL = (uint8_t)(r); }
	IC(2);
	if (cond(4))
		goto L_580b;
L_57fa:;
	str_lods(2, 3, 0x0);
	{ (void)alu_sub(rAL, rBL, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_5813;
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(rAL), 1, 0x8); rAL = (uint8_t)(r); }
	IC(2);
	if (cond(4))
		goto L_580b;
	{ (void)alu_sub(rAH, rBL, 0, 1, 0x9); }
	IC(2);
	if (cond(4))
		goto L_5812;
	{ uint32_t r = alu_logic((uint32_t)(rAH) & (uint32_t)(rAH), 1, 0x8); rAH = (uint8_t)(r); }
	IC(2);
	if (cond(5)) {
		LOOP(0x57fa);
		goto L_57fa;
	}
L_580b:;
	sDS = pop16();
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	goto L_5819;
L_5812:;
	rSI = (uint16_t)alu_inc(rSI, 2, 0x3e);
	IC(1);
L_5813:;
	rAX = (uint16_t)((uint16_t)(rSI + 0xfffe));
	rDX = sDS;
	sDS = pop16();
	IC(3);
L_5819:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:581d: a runtime routine (no calls) */
int rwo_crt_581d(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDX = sDS;
	cpu.df = 0;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	rBX = rAX;
	{ uint32_t A = SSA(rBP + 0xa); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	rSI = rDI;
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x0); rAL = (uint8_t)(r); }
	rCX = 0xffff;
	str_scas(1, 0xf2);
	{ uint32_t r = ~(uint32_t)(rCX); rCX = (uint16_t)(r); }
	rDI = rSI;
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sDS = s_; }
	str_cmps(1, 3, 0xf3);
	rAL = (uint8_t)(rd8(LIN(sDS, (uint16_t)(rSI + 0xffff))));
	rBL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rDI + 0xffff))));
	rAX = (uint16_t)alu_sub(rAX, rBX, 0, 2, 0x3f);
	sDS = rDX;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(25);
	return retf();
}

/* 0110:58c1: a runtime routine (no calls) */
int rwo_crt_58c1(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDX = sDS;
	cpu.df = 0;
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sDS = s_; }
	{ uint32_t A = SSA(rBP + 0xa); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	rBX = rAX;
	rCX = 0x617a;
	IC(11);
L_58d6:;
	str_lods(1, 3, 0x0);
	rBL = (uint8_t)(rd8(LIN(sES, rDI)));
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x8); rAL = (uint8_t)(r); }
	IC(4);
	if (cond(4))
		goto L_58fa;
	str_scas(1, 0x0);
	IC(2);
	if (cond(4)) {
		LOOP(0x58d6);
		goto L_58d6;
	}
	{ (void)alu_sub(rAL, rCH, 0, 1, 0x1); }
	IC(2);
	if (cond(2))
		goto L_58eb;
	{ (void)alu_sub(rAL, rCL, 0, 1, 0x9); }
	IC(2);
	if (cond(7))
		goto L_58eb;
	{ uint32_t r = alu_sub(rAL, 0x20, 0, 1, 0x0); rAL = (uint8_t)(r); }
	IC(1);
L_58eb:;
	{ (void)alu_sub(rBL, rCH, 0, 1, 0x1); }
	IC(2);
	if (cond(2))
		goto L_58f6;
	{ (void)alu_sub(rBL, rCL, 0, 1, 0x9); }
	IC(2);
	if (cond(7))
		goto L_58f6;
	{ uint32_t r = alu_sub(rBL, 0x20, 0, 1, 0x0); rBL = (uint8_t)(r); }
	IC(1);
L_58f6:;
	{ (void)alu_sub(rAL, rBL, 0, 1, 0x8); }
	IC(2);
	if (cond(4)) {
		LOOP(0x58d6);
		goto L_58d6;
	}
L_58fa:;
	rAX = (uint16_t)alu_sub(rAX, rBX, 0, 2, 0x3f);
	sDS = rDX;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(6);
	return retf();
}

/* 0110:98fb: a runtime routine (calls crt_990d) */
int rw_crt_98fb(void)
{
	push16(rSI);
	push16(rDI);
	rAH = (uint8_t)(0x12);
	rBL = (uint8_t)(0x10);
	IC(5);
	CALL_NEAR(0x990d, 0x9904);
	rAL = (uint8_t)(rBL);
	{ uint32_t r = alu_add(rAL, 0xf0, 0, 1, 0x3f); rAL = (uint8_t)(r); }
	rAH = (uint8_t)(0x0);
	rDI = pop16();
	rSI = pop16();
	IC(6);
	cpu.ip = pop16(); return 1;
}

/* 0110:990d: a runtime routine (calls crt_98fb; int 10h) */
int rw_crt_990d(void)
{
	push16(rSI);
	push16(rDI);
	push16(rBP);
	push16(sDS);
	push16(rCX);
	rCX = 0x40;
	sDS = rCX;
	rCX = pop16();
	{ (void)alu_sub(rAH, 0x0, 0, 1, 0x8); }
	IC(10);
	if (cond(4))
		goto L_9926;
	{ (void)alu_sub(rAH, 0xf, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_997b;
L_9922:;
	IC(1);
	compiled_int(0x10, 0x9924);
	IC(1);
	goto L_9997;
L_9926:;
	{ (void)alu_sub(rAL, 0x2, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_992e;
	{ (void)alu_sub(rAL, 0x3, 0, 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_9947;
L_992e:;
	push16(rAX);
	rAX = 0x1a00;
	IC(3);
	compiled_int(0x10, 0x9934);
	{ (void)alu_sub(rAL, 0x1a, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_993d;
	{ uint32_t A = DSA(0x0087); uint32_t r = alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0xfe), 1, 0x3f); wr8(A, (uint8_t)(r)); }
	IC(1);
L_993d:;
	rAH = (uint8_t)(0x1);
	rCX = 0x607;
	IC(3);
	compiled_int(0x10, 0x9944);
	rAX = pop16();
	IC(2);
	LOOP(0x9922);
	goto L_9922;
L_9947:;
	{ (void)alu_sub(rAL, 0x40, 0, 1, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0x9922);
		goto L_9922;
	}
	rBL = (uint8_t)(0x10);
	rAH = (uint8_t)(0x12);
	IC(3);
	compiled_int(0x10, 0x9951);
	{ (void)alu_sub(rBL, 0x10, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_9997;
	rAX = 0x1112;
	{ uint32_t r = alu_logic((uint32_t)(rBL) ^ (uint32_t)(rBL), 1, 0x3f); rBL = (uint8_t)(r); }
	IC(3);
	compiled_int(0x10, 0x995d);
	rAX = 0x1200;
	rBL = (uint8_t)(0x20);
	IC(3);
	compiled_int(0x10, 0x9964);
	rAX = 0x1a00;
	IC(2);
	compiled_int(0x10, 0x9969);
	{ (void)alu_sub(rAL, 0x1a, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_9997;
	{ uint32_t A = DSA(0x0087); uint32_t r = alu_logic((uint32_t)(rd8(A)) | (uint32_t)(0x1), 1, 0x3f); wr8(A, (uint8_t)(r)); }
	rAH = (uint8_t)(0x1);
	rCX = 0x600;
	IC(4);
	compiled_int(0x10, 0x9979);
	IC(1);
	goto L_9997;
L_997b:;
	IC(1);
	compiled_int(0x10, 0x997d);
	{ (void)alu_sub(rAL, 0x2, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_9985;
	{ (void)alu_sub(rAL, 0x3, 0, 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_9997;
L_9985:;
	push16(rAX);
	IC(2);
	CALL_NEAR(0x98fb, 0x9989);
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	rAX = pop16();
	IC(3);
	if (cond(4))
		goto L_9997;
	{ uint32_t A = DSA(0x0084); (void)alu_sub(rd8(A), 0x18, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_9997;
	rAL = (uint8_t)(0x40);
	IC(1);
L_9997:;
	sDS = pop16();
	rBP = pop16();
	rDI = pop16();
	rSI = pop16();
	IC(5);
	cpu.ip = pop16(); return 1;
}

/* 0110:9924: a runtime routine (no calls) */
int rw_crt_9924(void)
{
	IC(1);
	goto L_9997;
L_9997:;
	sDS = pop16();
	rBP = pop16();
	rDI = pop16();
	rSI = pop16();
	IC(5);
	cpu.ip = pop16(); return 1;
}

/* 0110:997d: a runtime routine (calls crt_98fb) */
int rw_crt_997d(void)
{
	{ (void)alu_sub(rAL, 0x2, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_9985;
	{ (void)alu_sub(rAL, 0x3, 0, 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_9997;
L_9985:;
	push16(rAX);
	IC(2);
	CALL_NEAR(0x98fb, 0x9989);
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	rAX = pop16();
	IC(3);
	if (cond(4))
		goto L_9997;
	{ uint32_t A = DSA(0x0084); (void)alu_sub(rd8(A), 0x18, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_9997;
	rAL = (uint8_t)(0x40);
	IC(1);
L_9997:;
	sDS = pop16();
	rBP = pop16();
	rDI = pop16();
	rSI = pop16();
	IC(5);
	cpu.ip = pop16(); return 1;
}

/* 0110:9aa2: a runtime routine (no calls) */
int rw_crt_9aa2(void)
{
	push16(rSI);
	push16(rDI);
	rDI = pop16();
	rSI = pop16();
	IC(5);
	cpu.ip = pop16(); return 1;
}

/* 0110:9aa7: a runtime routine (calls crt_9aa2) */
int rw_crt_9aa7(void)
{
	push16(rSI);
	push16(rDI);
	push16(flags_get());
	cpu.ifl = 0;
	rAL = (uint8_t)(0x0);
	IC(5);
	port_out(0x43, rAL, 1);
	IC(2);
	CALL_NEAR(0x9aa2, 0x9ab2);
	rAL = (uint8_t)port_in(0x40, 1);
	rBL = (uint8_t)(rAL);
	IC(3);
	CALL_NEAR(0x9aa2, 0x9ab9);
	rAL = (uint8_t)port_in(0x40, 1);
	rBH = (uint8_t)(rAL);
	{ uint32_t r = ~(uint32_t)(rBX); rBX = (uint16_t)(r); }
	flags_set(pop16());
	rAX = rBX;
	rDI = pop16();
	rSI = pop16();
	IC(8);
	cpu.ip = pop16(); return 1;
}

/* 0110:a173: a runtime routine (no calls) */
int rw_crt_a173(void)
{
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_a17e;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x0);
	str_stos(1, 0x0);
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x8); rAL = (uint8_t)(r); }
	IC(4);
	if (cond(5))
		goto L_a17e;
	rBX = (uint16_t)alu_inc(rBX, 2, 0x0);
	IC(1);
L_a17e:;
	{ uint32_t t = rAL; rAL = (uint8_t)(rAH); rAH = (uint8_t)t; }
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x3e); rAL = (uint8_t)(r); }
	cpu.cf = 1;
	IC(4);
	if (rCX == 0)
		goto L_a19a;
	str_lods(1, 3, 0x0);
	rCX = (uint16_t)alu_dec(rCX, 2, 0x0);
	{ uint32_t r = alu_sub(rAL, 0x22, 0, 1, 0x3f); rAL = (uint8_t)(r); }
	IC(4);
	if (cond(4))
		goto L_a19a;
	{ uint32_t r = alu_add(rAL, 0x22, 0, 1, 0x0); rAL = (uint8_t)(r); }
	{ (void)alu_sub(rAL, 0x5c, 0, 1, 0x8); }
	IC(3);
	if (cond(5))
		goto L_a198;
	{ uint32_t A = LIN(sDS, rSI); (void)alu_sub(rd8(A), 0x22, 0, 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_a198;
	str_lods(1, 3, 0x0);
	rCX = (uint16_t)alu_dec(rCX, 2, 0x0);
	IC(2);
L_a198:;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) | (uint32_t)(rSI), 2, 0x3f);
	IC(1);
L_a19a:;
	IC(1);
	cpu.ip = pop16(); return 1;
}

/* 0110:a2b1: a runtime routine (no calls) */
int rw_crt_a2b1(void)
{
	push16(rSI);
	push16(rDI);
	IC(2);
	rAL = (uint8_t)port_in(0x61, 1);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0xfc), 1, 0x3f); rAL = (uint8_t)(r); }
	IC(2);
	port_out(0x61, rAL, 1);
	rDI = pop16();
	rSI = pop16();
	IC(4);
	return retf();
}
