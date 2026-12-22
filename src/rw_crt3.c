/*
 * Rewritten functions of the game's copy of the Borland C++ runtime (0110): the last of its
 * routines that the recordings reach, after rw_crt.c and rw_crt2.c, mostly the start-up
 * code that runs once. See rewrite_impl.h for how they still work on the simulated
 * machine.
 *
 * The functions were drafted from the translated code by
 * tools/rw_from_gen.py (the same instructions, with the game's variables by
 * name and the original's jumps kept as labels named by its addresses) and
 * then read over. The original's names are unknown, so they keep their
 * addresses. Hooks of the native routines and the bigger pieces (hal.c) stay
 * where the translated code has them.
 */
#include "rewrite_impl.h"
#include "hal.h"
#include "x87.h"

/* 0110:0178: a runtime routine (DOS int 21h (get vector, set vector)) */
int rw_crt_0178(void)
{
	push16(sDS);
	rAX = 0x3500;
	IC(3);
	compiled_int(0x21, 0x017e);
	SET_DGW(0x005a, rBX);
	SET_DGW(0x005c, sES);
	rAX = 0x3504;
	IC(4);
	compiled_int(0x21, 0x018b);
	SET_DGW(0x005e, rBX);
	SET_DGW(0x0060, sES);
	rAX = 0x3505;
	IC(4);
	compiled_int(0x21, 0x0198);
	SET_DGW(0x0062, rBX);
	SET_DGW(0x0064, sES);
	rAX = 0x3506;
	IC(4);
	compiled_int(0x21, 0x01a5);
	SET_DGW(0x0066, rBX);
	SET_DGW(0x0068, sES);
	rAX = 0x2500;
	rDX = sCS;
	sDS = rDX;
	rDX = 0x163;
	IC(7);
	compiled_int(0x21, 0x01b9);
	sDS = pop16();
	IC(2);
	cpu.ip = pop16(); return 1;
}

/* 0110:01e8: a runtime routine (no calls) */
int rw_crt_01e8(void)
{
L_01e8:;
	rAX = 0x100;
	rDX = rDI;
	rBX = rSI;
	IC(3);
L_01ef:;
	{ (void)alu_sub(rBX, rDI, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_020c;
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0xff, 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_0207;
	rCL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0001))));
	{ uint32_t r = alu_logic((uint32_t)(rCH) ^ (uint32_t)(rCH), 1, 0x0); rCH = (uint8_t)(r); }
	{ (void)alu_sub(rCX, rAX, 0, 2, 0x1); }
	IC(4);
	if (cond(3))
		goto L_0207;
	rAX = rCX;
	rDX = rBX;
	IC(2);
L_0207:;
	rBX = (uint16_t)alu_add(rBX, 0x6, 0, 2, 0x0);
	IC(2);
	LOOP(0x01ef);
	goto L_01ef;
L_020c:;
	{ (void)alu_sub(rDX, rDI, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_022b;
	rBX = rDX;
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	wr8(LIN(sES, rBX), (uint8_t)(0xff));
	push16(sES);
	IC(5);
	if (cond(4))
		goto L_0224;
	IC(1);
	{ uint32_t a_ = LIN(sES, (uint16_t)(rBX + 0x2)); uint16_t to_ = rd16(a_), ts_ = rd16(a_ + 2); CALLF(ts_, to_, 0x0221); }
	sES = pop16();
	IC(2);
	LOOP(0x01e8);
	goto L_01e8;
L_0224:;
	IC(1);
	{ uint16_t t_ = ESW(0x2); CALL_NEAR(t_, 0x0228); }
	sES = pop16();
	IC(2);
	LOOP(0x01e8);
	goto L_01e8;
L_022b:;
	IC(1);
	cpu.ip = pop16(); return 1;
}

/* 0110:02ed: a runtime routine (int 11h; DOS int 21h (get vector, set vector); floating point) */
int rw_crt_02ed(void)
{
	push16(sDS);
	push16(rSI);
	push16(rDI);
	rAX = 0x65;
	wrs16(LIN(sSS, 0x002f), rAX);
	rAX = (uint16_t)alu_add(rAX, 0xc0, 0, 2, 0x0);
	wrs16(LIN(sSS, 0x0031), rAX);
	rAX = DGW(0xbe20);
	wrs16(LIN(sSS, 0x0027), rAX);
	push16(sDS);
	push16(sCS);
	sDS = pop16();
	rAX = sDS;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rds16(LIN(sSS, 0x0027))), 2, 0x3f);
	sDS = rAX;
	rAX = 0x3534;
	rCX = 0xb;
	rDI = 0x271;
	IC(18);
L_031a:;
	IC(1);
	compiled_int(0x21, 0x031c);
	wr16(LIN(sDS, rDI), rBX);
	wr16(LIN(sDS, (uint16_t)(rDI + 0x0002)), sES);
	rDI = (uint16_t)alu_add(rDI, 0x4, 0, 2, 0x1);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	IC(5);
	if (--rCX != 0) {
		LOOP(0x031a);
		goto L_031a;
	}
	rAX = 0x3575;
	IC(2);
	compiled_int(0x21, 0x032c);
	wr16(LIN(sDS, rDI), rBX);
	wr16(LIN(sDS, (uint16_t)(rDI + 0x0002)), sES);
	rDI = (uint16_t)alu_add(rDI, 0x4, 0, 2, 0x3f);
	rAX = 0x3502;
	IC(5);
	compiled_int(0x21, 0x0339);
	wr16(LIN(sDS, rDI), rBX);
	wr16(LIN(sDS, (uint16_t)(rDI + 0x0002)), sES);
	sDS = pop16();
	rAX = 0x5048;
	sDS = rAX;
	rBX = 0xffff;
	sES = DGW(0x007a);
	sES = (uint16_t)(rd16(LIN(sES, 0x002c)));
	rDI = (uint16_t)alu_sub(rDI, rDI, 0, 2, 0x0);
	rCX = 0x7fff;
	rAL = (uint8_t)(0x0);
	cpu.df = 0;
	IC(12);
L_0358:;
	str_scas(1, 0xf2);
	IC(2);
	if (rCX == 0)
		goto L_037b;
	{ (void)alu_sub(rAL, rd8(LIN(sES, rDI)), 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_037b;
	{ uint32_t A = LIN(sES, rDI); (void)alu_sub(rd16(A), 0x3738, 0, 2, 0x8); }
	IC(2);
	if (cond(5)) {
		LOOP(0x0358);
		goto L_0358;
	}
	rDX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rDI + 0x0002))));
	{ (void)alu_sub(rDL, 0x3d, 0, 1, 0x8); }
	IC(3);
	if (cond(5)) {
		LOOP(0x0358);
		goto L_0358;
	}
	rBX = (uint16_t)alu_inc(rBX, 2, 0x0);
	{ uint32_t r = alu_logic((uint32_t)(rDH) & (uint32_t)(0xdf), 1, 0x0); rDH = (uint8_t)(r); }
	{ (void)alu_sub(rDH, 0x59, 0, 1, 0x8); }
	IC(4);
	if (cond(5))
		goto L_037b;
	rBX = (uint16_t)alu_inc(rBX, 2, 0x0);
	IC(1);
L_037b:;
	rDI = pop16();
	rSI = pop16();
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) | (uint32_t)(rBX), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_03e5;
	push16(rSP);
	rCX = pop16();
	{ (void)alu_sub(rCX, rSP, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_03ab;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) | (uint32_t)(rBX), 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_0391;
	IC(1);
	compiled_int(0x11, 0x038d);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(0x2), 1, 0x8); rAL = (uint8_t)(r); }
	IC(2);
	if (cond(4))
		goto L_03e3;
L_0391:;
	x87_reg(3, 0xe3);
	x87_fld_m32(LIN(sCS, 0x02a9));
	x87_reg(1, 0xe0);
	x87_op_m32(X87_COMP, LIN(sCS, 0x02a9));
	x87_reg(7, 0xe0);
	exec_sahf();
	rAL = (uint8_t)(0x2);
	IC(9);
	if (cond(4))
		goto L_03e3;
	{ uint32_t r = alu_inc(rAL, 1, 0x0); rAL = (uint8_t)(r); }
	IC(2);
	goto L_03e3;
L_03ab:;
	x87_reg(3, 0xe3);
	SET_DGW(0xbe30, 0x0);
	x87_fstcw_m(DSA(0xbe30));
	rCX = 0x14;
	IC(4);
L_03ba:;
	IC(1);
	if (--rCX != 0) {
		LOOP(0x03ba);
		goto L_03ba;
	}
	rCX = DGW(0xbe30);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) & (uint32_t)(0xf3f), 2, 0x0);
	{ (void)alu_sub(rCX, 0x33f, 0, 2, 0x8); }
	IC(4);
	if (cond(5))
		goto L_03e3;
	SET_DGW(0xbe30, 0xffff);
	x87_fstsw_m(DSA(0xbe30));
	rCX = 0x14;
	IC(3);
L_03d7:;
	IC(1);
	if (--rCX != 0) {
		LOOP(0x03d7);
		goto L_03d7;
	}
	{ uint32_t A = DSA(0xbe30); (void)alu_logic((uint32_t)(rd16(A)) & (uint32_t)(0xb8bf), 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_03e3;
	{ uint32_t r = alu_inc(rAL, 1, 0x0); rAL = (uint8_t)(r); }
	IC(1);
L_03e3:;
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	{ uint32_t t = rAX; rAX = rBX; rBX = (uint16_t)t; }
	IC(2);
L_03e5:;
	SET_DGW(0xbe30, rBX);
	wrs8(LIN(sSS, 0x0026), (uint8_t)(rBL));
	sDS = pop16();
	push16(sDS);
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	rBX = 0x5048;
	sDS = rBX;
	(void)alu_sub(DGW(0xbe30), 0x0, 0, 2, 0x3f);
	SET_BPW(-0x8, 0x4e0);
	SET_BPW(-0x6, 0x4cb0);
	SET_BPW(-0x4, 0x5a3);
	SET_BPW(-0x2, 0x4cb0);
	IC(15);
	if (cond(5))
		goto L_042a;
	SET_BPW(-0x8, 0x2147);
	SET_BPW(-0x6, 0x4d0c);
	SET_BPW(-0x4, 0x26d5);
	SET_BPW(-0x2, 0x4d0c);
	IC(4);
L_042a:;
	rAX = 0x2534;
	rCX = 0xa;
	{ uint32_t A = SSA(rBP - 0x8); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDX = o_; sDS = s_; }
	IC(3);
L_0433:;
	IC(1);
	compiled_int(0x21, 0x0435);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	IC(2);
	if (--rCX != 0) {
		LOOP(0x0433);
		goto L_0433;
	}
	rAX = 0x253e;
	{ uint32_t A = SSA(rBP - 0x4); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDX = o_; sDS = s_; }
	IC(3);
	compiled_int(0x21, 0x0440);
	rAX = 0x2502;
	push16(sCS);
	sDS = pop16();
	rDX = 0x2bc;
	IC(5);
	compiled_int(0x21, 0x044a);
	sDS = rBX;
	(void)alu_sub(DGW(0xbe30), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0467;
	rAX = DGW(0x007c);
	{ uint32_t t = rAL; rAL = (uint8_t)(rAH); rAH = (uint8_t)t; }
	{ (void)alu_sub(rAX, 0x1403, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_0467;
	rAX = 0x2575;
	push16(sCS);
	sDS = pop16();
	rDX = 0x2ad;
	IC(5);
	compiled_int(0x21, 0x0467);
L_0467:;
	sDS = rBX;
	x87_reg(3, 0xe3);
	wrs16(LIN(sSS, 0x0041), 0x0);
	wrs16(LIN(sSS, 0x0043), 0x0);
	rAX = DGW(0xbe1e);
	SET_BPW(-0x8, rAX);
	(void)alu_sub(DGW(0xbe30), 0x3, 0, 2, 0x30);
	IC(8);
	if (cond(12))
		goto L_048b;
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_logic((uint32_t)(rds16(A)) | (uint32_t)(0x2), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_048b:;
	push16(rSI);
	x87_fldcw_m(SSA(rBP - 0x8));
	rSI = pop16();
	rAX = BPW(-0x8);
	{ uint32_t A = LIN(sSS, 0x0022); uint32_t r = alu_logic((uint32_t)(rds16(A)) & (uint32_t)(rAX), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rSP = rBP;
	rBP = pop16();
	sDS = pop16();
	IC(11);
	cpu.ip = pop16(); return 1;
}

/* 0110:04e9: a runtime routine (calls crt_0bdb) */
int rw_crt_04e9(void)
{
	push16(rBP);
	rBP = rSP;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(10);
	CALL_OWN(0x0bdb, 0x04fb);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rBP = pop16();
	IC(3);
	return retf();
}

/* 0110:050f: a runtime routine (no calls; floating point) */
int rw_crt_050f(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0xc, 0, 2, 0x0);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x0);
	rAX = 0x43fe;
	rBX = 0x3bcd;
	(void)alu_sub(BPW(0x16), 0x0, 0, 2, 0x8);
	IC(8);
	if (cond(5))
		goto L_0529;
	rAX = 0x407e;
	rBX = 0x3f6a;
	IC(2);
L_0529:;
	rDX = BPW(0x14);
	rDX = (uint16_t)alu_shift(23, rDX, 1, 2, 0x1);
	rCX = (uint16_t)alu_shift(21, rCX, 1, 2, 0x0);
	rDX = (uint16_t)alu_shift(24, rDX, 1, 2, 0x0);
	{ (void)alu_sub(rDX, 0x7fff, 0, 2, 0x8); }
	IC(6);
	if (cond(4))
		goto L_05a7;
	{ (void)alu_sub(rDX, rAX, 0, 2, 0x38); }
	IC(2);
	if (cond(4))
		goto L_0544;
	IC(1);
	if (cond(14))
		goto L_057d;
	x87_fld_m64(SSA(rBP + 0x4));
	IC(2);
	goto L_0594;
L_0544:;
	x87_fstcw_m(SSA(rBP - 0x2));
	rAX = 0xc00;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(-0x2)), 2, 0x0);
	SET_BPW(-0x4, rAX);
	x87_fldcw_m(SSA(rBP - 0x4));
	x87_fld_m80(SSA(rBP + 0xc));
	(void)alu_sub(BPW(0x16), 0x0, 0, 2, 0x3f);
	IC(9);
	if (cond(5))
		goto L_056b;
	x87_fst_m32(SSA(rBP + 0x4), 1);
	x87_fld_m32(SSA(rBP + 0x4));
	IC(3);
	goto L_0573;
L_056b:;
	x87_fst_m64(SSA(rBP + 0x4), 1);
	x87_fld_m64(SSA(rBP + 0x4));
	IC(2);
L_0573:;
	x87_fldcw_m(SSA(rBP - 0x2));
	rSP = rBP;
	rBP = pop16();
	IC(4);
	cpu.ip = pop16(); rSP += 0x14; return 1;
L_057d:;
	rAX = rDX;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x12)), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x10)), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0xe)), 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0xc)), 2, 0x8);
	IC(6);
	if (cond(4))
		goto L_05a7;
	{ (void)alu_sub(rDX, rBX, 0, 2, 0x30); }
	IC(2);
	if (cond(13))
		goto L_05a7;
	x87_reg(1, 0xee);
	IC(1);
L_0594:;
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_059b;
	x87_reg(1, 0xe0);
	IC(1);
L_059b:;
	SET_DGW(0x007e, 0x22);
	rSP = rBP;
	rBP = pop16();
	IC(4);
	cpu.ip = pop16(); rSP += 0x14; return 1;
L_05a7:;
	(void)alu_sub(BPW(0x16), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(4))
		goto L_05bb;
	x87_fld_m80(SSA(rBP + 0xc));
	x87_fst_m64(SSA(rBP - 0xc), 1);
	x87_fld_m64(SSA(rBP - 0xc));
	IC(4);
	goto L_05c7;
L_05bb:;
	x87_fld_m80(SSA(rBP + 0xc));
	x87_fst_m32(SSA(rBP - 0xc), 1);
	x87_fld_m32(SSA(rBP - 0xc));
	IC(3);
L_05c7:;
	rSP = rBP;
	rBP = pop16();
	IC(3);
	cpu.ip = pop16(); rSP += 0x14; return 1;
}

/* 0110:05cd: a runtime routine (no calls) */
int rw_crt_05cd(void)
{
	push16(rBP);
	rBP = rSP;
	rAL = (uint8_t)(0x5f);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(rDL), 1, 0x0); rAL = (uint8_t)(r); }
	{ (void)alu_sub(rAL, 0x47, 0, 1, 0x8); }
	IC(6);
	if (cond(5))
		goto L_05e6;
L_05d8:;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0xffff)); (void)alu_sub(rd8(A), 0x30, 0, 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_05e6;
	rBX = (uint16_t)alu_dec(rBX, 2, 0x0);
	{ (void)alu_sub(rBX, rCX, 0, 2, 0x3f); }
	IC(3);
	if (cond(7)) {
		LOOP(0x05d8);
		goto L_05d8;
	}
	IC(1);
	goto L_05ed;
L_05e6:;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0xffff)); (void)alu_sub(rd8(A), rAH, 0, 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_05ed;
	rBX = (uint16_t)alu_dec(rBX, 2, 0x3e);
	IC(1);
L_05ed:;
	rBP = pop16();
	IC(2);
	cpu.ip = pop16(); return 1;
}

/* 0110:05ef: a runtime routine (calls crt_0c0f, crt_05cd) */
int rw_crt_05ef(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x32, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	les_bx_ds(0xc3ec);
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	wrs8(SSA(rBP - 0x5), (uint8_t)(rAL));
	push16(sES);
	rAX = BPW(0xe);
	{ (void)alu_sub(rAX, 0x28, 0, 2, 0x9); }
	IC(12);
	if (cond(6))
		goto L_0610;
	rAX = 0x28;
	SET_BPW(0xe, rAX);
	IC(2);
L_0610:;
	SET_BPW(-0x4, rAX);
	rDL = (uint8_t)(rds8(SSA(rBP + 0x8)));
	{ uint32_t r = alu_logic((uint32_t)(rDL) & (uint32_t)(0xdf), 1, 0x0); rDL = (uint8_t)(r); }
	{ (void)alu_sub(rDL, 0x46, 0, 1, 0x8); }
	IC(5);
	if (cond(5))
		goto L_0629;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x38);
	IC(2);
	if (cond(14))
		goto L_0632;
	rAX = (uint16_t)alu_sub(rAX, rAX, 0, 2, 0x0);
	SET_BPW(0xe, rAX);
	IC(3);
	goto L_0632;
L_0629:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(15))
		goto L_0632;
	rAX = 0x1;
	IC(2);
	goto L_063b;
L_0632:;
	{ (void)alu_sub(rDL, 0x45, 0, 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_063b;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ uint32_t A = SSA(rBP + 0xe); uint32_t r = alu_inc(rds16(A), 2, 0x3e); wrs16(A, (uint16_t)(r)); }
	IC(2);
L_063b:;
	push16(BPW(0x12));
	push16(BPW(0x10));
	push16(rAX);
	push16(sSS);
	rBX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rBX);
	push16(sSS);
	rSI = (uint16_t)((uint16_t)(rBP + 0xffce));
	push16(rSI);
	rAX = BPW(0x4);
	push16(rAX);
	IC(12);
	CALL_NEAR(0x0c0f, 0x0653);
	{ uint32_t t = rAX; rAX = rBX; rBX = (uint16_t)t; }
	{ uint32_t A = SSA(rBP + 0xa); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	cpu.df = 0;
	{ (void)alu_sub(rBX, 0x7fff, 0, 2, 0x8); }
	IC(5);
	if (cond(4))
		goto L_0666;
	{ (void)alu_sub(rBX, 0x7ffe, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_0679;
	IC(1);
	goto L_068b;
L_0666:;
	rAX = 0x492b;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0671;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	IC(2);
L_0671:;
	str_stos(2, 0x0);
	rAX = 0x464e;
	str_stos(2, 0x0);
	IC(4);
	goto L_078c;
L_0679:;
	rAX = 0x4e2b;
	(void)alu_sub(BPW(-0x2), 0x0, 0, 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_0684;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	IC(2);
L_0684:;
	str_stos(2, 0x0);
	rAL = (uint8_t)(0x41);
	str_stos(2, 0x0);
	IC(4);
	goto L_078c;
L_068b:;
	{ uint32_t A = SSA(rBP - 0x2); (void)alu_sub(rds8(A), 0x0, 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_0694;
	rAL = (uint8_t)(0x2d);
	str_stos(1, 0x0);
	IC(2);
L_0694:;
	rDL = (uint8_t)(rds8(SSA(rBP + 0x8)));
	{ uint32_t r = alu_logic((uint32_t)(rDL) & (uint32_t)(0x5f), 1, 0x0); rDL = (uint8_t)(r); }
	{ (void)alu_sub(rDL, 0x46, 0, 1, 0x8); }
	IC(4);
	if (cond(4))
		goto L_06b5;
	{ (void)alu_sub(rDL, 0x45, 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_071d;
	{ (void)alu_sub(rBX, 0xfffd, 0, 2, 0x30); }
	IC(2);
	if (cond(12))
		goto L_071d;
	rAX = BPW(0xe);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_06b1;
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	IC(1);
L_06b1:;
	{ (void)alu_sub(rBX, rAX, 0, 2, 0x38); }
	IC(2);
	if (cond(15))
		goto L_071d;
L_06b5:;
	{ (void)alu_sub(rBX, 0x28, 0, 2, 0x38); }
	IC(2);
	if (cond(15))
		goto L_071d;
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) | (uint32_t)(rBX), 2, 0x38);
	IC(2);
	if (cond(15))
		goto L_06cf;
	rAH = (uint8_t)(rds8(SSA(rBP - 0x5)));
	rAL = (uint8_t)(0x30);
	str_stos(2, 0x0);
	rCX = 0x1;
	IC(5);
	if (cond(4))
		goto L_06d2;
	rAL = (uint8_t)(0x30);
	IC(1);
L_06cb:;
	str_stos(1, 0x0);
	rBX = (uint16_t)alu_inc(rBX, 2, 0x8);
	IC(3);
	if (cond(5)) {
		LOOP(0x06cb);
		goto L_06cb;
	}
L_06cf:;
	rCX = 0x0;
	IC(1);
L_06d2:;
	str_lods(1, 2, 0x0);
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x8); rAL = (uint8_t)(r); }
	IC(3);
	if (cond(4))
		goto L_06e3;
	str_stos(1, 0x0);
	rBX = (uint16_t)alu_dec(rBX, 2, 0x8);
	IC(3);
	if (cond(5)) {
		LOOP(0x06d2);
		goto L_06d2;
	}
	rAL = (uint8_t)(rds8(SSA(rBP - 0x5)));
	str_stos(1, 0x0);
	rCX = (uint16_t)alu_inc(rCX, 2, 0x0);
	IC(4);
	LOOP(0x06d2);
	goto L_06d2;
L_06e3:;
	rAX = BPW(0xe);
	rCX = (uint16_t)alu_add(rCX, BPW(-0x4), 0, 2, 0x0);
	{ (void)alu_sub(rAX, rCX, 0, 2, 0x9); }
	IC(4);
	if (cond(6))
		goto L_06fa;
	rAX = (uint16_t)alu_sub(rAX, rCX, 0, 2, 0x0);
	rCX = rAX;
	rBX = (uint16_t)alu_add(rBX, rAX, 0, 2, 0x0);
	rAL = (uint8_t)(0x30);
	str_stos(1, 0xf3);
	rBX = (uint16_t)alu_dec(rBX, 2, 0x8);
	IC(7);
	if (cond(4))
		goto L_0713;
L_06fa:;
	rBX = (uint16_t)alu_dec(rBX, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_0713;
	{ uint32_t A = SSA(rBP + 0x6); (void)alu_sub(rds8(A), 0x0, 0, 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0713;
	rDL = (uint8_t)(rds8(SSA(rBP + 0x8)));
	rCX = BPW(0xa);
	{ uint32_t t = rDI; rDI = rBX; rBX = (uint16_t)t; }
	rAH = (uint8_t)(rds8(SSA(rBP - 0x5)));
	IC(5);
	CALL_NEAR(0x05cd, 0x0711);
	{ uint32_t t = rBX; rBX = rDI; rDI = (uint16_t)t; }
	IC(1);
L_0713:;
	{ (void)alu_sub(rDI, BPW(0xa), 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_071b;
	rAL = (uint8_t)(0x30);
	str_stos(1, 0x0);
	IC(2);
L_071b:;
	IC(1);
	goto L_078c;
L_071d:;
	str_lods(2, 2, 0x0);
	str_stos(1, 0x0);
	rAL = (uint8_t)(rds8(SSA(rBP - 0x5)));
	{ uint32_t r = alu_logic((uint32_t)(rAH) | (uint32_t)(rAH), 1, 0x8); rAH = (uint8_t)(r); }
	IC(5);
	if (cond(5))
		goto L_0730;
	{ uint32_t A = SSA(rBP + 0x6); (void)alu_sub(rds8(A), 0x0, 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_0750;
	str_stos(1, 0x0);
	IC(2);
	goto L_0750;
L_0730:;
	str_stos(1, 0x0);
	rAL = (uint8_t)(rAH);
	IC(2);
L_0733:;
	str_stos(1, 0x0);
	str_lods(1, 2, 0x0);
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x8); rAL = (uint8_t)(r); }
	IC(4);
	if (cond(5)) {
		LOOP(0x0733);
		goto L_0733;
	}
	{ uint32_t A = SSA(rBP + 0x6); (void)alu_sub(rds8(A), 0x0, 0, 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_0750;
	rDL = (uint8_t)(rds8(SSA(rBP + 0x8)));
	rCX = BPW(0xa);
	{ uint32_t t = rDI; rDI = rBX; rBX = (uint16_t)t; }
	rAH = (uint8_t)(rds8(SSA(rBP - 0x5)));
	IC(5);
	CALL_NEAR(0x05cd, 0x074e);
	{ uint32_t t = rBX; rBX = rDI; rDI = (uint16_t)t; }
	IC(1);
L_0750:;
	rAL = (uint8_t)(0x20);
	{ uint32_t r = alu_logic((uint32_t)(rAL) & (uint32_t)(rds8(SSA(rBP + 0x8))), 1, 0x0); rAL = (uint8_t)(r); }
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(0x45), 1, 0x0); rAL = (uint8_t)(r); }
	str_stos(1, 0x0);
	rAX = 0x2d2b;
	rBX = (uint16_t)alu_dec(rBX, 2, 0x30);
	IC(7);
	if (cond(13))
		goto L_0762;
	{ uint32_t t = rAH; rAH = (uint8_t)(rAL); rAL = (uint8_t)t; }
	rBX = (uint16_t)alu_sub(0, rBX, 0, 2, 0x0);
	IC(2);
L_0762:;
	str_stos(1, 0x0);
	{ uint32_t t = rAX; rAX = rBX; rBX = (uint16_t)t; }
	rCX = 0x3030;
	{ (void)alu_sub(rAX, 0x63, 0, 2, 0x9); }
	IC(5);
	if (cond(6))
		goto L_0785;
	{ (void)alu_sub(rAX, 0x3e7, 0, 2, 0x9); }
	IC(2);
	if (cond(6))
		goto L_077b;
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rBX = 0x3e8;
	if (unlikely(alu_div(0, rBX, 2))) { IC(2); BAIL_RW(0x0775); }
	{ uint32_t r = alu_add(rAL, rCL, 0, 1, 0x0); rAL = (uint8_t)(r); }
	str_stos(1, 0x0);
	{ uint32_t t = rAX; rAX = rDX; rDX = (uint16_t)t; }
	IC(6);
L_077b:;
	rBL = (uint8_t)(0x64);
	if (unlikely(alu_div(0, rBL, 1))) { IC(1); BAIL_RW(0x077d); }
	{ uint32_t r = alu_add(rAL, rCL, 0, 1, 0x0); rAL = (uint8_t)(r); }
	str_stos(1, 0x0);
	{ uint32_t t = rAH; rAH = (uint8_t)(rAL); rAL = (uint8_t)t; }
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	IC(6);
L_0785:;
	rBL = (uint8_t)(0xa);
	if (unlikely(alu_div(0, rBL, 1))) { IC(1); BAIL_RW(0x0787); }
	rAX = (uint16_t)alu_add(rAX, rCX, 0, 2, 0x0);
	str_stos(2, 0x0);
	IC(4);
L_078c:;
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	str_stos(1, 0x0);
	sES = pop16();
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(8);
	cpu.ip = pop16(); rSP += 0x10; return 1;
}

/* 0110:0b6f: a runtime routine (calls crt_9d6e; floating point) */
int rw_crt_0b6f(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0xe, 0, 2, 0x3f);
	SET_BPW(-0x2, 0x0);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffe));
	push16(rAX);
	rAX = 0x7fff;
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0x0006));
	push16(rAX);
	rAX = 0xb64;
	push16(rAX);
	rAX = 0xb3d;
	push16(rAX);
	IC(20);
	CALL_NEAR(0x9d6e, 0x0b98);
	rSP = (uint16_t)alu_add(rSP, 0x12, 0, 2, 0x0);
	x87_fstp_m80(SSA(rBP - 0xe));
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x38);
	IC(5);
	if (cond(15))
		goto L_0baf;
	rAX = BPW(-0x2);
	{ uint32_t A = SSA(rBP + 0x6); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
	goto L_0bbb;
L_0baf:;
	(void)alu_sub(BPW(-0x4), 0x2, 0, 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_0bbb;
	SET_DGW(0x007e, 0x22);
	IC(1);
L_0bbb:;
	rAX = BPW(0xa);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0xc)), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_0bd3;
	les_bx(0xa);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	IC(5);
L_0bd3:;
	x87_fld_m80(SSA(rBP - 0xe));
	rSP = rBP;
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:0bdb: a runtime routine (calls crt_0b6f, crt_050f; floating point) */
int rw_crt_0bdb(void)
{
	push16(rBP);
	rBP = rSP;
	rAX = 0x1;
	push16(rAX);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(10);
	CALL_OWN(0x0b6f, 0x0bf2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rSP = (uint16_t)alu_sub(rSP, 0xa, 0, 2, 0x0);
	x87_fstp_m80(SSA(rBP - 0xc));
	x87_fld_m64(DSA(0xbe36));
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x3f);
	x87_fst_m64(SSA(rBP - 0x14), 1);
	IC(8);
	CALL_NEAR(0x050f, 0x0c0d);
	rBP = pop16();
	IC(2);
	return retf();
}

/* 0110:0c0f: a runtime routine (no calls; calls through a pointer) */
int rw_crt_0c0f(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x10, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	SET_BPW(-0x2, 0x8000);
	SET_BPW(-0x4, 0xa);
	push16(sES);
	{ uint32_t A = SSA(rBP + 0x10); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDI = o_; sES = s_; }
	rAX = 0x7fff;
	rBX = BPW(0x4);
	rCX = (uint16_t)(rd16(LIN(sES, (uint16_t)(rBX + rDI))));
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_logic((uint32_t)(rds16(A)) & (uint32_t)(rCX), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + rDI)); uint32_t r = alu_logic((uint32_t)(rd16(A)) & (uint32_t)(rAX), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rBX = (uint16_t)alu_shift(24, rBX, 1, 2, 0x0);
	rBX = (uint16_t)alu_shift(24, rBX, 1, 2, 0x0);
	rBX = (uint16_t)alu_shift(23, rBX, 1, 2, 0x3f);
	IC(18);
	{ uint16_t t = rd16(LIN(sCS, (uint16_t)(rBX + 0xc3f)));
	return jump_any(0x0110, t); }
}

/* 0110:0eca: a runtime routine (no calls; floating point) */
int rw_crt_0eca(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	rAX = BPW(0x4);
	{ (void)alu_sub(rAX, 0xecbc, 0, 2, 0x3f); }
	IC(6);
	if (cond(13))
		goto L_0edc;
	x87_reg(1, 0xee);
	IC(2);
	goto L_0f8e;
L_0edc:;
	{ (void)alu_sub(rAX, 0x1344, 0, 2, 0x3f); }
	IC(2);
	if (cond(14))
		goto L_0ee9;
	x87_fld_m32(DSA(0xbfc8));
	IC(2);
	goto L_0f8e;
L_0ee9:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_0ef3;
	x87_reg(1, 0xe8);
	IC(2);
	goto L_0f8e;
L_0ef3:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x30);
	IC(2);
	if (cond(13))
		goto L_0ef9;
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	IC(1);
L_0ef9:;
	rSI = 0x7;
	rSI = (uint16_t)alu_logic((uint32_t)(rSI) & (uint32_t)(rAX), 2, 0x0);
	rSI = (uint16_t)alu_shift(23, rSI, 1, 2, 0x0);
	rSI = (uint16_t)alu_shift(23, rSI, 1, 2, 0x0);
	x87_fld_m32(LIN(sDS, (uint16_t)(rSI - 0x40b4)));
	rAX = (uint16_t)alu_shift(24, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_shift(24, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_shift(24, rAX, 1, 2, 0x0);
	rAX = (uint16_t)alu_shift(24, rAX, 1, 2, 0x9);
	IC(10);
	if (cond(3))
		goto L_0f16;
	x87_op_m32(X87_MUL, DSA(0xbf6c));
	IC(1);
L_0f16:;
	IC(1);
	if (cond(5))
		goto L_0f1a;
	IC(1);
	goto L_0f83;
L_0f1a:;
	rAX = (uint16_t)alu_shift(24, rAX, 1, 2, 0x1);
	IC(2);
	if (cond(3))
		goto L_0f23;
	x87_op_m64(X87_MUL, DSA(0xbf70));
	IC(1);
L_0f23:;
	rAX = (uint16_t)alu_shift(24, rAX, 1, 2, 0x1);
	IC(2);
	if (cond(3))
		goto L_0f2f;
	x87_fld_m80(DSA(0xbf78));
	x87_reg(6, 0xc9);
	IC(2);
L_0f2f:;
	rAX = (uint16_t)alu_shift(24, rAX, 1, 2, 0x1);
	IC(2);
	if (cond(3))
		goto L_0f3b;
	x87_fld_m80(DSA(0xbf82));
	x87_reg(6, 0xc9);
	IC(2);
L_0f3b:;
	rAX = (uint16_t)alu_shift(24, rAX, 1, 2, 0x1);
	IC(2);
	if (cond(3))
		goto L_0f47;
	x87_fld_m80(DSA(0xbf8c));
	x87_reg(6, 0xc9);
	IC(2);
L_0f47:;
	rAX = (uint16_t)alu_shift(24, rAX, 1, 2, 0x1);
	IC(2);
	if (cond(3))
		goto L_0f53;
	x87_fld_m80(DSA(0xbf96));
	x87_reg(6, 0xc9);
	IC(2);
L_0f53:;
	rAX = (uint16_t)alu_shift(24, rAX, 1, 2, 0x1);
	IC(2);
	if (cond(3))
		goto L_0f5f;
	x87_fld_m80(DSA(0xbfa0));
	x87_reg(6, 0xc9);
	IC(2);
L_0f5f:;
	rAX = (uint16_t)alu_shift(24, rAX, 1, 2, 0x1);
	IC(2);
	if (cond(3))
		goto L_0f6b;
	x87_fld_m80(DSA(0xbfaa));
	x87_reg(6, 0xc9);
	IC(2);
L_0f6b:;
	rAX = (uint16_t)alu_shift(24, rAX, 1, 2, 0x1);
	IC(2);
	if (cond(3))
		goto L_0f77;
	x87_fld_m80(DSA(0xbfb4));
	x87_reg(6, 0xc9);
	IC(2);
L_0f77:;
	rAX = (uint16_t)alu_shift(24, rAX, 1, 2, 0x1);
	IC(2);
	if (cond(3))
		goto L_0f83;
	x87_fld_m80(DSA(0xbfbe));
	x87_reg(6, 0xc9);
	IC(2);
L_0f83:;
	{ uint32_t A = SSA(rBP + 0x5); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x80), 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_0f8e;
	x87_op_m32(X87_DIVR, DSA(0xbf4c));
	IC(1);
L_0f8e:;
	rSI = pop16();
	rBP = pop16();
	IC(3);
	cpu.ip = pop16(); rSP += 0x2; return 1;
}

/* 0110:0f93: a runtime routine (calls crt_0eca) */
int rw_crt_0f93(void)
{
	push16(rBP);
	rBP = rSP;
	push16(BPW(0x6));
	IC(4);
	CALL_NEAR(0x0eca, 0x0f9c);
	rBP = pop16();
	IC(2);
	return retf();
}

/* 0110:160f: a runtime routine (calls crt_17fe) */
int rw_crt_160f(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	SET_DGW(0xf7dc, rDX);
	SET_DGW(0xf7da, rAX);
	rAX = 0x110;
	push16(rAX);
	rAX = 0x15e6;
	push16(rAX);
	rAX = 0x23;
	push16(rAX);
	IC(17);
	CALL_OWN(0x17fe, 0x1632);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:16aa: a runtime routine (DOS int 21h) */
int rw_crt_16aa(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAH = (uint8_t)(0x35);
	rAL = (uint8_t)(rds8(SSA(rBP + 0x6)));
	IC(7);
	compiled_int(0x21, 0x16b6);
	{ uint32_t t = rAX; rAX = rBX; rBX = (uint16_t)t; }
	rDX = sES;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(6);
	return retf();
}

/* 0110:16bd: a runtime routine (DOS int 21h) */
int rw_crt_16bd(void)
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
	compiled_int(0x21, 0x16cd);
	sDS = pop16();
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:17eb: a runtime routine (DOS int 21h) */
int rw_crt_17eb(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAH = (uint8_t)(0x35);
	rAL = (uint8_t)(rds8(SSA(rBP + 0x6)));
	IC(7);
	compiled_int(0x21, 0x17f7);
	{ uint32_t t = rAX; rAX = rBX; rBX = (uint16_t)t; }
	rDX = sES;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(6);
	return retf();
}

/* 0110:18c1: a runtime routine (no calls) */
int rw_crt_18c1(void)
{
	rBX = pop16();
	push16(sCS);
	push16(rBX);
	{ (void)alu_sub(rCL, 0x10, 0, 1, 0x1); }
	IC(5);
	if (cond(3))
		goto L_18d9;
	rBX = rAX;
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rAX = (uint16_t)alu_shift(23, rAX, n, 2, 0x0); }
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rDX = (uint16_t)alu_shift(23, rDX, n, 2, 0x0); }
	{ uint32_t r = alu_sub(0, rCL, 0, 1, 0x0); rCL = (uint8_t)(r); }
	{ uint32_t r = alu_add(rCL, 0x10, 0, 1, 0x0); rCL = (uint8_t)(r); }
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rBX = (uint16_t)alu_shift(24, rBX, n, 2, 0x0); }
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rBX), 2, 0x3f);
	IC(8);
	return retf();
L_18d9:;
	{ uint32_t r = alu_sub(rCL, 0x10, 0, 1, 0x0); rCL = (uint8_t)(r); }
	{ uint32_t t = rAX; rAX = rDX; rDX = (uint16_t)t; }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rDX = (uint16_t)alu_shift(23, rDX, n, 2, 0x3f); }
	IC(5);
	return retf();
}

/* 0110:1923: a runtime routine (no calls) */
int rw_crt_1923(void)
{
	sES = pop16();
	push16(sCS);
	push16(sES);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rCX), 2, 0x30);
	IC(5);
	if (cond(13))
		goto L_1936;
	{ uint32_t r = ~(uint32_t)(rBX); rBX = (uint16_t)(r); }
	{ uint32_t r = ~(uint32_t)(rCX); rCX = (uint16_t)(r); }
	rBX = (uint16_t)alu_add(rBX, 0x1, 0, 2, 0x1);
	rCX = (uint16_t)alu_add(rCX, 0x0, cpu.cf, 2, 0x0);
	IC(5);
	goto L_1965;
L_1936:;
	rAX = (uint16_t)alu_add(rAX, rBX, 0, 2, 0x1);
	IC(2);
	if (cond(3))
		goto L_193e;
	rDX = (uint16_t)alu_add(rDX, 0x1000, 0, 2, 0x0);
	IC(1);
L_193e:;
	rCH = (uint8_t)(rCL);
	rCL = (uint8_t)(0x4);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	{ uint32_t r = alu_shift(23, rCH, n, 1, 0x0); rCH = (uint8_t)(r); } }
	{ uint32_t r = alu_add(rDH, rCH, 0, 1, 0x0); rDH = (uint8_t)(r); }
	rCH = (uint8_t)(rAL);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rAX = (uint16_t)alu_shift(24, rAX, n, 2, 0x0); }
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rAL = (uint8_t)(rCH);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0xf), 2, 0x3f);
	IC(10);
	return retf();
L_1965:;
	rAX = (uint16_t)alu_sub(rAX, rBX, 0, 2, 0x1);
	IC(2);
	if (cond(3))
		goto L_196d;
	rDX = (uint16_t)alu_sub(rDX, 0x1000, 0, 2, 0x0);
	IC(1);
L_196d:;
	rBH = (uint8_t)(rCL);
	rCL = (uint8_t)(0x4);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	{ uint32_t r = alu_shift(23, rBH, n, 1, 0x0); rBH = (uint8_t)(r); } }
	{ uint32_t r = alu_logic((uint32_t)(rBL) ^ (uint32_t)(rBL), 1, 0x0); rBL = (uint8_t)(r); }
	rDX = (uint16_t)alu_sub(rDX, rBX, 0, 2, 0x0);
	rCH = (uint8_t)(rAL);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rAX = (uint16_t)alu_shift(24, rAX, n, 2, 0x0); }
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rAL = (uint8_t)(rCH);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0xf), 2, 0x3f);
	IC(11);
	return retf();
}

/* 0110:1d14: a runtime routine (calls ovl_00e9, ovl_0305, crt_2d8e, crt_6070, crt_2dfd) */
int rw_crt_1d14(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x22, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	rAX = 0x110;
	rBX = 0x1d06;
	IC(10);
	CALL_OWN(0x2d8e, 0x1d27);
	SET_BPW(-0x16, 0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(sDS);
	rAX = 0xc29e;
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(10);
	CALLF(0x4f83, 0x00e9, 0x1d3e);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(sSS);
	push16(rAX);
	push16(sDS);
	rAX = 0xc294;
	push16(rAX);
	IC(10);
	CALL_OWN(0x6070, 0x1d50);
	rAX = 0x2;
	push16(rAX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xfffc));
	push16(rAX);
	IC(6);
	CALLF(0x4f83, 0x0305, 0x1d5e);
	rSP = (uint16_t)alu_add(rSP, 0x10, 0, 2, 0x3f);
	push16(BPW(-0x22));
	IC(5);
	CALL_OWN(0x2dfd, 0x1d69);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:1f2b: a runtime routine (no calls) */
int rw_crt_1f2b(void)
{
	push16(rCX);
	rCH = (uint8_t)(rAL);
	rCL = (uint8_t)(0x4);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rAX = (uint16_t)alu_shift(24, rAX, n, 2, 0x0); }
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	rAL = (uint8_t)(rCH);
	rAH = (uint8_t)(rBL);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rBX = (uint16_t)alu_shift(24, rBX, n, 2, 0x0); }
	rCX = pop16();
	rCX = (uint16_t)alu_add(rCX, rBX, 0, 2, 0x0);
	rBL = (uint8_t)(rAH);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0xf), 2, 0x0);
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) & (uint32_t)(0xf), 2, 0x0);
	{ (void)alu_sub(rDX, rCX, 0, 2, 0x3f); }
	IC(15);
	if (cond(5))
		goto L_1f4b;
	{ (void)alu_sub(rAX, rBX, 0, 2, 0x3f); }
	IC(1);
L_1f4b:;
	IC(1);
	cpu.ip = pop16(); return 1;
}

/* 0110:1f90: a runtime routine (no calls) */
int rw_crt_1f90(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAX = BPW(0x6);
	SET_DGW(0xc2e8, 0x0);
	SET_DGW(0xc2e6, rAX);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(11);
	return retf();
}

/* 0110:206c: a runtime routine (calls crt_19d5, crt_55ee) */
int rw_crt_206c(void)
{
	push16(rSI);
	push16(rDI);
	rCX = 0x5;
	IC(4);
	goto L_2095;
L_2073:;
	rBX = rCX;
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	wr16(LIN(sDS, (uint16_t)(rBX + 0xc200)), 0x0);
	rAX = 0x14;
	alu_mul1(1, rCX, 2, 0x0);
	rDX = rAX;
	rBX = rAX;
	wr8(LIN(sDS, (uint16_t)(rBX + 0xc072)), (uint8_t)(0xff));
	rAX = (uint16_t)alu_add(rAX, 0xc06e, 0, 2, 0x0);
	rBX = rDX;
	wr16(LIN(sDS, (uint16_t)(rBX + 0xc080)), rAX);
	rCX = (uint16_t)alu_inc(rCX, 2, 0x0);
	IC(12);
L_2095:;
	{ (void)alu_sub(rCX, DGW(0xc1fe), 0, 2, 0x3f); }
	IC(2);
	if (cond(2)) {
		LOOP(0x2073);
		goto L_2073;
	}
	rAL = (uint8_t)(rd8(DSA(0xc072)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(6);
	CALL_OWN(0x19d5, 0x20a5);
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_20b0;
	{ uint32_t A = DSA(0xc070); uint32_t r = alu_logic((uint32_t)(rd16(A)) & (uint32_t)(0xfdff), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(1);
L_20b0:;
	rAX = 0x200;
	push16(rAX);
	{ uint32_t A = DSA(0xc071); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x2), 1, 0x8); }
	IC(4);
	if (cond(4))
		goto L_20c0;
	rAX = 0x1;
	IC(2);
	goto L_20c2;
L_20c0:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_20c2:;
	push16(rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	push16(sDS);
	rAX = 0xc06e;
	push16(rAX);
	IC(10);
	CALL_OWN(0x55ee, 0x20d1);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rAL = (uint8_t)(rd8(DSA(0xc086)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(7);
	CALL_OWN(0x19d5, 0x20de);
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(3);
	if (cond(5))
		goto L_20e9;
	{ uint32_t A = DSA(0xc084); uint32_t r = alu_logic((uint32_t)(rd16(A)) & (uint32_t)(0xfdff), 2, 0x0); wr16(A, (uint16_t)(r)); }
	IC(1);
L_20e9:;
	rAX = 0x200;
	push16(rAX);
	{ uint32_t A = DSA(0xc085); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x2), 1, 0x8); }
	IC(4);
	if (cond(4))
		goto L_20f9;
	rAX = 0x2;
	IC(2);
	goto L_20fb;
L_20f9:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_20fb:;
	push16(rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	push16(sDS);
	rAX = 0xc082;
	push16(rAX);
	IC(10);
	CALL_OWN(0x55ee, 0x210a);
	rSP = (uint16_t)alu_add(rSP, 0xc, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	IC(4);
	cpu.ip = pop16(); return 1;
}

/* 0110:304c: a runtime routine (no calls) */
int rw_crt_304c(void)
{
	push16(rSI);
	push16(rDI);
	wrs16(LIN(sSS, 0x0012), 0x0);
	wrs16(LIN(sSS, 0x0010), 0x0);
	wrs16(LIN(sSS, 0x0018), sDS);
	wrs16(LIN(sSS, 0x0016), 0xc492);
	wrs16(LIN(sSS, 0x001a), 0xfeed);
	rAX = sDS;
	SET_DGW(0xc4a6, rAX);
	SET_DGW(0xc4a4, rAX);
	rDX = (uint16_t)(rds16(LIN(sSS, 0x0018)));
	rAX = (uint16_t)(rds16(LIN(sSS, 0x0016)));
	rAX = (uint16_t)alu_add(rAX, 0xa8, 0, 2, 0x3f);
	{ uint32_t A = LIN(sSS, 0x0016); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rBX = o_; sES = s_; }
	SET_ESW(0x22, rDX);
	SET_ESW(0x20, rAX);
	wrs16(LIN(sSS, 0x0014), 0xffff);
	rDI = pop16();
	rSI = pop16();
	IC(20);
	return retf();
}

/* 0110:3102: a runtime routine (calls crt_31d6, crt_35b6) */
int rw_crt_3102(void)
{
	{ (void)alu_sub(rDX, rd16(LIN(sCS, 0x30f6)), 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_3140;
	sDS = rDX;
	sDS = DGW(0x0002);
	(void)alu_sub(DGW(0x0002), 0x0, 0, 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_311d;
	wr16(LIN(sCS, 0x30f8), sDS);
	IC(2);
	goto L_3155;
L_311d:;
	rAX = sDS;
	{ (void)alu_sub(rAX, rd16(LIN(sCS, 0x30f6)), 0, 2, 0x8); }
	IC(3);
	if (cond(4))
		goto L_313b;
	rAX = DGW(0x0008);
	wr16(LIN(sCS, 0x30f8), rAX);
	push16(sDS);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	IC(6);
	CALL_NEAR(0x31d6, 0x3134);
	sDS = (uint16_t)(rd16(LIN(sCS, 0x30fc)));
	IC(2);
	goto L_315e;
L_313b:;
	rDX = (uint16_t)(rd16(LIN(sCS, 0x30f6)));
	IC(1);
L_3140:;
	wr16(LIN(sCS, 0x30f6), 0x0);
	wr16(LIN(sCS, 0x30f8), 0x0);
	wr16(LIN(sCS, 0x30fa), 0x0);
	IC(3);
L_3155:;
	sDS = (uint16_t)(rd16(LIN(sCS, 0x30fc)));
	push16(rDX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	IC(4);
L_315e:;
	IC(1);
	CALL_NEAR(0x35b6, 0x3161);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x3f);
	IC(2);
	cpu.ip = pop16(); return 1;
}

/* 0110:3165: a runtime routine (calls crt_31ff) */
int rw_crt_3165(void)
{
	sDS = rDX;
	push16(sDS);
	sES = DGW(0x0002);
	SET_DGW(0x0002, 0x0);
	SET_DGW(0x0008, sES);
	{ (void)alu_sub(rDX, rd16(LIN(sCS, 0x30f6)), 0, 2, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_31ab;
	{ uint32_t A = LIN(sES, 0x0002); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_31ab;
	rAX = DGW(0x0000);
	rBX = pop16();
	push16(sES);
	{ uint32_t A = LIN(sES, 0x0000); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rCX = sES;
	rDX = (uint16_t)alu_add(rDX, rAX, 0, 2, 0x0);
	sES = rDX;
	{ uint32_t A = LIN(sES, 0x0002); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(9);
	if (cond(5))
		goto L_31a4;
	wr16(LIN(sES, 0x0008), rCX);
	IC(2);
	goto L_31ae;
L_31a4:;
	wr16(LIN(sES, 0x0002), rCX);
	IC(2);
	goto L_31ae;
L_31ab:;
	IC(1);
	CALL_NEAR(0x31ff, 0x31ae);
L_31ae:;
	sES = pop16();
	rAX = sES;
	rAX = (uint16_t)alu_add(rAX, rd16(LIN(sES, 0x0000)), 0, 2, 0x0);
	sDS = rAX;
	(void)alu_sub(DGW(0x0002), 0x0, 0, 2, 0x3f);
	IC(6);
	if (cond(4))
		goto L_31c0;
	IC(1);
	cpu.ip = pop16(); return 1;
L_31c0:;
	rAX = DGW(0x0000);
	{ uint32_t A = LIN(sES, 0x0000); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rAX = sES;
	rBX = sDS;
	rBX = (uint16_t)alu_add(rBX, DGW(0x0000), 0, 2, 0x0);
	sES = rBX;
	wr16(LIN(sES, 0x0002), rAX);
	rBX = sDS;
	{ (void)alu_sub(rBX, DGW(0x0006), 0, 2, 0x3f); }
	IC(10);
	if (cond(4))
		goto L_31f7;
	sES = DGW(0x0006);
	sDS = DGW(0x0004);
	SET_DGW(0x0006, sES);
	wr16(LIN(sES, 0x0004), sDS);
	wr16(LIN(sCS, 0x30fa), sDS);
	sDS = rBX;
	IC(7);
	cpu.ip = pop16(); return 1;
L_31f7:;
	wr16(LIN(sCS, 0x30fa), 0x0);
	IC(2);
	cpu.ip = pop16(); return 1;
}

/* 0110:31d6: a runtime routine (no calls) */
int rw_crt_31d6(void)
{
	rBX = sDS;
	{ (void)alu_sub(rBX, DGW(0x0006), 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_31f7;
	sES = DGW(0x0006);
	sDS = DGW(0x0004);
	SET_DGW(0x0006, sES);
	wr16(LIN(sES, 0x0004), sDS);
	wr16(LIN(sCS, 0x30fa), sDS);
	sDS = rBX;
	IC(7);
	cpu.ip = pop16(); return 1;
L_31f7:;
	wr16(LIN(sCS, 0x30fa), 0x0);
	IC(2);
	cpu.ip = pop16(); return 1;
}

/* 0110:31ff: a runtime routine (no calls) */
int rw_crt_31ff(void)
{
	rAX = (uint16_t)(rd16(LIN(sCS, 0x30fa)));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_3228;
	rBX = sSS;
	push16(flags_get());
	cpu.ifl = 0;
	sSS = rAX;
	sES = (uint16_t)(rds16(LIN(sSS, 0x0006)));
	wrs16(LIN(sSS, 0x0006), sDS);
	SET_DGW(0x0004, sSS);
	sSS = rBX;
	flags_set(pop16());
	wr16(LIN(sES, 0x0004), sDS);
	SET_DGW(0x0006, sES);
	IC(12);
	cpu.ip = pop16(); return 1;
L_3228:;
	wr16(LIN(sCS, 0x30fa), sDS);
	SET_DGW(0x0004, sDS);
	SET_DGW(0x0006, sDS);
	IC(4);
	cpu.ip = pop16(); return 1;
}

/* 0110:325f: a runtime routine (calls crt_35f9) */
int rw_crt_325f(void)
{
	push16(rAX);
	sDS = (uint16_t)(rd16(LIN(sCS, 0x30fc)));
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	IC(6);
	CALL_NEAR(0x35f9, 0x326c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0xf), 2, 0x8);
	IC(3);
	if (cond(4))
		goto L_3288;
	rDX = 0x10;
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	sDS = (uint16_t)(rd16(LIN(sCS, 0x30fc)));
	push16(rAX);
	push16(rDX);
	IC(7);
	CALL_NEAR(0x35f9, 0x3285);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	IC(1);
L_3288:;
	rAX = pop16();
	push16(rAX);
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) ^ (uint32_t)(rBX), 2, 0x3f);
	rBL = (uint8_t)(rAH);
	rCL = (uint8_t)(0x4);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rBX = (uint16_t)alu_shift(24, rBX, n, 2, 0x3f); }
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rAX = (uint16_t)alu_shift(23, rAX, n, 2, 0x3f); }
	sDS = (uint16_t)(rd16(LIN(sCS, 0x30fc)));
	push16(rBX);
	push16(rAX);
	IC(11);
	CALL_NEAR(0x35f9, 0x329e);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rBX = pop16();
	{ (void)alu_sub(rAX, 0xffff, 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_32bf;
	wr16(LIN(sCS, 0x30f6), rDX);
	wr16(LIN(sCS, 0x30f8), rDX);
	sDS = rDX;
	SET_DGW(0x0000, rBX);
	SET_DGW(0x0002, rDX);
	rAX = 0x4;
	IC(7);
	cpu.ip = pop16(); return 1;
L_32bf:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	IC(3);
	cpu.ip = pop16(); return 1;
}

/* 0110:32c3: a runtime routine (calls crt_35f9) */
int rw_crt_32c3(void)
{
	push16(rAX);
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) ^ (uint32_t)(rBX), 2, 0x3f);
	rBL = (uint8_t)(rAH);
	rCL = (uint8_t)(0x4);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rBX = (uint16_t)alu_shift(24, rBX, n, 2, 0x3f); }
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rAX = (uint16_t)alu_shift(23, rAX, n, 2, 0x3f); }
	sDS = (uint16_t)(rd16(LIN(sCS, 0x30fc)));
	push16(rBX);
	push16(rAX);
	IC(10);
	CALL_NEAR(0x35f9, 0x32d8);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rBX = pop16();
	{ (void)alu_sub(rAX, 0xffff, 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_3319;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0xf), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_32fe;
L_32e6:;
	rCX = (uint16_t)(rd16(LIN(sCS, 0x30f8)));
	wr16(LIN(sCS, 0x30f8), rDX);
	sDS = rDX;
	SET_DGW(0x0000, rBX);
	SET_DGW(0x0002, rCX);
	rAX = 0x4;
	IC(7);
	cpu.ip = pop16(); return 1;
L_32fe:;
	push16(rBX);
	push16(rDX);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, 0x10, 0, 2, 0x0);
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) ^ (uint32_t)(rBX), 2, 0x3f);
	push16(rBX);
	push16(rAX);
	IC(8);
	CALL_NEAR(0x35f9, 0x330c);
	rSP = (uint16_t)alu_add(rSP, 0x4, 0, 2, 0x0);
	rDX = pop16();
	rBX = pop16();
	{ (void)alu_sub(rAX, 0xffff, 0, 2, 0x9); }
	IC(5);
	if (cond(4))
		goto L_3319;
	rDX = (uint16_t)alu_inc(rDX, 2, 0x3e);
	IC(2);
	LOOP(0x32e6);
	goto L_32e6;
L_3319:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	IC(3);
	cpu.ip = pop16(); return 1;
}

/* 0110:331d: a runtime routine (no calls) */
int rw_crt_331d(void)
{
	rBX = rDX;
	{ uint32_t A = DSA(0x0000); uint32_t r = alu_sub(rd16(A), rAX, 0, 2, 0x0); wr16(A, (uint16_t)(r)); }
	rDX = (uint16_t)alu_add(rDX, DGW(0x0000), 0, 2, 0x0);
	sDS = rDX;
	SET_DGW(0x0000, rAX);
	SET_DGW(0x0002, rBX);
	rBX = rDX;
	rBX = (uint16_t)alu_add(rBX, DGW(0x0000), 0, 2, 0x3f);
	sDS = rBX;
	SET_DGW(0x0002, rDX);
	rAX = 0x4;
	IC(12);
	cpu.ip = pop16(); return 1;
}

/* 0110:3340: a runtime routine (calls crt_32c3, crt_325f, crt_331d, crt_31d6) */
int rw_crt_3340(void)
{
	if (unlikely(hal_on) && hal_run(HAL_malloc))
		return 1;
	push16(rBP);
	rBP = rSP;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rAX = BPW(0x6);
	IC(5);
	goto L_3353;
L_3353:;
	rCX = rAX;
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) | (uint32_t)(rDX), 2, 0x3f);
	push16(rSI);
	push16(rDI);
	wr16(LIN(sCS, 0x30fc), sDS);
	IC(6);
	if (cond(4))
		goto L_33be;
	rAX = (uint16_t)alu_add(rAX, 0x13, 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x1);
	IC(3);
	if (cond(2))
		goto L_33a9;
	{ (void)alu_logic((uint32_t)(rDX) & (uint32_t)(0xfff0), 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_33a9;
	rCL = (uint8_t)(0x4);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rAX = (uint16_t)alu_shift(24, rAX, n, 2, 0x0); }
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rDX = (uint16_t)alu_shift(23, rDX, n, 2, 0x0); }
	{ uint32_t r = alu_logic((uint32_t)(rAH) | (uint32_t)(rDL), 1, 0x0); rAH = (uint8_t)(r); }
	rDX = (uint16_t)(rd16(LIN(sCS, 0x30f6)));
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x3f);
	IC(7);
	if (cond(4))
		goto L_339f;
	rDX = (uint16_t)(rd16(LIN(sCS, 0x30fa)));
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) | (uint32_t)(rDX), 2, 0x3f);
	IC(3);
	if (cond(4))
		goto L_339a;
	rBX = rDX;
	IC(1);
L_338a:;
	sDS = rDX;
	(void)alu_sub(DGW(0x0000), rAX, 0, 2, 0x3f);
	IC(3);
	if (cond(3))
		goto L_33ae;
	rDX = DGW(0x0006);
	{ (void)alu_sub(rDX, rBX, 0, 2, 0x3f); }
	IC(3);
	if (cond(5)) {
		LOOP(0x338a);
		goto L_338a;
	}
L_339a:;
	IC(1);
	CALL_NEAR(0x32c3, 0x339d);
	IC(1);
	goto L_33be;
L_339f:;
	IC(1);
	CALL_NEAR(0x325f, 0x33a2);
	IC(1);
	goto L_33be;
L_33a4:;
	IC(1);
	CALL_NEAR(0x331d, 0x33a7);
	IC(1);
	goto L_33be;
L_33a9:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	IC(3);
	goto L_33be;
L_33ae:;
	IC(1);
	if (cond(7)) {
		LOOP(0x33a4);
		goto L_33a4;
	}
	IC(1);
	CALL_NEAR(0x31d6, 0x33b3);
	rBX = DGW(0x0008);
	SET_DGW(0x0002, rBX);
	rAX = 0x4;
	IC(3);
L_33be:;
	sDS = (uint16_t)(rd16(LIN(sCS, 0x30fc)));
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:3528: a runtime routine (calls crt_a209) */
int rw_crt_3528(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x2, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	SET_BPW(-0x2, rAX);
	rAX = DGW(0x007a);
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_sub(rds16(A), rAX, 0, 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, 0x3f, 0, 2, 0x0);
	rCL = (uint8_t)(0x6);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rAX = (uint16_t)alu_shift(24, rAX, n, 2, 0x0); }
	SET_BPW(-0x2, rAX);
	{ (void)alu_sub(rAX, DGW(0xc5bc), 0, 2, 0x3f); }
	IC(17);
	if (cond(4))
		goto L_358c;
	rCL = (uint8_t)(0x6);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_shift(23, rds16(A), n, 2, 0x0); wrs16(A, (uint16_t)(r)); } }
	rDX = DGW(0x008e);
	rAX = BPW(-0x2);
	rAX = (uint16_t)alu_add(rAX, DGW(0x007a), 0, 2, 0x0);
	{ (void)alu_sub(rAX, rDX, 0, 2, 0x3f); }
	IC(7);
	if (cond(6))
		goto L_356d;
	rAX = rDX;
	rAX = (uint16_t)alu_sub(rAX, DGW(0x007a), 0, 2, 0x3f);
	SET_BPW(-0x2, rAX);
	IC(3);
L_356d:;
	push16(BPW(-0x2));
	push16(DGW(0x007a));
	IC(5);
	CALL_OWN(0xa209, 0x3579);
	rCX = pop16();
	rCX = pop16();
	rDX = rAX;
	{ (void)alu_sub(rDX, 0xffff, 0, 2, 0x3f); }
	IC(5);
	if (cond(5))
		goto L_359e;
	rAX = BPW(-0x2);
	rCL = (uint8_t)(0x6);
	{ uint32_t n = (uint32_t)(rCL) & 0x1F; if (n) 	rAX = (uint16_t)alu_shift(24, rAX, n, 2, 0x3f); }
	SET_DGW(0xc5bc, rAX);
	IC(4);
L_358c:;
	rDX = BPW(0x6);
	rAX = BPW(0x4);
	SET_DGW(0x008a, rDX);
	SET_DGW(0x0088, rAX);
	rAX = 0x1;
	IC(6);
	goto L_35ae;
L_359e:;
	rAX = DGW(0x007a);
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	SET_DGW(0x008e, rAX);
	SET_DGW(0x008c, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(5);
L_35ae:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	cpu.ip = pop16(); rSP += 0x4; return 1;
}

/* 0110:35b6: a runtime routine (calls crt_1f2b, crt_3528) */
int rw_crt_35b6(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rCX = DGW(0x0086);
	rBX = DGW(0x0084);
	rDX = BPW(0x6);
	rAX = BPW(0x4);
	IC(9);
	CALL_NEAR(0x1f2b, 0x35cc);
	IC(1);
	if (cond(2))
		goto L_35ee;
	rCX = DGW(0x008e);
	rBX = DGW(0x008c);
	rDX = BPW(0x6);
	rAX = BPW(0x4);
	IC(5);
	CALL_NEAR(0x1f2b, 0x35df);
	IC(1);
	if (cond(7))
		goto L_35ee;
	push16(BPW(0x6));
	push16(BPW(0x4));
	IC(3);
	CALL_NEAR(0x3528, 0x35ea);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_35f3;
L_35ee:;
	rAX = 0xffff;
	IC(2);
	goto L_35f5;
L_35f3:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(1);
L_35f5:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	cpu.ip = pop16(); return 1;
}

/* 0110:35f9: a runtime routine (calls crt_18c1, crt_1923, crt_1f2b, crt_3528) */
int rw_crt_35f9(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x8, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	rAX = DGW(0x008a);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x3f);
	rCL = (uint8_t)(0x4);
	IC(9);
	CALL_NEAR(0x18c1, 0x360b);
	rAX = (uint16_t)alu_add(rAX, DGW(0x0088), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, 0x0, cpu.cf, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, BPW(0x4), 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, BPW(0x6), cpu.cf, 2, 0x0);
	{ (void)alu_sub(rDX, 0xf, 0, 2, 0x3f); }
	IC(6);
	if (cond(12))
		goto L_3624;
	IC(1);
	if (cond(15))
		goto L_3674;
	{ (void)alu_sub(rAX, 0xffff, 0, 2, 0x3f); }
	IC(2);
	if (cond(7))
		goto L_3674;
L_3624:;
	rDX = DGW(0x008a);
	rAX = DGW(0x0088);
	rCX = BPW(0x6);
	rBX = BPW(0x4);
	IC(5);
	CALL_NEAR(0x1923, 0x3634);
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rCX = DGW(0x0086);
	rBX = DGW(0x0084);
	IC(5);
	CALL_NEAR(0x1f2b, 0x3645);
	IC(1);
	if (cond(2))
		goto L_3674;
	rCX = DGW(0x008e);
	rBX = DGW(0x008c);
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	IC(5);
	CALL_NEAR(0x1f2b, 0x3658);
	IC(1);
	if (cond(7))
		goto L_3674;
	rDX = DGW(0x008a);
	rAX = DGW(0x0088);
	SET_BPW(-0x6, rDX);
	SET_BPW(-0x8, rAX);
	push16(BPW(-0x2));
	push16(BPW(-0x4));
	IC(7);
	CALL_NEAR(0x3528, 0x3670);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_367c;
L_3674:;
	rDX = 0xffff;
	rAX = 0xffff;
	IC(3);
	goto L_3682;
L_367c:;
	rDX = BPW(-0x6);
	rAX = BPW(-0x8);
	IC(2);
L_3682:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	cpu.ip = pop16(); return 1;
}

/* 0110:3bc0: a runtime routine (calls crt_3fd3) */
int rw_crt_3bc0(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(11);
	CALL_OWN(0x3fd3, 0x3bd3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	rDX = rAX;
	{ (void)alu_sub(rDX, 0xffff, 0, 2, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_3bdf;
	IC(1);
	goto L_3bf7;
L_3bdf:;
	{ uint32_t A = SSA(rBP + 0xa); (void)alu_logic((uint32_t)(rds8(A)) & (uint32_t)(0x2), 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_3bea;
	{ (void)alu_logic((uint32_t)(rDL) & (uint32_t)(0x1), 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_3bee;
L_3bea:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_3bf7;
L_3bee:;
	SET_DGW(0x007e, 0x5);
	rAX = 0xffff;
	IC(2);
L_3bf7:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:3f2f: a runtime routine (calls crt_3bc0) */
int rw_crt_3f2f(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(10);
	CALL_OWN(0x3bc0, 0x3f42);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x3f);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:3f49: a runtime routine (no calls) */
int rw_crt_3f49(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	push16(sES);
	push16(rBP);
	{ uint32_t A = SSA(rBP + 0x6); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rSI = o_; sES = s_; }
	cpu.df = 0;
	rAX = (uint16_t)alu_sub(rAX, rAX, 0, 2, 0x0);
	rDX = (rAX & 0x8000) ? 0xFFFF : 0;
	rCX = 0xa;
	rBH = (uint8_t)(0x0);
	rDI = 0xc2eb;
	IC(13);
L_3f5f:;
	rBL = (uint8_t)(rd8(LIN(sES, rSI)));
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + rDI)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x1), 1, 0x8); }
	IC(4);
	if (cond(5)) {
		LOOP(0x3f5f);
		goto L_3f5f;
	}
	rBP = 0x0;
	{ (void)alu_sub(rBL, 0x2b, 0, 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_3f76;
	{ (void)alu_sub(rBL, 0x2d, 0, 1, 0x8); }
	IC(2);
	if (cond(5))
		goto L_3f7a;
	rBP = (uint16_t)alu_inc(rBP, 2, 0x0);
	IC(1);
L_3f76:;
	rBL = (uint8_t)(rd8(LIN(sES, rSI)));
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	IC(2);
L_3f7a:;
	{ (void)alu_sub(rBL, 0x39, 0, 1, 0x9); }
	IC(2);
	if (cond(7))
		goto L_3fae;
	{ uint32_t r = alu_sub(rBL, 0x30, 0, 1, 0x1); rBL = (uint8_t)(r); }
	IC(2);
	if (cond(2))
		goto L_3fae;
	alu_mul1(0, rCX, 2, 0x0);
	rAX = (uint16_t)alu_add(rAX, rBX, 0, 2, 0x1);
	{ uint32_t r = alu_add(rDL, rDH, cpu.cf, 1, 0x8); rDL = (uint8_t)(r); }
	IC(4);
	if (cond(4)) {
		LOOP(0x3f76);
		goto L_3f76;
	}
	IC(1);
	goto L_3fa0;
L_3f8e:;
	rDI = rDX;
	rCX = 0xa;
	alu_mul1(0, rCX, 2, 0x0);
	{ uint32_t t = rAX; rAX = rDI; rDI = (uint16_t)t; }
	{ uint32_t t = rCX; rCX = rDX; rDX = (uint16_t)t; }
	alu_mul1(0, rDX, 2, 0x0);
	{ uint32_t t = rAX; rAX = rDX; rDX = (uint16_t)t; }
	{ uint32_t t = rAX; rAX = rDI; rDI = (uint16_t)t; }
	rAX = (uint16_t)alu_add(rAX, rBX, 0, 2, 0x1);
	rDX = (uint16_t)alu_add(rDX, rCX, cpu.cf, 2, 0x0);
	IC(10);
L_3fa0:;
	rBL = (uint8_t)(rd8(LIN(sES, rSI)));
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	{ (void)alu_sub(rBL, 0x39, 0, 1, 0x9); }
	IC(4);
	if (cond(7))
		goto L_3fae;
	{ uint32_t r = alu_sub(rBL, 0x30, 0, 1, 0x1); rBL = (uint8_t)(r); }
	IC(2);
	if (cond(3)) {
		LOOP(0x3f8e);
		goto L_3f8e;
	}
L_3fae:;
	rBP = (uint16_t)alu_dec(rBP, 2, 0x3e);
	IC(2);
	if (cond(12))
		goto L_3fb8;
	rDX = (uint16_t)alu_sub(0, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(0, rAX, 0, 2, 0x1);
	rDX = (uint16_t)alu_sub(rDX, 0x0, cpu.cf, 2, 0x3f);
	IC(3);
L_3fb8:;
	rBP = pop16();
	sES = pop16();
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(6);
	return retf();
}

/* 0110:50b2: a runtime routine (calls crt_279a) */
int rw_crt_50b2(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAX = 0x5294;
	push16(rAX);
	push16(sDS);
	rAX = 0xc082;
	push16(rAX);
	push16(BPW(0x8));
	push16(BPW(0x6));
	rAX = (uint16_t)((uint16_t)(rBP + 0x000a));
	push16(rAX);
	IC(14);
	CALL_NEAR(0x279a, 0x50cd);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:5294: a runtime routine (calls 50f1, crt_4190, crt_1abc, crt_5f94, crt_4d07, 50d1 and more) */
int rw_crt_5294(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x2, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	rAX = BPW(0x8);
	SET_BPW(-0x2, rAX);
	les_bx(0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x8), 1, 0x8); }
	IC(10);
	if (cond(4))
		goto L_52db;
	IC(1);
	goto L_52ce;
L_52ae:;
	push16(BPW(0x6));
	push16(BPW(0x4));
	les_bx(0xa);
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_inc(rds16(A), 2, 0x3e); wrs16(A, (uint16_t)(r)); }
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(9);
	CALL_OWN(0x50f1, 0x52c3);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	{ (void)alu_sub(rAX, 0xffff, 0, 2, 0x8); }
	IC(3);
	if (cond(5))
		goto L_52ce;
	IC(1);
	goto L_5490;
L_52ce:;
	rAX = BPW(0x8);
	{ uint32_t A = SSA(rBP + 0x8); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(5)) {
		LOOP(0x52ae);
		goto L_52ae;
	}
	IC(1);
	goto L_5494;
L_52db:;
	les_bx(0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x40), 1, 0x8); }
	IC(3);
	if (cond(5))
		goto L_52e8;
	IC(1);
	goto L_5417;
L_52e8:;
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0006)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x8); }
	IC(2);
	if (cond(5))
		goto L_52f2;
	IC(1);
	goto L_53c7;
L_52f2:;
	rAX = ESW(0x6);
	{ (void)alu_sub(rAX, BPW(0x8), 0, 2, 0x1); }
	IC(3);
	if (cond(3))
		goto L_5364;
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_5313;
	push16(BPW(0x6));
	push16(rBX);
	IC(5);
	CALL_OWN(0x4190, 0x530a);
	rCX = pop16();
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(4);
	if (cond(4))
		goto L_5313;
	IC(1);
	goto L_5490;
L_5313:;
	les_bx(0x4);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = rAX;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc201)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x8), 1, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_533f;
	rAX = 0x2;
	push16(rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	rBX = BPW(0x4);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(12);
	CALL_OWN(0x1abc, 0x533c);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_533f:;
	push16(BPW(0x8));
	push16(BPW(0xc));
	push16(BPW(0xa));
	les_bx(0x4);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(10);
	CALL_OWN(0x5f94, 0x5356);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(0x8), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_5361;
	IC(1);
	goto L_5494;
L_5361:;
	IC(1);
	goto L_5490;
L_5364:;
	les_bx(0x4);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, BPW(0x8), 0, 2, 0x3f);
	IC(4);
	if (cond(12))
		goto L_5395;
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_5381;
	rAX = 0xffff;
	rAX = (uint16_t)alu_sub(rAX, ESW(0x6), 0, 2, 0x3f);
	wr16(LIN(sES, rBX), rAX);
	IC(4);
	goto L_5395;
L_5381:;
	push16(BPW(0x6));
	push16(BPW(0x4));
	IC(5);
	CALL_OWN(0x4190, 0x538c);
	rCX = pop16();
	rCX = pop16();
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(4))
		goto L_5395;
	IC(1);
	goto L_5490;
L_5395:;
	a_[4] = BPW(0x8);
	a_[3] = BPW(0xc);
	a_[2] = BPW(0xa);
	les_bx(0x4);
	a_[1] = ESW(0xe);
	a_[0] = ESW(0xc);
	IC(9);
	LIB_CALL(5, L_MEMCPY, CALL_OWN(0x4d07, 0x53ae), 0x53ae, lib_memcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2]), a_[4]));
	les_bx(0x4);
	rAX = (uint16_t)(rd16(LIN(sES, rBX)));
	rAX = (uint16_t)alu_add(rAX, BPW(0x8), 0, 2, 0x0);
	wr16(LIN(sES, rBX), rAX);
	rAX = BPW(0x8);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000c)); uint32_t r = alu_add(rd16(A), rAX, 0, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	IC(8);
	goto L_5494;
L_53c7:;
	les_bx(0x4);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	rAX = (uint16_t)alu_add(rAX, rAX, 0, 2, 0x0);
	rBX = rAX;
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc201)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x8), 1, 0x3f); }
	IC(7);
	if (cond(4))
		goto L_53f3;
	rAX = 0x2;
	push16(rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	rBX = BPW(0x4);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(12);
	CALL_OWN(0x1abc, 0x53f0);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(1);
L_53f3:;
	push16(BPW(0x8));
	push16(BPW(0xc));
	push16(BPW(0xa));
	les_bx(0x4);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(10);
	CALL_OWN(0x5f94, 0x540a);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(0x8), 0, 2, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_5415;
	IC(1);
	goto L_5494;
L_5415:;
	IC(1);
	goto L_5490;
L_5417:;
	les_bx(0x4);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0006)); (void)alu_sub(rd16(A), 0x0, 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_5471;
	IC(1);
	goto L_5465;
L_5423:;
	les_bx(0x4);
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_inc(rd16(A), 2, 0x30); wr16(A, (uint16_t)(r)); }
	IC(3);
	if (cond(13))
		goto L_5449;
	rDX = ESW(0xe);
	rSI = ESW(0xc);
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x000c)); uint32_t r = alu_inc(rd16(A), 2, 0x0); wr16(A, (uint16_t)(r)); }
	les_bx(0xa);
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	sES = rDX;
	wr8(LIN(sES, rSI), (uint8_t)(rAL));
	rAH = (uint8_t)(0x0);
	IC(10);
	goto L_5460;
L_5449:;
	push16(BPW(0x6));
	push16(BPW(0x4));
	les_bx(0xa);
	{ uint32_t A = SSA(rBP + 0xa); uint32_t r = alu_inc(rds16(A), 2, 0x3e); wrs16(A, (uint16_t)(r)); }
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	push16(rAX);
	IC(8);
	CALL_OWN(0x50d1, 0x545d);
	rSP = (uint16_t)alu_add(rSP, 0x6, 0, 2, 0x0);
	IC(1);
L_5460:;
	{ (void)alu_sub(rAX, 0xffff, 0, 2, 0x8); }
	IC(2);
	if (cond(4))
		goto L_5490;
L_5465:;
	rAX = BPW(0x8);
	{ uint32_t A = SSA(rBP + 0x8); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(4);
	if (cond(5)) {
		LOOP(0x5423);
		goto L_5423;
	}
	IC(1);
	goto L_5494;
L_5471:;
	push16(BPW(0x8));
	push16(BPW(0xc));
	push16(BPW(0xa));
	les_bx(0x4);
	rAL = (uint8_t)(rd8(LIN(sES, (uint16_t)(rBX + 0x0004))));
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	push16(rAX);
	IC(10);
	CALL_OWN(0x5e2e, 0x5488);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	{ (void)alu_sub(rAX, BPW(0x8), 0, 2, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_5494;
L_5490:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_5497;
L_5494:;
	rAX = BPW(-0x2);
	IC(1);
L_5497:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	cpu.ip = pop16(); rSP += 0xa; return 1;
}

/* 0110:5876: a runtime routine (calls crt_5902, crt_3340, crt_4d07) */
int rw_crt_5876(void)
{
	uint16_t a_[5]; /* a C library call's arguments (LIB_CALL) */
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x6, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(10);
	CALL_OWN(0x5902, 0x5889);
	rCX = pop16();
	rCX = pop16();
	rAX = (uint16_t)alu_inc(rAX, 2, 0x3e);
	SET_BPW(-0x6, rAX);
	push16(rAX);
	IC(8);
	CALL_OWN(0x3340, 0x5895);
	rCX = pop16();
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_58b5;
	a_[4] = BPW(-0x6);
	a_[3] = BPW(0x8);
	a_[2] = BPW(0x6);
	a_[1] = rDX;
	a_[0] = BPW(-0x4);
	IC(8);
	LIB_CALL(5, L_MEMCPY, CALL_OWN(0x4d07, 0x58b2), 0x58b2, lib_memcpy(FP(a_[1], a_[0]), FP(a_[3], a_[2]), a_[4]));
	(void)alu_add((uint16_t)(rSP - 0xa), 0xa, 0, 2, 0x3f);
	IC(1);
L_58b5:;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(7);
	return retf();
}

/* 0110:5e2e: a runtime routine (calls crt_1983, crt_1abc, crt_5f94) */
int rw_crt_5e2e(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x90, 0, 2, 0x0);
	push16(rSI);
	push16(rDI);
	rAX = BPW(0x6);
	{ (void)alu_sub(rAX, DGW(0xc1fe), 0, 2, 0x3f); }
	IC(8);
	if (cond(2))
		goto L_5e4a;
	rAX = 0x6;
	push16(rAX);
	IC(3);
	CALL_NEAR(0x1983, 0x5e47);
	IC(1);
	goto L_5f8e;
L_5e4a:;
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	{ (void)alu_sub(rAX, 0x2, 0, 2, 0x1); }
	IC(4);
	if (cond(3))
		goto L_5e58;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_5f8e;
L_5e58:;
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc201)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x8), 1, 0x8); }
	IC(4);
	if (cond(4))
		goto L_5e77;
	rAX = 0x2;
	push16(rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	push16(rAX);
	push16(rAX);
	push16(BPW(0x6));
	IC(9);
	CALL_OWN(0x1abc, 0x5e74);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	IC(1);
L_5e77:;
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc201)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x40), 1, 0x3f); }
	IC(4);
	if (cond(5))
		goto L_5e9a;
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x5f94, 0x5e94);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(2);
	goto L_5f8e;
L_5e9a:;
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc200)); uint32_t r = alu_logic((uint32_t)(rd16(A)) & (uint32_t)(0xfdff), 2, 0x0); wr16(A, (uint16_t)(r)); }
	rDX = BPW(0xa);
	rAX = BPW(0x8);
	SET_BPW(-0xc, rDX);
	SET_BPW(-0xe, rAX);
	rAX = BPW(0xc);
	SET_BPW(-0x8, rAX);
	IC(10);
	goto L_5f34;
L_5eb9:;
	{ uint32_t A = SSA(rBP - 0x8); uint32_t r = alu_dec(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	les_bx(-0xe);
	{ uint32_t A = SSA(rBP - 0xe); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	wrs8(SSA(rBP - 0x9), (uint8_t)(rAL));
	{ (void)alu_sub(rAL, 0xa, 0, 1, 0x8); }
	IC(7);
	if (cond(5))
		goto L_5ed6;
	les_bx(-0x6);
	wr8(LIN(sES, rBX), (uint8_t)(0xd));
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	IC(3);
L_5ed6:;
	les_bx(-0x6);
	rAL = (uint8_t)(rds8(SSA(rBP - 0x9)));
	wr8(LIN(sES, rBX), (uint8_t)(rAL));
	{ uint32_t A = SSA(rBP - 0x6); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAX = (uint16_t)((uint16_t)(rBP + 0xff70));
	rDX = BPW(-0x6);
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) ^ (uint32_t)(rBX), 2, 0x0);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x1);
	rBX = (uint16_t)alu_sub(rBX, 0x0, cpu.cf, 2, 0x0);
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) | (uint32_t)(rBX), 2, 0x38);
	IC(11);
	if (cond(12))
		goto L_5f3e;
	IC(1);
	if (cond(5))
		goto L_5efc;
	{ (void)alu_sub(rDX, 0x80, 0, 2, 0x1); }
	IC(2);
	if (cond(2))
		goto L_5f3e;
L_5efc:;
	rAX = (uint16_t)((uint16_t)(rBP + 0xff70));
	rDX = BPW(-0x6);
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) ^ (uint32_t)(rBX), 2, 0x0);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x1);
	rBX = (uint16_t)alu_sub(rBX, 0x0, cpu.cf, 2, 0x3f);
	SET_BPW(-0x2, rDX);
	push16(rDX);
	push16(sSS);
	push16(rAX);
	push16(BPW(0x6));
	IC(13);
	CALL_OWN(0x5f94, 0x5f18);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDX = rAX;
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x8); }
	IC(4);
	if (cond(4))
		goto L_5f34;
	{ (void)alu_sub(rDX, 0xffff, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_5f2c;
	rAX = 0xffff;
	IC(2);
	goto L_5f89;
L_5f2c:;
	rAX = BPW(0xc);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x8), 0, 2, 0x0);
	IC(3);
	goto L_5f84;
L_5f34:;
	rAX = (uint16_t)((uint16_t)(rBP + 0xff70));
	SET_BPW(-0x4, sSS);
	SET_BPW(-0x6, rAX);
	IC(3);
L_5f3e:;
	(void)alu_sub(BPW(-0x8), 0x0, 0, 2, 0x8);
	IC(2);
	if (cond(4))
		goto L_5f47;
	IC(1);
	LOOP(0x5eb9);
	goto L_5eb9;
L_5f47:;
	rAX = (uint16_t)((uint16_t)(rBP + 0xff70));
	rDX = BPW(-0x6);
	rBX = (uint16_t)alu_logic((uint32_t)(rBX) ^ (uint32_t)(rBX), 2, 0x0);
	rDX = (uint16_t)alu_sub(rDX, rAX, 0, 2, 0x1);
	rBX = (uint16_t)alu_sub(rBX, 0x0, cpu.cf, 2, 0x0);
	SET_BPW(-0x2, rDX);
	rAX = rDX;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(9);
	if (cond(6))
		goto L_5f8b;
	push16(rDX);
	push16(sSS);
	rAX = (uint16_t)((uint16_t)(rBP + 0xff70));
	push16(rAX);
	push16(BPW(0x6));
	IC(8);
	CALL_OWN(0x5f94, 0x5f6d);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x0);
	rDX = rAX;
	{ (void)alu_sub(rAX, BPW(-0x2), 0, 2, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_5f8b;
	{ (void)alu_sub(rDX, 0xffff, 0, 2, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_5f81;
	rAX = 0xffff;
	IC(2);
	goto L_5f89;
L_5f81:;
	rAX = BPW(0xc);
	IC(1);
L_5f84:;
	rAX = (uint16_t)alu_add(rAX, rDX, 0, 2, 0x0);
	rAX = (uint16_t)alu_sub(rAX, BPW(-0x2), 0, 2, 0x3f);
	IC(2);
L_5f89:;
	IC(1);
	goto L_5f8e;
L_5f8b:;
	rAX = BPW(0xc);
	IC(1);
L_5f8e:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:5f94: a runtime routine (calls crt_1983; DOS int 21h) */
int rw_crt_5f94(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc200)); (void)alu_logic((uint32_t)(rd8(A)) & (uint32_t)(0x1), 1, 0x3f); }
	IC(8);
	if (cond(4))
		goto L_5fab;
	rAX = 0x5;
	push16(rAX);
	IC(3);
	goto L_5fcc;
L_5fab:;
	push16(sDS);
	rAH = (uint8_t)(0x40);
	rBX = BPW(0x6);
	rCX = BPW(0xc);
	{ uint32_t A = SSA(rBP + 0x8); uint16_t o_ = rd16(A), s_ = rd16(A + 2); rDX = o_; sDS = s_; }
	IC(6);
	compiled_int(0x21, 0x5fb9);
	sDS = pop16();
	IC(2);
	if (cond(2))
		goto L_5fcb;
	push16(rAX);
	rBX = BPW(0x6);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	{ uint32_t A = LIN(sDS, (uint16_t)(rBX + 0xc200)); uint32_t r = alu_logic((uint32_t)(rd16(A)) | (uint32_t)(0x1000), 2, 0x3f); wr16(A, (uint16_t)(r)); }
	rAX = pop16();
	IC(6);
	goto L_5fcf;
L_5fcb:;
	push16(rAX);
	IC(1);
L_5fcc:;
	IC(1);
	CALL_NEAR(0x1983, 0x5fcf);
L_5fcf:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:6070: a runtime routine (calls crt_1c5a, crt_6295, crt_2d82) */
int rw_crt_6070(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(7);
	if (cond(5))
		goto L_6091;
	rAX = 0x6;
	push16(rAX);
	IC(5);
	CALL_OWN(0x1c5a, 0x6086);
	rCX = pop16();
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_60af;
L_6091:;
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(BPW(0x8));
	push16(BPW(0x6));
	IC(7);
	CALL_OWN(0x6295, 0x60a2);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	les_bx(0x6);
	rAX = BPW(0xe);
	SET_ESW(0x4, rAX);
	IC(4);
L_60af:;
	IC(3);
	CALL_OWN(0x2d82, 0x60b4);
	rBX = rAX;
	sES = rDX;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_add(rd16(A), 0x1, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_add(rd16(A), 0x0, cpu.cf, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(10);
	return retf();
}

/* 0110:6295: a runtime routine (calls ovl_0000, crt_2d8e, crt_1c5a, crt_2d82, crt_2dfd) */
int rw_crt_6295(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x22, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	rAX = 0x110;
	rBX = 0x627f;
	IC(10);
	CALL_OWN(0x2d8e, 0x62a8);
	rAX = BPW(0x6);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(BPW(0x8)), 2, 0x3f);
	IC(3);
	if (cond(5))
		goto L_62c4;
	rAX = 0x4;
	push16(rAX);
	IC(5);
	CALL_OWN(0x1c5a, 0x62b9);
	rCX = pop16();
	SET_BPW(0x8, rDX);
	SET_BPW(0x6, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_6316;
L_62c4:;
	rAX = 0x4;
	push16(rAX);
	IC(5);
	CALL_OWN(0x1c5a, 0x62cd);
	rCX = pop16();
	SET_BPW(-0x2, rDX);
	SET_BPW(-0x4, rAX);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(5);
	if (cond(4))
		goto L_6306;
	SET_BPW(-0x16, 0xe);
	push16(BPW(0xc));
	push16(BPW(0xa));
	push16(rDX);
	push16(BPW(-0x4));
	IC(6);
	CALLF(0x4f83, 0x0000, 0x62ec);
	rSP = (uint16_t)alu_add(rSP, 0x8, 0, 2, 0x3f);
	IC(4);
	CALL_OWN(0x2d82, 0x62f4);
	rBX = rAX;
	sES = rDX;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_sub(rd16(A), 0x1, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_sub(rd16(A), 0x0, cpu.cf, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	SET_BPW(-0x16, 0x6);
	IC(5);
L_6306:;
	rDX = BPW(-0x2);
	rAX = BPW(-0x4);
	les_bx(0x6);
	SET_ESW(0x2, rDX);
	wr16(LIN(sES, rBX), rAX);
	IC(5);
L_6316:;
	IC(3);
	CALL_OWN(0x2d82, 0x631b);
	rBX = rAX;
	sES = rDX;
	{ uint32_t A = LIN(sES, rBX); uint32_t r = alu_add(rd16(A), 0x1, 0, 2, 0x1); wr16(A, (uint16_t)(r)); }
	{ uint32_t A = LIN(sES, (uint16_t)(rBX + 0x0002)); uint32_t r = alu_add(rd16(A), 0x0, cpu.cf, 2, 0x3f); wr16(A, (uint16_t)(r)); }
	push16(BPW(-0x22));
	IC(8);
	CALL_OWN(0x2dfd, 0x6330);
	rDX = BPW(0x8);
	rAX = BPW(0x6);
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(7);
	return retf();
}

/* 0110:98ca: a runtime routine (no calls) */
int rw_crt_98ca(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	IC(5);
	goto L_98e9;
L_98d1:;
	les_bx(0x4);
	{ uint32_t A = SSA(rBP + 0x4); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	rAL = (uint8_t)(rd8(LIN(sES, rBX)));
	les_bx(0x8);
	{ uint32_t A = SSA(rBP + 0x8); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	{ (void)alu_sub(rAL, rd8(LIN(sES, rBX)), 0, 1, 0x8); }
	IC(7);
	if (cond(4))
		goto L_98e9;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	goto L_98f5;
L_98e9:;
	les_bx(0x4);
	{ uint32_t A = LIN(sES, rBX); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(3);
	if (cond(5)) {
		LOOP(0x98d1);
		goto L_98d1;
	}
	rAX = 0x1;
	IC(1);
L_98f5:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	cpu.ip = pop16(); rSP += 0x8; return 1;
}

/* 0110:999c: a runtime routine (calls crt_990d, crt_99bd) */
int rw_crt_999c(void)
{
	push16(rSI);
	push16(rDI);
	rAH = (uint8_t)(0xf);
	IC(4);
	CALL_NEAR(0x990d, 0x99a3);
	push16(rAX);
	IC(2);
	CALL_NEAR(0x99bd, 0x99a7);
	rCX = pop16();
	rAH = (uint8_t)(0x8);
	rBH = (uint8_t)(0x0);
	IC(4);
	CALL_NEAR(0x990d, 0x99af);
	{ uint32_t r = alu_logic((uint32_t)(rAH) & (uint32_t)(0x7f), 1, 0x3f); rAH = (uint8_t)(r); }
	wr8(DSA(0xc917), (uint8_t)(rAH));
	wr8(DSA(0xc916), (uint8_t)(rAH));
	rDI = pop16();
	rSI = pop16();
	IC(6);
	cpu.ip = pop16(); return 1;
}

/* 0110:99bd: a runtime routine (calls crt_990d, crt_98ca, crt_98fb) */
int rw_crt_99bd(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAL = (uint8_t)(rds8(SSA(rBP + 0x4)));
	wr8(DSA(0xc918), (uint8_t)(rAL));
	rAH = (uint8_t)(0xf);
	IC(8);
	CALL_NEAR(0x990d, 0x99cd);
	wr8(DSA(0xc91a), (uint8_t)(rAH));
	{ (void)alu_sub(rAL, rd8(DSA(0xc918)), 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_99eb;
	rAL = (uint8_t)(rd8(DSA(0xc918)));
	rAH = (uint8_t)(0x0);
	IC(3);
	CALL_NEAR(0x990d, 0x99df);
	rAH = (uint8_t)(0xf);
	IC(2);
	CALL_NEAR(0x990d, 0x99e4);
	wr8(DSA(0xc918), (uint8_t)(rAL));
	wr8(DSA(0xc91a), (uint8_t)(rAH));
	IC(2);
L_99eb:;
	{ uint32_t A = DSA(0xc918); (void)alu_sub(rd8(A), 0x3, 0, 1, 0x9); }
	IC(2);
	if (cond(6))
		goto L_9a05;
	{ uint32_t A = DSA(0xc918); (void)alu_sub(rd8(A), 0x40, 0, 1, 0x1); }
	IC(2);
	if (cond(3))
		goto L_9a05;
	{ uint32_t A = DSA(0xc918); (void)alu_sub(rd8(A), 0x7, 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_9a05;
	rAX = 0x1;
	IC(2);
	goto L_9a07;
L_9a05:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_9a07:;
	wr8(DSA(0xc91b), (uint8_t)(rAL));
	{ uint32_t A = DSA(0xc918); (void)alu_sub(rd8(A), 0x40, 0, 1, 0x8); }
	IC(3);
	if (cond(4))
		goto L_9a15;
	rAL = (uint8_t)(0x19);
	IC(2);
	goto L_9a20;
L_9a15:;
	rAX = 0x40;
	sES = rAX;
	rAL = (uint8_t)(rd8(LIN(sES, 0x0084)));
	{ uint32_t r = alu_inc(rAL, 1, 0x0); rAL = (uint8_t)(r); }
	IC(4);
L_9a20:;
	wr8(DSA(0xc919), (uint8_t)(rAL));
	{ uint32_t A = DSA(0xc918); (void)alu_sub(rd8(A), 0x7, 0, 1, 0x3f); }
	IC(3);
	if (cond(4))
		goto L_9a4a;
	rAX = 0xf000;
	rDX = 0xffea;
	push16(rAX);
	push16(rDX);
	push16(sDS);
	rAX = 0xc923;
	push16(rAX);
	IC(8);
	CALL_NEAR(0x98ca, 0x9a3a);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x3f);
	IC(2);
	if (cond(5))
		goto L_9a4a;
	IC(1);
	CALL_NEAR(0x98fb, 0x9a41);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rAX), 2, 0x8);
	IC(2);
	if (cond(5))
		goto L_9a4a;
	rAX = 0x1;
	IC(2);
	goto L_9a4c;
L_9a4a:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	IC(1);
L_9a4c:;
	wr8(DSA(0xc91c), (uint8_t)(rAL));
	{ uint32_t A = DSA(0xc918); (void)alu_sub(rd8(A), 0x7, 0, 1, 0x8); }
	IC(3);
	if (cond(5))
		goto L_9a5b;
	rAX = 0xb000;
	IC(2);
	goto L_9a5e;
L_9a5b:;
	rAX = 0xb800;
	IC(1);
L_9a5e:;
	SET_DGW(0xc91f, rAX);
	SET_DGW(0xc91d, 0x0);
	rAL = (uint8_t)(0x0);
	wr8(DSA(0xc913), (uint8_t)(rAL));
	wr8(DSA(0xc912), (uint8_t)(rAL));
	rAL = (uint8_t)(rd8(DSA(0xc91a)));
	{ uint32_t r = alu_add(rAL, 0xff, 0, 1, 0x0); rAL = (uint8_t)(r); }
	wr8(DSA(0xc914), (uint8_t)(rAL));
	rAL = (uint8_t)(rd8(DSA(0xc919)));
	{ uint32_t r = alu_add(rAL, 0xff, 0, 1, 0x3f); rAL = (uint8_t)(r); }
	wr8(DSA(0xc915), (uint8_t)(rAL));
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(15);
	cpu.ip = pop16(); return 1;
}

/* 0110:9ac5: a runtime routine (calls crt_9aa7) */
int rw_crt_9ac5(void)
{
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x2, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	SET_BPW(-0x2, 0x0);
	IC(6);
L_9ad2:;
	IC(1);
	CALL_NEAR(0x9aa7, 0x9ad5);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0x1), 1, 0x3f); }
	IC(2);
	if (cond(5))
		goto L_9ae7;
	SET_DGW(0xc95e, 0x0);
	SET_DGW(0xc95c, 0x4a9);
	IC(3);
	goto L_9af0;
L_9ae7:;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_inc(rds16(A), 2, 0x0); wrs16(A, (uint16_t)(r)); }
	(void)alu_sub(BPW(-0x2), 0x64, 0, 2, 0x3f);
	IC(3);
	if (cond(12)) {
		LOOP(0x9ad2);
		goto L_9ad2;
	}
L_9af0:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:9af6: a runtime routine (calls crt_9aa7, lxmul_near) */
int rw_crt_9af6(void)
{
	if (unlikely(hal_on) && hal_run(HAL_delay))
		return 1;
	push16(rBP);
	rBP = rSP;
	rSP = (uint16_t)alu_sub(rSP, 0x6, 0, 2, 0x3f);
	push16(rSI);
	push16(rDI);
	IC(6);
	CALL_NEAR(0x9aa7, 0x9b01);
	SET_BPW(-0x6, rAX);
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	rBX = BPW(0x6);
	rCX = (uint16_t)alu_logic((uint32_t)(rCX) ^ (uint32_t)(rCX), 2, 0x3f);
	push16(rAX);
	push16(rDX);
	rDX = DGW(0xc95e);
	rAX = DGW(0xc95c);
	IC(9);
	CALL_NEAR(0x1f14, 0x9b17);
	rBX = pop16();
	rCX = pop16();
	rCX = (uint16_t)alu_add(rCX, rAX, 0, 2, 0x1);
	rBX = (uint16_t)alu_add(rBX, rDX, cpu.cf, 2, 0x3f);
	SET_BPW(-0x2, rBX);
	SET_BPW(-0x4, rCX);
	IC(7);
	goto L_9b3e;
L_9b25:;
	{ (void)alu_sub(rBX, BPW(-0x6), 0, 2, 0x3f); }
	IC(2);
	if (cond(3))
		goto L_9b3b;
	(void)alu_sub(BPW(-0x2), 0x1, 0, 2, 0x3f);
	IC(2);
	if (cond(7))
		goto L_9b38;
	IC(1);
	if (cond(2))
		goto L_9b51;
	(void)alu_sub(BPW(-0x4), 0x0, 0, 2, 0x3f);
	IC(2);
	if (cond(2))
		goto L_9b51;
L_9b38:;
	{ uint32_t A = SSA(rBP - 0x2); uint32_t r = alu_dec(rds16(A), 2, 0x3e); wrs16(A, (uint16_t)(r)); }
	IC(1);
L_9b3b:;
	SET_BPW(-0x6, rBX);
	IC(1);
L_9b3e:;
	IC(1);
	CALL_NEAR(0x9aa7, 0x9b41);
	rBX = rAX;
	rDX = (uint16_t)alu_logic((uint32_t)(rDX) ^ (uint32_t)(rDX), 2, 0x0);
	{ (void)alu_sub(rDX, BPW(-0x2), 0, 2, 0x3f); }
	IC(4);
	if (cond(2)) {
		LOOP(0x9b25);
		goto L_9b25;
	}
	IC(1);
	if (cond(5))
		goto L_9b51;
	{ (void)alu_sub(rAX, BPW(-0x4), 0, 2, 0x3f); }
	IC(2);
	if (cond(2)) {
		LOOP(0x9b25);
		goto L_9b25;
	}
L_9b51:;
	rDI = pop16();
	rSI = pop16();
	rSP = rBP;
	rBP = pop16();
	IC(5);
	return retf();
}

/* 0110:9b57: a runtime routine (DOS int 21h) */
int rw_crt_9b57(void)
{
	push16(rSI);
	push16(rDI);
	{ uint32_t A = DSA(0xc960); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_9b6a;
	wr8(DSA(0xc960), (uint8_t)(0x0));
	rAL = (uint8_t)(rd8(DSA(0xc961)));
	IC(3);
	goto L_9b6f;
L_9b6a:;
	rAX = 0x700;
	IC(2);
	compiled_int(0x21, 0x9b6f);
L_9b6f:;
	rAH = (uint8_t)(0x0);
	rDI = pop16();
	rSI = pop16();
	IC(4);
	return retf();
}

/* 0110:9c93: a runtime routine (DOS int 21h) */
int rw_crt_9c93(void)
{
	push16(rSI);
	push16(rDI);
	{ uint32_t A = DSA(0xc960); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_9ca1;
	rAX = 0x1;
	IC(2);
	goto L_9ca6;
L_9ca1:;
	rAH = (uint8_t)(0xb);
	IC(2);
	compiled_int(0x21, 0x9ca5);
	rAX = (uint16_t)(int16_t)(int8_t)rAL;
	IC(1);
L_9ca6:;
	rDI = pop16();
	rSI = pop16();
	IC(3);
	return retf();
}

/* 0110:9d6a: a runtime routine (no calls; calls through a pointer) */
int rw_crt_9d6a(void)
{
	IC(1);
	{ uint16_t t = DGW(0xc9dc);
	return jump_any(0x0110, t); }
}

/* 0110:9d6e: a runtime routine (no calls; calls through a pointer) */
int rw_crt_9d6e(void)
{
	IC(1);
	{ uint16_t t = DGW(0xc9e0);
	return jump_any(0x0110, t); }
}

/* 0110:a0e0: a runtime routine (calls crt_a173; calls through a pointer) */
int rw_crt_a0e0(void)
{
	{ uint16_t v_ = pop16(); SET_DGW(0xc968, v_); }
	{ uint16_t v_ = pop16(); SET_DGW(0xc96a, v_); }
	{ uint16_t v_ = pop16(); SET_DGW(0xc96c, v_); }
	wr16(LIN(sCS, 0xa0de), sDS);
	SET_DGW(0xc96e, rSI);
	SET_DGW(0xc970, rDI);
	cpu.df = 0;
	sES = DGW(0x007a);
	rSI = 0x80;
	{ uint32_t r = alu_logic((uint32_t)(rAH) ^ (uint32_t)(rAH), 1, 0x0); rAH = (uint8_t)(r); }
	str_lods(1, 0, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rBP = sES;
	{ uint32_t t = rSI; rSI = rDX; rDX = (uint16_t)t; }
	{ uint32_t t = rAX; rAX = rBX; rBX = (uint16_t)t; }
	rSI = DGW(0x0074);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rSI = (uint16_t)alu_inc(rSI, 2, 0x0);
	rCX = 0x1;
	{ uint32_t A = DSA(0x007c); (void)alu_sub(rd8(A), 0x3, 0, 1, 0x1); }
	IC(21);
	if (cond(2))
		goto L_a12c;
	sES = DGW(0x0076);
	rDI = rSI;
	rCL = (uint8_t)(0x7f);
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	str_scas(1, 0xf2);
	IC(6);
	if (rCX == 0)
		goto L_a19b;
	{ uint32_t r = alu_logic((uint32_t)(rCL) ^ (uint32_t)(0x7f), 1, 0x0); rCL = (uint8_t)(r); }
	IC(1);
L_a12c:;
	push16(rAX);
	rAX = rCX;
	rAX = (uint16_t)alu_add(rAX, rBX, 0, 2, 0x0);
	rAX = (uint16_t)alu_inc(rAX, 2, 0x0);
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) & (uint32_t)(0xfffe), 2, 0x0);
	rDI = rSP;
	rDI = (uint16_t)alu_sub(rDI, rAX, 0, 2, 0x3f);
	IC(8);
	if (cond(2))
		goto L_a19b;
	rSP = rDI;
	push16(sES);
	sDS = pop16();
	push16(sSS);
	sES = pop16();
	push16(rCX);
	rCX = (uint16_t)alu_dec(rCX, 2, 0x0);
	str_movs(1, 3, 0xf3);
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x1); rAL = (uint8_t)(r); }
	str_stos(1, 0x0);
	sDS = rBP;
	{ uint32_t t = rDX; rDX = rSI; rSI = (uint16_t)t; }
	{ uint32_t t = rCX; rCX = rBX; rBX = (uint16_t)t; }
	rAX = rBX;
	rDX = rAX;
	rBX = (uint16_t)alu_inc(rBX, 2, 0x3e);
	IC(16);
L_a153:;
	IC(1);
	CALL_NEAR(0xa173, 0xa156);
	IC(1);
	if (cond(7))
		goto L_a163;
L_a158:;
	IC(1);
	if (cond(2))
		goto L_a1a0;
	{ (void)alu_sub(rAL, 0xd, 0, 1, 0x3f); }
	IC(2);
	if (cond(4))
		goto L_a16f;
	IC(1);
	CALL_NEAR(0xa173, 0xa161);
	IC(1);
	if (cond(7)) {
		LOOP(0xa158);
		goto L_a158;
	}
L_a163:;
	{ (void)alu_sub(rAL, 0x20, 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_a16f;
	{ (void)alu_sub(rAL, 0xd, 0, 1, 0x8); }
	IC(2);
	if (cond(4))
		goto L_a16f;
	{ (void)alu_sub(rAL, 0x9, 0, 1, 0x3f); }
	IC(2);
	if (cond(5)) {
		LOOP(0xa153);
		goto L_a153;
	}
L_a16f:;
	{ uint32_t r = alu_logic((uint32_t)(rAL) ^ (uint32_t)(rAL), 1, 0x3f); rAL = (uint8_t)(r); }
	IC(2);
	LOOP(0xa153);
	goto L_a153;
L_a19b:;
	IC(3);
	LOOP(0x1563);
	return jump_any(0x0110, 0x1563);
L_a1a0:;
	rCX = pop16();
	rCX = (uint16_t)alu_add(rCX, rDX, 0, 2, 0x0);
	sDS = (uint16_t)(rd16(LIN(sCS, 0xa0de)));
	SET_DGW(0xc962, rBX);
	rBX = (uint16_t)alu_inc(rBX, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rBX = (uint16_t)alu_add(rBX, rBX, 0, 2, 0x0);
	rSI = rSP;
	rBP = rSP;
	rBP = (uint16_t)alu_sub(rBP, rBX, 0, 2, 0x3f);
	IC(11);
	if (cond(2)) {
		LOOP(0xa19b);
		goto L_a19b;
	}
	rSP = rBP;
	SET_DGW(0xc964, rBP);
	SET_DGW(0xc966, sSS);
	IC(3);
L_a1c3:;
	IC(1);
	if (rCX == 0)
		goto L_a1d6;
	wrs16(LIN(sSS, rBP), rSI);
	SET_BPW(0x2, sSS);
	rBP = (uint16_t)alu_add(rBP, 0x4, 0, 2, 0x0);
	IC(3);
L_a1ce:;
	str_lods(1, 2, 0x0);
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(rAL), 1, 0x8); rAL = (uint8_t)(r); }
	IC(3);
	if ((--rCX != 0) & !cpu.zf) {
		LOOP(0xa1ce);
		goto L_a1ce;
	}
	IC(1);
	if (cond(4)) {
		LOOP(0xa1c3);
		goto L_a1c3;
	}
L_a1d6:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x3f);
	wrs16(LIN(sSS, rBP), rAX);
	SET_BPW(0x2, rAX);
	sDS = (uint16_t)(rd16(LIN(sCS, 0xa0de)));
	rSI = DGW(0xc96e);
	rDI = DGW(0xc970);
	push16(DGW(0xc96c));
	push16(DGW(0xc96a));
	rAX = DGW(0xc962);
	SET_DGW(0x006a, rAX);
	rAX = DGW(0xc966);
	SET_DGW(0x006e, rAX);
	rAX = DGW(0xc964);
	SET_DGW(0x006c, rAX);
	IC(15);
	{ uint16_t t = DGW(0xc968);
	return jump_any(0x0110, t); }
}

/* 0110:a209: a runtime routine (calls crt_1983; DOS int 21h) */
int rw_crt_a209(void)
{
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rAH = (uint8_t)(0x4a);
	rBX = BPW(0x8);
	sES = BPW(0x6);
	IC(8);
	compiled_int(0x21, 0xa218);
	IC(1);
	if (cond(2))
		goto L_a21f;
	rAX = 0xffff;
	IC(2);
	goto L_a225;
L_a21f:;
	push16(rBX);
	push16(rAX);
	IC(3);
	CALL_NEAR(0x1983, 0xa224);
	rAX = pop16();
	IC(1);
L_a225:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}

/* 0110:a229: a runtime routine (calls crt_3340; calls through a pointer) */
int rw_crt_a229(void)
{
	push16(rSI);
	push16(rDI);
	sES = DGW(0x0076);
	rDI = (uint16_t)alu_logic((uint32_t)(rDI) ^ (uint32_t)(rDI), 2, 0x3f);
	push16(sES);
	push16(DGW(0x0078));
	IC(9);
	CALL_OWN(0x3340, 0xa23b);
	rBX = pop16();
	rBX = rAX;
	sES = pop16();
	SET_DGW(0xc972, rAX);
	SET_DGW(0xc974, rDX);
	push16(sDS);
	sDS = rDX;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) | (uint32_t)(rDX), 2, 0x3f);
	IC(9);
	if (cond(5))
		goto L_a252;
	IC(3);
	LOOP(0x1563);
	return jump_any(0x0110, 0x1563);
L_a252:;
	rAX = (uint16_t)alu_logic((uint32_t)(rAX) ^ (uint32_t)(rAX), 2, 0x0);
	rCX = 0xffff;
	{ uint32_t A = LIN(sES, rDI); (void)alu_sub(rd8(A), 0x0, 0, 1, 0x3f); }
	IC(4);
	if (cond(4))
		goto L_a26c;
L_a25d:;
	wr16(LIN(sDS, rBX), rDI);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x0002)), sES);
	rBX = (uint16_t)alu_add(rBX, 0x4, 0, 2, 0x0);
	str_scas(1, 0xf2);
	{ uint32_t A = LIN(sES, rDI); (void)alu_sub(rd8(A), rAL, 0, 1, 0x3f); }
	IC(6);
	if (cond(5)) {
		LOOP(0xa25d);
		goto L_a25d;
	}
L_a26c:;
	wr16(LIN(sDS, rBX), rAX);
	wr16(LIN(sDS, (uint16_t)(rBX + 0x0002)), rAX);
	sDS = pop16();
	rDI = pop16();
	rSI = pop16();
	rAX = DGW(0xc974);
	SET_DGW(0x0072, rAX);
	rAX = DGW(0xc972);
	SET_DGW(0x0070, rAX);
	IC(10);
	cpu.ip = pop16(); return 1;
}

/* 0110:a281: a runtime routine (no calls) */
int rw_crt_a281(void)
{
	if (unlikely(hal_on) && hal_run(HAL_sound))
		return 1;
	push16(rBP);
	rBP = rSP;
	push16(rSI);
	push16(rDI);
	rBX = BPW(0x6);
	rAX = 0x34dd;
	rDX = 0x12;
	{ (void)alu_sub(rDX, rBX, 0, 2, 0x3f); }
	IC(9);
	if (cond(3))
		goto L_a2ad;
	if (unlikely(alu_div(0, rBX, 2))) { IC(0); BAIL_RW(0xa293); }
	rBX = rAX;
	IC(2);
	rAL = (uint8_t)port_in(0x61, 1);
	{ (void)alu_logic((uint32_t)(rAL) & (uint32_t)(0x3), 1, 0x3f); }
	IC(3);
	if (cond(5))
		goto L_a2a5;
	{ uint32_t r = alu_logic((uint32_t)(rAL) | (uint32_t)(0x3), 1, 0x3f); rAL = (uint8_t)(r); }
	IC(1);
	port_out(0x61, rAL, 1);
	rAL = (uint8_t)(0xb6);
	IC(2);
	port_out(0x43, rAL, 1);
	IC(1);
L_a2a5:;
	rAL = (uint8_t)(rBL);
	IC(1);
	port_out(0x42, rAL, 1);
	rAL = (uint8_t)(rBH);
	IC(2);
	port_out(0x42, rAL, 1);
	IC(1);
L_a2ad:;
	rDI = pop16();
	rSI = pop16();
	rBP = pop16();
	IC(4);
	return retf();
}
